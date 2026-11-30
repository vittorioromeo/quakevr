// ad_mon_skullwiz.cpp -- the game code of QuakeC's ad/ad_mon_skullwiz.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_skullwiz.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_mon.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_skullwiz.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int targetname = 91;
constexpr int velocity_z = 18;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int vectoyaw = 12;
constexpr int traceline = 15;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int spawn = 13;
constexpr int dprint = 22;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_skullw_stand1 = 17064;
constexpr int ad_skullw_stand2 = 17065;
constexpr int ad_skullw_stand3 = 17066;
constexpr int ad_skullw_stand4 = 17067;
constexpr int ad_skullw_stand5 = 17068;
constexpr int ad_skullw_stand6 = 17069;
constexpr int ad_skullw_stand7 = 17070;
constexpr int ad_skullw_stand8 = 17071;
constexpr int ad_skullw_stand9 = 17072;
constexpr int ad_skullw_stand10 = 17073;
constexpr int ad_skullw_stand11 = 17074;
constexpr int ad_skullw_stand12 = 17075;
constexpr int ad_skullw_stand13 = 17076;
constexpr int ad_skullw_stand14 = 17077;
constexpr int ad_skullw_walk1 = 17078;
constexpr int ad_skullw_walk2 = 17079;
constexpr int ad_skullw_walk3 = 17080;
constexpr int ad_skullw_walk4 = 17081;
constexpr int ad_skullw_walk5 = 17082;
constexpr int ad_skullw_walk6 = 17083;
constexpr int ad_skullw_walk7 = 17084;
constexpr int ad_skullw_walk8 = 17085;
constexpr int ad_skullw_walk9 = 17086;
constexpr int ad_skullw_walk10 = 17087;
constexpr int ad_skullw_walk11 = 17088;
constexpr int ad_skullw_walk12 = 17089;
constexpr int ad_skullw_walk13 = 17090;
constexpr int ad_skullw_walk14 = 17091;
constexpr int ad_skullw_walk15 = 17092;
constexpr int ad_skullw_walk16 = 17093;
constexpr int ad_skullw_transA1 = 17094;
constexpr int ad_skullw_transA2 = 17095;
constexpr int ad_skullw_transA3 = 17096;
constexpr int ad_skullw_transA4 = 17097;
constexpr int ad_skullw_transB1 = 17098;
constexpr int ad_skullw_transB2 = 17099;
constexpr int ad_skullw_transB3 = 17100;
constexpr int ad_skullw_stand = 17101;
constexpr int ad_skullw_walk = 17102;
constexpr int ad_skullw_run1 = 17103;
constexpr int ad_skullw_run2 = 17104;
constexpr int ad_skullw_run3 = 17105;
constexpr int ad_skullw_run4 = 17106;
constexpr int ad_skullw_run5 = 17107;
constexpr int ad_skullw_run6 = 17108;
constexpr int ad_skullw_run7 = 17109;
constexpr int ad_skullw_run8 = 17110;
constexpr int ad_skullw_run9 = 17111;
constexpr int ad_skullw_run10 = 17112;
constexpr int ad_skullw_run11 = 17113;
constexpr int ad_skullw_run12 = 17114;
constexpr int ad_skullw_run13 = 17115;
constexpr int ad_skullw_run14 = 17116;
constexpr int ad_skullw_tfin1 = 17117;
constexpr int ad_skullw_tfin2 = 17118;
constexpr int ad_skullw_tfin3 = 17119;
constexpr int ad_skullw_tfin4 = 17120;
constexpr int ad_skullw_tfin5 = 17121;
constexpr int ad_skullw_blink = 17122;
constexpr int ad_skullw_waitforlink = 17123;
constexpr int ad_skullw_checkblinklist = 17124;
constexpr int ad_skullw_tele1 = 17125;
constexpr int ad_skullw_tele2 = 17126;
constexpr int ad_skullw_tele3 = 17127;
constexpr int ad_skullw_tele4 = 17128;
constexpr int ad_skullw_tele6 = 17129;
constexpr int ad_skullw_tele8 = 17130;
constexpr int ad_skullw_tele9 = 17131;
constexpr int ad_skullw_tele10 = 17132;
constexpr int ad_skullw_tele11 = 17133;
constexpr int ad_skullw_tele12 = 17134;
constexpr int ad_skullw_tele13 = 17135;
constexpr int ad_skullw_fire = 17136;
constexpr int ad_skullw_attack1 = 17137;
constexpr int ad_skullw_attack2 = 17138;
constexpr int ad_skullw_attack3 = 17139;
constexpr int ad_skullw_attack4 = 17140;
constexpr int ad_skullw_attack5 = 17141;
constexpr int ad_skullw_attack6 = 17142;
constexpr int ad_skullw_attack7 = 17143;
constexpr int ad_skullw_attack8 = 17144;
constexpr int ad_skullw_poison_touch = 17145;
constexpr int ad_skullw_poison_think = 17146;
constexpr int ad_skullw_guardian = 17147;
constexpr int ad_skullw_create_attachment = 17148;
constexpr int ad_skullw_finish_attachment = 17149;
constexpr int ad_skullw_remove_attachment = 17150;
constexpr int ad_skullw_sumball = 17151;
constexpr int ad_skullw_summon1 = 17152;
constexpr int ad_skullw_summon2 = 17153;
constexpr int ad_skullw_summon3 = 17154;
constexpr int ad_skullw_summon4 = 17155;
constexpr int ad_skullw_summon5 = 17156;
constexpr int ad_skullw_summon6 = 17157;
constexpr int ad_skullw_summon7 = 17158;
constexpr int ad_skullw_summon8 = 17159;
constexpr int ad_skullw_summon9 = 17160;
constexpr int ad_skullw_summon10 = 17161;
constexpr int ad_skullw_summon11 = 17162;
constexpr int ad_skullw_summon12 = 17163;
constexpr int ad_skullw_summon13 = 17164;
constexpr int ad_skullw_summon14 = 17165;
constexpr int ad_skullw_summon15 = 17166;
constexpr int ad_skullw_magic = 17167;
constexpr int ad_skullw_phased = 17168;
constexpr int ad_skullw_wakeup = 17169;
constexpr int ad_skullw_painA1 = 17170;
constexpr int ad_skullw_painA2 = 17171;
constexpr int ad_skullw_painA3 = 17172;
constexpr int ad_skullw_painA4 = 17173;
constexpr int ad_skullw_painA5 = 17174;
constexpr int ad_skullw_painA6 = 17175;
constexpr int ad_skullw_painB1 = 17176;
constexpr int ad_skullw_painB3 = 17177;
constexpr int ad_skullw_painB4 = 17178;
constexpr int ad_skullw_painB5 = 17179;
constexpr int ad_skullw_painB6 = 17180;
constexpr int ad_skullw_painB7 = 17181;
constexpr int ad_skullw_painB8 = 17182;
constexpr int ad_skullw_painB9 = 17183;
constexpr int ad_skullw_painB10 = 17184;
constexpr int ad_skullw_painB11 = 17185;
constexpr int ad_skullw_pain = 17186;
constexpr int ad_skullw_fadeaway = 17187;
constexpr int ad_skullw_explode = 17188;
constexpr int ad_skullw_death1 = 17189;
constexpr int ad_skullw_death2 = 17190;
constexpr int ad_skullw_death3 = 17191;
constexpr int ad_skullw_death4 = 17192;
constexpr int ad_skullw_death5 = 17193;
constexpr int ad_skullw_death6 = 17194;
constexpr int ad_skullw_death7 = 17195;
constexpr int ad_skullw_death8 = 17196;
constexpr int ad_skullw_death9 = 17197;
constexpr int ad_skullw_death10 = 17198;
constexpr int ad_skullw_death11 = 17199;
constexpr int ad_skullw_death12 = 17200;
constexpr int ad_skullw_death13 = 17201;
constexpr int ad_skullw_death14 = 17202;
constexpr int ad_skullw_die = 17203;
constexpr int ad_monster_skullwiz = 17204;
constexpr int ad_info_skullwiz_link = 17205;
constexpr int ad_info_skullwiz_destination = 17206;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_skullwiz.qc:58
void ad_skullw_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand1, 4);
	// void() ad_skullw_stand1 =[ $stand1, ad_skullw_stand2 ] {
	QCPP_STATE(106.0f, G->ad_skullw_stand2);
	// self.ad_idlebusy=ad_SKULLW_STAND; ad_monster_idle_sound();ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	qc::ad_monster_idle_sound();
	qc::ad_ai_stand();
}

// ad/ad_mon_skullwiz.qc:60
void ad_skullw_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand2, 2);
	// void() ad_skullw_stand2 =[ $stand18, ad_skullw_stand3 ] {ad_ai_stand();};
	QCPP_STATE(123.0f, G->ad_skullw_stand3);
	QCPP_CALL(581993, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:61
void ad_skullw_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand3, 2);
	// void() ad_skullw_stand3 =[ $stand16, ad_skullw_stand4 ] {ad_ai_stand();};
	QCPP_STATE(121.0f, G->ad_skullw_stand4);
	QCPP_CALL(581996, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:62
void ad_skullw_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand4, 2);
	// void() ad_skullw_stand4 =[ $stand14, ad_skullw_stand5 ] {ad_ai_stand();};
	QCPP_STATE(119.0f, G->ad_skullw_stand5);
	QCPP_CALL(581999, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:63
void ad_skullw_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand5, 2);
	// void() ad_skullw_stand5 =[ $stand12, ad_skullw_stand6 ] {ad_ai_stand();};
	QCPP_STATE(117.0f, G->ad_skullw_stand6);
	QCPP_CALL(582002, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:64
void ad_skullw_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand6, 2);
	// void() ad_skullw_stand6 =[ $stand3, ad_skullw_stand7 ] {ad_ai_stand();};
	QCPP_STATE(108.0f, G->ad_skullw_stand7);
	QCPP_CALL(582005, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:65
void ad_skullw_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand7, 2);
	// void() ad_skullw_stand7 =[ $stand5, ad_skullw_stand8 ] {ad_ai_stand();};
	QCPP_STATE(110.0f, G->ad_skullw_stand8);
	QCPP_CALL(582008, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:66
void ad_skullw_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand8, 2);
	// void() ad_skullw_stand8 =[ $stand7, ad_skullw_stand9 ] {ad_ai_stand();};
	QCPP_STATE(112.0f, G->ad_skullw_stand9);
	QCPP_CALL(582011, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:67
void ad_skullw_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand9, 2);
	// void() ad_skullw_stand9 =[ $stand9, ad_skullw_stand10 ] {ad_ai_stand();};
	QCPP_STATE(114.0f, G->ad_skullw_stand10);
	QCPP_CALL(582014, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:68
void ad_skullw_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand10, 2);
	// void() ad_skullw_stand10 =[ $stand11, ad_skullw_stand11 ] {ad_ai_stand();};
	QCPP_STATE(116.0f, G->ad_skullw_stand11);
	QCPP_CALL(582017, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:69
void ad_skullw_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand11, 2);
	// void() ad_skullw_stand11 =[ $stand13, ad_skullw_stand12 ] {ad_ai_stand();};
	QCPP_STATE(118.0f, G->ad_skullw_stand12);
	QCPP_CALL(582020, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:70
void ad_skullw_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand12, 2);
	// void() ad_skullw_stand12 =[ $stand15, ad_skullw_stand13 ] {ad_ai_stand();};
	QCPP_STATE(120.0f, G->ad_skullw_stand13);
	QCPP_CALL(582023, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:71
void ad_skullw_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand13, 2);
	// void() ad_skullw_stand13 =[ $stand17, ad_skullw_stand14 ] {ad_ai_stand();};
	QCPP_STATE(122.0f, G->ad_skullw_stand14);
	QCPP_CALL(582026, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:72
void ad_skullw_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand14, 2);
	// void() ad_skullw_stand14 =[ $stand19, ad_skullw_stand1 ] {ad_ai_stand();};
	QCPP_STATE(124.0f, G->ad_skullw_stand1);
	QCPP_CALL(582029, 0, qct::ad_ai_stand);
}

