// cu_m_demon.cpp -- the game code of QuakeC's copper/cu_m_demon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_demon.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_demon.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int walkmove = 29;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_demon1_stand1 = 22927;
constexpr int cu_demon1_stand2 = 22928;
constexpr int cu_demon1_stand3 = 22929;
constexpr int cu_demon1_stand4 = 22930;
constexpr int cu_demon1_stand5 = 22931;
constexpr int cu_demon1_stand6 = 22932;
constexpr int cu_demon1_stand7 = 22933;
constexpr int cu_demon1_stand8 = 22934;
constexpr int cu_demon1_stand9 = 22935;
constexpr int cu_demon1_stand10 = 22936;
constexpr int cu_demon1_stand11 = 22937;
constexpr int cu_demon1_stand12 = 22938;
constexpr int cu_demon1_stand13 = 22939;
constexpr int cu_demon1_walk1 = 22940;
constexpr int cu_demon1_walk2 = 22941;
constexpr int cu_demon1_walk3 = 22942;
constexpr int cu_demon1_walk4 = 22943;
constexpr int cu_demon1_walk5 = 22944;
constexpr int cu_demon1_walk6 = 22945;
constexpr int cu_demon1_walk7 = 22946;
constexpr int cu_demon1_walk8 = 22947;
constexpr int cu_demon1_run1 = 22949;
constexpr int cu_demon1_run2 = 22950;
constexpr int cu_demon1_run3 = 22951;
constexpr int cu_demon1_run4 = 22952;
constexpr int cu_demon1_run5 = 22953;
constexpr int cu_demon1_run6 = 22954;
constexpr int cu_demon1_charge1 = 22955;
constexpr int cu_demon1_charge2 = 22956;
constexpr int cu_demon1_charge3 = 22957;
constexpr int cu_demon1_charge4 = 22958;
constexpr int cu_demon1_charge5 = 22959;
constexpr int cu_demon1_charge6 = 22960;
constexpr int cu_demon1_pain1 = 22961;
constexpr int cu_demon1_pain2 = 22962;
constexpr int cu_demon1_pain3 = 22963;
constexpr int cu_demon1_pain4 = 22964;
constexpr int cu_demon1_pain5 = 22965;
constexpr int cu_demon1_pain6 = 22966;
constexpr int cu_demon1_pain = 22967;
constexpr int cu_demon1_die1 = 22968;
constexpr int cu_demon1_die2 = 22969;
constexpr int cu_demon1_die3 = 22970;
constexpr int cu_demon1_die4 = 22971;
constexpr int cu_demon1_die5 = 22972;
constexpr int cu_demon1_die6 = 22973;
constexpr int cu_demon1_die7 = 22974;
constexpr int cu_demon1_die8 = 22975;
constexpr int cu_demon1_die9 = 22976;
constexpr int cu_demon_die = 22977;
constexpr int cu_demon1_jumpabort = 22978;
constexpr int cu_demon1_jump1 = 22979;
constexpr int cu_demon1_jump2 = 22980;
constexpr int cu_demon1_jump3 = 22981;
constexpr int cu_demon1_jump4 = 22982;
constexpr int cu_demon1_jump5 = 22983;
constexpr int cu_demon1_jump6 = 22984;
constexpr int cu_demon1_jump7 = 22985;
constexpr int cu_demon1_jump8 = 22986;
constexpr int cu_demon1_jump9 = 22987;
constexpr int cu_demon1_jump10 = 22988;
constexpr int cu_demon1_jump11 = 22989;
constexpr int cu_demon1_jump12 = 22990;
constexpr int cu_demon1_airthink = 22991;
constexpr int cu_Demon_JumpTouchGround = 22992;
constexpr int cu_Demon_JumpTouch = 22993;
constexpr int cu_Demon_Jump = 22994;
constexpr int cu_Demon_JumpSweep = 22995;
constexpr int cu_CheckDemonJumpClearance = 22996;
constexpr int cu_CheckDemonJump = 22997;
constexpr int cu_demon1_atta1 = 22998;
constexpr int cu_demon1_atta2 = 22999;
constexpr int cu_demon1_atta3 = 23000;
constexpr int cu_demon1_atta4 = 23001;
constexpr int cu_demon1_atta5 = 23002;
constexpr int cu_demon1_atta6 = 23003;
constexpr int cu_demon1_atta7 = 23004;
constexpr int cu_demon1_atta8 = 23005;
constexpr int cu_demon1_atta9 = 23006;
constexpr int cu_demon1_atta10 = 23007;
constexpr int cu_demon1_atta11 = 23008;
constexpr int cu_demon1_atta12 = 23009;
constexpr int cu_demon1_atta13 = 23010;
constexpr int cu_demon1_atta14 = 23011;
constexpr int cu_demon1_atta15 = 23012;
constexpr int cu_CheckDemonMelee = 23013;
constexpr int cu_Demon_Melee = 23014;
constexpr int cu_DemonCheckAttack = 23015;
constexpr int cu_monster_demon_spawn = 23016;
constexpr int cu_monster_demon_spawner = 23017;
constexpr int cu_monster_demon1 = 23018;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_m_demon.qc:45
void cu_demon1_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand1, 2);
	// void() cu_demon1_stand1 =[ $stand1, cu_demon1_stand2 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_demon1_stand2);
	QCPP_CALL(816135, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:46
void cu_demon1_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand2, 2);
	// void() cu_demon1_stand2 =[ $stand2, cu_demon1_stand3 ] {cu_ai_stand();}
	QCPP_STATE(1.0f, G->cu_demon1_stand3);
	QCPP_CALL(816138, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:47
void cu_demon1_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand3, 2);
	// void() cu_demon1_stand3 =[ $stand3, cu_demon1_stand4 ] {cu_ai_stand();}
	QCPP_STATE(2.0f, G->cu_demon1_stand4);
	QCPP_CALL(816141, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:48
void cu_demon1_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand4, 2);
	// void() cu_demon1_stand4 =[ $stand4, cu_demon1_stand5 ] {cu_ai_stand();}
	QCPP_STATE(3.0f, G->cu_demon1_stand5);
	QCPP_CALL(816144, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:49
void cu_demon1_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand5, 2);
	// void() cu_demon1_stand5 =[ $stand5, cu_demon1_stand6 ] {cu_ai_stand();}
	QCPP_STATE(4.0f, G->cu_demon1_stand6);
	QCPP_CALL(816147, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:50
void cu_demon1_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand6, 2);
	// void() cu_demon1_stand6 =[ $stand6, cu_demon1_stand7 ] {cu_ai_stand();}
	QCPP_STATE(5.0f, G->cu_demon1_stand7);
	QCPP_CALL(816150, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:51
void cu_demon1_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand7, 2);
	// void() cu_demon1_stand7 =[ $stand7, cu_demon1_stand8 ] {cu_ai_stand();}
	QCPP_STATE(6.0f, G->cu_demon1_stand8);
	QCPP_CALL(816153, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:52
void cu_demon1_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand8, 2);
	// void() cu_demon1_stand8 =[ $stand8, cu_demon1_stand9 ] {cu_ai_stand();}
	QCPP_STATE(7.0f, G->cu_demon1_stand9);
	QCPP_CALL(816156, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:53
void cu_demon1_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand9, 2);
	// void() cu_demon1_stand9 =[ $stand9, cu_demon1_stand10 ] {cu_ai_stand();}
	QCPP_STATE(8.0f, G->cu_demon1_stand10);
	QCPP_CALL(816159, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:54
void cu_demon1_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand10, 2);
	// void() cu_demon1_stand10 =[ $stand10, cu_demon1_stand11 ] {cu_ai_stand();}
	QCPP_STATE(9.0f, G->cu_demon1_stand11);
	QCPP_CALL(816162, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:55
void cu_demon1_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand11, 2);
	// void() cu_demon1_stand11 =[ $stand11, cu_demon1_stand12 ] {cu_ai_stand();}
	QCPP_STATE(10.0f, G->cu_demon1_stand12);
	QCPP_CALL(816165, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:56
void cu_demon1_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand12, 2);
	// void() cu_demon1_stand12 =[ $stand12, cu_demon1_stand13 ] {cu_ai_stand();}
	QCPP_STATE(11.0f, G->cu_demon1_stand13);
	QCPP_CALL(816168, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:57
void cu_demon1_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_stand13, 2);
	// void() cu_demon1_stand13 =[ $stand13, cu_demon1_stand1 ] {cu_ai_stand();}
	QCPP_STATE(12.0f, G->cu_demon1_stand1);
	QCPP_CALL(816171, 0, qct::cu_ai_stand);
}

