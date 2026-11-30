// ad_mon_ogre.cpp -- the game code of QuakeC's ad/ad_mon_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_ogre.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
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
constexpr int angles_y = 20;
constexpr int nextthink = 46;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_elev = 3400;
constexpr int lip = 528;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int flags = 76;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int ad_noradiusdmg = 3255;
constexpr int use = 43;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int movetype = 8;
constexpr int ad_target2 = 3220;
constexpr int frame = 30;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib4mdl = 3784;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_soundcom = 3509;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_sight_sound = 3512;
constexpr int ad_attack_count = 3427;
constexpr int ad_gibtype = 3819;
constexpr int ad_idmins = 3209;
constexpr int ad_idmaxs = 3212;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_attack_explosive = 3447;
constexpr int ad_meleerange = 3454;
constexpr int ad_no_zaware = 3111;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int skin = 31;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_wakeup = 3389;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_ogre.qc:51
void ad_ogre_stand1 ()
{
	QCPP_ENTERF(12051, 2);
	// void() ad_ogre_stand1 =[ $stand1, ad_ogre_stand2 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_ogre_stand2);
	QCPP_CALL(542050, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:52
void ad_ogre_stand2 ()
{
	QCPP_ENTERF(12052, 2);
	// void() ad_ogre_stand2 =[ $stand2, ad_ogre_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_ogre_stand3);
	QCPP_CALL(542053, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:53
void ad_ogre_stand3 ()
{
	QCPP_ENTERF(12053, 2);
	// void() ad_ogre_stand3 =[ $stand3, ad_ogre_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_ogre_stand4);
	QCPP_CALL(542056, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:54
void ad_ogre_stand4 ()
{
	QCPP_ENTERF(12054, 2);
	// void() ad_ogre_stand4 =[ $stand4, ad_ogre_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_ogre_stand5);
	QCPP_CALL(542059, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:55
void ad_ogre_stand5 ()
{
	QCPP_ENTERF(12055, 2);
	// void() ad_ogre_stand5 =[ $stand5, ad_ogre_stand6 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_ogre_stand6);
	QCPP_CALL(542062, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(542063, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:56
void ad_ogre_stand6 ()
{
	QCPP_ENTERF(12056, 2);
	// void() ad_ogre_stand6 =[ $stand6, ad_ogre_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_ogre_stand7);
	QCPP_CALL(542066, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:57
void ad_ogre_stand7 ()
{
	QCPP_ENTERF(12057, 2);
	// void() ad_ogre_stand7 =[ $stand7, ad_ogre_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_ogre_stand8);
	QCPP_CALL(542069, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:58
void ad_ogre_stand8 ()
{
	QCPP_ENTERF(12058, 2);
	// void() ad_ogre_stand8 =[ $stand8, ad_ogre_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_ogre_stand9);
	QCPP_CALL(542072, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:59
void ad_ogre_stand9 ()
{
	QCPP_ENTERF(12059, 2);
	// void() ad_ogre_stand9 =[ $stand9, ad_ogre_stand1 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_ogre_stand1);
	QCPP_CALL(542075, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:62
void ad_ogre_walk1 ()
{
	QCPP_ENTERF(12060, 3);
	// void() ad_ogre_walk1 =[ $walk1,  ad_ogre_walk2 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(9.0f, G->ad_ogre_walk2);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542079, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(542081, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:63
void ad_ogre_walk2 ()
{
	QCPP_ENTERF(12061, 3);
	// void() ad_ogre_walk2 =[ $walk2,  ad_ogre_walk3 ] {ad_ai_walk(2);};
	QCPP_STATE(10.0f, G->ad_ogre_walk3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(542085, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:64
void ad_ogre_walk3 ()
{
	QCPP_ENTERF(12062, 2);
	// void() ad_ogre_walk3 =[ $walk3,  ad_ogre_walk4 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	QCPP_STATE(11.0f, G->ad_ogre_walk4);
	QCPP_CALL(542088, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(542090, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:65
void ad_ogre_walk4 ()
{
	QCPP_ENTERF(12063, 3);
	// void() ad_ogre_walk4 =[ $walk4,  ad_ogre_walk5 ] {ad_ai_walk(2);};
	QCPP_STATE(12.0f, G->ad_ogre_walk5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(542094, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:66
void ad_ogre_walk5 ()
{
	QCPP_ENTERF(12064, 3);
	// void() ad_ogre_walk5 =[ $walk5,  ad_ogre_walk6 ] {ad_ai_walk(2);};
	QCPP_STATE(13.0f, G->ad_ogre_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(542098, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:67
void ad_ogre_walk6 ()
{
	QCPP_ENTERF(12065, 3);
	bool t0;
	// void() ad_ogre_walk6 =[ $walk6,  ad_ogre_walk7 ] {ad_ai_walk(5);
	QCPP_STATE(14.0f, G->ad_ogre_walk7);
	qc::ad_ai_walk(5.0f);
	// if (random() < 0.1) sound (self, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);};
	t0 = qbi::random() < 0.100000001f;
	if (t0)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53625, "ogre/ogdrag.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:69
void ad_ogre_walk7 ()
{
	QCPP_ENTERF(12066, 3);
	// void() ad_ogre_walk7 =[ $walk7,  ad_ogre_walk8 ] {ad_ai_walk(3);};
	QCPP_STATE(15.0f, G->ad_ogre_walk8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(542115, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:70
void ad_ogre_walk8 ()
{
	QCPP_ENTERF(12067, 3);
	// void() ad_ogre_walk8 =[ $walk8,  ad_ogre_walk9 ] {ad_ai_walk(2);};
	QCPP_STATE(16.0f, G->ad_ogre_walk9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(542119, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:71
void ad_ogre_walk9 ()
{
	QCPP_ENTERF(12068, 3);
	// void() ad_ogre_walk9 =[ $walk9,  ad_ogre_walk10 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(17.0f, G->ad_ogre_walk10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542123, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(542125, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:72
void ad_ogre_walk10 ()
{
	QCPP_ENTERF(12069, 3);
	// void() ad_ogre_walk10 =[ $walk10, ad_ogre_walk11 ] {ad_ai_walk(1);};
	QCPP_STATE(18.0f, G->ad_ogre_walk11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(542129, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:73
void ad_ogre_walk11 ()
{
	QCPP_ENTERF(12070, 3);
	// void() ad_ogre_walk11 =[ $walk11, ad_ogre_walk12 ] {ad_ai_walk(2);};
	QCPP_STATE(19.0f, G->ad_ogre_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(542133, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:74
void ad_ogre_walk12 ()
{
	QCPP_ENTERF(12071, 3);
	// void() ad_ogre_walk12 =[ $walk12, ad_ogre_walk13 ] {ad_ai_walk(3);};
	QCPP_STATE(20.0f, G->ad_ogre_walk13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(542137, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:75
void ad_ogre_walk13 ()
{
	QCPP_ENTERF(12072, 3);
	// void() ad_ogre_walk13 =[ $walk13, ad_ogre_walk14 ] {ad_ai_walk(3);};
	QCPP_STATE(21.0f, G->ad_ogre_walk14);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(542141, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:76
void ad_ogre_walk14 ()
{
	QCPP_ENTERF(12073, 3);
	// void() ad_ogre_walk14 =[ $walk14, ad_ogre_walk15 ] {ad_ai_walk(3);};
	QCPP_STATE(22.0f, G->ad_ogre_walk15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(542145, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:77
void ad_ogre_walk15 ()
{
	QCPP_ENTERF(12074, 3);
	// void() ad_ogre_walk15 =[ $walk15, ad_ogre_walk16 ] {ad_ai_walk(3);};
	QCPP_STATE(23.0f, G->ad_ogre_walk16);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(542149, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:78
void ad_ogre_walk16 ()
{
	QCPP_ENTERF(12075, 3);
	// void() ad_ogre_walk16 =[ $walk16, ad_ogre_walk1 ] {ad_ai_walk(4);};
	QCPP_STATE(24.0f, G->ad_ogre_walk1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(542153, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:81
void ad_ogre_run1 ()
{
	QCPP_ENTERF(12076, 2);
	// void() ad_ogre_run1 =[ $run1,  ad_ogre_run2 ] {ad_monster_idle_sound(); ad_ai_run(9);};
	QCPP_STATE(25.0f, G->ad_ogre_run2);
	QCPP_CALL(542156, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(542158, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:82
void ad_ogre_run2 ()
{
	QCPP_ENTERF(12077, 3);
	// void() ad_ogre_run2 =[ $run2,  ad_ogre_run3 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(12);};
	QCPP_STATE(26.0f, G->ad_ogre_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542162, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(542164, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:83
void ad_ogre_run3 ()
{
	QCPP_ENTERF(12078, 3);
	// void() ad_ogre_run3 =[ $run3,  ad_ogre_run4 ] {ad_ai_run(8);};
	QCPP_STATE(27.0f, G->ad_ogre_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(542168, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:84
void ad_ogre_run4 ()
{
	QCPP_ENTERF(12079, 3);
	// void() ad_ogre_run4 =[ $run4,  ad_ogre_run5 ] {ad_ai_run(22);};
	QCPP_STATE(28.0f, G->ad_ogre_run5);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(542172, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:85
void ad_ogre_run5 ()
{
	QCPP_ENTERF(12080, 3);
	// void() ad_ogre_run5 =[ $run5,  ad_ogre_run6 ] {ad_ai_run(16);};
	QCPP_STATE(29.0f, G->ad_ogre_run6);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(542176, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:86
void ad_ogre_run6 ()
{
	QCPP_ENTERF(12081, 3);
	// void() ad_ogre_run6 =[ $run6,  ad_ogre_run7 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(4);};
	QCPP_STATE(30.0f, G->ad_ogre_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542180, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(542182, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:87
void ad_ogre_run7 ()
{
	QCPP_ENTERF(12082, 3);
	// void() ad_ogre_run7 =[ $run7,  ad_ogre_run8 ] {ad_ai_run(13);};
	QCPP_STATE(31.0f, G->ad_ogre_run8);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(542186, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:88
void ad_ogre_run8 ()
{
	QCPP_ENTERF(12083, 3);
	// void() ad_ogre_run8 =[ $run8,  ad_ogre_run1 ] {ad_ai_run(24);};
	QCPP_STATE(32.0f, G->ad_ogre_run1);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(542190, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:94
void ad_chainsaw (float ad_side, float ad_dmgmultipler)
{
	QCPP_ENTERF(12084, 2);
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
	// if (!VR_MeleeBlow(ad_ai_checkmelee(self.ad_meleerange,ad_FALSE), !vr_melee_ahead, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.q
	F(OFS_RETURN) = qc::ad_ai_checkmelee(E(G->self)->ad_meleerange, G->cVR_OffHand);
	t0 = QI(qc::VR_MeleeBlow(F(OFS_RETURN), float(!G->vr_melee_ahead), G->cVR_OffHand));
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
	// ad_ldmg = (random() + random() + random()) * (4*ad_dmgmultipler);
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * (4.0f * ad_dmgmultipler);
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(QF(E(G->self)->enemy)));
	}
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), ad_side);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:118
void ad_ogre_swing1 ()
{
	QCPP_ENTERF(12085, 3);
	// void() ad_ogre_swing1 =[ $swing1,  ad_ogre_swing2 ] {ad_ai_charge(11);};
	QCPP_STATE(33.0f, G->ad_ogre_swing2);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(542247, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:119
void ad_ogre_swing2 ()
{
	QCPP_ENTERF(12086, 3);
	// void() ad_ogre_swing2 =[ $swing2,  ad_ogre_swing3 ] {ad_ai_charge(1);};
	QCPP_STATE(34.0f, G->ad_ogre_swing3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(542251, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:120
void ad_ogre_swing3 ()
{
	QCPP_ENTERF(12087, 3);
	// void() ad_ogre_swing3 =[ $swing3,  ad_ogre_swing4 ] {ad_ai_charge(4);};
	QCPP_STATE(35.0f, G->ad_ogre_swing4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(542255, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:121
void ad_ogre_swing4 ()
{
	QCPP_ENTERF(12088, 3);
	// void() ad_ogre_swing4 =[ $swing4,  ad_ogre_swing5 ] {ad_ai_charge(13);};
	QCPP_STATE(36.0f, G->ad_ogre_swing5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(542259, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:122
void ad_ogre_swing5 ()
{
	QCPP_ENTERF(12089, 3);
	float t0, t1;
	// void() ad_ogre_swing5 =[ $swing5,  ad_ogre_swing6 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(37.0f, G->ad_ogre_swing6);
	qc::ad_monster_footstep(G->cVR_OffHand);
	// ad_ai_charge(9); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()*25;};
	qc::ad_ai_charge(9.0f);
	qc::ad_chainsaw(0.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 542273, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:124
void ad_ogre_swing6 ()
{
	QCPP_ENTERF(12090, 4);
	float t0, t1;
	// void() ad_ogre_swing6 =[ $swing6,  ad_ogre_swing7 ] {ad_chainsaw(200,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(38.0f, G->ad_ogre_swing7);
	qc::ad_chainsaw(200.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 542284, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:125
void ad_ogre_swing7 ()
{
	QCPP_ENTERF(12091, 4);
	float t0, t1;
	// void() ad_ogre_swing7 =[ $swing7,  ad_ogre_swing8 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(39.0f, G->ad_ogre_swing8);
	qc::ad_chainsaw(0.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 542295, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:126
void ad_ogre_swing8 ()
{
	QCPP_ENTERF(12092, 4);
	float t0, t1;
	// void() ad_ogre_swing8 =[ $swing8,  ad_ogre_swing9 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(40.0f, G->ad_ogre_swing9);
	qc::ad_chainsaw(0.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 542306, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:127
void ad_ogre_swing9 ()
{
	QCPP_ENTERF(12093, 4);
	float t0, t1;
	// void() ad_ogre_swing9 =[ $swing9,  ad_ogre_swing10 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(41.0f, G->ad_ogre_swing10);
	qc::ad_chainsaw(0.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 542317, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:128
void ad_ogre_swing10 ()
{
	QCPP_ENTERF(12094, 4);
	float t0, t1;
	// void() ad_ogre_swing10 =[ $swing10,  ad_ogre_swing11 ] {ad_chainsaw(-200,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(42.0f, G->ad_ogre_swing11);
	qc::ad_chainsaw(-200.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 542328, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:129
void ad_ogre_swing11 ()
{
	QCPP_ENTERF(12095, 4);
	float t0, t1;
	// void() ad_ogre_swing11 =[ $swing11,  ad_ogre_swing12 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(43.0f, G->ad_ogre_swing12);
	qc::ad_chainsaw(0.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 542339, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:130
void ad_ogre_swing12 ()
{
	QCPP_ENTERF(12096, 3);
	// void() ad_ogre_swing12 =[ $swing12,  ad_ogre_swing13 ] {ad_ai_charge(3);};
	QCPP_STATE(44.0f, G->ad_ogre_swing13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(542344, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:131
void ad_ogre_swing13 ()
{
	QCPP_ENTERF(12097, 3);
	// void() ad_ogre_swing13 =[ $swing13,  ad_ogre_swing14 ] {ad_ai_charge(8);};
	QCPP_STATE(45.0f, G->ad_ogre_swing14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(542348, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:132
void ad_ogre_swing14 ()
{
	QCPP_ENTERF(12098, 3);
	// void() ad_ogre_swing14 =[ $swing14,  ad_ogre_run1 ] {ad_ai_charge(9);};
	QCPP_STATE(46.0f, G->ad_ogre_run1);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(542352, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:135
void ad_ogre_smash1 ()
{
	QCPP_ENTERF(12099, 3);
	// void() ad_ogre_smash1 =[ $smash1,  ad_ogre_smash2 ] {ad_ai_charge(6);};
	QCPP_STATE(47.0f, G->ad_ogre_smash2);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(542356, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:136
void ad_ogre_smash2 ()
{
	QCPP_ENTERF(12100, 3);
	// void() ad_ogre_smash2 =[ $smash2,  ad_ogre_smash3 ] {ad_ai_charge(0);};
	QCPP_STATE(48.0f, G->ad_ogre_smash3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(542360, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:137
void ad_ogre_smash3 ()
{
	QCPP_ENTERF(12101, 3);
	// void() ad_ogre_smash3 =[ $smash3,  ad_ogre_smash4 ] {ad_ai_charge(0);};
	QCPP_STATE(49.0f, G->ad_ogre_smash4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(542364, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:138
void ad_ogre_smash4 ()
{
	QCPP_ENTERF(12102, 3);
	// void() ad_ogre_smash4 =[ $smash4,  ad_ogre_smash5 ] {ad_ai_charge(1);};
	QCPP_STATE(50.0f, G->ad_ogre_smash5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(542368, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:139
void ad_ogre_smash5 ()
{
	QCPP_ENTERF(12103, 3);
	// void() ad_ogre_smash5 =[ $smash5,  ad_ogre_smash6 ] {ad_ai_charge(4);};
	QCPP_STATE(51.0f, G->ad_ogre_smash6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(542372, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:140
void ad_ogre_smash6 ()
{
	QCPP_ENTERF(12104, 2);
	bool t0;
	// void() ad_ogre_smash6 =[ $smash6,  ad_ogre_smash7 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(4); else ad_ai_charge(4); vr_melee_ahead = ad_TRUE; ad_chains
	QCPP_STATE(52.0f, G->ad_ogre_smash7);
	t0 = qc::VR_MeleeArc_On() != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead(4.0f);
	}
	else
	{
		qc::ad_ai_charge(4.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:141
void ad_ogre_smash7 ()
{
	QCPP_ENTERF(12105, 2);
	bool t0;
	// void() ad_ogre_smash7 =[ $smash7,  ad_ogre_smash8 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(4); else ad_ai_charge(4); vr_melee_ahead = ad_TRUE; ad_chains
	QCPP_STATE(53.0f, G->ad_ogre_smash8);
	t0 = qc::VR_MeleeArc_On() != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead(4.0f);
	}
	else
	{
		qc::ad_ai_charge(4.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:142
void ad_ogre_smash8 ()
{
	QCPP_ENTERF(12106, 2);
	bool t0;
	// void() ad_ogre_smash8 =[ $smash8,  ad_ogre_smash9 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(10); else ad_ai_charge(10); vr_melee_ahead = ad_TRUE; ad_chai
	QCPP_STATE(54.0f, G->ad_ogre_smash9);
	t0 = qc::VR_MeleeArc_On() != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead(10.0f);
	}
	else
	{
		qc::ad_ai_charge(10.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:143
void ad_ogre_smash9 ()
{
	QCPP_ENTERF(12107, 3);
	bool t0;
	// void() ad_ogre_smash9 =[ $smash9,  ad_ogre_smash10 ] {ad_monster_footstep(ad_FALSE); if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(13); else ad_ai_charge(13); v
	QCPP_STATE(55.0f, G->ad_ogre_smash10);
	qc::ad_monster_footstep(G->cVR_OffHand);
	t0 = qc::VR_MeleeArc_On() != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead(13.0f);
	}
	else
	{
		qc::ad_ai_charge(13.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:144
void ad_ogre_smash10 ()
{
	QCPP_ENTERF(12108, 5);
	// void() ad_ogre_smash10 =[ $smash10,  ad_ogre_smash11 ] {vr_melee_ahead = ad_TRUE; ad_chainsaw(1,1); vr_melee_ahead = ad_FALSE;}; // AD support: melee arc: the s
	QCPP_STATE(56.0f, G->ad_ogre_smash11);
	G->vr_melee_ahead = G->TRUE_;
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(542440, 2, qct::ad_chainsaw);
	G->vr_melee_ahead = G->cVR_OffHand;
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:145
void ad_ogre_smash11 ()
{
	QCPP_ENTERF(12109, 2);
	float t0, t1;
	// void() ad_ogre_smash11 =[ $smash11,  ad_ogre_smash12 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(2); else ad_ai_charge(2); vr_melee_ahead = ad_TRUE; ad_cha
	QCPP_STATE(57.0f, G->ad_ogre_smash12);
	t0 = qc::VR_MeleeArc_On() != 0.0f;
	if (QI(t0))
	{
		qc::VR_MeleeArc_ChargeAhead(2.0f);
	}
	else
	{
		qc::ad_ai_charge(2.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	// self.nextthink = self.nextthink + random()*0.2;}; // slight variation
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 542461, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:147
void ad_ogre_smash12 ()
{
	QCPP_ENTERF(12110, 3);
	// void() ad_ogre_smash12 =[ $smash12,  ad_ogre_smash13 ] {ad_ai_charge(0);};
	QCPP_STATE(58.0f, G->ad_ogre_smash13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(542466, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:148
void ad_ogre_smash13 ()
{
	QCPP_ENTERF(12111, 3);
	// void() ad_ogre_smash13 =[ $smash13,  ad_ogre_smash14 ] {ad_ai_charge(4);};
	QCPP_STATE(59.0f, G->ad_ogre_smash14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(542470, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:149
void ad_ogre_smash14 ()
{
	QCPP_ENTERF(12112, 3);
	// void() ad_ogre_smash14 =[ $smash14,  ad_ogre_run1 ] {ad_ai_charge(12);};
	QCPP_STATE(60.0f, G->ad_ogre_run1);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(542474, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:153
void ad_ogre_melee ()
{
	QCPP_ENTERF(12113, 6);
	bool t0;
	// sound (self, ad_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55581, "ogre/ogsawatk.wav"), 1.0f, G->TRUE_);
	// if (random() > 0.5) ad_ogre_smash1 ();
	t0 = qbi::random() > 0.5f;
	if (t0)
	{
		qc::ad_ogre_smash1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ogre_swing1 ();
	qc::ad_ogre_swing1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:164
void ad_OgreFireNails ()
{
	QCPP_ENTERF(12114, 3);
	float ad_loopvar, t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_OgreFireNails, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_OgreFireNails, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_loopvar = 0;
	ad_loopvar = 0.0f;
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 542502, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_NAILOGREPROJ + (ad_skill * ad_SPEED_NAILOGRESKILL);
	QSETF(G->self, fld::ad_attack_speed, 542506, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// sound(self, ad_CHAN_WEAPON, "ogre/nail_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68739, "ogre/nail_fire.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// while (ad_loopvar < self.ad_attack_count) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(ad_loopvar < E(G->self)->ad_attack_count)) break;
		// ad_vec = (ad_crandom()*20)*v_right + (ad_crandom()*20)*v_up;
		t0 = qc::ad_crandom() * 20.0f;
		v0 = t0 * G->v_right;
		t0 = qc::ad_crandom() * 20.0f;
		ad_vec = v0 + (t0 * G->v_up);
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize((E(E(G->self)->enemy)->origin + ad_vec) - ad_org);
		// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MONNG, self.ad_attack_speed);
		qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_MONNG, E(G->self)->ad_attack_speed);
		// ad_loopvar = ad_loopvar + 1;
		ad_loopvar = ad_loopvar + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:195
void ad_ogre_shoot1 ()
{
	QCPP_ENTERF(12115, 2);
	// void() ad_ogre_shoot1 =[ $shoot1, ad_ogre_shoot2 ] {
	QCPP_STATE(61.0f, G->ad_ogre_shoot2);
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_MonsterGrenadeSound();
	qc::ad_MonsterGrenadeSound();
	// self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
	QSETF(G->self, fld::ad_attack_speed, 542548, F(OFS_RETURN));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed);
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 542556, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:201
void ad_ogre_shoot2 ()
{
	QCPP_ENTERF(12116, 2);
	// void() ad_ogre_shoot2 =[ $shoot2, ad_ogre_shoot3 ] {
	QCPP_STATE(62.0f, G->ad_ogre_shoot3);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 542567, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:205
void ad_ogre_shoot3 ()
{
	QCPP_ENTERF(12117, 2);
	// void() ad_ogre_shoot3 =[ $shoot2, ad_ogre_shoot4 ] {
	QCPP_STATE(62.0f, G->ad_ogre_shoot4);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 542578, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:209
void ad_ogre_shoot4 ()
{
	QCPP_ENTERF(12118, 4);
	float t0;
	// void() ad_ogre_shoot4 =[ $shoot3, ad_ogre_shoot5 ] {
	QCPP_STATE(63.0f, G->ad_ogre_shoot5);
	// if (VR_AimCone_Wait(ad_ogre_shoot4, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_ogre_shoot4, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);
	qc::ad_MonsterFireGrenade(E(G->self)->origin, E(E(G->self)->enemy)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:215
void ad_ogre_shoot5 ()
{
	QCPP_ENTERF(12119, 2);
	// void() ad_ogre_shoot5 =[ $shoot4, ad_ogre_shoot6 ] {};
	QCPP_STATE(64.0f, G->ad_ogre_shoot6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:216
void ad_ogre_shoot6 ()
{
	QCPP_ENTERF(12120, 2);
	// void() ad_ogre_shoot6 =[ $shoot5, ad_ogre_shoot7 ] {};
	QCPP_STATE(65.0f, G->ad_ogre_shoot7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:217
void ad_ogre_shoot7 ()
{
	QCPP_ENTERF(12121, 2);
	// void() ad_ogre_shoot7 =[ $shoot6, ad_ogre_run1 ] {ad_ai_face();};
	QCPP_STATE(66.0f, G->ad_ogre_run1);
	QCPP_CALL(542599, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:220
void ad_ogre_nail1 ()
{
	QCPP_ENTERF(12122, 2);
	// void() ad_ogre_nail1 =[ $shoot1, ad_ogre_nail2 ] {ad_ai_face();};
	QCPP_STATE(61.0f, G->ad_ogre_nail2);
	QCPP_CALL(542602, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:221
void ad_ogre_nail2 ()
{
	QCPP_ENTERF(12123, 2);
	// void() ad_ogre_nail2 =[ $shoot2, ad_ogre_nail3 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_ogre_nail3);
	QCPP_CALL(542605, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:222
void ad_ogre_nail3 ()
{
	QCPP_ENTERF(12124, 2);
	// void() ad_ogre_nail3 =[ $shoot2, ad_ogre_nail4 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_ogre_nail4);
	QCPP_CALL(542608, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:223
void ad_ogre_nail4 ()
{
	QCPP_ENTERF(12125, 2);
	// void() ad_ogre_nail4 =[ $shoot3, ad_ogre_nail5 ] {ad_ai_face();ad_OgreFireNails();};
	QCPP_STATE(63.0f, G->ad_ogre_nail5);
	QCPP_CALL(542611, 0, qct::ad_ai_face);
	QCPP_CALL(542612, 0, qct::ad_OgreFireNails);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:224
void ad_ogre_nail5 ()
{
	QCPP_ENTERF(12126, 2);
	// void() ad_ogre_nail5 =[ $shoot4, ad_ogre_nail6 ] {};
	QCPP_STATE(64.0f, G->ad_ogre_nail6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:225
void ad_ogre_nail6 ()
{
	QCPP_ENTERF(12127, 2);
	// void() ad_ogre_nail6 =[ $shoot5, ad_ogre_nail7 ] {};
	QCPP_STATE(65.0f, G->ad_ogre_nail7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:226
void ad_ogre_nail7 ()
{
	QCPP_ENTERF(12128, 2);
	// void() ad_ogre_nail7 =[ $shoot6, ad_ogre_run1  ] {ad_ai_face();};
	QCPP_STATE(66.0f, G->ad_ogre_run1);
	QCPP_CALL(542619, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:231
void ad_ogre_pain1 ()
{
	QCPP_ENTERF(12129, 2);
	// void() ad_ogre_pain1 =[ $pain1,  ad_ogre_pain2 ] {};
	QCPP_STATE(67.0f, G->ad_ogre_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:232
void ad_ogre_pain2 ()
{
	QCPP_ENTERF(12130, 2);
	// void() ad_ogre_pain2 =[ $pain2,  ad_ogre_pain3 ] {};
	QCPP_STATE(68.0f, G->ad_ogre_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:233
void ad_ogre_pain3 ()
{
	QCPP_ENTERF(12131, 2);
	// void() ad_ogre_pain3 =[ $pain3,  ad_ogre_pain4 ] {};
	QCPP_STATE(69.0f, G->ad_ogre_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:234
void ad_ogre_pain4 ()
{
	QCPP_ENTERF(12132, 2);
	// void() ad_ogre_pain4 =[ $pain4,  ad_ogre_pain5 ] {};
	QCPP_STATE(70.0f, G->ad_ogre_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:235
void ad_ogre_pain5 ()
{
	QCPP_ENTERF(12133, 2);
	// void() ad_ogre_pain5 =[ $pain5,  ad_ogre_run1 ] {};
	QCPP_STATE(71.0f, G->ad_ogre_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:238
void ad_ogre_painb1 ()
{
	QCPP_ENTERF(12134, 2);
	// void() ad_ogre_painb1 =[ $painb1, ad_ogre_painb2 ] {};
	QCPP_STATE(72.0f, G->ad_ogre_painb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:239
void ad_ogre_painb2 ()
{
	QCPP_ENTERF(12135, 2);
	// void() ad_ogre_painb2 =[ $painb2, ad_ogre_painb3 ] {};
	QCPP_STATE(73.0f, G->ad_ogre_painb3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:240
void ad_ogre_painb3 ()
{
	QCPP_ENTERF(12136, 2);
	// void() ad_ogre_painb3 =[ $painb3, ad_ogre_run1 ] {};
	QCPP_STATE(74.0f, G->ad_ogre_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:243
void ad_ogre_painc1 ()
{
	QCPP_ENTERF(12137, 2);
	// void() ad_ogre_painc1 =[ $painc1, ad_ogre_painc2 ] {};
	QCPP_STATE(75.0f, G->ad_ogre_painc2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:244
void ad_ogre_painc2 ()
{
	QCPP_ENTERF(12138, 2);
	// void() ad_ogre_painc2 =[ $painc2, ad_ogre_painc3 ] {};
	QCPP_STATE(76.0f, G->ad_ogre_painc3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:245
void ad_ogre_painc3 ()
{
	QCPP_ENTERF(12139, 2);
	// void() ad_ogre_painc3 =[ $painc3, ad_ogre_painc4 ] {};
	QCPP_STATE(77.0f, G->ad_ogre_painc4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:246
void ad_ogre_painc4 ()
{
	QCPP_ENTERF(12140, 2);
	// void() ad_ogre_painc4 =[ $painc4, ad_ogre_painc5 ] {};
	QCPP_STATE(78.0f, G->ad_ogre_painc5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:247
void ad_ogre_painc5 ()
{
	QCPP_ENTERF(12141, 2);
	// void() ad_ogre_painc5 =[ $painc5, ad_ogre_painc6 ] {};
	QCPP_STATE(79.0f, G->ad_ogre_painc6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:248
void ad_ogre_painc6 ()
{
	QCPP_ENTERF(12142, 2);
	// void() ad_ogre_painc6 =[ $painc6, ad_ogre_run1 ] {};
	QCPP_STATE(80.0f, G->ad_ogre_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:251
void ad_ogre_paind1 ()
{
	QCPP_ENTERF(12143, 2);
	// void() ad_ogre_paind1 =[ $paind1, ad_ogre_paind2 ] {};
	QCPP_STATE(81.0f, G->ad_ogre_paind2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:252
void ad_ogre_paind2 ()
{
	QCPP_ENTERF(12144, 3);
	// void() ad_ogre_paind2 =[ $paind2, ad_ogre_paind3 ] {ad_ai_pain(10);};
	QCPP_STATE(82.0f, G->ad_ogre_paind3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(542653, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:253
void ad_ogre_paind3 ()
{
	QCPP_ENTERF(12145, 3);
	// void() ad_ogre_paind3 =[ $paind3, ad_ogre_paind4 ] {ad_ai_pain(9);};
	QCPP_STATE(83.0f, G->ad_ogre_paind4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(542657, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:254
void ad_ogre_paind4 ()
{
	QCPP_ENTERF(12146, 3);
	// void() ad_ogre_paind4 =[ $paind4, ad_ogre_paind5 ] {ad_monster_footstep(ad_FALSE);ad_ai_pain(4);};
	QCPP_STATE(84.0f, G->ad_ogre_paind5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542661, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(542663, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:255
void ad_ogre_paind5 ()
{
	QCPP_ENTERF(12147, 2);
	// void() ad_ogre_paind5 =[ $paind5, ad_ogre_paind6 ] {};
	QCPP_STATE(85.0f, G->ad_ogre_paind6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:256
void ad_ogre_paind6 ()
{
	QCPP_ENTERF(12148, 2);
	// void() ad_ogre_paind6 =[ $paind6, ad_ogre_paind7 ] {};
	QCPP_STATE(86.0f, G->ad_ogre_paind7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:257
void ad_ogre_paind7 ()
{
	QCPP_ENTERF(12149, 2);
	// void() ad_ogre_paind7 =[ $paind7, ad_ogre_paind8 ] {};
	QCPP_STATE(87.0f, G->ad_ogre_paind8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:258
void ad_ogre_paind8 ()
{
	QCPP_ENTERF(12150, 2);
	// void() ad_ogre_paind8 =[ $paind8, ad_ogre_paind9 ] {};
	QCPP_STATE(88.0f, G->ad_ogre_paind9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:259
void ad_ogre_paind9 ()
{
	QCPP_ENTERF(12151, 2);
	// void() ad_ogre_paind9 =[ $paind9, ad_ogre_paind10 ] {};
	QCPP_STATE(89.0f, G->ad_ogre_paind10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:260
void ad_ogre_paind10 ()
{
	QCPP_ENTERF(12152, 3);
	// void() ad_ogre_paind10=[ $paind10, ad_ogre_paind11 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(90.0f, G->ad_ogre_paind11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542677, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:261
void ad_ogre_paind11 ()
{
	QCPP_ENTERF(12153, 2);
	// void() ad_ogre_paind11=[ $paind11, ad_ogre_paind12 ] {};
	QCPP_STATE(91.0f, G->ad_ogre_paind12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:262
void ad_ogre_paind12 ()
{
	QCPP_ENTERF(12154, 3);
	// void() ad_ogre_paind12=[ $paind12, ad_ogre_paind13 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(92.0f, G->ad_ogre_paind13);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542683, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:263
void ad_ogre_paind13 ()
{
	QCPP_ENTERF(12155, 2);
	// void() ad_ogre_paind13=[ $paind13, ad_ogre_paind14 ] {};
	QCPP_STATE(93.0f, G->ad_ogre_paind14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:264
void ad_ogre_paind14 ()
{
	QCPP_ENTERF(12156, 2);
	// void() ad_ogre_paind14=[ $paind14, ad_ogre_paind15 ] {};
	QCPP_STATE(94.0f, G->ad_ogre_paind15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:265
void ad_ogre_paind15 ()
{
	QCPP_ENTERF(12157, 2);
	// void() ad_ogre_paind15=[ $paind15, ad_ogre_paind16 ] {};
	QCPP_STATE(95.0f, G->ad_ogre_paind16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:266
void ad_ogre_paind16 ()
{
	QCPP_ENTERF(12158, 2);
	// void() ad_ogre_paind16=[ $paind16, ad_ogre_run1 ] {};
	QCPP_STATE(96.0f, G->ad_ogre_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:269
void ad_ogre_paine1 ()
{
	QCPP_ENTERF(12159, 2);
	// void() ad_ogre_paine1 =[ $paine1, ad_ogre_paine2 ] {};
	QCPP_STATE(97.0f, G->ad_ogre_paine2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:270
void ad_ogre_paine2 ()
{
	QCPP_ENTERF(12160, 3);
	// void() ad_ogre_paine2 =[ $paine2, ad_ogre_paine3 ] {ad_ai_pain(10);};
	QCPP_STATE(98.0f, G->ad_ogre_paine3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(542697, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:271
void ad_ogre_paine3 ()
{
	QCPP_ENTERF(12161, 3);
	// void() ad_ogre_paine3 =[ $paine3, ad_ogre_paine4 ] {ad_monster_footstep(ad_FALSE);ad_ai_pain(9);};
	QCPP_STATE(99.0f, G->ad_ogre_paine4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542701, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(542703, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:272
void ad_ogre_paine4 ()
{
	QCPP_ENTERF(12162, 3);
	// void() ad_ogre_paine4 =[ $paine4, ad_ogre_paine5 ] {ad_ai_pain(4);};
	QCPP_STATE(100.0f, G->ad_ogre_paine5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(542707, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:273
void ad_ogre_paine5 ()
{
	QCPP_ENTERF(12163, 2);
	// void() ad_ogre_paine5 =[ $paine5, ad_ogre_paine6 ] {};
	QCPP_STATE(101.0f, G->ad_ogre_paine6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:274
void ad_ogre_paine6 ()
{
	QCPP_ENTERF(12164, 2);
	// void() ad_ogre_paine6 =[ $paine6, ad_ogre_paine7 ] {};
	QCPP_STATE(102.0f, G->ad_ogre_paine7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:275
void ad_ogre_paine7 ()
{
	QCPP_ENTERF(12165, 2);
	// void() ad_ogre_paine7 =[ $paine7, ad_ogre_paine8 ] {};
	QCPP_STATE(103.0f, G->ad_ogre_paine8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:276
void ad_ogre_paine8 ()
{
	QCPP_ENTERF(12166, 2);
	// void() ad_ogre_paine8 =[ $paine8, ad_ogre_paine9 ] {};
	QCPP_STATE(104.0f, G->ad_ogre_paine9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:277
void ad_ogre_paine9 ()
{
	QCPP_ENTERF(12167, 2);
	// void() ad_ogre_paine9 =[ $paine9, ad_ogre_paine10 ] {};
	QCPP_STATE(105.0f, G->ad_ogre_paine10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:278
void ad_ogre_paine10 ()
{
	QCPP_ENTERF(12168, 2);
	// void() ad_ogre_paine10=[ $paine10, ad_ogre_paine11 ] {};
	QCPP_STATE(106.0f, G->ad_ogre_paine11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:279
void ad_ogre_paine11 ()
{
	QCPP_ENTERF(12169, 2);
	// void() ad_ogre_paine11=[ $paine11, ad_ogre_paine12 ] {};
	QCPP_STATE(107.0f, G->ad_ogre_paine12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:280
void ad_ogre_paine12 ()
{
	QCPP_ENTERF(12170, 2);
	// void() ad_ogre_paine12=[ $paine12, ad_ogre_paine13 ] {};
	QCPP_STATE(108.0f, G->ad_ogre_paine13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:281
void ad_ogre_paine13 ()
{
	QCPP_ENTERF(12171, 2);
	// void() ad_ogre_paine13=[ $paine13, ad_ogre_paine14 ] {};
	QCPP_STATE(109.0f, G->ad_ogre_paine14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:282
void ad_ogre_paine14 ()
{
	QCPP_ENTERF(12172, 2);
	// void() ad_ogre_paine14=[ $paine14, ad_ogre_paine15 ] {};
	QCPP_STATE(110.0f, G->ad_ogre_paine15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:283
void ad_ogre_paine15 ()
{
	QCPP_ENTERF(12173, 2);
	// void() ad_ogre_paine15=[ $paine15, ad_ogre_run1 ] {};
	QCPP_STATE(111.0f, G->ad_ogre_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:287
void ad_ogre_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(12174, 3);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			F(OFS_RETURN) = qbi::random();
			QSETF(G->self, fld::lip, 542747, F(OFS_RETURN));
			// if (self.lip < 0.25) ad_ogre_pain1 ();
			if (E(G->self)->lip < 0.25f)
			{
				qc::ad_ogre_pain1();
				// else if (self.lip < 0.5) ad_ogre_painb1 ();
			}
			else if (E(G->self)->lip < 0.5f)
			{
				qc::ad_ogre_painb1();
				// else if (self.lip < 0.75) ad_ogre_painc1 ();
			}
			else if (E(G->self)->lip < 0.75f)
			{
				qc::ad_ogre_painc1();
				// else if (self.lip < 0.88) {
			}
			else if (E(G->self)->lip < 0.879999995f)
			{
				// ad_ogre_paind1 ();
				qc::ad_ogre_paind1();
				// self.ad_pain_finished = time + 2;
				QSETF(G->self, fld::ad_pain_finished, 542769, G->time + 2.0f);
				// else {
				// ad_ogre_paine1 ();
			}
			else
			{
				qc::ad_ogre_paine1();
				// self.ad_pain_finished = time + 2;
				QSETF(G->self, fld::ad_pain_finished, 542774, G->time + 2.0f);
				// if (self.ad_pain_check == 2) {
			}
		}
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 542779, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// self.ad_pain_finished = time + 1.6;
				QSETF(G->self, fld::ad_pain_finished, 542785, G->time + 1.60000002f);
				// ad_ogre_paind1 (); // Fall to ground
				qc::ad_ogre_paind1();
				// };
				QCPP_LEAVE(); return;
			}
			// self.ad_pain_finished = time + 1.5;
			QSETF(G->self, fld::ad_pain_finished, 542790, G->time + 1.5f);
			// ad_ogre_paine1 (); // Stagger backwards
			qc::ad_ogre_paine1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:329
void ad_ogre_die1 ()
{
	QCPP_ENTERF(12175, 2);
	// void() ad_ogre_die1 =[ $death1, ad_ogre_die2 ] {};
	QCPP_STATE(112.0f, G->ad_ogre_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:330
void ad_ogre_die2 ()
{
	QCPP_ENTERF(12176, 2);
	// void() ad_ogre_die2 =[ $death2, ad_ogre_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(113.0f, G->ad_ogre_die3);
	QCPP_CALL(542797, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:331
void ad_ogre_die3 ()
{
	QCPP_ENTERF(12177, 2);
	// void() ad_ogre_die3 =[ $death3, ad_ogre_die4 ] {ad_monster_check_gib();
	QCPP_STATE(114.0f, G->ad_ogre_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	QSETF(G->self, fld::solid, 542801, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:333
void ad_ogre_die4 ()
{
	QCPP_ENTERF(12178, 2);
	// void() ad_ogre_die4 =[ $death4, ad_ogre_die5 ] {};
	QCPP_STATE(115.0f, G->ad_ogre_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:334
void ad_ogre_die5 ()
{
	QCPP_ENTERF(12179, 2);
	// void() ad_ogre_die5 =[ $death5, ad_ogre_die6 ] {};
	QCPP_STATE(116.0f, G->ad_ogre_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:335
void ad_ogre_die6 ()
{
	QCPP_ENTERF(12180, 2);
	// void() ad_ogre_die6 =[ $death6, ad_ogre_die7 ] {};
	QCPP_STATE(117.0f, G->ad_ogre_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:336
void ad_ogre_die7 ()
{
	QCPP_ENTERF(12181, 2);
	// void() ad_ogre_die7 =[ $death7, ad_ogre_die8 ] {};
	QCPP_STATE(118.0f, G->ad_ogre_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:337
void ad_ogre_die8 ()
{
	QCPP_ENTERF(12182, 2);
	// void() ad_ogre_die8 =[ $death8, ad_ogre_die9 ] {};
	QCPP_STATE(119.0f, G->ad_ogre_die9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:338
void ad_ogre_die9 ()
{
	QCPP_ENTERF(12183, 2);
	// void() ad_ogre_die9 =[ $death9, ad_ogre_die10 ] {};
	QCPP_STATE(120.0f, G->ad_ogre_die10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:339
void ad_ogre_die10 ()
{
	QCPP_ENTERF(12184, 2);
	// void() ad_ogre_die10 =[ $death10, ad_ogre_die11 ] {};
	QCPP_STATE(121.0f, G->ad_ogre_die11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:340
void ad_ogre_die11 ()
{
	QCPP_ENTERF(12185, 2);
	// void() ad_ogre_die11 =[ $death11, ad_ogre_die12 ] {};
	QCPP_STATE(122.0f, G->ad_ogre_die12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:341
void ad_ogre_die12 ()
{
	QCPP_ENTERF(12186, 2);
	// void() ad_ogre_die12 =[ $death12, ad_ogre_die13 ] {};
	QCPP_STATE(123.0f, G->ad_ogre_die13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:342
void ad_ogre_die13 ()
{
	QCPP_ENTERF(12187, 2);
	// void() ad_ogre_die13 =[ $death13, ad_ogre_die14 ] {ad_monster_death_postcheck();};
	QCPP_STATE(124.0f, G->ad_ogre_die14);
	QCPP_CALL(542826, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:343
void ad_ogre_die14 ()
{
	QCPP_ENTERF(12188, 2);
	// void() ad_ogre_die14 =[ $death14, ad_ogre_die14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(125.0f, G->ad_ogre_die14);
	QCPP_CALL(542829, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:346
void ad_ogre_bdie1 ()
{
	QCPP_ENTERF(12189, 2);
	// void() ad_ogre_bdie1 =[ $bdeath1, ad_ogre_bdie2 ] {};
	QCPP_STATE(126.0f, G->ad_ogre_bdie2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:347
void ad_ogre_bdie2 ()
{
	QCPP_ENTERF(12190, 2);
	// void() ad_ogre_bdie2 =[ $bdeath2, ad_ogre_bdie3 ] {ad_monster_check_gib();ad_ai_forward(5);};
	QCPP_STATE(127.0f, G->ad_ogre_bdie3);
	QCPP_CALL(542834, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(542836, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:348
void ad_ogre_bdie3 ()
{
	QCPP_ENTERF(12191, 2);
	// void() ad_ogre_bdie3 =[ $bdeath3, ad_ogre_bdie4 ] {ad_monster_check_gib();
	QCPP_STATE(128.0f, G->ad_ogre_bdie4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	QSETF(G->self, fld::solid, 542840, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:350
void ad_ogre_bdie4 ()
{
	QCPP_ENTERF(12192, 3);
	// void() ad_ogre_bdie4 =[ $bdeath4, ad_ogre_bdie5 ] {ad_ai_forward(1);};
	QCPP_STATE(129.0f, G->ad_ogre_bdie5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(542848, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:351
void ad_ogre_bdie5 ()
{
	QCPP_ENTERF(12193, 3);
	// void() ad_ogre_bdie5 =[ $bdeath5, ad_ogre_bdie6 ] {ad_ai_forward(3);};
	QCPP_STATE(130.0f, G->ad_ogre_bdie6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(542852, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:352
void ad_ogre_bdie6 ()
{
	QCPP_ENTERF(12194, 3);
	// void() ad_ogre_bdie6 =[ $bdeath6, ad_ogre_bdie7 ] {ad_ai_forward(7);};
	QCPP_STATE(131.0f, G->ad_ogre_bdie7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(542856, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:353
void ad_ogre_bdie7 ()
{
	QCPP_ENTERF(12195, 3);
	// void() ad_ogre_bdie7 =[ $bdeath7, ad_ogre_bdie8 ] {ad_ai_forward(25);};
	QCPP_STATE(132.0f, G->ad_ogre_bdie8);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(542860, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:354
void ad_ogre_bdie8 ()
{
	QCPP_ENTERF(12196, 2);
	// void() ad_ogre_bdie8 =[ $bdeath8, ad_ogre_bdie9 ] {};
	QCPP_STATE(133.0f, G->ad_ogre_bdie9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:355
void ad_ogre_bdie9 ()
{
	QCPP_ENTERF(12197, 2);
	// void() ad_ogre_bdie9 =[ $bdeath9, ad_ogre_bdie10 ] {ad_monster_death_postcheck();};
	QCPP_STATE(134.0f, G->ad_ogre_bdie10);
	QCPP_CALL(542865, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:356
void ad_ogre_bdie10 ()
{
	QCPP_ENTERF(12198, 2);
	// void() ad_ogre_bdie10 =[ $bdeath10, ad_ogre_bdie10 ] {ad_monster_deadbody_check();};
	QCPP_STATE(135.0f, G->ad_ogre_bdie10);
	QCPP_CALL(542868, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:360
void ad_ogre_die ()
{
	QCPP_ENTERF(12199, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 542880, F(OFS_RETURN));
		// if (self.lip < 0.5) ad_ogre_die1();
		if (E(G->self)->lip < 0.5f)
		{
			qc::ad_ogre_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_ogre_bdie1();
		qc::ad_ogre_bdie1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:377
void ad_ogre_wakeup1 ()
{
	QCPP_ENTERF(12200, 2);
	// void() ad_ogre_wakeup1 =[ $smash7, ad_ogre_wakeup2] {ad_monster_sightsound();};
	QCPP_STATE(53.0f, G->ad_ogre_wakeup2);
	QCPP_CALL(542890, 0, qct::ad_monster_sightsound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:378
void ad_ogre_wakeup2 ()
{
	QCPP_ENTERF(12201, 2);
	// void() ad_ogre_wakeup2 =[ $smash6, ad_ogre_wakeup3] {};
	QCPP_STATE(52.0f, G->ad_ogre_wakeup3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:379
void ad_ogre_wakeup3 ()
{
	QCPP_ENTERF(12202, 2);
	// void() ad_ogre_wakeup3 =[ $smash8, ad_ogre_wakeup4] {};
	QCPP_STATE(54.0f, G->ad_ogre_wakeup4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:380
void ad_ogre_wakeup4 ()
{
	QCPP_ENTERF(12203, 2);
	// void() ad_ogre_wakeup4 =[ $smash9, ad_ogre_wakeup5 ] {};
	QCPP_STATE(55.0f, G->ad_ogre_wakeup5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:381
void ad_ogre_wakeup5 ()
{
	QCPP_ENTERF(12204, 2);
	// void() ad_ogre_wakeup5 =[ $smash10, ad_ogre_wakeup6 ] {};
	QCPP_STATE(56.0f, G->ad_ogre_wakeup6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:382
void ad_ogre_wakeup6 ()
{
	QCPP_ENTERF(12205, 2);
	// void() ad_ogre_wakeup6 =[ $smash11, ad_ogre_wakeup7 ] {};
	QCPP_STATE(57.0f, G->ad_ogre_wakeup7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:383
void ad_ogre_wakeup7 ()
{
	QCPP_ENTERF(12206, 2);
	// void() ad_ogre_wakeup7 =[ $smash12, ad_ogre_wakeup8 ] {};
	QCPP_STATE(58.0f, G->ad_ogre_wakeup8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:384
void ad_ogre_wakeup8 ()
{
	QCPP_ENTERF(12207, 2);
	// void() ad_ogre_wakeup8 =[ $smash13, ad_ogre_wakeup9 ] {};
	QCPP_STATE(59.0f, G->ad_ogre_wakeup9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:385
void ad_ogre_wakeup9 ()
{
	QCPP_ENTERF(12208, 2);
	// void() ad_ogre_wakeup9 =[ $smash14, ad_ogre_run1 ] {};
	QCPP_STATE(60.0f, G->ad_ogre_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:390
void ad_ogre_fishd6 ()
{
	QCPP_ENTERF(12209, 2);
	// void() ad_ogre_fishd6 =[ $paind6, ad_ogre_fishd7 ] {};
	QCPP_STATE(86.0f, G->ad_ogre_fishd7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:391
void ad_ogre_fishd7 ()
{
	QCPP_ENTERF(12210, 2);
	// void() ad_ogre_fishd7 =[ $paind7, ad_ogre_fishd8 ] {};
	QCPP_STATE(87.0f, G->ad_ogre_fishd8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:392
void ad_ogre_fishd8 ()
{
	QCPP_ENTERF(12211, 2);
	// void() ad_ogre_fishd8 =[ $paind8, ad_ogre_fishd9 ] {};
	QCPP_STATE(88.0f, G->ad_ogre_fishd9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:393
void ad_ogre_fishd9 ()
{
	QCPP_ENTERF(12212, 2);
	// void() ad_ogre_fishd9 =[ $paind9, ad_ogre_fishd10 ] {};
	QCPP_STATE(89.0f, G->ad_ogre_fishd10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:394
void ad_ogre_fishd10 ()
{
	QCPP_ENTERF(12213, 3);
	// void() ad_ogre_fishd10=[ $paind10, ad_ogre_fishd11 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(90.0f, G->ad_ogre_fishd11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542918, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:395
void ad_ogre_fishd11 ()
{
	QCPP_ENTERF(12214, 2);
	// void() ad_ogre_fishd11=[ $paind11, ad_ogre_fishd12 ] {};
	QCPP_STATE(91.0f, G->ad_ogre_fishd12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:396
void ad_ogre_fishd12 ()
{
	QCPP_ENTERF(12215, 3);
	// void() ad_ogre_fishd12=[ $paind12, ad_ogre_fishd13 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(92.0f, G->ad_ogre_fishd13);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(542924, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:397
void ad_ogre_fishd13 ()
{
	QCPP_ENTERF(12216, 2);
	// void() ad_ogre_fishd13=[ $paind13, ad_ogre_fishd14 ] {};
	QCPP_STATE(93.0f, G->ad_ogre_fishd14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:398
void ad_ogre_fishd14 ()
{
	QCPP_ENTERF(12217, 2);
	// void() ad_ogre_fishd14=[ $paind14, ad_ogre_fishd15 ] {};
	QCPP_STATE(94.0f, G->ad_ogre_fishd15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:399
void ad_ogre_fishd15 ()
{
	QCPP_ENTERF(12218, 2);
	// void() ad_ogre_fishd15=[ $paind15, ad_ogre_fishd16 ] {};
	QCPP_STATE(95.0f, G->ad_ogre_fishd16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:400
void ad_ogre_fishd16 ()
{
	QCPP_ENTERF(12219, 33);
	// void() ad_ogre_fishd16=[ $paind16, ad_ogre_run1 ] {
	QCPP_STATE(96.0f, G->ad_ogre_run1);
	// self.flags = self.flags | ad_FL_MONSTER;
	QSETF(G->self, fld::flags, 542935, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 542938, E(G->self)->max_health);
	// self.takedamage = ad_DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 542940, G->TRUE_);
	// self.ad_noradiusdmg = ad_FALSE;
	QSETF(G->self, fld::ad_noradiusdmg, 542942, 0.0f);
	// self.use = ad_monster_use;
	QSETI(G->self, fld::use, 542944, G->ad_monster_use);
	// self.ad_pain_flinch = 200;
	QSETF(G->self, fld::ad_pain_flinch, 542946, 200.0f);
	// self.ad_pain_timeout = 3;
	QSETF(G->self, fld::ad_pain_timeout, 542948, 3.0f);
	// self.ad_th_stand = ad_ogre_stand1;
	QSETI(G->self, fld::ad_th_stand, 542950, G->ad_ogre_stand1);
	// self.ad_th_walk = ad_ogre_walk1;
	QSETI(G->self, fld::ad_th_walk, 542952, G->ad_ogre_walk1);
	// self.ad_th_run = ad_ogre_run1;
	QSETI(G->self, fld::ad_th_run, 542954, G->ad_ogre_run1);
	// self.ad_th_melee = ad_ogre_melee;
	QSETI(G->self, fld::ad_th_melee, 542956, G->ad_ogre_melee);
	// self.ad_th_missile = ad_ogre_shoot1;
	QSETI(G->self, fld::ad_th_missile, 542958, G->ad_ogre_shoot1);
	// self.ad_th_pain = ad_ogre_pain;
	QSETI(G->self, fld::ad_th_pain, 542960, G->ad_ogre_pain);
	// self.ad_th_die = ad_ogre_die;
	QSETI(G->self, fld::ad_th_die, 542962, G->ad_ogre_die);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:424
void ad_ogre_fishwakeup ()
{
	QCPP_ENTERF(12220, 3);
	// self.use = ad_SUB_Null; // Stop re-triggering
	QSETI(G->self, fld::use, 542965, G->ad_SUB_Null);
	// ad_monster_sightsound(); // Classic wakeup sound
	qc::ad_monster_sightsound();
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 542968, 0.0f);
	// self.ad_pain_finished = time + 2;
	QSETF(G->self, fld::ad_pain_finished, 542971, G->time + 2.0f);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 542979, 0.0f);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 542982, 0.0f);
	}
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.ad_target2, self);
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->self);
		// self.ad_target2 = "";
		QSETI(G->self, fld::ad_target2, 542990, QSTR(53425, ""));
	}
	// setmodel(self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.frame = $paind6; // Has to be set after model change
	QSETF(G->self, fld::frame, 542995, 86.0f);
	// setorigin(self, self.pos1);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// ad_ogre_fishd6();
	qc::ad_ogre_fishd6();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:458
void ad_monster_ogre_precache ()
{
	QCPP_ENTERF(12221, 14);
	int t0;
	// self.mdl = "progs/mon_ogre.mdl";  // ID + Rogue Ogre
	QSETI(G->self, fld::mdl, 543006, QSTR(68740, "progs/mon_ogre.mdl"));
	// self.ad_headmdl = "progs/h_ogre.mdl";
	QSETI(G->self, fld::ad_headmdl, 543008, QSTR(53709, "progs/h_ogre.mdl"));
	// self.ad_gib1mdl = "progs/w_chainsaw.mdl"; // Chainsaw
	QSETI(G->self, fld::ad_gib1mdl, 543010, QSTR(68741, "progs/w_chainsaw.mdl"));
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl"; // Left foot
	QSETI(G->self, fld::ad_gib2mdl, 543012, QSTR(68742, "progs/gib_ogfoot1.mdl"));
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl"; // Right foot
	QSETI(G->self, fld::ad_gib3mdl, 543014, QSTR(68743, "progs/gib_ogfoot2.mdl"));
	// self.ad_gib4mdl = "progs/w_ogregl.mdl"; // Grenade Launcher
	QSETI(G->self, fld::ad_gib4mdl, 543016, QSTR(68744, "progs/w_ogregl.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (self.ad_gib4mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib4mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	QSETF(G->self, fld::ad_gib1sound, 543032, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETI(G->self, fld::ad_gib1mdl, 543038, E(G->self)->ad_gib4mdl);
	}
	// self.ad_gib4mdl = "";
	QSETI(G->self, fld::ad_gib4mdl, 543040, QSTR(53425, ""));
	// self.ad_idle_sound = "ogre/ogidle.wav";
	QSETI(G->self, fld::ad_idle_sound, 543042, QSTR(55578, "ogre/ogidle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	QSETI(G->self, fld::ad_idle_soundcom, 543046, QSTR(55579, "ogre/ogidle2.wav"));
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom));
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 543050, QSTR(55580, "ogre/ogpain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_death_sound = "ogre/ogdth.wav";
	QSETI(G->self, fld::ad_death_sound, 543054, QSTR(55577, "ogre/ogdth.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound ("ogre/ogdrag.wav");
	QBUILTIN(qb::precache_sound, QSTR(53625, "ogre/ogdrag.wav"));
	// precache_sound ("ogre/ogsawatk.wav");
	QBUILTIN(qb::precache_sound, QSTR(55581, "ogre/ogsawatk.wav"));
	// self.ad_sight_sound = "ogre/ogwake.wav";
	QSETI(G->self, fld::ad_sight_sound, 543062, QSTR(53628, "ogre/ogwake.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.spawnflags & ad_MON_OGRE_NAIL) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model (ad_MODEL_PROJ_NGRED);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NGRED);
		// precache_sound("ogre/nail_fire.wav");
		QBUILTIN(qb::precache_sound, QSTR(68739, "ogre/nail_fire.wav"));
		// if (self.ad_attack_count < 1) self.ad_attack_count = 5;
		if (E(G->self)->ad_attack_count < 1.0f)
		{
			QSETF(G->self, fld::ad_attack_count, 543077, 5.0f);
		}
		// if (self.ad_poisonous) {
	}
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 543083, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADEGRN);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:514
void ad_monster_ogre ()
{
	QCPP_ENTERF(12222, 1);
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
	// ad_monster_ogre_precache();
	qc::ad_monster_ogre_precache();
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 543097, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 543099, 0.0f);
	// if (ad_CheckZeroVector(self.ad_idmins)) self.ad_idmins = ad_VEC_HULL2_MIN;
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_idmins) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_idmins, 543105, G->VEC_HULL2_MIN_);
	}
	// if (ad_CheckZeroVector(self.ad_idmaxs)) self.ad_idmaxs = ad_VEC_HULL2_MAX;
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_idmaxs) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_idmaxs, 543111, G->VEC_HULL2_MAX_);
	}
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 543116, G->AID_PLASMA_);
	}
	// self.ad_gibhealth = -80;
	QSETF(G->self, fld::ad_gibhealth, 543118, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 543120, 0.0f);
	// self.ad_pain_flinch = 30;    // Low pain flinch
	QSETF(G->self, fld::ad_pain_flinch, 543122, 30.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 543124, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small sounding feet
	QSETF(G->self, fld::ad_steptype, 543126, G->TRUE_);
	// self.ad_attack_explosive = ad_TRUE;  // Has explosive attack
	QSETF(G->self, fld::ad_attack_explosive, 543128, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEOGRE; // Chainsaw range
	QSETF(G->self, fld::ad_meleerange, 543130, G->VR_SHOVE_MINSPEED_);
	// self.ad_no_zaware = ad_TRUE;    // Always NOT zware
	QSETF(G->self, fld::ad_no_zaware, 543132, G->TRUE_);
	// self.ad_attack_offset = '24 0 20';  // Run + Gun vector
	QSETV3(G->self, fld::ad_attack_offset, 543134, glm::vec3(24.0f, 0.0f, 20.0f));
	// self.ad_deathstring = " was destroyed by an Ogre\n";
	QSETI(G->self, fld::ad_deathstring, 543136, QSTR(56660, " was destroyed by an Ogre\n"));
	// if (self.health < 1) self.health = ad_HP_MONOGRE;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 543141, G->MAX_CHARMER_DISTANCE_);
	}
	// if (self.spawnflags & ad_MON_OGRE_GREEN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_OGRE_GRNUPG;
		QSETF(G->self, fld::health, 543149, E(G->self)->health + G->MG3_BASE_HEALTH_);
		// self.skin = 1;
		QSETF(G->self, fld::skin, 543151, 1.0f);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 543153, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 543155, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 543157, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 543159, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 543161, G->ad_OgreCheckAttack);
	// self.ad_th_stand = ad_ogre_stand1;
	QSETI(G->self, fld::ad_th_stand, 543163, G->ad_ogre_stand1);
	// self.ad_th_walk = ad_ogre_walk1;
	QSETI(G->self, fld::ad_th_walk, 543165, G->ad_ogre_walk1);
	// self.ad_th_run = ad_ogre_run1;
	QSETI(G->self, fld::ad_th_run, 543167, G->ad_ogre_run1);
	// self.ad_th_melee = ad_ogre_melee;
	QSETI(G->self, fld::ad_th_melee, 543169, G->ad_ogre_melee);
	// self.ad_th_missile = ad_ogre_shoot1;
	QSETI(G->self, fld::ad_th_missile, 543171, G->ad_ogre_shoot1);
	// self.ad_th_pain = ad_ogre_pain;
	QSETI(G->self, fld::ad_th_pain, 543173, G->ad_ogre_pain);
	// self.ad_th_die = ad_ogre_die;
	QSETI(G->self, fld::ad_th_die, 543175, G->ad_ogre_die);
	// self.ad_th_wakeup = ad_ogre_wakeup1;
	QSETI(G->self, fld::ad_th_wakeup, 543177, G->ad_ogre_wakeup1);
	// if (self.spawnflags & ad_MON_OGRE_NAIL) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ammo_nails < 0) self.ammo_nails = 0;
		if (E(G->self)->ammo_nails < 0.0f)
		{
			QSETF(G->self, fld::ammo_nails, 543186, 0.0f);
			// else if (self.ammo_nails == 0) self.ammo_nails = 5;
		}
		else if (E(G->self)->ammo_nails == 0.0f)
		{
			QSETF(G->self, fld::ammo_nails, 543192, 5.0f);
		}
		// self.ad_th_missile = ad_ogre_nail1;
		QSETI(G->self, fld::ad_th_missile, 543194, G->ad_ogre_nail1);
		// else {
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	else
	{
		if (E(G->self)->ammo_rockets < 0.0f)
		{
			QSETF(G->self, fld::ammo_rockets, 543200, 0.0f);
			// else if (self.ammo_rockets == 0) self.ammo_rockets = 2;
		}
		else if (E(G->self)->ammo_rockets == 0.0f)
		{
			QSETF(G->self, fld::ammo_rockets, 543206, 2.0f);
		}
		// self.ad_th_missile = ad_ogre_shoot1;
		QSETI(G->self, fld::ad_th_missile, 543208, G->ad_ogre_shoot1);
		// self.ad_classtype = ad_CT_MONOGRE;  // Old style ogre
	}
	QSETF(G->self, fld::ad_classtype, 543210, G->ad_CT_MONOGRE);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	QSETF(G->self, fld::ad_classgroup, 543212, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 543214, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:581
void ad_monster_ogre_marksman ()
{
	QCPP_ENTERF(12223, 1);
	// void() ad_monster_ogre_marksman = { ad_monster_ogre (); };
	QCPP_CALL(543218, 0, qct::ad_monster_ogre);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogre.qc:585
void ad_monster_ogre_flak ()
{
	QCPP_ENTERF(12224, 5);
	// self.spawnflags = self.spawnflags | ad_MON_OGRE_NAIL;
	QSETF(G->self, fld::spawnflags, 543222, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
	// ad_monster_ogre ();
	qc::ad_monster_ogre();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ogre_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_stand1 ();
	QCPP_DONEG();
}
void ad_ogre_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_stand2 ();
	QCPP_DONEG();
}
void ad_ogre_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_stand3 ();
	QCPP_DONEG();
}
void ad_ogre_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_stand4 ();
	QCPP_DONEG();
}
void ad_ogre_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_stand5 ();
	QCPP_DONEG();
}
void ad_ogre_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_stand6 ();
	QCPP_DONEG();
}
void ad_ogre_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_stand7 ();
	QCPP_DONEG();
}
void ad_ogre_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_stand8 ();
	QCPP_DONEG();
}
void ad_ogre_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_stand9 ();
	QCPP_DONEG();
}
void ad_ogre_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk1 ();
	QCPP_DONEG();
}
void ad_ogre_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk2 ();
	QCPP_DONEG();
}
void ad_ogre_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk3 ();
	QCPP_DONEG();
}
void ad_ogre_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk4 ();
	QCPP_DONEG();
}
void ad_ogre_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk5 ();
	QCPP_DONEG();
}
void ad_ogre_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk6 ();
	QCPP_DONEG();
}
void ad_ogre_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk7 ();
	QCPP_DONEG();
}
void ad_ogre_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk8 ();
	QCPP_DONEG();
}
void ad_ogre_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk9 ();
	QCPP_DONEG();
}
void ad_ogre_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk10 ();
	QCPP_DONEG();
}
void ad_ogre_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk11 ();
	QCPP_DONEG();
}
void ad_ogre_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk12 ();
	QCPP_DONEG();
}
void ad_ogre_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk13 ();
	QCPP_DONEG();
}
void ad_ogre_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk14 ();
	QCPP_DONEG();
}
void ad_ogre_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk15 ();
	QCPP_DONEG();
}
void ad_ogre_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_walk16 ();
	QCPP_DONEG();
}
void ad_ogre_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_run1 ();
	QCPP_DONEG();
}
void ad_ogre_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_run2 ();
	QCPP_DONEG();
}
void ad_ogre_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_run3 ();
	QCPP_DONEG();
}
void ad_ogre_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_run4 ();
	QCPP_DONEG();
}
void ad_ogre_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_run5 ();
	QCPP_DONEG();
}
void ad_ogre_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_run6 ();
	QCPP_DONEG();
}
void ad_ogre_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_run7 ();
	QCPP_DONEG();
}
void ad_ogre_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_run8 ();
	QCPP_DONEG();
}
void ad_chainsaw ()
{
	float *const qg = qcvm->globals;
	qc::ad_chainsaw (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ogre_swing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing1 ();
	QCPP_DONEG();
}
void ad_ogre_swing2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing2 ();
	QCPP_DONEG();
}
void ad_ogre_swing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing3 ();
	QCPP_DONEG();
}
void ad_ogre_swing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing4 ();
	QCPP_DONEG();
}
void ad_ogre_swing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing5 ();
	QCPP_DONEG();
}
void ad_ogre_swing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing6 ();
	QCPP_DONEG();
}
void ad_ogre_swing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing7 ();
	QCPP_DONEG();
}
void ad_ogre_swing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing8 ();
	QCPP_DONEG();
}
void ad_ogre_swing9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing9 ();
	QCPP_DONEG();
}
void ad_ogre_swing10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing10 ();
	QCPP_DONEG();
}
void ad_ogre_swing11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing11 ();
	QCPP_DONEG();
}
void ad_ogre_swing12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing12 ();
	QCPP_DONEG();
}
void ad_ogre_swing13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing13 ();
	QCPP_DONEG();
}
void ad_ogre_swing14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_swing14 ();
	QCPP_DONEG();
}
void ad_ogre_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash1 ();
	QCPP_DONEG();
}
void ad_ogre_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash2 ();
	QCPP_DONEG();
}
void ad_ogre_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash3 ();
	QCPP_DONEG();
}
void ad_ogre_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash4 ();
	QCPP_DONEG();
}
void ad_ogre_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash5 ();
	QCPP_DONEG();
}
void ad_ogre_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash6 ();
	QCPP_DONEG();
}
void ad_ogre_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash7 ();
	QCPP_DONEG();
}
void ad_ogre_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash8 ();
	QCPP_DONEG();
}
void ad_ogre_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash9 ();
	QCPP_DONEG();
}
void ad_ogre_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash10 ();
	QCPP_DONEG();
}
void ad_ogre_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash11 ();
	QCPP_DONEG();
}
void ad_ogre_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash12 ();
	QCPP_DONEG();
}
void ad_ogre_smash13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash13 ();
	QCPP_DONEG();
}
void ad_ogre_smash14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_smash14 ();
	QCPP_DONEG();
}
void ad_ogre_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_melee ();
	QCPP_DONEG();
}
void ad_OgreFireNails ()
{
	float *const qg = qcvm->globals;
	qc::ad_OgreFireNails ();
	QCPP_DONEG();
}
void ad_ogre_shoot1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_shoot1 ();
	QCPP_DONEG();
}
void ad_ogre_shoot2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_shoot2 ();
	QCPP_DONEG();
}
void ad_ogre_shoot3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_shoot3 ();
	QCPP_DONEG();
}
void ad_ogre_shoot4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_shoot4 ();
	QCPP_DONEG();
}
void ad_ogre_shoot5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_shoot5 ();
	QCPP_DONEG();
}
void ad_ogre_shoot6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_shoot6 ();
	QCPP_DONEG();
}
void ad_ogre_shoot7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_shoot7 ();
	QCPP_DONEG();
}
void ad_ogre_nail1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_nail1 ();
	QCPP_DONEG();
}
void ad_ogre_nail2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_nail2 ();
	QCPP_DONEG();
}
void ad_ogre_nail3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_nail3 ();
	QCPP_DONEG();
}
void ad_ogre_nail4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_nail4 ();
	QCPP_DONEG();
}
void ad_ogre_nail5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_nail5 ();
	QCPP_DONEG();
}
void ad_ogre_nail6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_nail6 ();
	QCPP_DONEG();
}
void ad_ogre_nail7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_nail7 ();
	QCPP_DONEG();
}
void ad_ogre_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_pain1 ();
	QCPP_DONEG();
}
void ad_ogre_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_pain2 ();
	QCPP_DONEG();
}
void ad_ogre_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_pain3 ();
	QCPP_DONEG();
}
void ad_ogre_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_pain4 ();
	QCPP_DONEG();
}
void ad_ogre_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_pain5 ();
	QCPP_DONEG();
}
void ad_ogre_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_painb1 ();
	QCPP_DONEG();
}
void ad_ogre_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_painb2 ();
	QCPP_DONEG();
}
void ad_ogre_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_painb3 ();
	QCPP_DONEG();
}
void ad_ogre_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_painc1 ();
	QCPP_DONEG();
}
void ad_ogre_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_painc2 ();
	QCPP_DONEG();
}
void ad_ogre_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_painc3 ();
	QCPP_DONEG();
}
void ad_ogre_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_painc4 ();
	QCPP_DONEG();
}
void ad_ogre_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_painc5 ();
	QCPP_DONEG();
}
void ad_ogre_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_painc6 ();
	QCPP_DONEG();
}
void ad_ogre_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind1 ();
	QCPP_DONEG();
}
void ad_ogre_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind2 ();
	QCPP_DONEG();
}
void ad_ogre_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind3 ();
	QCPP_DONEG();
}
void ad_ogre_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind4 ();
	QCPP_DONEG();
}
void ad_ogre_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind5 ();
	QCPP_DONEG();
}
void ad_ogre_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind6 ();
	QCPP_DONEG();
}
void ad_ogre_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind7 ();
	QCPP_DONEG();
}
void ad_ogre_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind8 ();
	QCPP_DONEG();
}
void ad_ogre_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind9 ();
	QCPP_DONEG();
}
void ad_ogre_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind10 ();
	QCPP_DONEG();
}
void ad_ogre_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind11 ();
	QCPP_DONEG();
}
void ad_ogre_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind12 ();
	QCPP_DONEG();
}
void ad_ogre_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind13 ();
	QCPP_DONEG();
}
void ad_ogre_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind14 ();
	QCPP_DONEG();
}
void ad_ogre_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind15 ();
	QCPP_DONEG();
}
void ad_ogre_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paind16 ();
	QCPP_DONEG();
}
void ad_ogre_paine1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine1 ();
	QCPP_DONEG();
}
void ad_ogre_paine2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine2 ();
	QCPP_DONEG();
}
void ad_ogre_paine3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine3 ();
	QCPP_DONEG();
}
void ad_ogre_paine4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine4 ();
	QCPP_DONEG();
}
void ad_ogre_paine5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine5 ();
	QCPP_DONEG();
}
void ad_ogre_paine6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine6 ();
	QCPP_DONEG();
}
void ad_ogre_paine7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine7 ();
	QCPP_DONEG();
}
void ad_ogre_paine8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine8 ();
	QCPP_DONEG();
}
void ad_ogre_paine9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine9 ();
	QCPP_DONEG();
}
void ad_ogre_paine10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine10 ();
	QCPP_DONEG();
}
void ad_ogre_paine11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine11 ();
	QCPP_DONEG();
}
void ad_ogre_paine12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine12 ();
	QCPP_DONEG();
}
void ad_ogre_paine13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine13 ();
	QCPP_DONEG();
}
void ad_ogre_paine14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine14 ();
	QCPP_DONEG();
}
void ad_ogre_paine15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_paine15 ();
	QCPP_DONEG();
}
void ad_ogre_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_ogre_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die1 ();
	QCPP_DONEG();
}
void ad_ogre_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die2 ();
	QCPP_DONEG();
}
void ad_ogre_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die3 ();
	QCPP_DONEG();
}
void ad_ogre_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die4 ();
	QCPP_DONEG();
}
void ad_ogre_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die5 ();
	QCPP_DONEG();
}
void ad_ogre_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die6 ();
	QCPP_DONEG();
}
void ad_ogre_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die7 ();
	QCPP_DONEG();
}
void ad_ogre_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die8 ();
	QCPP_DONEG();
}
void ad_ogre_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die9 ();
	QCPP_DONEG();
}
void ad_ogre_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die10 ();
	QCPP_DONEG();
}
void ad_ogre_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die11 ();
	QCPP_DONEG();
}
void ad_ogre_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die12 ();
	QCPP_DONEG();
}
void ad_ogre_die13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die13 ();
	QCPP_DONEG();
}
void ad_ogre_die14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die14 ();
	QCPP_DONEG();
}
void ad_ogre_bdie1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie1 ();
	QCPP_DONEG();
}
void ad_ogre_bdie2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie2 ();
	QCPP_DONEG();
}
void ad_ogre_bdie3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie3 ();
	QCPP_DONEG();
}
void ad_ogre_bdie4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie4 ();
	QCPP_DONEG();
}
void ad_ogre_bdie5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie5 ();
	QCPP_DONEG();
}
void ad_ogre_bdie6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie6 ();
	QCPP_DONEG();
}
void ad_ogre_bdie7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie7 ();
	QCPP_DONEG();
}
void ad_ogre_bdie8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie8 ();
	QCPP_DONEG();
}
void ad_ogre_bdie9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie9 ();
	QCPP_DONEG();
}
void ad_ogre_bdie10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_bdie10 ();
	QCPP_DONEG();
}
void ad_ogre_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_die ();
	QCPP_DONEG();
}
void ad_ogre_wakeup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_wakeup1 ();
	QCPP_DONEG();
}
void ad_ogre_wakeup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_wakeup2 ();
	QCPP_DONEG();
}
void ad_ogre_wakeup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_wakeup3 ();
	QCPP_DONEG();
}
void ad_ogre_wakeup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_wakeup4 ();
	QCPP_DONEG();
}
void ad_ogre_wakeup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_wakeup5 ();
	QCPP_DONEG();
}
void ad_ogre_wakeup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_wakeup6 ();
	QCPP_DONEG();
}
void ad_ogre_wakeup7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_wakeup7 ();
	QCPP_DONEG();
}
void ad_ogre_wakeup8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_wakeup8 ();
	QCPP_DONEG();
}
void ad_ogre_wakeup9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_wakeup9 ();
	QCPP_DONEG();
}
void ad_ogre_fishd6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd6 ();
	QCPP_DONEG();
}
void ad_ogre_fishd7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd7 ();
	QCPP_DONEG();
}
void ad_ogre_fishd8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd8 ();
	QCPP_DONEG();
}
void ad_ogre_fishd9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd9 ();
	QCPP_DONEG();
}
void ad_ogre_fishd10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd10 ();
	QCPP_DONEG();
}
void ad_ogre_fishd11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd11 ();
	QCPP_DONEG();
}
void ad_ogre_fishd12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd12 ();
	QCPP_DONEG();
}
void ad_ogre_fishd13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd13 ();
	QCPP_DONEG();
}
void ad_ogre_fishd14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd14 ();
	QCPP_DONEG();
}
void ad_ogre_fishd15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd15 ();
	QCPP_DONEG();
}
void ad_ogre_fishd16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishd16 ();
	QCPP_DONEG();
}
void ad_ogre_fishwakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishwakeup ();
	QCPP_DONEG();
}
void ad_monster_ogre_precache ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_ogre_precache ();
	QCPP_DONEG();
}
void ad_monster_ogre ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_ogre ();
	QCPP_DONEG();
}
void ad_monster_ogre_marksman ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_ogre_marksman ();
	QCPP_DONEG();
}
void ad_monster_ogre_flak ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_ogre_flak ();
	QCPP_DONEG();
}
} // namespace qct