// ad/ad_mon_skullwiz.qc:75
void ad_skullw_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk1, 3);
	// void() ad_skullw_walk1 =[ $walk1,  ad_skullw_walk2 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(125.0f, G->ad_skullw_walk2);
	qc::ad_monster_footstep(G->cVR_OffHand);
	// self.ad_idlebusy=ad_SKULLW_WALK; ad_monster_idle_sound();ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, G->VR_ATT_DAGGER_);
	qc::ad_monster_idle_sound();
	qc::ad_ai_walk(2.0f);
}

// ad/ad_mon_skullwiz.qc:77
void ad_skullw_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk2, 3);
	// void() ad_skullw_walk2 =[ $walk3,  ad_skullw_walk3 ] {ad_ai_walk(5);};
	QCPP_STATE(127.0f, G->ad_skullw_walk3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(582042, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:78
void ad_skullw_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk3, 3);
	// void() ad_skullw_walk3 =[ $walk4,  ad_skullw_walk4 ] {ad_ai_walk(5);};
	QCPP_STATE(128.0f, G->ad_skullw_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(582046, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:79
void ad_skullw_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk4, 3);
	// void() ad_skullw_walk4 =[ $walk5,  ad_skullw_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(129.0f, G->ad_skullw_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(582050, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:80
void ad_skullw_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk5, 3);
	// void() ad_skullw_walk5 =[ $walk7,  ad_skullw_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(131.0f, G->ad_skullw_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(582054, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:81
void ad_skullw_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk6, 3);
	// void() ad_skullw_walk6 =[ $walk8,  ad_skullw_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(132.0f, G->ad_skullw_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582058, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:82
void ad_skullw_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk7, 3);
	// void() ad_skullw_walk7 =[ $walk9,  ad_skullw_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(133.0f, G->ad_skullw_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582062, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:83
void ad_skullw_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk8, 3);
	// void() ad_skullw_walk8 =[ $walk11, ad_skullw_walk9 ] {ad_ai_walk(2);};
	QCPP_STATE(135.0f, G->ad_skullw_walk9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582066, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:84
void ad_skullw_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk9, 3);
	// void() ad_skullw_walk9 =[ $walk12, ad_skullw_walk10 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(2);};
	QCPP_STATE(136.0f, G->ad_skullw_walk10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(582070, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582072, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:85
void ad_skullw_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk10, 3);
	// void() ad_skullw_walk10 =[ $walk13, ad_skullw_walk11 ] {ad_ai_walk(5);};
	QCPP_STATE(137.0f, G->ad_skullw_walk11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(582076, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:86
void ad_skullw_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk11, 3);
	// void() ad_skullw_walk11 =[ $walk15, ad_skullw_walk12 ] {ad_ai_walk(5);};
	QCPP_STATE(139.0f, G->ad_skullw_walk12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(582080, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:87
void ad_skullw_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk12, 3);
	// void() ad_skullw_walk12 =[ $walk16, ad_skullw_walk13 ] {ad_ai_walk(4);};
	QCPP_STATE(140.0f, G->ad_skullw_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(582084, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:88
void ad_skullw_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk13, 3);
	// void() ad_skullw_walk13 =[ $walk17, ad_skullw_walk14 ] {ad_ai_walk(4);};
	QCPP_STATE(141.0f, G->ad_skullw_walk14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(582088, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:89
void ad_skullw_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk14, 3);
	// void() ad_skullw_walk14 =[ $walk19, ad_skullw_walk15 ] {ad_ai_walk(2);};
	QCPP_STATE(143.0f, G->ad_skullw_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582092, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:90
void ad_skullw_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk15, 3);
	// void() ad_skullw_walk15 =[ $walk20, ad_skullw_walk16 ] {ad_ai_walk(2);};
	QCPP_STATE(144.0f, G->ad_skullw_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582096, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:91
void ad_skullw_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk16, 3);
	// void() ad_skullw_walk16 =[ $walk22, ad_skullw_walk1 ] {ad_ai_walk(3);};
	QCPP_STATE(146.0f, G->ad_skullw_walk1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(582100, 1, qct::ad_ai_walk);
}

// ad/ad_mon_skullwiz.qc:95
void ad_skullw_transA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_transA1, 2);
	// void() ad_skullw_transA1 =[ $transA5, ad_skullw_transA2 ] {};
	QCPP_STATE(61.0f, G->ad_skullw_transA2);
}

// ad/ad_mon_skullwiz.qc:96
void ad_skullw_transA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_transA2, 2);
	// void() ad_skullw_transA2 =[ $transA7, ad_skullw_transA3 ] {};
	QCPP_STATE(63.0f, G->ad_skullw_transA3);
}

// ad/ad_mon_skullwiz.qc:97
void ad_skullw_transA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_transA3, 2);
	// void() ad_skullw_transA3 =[ $transA9, ad_skullw_transA4 ] {};
	QCPP_STATE(65.0f, G->ad_skullw_transA4);
}

// ad/ad_mon_skullwiz.qc:98
void ad_skullw_transA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_transA4, 2);
	// void() ad_skullw_transA4 =[ $transA11, ad_skullw_stand1 ] {};
	QCPP_STATE(67.0f, G->ad_skullw_stand1);
}

// ad/ad_mon_skullwiz.qc:101
void ad_skullw_transB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_transB1, 2);
	// void() ad_skullw_transB1 =[ $transB3, ad_skullw_transB2 ] {};
	QCPP_STATE(101.0f, G->ad_skullw_transB2);
}

// ad/ad_mon_skullwiz.qc:102
void ad_skullw_transB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_transB2, 2);
	// void() ad_skullw_transB2 =[ $transB5, ad_skullw_transB3 ] {};
	QCPP_STATE(103.0f, G->ad_skullw_transB3);
}

// ad/ad_mon_skullwiz.qc:103
void ad_skullw_transB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_transB3, 2);
	// void() ad_skullw_transB3 =[ $transB7, ad_skullw_walk1 ] {};
	QCPP_STATE(105.0f, G->ad_skullw_walk1);
}

// ad/ad_mon_skullwiz.qc:107
void ad_skullw_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand, 3);
	// if (self.ad_idlebusy == ad_SKULLW_WALK) ad_skullw_transA1();
	if (E(G->self)->ad_idlebusy == G->VR_ATT_DAGGER_)
	{
		qc::ad_skullw_transA1();
		// };
		return;
	}
	// else ad_skullw_stand1();
	qc::ad_skullw_stand1();
	// };
}

// ad/ad_mon_skullwiz.qc:114
void ad_skullw_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk, 3);
	// if (self.ad_idlebusy == ad_SKULLW_STAND) ad_skullw_transB1();
	if (E(G->self)->ad_idlebusy == G->TRUE_)
	{
		qc::ad_skullw_transB1();
		// };
		return;
	}
	// else ad_skullw_walk1();
	qc::ad_skullw_walk1();
	// };
}

// ad/ad_mon_skullwiz.qc:120
void ad_skullw_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run1, 2);
	// void() ad_skullw_run1 =[ $stand1,  ad_skullw_run2 ] {ad_ai_face();
	QCPP_STATE(106.0f, G->ad_skullw_run2);
	QCPP_CALL(582131, 0, qct::ad_ai_face);
	// ad_monster_idle_sound();ad_ai_run(0);};
	QCPP_CALL(582132, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582134, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:122
void ad_skullw_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run2, 2);
	// void() ad_skullw_run2 =[ $stand18,  ad_skullw_run3 ] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(123.0f, G->ad_skullw_run3);
	QCPP_CALL(582137, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582139, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:123
void ad_skullw_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run3, 3);
	// void() ad_skullw_run3 =[ $stand16,  ad_skullw_run4 ] {ad_ai_run(0);};
	QCPP_STATE(121.0f, G->ad_skullw_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582143, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:124
void ad_skullw_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run4, 3);
	// void() ad_skullw_run4 =[ $stand14,  ad_skullw_run5 ] {ad_ai_run(0);};
	QCPP_STATE(119.0f, G->ad_skullw_run5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582147, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:125
void ad_skullw_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run5, 2);
	// void() ad_skullw_run5 =[ $stand12,  ad_skullw_run6 ] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(117.0f, G->ad_skullw_run6);
	QCPP_CALL(582150, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582152, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:126
void ad_skullw_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run6, 2);
	// void() ad_skullw_run6 =[ $stand3,  ad_skullw_run7 ] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(108.0f, G->ad_skullw_run7);
	QCPP_CALL(582155, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582157, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:127
void ad_skullw_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run7, 3);
	// void() ad_skullw_run7 =[ $stand5,  ad_skullw_run8 ] {ad_ai_run(0);};
	QCPP_STATE(110.0f, G->ad_skullw_run8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582161, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:128
void ad_skullw_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run8, 3);
	// void() ad_skullw_run8 =[ $stand7,  ad_skullw_run9 ] {ad_ai_run(0);};
	QCPP_STATE(112.0f, G->ad_skullw_run9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582165, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:129
void ad_skullw_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run9, 2);
	// void() ad_skullw_run9 =[ $stand9,  ad_skullw_run10] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(114.0f, G->ad_skullw_run10);
	QCPP_CALL(582168, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582170, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:130
void ad_skullw_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run10, 2);
	// void() ad_skullw_run10=[ $stand11,  ad_skullw_run11] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(116.0f, G->ad_skullw_run11);
	QCPP_CALL(582173, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582175, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:131
void ad_skullw_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run11, 3);
	// void() ad_skullw_run11=[ $stand13,  ad_skullw_run12] {ad_ai_run(0);};
	QCPP_STATE(118.0f, G->ad_skullw_run12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582179, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:132
void ad_skullw_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run12, 3);
	// void() ad_skullw_run12=[ $stand15,  ad_skullw_run13] {ad_ai_run(0);};
	QCPP_STATE(120.0f, G->ad_skullw_run13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582183, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:133
void ad_skullw_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run13, 3);
	// void() ad_skullw_run13=[ $stand17,  ad_skullw_run14] {ad_ai_run(0);};
	QCPP_STATE(122.0f, G->ad_skullw_run14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582187, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:134
void ad_skullw_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_run14, 3);
	// void() ad_skullw_run14=[ $stand19,  ad_skullw_run1 ] {ad_ai_run(0);};
	QCPP_STATE(124.0f, G->ad_skullw_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582191, 1, qct::ad_ai_run);
}

// ad/ad_mon_skullwiz.qc:139
void ad_skullw_tfin1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tfin1, 8);
	const Ent self = game::self ();
	// void() ad_skullw_tfin1 =[ $tele9, ad_skullw_tfin2 ] {
	QCPP_STATE(157.0f, G->ad_skullw_tfin2);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(self->enemy)->origin - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// self.angles_y = self.ideal_yaw;
	QSETF(G->self, fld::angles_y, 582204, self->ideal_yaw);
	// sound (self, ad_CHAN_AUTO, "skullwiz/blinkin.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(69485, "skullwiz/blinkin.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_skullwiz.qc:146