// copper/cu_m_demon.qc:59
void cu_demon1_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_walk1, 2);
	bool t0;
	// void() cu_demon1_walk1 =[ $walk1,  cu_demon1_walk2 ] {
	QCPP_STATE(13.0f, G->cu_demon1_walk2);
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "demon/idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55576, "demon/idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(8);
	qc::cu_ai_walk(8.0f);
	// }
}

// copper/cu_m_demon.qc:64
void cu_demon1_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_walk2, 3);
	// void() cu_demon1_walk2 =[ $walk2,  cu_demon1_walk3 ] {cu_ai_walk(6);}
	QCPP_STATE(14.0f, G->cu_demon1_walk3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(816188, 1, qct::cu_ai_walk);
}

// copper/cu_m_demon.qc:65
void cu_demon1_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_walk3, 3);
	// void() cu_demon1_walk3 =[ $walk3,  cu_demon1_walk4 ] {cu_ai_walk(6);}
	QCPP_STATE(15.0f, G->cu_demon1_walk4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(816192, 1, qct::cu_ai_walk);
}

// copper/cu_m_demon.qc:66
void cu_demon1_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_walk4, 3);
	// void() cu_demon1_walk4 =[ $walk4,  cu_demon1_walk5 ] {cu_ai_walk(7);}
	QCPP_STATE(16.0f, G->cu_demon1_walk5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(816196, 1, qct::cu_ai_walk);
}

// copper/cu_m_demon.qc:67
void cu_demon1_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_walk5, 3);
	// void() cu_demon1_walk5 =[ $walk5,  cu_demon1_walk6 ] {cu_ai_walk(4);}
	QCPP_STATE(17.0f, G->cu_demon1_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(816200, 1, qct::cu_ai_walk);
}

// copper/cu_m_demon.qc:68
void cu_demon1_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_walk6, 3);
	// void() cu_demon1_walk6 =[ $walk6,  cu_demon1_walk7 ] {cu_ai_walk(6);}
	QCPP_STATE(18.0f, G->cu_demon1_walk7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(816204, 1, qct::cu_ai_walk);
}

// copper/cu_m_demon.qc:69
void cu_demon1_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_walk7, 3);
	// void() cu_demon1_walk7 =[ $walk7,  cu_demon1_walk8 ] {cu_ai_walk(10);}
	QCPP_STATE(19.0f, G->cu_demon1_walk8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(816208, 1, qct::cu_ai_walk);
}

// copper/cu_m_demon.qc:70
void cu_demon1_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_walk8, 3);
	// void() cu_demon1_walk8 =[ $walk8,  cu_demon1_walk1 ] {cu_ai_walk(10);}
	QCPP_STATE(20.0f, G->cu_demon1_walk1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(816212, 1, qct::cu_ai_walk);
}

// copper/cu_m_demon.qc:96
void cu_demon1_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_run1, 2);
	// void() cu_demon1_run1 = [ $run1, cu_demon1_run2 ] { cu_nmfast();
	QCPP_STATE(21.0f, G->cu_demon1_run2);
	QCPP_CALL(816243, 0, qct::cu_nmfast);
	// cu_ai_run(20);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(816245, 1, qct::cu_ai_run);
	// }
}

// copper/cu_m_demon.qc:101
void cu_demon1_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_run2, 2);
	// void() cu_demon1_run2 = [ $run2, cu_demon1_run3 ] { cu_nmfast(); cu_ai_run(15);}
	QCPP_STATE(22.0f, G->cu_demon1_run3);
	QCPP_CALL(816248, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(816250, 1, qct::cu_ai_run);
}

// copper/cu_m_demon.qc:102
void cu_demon1_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_run3, 2);
	// void() cu_demon1_run3 = [ $run3, cu_demon1_run4 ] { cu_nmfast(); cu_ai_run(36);}
	QCPP_STATE(23.0f, G->cu_demon1_run4);
	QCPP_CALL(816253, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 36.0f;
	QCPP_CALL(816255, 1, qct::cu_ai_run);
}

// copper/cu_m_demon.qc:103
void cu_demon1_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_run4, 2);
	// void() cu_demon1_run4 = [ $run4, cu_demon1_run5 ] { cu_nmfast(); cu_ai_run(20);}
	QCPP_STATE(24.0f, G->cu_demon1_run5);
	QCPP_CALL(816258, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(816260, 1, qct::cu_ai_run);
}

// copper/cu_m_demon.qc:104
void cu_demon1_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_run5, 2);
	// void() cu_demon1_run5 = [ $run5, cu_demon1_run6 ] { cu_nmfast(); cu_ai_run(15);}
	QCPP_STATE(25.0f, G->cu_demon1_run6);
	QCPP_CALL(816263, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(816265, 1, qct::cu_ai_run);
}

// copper/cu_m_demon.qc:105
void cu_demon1_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_run6, 2);
	// void() cu_demon1_run6 = [ $run6, cu_demon1_run1 ] { cu_nmfast(); cu_ai_run(36);
	QCPP_STATE(26.0f, G->cu_demon1_run1);
	qc::cu_nmfast();
	qc::cu_ai_run(36.0f);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random() < 0.200000003f && G->time > E(G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "demon/idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55576, "demon/idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_demon.qc:110
void cu_demon1_charge1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_charge1, 2);
	// void() cu_demon1_charge1 =[ $run1, cu_demon1_charge2 ] {cu_nmfast(); cu_ai_rush(20); cu_DemonCheckAttack();}
	QCPP_STATE(21.0f, G->cu_demon1_charge2);
	QCPP_CALL(816286, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(816288, 1, qct::cu_ai_rush);
	QCPP_CALL(816289, 0, qct::cu_DemonCheckAttack);
}

// copper/cu_m_demon.qc:111
void cu_demon1_charge2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_charge2, 2);
	// void() cu_demon1_charge2 =[ $run2, cu_demon1_charge3 ] {cu_nmfast(); cu_ai_rush(15); cu_DemonCheckAttack();}
	QCPP_STATE(22.0f, G->cu_demon1_charge3);
	QCPP_CALL(816292, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(816294, 1, qct::cu_ai_rush);
	QCPP_CALL(816295, 0, qct::cu_DemonCheckAttack);
}

// copper/cu_m_demon.qc:112
void cu_demon1_charge3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_charge3, 2);
	// void() cu_demon1_charge3 =[ $run3, cu_demon1_charge4 ] {cu_nmfast(); cu_ai_rush(36); cu_DemonCheckAttack();}
	QCPP_STATE(23.0f, G->cu_demon1_charge4);
	QCPP_CALL(816298, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 36.0f;
	QCPP_CALL(816300, 1, qct::cu_ai_rush);
	QCPP_CALL(816301, 0, qct::cu_DemonCheckAttack);
}

// copper/cu_m_demon.qc:113
void cu_demon1_charge4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_charge4, 2);
	// void() cu_demon1_charge4 =[ $run4, cu_demon1_charge5 ] {cu_nmfast(); cu_ai_rush(20); cu_DemonCheckAttack();}
	QCPP_STATE(24.0f, G->cu_demon1_charge5);
	QCPP_CALL(816304, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(816306, 1, qct::cu_ai_rush);
	QCPP_CALL(816307, 0, qct::cu_DemonCheckAttack);
}

