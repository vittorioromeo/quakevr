// ad_mon_hogre.cpp -- the game code of QuakeC's ad/ad_mon_hogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogre.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_ogre.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_hogre.h"
#include "decls/vr.h"
#include "game_fields.h"
#include "vr_ogrevariants.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_hogre_stand1 = 16066;
constexpr int ad_hogre_stand2 = 16067;
constexpr int ad_hogre_stand3 = 16068;
constexpr int ad_hogre_stand4 = 16069;
constexpr int ad_hogre_stand5 = 16070;
constexpr int ad_hogre_stand6 = 16071;
constexpr int ad_hogre_stand7 = 16072;
constexpr int ad_hogre_stand8 = 16073;
constexpr int ad_hogre_walkB1 = 16074;
constexpr int ad_hogre_walkB2 = 16075;
constexpr int ad_hogre_walkB3 = 16076;
constexpr int ad_hogre_walkB4 = 16077;
constexpr int ad_hogre_walkB5 = 16078;
constexpr int ad_hogre_walkB6 = 16079;
constexpr int ad_hogre_walkB7 = 16080;
constexpr int ad_hogre_walkB8 = 16081;
constexpr int ad_hogre_walkB9 = 16082;
constexpr int ad_hogre_walkB10 = 16083;
constexpr int ad_hogre_walkB11 = 16084;
constexpr int ad_hogre_walkB12 = 16085;
constexpr int ad_hogre_walk1 = 16086;
constexpr int ad_hogre_walk2 = 16087;
constexpr int ad_hogre_walk3 = 16088;
constexpr int ad_hogre_walk4 = 16089;
constexpr int ad_hogre_walk5 = 16090;
constexpr int ad_hogre_walk6 = 16091;
constexpr int ad_hogre_walk7 = 16092;
constexpr int ad_hogre_walk8 = 16093;
constexpr int ad_hogre_walk9 = 16094;
constexpr int ad_hogre_walk10 = 16095;
constexpr int ad_hogre_walk11 = 16096;
constexpr int ad_hogre_walk12 = 16097;
constexpr int ad_hogre_run1 = 16098;
constexpr int ad_hogre_run2 = 16099;
constexpr int ad_hogre_run3 = 16100;
constexpr int ad_hogre_run4 = 16101;
constexpr int ad_hogre_run5 = 16102;
constexpr int ad_hogre_run6 = 16103;
constexpr int ad_hogre_run7 = 16104;
constexpr int ad_hogre_run8 = 16105;
constexpr int ad_hogre_swing1 = 16106;
constexpr int ad_hogre_swing2 = 16107;
constexpr int ad_hogre_swing3 = 16108;
constexpr int ad_hogre_swing4 = 16109;
constexpr int ad_hogre_swing5 = 16110;
constexpr int ad_hogre_swing6 = 16111;
constexpr int ad_hogre_swing7 = 16112;
constexpr int ad_hogre_swing8 = 16113;
constexpr int ad_hogre_swing9 = 16114;
constexpr int ad_hogre_swing10 = 16115;
constexpr int ad_hogre_swing11 = 16116;
constexpr int ad_hogre_swing12 = 16117;
constexpr int ad_hogre_swing13 = 16118;
constexpr int ad_hogre_swing14 = 16119;
constexpr int ad_hogre_smash1 = 16120;
constexpr int ad_hogre_smash2 = 16121;
constexpr int ad_hogre_smash3 = 16122;
constexpr int ad_hogre_smash4 = 16123;
constexpr int ad_hogre_smash5 = 16124;
constexpr int ad_hogre_smash6 = 16125;
constexpr int ad_hogre_smash7 = 16126;
constexpr int ad_hogre_smash8 = 16127;
constexpr int ad_hogre_smash9 = 16128;
constexpr int ad_hogre_smash10 = 16129;
constexpr int ad_hogre_smash11 = 16130;
constexpr int ad_hogre_smash12 = 16131;
constexpr int ad_hogre_smash13 = 16132;
constexpr int ad_hogre_smash14 = 16133;
constexpr int ad_hogre_thrust1 = 16134;
constexpr int ad_hogre_thrust2 = 16135;
constexpr int ad_hogre_thrust3 = 16136;
constexpr int ad_hogre_thrust4 = 16137;
constexpr int ad_hogre_thrust5 = 16138;
constexpr int ad_hogre_thrust6 = 16139;
constexpr int ad_hogre_thrust7 = 16140;
constexpr int ad_hogre_thrust8 = 16141;
constexpr int ad_hogre_thrust9 = 16142;
constexpr int ad_hogre_thrust10 = 16143;
constexpr int ad_hogre_thrust11 = 16144;
constexpr int ad_hogre_thrust12 = 16145;
constexpr int ad_hogre_thrust13 = 16146;
constexpr int ad_hogre_thrust14 = 16147;
constexpr int ad_hogre_melee = 16148;
constexpr int ad_hogre_shoot1 = 16149;
constexpr int ad_hogre_shoot2 = 16150;
constexpr int ad_hogre_shoot3 = 16151;
constexpr int ad_hogre_shoot4 = 16152;
constexpr int ad_hogre_shoot5 = 16153;
constexpr int ad_hogre_shoot6 = 16154;
constexpr int ad_hogre_shoot7 = 16155;
constexpr int ad_hogre_painA1 = 16156;
constexpr int ad_hogre_painA2 = 16157;
constexpr int ad_hogre_painA3 = 16158;
constexpr int ad_hogre_painA4 = 16159;
constexpr int ad_hogre_painA5 = 16160;
constexpr int ad_hogre_painB1 = 16161;
constexpr int ad_hogre_painB2 = 16162;
constexpr int ad_hogre_painB3 = 16163;
constexpr int ad_hogre_painB4 = 16164;
constexpr int ad_hogre_painB5 = 16165;
constexpr int ad_hogre_painB6 = 16166;
constexpr int ad_hogre_painB7 = 16167;
constexpr int ad_hogre_painB8 = 16168;
constexpr int ad_hogre_painB9 = 16169;
constexpr int ad_hogre_painB10 = 16170;
constexpr int ad_hogre_painB11 = 16171;
constexpr int ad_hogre_painB12 = 16172;
constexpr int ad_hogre_painB13 = 16173;
constexpr int ad_hogre_painC1 = 16174;
constexpr int ad_hogre_painC2 = 16175;
constexpr int ad_hogre_painC3 = 16176;
constexpr int ad_hogre_painC4 = 16177;
constexpr int ad_hogre_painC5 = 16178;
constexpr int ad_hogre_painC6 = 16179;
constexpr int ad_hogre_painC7 = 16180;
constexpr int ad_hogre_painC8 = 16181;
constexpr int ad_hogre_painC9 = 16182;
constexpr int ad_hogre_painC10 = 16183;
constexpr int ad_hogre_painC11 = 16184;
constexpr int ad_hogre_painC12 = 16185;
constexpr int ad_hogre_painC13 = 16186;
constexpr int ad_hogre_painC14 = 16187;
constexpr int ad_hogre_painC15 = 16188;
constexpr int ad_hogre_painC16 = 16189;
constexpr int ad_hogre_painC17 = 16190;
constexpr int ad_hogre_pain = 16191;
constexpr int ad_hogre_dieS1 = 16192;
constexpr int ad_hogre_dieS2 = 16193;
constexpr int ad_hogre_dieS3 = 16194;
constexpr int ad_hogre_dieS4 = 16195;
constexpr int ad_hogre_dieS5 = 16196;
constexpr int ad_hogre_dieS6 = 16197;
constexpr int ad_hogre_dieS7 = 16198;
constexpr int ad_hogre_dieS8 = 16199;
constexpr int ad_hogre_dieS9 = 16200;
constexpr int ad_hogre_dieS10 = 16201;
constexpr int ad_hogre_dieA1 = 16202;
constexpr int ad_hogre_dieA2 = 16203;
constexpr int ad_hogre_dieA3 = 16204;
constexpr int ad_hogre_dieA4 = 16205;
constexpr int ad_hogre_dieA5 = 16206;
constexpr int ad_hogre_dieA6 = 16207;
constexpr int ad_hogre_dieA7 = 16208;
constexpr int ad_hogre_dieA8 = 16209;
constexpr int ad_hogre_dieA9 = 16210;
constexpr int ad_hogre_dieA10 = 16211;
constexpr int ad_hogre_dieB1 = 16212;
constexpr int ad_hogre_dieB2 = 16213;
constexpr int ad_hogre_dieB3 = 16214;
constexpr int ad_hogre_dieB4 = 16215;
constexpr int ad_hogre_dieB5 = 16216;
constexpr int ad_hogre_dieB6 = 16217;
constexpr int ad_hogre_dieB7 = 16218;
constexpr int ad_hogre_dieB8 = 16219;
constexpr int ad_hogre_dieB9 = 16220;
constexpr int ad_hogre_dieB10 = 16221;
constexpr int ad_hogre_dieB11 = 16222;
constexpr int ad_hogre_dieB12 = 16223;
constexpr int ad_hogre_dieB13 = 16224;
constexpr int ad_hogre_dieB14 = 16225;
constexpr int ad_hogre_die = 16226;
constexpr int ad_hogre_sound = 16227;
constexpr int ad_hogre_wakeup1a = 16228;
constexpr int ad_hogre_wakeup2a = 16229;
constexpr int ad_hogre_wakeup3a = 16230;
constexpr int ad_hogre_wakeup4a = 16231;
constexpr int ad_hogre_wakeup5a = 16232;
constexpr int ad_hogre_wakeup6a = 16233;
constexpr int ad_hogre_wakeup7a = 16234;
constexpr int ad_hogre_wakeup8a = 16235;
constexpr int ad_hogre_wakeup9a = 16236;
constexpr int ad_hogre_wakeup1b = 16237;
constexpr int ad_hogre_wakeup2b = 16238;
constexpr int ad_hogre_wakeup3b = 16239;
constexpr int ad_hogre_wakeup4b = 16240;
constexpr int ad_hogre_wakeup5b = 16241;
constexpr int ad_hogre_wakeup6b = 16242;
constexpr int ad_hogre_wakeup7b = 16243;
constexpr int ad_hogre_wakeup8b = 16244;
constexpr int ad_hogre_wakeup9b = 16245;
constexpr int ad_hogre_wakeup1 = 16246;
constexpr int ad_monster_hogre = 16247;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogleap_wav {69220}; // "ogre/ogleap.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm progs_gib_ogfoot1_mdl {68742}; // "progs/gib_ogfoot1.mdl"
constexpr game::StrImm progs_gib_ogfoot2_mdl {68743}; // "progs/gib_ogfoot2.mdl"
constexpr game::StrImm progs_h_hogre_mdl {69222}; // "progs/h_hogre.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_mon_hogre_mdl {69221}; // "progs/mon_hogre.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_w_chainsaw_mdl {68741}; // "progs/w_chainsaw.mdl"
constexpr game::StrImm progs_w_ogregl_mdl {68744}; // "progs/w_ogregl.mdl"
constexpr game::StrImm was_blown_up_by_an_ogre {69223}; // " was blown up by an Ogre Hunter\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_hogre.qc:116
static void ad_hogre_walk9_act (Ent)
{
	// void() ad_hogre_walk9 =[ $walk9,  ad_hogre_walk10] {ad_ai_walk(4); if (random() < 0.1) ad_hogre_sound(1);};
	bool t0;
	qc::ad_ai_walk (4.0f);
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		qc::ad_hogre_sound (game::self (), 1.0f);
	}
}