void ad_skullw_tfin2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tfin2, 2);
	// void() ad_skullw_tfin2 =[ $tele7, ad_skullw_tfin3 ] {ad_ai_face();};
	QCPP_STATE(155.0f, G->ad_skullw_tfin3);
	QCPP_CALL(582214, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:147
void ad_skullw_tfin3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tfin3, 2);
	// void() ad_skullw_tfin3 =[ $tele5, ad_skullw_tfin4 ] {ad_ai_face();};
	QCPP_STATE(153.0f, G->ad_skullw_tfin4);
	QCPP_CALL(582217, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:148
void ad_skullw_tfin4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tfin4, 2);
	// void() ad_skullw_tfin4 =[ $tele3, ad_skullw_tfin5 ] {ad_ai_face();};
	QCPP_STATE(151.0f, G->ad_skullw_tfin5);
	QCPP_CALL(582220, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:149
void ad_skullw_tfin5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tfin5, 2);
	const Ent self = game::self ();
	// void() ad_skullw_tfin5 =[ $tele1, ad_skullw_run1 ] {ad_ai_face();
	QCPP_STATE(149.0f, G->ad_skullw_run1);
	qc::ad_ai_face();
	// self.ad_bodyphased = ad_MONAI_SKULLWSOLID;
	self.set (&qfields::ad_bodyphased, G->TRUE_);
	// self.takedamage = ad_DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_skullwiz.qc:157
void ad_skullw_blink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_blink, 16);
	const Ent self = game::self ();
	float ad_dist, ad_edist, ad_blinkfinished, ad_blinkcount;
	int t2;
	glm::vec3 ad_org, ad_org_ofs, ad_angle_vec;
	// ad_blinkfinished = ad_TRUE; ad_blinkcount = 0;
	ad_blinkfinished = G->TRUE_;
	ad_blinkcount = 0.0f;
	// ad_org = ad_angle_vec = ad_org_ofs = '0 0 0';
	ad_org_ofs = glm::vec3(0.0f, 0.0f, 0.0f);
	ad_angle_vec = glm::vec3(0.0f, 0.0f, 0.0f);
	ad_org = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_org_ofs_z = self.height;
	ad_org_ofs.z = self->height;
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// traceline(self.origin, self.origin+ad_org_ofs, ad_TRUE, self);
	QBUILTIN(qb::traceline, self->origin, self->origin + ad_org_ofs, G->TRUE_, G->self);
	// ad_org_ofs = trace_endpos;
	ad_org_ofs = G->trace_endpos;
	// while(ad_blinkfinished) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_blinkfinished != 0.0f)) break;
		// ad_blinkcount = ad_blinkcount + 1;  // next loop
		ad_blinkcount = ad_blinkcount + 1.0f;
		// ad_angle_vec_y = random() * 360;  // Random direction
		ad_angle_vec.y = qbi::random() * 360.0f;
		// makevectors(ad_angle_vec);    // make vector
		QBUILTIN(qb::makevectors, ad_angle_vec);
		// ad_dist = self.ad_distmin + (random() * self.ad_distmax);
		t2 = QI(self->ad_distmin);
		F(OFS_RETURN) = qbi::random();
		ad_dist = QF(t2) + (F(OFS_RETURN) * self->ad_distmax);
		// ad_org = ad_org_ofs + (v_forward * ad_dist);
		ad_org = ad_org_ofs + (G->v_forward * ad_dist);
		// traceline(ad_org_ofs, ad_org, ad_TRUE, self);
		QBUILTIN(qb::traceline, ad_org_ofs, ad_org, G->TRUE_, G->self);
		// ad_dist = vlen(trace_endpos - ad_org_ofs) - 32;
		ad_dist = qbi::vlen(G->trace_endpos - ad_org_ofs) - 32.0f;
		// ad_org = ad_org_ofs + (v_forward * ad_dist);
		ad_org = ad_org_ofs + (G->v_forward * ad_dist);
		// ad_edist = vlen(self.enemy.origin - ad_org);
		ad_edist = qbi::vlen(E(self->enemy)->origin - ad_org);
		// if (ad_edist > ad_MONAI_MELEESKULLW) {
		if (ad_edist > G->QVR_WPNFLAG_SSG_SPENT_)
		{
			// traceline(ad_org, ad_org - '0 0 512', ad_TRUE, self);
			QBUILTIN(qb::traceline, ad_org, ad_org - glm::vec3(0.0f, 0.0f, 512.0f), G->TRUE_, G->self);
			// ad_org = trace_endpos + self.view_ofs;
			ad_org = G->trace_endpos + self->view_ofs;
			// traceline(ad_org, self.origin, ad_TRUE, self);
			QBUILTIN(qb::traceline, ad_org, self->origin, G->TRUE_, G->self);
			// if (trace_fraction == 1) ad_blinkfinished = ad_FALSE;
			if (G->trace_fraction == 1.0f)
			{
				ad_blinkfinished = G->cVR_OffHand;
			}
			// if (ad_blinkcount > 10) {
		}
		if (!(ad_blinkcount > 10.0f)) continue;
		// ad_blinkfinished = ad_FALSE;
		ad_blinkfinished = G->cVR_OffHand;
		// ad_org = self.origin;
		ad_org = self->origin;
	}
	// }
	// self.solid = ad_SOLID_SLIDEBOX;    // Standard monster movement
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// setorigin(self, ad_org);      // move to new location
	QBUILTIN(qb::setorigin, G->self, ad_org);
	// if (!ad_walkmove (0, 0)) {
	t2 = QI(qc::ad_walkmove(0.0f, 0.0f));
	if (!t2)
	{
		// self.solid = ad_SOLID_NOT;     // No world interaction yet
		self.set (&qfields::solid, 0.0f);
		// setmodel(self,"");      // Turn off model
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// setorigin(self, self.oldorigin);  // restore original location
		QBUILTIN(qb::setorigin, G->self, self->oldorigin);
		// self.nextthink = time + 1;    // Keep checking
		self.set (&qfields::nextthink, G->time + 1.0f);
		// self.think = ad_skullw_blink;
		self.set (&qfields::think, G->ad_skullw_blink);
		// };
		return;
	}
	// else ad_skullw_tfin1();
	qc::ad_skullw_tfin1();
	// };
}

// ad/ad_mon_skullwiz.qc:237
void ad_skullw_waitforlink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_waitforlink, 2);
	const Ent self = game::self ();
	float t0;
	int t1;
	// self.nextthink = time + 0.5 + random();
	t0 = G->time + 0.5f;
	t0 = t0 + qbi::random();
	self.set (&qfields::nextthink, t0);
	// self.think = ad_skullw_waitforlink;
	self.set (&qfields::think, G->ad_skullw_waitforlink);
	// setorigin(self, self.ad_movelast.origin); // move to new location
	QBUILTIN(qb::setorigin, G->self, E(self->ad_movelast)->origin);
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F(OFS_RETURN) = qc::ad_range_distance(QI(self->enemy.bits ()), G->cVR_OffHand);
	self.set (&qfields::ad_enemydist, F(OFS_RETURN));
	// if (self.ad_enemydist > self.ad_movelast.distance || self.enemy.health < 1) {
	t1 = QI(E(self->ad_movelast)->distance);
	t0 = self->ad_enemydist > QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(self->enemy)->health < 1.0f);
	}
	if (t0 || QF(t1))
	{
		// self.solid = ad_SOLID_SLIDEBOX;    // Standard monster movement
		self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// setmodel(self, self.mdl);     // Setup model
		QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
		// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
		QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
		// if (!ad_walkmove (0, 0)) {
		t0 = qc::ad_walkmove(0.0f, 0.0f);
		if (!QI(t0))
		{
			// self.solid = ad_SOLID_NOT;     // No world interaction yet
			self.set (&qfields::solid, 0.0f);
			// setmodel(self,"");      // Turn off model
			QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
			// };
			return;
		}
		// else ad_skullw_tfin1();
		qc::ad_skullw_tfin1();
	}
	// };
}

// ad/ad_mon_skullwiz.qc:260
void ad_skullw_checkblinklist ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_checkblinklist, 4);
	const Ent self = game::self ();
	// if (self.ad_movelast.ad_classtype != ad_CT_SKULLTELEPORT) {
	if (E(self->ad_movelast)->ad_classtype != G->ad_CT_SKULLTELEPORT)
	{
		// self.ad_movelast = find(world,targetname,self.ad_target2);
		QBUILTIN(qb::find, G->world, fld::targetname, self->ad_target2.bits ());
		self.set (&qfields::ad_movelast, Ent (I(OFS_RETURN)));
		// if (self.ad_movelast.ad_classtype == ad_CT_SKULLTELEPORT)
		if (E(self->ad_movelast)->ad_classtype == G->ad_CT_SKULLTELEPORT)
		{
			// ad_skullw_waitforlink();
			qc::ad_skullw_waitforlink();
			// else {
			goto s582404;
		}
		// self.ad_target2 = "";
		self.set (&qfields::ad_target2, game::Str (QSTR(53425, "")));
		// ad_skullw_blink();
		qc::ad_skullw_blink();
		// };
		return;
	}
	// self.ad_movelast = self.ad_movelast.enemy;
	self.set (&qfields::ad_movelast, E(self->ad_movelast)->enemy);
	// ad_skullw_waitforlink();
	qc::ad_skullw_waitforlink();
	// };
s582404:
}

// ad/ad_mon_skullwiz.qc:283
void ad_skullw_tele1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele1, 5);
	const Ent self = game::self ();
	float t0;
	// void() ad_skullw_tele1 =[ $spellB3, ad_skullw_tele2    ] {
	QCPP_STATE(86.0f, G->ad_skullw_tele2);
	// self.ad_pain_finished = time + 1;    // no pain during teleportation
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, "skullwiz/blinkspk1.wav", 1, ad_ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69486, "skullwiz/blinkspk1.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_VOICE, "skullwiz/blinkspk2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69487, "skullwiz/blinkspk2.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_skullwiz.qc:288
void ad_skullw_tele2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele2, 2);
	// void() ad_skullw_tele2 =[ $spellB5, ad_skullw_tele3 ] {};
	QCPP_STATE(88.0f, G->ad_skullw_tele3);
}

// ad/ad_mon_skullwiz.qc:289
void ad_skullw_tele3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele3, 2);
	// void() ad_skullw_tele3 =[ $spellB7, ad_skullw_tele4 ] {};
	QCPP_STATE(90.0f, G->ad_skullw_tele4);
}

// ad/ad_mon_skullwiz.qc:290
void ad_skullw_tele4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele4, 2);
	// void() ad_skullw_tele4 =[ $spellB9, ad_skullw_tele6 ] {};
	QCPP_STATE(92.0f, G->ad_skullw_tele6);
}

// ad/ad_mon_skullwiz.qc:291
void ad_skullw_tele6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele6, 2);
	// void() ad_skullw_tele6 =[ $spellB13, ad_skullw_tele8 ] {};
	QCPP_STATE(96.0f, G->ad_skullw_tele8);
}

// ad/ad_mon_skullwiz.qc:292
void ad_skullw_tele8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele8, 13);
	const Ent self = game::self ();
	// void() ad_skullw_tele8 =[ $tele1,  ad_skullw_tele9 ] {
	QCPP_STATE(149.0f, G->ad_skullw_tele9);
	// self.takedamage = ad_DAMAGE_NO; // No damage or impact, phasing out
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.ad_bodyphased = ad_MONAI_SKULLWINVIS;
	self.set (&qfields::ad_bodyphased, G->VR_ATT_DAGGER_);
	// ad_particle_explode(self.origin, 100, 1, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode(self->origin, 100.0f, 1.0f, self->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// sound (self, ad_CHAN_VOICE, "skullwiz/blinkout.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69488, "skullwiz/blinkout.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_skullwiz.qc:299
