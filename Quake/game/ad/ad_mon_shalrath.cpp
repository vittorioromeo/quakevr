// ad_mon_shalrath.cpp -- the game code of QuakeC's ad/ad_mon_shalrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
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
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int angles = 19;
constexpr int skin = 31;
constexpr int frame = 30;
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_pain_finished = 3035;
constexpr int classname = 28;
constexpr int spawnflags = 89;
constexpr int ad_enemydist = 3518;
constexpr int ad_axhitme = 3046;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int ad_idmins = 3209;
constexpr int ad_idmaxs = 3212;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_steptype = 3559;
constexpr int ad_blockudeath = 3820;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_exactskin = 3383;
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
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_shalrath.qc:27
void ad_shal_stand ()
{
	QCPP_ENTERF(12382, 2);
	// void() ad_shal_stand =[ $walk1, ad_shal_stand ] {ad_ai_stand();};
	QCPP_STATE(23.0f, G->ad_shal_stand);
	QCPP_CALL(544687, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:30
void ad_shal_walk1 ()
{
	QCPP_ENTERF(12383, 2);
	// void() ad_shal_walk1 =[ $walk2,  ad_shal_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(6);};
	QCPP_STATE(24.0f, G->ad_shal_walk2);
	QCPP_CALL(544690, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(544692, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:31
void ad_shal_walk2 ()
{
	QCPP_ENTERF(12384, 3);
	// void() ad_shal_walk2 =[ $walk3,  ad_shal_walk3 ] {ad_ai_walk(4);};
	QCPP_STATE(25.0f, G->ad_shal_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(544696, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:32
void ad_shal_walk3 ()
{
	QCPP_ENTERF(12385, 3);
	// void() ad_shal_walk3 =[ $walk4,  ad_shal_walk4 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(0);};
	QCPP_STATE(26.0f, G->ad_shal_walk4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544700, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544702, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:33
void ad_shal_walk4 ()
{
	QCPP_ENTERF(12386, 3);
	// void() ad_shal_walk4 =[ $walk5,  ad_shal_walk5 ] {ad_ai_walk(0);};
	QCPP_STATE(27.0f, G->ad_shal_walk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544706, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:34
void ad_shal_walk5 ()
{
	QCPP_ENTERF(12387, 3);
	// void() ad_shal_walk5 =[ $walk6,  ad_shal_walk6 ] {ad_ai_walk(0);};
	QCPP_STATE(28.0f, G->ad_shal_walk6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544710, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:35
void ad_shal_walk6 ()
{
	QCPP_ENTERF(12388, 3);
	// void() ad_shal_walk6 =[ $walk7,  ad_shal_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(0);};
	QCPP_STATE(29.0f, G->ad_shal_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544714, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544716, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:36
void ad_shal_walk7 ()
{
	QCPP_ENTERF(12389, 3);
	// void() ad_shal_walk7 =[ $walk8,  ad_shal_walk8 ] {ad_ai_walk(5);};
	QCPP_STATE(30.0f, G->ad_shal_walk8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544720, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:37
void ad_shal_walk8 ()
{
	QCPP_ENTERF(12390, 3);
	// void() ad_shal_walk8 =[ $walk9,  ad_shal_walk9 ] {ad_ai_walk(6);};
	QCPP_STATE(31.0f, G->ad_shal_walk9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(544724, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:38
void ad_shal_walk9 ()
{
	QCPP_ENTERF(12391, 3);
	// void() ad_shal_walk9 =[ $walk10, ad_shal_walk10 ] {ad_ai_walk(5);};
	QCPP_STATE(32.0f, G->ad_shal_walk10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544728, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:39
void ad_shal_walk10 ()
{
	QCPP_ENTERF(12392, 3);
	// void() ad_shal_walk10 =[ $walk11, ad_shal_walk11 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(0);};
	QCPP_STATE(33.0f, G->ad_shal_walk11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544732, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544734, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:40
void ad_shal_walk11 ()
{
	QCPP_ENTERF(12393, 3);
	// void() ad_shal_walk11 =[ $walk12, ad_shal_walk12 ] {ad_ai_walk(4);};
	QCPP_STATE(34.0f, G->ad_shal_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(544738, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:41
void ad_shal_walk12 ()
{
	QCPP_ENTERF(12394, 3);
	// void() ad_shal_walk12 =[ $walk1,  ad_shal_walk1 ] {ad_ai_walk(5);};
	QCPP_STATE(23.0f, G->ad_shal_walk1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544742, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:45
void ad_shal_run1 ()
{
	QCPP_ENTERF(12395, 2);
	// void() ad_shal_run1 =[ $walk2,  ad_shal_run2 ] {ad_monster_idle_sound(); ad_ai_run(6);};
	QCPP_STATE(24.0f, G->ad_shal_run2);
	QCPP_CALL(544745, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(544747, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:46
void ad_shal_run2 ()
{
	QCPP_ENTERF(12396, 3);
	// void() ad_shal_run2 =[ $walk3,  ad_shal_run3 ] {ad_ai_run(4);};
	QCPP_STATE(25.0f, G->ad_shal_run3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(544751, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:47
void ad_shal_run3 ()
{
	QCPP_ENTERF(12397, 3);
	// void() ad_shal_run3 =[ $walk4,  ad_shal_run4 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(0);};
	QCPP_STATE(26.0f, G->ad_shal_run4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544755, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544757, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:48
void ad_shal_run4 ()
{
	QCPP_ENTERF(12398, 3);
	// void() ad_shal_run4 =[ $walk5,  ad_shal_run5 ] {ad_ai_run(0);};
	QCPP_STATE(27.0f, G->ad_shal_run5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544761, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:49
void ad_shal_run5 ()
{
	QCPP_ENTERF(12399, 3);
	// void() ad_shal_run5 =[ $walk6,  ad_shal_run6 ] {ad_ai_run(0);};
	QCPP_STATE(28.0f, G->ad_shal_run6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544765, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:50
void ad_shal_run6 ()
{
	QCPP_ENTERF(12400, 3);
	// void() ad_shal_run6 =[ $walk7,  ad_shal_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(0);};
	QCPP_STATE(29.0f, G->ad_shal_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544769, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544771, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:51
void ad_shal_run7 ()
{
	QCPP_ENTERF(12401, 3);
	// void() ad_shal_run7 =[ $walk8,  ad_shal_run8 ] {ad_ai_run(5);};
	QCPP_STATE(30.0f, G->ad_shal_run8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544775, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:52
void ad_shal_run8 ()
{
	QCPP_ENTERF(12402, 3);
	// void() ad_shal_run8 =[ $walk9,  ad_shal_run9 ] {ad_ai_run(6);};
	QCPP_STATE(31.0f, G->ad_shal_run9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(544779, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:53
void ad_shal_run9 ()
{
	QCPP_ENTERF(12403, 3);
	// void() ad_shal_run9 =[ $walk10, ad_shal_run10 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(5);};
	QCPP_STATE(32.0f, G->ad_shal_run10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544783, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544785, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:54
void ad_shal_run10 ()
{
	QCPP_ENTERF(12404, 3);
	// void() ad_shal_run10 =[ $walk11, ad_shal_run11 ] {ad_ai_run(0);};
	QCPP_STATE(33.0f, G->ad_shal_run11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(544789, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:55
void ad_shal_run11 ()
{
	QCPP_ENTERF(12405, 3);
	// void() ad_shal_run11 =[ $walk12, ad_shal_run12 ] {ad_ai_run(4);};
	QCPP_STATE(34.0f, G->ad_shal_run12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(544793, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:56
void ad_shal_run12 ()
{
	QCPP_ENTERF(12406, 3);
	// void() ad_shal_run12 =[ $walk1,  ad_shal_run1 ] {ad_ai_run(5);};
	QCPP_STATE(23.0f, G->ad_shal_run1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544797, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:62
void ad_shalrath_create_attachment ()
{
	QCPP_ENTERF(12407, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 544802, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 544805, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 544808, G->VR_WZ_REACH_);
		// self.ad_attachment.alpha = 0.85;
		QSETF(E(G->self)->ad_attachment, fld::alpha, 544811, 0.850000024f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:74
void ad_shalrath_setup_attachment ()
{
	QCPP_ENTERF(12408, 3);
	float t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_attachment) ad_shalrath_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_shalrath_create_attachment();
	}
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_attachment, fld::movetype, 544822, 0.0f);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_attachment, fld::solid, 544825, 0.0f);
	// setmodel(self.ad_attachment, ad_MODEL_EMPTY);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_EMPTY);
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 544839, E(G->self)->angles);
	// self.ad_attachment.frame = self.ad_attachment.skin = 0;
	t0 = QF(E(G->self)->ad_attachment);
	QSETF(E(G->self)->ad_attachment, fld::skin, 544843, 0.0f);
	QSETF(QI(t0), fld::frame, 544845, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:94
void ad_shalrath_finish_attachment ()
{
	QCPP_ENTERF(12409, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		QSETF(E(G->self)->ad_attachment, fld::state, 544854, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:103
void ad_shalrath_remove_attachment ()
{
	QCPP_ENTERF(12410, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 544860, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 544864, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:114
void ad_ShalMissile ()
{
	QCPP_ENTERF(12411, 10);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 544869, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "shalrath/attack2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55606, "shalrath/attack2.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_SHALMISSILE + (ad_skill * ad_SPEED_SHALSKILL);
	QSETF(G->self, fld::ad_attack_speed, 544879, G->ad_CG_PROJGRENADES + (G->ad_skill * G->IID_ROCKETS_));
	// ad_Launch_HomingMissile ('0 8 20', '0 0 10', ad_CT_PROJ_SHAL, self.ad_attack_speed);
	qc::ad_Launch_HomingMissile(glm::vec3(0.0f, 8.0f, 20.0f), glm::vec3(0.0f, 0.0f, 10.0f), G->ad_CT_PROJ_SHAL, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:130
void ad_Setup_ShalHome (glm::vec3 ad_hmofs, float ad_hmframe)
{
	QCPP_ENTERF(12412, 3);
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_hmframe == 0) {
	if (ad_hmframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		QSETF(E(G->self)->ad_attachment, fld::state, 544894, G->TRUE_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 544897, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 544900, 0.0f);
		// if (self.ad_poisonous) setmodel(self.ad_attachment, ad_MODEL_PROJ_SHOMEGRN);
		if (E(G->self)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_PROJ_SHOMEGRN);
			// else setmodel(self.ad_attachment, ad_MODEL_PROJ_SHOME);
		}
		else
		{
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_PROJ_SHOME);
			// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// else if (self.ad_attachment.state == ad_STATE_OFF) return;
	}
	else if (E(E(G->self)->ad_attachment)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_hmofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_hmofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), ad_org);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 544934, E(G->self)->angles);
	// self.ad_attachment.frame = ad_hmframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 544937, ad_hmframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:166
void ad_shal_attack1 ()
{
	QCPP_ENTERF(12413, 2);
	// void() ad_shal_attack1  =[ $attack1, ad_shal_attack2 ] {ad_ai_face();
	QCPP_STATE(0.0f, G->ad_shal_attack2);
	QCPP_CALL(544941, 0, qct::ad_ai_face);
	// sound (self, ad_CHAN_WEAPON, "shalrath/attack.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55605, "shalrath/attack.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(544947, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:168
void ad_shal_attack2 ()
{
	QCPP_ENTERF(12414, 2);
	// void() ad_shal_attack2  =[ $attack2, ad_shal_attack3 ] {ad_ai_face();};
	QCPP_STATE(1.0f, G->ad_shal_attack3);
	QCPP_CALL(544950, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:169
void ad_shal_attack3 ()
{
	QCPP_ENTERF(12415, 2);
	// void() ad_shal_attack3  =[ $attack3, ad_shal_attack4 ] {ad_ai_face();};
	QCPP_STATE(2.0f, G->ad_shal_attack4);
	QCPP_CALL(544953, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:170
void ad_shal_attack4 ()
{
	QCPP_ENTERF(12416, 2);
	// void() ad_shal_attack4  =[ $attack4, ad_shal_attack5 ] {ad_ai_face();};
	QCPP_STATE(3.0f, G->ad_shal_attack5);
	QCPP_CALL(544956, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:171
void ad_shal_attack5 ()
{
	QCPP_ENTERF(12417, 2);
	// void() ad_shal_attack5  =[ $attack5, ad_shal_attack6 ] {ad_ai_face();};
	QCPP_STATE(4.0f, G->ad_shal_attack6);
	QCPP_CALL(544959, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:172
void ad_shal_attack6 ()
{
	QCPP_ENTERF(12418, 4);
	// void() ad_shal_attack6  =[ $attack6, ad_shal_attack7 ] {ad_Setup_ShalHome('-26 12 20',0);};
	QCPP_STATE(5.0f, G->ad_shal_attack7);
	QSETV(OFS_PARM0, glm::vec3(-26.0f, 12.0f, 20.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(544964, 2, qct::ad_Setup_ShalHome);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:173
void ad_shal_attack7 ()
{
	QCPP_ENTERF(12419, 4);
	// void() ad_shal_attack7  =[ $attack7, ad_shal_attack8 ] {ad_Setup_ShalHome('-18 10 30',2);};
	QCPP_STATE(6.0f, G->ad_shal_attack8);
	QSETV(OFS_PARM0, glm::vec3(-18.0f, 10.0f, 30.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(544969, 2, qct::ad_Setup_ShalHome);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:174
void ad_shal_attack8 ()
{
	QCPP_ENTERF(12420, 4);
	// void() ad_shal_attack8  =[ $attack8, ad_shal_attack9 ] {ad_Setup_ShalHome('12 8 36',7);};
	QCPP_STATE(7.0f, G->ad_shal_attack9);
	QSETV(OFS_PARM0, glm::vec3(12.0f, 8.0f, 36.0f));
	F(OFS_PARM1) = 7.0f;
	QCPP_CALL(544974, 2, qct::ad_Setup_ShalHome);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:175
void ad_shal_attack9 ()
{
	QCPP_ENTERF(12421, 2);
	// void() ad_shal_attack9  =[ $attack9, ad_shal_attack10] {ad_shalrath_finish_attachment();ad_ShalMissile();};
	QCPP_STATE(8.0f, G->ad_shal_attack10);
	QCPP_CALL(544977, 0, qct::ad_shalrath_finish_attachment);
	QCPP_CALL(544978, 0, qct::ad_ShalMissile);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:176
void ad_shal_attack10 ()
{
	QCPP_ENTERF(12422, 2);
	// void() ad_shal_attack10 =[ $attack10, ad_shal_attack11] {};
	QCPP_STATE(9.0f, G->ad_shal_attack11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:177
void ad_shal_attack11 ()
{
	QCPP_ENTERF(12423, 2);
	// void() ad_shal_attack11 =[ $attack11, ad_shal_run1    ] {};
	QCPP_STATE(10.0f, G->ad_shal_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:186
void ad_Setup_ShalrathEgg (glm::vec3 ad_eggofs, float ad_eggframe)
{
	QCPP_ENTERF(12424, 3);
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_eggframe == 0) {
	if (ad_eggframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		QSETF(E(G->self)->ad_attachment, fld::state, 544991, G->TRUE_);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// setmodel(self.ad_attachment, ad_MODEL_PROJ_SBALL);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_PROJ_SBALL);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 545004, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 545007, 0.0f);
		// self.ad_pain_finished = time + 1;
		QSETF(G->self, fld::ad_pain_finished, 545010, G->time + 1.0f);
		// sound (self, ad_CHAN_WEAPON, "shalrath/attack3.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(68787, "shalrath/attack3.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_attachment.state == ad_STATE_OFF) return;
	}
	else if (E(E(G->self)->ad_attachment)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_eggofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_eggofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), ad_org);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 545036, E(G->self)->angles);
	// self.ad_attachment.frame = ad_eggframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 545039, ad_eggframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:216
void ad_shal_minion1 ()
{
	QCPP_ENTERF(12425, 2);
	// void() ad_shal_minion1  =[ $attack1, ad_shal_minion2 ] {ad_ai_face();};
	QCPP_STATE(0.0f, G->ad_shal_minion2);
	QCPP_CALL(545043, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:217
void ad_shal_minion2 ()
{
	QCPP_ENTERF(12426, 4);
	// void() ad_shal_minion2  =[ $attack2, ad_shal_minion3 ] {ad_Setup_ShalrathEgg('2 24 18',0);};
	QCPP_STATE(1.0f, G->ad_shal_minion3);
	QSETV(OFS_PARM0, glm::vec3(2.0f, 24.0f, 18.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(545048, 2, qct::ad_Setup_ShalrathEgg);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:218
void ad_shal_minion3 ()
{
	QCPP_ENTERF(12427, 4);
	// void() ad_shal_minion3  =[ $attack3, ad_shal_minion4 ] {ad_Setup_ShalrathEgg('-8 24 18',1);};
	QCPP_STATE(2.0f, G->ad_shal_minion4);
	QSETV(OFS_PARM0, glm::vec3(-8.0f, 24.0f, 18.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(545053, 2, qct::ad_Setup_ShalrathEgg);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:219
void ad_shal_minion4 ()
{
	QCPP_ENTERF(12428, 4);
	// void() ad_shal_minion4  =[ $attack4, ad_shal_minion5 ] {ad_Setup_ShalrathEgg('-18 22 17',1);};
	QCPP_STATE(3.0f, G->ad_shal_minion5);
	QSETV(OFS_PARM0, glm::vec3(-18.0f, 22.0f, 17.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(545058, 2, qct::ad_Setup_ShalrathEgg);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:220
void ad_shal_minion5 ()
{
	QCPP_ENTERF(12429, 4);
	// void() ad_shal_minion5  =[ $attack5, ad_shal_minion6 ] {ad_Setup_ShalrathEgg('-28 18 16',2);};
	QCPP_STATE(4.0f, G->ad_shal_minion6);
	QSETV(OFS_PARM0, glm::vec3(-28.0f, 18.0f, 16.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(545063, 2, qct::ad_Setup_ShalrathEgg);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:221
void ad_shal_minion6 ()
{
	QCPP_ENTERF(12430, 4);
	// void() ad_shal_minion6  =[ $attack6, ad_shal_minion7 ] {ad_Setup_ShalrathEgg('-26 12 20',3);};
	QCPP_STATE(5.0f, G->ad_shal_minion7);
	QSETV(OFS_PARM0, glm::vec3(-26.0f, 12.0f, 20.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(545068, 2, qct::ad_Setup_ShalrathEgg);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:222
void ad_shal_minion7 ()
{
	QCPP_ENTERF(12431, 4);
	// void() ad_shal_minion7  =[ $attack7, ad_shal_minion8 ] {ad_Setup_ShalrathEgg('-18 10 30',4);};
	QCPP_STATE(6.0f, G->ad_shal_minion8);
	QSETV(OFS_PARM0, glm::vec3(-18.0f, 10.0f, 30.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(545073, 2, qct::ad_Setup_ShalrathEgg);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:223
void ad_shal_minion8 ()
{
	QCPP_ENTERF(12432, 4);
	// void() ad_shal_minion8  =[ $attack8, ad_shal_minion9 ] {ad_Setup_ShalrathEgg('12 8 36',5);};
	QCPP_STATE(7.0f, G->ad_shal_minion9);
	QSETV(OFS_PARM0, glm::vec3(12.0f, 8.0f, 36.0f));
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(545078, 2, qct::ad_Setup_ShalrathEgg);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:224
void ad_shal_minion9 ()
{
	QCPP_ENTERF(12433, 2);
	// void() ad_shal_minion9  =[ $attack9, ad_shal_minion10] {ad_shalrath_finish_attachment();ad_Create_Egg('12 8 36');};
	QCPP_STATE(8.0f, G->ad_shal_minion10);
	QCPP_CALL(545081, 0, qct::ad_shalrath_finish_attachment);
	QSETV(OFS_PARM0, glm::vec3(12.0f, 8.0f, 36.0f));
	QCPP_CALL(545083, 1, qct::ad_Create_Egg);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:225
void ad_shal_minion10 ()
{
	QCPP_ENTERF(12434, 2);
	// void() ad_shal_minion10 =[ $attack10, ad_shal_minion11] {};
	QCPP_STATE(9.0f, G->ad_shal_minion11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:226
void ad_shal_minion11 ()
{
	QCPP_ENTERF(12435, 2);
	// void() ad_shal_minion11 =[ $attack11, ad_shal_run1    ] {};
	QCPP_STATE(10.0f, G->ad_shal_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:230
void ad_shal_magic ()
{
	QCPP_ENTERF(12436, 1);
	float t0, t1;
	int ad_miniondef;
	// ad_shalrath_create_attachment();
	qc::ad_shalrath_create_attachment();
	// if (self.spawnflags & ad_MON_SHALRATH_MINIONS && !self.ad_minion_active) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(G->self)->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_shalrathminion");
		ad_miniondef = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57127, "monster_shalrathminion"));
		// if (ad_miniondef.ad_classtype == ad_CT_CACHEVORELING) ad_setup_minionsupport();
		if (E(ad_miniondef)->ad_classtype == G->ad_CT_CACHEVORELING)
		{
			qc::ad_setup_minionsupport();
			// else {
			// dprint("\b[SHALRATH]\b Cannot find minion template!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(68800, ".......... Cannot find minion template!\n"));
			// self.spawnflags = self.spawnflags - ad_MON_SHALRATH_MINIONS;
			t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 545112));
			QCPP_STOREP(QI(t1), QI(E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
			// if (self.enemy.flags & ad_FL_CLIENT) {
		}
	}
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.spawnflags & ad_MON_SHALRATH_MINIONS) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
			F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
			QSETF(G->self, fld::ad_enemydist, 545126, F(OFS_RETURN));
			// if (self.ad_minion_baseattack > 0 && self.ad_enemydist < ad_MON_RANGE_MELEE) ad_shal_attack1();
			t0 = E(G->self)->ad_minion_baseattack > 0.0f;
			if (QI(t0))
			{
				t1 = E(G->self)->ad_enemydist < G->TOOCLOSE_CHARMER_DISTANCE_;
			}
			if (t0 && t1)
			{
				qc::ad_shal_attack1();
				// else {
				goto s545150;
			}
			// if (ad_query_minionactive(self) == ad_TRUE) ad_shal_minion1();
			F(OFS_RETURN) = qc::ad_query_minionactive(G->self);
			if (F(OFS_RETURN) == G->TRUE_)
			{
				qc::ad_shal_minion1();
				// else self.think = self.ad_th_run;
				goto s545150;
			}
			QSETI(G->self, fld::think, 545144, E(G->self)->ad_th_run);
			// else ad_shal_attack1();
			goto s545150;
		}
		qc::ad_shal_attack1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_shal_attack1();
	qc::ad_shal_attack1();
	// };
s545150:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:274
void ad_shal_pain1 ()
{
	QCPP_ENTERF(12437, 2);
	// void() ad_shal_pain1 =[ $pain1, ad_shal_pain2 ] {};
	QCPP_STATE(11.0f, G->ad_shal_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:275
void ad_shal_pain2 ()
{
	QCPP_ENTERF(12438, 2);
	// void() ad_shal_pain2 =[ $pain2, ad_shal_pain3 ] {ad_shalrath_finish_attachment();};
	QCPP_STATE(12.0f, G->ad_shal_pain3);
	QCPP_CALL(545154, 0, qct::ad_shalrath_finish_attachment);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:276
void ad_shal_pain3 ()
{
	QCPP_ENTERF(12439, 2);
	// void() ad_shal_pain3 =[ $pain3, ad_shal_pain4 ] {};
	QCPP_STATE(13.0f, G->ad_shal_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:277
void ad_shal_pain4 ()
{
	QCPP_ENTERF(12440, 2);
	// void() ad_shal_pain4 =[ $pain4, ad_shal_pain5 ] {};
	QCPP_STATE(14.0f, G->ad_shal_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:278
void ad_shal_pain5 ()
{
	QCPP_ENTERF(12441, 2);
	// void() ad_shal_pain5 =[ $pain5, ad_shal_run1  ] {};
	QCPP_STATE(15.0f, G->ad_shal_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:282
void ad_shal_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(12442, 3);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// ad_shalrath_finish_attachment();
	qc::ad_shalrath_finish_attachment();
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_shal_pain1();
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			qc::ad_shal_pain1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.5;
			QSETF(G->self, fld::ad_pain_finished, 545184, G->time + 0.5f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 545186, 0.0f);
			// ad_shal_pain1();
			qc::ad_shal_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:303
void ad_shal_death1 ()
{
	QCPP_ENTERF(12443, 2);
	// void() ad_shal_death1 =[ $death1, ad_shal_death2 ] {};
	QCPP_STATE(16.0f, G->ad_shal_death2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:304
void ad_shal_death2 ()
{
	QCPP_ENTERF(12444, 2);
	// void() ad_shal_death2 =[ $death2, ad_shal_death3 ] {ad_monster_check_gib();};
	QCPP_STATE(17.0f, G->ad_shal_death3);
	QCPP_CALL(545193, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:305
void ad_shal_death3 ()
{
	QCPP_ENTERF(12445, 2);
	// void() ad_shal_death3 =[ $death3, ad_shal_death4 ] {ad_monster_check_gib();
	QCPP_STATE(18.0f, G->ad_shal_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 545197, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:307
void ad_shal_death4 ()
{
	QCPP_ENTERF(12446, 2);
	// void() ad_shal_death4 =[ $death4, ad_shal_death5 ] {};
	QCPP_STATE(19.0f, G->ad_shal_death5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:308
void ad_shal_death5 ()
{
	QCPP_ENTERF(12447, 2);
	// void() ad_shal_death5 =[ $death5, ad_shal_death6 ] {};
	QCPP_STATE(20.0f, G->ad_shal_death6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:309
void ad_shal_death6 ()
{
	QCPP_ENTERF(12448, 2);
	// void() ad_shal_death6 =[ $death6, ad_shal_death7 ] {ad_monster_death_postcheck();};
	QCPP_STATE(21.0f, G->ad_shal_death7);
	QCPP_CALL(545205, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:310
void ad_shal_death7 ()
{
	QCPP_ENTERF(12449, 2);
	// void() ad_shal_death7 =[ $death7, ad_shal_death7 ] {ad_monster_deadbody_check();};
	QCPP_STATE(22.0f, G->ad_shal_death7);
	QCPP_CALL(545208, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:314
void ad_shal_die ()
{
	QCPP_ENTERF(12450, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_shalrath_remove_attachment();
	qc::ad_shalrath_remove_attachment();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "shalrath/death.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55607, "shalrath/death.wav"), 1.0f, G->TRUE_);
		// ad_shal_death1();
		qc::ad_shal_death1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_shalrath.qc:332
void ad_monster_shalrath ()
{
	QCPP_ENTERF(12451, 1);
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
	// self.mdl = "progs/mon_shalrath.mdl"; // Extra skin
	QSETI(G->self, fld::mdl, 545230, QSTR(68589, "progs/mon_shalrath.mdl"));
	// self.ad_headmdl = "progs/h_shalrath.mdl"; // Matching new skin
	QSETI(G->self, fld::ad_headmdl, 545232, QSTR(68801, "progs/h_shalrath.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_SHAL);  // Original - progs/v_spike.mdl
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHAL);
	// precache_model (ad_MODEL_PROJ_SHOME);  // Homing missile growing 8 frames
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHOME);
	// precache_model (ad_MODEL_PROJ_SBALL);  // ball growing 8 frames
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SBALL);
	// precache_model (ad_MODEL_PROJ_SEGG);  // ball turned into egg
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SEGG);
	// precache_model (ad_MODEL_PROJ_SSHELL);  // Gibs from Egg
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SSHELL);
	// self.ad_idle_sound = "shalrath/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 545248, QSTR(55608, "shalrath/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("shalrath/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(55607, "shalrath/death.wav"));
	// self.ad_pain_sound = "shalrath/pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 545254, QSTR(55609, "shalrath/pain.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound ("shalrath/attack.wav"); // Start of attack
	QBUILTIN(qb::precache_sound, QSTR(55605, "shalrath/attack.wav"));
	// precache_sound ("shalrath/attack2.wav"); // Firing missile
	QBUILTIN(qb::precache_sound, QSTR(55606, "shalrath/attack2.wav"));
	// precache_sound ("shalrath/attack3.wav"); // Minions
	QBUILTIN(qb::precache_sound, QSTR(68787, "shalrath/attack3.wav"));
	// precache_sound ("shalrath/bounce.wav");  // Egg bounce
	QBUILTIN(qb::precache_sound, QSTR(67664, "shalrath/bounce.wav"));
	// self.ad_sight_sound = "shalrath/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 545266, QSTR(53654, "shalrath/sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 545274, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_SHALGRN); // Green voreball
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHALGRN);
		// precache_model (ad_MODEL_PROJ_SHOMEGRN); // Expanding voreball
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHOMEGRN);
	}
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 545280, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 545282, 0.0f);
	// self.ad_idmins = ad_VEC_HULL2_MIN; // -32 -32 -24, 32 32 64
	QSETV3(G->self, fld::ad_idmins, 545284, G->VEC_HULL2_MIN_);
	// self.ad_idmaxs = ad_VEC_HULL2_MAX;
	QSETV3(G->self, fld::ad_idmaxs, 545286, G->VEC_HULL2_MAX_);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 545291, G->AID_PLASMA_);
	}
	// if (self.health < 1) self.health = ad_HP_MONSHALRATH;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 545296, G->GH_HOLD_SPEED_);
	}
	// self.ad_gibhealth = -90;   // Rarely gib (explosives required)
	QSETF(G->self, fld::ad_gibhealth, 545298, -90.0f);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 545300, 0.0f);
	// self.ad_pain_flinch = 70;   // take a lot of damage before pain
	QSETF(G->self, fld::ad_pain_flinch, 545302, 70.0f);
	// self.ad_pain_longanim = ad_TRUE;  // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 545304, G->TRUE_);
	// self.ad_pain_timeout = 3;   // Really high pain tolerance
	QSETF(G->self, fld::ad_pain_timeout, 545306, 3.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT; // Light tap feet
	QSETF(G->self, fld::ad_steptype, 545308, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_blockudeath = ad_TRUE;  // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 545310, G->TRUE_);
	// self.ad_deathstring = " was exploded by a Vore\n";
	QSETI(G->self, fld::ad_deathstring, 545312, QSTR(56663, " was exploded by a Vore\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 545314, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 545316, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 545318, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 545320, 0.0f);
	// self.ad_th_checkattack = ad_ShalCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 545322, G->ad_ShalCheckAttack);
	// self.ad_th_stand = ad_shal_stand;
	QSETI(G->self, fld::ad_th_stand, 545324, G->ad_shal_stand);
	// self.ad_th_walk = ad_shal_walk1;
	QSETI(G->self, fld::ad_th_walk, 545326, G->ad_shal_walk1);
	// self.ad_th_run = ad_shal_run1;
	QSETI(G->self, fld::ad_th_run, 545328, G->ad_shal_run1);
	// self.ad_th_missile = ad_shal_magic;
	QSETI(G->self, fld::ad_th_missile, 545330, G->ad_shal_magic);
	// self.ad_th_pain = ad_shal_pain;
	QSETI(G->self, fld::ad_th_pain, 545332, G->ad_shal_pain);
	// self.ad_th_die = ad_shal_die;
	QSETI(G->self, fld::ad_th_die, 545334, G->ad_shal_die);
	// if (self.spawnflags & ad_MON_SHALRATH_MINIONS) self.ad_exactskin = 2;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_exactskin, 545340, 2.0f);
	}
	// self.ad_classtype = ad_CT_MONSHAL;
	QSETF(G->self, fld::ad_classtype, 545342, G->ad_CT_MONSHAL);
	// self.ad_classgroup = ad_CG_SPIDER;
	QSETF(G->self, fld::ad_classgroup, 545344, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 545346, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_shal_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_stand ();
	QCPP_DONEG();
}
void ad_shal_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk1 ();
	QCPP_DONEG();
}
void ad_shal_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk2 ();
	QCPP_DONEG();
}
void ad_shal_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk3 ();
	QCPP_DONEG();
}
void ad_shal_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk4 ();
	QCPP_DONEG();
}
void ad_shal_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk5 ();
	QCPP_DONEG();
}
void ad_shal_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk6 ();
	QCPP_DONEG();
}
void ad_shal_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk7 ();
	QCPP_DONEG();
}
void ad_shal_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk8 ();
	QCPP_DONEG();
}
void ad_shal_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk9 ();
	QCPP_DONEG();
}
void ad_shal_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk10 ();
	QCPP_DONEG();
}
void ad_shal_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk11 ();
	QCPP_DONEG();
}
void ad_shal_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_walk12 ();
	QCPP_DONEG();
}
void ad_shal_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run1 ();
	QCPP_DONEG();
}
void ad_shal_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run2 ();
	QCPP_DONEG();
}
void ad_shal_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run3 ();
	QCPP_DONEG();
}
void ad_shal_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run4 ();
	QCPP_DONEG();
}
void ad_shal_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run5 ();
	QCPP_DONEG();
}
void ad_shal_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run6 ();
	QCPP_DONEG();
}
void ad_shal_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run7 ();
	QCPP_DONEG();
}
void ad_shal_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run8 ();
	QCPP_DONEG();
}
void ad_shal_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run9 ();
	QCPP_DONEG();
}
void ad_shal_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run10 ();
	QCPP_DONEG();
}
void ad_shal_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run11 ();
	QCPP_DONEG();
}
void ad_shal_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_run12 ();
	QCPP_DONEG();
}
void ad_shalrath_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_shalrath_create_attachment ();
	QCPP_DONEG();
}
void ad_shalrath_setup_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_shalrath_setup_attachment ();
	QCPP_DONEG();
}
void ad_shalrath_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_shalrath_finish_attachment ();
	QCPP_DONEG();
}
void ad_shalrath_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_shalrath_remove_attachment ();
	QCPP_DONEG();
}
void ad_ShalMissile ()
{
	float *const qg = qcvm->globals;
	qc::ad_ShalMissile ();
	QCPP_DONEG();
}
void ad_Setup_ShalHome ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_ShalHome (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_shal_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack1 ();
	QCPP_DONEG();
}
void ad_shal_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack2 ();
	QCPP_DONEG();
}
void ad_shal_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack3 ();
	QCPP_DONEG();
}
void ad_shal_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack4 ();
	QCPP_DONEG();
}
void ad_shal_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack5 ();
	QCPP_DONEG();
}
void ad_shal_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack6 ();
	QCPP_DONEG();
}
void ad_shal_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack7 ();
	QCPP_DONEG();
}
void ad_shal_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack8 ();
	QCPP_DONEG();
}
void ad_shal_attack9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack9 ();
	QCPP_DONEG();
}
void ad_shal_attack10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack10 ();
	QCPP_DONEG();
}
void ad_shal_attack11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_attack11 ();
	QCPP_DONEG();
}
void ad_Setup_ShalrathEgg ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_ShalrathEgg (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_shal_minion1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion1 ();
	QCPP_DONEG();
}
void ad_shal_minion2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion2 ();
	QCPP_DONEG();
}
void ad_shal_minion3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion3 ();
	QCPP_DONEG();
}
void ad_shal_minion4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion4 ();
	QCPP_DONEG();
}
void ad_shal_minion5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion5 ();
	QCPP_DONEG();
}
void ad_shal_minion6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion6 ();
	QCPP_DONEG();
}
void ad_shal_minion7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion7 ();
	QCPP_DONEG();
}
void ad_shal_minion8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion8 ();
	QCPP_DONEG();
}
void ad_shal_minion9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion9 ();
	QCPP_DONEG();
}
void ad_shal_minion10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion10 ();
	QCPP_DONEG();
}
void ad_shal_minion11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_minion11 ();
	QCPP_DONEG();
}
void ad_shal_magic ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_magic ();
	QCPP_DONEG();
}
void ad_shal_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_pain1 ();
	QCPP_DONEG();
}
void ad_shal_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_pain2 ();
	QCPP_DONEG();
}
void ad_shal_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_pain3 ();
	QCPP_DONEG();
}
void ad_shal_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_pain4 ();
	QCPP_DONEG();
}
void ad_shal_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_pain5 ();
	QCPP_DONEG();
}
void ad_shal_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_shal_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_death1 ();
	QCPP_DONEG();
}
void ad_shal_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_death2 ();
	QCPP_DONEG();
}
void ad_shal_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_death3 ();
	QCPP_DONEG();
}
void ad_shal_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_death4 ();
	QCPP_DONEG();
}
void ad_shal_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_death5 ();
	QCPP_DONEG();
}
void ad_shal_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_death6 ();
	QCPP_DONEG();
}
void ad_shal_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_death7 ();
	QCPP_DONEG();
}
void ad_shal_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_shal_die ();
	QCPP_DONEG();
}
void ad_monster_shalrath ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_shalrath ();
	QCPP_DONEG();
}
} // namespace qct
