// ad_mon_bossboglord.cpp -- the game code of QuakeC's ad/ad_mon_bossboglord.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_bossboglord.h"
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
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int alpha = 662;
constexpr int ad_attachment2 = 3258;
constexpr int ad_attachment3 = 3259;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int angles_y = 20;
constexpr int frame = 30;
constexpr int ad_meleeattack = 3453;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int angles = 19;
constexpr int ad_pain_finished = 3035;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib4mdl = 3784;
constexpr int ad_part_style = 3709;
constexpr int ad_part_life = 3750;
constexpr int health = 48;
constexpr int ad_exactskin = 3383;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_gibtype = 3819;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_infightextra = 3529;
constexpr int ad_steptype = 3559;
constexpr int ad_blockudeath = 3820;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_tetherturn = 3851;
constexpr int ad_tetherpause = 3852;
constexpr int dmg = 518;
constexpr int ad_attack_rage = 3440;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_resist_cells = 3624;
constexpr int ad_reflectlightning = 3407;
constexpr int ad_reflectplasma = 3408;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_th_wakeup = 3389;
constexpr int ad_th_tether = 3844;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int vectoangles = 44;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_bossboglord.qc:35
void ad_bogl_stand1 ()
{
	QCPP_ENTERF(18783, 2);
	// void() ad_bogl_stand1 =[ $stand1, ad_bogl_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_bogl_stand2);
	QCPP_CALL(603856, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(603857, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:36
void ad_bogl_stand2 ()
{
	QCPP_ENTERF(18784, 2);
	// void() ad_bogl_stand2 =[ $stand2, ad_bogl_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_bogl_stand3);
	QCPP_CALL(603860, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:37
void ad_bogl_stand3 ()
{
	QCPP_ENTERF(18785, 2);
	// void() ad_bogl_stand3 =[ $stand3, ad_bogl_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_bogl_stand4);
	QCPP_CALL(603863, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:38
void ad_bogl_stand4 ()
{
	QCPP_ENTERF(18786, 2);
	// void() ad_bogl_stand4 =[ $stand4, ad_bogl_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_bogl_stand5);
	QCPP_CALL(603866, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:39
void ad_bogl_stand5 ()
{
	QCPP_ENTERF(18787, 2);
	// void() ad_bogl_stand5 =[ $stand5, ad_bogl_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_bogl_stand6);
	QCPP_CALL(603869, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:40
void ad_bogl_stand6 ()
{
	QCPP_ENTERF(18788, 2);
	// void() ad_bogl_stand6 =[ $stand6, ad_bogl_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_bogl_stand7);
	QCPP_CALL(603872, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:41
void ad_bogl_stand7 ()
{
	QCPP_ENTERF(18789, 2);
	// void() ad_bogl_stand7 =[ $stand7, ad_bogl_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_bogl_stand8);
	QCPP_CALL(603875, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:42
void ad_bogl_stand8 ()
{
	QCPP_ENTERF(18790, 2);
	// void() ad_bogl_stand8 =[ $stand8, ad_bogl_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_bogl_stand9);
	QCPP_CALL(603878, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:43
void ad_bogl_stand9 ()
{
	QCPP_ENTERF(18791, 2);
	// void() ad_bogl_stand9 =[ $stand9, ad_bogl_stand10] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_bogl_stand10);
	QCPP_CALL(603881, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:44
void ad_bogl_stand10 ()
{
	QCPP_ENTERF(18792, 2);
	// void() ad_bogl_stand10 =[ $stand10, ad_bogl_stand11] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_bogl_stand11);
	QCPP_CALL(603884, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:45
void ad_bogl_stand11 ()
{
	QCPP_ENTERF(18793, 2);
	// void() ad_bogl_stand11 =[ $stand11, ad_bogl_stand12] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_bogl_stand12);
	QCPP_CALL(603887, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:46
void ad_bogl_stand12 ()
{
	QCPP_ENTERF(18794, 2);
	// void() ad_bogl_stand12 =[ $stand12, ad_bogl_stand13] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_bogl_stand13);
	QCPP_CALL(603890, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:47
void ad_bogl_stand13 ()
{
	QCPP_ENTERF(18795, 2);
	// void() ad_bogl_stand13 =[ $stand13, ad_bogl_stand14] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_bogl_stand14);
	QCPP_CALL(603893, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:48
void ad_bogl_stand14 ()
{
	QCPP_ENTERF(18796, 2);
	// void() ad_bogl_stand14 =[ $stand14, ad_bogl_stand15] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_bogl_stand15);
	QCPP_CALL(603896, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:49
void ad_bogl_stand15 ()
{
	QCPP_ENTERF(18797, 2);
	// void() ad_bogl_stand15 =[ $stand15, ad_bogl_stand16] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_bogl_stand16);
	QCPP_CALL(603899, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:50
void ad_bogl_stand16 ()
{
	QCPP_ENTERF(18798, 2);
	// void() ad_bogl_stand16 =[ $stand16, ad_bogl_stand17] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_bogl_stand17);
	QCPP_CALL(603902, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:51
void ad_bogl_stand17 ()
{
	QCPP_ENTERF(18799, 2);
	// void() ad_bogl_stand17 =[ $stand17, ad_bogl_stand1 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_bogl_stand1);
	QCPP_CALL(603905, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:54
void ad_bogl_walk1 ()
{
	QCPP_ENTERF(18800, 2);
	// void() ad_bogl_walk1 =[ $walk1, ad_bogl_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(10);};
	QCPP_STATE(17.0f, G->ad_bogl_walk2);
	QCPP_CALL(603908, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(603910, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:55
void ad_bogl_walk2 ()
{
	QCPP_ENTERF(18801, 3);
	// void() ad_bogl_walk2 =[ $walk2, ad_bogl_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(9);};
	QCPP_STATE(18.0f, G->ad_bogl_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(603914, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(603916, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:56
void ad_bogl_walk3 ()
{
	QCPP_ENTERF(18802, 3);
	// void() ad_bogl_walk3 =[ $walk3, ad_bogl_walk4 ] {ad_ai_walk(9);};
	QCPP_STATE(19.0f, G->ad_bogl_walk4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(603920, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:57
void ad_bogl_walk4 ()
{
	QCPP_ENTERF(18803, 3);
	// void() ad_bogl_walk4 =[ $walk4, ad_bogl_walk5 ] {ad_ai_walk(5);};
	QCPP_STATE(20.0f, G->ad_bogl_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(603924, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:58
void ad_bogl_walk5 ()
{
	QCPP_ENTERF(18804, 3);
	// void() ad_bogl_walk5 =[ $walk5, ad_bogl_walk6 ] {ad_ai_walk(6);};
	QCPP_STATE(21.0f, G->ad_bogl_walk6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(603928, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:59
void ad_bogl_walk6 ()
{
	QCPP_ENTERF(18805, 3);
	// void() ad_bogl_walk6 =[ $walk6, ad_bogl_walk7 ] {ad_ai_walk(12);};
	QCPP_STATE(22.0f, G->ad_bogl_walk7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(603932, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:60
void ad_bogl_walk7 ()
{
	QCPP_ENTERF(18806, 3);
	// void() ad_bogl_walk7 =[ $walk7, ad_bogl_walk8 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(23.0f, G->ad_bogl_walk8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(603936, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(603938, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:61
void ad_bogl_walk8 ()
{
	QCPP_ENTERF(18807, 3);
	// void() ad_bogl_walk8 =[ $walk8, ad_bogl_walk9 ] {ad_ai_walk(3);};
	QCPP_STATE(24.0f, G->ad_bogl_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(603942, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:62
void ad_bogl_walk9 ()
{
	QCPP_ENTERF(18808, 3);
	// void() ad_bogl_walk9 =[ $walk9, ad_bogl_walk10] {ad_ai_walk(13);};
	QCPP_STATE(25.0f, G->ad_bogl_walk10);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(603946, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:63
void ad_bogl_walk10 ()
{
	QCPP_ENTERF(18809, 3);
	// void() ad_bogl_walk10 =[ $walk10, ad_bogl_walk11] {ad_ai_walk(9);};
	QCPP_STATE(26.0f, G->ad_bogl_walk11);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(603950, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:64
void ad_bogl_walk11 ()
{
	QCPP_ENTERF(18810, 3);
	// void() ad_bogl_walk11 =[ $walk11, ad_bogl_walk12] {ad_ai_walk(7);};
	QCPP_STATE(27.0f, G->ad_bogl_walk12);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(603954, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:65
void ad_bogl_walk12 ()
{
	QCPP_ENTERF(18811, 3);
	// void() ad_bogl_walk12 =[ $walk12, ad_bogl_walk1 ] {ad_ai_walk(7);};
	QCPP_STATE(28.0f, G->ad_bogl_walk1);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(603958, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:68
void ad_bogl_run1 ()
{
	QCPP_ENTERF(18812, 2);
	// void() ad_bogl_run1 =[ $run1, ad_bogl_run2 ] {ad_monster_idle_sound(); ad_ai_run(20);};
	QCPP_STATE(29.0f, G->ad_bogl_run2);
	QCPP_CALL(603961, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(603963, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:69
void ad_bogl_run2 ()
{
	QCPP_ENTERF(18813, 3);
	// void() ad_bogl_run2 =[ $run2, ad_bogl_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	QCPP_STATE(30.0f, G->ad_bogl_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(603967, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(603969, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:70
void ad_bogl_run3 ()
{
	QCPP_ENTERF(18814, 3);
	// void() ad_bogl_run3 =[ $run3, ad_bogl_run4 ] {ad_ai_run(20);};
	QCPP_STATE(31.0f, G->ad_bogl_run4);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(603973, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:71
void ad_bogl_run4 ()
{
	QCPP_ENTERF(18815, 3);
	// void() ad_bogl_run4 =[ $run4, ad_bogl_run5 ] {ad_ai_run(20);};
	QCPP_STATE(32.0f, G->ad_bogl_run5);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(603977, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:72
void ad_bogl_run5 ()
{
	QCPP_ENTERF(18816, 3);
	// void() ad_bogl_run5 =[ $run5, ad_bogl_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	QCPP_STATE(33.0f, G->ad_bogl_run6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(603981, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(603983, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:73
void ad_bogl_run6 ()
{
	QCPP_ENTERF(18817, 3);
	// void() ad_bogl_run6 =[ $run6, ad_bogl_run1 ] {ad_ai_run(20);};
	QCPP_STATE(34.0f, G->ad_bogl_run1);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(603987, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:79
void ad_bogl_create_attachment ()
{
	QCPP_ENTERF(18818, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 603992, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 603995, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 603998, G->VR_WZ_REACH_);
		// self.ad_attachment.alpha = 0.85;
		QSETF(E(G->self)->ad_attachment, fld::alpha, 604001, 0.850000024f);
	}
	// if (!self.ad_attachment2) {
	if (!E(G->self)->ad_attachment2)
	{
		// self.ad_attachment2 = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment2, 604006, I(OFS_RETURN));
		// self.ad_attachment2.owner = self;
		QSETI(E(G->self)->ad_attachment2, fld::owner, 604009, G->self);
		// self.ad_attachment2.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment2, fld::ad_classtype, 604012, G->VR_WZ_REACH_);
		// self.ad_attachment2.alpha = 0.85;
		QSETF(E(G->self)->ad_attachment2, fld::alpha, 604015, 0.850000024f);
	}
	// if (!self.ad_attachment3) {
	if (!E(G->self)->ad_attachment3)
	{
		// self.ad_attachment3 = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment3, 604020, I(OFS_RETURN));
		// self.ad_attachment3.owner = self;
		QSETI(E(G->self)->ad_attachment3, fld::owner, 604023, G->self);
		// self.ad_attachment3.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment3, fld::ad_classtype, 604026, G->VR_WZ_REACH_);
		// self.ad_attachment3.alpha = 1.0;
		QSETF(E(G->self)->ad_attachment3, fld::alpha, 604029, 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:104
void ad_bogl_finish_attachment ()
{
	QCPP_ENTERF(18819, 2);
	// if (self.ad_attachment) setmodel(self.ad_attachment, "");
	if (E(G->self)->ad_attachment)
	{
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
	}
	// if (self.ad_attachment2) setmodel(self.ad_attachment2, "");
	if (E(G->self)->ad_attachment2)
	{
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment2), QSTR(53425, ""));
	}
	// if (self.ad_attachment3) setmodel(self.ad_attachment3, "");
	if (E(G->self)->ad_attachment3)
	{
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment3), QSTR(53425, ""));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:112
void ad_bogl_remove_attachment ()
{
	QCPP_ENTERF(18820, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 604051, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 604055, G->time + 0.100000001f);
	}
	// if (self.ad_attachment2) {
	if (E(G->self)->ad_attachment2)
	{
		// self.ad_attachment2.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment2, fld::think, 604060, G->ad_SUB_Remove);
		// self.ad_attachment2.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment2, fld::nextthink, 604064, G->time + 0.100000001f);
	}
	// if (self.ad_attachment3) {
	if (E(G->self)->ad_attachment3)
	{
		// self.ad_attachment3.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment3, fld::think, 604069, G->ad_SUB_Remove);
		// self.ad_attachment3.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment3, fld::nextthink, 604073, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:131
void ad_bogl_throwslime (glm::vec3 ad_leftofs, glm::vec3 ad_rightofs)
{
	QCPP_ENTERF(18821, 1);
	glm::vec3 ad_org, ad_btarg, ad_dir, ad_avel, v0;
	// ad_bogl_finish_attachment();
	qc::ad_bogl_finish_attachment();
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
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 604089, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_BLORDBALL + (ad_skill * ad_SPEED_BLORDSKILL);
	QSETF(G->self, fld::ad_attack_speed, 604093, G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
	// ad_org = self.origin + ad_attack_vector(ad_leftofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_leftofs);
	// ad_btarg =self.enemy.origin + v_right*8 - v_up*8;
	v0 = E(E(G->self)->enemy)->origin + (G->v_right * 8.0f);
	ad_btarg = v0 - (G->v_up * 8.0f);
	// ad_dir = normalize(ad_btarg - ad_org);
	ad_dir = qbi::normalize(ad_btarg - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_BLORD, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_BLORD, E(G->self)->ad_attack_speed);
	// ad_org = self.origin + ad_attack_vector(ad_rightofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_rightofs);
	// ad_btarg =self.enemy.origin - v_right*8 - v_up*8;
	v0 = E(E(G->self)->enemy)->origin - (G->v_right * 8.0f);
	ad_btarg = v0 - (G->v_up * 8.0f);
	// ad_dir = normalize(ad_btarg - ad_org);
	ad_dir = qbi::normalize(ad_btarg - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_BLORD, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_BLORD, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:162
void ad_bogl_slimeball (glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_sbframe, float ad_chfeet)
{
	QCPP_ENTERF(18822, 3);
	float t0;
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_attachment) ad_bogl_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_bogl_create_attachment();
	}
	// if (ad_sbframe == 0) {
	if (ad_sbframe == 0.0f)
	{
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment, ad_MODEL_PROJ_BLORD2B);
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_PROJ_BLORD2B);
			// else setmodel(self.ad_attachment, ad_MODEL_PROJ_BLORD1B);
		}
		else
		{
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_PROJ_BLORD1B);
			// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 604172, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 604175, 0.0f);
		// setorigin(self.ad_attachment2, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment2), E(G->self)->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment2, ad_MODEL_PROJ_BLORD2B);
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment2), G->ad_MODEL_PROJ_BLORD2B);
			// else setmodel(self.ad_attachment2, ad_MODEL_PROJ_BLORD1B);
		}
		else
		{
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment2), G->ad_MODEL_PROJ_BLORD1B);
			// setsize (self.ad_attachment2, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment2), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment2.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment2, fld::movetype, 604196, 0.0f);
		// self.ad_attachment2.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment2, fld::solid, 604199, 0.0f);
	}
	// ad_ai_charge(ad_chfeet);
	qc::ad_ai_charge(ad_chfeet);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_leftofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_leftofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), ad_org);
	// self.ad_attachment.angles_y = rint(random()*359);
	t0 = QF(E(G->self)->ad_attachment);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(QI(t0), fld::angles_y, 604216, F(OFS_RETURN));
	// self.ad_attachment.frame = ad_sbframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 604219, ad_sbframe);
	// ad_org = self.origin + ad_attack_vector(ad_rightofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_rightofs);
	// setorigin(self.ad_attachment2, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment2), ad_org);
	// self.ad_attachment2.angles_y = rint(random()*359);
	t0 = QF(E(G->self)->ad_attachment2);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(QI(t0), fld::angles_y, 604232, F(OFS_RETURN));
	// self.ad_attachment2.frame = ad_sbframe;
	QSETF(E(G->self)->ad_attachment2, fld::frame, 604235, ad_sbframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:206
void ad_bogl_smash1 ()
{
	QCPP_ENTERF(18823, 3);
	// void() ad_bogl_smash1  =[ $smash1,  ad_bogl_smash2 ] { ad_ai_charge(2);
	QCPP_STATE(35.0f, G->ad_bogl_smash2);
	qc::ad_ai_charge(2.0f);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	QSETF(G->self, fld::ad_meleeattack, 604243, E(G->self)->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack > 2) self.ad_meleeattack = 0;
	if (E(G->self)->ad_meleeattack > 2.0f)
	{
		QSETF(G->self, fld::ad_meleeattack, 604248, 0.0f);
	}
	// if (self.ad_meleeattack == 0) {
	if (E(G->self)->ad_meleeattack == 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, "boglord/melee1.wav", 1, ad_ATTN_NORM);}
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(70055, "boglord/melee1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_meleeattack == 1) {
	if (E(G->self)->ad_meleeattack == 1.0f)
	{
		// sound (self, ad_CHAN_VOICE, "boglord/melee2.wav", 1, ad_ATTN_NORM);}
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(70056, "boglord/melee2.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else {sound (self, ad_CHAN_VOICE, "boglord/melee3.wav", 1, ad_ATTN_NORM);}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(70057, "boglord/melee3.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:217
void ad_bogl_smash2 ()
{
	QCPP_ENTERF(18824, 3);
	// void() ad_bogl_smash2  =[ $smash2,  ad_bogl_smash3 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(36.0f, G->ad_bogl_smash3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(604279, 1, qct::ad_monster_footstep);
	// ad_bogl_slimeball('21 70 60','32 -53 64',0,6);};
	QSETV(OFS_PARM0, glm::vec3(21.0f, 70.0f, 60.0f));
	QSETV(OFS_PARM1, glm::vec3(32.0f, -53.0f, 64.0f));
	F(OFS_PARM2) = 0.0f;
	F(OFS_PARM3) = 6.0f;
	QCPP_CALL(604284, 4, qct::ad_bogl_slimeball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:219
void ad_bogl_smash3 ()
{
	QCPP_ENTERF(18825, 6);
	// void() ad_bogl_smash3  =[ $smash3,  ad_bogl_smash4 ] {
	QCPP_STATE(37.0f, G->ad_bogl_smash4);
	// ad_bogl_slimeball('-5 66 102','2 -58 104',1,6);};
	QSETV(OFS_PARM0, glm::vec3(-5.0f, 66.0f, 102.0f));
	QSETV(OFS_PARM1, glm::vec3(2.0f, -58.0f, 104.0f));
	F(OFS_PARM2) = 1.0f;
	F(OFS_PARM3) = 6.0f;
	QCPP_CALL(604291, 4, qct::ad_bogl_slimeball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:221
void ad_bogl_smash4 ()
{
	QCPP_ENTERF(18826, 6);
	// void() ad_bogl_smash4  =[ $smash4,  ad_bogl_smash5 ] {
	QCPP_STATE(38.0f, G->ad_bogl_smash5);
	// ad_bogl_slimeball('-34 48 122','-34 -48 124',2,5);};
	QSETV(OFS_PARM0, glm::vec3(-34.0f, 48.0f, 122.0f));
	QSETV(OFS_PARM1, glm::vec3(-34.0f, -48.0f, 124.0f));
	F(OFS_PARM2) = 2.0f;
	F(OFS_PARM3) = 5.0f;
	QCPP_CALL(604298, 4, qct::ad_bogl_slimeball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:223
void ad_bogl_smash5 ()
{
	QCPP_ENTERF(18827, 6);
	// void() ad_bogl_smash5  =[ $smash5,  ad_bogl_smash6 ] {
	QCPP_STATE(39.0f, G->ad_bogl_smash6);
	// ad_bogl_slimeball('-58 30 114','-60 -30 114',3,4);};
	QSETV(OFS_PARM0, glm::vec3(-58.0f, 30.0f, 114.0f));
	QSETV(OFS_PARM1, glm::vec3(-60.0f, -30.0f, 114.0f));
	F(OFS_PARM2) = 3.0f;
	F(OFS_PARM3) = 4.0f;
	QCPP_CALL(604305, 4, qct::ad_bogl_slimeball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:225
void ad_bogl_smash6 ()
{
	QCPP_ENTERF(18828, 6);
	// void() ad_bogl_smash6  =[ $smash6,  ad_bogl_smash7 ] {
	QCPP_STATE(40.0f, G->ad_bogl_smash7);
	// ad_bogl_slimeball('-58 20 109','-62 -17 110',4,1);};
	QSETV(OFS_PARM0, glm::vec3(-58.0f, 20.0f, 109.0f));
	QSETV(OFS_PARM1, glm::vec3(-62.0f, -17.0f, 110.0f));
	F(OFS_PARM2) = 4.0f;
	F(OFS_PARM3) = 1.0f;
	QCPP_CALL(604312, 4, qct::ad_bogl_slimeball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:227
void ad_bogl_smash7 ()
{
	QCPP_ENTERF(18829, 6);
	// void() ad_bogl_smash7  =[ $smash7,  ad_bogl_smash8 ] {
	QCPP_STATE(41.0f, G->ad_bogl_smash8);
	// ad_bogl_slimeball('-24 20 114','-26 -14 124',5,0);};
	QSETV(OFS_PARM0, glm::vec3(-24.0f, 20.0f, 114.0f));
	QSETV(OFS_PARM1, glm::vec3(-26.0f, -14.0f, 124.0f));
	F(OFS_PARM2) = 5.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(604319, 4, qct::ad_bogl_slimeball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:229
void ad_bogl_smash8 ()
{
	QCPP_ENTERF(18830, 6);
	// void() ad_bogl_smash8  =[ $smash8,  ad_bogl_smash9 ] {
	QCPP_STATE(42.0f, G->ad_bogl_smash9);
	// ad_bogl_slimeball('32 24 108','42 -18 108',6,0);};
	QSETV(OFS_PARM0, glm::vec3(32.0f, 24.0f, 108.0f));
	QSETV(OFS_PARM1, glm::vec3(42.0f, -18.0f, 108.0f));
	F(OFS_PARM2) = 6.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(604326, 4, qct::ad_bogl_slimeball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:231
void ad_bogl_smash9 ()
{
	QCPP_ENTERF(18831, 4);
	// void() ad_bogl_smash9  =[ $smash9,  ad_bogl_smash10] {
	QCPP_STATE(43.0f, G->ad_bogl_smash10);
	// ad_bogl_throwslime('32 24 108','42 -18 108');};
	QSETV(OFS_PARM0, glm::vec3(32.0f, 24.0f, 108.0f));
	QSETV(OFS_PARM1, glm::vec3(42.0f, -18.0f, 108.0f));
	QCPP_CALL(604331, 2, qct::ad_bogl_throwslime);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:233
void ad_bogl_smash10 ()
{
	QCPP_ENTERF(18832, 3);
	// void() ad_bogl_smash10 =[ $smash10, ad_bogl_smash11] {ad_ai_charge(0);};
	QCPP_STATE(44.0f, G->ad_bogl_smash11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(604335, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:234
void ad_bogl_smash11 ()
{
	QCPP_ENTERF(18833, 3);
	// void() ad_bogl_smash11 =[ $smash11, ad_bogl_smash12] {ad_ai_charge(5);};
	QCPP_STATE(45.0f, G->ad_bogl_smash12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(604339, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:235
void ad_bogl_smash12 ()
{
	QCPP_ENTERF(18834, 3);
	// void() ad_bogl_smash12 =[ $smash12, ad_bogl_run1  ] {ad_ai_charge(4);};
	QCPP_STATE(46.0f, G->ad_bogl_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(604343, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:241
void ad_bogl_lightning ()
{
	QCPP_ENTERF(18835, 3);
	float t0;
	int t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face ();
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 604352, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_BLORDBOLT + (ad_skill * ad_SPEED_BLORDSKILL);
	QSETF(G->self, fld::ad_attack_speed, 604356, G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
	// sound (self, ad_CHAN_WEAPON, "boglord/bolt_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(70100, "boglord/bolt_fire.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.ad_pos3 + ad_vecrand(10,10,1);
	v0 = E(G->self)->ad_pos3;
	ad_org = v0 + qc::ad_vecrand(10.0f, 10.0f, 1.0f);
	// ad_vec = v_right*(ad_crandom()*(20+random()*50));
	t0 = qc::ad_crandom();
	t1 = QI(qbi::random() * 50.0f);
	ad_vec = G->v_right * (t0 * (20.0f + QF(t1)));
	// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
	ad_dir = qbi::normalize((E(E(G->self)->enemy)->origin + ad_vec) - ad_org);
	// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_BLBOLT, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_BLBOLT, E(G->self)->ad_attack_speed);
	// ad_org = self.ad_pos3 + ad_vecrand(10,10,1);
	v0 = E(G->self)->ad_pos3;
	ad_org = v0 + qc::ad_vecrand(10.0f, 10.0f, 1.0f);
	// ad_vec = v_right*(ad_crandom()*(20+random()*50));
	t0 = qc::ad_crandom();
	t1 = QI(qbi::random() * 50.0f);
	ad_vec = G->v_right * (t0 * (20.0f + QF(t1)));
	// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
	ad_dir = qbi::normalize((E(E(G->self)->enemy)->origin + ad_vec) - ad_org);
	// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_BLBOLT, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_BLBOLT, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:267
void ad_bogl_casting (glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_sbframe)
{
	QCPP_ENTERF(18836, 3);
	float ad_midpoint, t0;
	glm::vec3 ad_dir, ad_tang, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_attachment) ad_bogl_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_bogl_create_attachment();
	}
	// if (ad_sbframe == 0) {
	if (ad_sbframe == 0.0f)
	{
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment, ad_MODEL_PROJ_BLORDBEAM2);
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_PROJ_BLORDBEAM2);
			// else setmodel(self.ad_attachment, ad_MODEL_PROJ_BLORDBEAM1);
		}
		else
		{
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_PROJ_BLORDBEAM1);
			// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 604443, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 604446, 0.0f);
		// self.ad_attachment.frame = 1;
		QSETF(E(G->self)->ad_attachment, fld::frame, 604449, 1.0f);
		// setorigin(self.ad_attachment2, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment2), E(G->self)->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment2, ad_MODEL_PROJ_BLORDBEAM2);
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment2), G->ad_MODEL_PROJ_BLORDBEAM2);
			// else setmodel(self.ad_attachment2, ad_MODEL_PROJ_BLORDBEAM1);
		}
		else
		{
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment2), G->ad_MODEL_PROJ_BLORDBEAM1);
			// setsize (self.ad_attachment2, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment2), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment2.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment2, fld::movetype, 604470, 0.0f);
		// self.ad_attachment2.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment2, fld::solid, 604473, 0.0f);
		// self.ad_attachment2.frame = 1;
		QSETF(E(G->self)->ad_attachment2, fld::frame, 604476, 1.0f);
		// setorigin(self.ad_attachment3, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment3), E(G->self)->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment3, ad_MODEL_PROJ_BLORD2B);
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment3), G->ad_MODEL_PROJ_BLORD2B);
			// else setmodel(self.ad_attachment3, ad_MODEL_PROJ_BLORD1B);
		}
		else
		{
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment3), G->ad_MODEL_PROJ_BLORD1B);
			// setsize (self.ad_attachment3, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment3), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment3.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment3, fld::movetype, 604497, 0.0f);
		// self.ad_attachment3.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment3, fld::solid, 604500, 0.0f);
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.pos1 = self.origin + ad_attack_vector(ad_leftofs);
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(ad_leftofs);
	QSETV3(G->self, fld::pos1, 604509, v0);
	// self.pos2 = self.origin + ad_attack_vector(ad_rightofs);
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(ad_rightofs);
	QSETV3(G->self, fld::pos2, 604515, v0);
	// ad_dir = normalize(self.pos2 - self.pos1);
	ad_dir = qbi::normalize(E(G->self)->pos2 - E(G->self)->pos1);
	// ad_tang = vectoangles(ad_dir);
	ad_tang = QBUILTINV(qb::vectoangles, ad_dir);
	// ad_midpoint = vlen(self.pos2 - self.pos1) * 0.5;
	ad_midpoint = qbi::vlen(E(G->self)->pos2 - E(G->self)->pos1) * 0.5f;
	// self.ad_pos3 = self.pos1 + (ad_dir*ad_midpoint);
	QSETV3(G->self, fld::ad_pos3, 604533, E(G->self)->pos1 + (ad_dir * ad_midpoint));
	// setorigin(self.ad_attachment, self.pos1+(ad_dir*16));
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->pos1 + (ad_dir * 16.0f));
	// setorigin(self.ad_attachment2, self.pos2-(ad_dir*16));
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment2), E(G->self)->pos2 - (ad_dir * 16.0f));
	// self.ad_attachment.angles = self.ad_attachment2.angles = ad_tang;
	t0 = QF(E(G->self)->ad_attachment);
	QSETV3(E(G->self)->ad_attachment2, fld::angles, 604549, ad_tang);
	QSETV3(QI(t0), fld::angles, 604551, ad_tang);
	// setorigin(self.ad_attachment3, self.ad_pos3);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment3), E(G->self)->ad_pos3);
	// self.ad_attachment3.angles_y = rint(random()*359);
	t0 = QF(E(G->self)->ad_attachment3);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(QI(t0), fld::angles_y, 604560, F(OFS_RETURN));
	// self.ad_attachment3.frame = ad_sbframe+8;
	QSETF(E(G->self)->ad_attachment3, fld::frame, 604564, ad_sbframe + 8.0f);
	// ad_particle_explode(self.pos1, 5+random()*5, 1, self.ad_part_style, ad_PARTICLE_BURST_LOSTUP);
	t0 = qbi::random() * 5.0f;
	qc::ad_particle_explode(E(G->self)->pos1, 5.0f + t0, 1.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_HANDSTRACKED_);
	// ad_particle_explode(self.pos2, 5+random()*5, 1, self.ad_part_style, ad_PARTICLE_BURST_LOSTUP);
	t0 = qbi::random() * 5.0f;
	qc::ad_particle_explode(E(G->self)->pos2, 5.0f + t0, 1.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_HANDSTRACKED_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:332
void ad_bogl_magic1 ()
{
	QCPP_ENTERF(18837, 2);
	// void() ad_bogl_magic1 =[ $magic1, ad_bogl_magic2 ] {ad_ai_face();
	QCPP_STATE(65.0f, G->ad_bogl_magic2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1;
	QSETF(G->self, fld::ad_pain_finished, 604588, G->time + 1.0f);
	// sound (self, ad_CHAN_WEAPON, "boglord/attack2.wav", 1, ad_ATTN_NORM);};
	qc::sound(G->self, G->TRUE_, QSTR(70101, "boglord/attack2.wav"), 1.0f, G->TRUE_);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:335
void ad_bogl_magic2 ()
{
	QCPP_ENTERF(18838, 5);
	// void() ad_bogl_magic2 =[ $magic2, ad_bogl_magic3 ] {
	QCPP_STATE(66.0f, G->ad_bogl_magic3);
	// ad_bogl_casting('0 53 86','21 -10 102',0);};
	QSETV(OFS_PARM0, glm::vec3(0.0f, 53.0f, 86.0f));
	QSETV(OFS_PARM1, glm::vec3(21.0f, -10.0f, 102.0f));
	F(OFS_PARM2) = 0.0f;
	QCPP_CALL(604601, 3, qct::ad_bogl_casting);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:337
void ad_bogl_magic3 ()
{
	QCPP_ENTERF(18839, 5);
	// void() ad_bogl_magic3 =[ $magic3, ad_bogl_magic4 ] {
	QCPP_STATE(67.0f, G->ad_bogl_magic4);
	// ad_bogl_casting('-16 50 95','11 0 108',1);};
	QSETV(OFS_PARM0, glm::vec3(-16.0f, 50.0f, 95.0f));
	QSETV(OFS_PARM1, glm::vec3(11.0f, 0.0f, 108.0f));
	F(OFS_PARM2) = 1.0f;
	QCPP_CALL(604607, 3, qct::ad_bogl_casting);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:339
void ad_bogl_magic4 ()
{
	QCPP_ENTERF(18840, 3);
	// void() ad_bogl_magic4 =[ $magic4, ad_bogl_magic5 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(68.0f, G->ad_bogl_magic5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(604611, 1, qct::ad_monster_footstep);
	// ad_bogl_casting('-28 48 100','6 3 110',2);};
	QSETV(OFS_PARM0, glm::vec3(-28.0f, 48.0f, 100.0f));
	QSETV(OFS_PARM1, glm::vec3(6.0f, 3.0f, 110.0f));
	F(OFS_PARM2) = 2.0f;
	QCPP_CALL(604615, 3, qct::ad_bogl_casting);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:341
void ad_bogl_magic5 ()
{
	QCPP_ENTERF(18841, 5);
	// void() ad_bogl_magic5 =[ $magic5, ad_bogl_magic6 ] {
	QCPP_STATE(69.0f, G->ad_bogl_magic6);
	// ad_bogl_casting('-3 34 119','19 -15 110',3);};
	QSETV(OFS_PARM0, glm::vec3(-3.0f, 34.0f, 119.0f));
	QSETV(OFS_PARM1, glm::vec3(19.0f, -15.0f, 110.0f));
	F(OFS_PARM2) = 3.0f;
	QCPP_CALL(604621, 3, qct::ad_bogl_casting);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:343
void ad_bogl_magic6 ()
{
	QCPP_ENTERF(18842, 2);
	// void() ad_bogl_magic6 =[ $magic6, ad_bogl_magic9 ] {ad_bogl_lightning();
	QCPP_STATE(70.0f, G->ad_bogl_magic9);
	QCPP_CALL(604624, 0, qct::ad_bogl_lightning);
	// ad_bogl_finish_attachment();
	QCPP_CALL(604625, 0, qct::ad_bogl_finish_attachment);
	// ad_SpawnExplosion(self.ad_part_life, self.ad_pos3, "boglord/slime_explode.wav");
	F(OFS_PARM0) = E(G->self)->ad_part_life;
	QSETV(OFS_PARM1, E(G->self)->ad_pos3);
	I(OFS_PARM2) = QSTR(67649, "boglord/slime_explode.wav");
	QCPP_CALL(604629, 3, qct::ad_SpawnExplosion);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:348
void ad_bogl_magic9 ()
{
	QCPP_ENTERF(18843, 2);
	// void() ad_bogl_magic9 =[ $magic9, ad_bogl_magic10 ] {ad_bogl_lightning();};
	QCPP_STATE(73.0f, G->ad_bogl_magic10);
	QCPP_CALL(604632, 0, qct::ad_bogl_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:349
void ad_bogl_magic10 ()
{
	QCPP_ENTERF(18844, 2);
	// void() ad_bogl_magic10 =[ $magic10, ad_bogl_magic11 ] {ad_bogl_lightning();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(74.0f, G->ad_bogl_magic11);
	QCPP_CALL(604635, 0, qct::ad_bogl_lightning);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(604637, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:350
void ad_bogl_magic11 ()
{
	QCPP_ENTERF(18845, 3);
	// void() ad_bogl_magic11 =[ $magic11, ad_bogl_magic12 ] {
	QCPP_STATE(75.0f, G->ad_bogl_magic12);
	// if (ad_skill == ad_SKILL_NIGHTMARE) ad_bogl_lightning();};
	if (G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_bogl_lightning();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:352
void ad_bogl_magic12 ()
{
	QCPP_ENTERF(18846, 2);
	// void() ad_bogl_magic12 =[ $magic12, ad_bogl_run1 ] {};
	QCPP_STATE(76.0f, G->ad_bogl_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:356
void ad_bogl_tetherattack ()
{
	QCPP_ENTERF(18847, 1);
	float t0;
	// if (random() > 0.5) self.ad_th_melee();
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		QCALLD(E(G->self)->ad_th_melee);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_th_missile();
	QCALLD(E(G->self)->ad_th_missile);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:365
void ad_bogl_pain1 ()
{
	QCPP_ENTERF(18848, 2);
	// void() ad_bogl_pain1 =[ $pain1, ad_bogl_pain2 ] {};
	QCPP_STATE(77.0f, G->ad_bogl_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:366
void ad_bogl_pain2 ()
{
	QCPP_ENTERF(18849, 2);
	// void() ad_bogl_pain2 =[ $pain2, ad_bogl_pain3 ] {};
	QCPP_STATE(78.0f, G->ad_bogl_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:367
void ad_bogl_pain3 ()
{
	QCPP_ENTERF(18850, 2);
	// void() ad_bogl_pain3 =[ $pain3, ad_bogl_pain4 ] {};
	QCPP_STATE(79.0f, G->ad_bogl_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:368
void ad_bogl_pain4 ()
{
	QCPP_ENTERF(18851, 2);
	// void() ad_bogl_pain4 =[ $pain4, ad_bogl_pain5 ] {};
	QCPP_STATE(80.0f, G->ad_bogl_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:369
void ad_bogl_pain5 ()
{
	QCPP_ENTERF(18852, 2);
	// void() ad_bogl_pain5 =[ $pain5, ad_bogl_pain6 ] {};
	QCPP_STATE(81.0f, G->ad_bogl_pain6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:370
void ad_bogl_pain6 ()
{
	QCPP_ENTERF(18853, 2);
	// void() ad_bogl_pain6 =[ $pain6, ad_bogl_run1  ] {};
	QCPP_STATE(82.0f, G->ad_bogl_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:374
void ad_bogl_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(18854, 1);
	float t0;
	// ad_bogl_finish_attachment();
	qc::ad_bogl_finish_attachment();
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
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) ad_bogl_pain1 ();
		}
		if (E(G->self)->ad_pain_check == 1.0f || E(G->self)->ad_pain_check == 2.0f)
		{
			qc::ad_bogl_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:392
void ad_bogl_death1 ()
{
	QCPP_ENTERF(18855, 2);
	// void() ad_bogl_death1  =[ $death1,  ad_bogl_death2  ] {};
	QCPP_STATE(83.0f, G->ad_bogl_death2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:393
void ad_bogl_death2 ()
{
	QCPP_ENTERF(18856, 2);
	// void() ad_bogl_death2  =[ $death2,  ad_bogl_death3  ] {ad_monster_check_gib();};
	QCPP_STATE(84.0f, G->ad_bogl_death3);
	QCPP_CALL(604702, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:394
void ad_bogl_death3 ()
{
	QCPP_ENTERF(18857, 2);
	// void() ad_bogl_death3  =[ $death3,  ad_bogl_death4  ] {ad_monster_check_gib();
	QCPP_STATE(85.0f, G->ad_bogl_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 604706, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:396
void ad_bogl_death4 ()
{
	QCPP_ENTERF(18858, 2);
	// void() ad_bogl_death4  =[ $death4,  ad_bogl_death5  ] {};
	QCPP_STATE(86.0f, G->ad_bogl_death5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:397
void ad_bogl_death5 ()
{
	QCPP_ENTERF(18859, 2);
	// void() ad_bogl_death5  =[ $death5,  ad_bogl_death6  ] {};
	QCPP_STATE(87.0f, G->ad_bogl_death6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:398
void ad_bogl_death6 ()
{
	QCPP_ENTERF(18860, 2);
	// void() ad_bogl_death6  =[ $death6,  ad_bogl_death7  ] {};
	QCPP_STATE(88.0f, G->ad_bogl_death7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:399
void ad_bogl_death7 ()
{
	QCPP_ENTERF(18861, 2);
	// void() ad_bogl_death7  =[ $death7,  ad_bogl_death8  ] {};
	QCPP_STATE(89.0f, G->ad_bogl_death8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:400
void ad_bogl_death8 ()
{
	QCPP_ENTERF(18862, 2);
	// void() ad_bogl_death8  =[ $death8,  ad_bogl_death9  ] {};
	QCPP_STATE(90.0f, G->ad_bogl_death9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:401
void ad_bogl_death9 ()
{
	QCPP_ENTERF(18863, 2);
	// void() ad_bogl_death9  =[ $death9,  ad_bogl_death10 ] {};
	QCPP_STATE(91.0f, G->ad_bogl_death10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:402
void ad_bogl_death10 ()
{
	QCPP_ENTERF(18864, 2);
	// void() ad_bogl_death10 =[ $death10, ad_bogl_death11 ] {ad_monster_death_postcheck();};
	QCPP_STATE(92.0f, G->ad_bogl_death11);
	QCPP_CALL(604722, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:403
void ad_bogl_death11 ()
{
	QCPP_ENTERF(18865, 2);
	// void() ad_bogl_death11 =[ $death11, ad_bogl_death11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(93.0f, G->ad_bogl_death11);
	QCPP_CALL(604725, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:407
void ad_bogl_die ()
{
	QCPP_ENTERF(18866, 1);
	// ad_bogl_finish_attachment();
	qc::ad_bogl_finish_attachment();
	// ad_bogl_remove_attachment();
	qc::ad_bogl_remove_attachment();
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "boglord/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(70126, "boglord/death1.wav"), 1.0f, G->TRUE_);
		// ad_bogl_death1 ();
		qc::ad_bogl_death1();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_T_RadiusDamage (self, self, self.dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage(G->self, G->self, E(G->self)->dmg, G->world, G->FL_CLIENT_);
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
	// ad_SpawnExplosion(ad_EXPLODE_SMALL, self.origin, ad_SOUND_REXP3);
	qc::ad_SpawnExplosion(G->TRUE_, E(G->self)->origin, G->ad_SOUND_REXP3);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:439
void ad_bogl_wakeup1 ()
{
	QCPP_ENTERF(18867, 2);
	// void() ad_bogl_wakeup1 =[ $smash7,  ad_bogl_wakeup2 ] {};
	QCPP_STATE(41.0f, G->ad_bogl_wakeup2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:440
void ad_bogl_wakeup2 ()
{
	QCPP_ENTERF(18868, 7);
	// void() ad_bogl_wakeup2 =[ $smash8,  ad_bogl_wakeup3 ] {
	QCPP_STATE(42.0f, G->ad_bogl_wakeup3);
	// sound (self, ad_CHAN_VOICE, "boglord/melee3.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(70057, "boglord/melee3.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(604774, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:442
void ad_bogl_wakeup3 ()
{
	QCPP_ENTERF(18869, 2);
	// void() ad_bogl_wakeup3 =[ $smash9,  ad_bogl_wakeup4 ] {};
	QCPP_STATE(43.0f, G->ad_bogl_wakeup4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:443
void ad_bogl_wakeup4 ()
{
	QCPP_ENTERF(18870, 2);
	// void() ad_bogl_wakeup4 =[ $smash10, ad_bogl_wakeup5 ] {};
	QCPP_STATE(44.0f, G->ad_bogl_wakeup5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:444
void ad_bogl_wakeup5 ()
{
	QCPP_ENTERF(18871, 2);
	// void() ad_bogl_wakeup5 =[ $smash11, ad_bogl_wakeup6 ] {};
	QCPP_STATE(45.0f, G->ad_bogl_wakeup6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:445
void ad_bogl_wakeup6 ()
{
	QCPP_ENTERF(18872, 2);
	// void() ad_bogl_wakeup6 =[ $smash12, ad_bogl_run1 ] {};
	QCPP_STATE(46.0f, G->ad_bogl_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:451
void ad_monster_boglord ()
{
	QCPP_ENTERF(18873, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_bossboglord.mdl";
	QSETI(G->self, fld::mdl, 604788, QSTR(70127, "progs/mon_bossboglord.mdl"));
	// if (self.spawnflags & ad_MON_BOGL_STRONG) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_headmdl = "progs/h_boglordb.mdl";  // +2 skins
		QSETI(G->self, fld::ad_headmdl, 604794, QSTR(70128, "progs/h_boglordb.mdl"));
		// self.ad_gib1mdl = "progs/gib_blclaw1b.mdl"; // Left claw
		QSETI(G->self, fld::ad_gib1mdl, 604796, QSTR(70129, "progs/gib_blclaw1b.mdl"));
		// self.ad_gib2mdl = "progs/gib_blclaw2b.mdl"; // Right claw
		QSETI(G->self, fld::ad_gib2mdl, 604798, QSTR(70130, "progs/gib_blclaw2b.mdl"));
		// self.ad_gib3mdl = "progs/gib_blfoot1b.mdl"; // foot
		QSETI(G->self, fld::ad_gib3mdl, 604800, QSTR(70131, "progs/gib_blfoot1b.mdl"));
		// self.ad_gib4mdl = "progs/gib_blfoot2b.mdl"; // foot
		QSETI(G->self, fld::ad_gib4mdl, 604802, QSTR(70132, "progs/gib_blfoot2b.mdl"));
		// self.ad_part_style = ad_PARTICLE_BURST_RED;
		QSETF(G->self, fld::ad_part_style, 604804, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_part_life = ad_EXPLODE_MED;
		QSETF(G->self, fld::ad_part_life, 604806, G->VR_ATT_DAGGER_);
		// if (self.health < 1) self.health = 2000;
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 604811, 2000.0f);
		}
		// self.ad_exactskin = 1;   // Dark red/purple
		QSETF(G->self, fld::ad_exactskin, 604813, 1.0f);
		// self.ad_poisonous = ad_FALSE;  // Cannot be poisonous
		QSETF(G->self, fld::ad_poisonous, 604815, 0.0f);
		// self.ad_deathstring = " was toasted by a Fire Shambler\n";
		QSETI(G->self, fld::ad_deathstring, 604817, QSTR(70133, " was toasted by a Fire Shambler\n"));
		// else {
		// self.ad_headmdl = "progs/h_boglord.mdl";  // +2 skins
	}
	else
	{
		QSETI(G->self, fld::ad_headmdl, 604820, QSTR(70134, "progs/h_boglord.mdl"));
		// self.ad_gib1mdl = "progs/gib_blclaw1.mdl";  // Left claw
		QSETI(G->self, fld::ad_gib1mdl, 604822, QSTR(68834, "progs/gib_blclaw1.mdl"));
		// self.ad_gib2mdl = "progs/gib_blclaw2.mdl";  // Right claw
		QSETI(G->self, fld::ad_gib2mdl, 604824, QSTR(68835, "progs/gib_blclaw2.mdl"));
		// self.ad_gib3mdl = "progs/gib_blfoot1.mdl";  // foot
		QSETI(G->self, fld::ad_gib3mdl, 604826, QSTR(68836, "progs/gib_blfoot1.mdl"));
		// self.ad_gib4mdl = "progs/gib_blfoot2.mdl";  // foot
		QSETI(G->self, fld::ad_gib4mdl, 604828, QSTR(68837, "progs/gib_blfoot2.mdl"));
		// self.ad_part_style = ad_PARTICLE_BURST_YELLOW;
		QSETF(G->self, fld::ad_part_style, 604830, G->TRUE_);
		// self.ad_part_life = ad_EXPLODE_POISON_MED;
		QSETF(G->self, fld::ad_part_life, 604832, G->VR_GUARD_NEAR_);
		// if (self.health < 1) self.health = 1200;
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 604837, 1200.0f);
		}
		// self.ad_exactskin = 0;    // Swampy green
		QSETF(G->self, fld::ad_exactskin, 604839, 0.0f);
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_poisonous = ad_TRUE;   // Green vulcan blood!
		QSETF(G->self, fld::ad_poisonous, 604842, G->TRUE_);
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Liquid Poison
		QSETF(G->self, fld::ad_gibtype, 604844, G->MOVETYPE_BOUNCE_);
		// self.ad_deathstring = " was obliterated by The Bog Lord\n";
		QSETI(G->self, fld::ad_deathstring, 604846, QSTR(70135, " was obliterated by The Bog Lord\n"));
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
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
	// precache_model (ad_MODEL_PROJ_BLORD1B); // Slime ball
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BLORD1B);
	// precache_model (ad_MODEL_PROJ_BLORD2B); // Fire ball
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BLORD2B);
	// precache_model (ad_MODEL_PROJ_BLORD1S); // Floor blobs
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BLORD1S);
	// precache_model (ad_MODEL_PROJ_BLORDBEAM1); // Lightning between hands
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BLORDBEAM1);
	// precache_model (ad_MODEL_PROJ_BLORDBEAM2);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BLORDBEAM2);
	// precache_model (ad_MODEL_PROJ_BLORDBOLT1); // Large Bolt Projectile
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BLORDBOLT1);
	// precache_model (ad_MODEL_PROJ_BLORDBOLT2);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BLORDBOLT2);
	// self.ad_idle_sound = "boglord/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 604874, QSTR(70136, "boglord/idle1.wav"));
	// self.ad_idle_sound2 = "boglord/idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 604876, QSTR(70137, "boglord/idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_sound ("boglord/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70126, "boglord/death1.wav"));
	// self.ad_pain_sound = "boglord/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 604884, QSTR(70138, "boglord/pain1.wav"));
	// self.ad_pain_sound2 = "boglord/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 604886, QSTR(70139, "boglord/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound ("boglord/melee1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70055, "boglord/melee1.wav"));
	// precache_sound ("boglord/melee2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70056, "boglord/melee2.wav"));
	// precache_sound ("boglord/melee3.wav");
	QBUILTIN(qb::precache_sound, QSTR(70057, "boglord/melee3.wav"));
	// precache_sound ("boglord/bolt_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(70100, "boglord/bolt_fire.wav"));
	// precache_sound ("boglord/attack2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70101, "boglord/attack2.wav"));
	// precache_sound ("boglord/slime_explode.wav");
	QBUILTIN(qb::precache_sound, QSTR(67649, "boglord/slime_explode.wav"));
	// precache_sound ("boglord/slime_miss.wav");
	QBUILTIN(qb::precache_sound, QSTR(70140, "boglord/slime_miss.wav"));
	// self.ad_sight_sound = "boglord/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 604906, QSTR(70141, "boglord/sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("boglord/thud.wav");
	QBUILTIN(qb::precache_sound, QSTR(70142, "boglord/thud.wav"));
	// precache_sound ("boglord/bangdoor1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70143, "boglord/bangdoor1.wav"));
	// precache_sound ("boglord/bangdoor2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70144, "boglord/bangdoor2.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 604916, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 604918, 0.0f);
	// self.ad_bbmins = '-32 -32 -24'; // Special Size
	QSETV3(G->self, fld::ad_bbmins, 604920, glm::vec3(-32.0f, -32.0f, -24.0f));
	// self.ad_bbmaxs = '32 32 80';
	QSETV3(G->self, fld::ad_bbmaxs, 604922, glm::vec3(32.0f, 32.0f, 80.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM; // Custom size
	QSETF(G->self, fld::ad_bboxtype, 604924, G->ad_BBOX_CUSTOM);
	// self.ad_gibhealth = -60;   // Shambler gibness!
	QSETF(G->self, fld::ad_gibhealth, 604926, -60.0f);
	// self.ad_gibbed = ad_FALSE;   // Starts complete
	QSETF(G->self, fld::ad_gibbed, 604928, 0.0f);
	// self.ad_pain_flinch = 400;   // Really low chance of pain
	QSETF(G->self, fld::ad_pain_flinch, 604930, 400.0f);
	// self.ad_pain_timeout = 2;   // long pause on pain
	QSETF(G->self, fld::ad_pain_timeout, 604932, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 8;
	if (E(G->self)->ad_infightextra <= 0.0f)
	{
		QSETF(G->self, fld::ad_infightextra, 604937, 8.0f);
	}
	// self.ad_steptype = ad_FS_TYPELARGE; // Large stomping feet
	QSETF(G->self, fld::ad_steptype, 604939, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_blockudeath = ad_TRUE;  // No player gib sound
	QSETF(G->self, fld::ad_blockudeath, 604941, G->TRUE_);
	// self.ad_pain_longanim = ad_FALSE;  // cannot be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 604943, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	QSETF(G->self, fld::ad_no_liquiddmg, 604945, G->TRUE_);
	// self.ad_tetherturn = ad_TRUE;   // Always turn towards enemy
	QSETF(G->self, fld::ad_tetherturn, 604947, G->TRUE_);
	// self.ad_tetherpause = 0.9;   // Rarely pauses to attacks
	QSETF(G->self, fld::ad_tetherpause, 604949, 0.899999976f);
	// self.dmg = 40;     // Radius dmg for gibondeath
	QSETF(G->self, fld::dmg, 604951, 40.0f);
	// if (self.ad_attack_rage <= 0) self.ad_attack_rage = 0;
	if (E(G->self)->ad_attack_rage <= 0.0f)
	{
		QSETF(G->self, fld::ad_attack_rage, 604956, 0.0f);
	}
	// if (self.ad_attack_rage >= 1) self.ad_attack_rage = 1;
	if (E(G->self)->ad_attack_rage >= 1.0f)
	{
		QSETF(G->self, fld::ad_attack_rage, 604961, 1.0f);
	}
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self);
	// if (self.classname == "monster_gug") {
	if (QCPP_SEQ(E(G->self)->classname, QSTR(57116, "monster_gug")))
	{
		// self.ad_resist_shells = self.ad_resist_nails = 0;
		QSETF(G->self, fld::ad_resist_nails, 604968, 0.0f);
		QSETF(G->self, fld::ad_resist_shells, 604970, 0.0f);
		// self.ad_resist_rockets = 0.5; self.ad_resist_cells = 0;
		QSETF(G->self, fld::ad_resist_rockets, 604972, 0.5f);
		QSETF(G->self, fld::ad_resist_cells, 604974, 0.0f);
		// else {
		// self.ad_resist_shells = self.ad_resist_nails = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_resist_nails, 604977, 0.0f);
		QSETF(G->self, fld::ad_resist_shells, 604979, 0.0f);
		// self.ad_resist_rockets = self.ad_resist_cells = 0.75;
		QSETF(G->self, fld::ad_resist_cells, 604981, 0.75f);
		QSETF(G->self, fld::ad_resist_rockets, 604983, 0.75f);
		// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
		QSETF(G->self, fld::ad_reflectlightning, 604985, G->TRUE_);
		// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
		QSETF(G->self, fld::ad_reflectplasma, 604987, G->TRUE_);
		// self.ad_th_checkattack = ad_BogLordCheckAttack;
	}
	QSETI(G->self, fld::ad_th_checkattack, 604989, G->ad_BogLordCheckAttack);
	// self.ad_th_stand = ad_bogl_stand1;
	QSETI(G->self, fld::ad_th_stand, 604991, G->ad_bogl_stand1);
	// self.ad_th_walk = ad_bogl_walk1;
	QSETI(G->self, fld::ad_th_walk, 604993, G->ad_bogl_walk1);
	// self.ad_th_run = ad_bogl_run1;
	QSETI(G->self, fld::ad_th_run, 604995, G->ad_bogl_run1);
	// self.ad_th_melee = ad_bogl_smash1;
	QSETI(G->self, fld::ad_th_melee, 604997, G->ad_bogl_smash1);
	// self.ad_th_missile = ad_bogl_magic1;
	QSETI(G->self, fld::ad_th_missile, 604999, G->ad_bogl_magic1);
	// self.ad_th_pain = ad_bogl_pain;
	QSETI(G->self, fld::ad_th_pain, 605001, G->ad_bogl_pain);
	// self.ad_th_die = ad_bogl_die;
	QSETI(G->self, fld::ad_th_die, 605003, G->ad_bogl_die);
	// self.ad_th_wakeup = ad_bogl_wakeup1;
	QSETI(G->self, fld::ad_th_wakeup, 605005, G->ad_bogl_wakeup1);
	// self.ad_th_tether = ad_bogl_tetherattack;
	QSETI(G->self, fld::ad_th_tether, 605007, G->ad_bogl_tetherattack);
	// self.ad_classtype = ad_CT_MONBOGLORD;
	QSETF(G->self, fld::ad_classtype, 605009, G->ad_CT_MONBOGLORD);
	// self.ad_classgroup = ad_CG_DEMON;
	QSETF(G->self, fld::ad_classgroup, 605011, G->ad_CG_DEMON);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 605013, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossboglord.qc:602
void ad_monster_gug ()
{
	QCPP_ENTERF(18874, 5);
	// self.ad_attack_rage = 0.8;
	QSETF(G->self, fld::ad_attack_rage, 605017, 0.800000012f);
	// if (self.health <= 0) self.health = 2000;
	if (E(G->self)->health <= 0.0f)
	{
		QSETF(G->self, fld::health, 605022, 2000.0f);
	}
	// self.spawnflags = self.spawnflags | ad_MON_BOGL_STRONG;
	QSETF(G->self, fld::spawnflags, 605026, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
	// ad_monster_boglord();
	qc::ad_monster_boglord();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_bogl_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand1 ();
	QCPP_DONEG();
}
void ad_bogl_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand2 ();
	QCPP_DONEG();
}
void ad_bogl_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand3 ();
	QCPP_DONEG();
}
void ad_bogl_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand4 ();
	QCPP_DONEG();
}
void ad_bogl_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand5 ();
	QCPP_DONEG();
}
void ad_bogl_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand6 ();
	QCPP_DONEG();
}
void ad_bogl_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand7 ();
	QCPP_DONEG();
}
void ad_bogl_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand8 ();
	QCPP_DONEG();
}
void ad_bogl_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand9 ();
	QCPP_DONEG();
}
void ad_bogl_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand10 ();
	QCPP_DONEG();
}
void ad_bogl_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand11 ();
	QCPP_DONEG();
}
void ad_bogl_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand12 ();
	QCPP_DONEG();
}
void ad_bogl_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand13 ();
	QCPP_DONEG();
}
void ad_bogl_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand14 ();
	QCPP_DONEG();
}
void ad_bogl_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand15 ();
	QCPP_DONEG();
}
void ad_bogl_stand16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand16 ();
	QCPP_DONEG();
}
void ad_bogl_stand17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_stand17 ();
	QCPP_DONEG();
}
void ad_bogl_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk1 ();
	QCPP_DONEG();
}
void ad_bogl_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk2 ();
	QCPP_DONEG();
}
void ad_bogl_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk3 ();
	QCPP_DONEG();
}
void ad_bogl_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk4 ();
	QCPP_DONEG();
}
void ad_bogl_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk5 ();
	QCPP_DONEG();
}
void ad_bogl_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk6 ();
	QCPP_DONEG();
}
void ad_bogl_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk7 ();
	QCPP_DONEG();
}
void ad_bogl_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk8 ();
	QCPP_DONEG();
}
void ad_bogl_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk9 ();
	QCPP_DONEG();
}
void ad_bogl_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk10 ();
	QCPP_DONEG();
}
void ad_bogl_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk11 ();
	QCPP_DONEG();
}
void ad_bogl_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_walk12 ();
	QCPP_DONEG();
}
void ad_bogl_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_run1 ();
	QCPP_DONEG();
}
void ad_bogl_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_run2 ();
	QCPP_DONEG();
}
void ad_bogl_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_run3 ();
	QCPP_DONEG();
}
void ad_bogl_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_run4 ();
	QCPP_DONEG();
}
void ad_bogl_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_run5 ();
	QCPP_DONEG();
}
void ad_bogl_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_run6 ();
	QCPP_DONEG();
}
void ad_bogl_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_create_attachment ();
	QCPP_DONEG();
}
void ad_bogl_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_finish_attachment ();
	QCPP_DONEG();
}
void ad_bogl_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_remove_attachment ();
	QCPP_DONEG();
}
void ad_bogl_throwslime ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_throwslime (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ad_bogl_slimeball ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_slimeball (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_bogl_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash1 ();
	QCPP_DONEG();
}
void ad_bogl_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash2 ();
	QCPP_DONEG();
}
void ad_bogl_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash3 ();
	QCPP_DONEG();
}
void ad_bogl_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash4 ();
	QCPP_DONEG();
}
void ad_bogl_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash5 ();
	QCPP_DONEG();
}
void ad_bogl_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash6 ();
	QCPP_DONEG();
}
void ad_bogl_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash7 ();
	QCPP_DONEG();
}
void ad_bogl_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash8 ();
	QCPP_DONEG();
}
void ad_bogl_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash9 ();
	QCPP_DONEG();
}
void ad_bogl_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash10 ();
	QCPP_DONEG();
}
void ad_bogl_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash11 ();
	QCPP_DONEG();
}
void ad_bogl_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_smash12 ();
	QCPP_DONEG();
}
void ad_bogl_lightning ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_lightning ();
	QCPP_DONEG();
}
void ad_bogl_casting ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_casting (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_bogl_magic1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic1 ();
	QCPP_DONEG();
}
void ad_bogl_magic2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic2 ();
	QCPP_DONEG();
}
void ad_bogl_magic3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic3 ();
	QCPP_DONEG();
}
void ad_bogl_magic4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic4 ();
	QCPP_DONEG();
}
void ad_bogl_magic5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic5 ();
	QCPP_DONEG();
}
void ad_bogl_magic6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic6 ();
	QCPP_DONEG();
}
void ad_bogl_magic9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic9 ();
	QCPP_DONEG();
}
void ad_bogl_magic10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic10 ();
	QCPP_DONEG();
}
void ad_bogl_magic11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic11 ();
	QCPP_DONEG();
}
void ad_bogl_magic12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_magic12 ();
	QCPP_DONEG();
}
void ad_bogl_tetherattack ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_tetherattack ();
	QCPP_DONEG();
}
void ad_bogl_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_pain1 ();
	QCPP_DONEG();
}
void ad_bogl_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_pain2 ();
	QCPP_DONEG();
}
void ad_bogl_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_pain3 ();
	QCPP_DONEG();
}
void ad_bogl_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_pain4 ();
	QCPP_DONEG();
}
void ad_bogl_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_pain5 ();
	QCPP_DONEG();
}
void ad_bogl_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_pain6 ();
	QCPP_DONEG();
}
void ad_bogl_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_bogl_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death1 ();
	QCPP_DONEG();
}
void ad_bogl_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death2 ();
	QCPP_DONEG();
}
void ad_bogl_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death3 ();
	QCPP_DONEG();
}
void ad_bogl_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death4 ();
	QCPP_DONEG();
}
void ad_bogl_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death5 ();
	QCPP_DONEG();
}
void ad_bogl_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death6 ();
	QCPP_DONEG();
}
void ad_bogl_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death7 ();
	QCPP_DONEG();
}
void ad_bogl_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death8 ();
	QCPP_DONEG();
}
void ad_bogl_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death9 ();
	QCPP_DONEG();
}
void ad_bogl_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death10 ();
	QCPP_DONEG();
}
void ad_bogl_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_death11 ();
	QCPP_DONEG();
}
void ad_bogl_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_die ();
	QCPP_DONEG();
}
void ad_bogl_wakeup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_wakeup1 ();
	QCPP_DONEG();
}
void ad_bogl_wakeup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_wakeup2 ();
	QCPP_DONEG();
}
void ad_bogl_wakeup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_wakeup3 ();
	QCPP_DONEG();
}
void ad_bogl_wakeup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_wakeup4 ();
	QCPP_DONEG();
}
void ad_bogl_wakeup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_wakeup5 ();
	QCPP_DONEG();
}
void ad_bogl_wakeup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_bogl_wakeup6 ();
	QCPP_DONEG();
}
void ad_monster_boglord ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_boglord ();
	QCPP_DONEG();
}
void ad_monster_gug ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_gug ();
	QCPP_DONEG();
}
} // namespace qct