void ad_skullw_tele9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele9, 2);
	// void() ad_skullw_tele9 =[ $tele3, ad_skullw_tele10 ] {};
	QCPP_STATE(151.0f, G->ad_skullw_tele10);
}

// ad/ad_mon_skullwiz.qc:300
void ad_skullw_tele10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele10, 2);
	// void() ad_skullw_tele10=[ $tele5, ad_skullw_tele11 ] {};
	QCPP_STATE(153.0f, G->ad_skullw_tele11);
}

// ad/ad_mon_skullwiz.qc:301
void ad_skullw_tele11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele11, 2);
	// void() ad_skullw_tele11=[ $tele7, ad_skullw_tele12 ] {};
	QCPP_STATE(155.0f, G->ad_skullw_tele12);
}

// ad/ad_mon_skullwiz.qc:302
void ad_skullw_tele12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele12, 2);
	// void() ad_skullw_tele12=[ $tele9, ad_skullw_tele13 ] {};
	QCPP_STATE(157.0f, G->ad_skullw_tele13);
}

// ad/ad_mon_skullwiz.qc:303
void ad_skullw_tele13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele13, 3);
	const Ent self = game::self ();
	// setmodel(self,"");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// if (self.ad_target2 != "") ad_skullw_checkblinklist();
	if (QI(QCPP_SNE(self->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_skullw_checkblinklist();
		// };
		return;
	}
	// else ad_skullw_blink();
	qc::ad_skullw_blink();
	// };
}

// ad/ad_mon_skullwiz.qc:314
void ad_skullw_fire (glm::vec3 ad_orgofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_fire, 2);
	const Ent self = game::self ();
	int t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "skullwiz/skull1.wav", 1, ad_ATTN_NORM);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69489, "skullwiz/skull1.wav"), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_WEAPON, "skullwiz/skull2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69490, "skullwiz/skull2.wav"), 1.0f, G->TRUE_);
		// ad_ai_face();
	}
	qc::ad_ai_face();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// ad_dir = normalize(self.enemy.origin - ad_org);
	ad_dir = qbi::normalize(E(self->enemy)->origin - ad_org);
	// self.ad_attack_speed = ad_SPEED_SWIZMISSILE + (ad_skill * ad_SPEED_SWIZSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_DEFLECTROCKET + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_SKULLW, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_SKULLW, self->ad_attack_speed);
	// };
}

// ad/ad_mon_skullwiz.qc:334
void ad_skullw_attack1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_attack1, 7);
	// void() ad_skullw_attack1 =[ $spellA3, ad_skullw_attack2    ] {
	QCPP_STATE(71.0f, G->ad_skullw_attack2);
	// sound (self, ad_CHAN_VOICE, "skullwiz/attack.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69491, "skullwiz/attack.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(582528, 5, qct::sound);
}

// ad/ad_mon_skullwiz.qc:336
void ad_skullw_attack2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_attack2, 2);
	// void() ad_skullw_attack2 =[ $spellA5, ad_skullw_attack3 ] {ad_ai_face();};
	QCPP_STATE(73.0f, G->ad_skullw_attack3);
	QCPP_CALL(582531, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:337
void ad_skullw_attack3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_attack3, 2);
	// void() ad_skullw_attack3 =[ $spellA7, ad_skullw_attack4 ] {ad_ai_face();};
	QCPP_STATE(75.0f, G->ad_skullw_attack4);
	QCPP_CALL(582534, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:338
void ad_skullw_attack4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_attack4, 2);
	// void() ad_skullw_attack4 =[ $spellA10, ad_skullw_attack5 ] {ad_ai_face();};
	QCPP_STATE(78.0f, G->ad_skullw_attack5);
	QCPP_CALL(582537, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:339
void ad_skullw_attack5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_attack5, 2);
	// void() ad_skullw_attack5 =[ $spellA11, ad_skullw_attack6 ] {ad_ai_face();};
	QCPP_STATE(79.0f, G->ad_skullw_attack6);
	QCPP_CALL(582540, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:340
void ad_skullw_attack6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_attack6, 4);
	bool t0;
	// void() ad_skullw_attack6 =[ $spellA12, ad_skullw_attack7 ] {
	QCPP_STATE(80.0f, G->ad_skullw_attack7);
	// if (VR_AimCone_Wait(ad_skullw_attack6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_skullw_attack6.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_skullw_fire('30 0 16');};
	qc::ad_skullw_fire(glm::vec3(30.0f, 0.0f, 16.0f));
}

// ad/ad_mon_skullwiz.qc:343
void ad_skullw_attack7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_attack7, 2);
	// void() ad_skullw_attack7 =[ $spellA13, ad_skullw_attack8 ] {};
	QCPP_STATE(81.0f, G->ad_skullw_attack8);
}

// ad/ad_mon_skullwiz.qc:344
void ad_skullw_attack8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_attack8, 2);
	// void() ad_skullw_attack8 =[ $spellA15, ad_skullw_run1  ] {};
	QCPP_STATE(83.0f, G->ad_skullw_run1);
}

// ad/ad_mon_skullwiz.qc:350
void ad_skullw_poison_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_poison_touch, 3);
	const Ent self = game::self ();
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E(G->other)->solid == G->TRUE_)
	{
		return;
	}
	// if (other.ad_classtype == ad_CT_TEMPSTREAM) return;
	if (E(G->other)->ad_classtype == G->ad_CT_TEMPSTREAM)
	{
		return;
	}
	// if (other.health > 0) return;
	if (E(G->other)->health > 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// self.ad_attack_finished = time + 1;
	self.set (&qfields::ad_attack_finished, G->time + 1.0f);
	// self.modelindex = 0;   // Make sure no model
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";
	self.set (&qfields::model, game::Str (QSTR(53425, "")));
	// self.think = ad_SUB_Remove;
	self.set (&qfields::think, G->ad_SUB_Remove);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_skullwiz.qc:365
void ad_skullw_poison_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_poison_think, 3);
	const Ent self = game::self ();
	float t0, t1;
	// self.velocity_z = self.velocity_z + 10 + (random() * 20);
	t0 = self->velocity.z + 10.0f;
	t1 = qbi::random() * 20.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::velocity_z, 582590, t0);
	// self.velocity = self.velocity - (self.velocity * 0.125);
	self.set (&qfields::velocity, self->velocity - (self->velocity * 0.125f));
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (self.frame > self.count) ad_SUB_Remove();
	if (self->frame > self->count)
	{
		qc::ad_SUB_Remove();
		// };
		return;
	}
	// else self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_skullwiz.qc:377
void ad_skullw_guardian ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_guardian, 2);
	float ad_poison_loop, t2;
	glm::vec3 ad_poison_angles, ad_org, ad_dir;
	// if (!self.ad_poisonous) return;
	if (!QI(E(G->self)->ad_poisonous))
	{
		return;
	}
	// ad_entity_remove(self, 1);
	qc::ad_entity_remove(G->self.ofs (), 1.0f);
	// sound (self, ad_CHAN_WEAPON, "skullwiz/poison_hit.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69495, "skullwiz/poison_hit.wav"), 1.0f, G->TRUE_);
	// if (other.takedamage) {
	if (E(G->other)->takedamage != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, ad_DAMAGE_SWIZPOISON, ad_DAMARMOR);
		qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), G->IID_LAVA_NAILGUN_, G->TRUE_);
		// if (other.flags & ad_FL_CLIENT) ad_PoisonDeBuff(other);
		if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			qc::ad_PoisonDeBuff(G->other.ofs ());
		}
		// ad_poison_loop = 0;
	}
	ad_poison_loop = 0.0f;
	// ad_poison_angles = '0 0 0';
	ad_poison_angles = glm::vec3(0.0f, 0.0f, 0.0f);
	// while (ad_poison_loop < 360) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_poison_loop < 360.0f)) break;
		// ad_newmis = spawn();
		G->ad_newmis = Ent (QBUILTINI(qb::spawn));
		// ad_newmis.ad_classtype = ad_CT_TEMPSTREAM;
		Ent (G->ad_newmis).set (&qfields::ad_classtype, G->ad_CT_TEMPSTREAM);
		// ad_newmis.movetype = ad_MOVETYPE_FLY;  // Fly, no gravity
		Ent (G->ad_newmis).set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// ad_newmis.solid = ad_SOLID_TRIGGER;
		Ent (G->ad_newmis).set (&qfields::solid, G->TRUE_);
		// setmodel(ad_newmis, ad_SBURST_POISON);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_POISON);
		// ad_org = self.origin;
		ad_org = E(G->self)->origin;
		// ad_org_z = ad_org_z + (ad_crandom() * 24);
		t2 = qc::ad_crandom() * 24.0f;
		ad_org.z = ad_org.z + t2;
		// setorigin(ad_newmis, ad_org);
		QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
		// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_poison_angles_y = ad_poison_loop;
		ad_poison_angles.y = ad_poison_loop;
		// makevectors(ad_poison_angles);
		QBUILTIN(qb::makevectors, ad_poison_angles);
		// ad_dir = ad_vecrand(0,50,ad_FALSE);
		ad_dir = qc::ad_vecrand(0.0f, 50.0f, G->cVR_OffHand);
		// ad_dir = ad_dir + (v_forward * (400 + random() * 50));
		t2 = qbi::random() * 50.0f;
		ad_dir = ad_dir + (G->v_forward * (400.0f + t2));
		// ad_newmis.velocity = ad_dir;
		Ent (G->ad_newmis).set (&qfields::velocity, ad_dir);
		// ad_newmis.count = 6;
		Ent (G->ad_newmis).set (&qfields::count, 6.0f);
		// ad_newmis.frame = rint(random()*2);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 2.0f);
		Ent (G->ad_newmis).set (&qfields::frame, F(OFS_RETURN));
		// if (ad_engine == ad_ENG_DPEXT) ad_newmis.effects = ad_newmis.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			Ent (G->ad_newmis).set (&qfields::effects, E(G->ad_newmis)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// ad_newmis.think = ad_skullw_poison_think;
		Ent (G->ad_newmis).set (&qfields::think, G->ad_skullw_poison_think);
		// ad_newmis.touch = ad_skullw_poison_touch;
		Ent (G->ad_newmis).set (&qfields::touch, G->ad_skullw_poison_touch);
		// ad_newmis.nextthink = time + 0.1;
		Ent (G->ad_newmis).set (&qfields::nextthink, G->time + 0.100000001f);
		// ad_poison_loop = ad_poison_loop + rint(random()*15);
		ad_poison_loop = ad_poison_loop + qbi::rint(qbi::random() * 15.0f);
	}
	// }
	// };
}

// ad/ad_mon_skullwiz.qc:433
void ad_skullw_create_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_create_attachment, 2);
	const Ent self = game::self ();
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
		// self.ad_attachment.owner = self;
		Ent (self->ad_attachment).set (&qfields::owner, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		Ent (self->ad_attachment).set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = ad_MODEL_PROJ_SWBALL;
		Ent (self->ad_attachment).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_SWBALL));
	}
	// };
}

// ad/ad_mon_skullwiz.qc:445
void ad_skullw_finish_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_finish_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		Ent (self->ad_attachment).set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_skullwiz.qc:454
void ad_skullw_remove_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_remove_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		Ent (self->ad_attachment).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_skullwiz.qc:465
void ad_skullw_sumball (glm::vec3 ad_orgofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_sumball, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, v0;
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
		// setorigin(self.ad_attachment, self.pos2);
		QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->pos2);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), E(self->ad_attachment)->mdl.bits ());
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
		// self.ad_attachment.skin = 0;
		Ent (self->ad_attachment).set (&qfields::skin, 0.0f);
		// self.ad_attachment.alpha = 0.85;
		Ent (self->ad_attachment).set (&qfields::alpha, 0.850000024f);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), ad_org);
	// self.ad_attachment.angles_y = rint(random()*359);
	t0 = self->ad_attachment.bits ();
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(QI(t0), fld::angles_y, 582781, F(OFS_RETURN));
	// self.ad_attachment.frame = ad_dbframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_dbframe);
	// if (self.aflag == ad_TRUE) ad_particle_explode(self.pos2, 3, 1, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);
	if (self->aflag == G->TRUE_)
	{
		qc::ad_particle_explode(self->pos2, 3.0f, 1.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	}
	// };
}