// copper/cu_m_demon.qc:114
void cu_demon1_charge5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_charge5, 2);
	// void() cu_demon1_charge5 =[ $run5, cu_demon1_charge6 ] {cu_nmfast(); cu_ai_rush(15); cu_DemonCheckAttack();}
	QCPP_STATE(25.0f, G->cu_demon1_charge6);
	QCPP_CALL(816310, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(816312, 1, qct::cu_ai_rush);
	QCPP_CALL(816313, 0, qct::cu_DemonCheckAttack);
}

// copper/cu_m_demon.qc:115
void cu_demon1_charge6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_charge6, 2);
	// void() cu_demon1_charge6 =[ $run6, cu_demon1_run1 ]   {cu_nmfast(); cu_ai_rush(36); cu_DemonCheckAttack();}
	QCPP_STATE(26.0f, G->cu_demon1_run1);
	QCPP_CALL(816316, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 36.0f;
	QCPP_CALL(816318, 1, qct::cu_ai_rush);
	QCPP_CALL(816319, 0, qct::cu_DemonCheckAttack);
}

// copper/cu_m_demon.qc:118
void cu_demon1_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_pain1, 2);
	// void() cu_demon1_pain1 =[ $pain1, cu_demon1_pain2 ] {cu_nmfast();}
	QCPP_STATE(39.0f, G->cu_demon1_pain2);
	QCPP_CALL(816322, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:119
void cu_demon1_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_pain2, 2);
	// void() cu_demon1_pain2 =[ $pain2, cu_demon1_pain3 ] {cu_nmfast();}
	QCPP_STATE(40.0f, G->cu_demon1_pain3);
	QCPP_CALL(816325, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:120
void cu_demon1_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_pain3, 2);
	// void() cu_demon1_pain3 =[ $pain3, cu_demon1_pain4 ] {cu_nmfast();}
	QCPP_STATE(41.0f, G->cu_demon1_pain4);
	QCPP_CALL(816328, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:121
void cu_demon1_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_pain4, 2);
	// void() cu_demon1_pain4 =[ $pain4, cu_demon1_pain5 ] {cu_nmfast();}
	QCPP_STATE(42.0f, G->cu_demon1_pain5);
	QCPP_CALL(816331, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:122
void cu_demon1_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_pain5, 2);
	// void() cu_demon1_pain5 =[ $pain5, cu_demon1_pain6 ] {cu_nmfast();}
	QCPP_STATE(43.0f, G->cu_demon1_pain6);
	QCPP_CALL(816334, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:123
void cu_demon1_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_pain6, 2);
	// void() cu_demon1_pain6 =[ $pain6, cu_demon1_run1 ] {cu_nmfast();}
	QCPP_STATE(44.0f, G->cu_demon1_run1);
	QCPP_CALL(816337, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:126
void cu_demon1_pain (int, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_pain, 3);
	const Ent self = game::self ();
	int t0;
	// if (self.touch == cu_Demon_JumpTouch)
	if (self->touch == G->cu_Demon_JumpTouch)
	{
		// return;
		return;
	}
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// if (random()*200 > cu_damage)
	t0 = QI(qbi::random() * 200.0f);
	if (QF(t0) > cu_damage)
	{
		// return;  // didn't flinch
		return;
	}
	// cu_PainFinished(1);
	qc::cu_PainFinished(1.0f);
	// sound (self, cu_CHAN_VOICE, "demon/dpain1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55575, "demon/dpain1.wav"), 1.0f, G->TRUE_);
	// cu_demon1_pain1 ();
	qc::cu_demon1_pain1();
	// }
}

// copper/cu_m_demon.qc:143
void cu_demon1_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_die1, 7);
	// void() cu_demon1_die1  =[ $death1,  cu_demon1_die2 ] {
	QCPP_STATE(45.0f, G->cu_demon1_die2);
	// sound (self, cu_CHAN_VOICE, "demon/ddeath.wav", 1, cu_ATTN_NORM);}
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55572, "demon/ddeath.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(816368, 5, qct::sound);
}

// copper/cu_m_demon.qc:145
void cu_demon1_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_die2, 2);
	// void() cu_demon1_die2  =[ $death2,  cu_demon1_die3 ] {}
	QCPP_STATE(46.0f, G->cu_demon1_die3);
}

// copper/cu_m_demon.qc:146
void cu_demon1_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_die3, 2);
	// void() cu_demon1_die3  =[ $death3,  cu_demon1_die4 ] {}
	QCPP_STATE(47.0f, G->cu_demon1_die4);
}

// copper/cu_m_demon.qc:147
void cu_demon1_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_die4, 4);
	const Ent self = game::self ();
	// void() cu_demon1_die4  =[ $death4,  cu_demon1_die5 ] {self.solid = cu_SOLID_NOT;}
	QCPP_STATE(48.0f, G->cu_demon1_die5);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_demon.qc:148
void cu_demon1_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_die5, 2);
	// void() cu_demon1_die5  =[ $death5,  cu_demon1_die6 ] {}
	QCPP_STATE(49.0f, G->cu_demon1_die6);
}

// copper/cu_m_demon.qc:149
void cu_demon1_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_die6, 2);
	// void() cu_demon1_die6  =[ $death6,  cu_demon1_die7 ] {}
	QCPP_STATE(50.0f, G->cu_demon1_die7);
}

// copper/cu_m_demon.qc:150
void cu_demon1_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_die7, 2);
	// void() cu_demon1_die7  =[ $death7,  cu_demon1_die8 ] {}
	QCPP_STATE(51.0f, G->cu_demon1_die8);
}

// copper/cu_m_demon.qc:151
void cu_demon1_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_die8, 2);
	// void() cu_demon1_die8  =[ $death8,  cu_demon1_die9 ] {}
	QCPP_STATE(52.0f, G->cu_demon1_die9);
}

// copper/cu_m_demon.qc:152
void cu_demon1_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_die9, 2);
	// void() cu_demon1_die9  =[ $death9,  cu_SUB_Null ] {}
	QCPP_STATE(53.0f, G->cu_SUB_Null);
}

// copper/cu_m_demon.qc:155
void cu_demon_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon_die, 3);
	const Ent self = game::self ();
	// if (self.health < -80)
	if (self->health < -80.0f)
	{
		// cu_Gib ("progs/h_demon.mdl", self.health);
		qc::cu_Gib(QSTR(53708, "progs/h_demon.mdl"), self->health);
		// return;
		return;
	}
	// cu_demon1_die1 ();
	qc::cu_demon1_die1();
	// }
}

// copper/cu_m_demon.qc:167
void cu_demon1_jumpabort ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jumpabort, 2);
	// void() cu_demon1_jumpabort =[  $leap10, cu_demon1_jump11 ] {}
	QCPP_STATE(36.0f, G->cu_demon1_jump11);
}

// copper/cu_m_demon.qc:169
void cu_demon1_jump1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump1, 2);
	// void() cu_demon1_jump1 =[ $leap1,  cu_demon1_jump2 ]
	QCPP_STATE(27.0f, G->cu_demon1_jump2);
	// cu_ai_face();
	qc::cu_ai_face();
	// if (!self.height) {
	if (!QI(E(G->self)->height))
	{
		// cu_demon1_run1();
		qc::cu_demon1_run1();
		// return;
		return;
	}
	// cu_ai_attack_finished(0.5);
	qc::cu_ai_attack_finished(0.5f);
	// sound (self, cu_CHAN_VOICE, "demon/djump.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55574, "demon/djump.wav"), 1.0f, G->TRUE_);
	// cu_nmfast();
	qc::cu_nmfast();
	// }
}

// copper/cu_m_demon.qc:182
void cu_demon1_jump2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump2, 2);
	// void() cu_demon1_jump2 =[ $leap2,  cu_demon1_jump3 ] {cu_nmfast(); cu_ai_face();}
	QCPP_STATE(28.0f, G->cu_demon1_jump3);
	QCPP_CALL(816416, 0, qct::cu_nmfast);
	QCPP_CALL(816417, 0, qct::cu_ai_face);
}

