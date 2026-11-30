// ad_mon_wizard.cpp -- the game code of QuakeC's ad/ad_mon_wizard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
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
constexpr int ad_attack_state = 3032;
constexpr int think = 44;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int v_angle = 70;
constexpr int owner = 95;
constexpr int nextthink = 46;
constexpr int enemy = 75;
constexpr int movedir = 96;
constexpr int health = 48;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_slide = 3386;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int flags = 76;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int ad_exactskin = 3383;
constexpr int ad_gib3skin = 3788;
constexpr int ad_gib2skin = 3787;
constexpr int ad_gib1skin = 3786;
constexpr int ad_classtype = 3226;
constexpr int ad_poisonous = 3098;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_blockudeath = 3820;
constexpr int ad_steptype = 3559;
constexpr int height = 536;
constexpr int ad_enemymaxdist = 3519;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int classname = 28;
constexpr int ad_gibondeath = 3777;
constexpr int spawnflags = 89;
constexpr int ad_minion_active = 3581;
constexpr int ad_bodyfadeaway = 3132;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int pointcontents = 36;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_wizard.qc:28
void ad_wiz_stand1 ()
{
	QCPP_ENTERF(12737, 2);
	// void() ad_wiz_stand1 =[ $hover1,  ad_wiz_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_wiz_stand2);
	QCPP_CALL(548042, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(548043, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:29
void ad_wiz_stand2 ()
{
	QCPP_ENTERF(12738, 2);
	// void() ad_wiz_stand2 =[ $hover2,  ad_wiz_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_wiz_stand3);
	QCPP_CALL(548046, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:30
void ad_wiz_stand3 ()
{
	QCPP_ENTERF(12739, 2);
	// void() ad_wiz_stand3 =[ $hover3,  ad_wiz_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_wiz_stand4);
	QCPP_CALL(548049, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:31
void ad_wiz_stand4 ()
{
	QCPP_ENTERF(12740, 2);
	// void() ad_wiz_stand4 =[ $hover4,  ad_wiz_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_wiz_stand5);
	QCPP_CALL(548052, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:32
void ad_wiz_stand5 ()
{
	QCPP_ENTERF(12741, 2);
	// void() ad_wiz_stand5 =[ $hover5,  ad_wiz_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_wiz_stand6);
	QCPP_CALL(548055, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:33
void ad_wiz_stand6 ()
{
	QCPP_ENTERF(12742, 2);
	// void() ad_wiz_stand6 =[ $hover6,  ad_wiz_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_wiz_stand7);
	QCPP_CALL(548058, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:34
void ad_wiz_stand7 ()
{
	QCPP_ENTERF(12743, 2);
	// void() ad_wiz_stand7 =[ $hover7,  ad_wiz_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_wiz_stand8);
	QCPP_CALL(548061, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:35
void ad_wiz_stand8 ()
{
	QCPP_ENTERF(12744, 2);
	// void() ad_wiz_stand8 =[ $hover8,  ad_wiz_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_wiz_stand1);
	QCPP_CALL(548064, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:38
void ad_wiz_walk1 ()
{
	QCPP_ENTERF(12745, 2);
	// void() ad_wiz_walk1 =[ $hover1,  ad_wiz_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(8);};
	QCPP_STATE(0.0f, G->ad_wiz_walk2);
	QCPP_CALL(548067, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548069, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:39
void ad_wiz_walk2 ()
{
	QCPP_ENTERF(12746, 3);
	// void() ad_wiz_walk2 =[ $hover2,  ad_wiz_walk3 ] {ad_ai_walk(8);};
	QCPP_STATE(1.0f, G->ad_wiz_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548073, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:40
void ad_wiz_walk3 ()
{
	QCPP_ENTERF(12747, 3);
	// void() ad_wiz_walk3 =[ $hover3,  ad_wiz_walk4 ] {ad_ai_walk(8);};
	QCPP_STATE(2.0f, G->ad_wiz_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548077, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:41
void ad_wiz_walk4 ()
{
	QCPP_ENTERF(12748, 3);
	// void() ad_wiz_walk4 =[ $hover4,  ad_wiz_walk5 ] {ad_ai_walk(8);};
	QCPP_STATE(3.0f, G->ad_wiz_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548081, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:42
void ad_wiz_walk5 ()
{
	QCPP_ENTERF(12749, 3);
	// void() ad_wiz_walk5 =[ $hover5,  ad_wiz_walk6 ] {ad_ai_walk(8);};
	QCPP_STATE(4.0f, G->ad_wiz_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548085, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:43
void ad_wiz_walk6 ()
{
	QCPP_ENTERF(12750, 3);
	// void() ad_wiz_walk6 =[ $hover6,  ad_wiz_walk7 ] {ad_ai_walk(8);};
	QCPP_STATE(5.0f, G->ad_wiz_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548089, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:44
void ad_wiz_walk7 ()
{
	QCPP_ENTERF(12751, 3);
	// void() ad_wiz_walk7 =[ $hover7,  ad_wiz_walk8 ] {ad_ai_walk(8);};
	QCPP_STATE(6.0f, G->ad_wiz_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548093, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:45
void ad_wiz_walk8 ()
{
	QCPP_ENTERF(12752, 3);
	// void() ad_wiz_walk8 =[ $hover8,  ad_wiz_walk1 ] {ad_ai_walk(8);};
	QCPP_STATE(7.0f, G->ad_wiz_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548097, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:48
void ad_wiz_side1 ()
{
	QCPP_ENTERF(12753, 2);
	// void() ad_wiz_side1 =[ $hover1,  ad_wiz_side2 ] {ad_monster_idle_sound(); ad_ai_run(8);};
	QCPP_STATE(0.0f, G->ad_wiz_side2);
	QCPP_CALL(548100, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548102, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:49
void ad_wiz_side2 ()
{
	QCPP_ENTERF(12754, 3);
	// void() ad_wiz_side2 =[ $hover2,  ad_wiz_side3 ] {ad_ai_run(8);};
	QCPP_STATE(1.0f, G->ad_wiz_side3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548106, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:50
void ad_wiz_side3 ()
{
	QCPP_ENTERF(12755, 3);
	// void() ad_wiz_side3 =[ $hover3,  ad_wiz_side4 ] {ad_ai_run(8);};
	QCPP_STATE(2.0f, G->ad_wiz_side4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548110, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:51
void ad_wiz_side4 ()
{
	QCPP_ENTERF(12756, 3);
	// void() ad_wiz_side4 =[ $hover4,  ad_wiz_side5 ] {ad_ai_run(8);};
	QCPP_STATE(3.0f, G->ad_wiz_side5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548114, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:52
void ad_wiz_side5 ()
{
	QCPP_ENTERF(12757, 3);
	// void() ad_wiz_side5 =[ $hover5,  ad_wiz_side6 ] {ad_ai_run(8);};
	QCPP_STATE(4.0f, G->ad_wiz_side6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548118, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:53
void ad_wiz_side6 ()
{
	QCPP_ENTERF(12758, 3);
	// void() ad_wiz_side6 =[ $hover6,  ad_wiz_side7 ] {ad_ai_run(8);};
	QCPP_STATE(5.0f, G->ad_wiz_side7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548122, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:54
void ad_wiz_side7 ()
{
	QCPP_ENTERF(12759, 3);
	// void() ad_wiz_side7 =[ $hover7,  ad_wiz_side8 ] {ad_ai_run(8);};
	QCPP_STATE(6.0f, G->ad_wiz_side8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548126, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:55
void ad_wiz_side8 ()
{
	QCPP_ENTERF(12760, 3);
	// void() ad_wiz_side8 =[ $hover8,  ad_wiz_side1 ] {ad_ai_run(8);};
	QCPP_STATE(7.0f, G->ad_wiz_side1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548130, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:58
void ad_wiz_run1 ()
{
	QCPP_ENTERF(12761, 2);
	// void() ad_wiz_run1 =[ $fly1,  ad_wiz_run2 ] {ad_monster_idle_sound(); ad_ai_run(16);};
	QCPP_STATE(15.0f, G->ad_wiz_run2);
	QCPP_CALL(548133, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548135, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:59
void ad_wiz_run2 ()
{
	QCPP_ENTERF(12762, 3);
	// void() ad_wiz_run2 =[ $fly2,  ad_wiz_run3 ] {ad_ai_run(16);};
	QCPP_STATE(16.0f, G->ad_wiz_run3);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548139, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:60
void ad_wiz_run3 ()
{
	QCPP_ENTERF(12763, 3);
	// void() ad_wiz_run3 =[ $fly3,  ad_wiz_run4 ] {ad_ai_run(16);};
	QCPP_STATE(17.0f, G->ad_wiz_run4);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548143, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:61
void ad_wiz_run4 ()
{
	QCPP_ENTERF(12764, 3);
	// void() ad_wiz_run4 =[ $fly4,  ad_wiz_run5 ] {ad_ai_run(16);};
	QCPP_STATE(18.0f, G->ad_wiz_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548147, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:62
void ad_wiz_run5 ()
{
	QCPP_ENTERF(12765, 3);
	// void() ad_wiz_run5 =[ $fly5,  ad_wiz_run6 ] {ad_ai_run(16);};
	QCPP_STATE(19.0f, G->ad_wiz_run6);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548151, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:63
void ad_wiz_run6 ()
{
	QCPP_ENTERF(12766, 3);
	// void() ad_wiz_run6 =[ $fly6,  ad_wiz_run7 ] {ad_ai_run(16);};
	QCPP_STATE(20.0f, G->ad_wiz_run7);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548155, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:64
void ad_wiz_run7 ()
{
	QCPP_ENTERF(12767, 3);
	// void() ad_wiz_run7 =[ $fly7,  ad_wiz_run8 ] {ad_ai_run(16);};
	QCPP_STATE(21.0f, G->ad_wiz_run8);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548159, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:65
void ad_wiz_run8 ()
{
	QCPP_ENTERF(12768, 3);
	// void() ad_wiz_run8 =[ $fly8,  ad_wiz_run9 ] {ad_ai_run(16);};
	QCPP_STATE(22.0f, G->ad_wiz_run9);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548163, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:66
void ad_wiz_run9 ()
{
	QCPP_ENTERF(12769, 3);
	// void() ad_wiz_run9 =[ $fly9,  ad_wiz_run10 ] {ad_ai_run(16);};
	QCPP_STATE(23.0f, G->ad_wiz_run10);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548167, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:67
void ad_wiz_run10 ()
{
	QCPP_ENTERF(12770, 3);
	// void() ad_wiz_run10 =[ $fly10,  ad_wiz_run11 ] {ad_ai_run(16);};
	QCPP_STATE(24.0f, G->ad_wiz_run11);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548171, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:68
void ad_wiz_run11 ()
{
	QCPP_ENTERF(12771, 3);
	// void() ad_wiz_run11 =[ $fly11,  ad_wiz_run12 ] {ad_ai_run(16);};
	QCPP_STATE(25.0f, G->ad_wiz_run12);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548175, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:69
void ad_wiz_run12 ()
{
	QCPP_ENTERF(12772, 3);
	// void() ad_wiz_run12 =[ $fly12,  ad_wiz_run13 ] {ad_ai_run(16);};
	QCPP_STATE(26.0f, G->ad_wiz_run13);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548179, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:70
void ad_wiz_run13 ()
{
	QCPP_ENTERF(12773, 3);
	// void() ad_wiz_run13 =[ $fly13,  ad_wiz_run14 ] {ad_ai_run(16);};
	QCPP_STATE(27.0f, G->ad_wiz_run14);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548183, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:71
void ad_wiz_run14 ()
{
	QCPP_ENTERF(12774, 3);
	// void() ad_wiz_run14 =[ $fly14,  ad_wiz_run1 ] {ad_ai_run(16);};
	QCPP_STATE(28.0f, G->ad_wiz_run1);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548187, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:77
void ad_WizardAttackFinished ()
{
	QCPP_ENTERF(12775, 2);
	// ad_SUB_AttackFinished(2);
	qc::ad_SUB_AttackFinished(2.0f);
	// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	if ((G->ad_enemy_range >= G->VR_ATT_DAGGER_) || (!G->ad_enemy_vis))
	{
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 548195, G->TRUE_);
		// self.think = ad_wiz_run1;
		QSETI(G->self, fld::think, 548197, G->ad_wiz_run1);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 548200, G->VR_ATT_DAGGER_);
	// self.think = ad_wiz_side1;
	QSETI(G->self, fld::think, 548202, G->ad_wiz_side1);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:94
void ad_Wiz_FastFire ()
{
	QCPP_ENTERF(12776, 3);
	float t0;
	int ad_twizard, ad_tmissile;
	glm::vec3 ad_vec, ad_dst;
	// if (VR_AimCone_Wait(ad_Wiz_FastFire, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_Wiz_FastFire, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner.health > 0) {
	if (E(E(G->self)->owner)->health > 0.0f)
	{
		// ad_tmissile = self;
		ad_tmissile = G->self;
		// ad_twizard = self.owner;
		ad_twizard = E(G->self)->owner;
		// self = ad_twizard;
		G->self = ad_twizard;
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
		QSETF(G->self, fld::effects, 548220, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
		// makevectors (ad_SUB_angEnemyTarget());
		QBUILTIN(qb::makevectors, qc::ad_SUB_angEnemyTarget());
		// ad_dst = ad_SUB_orgEnemyTarget() - 13 * ad_tmissile.movedir;
		QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
		ad_dst = QV(OFS_RETURN) - (13.0f * E(ad_tmissile)->movedir);
		// ad_vec = normalize(ad_dst - ad_tmissile.origin);
		ad_vec = qbi::normalize(ad_dst - E(ad_tmissile)->origin);
		// self.ad_attack_speed = ad_SPEED_WIZSPIKE + (ad_skill * ad_SPEED_WIZSKILL);
		QSETF(G->self, fld::ad_attack_speed, 548235, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
		// sound (self, ad_CHAN_WEAPON, "wizard/wattack.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(53532, "wizard/wattack.wav"), 1.0f, G->TRUE_);
		// ad_launch_projectile (ad_tmissile.origin, ad_vec, ad_CT_PROJ_WIZ, self.ad_attack_speed);
		qc::ad_launch_projectile(E(ad_tmissile)->origin, ad_vec, G->ad_CT_PROJ_WIZ, E(G->self)->ad_attack_speed);
		// self = ad_tmissile;
		G->self = ad_tmissile;
	}
	// remove (self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:134
void ad_Wiz_StartFast ()
{
	QCPP_ENTERF(12777, 6);
	int ad_missile;
	glm::vec3 v0;
	// sound (self, ad_CHAN_WEAPON, "wizard/wattack.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(53532, "wizard/wattack.wav"), 1.0f, G->TRUE_);
	// self.v_angle = self.angles;
	QSETV3(G->self, fld::v_angle, 548259, E(G->self)->angles);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_missile = spawn ();
	ad_missile = QBUILTINI(qb::spawn);
	// ad_missile.owner = self;
	QSETI(ad_missile, fld::owner, 548265, G->self);
	// ad_missile.nextthink = time + 0.6;
	QSETF(ad_missile, fld::nextthink, 548268, G->time + 0.600000024f);
	// setsize (ad_missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, ad_missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin (ad_missile, self.origin + self.ad_attack_offset + v_forward*14 + v_right*14);
	v0 = E(G->self)->origin + E(G->self)->ad_attack_offset;
	v0 = v0 + (G->v_forward * 14.0f);
	QBUILTIN(qb::setorigin, ad_missile, v0 + (G->v_right * 14.0f));
	// ad_missile.enemy = ad_SUB_entEnemyTarget();
	I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
	QSETI(ad_missile, fld::enemy, 548285, I(OFS_RETURN));
	// ad_missile.nextthink = time + 0.8;
	QSETF(ad_missile, fld::nextthink, 548288, G->time + 0.800000012f);
	// ad_missile.think = ad_Wiz_FastFire;
	QSETI(ad_missile, fld::think, 548290, G->ad_Wiz_FastFire);
	// ad_missile.movedir = v_right;
	QSETV3(ad_missile, fld::movedir, 548292, G->v_right);
	// ad_missile = spawn ();
	ad_missile = QBUILTINI(qb::spawn);
	// ad_missile.owner = self;
	QSETI(ad_missile, fld::owner, 548296, G->self);
	// ad_missile.nextthink = time + 1;
	QSETF(ad_missile, fld::nextthink, 548299, G->time + 1.0f);
	// setsize (ad_missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, ad_missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin (ad_missile, self.origin + self.ad_attack_offset + v_forward*14 + v_right* -14);
	v0 = E(G->self)->origin + E(G->self)->ad_attack_offset;
	v0 = v0 + (G->v_forward * 14.0f);
	QBUILTIN(qb::setorigin, ad_missile, v0 + (G->v_right * -14.0f));
	// ad_missile.enemy = ad_SUB_entEnemyTarget();
	I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
	QSETI(ad_missile, fld::enemy, 548316, I(OFS_RETURN));
	// ad_missile.nextthink = time + 0.3;
	QSETF(ad_missile, fld::nextthink, 548319, G->time + 0.300000012f);
	// ad_missile.think = ad_Wiz_FastFire;
	QSETI(ad_missile, fld::think, 548321, G->ad_Wiz_FastFire);
	// ad_missile.movedir = ad_VEC_ORIGIN - v_right;
	QSETV3(ad_missile, fld::movedir, 548324, G->VEC_ORIGIN_ - G->v_right);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:163
void ad_wiz_fast1 ()
{
	QCPP_ENTERF(12778, 2);
	// void() ad_wiz_fast1  =[ $magatt1, ad_wiz_fast2 ] {ad_ai_face();ad_Wiz_StartFast();};
	QCPP_STATE(29.0f, G->ad_wiz_fast2);
	QCPP_CALL(548328, 0, qct::ad_ai_face);
	QCPP_CALL(548329, 0, qct::ad_Wiz_StartFast);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:164
void ad_wiz_fast2 ()
{
	QCPP_ENTERF(12779, 2);
	// void() ad_wiz_fast2  =[ $magatt2, ad_wiz_fast3 ] {ad_ai_face();};
	QCPP_STATE(30.0f, G->ad_wiz_fast3);
	QCPP_CALL(548332, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:165
void ad_wiz_fast3 ()
{
	QCPP_ENTERF(12780, 2);
	// void() ad_wiz_fast3  =[ $magatt3, ad_wiz_fast4 ] {ad_ai_face();};
	QCPP_STATE(31.0f, G->ad_wiz_fast4);
	QCPP_CALL(548335, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:166
void ad_wiz_fast4 ()
{
	QCPP_ENTERF(12781, 2);
	// void() ad_wiz_fast4  =[ $magatt4, ad_wiz_fast5 ] {ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_wiz_fast5);
	QCPP_CALL(548338, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:167
void ad_wiz_fast5 ()
{
	QCPP_ENTERF(12782, 2);
	// void() ad_wiz_fast5  =[ $magatt5, ad_wiz_fast6 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_wiz_fast6);
	QCPP_CALL(548341, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:168
void ad_wiz_fast6 ()
{
	QCPP_ENTERF(12783, 2);
	// void() ad_wiz_fast6  =[ $magatt6, ad_wiz_fast7 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_wiz_fast7);
	QCPP_CALL(548344, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:169
void ad_wiz_fast7 ()
{
	QCPP_ENTERF(12784, 2);
	// void() ad_wiz_fast7  =[ $magatt5, ad_wiz_fast8 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_wiz_fast8);
	QCPP_CALL(548347, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:170
void ad_wiz_fast8 ()
{
	QCPP_ENTERF(12785, 2);
	// void() ad_wiz_fast8  =[ $magatt4, ad_wiz_fast9 ] {ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_wiz_fast9);
	QCPP_CALL(548350, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:171
void ad_wiz_fast9 ()
{
	QCPP_ENTERF(12786, 2);
	// void() ad_wiz_fast9  =[ $magatt3, ad_wiz_fast10] {ad_ai_face();};
	QCPP_STATE(31.0f, G->ad_wiz_fast10);
	QCPP_CALL(548353, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:172
void ad_wiz_fast10 ()
{
	QCPP_ENTERF(12787, 2);
	// void() ad_wiz_fast10 =[ $magatt2, ad_wiz_run1  ] {ad_WizardAttackFinished (); ad_ai_face();};
	QCPP_STATE(30.0f, G->ad_wiz_run1);
	QCPP_CALL(548356, 0, qct::ad_WizardAttackFinished);
	QCPP_CALL(548357, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:175
void ad_wiz_wakeup ()
{
	QCPP_ENTERF(12788, 3);
	// void() ad_wiz_wakeup =[ $hover1, ad_wiz_run1 ] {
	QCPP_STATE(0.0f, G->ad_wiz_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		QSETF(G->self, fld::health, 548365, E(G->self)->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed(G->self, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_monster_sightsound();
	qc::ad_monster_sightsound();
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_wiz_stand1;
	QSETI(G->self, fld::ad_th_stand, 548374, G->ad_wiz_stand1);
	// self.ad_th_walk = ad_wiz_walk1;
	QSETI(G->self, fld::ad_th_walk, 548376, G->ad_wiz_walk1);
	// self.ad_th_run = ad_wiz_run1;
	QSETI(G->self, fld::ad_th_run, 548378, G->ad_wiz_run1);
	// self.ad_th_missile = ad_wiz_fast1;
	QSETI(G->self, fld::ad_th_missile, 548380, G->ad_wiz_fast1);
	// self.ad_th_slide = ad_wiz_side1;
	QSETI(G->self, fld::ad_th_slide, 548382, G->ad_wiz_side1);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:196
void ad_wiz_pain1 ()
{
	QCPP_ENTERF(12789, 2);
	// void() ad_wiz_pain1 =[ $pain1, ad_wiz_pain2] {};
	QCPP_STATE(42.0f, G->ad_wiz_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:197
void ad_wiz_pain2 ()
{
	QCPP_ENTERF(12790, 2);
	// void() ad_wiz_pain2 =[ $pain2, ad_wiz_pain3] {};
	QCPP_STATE(43.0f, G->ad_wiz_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:198
void ad_wiz_pain3 ()
{
	QCPP_ENTERF(12791, 2);
	// void() ad_wiz_pain3 =[ $pain3, ad_wiz_pain4] {};
	QCPP_STATE(44.0f, G->ad_wiz_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:199
void ad_wiz_pain4 ()
{
	QCPP_ENTERF(12792, 2);
	// void() ad_wiz_pain4 =[ $pain4, ad_wiz_run1 ] {};
	QCPP_STATE(45.0f, G->ad_wiz_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:203
void ad_wiz_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(12793, 3);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_wiz_pain1 ();
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			qc::ad_wiz_pain1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.4;
			QSETF(G->self, fld::ad_pain_finished, 548414, G->time + 0.400000006f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 548416, 0.0f);
			// ad_wiz_pain1 ();
			qc::ad_wiz_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:221
void ad_wiz_death1 ()
{
	QCPP_ENTERF(12794, 2);
	// void() ad_wiz_death1 =[ $death1, ad_wiz_death2 ] {};
	QCPP_STATE(46.0f, G->ad_wiz_death2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:222
void ad_wiz_death2 ()
{
	QCPP_ENTERF(12795, 2);
	// void() ad_wiz_death2 =[ $death2, ad_wiz_death3 ] {ad_monster_check_gib();};
	QCPP_STATE(47.0f, G->ad_wiz_death3);
	QCPP_CALL(548423, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:223
void ad_wiz_death3 ()
{
	QCPP_ENTERF(12796, 2);
	// void() ad_wiz_death3 =[ $death3, ad_wiz_death4 ] {ad_monster_check_gib();
	QCPP_STATE(48.0f, G->ad_wiz_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 548427, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:225
void ad_wiz_death4 ()
{
	QCPP_ENTERF(12797, 2);
	// void() ad_wiz_death4 =[ $death4, ad_wiz_death5 ] {};
	QCPP_STATE(49.0f, G->ad_wiz_death5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:226
void ad_wiz_death5 ()
{
	QCPP_ENTERF(12798, 2);
	// void() ad_wiz_death5 =[ $death5, ad_wiz_death6 ] {};
	QCPP_STATE(50.0f, G->ad_wiz_death6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:227
void ad_wiz_death6 ()
{
	QCPP_ENTERF(12799, 2);
	// void() ad_wiz_death6 =[ $death6, ad_wiz_death7 ] {};
	QCPP_STATE(51.0f, G->ad_wiz_death7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:228
void ad_wiz_death7 ()
{
	QCPP_ENTERF(12800, 2);
	// void() ad_wiz_death7 =[ $death7, ad_wiz_death8 ] {ad_monster_death_postcheck();};
	QCPP_STATE(52.0f, G->ad_wiz_death8);
	QCPP_CALL(548437, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:229
void ad_wiz_death8 ()
{
	QCPP_ENTERF(12801, 2);
	// void() ad_wiz_death8 =[ $death8, ad_wiz_death8 ] {ad_monster_deadbody_check();};
	QCPP_STATE(53.0f, G->ad_wiz_death8);
	QCPP_CALL(548440, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:233
void ad_wiz_die ()
{
	QCPP_ENTERF(12802, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_x, 548454, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_y, 548459, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random();
		QSETF(G->self, fld::velocity_z, 548464, 100.0f + t0);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 548470, t0);
		// ad_wiz_death1 ();
		qc::ad_wiz_death1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:252
void ad_monster_wizard ()
{
	QCPP_ENTERF(12803, 1);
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
	// self.mdl = "progs/mon_wizard.mdl";
	QSETI(G->self, fld::mdl, 548482, QSTR(68578, "progs/mon_wizard.mdl"));
	// self.ad_headmdl = "progs/h_wizard.mdl";
	QSETI(G->self, fld::ad_headmdl, 548484, QSTR(53717, "progs/h_wizard.mdl"));
	// self.ad_gib1mdl = "progs/gib_wzarm1.mdl"; // Left arm/stump
	QSETI(G->self, fld::ad_gib1mdl, 548486, QSTR(68852, "progs/gib_wzarm1.mdl"));
	// self.ad_gib2mdl = "progs/gib_wzarm2.mdl"; // Right arm/stump
	QSETI(G->self, fld::ad_gib2mdl, 548488, QSTR(68853, "progs/gib_wzarm2.mdl"));
	// self.ad_gib3mdl = "progs/gib_wztail.mdl"; // Tail section
	QSETI(G->self, fld::ad_gib3mdl, 548490, QSTR(68854, "progs/gib_wztail.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_WIZ);  // Originally progs/w_spike.mdl
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WIZ);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_idle_sound = "wizard/widle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 548504, QSTR(55612, "wizard/widle1.wav"));
	// self.ad_idle_sound2 = "wizard/widle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 548506, QSTR(55613, "wizard/widle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_sound ("wizard/hit.wav");  // used by c code
	QBUILTIN(qb::precache_sound, QSTR(55610, "wizard/hit.wav"));
	// precache_sound ("wizard/wattack.wav");
	QBUILTIN(qb::precache_sound, QSTR(53532, "wizard/wattack.wav"));
	// self.ad_pain_sound = "wizard/wpain.wav";
	QSETI(G->self, fld::ad_pain_sound, 548516, QSTR(55614, "wizard/wpain.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_death_sound = "wizard/wdeath.wav";
	QSETI(G->self, fld::ad_death_sound, 548520, QSTR(55611, "wizard/wdeath.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// self.ad_sight_sound = "wizard/wsight.wav";
	QSETI(G->self, fld::ad_sight_sound, 548524, QSTR(53634, "wizard/wsight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 548532, G->MOVETYPE_BOUNCE_);
		// self.ad_exactskin = 1;    // Greener version
		QSETF(G->self, fld::ad_exactskin, 548534, 1.0f);
		// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = 1;
		QSETF(G->self, fld::ad_gib3skin, 548536, 1.0f);
		QSETF(G->self, fld::ad_gib2skin, 548538, 1.0f);
		QSETF(G->self, fld::ad_gib1skin, 548540, 1.0f);
	}
	// if (self.ad_classtype != ad_CT_CACHEWIZARD) ad_setup_wizard();
	if (E(G->self)->ad_classtype != G->ad_CT_CACHEWIZARD)
	{
		qc::ad_setup_wizard();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:301
void ad_monster_nourminion ()
{
	QCPP_ENTERF(12804, 5);
	// self.ad_classtype = ad_CT_CACHEWIZARD;
	QSETF(G->self, fld::ad_classtype, 548547, G->ad_CT_CACHEWIZARD);
	// self.ad_poisonous = ad_TRUE; // Cache poison stuff (just in case)
	QSETF(G->self, fld::ad_poisonous, 548549, G->TRUE_);
	// ad_monster_wizard();
	qc::ad_monster_wizard();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:309
void ad_setup_wizard ()
{
	QCPP_ENTERF(12805, 7);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 548553, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 548555, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 548560, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = ad_HP_MONWIZARD;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 548565, G->VR_TD_FROM_);
	}
	// self.ad_gibhealth = -30;
	QSETF(G->self, fld::ad_gibhealth, 548567, -30.0f);
	// self.ad_gibbed = ad_FALSE;    // Not falling apart
	QSETF(G->self, fld::ad_gibbed, 548569, 0.0f);
	// self.ad_pain_flinch = 70;    // high pain threshold
	QSETF(G->self, fld::ad_pain_flinch, 548571, 70.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Has long pain animation for Shadow Axe
	QSETF(G->self, fld::ad_pain_longanim, 548573, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 548575, G->TRUE_);
	// self.ad_steptype = ad_FS_FLYING;   // Wandering around!
	QSETF(G->self, fld::ad_steptype, 548577, G->MOVETYPE_BOUNCE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (E(G->self)->height < 1.0f)
	{
		QSETF(G->self, fld::height, 548582, G->VR_HANDGUARD_MAIN_);
	}
	// self.ad_enemymaxdist = ad_TRUE;   // Really high distance checks
	QSETF(G->self, fld::ad_enemymaxdist, 548584, G->TRUE_);
	// self.ad_attack_offset = '0 0 30';  // Acid spit start location
	QSETV3(G->self, fld::ad_attack_offset, 548586, glm::vec3(0.0f, 0.0f, 30.0f));
	// self.ad_deathstring = " was wrecked by a Wizard\n";
	QSETI(G->self, fld::ad_deathstring, 548588, QSTR(68855, " was wrecked by a Wizard\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 548590, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 548592, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 548594, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 548596, 0.0f);
	// self.ad_th_checkattack = ad_WizardCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 548598, G->ad_WizardCheckAttack);
	// self.ad_th_pain = ad_wiz_pain;
	QSETI(G->self, fld::ad_th_pain, 548600, G->ad_wiz_pain);
	// self.ad_th_die = ad_wiz_die;
	QSETI(G->self, fld::ad_th_die, 548602, G->ad_wiz_die);
	// if (self.ad_classtype == ad_CT_MINIONWIZARD) {
	if (E(G->self)->ad_classtype == G->ad_CT_MINIONWIZARD)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_wiz_wakeup;
		QSETI(G->self, fld::ad_th_run, 548607, G->ad_wiz_wakeup);
		QSETI(G->self, fld::ad_th_walk, 548609, G->ad_wiz_wakeup);
		QSETI(G->self, fld::ad_th_stand, 548611, G->ad_wiz_wakeup);
		// self.ad_th_missile = self.ad_th_slide = ad_wiz_wakeup;
		QSETI(G->self, fld::ad_th_slide, 548613, G->ad_wiz_wakeup);
		QSETI(G->self, fld::ad_th_missile, 548615, G->ad_wiz_wakeup);
		// else {
		// self.ad_th_stand = ad_wiz_stand1;
	}
	else
	{
		QSETI(G->self, fld::ad_th_stand, 548618, G->ad_wiz_stand1);
		// self.ad_th_walk = ad_wiz_walk1;
		QSETI(G->self, fld::ad_th_walk, 548620, G->ad_wiz_walk1);
		// self.ad_th_run = ad_wiz_run1;
		QSETI(G->self, fld::ad_th_run, 548622, G->ad_wiz_run1);
		// self.ad_th_missile = ad_wiz_fast1;
		QSETI(G->self, fld::ad_th_missile, 548624, G->ad_wiz_fast1);
		// self.ad_th_slide = ad_wiz_side1;
		QSETI(G->self, fld::ad_th_slide, 548626, G->ad_wiz_side1);
		// if (!self.ad_classtype) self.ad_classtype = ad_CT_MONWIZARD;
	}
	if (!QI(E(G->self)->ad_classtype))
	{
		QSETF(G->self, fld::ad_classtype, 548630, G->ad_CT_MONWIZARD);
	}
	// if (!self.ad_classgroup) self.ad_classgroup = ad_CG_WIZARD;
	if (!QI(E(G->self)->ad_classgroup))
	{
		QSETF(G->self, fld::ad_classgroup, 548634, G->ad_CG_WIZARD);
	}
	// self.ad_classmove = ad_MON_MOVEFLY;
	QSETF(G->self, fld::ad_classmove, 548636, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_wizard.qc:359
void ad_minion_wizard (glm::vec3 ad_minion_org, int ad_minion_targ, float ad_minion_sflag)
{
	QCPP_ENTERF(12806, 2);
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent(ad_minion_org) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_update_minioncount(self, 1);   // Update spawn counters
	qc::ad_update_minioncount(G->self, 1.0f);
	// ad_minion = spawn();
	ad_minion = QBUILTINI(qb::spawn);
	// ad_minion.classname = "monster_wizard"; // For function searching
	QSETI(ad_minion, fld::classname, 548650, QSTR(53633, "monster_wizard"));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self;     // Spawner Parent Link
	QSETI(ad_minion, fld::owner, 548655, G->self);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	QSETF(ad_minion, fld::flags, 548657, 0.0f);
	QSETF(ad_minion, fld::effects, 548659, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	QSETF(ad_minion, fld::ad_gibondeath, 548661, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONWIZARD;  // Special minion class
	QSETF(ad_minion, fld::ad_classtype, 548663, G->ad_CT_MINIONWIZARD);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	QSETI(ad_minion, fld::enemy, 548665, ad_minion_targ);
	// ad_minion.spawnflags = ad_minion_sflag;  // Spawnflags
	QSETF(ad_minion, fld::spawnflags, 548667, ad_minion_sflag);
	// ad_minion.ad_classgroup = ad_CG_WIZARD;   // Don't turn on master
	QSETF(ad_minion, fld::ad_classgroup, 548669, G->ad_CG_WIZARD);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	QSETF(ad_minion, fld::ad_minion_active, 548671, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	QSETF(ad_minion, fld::ad_bodyfadeaway, 548673, G->TRUE_);
	// if (ad_gibpoison && self.ad_poisonous == ad_TRUE) {
	t0 = G->ad_gibpoison != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->ad_poisonous == G->TRUE_;
	}
	if (G->ad_gibpoison && t0)
	{
		// ad_minion.ad_poisonous = self.ad_poisonous; // carry over from host spawner
		QSETF(ad_minion, fld::ad_poisonous, 548682, E(G->self)->ad_poisonous);
		// ad_minion.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(ad_minion, fld::ad_gibtype, 548684, G->MOVETYPE_BOUNCE_);
	}
	// ad_minion.mdl = "progs/mon_wizard.mdl";
	QSETI(ad_minion, fld::mdl, 548686, QSTR(68578, "progs/mon_wizard.mdl"));
	// ad_minion.ad_headmdl = "progs/h_wizard.mdl";
	QSETI(ad_minion, fld::ad_headmdl, 548688, QSTR(53717, "progs/h_wizard.mdl"));
	// ad_minion.ad_gib1mdl = "progs/gib_wzarm1.mdl"; // Left arm/stump
	QSETI(ad_minion, fld::ad_gib1mdl, 548690, QSTR(68852, "progs/gib_wzarm1.mdl"));
	// ad_minion.ad_gib2mdl = "progs/gib_wzarm2.mdl"; // Right arm/stump
	QSETI(ad_minion, fld::ad_gib2mdl, 548692, QSTR(68853, "progs/gib_wzarm2.mdl"));
	// ad_minion.ad_gib3mdl = "progs/gib_wztail.mdl"; // Tail section
	QSETI(ad_minion, fld::ad_gib3mdl, 548694, QSTR(68854, "progs/gib_wztail.mdl"));
	// ad_minion.ad_idle_sound = "wizard/widle1.wav";
	QSETI(ad_minion, fld::ad_idle_sound, 548696, QSTR(55612, "wizard/widle1.wav"));
	// ad_minion.ad_idle_sound2 = "wizard/widle2.wav";
	QSETI(ad_minion, fld::ad_idle_sound2, 548698, QSTR(55613, "wizard/widle2.wav"));
	// ad_minion.ad_sight_sound = "wizard/wsight.wav";
	QSETI(ad_minion, fld::ad_sight_sound, 548700, QSTR(53634, "wizard/wsight.wav"));
	// ad_minion.ad_pain_sound = "wizard/wpain.wav";
	QSETI(ad_minion, fld::ad_pain_sound, 548702, QSTR(55614, "wizard/wpain.wav"));
	// ad_minion.ad_death_sound = "wizard/wdeath.wav";
	QSETI(ad_minion, fld::ad_death_sound, 548704, QSTR(55611, "wizard/wdeath.wav"));
	// ad_minion.nextthink = time + 0.01;
	QSETF(ad_minion, fld::nextthink, 548707, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_wizard;
	QSETI(ad_minion, fld::think, 548709, G->ad_setup_wizard);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_wiz_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_stand1 ();
	QCPP_DONEG();
}
void ad_wiz_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_stand2 ();
	QCPP_DONEG();
}
void ad_wiz_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_stand3 ();
	QCPP_DONEG();
}
void ad_wiz_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_stand4 ();
	QCPP_DONEG();
}
void ad_wiz_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_stand5 ();
	QCPP_DONEG();
}
void ad_wiz_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_stand6 ();
	QCPP_DONEG();
}
void ad_wiz_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_stand7 ();
	QCPP_DONEG();
}
void ad_wiz_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_stand8 ();
	QCPP_DONEG();
}
void ad_wiz_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_walk1 ();
	QCPP_DONEG();
}
void ad_wiz_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_walk2 ();
	QCPP_DONEG();
}
void ad_wiz_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_walk3 ();
	QCPP_DONEG();
}
void ad_wiz_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_walk4 ();
	QCPP_DONEG();
}
void ad_wiz_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_walk5 ();
	QCPP_DONEG();
}
void ad_wiz_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_walk6 ();
	QCPP_DONEG();
}
void ad_wiz_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_walk7 ();
	QCPP_DONEG();
}
void ad_wiz_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_walk8 ();
	QCPP_DONEG();
}
void ad_wiz_side1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_side1 ();
	QCPP_DONEG();
}
void ad_wiz_side2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_side2 ();
	QCPP_DONEG();
}
void ad_wiz_side3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_side3 ();
	QCPP_DONEG();
}
void ad_wiz_side4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_side4 ();
	QCPP_DONEG();
}
void ad_wiz_side5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_side5 ();
	QCPP_DONEG();
}
void ad_wiz_side6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_side6 ();
	QCPP_DONEG();
}
void ad_wiz_side7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_side7 ();
	QCPP_DONEG();
}
void ad_wiz_side8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_side8 ();
	QCPP_DONEG();
}
void ad_wiz_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run1 ();
	QCPP_DONEG();
}
void ad_wiz_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run2 ();
	QCPP_DONEG();
}
void ad_wiz_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run3 ();
	QCPP_DONEG();
}
void ad_wiz_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run4 ();
	QCPP_DONEG();
}
void ad_wiz_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run5 ();
	QCPP_DONEG();
}
void ad_wiz_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run6 ();
	QCPP_DONEG();
}
void ad_wiz_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run7 ();
	QCPP_DONEG();
}
void ad_wiz_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run8 ();
	QCPP_DONEG();
}
void ad_wiz_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run9 ();
	QCPP_DONEG();
}
void ad_wiz_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run10 ();
	QCPP_DONEG();
}
void ad_wiz_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run11 ();
	QCPP_DONEG();
}
void ad_wiz_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run12 ();
	QCPP_DONEG();
}
void ad_wiz_run13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run13 ();
	QCPP_DONEG();
}
void ad_wiz_run14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_run14 ();
	QCPP_DONEG();
}
void ad_WizardAttackFinished ()
{
	float *const qg = qcvm->globals;
	qc::ad_WizardAttackFinished ();
	QCPP_DONEG();
}
void ad_Wiz_FastFire ()
{
	float *const qg = qcvm->globals;
	qc::ad_Wiz_FastFire ();
	QCPP_DONEG();
}
void ad_Wiz_StartFast ()
{
	float *const qg = qcvm->globals;
	qc::ad_Wiz_StartFast ();
	QCPP_DONEG();
}
void ad_wiz_fast1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast1 ();
	QCPP_DONEG();
}
void ad_wiz_fast2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast2 ();
	QCPP_DONEG();
}
void ad_wiz_fast3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast3 ();
	QCPP_DONEG();
}
void ad_wiz_fast4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast4 ();
	QCPP_DONEG();
}
void ad_wiz_fast5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast5 ();
	QCPP_DONEG();
}
void ad_wiz_fast6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast6 ();
	QCPP_DONEG();
}
void ad_wiz_fast7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast7 ();
	QCPP_DONEG();
}
void ad_wiz_fast8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast8 ();
	QCPP_DONEG();
}
void ad_wiz_fast9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast9 ();
	QCPP_DONEG();
}
void ad_wiz_fast10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_fast10 ();
	QCPP_DONEG();
}
void ad_wiz_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_wakeup ();
	QCPP_DONEG();
}
void ad_wiz_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_pain1 ();
	QCPP_DONEG();
}
void ad_wiz_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_pain2 ();
	QCPP_DONEG();
}
void ad_wiz_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_pain3 ();
	QCPP_DONEG();
}
void ad_wiz_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_pain4 ();
	QCPP_DONEG();
}
void ad_wiz_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_wiz_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_death1 ();
	QCPP_DONEG();
}
void ad_wiz_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_death2 ();
	QCPP_DONEG();
}
void ad_wiz_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_death3 ();
	QCPP_DONEG();
}
void ad_wiz_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_death4 ();
	QCPP_DONEG();
}
void ad_wiz_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_death5 ();
	QCPP_DONEG();
}
void ad_wiz_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_death6 ();
	QCPP_DONEG();
}
void ad_wiz_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_death7 ();
	QCPP_DONEG();
}
void ad_wiz_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_death8 ();
	QCPP_DONEG();
}
void ad_wiz_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_wiz_die ();
	QCPP_DONEG();
}
void ad_monster_wizard ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_wizard ();
	QCPP_DONEG();
}
void ad_monster_nourminion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_nourminion ();
	QCPP_DONEG();
}
void ad_setup_wizard ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_wizard ();
	QCPP_DONEG();
}
void ad_minion_wizard ()
{
	float *const qg = qcvm->globals;
	qc::ad_minion_wizard (QV(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
} // namespace qct