// ad/ad_mon_skullwiz.qc:499
void ad_skullw_summon1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon1, 2);
	const Ent self = game::self ();
	// void() ad_skullw_summon1 =[ $summon1, ad_skullw_summon2 ] {
	QCPP_STATE(15.0f, G->ad_skullw_summon2);
	// ad_ai_face();self.ad_pain_finished = time + 2;};
	qc::ad_ai_face();
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
}

// ad/ad_mon_skullwiz.qc:501
void ad_skullw_summon2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon2, 2);
	// void() ad_skullw_summon2 =[ $summon3, ad_skullw_summon3 ] {
	QCPP_STATE(17.0f, G->ad_skullw_summon3);
	// ad_ai_face();ad_skullw_sumball('22 -2 6',0);};
	QCPP_CALL(582803, 0, qct::ad_ai_face);
	QSETV(OFS_PARM0, glm::vec3(22.0f, -2.0f, 6.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(582806, 2, qct::ad_skullw_sumball);
}

// ad/ad_mon_skullwiz.qc:503
void ad_skullw_summon3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon3, 2);
	// void() ad_skullw_summon3 =[ $summon5, ad_skullw_summon4 ] {
	QCPP_STATE(19.0f, G->ad_skullw_summon4);
	// ad_ai_face(); ad_skullw_sumball('23 -3 7',1);
	QCPP_CALL(582809, 0, qct::ad_ai_face);
	QSETV(OFS_PARM0, glm::vec3(23.0f, -3.0f, 7.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(582812, 2, qct::ad_skullw_sumball);
	// sound (self, ad_CHAN_BODY, "skullwiz/summon.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69502, "skullwiz/summon.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(582818, 5, qct::sound);
	// };
}

// ad/ad_mon_skullwiz.qc:513
void ad_skullw_summon4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon4, 4);
	// void() ad_skullw_summon4 =[ $summon7, ad_skullw_summon5 ] {ad_skullw_sumball('24 -4 9',2);};
	QCPP_STATE(21.0f, G->ad_skullw_summon5);
	QSETV(OFS_PARM0, glm::vec3(24.0f, -4.0f, 9.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(582823, 2, qct::ad_skullw_sumball);
}

// ad/ad_mon_skullwiz.qc:514
void ad_skullw_summon5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon5, 4);
	// void() ad_skullw_summon5 =[ $summon9, ad_skullw_summon6 ] {ad_skullw_sumball('26 -4 10',3);};
	QCPP_STATE(23.0f, G->ad_skullw_summon6);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -4.0f, 10.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(582828, 2, qct::ad_skullw_sumball);
}

// ad/ad_mon_skullwiz.qc:515
void ad_skullw_summon6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon6, 4);
	// void() ad_skullw_summon6 =[ $summon11, ad_skullw_summon7 ] {ad_skullw_sumball('26 -4 12',3);};
	QCPP_STATE(25.0f, G->ad_skullw_summon7);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -4.0f, 12.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(582833, 2, qct::ad_skullw_sumball);
}

// ad/ad_mon_skullwiz.qc:516
void ad_skullw_summon7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon7, 3);
	const Ent self = game::self ();
	glm::vec3 v0;
	// void() ad_skullw_summon7 =[ $summon13, ad_skullw_summon8 ] {
	QCPP_STATE(27.0f, G->ad_skullw_summon8);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.pos1 = self.origin + self.view_ofs + v_forward*64 + v_up*16;
	v0 = self->origin + self->view_ofs;
	v0 = v0 + (G->v_forward * 64.0f);
	self.set (&qfields::pos1, v0 + (G->v_up * 16.0f));
	// self.aflag = ad_find_minionspace(self.pos1);
	F(OFS_RETURN) = qc::ad_find_minionspace(self->pos1);
	self.set (&qfields::aflag, F(OFS_RETURN));
	// if (self.aflag == ad_TRUE) {
	if (self->aflag == G->TRUE_)
	{
		// ad_minion_lostsoul(self.pos1, self.enemy);
		qc::ad_minion_lostsoul(self->pos1, QI(self->enemy.bits ()));
		// self.pos2 = self.pos1 - '0 0 16'; // Where to spawn particles
		self.set (&qfields::pos2, self->pos1 - glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_skullw_sumball('26 -4 14',4);
		qc::ad_skullw_sumball(glm::vec3(26.0f, -4.0f, 14.0f), 4.0f);
	}
	// };
}

// ad/ad_mon_skullwiz.qc:539
void ad_skullw_summon8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon8, 4);
	// void() ad_skullw_summon8 =[ $summon15, ad_skullw_summon9 ] {ad_skullw_sumball('26 -4 16',4);};
	QCPP_STATE(29.0f, G->ad_skullw_summon9);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -4.0f, 16.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(582868, 2, qct::ad_skullw_sumball);
}

// ad/ad_mon_skullwiz.qc:540
void ad_skullw_summon9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon9, 4);
	// void() ad_skullw_summon9 =[ $summon17, ad_skullw_summon10 ] {ad_skullw_sumball('26 -4 19',4);};
	QCPP_STATE(31.0f, G->ad_skullw_summon10);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -4.0f, 19.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(582873, 2, qct::ad_skullw_sumball);
}

// ad/ad_mon_skullwiz.qc:541
void ad_skullw_summon10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon10, 4);
	// void() ad_skullw_summon10 =[ $summon19, ad_skullw_summon11 ] {ad_skullw_sumball('26 -5 23',4);};
	QCPP_STATE(33.0f, G->ad_skullw_summon11);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -5.0f, 23.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(582878, 2, qct::ad_skullw_sumball);
}

// ad/ad_mon_skullwiz.qc:542
void ad_skullw_summon11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon11, 4);
	// void() ad_skullw_summon11 =[ $summon21, ad_skullw_summon12 ] {ad_skullw_sumball('26 -6 30',3);};
	QCPP_STATE(35.0f, G->ad_skullw_summon12);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -6.0f, 30.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(582883, 2, qct::ad_skullw_sumball);
}

// ad/ad_mon_skullwiz.qc:543
void ad_skullw_summon12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon12, 4);
	// void() ad_skullw_summon12 =[ $summon23, ad_skullw_summon13 ] {ad_skullw_sumball('19 -7 32',1);};
	QCPP_STATE(37.0f, G->ad_skullw_summon13);
	QSETV(OFS_PARM0, glm::vec3(19.0f, -7.0f, 32.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(582888, 2, qct::ad_skullw_sumball);
}

// ad/ad_mon_skullwiz.qc:544
void ad_skullw_summon13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon13, 2);
	const Ent self = game::self ();
	// void() ad_skullw_summon13 =[ $summon25, ad_skullw_summon14 ] {ad_skullw_finish_attachment();
	QCPP_STATE(39.0f, G->ad_skullw_summon14);
	qc::ad_skullw_finish_attachment();
	// if (self.aflag == ad_TRUE) ad_particle_explode(self.pos1, 15, 2, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);};
	if (self->aflag == G->TRUE_)
	{
		qc::ad_particle_explode(self->pos1, 15.0f, 2.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	}
}

// ad/ad_mon_skullwiz.qc:546
void ad_skullw_summon14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon14, 2);
	// void() ad_skullw_summon14 =[ $summon27, ad_skullw_summon15 ] {ad_ai_face();};
	QCPP_STATE(41.0f, G->ad_skullw_summon15);
	QCPP_CALL(582903, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:547
void ad_skullw_summon15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_summon15, 2);
	float t0;
	// void() ad_skullw_summon15 =[ $summon29, ad_skullw_run1 ] {
	QCPP_STATE(43.0f, G->ad_skullw_run1);
	// ad_ai_face();ad_SUB_AttackFinished (1 + 2*random());};
	qc::ad_ai_face();
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
}

// ad/ad_mon_skullwiz.qc:554
void ad_skullw_magic ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_magic, 1);
	float t0, t1;
	int ad_miniondef;
	// ad_skullw_create_attachment();
	qc::ad_skullw_create_attachment();
	// if (self.spawnflags & ad_MON_SKULLWIZ_MINIONS && !self.ad_minion_active) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(G->self)->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_skullwizminion");
		ad_miniondef = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57128, "monster_skullwizminion"));
		// if (ad_miniondef.ad_classtype == ad_CT_CACHELOSTSOUL) ad_setup_minionsupport();
		if (E(ad_miniondef)->ad_classtype == G->ad_CT_CACHELOSTSOUL)
		{
			qc::ad_setup_minionsupport();
			// else {
			// dprint("\b[SKULLWIZ]\b Cannot find minion template!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(69530, ".......... Cannot find minion template!\n"));
			// self.spawnflags = self.spawnflags - ad_MON_SKULLWIZ_MINIONS;
			game::self ().set (&qfields::spawnflags, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// if (self.enemy.flags & ad_FL_CLIENT) {
		}
	}
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.spawnflags & ad_MON_SKULLWIZ_MINIONS) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// if (ad_query_minionactive(self) == ad_TRUE) ad_skullw_summon1();
			F(OFS_RETURN) = qc::ad_query_minionactive(G->self.ofs ());
			if (F(OFS_RETURN) == G->TRUE_)
			{
				qc::ad_skullw_summon1();
				// else {
				goto s582962;
			}
			// if (self.ad_minion_baseattack > 0 ) ad_skullw_attack1();
			if (E(G->self)->ad_minion_baseattack > 0.0f)
			{
				qc::ad_skullw_attack1();
				// else ad_skullw_run1();
				goto s582962;
			}
			qc::ad_skullw_run1();
			// else ad_skullw_attack1();
			goto s582962;
		}
		qc::ad_skullw_attack1();
		// };
		return;
	}
	// else ad_skullw_attack1();
	qc::ad_skullw_attack1();
	// };
s582962:
}

// ad/ad_mon_skullwiz.qc:590
void ad_skullw_phased ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_phased, 6);
	float t0;
	// self.nextthink = time + 0.1; // Keep looking for player
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_skullw_phased;  // Keep looping
	game::self ().set (&qfields::think, G->ad_skullw_phased);
	// if (random() < 0.02)
	t0 = qbi::random() < 0.0199999996f;
	if (QI(t0))
	{
		// ad_particle_explode(self.origin, rint(10+random()*10), 1, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
		t0 = qbi::random() * 10.0f;
		F(OFS_RETURN) = qbi::rint(10.0f + t0);
		qc::ad_particle_explode(E(G->self)->origin, F(OFS_RETURN), 1.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	// ad_monster_idle_sound();    // High chance of idle sound
	qc::ad_monster_idle_sound();
	// ad_ai_stand();      // Keep looking
	qc::ad_ai_stand();
	// };
}

// ad/ad_mon_skullwiz.qc:601
void ad_skullw_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_wakeup, 19);
	const Ent self = game::self ();
	int t0;
	// self.ad_th_stand = ad_skullw_stand;
	self.set (&qfields::ad_th_stand, G->ad_skullw_stand);
	// self.ad_th_walk = ad_skullw_walk;
	self.set (&qfields::ad_th_walk, G->ad_skullw_walk);
	// self.ad_th_run = ad_skullw_run1;
	self.set (&qfields::ad_th_run, G->ad_skullw_run1);
	// self.ad_th_missile = ad_skullw_magic;
	self.set (&qfields::ad_th_missile, G->ad_skullw_magic);
	// self.ad_th_melee = ad_skullw_tele1;
	self.set (&qfields::ad_th_melee, G->ad_skullw_tele1);
	// self.ad_th_updmissile = ad_skullw_guardian;
	self.set (&qfields::ad_th_updmissile, G->ad_skullw_guardian);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// if (!ad_walkmove (0, 0)) {
	t0 = QI(qc::ad_walkmove(0.0f, 0.0f));
	if (!t0)
	{
		// self.solid = ad_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// setmodel(self,"");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = ad_skullw_blink;
		self.set (&qfields::think, G->ad_skullw_blink);
		// };
		return;
	}
	// else ad_skullw_tfin1();
	qc::ad_skullw_tfin1();
	// };
}