// copper/cu_m_demon.qc:183
void cu_demon1_jump3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump3, 2);
	// void() cu_demon1_jump3 =[ $leap3,  cu_demon1_jump4 ] {cu_nmfast(); cu_ai_face();}
	QCPP_STATE(29.0f, G->cu_demon1_jump4);
	QCPP_CALL(816420, 0, qct::cu_nmfast);
	QCPP_CALL(816421, 0, qct::cu_ai_face);
}

// copper/cu_m_demon.qc:184
void cu_demon1_jump4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump4, 2);
	// void() cu_demon1_jump4 =[ $leap4,  cu_demon1_jump5 ]
	QCPP_STATE(30.0f, G->cu_demon1_jump5);
	// cu_nmfast();
	QCPP_CALL(816424, 0, qct::cu_nmfast);
	// cu_ai_face();
	QCPP_CALL(816425, 0, qct::cu_ai_face);
	// cu_Demon_Jump();
	QCPP_CALL(816426, 0, qct::cu_Demon_Jump);
	// }
}

// copper/cu_m_demon.qc:190
void cu_demon1_jump5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump5, 2);
	// void() cu_demon1_jump5 =[ $leap5,  cu_demon1_jump6 ] {cu_nmfast();}
	QCPP_STATE(31.0f, G->cu_demon1_jump6);
	QCPP_CALL(816429, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:191
void cu_demon1_jump6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump6, 2);
	// void() cu_demon1_jump6 =[ $leap6,  cu_demon1_jump7 ] {cu_nmfast();}
	QCPP_STATE(32.0f, G->cu_demon1_jump7);
	QCPP_CALL(816432, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:192
void cu_demon1_jump7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump7, 2);
	// void() cu_demon1_jump7 =[ $leap7,  cu_demon1_jump8 ] {cu_nmfast();}
	QCPP_STATE(33.0f, G->cu_demon1_jump8);
	QCPP_CALL(816435, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:193
void cu_demon1_jump8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump8, 2);
	// void() cu_demon1_jump8 =[  $leap8,  cu_demon1_jump9 ] {cu_nmfast();}
	QCPP_STATE(34.0f, G->cu_demon1_jump9);
	QCPP_CALL(816438, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:194
void cu_demon1_jump9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump9, 2);
	// void() cu_demon1_jump9 =[  $leap9,  cu_demon1_jump10 ] {cu_nmfast();}
	QCPP_STATE(35.0f, G->cu_demon1_jump10);
	QCPP_CALL(816441, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:195
void cu_demon1_jump10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump10, 2);
	const Ent self = game::self ();
	// void() cu_demon1_jump10 =[  $leap10, cu_demon1_airthink ] {cu_nmfast();
	QCPP_STATE(36.0f, G->cu_demon1_airthink);
	qc::cu_nmfast();
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.cu_lifetime_finished = time + 3;
	self.set (&qfields::cu_lifetime_finished, G->time + 3.0f);
	// }
}

// copper/cu_m_demon.qc:199
void cu_demon1_jump11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump11, 2);
	// void() cu_demon1_jump11 =[  $leap11, cu_demon1_jump12 ] {cu_nmfast();}
	QCPP_STATE(37.0f, G->cu_demon1_jump12);
	QCPP_CALL(816453, 0, qct::cu_nmfast);
}

// copper/cu_m_demon.qc:200
void cu_demon1_jump12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_jump12, 2);
	// void() cu_demon1_jump12 =[  $leap12, cu_demon1_run1 ] {cu_nmfast();cu_ai_face();}
	QCPP_STATE(38.0f, G->cu_demon1_run1);
	QCPP_CALL(816456, 0, qct::cu_nmfast);
	QCPP_CALL(816457, 0, qct::cu_ai_face);
}

// copper/cu_m_demon.qc:204
void cu_demon1_airthink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_airthink, 8);
	int t0, t1;
	// self.think = cu_demon1_airthink;
	game::self ().set (&qfields::think, G->cu_demon1_airthink);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 816462);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// if (time >= self.cu_lifetime_finished)
	if (G->time >= E(G->self)->cu_lifetime_finished)
	{
		// cu_demon1_jump1();
		qc::cu_demon1_jump1();
		// return;
		return;
	}
	// if (self.origin == self.oldorigin && self.flags & cu_FL_ONGROUND)
	t0 = QI(qveq(E(G->self)->origin, E(G->self)->oldorigin));
	if (t0)
	{
		t1 = QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	}
	if (QF(t0) && QF(t1))
	{
		// cu_demon1_jump11();
		qc::cu_demon1_jump11();
		// return;
		return;
	}
	// self.oldorigin = self.origin;
	game::self ().set (&qfields::oldorigin, E(G->self)->origin);
	// }
}

// copper/cu_m_demon.qc:224
void cu_Demon_JumpTouchGround ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_JumpTouchGround, 3);
	const Ent self = game::self ();
	float t0;
	// if (!(self.flags & cu_FL_ONGROUND)) return;
	if (!QI((float)((int)self->flags & (int)G->FL_ONGROUND_)))
	{
		return;
	}
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// if (checkbottom(self))  // safely on ground
	t0 = QBUILTINF(qb::checkbottom, G->self) != 0.0f;
	if (QI(t0))
	{
		// if (time < self.cu_attack_finished)
		if (G->time < self->cu_attack_finished)
		{
			// cu_ai_attack_finished(1); // so don't keep doing it
			qc::cu_ai_attack_finished(1.0f);
		}
		// cu_demon1_jump11();
		qc::cu_demon1_jump11();
		// return;
		return;
	}
	// self.think = cu_demon1_jump1;
	self.set (&qfields::think, G->cu_demon1_jump1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// copper/cu_m_demon.qc:249
void cu_Demon_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_JumpTouch, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_ldmg, t0;
	// if (self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if (other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// if ( vlen(self.velocity) > 300 )
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// if (other.classname != "player" || time > self.cu_touch_time) // fix for landing on the player's head
			t0 = QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"));
			if (!QI(t0))
			{
				t1 = G->time > E(G->self)->cu_touch_time;
			}
			if (t0 || t1)
			{
				// if (other.classname == "player")
				if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
				{
					// self.cu_touch_time = time + 0.2;
					game::self ().set (&qfields::cu_touch_time, G->time + 0.200000003f);
				}
				// cu_ldmg = 40 + 10 * random();
				t0 = 10.0f * qbi::random();
				cu_ldmg = 40.0f + t0;
				// cu_T_Damage(other, self, self, cu_ldmg); // fiend leap counts as a ranged attack
				qc::cu_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), cu_ldmg, 0.0f);
				// cu_ai_attack_finished(0); // free to keep going ham
				qc::cu_ai_attack_finished(0.0f);
			}
			// cu_Demon_JumpTouchGround();
		}
	}
	qc::cu_Demon_JumpTouchGround();
	// }
}

// copper/cu_m_demon.qc:277
void cu_Demon_Jump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_Jump, 2);
	const Ent self = game::self ();
	glm::vec3 cu_leap, v0;
	// if (!self.speed) self.speed = cu_DEMON_LEAP_VEL;
	if (!QI(self->speed))
	{
		self.set (&qfields::speed, G->ad_CG_OGRE);
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// cu_leap = cu_SinCos(self.height);
	cu_leap = qc::cu_SinCos(self->height);
	// self.velocity = v_forward * cu_leap_y;
	self.set (&qfields::velocity, G->v_forward * cu_leap.y);
	// self.velocity_z = cu_leap_x;
	QSETF(G->self, fld::velocity_z, 816555, cu_leap.x);
	// self.velocity *= self.speed;
	v0 = self->velocity * self->speed;
	self.set (&qfields::velocity, v0);
	// self.touch = cu_Demon_JumpTouch;
	self.set (&qfields::touch, G->cu_Demon_JumpTouch);
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	F(OFS_RETURN) = qc::cu_not(self->flags, G->FL_ONGROUND_);
	self.set (&qfields::flags, F(OFS_RETURN));
	// self.height = 0;
	self.set (&qfields::height, 0.0f);
	// }
}

