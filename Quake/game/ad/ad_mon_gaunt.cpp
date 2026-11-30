// ad_mon_gaunt.cpp -- the game code of QuakeC's ad/ad_mon_gaunt.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_gaunt.h"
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
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int mdl = 496;
constexpr int skin = 31;
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_pain_finished = 3035;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int ad_meleeattack = 3453;
constexpr int lefty = 471;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int spawnflags = 89;
constexpr int ad_spawnstatue = 3472;
constexpr int takedamage = 59;
constexpr int use = 43;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int flags = 76;
constexpr int ad_attack_finished = 3034;
constexpr int health = 48;
constexpr int ad_gibondeath = 3777;
constexpr int lip = 528;
constexpr int oldorigin = 13;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int ad_headmdl = 3242;
constexpr int ad_weaponglow = 3464;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_idle_soundcom = 3509;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int ad_poisonous = 3098;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_blockudeath = 3820;
constexpr int height = 536;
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
constexpr int enemy = 75;
constexpr int ad_minion_active = 3581;
constexpr int ad_bodyfadeaway = 3132;
constexpr int ad_no_liquiddmg = 3115;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int pointcontents = 36;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_gaunt.qc:50
void ad_gauntwings ()
{
	QCPP_ENTERF(15643, 6);
	// { sound(self, ad_CHAN_ITEM, "gaunt/wings1.wav", 1, ad_ATTN_IDLE); };
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69188, "gaunt/wings1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(568179, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:56
void ad_gaunt_create_attachment ()
{
	QCPP_ENTERF(15644, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 568184, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 568187, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 568190, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = self.ad_weaponglow;
		QSETI(E(G->self)->ad_attachment, fld::mdl, 568194, E(G->self)->ad_weaponglow);
		// if (self.ad_poisonous) self.ad_attachment.skin = 1;
		if (E(G->self)->ad_poisonous != 0.0f)
		{
			QSETF(E(G->self)->ad_attachment, fld::skin, 568200, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:69
void ad_gaunt_finish_attachment ()
{
	QCPP_ENTERF(15645, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		QSETF(E(G->self)->ad_attachment, fld::state, 568209, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:78
void ad_gaunt_remove_attachment ()
{
	QCPP_ENTERF(15646, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 568215, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 568219, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:87
void ad_gaunt_update_attachment (float ad_elecframe)
{
	QCPP_ENTERF(15647, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_attachment) ad_gaunt_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_gaunt_create_attachment();
	}
	// if (ad_elecframe == 0) {
	if (ad_elecframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		QSETF(E(G->self)->ad_attachment, fld::state, 568232, G->TRUE_);
		// self.ad_pain_finished = time + 1.2;  //don't go into pain whilst firing
		QSETF(G->self, fld::ad_pain_finished, 568235, G->time + 1.20000005f);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(E(G->self)->ad_attachment)->mdl));
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 568249, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 568252, 0.0f);
		// sound (self, ad_CHAN_WEAPON, "gaunt/plasma_start.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(69189, "gaunt/plasma_start.wav"), 1.0f, G->TRUE_);
	}
	// ad_ai_face();     // Turn towards enemy
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 568268, E(G->self)->angles);
	// self.ad_attachment.frame = ad_elecframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 568271, ad_elecframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:110
void ad_gaunt_idle1 ()
{
	QCPP_ENTERF(15648, 2);
	// void() ad_gaunt_idle1 = [ $hover1, ad_gaunt_idle2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(24.0f, G->ad_gaunt_idle2);
	QCPP_CALL(568275, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(568276, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:111
void ad_gaunt_idle2 ()
{
	QCPP_ENTERF(15649, 2);
	// void() ad_gaunt_idle2 = [ $hover2, ad_gaunt_idle3 ] {ad_ai_stand();};
	QCPP_STATE(25.0f, G->ad_gaunt_idle3);
	QCPP_CALL(568279, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:112
void ad_gaunt_idle3 ()
{
	QCPP_ENTERF(15650, 2);
	// void() ad_gaunt_idle3 = [ $hover3, ad_gaunt_idle4 ] {ad_ai_stand();};
	QCPP_STATE(26.0f, G->ad_gaunt_idle4);
	QCPP_CALL(568282, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:113
void ad_gaunt_idle4 ()
{
	QCPP_ENTERF(15651, 2);
	// void() ad_gaunt_idle4 = [ $hover4, ad_gaunt_idle5 ] {ad_ai_stand();};
	QCPP_STATE(27.0f, G->ad_gaunt_idle5);
	QCPP_CALL(568285, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:114
void ad_gaunt_idle5 ()
{
	QCPP_ENTERF(15652, 2);
	// void() ad_gaunt_idle5 = [ $hover5, ad_gaunt_idle6 ] {ad_gauntwings();ad_ai_stand();};
	QCPP_STATE(28.0f, G->ad_gaunt_idle6);
	QCPP_CALL(568288, 0, qct::ad_gauntwings);
	QCPP_CALL(568289, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:115
void ad_gaunt_idle6 ()
{
	QCPP_ENTERF(15653, 2);
	// void() ad_gaunt_idle6 = [ $hover6, ad_gaunt_idle7 ] {ad_ai_stand();};
	QCPP_STATE(29.0f, G->ad_gaunt_idle7);
	QCPP_CALL(568292, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:116
void ad_gaunt_idle7 ()
{
	QCPP_ENTERF(15654, 2);
	// void() ad_gaunt_idle7 = [ $hover7, ad_gaunt_idle8 ] {ad_ai_stand();};
	QCPP_STATE(30.0f, G->ad_gaunt_idle8);
	QCPP_CALL(568295, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:117
void ad_gaunt_idle8 ()
{
	QCPP_ENTERF(15655, 2);
	// void() ad_gaunt_idle8 = [ $hover8, ad_gaunt_idle9 ] {ad_ai_stand();};
	QCPP_STATE(31.0f, G->ad_gaunt_idle9);
	QCPP_CALL(568298, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:118
void ad_gaunt_idle9 ()
{
	QCPP_ENTERF(15656, 2);
	// void() ad_gaunt_idle9 = [ $hover9, ad_gaunt_idle10 ] {ad_ai_stand();};
	QCPP_STATE(32.0f, G->ad_gaunt_idle10);
	QCPP_CALL(568301, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:119
void ad_gaunt_idle10 ()
{
	QCPP_ENTERF(15657, 2);
	// void() ad_gaunt_idle10 = [ $hover10, ad_gaunt_idle11 ] {ad_ai_stand();};
	QCPP_STATE(33.0f, G->ad_gaunt_idle11);
	QCPP_CALL(568304, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:120
void ad_gaunt_idle11 ()
{
	QCPP_ENTERF(15658, 2);
	// void() ad_gaunt_idle11 = [ $hover11, ad_gaunt_idle12 ] {ad_ai_stand();};
	QCPP_STATE(34.0f, G->ad_gaunt_idle12);
	QCPP_CALL(568307, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:121
void ad_gaunt_idle12 ()
{
	QCPP_ENTERF(15659, 2);
	// void() ad_gaunt_idle12 = [ $hover12, ad_gaunt_idle13 ] {ad_ai_stand();};
	QCPP_STATE(35.0f, G->ad_gaunt_idle13);
	QCPP_CALL(568310, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:122
void ad_gaunt_idle13 ()
{
	QCPP_ENTERF(15660, 2);
	// void() ad_gaunt_idle13 = [ $hover13, ad_gaunt_idle14 ] {ad_ai_stand();};
	QCPP_STATE(36.0f, G->ad_gaunt_idle14);
	QCPP_CALL(568313, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:123
void ad_gaunt_idle14 ()
{
	QCPP_ENTERF(15661, 2);
	// void() ad_gaunt_idle14 = [ $hover14, ad_gaunt_idle15 ] {ad_ai_stand();};
	QCPP_STATE(37.0f, G->ad_gaunt_idle15);
	QCPP_CALL(568316, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:124
void ad_gaunt_idle15 ()
{
	QCPP_ENTERF(15662, 2);
	// void() ad_gaunt_idle15 = [ $hover15, ad_gaunt_idle16 ] {ad_gauntwings();ad_ai_stand();};
	QCPP_STATE(38.0f, G->ad_gaunt_idle16);
	QCPP_CALL(568319, 0, qct::ad_gauntwings);
	QCPP_CALL(568320, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:125
void ad_gaunt_idle16 ()
{
	QCPP_ENTERF(15663, 2);
	// void() ad_gaunt_idle16 = [ $hover16, ad_gaunt_idle17 ] {ad_ai_stand();};
	QCPP_STATE(39.0f, G->ad_gaunt_idle17);
	QCPP_CALL(568323, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:126
void ad_gaunt_idle17 ()
{
	QCPP_ENTERF(15664, 2);
	// void() ad_gaunt_idle17 = [ $hover17, ad_gaunt_idle18 ] {ad_ai_stand();};
	QCPP_STATE(40.0f, G->ad_gaunt_idle18);
	QCPP_CALL(568326, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:127
void ad_gaunt_idle18 ()
{
	QCPP_ENTERF(15665, 2);
	// void() ad_gaunt_idle18 = [ $hover18, ad_gaunt_idle19 ] {ad_ai_stand();};
	QCPP_STATE(41.0f, G->ad_gaunt_idle19);
	QCPP_CALL(568329, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:128
void ad_gaunt_idle19 ()
{
	QCPP_ENTERF(15666, 2);
	// void() ad_gaunt_idle19 = [ $hover19, ad_gaunt_idle20 ] {ad_ai_stand();};
	QCPP_STATE(42.0f, G->ad_gaunt_idle20);
	QCPP_CALL(568332, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:129
void ad_gaunt_idle20 ()
{
	QCPP_ENTERF(15667, 2);
	// void() ad_gaunt_idle20 = [ $hover20, ad_gaunt_idle1 ] {ad_ai_stand();};
	QCPP_STATE(43.0f, G->ad_gaunt_idle1);
	QCPP_CALL(568335, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:132
void ad_gaunt_walk1 ()
{
	QCPP_ENTERF(15668, 2);
	// void() ad_gaunt_walk1 = [ $hover1, ad_gaunt_walk2 ] {ad_monster_idle_sound();ad_ai_walk(8);};
	QCPP_STATE(24.0f, G->ad_gaunt_walk2);
	QCPP_CALL(568338, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568340, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:133
void ad_gaunt_walk2 ()
{
	QCPP_ENTERF(15669, 3);
	// void() ad_gaunt_walk2 = [ $hover2, ad_gaunt_walk3 ] {ad_ai_walk(8);};
	QCPP_STATE(25.0f, G->ad_gaunt_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568344, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:134
void ad_gaunt_walk3 ()
{
	QCPP_ENTERF(15670, 2);
	// void() ad_gaunt_walk3 = [ $hover3, ad_gaunt_walk4 ] {ad_gauntwings();ad_ai_walk(8);};
	QCPP_STATE(26.0f, G->ad_gaunt_walk4);
	QCPP_CALL(568347, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568349, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:135
void ad_gaunt_walk4 ()
{
	QCPP_ENTERF(15671, 3);
	// void() ad_gaunt_walk4 = [ $hover4, ad_gaunt_walk5 ] {ad_ai_walk(8);};
	QCPP_STATE(27.0f, G->ad_gaunt_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568353, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:136
void ad_gaunt_walk5 ()
{
	QCPP_ENTERF(15672, 3);
	// void() ad_gaunt_walk5 = [ $hover5, ad_gaunt_walk6 ] {ad_ai_walk(8);};
	QCPP_STATE(28.0f, G->ad_gaunt_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568357, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:137
void ad_gaunt_walk6 ()
{
	QCPP_ENTERF(15673, 3);
	// void() ad_gaunt_walk6 = [ $hover6, ad_gaunt_walk7 ] {ad_ai_walk(8);};
	QCPP_STATE(29.0f, G->ad_gaunt_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568361, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:138
void ad_gaunt_walk7 ()
{
	QCPP_ENTERF(15674, 3);
	// void() ad_gaunt_walk7 = [ $hover7, ad_gaunt_walk8 ] {ad_ai_walk(8);};
	QCPP_STATE(30.0f, G->ad_gaunt_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568365, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:139
void ad_gaunt_walk8 ()
{
	QCPP_ENTERF(15675, 3);
	// void() ad_gaunt_walk8 = [ $hover8, ad_gaunt_walk9 ] {ad_ai_walk(8);};
	QCPP_STATE(31.0f, G->ad_gaunt_walk9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568369, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:140
void ad_gaunt_walk9 ()
{
	QCPP_ENTERF(15676, 3);
	// void() ad_gaunt_walk9 = [ $hover9, ad_gaunt_walk10 ] {ad_ai_walk(8);};
	QCPP_STATE(32.0f, G->ad_gaunt_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568373, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:141
void ad_gaunt_walk10 ()
{
	QCPP_ENTERF(15677, 3);
	// void() ad_gaunt_walk10 = [ $hover10, ad_gaunt_walk11 ] {ad_ai_walk(8);};
	QCPP_STATE(33.0f, G->ad_gaunt_walk11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568377, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:142
void ad_gaunt_walk11 ()
{
	QCPP_ENTERF(15678, 3);
	// void() ad_gaunt_walk11 = [ $hover11, ad_gaunt_walk12 ] {ad_ai_walk(8);};
	QCPP_STATE(34.0f, G->ad_gaunt_walk12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568381, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:143
void ad_gaunt_walk12 ()
{
	QCPP_ENTERF(15679, 3);
	// void() ad_gaunt_walk12 = [ $hover12, ad_gaunt_walk13 ] {ad_ai_walk(8);};
	QCPP_STATE(35.0f, G->ad_gaunt_walk13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568385, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:144
void ad_gaunt_walk13 ()
{
	QCPP_ENTERF(15680, 3);
	// void() ad_gaunt_walk13 = [ $hover13, ad_gaunt_walk14 ] {ad_ai_walk(8);};
	QCPP_STATE(36.0f, G->ad_gaunt_walk14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568389, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:145
void ad_gaunt_walk14 ()
{
	QCPP_ENTERF(15681, 3);
	// void() ad_gaunt_walk14 = [ $hover14, ad_gaunt_walk15 ] {ad_ai_walk(8);};
	QCPP_STATE(37.0f, G->ad_gaunt_walk15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568393, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:146
void ad_gaunt_walk15 ()
{
	QCPP_ENTERF(15682, 2);
	// void() ad_gaunt_walk15 = [ $hover15, ad_gaunt_walk16 ] {ad_gauntwings();ad_ai_walk(8);};
	QCPP_STATE(38.0f, G->ad_gaunt_walk16);
	QCPP_CALL(568396, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568398, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:147
void ad_gaunt_walk16 ()
{
	QCPP_ENTERF(15683, 3);
	// void() ad_gaunt_walk16 = [ $hover16, ad_gaunt_walk17 ] {ad_ai_walk(8);};
	QCPP_STATE(39.0f, G->ad_gaunt_walk17);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568402, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:148
void ad_gaunt_walk17 ()
{
	QCPP_ENTERF(15684, 3);
	// void() ad_gaunt_walk17 = [ $hover17, ad_gaunt_walk18 ] {ad_ai_walk(8);};
	QCPP_STATE(40.0f, G->ad_gaunt_walk18);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568406, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:149
void ad_gaunt_walk18 ()
{
	QCPP_ENTERF(15685, 3);
	// void() ad_gaunt_walk18 = [ $hover18, ad_gaunt_walk19 ] {ad_ai_walk(8);};
	QCPP_STATE(41.0f, G->ad_gaunt_walk19);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568410, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:150
void ad_gaunt_walk19 ()
{
	QCPP_ENTERF(15686, 3);
	// void() ad_gaunt_walk19 = [ $hover19, ad_gaunt_walk20 ] {ad_ai_walk(8);};
	QCPP_STATE(42.0f, G->ad_gaunt_walk20);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568414, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:151
void ad_gaunt_walk20 ()
{
	QCPP_ENTERF(15687, 3);
	// void() ad_gaunt_walk20 = [ $hover20, ad_gaunt_walk1 ] {ad_ai_walk(8);};
	QCPP_STATE(43.0f, G->ad_gaunt_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568418, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:154
void ad_gaunt_run1 ()
{
	QCPP_ENTERF(15688, 2);
	float t0, t1, t2;
	// void() ad_gaunt_run1 = [ $hover1, ad_gaunt_run2 ] {ad_monster_idle_sound();
	QCPP_STATE(24.0f, G->ad_gaunt_run2);
	qc::ad_monster_idle_sound();
	// ad_gaunt_finish_attachment();
	qc::ad_gaunt_finish_attachment();
	// if (self.ad_meleeattack < time) {
	if (E(G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() + random() + random() * 4);
		t0 = G->time + 4.0f;
		t1 = qbi::random();
		t1 = t1 + qbi::random();
		t2 = qbi::random() * 4.0f;
		t0 = t0 + (t1 + t2);
		QSETF(G->self, fld::ad_meleeattack, 568435, t0);
		// self.lefty = rint(1 - self.lefty);
		F(OFS_RETURN) = qbi::rint(1.0f - E(G->self)->lefty);
		QSETF(G->self, fld::lefty, 568440, F(OFS_RETURN));
	}
	// ad_ai_run(8);
	qc::ad_ai_run(8.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:163
void ad_gaunt_run2 ()
{
	QCPP_ENTERF(15689, 3);
	// void() ad_gaunt_run2 = [ $hover2, ad_gaunt_run3 ] {ad_ai_run(8);};
	QCPP_STATE(25.0f, G->ad_gaunt_run3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568447, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:164
void ad_gaunt_run3 ()
{
	QCPP_ENTERF(15690, 3);
	// void() ad_gaunt_run3 = [ $hover3, ad_gaunt_run4 ] {ad_ai_run(8);};
	QCPP_STATE(26.0f, G->ad_gaunt_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568451, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:165
void ad_gaunt_run4 ()
{
	QCPP_ENTERF(15691, 3);
	// void() ad_gaunt_run4 = [ $hover4, ad_gaunt_run5 ] {ad_ai_run(8);};
	QCPP_STATE(27.0f, G->ad_gaunt_run5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568455, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:166
void ad_gaunt_run5 ()
{
	QCPP_ENTERF(15692, 2);
	// void() ad_gaunt_run5 = [ $hover5, ad_gaunt_run6 ] {ad_gauntwings();ad_ai_run(8);};
	QCPP_STATE(28.0f, G->ad_gaunt_run6);
	QCPP_CALL(568458, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568460, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:167
void ad_gaunt_run6 ()
{
	QCPP_ENTERF(15693, 3);
	// void() ad_gaunt_run6 = [ $hover6, ad_gaunt_run7 ] {ad_ai_run(8);};
	QCPP_STATE(29.0f, G->ad_gaunt_run7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568464, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:168
void ad_gaunt_run7 ()
{
	QCPP_ENTERF(15694, 3);
	// void() ad_gaunt_run7 = [ $hover7, ad_gaunt_run8 ] {ad_ai_run(8);};
	QCPP_STATE(30.0f, G->ad_gaunt_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568468, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:169
void ad_gaunt_run8 ()
{
	QCPP_ENTERF(15695, 3);
	// void() ad_gaunt_run8 = [ $hover8, ad_gaunt_run9 ] {ad_ai_run(8);};
	QCPP_STATE(31.0f, G->ad_gaunt_run9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568472, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:170
void ad_gaunt_run9 ()
{
	QCPP_ENTERF(15696, 3);
	// void() ad_gaunt_run9 = [ $hover9, ad_gaunt_run10 ] {ad_ai_run(8);};
	QCPP_STATE(32.0f, G->ad_gaunt_run10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568476, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:171
void ad_gaunt_run10 ()
{
	QCPP_ENTERF(15697, 3);
	// void() ad_gaunt_run10 = [ $hover10, ad_gaunt_run11 ] {ad_ai_run(8);};
	QCPP_STATE(33.0f, G->ad_gaunt_run11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568480, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:172
void ad_gaunt_run11 ()
{
	QCPP_ENTERF(15698, 3);
	// void() ad_gaunt_run11 = [ $hover11, ad_gaunt_run12 ] {ad_ai_run(8);};
	QCPP_STATE(34.0f, G->ad_gaunt_run12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568484, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:173
void ad_gaunt_run12 ()
{
	QCPP_ENTERF(15699, 3);
	// void() ad_gaunt_run12 = [ $hover12, ad_gaunt_run13 ] {ad_ai_run(8);};
	QCPP_STATE(35.0f, G->ad_gaunt_run13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568488, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:174
void ad_gaunt_run13 ()
{
	QCPP_ENTERF(15700, 3);
	// void() ad_gaunt_run13 = [ $hover13, ad_gaunt_run14 ] {ad_ai_run(8);};
	QCPP_STATE(36.0f, G->ad_gaunt_run14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568492, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:175
void ad_gaunt_run14 ()
{
	QCPP_ENTERF(15701, 3);
	// void() ad_gaunt_run14 = [ $hover14, ad_gaunt_run15 ] {ad_ai_run(8);};
	QCPP_STATE(37.0f, G->ad_gaunt_run15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568496, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:176
void ad_gaunt_run15 ()
{
	QCPP_ENTERF(15702, 2);
	// void() ad_gaunt_run15 = [ $hover15, ad_gaunt_run16 ] {ad_gauntwings();ad_ai_run(8);};
	QCPP_STATE(38.0f, G->ad_gaunt_run16);
	QCPP_CALL(568499, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568501, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:177
void ad_gaunt_run16 ()
{
	QCPP_ENTERF(15703, 3);
	// void() ad_gaunt_run16 = [ $hover16, ad_gaunt_run17 ] {ad_ai_run(8);};
	QCPP_STATE(39.0f, G->ad_gaunt_run17);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568505, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:178
void ad_gaunt_run17 ()
{
	QCPP_ENTERF(15704, 3);
	// void() ad_gaunt_run17 = [ $hover17, ad_gaunt_run18 ] {ad_ai_run(8);};
	QCPP_STATE(40.0f, G->ad_gaunt_run18);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568509, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:179
void ad_gaunt_run18 ()
{
	QCPP_ENTERF(15705, 3);
	// void() ad_gaunt_run18 = [ $hover18, ad_gaunt_run19 ] {ad_ai_run(8);};
	QCPP_STATE(41.0f, G->ad_gaunt_run19);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568513, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:180
void ad_gaunt_run19 ()
{
	QCPP_ENTERF(15706, 3);
	// void() ad_gaunt_run19 = [ $hover19, ad_gaunt_run20 ] {ad_ai_run(8);};
	QCPP_STATE(42.0f, G->ad_gaunt_run20);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568517, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:181
void ad_gaunt_run20 ()
{
	QCPP_ENTERF(15707, 3);
	// void() ad_gaunt_run20 = [ $hover20, ad_gaunt_run1 ] {ad_ai_run(8);};
	QCPP_STATE(43.0f, G->ad_gaunt_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568521, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:188
void ad_gaunt_plasma ()
{
	QCPP_ENTERF(15708, 3);
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_gaunt_plasma, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_gaunt_plasma, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 568531, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "gaunt/plasma_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69190, "gaunt/plasma_fire.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_dir = normalize(ad_SUB_orgEnemyTarget() - self.origin);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dir = qbi::normalize(QV(OFS_RETURN) - E(G->self)->origin);
	// self.ad_attack_speed = ad_SPEED_GAUNTBOLT + (ad_skill * ad_SPEED_GAUNTSKILL);
	QSETF(G->self, fld::ad_attack_speed, 568552, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONGAUNT, self.ad_attack_speed);
	qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_MONGAUNT, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:205
void ad_gaunt_fire1 ()
{
	QCPP_ENTERF(15709, 3);
	// void() ad_gaunt_fire1 = [ $attack1, ad_gaunt_fire2 ] {ad_gaunt_update_attachment(0);};
	QCPP_STATE(44.0f, G->ad_gaunt_fire2);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(568562, 1, qct::ad_gaunt_update_attachment);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:206
void ad_gaunt_fire2 ()
{
	QCPP_ENTERF(15710, 3);
	// void() ad_gaunt_fire2 = [ $attack2, ad_gaunt_fire3 ] {ad_gaunt_update_attachment(1);};
	QCPP_STATE(45.0f, G->ad_gaunt_fire3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(568566, 1, qct::ad_gaunt_update_attachment);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:207
void ad_gaunt_fire3 ()
{
	QCPP_ENTERF(15711, 3);
	// void() ad_gaunt_fire3 = [ $attack3, ad_gaunt_fire4 ] {ad_gaunt_update_attachment(2);};
	QCPP_STATE(46.0f, G->ad_gaunt_fire4);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(568570, 1, qct::ad_gaunt_update_attachment);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:208
void ad_gaunt_fire4 ()
{
	QCPP_ENTERF(15712, 3);
	// void() ad_gaunt_fire4 = [ $attack4, ad_gaunt_fire5 ] {ad_gaunt_update_attachment(3);};
	QCPP_STATE(47.0f, G->ad_gaunt_fire5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(568574, 1, qct::ad_gaunt_update_attachment);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:209
void ad_gaunt_fire5 ()
{
	QCPP_ENTERF(15713, 3);
	// void() ad_gaunt_fire5 = [ $attack5, ad_gaunt_fire6 ] {ad_gaunt_update_attachment(4);ad_gauntwings();};
	QCPP_STATE(48.0f, G->ad_gaunt_fire6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568578, 1, qct::ad_gaunt_update_attachment);
	QCPP_CALL(568579, 0, qct::ad_gauntwings);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:210
void ad_gaunt_fire6 ()
{
	QCPP_ENTERF(15714, 3);
	// void() ad_gaunt_fire6 = [ $attack6, ad_gaunt_fire7 ] {ad_gaunt_update_attachment(5);ad_gaunt_plasma();};
	QCPP_STATE(49.0f, G->ad_gaunt_fire7);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(568583, 1, qct::ad_gaunt_update_attachment);
	QCPP_CALL(568584, 0, qct::ad_gaunt_plasma);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:211
void ad_gaunt_fire7 ()
{
	QCPP_ENTERF(15715, 3);
	// void() ad_gaunt_fire7 = [ $attack7, ad_gaunt_fire8 ] {ad_gaunt_update_attachment(6);};
	QCPP_STATE(50.0f, G->ad_gaunt_fire8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(568588, 1, qct::ad_gaunt_update_attachment);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:212
void ad_gaunt_fire8 ()
{
	QCPP_ENTERF(15716, 3);
	// void() ad_gaunt_fire8 = [ $attack8, ad_gaunt_fire9 ] {ad_gaunt_update_attachment(7);ad_gaunt_plasma();};
	QCPP_STATE(51.0f, G->ad_gaunt_fire9);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(568592, 1, qct::ad_gaunt_update_attachment);
	QCPP_CALL(568593, 0, qct::ad_gaunt_plasma);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:213
void ad_gaunt_fire9 ()
{
	QCPP_ENTERF(15717, 3);
	// void() ad_gaunt_fire9 = [ $attack9, ad_gaunt_fire10 ] {ad_gaunt_update_attachment(8);};
	QCPP_STATE(52.0f, G->ad_gaunt_fire10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(568597, 1, qct::ad_gaunt_update_attachment);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:214
void ad_gaunt_fire10 ()
{
	QCPP_ENTERF(15718, 2);
	// void() ad_gaunt_fire10 = [ $attack10, ad_gaunt_fire11 ] {ad_ai_face();
	QCPP_STATE(53.0f, G->ad_gaunt_fire11);
	qc::ad_ai_face();
	// if (ad_skill > ad_SKILL_NORMAL) ad_gaunt_plasma();
	if (G->ad_skill > G->TRUE_)
	{
		qc::ad_gaunt_plasma();
	}
	// ad_gaunt_finish_attachment();};
	qc::ad_gaunt_finish_attachment();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:217
void ad_gaunt_fire11 ()
{
	QCPP_ENTERF(15719, 2);
	// void() ad_gaunt_fire11 = [ $attack11, ad_gaunt_fire12 ] {};
	QCPP_STATE(54.0f, G->ad_gaunt_fire12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:218
void ad_gaunt_fire12 ()
{
	QCPP_ENTERF(15720, 2);
	// void() ad_gaunt_fire12 = [ $attack12, ad_gaunt_fire13 ] {};
	QCPP_STATE(55.0f, G->ad_gaunt_fire13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:219
void ad_gaunt_fire13 ()
{
	QCPP_ENTERF(15721, 2);
	// void() ad_gaunt_fire13 = [ $attack13, ad_gaunt_fire14 ] {};
	QCPP_STATE(56.0f, G->ad_gaunt_fire14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:220
void ad_gaunt_fire14 ()
{
	QCPP_ENTERF(15722, 2);
	// void() ad_gaunt_fire14 = [ $attack14, ad_gaunt_fire15 ] {};
	QCPP_STATE(57.0f, G->ad_gaunt_fire15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:221
void ad_gaunt_fire15 ()
{
	QCPP_ENTERF(15723, 2);
	// void() ad_gaunt_fire15 = [ $attack15, ad_gaunt_fire16 ] {ad_gauntwings();};
	QCPP_STATE(58.0f, G->ad_gaunt_fire16);
	QCPP_CALL(568615, 0, qct::ad_gauntwings);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:222
void ad_gaunt_fire16 ()
{
	QCPP_ENTERF(15724, 2);
	// void() ad_gaunt_fire16 = [ $attack16, ad_gaunt_fire17 ] {};
	QCPP_STATE(59.0f, G->ad_gaunt_fire17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:223
void ad_gaunt_fire17 ()
{
	QCPP_ENTERF(15725, 2);
	// void() ad_gaunt_fire17 = [ $attack17, ad_gaunt_fire18 ] {};
	QCPP_STATE(60.0f, G->ad_gaunt_fire18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:224
void ad_gaunt_fire18 ()
{
	QCPP_ENTERF(15726, 2);
	// void() ad_gaunt_fire18 = [ $attack18, ad_gaunt_fire19 ] {ad_ai_face();};
	QCPP_STATE(61.0f, G->ad_gaunt_fire19);
	QCPP_CALL(568622, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:225
void ad_gaunt_fire19 ()
{
	QCPP_ENTERF(15727, 2);
	// void() ad_gaunt_fire19 = [ $attack19, ad_gaunt_fire20 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_gaunt_fire20);
	QCPP_CALL(568625, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:226
void ad_gaunt_fire20 ()
{
	QCPP_ENTERF(15728, 2);
	// void() ad_gaunt_fire20 = [ $attack20, ad_gaunt_run1 ] {};
	QCPP_STATE(63.0f, G->ad_gaunt_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:231
void ad_gaunt_perch1 ()
{
	QCPP_ENTERF(15729, 2);
	// void() ad_gaunt_perch1 = [ $perch1, ad_gaunt_perch2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_gaunt_perch2);
	QCPP_CALL(568630, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(568631, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:232
void ad_gaunt_perch2 ()
{
	QCPP_ENTERF(15730, 2);
	// void() ad_gaunt_perch2 = [ $perch2, ad_gaunt_perch3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_gaunt_perch3);
	QCPP_CALL(568634, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:233
void ad_gaunt_perch3 ()
{
	QCPP_ENTERF(15731, 2);
	// void() ad_gaunt_perch3 = [ $perch3, ad_gaunt_perch4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_gaunt_perch4);
	QCPP_CALL(568637, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:234
void ad_gaunt_perch4 ()
{
	QCPP_ENTERF(15732, 2);
	// void() ad_gaunt_perch4 = [ $perch4, ad_gaunt_perch5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_gaunt_perch5);
	QCPP_CALL(568640, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:235
void ad_gaunt_perch5 ()
{
	QCPP_ENTERF(15733, 2);
	// void() ad_gaunt_perch5 = [ $perch5, ad_gaunt_perch6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_gaunt_perch6);
	QCPP_CALL(568643, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:236
void ad_gaunt_perch6 ()
{
	QCPP_ENTERF(15734, 2);
	// void() ad_gaunt_perch6 = [ $perch6, ad_gaunt_perch7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_gaunt_perch7);
	QCPP_CALL(568646, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:237
void ad_gaunt_perch7 ()
{
	QCPP_ENTERF(15735, 2);
	// void() ad_gaunt_perch7 = [ $perch7, ad_gaunt_perch8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_gaunt_perch8);
	QCPP_CALL(568649, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:238
void ad_gaunt_perch8 ()
{
	QCPP_ENTERF(15736, 2);
	// void() ad_gaunt_perch8 = [ $perch8, ad_gaunt_perch9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_gaunt_perch9);
	QCPP_CALL(568652, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:239
void ad_gaunt_perch9 ()
{
	QCPP_ENTERF(15737, 2);
	// void() ad_gaunt_perch9 = [ $perch9, ad_gaunt_perch10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_gaunt_perch10);
	QCPP_CALL(568655, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:240
void ad_gaunt_perch10 ()
{
	QCPP_ENTERF(15738, 2);
	// void() ad_gaunt_perch10 = [ $perch10, ad_gaunt_perch11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_gaunt_perch11);
	QCPP_CALL(568658, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:241
void ad_gaunt_perch11 ()
{
	QCPP_ENTERF(15739, 2);
	// void() ad_gaunt_perch11 = [ $perch11, ad_gaunt_perch12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_gaunt_perch12);
	QCPP_CALL(568661, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:242
void ad_gaunt_perch12 ()
{
	QCPP_ENTERF(15740, 2);
	// void() ad_gaunt_perch12 = [ $perch12, ad_gaunt_perch13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_gaunt_perch13);
	QCPP_CALL(568664, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:243
void ad_gaunt_perch13 ()
{
	QCPP_ENTERF(15741, 2);
	// void() ad_gaunt_perch13 = [ $perch13, ad_gaunt_perch14 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_gaunt_perch14);
	QCPP_CALL(568667, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:244
void ad_gaunt_perch14 ()
{
	QCPP_ENTERF(15742, 2);
	// void() ad_gaunt_perch14 = [ $perch14, ad_gaunt_perch15 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_gaunt_perch15);
	QCPP_CALL(568670, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:245
void ad_gaunt_perch15 ()
{
	QCPP_ENTERF(15743, 2);
	// void() ad_gaunt_perch15 = [ $perch15, ad_gaunt_perch16 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_gaunt_perch16);
	QCPP_CALL(568673, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:246
void ad_gaunt_perch16 ()
{
	QCPP_ENTERF(15744, 2);
	// void() ad_gaunt_perch16 = [ $perch16, ad_gaunt_perch1 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_gaunt_perch1);
	QCPP_CALL(568676, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:250
void ad_gaunt_wakeup1 ()
{
	QCPP_ENTERF(15745, 2);
	// void() ad_gaunt_wakeup1 = [ $launch1, ad_gaunt_wakeup2 ] {ad_monster_sightsound();};
	QCPP_STATE(16.0f, G->ad_gaunt_wakeup2);
	QCPP_CALL(568679, 0, qct::ad_monster_sightsound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:251
void ad_gaunt_wakeup2 ()
{
	QCPP_ENTERF(15746, 3);
	// void() ad_gaunt_wakeup2 = [ $launch2, ad_gaunt_wakeup3 ] {ad_ai_forward(4);};
	QCPP_STATE(17.0f, G->ad_gaunt_wakeup3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568683, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:252
void ad_gaunt_wakeup3 ()
{
	QCPP_ENTERF(15747, 3);
	// void() ad_gaunt_wakeup3 = [ $launch3, ad_gaunt_wakeup4 ] {ad_ai_forward(4);};
	QCPP_STATE(18.0f, G->ad_gaunt_wakeup4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568687, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:253
void ad_gaunt_wakeup4 ()
{
	QCPP_ENTERF(15748, 3);
	// void() ad_gaunt_wakeup4 = [ $launch4, ad_gaunt_wakeup5 ] {ad_ai_forward(4);};
	QCPP_STATE(19.0f, G->ad_gaunt_wakeup5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568691, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:254
void ad_gaunt_wakeup5 ()
{
	QCPP_ENTERF(15749, 3);
	// void() ad_gaunt_wakeup5 = [ $launch5, ad_gaunt_wakeup6 ] {ad_ai_forward(4);};
	QCPP_STATE(20.0f, G->ad_gaunt_wakeup6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568695, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:255
void ad_gaunt_wakeup6 ()
{
	QCPP_ENTERF(15750, 2);
	// void() ad_gaunt_wakeup6 = [ $launch6, ad_gaunt_wakeup7 ] {ad_gauntwings();ad_ai_forward(4);};
	QCPP_STATE(21.0f, G->ad_gaunt_wakeup7);
	QCPP_CALL(568698, 0, qct::ad_gauntwings);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568700, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:256
void ad_gaunt_wakeup7 ()
{
	QCPP_ENTERF(15751, 3);
	// void() ad_gaunt_wakeup7 = [ $launch7, ad_gaunt_wakeup8 ] {ad_ai_forward(4);};
	QCPP_STATE(22.0f, G->ad_gaunt_wakeup8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(568704, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:257
void ad_gaunt_wakeup8 ()
{
	QCPP_ENTERF(15752, 3);
	// void() ad_gaunt_wakeup8 = [ $launch8, ad_gaunt_run1 ] {
	QCPP_STATE(23.0f, G->ad_gaunt_run1);
	// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and warn other monsters
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(568708, 1, qct::ad_FoundHuntTarget);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:263
void ad_gaunt_wakeup ()
{
	QCPP_ENTERF(15753, 3);
	float t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_GAUNT_PERCH);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::spawnflags, 568718, t0);
	// self.ad_spawnstatue = ad_FALSE;  // No longer stationary
	QSETF(G->self, fld::ad_spawnstatue, 568720, 0.0f);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	QSETF(G->self, fld::takedamage, 568722, G->VR_ATT_DAGGER_);
	// self.use = ad_SUB_Null;    // no re-trigger
	QSETI(G->self, fld::use, 568724, G->ad_SUB_Null);
	// self.ad_th_stand = ad_gaunt_idle1;
	QSETI(G->self, fld::ad_th_stand, 568726, G->ad_gaunt_idle1);
	// self.ad_th_walk = ad_gaunt_walk1;
	QSETI(G->self, fld::ad_th_walk, 568728, G->ad_gaunt_walk1);
	// self.ad_th_run = ad_gaunt_run1;
	QSETI(G->self, fld::ad_th_run, 568730, G->ad_gaunt_run1);
	// self.ad_th_missile = ad_gaunt_fire1;
	QSETI(G->self, fld::ad_th_missile, 568732, G->ad_gaunt_fire1);
	// self.flags = self.flags | ad_FL_FLY;
	QSETF(G->self, fld::flags, 568736, (float)((int)E(G->self)->flags | (int)G->TRUE_));
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 568738, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_pain_finished = time + 1.5;  // No pain
	QSETF(G->self, fld::ad_pain_finished, 568741, G->time + 1.5f);
	// self.ad_attack_finished = 1.5 + random(); // No skill adjustment
	t0 = 1.5f + qbi::random();
	QSETF(G->self, fld::ad_attack_finished, 568745, t0);
	// ad_gaunt_wakeup1();
	qc::ad_gaunt_wakeup1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:291
void ad_gaunt_minwake ()
{
	QCPP_ENTERF(15754, 3);
	// void() ad_gaunt_minwake =[ $hover1, ad_gaunt_run1 ] {
	QCPP_STATE(24.0f, G->ad_gaunt_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		QSETF(G->self, fld::health, 568755, E(G->self)->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed(G->self, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_monster_sightsound();
	qc::ad_monster_sightsound();
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_gaunt_idle1;
	QSETI(G->self, fld::ad_th_stand, 568764, G->ad_gaunt_idle1);
	// self.ad_th_walk = ad_gaunt_walk1;
	QSETI(G->self, fld::ad_th_walk, 568766, G->ad_gaunt_walk1);
	// self.ad_th_run = ad_gaunt_run1;
	QSETI(G->self, fld::ad_th_run, 568768, G->ad_gaunt_run1);
	// self.ad_th_missile = ad_gaunt_fire1;
	QSETI(G->self, fld::ad_th_missile, 568770, G->ad_gaunt_fire1);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:314
void ad_gaunt_painA1 ()
{
	QCPP_ENTERF(15755, 2);
	// void()  ad_gaunt_painA1 =[ $painA1, ad_gaunt_painA2 ] {};
	QCPP_STATE(82.0f, G->ad_gaunt_painA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:315
void ad_gaunt_painA2 ()
{
	QCPP_ENTERF(15756, 2);
	// void()  ad_gaunt_painA2 =[ $painA2, ad_gaunt_painA3 ] {};
	QCPP_STATE(83.0f, G->ad_gaunt_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:316
void ad_gaunt_painA3 ()
{
	QCPP_ENTERF(15757, 2);
	// void()  ad_gaunt_painA3 =[ $painA3, ad_gaunt_painA4 ] {};
	QCPP_STATE(84.0f, G->ad_gaunt_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:317
void ad_gaunt_painA4 ()
{
	QCPP_ENTERF(15758, 2);
	// void()  ad_gaunt_painA4 =[ $painA4, ad_gaunt_painA5 ] {};
	QCPP_STATE(85.0f, G->ad_gaunt_painA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:318
void ad_gaunt_painA5 ()
{
	QCPP_ENTERF(15759, 2);
	// void()  ad_gaunt_painA5 =[ $painA5, ad_gaunt_painA6 ] {};
	QCPP_STATE(86.0f, G->ad_gaunt_painA6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:319
void ad_gaunt_painA6 ()
{
	QCPP_ENTERF(15760, 2);
	// void()  ad_gaunt_painA6 =[ $painA6, ad_gaunt_run1 ] {};
	QCPP_STATE(87.0f, G->ad_gaunt_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:322
void ad_gaunt_painB1 ()
{
	QCPP_ENTERF(15761, 2);
	// void()  ad_gaunt_painB1 =[ $painB1, ad_gaunt_painB2 ] {};
	QCPP_STATE(88.0f, G->ad_gaunt_painB2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:323
void ad_gaunt_painB2 ()
{
	QCPP_ENTERF(15762, 2);
	// void()  ad_gaunt_painB2 =[ $painB2, ad_gaunt_painB3 ] {};
	QCPP_STATE(89.0f, G->ad_gaunt_painB3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:324
void ad_gaunt_painB3 ()
{
	QCPP_ENTERF(15763, 2);
	// void()  ad_gaunt_painB3 =[ $painB3, ad_gaunt_painB4 ] {};
	QCPP_STATE(90.0f, G->ad_gaunt_painB4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:325
void ad_gaunt_painB4 ()
{
	QCPP_ENTERF(15764, 2);
	// void()  ad_gaunt_painB4 =[ $painB4, ad_gaunt_painB5 ] {};
	QCPP_STATE(91.0f, G->ad_gaunt_painB5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:326
void ad_gaunt_painB5 ()
{
	QCPP_ENTERF(15765, 2);
	// void()  ad_gaunt_painB5 =[ $painB5, ad_gaunt_run1 ] {};
	QCPP_STATE(92.0f, G->ad_gaunt_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:330
void ad_gaunt_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(15766, 4);
	// if (self.spawnflags & ad_MON_GARGOYLE_PERCH) ad_gaunt_wakeup();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_gaunt_wakeup();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_attachment) ad_gaunt_finish_attachment();
	if (E(G->self)->ad_attachment)
	{
		qc::ad_gaunt_finish_attachment();
	}
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 1.0f || E(G->self)->ad_pain_check == 2.0f)
		{
			// if (self.lip < 0.4) ad_gaunt_painB1(); // Long
			if (E(G->self)->lip < 0.400000006f)
			{
				qc::ad_gaunt_painB1();
				// };
				QCPP_LEAVE(); return;
			}
			// else ad_gaunt_painA1();    // Short
			qc::ad_gaunt_painA1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:352
void ad_gaunt_deathA1 ()
{
	QCPP_ENTERF(15767, 2);
	// void() ad_gaunt_deathA1 = [ $deathA1, ad_gaunt_deathA2 ] {};
	QCPP_STATE(93.0f, G->ad_gaunt_deathA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:353
void ad_gaunt_deathA2 ()
{
	QCPP_ENTERF(15768, 2);
	// void() ad_gaunt_deathA2 = [ $deathA2, ad_gaunt_deathA3 ] {ad_monster_check_gib();};
	QCPP_STATE(94.0f, G->ad_gaunt_deathA3);
	QCPP_CALL(568833, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:354
void ad_gaunt_deathA3 ()
{
	QCPP_ENTERF(15769, 2);
	// void() ad_gaunt_deathA3 = [ $deathA3, ad_gaunt_deathA4 ] {ad_monster_check_gib();
	QCPP_STATE(95.0f, G->ad_gaunt_deathA4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 568837, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:356
void ad_gaunt_deathA4 ()
{
	QCPP_ENTERF(15770, 2);
	// void() ad_gaunt_deathA4 = [ $deathA4, ad_gaunt_deathA5 ] {};
	QCPP_STATE(96.0f, G->ad_gaunt_deathA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:357
void ad_gaunt_deathA5 ()
{
	QCPP_ENTERF(15771, 2);
	// void() ad_gaunt_deathA5 = [ $deathA5, ad_gaunt_deathA6 ] {};
	QCPP_STATE(97.0f, G->ad_gaunt_deathA6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:358
void ad_gaunt_deathA6 ()
{
	QCPP_ENTERF(15772, 2);
	// void() ad_gaunt_deathA6 = [ $deathA6, ad_gaunt_deathA7 ] {};
	QCPP_STATE(98.0f, G->ad_gaunt_deathA7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:359
void ad_gaunt_deathA7 ()
{
	QCPP_ENTERF(15773, 2);
	// void() ad_gaunt_deathA7 = [ $deathA7, ad_gaunt_deathA8 ] {ad_monster_death_postcheck();};
	QCPP_STATE(99.0f, G->ad_gaunt_deathA8);
	QCPP_CALL(568847, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:360
void ad_gaunt_deathA8 ()
{
	QCPP_ENTERF(15774, 2);
	// void() ad_gaunt_deathA8 = [ $deathA8, ad_gaunt_deathA8 ] {ad_monster_deadbody_check();};
	QCPP_STATE(100.0f, G->ad_gaunt_deathA8);
	QCPP_CALL(568850, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:363
void ad_gaunt_deathB1 ()
{
	QCPP_ENTERF(15775, 2);
	// void() ad_gaunt_deathB1 = [ $deathB1, ad_gaunt_deathB2 ] {};
	QCPP_STATE(101.0f, G->ad_gaunt_deathB2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:364
void ad_gaunt_deathB2 ()
{
	QCPP_ENTERF(15776, 2);
	// void() ad_gaunt_deathB2 = [ $deathB2, ad_gaunt_deathB3 ] {ad_monster_check_gib();};
	QCPP_STATE(102.0f, G->ad_gaunt_deathB3);
	QCPP_CALL(568855, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:365
void ad_gaunt_deathB3 ()
{
	QCPP_ENTERF(15777, 2);
	// void() ad_gaunt_deathB3 = [ $deathB3, ad_gaunt_deathB4 ] {ad_monster_check_gib();
	QCPP_STATE(103.0f, G->ad_gaunt_deathB4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 568859, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:367
void ad_gaunt_deathB4 ()
{
	QCPP_ENTERF(15778, 2);
	// void() ad_gaunt_deathB4 = [ $deathB4, ad_gaunt_deathB5 ] {};
	QCPP_STATE(104.0f, G->ad_gaunt_deathB5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:368
void ad_gaunt_deathB5 ()
{
	QCPP_ENTERF(15779, 2);
	// void() ad_gaunt_deathB5 = [ $deathB5, ad_gaunt_deathB6 ] {};
	QCPP_STATE(105.0f, G->ad_gaunt_deathB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:369
void ad_gaunt_deathB6 ()
{
	QCPP_ENTERF(15780, 2);
	// void() ad_gaunt_deathB6 = [ $deathB6, ad_gaunt_deathB7 ] {};
	QCPP_STATE(106.0f, G->ad_gaunt_deathB7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:370
void ad_gaunt_deathB7 ()
{
	QCPP_ENTERF(15781, 2);
	// void() ad_gaunt_deathB7 = [ $deathB7, ad_gaunt_deathB8 ] {ad_monster_death_postcheck();};
	QCPP_STATE(107.0f, G->ad_gaunt_deathB8);
	QCPP_CALL(568869, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:371
void ad_gaunt_deathB8 ()
{
	QCPP_ENTERF(15782, 2);
	// void() ad_gaunt_deathB8 = [ $deathB8, ad_gaunt_deathB8 ] {ad_monster_deadbody_check();};
	QCPP_STATE(108.0f, G->ad_gaunt_deathB8);
	QCPP_CALL(568872, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:375
void ad_gaunt_die ()
{
	QCPP_ENTERF(15783, 4);
	float t0;
	glm::vec3 v0;
	// if (self.spawnflags & ad_MON_GAUNT_PERCH) self.ad_gibondeath = ad_TRUE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_gibondeath, 568878, G->TRUE_);
	}
	// sound (self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// if (self.ad_attachment.state == ad_STATE_ON) {
		if (E(E(G->self)->ad_attachment)->state == G->TRUE_)
		{
			// self.ad_gibondeath = ad_TRUE;
			QSETF(G->self, fld::ad_gibondeath, 568892, G->TRUE_);
			// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 150.0f);
			// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 150.0f);
			// if (self.ad_poisonous) self.lip = ad_PARTICLE_BURST_GREEN;
			if (E(G->self)->ad_poisonous != 0.0f)
			{
				QSETF(G->self, fld::lip, 568907, G->VR_ATT_DAGGER_);
				// else self.lip = ad_PARTICLE_BURST_BLUE;
			}
			else
			{
				QSETF(G->self, fld::lip, 568910, G->FL_CLIENT_);
				// ad_particle_explode(self.origin-'0 0 16', 50+random()*50, 2, self.lip, ad_PARTICLE_BURST_UPWARD);
			}
			v0 = E(G->self)->origin - glm::vec3(0.0f, 0.0f, 16.0f);
			t0 = qbi::random() * 50.0f;
			qc::ad_particle_explode(v0, 50.0f + t0, 2.0f, E(G->self)->lip, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
			// makevectors(self.angles);
			QBUILTIN(qb::makevectors, E(G->self)->angles);
			// self.oldorigin = self.origin + v_forward*8;
			QSETV3(G->self, fld::oldorigin, 568928, E(G->self)->origin + (G->v_forward * 8.0f));
			// if (self.ad_poisonous) self.lip = ad_EXPLODE_POISON_BIG;
			if (E(G->self)->ad_poisonous != 0.0f)
			{
				QSETF(G->self, fld::lip, 568933, G->SVC_TEMPENTITY_);
				// else self.lip = ad_EXPLODE_PLASMA_BIG;
			}
			else
			{
				QSETF(G->self, fld::lip, 568936, G->IID_HORN_OF_CONJURING_);
				// ad_SpawnExplosion(self.lip, self.oldorigin, ad_SOUND_REXP3);
			}
			qc::ad_SpawnExplosion(E(G->self)->lip, E(G->self)->oldorigin, G->ad_SOUND_REXP3);
		}
		// ad_gaunt_remove_attachment();
		qc::ad_gaunt_remove_attachment();
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// self.flags = ad_FL_MONSTER;    // reset all flag conditions
		QSETF(G->self, fld::flags, 568952, G->FL_MONSTER_);
		// self.movetype = ad_MOVETYPE_TOSS;   // Affected by gravity
		QSETF(G->self, fld::movetype, 568954, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_x, 568959, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_y, 568964, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random();
		QSETF(G->self, fld::velocity_z, 568969, 100.0f + t0);
		// if (random() < 0.5) ad_gaunt_deathA1();
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_gaunt_deathA1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_gaunt_deathB1();
		qc::ad_gaunt_deathB1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:423
void ad_monster_gaunt ()
{
	QCPP_ENTERF(15784, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_gaunt.mdl";
	QSETI(G->self, fld::mdl, 568982, QSTR(69191, "progs/mon_gaunt.mdl"));
	// self.ad_headmdl = "progs/h_gaunt.mdl";
	QSETI(G->self, fld::ad_headmdl, 568984, QSTR(69192, "progs/h_gaunt.mdl"));
	// self.ad_weaponglow = "progs/mon_gaunt_elec.mdl";
	QSETI(G->self, fld::ad_weaponglow, 568986, QSTR(69193, "progs/mon_gaunt_elec.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_weaponglow);  // Lightning effect (2 colour)
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_weaponglow));
	// precache_model (ad_MODEL_PROJ_GAPLASMA); // Plasma spike/bolt
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GAPLASMA);
	// self.ad_idle_sound = "gaunt/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 568996, QSTR(69194, "gaunt/idle1.wav"));
	// self.ad_idle_sound2 = "gaunt/idle3.wav";
	QSETI(G->self, fld::ad_idle_sound2, 568998, QSTR(69195, "gaunt/idle3.wav"));
	// self.ad_idle_soundcom = "gaunt/idle2.wav";
	QSETI(G->self, fld::ad_idle_soundcom, 569000, QSTR(69196, "gaunt/idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom));
	// precache_sound ("gaunt/wings1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69188, "gaunt/wings1.wav"));
	// precache_sound ("gaunt/plasma_start.wav");
	QBUILTIN(qb::precache_sound, QSTR(69189, "gaunt/plasma_start.wav"));
	// precache_sound ("gaunt/plasma_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69190, "gaunt/plasma_fire.wav"));
	// self.ad_pain_sound = "gaunt/pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 569014, QSTR(69197, "gaunt/pain.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_death_sound = "gaunt/death.wav";
	QSETI(G->self, fld::ad_death_sound, 569018, QSTR(69198, "gaunt/death.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// self.ad_sight_sound = "gaunt/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 569022, QSTR(69199, "gaunt/sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 569030, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GAPLASMAGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GAPLASMAGRN);
	}
	// if (self.ad_classtype != ad_CT_CACHEGAUNT) ad_setup_gaunt();
	if (E(G->self)->ad_classtype != G->ad_CT_CACHEGAUNT)
	{
		qc::ad_setup_gaunt();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:467
void ad_monster_judgeminion ()
{
	QCPP_ENTERF(15785, 5);
	// self.ad_classtype = ad_CT_CACHEGAUNT;
	QSETF(G->self, fld::ad_classtype, 569039, G->ad_CT_CACHEGAUNT);
	// self.ad_poisonous = ad_TRUE; // Cache poison stuff (just in case)
	QSETF(G->self, fld::ad_poisonous, 569041, G->TRUE_);
	// ad_monster_gaunt();
	qc::ad_monster_gaunt();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:475
void ad_setup_gaunt ()
{
	QCPP_ENTERF(15786, 7);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 569045, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 569047, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 569052, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 120;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 569057, 120.0f);
	}
	// self.ad_gibhealth = -70;    // Need a powerful weapon to GIB
	QSETF(G->self, fld::ad_gibhealth, 569059, -70.0f);
	// self.ad_gibbed = ad_FALSE;    // no falling apart
	QSETF(G->self, fld::ad_gibbed, 569061, 0.0f);
	// self.ad_pain_flinch = 70;    // High pain threshold
	QSETF(G->self, fld::ad_pain_flinch, 569063, 70.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 569065, G->TRUE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (E(G->self)->height < 1.0f)
	{
		QSETF(G->self, fld::height, 569070, G->VR_HANDGUARD_MAIN_);
	}
	// self.ad_attack_offset = '8 0 -4';  // Plasma start location
	QSETV3(G->self, fld::ad_attack_offset, 569072, glm::vec3(8.0f, 0.0f, -4.0f));
	// self.ad_deathstring = " was blasted by a Gaunt\n";
	QSETI(G->self, fld::ad_deathstring, 569074, QSTR(69200, " was blasted by a Gaunt\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 569076, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 569078, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 569080, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 569082, 0.0f);
	// self.ad_th_checkattack = ad_GauntCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 569084, G->ad_GauntCheckAttack);
	// self.ad_th_pain = ad_gaunt_pain;
	QSETI(G->self, fld::ad_th_pain, 569086, G->ad_gaunt_pain);
	// self.ad_th_die = ad_gaunt_die;
	QSETI(G->self, fld::ad_th_die, 569088, G->ad_gaunt_die);
	// if (self.spawnflags & ad_MON_GAUNT_PERCH) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_gaunt_perch1;
		QSETI(G->self, fld::ad_th_walk, 569094, G->ad_gaunt_perch1);
		QSETI(G->self, fld::ad_th_stand, 569096, G->ad_gaunt_perch1);
		// self.ad_th_run = self.ad_th_missile = ad_gaunt_wakeup;
		QSETI(G->self, fld::ad_th_missile, 569098, G->ad_gaunt_wakeup);
		QSETI(G->self, fld::ad_th_run, 569100, G->ad_gaunt_wakeup);
		// else if (self.ad_classtype == ad_CT_MINIONGAUNT) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MINIONGAUNT)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_gaunt_minwake;
		QSETI(G->self, fld::ad_th_walk, 569106, G->ad_gaunt_minwake);
		QSETI(G->self, fld::ad_th_stand, 569108, G->ad_gaunt_minwake);
		// self.ad_th_run = self.ad_th_missile = ad_gaunt_minwake;
		QSETI(G->self, fld::ad_th_missile, 569110, G->ad_gaunt_minwake);
		QSETI(G->self, fld::ad_th_run, 569112, G->ad_gaunt_minwake);
		// else {
		// self.ad_th_stand = ad_gaunt_idle1;
	}
	else
	{
		QSETI(G->self, fld::ad_th_stand, 569115, G->ad_gaunt_idle1);
		// self.ad_th_walk = ad_gaunt_walk1;
		QSETI(G->self, fld::ad_th_walk, 569117, G->ad_gaunt_walk1);
		// self.ad_th_run = ad_gaunt_run1;
		QSETI(G->self, fld::ad_th_run, 569119, G->ad_gaunt_run1);
		// self.ad_th_missile = ad_gaunt_fire1;
		QSETI(G->self, fld::ad_th_missile, 569121, G->ad_gaunt_fire1);
		// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONGAUNT;
	}
	if (!QI(E(G->self)->ad_classtype))
	{
		QSETF(G->self, fld::ad_classtype, 569125, G->ad_CT_MONGAUNT);
	}
	// if (!self.ad_classgroup) self.ad_classgroup = ad_CG_WIZARD;
	if (!QI(E(G->self)->ad_classgroup))
	{
		QSETF(G->self, fld::ad_classgroup, 569129, G->ad_CG_WIZARD);
	}
	// self.ad_classmove = ad_MON_MOVEFLY;
	QSETF(G->self, fld::ad_classmove, 569131, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:527
void ad_minion_gaunt (glm::vec3 ad_minion_org, int ad_minion_targ, float ad_minion_sflag)
{
	QCPP_ENTERF(15787, 2);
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
	// ad_minion.classname = "monster_gaunt";  // For function searching
	QSETI(ad_minion, fld::classname, 569145, QSTR(57097, "monster_gaunt"));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self;     // Spawner Parent Link
	QSETI(ad_minion, fld::owner, 569150, G->self);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	QSETF(ad_minion, fld::flags, 569152, 0.0f);
	QSETF(ad_minion, fld::effects, 569154, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	QSETF(ad_minion, fld::ad_gibondeath, 569156, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONGAUNT;  // Special minion class
	QSETF(ad_minion, fld::ad_classtype, 569158, G->ad_CT_MINIONGAUNT);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	QSETI(ad_minion, fld::enemy, 569160, ad_minion_targ);
	// ad_minion.spawnflags = ad_minion_sflag;  // Spawnflags
	QSETF(ad_minion, fld::spawnflags, 569162, ad_minion_sflag);
	// ad_minion.ad_classgroup = ad_CG_DCAPTAIN;  // Don't turn on master
	QSETF(ad_minion, fld::ad_classgroup, 569164, G->ad_CG_DCAPTAIN);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	QSETF(ad_minion, fld::ad_minion_active, 569166, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	QSETF(ad_minion, fld::ad_bodyfadeaway, 569168, G->TRUE_);
	// if (ad_gibpoison && self.ad_poisonous == ad_TRUE) {
	t0 = G->ad_gibpoison != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->ad_poisonous == G->TRUE_;
	}
	if (G->ad_gibpoison && t0)
	{
		// ad_minion.ad_poisonous = self.ad_poisonous; // carry over from host spawner
		QSETF(ad_minion, fld::ad_poisonous, 569177, E(G->self)->ad_poisonous);
		// ad_minion.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(ad_minion, fld::ad_gibtype, 569179, G->MOVETYPE_BOUNCE_);
	}
	// ad_minion.mdl = "progs/mon_gaunt.mdl";
	QSETI(ad_minion, fld::mdl, 569181, QSTR(69191, "progs/mon_gaunt.mdl"));
	// ad_minion.ad_headmdl = "progs/h_gaunt.mdl";
	QSETI(ad_minion, fld::ad_headmdl, 569183, QSTR(69192, "progs/h_gaunt.mdl"));
	// ad_minion.ad_weaponglow = "progs/mon_gaunt_elec.mdl";
	QSETI(ad_minion, fld::ad_weaponglow, 569185, QSTR(69193, "progs/mon_gaunt_elec.mdl"));
	// ad_minion.ad_idle_sound = "gaunt/idle1.wav";
	QSETI(ad_minion, fld::ad_idle_sound, 569187, QSTR(69194, "gaunt/idle1.wav"));
	// ad_minion.ad_idle_sound2 = "gaunt/idle2.wav";
	QSETI(ad_minion, fld::ad_idle_sound2, 569189, QSTR(69196, "gaunt/idle2.wav"));
	// ad_minion.ad_idle_soundcom = "gaunt/idle2.wav";
	QSETI(ad_minion, fld::ad_idle_soundcom, 569191, QSTR(69196, "gaunt/idle2.wav"));
	// ad_minion.ad_sight_sound = "gaunt/sight.wav";
	QSETI(ad_minion, fld::ad_sight_sound, 569193, QSTR(69199, "gaunt/sight.wav"));
	// ad_minion.ad_pain_sound = "gaunt/pain.wav";
	QSETI(ad_minion, fld::ad_pain_sound, 569195, QSTR(69197, "gaunt/pain.wav"));
	// ad_minion.ad_death_sound = "gaunt/death.wav";
	QSETI(ad_minion, fld::ad_death_sound, 569197, QSTR(69198, "gaunt/death.wav"));
	// ad_minion.nextthink = time + 0.01;
	QSETF(ad_minion, fld::nextthink, 569200, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_gaunt;
	QSETI(ad_minion, fld::think, 569202, G->ad_setup_gaunt);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_gaunt.qc:572
void ad_monster_polyp ()
{
	QCPP_ENTERF(15788, 3);
	// if (self.health <= 0) self.health = 200;
	if (E(G->self)->health <= 0.0f)
	{
		QSETF(G->self, fld::health, 569208, 200.0f);
	}
	// self.ad_poisonous = ad_TRUE;   // Green elec/projectile
	QSETF(G->self, fld::ad_poisonous, 569210, G->TRUE_);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	QSETF(G->self, fld::ad_no_liquiddmg, 569212, G->TRUE_);
	// ad_monster_gaunt();
	qc::ad_monster_gaunt();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_gauntwings ()
{
	float *const qg = qcvm->globals;
	qc::ad_gauntwings ();
	QCPP_DONEG();
}
void ad_gaunt_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_create_attachment ();
	QCPP_DONEG();
}
void ad_gaunt_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_finish_attachment ();
	QCPP_DONEG();
}
void ad_gaunt_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_remove_attachment ();
	QCPP_DONEG();
}
void ad_gaunt_update_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_update_attachment (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_gaunt_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle1 ();
	QCPP_DONEG();
}
void ad_gaunt_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle2 ();
	QCPP_DONEG();
}
void ad_gaunt_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle3 ();
	QCPP_DONEG();
}
void ad_gaunt_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle4 ();
	QCPP_DONEG();
}
void ad_gaunt_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle5 ();
	QCPP_DONEG();
}
void ad_gaunt_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle6 ();
	QCPP_DONEG();
}
void ad_gaunt_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle7 ();
	QCPP_DONEG();
}
void ad_gaunt_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle8 ();
	QCPP_DONEG();
}
void ad_gaunt_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle9 ();
	QCPP_DONEG();
}
void ad_gaunt_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle10 ();
	QCPP_DONEG();
}
void ad_gaunt_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle11 ();
	QCPP_DONEG();
}
void ad_gaunt_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle12 ();
	QCPP_DONEG();
}
void ad_gaunt_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle13 ();
	QCPP_DONEG();
}
void ad_gaunt_idle14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle14 ();
	QCPP_DONEG();
}
void ad_gaunt_idle15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle15 ();
	QCPP_DONEG();
}
void ad_gaunt_idle16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle16 ();
	QCPP_DONEG();
}
void ad_gaunt_idle17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle17 ();
	QCPP_DONEG();
}
void ad_gaunt_idle18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle18 ();
	QCPP_DONEG();
}
void ad_gaunt_idle19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle19 ();
	QCPP_DONEG();
}
void ad_gaunt_idle20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_idle20 ();
	QCPP_DONEG();
}
void ad_gaunt_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk1 ();
	QCPP_DONEG();
}
void ad_gaunt_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk2 ();
	QCPP_DONEG();
}
void ad_gaunt_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk3 ();
	QCPP_DONEG();
}
void ad_gaunt_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk4 ();
	QCPP_DONEG();
}
void ad_gaunt_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk5 ();
	QCPP_DONEG();
}
void ad_gaunt_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk6 ();
	QCPP_DONEG();
}
void ad_gaunt_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk7 ();
	QCPP_DONEG();
}
void ad_gaunt_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk8 ();
	QCPP_DONEG();
}
void ad_gaunt_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk9 ();
	QCPP_DONEG();
}
void ad_gaunt_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk10 ();
	QCPP_DONEG();
}
void ad_gaunt_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk11 ();
	QCPP_DONEG();
}
void ad_gaunt_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk12 ();
	QCPP_DONEG();
}
void ad_gaunt_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk13 ();
	QCPP_DONEG();
}
void ad_gaunt_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk14 ();
	QCPP_DONEG();
}
void ad_gaunt_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk15 ();
	QCPP_DONEG();
}
void ad_gaunt_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk16 ();
	QCPP_DONEG();
}
void ad_gaunt_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk17 ();
	QCPP_DONEG();
}
void ad_gaunt_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk18 ();
	QCPP_DONEG();
}
void ad_gaunt_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk19 ();
	QCPP_DONEG();
}
void ad_gaunt_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_walk20 ();
	QCPP_DONEG();
}
void ad_gaunt_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run1 ();
	QCPP_DONEG();
}
void ad_gaunt_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run2 ();
	QCPP_DONEG();
}
void ad_gaunt_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run3 ();
	QCPP_DONEG();
}
void ad_gaunt_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run4 ();
	QCPP_DONEG();
}
void ad_gaunt_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run5 ();
	QCPP_DONEG();
}
void ad_gaunt_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run6 ();
	QCPP_DONEG();
}
void ad_gaunt_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run7 ();
	QCPP_DONEG();
}
void ad_gaunt_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run8 ();
	QCPP_DONEG();
}
void ad_gaunt_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run9 ();
	QCPP_DONEG();
}
void ad_gaunt_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run10 ();
	QCPP_DONEG();
}
void ad_gaunt_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run11 ();
	QCPP_DONEG();
}
void ad_gaunt_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run12 ();
	QCPP_DONEG();
}
void ad_gaunt_run13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run13 ();
	QCPP_DONEG();
}
void ad_gaunt_run14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run14 ();
	QCPP_DONEG();
}
void ad_gaunt_run15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run15 ();
	QCPP_DONEG();
}
void ad_gaunt_run16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run16 ();
	QCPP_DONEG();
}
void ad_gaunt_run17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run17 ();
	QCPP_DONEG();
}
void ad_gaunt_run18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run18 ();
	QCPP_DONEG();
}
void ad_gaunt_run19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run19 ();
	QCPP_DONEG();
}
void ad_gaunt_run20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_run20 ();
	QCPP_DONEG();
}
void ad_gaunt_plasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_plasma ();
	QCPP_DONEG();
}
void ad_gaunt_fire1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire1 ();
	QCPP_DONEG();
}
void ad_gaunt_fire2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire2 ();
	QCPP_DONEG();
}
void ad_gaunt_fire3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire3 ();
	QCPP_DONEG();
}
void ad_gaunt_fire4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire4 ();
	QCPP_DONEG();
}
void ad_gaunt_fire5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire5 ();
	QCPP_DONEG();
}
void ad_gaunt_fire6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire6 ();
	QCPP_DONEG();
}
void ad_gaunt_fire7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire7 ();
	QCPP_DONEG();
}
void ad_gaunt_fire8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire8 ();
	QCPP_DONEG();
}
void ad_gaunt_fire9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire9 ();
	QCPP_DONEG();
}
void ad_gaunt_fire10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire10 ();
	QCPP_DONEG();
}
void ad_gaunt_fire11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire11 ();
	QCPP_DONEG();
}
void ad_gaunt_fire12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire12 ();
	QCPP_DONEG();
}
void ad_gaunt_fire13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire13 ();
	QCPP_DONEG();
}
void ad_gaunt_fire14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire14 ();
	QCPP_DONEG();
}
void ad_gaunt_fire15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire15 ();
	QCPP_DONEG();
}
void ad_gaunt_fire16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire16 ();
	QCPP_DONEG();
}
void ad_gaunt_fire17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire17 ();
	QCPP_DONEG();
}
void ad_gaunt_fire18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire18 ();
	QCPP_DONEG();
}
void ad_gaunt_fire19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire19 ();
	QCPP_DONEG();
}
void ad_gaunt_fire20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_fire20 ();
	QCPP_DONEG();
}
void ad_gaunt_perch1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch1 ();
	QCPP_DONEG();
}
void ad_gaunt_perch2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch2 ();
	QCPP_DONEG();
}
void ad_gaunt_perch3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch3 ();
	QCPP_DONEG();
}
void ad_gaunt_perch4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch4 ();
	QCPP_DONEG();
}
void ad_gaunt_perch5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch5 ();
	QCPP_DONEG();
}
void ad_gaunt_perch6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch6 ();
	QCPP_DONEG();
}
void ad_gaunt_perch7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch7 ();
	QCPP_DONEG();
}
void ad_gaunt_perch8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch8 ();
	QCPP_DONEG();
}
void ad_gaunt_perch9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch9 ();
	QCPP_DONEG();
}
void ad_gaunt_perch10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch10 ();
	QCPP_DONEG();
}
void ad_gaunt_perch11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch11 ();
	QCPP_DONEG();
}
void ad_gaunt_perch12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch12 ();
	QCPP_DONEG();
}
void ad_gaunt_perch13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch13 ();
	QCPP_DONEG();
}
void ad_gaunt_perch14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch14 ();
	QCPP_DONEG();
}
void ad_gaunt_perch15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch15 ();
	QCPP_DONEG();
}
void ad_gaunt_perch16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_perch16 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup1 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup2 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup3 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup4 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup5 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup6 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup7 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup8 ();
	QCPP_DONEG();
}
void ad_gaunt_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_wakeup ();
	QCPP_DONEG();
}
void ad_gaunt_minwake ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_minwake ();
	QCPP_DONEG();
}
void ad_gaunt_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA1 ();
	QCPP_DONEG();
}
void ad_gaunt_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA2 ();
	QCPP_DONEG();
}
void ad_gaunt_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA3 ();
	QCPP_DONEG();
}
void ad_gaunt_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA4 ();
	QCPP_DONEG();
}
void ad_gaunt_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA5 ();
	QCPP_DONEG();
}
void ad_gaunt_painA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painA6 ();
	QCPP_DONEG();
}
void ad_gaunt_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB1 ();
	QCPP_DONEG();
}
void ad_gaunt_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB2 ();
	QCPP_DONEG();
}
void ad_gaunt_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB3 ();
	QCPP_DONEG();
}
void ad_gaunt_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB4 ();
	QCPP_DONEG();
}
void ad_gaunt_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_painB5 ();
	QCPP_DONEG();
}
void ad_gaunt_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_gaunt_deathA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA1 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA2 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA3 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA4 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA5 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA6 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA7 ();
	QCPP_DONEG();
}
void ad_gaunt_deathA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathA8 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB1 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB2 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB3 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB4 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB5 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB6 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB7 ();
	QCPP_DONEG();
}
void ad_gaunt_deathB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_deathB8 ();
	QCPP_DONEG();
}
void ad_gaunt_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_gaunt_die ();
	QCPP_DONEG();
}
void ad_monster_gaunt ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_gaunt ();
	QCPP_DONEG();
}
void ad_monster_judgeminion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_judgeminion ();
	QCPP_DONEG();
}
void ad_setup_gaunt ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_gaunt ();
	QCPP_DONEG();
}
void ad_minion_gaunt ()
{
	float *const qg = qcvm->globals;
	qc::ad_minion_gaunt (QV(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_monster_polyp ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_polyp ();
	QCPP_DONEG();
}
} // namespace qct