// ad/ad_mon_skullwiz.qc:629
void ad_skullw_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painA1, 2);
	// void() ad_skullw_painA1 =[ $painA2, ad_skullw_painA2 ] {};
	QCPP_STATE(46.0f, G->ad_skullw_painA2);
}

// ad/ad_mon_skullwiz.qc:630
void ad_skullw_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painA2, 2);
	// void() ad_skullw_painA2 =[ $painA4, ad_skullw_painA3 ] {};
	QCPP_STATE(48.0f, G->ad_skullw_painA3);
}

// ad/ad_mon_skullwiz.qc:631
void ad_skullw_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painA3, 2);
	// void() ad_skullw_painA3 =[ $painA6, ad_skullw_painA4 ] {};
	QCPP_STATE(50.0f, G->ad_skullw_painA4);
}

// ad/ad_mon_skullwiz.qc:632
void ad_skullw_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painA4, 2);
	// void() ad_skullw_painA4 =[ $painA8, ad_skullw_painA5 ] {};
	QCPP_STATE(52.0f, G->ad_skullw_painA5);
}

// ad/ad_mon_skullwiz.qc:633
void ad_skullw_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painA5, 2);
	// void() ad_skullw_painA5 =[ $painA10, ad_skullw_painA6 ] {};
	QCPP_STATE(54.0f, G->ad_skullw_painA6);
}

// ad/ad_mon_skullwiz.qc:634
void ad_skullw_painA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painA6, 2);
	// void() ad_skullw_painA6 =[ $painA12, ad_skullw_run1 ]  {};
	QCPP_STATE(56.0f, G->ad_skullw_run1);
}

// ad/ad_mon_skullwiz.qc:637
void ad_skullw_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB1, 2);
	// void() ad_skullw_painB1 =[ $painA2, ad_skullw_painB3 ] {};
	QCPP_STATE(46.0f, G->ad_skullw_painB3);
}

// ad/ad_mon_skullwiz.qc:638
void ad_skullw_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB3, 2);
	// void() ad_skullw_painB3 =[ $painA3, ad_skullw_painB4 ] {};
	QCPP_STATE(47.0f, G->ad_skullw_painB4);
}

// ad/ad_mon_skullwiz.qc:639
void ad_skullw_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB4, 2);
	// void() ad_skullw_painB4 =[ $painA4, ad_skullw_painB5 ] {};
	QCPP_STATE(48.0f, G->ad_skullw_painB5);
}

// ad/ad_mon_skullwiz.qc:640
void ad_skullw_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB5, 2);
	// void() ad_skullw_painB5 =[ $painA5, ad_skullw_painB6 ] {};
	QCPP_STATE(49.0f, G->ad_skullw_painB6);
}

// ad/ad_mon_skullwiz.qc:641
void ad_skullw_painB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB6, 2);
	// void() ad_skullw_painB6 =[ $painA6, ad_skullw_painB7 ] {};
	QCPP_STATE(50.0f, G->ad_skullw_painB7);
}

// ad/ad_mon_skullwiz.qc:642
void ad_skullw_painB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB7, 2);
	// void() ad_skullw_painB7 =[ $painA7, ad_skullw_painB8 ] {};
	QCPP_STATE(51.0f, G->ad_skullw_painB8);
}

// ad/ad_mon_skullwiz.qc:643
void ad_skullw_painB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB8, 2);
	// void() ad_skullw_painB8 =[ $painA8, ad_skullw_painB9 ] {};
	QCPP_STATE(52.0f, G->ad_skullw_painB9);
}

// ad/ad_mon_skullwiz.qc:644
void ad_skullw_painB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB9, 2);
	// void() ad_skullw_painB9 =[ $painA9, ad_skullw_painB10 ] {};
	QCPP_STATE(53.0f, G->ad_skullw_painB10);
}

// ad/ad_mon_skullwiz.qc:645
void ad_skullw_painB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB10, 2);
	// void() ad_skullw_painB10 =[ $painA10, ad_skullw_painB11 ] {};
	QCPP_STATE(54.0f, G->ad_skullw_painB11);
}

// ad/ad_mon_skullwiz.qc:646
void ad_skullw_painB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_painB11, 2);
	// void() ad_skullw_painB11 =[ $painA11, ad_skullw_run1 ]  {};
	QCPP_STATE(55.0f, G->ad_skullw_run1);
}

// ad/ad_mon_skullwiz.qc:650
void ad_skullw_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_pain, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_bodyphased == ad_MONAI_SKULLWINVIS) return;
	if (self->ad_bodyphased == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// ad_skullw_finish_attachment();
	qc::ad_skullw_finish_attachment();
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		}
		t0 = self->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = self->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() < 0.85) ad_skullw_painA1(); // classic, body recoil
			t0 = qbi::random() < 0.850000024f;
			if (QI(t0))
			{
				qc::ad_skullw_painA1();
				// };
				return;
			}
			// else ad_skullw_painB1();     // Really long version
			qc::ad_skullw_painB1();
		}
		// };
	}
}

// ad/ad_mon_skullwiz.qc:671
void ad_skullw_fadeaway ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_fadeaway, 6);
	const Ent self = game::self ();
	// ad_particle_explode(self.origin, 100, 3, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode(self->origin, 100.0f, 3.0f, self->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// self.think = ad_model_fade;
	self.set (&qfields::think, G->ad_model_fade);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ltime = self.nextthink;
	self.set (&qfields::ltime, self->nextthink);
	// };
}

// ad/ad_mon_skullwiz.qc:682
void ad_skullw_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_explode, 8);
	const Ent self = game::self ();
	// self.health = ad_MON_NOGIBVELOCITY; // Low gib directional modifier
	self.set (&qfields::health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_particle_explode(self.origin, 100, 3, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode(self->origin, 100.0f, 3.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// self.ad_gib2skin = self.ad_exactskin;  // Update book skin
	self.set (&qfields::ad_gib2skin, self->ad_exactskin);
	// ad_ThrowGib(11,1); ad_ThrowGib(12,1);  // Throw head and book
	qc::ad_ThrowGib(11.0f, 1.0f);
	qc::ad_ThrowGib(12.0f, 1.0f);
	// };
}

// ad/ad_mon_skullwiz.qc:690
void ad_skullw_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death1, 2);
	// void() ad_skullw_death1 =[ $death2, ad_skullw_death2 ] {ad_ai_face();};
	QCPP_STATE(1.0f, G->ad_skullw_death2);
	QCPP_CALL(583132, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:691
void ad_skullw_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death2, 2);
	// void() ad_skullw_death2 =[ $death3, ad_skullw_death3 ] {ad_ai_face();};
	QCPP_STATE(2.0f, G->ad_skullw_death3);
	QCPP_CALL(583135, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:692
void ad_skullw_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death3, 2);
	const Ent self = game::self ();
	// void() ad_skullw_death3 =[ $death4, ad_skullw_death4 ] {ad_ai_face();self.solid = ad_SOLID_NOT;};
	QCPP_STATE(3.0f, G->ad_skullw_death4);
	qc::ad_ai_face();
	self.set (&qfields::solid, 0.0f);
}

// ad/ad_mon_skullwiz.qc:693
void ad_skullw_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death4, 2);
	// void() ad_skullw_death4 =[ $death5, ad_skullw_death5 ] {ad_ai_face();};
	QCPP_STATE(4.0f, G->ad_skullw_death5);
	QCPP_CALL(583143, 0, qct::ad_ai_face);
}

// ad/ad_mon_skullwiz.qc:694
void ad_skullw_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death5, 2);
	// void() ad_skullw_death5 =[ $death6, ad_skullw_death6 ] {ad_skullw_explode();};
	QCPP_STATE(5.0f, G->ad_skullw_death6);
	QCPP_CALL(583146, 0, qct::ad_skullw_explode);
}

// ad/ad_mon_skullwiz.qc:695
void ad_skullw_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death6, 2);
	// void() ad_skullw_death6 =[ $death7, ad_skullw_death7 ] {};
	QCPP_STATE(6.0f, G->ad_skullw_death7);
}

// ad/ad_mon_skullwiz.qc:696
void ad_skullw_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death7, 2);
	// void() ad_skullw_death7 =[ $death8, ad_skullw_death8 ] {};
	QCPP_STATE(7.0f, G->ad_skullw_death8);
}

// ad/ad_mon_skullwiz.qc:697
void ad_skullw_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death8, 2);
	// void() ad_skullw_death8 =[ $death9, ad_skullw_death9 ] {};
	QCPP_STATE(8.0f, G->ad_skullw_death9);
}

// ad/ad_mon_skullwiz.qc:698
void ad_skullw_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death9, 2);
	// void() ad_skullw_death9 =[ $death10, ad_skullw_death10 ] {};
	QCPP_STATE(9.0f, G->ad_skullw_death10);
}

// ad/ad_mon_skullwiz.qc:699
void ad_skullw_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death10, 2);
	// void() ad_skullw_death10 =[ $death11, ad_skullw_death11 ] {};
	QCPP_STATE(10.0f, G->ad_skullw_death11);
}

// ad/ad_mon_skullwiz.qc:700
void ad_skullw_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death11, 2);
	// void() ad_skullw_death11 =[ $death12, ad_skullw_death12 ] {};
	QCPP_STATE(11.0f, G->ad_skullw_death12);
}

// ad/ad_mon_skullwiz.qc:701
void ad_skullw_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death12, 2);
	// void() ad_skullw_death12 =[ $death13, ad_skullw_death13 ] {};
	QCPP_STATE(12.0f, G->ad_skullw_death13);
}

// ad/ad_mon_skullwiz.qc:702
void ad_skullw_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death13, 2);
	// void() ad_skullw_death13 =[ $death14, ad_skullw_death14  ] {};
	QCPP_STATE(13.0f, G->ad_skullw_death14);
}

// ad/ad_mon_skullwiz.qc:703
void ad_skullw_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_death14, 5);
	const Ent self = game::self ();
	float t1;
	int t0;
	// void() ad_skullw_death14 =[ $death15, ad_skullw_death14] {
	QCPP_STATE(14.0f, G->ad_skullw_death14);
	// self.think = ad_skullw_fadeaway;
	self.set (&qfields::think, G->ad_skullw_fadeaway);
	// self.nextthink = time + 8 + random() * 8;
	t0 = QI(G->time + 8.0f);
	t1 = qbi::random() * 8.0f;
	t0 = QI(QF(t0) + t1);
	self.set (&qfields::nextthink, QF(t0));
	// };
}