// ad/ad_mon_hogre.qc:119
static void ad_hogre_walk12_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_walk12 =[ $walk12, ad_hogre_walk1 ] {ad_monster_footstep(ad_FALSE);
	float t0;
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// if (random() < 0.05) self.think = ad_hogre_walkB1;   // Alternative walk
	t0 = qbi::random () < 0.0500000007f;
	if (QI (t0))
	{
		game::self ().set (&qfields::think, G->ad_hogre_walkB1);
	}
	// ad_ai_walk(4);};
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogre.qc:140
static void ad_hogre_swing5_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_swing5 =[ $swing5, ad_hogre_swing6 ] {ad_ai_charge(7); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()*25;};
	float t0, t1;
	qc::ad_ai_charge (game::self (), 7.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571072, t0);
}

// ad/ad_mon_hogre.qc:141
static void ad_hogre_swing6_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_swing6 =[ $swing6, ad_hogre_swing7 ] {ad_ai_forward(7); ad_chainsaw(200,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_ai_forward (game::self (), 7.0f);
	qc::ad_chainsaw (200.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571085, t0);
}

// ad/ad_mon_hogre.qc:142
static void ad_hogre_swing7_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_swing7 =[ $swing7, ad_hogre_swing8 ] {ad_ai_forward(4); ad_chainsaw(0,1);ad_monster_footstep(ad_FALSE); self.angles_y = self.angles_y + random()
	float t0, t1;
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571100, t0);
}