// copper/cu_m_demon.qc:304
float cu_Demon_JumpSweep (glm::vec3 cu_attack, float cu_ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_JumpSweep, 3);
	const Ent self = game::self ();
	float cu_headfails = F(77484); // (read before written on a path: the VM's slot)
	float cu_stepfails = F(77485); // (read before written on a path: the VM's slot)
	float cu_sweepdist, x, y, z;
	glm::vec3 cu_corner, cu_wmins, cu_dir, cu_arc, cu_hullsize;
	// float cu_sweepdist = 160;
	cu_sweepdist = 160.0f;
	// cu_arc = cu_SinCos(cu_ang - 1); // vert, horz
	cu_arc = qc::cu_SinCos(cu_ang - 1.0f);
	// cu_dir = cu_attack * cu_arc_y;
	cu_dir = cu_attack * cu_arc.y;
	// cu_dir_z = cu_arc_x;
	cu_dir.z = cu_arc.x;
	// cu_dir *= cu_sweepdist;
	cu_dir = cu_dir * cu_sweepdist;
	// traceline(self.origin, self.origin+cu_dir, cu_TRUE, self);
	QBUILTIN(qb::traceline, self->origin, self->origin + cu_dir, G->TRUE_, G->self);
	// if (trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_wmins = self.origin + self.mins + '0 0 0.1'; // just off the ground
	cu_wmins = (self->origin + self->mins) + glm::vec3(0.0f, 0.0f, 0.100000001f);
	// cu_hullsize = cu_VEC_HULL2_MAX - cu_VEC_HULL2_MIN;
	cu_hullsize = glm::vec3(64.0f, 64.0f, 88.0f);
	// for (x=0; x<=1; x+=1) for (y=0; y<=1; y+=1) for (z=0; z<=1; z+=1)
	x = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(x <= 1.0f)) break;
		y = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(y <= 1.0f)) break;
			z = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(z <= 1.0f)) break;
				// cu_corner = cu_wmins + cu_vec_scale(cu_hullsize, cu_Vector(x, y, z));
				QSETV(OFS_RETURN, qc::cu_Vector(x, y, z));
				cu_corner = cu_wmins + qc::cu_vec_scale(cu_hullsize, QV(OFS_RETURN));
				// traceline(cu_corner, cu_corner+cu_dir, cu_TRUE, self);
				QBUILTIN(qb::traceline, cu_corner, cu_corner + cu_dir, G->TRUE_, G->self);
				// if (trace_fraction < 1 || trace_startsolid || trace_allsolid )
				if (((G->trace_fraction < 1.0f) || G->trace_startsolid) || G->trace_allsolid)
				{
					// if (z) cu_headfails++;
					if (z != 0.0f)
					{
						cu_headfails = cu_headfails + 1.0f;
						// else cu_stepfails++;
					}
					else
					{
						cu_stepfails = cu_stepfails + 1.0f;
						// }
					}
				}
				z = z + 1.0f;
			}
			y = y + 1.0f;
		}
		x = x + 1.0f;
	}
	// if (cu_headfails && cu_stepfails) return cu_FALSE;
	if (cu_headfails && cu_stepfails)
	{
		return 0.0f;
	}
	// if (cu_headfails) return cu_DEMON_BLOCKED_HEAD; // ceiling too low, should try to aim lower
	if (cu_headfails != 0.0f)
	{
		return G->MGH_HORDE_SQUAD_CAT_ERROR_;
	}
	// if (cu_stepfails) return cu_DEMON_BLOCKED_TOE; // bottom blocked by a step or ledge, aim higher
	if (cu_stepfails != 0.0f)
	{
		return G->CONTENT_SOLID_;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_demon.qc:358
float cu_CheckDemonJumpClearance (glm::vec3 cu_attack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDemonJumpClearance, 3);
	const Ent self = game::self ();
	float cu_try, cu_last, t0, t1;
	// cu_attack_z = 0;
	cu_attack.z = 0.0f;
	// cu_attack = normalize(cu_attack);
	cu_attack = qbi::normalize(cu_attack);
	// cu_try = cu_Demon_JumpSweep(cu_attack, self.height);
	cu_try = qc::cu_Demon_JumpSweep(cu_attack, self->height);
	// cu_last = cu_try;
	cu_last = cu_try;
	// while (cu_try < 0 && cu_try == cu_last)
	for (;;)
	{
		frame.loop (4);
		t1 = cu_try == cu_last;
		if (!((cu_try < 0.0f) && t1)) break;
		// if (cu_try == cu_DEMON_BLOCKED_HEAD && self.height >= 15)
		t0 = cu_try == G->MGH_HORDE_SQUAD_CAT_ERROR_;
		if (QI(t0))
		{
			t1 = self->height >= 15.0f;
		}
		if (t0 && t1)
		{
			// self.speed += 25;
			self.set (&qfields::speed, self->speed + 25.0f);
			// self.height -= 10;
			self.set (&qfields::height, self->height - 10.0f);
			// cu_try = cu_Demon_JumpSweep(cu_attack, self.height);
			cu_try = qc::cu_Demon_JumpSweep(cu_attack, self->height);
			// else if (cu_try == cu_DEMON_BLOCKED_TOE && self.height <= 35)
			continue;
		}
		t0 = cu_try == G->CONTENT_SOLID_;
		if (QI(t0))
		{
			t1 = self->height <= 35.0f;
		}
		if (!(t0 && t1)) break;
		// self.height += 10;
		self.set (&qfields::height, self->height + 10.0f);
		// self.speed -= 25;
		self.set (&qfields::speed, self->speed - 25.0f);
		// cu_try = cu_Demon_JumpSweep(cu_attack, self.height);
		cu_try = qc::cu_Demon_JumpSweep(cu_attack, self->height);
	}
	// else break;
	// if (cu_try > 0)
	if (cu_try > 0.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// self.height = 0;
	self.set (&qfields::height, 0.0f);
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_demon.qc:404
float cu_CheckDemonJump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDemonJump, 3);
	const Ent self = game::self ();
	float t5 = F(87872); // (read before written on a path: the VM's slot)
	float cu_d, cu_ang, t4;
	glm::vec3 cu_org, cu_dir, cu_tgt, angles;
	// if (!(self.flags & cu_FL_ONGROUND))
	if (!QI((float)((int)self->flags & (int)G->FL_ONGROUND_)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_dir = self.enemy.origin - self.origin;
	cu_dir = E(self->enemy)->origin - self->origin;
	// cu_dir_z = cu_max(0, cu_dir_z * 2);
	cu_dir.z = qc::cu_max(0.0f, cu_dir.z * 2.0f);
	// cu_d = vlen(cu_dir);
	cu_d = qbi::vlen(cu_dir);
	// if (cu_d < 120) {//bprint("too close\n");
	if (cu_d < 120.0f)
	{
		// return cu_FALSE;}
		return 0.0f;
	}
	// if (cu_d > 360 && random() < 0.9) {//bprint("too far-ish\n");
	t4 = cu_d > 360.0f;
	if (QI(t4))
	{
		t5 = qbi::random() < 0.899999976f;
	}
	if (t4 && t5)
	{
		// return cu_FALSE;}
		return 0.0f;
	}
	// cu_org = self.origin;
	cu_org = self->origin;
	// cu_tgt = self.enemy.origin;
	cu_tgt = E(self->enemy)->origin;
	// if (!(self.enemy.flags & (cu_FL_ONGROUND|cu_FL_FLY)))
	if (!QI((float)((int)E(self->enemy)->flags & (int)513.0f)))
	{
		// if (self.enemy.velocity_z > 0) return cu_FALSE;
		if (E(self->enemy)->velocity.z > 0.0f)
		{
			return 0.0f;
		}
		// traceline(cu_tgt,cu_tgt-'0 0 96',cu_TRUE,self.enemy);
		QBUILTIN(qb::traceline, cu_tgt, cu_tgt - glm::vec3(0.0f, 0.0f, 96.0f), G->TRUE_, self->enemy.bits ());
		// if (trace_fraction == 1.0) return cu_FALSE;
		if (G->trace_fraction == 1.0f)
		{
			return 0.0f;
		}
		// cu_tgt = (cu_tgt + trace_endpos) * 0.5;
		cu_tgt = (cu_tgt + G->trace_endpos) * 0.5f;
	}
	// if (self.enemy.origin_z < self.origin_z - 16)
	if (E(self->enemy)->origin.z < (self->origin.z - 16.0f))
	{
		// cu_org_z += self.maxs_z;
		cu_org.z = cu_org.z + self->maxs.z;
		// cu_tgt_z += self.enemy.mins_z;
		cu_tgt.z = cu_tgt.z + E(self->enemy)->mins.z;
		// else if (self.enemy.origin_z > self.origin_z + 16)
	}
	else if (E(self->enemy)->origin.z > (self->origin.z + 16.0f))
	{
		// cu_org_z += self.mins_z;
		cu_org.z = cu_org.z + self->mins.z;
		// cu_tgt_z += self.enemy.maxs_z;
		cu_tgt.z = cu_tgt.z + E(self->enemy)->maxs.z;
	}
	// traceline(cu_org,cu_tgt,cu_TRUE,self);
	QBUILTIN(qb::traceline, cu_org, cu_tgt, G->TRUE_, G->self);
	// if (trace_fraction != 1.0){//bprint("not clear\n");
	if (G->trace_fraction != 1.0f)
	{
		// return cu_FALSE;}
		return 0.0f;
	}
	// cu_org = self.origin;
	cu_org = self->origin;
	// cu_d = cu_hdist(cu_tgt,cu_org);
	cu_d = qc::cu_hdist(cu_tgt, cu_org);
	// cu_tgt_z += cu_DEMON_LEAP_VVEL * (cu_d / cu_DEMON_LEAP_HVEL);
	cu_tgt.z = cu_tgt.z + (G->VR_THROW_MISSILE_SPEED_ * (cu_d / G->VR_TRAILER_CLEAN_RADIUS_));
	// cu_dir = normalize(cu_tgt - cu_org);
	cu_dir = qbi::normalize(cu_tgt - cu_org);
	// angles = vectoangles(cu_dir);
	angles = QBUILTINV(qb::vectoangles, cu_dir);
	// cu_ang = angles_x;
	cu_ang = angles.x;
	// if (cu_ang > 90) cu_ang -= 360;
	if (cu_ang > 90.0f)
	{
		cu_ang = cu_ang - 360.0f;
	}
	// if (cu_ang > 45 || cu_ang < -5 ){ //bprint("too steep\n");
	if ((cu_ang > 45.0f) || (cu_ang < -5.0f))
	{
		// return cu_FALSE;}
		return 0.0f;
	}
	// self.speed = cu_DEMON_LEAP_VEL;
	self.set (&qfields::speed, G->ad_CG_OGRE);
	// if (cu_ang < 8)
	if (cu_ang < 8.0f)
	{
		// self.speed -= (8-cu_ang) * 15; // super rough
		t4 = self->speed - ((8.0f - cu_ang) * 15.0f);
		self.set (&qfields::speed, t4);
		// cu_ang = 16 - cu_ang;
		cu_ang = 16.0f - cu_ang;
	}
	// self.height = cu_ang;
	self.set (&qfields::height, cu_ang);
	// return cu_CheckDemonJumpClearance(cu_dir);
	return qc::cu_CheckDemonJumpClearance(cu_dir);
}

// copper/cu_m_demon.qc:477
void cu_demon1_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta1, 2);
	// void() cu_demon1_atta1 = [ $attacka1, cu_demon1_atta2 ] {cu_nmfast(); cu_ai_charge(4);}
	QCPP_STATE(54.0f, G->cu_demon1_atta2);
	QCPP_CALL(816822, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(816824, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:478
void cu_demon1_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta2, 2);
	// void() cu_demon1_atta2 = [ $attacka2, cu_demon1_atta3 ] {cu_nmfast(); cu_ai_charge(0);}
	QCPP_STATE(55.0f, G->cu_demon1_atta3);
	QCPP_CALL(816827, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(816829, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:479
void cu_demon1_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta3, 2);
	// void() cu_demon1_atta3 = [ $attacka3, cu_demon1_atta4 ] {cu_nmfast(); cu_ai_charge(0);}
	QCPP_STATE(56.0f, G->cu_demon1_atta4);
	QCPP_CALL(816832, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(816834, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:480
void cu_demon1_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta4, 2);
	// void() cu_demon1_atta4 = [ $attacka4, cu_demon1_atta5 ] {cu_nmfast(); cu_ai_charge(1);}
	QCPP_STATE(57.0f, G->cu_demon1_atta5);
	QCPP_CALL(816837, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(816839, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:481
void cu_demon1_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta5, 2);
	// void() cu_demon1_atta5 = [ $attacka5, cu_demon1_atta6 ] {cu_nmfast(); cu_ai_charge(2); cu_Demon_Melee(200);}
	QCPP_STATE(58.0f, G->cu_demon1_atta6);
	QCPP_CALL(816842, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(816844, 1, qct::cu_ai_charge);
	F(OFS_PARM0) = 200.0f;
	QCPP_CALL(816846, 1, qct::cu_Demon_Melee);
}

// copper/cu_m_demon.qc:482
void cu_demon1_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta6, 2);
	// void() cu_demon1_atta6 = [ $attacka6, cu_demon1_atta7 ] {cu_nmfast(); cu_ai_charge(1);}
	QCPP_STATE(59.0f, G->cu_demon1_atta7);
	QCPP_CALL(816849, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(816851, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:483
void cu_demon1_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta7, 2);
	// void() cu_demon1_atta7 = [ $attacka7, cu_demon1_atta8 ] {cu_nmfast(); cu_ai_charge(6);}
	QCPP_STATE(60.0f, G->cu_demon1_atta8);
	QCPP_CALL(816854, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(816856, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:484
void cu_demon1_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta8, 2);
	// void() cu_demon1_atta8 = [ $attacka8, cu_demon1_atta9 ] {cu_nmfast(); cu_ai_charge(8);}
	QCPP_STATE(61.0f, G->cu_demon1_atta9);
	QCPP_CALL(816859, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(816861, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:485
void cu_demon1_atta9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta9, 2);
	// void() cu_demon1_atta9 = [ $attacka9, cu_demon1_atta10 ] {cu_nmfast(); cu_ai_charge(4);}
	QCPP_STATE(62.0f, G->cu_demon1_atta10);
	QCPP_CALL(816864, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(816866, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:486
void cu_demon1_atta10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta10, 2);
	// void() cu_demon1_atta10 = [ $attacka10, cu_demon1_atta11 ] {cu_nmfast(); cu_ai_charge(2);}
	QCPP_STATE(63.0f, G->cu_demon1_atta11);
	QCPP_CALL(816869, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(816871, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:487
void cu_demon1_atta11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta11, 2);
	// void() cu_demon1_atta11 = [ $attacka11, cu_demon1_atta12 ] {cu_nmfast(); cu_Demon_Melee(-200);}
	QCPP_STATE(64.0f, G->cu_demon1_atta12);
	QCPP_CALL(816874, 0, qct::cu_nmfast);
	F(OFS_PARM0) = -200.0f;
	QCPP_CALL(816876, 1, qct::cu_Demon_Melee);
}

// copper/cu_m_demon.qc:488
void cu_demon1_atta12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta12, 2);
	// void() cu_demon1_atta12 = [ $attacka12, cu_demon1_atta13 ] {cu_nmfast(); cu_ai_charge(5);}
	QCPP_STATE(65.0f, G->cu_demon1_atta13);
	QCPP_CALL(816879, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(816881, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:489
void cu_demon1_atta13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta13, 2);
	// void() cu_demon1_atta13 = [ $attacka13, cu_demon1_atta14 ] {cu_nmfast(); cu_ai_charge(8);}
	QCPP_STATE(66.0f, G->cu_demon1_atta14);
	QCPP_CALL(816884, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(816886, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:490
void cu_demon1_atta14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta14, 2);
	// void() cu_demon1_atta14 = [ $attacka14, cu_demon1_atta15 ] {cu_nmfast(); cu_ai_charge(4);}
	QCPP_STATE(67.0f, G->cu_demon1_atta15);
	QCPP_CALL(816889, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(816891, 1, qct::cu_ai_charge);
}

// copper/cu_m_demon.qc:491
void cu_demon1_atta15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_atta15, 2);
	float t0;
	// void() cu_demon1_atta15 = [ $attacka15, cu_demon1_run1  ] {cu_nmfast(); cu_ai_charge(4);
	QCPP_STATE(68.0f, G->cu_demon1_run1);
	qc::cu_nmfast();
	qc::cu_ai_charge(4.0f);
	// cu_enemy_range = cu_range(self.enemy);
	G->cu_enemy_range = qc::cu_range(QI(E(G->self)->enemy.bits ()));
	// if (cu_CheckDemonMelee()) self.think = cu_demon1_atta1; // skip the one flash of run1, it makes the feet jump
	t0 = qc::cu_CheckDemonMelee() != 0.0f;
	if (QI(t0))
	{
		game::self ().set (&qfields::think, G->cu_demon1_atta1);
	}
	// }
}

// copper/cu_m_demon.qc:504
float cu_CheckDemonMelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDemonMelee, 2);
	const Ent self = game::self ();
	bool t0, t1;
	// if ( !cu_alive(self.enemy) ||      // is dead
	t0 = !qc::cu_alive(QI(self->enemy.bits ()));
	// cu_enemy_range > cu_RANGE_MELEE ||   // can't reach
	t1 = G->cu_enemy_range > G->cVR_OffHand;
	t0 = t0 || t1;
	if (!t0)
	{
		// !cu_z_overlap(self.enemy) ||    // too high or low
		t1 = !qc::cu_z_overlap(QI(self->enemy.bits ()));
	}
	t0 = t0 || t1;
	if (!t0)
	{
		// !cu_CanDamage(self.enemy, self.origin) )  // can't hit
		t1 = !qc::cu_CanDamage(QI(self->enemy.bits ()), self->origin);
	}
	if (t0 || t1)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_demon.qc:514
void cu_Demon_Melee (float cu_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_Melee, 1);
	float cu_ldmg;
	int t0;
	glm::vec3 cu_delta, v0;
	// cu_ai_face ();
	qc::cu_ai_face();
	// walkmove (self.ideal_yaw, 12); // allow a little closing
	QBUILTIN(qb::walkmove, E(G->self)->ideal_yaw, 12.0f);
	// cu_delta = self.enemy.origin - self.origin;
	cu_delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if (vlen(cu_delta) > 100)
	t0 = QI(qbi::vlen(cu_delta) > 100.0f);
	if (t0)
	{
		// return;
		return;
	}
	// if (!cu_CanDamage (self.enemy, self.origin))
	t0 = QI(qc::cu_CanDamage(QI(E(G->self)->enemy.bits ()), E(G->self)->origin));
	if (!t0)
	{
		// return;
		return;
	}
	// sound (self, cu_CHAN_WEAPON, "demon/dhit2.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55573, "demon/dhit2.wav"), 1.0f, G->TRUE_);
	// cu_ldmg = 10 + 5*random();
	t0 = QI(5.0f * qbi::random());
	cu_ldmg = 10.0f + QF(t0);
	// cu_T_Damage (self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), cu_ldmg, G->FL_CLIENT_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// cu_SpawnMeatSpray (self.origin + v_forward*16, cu_side * v_right);
	v0 = E(G->self)->origin + (G->v_forward * 16.0f);
	qc::cu_SpawnMeatSpray(v0, cu_side * G->v_right);
	// }
}

// copper/cu_m_demon.qc:539
float cu_DemonCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DemonCheckAttack, 3);
	const Ent self = game::self ();
	float t0;
	// if (time < self.cu_attack_finished) return cu_FALSE;
	if (G->time < self->cu_attack_finished)
	{
		return 0.0f;
	}
	// if (!cu_CheckClearAttack())
	t0 = qc::cu_CheckClearAttack();
	if (!QI(t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_CheckDemonMelee())
	t0 = qc::cu_CheckDemonMelee() != 0.0f;
	if (QI(t0))
	{
		// self.cu_attack_state = cu_AS_MELEE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_CheckDemonJump())
	t0 = qc::cu_CheckDemonJump() != 0.0f;
	if (QI(t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// self.speed = cu_DEMON_LEAP_VEL;
	self.set (&qfields::speed, G->ad_CG_OGRE);
	// self.height = 0;
	self.set (&qfields::height, 0.0f);
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_demon.qc:568
void cu_monster_demon_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_demon_spawn, 7);
	// self.classname = "monster_demon1";
	game::self ().set (&qfields::classname, game::Str (QSTR(53520, "monster_demon1")));
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/demon.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55468, "progs/demon.mdl"));
	// setsize (self, cu_VEC_HULL2_MIN, '32 32 40');
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, glm::vec3(32.0f, 32.0f, 40.0f));
	// self.health = 300;
	game::self ().set (&qfields::health, 300.0f);
	// self.yaw_speed = 30;
	game::self ().set (&qfields::yaw_speed, 30.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	game::self ().set (&qfields::cu_customflags, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	// self.cu_th_stand = cu_demon1_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_demon1_stand1);
	// self.cu_th_walk = cu_demon1_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_demon1_walk1);
	// self.cu_th_run = cu_demon1_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_demon1_run1);
	// self.cu_th_die = cu_demon_die;
	game::self ().set (&qfields::cu_th_die, G->cu_demon_die);
	// self.cu_th_melee = cu_demon1_atta1;
	game::self ().set (&qfields::cu_th_melee, G->cu_demon1_atta1);
	// self.cu_th_missile = cu_demon1_jump1;
	game::self ().set (&qfields::cu_th_missile, G->cu_demon1_jump1);
	// self.cu_th_pain = cu_demon1_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_demon1_pain);
	// self.cu_th_checkattack = cu_DemonCheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_DemonCheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was eviscerated by a Fiend";
		game::self ().set (&qfields::deathtype, game::Str (QSTR(76052, "was eviscerated by a Fiend")));
	}
	// cu_walkmonster_start();
	qc::cu_walkmonster_start();
	// }
}

// copper/cu_m_demon.qc:598
void cu_monster_demon_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_demon_spawner, 2);
	// void() cu_monster_demon_spawner = {cu_mon_spawner_use(cu_monster_demon_spawn);}
	I(OFS_PARM0) = G->cu_monster_demon_spawn.num ();
	QCPP_CALL(817037, 1, qct::cu_mon_spawner_use);
}

/*cu:QUAKED monster_demon1 (1 0 0) (-32 -32 -24) (32 32 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Fiend (Demon), 300 health points.

Flags:
"ambush"	only wake up on seeing the player, not another monster getting angry
"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_demon.qc:619
void cu_monster_demon1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_demon1, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model ("progs/demon.mdl");
	QBUILTIN(qb::precache_model, QSTR(55468, "progs/demon.mdl"));
	// precache_model ("progs/h_demon.mdl");
	QBUILTIN(qb::precache_model, QSTR(53708, "progs/h_demon.mdl"));
	// precache_sound ("demon/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55572, "demon/ddeath.wav"));
	// precache_sound ("demon/dhit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55573, "demon/dhit2.wav"));
	// precache_sound ("demon/djump.wav");
	QBUILTIN(qb::precache_sound, QSTR(55574, "demon/djump.wav"));
	// precache_sound ("demon/dpain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55575, "demon/dpain1.wav"));
	// precache_sound ("demon/idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55576, "demon/idle1.wav"));
	// precache_sound ("demon/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53632, "demon/sight2.wav"));
	// precache_sound ("misc/null.wav");
	QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
	// self.health = 300;
	game::self ().set (&qfields::health, 300.0f);
	// setsize (self, cu_VEC_HULL2_MIN, '32 32 40');
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, glm::vec3(32.0f, 32.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_demon_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_demon_spawner.num ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_demon_spawn();
	qc::cu_monster_demon_spawn();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_demon1_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand1 ();
	QCPP_DONEG();
}
void cu_demon1_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand2 ();
	QCPP_DONEG();
}
void cu_demon1_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand3 ();
	QCPP_DONEG();
}
void cu_demon1_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand4 ();
	QCPP_DONEG();
}
void cu_demon1_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand5 ();
	QCPP_DONEG();
}
void cu_demon1_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand6 ();
	QCPP_DONEG();
}
void cu_demon1_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand7 ();
	QCPP_DONEG();
}
void cu_demon1_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand8 ();
	QCPP_DONEG();
}
void cu_demon1_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand9 ();
	QCPP_DONEG();
}
void cu_demon1_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand10 ();
	QCPP_DONEG();
}
void cu_demon1_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand11 ();
	QCPP_DONEG();
}
void cu_demon1_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand12 ();
	QCPP_DONEG();
}
void cu_demon1_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_stand13 ();
	QCPP_DONEG();
}
void cu_demon1_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_walk1 ();
	QCPP_DONEG();
}
void cu_demon1_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_walk2 ();
	QCPP_DONEG();
}
void cu_demon1_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_walk3 ();
	QCPP_DONEG();
}
void cu_demon1_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_walk4 ();
	QCPP_DONEG();
}
void cu_demon1_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_walk5 ();
	QCPP_DONEG();
}
void cu_demon1_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_walk6 ();
	QCPP_DONEG();
}
void cu_demon1_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_walk7 ();
	QCPP_DONEG();
}
void cu_demon1_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_walk8 ();
	QCPP_DONEG();
}
void cu_demon1_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_run1 ();
	QCPP_DONEG();
}
void cu_demon1_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_run2 ();
	QCPP_DONEG();
}
void cu_demon1_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_run3 ();
	QCPP_DONEG();
}
void cu_demon1_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_run4 ();
	QCPP_DONEG();
}
void cu_demon1_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_run5 ();
	QCPP_DONEG();
}
void cu_demon1_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_run6 ();
	QCPP_DONEG();
}
void cu_demon1_charge1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_charge1 ();
	QCPP_DONEG();
}
void cu_demon1_charge2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_charge2 ();
	QCPP_DONEG();
}
void cu_demon1_charge3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_charge3 ();
	QCPP_DONEG();
}
void cu_demon1_charge4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_charge4 ();
	QCPP_DONEG();
}
void cu_demon1_charge5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_charge5 ();
	QCPP_DONEG();
}
void cu_demon1_charge6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_charge6 ();
	QCPP_DONEG();
}
void cu_demon1_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_pain1 ();
	QCPP_DONEG();
}
void cu_demon1_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_pain2 ();
	QCPP_DONEG();
}
void cu_demon1_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_pain3 ();
	QCPP_DONEG();
}
void cu_demon1_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_pain4 ();
	QCPP_DONEG();
}
void cu_demon1_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_pain5 ();
	QCPP_DONEG();
}
void cu_demon1_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_pain6 ();
	QCPP_DONEG();
}
void cu_demon1_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_demon1_die1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_die1 ();
	QCPP_DONEG();
}
void cu_demon1_die2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_die2 ();
	QCPP_DONEG();
}
void cu_demon1_die3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_die3 ();
	QCPP_DONEG();
}
void cu_demon1_die4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_die4 ();
	QCPP_DONEG();
}
void cu_demon1_die5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_die5 ();
	QCPP_DONEG();
}
void cu_demon1_die6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_die6 ();
	QCPP_DONEG();
}
void cu_demon1_die7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_die7 ();
	QCPP_DONEG();
}
void cu_demon1_die8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_die8 ();
	QCPP_DONEG();
}
void cu_demon1_die9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_die9 ();
	QCPP_DONEG();
}
void cu_demon_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon_die ();
	QCPP_DONEG();
}
void cu_demon1_jumpabort ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jumpabort ();
	QCPP_DONEG();
}
void cu_demon1_jump1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump1 ();
	QCPP_DONEG();
}
void cu_demon1_jump2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump2 ();
	QCPP_DONEG();
}
void cu_demon1_jump3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump3 ();
	QCPP_DONEG();
}
void cu_demon1_jump4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump4 ();
	QCPP_DONEG();
}
void cu_demon1_jump5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump5 ();
	QCPP_DONEG();
}
void cu_demon1_jump6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump6 ();
	QCPP_DONEG();
}
void cu_demon1_jump7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump7 ();
	QCPP_DONEG();
}
void cu_demon1_jump8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump8 ();
	QCPP_DONEG();
}
void cu_demon1_jump9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump9 ();
	QCPP_DONEG();
}
void cu_demon1_jump10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump10 ();
	QCPP_DONEG();
}
void cu_demon1_jump11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump11 ();
	QCPP_DONEG();
}
void cu_demon1_jump12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_jump12 ();
	QCPP_DONEG();
}
void cu_demon1_airthink ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_airthink ();
	QCPP_DONEG();
}
void cu_Demon_JumpTouchGround ()
{
	float *const qg = qcvm->globals;
	qc::cu_Demon_JumpTouchGround ();
	QCPP_DONEG();
}
void cu_Demon_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_Demon_JumpTouch ();
	QCPP_DONEG();
}
void cu_Demon_Jump ()
{
	float *const qg = qcvm->globals;
	qc::cu_Demon_Jump ();
	QCPP_DONEG();
}
void cu_Demon_JumpSweep ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_Demon_JumpSweep (QV(OFS_PARM0), F(OFS_PARM1));
}
void cu_CheckDemonJumpClearance ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckDemonJumpClearance (QV(OFS_PARM0));
}
void cu_CheckDemonJump ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckDemonJump ();
}
void cu_demon1_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta1 ();
	QCPP_DONEG();
}
void cu_demon1_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta2 ();
	QCPP_DONEG();
}
void cu_demon1_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta3 ();
	QCPP_DONEG();
}
void cu_demon1_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta4 ();
	QCPP_DONEG();
}
void cu_demon1_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta5 ();
	QCPP_DONEG();
}
void cu_demon1_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta6 ();
	QCPP_DONEG();
}
void cu_demon1_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta7 ();
	QCPP_DONEG();
}
void cu_demon1_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta8 ();
	QCPP_DONEG();
}
void cu_demon1_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta9 ();
	QCPP_DONEG();
}
void cu_demon1_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta10 ();
	QCPP_DONEG();
}
void cu_demon1_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta11 ();
	QCPP_DONEG();
}
void cu_demon1_atta12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta12 ();
	QCPP_DONEG();
}
void cu_demon1_atta13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta13 ();
	QCPP_DONEG();
}
void cu_demon1_atta14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta14 ();
	QCPP_DONEG();
}
void cu_demon1_atta15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_demon1_atta15 ();
	QCPP_DONEG();
}
void cu_CheckDemonMelee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckDemonMelee ();
}
void cu_Demon_Melee ()
{
	float *const qg = qcvm->globals;
	qc::cu_Demon_Melee (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_DemonCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_DemonCheckAttack ();
}
void cu_monster_demon_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_demon_spawn ();
	QCPP_DONEG();
}
void cu_monster_demon_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_demon_spawner ();
	QCPP_DONEG();
}
void cu_monster_demon1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_demon1 ();
	QCPP_DONEG();
}
} // namespace qct