// ad/ad_mon_skullwiz.qc:711
void ad_skullw_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_die, 6);
	// sound (self, ad_CHAN_VOICE, "skullwiz/death.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69531, "skullwiz/death.wav"), 1.0f, G->TRUE_);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_skullw_remove_attachment();
	qc::ad_skullw_remove_attachment();
	// if (self.health < -40) {
	if (E(G->self)->health < -40.0f)
	{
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
		// ad_SpawnExplosion(ad_EXPLODE_MED, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion(G->VR_ATT_DAGGER_, E(G->self)->origin, G->ad_SOUND_REXP3);
		// self.health = ad_MON_NOGIBVELOCITY; // Low gib directional modifier
		game::self ().set (&qfields::health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// self.ad_gib2skin = self.ad_exactskin;  // Update book skin
		game::self ().set (&qfields::ad_gib2skin, E(G->self)->ad_exactskin);
		// ad_ThrowGib(11,1); ad_ThrowGib(12,1);  // Throw head and book
		qc::ad_ThrowGib(11.0f, 1.0f);
		qc::ad_ThrowGib(12.0f, 1.0f);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// };
		return;
	}
	// ad_particle_explode(self.origin, 100, 3, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode(E(G->self)->origin, 100.0f, 3.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// ad_skullw_death1();
	qc::ad_skullw_death1();
	// };
}