// ad/ad_mon_hogre.qc:143
static void ad_hogre_swing8_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_swing8 =[ $swing8, ad_hogre_swing9 ] {ad_ai_forward(4); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571113, t0);
}

// ad/ad_mon_hogre.qc:144
static void ad_hogre_swing9_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_swing9 =[ $swing9, ad_hogre_swing10 ] {ad_ai_forward(4); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571126, t0);
}

// ad/ad_mon_hogre.qc:145
static void ad_hogre_swing10_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_swing10=[ $swing10, ad_hogre_swing11 ] {ad_ai_forward(4); ad_chainsaw(-200,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (-200.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571139, t0);
}

// ad/ad_mon_hogre.qc:146
static void ad_hogre_swing11_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_swing11=[ $swing11, ad_hogre_swing12 ] {ad_ai_forward(4); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 571152, t0);
}

// ad/ad_mon_hogre.qc:157
static void ad_hogre_smash6_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_smash6 =[ $smash6, ad_hogre_smash7 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(5); else ad_ai_charge(5); vr_melee_ahead = ad_TRUE; ad_chain
	bool t0;
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 5.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 5.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_hogre.qc:158
static void ad_hogre_smash7_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_smash7 =[ $smash7, ad_hogre_smash8 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(5); else ad_ai_charge(5); vr_melee_ahead = ad_TRUE; ad_chain
	bool t0;
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 5.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 5.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:159
static void ad_hogre_smash8_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_smash8 =[ $smash8, ad_hogre_smash9 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FALSE
	float t0;
	t0 = qc::VR_MeleeArc_On (game::self ());
	if (!QI (t0))
	{
		qc::ad_ai_face (game::self ());
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:160
static void ad_hogre_smash9_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_smash9 =[ $smash9, ad_hogre_smash10 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FALS
	float t0;
	t0 = qc::VR_MeleeArc_On (game::self ());
	if (!QI (t0))
	{
		qc::ad_ai_face (game::self ());
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:161
static void ad_hogre_smash10_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_smash10=[ $smash10, ad_hogre_smash11 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FAL
	float t0;
	t0 = qc::VR_MeleeArc_On (game::self ());
	if (!QI (t0))
	{
		qc::ad_ai_face (game::self ());
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:162
static void ad_hogre_smash11_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_smash11=[ $smash11, ad_hogre_smash12 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FAL
	float t0, t1;
	t0 = qc::VR_MeleeArc_On (game::self ());
	if (!QI (t0))
	{
		qc::ad_ai_face (game::self ());
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	// self.nextthink = self.nextthink + random()*0.2;}; // slight variation
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_hogre.qc:186
void ad_hogre_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_melee);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.2 && ad_skill > ad_SKILL_NORMAL) ad_hogre_thrust1();
	if ((self->lip < 0.200000003f) && (G->ad_skill > G->TRUE_))
	{
		game::playFrame (G->ad_hogre_thrust1, self);
		// };
		return;
	}
	// else if (self.lip < 0.4) ad_hogre_smash1();
	if (self->lip < 0.400000006f)
	{
		game::playFrame (G->ad_hogre_smash1, self);
		// };
		return;
	}
	// else ad_hogre_swing1();
	game::playFrame (G->ad_hogre_swing1, self);
	// };
}

// ad/ad_mon_hogre.qc:196
static void ad_hogre_shoot1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hogre_shoot1 =[ $shootB1,  ad_hogre_shoot2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogre.qc:199
static void ad_hogre_shoot2_act (Ent self)
{
	// void() ad_hogre_shoot2 =[ $shootB2,  ad_hogre_shoot3 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogre.qc:201
static void ad_hogre_shoot3_act (Ent self)
{
	// void() ad_hogre_shoot3 =[ $shootB3,  ad_hogre_shoot4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogre.qc:258
void ad_hogre_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			self.set (&qfields::lip, qbi::random ());
			// if (self.lip < 0.65) ad_hogre_painA1 ();
			if (self->lip < 0.649999976f)
			{
				game::playFrame (G->ad_hogre_painA1);
				// else if (self.lip < 0.85) {
			}
			else if (self->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogre_painB1 ();
				game::playFrame (G->ad_hogre_painB1);
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogre_painC1 ();
				game::playFrame (G->ad_hogre_painC1);
				// if (self.ad_pain_check == 2) {
			}
		}
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				// self.ad_pain_finished = time + 1.3;
				self.set (&qfields::ad_pain_finished, G->time + 1.29999995f);
				// ad_hogre_painC1 (); // Fall to ground
				game::playFrame (G->ad_hogre_painC1);
				// };
				return;
			}
			// self.ad_pain_finished = time + 1.7;
			self.set (&qfields::ad_pain_finished, G->time + 1.70000005f);
			// ad_hogre_painB1 (); // Stagger backwards
			game::playFrame (G->ad_hogre_painB1);
		}
		// };
	}
}

// ad/ad_mon_hogre.qc:301
static void ad_hogre_dieS3_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_dieS3 =[ $deathS3, ad_hogre_dieS4 ] {ad_monster_check_gib();ad_ai_forward(3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogre.qc:316
static void ad_hogre_dieA3_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_dieA3 =[ $deathA3, ad_hogre_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogre.qc:331
static void ad_hogre_dieB3_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogre_dieB3 =[ $deathB3, ad_hogre_dieB4 ] {ad_monster_check_gib();ad_ai_back(3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_back (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogre.qc:347
void ad_hogre_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.05) ad_hogre_dieS1();
		if (E (G->self)->lip < 0.0500000007f)
		{
			game::playFrame (G->ad_hogre_dieS1);
			// };
			return;
		}
		// else if (self.lip < 0.5) ad_hogre_dieA1();
		if (E (G->self)->lip < 0.5f)
		{
			game::playFrame (G->ad_hogre_dieA1);
			// };
			return;
		}
		// else ad_hogre_dieB1();
		game::playFrame (G->ad_hogre_dieB1);
	}
	// };
}

// ad/ad_mon_hogre.qc:362
void ad_hogre_sound (Ent self, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_sound);
	// if (ad_soundtype == 1) sound (self, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 1.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_soundtype == 2) sound (self, ad_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ad_ATTN_NORM);
	if (ad_soundtype == 2.0f)
	{
		qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 3) sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
	if (ad_soundtype == 3.0f)
	{
		qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_WOOD), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 4) sound (self, ad_CHAN_WEAPON, "ogre/ogleap.wav", 1, ad_ATTN_NORM);
	if (ad_soundtype == 4.0f)
	{
		qc::sound (self, G->TRUE_, qstr::ogre_ogleap_wav, 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_hogre.qc:394
void ad_hogre_wakeup1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup1);
	bool t0;
	// if (random() < 0.7) ad_hogre_wakeup1a(); // More over head swing than thrust
	t0 = qbi::random () < 0.699999988f;
	if (t0)
	{
		game::playFrame (G->ad_hogre_wakeup1a);
		// };
		return;
	}
	// else ad_hogre_wakeup1b();
	game::playFrame (G->ad_hogre_wakeup1b);
	// };
}

// ad/ad_mon_hogre.qc:410
void ad_monster_hogre ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hogre);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	if (qc::VR_HUM_Replace (armed::ogreCleaver) != 0.0f)
	{
		return; // AD support: an armed ogre with its weapon (vr_agogre: vr_humrepl.cpp)
	}
	// self.mdl = "progs/mon_hogre.mdl";   // New Ogre Model
	self.set (&qfields::mdl, qstr::progs_mon_hogre_mdl);
	// self.ad_headmdl = "progs/h_hogre.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_hogre_mdl);
	// self.ad_gib1mdl = "progs/w_chainsaw.mdl";  // Chainsaw
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_chainsaw_mdl);
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl";  // Left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_ogfoot1_mdl);
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl";  // Right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_ogfoot2_mdl);
	// self.ad_gib4mdl = "progs/w_ogregl.mdl";  // Grenade Launcher
	self.set (&qfields::ad_gib4mdl, qstr::progs_w_ogregl_mdl);
	// precache_model ("progs/ogre.mdl");   // Precache for upgrade
	bi::precache_model (qstr::progs_ogre_mdl);
	// precache_model ("progs/h_ogre.mdl");  // Load/Quickload need this
	bi::precache_model (qstr::progs_h_ogre_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
	}
	// self.ad_gib4mdl = "";
	self.set (&qfields::ad_gib4mdl, qstr::empty);
	// self.ad_idle_sound = "ogre/ogidle.wav";
	self.set (&qfields::ad_idle_sound, qstr::ogre_ogidle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::ogre_ogidle2_wav);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound ("ogre/ogdrag.wav");  // Chainsaw scrap on floor sound
	bi::precache_sound (qstr::ogre_ogdrag_wav);
	// self.ad_death_sound = "ogre/ogdth.wav";
	self.set (&qfields::ad_death_sound, qstr::ogre_ogdth_wav);
	// precache_sound (self.ad_death_sound);  // Death sound
	bi::precache_sound (self->ad_death_sound);
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::ogre_ogpain1_wav);
	// precache_sound (self.ad_pain_sound);  // Pain
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("ogre/ogsawatk.wav"); // Attack
	bi::precache_sound (qstr::ogre_ogsawatk_wav);
	// precache_sound ("ogre/ogleap.wav");  // Leap Attack
	bi::precache_sound (qstr::ogre_ogleap_wav);
	// self.ad_sight_sound = "ogre/ogwake.wav";
	self.set (&qfields::ad_sight_sound, qstr::ogre_ogwake_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// self.ad_gibhealth = -80;
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_TRUE;
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPESLOW;
	self.set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_attack_explosive = ad_TRUE;  // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEOGRE; // Chainsaw range
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_deathstring = " was blown up by an Ogre Hunter\n";
	self.set (&qfields::ad_deathstring, qstr::was_blown_up_by_an_ogre);
	// if (self.health < 1) self.health = 200;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		self.set (&qfields::health, self->health + G->MG3_BASE_HEALTH_);
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
	}
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_OgreCheckAttack);
	// self.ad_th_stand = ad_hogre_stand1;
	self.set (&qfields::ad_th_stand, G->ad_hogre_stand1);
	// self.ad_th_walk = ad_hogre_walk1;
	self.set (&qfields::ad_th_walk, G->ad_hogre_walk1);
	// self.ad_th_run = ad_hogre_run1;
	self.set (&qfields::ad_th_run, G->ad_hogre_run1);
	// self.ad_th_die = ad_hogre_die;
	self.set (&qfields::ad_th_die, G->ad_hogre_die);
	// self.ad_th_melee = ad_hogre_melee;
	self.set (&qfields::ad_th_melee, G->ad_hogre_melee);
	// self.ad_th_missile = ad_hogre_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_hogre_shoot1);
	// self.ad_th_pain = ad_hogre_pain;
	self.set (&qfields::ad_th_pain, G->ad_hogre_pain);
	// self.ad_th_wakeup = ad_hogre_wakeup1;
	self.set (&qfields::ad_th_wakeup, G->ad_hogre_wakeup1);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 2;
	}
	else if (self->ammo_rockets == 0.0f)
	{
		self.set (&qfields::ammo_rockets, 2.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGRE;  // new style hunter ogre
	self.set (&qfields::ad_classtype, G->ad_CT_MONHOGRE);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	self.set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_hogre[] = {
	// ad/ad_mon_hogre.qc:84
	{fnum::ad_hogre_stand1, 0, fnum::ad_hogre_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_hogre_stand2, 1, fnum::ad_hogre_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_hogre_stand3, 2, fnum::ad_hogre_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_hogre_stand4, 3, fnum::ad_hogre_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_hogre_stand5, 4, fnum::ad_hogre_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_hogre_stand6, 5, fnum::ad_hogre_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_hogre_stand7, 6, fnum::ad_hogre_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_hogre_stand8, 7, fnum::ad_hogre_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8

	// ad/ad_mon_hogre.qc:94
	{fnum::ad_hogre_walkB1, 20, fnum::ad_hogre_walkB2, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walkB1
	{fnum::ad_hogre_walkB2, 21, fnum::ad_hogre_walkB3, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walkB2
	{fnum::ad_hogre_walkB3, 22, fnum::ad_hogre_walkB4, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (6.0f); }}, // $walkB3
	{fnum::ad_hogre_walkB4, 23, fnum::ad_hogre_walkB5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walkB4
	{fnum::ad_hogre_walkB5, 24, fnum::ad_hogre_walkB6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (0.0f); }}, // $walkB5
	{fnum::ad_hogre_walkB6, 25, fnum::ad_hogre_walkB7, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walkB6
	{fnum::ad_hogre_walkB7, 26, fnum::ad_hogre_walkB8, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walkB7
	{fnum::ad_hogre_walkB8, 27, fnum::ad_hogre_walkB9, [] (Ent) { qc::ad_ai_walk (7.0f); qc::ad_hogre_sound (game::self (), 1.0f); }}, // $walkB8
	{fnum::ad_hogre_walkB9, 28, fnum::ad_hogre_walkB10, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walkB9
	{fnum::ad_hogre_walkB10, 29, fnum::ad_hogre_walkB11, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walkB10
	{fnum::ad_hogre_walkB11, 30, fnum::ad_hogre_walkB12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (0.0f); }}, // $walkB11
	{fnum::ad_hogre_walkB12, 31, fnum::ad_hogre_walk1, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walkB12

	// ad/ad_mon_hogre.qc:108
	{fnum::ad_hogre_walk1, 8, fnum::ad_hogre_walk2, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk1
	{fnum::ad_hogre_walk2, 9, fnum::ad_hogre_walk3, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk2
	{fnum::ad_hogre_walk3, 10, fnum::ad_hogre_walk4, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (4.0f); }}, // $walk3
	{fnum::ad_hogre_walk4, 11, fnum::ad_hogre_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_hogre_walk5, 12, fnum::ad_hogre_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_hogre_walk6, 13, fnum::ad_hogre_walk7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (4.0f); }}, // $walk6
	{fnum::ad_hogre_walk7, 14, fnum::ad_hogre_walk8, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk7
	{fnum::ad_hogre_walk8, 15, fnum::ad_hogre_walk9, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk8
	{fnum::ad_hogre_walk9, 16, fnum::ad_hogre_walk10, ad_hogre_walk9_act}, // $walk9
	{fnum::ad_hogre_walk10, 17, fnum::ad_hogre_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_hogre_walk11, 18, fnum::ad_hogre_walk12, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_hogre_walk12, 19, fnum::ad_hogre_walk1, ad_hogre_walk12_act}, // $walk12

	// ad/ad_mon_hogre.qc:124
	{fnum::ad_hogre_run1, 32, fnum::ad_hogre_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (8.0f); }}, // $run1
	{fnum::ad_hogre_run2, 33, fnum::ad_hogre_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (13.0f); }}, // $run2
	{fnum::ad_hogre_run3, 34, fnum::ad_hogre_run4, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run3
	{fnum::ad_hogre_run4, 35, fnum::ad_hogre_run5, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run4
	{fnum::ad_hogre_run5, 36, fnum::ad_hogre_run6, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $run5
	{fnum::ad_hogre_run6, 37, fnum::ad_hogre_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (16.0f); }}, // $run6
	{fnum::ad_hogre_run7, 38, fnum::ad_hogre_run8, [] (Ent) { qc::ad_ai_run (18.0f); }}, // $run7
	{fnum::ad_hogre_run8, 39, fnum::ad_hogre_run1, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run8

	// ad/ad_mon_hogre.qc:136
	{fnum::ad_hogre_swing1, 40, fnum::ad_hogre_swing2, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); qc::ad_hogre_sound (self, 2.0f); }}, // $swing1
	{fnum::ad_hogre_swing2, 41, fnum::ad_hogre_swing3, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $swing2
	{fnum::ad_hogre_swing3, 42, fnum::ad_hogre_swing4, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $swing3
	{fnum::ad_hogre_swing4, 43, fnum::ad_hogre_swing5, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $swing4
	{fnum::ad_hogre_swing5, 44, fnum::ad_hogre_swing6, ad_hogre_swing5_act}, // $swing5
	{fnum::ad_hogre_swing6, 45, fnum::ad_hogre_swing7, ad_hogre_swing6_act}, // $swing6
	{fnum::ad_hogre_swing7, 46, fnum::ad_hogre_swing8, ad_hogre_swing7_act}, // $swing7
	{fnum::ad_hogre_swing8, 47, fnum::ad_hogre_swing9, ad_hogre_swing8_act}, // $swing8
	{fnum::ad_hogre_swing9, 48, fnum::ad_hogre_swing10, ad_hogre_swing9_act}, // $swing9
	{fnum::ad_hogre_swing10, 49, fnum::ad_hogre_swing11, ad_hogre_swing10_act}, // $swing10
	{fnum::ad_hogre_swing11, 50, fnum::ad_hogre_swing12, ad_hogre_swing11_act}, // $swing11
	{fnum::ad_hogre_swing12, 51, fnum::ad_hogre_swing13, [] (Ent self) { qc::ad_ai_face (self); }}, // $swing12
	{fnum::ad_hogre_swing13, 52, fnum::ad_hogre_swing14, [] (Ent self) { qc::ad_ai_face (self); }}, // $swing13
	{fnum::ad_hogre_swing14, 53, fnum::ad_hogre_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $swing14

	// ad/ad_mon_hogre.qc:152
	{fnum::ad_hogre_smash1, 54, fnum::ad_hogre_smash2, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); qc::ad_hogre_sound (self, 2.0f); }}, // $smash1
	{fnum::ad_hogre_smash2, 55, fnum::ad_hogre_smash3, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); }}, // $smash2
	{fnum::ad_hogre_smash3, 56, fnum::ad_hogre_smash4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 9.0f); }}, // $smash3
	{fnum::ad_hogre_smash4, 57, fnum::ad_hogre_smash5, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); }}, // $smash4
	{fnum::ad_hogre_smash5, 58, fnum::ad_hogre_smash6, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); }}, // $smash5
	{fnum::ad_hogre_smash6, 59, fnum::ad_hogre_smash7, ad_hogre_smash6_act}, // $smash6
	{fnum::ad_hogre_smash7, 60, fnum::ad_hogre_smash8, ad_hogre_smash7_act}, // $smash7
	{fnum::ad_hogre_smash8, 61, fnum::ad_hogre_smash9, ad_hogre_smash8_act}, // $smash8
	{fnum::ad_hogre_smash9, 62, fnum::ad_hogre_smash10, ad_hogre_smash9_act}, // $smash9
	{fnum::ad_hogre_smash10, 63, fnum::ad_hogre_smash11, ad_hogre_smash10_act}, // $smash10
	{fnum::ad_hogre_smash11, 64, fnum::ad_hogre_smash12, ad_hogre_smash11_act}, // $smash11
	{fnum::ad_hogre_smash12, 65, fnum::ad_hogre_smash13, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash12
	{fnum::ad_hogre_smash13, 66, fnum::ad_hogre_smash14, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash13
	{fnum::ad_hogre_smash14, 67, fnum::ad_hogre_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash14

	// ad/ad_mon_hogre.qc:169
	{fnum::ad_hogre_thrust1, 68, fnum::ad_hogre_thrust2, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); qc::ad_hogre_sound (self, 2.0f); }}, // $thrust1
	{fnum::ad_hogre_thrust2, 69, fnum::ad_hogre_thrust3, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); }}, // $thrust2
	{fnum::ad_hogre_thrust3, 70, fnum::ad_hogre_thrust4, [] (Ent self) { qc::ad_ai_charge (self, 15.0f); }}, // $thrust3
	{fnum::ad_hogre_thrust4, 71, fnum::ad_hogre_thrust5, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $thrust4
	{fnum::ad_hogre_thrust5, 72, fnum::ad_hogre_thrust6, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 14.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $thrust5
	{fnum::ad_hogre_thrust6, 73, fnum::ad_hogre_thrust7, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); qc::ad_chainsaw (0.0f, 2.0f); }}, // $thrust6
	{fnum::ad_hogre_thrust7, 74, fnum::ad_hogre_thrust8, [] (Ent self) { qc::ad_ai_charge (self, 15.0f); qc::ad_chainsaw (0.0f, 1.75f); }}, // $thrust7
	{fnum::ad_hogre_thrust8, 75, fnum::ad_hogre_thrust9, [] (Ent self) { qc::ad_ai_charge (self, 11.0f); qc::ad_chainsaw (0.0f, 1.5f); }}, // $thrust8
	{fnum::ad_hogre_thrust9, 76, fnum::ad_hogre_thrust10, [] (Ent self) { qc::ad_ai_charge (self, 11.0f); qc::ad_chainsaw (0.0f, 1.25f); }}, // $thrust9
	{fnum::ad_hogre_thrust10, 77, fnum::ad_hogre_thrust11, [] (Ent self) { qc::ad_ai_face (self); qc::ad_chainsaw (0.0f, 1.0f); }}, // $thrust10
	{fnum::ad_hogre_thrust11, 78, fnum::ad_hogre_thrust12, [] (Ent self) { qc::ad_ai_face (self); qc::ad_chainsaw (0.0f, 1.0f); }}, // $thrust11
	{fnum::ad_hogre_thrust12, 79, fnum::ad_hogre_thrust13, [] (Ent self) { qc::ad_ai_face (self); }}, // $thrust12
	{fnum::ad_hogre_thrust13, 80, fnum::ad_hogre_thrust14, [] (Ent self) { qc::ad_ai_face (self); }}, // $thrust13
	{fnum::ad_hogre_thrust14, 81, fnum::ad_hogre_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $thrust14

	// ad/ad_mon_hogre.qc:196
	{fnum::ad_hogre_shoot1, 103, fnum::ad_hogre_shoot2, ad_hogre_shoot1_act}, // $shootB1
	{fnum::ad_hogre_shoot2, 104, fnum::ad_hogre_shoot3, ad_hogre_shoot2_act}, // $shootB2
	{fnum::ad_hogre_shoot3, 105, fnum::ad_hogre_shoot4, ad_hogre_shoot3_act}, // $shootB3
	{fnum::ad_hogre_shoot4, 106, fnum::ad_hogre_shoot5, [] (Ent self) { qc::ad_ai_face (self); qc::ad_MonsterFireGrenade (self, self->origin, E (self->enemy)->origin); }}, // $shootB4
	{fnum::ad_hogre_shoot5, 107, fnum::ad_hogre_shoot6, [] (Ent self) { qc::ad_ai_face (self); }}, // $shootB5
	{fnum::ad_hogre_shoot6, 108, fnum::ad_hogre_shoot7, [] (Ent self) { qc::ad_ai_face (self); }}, // $shootB6
	{fnum::ad_hogre_shoot7, 109, fnum::ad_hogre_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $shootB7

	// ad/ad_mon_hogre.qc:212
	{fnum::ad_hogre_painA1, 111, fnum::ad_hogre_painA2}, // $painA1
	{fnum::ad_hogre_painA2, 112, fnum::ad_hogre_painA3}, // $painA2
	{fnum::ad_hogre_painA3, 113, fnum::ad_hogre_painA4}, // $painA3
	{fnum::ad_hogre_painA4, 114, fnum::ad_hogre_painA5}, // $painA4
	{fnum::ad_hogre_painA5, 115, fnum::ad_hogre_run1}, // $painA5

	// ad/ad_mon_hogre.qc:221
	{fnum::ad_hogre_painB1, 116, fnum::ad_hogre_painB2, [] (Ent self) { qc::ad_ai_pain (self, 7.0f); }}, // $painB1
	{fnum::ad_hogre_painB2, 117, fnum::ad_hogre_painB3, [] (Ent self) { qc::ad_ai_pain (self, 5.0f); }}, // $painB2
	{fnum::ad_hogre_painB3, 118, fnum::ad_hogre_painB4}, // $painB3
	{fnum::ad_hogre_painB4, 119, fnum::ad_hogre_painB5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painB4
	{fnum::ad_hogre_painB5, 120, fnum::ad_hogre_painB6}, // $painB5
	{fnum::ad_hogre_painB6, 121, fnum::ad_hogre_painB7, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB6
	{fnum::ad_hogre_painB7, 122, fnum::ad_hogre_painB8, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB7
	{fnum::ad_hogre_painB8, 123, fnum::ad_hogre_painB9, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB8
	{fnum::ad_hogre_painB9, 124, fnum::ad_hogre_painB10, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB9
	{fnum::ad_hogre_painB10, 125, fnum::ad_hogre_painB11, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB10
	{fnum::ad_hogre_painB11, 126, fnum::ad_hogre_painB12, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB11
	{fnum::ad_hogre_painB12, 127, fnum::ad_hogre_painB13, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB12
	{fnum::ad_hogre_painB13, 128, fnum::ad_hogre_run1, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_forward (self, 2.0f); }}, // $painB13

	// ad/ad_mon_hogre.qc:238
	{fnum::ad_hogre_painC1, 129, fnum::ad_hogre_painC2, [] (Ent self) { qc::ad_ai_pain (self, 5.0f); }}, // $painC1
	{fnum::ad_hogre_painC2, 130, fnum::ad_hogre_painC3, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painC2
	{fnum::ad_hogre_painC3, 131, fnum::ad_hogre_painC4}, // $painC3
	{fnum::ad_hogre_painC4, 132, fnum::ad_hogre_painC5}, // $painC4
	{fnum::ad_hogre_painC5, 133, fnum::ad_hogre_painC6, [] (Ent self) { qc::ad_hogre_sound (self, 3.0f); }}, // $painC5; Ogre hits floor
	{fnum::ad_hogre_painC6, 134, fnum::ad_hogre_painC7}, // $painC6
	{fnum::ad_hogre_painC7, 135, fnum::ad_hogre_painC8}, // $painC7
	{fnum::ad_hogre_painC8, 136, fnum::ad_hogre_painC9}, // $painC8
	{fnum::ad_hogre_painC9, 137, fnum::ad_hogre_painC10}, // $painC9
	{fnum::ad_hogre_painC10, 138, fnum::ad_hogre_painC11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painC10
	{fnum::ad_hogre_painC11, 139, fnum::ad_hogre_painC12}, // $painC11
	{fnum::ad_hogre_painC12, 140, fnum::ad_hogre_painC13}, // $painC12
	{fnum::ad_hogre_painC13, 141, fnum::ad_hogre_painC14, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_forward (self, 3.0f); }}, // $painC13
	{fnum::ad_hogre_painC14, 142, fnum::ad_hogre_painC15, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $painC14
	{fnum::ad_hogre_painC15, 143, fnum::ad_hogre_painC16, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $painC15
	{fnum::ad_hogre_painC16, 144, fnum::ad_hogre_painC17, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $painC16
	{fnum::ad_hogre_painC17, 145, fnum::ad_hogre_run1, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $painC17

	// ad/ad_mon_hogre.qc:299
	{fnum::ad_hogre_dieS1, 154, fnum::ad_hogre_dieS2, [] (Ent self) { qc::ad_ai_forward (self, 14.0f); }}, // $deathS1
	{fnum::ad_hogre_dieS2, 155, fnum::ad_hogre_dieS3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 14.0f); }}, // $deathS2
	{fnum::ad_hogre_dieS3, 156, fnum::ad_hogre_dieS4, ad_hogre_dieS3_act}, // $deathS3
	{fnum::ad_hogre_dieS4, 157, fnum::ad_hogre_dieS5, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathS4
	{fnum::ad_hogre_dieS5, 158, fnum::ad_hogre_dieS6, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathS5
	{fnum::ad_hogre_dieS6, 159, fnum::ad_hogre_dieS7, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathS6
	{fnum::ad_hogre_dieS7, 160, fnum::ad_hogre_dieS8}, // $deathS7
	{fnum::ad_hogre_dieS8, 161, fnum::ad_hogre_dieS9, [] (Ent self) { qc::ad_hogre_sound (self, 3.0f); }}, // $deathS8; Chainsaw hits floor
	{fnum::ad_hogre_dieS9, 162, fnum::ad_hogre_dieS10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathS9
	{fnum::ad_hogre_dieS10, 163, fnum::ad_hogre_dieS10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathS10

	// ad/ad_mon_hogre.qc:314
	{fnum::ad_hogre_dieA1, 164, fnum::ad_hogre_dieA2, [] (Ent self) { qc::ad_ai_forward (self, 14.0f); }}, // $deathA1
	{fnum::ad_hogre_dieA2, 165, fnum::ad_hogre_dieA3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 14.0f); }}, // $deathA2
	{fnum::ad_hogre_dieA3, 166, fnum::ad_hogre_dieA4, ad_hogre_dieA3_act}, // $deathA3
	{fnum::ad_hogre_dieA4, 167, fnum::ad_hogre_dieA5, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathA4
	{fnum::ad_hogre_dieA5, 168, fnum::ad_hogre_dieA6, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathA5
	{fnum::ad_hogre_dieA6, 169, fnum::ad_hogre_dieA7, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathA6
	{fnum::ad_hogre_dieA7, 170, fnum::ad_hogre_dieA8}, // $deathA7
	{fnum::ad_hogre_dieA8, 171, fnum::ad_hogre_dieA9, [] (Ent self) { qc::ad_hogre_sound (self, 3.0f); }}, // $deathA8; Chainsaw hits floor
	{fnum::ad_hogre_dieA9, 172, fnum::ad_hogre_dieA10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathA9
	{fnum::ad_hogre_dieA10, 173, fnum::ad_hogre_dieA10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathA10

	// ad/ad_mon_hogre.qc:329
	{fnum::ad_hogre_dieB1, 174, fnum::ad_hogre_dieB2, [] (Ent self) { qc::ad_ai_back (self, 4.0f); }}, // $deathB1
	{fnum::ad_hogre_dieB2, 175, fnum::ad_hogre_dieB3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_back (game::self (), 10.0f); }}, // $deathB2
	{fnum::ad_hogre_dieB3, 176, fnum::ad_hogre_dieB4, ad_hogre_dieB3_act}, // $deathB3
	{fnum::ad_hogre_dieB4, 177, fnum::ad_hogre_dieB5, [] (Ent self) { qc::ad_ai_back (self, 1.0f); }}, // $deathB4
	{fnum::ad_hogre_dieB5, 178, fnum::ad_hogre_dieB6}, // $deathB5
	{fnum::ad_hogre_dieB6, 179, fnum::ad_hogre_dieB7}, // $deathB6
	{fnum::ad_hogre_dieB7, 180, fnum::ad_hogre_dieB8, [] (Ent self) { qc::ad_ai_back (self, 1.0f); }}, // $deathB7
	{fnum::ad_hogre_dieB8, 181, fnum::ad_hogre_dieB9, [] (Ent self) { qc::ad_ai_back (self, 1.0f); }}, // $deathB8
	{fnum::ad_hogre_dieB9, 182, fnum::ad_hogre_dieB10, [] (Ent self) { qc::ad_hogre_sound (self, 3.0f); }}, // $deathB9; Chainsaw
	{fnum::ad_hogre_dieB10, 183, fnum::ad_hogre_dieB11}, // $deathB10
	{fnum::ad_hogre_dieB11, 184, fnum::ad_hogre_dieB12}, // $deathB11
	{fnum::ad_hogre_dieB12, 185, fnum::ad_hogre_dieB13}, // $deathB12
	{fnum::ad_hogre_dieB13, 186, fnum::ad_hogre_dieB14, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathB13
	{fnum::ad_hogre_dieB14, 187, fnum::ad_hogre_dieB14, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathB14

	// ad/ad_mon_hogre.qc:374
	{fnum::ad_hogre_wakeup1a, 60, fnum::ad_hogre_wakeup2a, [] (Ent self) { qc::ad_monster_sightsound (self); }}, // $smash7

	// ad/ad_mon_hogre.qc:375
	{fnum::ad_hogre_wakeup2a, 59, fnum::ad_hogre_wakeup3a}, // $smash6

	// ad/ad_mon_hogre.qc:376
	{fnum::ad_hogre_wakeup3a, 61, fnum::ad_hogre_wakeup4a}, // $smash8

	// ad/ad_mon_hogre.qc:377
	{fnum::ad_hogre_wakeup4a, 62, fnum::ad_hogre_wakeup5a}, // $smash9

	// ad/ad_mon_hogre.qc:378
	{fnum::ad_hogre_wakeup5a, 63, fnum::ad_hogre_wakeup6a}, // $smash10

	// ad/ad_mon_hogre.qc:379
	{fnum::ad_hogre_wakeup6a, 64, fnum::ad_hogre_wakeup7a}, // $smash11

	// ad/ad_mon_hogre.qc:380
	{fnum::ad_hogre_wakeup7a, 65, fnum::ad_hogre_wakeup8a}, // $smash12

	// ad/ad_mon_hogre.qc:381
	{fnum::ad_hogre_wakeup8a, 66, fnum::ad_hogre_wakeup9a}, // $smash13

	// ad/ad_mon_hogre.qc:382
	{fnum::ad_hogre_wakeup9a, 67, fnum::ad_hogre_run1}, // $smash14

	// ad/ad_mon_hogre.qc:384
	{fnum::ad_hogre_wakeup1b, 74, fnum::ad_hogre_wakeup2b, [] (Ent self) { qc::ad_monster_sightsound (self); }}, // $thrust7

	// ad/ad_mon_hogre.qc:385
	{fnum::ad_hogre_wakeup2b, 73, fnum::ad_hogre_wakeup3b}, // $thrust6

	// ad/ad_mon_hogre.qc:386
	{fnum::ad_hogre_wakeup3b, 75, fnum::ad_hogre_wakeup4b}, // $thrust8

	// ad/ad_mon_hogre.qc:387
	{fnum::ad_hogre_wakeup4b, 76, fnum::ad_hogre_wakeup5b}, // $thrust9

	// ad/ad_mon_hogre.qc:388
	{fnum::ad_hogre_wakeup5b, 77, fnum::ad_hogre_wakeup6b}, // $thrust10

	// ad/ad_mon_hogre.qc:389
	{fnum::ad_hogre_wakeup6b, 78, fnum::ad_hogre_wakeup7b}, // $thrust11

	// ad/ad_mon_hogre.qc:390
	{fnum::ad_hogre_wakeup7b, 79, fnum::ad_hogre_wakeup8b}, // $thrust12

	// ad/ad_mon_hogre.qc:391
	{fnum::ad_hogre_wakeup8b, 80, fnum::ad_hogre_wakeup9b}, // $thrust13

	// ad/ad_mon_hogre.qc:392
	{fnum::ad_hogre_wakeup9b, 81, fnum::ad_hogre_run1}, // $thrust14
};
// clang-format on
extern const game::FrameTable ad_mon_hogre_frames {frames_ad_mon_hogre, (int)Q_COUNTOF (frames_ad_mon_hogre)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hogre_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_melee (game::self ());
	QCPP_DONEG ();
}
void ad_hogre_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hogre_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_die ();
	QCPP_DONEG ();
}
void ad_hogre_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_hogre_wakeup1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogre_wakeup1 ();
	QCPP_DONEG ();
}
void ad_monster_hogre ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hogre ();
	QCPP_DONEG ();
}
} // namespace qct
