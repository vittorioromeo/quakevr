// ad_mon_shambler.cpp -- the game code of QuakeC's ad/ad_mon_shambler.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_shambler.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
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
constexpr int think = 44;
constexpr int ad_meleeattack = 3453;
constexpr int ad_attachment = 3257;
constexpr int ad_classtype = 3226;
constexpr int alpha = 662;
constexpr int state = 529;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int frame = 30;
constexpr int skin = 31;
constexpr int angles = 19;
constexpr int nextthink = 46;
constexpr int effects = 32;
constexpr int ad_enemydist = 3518;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib4mdl = 3784;
constexpr int lip = 528;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_meleehitsound = 3456;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int ad_exactskin = 3383;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_steptype = 3559;
constexpr int ad_blockudeath = 3820;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_resist_cells = 3624;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_die = 3029;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_wakeup = 3389;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_shambler.qc:42
void ad_sham_stand1 ()
{
	QCPP_ENTERF(12452, 2);
	// void() ad_sham_stand1 =[ $stand1, ad_sham_stand2 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_sham_stand2);
	QCPP_CALL(545351, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:43
void ad_sham_stand2 ()
{
	QCPP_ENTERF(12453, 2);
	// void() ad_sham_stand2 =[ $stand2, ad_sham_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_sham_stand3);
	QCPP_CALL(545354, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:44
void ad_sham_stand3 ()
{
	QCPP_ENTERF(12454, 2);
	// void() ad_sham_stand3 =[ $stand3, ad_sham_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_sham_stand4);
	QCPP_CALL(545357, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:45
void ad_sham_stand4 ()
{
	QCPP_ENTERF(12455, 2);
	// void() ad_sham_stand4 =[ $stand4, ad_sham_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_sham_stand5);
	QCPP_CALL(545360, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:46
void ad_sham_stand5 ()
{
	QCPP_ENTERF(12456, 2);
	// void() ad_sham_stand5 =[ $stand5, ad_sham_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_sham_stand6);
	QCPP_CALL(545363, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:47
void ad_sham_stand6 ()
{
	QCPP_ENTERF(12457, 2);
	// void() ad_sham_stand6 =[ $stand6, ad_sham_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_sham_stand7);
	QCPP_CALL(545366, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:48
void ad_sham_stand7 ()
{
	QCPP_ENTERF(12458, 2);
	// void() ad_sham_stand7 =[ $stand7, ad_sham_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_sham_stand8);
	QCPP_CALL(545369, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:49
void ad_sham_stand8 ()
{
	QCPP_ENTERF(12459, 2);
	// void() ad_sham_stand8 =[ $stand8, ad_sham_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_sham_stand9);
	QCPP_CALL(545372, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:50
void ad_sham_stand9 ()
{
	QCPP_ENTERF(12460, 2);
	// void() ad_sham_stand9 =[ $stand9, ad_sham_stand10] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_sham_stand10);
	QCPP_CALL(545375, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:51
void ad_sham_stand10 ()
{
	QCPP_ENTERF(12461, 2);
	// void() ad_sham_stand10 =[ $stand10, ad_sham_stand11] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_sham_stand11);
	QCPP_CALL(545378, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:52
void ad_sham_stand11 ()
{
	QCPP_ENTERF(12462, 2);
	// void() ad_sham_stand11 =[ $stand11, ad_sham_stand12] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_sham_stand12);
	QCPP_CALL(545381, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:53
void ad_sham_stand12 ()
{
	QCPP_ENTERF(12463, 2);
	// void() ad_sham_stand12 =[ $stand12, ad_sham_stand13] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_sham_stand13);
	QCPP_CALL(545384, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:54
void ad_sham_stand13 ()
{
	QCPP_ENTERF(12464, 2);
	// void() ad_sham_stand13 =[ $stand13, ad_sham_stand14] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_sham_stand14);
	QCPP_CALL(545387, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:55
void ad_sham_stand14 ()
{
	QCPP_ENTERF(12465, 2);
	// void() ad_sham_stand14 =[ $stand14, ad_sham_stand15] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_sham_stand15);
	QCPP_CALL(545390, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:56
void ad_sham_stand15 ()
{
	QCPP_ENTERF(12466, 2);
	// void() ad_sham_stand15 =[ $stand15, ad_sham_stand16] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_sham_stand16);
	QCPP_CALL(545393, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:57
void ad_sham_stand16 ()
{
	QCPP_ENTERF(12467, 2);
	// void() ad_sham_stand16 =[ $stand16, ad_sham_stand17] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_sham_stand17);
	QCPP_CALL(545396, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:58
void ad_sham_stand17 ()
{
	QCPP_ENTERF(12468, 2);
	// void() ad_sham_stand17 =[ $stand17, ad_sham_stand1 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_sham_stand1);
	QCPP_CALL(545399, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:61
void ad_sham_walk1 ()
{
	QCPP_ENTERF(12469, 2);
	// void() ad_sham_walk1 =[ $walk1, ad_sham_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(10);};
	QCPP_STATE(17.0f, G->ad_sham_walk2);
	QCPP_CALL(545402, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(545404, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:62
void ad_sham_walk2 ()
{
	QCPP_ENTERF(12470, 3);
	// void() ad_sham_walk2 =[ $walk2, ad_sham_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(9);};
	QCPP_STATE(18.0f, G->ad_sham_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545408, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(545410, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:63
void ad_sham_walk3 ()
{
	QCPP_ENTERF(12471, 3);
	// void() ad_sham_walk3 =[ $walk3, ad_sham_walk4 ] {ad_ai_walk(9);};
	QCPP_STATE(19.0f, G->ad_sham_walk4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(545414, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:64
void ad_sham_walk4 ()
{
	QCPP_ENTERF(12472, 3);
	// void() ad_sham_walk4 =[ $walk4, ad_sham_walk5 ] {ad_ai_walk(5);};
	QCPP_STATE(20.0f, G->ad_sham_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545418, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:65
void ad_sham_walk5 ()
{
	QCPP_ENTERF(12473, 3);
	// void() ad_sham_walk5 =[ $walk5, ad_sham_walk6 ] {ad_ai_walk(6);};
	QCPP_STATE(21.0f, G->ad_sham_walk6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545422, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:66
void ad_sham_walk6 ()
{
	QCPP_ENTERF(12474, 3);
	// void() ad_sham_walk6 =[ $walk6, ad_sham_walk7 ] {ad_ai_walk(12);};
	QCPP_STATE(22.0f, G->ad_sham_walk7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(545426, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:67
void ad_sham_walk7 ()
{
	QCPP_ENTERF(12475, 3);
	// void() ad_sham_walk7 =[ $walk7, ad_sham_walk8 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(23.0f, G->ad_sham_walk8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545430, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(545432, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:68
void ad_sham_walk8 ()
{
	QCPP_ENTERF(12476, 3);
	// void() ad_sham_walk8 =[ $walk8, ad_sham_walk9 ] {ad_ai_walk(3);};
	QCPP_STATE(24.0f, G->ad_sham_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545436, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:69
void ad_sham_walk9 ()
{
	QCPP_ENTERF(12477, 3);
	// void() ad_sham_walk9 =[ $walk9, ad_sham_walk10] {ad_ai_walk(13);};
	QCPP_STATE(25.0f, G->ad_sham_walk10);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(545440, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:70
void ad_sham_walk10 ()
{
	QCPP_ENTERF(12478, 3);
	// void() ad_sham_walk10 =[ $walk10, ad_sham_walk11] {ad_ai_walk(9);};
	QCPP_STATE(26.0f, G->ad_sham_walk11);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(545444, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:71
void ad_sham_walk11 ()
{
	QCPP_ENTERF(12479, 3);
	// void() ad_sham_walk11 =[ $walk11, ad_sham_walk12] {ad_ai_walk(7);};
	QCPP_STATE(27.0f, G->ad_sham_walk12);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545448, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:72
void ad_sham_walk12 ()
{
	QCPP_ENTERF(12480, 3);
	// void() ad_sham_walk12 =[ $walk12, ad_sham_walk1 ] {ad_ai_walk(7);};
	QCPP_STATE(28.0f, G->ad_sham_walk1);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545452, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:75
void ad_sham_run1 ()
{
	QCPP_ENTERF(12481, 2);
	// void() ad_sham_run1 =[ $run1, ad_sham_run2 ] {
	QCPP_STATE(29.0f, G->ad_sham_run2);
	// ad_sham_reset_attachment();
	QCPP_CALL(545455, 0, qct::ad_sham_reset_attachment);
	// ad_monster_idle_sound();
	QCPP_CALL(545456, 0, qct::ad_monster_idle_sound);
	// ad_ai_run(20);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(545458, 1, qct::ad_ai_run);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:83
void ad_sham_run2 ()
{
	QCPP_ENTERF(12482, 3);
	// void() ad_sham_run2 =[ $run2, ad_sham_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	QCPP_STATE(30.0f, G->ad_sham_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545462, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(545464, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:84
void ad_sham_run3 ()
{
	QCPP_ENTERF(12483, 3);
	// void() ad_sham_run3 =[ $run3, ad_sham_run4 ] {ad_ai_run(20);};
	QCPP_STATE(31.0f, G->ad_sham_run4);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(545468, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:85
void ad_sham_run4 ()
{
	QCPP_ENTERF(12484, 3);
	// void() ad_sham_run4 =[ $run4, ad_sham_run5 ] {ad_ai_run(20);};
	QCPP_STATE(32.0f, G->ad_sham_run5);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(545472, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:86
void ad_sham_run5 ()
{
	QCPP_ENTERF(12485, 3);
	// void() ad_sham_run5 =[ $run5, ad_sham_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	QCPP_STATE(33.0f, G->ad_sham_run6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545476, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(545478, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:87
void ad_sham_run6 ()
{
	QCPP_ENTERF(12486, 3);
	// void() ad_sham_run6 =[ $run6, ad_sham_run1 ] {ad_ai_run(20);};
	QCPP_STATE(34.0f, G->ad_sham_run1);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(545482, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:99
void ad_sham_meleeattack (float ad_melee_attack, float ad_side)
{
	QCPP_ENTERF(12487, 2);
	float ad_ldmg, ad_dmg_multiplier;
	int t0;
	// if (!self.enemy) return;     // Something to fight?
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;    // Shambler alive?
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_damagebreakable(40);      // Damage any breakables
	qc::ad_ai_damagebreakable(40.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESHAM, ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE)) return;// Too far away // AD support: reach and melee arc 
	F(OFS_RETURN) = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI(qc::VR_MeleeBlow(F(OFS_RETURN), float(ad_side != 0.0f), G->cVR_OffHand));
	if (!t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_dmg_multiplier = 1;
	ad_dmg_multiplier = 1.0f;
	// if (ad_melee_attack == ad_SHAM_MSMASH) ad_ai_charge(0);  // Stationary attack
	if (ad_melee_attack == G->TRUE_)
	{
		qc::ad_ai_charge(0.0f);
		// else if (ad_melee_attack == ad_SHAM_MCLAW) ad_ai_charge(10); // Swing forward
	}
	else if (ad_melee_attack == G->VR_ATT_DAGGER_)
	{
		qc::ad_ai_charge(10.0f);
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
	// if (ad_melee_attack == ad_SHAM_MSMASH) {
	if (ad_melee_attack == G->TRUE_)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_meleehitsound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_meleehitsound)), 1.0f, G->TRUE_);
		// if (self.enemy.flags & ad_FL_MONSTER) ad_dmg_multiplier = ad_dmg_multiplier * 2;
		if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			ad_dmg_multiplier = ad_dmg_multiplier * 2.0f;
		}
		// ad_ldmg = (random() + random() + random()) * (40*ad_dmg_multiplier);
		t0 = QI(qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		ad_ldmg = QF(t0) * (40.0f * ad_dmg_multiplier);
		// if (ad_ldmg < 1) ad_ldmg = 1;
		if (ad_ldmg < 1.0f)
		{
			ad_ldmg = 1.0f;
		}
		// if (self.enemy.health < ad_ldmg) ad_ldmg = ad_ldmg*3;
		if (E(E(G->self)->enemy)->health < ad_ldmg)
		{
			ad_ldmg = ad_ldmg * 3.0f;
		}
		// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
		qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = QI(qc::ad_crandom() * 100.0f);
		qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), QF(t0));
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = QI(qc::ad_crandom() * 100.0f);
		qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), QF(t0));
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_melee_attack == ad_SHAM_MCLAW) {
	if (ad_melee_attack == G->VR_ATT_DAGGER_)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_meleehitsound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_meleehitsound)), 1.0f, G->TRUE_);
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
		// ad_SpawnMeatSpray (self, self.enemy, ad_side);
		qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), ad_side);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:148
void ad_sham_smash1 ()
{
	QCPP_ENTERF(12488, 7);
	// void() ad_sham_smash1     =[      $smash1,       ad_sham_smash2    ] {
	QCPP_STATE(35.0f, G->ad_sham_smash2);
	// sound (self, ad_CHAN_VOICE, "shambler/melee1.wav", 1, ad_ATTN_NORM); ad_ai_charge(2);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55601, "shambler/melee1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(545609, 5, qct::sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(545611, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:150
void ad_sham_smash2 ()
{
	QCPP_ENTERF(12489, 3);
	// void() ad_sham_smash2     =[      $smash2,       ad_sham_smash3    ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(6);};
	QCPP_STATE(36.0f, G->ad_sham_smash3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545615, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545617, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:151
void ad_sham_smash3 ()
{
	QCPP_ENTERF(12490, 3);
	// void() ad_sham_smash3     =[      $smash3,       ad_sham_smash4    ] {ad_ai_charge(6);};
	QCPP_STATE(37.0f, G->ad_sham_smash4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545621, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:152
void ad_sham_smash4 ()
{
	QCPP_ENTERF(12491, 3);
	// void() ad_sham_smash4     =[      $smash4,       ad_sham_smash5    ] {ad_ai_charge(5);};
	QCPP_STATE(38.0f, G->ad_sham_smash5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545625, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:153
void ad_sham_smash5 ()
{
	QCPP_ENTERF(12492, 3);
	// void() ad_sham_smash5     =[      $smash5,       ad_sham_smash6    ] {ad_ai_charge(4);};
	QCPP_STATE(39.0f, G->ad_sham_smash6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(545629, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:154
void ad_sham_smash6 ()
{
	QCPP_ENTERF(12493, 3);
	// void() ad_sham_smash6     =[      $smash6,       ad_sham_smash7    ] {ad_ai_charge(1);};
	QCPP_STATE(40.0f, G->ad_sham_smash7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(545633, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:155
void ad_sham_smash7 ()
{
	QCPP_ENTERF(12494, 3);
	// void() ad_sham_smash7     =[      $smash7,       ad_sham_smash8    ] {ad_ai_charge(0);};
	QCPP_STATE(41.0f, G->ad_sham_smash8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(545637, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:156
void ad_sham_smash8 ()
{
	QCPP_ENTERF(12495, 3);
	// void() ad_sham_smash8     =[      $smash8,       ad_sham_smash9    ] {ad_ai_charge(0);};
	QCPP_STATE(42.0f, G->ad_sham_smash9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(545641, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:157
void ad_sham_smash9 ()
{
	QCPP_ENTERF(12496, 3);
	// void() ad_sham_smash9     =[      $smash9,       ad_sham_smash10   ] {ad_ai_charge(0);};
	QCPP_STATE(43.0f, G->ad_sham_smash10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(545645, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:158
void ad_sham_smash10 ()
{
	QCPP_ENTERF(12497, 4);
	// void() ad_sham_smash10    =[      $smash10,      ad_sham_smash11   ] {ad_sham_meleeattack(ad_SHAM_MSMASH,0);};
	QCPP_STATE(44.0f, G->ad_sham_smash11);
	F(OFS_PARM0) = G->TRUE_;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(545650, 2, qct::ad_sham_meleeattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:159
void ad_sham_smash11 ()
{
	QCPP_ENTERF(12498, 3);
	// void() ad_sham_smash11    =[      $smash11,      ad_sham_smash12   ] {ad_ai_charge(5);};
	QCPP_STATE(45.0f, G->ad_sham_smash12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545654, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:160
void ad_sham_smash12 ()
{
	QCPP_ENTERF(12499, 3);
	// void() ad_sham_smash12    =[      $smash12,      ad_sham_run1    ] {ad_ai_charge(4);};
	QCPP_STATE(46.0f, G->ad_sham_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(545658, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:163
void ad_sham_swingl1 ()
{
	QCPP_ENTERF(12500, 7);
	// void() ad_sham_swingl1 =[      $swingl1,      ad_sham_swingl2   ] {
	QCPP_STATE(56.0f, G->ad_sham_swingl2);
	// sound (self, ad_CHAN_VOICE, "shambler/melee2.wav", 1, ad_ATTN_NORM); ad_ai_charge(5);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55602, "shambler/melee2.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(545666, 5, qct::sound);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545668, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:165
void ad_sham_swingl2 ()
{
	QCPP_ENTERF(12501, 3);
	// void() ad_sham_swingl2 =[      $swingl2,      ad_sham_swingl3   ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3);};
	QCPP_STATE(57.0f, G->ad_sham_swingl3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545672, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545674, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:166
void ad_sham_swingl3 ()
{
	QCPP_ENTERF(12502, 3);
	// void() ad_sham_swingl3 =[      $swingl3,      ad_sham_swingl4   ] {ad_ai_charge(7);};
	QCPP_STATE(58.0f, G->ad_sham_swingl4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545678, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:167
void ad_sham_swingl4 ()
{
	QCPP_ENTERF(12503, 3);
	// void() ad_sham_swingl4 =[      $swingl4,      ad_sham_swingl5   ] {ad_ai_charge(3);};
	QCPP_STATE(59.0f, G->ad_sham_swingl5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545682, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:168
void ad_sham_swingl5 ()
{
	QCPP_ENTERF(12504, 3);
	// void() ad_sham_swingl5 =[      $swingl5,      ad_sham_swingl6   ] {ad_ai_charge(7);};
	QCPP_STATE(60.0f, G->ad_sham_swingl6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545686, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:169
void ad_sham_swingl6 ()
{
	QCPP_ENTERF(12505, 3);
	// void() ad_sham_swingl6 =[      $swingl6,      ad_sham_swingl7   ] {ad_ai_charge(9);};
	QCPP_STATE(61.0f, G->ad_sham_swingl7);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(545690, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:170
void ad_sham_swingl7 ()
{
	QCPP_ENTERF(12506, 3);
	// void() ad_sham_swingl7 =[      $swingl7,      ad_sham_swingl8   ] {ad_ai_charge(5); ad_sham_meleeattack(ad_SHAM_MCLAW,250);};
	QCPP_STATE(62.0f, G->ad_sham_swingl8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(545694, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = 250.0f;
	QCPP_CALL(545697, 2, qct::ad_sham_meleeattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:171
void ad_sham_swingl8 ()
{
	QCPP_ENTERF(12507, 3);
	// void() ad_sham_swingl8 =[      $swingl8,      ad_sham_swingl9   ] {ad_ai_charge(4);};
	QCPP_STATE(63.0f, G->ad_sham_swingl9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(545701, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:172
void ad_sham_swingl9 ()
{
	QCPP_ENTERF(12508, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// void() ad_sham_swingl9 =[      $swingl9,      ad_sham_run1  ] { ad_ai_charge(8);
	QCPP_STATE(64.0f, G->ad_sham_run1);
	qc::ad_ai_charge(8.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESHAM, ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// if (self.enemy && self.enemy.health > 1) {
		t0 = QF(E(G->self)->enemy);
		if (QI(t0))
		{
			t1 = QI(E(E(G->self)->enemy)->health > 1.0f);
		}
		if (t0 && QF(t1))
		{
			// if (self.enemy.ad_classgroup == ad_CG_ZOMBIE) self.think = ad_sham_smash1;
			if (E(E(G->self)->enemy)->ad_classgroup == G->ad_CG_ZOMBIE)
			{
				QSETI(G->self, fld::think, 545722, G->ad_sham_smash1);
				// };
				QCPP_LEAVE(); return;
			}
			// else self.think = ad_sham_swingr1;
			QSETI(G->self, fld::think, 545725, G->ad_sham_swingr1);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:183
void ad_sham_swingr1 ()
{
	QCPP_ENTERF(12509, 7);
	// void() ad_sham_swingr1 =[      $swingr1,      ad_sham_swingr2   ] {
	QCPP_STATE(47.0f, G->ad_sham_swingr2);
	// sound (self, ad_CHAN_VOICE, "shambler/melee1.wav", 1, ad_ATTN_NORM); ad_ai_charge(1);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55601, "shambler/melee1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(545734, 5, qct::sound);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(545736, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:185
void ad_sham_swingr2 ()
{
	QCPP_ENTERF(12510, 3);
	// void() ad_sham_swingr2 =[      $swingr2,      ad_sham_swingr3   ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(8);};
	QCPP_STATE(48.0f, G->ad_sham_swingr3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(545740, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(545742, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:186
void ad_sham_swingr3 ()
{
	QCPP_ENTERF(12511, 3);
	// void() ad_sham_swingr3 =[      $swingr3,      ad_sham_swingr4   ] {ad_ai_charge(14);};
	QCPP_STATE(49.0f, G->ad_sham_swingr4);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(545746, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:187
void ad_sham_swingr4 ()
{
	QCPP_ENTERF(12512, 3);
	// void() ad_sham_swingr4 =[      $swingr4,      ad_sham_swingr5   ] {ad_ai_charge(7);};
	QCPP_STATE(50.0f, G->ad_sham_swingr5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(545750, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:188
void ad_sham_swingr5 ()
{
	QCPP_ENTERF(12513, 3);
	// void() ad_sham_swingr5 =[      $swingr5,      ad_sham_swingr6   ] {ad_ai_charge(3);};
	QCPP_STATE(51.0f, G->ad_sham_swingr6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545754, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:189
void ad_sham_swingr6 ()
{
	QCPP_ENTERF(12514, 3);
	// void() ad_sham_swingr6 =[      $swingr6,      ad_sham_swingr7   ] {ad_ai_charge(6);};
	QCPP_STATE(52.0f, G->ad_sham_swingr7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545758, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:190
void ad_sham_swingr7 ()
{
	QCPP_ENTERF(12515, 3);
	// void() ad_sham_swingr7 =[      $swingr7,      ad_sham_swingr8   ] {ad_ai_charge(6); ad_sham_meleeattack(ad_SHAM_MCLAW,-250);};
	QCPP_STATE(53.0f, G->ad_sham_swingr8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(545762, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = -250.0f;
	QCPP_CALL(545765, 2, qct::ad_sham_meleeattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:191
void ad_sham_swingr8 ()
{
	QCPP_ENTERF(12516, 3);
	// void() ad_sham_swingr8 =[      $swingr8,      ad_sham_swingr9   ] {ad_ai_charge(3);};
	QCPP_STATE(54.0f, G->ad_sham_swingr9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(545769, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:192
void ad_sham_swingr9 ()
{
	QCPP_ENTERF(12517, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// void() ad_sham_swingr9 =[      $swingr9,      ad_sham_run1  ] { ad_ai_charge(10);
	QCPP_STATE(55.0f, G->ad_sham_run1);
	qc::ad_ai_charge(10.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESHAM, ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// if (self.enemy && self.enemy.health > 1) {
		t0 = QF(E(G->self)->enemy);
		if (QI(t0))
		{
			t1 = QI(E(E(G->self)->enemy)->health > 1.0f);
		}
		if (t0 && QF(t1))
		{
			// if (self.enemy.ad_classgroup == ad_CG_ZOMBIE) self.think = ad_sham_smash1;
			if (E(E(G->self)->enemy)->ad_classgroup == G->ad_CG_ZOMBIE)
			{
				QSETI(G->self, fld::think, 545790, G->ad_sham_smash1);
				// };
				QCPP_LEAVE(); return;
			}
			// else self.think = ad_sham_swingl1;
			QSETI(G->self, fld::think, 545793, G->ad_sham_swingl1);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:204
void ad_sham_melee ()
{
	QCPP_ENTERF(12518, 1);
	float t1;
	int t0;
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment();
	// if (self.enemy.flags & ad_FL_MONSTER && self.enemy.health < 40) ad_sham_smash1 ();
	t0 = QI((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(G->self)->enemy)->health < 40.0f;
	}
	if (QF(t0) && t1)
	{
		qc::ad_sham_smash1();
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_meleeattack = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::ad_meleeattack, 545810, F(OFS_RETURN));
	// if (self.ad_meleeattack > 0.6 || self.health == self.max_health) ad_sham_smash1 ();
	t0 = QI(E(G->self)->ad_meleeattack > 0.600000024f);
	if (!t0)
	{
		t1 = E(G->self)->health == E(G->self)->max_health;
	}
	if (QF(t0) || t1)
	{
		qc::ad_sham_smash1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_meleeattack > 0.3) ad_sham_swingr1 ();
	if (E(G->self)->ad_meleeattack > 0.300000012f)
	{
		qc::ad_sham_swingr1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_sham_swingl1 ();
	qc::ad_sham_swingl1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:222
void ad_sham_create_attachment ()
{
	QCPP_ENTERF(12519, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 545832, I(OFS_RETURN));
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 545835, G->VR_WZ_REACH_);
		// self.ad_attachment.alpha = 0.85;
		QSETF(E(G->self)->ad_attachment, fld::alpha, 545838, 0.850000024f);
		// self.ad_attachment.state = ad_FALSE;
		QSETF(E(G->self)->ad_attachment, fld::state, 545841, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:235
void ad_sham_reset_attachment ()
{
	QCPP_ENTERF(12520, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// if (self.ad_attachment.state) {
		if (E(E(G->self)->ad_attachment)->state != 0.0f)
		{
			// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
			QSETF(E(G->self)->ad_attachment, fld::movetype, 545851, 0.0f);
			// self.ad_attachment.solid = ad_SOLID_NOT;
			QSETF(E(G->self)->ad_attachment, fld::solid, 545854, 0.0f);
			// self.ad_attachment.frame = 0;
			QSETF(E(G->self)->ad_attachment, fld::frame, 545857, 0.0f);
			// self.ad_attachment.skin = 0;
			QSETF(E(G->self)->ad_attachment, fld::skin, 545860, 0.0f);
			// setmodel(self.ad_attachment, "");
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
			// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// setorigin(self.ad_attachment, self.origin);
			QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
			// self.ad_attachment.angles = self.angles;
			QSETV3(E(G->self)->ad_attachment, fld::angles, 545874, E(G->self)->angles);
			// self.ad_attachment.state = ad_FALSE;
			QSETF(E(G->self)->ad_attachment, fld::state, 545877, 0.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:255
void ad_sham_setup_attachment ()
{
	QCPP_ENTERF(12521, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 545883, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 545886, 0.0f);
		// setmodel(self.ad_attachment, ad_MODEL_PROJ_SHAMLIT);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_PROJ_SHAMLIT);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.state = ad_TRUE;
		QSETF(E(G->self)->ad_attachment, fld::state, 545896, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:267
void ad_sham_remove_attachment ()
{
	QCPP_ENTERF(12522, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.state = ad_FALSE;
		QSETF(E(G->self)->ad_attachment, fld::state, 545902, 0.0f);
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 545905, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 545909, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:279
void ad_sham_lightning ()
{
	QCPP_ENTERF(12523, 3);
	float t3;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_sham_lightning, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t3 = qc::VR_AimCone_Wait(G->ad_sham_lightning, G->TRUE_) != 0.0f;
	if (QI(t3))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face ();
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 545925, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_dir = self.enemy.origin + '0 0 16' - ad_org;
	ad_dir = (E(E(G->self)->enemy)->origin + glm::vec3(0.0f, 0.0f, 16.0f)) - ad_org;
	// ad_dir = normalize (ad_dir);
	ad_dir = qbi::normalize(ad_dir);
	// if (self.ad_attack_sniper == ad_TRUE)
	if (E(G->self)->ad_attack_sniper == G->TRUE_)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->cVR_OffHand);
		QSETF(G->self, fld::ad_enemydist, 545947, F(OFS_RETURN));
		// else self.ad_enemydist = ad_MONAI_SHAMRANGE;
	}
	else
	{
		QSETF(G->self, fld::ad_enemydist, 545950, G->VR_TRAILER_CLEAN_RADIUS_);
		// traceline (ad_org, self.origin + ad_dir*self.ad_enemydist, ad_TRUE, self);
	}
	QBUILTIN(qb::traceline, ad_org, E(G->self)->origin + (ad_dir * E(G->self)->ad_enemydist), G->TRUE_, G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING1);
	qc::WriteByte(G->cVR_OffHand, G->AID_LAVA_NAILS_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, G->self);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	qc::WriteCoord(G->cVR_OffHand, ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord(G->cVR_OffHand, ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord(G->cVR_OffHand, ad_org.z);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
	qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.x);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
	qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.y);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
	qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.z);
	// if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE)) {
	t3 = qc::ad_ai_foundbreakable(G->self, G->trace_ent, G->cVR_OffHand) != 0.0f;
	if (QI(t3))
	{
		// ad_T_Damage (trace_ent, self, self, 80, ad_DAMARMOR);
		qc::ad_T_Damage(G->trace_ent, G->self, G->self, 80.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_LightningDamage (ad_org, trace_endpos, self, 10);
	qc::ad_LightningDamage(ad_org, G->trace_endpos, G->self, 10.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:321
void ad_CastLightning ()
{
	QCPP_ENTERF(12524, 1);
	// void() ad_CastLightning = { ad_sham_lightning(); };
	QCPP_CALL(546010, 0, qct::ad_sham_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:325
void ad_sham_casting (glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_litframe)
{
	QCPP_ENTERF(12525, 3);
	float ad_litpoint, t0;
	int t1;
	glm::vec3 ad_dir, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_attachment) ad_sham_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_sham_create_attachment();
	}
	// if (ad_litframe == 0) ad_sham_setup_attachment();
	if (ad_litframe == 0.0f)
	{
		qc::ad_sham_setup_attachment();
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 546025, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 546032, E(G->self)->angles);
	// self.ad_attachment.frame = ad_litframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 546035, ad_litframe);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.pos1 = self.origin + ad_attack_vector(ad_leftofs);
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(ad_leftofs);
	QSETV3(G->self, fld::pos1, 546043, v0);
	// self.pos2 = self.origin + ad_attack_vector(ad_rightofs);
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(ad_rightofs);
	QSETV3(G->self, fld::pos2, 546049, v0);
	// ad_dir = normalize(self.pos2 - self.pos1);
	ad_dir = qbi::normalize(E(G->self)->pos2 - E(G->self)->pos1);
	// ad_litpoint = vlen(self.pos2 - self.pos1) * random();
	t0 = qbi::vlen(E(G->self)->pos2 - E(G->self)->pos1);
	ad_litpoint = t0 * qbi::random();
	// self.ad_pos3 = self.pos1 + (ad_dir*ad_litpoint);
	QSETV3(G->self, fld::ad_pos3, 546066, E(G->self)->pos1 + (ad_dir * ad_litpoint));
	// ad_particle_explode(self.ad_pos3, 5+random()*5, 0.2+random(), ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_SKULLUP);
	t0 = qbi::random() * 5.0f;
	t0 = 5.0f + t0;
	t1 = QI(0.200000003f + qbi::random());
	qc::ad_particle_explode(E(G->self)->ad_pos3, t0, QF(t1), G->FL_CLIENT_, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:359
void ad_sham_magic1 ()
{
	QCPP_ENTERF(12526, 2);
	// void() ad_sham_magic1 =[ $magic1, ad_sham_magic2 ] {ad_ai_face();ad_sham_reset_attachment();
	QCPP_STATE(65.0f, G->ad_sham_magic2);
	QCPP_CALL(546081, 0, qct::ad_ai_face);
	QCPP_CALL(546082, 0, qct::ad_sham_reset_attachment);
	// sound (self, ad_CHAN_WEAPON, "shambler/sattck1.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55596, "shambler/sattck1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(546088, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:361
void ad_sham_magic2 ()
{
	QCPP_ENTERF(12527, 5);
	// void() ad_sham_magic2 =[ $magic2, ad_sham_magic3 ] {
	QCPP_STATE(66.0f, G->ad_sham_magic3);
	// ad_sham_casting('0 43 61','16 -4 75',0);};
	QSETV(OFS_PARM0, glm::vec3(0.0f, 43.0f, 61.0f));
	QSETV(OFS_PARM1, glm::vec3(16.0f, -4.0f, 75.0f));
	F(OFS_PARM2) = 0.0f;
	QCPP_CALL(546094, 3, qct::ad_sham_casting);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:363
void ad_sham_magic3 ()
{
	QCPP_ENTERF(12528, 2);
	// void() ad_sham_magic3 =[ $magic3, ad_sham_magic3b ] {ad_ai_face();
	QCPP_STATE(67.0f, G->ad_sham_magic3b);
	QCPP_CALL(546097, 0, qct::ad_ai_face);
	// ad_sham_casting('-16 42 69','7 0 80',1);};
	QSETV(OFS_PARM0, glm::vec3(-16.0f, 42.0f, 69.0f));
	QSETV(OFS_PARM1, glm::vec3(7.0f, 0.0f, 80.0f));
	F(OFS_PARM2) = 1.0f;
	QCPP_CALL(546101, 3, qct::ad_sham_casting);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:365
void ad_sham_magic3b ()
{
	QCPP_ENTERF(12529, 2);
	// void() ad_sham_magic3b =[ $magic3, ad_sham_magic4 ] {ad_ai_face();
	QCPP_STATE(67.0f, G->ad_sham_magic4);
	QCPP_CALL(546104, 0, qct::ad_ai_face);
	// ad_sham_casting('-14 38 68','8 6 78',2);};
	QSETV(OFS_PARM0, glm::vec3(-14.0f, 38.0f, 68.0f));
	QSETV(OFS_PARM1, glm::vec3(8.0f, 6.0f, 78.0f));
	F(OFS_PARM2) = 2.0f;
	QCPP_CALL(546108, 3, qct::ad_sham_casting);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:367
void ad_sham_magic4 ()
{
	QCPP_ENTERF(12530, 3);
	// void() ad_sham_magic4 =[ $magic4, ad_sham_magic5 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(68.0f, G->ad_sham_magic5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546112, 1, qct::ad_monster_footstep);
	// ad_sham_casting('-22 35 75','6 3 80',3);};
	QSETV(OFS_PARM0, glm::vec3(-22.0f, 35.0f, 75.0f));
	QSETV(OFS_PARM1, glm::vec3(6.0f, 3.0f, 80.0f));
	F(OFS_PARM2) = 3.0f;
	QCPP_CALL(546116, 3, qct::ad_sham_casting);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:369
void ad_sham_magic5 ()
{
	QCPP_ENTERF(12531, 5);
	// void() ad_sham_magic5 =[ $magic5, ad_sham_magic6 ] {
	QCPP_STATE(69.0f, G->ad_sham_magic6);
	// ad_sham_casting('-3 26 88','19 -9 81',4);};
	QSETV(OFS_PARM0, glm::vec3(-3.0f, 26.0f, 88.0f));
	QSETV(OFS_PARM1, glm::vec3(19.0f, -9.0f, 81.0f));
	F(OFS_PARM2) = 4.0f;
	QCPP_CALL(546122, 3, qct::ad_sham_casting);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:371
void ad_sham_magic6 ()
{
	QCPP_ENTERF(12532, 2);
	// void() ad_sham_magic6 =[ $magic6, ad_sham_magic9 ] {ad_sham_lightning();
	QCPP_STATE(70.0f, G->ad_sham_magic9);
	QCPP_CALL(546125, 0, qct::ad_sham_lightning);
	// sound (self, ad_CHAN_WEAPON, "shambler/sboom.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55597, "shambler/sboom.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(546131, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:373
void ad_sham_magic9 ()
{
	QCPP_ENTERF(12533, 2);
	// void() ad_sham_magic9 =[ $magic9, ad_sham_magic10 ] {ad_sham_lightning();};
	QCPP_STATE(73.0f, G->ad_sham_magic10);
	QCPP_CALL(546134, 0, qct::ad_sham_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:374
void ad_sham_magic10 ()
{
	QCPP_ENTERF(12534, 2);
	// void() ad_sham_magic10=[ $magic10,ad_sham_magic11 ] {ad_sham_lightning();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(74.0f, G->ad_sham_magic11);
	QCPP_CALL(546137, 0, qct::ad_sham_lightning);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546139, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:375
void ad_sham_magic11 ()
{
	QCPP_ENTERF(12535, 3);
	// void() ad_sham_magic11=[ $magic11,ad_sham_magic12 ] {
	QCPP_STATE(75.0f, G->ad_sham_magic12);
	// if (ad_skill == ad_SKILL_NIGHTMARE) ad_sham_lightning();};
	if (G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_sham_lightning();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:377
void ad_sham_magic12 ()
{
	QCPP_ENTERF(12536, 2);
	// void() ad_sham_magic12 =[ $magic12, ad_sham_run1] {};
	QCPP_STATE(76.0f, G->ad_sham_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:380
void ad_sham_pain1 ()
{
	QCPP_ENTERF(12537, 2);
	// void() ad_sham_pain1 =[$pain1, ad_sham_pain2] {};
	QCPP_STATE(77.0f, G->ad_sham_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:381
void ad_sham_pain2 ()
{
	QCPP_ENTERF(12538, 2);
	// void() ad_sham_pain2 =[$pain2, ad_sham_pain3] {};
	QCPP_STATE(78.0f, G->ad_sham_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:382
void ad_sham_pain3 ()
{
	QCPP_ENTERF(12539, 2);
	// void() ad_sham_pain3 =[$pain3, ad_sham_pain4] {};
	QCPP_STATE(79.0f, G->ad_sham_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:383
void ad_sham_pain4 ()
{
	QCPP_ENTERF(12540, 2);
	// void() ad_sham_pain4 =[$pain4, ad_sham_pain5] {};
	QCPP_STATE(80.0f, G->ad_sham_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:384
void ad_sham_pain5 ()
{
	QCPP_ENTERF(12541, 2);
	// void() ad_sham_pain5 =[$pain5, ad_sham_pain6] {};
	QCPP_STATE(81.0f, G->ad_sham_pain6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:385
void ad_sham_pain6 ()
{
	QCPP_ENTERF(12542, 2);
	// void() ad_sham_pain6 =[$pain6, ad_sham_run1] {};
	QCPP_STATE(82.0f, G->ad_sham_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:389
void ad_sham_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(12543, 1);
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_sham_pain1 ();
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			qc::ad_sham_pain1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.6;
			QSETF(G->self, fld::ad_pain_finished, 546182, G->time + 0.600000024f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 546184, 0.0f);
			// ad_sham_pain1 ();
			qc::ad_sham_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:410
void ad_sham_death1 ()
{
	QCPP_ENTERF(12544, 2);
	// void() ad_sham_death1  =[ $death1,  ad_sham_death2  ] {};
	QCPP_STATE(83.0f, G->ad_sham_death2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:411
void ad_sham_death2 ()
{
	QCPP_ENTERF(12545, 2);
	// void() ad_sham_death2  =[ $death2,  ad_sham_death3  ] {ad_monster_check_gib();};
	QCPP_STATE(84.0f, G->ad_sham_death3);
	QCPP_CALL(546191, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:412
void ad_sham_death3 ()
{
	QCPP_ENTERF(12546, 2);
	// void() ad_sham_death3  =[ $death3,  ad_sham_death4  ] {ad_monster_check_gib();
	QCPP_STATE(85.0f, G->ad_sham_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 546195, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:414
void ad_sham_death4 ()
{
	QCPP_ENTERF(12547, 2);
	// void() ad_sham_death4  =[ $death4,  ad_sham_death5  ] {};
	QCPP_STATE(86.0f, G->ad_sham_death5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:415
void ad_sham_death5 ()
{
	QCPP_ENTERF(12548, 2);
	// void() ad_sham_death5  =[ $death5,  ad_sham_death6  ] {};
	QCPP_STATE(87.0f, G->ad_sham_death6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:416
void ad_sham_death6 ()
{
	QCPP_ENTERF(12549, 2);
	// void() ad_sham_death6  =[ $death6,  ad_sham_death7  ] {};
	QCPP_STATE(88.0f, G->ad_sham_death7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:417
void ad_sham_death7 ()
{
	QCPP_ENTERF(12550, 2);
	// void() ad_sham_death7  =[ $death7,  ad_sham_death8  ] {};
	QCPP_STATE(89.0f, G->ad_sham_death8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:418
void ad_sham_death8 ()
{
	QCPP_ENTERF(12551, 2);
	// void() ad_sham_death8  =[ $death8,  ad_sham_death9  ] {};
	QCPP_STATE(90.0f, G->ad_sham_death9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:419
void ad_sham_death9 ()
{
	QCPP_ENTERF(12552, 2);
	// void() ad_sham_death9  =[ $death9,  ad_sham_death10 ] {};
	QCPP_STATE(91.0f, G->ad_sham_death10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:420
void ad_sham_death10 ()
{
	QCPP_ENTERF(12553, 2);
	// void() ad_sham_death10 =[ $death10, ad_sham_death11 ] {ad_monster_death_postcheck();};
	QCPP_STATE(92.0f, G->ad_sham_death11);
	QCPP_CALL(546211, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:421
void ad_sham_death11 ()
{
	QCPP_ENTERF(12554, 2);
	// void() ad_sham_death11 =[ $death11, ad_sham_death11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(93.0f, G->ad_sham_death11);
	QCPP_CALL(546214, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:425
void ad_sham_die ()
{
	QCPP_ENTERF(12555, 1);
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment();
	// ad_sham_remove_attachment();
	qc::ad_sham_remove_attachment();
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "shambler/sdeath.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55598, "shambler/sdeath.wav"), 1.0f, G->TRUE_);
		// ad_sham_death1 ();
		qc::ad_sham_death1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:461
void ad_sham_wakeup1 ()
{
	QCPP_ENTERF(12556, 7);
	// void() ad_sham_wakeup1 =[ $smash7,  ad_sham_wakeup2 ] {
	QCPP_STATE(41.0f, G->ad_sham_wakeup2);
	// sound (self, ad_CHAN_VOICE, "shambler/melee1.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55601, "shambler/melee1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(546235, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:463
void ad_sham_wakeup2 ()
{
	QCPP_ENTERF(12557, 2);
	// void() ad_sham_wakeup2 =[ $smash9,  ad_sham_wakeup3 ] {};
	QCPP_STATE(43.0f, G->ad_sham_wakeup3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:464
void ad_sham_wakeup3 ()
{
	QCPP_ENTERF(12558, 2);
	// void() ad_sham_wakeup3 =[ $smash10, ad_sham_wakeup4 ] {};
	QCPP_STATE(44.0f, G->ad_sham_wakeup4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:465
void ad_sham_wakeup4 ()
{
	QCPP_ENTERF(12559, 2);
	// void() ad_sham_wakeup4 =[ $smash11, ad_sham_wakeup5 ] {};
	QCPP_STATE(45.0f, G->ad_sham_wakeup5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:466
void ad_sham_wakeup5 ()
{
	QCPP_ENTERF(12560, 2);
	// void() ad_sham_wakeup5 =[ $smash12, ad_sham_run1 ] {};
	QCPP_STATE(46.0f, G->ad_sham_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shambler.qc:472
void ad_monster_shambler ()
{
	QCPP_ENTERF(12561, 1);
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
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// self.mdl = "progs/mon_shambler.mdl";
		QSETI(G->self, fld::mdl, 546256, QSTR(68832, "progs/mon_shambler.mdl"));
		// self.ad_headmdl = "progs/h_shambler.mdl";  // Large head
		QSETI(G->self, fld::ad_headmdl, 546258, QSTR(68833, "progs/h_shambler.mdl"));
		// self.ad_gib1mdl = "progs/gib_blclaw1.mdl";  // Left claw
		QSETI(G->self, fld::ad_gib1mdl, 546260, QSTR(68834, "progs/gib_blclaw1.mdl"));
		// self.ad_gib2mdl = "progs/gib_blclaw2.mdl";  // Right claw
		QSETI(G->self, fld::ad_gib2mdl, 546262, QSTR(68835, "progs/gib_blclaw2.mdl"));
		// self.ad_gib3mdl = "progs/gib_blfoot1.mdl";  // foot
		QSETI(G->self, fld::ad_gib3mdl, 546264, QSTR(68836, "progs/gib_blfoot1.mdl"));
		// self.ad_gib4mdl = "progs/gib_blfoot2.mdl";  // foot
		QSETI(G->self, fld::ad_gib4mdl, 546266, QSTR(68837, "progs/gib_blfoot2.mdl"));
		// else {
		// self.mdl = "progs/mon_shambler.mdl";
	}
	else
	{
		QSETI(G->self, fld::mdl, 546269, QSTR(68832, "progs/mon_shambler.mdl"));
		// self.ad_headmdl = "progs/h_shambler.mdl";  // Large head
		QSETI(G->self, fld::ad_headmdl, 546271, QSTR(68833, "progs/h_shambler.mdl"));
		// self.ad_gib1mdl = "progs/gib_shclaw1.mdl";  // Left claw
		QSETI(G->self, fld::ad_gib1mdl, 546273, QSTR(68838, "progs/gib_shclaw1.mdl"));
		// self.ad_gib2mdl = "progs/gib_shclaw2.mdl";  // Right claw
		QSETI(G->self, fld::ad_gib2mdl, 546275, QSTR(68839, "progs/gib_shclaw2.mdl"));
		// self.ad_gib3mdl = "progs/gib_shfoot1.mdl";  // foot
		QSETI(G->self, fld::ad_gib3mdl, 546277, QSTR(68840, "progs/gib_shfoot1.mdl"));
		// self.ad_gib4mdl = "progs/gib_shfoot2.mdl";  // foot
		QSETI(G->self, fld::ad_gib4mdl, 546279, QSTR(68841, "progs/gib_shfoot2.mdl"));
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_SHAMLIT);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHAMLIT);
	// precache_model ("progs/s_light.mdl");
	QBUILTIN(qb::precache_model, QSTR(55594, "progs/s_light.mdl"));
	// precache_model ("progs/bolt.mdl");
	QBUILTIN(qb::precache_model, QSTR(55595, "progs/bolt.mdl"));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (self.ad_gib4mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib4mdl));
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 546300, F(OFS_RETURN));
	// if (self.lip < 0.25) self.ad_gib1mdl = self.ad_gib4mdl;
	if (E(G->self)->lip < 0.25f)
	{
		QSETI(G->self, fld::ad_gib1mdl, 546306, E(G->self)->ad_gib4mdl);
		// else if (self.lip < 0.5) self.ad_gib2mdl = self.ad_gib4mdl;
	}
	else if (E(G->self)->lip < 0.5f)
	{
		QSETI(G->self, fld::ad_gib2mdl, 546313, E(G->self)->ad_gib4mdl);
		// else if (self.lip < 0.75) self.ad_gib3mdl = self.ad_gib4mdl;
	}
	else if (E(G->self)->lip < 0.75f)
	{
		QSETI(G->self, fld::ad_gib3mdl, 546320, E(G->self)->ad_gib4mdl);
	}
	// self.ad_idle_sound = "shambler/sidle.wav";
	QSETI(G->self, fld::ad_idle_sound, 546322, QSTR(55600, "shambler/sidle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("shambler/sdeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55598, "shambler/sdeath.wav"));
	// self.ad_pain_sound = "shambler/shurt2.wav";
	QSETI(G->self, fld::ad_pain_sound, 546328, QSTR(55599, "shambler/shurt2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound ("shambler/sattck1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55596, "shambler/sattck1.wav"));
	// precache_sound ("shambler/sboom.wav");
	QBUILTIN(qb::precache_sound, QSTR(55597, "shambler/sboom.wav"));
	// precache_sound ("shambler/melee1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55601, "shambler/melee1.wav"));
	// precache_sound ("shambler/melee2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55602, "shambler/melee2.wav"));
	// self.ad_meleehitsound = "shambler/smack.wav";
	QSETI(G->self, fld::ad_meleehitsound, 546340, QSTR(55603, "shambler/smack.wav"));
	// precache_sound (self.ad_meleehitsound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_meleehitsound));
	// self.ad_sight_sound = "shambler/ssight.wav";
	QSETI(G->self, fld::ad_sight_sound, 546344, QSTR(53631, "shambler/ssight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 546352, G->MOVETYPE_BOUNCE_);
		// self.ad_exactskin = 1;    // New green skin
		QSETF(G->self, fld::ad_exactskin, 546354, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 546356, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 546358, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_MASSIVE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 546363, G->MOVETYPE_BOUNCE_);
	}
	// if (self.health < 1) self.health = ad_HP_MONSHAMBLER;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 546368, G->VR_TRAILER_CLEAN_RADIUS_);
	}
	// self.ad_gibhealth = -60;
	QSETF(G->self, fld::ad_gibhealth, 546370, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // In one peice
	QSETF(G->self, fld::ad_gibbed, 546372, 0.0f);
	// self.ad_pain_flinch = 400;    // Really low chance of pain
	QSETF(G->self, fld::ad_pain_flinch, 546374, 400.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 546376, G->TRUE_);
	// self.ad_pain_timeout = 2;    // Long pause on pain
	QSETF(G->self, fld::ad_pain_timeout, 546378, 2.0f);
	// self.ad_steptype = ad_FS_TYPELARGE;  // Large stomping feet
	QSETF(G->self, fld::ad_steptype, 546380, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_blockudeath = ad_TRUE;   // No player gib sound
	QSETF(G->self, fld::ad_blockudeath, 546382, G->TRUE_);
	// self.ad_attack_offset = '0 0 40';  // Between hands
	QSETV3(G->self, fld::ad_attack_offset, 546384, glm::vec3(0.0f, 0.0f, 40.0f));
	// self.ad_deathstring = " was smashed by a Shambler\n";
	QSETI(G->self, fld::ad_deathstring, 546386, QSTR(56601, " was smashed by a Shambler\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 546388, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 546390, 0.0f);
	// self.ad_resist_rockets = 0.5; self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_rockets, 546392, 0.5f);
	QSETF(G->self, fld::ad_resist_cells, 546394, 0.0f);
	// self.ad_th_checkattack = ad_ShamCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 546396, G->ad_ShamCheckAttack);
	// self.ad_th_stand = ad_sham_stand1;
	QSETI(G->self, fld::ad_th_stand, 546398, G->ad_sham_stand1);
	// self.ad_th_walk = ad_sham_walk1;
	QSETI(G->self, fld::ad_th_walk, 546400, G->ad_sham_walk1);
	// self.ad_th_run = ad_sham_run1;
	QSETI(G->self, fld::ad_th_run, 546402, G->ad_sham_run1);
	// self.ad_th_die = ad_sham_die;
	QSETI(G->self, fld::ad_th_die, 546404, G->ad_sham_die);
	// self.ad_th_melee = ad_sham_melee;
	QSETI(G->self, fld::ad_th_melee, 546406, G->ad_sham_melee);
	// self.ad_th_missile = ad_sham_magic1;
	QSETI(G->self, fld::ad_th_missile, 546408, G->ad_sham_magic1);
	// self.ad_th_pain = ad_sham_pain;
	QSETI(G->self, fld::ad_th_pain, 546410, G->ad_sham_pain);
	// self.ad_th_wakeup = ad_sham_wakeup1;
	QSETI(G->self, fld::ad_th_wakeup, 546412, G->ad_sham_wakeup1);
	// self.ad_classtype = ad_CT_MONSHAM;
	QSETF(G->self, fld::ad_classtype, 546414, G->ad_CT_MONSHAM);
	// self.ad_classgroup = ad_CG_SHAM;
	QSETF(G->self, fld::ad_classgroup, 546416, G->ad_CG_SHAM);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 546418, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_sham_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand1 ();
	QCPP_DONEG();
}
void ad_sham_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand2 ();
	QCPP_DONEG();
}
void ad_sham_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand3 ();
	QCPP_DONEG();
}
void ad_sham_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand4 ();
	QCPP_DONEG();
}
void ad_sham_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand5 ();
	QCPP_DONEG();
}
void ad_sham_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand6 ();
	QCPP_DONEG();
}
void ad_sham_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand7 ();
	QCPP_DONEG();
}
void ad_sham_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand8 ();
	QCPP_DONEG();
}
void ad_sham_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand9 ();
	QCPP_DONEG();
}
void ad_sham_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand10 ();
	QCPP_DONEG();
}
void ad_sham_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand11 ();
	QCPP_DONEG();
}
void ad_sham_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand12 ();
	QCPP_DONEG();
}
void ad_sham_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand13 ();
	QCPP_DONEG();
}
void ad_sham_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand14 ();
	QCPP_DONEG();
}
void ad_sham_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand15 ();
	QCPP_DONEG();
}
void ad_sham_stand16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand16 ();
	QCPP_DONEG();
}
void ad_sham_stand17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_stand17 ();
	QCPP_DONEG();
}
void ad_sham_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk1 ();
	QCPP_DONEG();
}
void ad_sham_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk2 ();
	QCPP_DONEG();
}
void ad_sham_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk3 ();
	QCPP_DONEG();
}
void ad_sham_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk4 ();
	QCPP_DONEG();
}
void ad_sham_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk5 ();
	QCPP_DONEG();
}
void ad_sham_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk6 ();
	QCPP_DONEG();
}
void ad_sham_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk7 ();
	QCPP_DONEG();
}
void ad_sham_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk8 ();
	QCPP_DONEG();
}
void ad_sham_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk9 ();
	QCPP_DONEG();
}
void ad_sham_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk10 ();
	QCPP_DONEG();
}
void ad_sham_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk11 ();
	QCPP_DONEG();
}
void ad_sham_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_walk12 ();
	QCPP_DONEG();
}
void ad_sham_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run1 ();
	QCPP_DONEG();
}
void ad_sham_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run2 ();
	QCPP_DONEG();
}
void ad_sham_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run3 ();
	QCPP_DONEG();
}
void ad_sham_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run4 ();
	QCPP_DONEG();
}
void ad_sham_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run5 ();
	QCPP_DONEG();
}
void ad_sham_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_run6 ();
	QCPP_DONEG();
}
void ad_sham_meleeattack ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_meleeattack (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_sham_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash1 ();
	QCPP_DONEG();
}
void ad_sham_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash2 ();
	QCPP_DONEG();
}
void ad_sham_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash3 ();
	QCPP_DONEG();
}
void ad_sham_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash4 ();
	QCPP_DONEG();
}
void ad_sham_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash5 ();
	QCPP_DONEG();
}
void ad_sham_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash6 ();
	QCPP_DONEG();
}
void ad_sham_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash7 ();
	QCPP_DONEG();
}
void ad_sham_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash8 ();
	QCPP_DONEG();
}
void ad_sham_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash9 ();
	QCPP_DONEG();
}
void ad_sham_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash10 ();
	QCPP_DONEG();
}
void ad_sham_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash11 ();
	QCPP_DONEG();
}
void ad_sham_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_smash12 ();
	QCPP_DONEG();
}
void ad_sham_swingl1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl1 ();
	QCPP_DONEG();
}
void ad_sham_swingl2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl2 ();
	QCPP_DONEG();
}
void ad_sham_swingl3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl3 ();
	QCPP_DONEG();
}
void ad_sham_swingl4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl4 ();
	QCPP_DONEG();
}
void ad_sham_swingl5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl5 ();
	QCPP_DONEG();
}
void ad_sham_swingl6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl6 ();
	QCPP_DONEG();
}
void ad_sham_swingl7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl7 ();
	QCPP_DONEG();
}
void ad_sham_swingl8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl8 ();
	QCPP_DONEG();
}
void ad_sham_swingl9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingl9 ();
	QCPP_DONEG();
}
void ad_sham_swingr1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr1 ();
	QCPP_DONEG();
}
void ad_sham_swingr2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr2 ();
	QCPP_DONEG();
}
void ad_sham_swingr3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr3 ();
	QCPP_DONEG();
}
void ad_sham_swingr4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr4 ();
	QCPP_DONEG();
}
void ad_sham_swingr5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr5 ();
	QCPP_DONEG();
}
void ad_sham_swingr6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr6 ();
	QCPP_DONEG();
}
void ad_sham_swingr7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr7 ();
	QCPP_DONEG();
}
void ad_sham_swingr8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr8 ();
	QCPP_DONEG();
}
void ad_sham_swingr9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_swingr9 ();
	QCPP_DONEG();
}
void ad_sham_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_melee ();
	QCPP_DONEG();
}
void ad_sham_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_create_attachment ();
	QCPP_DONEG();
}
void ad_sham_reset_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_reset_attachment ();
	QCPP_DONEG();
}
void ad_sham_setup_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_setup_attachment ();
	QCPP_DONEG();
}
void ad_sham_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_remove_attachment ();
	QCPP_DONEG();
}
void ad_sham_lightning ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_lightning ();
	QCPP_DONEG();
}
void ad_CastLightning ()
{
	float *const qg = qcvm->globals;
	qc::ad_CastLightning ();
	QCPP_DONEG();
}
void ad_sham_casting ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_casting (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_sham_magic1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic1 ();
	QCPP_DONEG();
}
void ad_sham_magic2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic2 ();
	QCPP_DONEG();
}
void ad_sham_magic3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic3 ();
	QCPP_DONEG();
}
void ad_sham_magic3b ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic3b ();
	QCPP_DONEG();
}
void ad_sham_magic4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic4 ();
	QCPP_DONEG();
}
void ad_sham_magic5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic5 ();
	QCPP_DONEG();
}
void ad_sham_magic6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic6 ();
	QCPP_DONEG();
}
void ad_sham_magic9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic9 ();
	QCPP_DONEG();
}
void ad_sham_magic10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic10 ();
	QCPP_DONEG();
}
void ad_sham_magic11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic11 ();
	QCPP_DONEG();
}
void ad_sham_magic12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_magic12 ();
	QCPP_DONEG();
}
void ad_sham_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain1 ();
	QCPP_DONEG();
}
void ad_sham_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain2 ();
	QCPP_DONEG();
}
void ad_sham_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain3 ();
	QCPP_DONEG();
}
void ad_sham_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain4 ();
	QCPP_DONEG();
}
void ad_sham_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain5 ();
	QCPP_DONEG();
}
void ad_sham_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain6 ();
	QCPP_DONEG();
}
void ad_sham_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_sham_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death1 ();
	QCPP_DONEG();
}
void ad_sham_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death2 ();
	QCPP_DONEG();
}
void ad_sham_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death3 ();
	QCPP_DONEG();
}
void ad_sham_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death4 ();
	QCPP_DONEG();
}
void ad_sham_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death5 ();
	QCPP_DONEG();
}
void ad_sham_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death6 ();
	QCPP_DONEG();
}
void ad_sham_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death7 ();
	QCPP_DONEG();
}
void ad_sham_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death8 ();
	QCPP_DONEG();
}
void ad_sham_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death9 ();
	QCPP_DONEG();
}
void ad_sham_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death10 ();
	QCPP_DONEG();
}
void ad_sham_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_death11 ();
	QCPP_DONEG();
}
void ad_sham_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_die ();
	QCPP_DONEG();
}
void ad_sham_wakeup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup1 ();
	QCPP_DONEG();
}
void ad_sham_wakeup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup2 ();
	QCPP_DONEG();
}
void ad_sham_wakeup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup3 ();
	QCPP_DONEG();
}
void ad_sham_wakeup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup4 ();
	QCPP_DONEG();
}
void ad_sham_wakeup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_sham_wakeup5 ();
	QCPP_DONEG();
}
void ad_monster_shambler ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_shambler ();
	QCPP_DONEG();
}
} // namespace qct