// ad/ad_mon_skullwiz.qc:747
void ad_monster_skullwiz ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_skullwiz, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_skullwiz.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69532, "progs/mon_skullwiz.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (ad_MODEL_PROJ_SWSKULL);  // explosive flaming skull
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SWSKULL);
	// precache_model (ad_MODEL_PROJ_SWSKULLP);  // explosive poison skull
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SWSKULLP);
	// precache_model (ad_MODEL_PROJ_SWBALL);   // Purple minion ball
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SWBALL);
	// precache_model (ad_SBURST_POISON);    // Poison explosion
	QBUILTIN(qb::precache_model, G->ad_SBURST_POISON);
	// self.ad_gib1mdl = "progs/h_skullwiz.mdl";  // Skull head
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69533, "progs/h_skullwiz.mdl")));
	// self.ad_gib2mdl = "progs/w_skullbook.mdl";  // Unique book item
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(69534, "progs/w_skullbook.mdl")));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// self.ad_idle_sound = "skullwiz/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69535, "skullwiz/idle1.wav")));
	// self.ad_idle_sound2 = "skullwiz/idle2.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69536, "skullwiz/idle2.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_sound ("skullwiz/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(69531, "skullwiz/death.wav"));
	// self.ad_pain_sound = "skullwiz/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69537, "skullwiz/pain1.wav")));
	// self.ad_pain_sound2 = "skullwiz/pain2.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(69538, "skullwiz/pain2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// precache_sound ("skullwiz/attack.wav");  // fire spell
	QBUILTIN(qb::precache_sound, QSTR(69491, "skullwiz/attack.wav"));
	// precache_sound ("skullwiz/skull1.wav");  // Screaming skull attack
	QBUILTIN(qb::precache_sound, QSTR(69489, "skullwiz/skull1.wav"));
	// precache_sound ("skullwiz/skull2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69490, "skullwiz/skull2.wav"));
	// precache_sound ("skullwiz/summon.wav");
	QBUILTIN(qb::precache_sound, QSTR(69502, "skullwiz/summon.wav"));
	// precache_sound ("skullwiz/poison_hit.wav"); // Guardian Explosion
	QBUILTIN(qb::precache_sound, QSTR(69495, "skullwiz/poison_hit.wav"));
	// precache_sound ("skullwiz/blinkspk1.wav"); // Talk casting blink spell
	QBUILTIN(qb::precache_sound, QSTR(69486, "skullwiz/blinkspk1.wav"));
	// precache_sound ("skullwiz/blinkspk2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69487, "skullwiz/blinkspk2.wav"));
	// precache_sound ("skullwiz/blinkout.wav"); // Sound of blink animation
	QBUILTIN(qb::precache_sound, QSTR(69488, "skullwiz/blinkout.wav"));
	// precache_sound ("skullwiz/blinkin.wav");
	QBUILTIN(qb::precache_sound, QSTR(69485, "skullwiz/blinkin.wav"));
	// self.ad_sight_sound = "skullwiz/sight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69539, "skullwiz/sight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 120;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 120.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB; // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 50;   // Armour strength robes!
	self.set (&qfields::ad_pain_flinch, 50.0f);
	// self.ad_steptype = ad_FS_TYPEMEDIUM; // Humanoid footsteps
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_FALSE;  // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_poisonous = ad_FALSE;   // Only Guardians can be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was blown apart by a Skull Wizard\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69540, " was blown apart by a Skull Wizard\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_idlebusy = ad_SKULLW_STAND;
	self.set (&qfields::ad_idlebusy, G->TRUE_);
	// if (self.height <= 0) self.height = ad_SKULLW_HEIGHT;
	if (self->height <= 0.0f)
	{
		self.set (&qfields::height, G->HIT_NEAR_);
	}
	// if (self.ad_distmin <= 0) self.ad_distmin = ad_SKULLW_DISTMIN;
	if (self->ad_distmin <= 0.0f)
	{
		self.set (&qfields::ad_distmin, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	// if (self.ad_distmax <= 0) self.ad_distmax = ad_SKULLW_DISTMAX;
	if (self->ad_distmax <= 0.0f)
	{
		self.set (&qfields::ad_distmax, G->FL_ONGROUND_);
	}
	// if (!self.ad_bodyphased) self.ad_bodyphased = ad_MONAI_SKULLWSOLID;
	if (!QI(self->ad_bodyphased))
	{
		self.set (&qfields::ad_bodyphased, G->TRUE_);
		// else self.ad_bodyphased = ad_MONAI_SKULLWINVIS;
	}
	else
	{
		self.set (&qfields::ad_bodyphased, G->VR_ATT_DAGGER_);
		// self.ad_th_checkattack = ad_SkullWizCheckAttack;
	}
	self.set (&qfields::ad_th_checkattack, G->ad_SkullWizCheckAttack);
	// self.ad_th_updmissile = ad_skullw_guardian;
	self.set (&qfields::ad_th_updmissile, G->ad_skullw_guardian);
	// self.ad_th_pain = ad_skullw_pain;
	self.set (&qfields::ad_th_pain, G->ad_skullw_pain);
	// self.ad_th_die = ad_skullw_die;
	self.set (&qfields::ad_th_die, G->ad_skullw_die);
	// if (self.ad_bodyphased == ad_MONAI_SKULLWINVIS) {
	if (self->ad_bodyphased == G->VR_ATT_DAGGER_)
	{
		// self.ad_th_stand = ad_skullw_phased;
		self.set (&qfields::ad_th_stand, G->ad_skullw_phased);
		// self.ad_th_walk = ad_skullw_phased;
		self.set (&qfields::ad_th_walk, G->ad_skullw_phased);
		// self.ad_th_run = ad_skullw_wakeup;
		self.set (&qfields::ad_th_run, G->ad_skullw_wakeup);
		// self.ad_th_missile = ad_skullw_wakeup;
		self.set (&qfields::ad_th_missile, G->ad_skullw_wakeup);
		// self.ad_th_melee = ad_skullw_wakeup;
		self.set (&qfields::ad_th_melee, G->ad_skullw_wakeup);
		// else {
		// self.ad_th_stand = ad_skullw_stand;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_skullw_stand);
		// self.ad_th_walk = ad_skullw_walk;
		self.set (&qfields::ad_th_walk, G->ad_skullw_walk);
		// self.ad_th_run = ad_skullw_run1;
		self.set (&qfields::ad_th_run, G->ad_skullw_run1);
		// self.ad_th_missile = ad_skullw_magic;
		self.set (&qfields::ad_th_missile, G->ad_skullw_magic);
		// self.ad_th_melee = ad_skullw_tele1;
		self.set (&qfields::ad_th_melee, G->ad_skullw_tele1);
		// self.ad_classtype = ad_CT_MONSKULLW;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_MONSKULLW);
	// self.ad_classgroup = ad_CG_WIZARD;
	self.set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ad_MON_SKULLWIZ_MINIONS) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health * 1.5;   // 150% HP
		self.set (&qfields::health, self->health * 1.5f);
		// if (!self.ad_exactskin) self.ad_exactskin = 2; // Black robes
		if (!QI(self->ad_exactskin))
		{
			self.set (&qfields::ad_exactskin, 2.0f);
		}
		// else if (self.spawnflags & ad_MON_SKULLWIZ_GUARDIAN) {
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.health = self.health * 2;    // 200% HP
		self.set (&qfields::health, self->health * 2.0f);
		// if (!self.ad_exactskin) self.ad_exactskin = 3; // Green robes
		if (!QI(self->ad_exactskin))
		{
			self.set (&qfields::ad_exactskin, 3.0f);
		}
		// self.ad_poisonous = ad_TRUE;      // Explosive Poison
		self.set (&qfields::ad_poisonous, G->TRUE_);
	}
	// if (self.ad_exactskin == 1) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
	switch (qcpp_case(self->ad_exactskin))
	{
	case 1:
		self.set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
		// else if (self.ad_exactskin == 2) self.ad_part_style = ad_PARTICLE_BURST_PURPLE;
		break;
	case 2:
		self.set (&qfields::ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// else if (self.ad_exactskin == 3) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
		break;
	case 3:
		self.set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
		// else if (self.ad_exactskin == 4) self.ad_part_style = ad_PARTICLE_BURST_WHITE;
		break;
	case 4:
		self.set (&qfields::ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// else self.ad_part_style = ad_PARTICLE_BURST_RED;
		break;
	default:
		self.set (&qfields::ad_part_style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_start();
		break;
	}
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_skullwiz.qc:875
void ad_info_skullwiz_link ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_skullwiz_link, 2);
	float ad_loopcondition;
	int ad_currlink, ad_master;
	// if (self.enemy) return;
	if (E(G->self)->enemy)
	{
		return;
	}
	// ad_master = self;
	ad_master = G->self.ofs ();
	// ad_loopcondition = ad_TRUE;
	ad_loopcondition = G->TRUE_;
	// while (ad_loopcondition)
	for (;;)
	{
		frame.loop (2);
		if (!(ad_loopcondition != 0.0f)) break;
		// self.enemy = ad_master;
		game::self ().set (&qfields::enemy, Ent (ad_master));
		// ad_currlink = find(world, targetname, self.target);
		ad_currlink = QBUILTINI(qb::find, G->world, fld::targetname, E(G->self)->target.bits ());
		// if (!ad_currlink || ad_currlink == ad_master)
		if (QCPP_ENOT(ad_currlink) || (ad_currlink == ad_master))
		{
			// ad_loopcondition = ad_FALSE;
			ad_loopcondition = G->cVR_OffHand;
			// else {
			continue;
		}
		// self.enemy = ad_currlink;
		game::self ().set (&qfields::enemy, Ent (ad_currlink));
		// self = ad_currlink;
		G->self = Ent (ad_currlink);
	}
	// }
	// };
}

// ad/ad_mon_skullwiz.qc:905
void ad_info_skullwiz_destination ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_skullwiz_destination, 3);
	const Ent self = game::self ();
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.targetname == "" || self.target == "") {
	t0 = QI(QCPP_SEQ(self->targetname, QSTR(53425, "")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(self->target, QSTR(53425, "")));
	}
	if (QF(t0) || QF(t1))
	{
		// dprint("\b[SKULLWIZ_DEST]\b missing target or targetname\n");
		QBUILTIN(qb::dprint, QSTR(69541, "............... missing target or targetname\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.ad_classtype = ad_CT_SKULLTELEPORT;
	self.set (&qfields::ad_classtype, G->ad_CT_SKULLTELEPORT);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// if (self.distance <=0) self.distance = ad_MONAI_MELEESKULLW;
	if (self->distance <= 0.0f)
	{
		self.set (&qfields::distance, G->QVR_WPNFLAG_SSG_SPENT_);
	}
	// self.state = ad_FALSE;
	self.set (&qfields::state, 0.0f);
	// if (self.targetname == self.target) {
	if (QCPP_SEQ(self->targetname, self->target))
	{
		// self.enemy = self;
		self.set (&qfields::enemy, G->self);
		// self.owner = self;
		self.set (&qfields::owner, G->self);
		// };
		return;
	}
	// self.think = ad_info_skullwiz_link;
	self.set (&qfields::think, G->ad_info_skullwiz_link);
	// self.nextthink = time + 0.2 + random();
	t0 = QI(G->time + 0.200000003f);
	t0 = QI(QF(t0) + qbi::random());
	self.set (&qfields::nextthink, QF(t0));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_skullw_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand1 ();
	QCPP_DONEG();
}
void ad_skullw_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand2 ();
	QCPP_DONEG();
}
void ad_skullw_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand3 ();
	QCPP_DONEG();
}
void ad_skullw_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand4 ();
	QCPP_DONEG();
}
void ad_skullw_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand5 ();
	QCPP_DONEG();
}
void ad_skullw_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand6 ();
	QCPP_DONEG();
}
void ad_skullw_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand7 ();
	QCPP_DONEG();
}
void ad_skullw_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand8 ();
	QCPP_DONEG();
}
void ad_skullw_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand9 ();
	QCPP_DONEG();
}
void ad_skullw_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand10 ();
	QCPP_DONEG();
}
void ad_skullw_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand11 ();
	QCPP_DONEG();
}
void ad_skullw_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand12 ();
	QCPP_DONEG();
}
void ad_skullw_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand13 ();
	QCPP_DONEG();
}
void ad_skullw_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand14 ();
	QCPP_DONEG();
}
void ad_skullw_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk1 ();
	QCPP_DONEG();
}
void ad_skullw_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk2 ();
	QCPP_DONEG();
}
void ad_skullw_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk3 ();
	QCPP_DONEG();
}
void ad_skullw_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk4 ();
	QCPP_DONEG();
}
void ad_skullw_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk5 ();
	QCPP_DONEG();
}
void ad_skullw_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk6 ();
	QCPP_DONEG();
}
void ad_skullw_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk7 ();
	QCPP_DONEG();
}
void ad_skullw_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk8 ();
	QCPP_DONEG();
}
void ad_skullw_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk9 ();
	QCPP_DONEG();
}
void ad_skullw_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk10 ();
	QCPP_DONEG();
}
void ad_skullw_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk11 ();
	QCPP_DONEG();
}
void ad_skullw_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk12 ();
	QCPP_DONEG();
}
void ad_skullw_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk13 ();
	QCPP_DONEG();
}
void ad_skullw_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk14 ();
	QCPP_DONEG();
}
void ad_skullw_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk15 ();
	QCPP_DONEG();
}
void ad_skullw_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk16 ();
	QCPP_DONEG();
}
void ad_skullw_transA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transA1 ();
	QCPP_DONEG();
}
void ad_skullw_transA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transA2 ();
	QCPP_DONEG();
}
void ad_skullw_transA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transA3 ();
	QCPP_DONEG();
}
void ad_skullw_transA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transA4 ();
	QCPP_DONEG();
}
void ad_skullw_transB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transB1 ();
	QCPP_DONEG();
}
void ad_skullw_transB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transB2 ();
	QCPP_DONEG();
}
void ad_skullw_transB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transB3 ();
	QCPP_DONEG();
}
void ad_skullw_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand ();
	QCPP_DONEG();
}
void ad_skullw_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk ();
	QCPP_DONEG();
}
void ad_skullw_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run1 ();
	QCPP_DONEG();
}
void ad_skullw_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run2 ();
	QCPP_DONEG();
}
void ad_skullw_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run3 ();
	QCPP_DONEG();
}
void ad_skullw_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run4 ();
	QCPP_DONEG();
}
void ad_skullw_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run5 ();
	QCPP_DONEG();
}
void ad_skullw_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run6 ();
	QCPP_DONEG();
}
void ad_skullw_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run7 ();
	QCPP_DONEG();
}
void ad_skullw_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run8 ();
	QCPP_DONEG();
}
void ad_skullw_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run9 ();
	QCPP_DONEG();
}
void ad_skullw_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run10 ();
	QCPP_DONEG();
}
void ad_skullw_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run11 ();
	QCPP_DONEG();
}
void ad_skullw_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run12 ();
	QCPP_DONEG();
}
void ad_skullw_run13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run13 ();
	QCPP_DONEG();
}
void ad_skullw_run14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run14 ();
	QCPP_DONEG();
}
void ad_skullw_tfin1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin1 ();
	QCPP_DONEG();
}
void ad_skullw_tfin2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin2 ();
	QCPP_DONEG();
}
void ad_skullw_tfin3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin3 ();
	QCPP_DONEG();
}
void ad_skullw_tfin4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin4 ();
	QCPP_DONEG();
}
void ad_skullw_tfin5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin5 ();
	QCPP_DONEG();
}
void ad_skullw_blink ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_blink ();
	QCPP_DONEG();
}
void ad_skullw_waitforlink ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_waitforlink ();
	QCPP_DONEG();
}
void ad_skullw_checkblinklist ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_checkblinklist ();
	QCPP_DONEG();
}
void ad_skullw_tele1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele1 ();
	QCPP_DONEG();
}
void ad_skullw_tele2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele2 ();
	QCPP_DONEG();
}
void ad_skullw_tele3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele3 ();
	QCPP_DONEG();
}
void ad_skullw_tele4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele4 ();
	QCPP_DONEG();
}
void ad_skullw_tele6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele6 ();
	QCPP_DONEG();
}
void ad_skullw_tele8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele8 ();
	QCPP_DONEG();
}
void ad_skullw_tele9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele9 ();
	QCPP_DONEG();
}
void ad_skullw_tele10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele10 ();
	QCPP_DONEG();
}
void ad_skullw_tele11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele11 ();
	QCPP_DONEG();
}
void ad_skullw_tele12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele12 ();
	QCPP_DONEG();
}
void ad_skullw_tele13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele13 ();
	QCPP_DONEG();
}
void ad_skullw_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_fire (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_skullw_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack1 ();
	QCPP_DONEG();
}
void ad_skullw_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack2 ();
	QCPP_DONEG();
}
void ad_skullw_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack3 ();
	QCPP_DONEG();
}
void ad_skullw_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack4 ();
	QCPP_DONEG();
}
void ad_skullw_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack5 ();
	QCPP_DONEG();
}
void ad_skullw_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack6 ();
	QCPP_DONEG();
}
void ad_skullw_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack7 ();
	QCPP_DONEG();
}
void ad_skullw_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack8 ();
	QCPP_DONEG();
}
void ad_skullw_poison_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_poison_touch ();
	QCPP_DONEG();
}
void ad_skullw_poison_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_poison_think ();
	QCPP_DONEG();
}
void ad_skullw_guardian ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_guardian ();
	QCPP_DONEG();
}
void ad_skullw_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_create_attachment ();
	QCPP_DONEG();
}
void ad_skullw_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_finish_attachment ();
	QCPP_DONEG();
}
void ad_skullw_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_remove_attachment ();
	QCPP_DONEG();
}
void ad_skullw_sumball ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_sumball (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_skullw_summon1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon1 ();
	QCPP_DONEG();
}
void ad_skullw_summon2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon2 ();
	QCPP_DONEG();
}
void ad_skullw_summon3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon3 ();
	QCPP_DONEG();
}
void ad_skullw_summon4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon4 ();
	QCPP_DONEG();
}
void ad_skullw_summon5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon5 ();
	QCPP_DONEG();
}
void ad_skullw_summon6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon6 ();
	QCPP_DONEG();
}
void ad_skullw_summon7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon7 ();
	QCPP_DONEG();
}
void ad_skullw_summon8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon8 ();
	QCPP_DONEG();
}
void ad_skullw_summon9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon9 ();
	QCPP_DONEG();
}
void ad_skullw_summon10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon10 ();
	QCPP_DONEG();
}
void ad_skullw_summon11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon11 ();
	QCPP_DONEG();
}
void ad_skullw_summon12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon12 ();
	QCPP_DONEG();
}
void ad_skullw_summon13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon13 ();
	QCPP_DONEG();
}
void ad_skullw_summon14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon14 ();
	QCPP_DONEG();
}
void ad_skullw_summon15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon15 ();
	QCPP_DONEG();
}
void ad_skullw_magic ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_magic ();
	QCPP_DONEG();
}
void ad_skullw_phased ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_phased ();
	QCPP_DONEG();
}
void ad_skullw_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_wakeup ();
	QCPP_DONEG();
}
void ad_skullw_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA1 ();
	QCPP_DONEG();
}
void ad_skullw_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA2 ();
	QCPP_DONEG();
}
void ad_skullw_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA3 ();
	QCPP_DONEG();
}
void ad_skullw_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA4 ();
	QCPP_DONEG();
}
void ad_skullw_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA5 ();
	QCPP_DONEG();
}
void ad_skullw_painA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA6 ();
	QCPP_DONEG();
}
void ad_skullw_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB1 ();
	QCPP_DONEG();
}
void ad_skullw_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB3 ();
	QCPP_DONEG();
}
void ad_skullw_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB4 ();
	QCPP_DONEG();
}
void ad_skullw_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB5 ();
	QCPP_DONEG();
}
void ad_skullw_painB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB6 ();
	QCPP_DONEG();
}
void ad_skullw_painB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB7 ();
	QCPP_DONEG();
}
void ad_skullw_painB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB8 ();
	QCPP_DONEG();
}
void ad_skullw_painB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB9 ();
	QCPP_DONEG();
}
void ad_skullw_painB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB10 ();
	QCPP_DONEG();
}
void ad_skullw_painB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB11 ();
	QCPP_DONEG();
}
void ad_skullw_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_skullw_fadeaway ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_fadeaway ();
	QCPP_DONEG();
}
void ad_skullw_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_explode ();
	QCPP_DONEG();
}
void ad_skullw_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death1 ();
	QCPP_DONEG();
}
void ad_skullw_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death2 ();
	QCPP_DONEG();
}
void ad_skullw_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death3 ();
	QCPP_DONEG();
}
void ad_skullw_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death4 ();
	QCPP_DONEG();
}
void ad_skullw_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death5 ();
	QCPP_DONEG();
}
void ad_skullw_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death6 ();
	QCPP_DONEG();
}
void ad_skullw_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death7 ();
	QCPP_DONEG();
}
void ad_skullw_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death8 ();
	QCPP_DONEG();
}
void ad_skullw_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death9 ();
	QCPP_DONEG();
}
void ad_skullw_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death10 ();
	QCPP_DONEG();
}
void ad_skullw_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death11 ();
	QCPP_DONEG();
}
void ad_skullw_death12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death12 ();
	QCPP_DONEG();
}
void ad_skullw_death13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death13 ();
	QCPP_DONEG();
}
void ad_skullw_death14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death14 ();
	QCPP_DONEG();
}
void ad_skullw_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_die ();
	QCPP_DONEG();
}
void ad_monster_skullwiz ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_skullwiz ();
	QCPP_DONEG();
}
void ad_info_skullwiz_link ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_skullwiz_link ();
	QCPP_DONEG();
}
void ad_info_skullwiz_destination ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_skullwiz_destination ();
	QCPP_DONEG();
}
} // namespace qct
