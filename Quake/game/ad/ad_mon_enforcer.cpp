// ad_mon_enforcer.cpp -- the game code of QuakeC's ad/ad_mon_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_enforcer.h"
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
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_elev = 3400;
constexpr int pos1 = 530;
constexpr int lip = 528;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib1sound = 3794;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_classtype = 3226;
constexpr int ad_gibtype = 3819;
constexpr int health = 48;
constexpr int ammo_cells = 57;
constexpr int ad_exactskin = 3383;
constexpr int ad_gib1skin = 3786;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_count = 3516;
constexpr int ad_sight_sound = 3512;
constexpr int ad_sight_sound2 = 3513;
constexpr int ad_sight_sound3 = 3514;
constexpr int ad_sight_sound4 = 3515;
constexpr int ad_th_missile = 3026;
constexpr int ammo_shells = 54;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_bouncegrenade = 3406;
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

// ad/ad_mon_enforcer.qc:40
void ad_enf_stand1 ()
{
	QCPP_ENTERF(12233, 2);
	// void() ad_enf_stand1 =[ $stand1, ad_enf_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_enf_stand2);
	QCPP_CALL(543686, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(543687, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:41
void ad_enf_stand2 ()
{
	QCPP_ENTERF(12234, 2);
	// void() ad_enf_stand2 =[ $stand2, ad_enf_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_enf_stand3);
	QCPP_CALL(543690, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:42
void ad_enf_stand3 ()
{
	QCPP_ENTERF(12235, 2);
	// void() ad_enf_stand3 =[ $stand3, ad_enf_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_enf_stand4);
	QCPP_CALL(543693, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:43
void ad_enf_stand4 ()
{
	QCPP_ENTERF(12236, 2);
	// void() ad_enf_stand4 =[ $stand4, ad_enf_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_enf_stand5);
	QCPP_CALL(543696, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:44
void ad_enf_stand5 ()
{
	QCPP_ENTERF(12237, 2);
	// void() ad_enf_stand5 =[ $stand5, ad_enf_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_enf_stand6);
	QCPP_CALL(543699, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:45
void ad_enf_stand6 ()
{
	QCPP_ENTERF(12238, 2);
	// void() ad_enf_stand6 =[ $stand6, ad_enf_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_enf_stand7);
	QCPP_CALL(543702, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:46
void ad_enf_stand7 ()
{
	QCPP_ENTERF(12239, 2);
	// void() ad_enf_stand7 =[ $stand7, ad_enf_stand1 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_enf_stand1);
	QCPP_CALL(543705, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:49
void ad_enf_walk1 ()
{
	QCPP_ENTERF(12240, 2);
	// void() ad_enf_walk1 =[ $walk1,  ad_enf_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	QCPP_STATE(7.0f, G->ad_enf_walk2);
	QCPP_CALL(543708, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543710, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:50
void ad_enf_walk2 ()
{
	QCPP_ENTERF(12241, 3);
	// void() ad_enf_walk2 =[ $walk2,  ad_enf_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(8.0f, G->ad_enf_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543714, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543716, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:51
void ad_enf_walk3 ()
{
	QCPP_ENTERF(12242, 3);
	// void() ad_enf_walk3 =[ $walk3,  ad_enf_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(9.0f, G->ad_enf_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543720, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:52
void ad_enf_walk4 ()
{
	QCPP_ENTERF(12243, 3);
	// void() ad_enf_walk4 =[ $walk4,  ad_enf_walk5 ] {ad_ai_walk(3);};
	QCPP_STATE(10.0f, G->ad_enf_walk5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(543724, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:53
void ad_enf_walk5 ()
{
	QCPP_ENTERF(12244, 3);
	// void() ad_enf_walk5 =[ $walk5,  ad_enf_walk6 ] {ad_ai_walk(1);};
	QCPP_STATE(11.0f, G->ad_enf_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(543728, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:54
void ad_enf_walk6 ()
{
	QCPP_ENTERF(12245, 3);
	// void() ad_enf_walk6 =[ $walk6,  ad_enf_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(12.0f, G->ad_enf_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543732, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:55
void ad_enf_walk7 ()
{
	QCPP_ENTERF(12246, 3);
	// void() ad_enf_walk7 =[ $walk7,  ad_enf_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(13.0f, G->ad_enf_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543736, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:56
void ad_enf_walk8 ()
{
	QCPP_ENTERF(12247, 3);
	// void() ad_enf_walk8 =[ $walk8,  ad_enf_walk9 ] {ad_ai_walk(1);};
	QCPP_STATE(14.0f, G->ad_enf_walk9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(543740, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:57
void ad_enf_walk9 ()
{
	QCPP_ENTERF(12248, 3);
	// void() ad_enf_walk9 =[ $walk9,  ad_enf_walk10 ] {ad_ai_walk(2);};
	QCPP_STATE(15.0f, G->ad_enf_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543744, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:58
void ad_enf_walk10 ()
{
	QCPP_ENTERF(12249, 3);
	// void() ad_enf_walk10 =[ $walk10, ad_enf_walk11 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(16.0f, G->ad_enf_walk11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543748, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543750, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:59
void ad_enf_walk11 ()
{
	QCPP_ENTERF(12250, 3);
	// void() ad_enf_walk11 =[ $walk11, ad_enf_walk12 ] {ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_enf_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543754, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:60
void ad_enf_walk12 ()
{
	QCPP_ENTERF(12251, 3);
	// void() ad_enf_walk12 =[ $walk12, ad_enf_walk13 ] {ad_ai_walk(1);};
	QCPP_STATE(18.0f, G->ad_enf_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(543758, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:61
void ad_enf_walk13 ()
{
	QCPP_ENTERF(12252, 3);
	// void() ad_enf_walk13 =[ $walk13, ad_enf_walk14 ] {ad_ai_walk(2);};
	QCPP_STATE(19.0f, G->ad_enf_walk14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543762, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:62
void ad_enf_walk14 ()
{
	QCPP_ENTERF(12253, 3);
	// void() ad_enf_walk14 =[ $walk14, ad_enf_walk15 ] {ad_ai_walk(3);};
	QCPP_STATE(20.0f, G->ad_enf_walk15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(543766, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:63
void ad_enf_walk15 ()
{
	QCPP_ENTERF(12254, 3);
	// void() ad_enf_walk15 =[ $walk15, ad_enf_walk16 ] {ad_ai_walk(4);};
	QCPP_STATE(21.0f, G->ad_enf_walk16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543770, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:64
void ad_enf_walk16 ()
{
	QCPP_ENTERF(12255, 3);
	// void() ad_enf_walk16 =[ $walk16, ad_enf_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(22.0f, G->ad_enf_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543774, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:67
void ad_enf_run1 ()
{
	QCPP_ENTERF(12256, 2);
	// void() ad_enf_run1 =[ $run1,  ad_enf_run2 ] {ad_monster_idle_sound(); ad_ai_run(18);};
	QCPP_STATE(23.0f, G->ad_enf_run2);
	QCPP_CALL(543777, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(543779, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:68
void ad_enf_run2 ()
{
	QCPP_ENTERF(12257, 3);
	// void() ad_enf_run2 =[ $run2,  ad_enf_run3 ] {ad_ai_run(14);};
	QCPP_STATE(24.0f, G->ad_enf_run3);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(543783, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:69
void ad_enf_run3 ()
{
	QCPP_ENTERF(12258, 3);
	// void() ad_enf_run3 =[ $run3,  ad_enf_run4 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(7);};
	QCPP_STATE(25.0f, G->ad_enf_run4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543787, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(543789, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:70
void ad_enf_run4 ()
{
	QCPP_ENTERF(12259, 3);
	// void() ad_enf_run4 =[ $run4,  ad_enf_run5 ] {ad_ai_run(12);};
	QCPP_STATE(26.0f, G->ad_enf_run5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(543793, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:71
void ad_enf_run5 ()
{
	QCPP_ENTERF(12260, 3);
	// void() ad_enf_run5 =[ $run5,  ad_enf_run6 ] {ad_ai_run(14);};
	QCPP_STATE(27.0f, G->ad_enf_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(543797, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:72
void ad_enf_run6 ()
{
	QCPP_ENTERF(12261, 3);
	// void() ad_enf_run6 =[ $run6,  ad_enf_run7 ] {ad_ai_run(14);};
	QCPP_STATE(28.0f, G->ad_enf_run7);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(543801, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:73
void ad_enf_run7 ()
{
	QCPP_ENTERF(12262, 3);
	// void() ad_enf_run7 =[ $run7,  ad_enf_run8 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(7);};
	QCPP_STATE(29.0f, G->ad_enf_run8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543805, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(543807, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:74
void ad_enf_run8 ()
{
	QCPP_ENTERF(12263, 3);
	// void() ad_enf_run8 =[ $run8,  ad_enf_run1 ] {ad_ai_run(11);};
	QCPP_STATE(30.0f, G->ad_enf_run1);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(543811, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:80
void ad_enforcer_fire ()
{
	QCPP_ENTERF(12264, 3);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_enforcer_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_enforcer_fire, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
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
	QSETF(G->self, fld::effects, 543828, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize(E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, ad_SPEED_LASER);
	qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_LASER, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:99
void ad_enf_atk1 ()
{
	QCPP_ENTERF(12265, 2);
	// void() ad_enf_atk1 =[ $attack1, ad_enf_atk2 ] {};
	QCPP_STATE(31.0f, G->ad_enf_atk2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:100
void ad_enf_atk2 ()
{
	QCPP_ENTERF(12266, 3);
	// void() ad_enf_atk2 =[ $attack2, ad_enf_atk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_enf_atk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543858, 1, qct::ad_monster_footstep);
	QCPP_CALL(543859, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:101
void ad_enf_atk3 ()
{
	QCPP_ENTERF(12267, 2);
	// void() ad_enf_atk3 =[ $attack3, ad_enf_atk4 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_enf_atk4);
	QCPP_CALL(543862, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:102
void ad_enf_atk4 ()
{
	QCPP_ENTERF(12268, 2);
	// void() ad_enf_atk4 =[ $attack4, ad_enf_atk5 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_enf_atk5);
	QCPP_CALL(543865, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:103
void ad_enf_atk5 ()
{
	QCPP_ENTERF(12269, 2);
	// void() ad_enf_atk5 =[ $attack5, ad_enf_atk6 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_enf_atk6);
	QCPP_CALL(543868, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:104
void ad_enf_atk6 ()
{
	QCPP_ENTERF(12270, 2);
	// void() ad_enf_atk6 =[ $attack6, ad_enf_atk7 ] {ad_enforcer_fire();};
	QCPP_STATE(36.0f, G->ad_enf_atk7);
	QCPP_CALL(543871, 0, qct::ad_enforcer_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:105
void ad_enf_atk7 ()
{
	QCPP_ENTERF(12271, 2);
	// void() ad_enf_atk7 =[ $attack7, ad_enf_atk8 ] {};
	QCPP_STATE(37.0f, G->ad_enf_atk8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:106
void ad_enf_atk8 ()
{
	QCPP_ENTERF(12272, 2);
	// void() ad_enf_atk8 =[ $attack8, ad_enf_atk9 ] {};
	QCPP_STATE(38.0f, G->ad_enf_atk9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:107
void ad_enf_atk9 ()
{
	QCPP_ENTERF(12273, 2);
	// void() ad_enf_atk9 =[ $attack5, ad_enf_atk10 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_enf_atk10);
	QCPP_CALL(543878, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:108
void ad_enf_atk10 ()
{
	QCPP_ENTERF(12274, 2);
	// void() ad_enf_atk10 =[ $attack6, ad_enf_atk11 ] {ad_ai_face();ad_enforcer_fire();};
	QCPP_STATE(36.0f, G->ad_enf_atk11);
	QCPP_CALL(543881, 0, qct::ad_ai_face);
	QCPP_CALL(543882, 0, qct::ad_enforcer_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:109
void ad_enf_atk11 ()
{
	QCPP_ENTERF(12275, 2);
	// void() ad_enf_atk11 =[ $attack7, ad_enf_atk12 ] {};
	QCPP_STATE(37.0f, G->ad_enf_atk12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:110
void ad_enf_atk12 ()
{
	QCPP_ENTERF(12276, 2);
	// void() ad_enf_atk12 =[ $attack8, ad_enf_atk13 ] {};
	QCPP_STATE(38.0f, G->ad_enf_atk13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:111
void ad_enf_atk13 ()
{
	QCPP_ENTERF(12277, 2);
	// void() ad_enf_atk13 =[ $attack9, ad_enf_atk14 ] {ad_ai_face();};
	QCPP_STATE(39.0f, G->ad_enf_atk14);
	QCPP_CALL(543889, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:112
void ad_enf_atk14 ()
{
	QCPP_ENTERF(12278, 2);
	// void() ad_enf_atk14 =[ $attack10, ad_enf_run1 ] {ad_ai_face();ad_SUB_CheckRefire (ad_enf_atk1);};
	QCPP_STATE(40.0f, G->ad_enf_run1);
	QCPP_CALL(543892, 0, qct::ad_ai_face);
	I(OFS_PARM0) = G->ad_enf_atk1;
	QCPP_CALL(543894, 1, qct::ad_SUB_CheckRefire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:118
void ad_defender_ssg ()
{
	QCPP_ENTERF(12279, 3);
	float t0;
	// if (VR_AimCone_Wait(ad_defender_ssg, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_defender_ssg, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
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
	QSETF(G->self, fld::effects, 543911, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "enforcer/def_ssg_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68757, "enforcer/def_ssg_fire.wav"), 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = qc::ad_query_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI(t0))
	{
		// ad_FireBullets (ad_QUANTITY_DEFENDER, ad_SPREAD_DEF);
		qc::ad_FireBullets(G->MOVETYPE_BOUNCE_, G->ad_SPREAD_DEF);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_Launch_Shells(ad_QUANTITY_DEFENDER, ad_SPREAD_DEF, ad_CT_PROJ_SG);
	qc::ad_Launch_Shells(G->MOVETYPE_BOUNCE_, G->ad_SPREAD_DEF, G->ad_CT_PROJ_SG);
	// ad_Launch_ShellCasing(2);
	qc::ad_Launch_ShellCasing(2.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:137
void ad_def_atkssg1 ()
{
	QCPP_ENTERF(12280, 7);
	// void() ad_def_atkssg1 =[ $attack1, ad_def_atkssg2 ] {
	QCPP_STATE(31.0f, G->ad_def_atkssg2);
	// sound (self, ad_CHAN_WEAPON, "enforcer/def_ssg_load.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68758, "enforcer/def_ssg_load.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(543940, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:139
void ad_def_atkssg2 ()
{
	QCPP_ENTERF(12281, 3);
	// void() ad_def_atkssg2 =[ $attack2, ad_def_atkssg3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_def_atkssg3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543944, 1, qct::ad_monster_footstep);
	QCPP_CALL(543945, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:140
void ad_def_atkssg3 ()
{
	QCPP_ENTERF(12282, 2);
	// void() ad_def_atkssg3 =[ $attack3, ad_def_atkssg4 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_def_atkssg4);
	QCPP_CALL(543948, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:141
void ad_def_atkssg4 ()
{
	QCPP_ENTERF(12283, 2);
	// void() ad_def_atkssg4 =[ $attack4, ad_def_atkssg5 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_def_atkssg5);
	QCPP_CALL(543951, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:142
void ad_def_atkssg5 ()
{
	QCPP_ENTERF(12284, 2);
	// void() ad_def_atkssg5 =[ $attack5, ad_def_atkssg6 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_def_atkssg6);
	QCPP_CALL(543954, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:143
void ad_def_atkssg6 ()
{
	QCPP_ENTERF(12285, 2);
	// void() ad_def_atkssg6 =[ $attack6, ad_def_atkssg7 ] {ad_ai_face();ad_defender_ssg();};
	QCPP_STATE(36.0f, G->ad_def_atkssg7);
	QCPP_CALL(543957, 0, qct::ad_ai_face);
	QCPP_CALL(543958, 0, qct::ad_defender_ssg);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:144
void ad_def_atkssg7 ()
{
	QCPP_ENTERF(12286, 2);
	// void() ad_def_atkssg7 =[ $attack7, ad_def_atkssg8 ] {};
	QCPP_STATE(37.0f, G->ad_def_atkssg8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:145
void ad_def_atkssg8 ()
{
	QCPP_ENTERF(12287, 2);
	// void() ad_def_atkssg8 =[ $attack8, ad_def_atkssg9 ] {};
	QCPP_STATE(38.0f, G->ad_def_atkssg9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:146
void ad_def_atkssg9 ()
{
	QCPP_ENTERF(12288, 2);
	// void() ad_def_atkssg9 =[ $attack9, ad_def_atkssg10] {ad_ai_face();};
	QCPP_STATE(39.0f, G->ad_def_atkssg10);
	QCPP_CALL(543965, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:147
void ad_def_atkssg10 ()
{
	QCPP_ENTERF(12289, 3);
	// void() ad_def_atkssg10=[ $attack10, ad_enf_run1 ] {ad_SUB_CheckRefire (ad_def_atkssg1);};
	QCPP_STATE(40.0f, G->ad_enf_run1);
	I(OFS_PARM0) = G->ad_def_atkssg1;
	QCPP_CALL(543969, 1, qct::ad_SUB_CheckRefire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:150
void ad_def_atkgl1 ()
{
	QCPP_ENTERF(12290, 2);
	// void() ad_def_atkgl1 =[ $attack1, ad_def_atkgl2 ] {ad_ai_face();};
	QCPP_STATE(31.0f, G->ad_def_atkgl2);
	QCPP_CALL(543972, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:151
void ad_def_atkgl2 ()
{
	QCPP_ENTERF(12291, 3);
	// void() ad_def_atkgl2 =[ $attack2, ad_def_atkgl3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_def_atkgl3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543976, 1, qct::ad_monster_footstep);
	QCPP_CALL(543977, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:152
void ad_def_atkgl3 ()
{
	QCPP_ENTERF(12292, 2);
	// void() ad_def_atkgl3 =[ $attack3, ad_def_atkgl4 ] {ad_ai_face();
	QCPP_STATE(33.0f, G->ad_def_atkgl4);
	qc::ad_ai_face();
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound();
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
	QSETF(G->self, fld::ad_attack_speed, 543983, F(OFS_RETURN));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 543991, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:155
void ad_def_atkgl4 ()
{
	QCPP_ENTERF(12293, 2);
	// void() ad_def_atkgl4 =[ $attack4, ad_def_atkgl5 ] {ad_ai_face();
	QCPP_STATE(34.0f, G->ad_def_atkgl5);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 544002, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:157
void ad_def_atkgl5 ()
{
	QCPP_ENTERF(12294, 2);
	// void() ad_def_atkgl5 =[ $attack5, ad_def_atkgl6 ] {ad_ai_face();
	QCPP_STATE(35.0f, G->ad_def_atkgl6);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 544013, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:159
void ad_def_atkgl6 ()
{
	QCPP_ENTERF(12295, 4);
	float t0;
	glm::vec3 v0;
	// void() ad_def_atkgl6 =[ $attack6, ad_def_atkgl7 ] {
	QCPP_STATE(36.0f, G->ad_def_atkgl7);
	// if (VR_AimCone_Wait(ad_def_atkgl6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_def_atkgl6, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.pos1 = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	QSETV3(G->self, fld::pos1, 544030, v0);
	// ad_MonsterFireGrenade(self.pos1, self.enemy.origin);
	qc::ad_MonsterFireGrenade(E(G->self)->pos1, E(E(G->self)->enemy)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:166
void ad_def_atkgl7 ()
{
	QCPP_ENTERF(12296, 2);
	// void() ad_def_atkgl7 =[ $attack7, ad_def_atkgl8 ] {};
	QCPP_STATE(37.0f, G->ad_def_atkgl8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:167
void ad_def_atkgl8 ()
{
	QCPP_ENTERF(12297, 2);
	// void() ad_def_atkgl8 =[ $attack8, ad_def_atkgl9 ] {};
	QCPP_STATE(38.0f, G->ad_def_atkgl9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:168
void ad_def_atkgl9 ()
{
	QCPP_ENTERF(12298, 2);
	// void() ad_def_atkgl9 =[ $attack9, ad_def_atkgl10] {ad_ai_face();};
	QCPP_STATE(39.0f, G->ad_def_atkgl10);
	QCPP_CALL(544042, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:169
void ad_def_atkgl10 ()
{
	QCPP_ENTERF(12299, 2);
	// void() ad_def_atkgl10=[ $attack10, ad_enf_run1 ]{ad_ai_face();};
	QCPP_STATE(40.0f, G->ad_enf_run1);
	QCPP_CALL(544045, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:176
void ad_eliminator_fire ()
{
	QCPP_ENTERF(12300, 3);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_eliminator_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_eliminator_fire, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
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
	QSETF(G->self, fld::effects, 544062, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_PLASMA_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize(E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONELIMATOR, ad_SPEED_PLASMA);
	qc::ad_launch_plasma(ad_org, ad_vec, G->ad_CT_MONELIMATOR, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:195
void ad_elim_atk1 ()
{
	QCPP_ENTERF(12301, 7);
	// void() ad_elim_atk1 =[ $attack1, ad_elim_atk2 ] {
	QCPP_STATE(31.0f, G->ad_elim_atk2);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68759, "enforcer/elim_pg_load.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(544094, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:197
void ad_elim_atk2 ()
{
	QCPP_ENTERF(12302, 3);
	// void() ad_elim_atk2 =[ $attack2, ad_elim_atk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_elim_atk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544098, 1, qct::ad_monster_footstep);
	QCPP_CALL(544099, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:198
void ad_elim_atk3 ()
{
	QCPP_ENTERF(12303, 2);
	// void() ad_elim_atk3 =[ $attack3, ad_elim_atk4 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_elim_atk4);
	QCPP_CALL(544102, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:199
void ad_elim_atk4 ()
{
	QCPP_ENTERF(12304, 2);
	// void() ad_elim_atk4 =[ $attack4, ad_elim_atk5 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_elim_atk5);
	QCPP_CALL(544105, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:200
void ad_elim_atk5 ()
{
	QCPP_ENTERF(12305, 2);
	// void() ad_elim_atk5 =[ $attack5, ad_elim_atk6 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_elim_atk6);
	QCPP_CALL(544108, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:201
void ad_elim_atk6 ()
{
	QCPP_ENTERF(12306, 2);
	// void() ad_elim_atk6 =[ $attack6, ad_elim_atk7 ] {ad_ai_face();ad_eliminator_fire();};
	QCPP_STATE(36.0f, G->ad_elim_atk7);
	QCPP_CALL(544111, 0, qct::ad_ai_face);
	QCPP_CALL(544112, 0, qct::ad_eliminator_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:202
void ad_elim_atk7 ()
{
	QCPP_ENTERF(12307, 2);
	// void() ad_elim_atk7 =[ $attack7, ad_elim_atk8 ] {};
	QCPP_STATE(37.0f, G->ad_elim_atk8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:203
void ad_elim_atk8 ()
{
	QCPP_ENTERF(12308, 2);
	// void() ad_elim_atk8 =[ $attack8, ad_elim_atk9 ] {};
	QCPP_STATE(38.0f, G->ad_elim_atk9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:204
void ad_elim_atk9 ()
{
	QCPP_ENTERF(12309, 2);
	// void() ad_elim_atk9 =[ $attack5, ad_elim_atk10 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_elim_atk10);
	QCPP_CALL(544119, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:205
void ad_elim_atk10 ()
{
	QCPP_ENTERF(12310, 2);
	// void() ad_elim_atk10 =[ $attack6, ad_elim_atk11 ] {ad_ai_face();ad_eliminator_fire();};
	QCPP_STATE(36.0f, G->ad_elim_atk11);
	QCPP_CALL(544122, 0, qct::ad_ai_face);
	QCPP_CALL(544123, 0, qct::ad_eliminator_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:206
void ad_elim_atk11 ()
{
	QCPP_ENTERF(12311, 2);
	// void() ad_elim_atk11 =[ $attack7, ad_elim_atk12 ] {};
	QCPP_STATE(37.0f, G->ad_elim_atk12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:207
void ad_elim_atk12 ()
{
	QCPP_ENTERF(12312, 2);
	// void() ad_elim_atk12 =[ $attack8, ad_elim_atk13 ] {};
	QCPP_STATE(38.0f, G->ad_elim_atk13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:208
void ad_elim_atk13 ()
{
	QCPP_ENTERF(12313, 2);
	// void() ad_elim_atk13 =[ $attack9, ad_elim_atk14 ] {ad_ai_face();};
	QCPP_STATE(39.0f, G->ad_elim_atk14);
	QCPP_CALL(544130, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:209
void ad_elim_atk14 ()
{
	QCPP_ENTERF(12314, 2);
	// void() ad_elim_atk14 =[ $attack10, ad_enf_run1 ] {ad_ai_face();ad_SUB_CheckRefire (ad_elim_atk1);};
	QCPP_STATE(40.0f, G->ad_enf_run1);
	QCPP_CALL(544133, 0, qct::ad_ai_face);
	I(OFS_PARM0) = G->ad_elim_atk1;
	QCPP_CALL(544135, 1, qct::ad_SUB_CheckRefire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:212
void ad_enf_paina1 ()
{
	QCPP_ENTERF(12315, 2);
	// void() ad_enf_paina1 =[ $paina1, ad_enf_paina2 ] {};
	QCPP_STATE(66.0f, G->ad_enf_paina2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:213
void ad_enf_paina2 ()
{
	QCPP_ENTERF(12316, 2);
	// void() ad_enf_paina2 =[ $paina2, ad_enf_paina3 ] {};
	QCPP_STATE(67.0f, G->ad_enf_paina3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:214
void ad_enf_paina3 ()
{
	QCPP_ENTERF(12317, 2);
	// void() ad_enf_paina3 =[ $paina3, ad_enf_paina4 ] {};
	QCPP_STATE(68.0f, G->ad_enf_paina4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:215
void ad_enf_paina4 ()
{
	QCPP_ENTERF(12318, 2);
	// void() ad_enf_paina4 =[ $paina4, ad_enf_run1 ] {};
	QCPP_STATE(69.0f, G->ad_enf_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:218
void ad_enf_painb1 ()
{
	QCPP_ENTERF(12319, 2);
	// void() ad_enf_painb1 =[ $painb1, ad_enf_painb2 ] {};
	QCPP_STATE(70.0f, G->ad_enf_painb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:219
void ad_enf_painb2 ()
{
	QCPP_ENTERF(12320, 2);
	// void() ad_enf_painb2 =[ $painb2, ad_enf_painb3 ] {};
	QCPP_STATE(71.0f, G->ad_enf_painb3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:220
void ad_enf_painb3 ()
{
	QCPP_ENTERF(12321, 2);
	// void() ad_enf_painb3 =[ $painb3, ad_enf_painb4 ] {};
	QCPP_STATE(72.0f, G->ad_enf_painb4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:221
void ad_enf_painb4 ()
{
	QCPP_ENTERF(12322, 2);
	// void() ad_enf_painb4 =[ $painb4, ad_enf_painb5 ] {};
	QCPP_STATE(73.0f, G->ad_enf_painb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:222
void ad_enf_painb5 ()
{
	QCPP_ENTERF(12323, 2);
	// void() ad_enf_painb5 =[ $painb5, ad_enf_run1 ] {};
	QCPP_STATE(74.0f, G->ad_enf_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:225
void ad_enf_painc1 ()
{
	QCPP_ENTERF(12324, 2);
	// void() ad_enf_painc1 =[ $painc1, ad_enf_painc2 ] {};
	QCPP_STATE(75.0f, G->ad_enf_painc2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:226
void ad_enf_painc2 ()
{
	QCPP_ENTERF(12325, 3);
	// void() ad_enf_painc2 =[ $painc2, ad_enf_painc3 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(76.0f, G->ad_enf_painc3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544159, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:227
void ad_enf_painc3 ()
{
	QCPP_ENTERF(12326, 2);
	// void() ad_enf_painc3 =[ $painc3, ad_enf_painc4 ] {};
	QCPP_STATE(77.0f, G->ad_enf_painc4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:228
void ad_enf_painc4 ()
{
	QCPP_ENTERF(12327, 2);
	// void() ad_enf_painc4 =[ $painc4, ad_enf_painc5 ] {};
	QCPP_STATE(78.0f, G->ad_enf_painc5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:229
void ad_enf_painc5 ()
{
	QCPP_ENTERF(12328, 2);
	// void() ad_enf_painc5 =[ $painc5, ad_enf_painc6 ] {};
	QCPP_STATE(79.0f, G->ad_enf_painc6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:230
void ad_enf_painc6 ()
{
	QCPP_ENTERF(12329, 2);
	// void() ad_enf_painc6 =[ $painc6, ad_enf_painc7 ] {};
	QCPP_STATE(80.0f, G->ad_enf_painc7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:231
void ad_enf_painc7 ()
{
	QCPP_ENTERF(12330, 2);
	// void() ad_enf_painc7 =[ $painc7, ad_enf_painc8 ] {};
	QCPP_STATE(81.0f, G->ad_enf_painc8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:232
void ad_enf_painc8 ()
{
	QCPP_ENTERF(12331, 2);
	// void() ad_enf_painc8 =[ $painc8, ad_enf_run1 ] {};
	QCPP_STATE(82.0f, G->ad_enf_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:235
void ad_enf_paind1 ()
{
	QCPP_ENTERF(12332, 2);
	// void() ad_enf_paind1 =[ $paind1, ad_enf_paind2 ] {};
	QCPP_STATE(83.0f, G->ad_enf_paind2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:236
void ad_enf_paind2 ()
{
	QCPP_ENTERF(12333, 2);
	// void() ad_enf_paind2 =[ $paind2, ad_enf_paind3 ] {};
	QCPP_STATE(84.0f, G->ad_enf_paind3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:237
void ad_enf_paind3 ()
{
	QCPP_ENTERF(12334, 3);
	// void() ad_enf_paind3 =[ $paind3, ad_enf_paind4 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(85.0f, G->ad_enf_paind4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544179, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:238
void ad_enf_paind4 ()
{
	QCPP_ENTERF(12335, 3);
	// void() ad_enf_paind4 =[ $paind4, ad_enf_paind5 ] {ad_ai_painforward(2);};
	QCPP_STATE(86.0f, G->ad_enf_paind5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(544183, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:239
void ad_enf_paind5 ()
{
	QCPP_ENTERF(12336, 3);
	// void() ad_enf_paind5 =[ $paind5, ad_enf_paind6 ] {ad_ai_painforward(1);};
	QCPP_STATE(87.0f, G->ad_enf_paind6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544187, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:240
void ad_enf_paind6 ()
{
	QCPP_ENTERF(12337, 2);
	// void() ad_enf_paind6 =[ $paind6, ad_enf_paind7 ] {};
	QCPP_STATE(88.0f, G->ad_enf_paind7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:241
void ad_enf_paind7 ()
{
	QCPP_ENTERF(12338, 2);
	// void() ad_enf_paind7 =[ $paind7, ad_enf_paind8 ] {};
	QCPP_STATE(89.0f, G->ad_enf_paind8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:242
void ad_enf_paind8 ()
{
	QCPP_ENTERF(12339, 2);
	// void() ad_enf_paind8 =[ $paind8, ad_enf_paind9 ] {};
	QCPP_STATE(90.0f, G->ad_enf_paind9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:243
void ad_enf_paind9 ()
{
	QCPP_ENTERF(12340, 2);
	// void() ad_enf_paind9 =[ $paind9, ad_enf_paind10 ] {};
	QCPP_STATE(91.0f, G->ad_enf_paind10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:244
void ad_enf_paind10 ()
{
	QCPP_ENTERF(12341, 2);
	// void() ad_enf_paind10 =[ $paind10, ad_enf_paind11 ] {};
	QCPP_STATE(92.0f, G->ad_enf_paind11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:245
void ad_enf_paind11 ()
{
	QCPP_ENTERF(12342, 3);
	// void() ad_enf_paind11 =[ $paind11, ad_enf_paind12 ] {ad_ai_painforward(1);};
	QCPP_STATE(93.0f, G->ad_enf_paind12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544201, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:246
void ad_enf_paind12 ()
{
	QCPP_ENTERF(12343, 3);
	// void() ad_enf_paind12 =[ $paind12, ad_enf_paind13 ] {ad_ai_painforward(1);};
	QCPP_STATE(94.0f, G->ad_enf_paind13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544205, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:247
void ad_enf_paind13 ()
{
	QCPP_ENTERF(12344, 3);
	// void() ad_enf_paind13 =[ $paind13, ad_enf_paind14 ] {ad_ai_painforward(1);};
	QCPP_STATE(95.0f, G->ad_enf_paind14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544209, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:248
void ad_enf_paind14 ()
{
	QCPP_ENTERF(12345, 2);
	// void() ad_enf_paind14 =[ $paind14, ad_enf_paind15 ] {};
	QCPP_STATE(96.0f, G->ad_enf_paind15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:249
void ad_enf_paind15 ()
{
	QCPP_ENTERF(12346, 2);
	// void() ad_enf_paind15 =[ $paind15, ad_enf_paind16 ] {};
	QCPP_STATE(97.0f, G->ad_enf_paind16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:250
void ad_enf_paind16 ()
{
	QCPP_ENTERF(12347, 3);
	// void() ad_enf_paind16 =[ $paind16, ad_enf_paind17 ] {ad_ai_pain(1);};
	QCPP_STATE(98.0f, G->ad_enf_paind17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544217, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:251
void ad_enf_paind17 ()
{
	QCPP_ENTERF(12348, 3);
	// void() ad_enf_paind17 =[ $paind17, ad_enf_paind18 ] {ad_ai_pain(1);};
	QCPP_STATE(99.0f, G->ad_enf_paind18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544221, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:252
void ad_enf_paind18 ()
{
	QCPP_ENTERF(12349, 2);
	// void() ad_enf_paind18 =[ $paind18, ad_enf_paind19 ] {};
	QCPP_STATE(100.0f, G->ad_enf_paind19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:253
void ad_enf_paind19 ()
{
	QCPP_ENTERF(12350, 2);
	// void() ad_enf_paind19 =[ $paind19, ad_enf_run1 ] {};
	QCPP_STATE(101.0f, G->ad_enf_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:257
void ad_enf_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(12351, 3);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 544234, F(OFS_RETURN));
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
			// if (self.lip < 0.2) ad_enf_paina1 ();
			if (E(G->self)->lip < 0.200000003f)
			{
				qc::ad_enf_paina1();
				// else if (self.lip < 0.4) ad_enf_painb1 ();
				goto s544284;
			}
			if (E(G->self)->lip < 0.400000006f)
			{
				qc::ad_enf_painb1();
				// else if (self.lip < 0.7) ad_enf_painc1 ();
				goto s544284;
			}
			if (E(G->self)->lip < 0.699999988f)
			{
				qc::ad_enf_painc1();
				// else {
				goto s544284;
			}
			// self.ad_pain_finished = time + 2;
			QSETF(G->self, fld::ad_pain_finished, 544271, G->time + 2.0f);
			// ad_enf_paind1 ();
			qc::ad_enf_paind1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.9;
			QSETF(G->self, fld::ad_pain_finished, 544279, G->time + 1.89999998f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 544281, 0.0f);
			// ad_enf_paind1 ();
			qc::ad_enf_paind1();
		}
		// };
	}
s544284:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:288
void ad_enf_die1 ()
{
	QCPP_ENTERF(12352, 2);
	// void() ad_enf_die1 =[ $death1, ad_enf_die2 ] {};
	QCPP_STATE(41.0f, G->ad_enf_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:289
void ad_enf_die2 ()
{
	QCPP_ENTERF(12353, 2);
	// void() ad_enf_die2 =[ $death2, ad_enf_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(42.0f, G->ad_enf_die3);
	QCPP_CALL(544288, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:290
void ad_enf_die3 ()
{
	QCPP_ENTERF(12354, 2);
	// void() ad_enf_die3 =[ $death3, ad_enf_die4 ] {ad_monster_check_gib();
	QCPP_STATE(43.0f, G->ad_enf_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	QSETF(G->self, fld::solid, 544292, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:292
void ad_enf_die4 ()
{
	QCPP_ENTERF(12355, 3);
	// void() ad_enf_die4 =[ $death4, ad_enf_die5 ] {ad_ai_forward(14);};
	QCPP_STATE(44.0f, G->ad_enf_die5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(544300, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:293
void ad_enf_die5 ()
{
	QCPP_ENTERF(12356, 3);
	// void() ad_enf_die5 =[ $death5, ad_enf_die6 ] {ad_ai_forward(2);};
	QCPP_STATE(45.0f, G->ad_enf_die6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(544304, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:294
void ad_enf_die6 ()
{
	QCPP_ENTERF(12357, 2);
	// void() ad_enf_die6 =[ $death6, ad_enf_die7 ] {};
	QCPP_STATE(46.0f, G->ad_enf_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:295
void ad_enf_die7 ()
{
	QCPP_ENTERF(12358, 2);
	// void() ad_enf_die7 =[ $death7, ad_enf_die8 ] {};
	QCPP_STATE(47.0f, G->ad_enf_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:296
void ad_enf_die8 ()
{
	QCPP_ENTERF(12359, 2);
	// void() ad_enf_die8 =[ $death8, ad_enf_die9 ] {};
	QCPP_STATE(48.0f, G->ad_enf_die9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:297
void ad_enf_die9 ()
{
	QCPP_ENTERF(12360, 3);
	// void() ad_enf_die9 =[ $death9, ad_enf_die10 ] {ad_ai_forward(3);};
	QCPP_STATE(49.0f, G->ad_enf_die10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(544314, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:298
void ad_enf_die10 ()
{
	QCPP_ENTERF(12361, 3);
	// void() ad_enf_die10 =[ $death10, ad_enf_die11 ] {ad_ai_forward(5);};
	QCPP_STATE(50.0f, G->ad_enf_die11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544318, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:299
void ad_enf_die11 ()
{
	QCPP_ENTERF(12362, 3);
	// void() ad_enf_die11 =[ $death11, ad_enf_die12 ] {ad_ai_forward(5);};
	QCPP_STATE(51.0f, G->ad_enf_die12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544322, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:300
void ad_enf_die12 ()
{
	QCPP_ENTERF(12363, 3);
	// void() ad_enf_die12 =[ $death12, ad_enf_die13 ] {ad_ai_forward(5);};
	QCPP_STATE(52.0f, G->ad_enf_die13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544326, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:301
void ad_enf_die13 ()
{
	QCPP_ENTERF(12364, 2);
	// void() ad_enf_die13 =[ $death13, ad_enf_die14 ] {ad_monster_death_postcheck();};
	QCPP_STATE(53.0f, G->ad_enf_die14);
	QCPP_CALL(544329, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:302
void ad_enf_die14 ()
{
	QCPP_ENTERF(12365, 2);
	// void() ad_enf_die14 =[ $death14, ad_enf_die14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(54.0f, G->ad_enf_die14);
	QCPP_CALL(544332, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:305
void ad_enf_fdie1 ()
{
	QCPP_ENTERF(12366, 2);
	// void() ad_enf_fdie1 =[ $fdeath1, ad_enf_fdie2 ] {};
	QCPP_STATE(55.0f, G->ad_enf_fdie2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:306
void ad_enf_fdie2 ()
{
	QCPP_ENTERF(12367, 2);
	// void() ad_enf_fdie2 =[ $fdeath2, ad_enf_fdie3 ] {ad_monster_check_gib();};
	QCPP_STATE(56.0f, G->ad_enf_fdie3);
	QCPP_CALL(544337, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:307
void ad_enf_fdie3 ()
{
	QCPP_ENTERF(12368, 2);
	// void() ad_enf_fdie3 =[ $fdeath3, ad_enf_fdie4 ] {ad_monster_check_gib();
	QCPP_STATE(57.0f, G->ad_enf_fdie4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	QSETF(G->self, fld::solid, 544341, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:309
void ad_enf_fdie4 ()
{
	QCPP_ENTERF(12369, 2);
	// void() ad_enf_fdie4 =[ $fdeath4, ad_enf_fdie5 ] {};
	QCPP_STATE(58.0f, G->ad_enf_fdie5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:310
void ad_enf_fdie5 ()
{
	QCPP_ENTERF(12370, 2);
	// void() ad_enf_fdie5 =[ $fdeath5, ad_enf_fdie6 ] {};
	QCPP_STATE(59.0f, G->ad_enf_fdie6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:311
void ad_enf_fdie6 ()
{
	QCPP_ENTERF(12371, 2);
	// void() ad_enf_fdie6 =[ $fdeath6, ad_enf_fdie7 ] {};
	QCPP_STATE(60.0f, G->ad_enf_fdie7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:312
void ad_enf_fdie7 ()
{
	QCPP_ENTERF(12372, 2);
	// void() ad_enf_fdie7 =[ $fdeath7, ad_enf_fdie8 ] {};
	QCPP_STATE(61.0f, G->ad_enf_fdie8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:313
void ad_enf_fdie8 ()
{
	QCPP_ENTERF(12373, 2);
	// void() ad_enf_fdie8 =[ $fdeath8, ad_enf_fdie9 ] {};
	QCPP_STATE(62.0f, G->ad_enf_fdie9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:314
void ad_enf_fdie9 ()
{
	QCPP_ENTERF(12374, 2);
	// void() ad_enf_fdie9 =[ $fdeath9, ad_enf_fdie10 ] {};
	QCPP_STATE(63.0f, G->ad_enf_fdie10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:315
void ad_enf_fdie10 ()
{
	QCPP_ENTERF(12375, 2);
	// void() ad_enf_fdie10 =[ $fdeath10, ad_enf_fdie11 ] {ad_monster_death_postcheck();};
	QCPP_STATE(64.0f, G->ad_enf_fdie11);
	QCPP_CALL(544360, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:316
void ad_enf_fdie11 ()
{
	QCPP_ENTERF(12376, 2);
	// void() ad_enf_fdie11 =[ $fdeath11, ad_enf_fdie11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(65.0f, G->ad_enf_fdie11);
	QCPP_CALL(544363, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:320
void ad_enf_die ()
{
	QCPP_ENTERF(12377, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55588, "enforcer/death1.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_enf_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_enf_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_enf_fdie1 ();
		qc::ad_enf_fdie1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:336
void ad_monster_base_enforcer ()
{
	QCPP_ENTERF(12378, 8);
	// self.mdl = "progs/mon_enforcer.mdl";
	QSETI(G->self, fld::mdl, 544381, QSTR(68761, "progs/mon_enforcer.mdl"));
	// self.ad_headmdl = "progs/h_enforcer.mdl";
	QSETI(G->self, fld::ad_headmdl, 544383, QSTR(68762, "progs/h_enforcer.mdl"));
	// self.ad_gib1mdl = "progs/w_enforcergun.mdl"; // Unique weapon
	QSETI(G->self, fld::ad_gib1mdl, 544385, QSTR(68763, "progs/w_enforcergun.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	QSETF(G->self, fld::ad_gib1sound, 544393, G->VR_MELEE_JUMP_);
	// precache_sound ("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55588, "enforcer/death1.wav"));
	// self.ad_pain_sound = "enforcer/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 544397, QSTR(55592, "enforcer/pain1.wav"));
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 544399, QSTR(55593, "enforcer/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 544405, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 544407, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 544412, G->AID_LAVA_NAILS_);
	}
	// self.ad_gibhealth = -35;
	QSETF(G->self, fld::ad_gibhealth, 544414, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 544416, 0.0f);
	// self.ad_pain_flinch = 20;    // low pain threshold
	QSETF(G->self, fld::ad_pain_flinch, 544418, 20.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Long pain animation for axe
	QSETF(G->self, fld::ad_pain_longanim, 544420, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy player
	QSETF(G->self, fld::ad_steptype, 544422, G->AID_LAVA_NAILS_);
	// self.ad_attack_offset = '28 8.5 16'; // End of Gun
	QSETV3(G->self, fld::ad_attack_offset, 544424, glm::vec3(28.0f, 8.5f, 16.0f));
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ(E(G->self)->ad_deathstring, QSTR(53425, "")))
	{
		// self.ad_deathstring = " was blasted by an Enforcer\n";
		QSETI(G->self, fld::ad_deathstring, 544429, QSTR(56598, " was blasted by an Enforcer\n"));
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 544431, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 544433, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 544435, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 544437, 0.0f);
	// if (self.ad_classtype == ad_CT_MONELIMATOR) self.ad_resist_cells = 0.5;
	if (E(G->self)->ad_classtype == G->ad_CT_MONELIMATOR)
	{
		QSETF(G->self, fld::ad_resist_cells, 544442, 0.5f);
		// else if (self.ad_classtype == ad_CT_MONDEFENDER) self.ad_resist_rockets = 0.5;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONDEFENDER)
	{
		QSETF(G->self, fld::ad_resist_rockets, 544448, 0.5f);
	}
	// self.ad_th_stand = ad_enf_stand1;
	QSETI(G->self, fld::ad_th_stand, 544450, G->ad_enf_stand1);
	// self.ad_th_walk = ad_enf_walk1;
	QSETI(G->self, fld::ad_th_walk, 544452, G->ad_enf_walk1);
	// self.ad_th_run = ad_enf_run1;
	QSETI(G->self, fld::ad_th_run, 544454, G->ad_enf_run1);
	// self.ad_th_pain = ad_enf_pain;
	QSETI(G->self, fld::ad_th_pain, 544456, G->ad_enf_pain);
	// self.ad_th_die = ad_enf_die;
	QSETI(G->self, fld::ad_th_die, 544458, G->ad_enf_die);
	// self.ad_classgroup = ad_CG_ENFORCER;
	QSETF(G->self, fld::ad_classgroup, 544460, G->ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 544462, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:382
void ad_monster_enforcer ()
{
	QCPP_ENTERF(12379, 1);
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
	// self.ad_classtype = ad_CT_MONENFORCER;
	QSETF(G->self, fld::ad_classtype, 544474, G->ad_CT_MONENFORCER);
	// precache_model (ad_MODEL_PROJ_LASER); // Originally - progs/laser.mdl
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 544482, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_LASERGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASERGRN);
	}
	// if (self.health < 1) self.health = ad_HP_MONENFORCER;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 544489, G->VR_TD_FROM_);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E(G->self)->ammo_cells < 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 544494, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 3;
	}
	else if (E(G->self)->ammo_cells == 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 544500, 3.0f);
	}
	// self.ad_exactskin = rint((random()*3)-0.5);
	t0 = qbi::random() * 3.0f;
	F(OFS_RETURN) = qbi::rint(t0 + -0.5f);
	QSETF(G->self, fld::ad_exactskin, 544506, F(OFS_RETURN));
	// self.ad_gib1skin = 0;
	QSETF(G->self, fld::ad_gib1skin, 544508, 0.0f);
	// self.ad_idle_sound = "enforcer/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 544510, QSTR(55591, "enforcer/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_count = 4;
	QSETF(G->self, fld::ad_sight_count, 544514, 4.0f);
	// self.ad_sight_sound = "enforcer/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 544516, QSTR(53647, "enforcer/sight1.wav"));
	// self.ad_sight_sound2 = "enforcer/sight2.wav";
	QSETI(G->self, fld::ad_sight_sound2, 544518, QSTR(53648, "enforcer/sight2.wav"));
	// self.ad_sight_sound3 = "enforcer/sight3.wav";
	QSETI(G->self, fld::ad_sight_sound3, 544520, QSTR(53649, "enforcer/sight3.wav"));
	// self.ad_sight_sound4 = "enforcer/sight4.wav";
	QSETI(G->self, fld::ad_sight_sound4, 544522, QSTR(53650, "enforcer/sight4.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound (self.ad_sight_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound2));
	// precache_sound (self.ad_sight_sound3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound3));
	// precache_sound (self.ad_sight_sound4);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound4));
	// precache_sound (ad_SOUND_LASER_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
	// precache_sound (ad_SOUND_LASER_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
	// self.ad_th_missile = ad_enf_atk1;
	QSETI(G->self, fld::ad_th_missile, 544536, G->ad_enf_atk1);
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer();
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:427
void ad_monster_defender ()
{
	QCPP_ENTERF(12380, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_DEFENDER)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_MONDEFENDER;
	QSETF(G->self, fld::ad_classtype, 544549, G->ad_CT_MONDEFENDER);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 544557, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADEGRN);
	}
	// if (self.health < 1) self.health = 100;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 544564, 100.0f);
	}
	// if (self.ammo_shells < 0) self.ammo_shells = 0;
	if (E(G->self)->ammo_shells < 0.0f)
	{
		QSETF(G->self, fld::ammo_shells, 544569, 0.0f);
		// else if (self.ammo_shells == 0) self.ammo_shells = 5;
	}
	else if (E(G->self)->ammo_shells == 0.0f)
	{
		QSETF(G->self, fld::ammo_shells, 544575, 5.0f);
	}
	// self.ad_exactskin = 3 + rint((random()*3)-0.5);
	t0 = qbi::random() * 3.0f;
	t0 = 3.0f + qbi::rint(t0 + -0.5f);
	QSETF(G->self, fld::ad_exactskin, 544582, t0);
	// self.ad_gib1skin = 1;
	QSETF(G->self, fld::ad_gib1skin, 544584, 1.0f);
	// self.ad_idle_sound = "enforcer/def_idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 544586, QSTR(68767, "enforcer/def_idle1.wav"));
	// self.ad_idle_sound2 = "enforcer/def_idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 544588, QSTR(68768, "enforcer/def_idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// self.ad_sight_sound = "enforcer/def_sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 544594, QSTR(68769, "enforcer/def_sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("enforcer/def_ssg_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68758, "enforcer/def_ssg_load.wav"));
	// precache_sound ("enforcer/def_ssg_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(68757, "enforcer/def_ssg_fire.wav"));
	// self.ad_th_missile = ad_def_atkgl1;
	QSETI(G->self, fld::ad_th_missile, 544602, G->ad_def_atkgl1);
	// self.ad_th_melee = ad_def_atkssg1;
	QSETI(G->self, fld::ad_th_melee, 544604, G->ad_def_atkssg1);
	// self.ad_th_checkattack = ad_DefenderCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 544606, G->ad_DefenderCheckAttack);
	// self.ad_bouncegrenade = ad_TRUE;
	QSETF(G->self, fld::ad_bouncegrenade, 544608, G->TRUE_);
	// self.ad_deathstring = " was destroyed by a Defender\n";
	QSETI(G->self, fld::ad_deathstring, 544610, QSTR(68770, " was destroyed by a Defender\n"));
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_enforcer.qc:471
void ad_monster_eliminator ()
{
	QCPP_ENTERF(12381, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_ELIMINATOR)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->AID_LAVA_NAILS_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_MONELIMATOR;
	QSETF(G->self, fld::ad_classtype, 544623, G->ad_CT_MONELIMATOR);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 544631, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMAGRN);
	}
	// if (self.health < 1) self.health = 120;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 544638, 120.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E(G->self)->ammo_cells < 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 544643, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 5;
	}
	else if (E(G->self)->ammo_cells == 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 544649, 5.0f);
	}
	// self.ad_exactskin = 6 + rint((random()*3)-0.5);
	t0 = qbi::random() * 3.0f;
	t0 = 6.0f + qbi::rint(t0 + -0.5f);
	QSETF(G->self, fld::ad_exactskin, 544656, t0);
	// self.ad_gib1skin = 2;
	QSETF(G->self, fld::ad_gib1skin, 544658, 2.0f);
	// self.ad_idle_sound = "enforcer/elim_idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 544660, QSTR(68771, "enforcer/elim_idle1.wav"));
	// self.ad_idle_sound2 = "enforcer/elim_idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 544662, QSTR(68772, "enforcer/elim_idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// self.ad_sight_sound = "enforcer/elim_sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 544668, QSTR(68773, "enforcer/elim_sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("enforcer/elim_pg_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68759, "enforcer/elim_pg_load.wav"));
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// self.ad_th_missile = ad_elim_atk1;
	QSETI(G->self, fld::ad_th_missile, 544678, G->ad_elim_atk1);
	// self.ad_th_checkattack = ad_EliminatorCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 544680, G->ad_EliminatorCheckAttack);
	// self.ad_deathstring = " was assasinated by a Eliminator\n";
	QSETI(G->self, fld::ad_deathstring, 544682, QSTR(68774, " was assasinated by a Eliminator\n"));
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_enf_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand1 ();
	QCPP_DONEG();
}
void ad_enf_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand2 ();
	QCPP_DONEG();
}
void ad_enf_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand3 ();
	QCPP_DONEG();
}
void ad_enf_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand4 ();
	QCPP_DONEG();
}
void ad_enf_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand5 ();
	QCPP_DONEG();
}
void ad_enf_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand6 ();
	QCPP_DONEG();
}
void ad_enf_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand7 ();
	QCPP_DONEG();
}
void ad_enf_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk1 ();
	QCPP_DONEG();
}
void ad_enf_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk2 ();
	QCPP_DONEG();
}
void ad_enf_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk3 ();
	QCPP_DONEG();
}
void ad_enf_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk4 ();
	QCPP_DONEG();
}
void ad_enf_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk5 ();
	QCPP_DONEG();
}
void ad_enf_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk6 ();
	QCPP_DONEG();
}
void ad_enf_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk7 ();
	QCPP_DONEG();
}
void ad_enf_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk8 ();
	QCPP_DONEG();
}
void ad_enf_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk9 ();
	QCPP_DONEG();
}
void ad_enf_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk10 ();
	QCPP_DONEG();
}
void ad_enf_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk11 ();
	QCPP_DONEG();
}
void ad_enf_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk12 ();
	QCPP_DONEG();
}
void ad_enf_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk13 ();
	QCPP_DONEG();
}
void ad_enf_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk14 ();
	QCPP_DONEG();
}
void ad_enf_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk15 ();
	QCPP_DONEG();
}
void ad_enf_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk16 ();
	QCPP_DONEG();
}
void ad_enf_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run1 ();
	QCPP_DONEG();
}
void ad_enf_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run2 ();
	QCPP_DONEG();
}
void ad_enf_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run3 ();
	QCPP_DONEG();
}
void ad_enf_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run4 ();
	QCPP_DONEG();
}
void ad_enf_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run5 ();
	QCPP_DONEG();
}
void ad_enf_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run6 ();
	QCPP_DONEG();
}
void ad_enf_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run7 ();
	QCPP_DONEG();
}
void ad_enf_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run8 ();
	QCPP_DONEG();
}
void ad_enforcer_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_enforcer_fire ();
	QCPP_DONEG();
}
void ad_enf_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk1 ();
	QCPP_DONEG();
}
void ad_enf_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk2 ();
	QCPP_DONEG();
}
void ad_enf_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk3 ();
	QCPP_DONEG();
}
void ad_enf_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk4 ();
	QCPP_DONEG();
}
void ad_enf_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk5 ();
	QCPP_DONEG();
}
void ad_enf_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk6 ();
	QCPP_DONEG();
}
void ad_enf_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk7 ();
	QCPP_DONEG();
}
void ad_enf_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk8 ();
	QCPP_DONEG();
}
void ad_enf_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk9 ();
	QCPP_DONEG();
}
void ad_enf_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk10 ();
	QCPP_DONEG();
}
void ad_enf_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk11 ();
	QCPP_DONEG();
}
void ad_enf_atk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk12 ();
	QCPP_DONEG();
}
void ad_enf_atk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk13 ();
	QCPP_DONEG();
}
void ad_enf_atk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk14 ();
	QCPP_DONEG();
}
void ad_defender_ssg ()
{
	float *const qg = qcvm->globals;
	qc::ad_defender_ssg ();
	QCPP_DONEG();
}
void ad_def_atkssg1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg1 ();
	QCPP_DONEG();
}
void ad_def_atkssg2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg2 ();
	QCPP_DONEG();
}
void ad_def_atkssg3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg3 ();
	QCPP_DONEG();
}
void ad_def_atkssg4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg4 ();
	QCPP_DONEG();
}
void ad_def_atkssg5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg5 ();
	QCPP_DONEG();
}
void ad_def_atkssg6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg6 ();
	QCPP_DONEG();
}
void ad_def_atkssg7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg7 ();
	QCPP_DONEG();
}
void ad_def_atkssg8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg8 ();
	QCPP_DONEG();
}
void ad_def_atkssg9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg9 ();
	QCPP_DONEG();
}
void ad_def_atkssg10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg10 ();
	QCPP_DONEG();
}
void ad_def_atkgl1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl1 ();
	QCPP_DONEG();
}
void ad_def_atkgl2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl2 ();
	QCPP_DONEG();
}
void ad_def_atkgl3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl3 ();
	QCPP_DONEG();
}
void ad_def_atkgl4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl4 ();
	QCPP_DONEG();
}
void ad_def_atkgl5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl5 ();
	QCPP_DONEG();
}
void ad_def_atkgl6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl6 ();
	QCPP_DONEG();
}
void ad_def_atkgl7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl7 ();
	QCPP_DONEG();
}
void ad_def_atkgl8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl8 ();
	QCPP_DONEG();
}
void ad_def_atkgl9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl9 ();
	QCPP_DONEG();
}
void ad_def_atkgl10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl10 ();
	QCPP_DONEG();
}
void ad_eliminator_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_eliminator_fire ();
	QCPP_DONEG();
}
void ad_elim_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk1 ();
	QCPP_DONEG();
}
void ad_elim_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk2 ();
	QCPP_DONEG();
}
void ad_elim_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk3 ();
	QCPP_DONEG();
}
void ad_elim_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk4 ();
	QCPP_DONEG();
}
void ad_elim_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk5 ();
	QCPP_DONEG();
}
void ad_elim_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk6 ();
	QCPP_DONEG();
}
void ad_elim_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk7 ();
	QCPP_DONEG();
}
void ad_elim_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk8 ();
	QCPP_DONEG();
}
void ad_elim_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk9 ();
	QCPP_DONEG();
}
void ad_elim_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk10 ();
	QCPP_DONEG();
}
void ad_elim_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk11 ();
	QCPP_DONEG();
}
void ad_elim_atk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk12 ();
	QCPP_DONEG();
}
void ad_elim_atk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk13 ();
	QCPP_DONEG();
}
void ad_elim_atk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk14 ();
	QCPP_DONEG();
}
void ad_enf_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paina1 ();
	QCPP_DONEG();
}
void ad_enf_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paina2 ();
	QCPP_DONEG();
}
void ad_enf_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paina3 ();
	QCPP_DONEG();
}
void ad_enf_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paina4 ();
	QCPP_DONEG();
}
void ad_enf_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb1 ();
	QCPP_DONEG();
}
void ad_enf_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb2 ();
	QCPP_DONEG();
}
void ad_enf_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb3 ();
	QCPP_DONEG();
}
void ad_enf_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb4 ();
	QCPP_DONEG();
}
void ad_enf_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb5 ();
	QCPP_DONEG();
}
void ad_enf_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc1 ();
	QCPP_DONEG();
}
void ad_enf_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc2 ();
	QCPP_DONEG();
}
void ad_enf_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc3 ();
	QCPP_DONEG();
}
void ad_enf_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc4 ();
	QCPP_DONEG();
}
void ad_enf_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc5 ();
	QCPP_DONEG();
}
void ad_enf_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc6 ();
	QCPP_DONEG();
}
void ad_enf_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc7 ();
	QCPP_DONEG();
}
void ad_enf_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc8 ();
	QCPP_DONEG();
}
void ad_enf_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind1 ();
	QCPP_DONEG();
}
void ad_enf_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind2 ();
	QCPP_DONEG();
}
void ad_enf_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind3 ();
	QCPP_DONEG();
}
void ad_enf_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind4 ();
	QCPP_DONEG();
}
void ad_enf_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind5 ();
	QCPP_DONEG();
}
void ad_enf_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind6 ();
	QCPP_DONEG();
}
void ad_enf_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind7 ();
	QCPP_DONEG();
}
void ad_enf_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind8 ();
	QCPP_DONEG();
}
void ad_enf_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind9 ();
	QCPP_DONEG();
}
void ad_enf_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind10 ();
	QCPP_DONEG();
}
void ad_enf_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind11 ();
	QCPP_DONEG();
}
void ad_enf_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind12 ();
	QCPP_DONEG();
}
void ad_enf_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind13 ();
	QCPP_DONEG();
}
void ad_enf_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind14 ();
	QCPP_DONEG();
}
void ad_enf_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind15 ();
	QCPP_DONEG();
}
void ad_enf_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind16 ();
	QCPP_DONEG();
}
void ad_enf_paind17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind17 ();
	QCPP_DONEG();
}
void ad_enf_paind18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind18 ();
	QCPP_DONEG();
}
void ad_enf_paind19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind19 ();
	QCPP_DONEG();
}
void ad_enf_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_enf_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die1 ();
	QCPP_DONEG();
}
void ad_enf_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die2 ();
	QCPP_DONEG();
}
void ad_enf_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die3 ();
	QCPP_DONEG();
}
void ad_enf_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die4 ();
	QCPP_DONEG();
}
void ad_enf_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die5 ();
	QCPP_DONEG();
}
void ad_enf_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die6 ();
	QCPP_DONEG();
}
void ad_enf_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die7 ();
	QCPP_DONEG();
}
void ad_enf_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die8 ();
	QCPP_DONEG();
}
void ad_enf_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die9 ();
	QCPP_DONEG();
}
void ad_enf_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die10 ();
	QCPP_DONEG();
}
void ad_enf_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die11 ();
	QCPP_DONEG();
}
void ad_enf_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die12 ();
	QCPP_DONEG();
}
void ad_enf_die13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die13 ();
	QCPP_DONEG();
}
void ad_enf_die14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die14 ();
	QCPP_DONEG();
}
void ad_enf_fdie1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie1 ();
	QCPP_DONEG();
}
void ad_enf_fdie2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie2 ();
	QCPP_DONEG();
}
void ad_enf_fdie3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie3 ();
	QCPP_DONEG();
}
void ad_enf_fdie4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie4 ();
	QCPP_DONEG();
}
void ad_enf_fdie5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie5 ();
	QCPP_DONEG();
}
void ad_enf_fdie6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie6 ();
	QCPP_DONEG();
}
void ad_enf_fdie7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie7 ();
	QCPP_DONEG();
}
void ad_enf_fdie8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie8 ();
	QCPP_DONEG();
}
void ad_enf_fdie9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie9 ();
	QCPP_DONEG();
}
void ad_enf_fdie10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie10 ();
	QCPP_DONEG();
}
void ad_enf_fdie11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie11 ();
	QCPP_DONEG();
}
void ad_enf_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die ();
	QCPP_DONEG();
}
void ad_monster_base_enforcer ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_base_enforcer ();
	QCPP_DONEG();
}
void ad_monster_enforcer ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_enforcer ();
	QCPP_DONEG();
}
void ad_monster_defender ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_defender ();
	QCPP_DONEG();
}
void ad_monster_eliminator ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_eliminator ();
	QCPP_DONEG();
}
} // namespace qct
