// ad_mon_pyro.cpp -- the game code of QuakeC's ad/ad_mon_pyro.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_pyro.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int ad_attack_finished = 3034;
constexpr int cnt = 519;
constexpr int frame = 30;
constexpr int velocity_z = 18;
constexpr int nextthink = 46;
constexpr int ad_classtype = 3226;
constexpr int classname = 28;
constexpr int owner = 95;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int ad_attack_speed = 3422;
constexpr int movedir = 96;
constexpr int angles_z = 21;
constexpr int effects = 32;
constexpr int think = 44;
constexpr int touch = 42;
constexpr int lip = 528;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib1skin = 3786;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int yaw_speed = 86;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_attack_offset = 3428;
constexpr int ammo_nails = 55;
constexpr int ad_randomskin = 3382;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_gib1sound = 3794;
constexpr int ad_gibtype = 3819;
constexpr int ammo_shells = 54;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_reflectnails = 3409;
} // namespace fld
namespace qb
{
constexpr int cvar = 38;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int pointcontents = 36;
constexpr int particleeffectnum = 9676;
constexpr int pointparticles = 9677;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_pyro.qc:38
void ad_pyro_soundreset ()
{
	QCPP_ENTERF(16827, 3);
	// if (self.ad_attack_finished > time)
	if (E(G->self)->ad_attack_finished > G->time)
	{
		// sound (self, ad_CHAN_WEAPON, self.noise4, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->noise4)), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound (self, ad_CHAN_WEAPON, ad_SOUND_EMPTY, 0, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_EMPTY, 0.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:47
void ad_pyro_stand1 ()
{
	QCPP_ENTERF(16828, 2);
	// void() ad_pyro_stand1 =[ $stand1, ad_pyro_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_pyro_stand2);
	QCPP_CALL(578033, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(578034, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:48
void ad_pyro_stand2 ()
{
	QCPP_ENTERF(16829, 2);
	// void() ad_pyro_stand2 =[ $stand2, ad_pyro_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_pyro_stand3);
	QCPP_CALL(578037, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:49
void ad_pyro_stand3 ()
{
	QCPP_ENTERF(16830, 2);
	// void() ad_pyro_stand3 =[ $stand3, ad_pyro_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_pyro_stand4);
	QCPP_CALL(578040, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:50
void ad_pyro_stand4 ()
{
	QCPP_ENTERF(16831, 2);
	// void() ad_pyro_stand4 =[ $stand4, ad_pyro_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_pyro_stand5);
	QCPP_CALL(578043, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:51
void ad_pyro_stand5 ()
{
	QCPP_ENTERF(16832, 2);
	// void() ad_pyro_stand5 =[ $stand5, ad_pyro_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_pyro_stand6);
	QCPP_CALL(578046, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:52
void ad_pyro_stand6 ()
{
	QCPP_ENTERF(16833, 2);
	// void() ad_pyro_stand6 =[ $stand6, ad_pyro_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_pyro_stand7);
	QCPP_CALL(578049, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:53
void ad_pyro_stand7 ()
{
	QCPP_ENTERF(16834, 2);
	// void() ad_pyro_stand7 =[ $stand7, ad_pyro_stand1 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_pyro_stand1);
	QCPP_CALL(578052, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:56
void ad_pyro_walk1 ()
{
	QCPP_ENTERF(16835, 2);
	// void() ad_pyro_walk1 =[ $walk1,  ad_pyro_walk2 ] {ad_monster_idle_sound();ad_ai_walk(2);};
	QCPP_STATE(7.0f, G->ad_pyro_walk2);
	QCPP_CALL(578055, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(578057, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:57
void ad_pyro_walk2 ()
{
	QCPP_ENTERF(16836, 3);
	// void() ad_pyro_walk2 =[ $walk2,  ad_pyro_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(8.0f, G->ad_pyro_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(578061, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(578063, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:58
void ad_pyro_walk3 ()
{
	QCPP_ENTERF(16837, 3);
	// void() ad_pyro_walk3 =[ $walk3,  ad_pyro_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(9.0f, G->ad_pyro_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(578067, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:59
void ad_pyro_walk4 ()
{
	QCPP_ENTERF(16838, 3);
	// void() ad_pyro_walk4 =[ $walk4,  ad_pyro_walk5 ] {ad_ai_walk(3);};
	QCPP_STATE(10.0f, G->ad_pyro_walk5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(578071, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:60
void ad_pyro_walk5 ()
{
	QCPP_ENTERF(16839, 3);
	// void() ad_pyro_walk5 =[ $walk5,  ad_pyro_walk6 ] {ad_ai_walk(1);};
	QCPP_STATE(11.0f, G->ad_pyro_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(578075, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:61
void ad_pyro_walk6 ()
{
	QCPP_ENTERF(16840, 3);
	// void() ad_pyro_walk6 =[ $walk6,  ad_pyro_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(12.0f, G->ad_pyro_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(578079, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:62
void ad_pyro_walk7 ()
{
	QCPP_ENTERF(16841, 3);
	// void() ad_pyro_walk7 =[ $walk7,  ad_pyro_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(13.0f, G->ad_pyro_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(578083, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:63
void ad_pyro_walk8 ()
{
	QCPP_ENTERF(16842, 3);
	// void() ad_pyro_walk8 =[ $walk8,  ad_pyro_walk9 ] {ad_ai_walk(1);};
	QCPP_STATE(14.0f, G->ad_pyro_walk9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(578087, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:64
void ad_pyro_walk9 ()
{
	QCPP_ENTERF(16843, 3);
	// void() ad_pyro_walk9 =[ $walk9,  ad_pyro_walk10 ] {ad_ai_walk(2);};
	QCPP_STATE(15.0f, G->ad_pyro_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(578091, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:65
void ad_pyro_walk10 ()
{
	QCPP_ENTERF(16844, 3);
	// void() ad_pyro_walk10 =[ $walk10, ad_pyro_walk11 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(16.0f, G->ad_pyro_walk11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(578095, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(578097, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:66
void ad_pyro_walk11 ()
{
	QCPP_ENTERF(16845, 3);
	// void() ad_pyro_walk11 =[ $walk11, ad_pyro_walk12 ] {ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_pyro_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(578101, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:67
void ad_pyro_walk12 ()
{
	QCPP_ENTERF(16846, 3);
	// void() ad_pyro_walk12 =[ $walk12, ad_pyro_walk13 ] {ad_ai_walk(1);};
	QCPP_STATE(18.0f, G->ad_pyro_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(578105, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:68
void ad_pyro_walk13 ()
{
	QCPP_ENTERF(16847, 3);
	// void() ad_pyro_walk13 =[ $walk13, ad_pyro_walk14 ] {ad_ai_walk(2);};
	QCPP_STATE(19.0f, G->ad_pyro_walk14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(578109, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:69
void ad_pyro_walk14 ()
{
	QCPP_ENTERF(16848, 3);
	// void() ad_pyro_walk14 =[ $walk14, ad_pyro_walk15 ] {ad_ai_walk(3);};
	QCPP_STATE(20.0f, G->ad_pyro_walk15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(578113, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:70
void ad_pyro_walk15 ()
{
	QCPP_ENTERF(16849, 3);
	// void() ad_pyro_walk15 =[ $walk15, ad_pyro_walk16 ] {ad_ai_walk(4);};
	QCPP_STATE(21.0f, G->ad_pyro_walk16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(578117, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:71
void ad_pyro_walk16 ()
{
	QCPP_ENTERF(16850, 3);
	// void() ad_pyro_walk16 =[ $walk16, ad_pyro_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(22.0f, G->ad_pyro_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(578121, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:75
void ad_pyro_run1 ()
{
	QCPP_ENTERF(16851, 2);
	// void() ad_pyro_run1 =[ $run1, ad_pyro_run2 ] {ad_monster_idle_sound(); ad_ai_run(18 * ad_pyro_RUN_SPEED);};
	QCPP_STATE(23.0f, G->ad_pyro_run2);
	QCPP_CALL(578124, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 27.0f;
	QCPP_CALL(578126, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:76
void ad_pyro_run2 ()
{
	QCPP_ENTERF(16852, 3);
	// void() ad_pyro_run2 =[ $run2, ad_pyro_run3 ] {ad_ai_run(14 * ad_pyro_RUN_SPEED);};
	QCPP_STATE(24.0f, G->ad_pyro_run3);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(578130, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:77
void ad_pyro_run3 ()
{
	QCPP_ENTERF(16853, 3);
	// void() ad_pyro_run3 =[ $run3, ad_pyro_run4 ] {ad_ai_run(7 * ad_pyro_RUN_SPEED);};
	QCPP_STATE(25.0f, G->ad_pyro_run4);
	F(OFS_PARM0) = 10.5f;
	QCPP_CALL(578134, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:78
void ad_pyro_run4 ()
{
	QCPP_ENTERF(16854, 3);
	// void() ad_pyro_run4 =[ $run4, ad_pyro_run5 ] {ad_ai_run(12 * ad_pyro_RUN_SPEED);};
	QCPP_STATE(26.0f, G->ad_pyro_run5);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(578138, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:79
void ad_pyro_run5 ()
{
	QCPP_ENTERF(16855, 3);
	// void() ad_pyro_run5 =[ $run5, ad_pyro_run6 ] {ad_ai_run(14 * ad_pyro_RUN_SPEED);};
	QCPP_STATE(27.0f, G->ad_pyro_run6);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(578142, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:80
void ad_pyro_run6 ()
{
	QCPP_ENTERF(16856, 3);
	// void() ad_pyro_run6 =[ $run6, ad_pyro_run7 ] {ad_ai_run(14 * ad_pyro_RUN_SPEED);};
	QCPP_STATE(28.0f, G->ad_pyro_run7);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(578146, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:81
void ad_pyro_run7 ()
{
	QCPP_ENTERF(16857, 3);
	// void() ad_pyro_run7 =[ $run7, ad_pyro_run8 ] {ad_ai_run(7 * ad_pyro_RUN_SPEED);};
	QCPP_STATE(29.0f, G->ad_pyro_run8);
	F(OFS_PARM0) = 10.5f;
	QCPP_CALL(578150, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:82
void ad_pyro_run8 ()
{
	QCPP_ENTERF(16858, 3);
	// void() ad_pyro_run8 =[ $run8, ad_pyro_run1 ] {ad_ai_run(11 * ad_pyro_RUN_SPEED);};
	QCPP_STATE(30.0f, G->ad_pyro_run1);
	F(OFS_PARM0) = 16.5f;
	QCPP_CALL(578154, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:88
void ad_pyroflame_touch ()
{
	QCPP_ENTERF(16859, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (other == self.owner) return;
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (other == world || other.solid == ad_SOLID_BSP) VR_ADGun_FlameScorch(self);
	t0 = QI(G->other == G->world);
	if (!t0)
	{
		t1 = E(G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) || t1)
	{
		qc::VR_ADGun_FlameScorch(G->self);
	}
	// if (other.health < 1) return;
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == self.owner.ad_classtype) return; // Pyro proof!
	if (E(G->other)->ad_classtype == E(E(G->self)->owner)->ad_classtype)
	{
		QCPP_LEAVE(); return;
	}
	// if (other != world) self.velocity = self.movedir;
	if (G->other != G->world)
	{
		QSETV3(G->self, fld::velocity, 578193, E(G->self)->movedir);
		// else self.velocity = '0 0 0';
	}
	else
	{
		QSETV3(G->self, fld::velocity, 578196, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.ad_attack_finished = time + 1;
	}
	QSETF(G->self, fld::ad_attack_finished, 578199, G->time + 1.0f);
	// VR_Hit_BeginAs(-1, ad_TRUE);
	qc::VR_Hit_BeginAs(-1.0f, G->TRUE_);
	// if (self.owner.ad_classtype == ad_CT_MONPYRO) {
	if (E(E(G->self)->owner)->ad_classtype == G->ad_CT_MONPYRO)
	{
		// ad_ApplyFireDmg(other, ad_DAMAGE_PYROFLAME, ad_DAMAGE_MONFLAME);
		qc::ad_ApplyFireDmg(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->VR_MELEE_JUMP_);
		// else {
		// if (other.flags & ad_FL_CLIENT) {
	}
	else if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (other.ad_poisoned) ad_T_Damage (other, self, self, ad_DAMAGE_FUMPOISON, ad_DAMARMOR);
		if (E(G->other)->ad_poisoned != 0.0f)
		{
			qc::ad_T_Damage(G->other, G->self, G->self, G->VR_ATT_DAGGER_, G->TRUE_);
			// else ad_PoisonDeBuff(other);
		}
		else
		{
			qc::ad_PoisonDeBuff(G->other);
			// else {
			// ad_T_Damage (other, self, self, ad_DAMAGE_MONFLAME, ad_DAMARMOR);
		}
	}
	else
	{
		qc::ad_T_Damage(G->other, G->self, G->self, G->VR_MELEE_JUMP_, G->TRUE_);
		// if (other.flags & ad_FL_MONSTER) VR_ADGun_Poison(other, self, self.owner, cvar("vr_adgun_fumigator_poison"), cvar("vr_adgun_fumigator_poisontime"));
		if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			QBUILTIN(qb::cvar, QSTR(69372, "vr_adgun_fumigator_poison"));
			t0 = QI(F(OFS_RETURN));
			QBUILTIN(qb::cvar, QSTR(69373, "vr_adgun_fumigator_poisontime"));
			qc::VR_ADGun_Poison(G->other, G->self, QI(QF(E(G->self)->owner)), QF(t0), F(OFS_RETURN));
		}
		// VR_Hit_End();
	}
	qc::VR_Hit_End();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:132
void ad_pyroflame_think ()
{
	QCPP_ENTERF(16860, 3);
	float t0;
	int t1;
	// if (VR_ADGun_FlameDoused(self, 0.1)) { remove(self); return; }
	t0 = qc::VR_ADGun_FlameDoused(G->self, 0.100000001f) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 578263, E(G->self)->cnt + 1.0f);
	// if (self.cnt > 6) remove(self);
	if (E(G->self)->cnt > 6.0f)
	{
		QBUILTIN(qb::remove, G->self);
		// }
		QCPP_LEAVE(); return;
	}
	// self.frame = self.cnt;
	QSETF(G->self, fld::frame, 578272, E(G->self)->cnt);
	// self.velocity_z = self.velocity_z + 10 + (random() * 20);
	t0 = E(G->self)->velocity.z + 10.0f;
	t1 = QI(qbi::random() * 20.0f);
	t0 = t0 + QF(t1);
	QSETF(G->self, fld::velocity_z, 578279, t0);
	// self.velocity = self.velocity - (self.movedir * 0.125);
	QSETV3(G->self, fld::velocity, 578285, E(G->self)->velocity - (E(G->self)->movedir * 0.125f));
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 578288, G->time + 0.100000001f);
	// VR_ADGun_StreamFx(self, self.owner.ad_classtype != ad_CT_MONPYRO); // Quake VR: our fire with it (vr_ad_enemyguns.qc)
	qc::VR_ADGun_StreamFx(G->self, float(E(E(G->self)->owner)->ad_classtype != G->ad_CT_MONPYRO));
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:149
void ad_pyroflame_spawn (glm::vec3 ad_org, glm::vec3 ad_dir)
{
	QCPP_ENTERF(16861, 1);
	float ad_roll, ad_pointc;
	int t0;
	glm::vec3 ad_variance, v0;
	// ad_newmis = spawn();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.ad_classtype = ad_CT_TEMPSTREAM;
	QSETF(G->ad_newmis, fld::ad_classtype, 578299, G->ad_CT_TEMPSTREAM);
	// ad_newmis.classname = "PBurst";
	QSETI(G->ad_newmis, fld::classname, 578301, QSTR(69374, "PBurst"));
	// ad_newmis.owner = self;
	QSETI(G->ad_newmis, fld::owner, 578303, G->self);
	// ad_newmis.frame = ad_newmis.cnt = 0;
	QSETF(G->ad_newmis, fld::cnt, 578305, 0.0f);
	QSETF(G->ad_newmis, fld::frame, 578307, 0.0f);
	// if (self.enemy.flags & ad_FL_MONSTER) ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE;
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->ad_newmis, fld::movetype, 578314, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// else ad_newmis.movetype = ad_MOVETYPE_FLY; // Standard flame size
	}
	else
	{
		QSETF(G->ad_newmis, fld::movetype, 578317, G->AID_LAVA_NAILS_);
		// ad_newmis.solid = ad_SOLID_TRIGGER;   // collision, touch required
	}
	QSETF(G->ad_newmis, fld::solid, 578319, G->TRUE_);
	// if (self.ad_classtype == ad_CT_MONPYRO) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONPYRO)
	{
		// ad_pointc = pointcontents(self.origin);
		ad_pointc = QBUILTINF(qb::pointcontents, E(G->self)->origin);
		// if (ad_pointc <= ad_CONTENT_WATER) {
		if (ad_pointc <= G->CONTENT_WATER_)
		{
			// if (ad_ext_dppart) {
			if (G->ad_ext_dppart != 0.0f)
			{
				// pointparticles(particleeffectnum(ad_DPP_PYROFLAME2), ad_org, ad_dir, 1);
				QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_PYROFLAME2), ad_org, ad_dir, 1.0f);
				// setmodel (ad_newmis, ad_SBURST_FLAMEDP);
				QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_FLAMEDP);
				// else setmodel (ad_newmis, ad_SBURST_SMOKE);
			}
			else
			{
				QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_SMOKE);
				// else {
				// if (ad_ext_dppart) {
			}
		}
		else if (G->ad_ext_dppart != 0.0f)
		{
			// pointparticles(particleeffectnum(ad_DPP_PYROFLAME1), ad_org, ad_dir, 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_PYROFLAME1), ad_org, ad_dir, 1.0f);
			// setmodel (ad_newmis, ad_SBURST_FLAMEDP);
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_FLAMEDP);
			// else setmodel (ad_newmis, ad_SBURST_FLAME);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_FLAME);
			// else {
			// if (ad_ext_dppart) {
		}
	}
	else if (G->ad_ext_dppart != 0.0f)
	{
		// pointparticles(particleeffectnum(ad_DPP_PYROFLAME3), ad_org, ad_dir, 1);
		QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_PYROFLAME3), ad_org, ad_dir, 1.0f);
		// setmodel (ad_newmis, ad_SBURST_POISONDP);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_POISONDP);
		// else setmodel (ad_newmis, ad_SBURST_POISON);
	}
	else
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_POISON);
		// setorigin (ad_newmis, ad_org);
	}
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_variance = ad_vecrand(0,10,ad_TRUE); // +/- 10 on all axis
	ad_variance = qc::ad_vecrand(0.0f, 10.0f, G->TRUE_);
	// ad_newmis.ad_attack_speed = ad_SPEED_PYROFLAME + ad_skill * ad_SPEED_PYROSKILL;
	QSETF(G->ad_newmis, fld::ad_attack_speed, 578393, G->VR_THROW_MISSILE_SPEED_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
	// ad_newmis.movedir = (ad_dir * ad_newmis.ad_attack_speed) + '0 0 -50' + ad_variance;
	v0 = ((ad_dir * E(G->ad_newmis)->ad_attack_speed) + glm::vec3(0.0f, 0.0f, -50.0f)) + ad_variance;
	QSETV3(G->ad_newmis, fld::movedir, 578399, v0);
	// ad_newmis.velocity = ad_newmis.movedir;
	QSETV3(G->ad_newmis, fld::velocity, 578402, E(G->ad_newmis)->movedir);
	// ad_roll = 350 + random() * 20;
	t0 = QI(qbi::random() * 20.0f);
	ad_roll = 350.0f + QF(t0);
	// ad_newmis.angles_z = ad_anglemod(ad_roll);
	F(OFS_RETURN) = qc::ad_anglemod(ad_roll);
	QSETF(G->ad_newmis, fld::angles_z, 578409, F(OFS_RETURN));
	// if (ad_engine == ad_ENG_DPEXT) ad_newmis.effects = ad_newmis.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		QSETF(G->ad_newmis, fld::effects, 578415, E(G->ad_newmis)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// ad_newmis.nextthink = time + 0.1;
	QSETF(G->ad_newmis, fld::nextthink, 578418, G->time + 0.100000001f);
	// ad_newmis.think = ad_pyroflame_think;
	QSETI(G->ad_newmis, fld::think, 578420, G->ad_pyroflame_think);
	// ad_newmis.touch = ad_pyroflame_touch;
	QSETI(G->ad_newmis, fld::touch, 578422, G->ad_pyroflame_touch);
	// VR_ADGun_StreamFx(ad_newmis, self.ad_classtype != ad_CT_MONPYRO);
	qc::VR_ADGun_StreamFx(G->ad_newmis, float(E(G->self)->ad_classtype != G->ad_CT_MONPYRO));
	// VR_ADGun_StreamMuzzle(ad_org, ad_dir, self.ad_classtype != ad_CT_MONPYRO, pointcontents(ad_org) <= ad_CONTENT_WATER);
	t0 = QI(E(G->self)->ad_classtype != G->ad_CT_MONPYRO);
	QBUILTIN(qb::pointcontents, ad_org);
	qc::VR_ADGun_StreamMuzzle(ad_org, ad_dir, QF(t0), float(F(OFS_RETURN) <= G->CONTENT_WATER_));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:222
void ad_pyro_fire ()
{
	QCPP_ENTERF(16862, 3);
	glm::vec3 ad_org, ad_dir, ad_targ_org, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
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
	// ad_pyroflame_spawn(ad_org, ad_dir);
	qc::ad_pyroflame_spawn(ad_org, ad_dir);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:237
void ad_pyro_atk1 ()
{
	QCPP_ENTERF(16863, 2);
	// void() ad_pyro_atk1 =[ $attack1, ad_pyro_atk2 ] {ad_ai_face();};
	QCPP_STATE(31.0f, G->ad_pyro_atk2);
	QCPP_CALL(578473, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:238
void ad_pyro_atk2 ()
{
	QCPP_ENTERF(16864, 2);
	// void() ad_pyro_atk2 =[ $attack3, ad_pyro_atk3 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_pyro_atk3);
	QCPP_CALL(578476, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:239
void ad_pyro_atk3 ()
{
	QCPP_ENTERF(16865, 2);
	// void() ad_pyro_atk3 =[ $attack5, ad_pyro_atk4 ] {ad_ai_face();
	QCPP_STATE(35.0f, G->ad_pyro_atk4);
	qc::ad_ai_face();
	// sound (self, ad_CHAN_WEAPON, self.noise3, 1, ad_ATTN_NORM); // ON
	qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	// ad_pyro_fire();
	qc::ad_pyro_fire();
	// self.ad_attack_finished = time + 0.3;
	QSETF(G->self, fld::ad_attack_finished, 578488, G->time + 0.300000012f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:244
void ad_pyro_atk4 ()
{
	QCPP_ENTERF(16866, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I(86476); // (read before written on a path: the VM's slot)
	// void() ad_pyro_atk4 =[ $attack5, ad_pyro_atk5 ] {ad_ai_face();
	QCPP_STATE(35.0f, G->ad_pyro_atk5);
	qc::ad_ai_face();
	// ad_pyro_fire();
	qc::ad_pyro_fire();
	// if (self.ad_attack_finished > time ||
	t0 = E(G->self)->ad_attack_finished > G->time;
	if (!QI(t0))
	{
		// (ad_range(self.enemy) == ad_RANGE_MELEE && self.enemy.health > 0) )
		F(OFS_RETURN) = qc::ad_range(QI(QF(E(G->self)->enemy)));
		t1 = F(OFS_RETURN) == G->cVR_OffHand;
		if (QI(t1))
		{
			t2 = QI(E(E(G->self)->enemy)->health > 0.0f);
		}
		t1 = t1 && QF(t2);
	}
	if (t0 || t1)
	{
		// self.think = ad_pyro_atk4;
		QSETI(G->self, fld::think, 578507, G->ad_pyro_atk4);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:250
void ad_pyro_atk5 ()
{
	QCPP_ENTERF(16867, 2);
	// void() ad_pyro_atk5 =[ $attack10, ad_pyro_run1 ] {ad_ai_face();
	QCPP_STATE(40.0f, G->ad_pyro_run1);
	QCPP_CALL(578511, 0, qct::ad_ai_face);
	// sound (self, ad_CHAN_WEAPON, self.noise4, 1, ad_ATTN_NORM); // OFF
	F(OFS_PARM2) = QF(E(G->self)->noise4);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(578517, 5, qct::sound);
	// ad_SUB_CheckRefire (ad_pyro_atk1);
	I(OFS_PARM0) = G->ad_pyro_atk1;
	QCPP_CALL(578519, 1, qct::ad_SUB_CheckRefire);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:256
void ad_pyro_paina1 ()
{
	QCPP_ENTERF(16868, 2);
	// void() ad_pyro_paina1 =[ $paina1, ad_pyro_paina2 ] {};
	QCPP_STATE(66.0f, G->ad_pyro_paina2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:257
void ad_pyro_paina2 ()
{
	QCPP_ENTERF(16869, 2);
	// void() ad_pyro_paina2 =[ $paina2, ad_pyro_paina3 ] {};
	QCPP_STATE(67.0f, G->ad_pyro_paina3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:258
void ad_pyro_paina3 ()
{
	QCPP_ENTERF(16870, 2);
	// void() ad_pyro_paina3 =[ $paina3, ad_pyro_paina4 ] {};
	QCPP_STATE(68.0f, G->ad_pyro_paina4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:259
void ad_pyro_paina4 ()
{
	QCPP_ENTERF(16871, 2);
	// void() ad_pyro_paina4 =[ $paina4, ad_pyro_run1 ] {};
	QCPP_STATE(69.0f, G->ad_pyro_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:262
void ad_pyro_painb1 ()
{
	QCPP_ENTERF(16872, 2);
	// void() ad_pyro_painb1 =[ $painb1, ad_pyro_painb2 ] {};
	QCPP_STATE(70.0f, G->ad_pyro_painb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:263
void ad_pyro_painb2 ()
{
	QCPP_ENTERF(16873, 2);
	// void() ad_pyro_painb2 =[ $painb2, ad_pyro_painb3 ] {};
	QCPP_STATE(71.0f, G->ad_pyro_painb3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:264
void ad_pyro_painb3 ()
{
	QCPP_ENTERF(16874, 2);
	// void() ad_pyro_painb3 =[ $painb3, ad_pyro_painb4 ] {};
	QCPP_STATE(72.0f, G->ad_pyro_painb4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:265
void ad_pyro_painb4 ()
{
	QCPP_ENTERF(16875, 2);
	// void() ad_pyro_painb4 =[ $painb4, ad_pyro_painb5 ] {};
	QCPP_STATE(73.0f, G->ad_pyro_painb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:266
void ad_pyro_painb5 ()
{
	QCPP_ENTERF(16876, 2);
	// void() ad_pyro_painb5 =[ $painb5, ad_pyro_run1 ] {};
	QCPP_STATE(74.0f, G->ad_pyro_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:269
void ad_pyro_painc1 ()
{
	QCPP_ENTERF(16877, 2);
	// void() ad_pyro_painc1 =[ $painc1, ad_pyro_painc2 ] {};
	QCPP_STATE(75.0f, G->ad_pyro_painc2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:270
void ad_pyro_painc2 ()
{
	QCPP_ENTERF(16878, 2);
	// void() ad_pyro_painc2 =[ $painc2, ad_pyro_painc3 ] {};
	QCPP_STATE(76.0f, G->ad_pyro_painc3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:271
void ad_pyro_painc3 ()
{
	QCPP_ENTERF(16879, 2);
	// void() ad_pyro_painc3 =[ $painc3, ad_pyro_painc4 ] {};
	QCPP_STATE(77.0f, G->ad_pyro_painc4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:272
void ad_pyro_painc4 ()
{
	QCPP_ENTERF(16880, 2);
	// void() ad_pyro_painc4 =[ $painc4, ad_pyro_painc5 ] {};
	QCPP_STATE(78.0f, G->ad_pyro_painc5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:273
void ad_pyro_painc5 ()
{
	QCPP_ENTERF(16881, 2);
	// void() ad_pyro_painc5 =[ $painc5, ad_pyro_painc6 ] {};
	QCPP_STATE(79.0f, G->ad_pyro_painc6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:274
void ad_pyro_painc6 ()
{
	QCPP_ENTERF(16882, 2);
	// void() ad_pyro_painc6 =[ $painc6, ad_pyro_painc7 ] {};
	QCPP_STATE(80.0f, G->ad_pyro_painc7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:275
void ad_pyro_painc7 ()
{
	QCPP_ENTERF(16883, 2);
	// void() ad_pyro_painc7 =[ $painc7, ad_pyro_painc8 ] {};
	QCPP_STATE(81.0f, G->ad_pyro_painc8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:276
void ad_pyro_painc8 ()
{
	QCPP_ENTERF(16884, 2);
	// void() ad_pyro_painc8 =[ $painc8, ad_pyro_run1 ] {};
	QCPP_STATE(82.0f, G->ad_pyro_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:280
void ad_pyro_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(16885, 3);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// ad_pyro_soundreset();
	qc::ad_pyro_soundreset();
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 578563, F(OFS_RETURN));
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (E(G->self)->lip < 0.5f)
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
			// if (self.lip < 0.3) ad_pyro_paina1 ();
			if (E(G->self)->lip < 0.300000012f)
			{
				qc::ad_pyro_paina1();
				// else if (self.lip < 0.6) ad_pyro_painb1 ();
				goto s578605;
			}
			if (E(G->self)->lip < 0.600000024f)
			{
				qc::ad_pyro_painb1();
				// else ad_pyro_painc1 ();
				goto s578605;
			}
			qc::ad_pyro_painc1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.8;
			QSETF(G->self, fld::ad_pain_finished, 578600, G->time + 0.800000012f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 578602, 0.0f);
			// ad_pyro_painc1 ();
			qc::ad_pyro_painc1();
		}
		// };
	}
s578605:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:308
void ad_pyro_die1 ()
{
	QCPP_ENTERF(16886, 2);
	// void() ad_pyro_die1 =[ $death1, ad_pyro_die2 ] {};
	QCPP_STATE(41.0f, G->ad_pyro_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:309
void ad_pyro_die2 ()
{
	QCPP_ENTERF(16887, 2);
	// void() ad_pyro_die2 =[ $death2, ad_pyro_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(42.0f, G->ad_pyro_die3);
	QCPP_CALL(578609, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:310
void ad_pyro_die3 ()
{
	QCPP_ENTERF(16888, 2);
	// void() ad_pyro_die3 =[ $death3, ad_pyro_die4 ] {ad_monster_check_gib();
	QCPP_STATE(43.0f, G->ad_pyro_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	QSETF(G->self, fld::solid, 578613, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:312
void ad_pyro_die4 ()
{
	QCPP_ENTERF(16889, 3);
	// void() ad_pyro_die4 =[ $death4, ad_pyro_die5 ] {ad_ai_forward(14);};
	QCPP_STATE(44.0f, G->ad_pyro_die5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(578621, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:313
void ad_pyro_die5 ()
{
	QCPP_ENTERF(16890, 3);
	// void() ad_pyro_die5 =[ $death5, ad_pyro_die6 ] {ad_ai_forward(2);};
	QCPP_STATE(45.0f, G->ad_pyro_die6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(578625, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:314
void ad_pyro_die6 ()
{
	QCPP_ENTERF(16891, 2);
	// void() ad_pyro_die6 =[ $death6, ad_pyro_die7 ] {};
	QCPP_STATE(46.0f, G->ad_pyro_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:315
void ad_pyro_die7 ()
{
	QCPP_ENTERF(16892, 2);
	// void() ad_pyro_die7 =[ $death7, ad_pyro_die8 ] {};
	QCPP_STATE(47.0f, G->ad_pyro_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:316
void ad_pyro_die8 ()
{
	QCPP_ENTERF(16893, 2);
	// void() ad_pyro_die8 =[ $death8, ad_pyro_die9 ] {};
	QCPP_STATE(48.0f, G->ad_pyro_die9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:317
void ad_pyro_die9 ()
{
	QCPP_ENTERF(16894, 3);
	// void() ad_pyro_die9 =[ $death9, ad_pyro_die10 ] {ad_ai_forward(3);};
	QCPP_STATE(49.0f, G->ad_pyro_die10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(578635, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:318
void ad_pyro_die10 ()
{
	QCPP_ENTERF(16895, 3);
	// void() ad_pyro_die10 =[ $death10, ad_pyro_die11 ] {ad_ai_forward(5);};
	QCPP_STATE(50.0f, G->ad_pyro_die11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(578639, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:319
void ad_pyro_die11 ()
{
	QCPP_ENTERF(16896, 3);
	// void() ad_pyro_die11 =[ $death11, ad_pyro_die12 ] {ad_ai_forward(5);};
	QCPP_STATE(51.0f, G->ad_pyro_die12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(578643, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:320
void ad_pyro_die12 ()
{
	QCPP_ENTERF(16897, 3);
	// void() ad_pyro_die12 =[ $death12, ad_pyro_die13 ] {ad_ai_forward(5);};
	QCPP_STATE(52.0f, G->ad_pyro_die13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(578647, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:321
void ad_pyro_die13 ()
{
	QCPP_ENTERF(16898, 2);
	// void() ad_pyro_die13 =[ $death13, ad_pyro_die14 ] {ad_monster_death_postcheck();};
	QCPP_STATE(53.0f, G->ad_pyro_die14);
	QCPP_CALL(578650, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:322
void ad_pyro_die14 ()
{
	QCPP_ENTERF(16899, 2);
	// void() ad_pyro_die14 =[ $death14, ad_pyro_die14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(54.0f, G->ad_pyro_die14);
	QCPP_CALL(578653, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:325
void ad_pyro_fdie1 ()
{
	QCPP_ENTERF(16900, 2);
	// void() ad_pyro_fdie1 =[ $fdeath1, ad_pyro_fdie2 ] {};
	QCPP_STATE(55.0f, G->ad_pyro_fdie2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:326
void ad_pyro_fdie2 ()
{
	QCPP_ENTERF(16901, 2);
	// void() ad_pyro_fdie2 =[ $fdeath2, ad_pyro_fdie3 ] {ad_monster_check_gib();};
	QCPP_STATE(56.0f, G->ad_pyro_fdie3);
	QCPP_CALL(578658, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:327
void ad_pyro_fdie3 ()
{
	QCPP_ENTERF(16902, 2);
	// void() ad_pyro_fdie3 =[ $fdeath3, ad_pyro_fdie4 ] {ad_monster_check_gib();
	QCPP_STATE(57.0f, G->ad_pyro_fdie4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	QSETF(G->self, fld::solid, 578662, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:329
void ad_pyro_fdie4 ()
{
	QCPP_ENTERF(16903, 2);
	// void() ad_pyro_fdie4 =[ $fdeath4, ad_pyro_fdie5 ] {};
	QCPP_STATE(58.0f, G->ad_pyro_fdie5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:330
void ad_pyro_fdie5 ()
{
	QCPP_ENTERF(16904, 2);
	// void() ad_pyro_fdie5 =[ $fdeath5, ad_pyro_fdie6 ] {};
	QCPP_STATE(59.0f, G->ad_pyro_fdie6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:331
void ad_pyro_fdie6 ()
{
	QCPP_ENTERF(16905, 2);
	// void() ad_pyro_fdie6 =[ $fdeath6, ad_pyro_fdie7 ] {};
	QCPP_STATE(60.0f, G->ad_pyro_fdie7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:332
void ad_pyro_fdie7 ()
{
	QCPP_ENTERF(16906, 2);
	// void() ad_pyro_fdie7 =[ $fdeath7, ad_pyro_fdie8 ] {};
	QCPP_STATE(61.0f, G->ad_pyro_fdie8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:333
void ad_pyro_fdie8 ()
{
	QCPP_ENTERF(16907, 2);
	// void() ad_pyro_fdie8 =[ $fdeath8, ad_pyro_fdie9 ] {};
	QCPP_STATE(62.0f, G->ad_pyro_fdie9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:334
void ad_pyro_fdie9 ()
{
	QCPP_ENTERF(16908, 2);
	// void() ad_pyro_fdie9 =[ $fdeath9, ad_pyro_fdie10 ] {};
	QCPP_STATE(63.0f, G->ad_pyro_fdie10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:335
void ad_pyro_fdie10 ()
{
	QCPP_ENTERF(16909, 2);
	// void() ad_pyro_fdie10 =[ $fdeath10, ad_pyro_fdie11 ] {ad_monster_death_postcheck();};
	QCPP_STATE(64.0f, G->ad_pyro_fdie11);
	QCPP_CALL(578681, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:336
void ad_pyro_fdie11 ()
{
	QCPP_ENTERF(16910, 2);
	// void() ad_pyro_fdie11 =[ $fdeath11, ad_pyro_fdie11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(65.0f, G->ad_pyro_fdie11);
	QCPP_CALL(578684, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:340
void ad_pyro_die ()
{
	QCPP_ENTERF(16911, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_pyro_soundreset();
	qc::ad_pyro_soundreset();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55588, "enforcer/death1.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_pyro_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_pyro_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_pyro_fdie1 ();
		qc::ad_pyro_fdie1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:357
void ad_monster_pyro ()
{
	QCPP_ENTERF(16912, 2);
	float t0;
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_PYRO)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_pyro.mdl";
	QSETI(G->self, fld::mdl, 578713, QSTR(69375, "progs/mon_pyro.mdl"));
	// self.ad_headmdl = "progs/h_pyro.mdl";
	QSETI(G->self, fld::ad_headmdl, 578715, QSTR(69376, "progs/h_pyro.mdl"));
	// self.ad_gib1mdl = "progs/w_enforcergun.mdl"; // Unique weapon
	QSETI(G->self, fld::ad_gib1mdl, 578717, QSTR(68763, "progs/w_enforcergun.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// self.ad_gib1skin = 3;
	QSETF(G->self, fld::ad_gib1skin, 578725, 3.0f);
	// precache_sound ("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55588, "enforcer/death1.wav"));
	// self.ad_pain_sound = "enforcer/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 578729, QSTR(55592, "enforcer/pain1.wav"));
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 578731, QSTR(55593, "enforcer/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// self.ad_idle_sound = "enforcer/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 578737, QSTR(55591, "enforcer/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_sound = "enforcer/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 578741, QSTR(53647, "enforcer/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("enforcer/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53648, "enforcer/sight2.wav"));
	// precache_sound ("enforcer/sight3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53649, "enforcer/sight3.wav"));
	// precache_sound ("enforcer/sight4.wav");
	QBUILTIN(qb::precache_sound, QSTR(53650, "enforcer/sight4.wav"));
	// self.noise3 = "enforcer/pyro_flameon.wav";
	QSETI(G->self, fld::noise3, 578751, QSTR(69377, "enforcer/pyro_flameon.wav"));
	// self.noise4 = "enforcer/pyro_flameoff.wav";
	QSETI(G->self, fld::noise4, 578753, QSTR(69378, "enforcer/pyro_flameoff.wav"));
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// precache_sound (self.noise4);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise4));
	// precache_model (ad_SBURST_FLAME);  // Flame on
	QBUILTIN(qb::precache_model, G->ad_SBURST_FLAME);
	// precache_model (ad_SBURST_SMOKE);  // Underwater
	QBUILTIN(qb::precache_model, G->ad_SBURST_SMOKE);
	// precache_model (ad_SBURST_FLAMEDP); // DP Collision
	QBUILTIN(qb::precache_model, G->ad_SBURST_FLAMEDP);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 578765, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 578767, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 578772, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 100;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 578777, 100.0f);
	}
	// self.ad_gibhealth = -35;
	QSETF(G->self, fld::ad_gibhealth, 578779, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 578781, 0.0f);
	// self.yaw_speed = 35;    // Can turn really fast
	QSETF(G->self, fld::yaw_speed, 578783, 35.0f);
	// self.ad_pain_flinch = 100;    // extremely high pain tolerance
	QSETF(G->self, fld::ad_pain_flinch, 578785, 100.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 578787, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy feet
	QSETF(G->self, fld::ad_steptype, 578789, G->AID_LAVA_NAILS_);
	// self.ad_attack_offset = '24 8.5 16'; // End of Gun
	QSETV3(G->self, fld::ad_attack_offset, 578791, glm::vec3(24.0f, 8.5f, 16.0f));
	// if (self.ammo_nails < 0) self.ammo_nails = 0;
	if (E(G->self)->ammo_nails < 0.0f)
	{
		QSETF(G->self, fld::ammo_nails, 578796, 0.0f);
		// else if (self.ammo_nails == 0) self.ammo_nails = 5;
	}
	else if (E(G->self)->ammo_nails == 0.0f)
	{
		QSETF(G->self, fld::ammo_nails, 578802, 5.0f);
	}
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI(E(G->self)->ad_exactskin))
	{
		QSETF(G->self, fld::ad_randomskin, 578806, 4.0f);
	}
	// self.ad_poisonous = ad_FALSE;    // Use Fumigator instead
	QSETF(G->self, fld::ad_poisonous, 578808, 0.0f);
	// self.ad_deathstring = " was toasted by a Pyro\n";
	QSETI(G->self, fld::ad_deathstring, 578810, QSTR(69382, " was toasted by a Pyro\n"));
	// self.ad_resist_shells = 0; self.ad_resist_nails = 0.5;
	QSETF(G->self, fld::ad_resist_shells, 578812, 0.0f);
	QSETF(G->self, fld::ad_resist_nails, 578814, 0.5f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 578816, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 578818, 0.0f);
	// self.ad_th_checkattack = ad_PyroCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 578820, G->ad_PyroCheckAttack);
	// self.ad_th_stand = ad_pyro_stand1;
	QSETI(G->self, fld::ad_th_stand, 578822, G->ad_pyro_stand1);
	// self.ad_th_walk = ad_pyro_walk1;
	QSETI(G->self, fld::ad_th_walk, 578824, G->ad_pyro_walk1);
	// self.ad_th_run = ad_pyro_run1;
	QSETI(G->self, fld::ad_th_run, 578826, G->ad_pyro_run1);
	// self.ad_th_pain = ad_pyro_pain;
	QSETI(G->self, fld::ad_th_pain, 578828, G->ad_pyro_pain);
	// self.ad_th_die = ad_pyro_die;
	QSETI(G->self, fld::ad_th_die, 578830, G->ad_pyro_die);
	// self.ad_th_melee = ad_pyro_atk1;
	QSETI(G->self, fld::ad_th_melee, 578832, G->ad_pyro_atk1);
	// self.ad_th_missile = ad_pyro_atk1;  // For monster_turret function
	QSETI(G->self, fld::ad_th_missile, 578834, G->ad_pyro_atk1);
	// self.ad_classtype = ad_CT_MONPYRO;
	QSETF(G->self, fld::ad_classtype, 578836, G->ad_CT_MONPYRO);
	// self.ad_classgroup = ad_CG_ENFORCER;
	QSETF(G->self, fld::ad_classgroup, 578838, G->ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 578840, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_pyro.qc:432
void ad_monster_fumigator ()
{
	QCPP_ENTERF(16913, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_FUMIGATOR)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->AID_PLASMA_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_fumigator.mdl";
	QSETI(G->self, fld::mdl, 578853, QSTR(69383, "progs/mon_fumigator.mdl"));
	// self.ad_headmdl = "progs/h_pyro.mdl";
	QSETI(G->self, fld::ad_headmdl, 578855, QSTR(69376, "progs/h_pyro.mdl"));
	// self.ad_gib1mdl = "progs/w_enforcergun.mdl"; // Unique weapon
	QSETI(G->self, fld::ad_gib1mdl, 578857, QSTR(68763, "progs/w_enforcergun.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	QSETF(G->self, fld::ad_gib1sound, 578865, G->VR_MELEE_JUMP_);
	// self.ad_gib1skin = 4;
	QSETF(G->self, fld::ad_gib1skin, 578867, 4.0f);
	// precache_sound ("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55588, "enforcer/death1.wav"));
	// self.ad_pain_sound = "enforcer/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 578871, QSTR(55592, "enforcer/pain1.wav"));
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 578873, QSTR(55593, "enforcer/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// self.ad_idle_sound = "enforcer/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 578879, QSTR(55591, "enforcer/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_sound = "enforcer/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 578883, QSTR(53647, "enforcer/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("enforcer/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53648, "enforcer/sight2.wav"));
	// precache_sound ("enforcer/sight3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53649, "enforcer/sight3.wav"));
	// precache_sound ("enforcer/sight4.wav");
	QBUILTIN(qb::precache_sound, QSTR(53650, "enforcer/sight4.wav"));
	// self.noise3 = "enforcer/fum_poisonon.wav";
	QSETI(G->self, fld::noise3, 578893, QSTR(69384, "enforcer/fum_poisonon.wav"));
	// self.noise4 = "enforcer/fum_poisonoff.wav";
	QSETI(G->self, fld::noise4, 578895, QSTR(69385, "enforcer/fum_poisonoff.wav"));
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// precache_sound (self.noise4);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise4));
	// precache_model (ad_SBURST_POISON);  // Poison on
	QBUILTIN(qb::precache_model, G->ad_SBURST_POISON);
	// precache_model (ad_SBURST_POISONDP); // DP Collision
	QBUILTIN(qb::precache_model, G->ad_SBURST_POISONDP);
	// ad_precache_poisongibs();    // precache gibs
	qc::ad_precache_poisongibs();
	// self.ad_gibtype = ad_GIBTYPE_POISON;  // Poison gibs!
	QSETF(G->self, fld::ad_gibtype, 578906, G->MOVETYPE_BOUNCE_);
	// self.ad_poisonous = ad_TRUE;    // Oh yeah! Always!
	QSETF(G->self, fld::ad_poisonous, 578908, G->TRUE_);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 578910, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 578912, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 578917, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 100;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 578922, 100.0f);
	}
	// self.ad_gibhealth = -35;
	QSETF(G->self, fld::ad_gibhealth, 578924, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 578926, 0.0f);
	// self.yaw_speed = 35;    // Can turn really fast
	QSETF(G->self, fld::yaw_speed, 578928, 35.0f);
	// self.ad_pain_flinch = 100;    // extremely high pain tolerance
	QSETF(G->self, fld::ad_pain_flinch, 578930, 100.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 578932, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy feet
	QSETF(G->self, fld::ad_steptype, 578934, G->AID_LAVA_NAILS_);
	// self.ad_attack_offset = '24 8.5 16'; // End of Gun
	QSETV3(G->self, fld::ad_attack_offset, 578936, glm::vec3(24.0f, 8.5f, 16.0f));
	// self.ammo_shells = 4;    // drops armor shards instead
	QSETF(G->self, fld::ammo_shells, 578938, 4.0f);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	QSETF(G->self, fld::ad_no_liquiddmg, 578940, G->TRUE_);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI(E(G->self)->ad_exactskin))
	{
		QSETF(G->self, fld::ad_randomskin, 578944, 4.0f);
	}
	// self.ad_deathstring = " was choked by a Fumigator\n";
	QSETI(G->self, fld::ad_deathstring, 578946, QSTR(69386, " was choked by a Fumigator\n"));
	// self.ad_resist_shells = 0; self.ad_resist_nails = 0.5;
	QSETF(G->self, fld::ad_resist_shells, 578948, 0.0f);
	QSETF(G->self, fld::ad_resist_nails, 578950, 0.5f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 578952, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 578954, 0.0f);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	QSETF(G->self, fld::ad_reflectnails, 578956, G->TRUE_);
	// self.ad_th_checkattack = ad_PyroCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 578958, G->ad_PyroCheckAttack);
	// self.ad_th_stand = ad_pyro_stand1;
	QSETI(G->self, fld::ad_th_stand, 578960, G->ad_pyro_stand1);
	// self.ad_th_walk = ad_pyro_walk1;
	QSETI(G->self, fld::ad_th_walk, 578962, G->ad_pyro_walk1);
	// self.ad_th_run = ad_pyro_run1;
	QSETI(G->self, fld::ad_th_run, 578964, G->ad_pyro_run1);
	// self.ad_th_pain = ad_pyro_pain;
	QSETI(G->self, fld::ad_th_pain, 578966, G->ad_pyro_pain);
	// self.ad_th_die = ad_pyro_die;
	QSETI(G->self, fld::ad_th_die, 578968, G->ad_pyro_die);
	// self.ad_th_melee = ad_pyro_atk1;
	QSETI(G->self, fld::ad_th_melee, 578970, G->ad_pyro_atk1);
	// self.ad_th_missile = ad_pyro_atk1;  // For monster_turret function
	QSETI(G->self, fld::ad_th_missile, 578972, G->ad_pyro_atk1);
	// self.ad_classtype = ad_CT_MONFUMIGATOR;
	QSETF(G->self, fld::ad_classtype, 578974, G->ad_CT_MONFUMIGATOR);
	// self.ad_classgroup = ad_CG_ENFORCER;
	QSETF(G->self, fld::ad_classgroup, 578976, G->ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 578978, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_pyro_soundreset ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_soundreset ();
	QCPP_DONEG();
}
void ad_pyro_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_stand1 ();
	QCPP_DONEG();
}
void ad_pyro_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_stand2 ();
	QCPP_DONEG();
}
void ad_pyro_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_stand3 ();
	QCPP_DONEG();
}
void ad_pyro_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_stand4 ();
	QCPP_DONEG();
}
void ad_pyro_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_stand5 ();
	QCPP_DONEG();
}
void ad_pyro_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_stand6 ();
	QCPP_DONEG();
}
void ad_pyro_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_stand7 ();
	QCPP_DONEG();
}
void ad_pyro_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk1 ();
	QCPP_DONEG();
}
void ad_pyro_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk2 ();
	QCPP_DONEG();
}
void ad_pyro_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk3 ();
	QCPP_DONEG();
}
void ad_pyro_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk4 ();
	QCPP_DONEG();
}
void ad_pyro_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk5 ();
	QCPP_DONEG();
}
void ad_pyro_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk6 ();
	QCPP_DONEG();
}
void ad_pyro_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk7 ();
	QCPP_DONEG();
}
void ad_pyro_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk8 ();
	QCPP_DONEG();
}
void ad_pyro_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk9 ();
	QCPP_DONEG();
}
void ad_pyro_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk10 ();
	QCPP_DONEG();
}
void ad_pyro_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk11 ();
	QCPP_DONEG();
}
void ad_pyro_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk12 ();
	QCPP_DONEG();
}
void ad_pyro_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk13 ();
	QCPP_DONEG();
}
void ad_pyro_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk14 ();
	QCPP_DONEG();
}
void ad_pyro_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk15 ();
	QCPP_DONEG();
}
void ad_pyro_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_walk16 ();
	QCPP_DONEG();
}
void ad_pyro_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_run1 ();
	QCPP_DONEG();
}
void ad_pyro_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_run2 ();
	QCPP_DONEG();
}
void ad_pyro_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_run3 ();
	QCPP_DONEG();
}
void ad_pyro_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_run4 ();
	QCPP_DONEG();
}
void ad_pyro_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_run5 ();
	QCPP_DONEG();
}
void ad_pyro_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_run6 ();
	QCPP_DONEG();
}
void ad_pyro_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_run7 ();
	QCPP_DONEG();
}
void ad_pyro_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_run8 ();
	QCPP_DONEG();
}
void ad_pyroflame_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyroflame_touch ();
	QCPP_DONEG();
}
void ad_pyroflame_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyroflame_think ();
	QCPP_DONEG();
}
void ad_pyroflame_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyroflame_spawn (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ad_pyro_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fire ();
	QCPP_DONEG();
}
void ad_pyro_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_atk1 ();
	QCPP_DONEG();
}
void ad_pyro_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_atk2 ();
	QCPP_DONEG();
}
void ad_pyro_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_atk3 ();
	QCPP_DONEG();
}
void ad_pyro_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_atk4 ();
	QCPP_DONEG();
}
void ad_pyro_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_atk5 ();
	QCPP_DONEG();
}
void ad_pyro_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_paina1 ();
	QCPP_DONEG();
}
void ad_pyro_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_paina2 ();
	QCPP_DONEG();
}
void ad_pyro_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_paina3 ();
	QCPP_DONEG();
}
void ad_pyro_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_paina4 ();
	QCPP_DONEG();
}
void ad_pyro_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painb1 ();
	QCPP_DONEG();
}
void ad_pyro_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painb2 ();
	QCPP_DONEG();
}
void ad_pyro_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painb3 ();
	QCPP_DONEG();
}
void ad_pyro_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painb4 ();
	QCPP_DONEG();
}
void ad_pyro_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painb5 ();
	QCPP_DONEG();
}
void ad_pyro_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painc1 ();
	QCPP_DONEG();
}
void ad_pyro_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painc2 ();
	QCPP_DONEG();
}
void ad_pyro_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painc3 ();
	QCPP_DONEG();
}
void ad_pyro_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painc4 ();
	QCPP_DONEG();
}
void ad_pyro_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painc5 ();
	QCPP_DONEG();
}
void ad_pyro_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painc6 ();
	QCPP_DONEG();
}
void ad_pyro_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painc7 ();
	QCPP_DONEG();
}
void ad_pyro_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_painc8 ();
	QCPP_DONEG();
}
void ad_pyro_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_pyro_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die1 ();
	QCPP_DONEG();
}
void ad_pyro_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die2 ();
	QCPP_DONEG();
}
void ad_pyro_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die3 ();
	QCPP_DONEG();
}
void ad_pyro_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die4 ();
	QCPP_DONEG();
}
void ad_pyro_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die5 ();
	QCPP_DONEG();
}
void ad_pyro_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die6 ();
	QCPP_DONEG();
}
void ad_pyro_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die7 ();
	QCPP_DONEG();
}
void ad_pyro_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die8 ();
	QCPP_DONEG();
}
void ad_pyro_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die9 ();
	QCPP_DONEG();
}
void ad_pyro_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die10 ();
	QCPP_DONEG();
}
void ad_pyro_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die11 ();
	QCPP_DONEG();
}
void ad_pyro_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die12 ();
	QCPP_DONEG();
}
void ad_pyro_die13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die13 ();
	QCPP_DONEG();
}
void ad_pyro_die14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die14 ();
	QCPP_DONEG();
}
void ad_pyro_fdie1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie1 ();
	QCPP_DONEG();
}
void ad_pyro_fdie2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie2 ();
	QCPP_DONEG();
}
void ad_pyro_fdie3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie3 ();
	QCPP_DONEG();
}
void ad_pyro_fdie4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie4 ();
	QCPP_DONEG();
}
void ad_pyro_fdie5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie5 ();
	QCPP_DONEG();
}
void ad_pyro_fdie6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie6 ();
	QCPP_DONEG();
}
void ad_pyro_fdie7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie7 ();
	QCPP_DONEG();
}
void ad_pyro_fdie8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie8 ();
	QCPP_DONEG();
}
void ad_pyro_fdie9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie9 ();
	QCPP_DONEG();
}
void ad_pyro_fdie10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie10 ();
	QCPP_DONEG();
}
void ad_pyro_fdie11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_fdie11 ();
	QCPP_DONEG();
}
void ad_pyro_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_pyro_die ();
	QCPP_DONEG();
}
void ad_monster_pyro ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_pyro ();
	QCPP_DONEG();
}
void ad_monster_fumigator ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_fumigator ();
	QCPP_DONEG();
}
} // namespace qct
