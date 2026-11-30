// ad_mon_swampling.cpp -- the game code of QuakeC's ad/ad_mon_swampling.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_swampling.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_swampling.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_movespeed = 3089;
constexpr int origin_z = 12;
constexpr int view_ofs_z = 64;
constexpr int angles_y = 20;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int checkbottom = 35;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int pointcontents = 36;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_swampling_idle1 = 17449;
constexpr int ad_swampling_idle2 = 17450;
constexpr int ad_swampling_idle3 = 17451;
constexpr int ad_swampling_idle4 = 17452;
constexpr int ad_swampling_idle5 = 17453;
constexpr int ad_swampling_idle6 = 17454;
constexpr int ad_swampling_idle7 = 17455;
constexpr int ad_swampling_idle8 = 17456;
constexpr int ad_swampling_idle9 = 17457;
constexpr int ad_swampling_idle10 = 17458;
constexpr int ad_swampling_idle11 = 17459;
constexpr int ad_swampling_idle12 = 17460;
constexpr int ad_swampling_idle13 = 17461;
constexpr int ad_swampling_walk1 = 17462;
constexpr int ad_swampling_walk2 = 17463;
constexpr int ad_swampling_walk3 = 17464;
constexpr int ad_swampling_walk4 = 17465;
constexpr int ad_swampling_walk5 = 17466;
constexpr int ad_swampling_runpause = 17467;
constexpr int ad_swampling_runp1 = 17468;
constexpr int ad_swampling_runp2 = 17469;
constexpr int ad_swampling_runp3 = 17470;
constexpr int ad_swampling_runp4 = 17471;
constexpr int ad_swampling_runp5 = 17472;
constexpr int ad_swampling_runp6 = 17473;
constexpr int ad_swampling_runp7 = 17474;
constexpr int ad_swampling_runp8 = 17475;
constexpr int ad_swampling_runp9 = 17476;
constexpr int ad_swampling_runp10 = 17477;
constexpr int ad_swampling_runp11 = 17478;
constexpr int ad_swampling_runp12 = 17479;
constexpr int ad_swampling_runp13 = 17480;
constexpr int ad_swampling_checkpause = 17481;
constexpr int ad_swampling_run1 = 17482;
constexpr int ad_swampling_run2 = 17483;
constexpr int ad_swampling_run3 = 17484;
constexpr int ad_swampling_run4 = 17485;
constexpr int ad_swampling_run5 = 17486;
constexpr int ad_swampling_run6 = 17487;
constexpr int ad_swampling_run7 = 17488;
constexpr int ad_swampling_run8 = 17489;
constexpr int ad_swampling_slide1 = 17490;
constexpr int ad_swampling_slide2 = 17491;
constexpr int ad_swampling_slide3 = 17492;
constexpr int ad_swampling_slide4 = 17493;
constexpr int ad_swampling_slide5 = 17494;
constexpr int ad_swampling_spitacid = 17495;
constexpr int ad_swampling_spit1 = 17496;
constexpr int ad_swampling_spit2 = 17497;
constexpr int ad_swampling_spit3 = 17498;
constexpr int ad_swampling_spit4 = 17499;
constexpr int ad_swampling_spit5 = 17500;
constexpr int ad_swampling_spit6 = 17501;
constexpr int ad_swampling_spit7 = 17502;
constexpr int ad_swampling_spit8 = 17503;
constexpr int ad_swampling_spit9 = 17504;
constexpr int ad_swampling_melee = 17505;
constexpr int ad_swampling_bite1 = 17506;
constexpr int ad_swampling_bite2 = 17507;
constexpr int ad_swampling_bite3 = 17508;
constexpr int ad_swampling_bite4 = 17509;
constexpr int ad_swampling_bite5 = 17510;
constexpr int ad_swampling_bite6 = 17511;
constexpr int ad_swampling_bite7 = 17512;
constexpr int ad_swampling_JumpTouch = 17513;
constexpr int ad_swampling_leap1 = 17514;
constexpr int ad_swampling_leap2 = 17515;
constexpr int ad_swampling_leap3 = 17516;
constexpr int ad_swampling_leap4 = 17517;
constexpr int ad_swampling_leap5 = 17518;
constexpr int ad_swampling_leap6 = 17519;
constexpr int ad_swampling_leap7 = 17520;
constexpr int ad_swampling_leap8 = 17521;
constexpr int ad_swampling_leap9 = 17522;
constexpr int ad_swampling_idleup1 = 17523;
constexpr int ad_swampling_idleup2 = 17524;
constexpr int ad_swampling_idleup3 = 17525;
constexpr int ad_swampling_idleup4 = 17526;
constexpr int ad_swampling_idleup5 = 17527;
constexpr int ad_swampling_idleup6 = 17528;
constexpr int ad_swampling_droptouch = 17529;
constexpr int ad_swampling_drop1 = 17530;
constexpr int ad_swampling_drop2 = 17531;
constexpr int ad_swampling_drop3 = 17532;
constexpr int ad_swampling_drop4 = 17533;
constexpr int ad_swampling_drop5 = 17534;
constexpr int ad_swampling_wakeup = 17535;
constexpr int ad_swampling_growangle = 17536;
constexpr int ad_swampling_grow1 = 17537;
constexpr int ad_swampling_grow2 = 17538;
constexpr int ad_swampling_grow3 = 17539;
constexpr int ad_swampling_grow4 = 17540;
constexpr int ad_swampling_grow5 = 17541;
constexpr int ad_swampling_grow6 = 17542;
constexpr int ad_swampling_grow7 = 17543;
constexpr int ad_swampling_grow8 = 17544;
constexpr int ad_swampling_grow9 = 17545;
constexpr int ad_swampling_grow10 = 17546;
constexpr int ad_swampling_grow = 17547;
constexpr int ad_swampling_pain1 = 17548;
constexpr int ad_swampling_pain2 = 17549;
constexpr int ad_swampling_pain = 17550;
constexpr int ad_swampling_die1 = 17551;
constexpr int ad_swampling_die2 = 17552;
constexpr int ad_swampling_die3 = 17553;
constexpr int ad_swampling_die4 = 17554;
constexpr int ad_swampling_die5 = 17555;
constexpr int ad_swampling_die6 = 17556;
constexpr int ad_swampling_dieB1 = 17557;
constexpr int ad_swampling_dieB2 = 17558;
constexpr int ad_swampling_dieB3 = 17559;
constexpr int ad_swampling_dieB4 = 17560;
constexpr int ad_swampling_dieB5 = 17561;
constexpr int ad_swampling_dieB6 = 17562;
constexpr int ad_swampling_dieB7 = 17563;
constexpr int ad_swampling_die = 17564;
constexpr int ad_monster_swampling = 17565;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_swampling.qc:40
void ad_swampling_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle1, 2);
	// void() ad_swampling_idle1 =[ $idle1, ad_swampling_idle2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_swampling_idle2);
	QCPP_CALL(585664, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(585665, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:41
void ad_swampling_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle2, 2);
	// void() ad_swampling_idle2 =[ $idle2, ad_swampling_idle3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_swampling_idle3);
	QCPP_CALL(585668, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:42
void ad_swampling_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle3, 2);
	// void() ad_swampling_idle3 =[ $idle3, ad_swampling_idle4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_swampling_idle4);
	QCPP_CALL(585671, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:43
void ad_swampling_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle4, 2);
	// void() ad_swampling_idle4 =[ $idle4, ad_swampling_idle5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_swampling_idle5);
	QCPP_CALL(585674, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:44
void ad_swampling_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle5, 2);
	// void() ad_swampling_idle5 =[ $idle5, ad_swampling_idle6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_swampling_idle6);
	QCPP_CALL(585677, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:45
void ad_swampling_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle6, 2);
	// void() ad_swampling_idle6 =[ $idle6, ad_swampling_idle7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_swampling_idle7);
	QCPP_CALL(585680, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:46
void ad_swampling_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle7, 2);
	// void() ad_swampling_idle7 =[ $idle7, ad_swampling_idle8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_swampling_idle8);
	QCPP_CALL(585683, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:47
void ad_swampling_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle8, 2);
	// void() ad_swampling_idle8 =[ $idle8, ad_swampling_idle9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_swampling_idle9);
	QCPP_CALL(585686, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:48
void ad_swampling_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle9, 2);
	// void() ad_swampling_idle9 =[ $idle9, ad_swampling_idle10] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_swampling_idle10);
	QCPP_CALL(585689, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:49
void ad_swampling_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle10, 2);
	// void() ad_swampling_idle10=[ $idle10,ad_swampling_idle11] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_swampling_idle11);
	QCPP_CALL(585692, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:50
void ad_swampling_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle11, 2);
	// void() ad_swampling_idle11=[ $idle11,ad_swampling_idle12] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_swampling_idle12);
	QCPP_CALL(585695, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:51
void ad_swampling_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle12, 2);
	// void() ad_swampling_idle12=[ $idle12,ad_swampling_idle13] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_swampling_idle13);
	QCPP_CALL(585698, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:52
void ad_swampling_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idle13, 2);
	// void() ad_swampling_idle13=[ $idle13,ad_swampling_idle1 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_swampling_idle1);
	QCPP_CALL(585701, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:55
void ad_swampling_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_walk1, 2);
	// void() ad_swampling_walk1 =[ $walk1, ad_swampling_walk2 ] {ad_monster_idle_sound();ad_ai_walk(4);};
	QCPP_STATE(34.0f, G->ad_swampling_walk2);
	QCPP_CALL(585704, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(585706, 1, qct::ad_ai_walk);
}

// ad/ad_mon_swampling.qc:56
void ad_swampling_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_walk2, 3);
	// void() ad_swampling_walk2 =[ $walk2, ad_swampling_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(35.0f, G->ad_swampling_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(585710, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(585712, 1, qct::ad_ai_walk);
}

// ad/ad_mon_swampling.qc:57
void ad_swampling_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_walk3, 3);
	// void() ad_swampling_walk3 =[ $walk3, ad_swampling_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(36.0f, G->ad_swampling_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(585716, 1, qct::ad_ai_walk);
}

// ad/ad_mon_swampling.qc:58
void ad_swampling_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_walk4, 3);
	// void() ad_swampling_walk4 =[ $walk4, ad_swampling_walk5 ] {ad_ai_walk(5);};
	QCPP_STATE(37.0f, G->ad_swampling_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(585720, 1, qct::ad_ai_walk);
}

// ad/ad_mon_swampling.qc:59
void ad_swampling_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_walk5, 3);
	// void() ad_swampling_walk5 =[ $walk5, ad_swampling_walk1 ] {ad_ai_walk(5);};
	QCPP_STATE(38.0f, G->ad_swampling_walk1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(585724, 1, qct::ad_ai_walk);
}

// ad/ad_mon_swampling.qc:63
void ad_swampling_runpause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runpause, 2);
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.jump_flag < time) self.ad_th_run();
	if (E(G->self)->jump_flag < G->time)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F(OFS_RETURN) = qc::ad_range_distance(QI(E(G->self)->enemy.bits ()), G->cVR_OffHand);
	game::self ().set (&qfields::ad_enemydist, F(OFS_RETURN));
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) self.ad_th_run();
	if (E(G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_swampling.qc:75
void ad_swampling_runp1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp1, 2);
	// void() ad_swampling_runp1 =[ $idle1, ad_swampling_runp2 ] {ad_swampling_runpause();};
	QCPP_STATE(0.0f, G->ad_swampling_runp2);
	QCPP_CALL(585750, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:76
void ad_swampling_runp2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp2, 2);
	// void() ad_swampling_runp2 =[ $idle2, ad_swampling_runp3 ] {ad_swampling_runpause();};
	QCPP_STATE(1.0f, G->ad_swampling_runp3);
	QCPP_CALL(585753, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:77
void ad_swampling_runp3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp3, 2);
	// void() ad_swampling_runp3 =[ $idle3, ad_swampling_runp4 ] {ad_swampling_runpause();};
	QCPP_STATE(2.0f, G->ad_swampling_runp4);
	QCPP_CALL(585756, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:78
void ad_swampling_runp4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp4, 2);
	// void() ad_swampling_runp4 =[ $idle4, ad_swampling_runp5 ] {ad_swampling_runpause();};
	QCPP_STATE(3.0f, G->ad_swampling_runp5);
	QCPP_CALL(585759, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:79
void ad_swampling_runp5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp5, 2);
	// void() ad_swampling_runp5 =[ $idle5, ad_swampling_runp6 ] {ad_swampling_runpause();};
	QCPP_STATE(4.0f, G->ad_swampling_runp6);
	QCPP_CALL(585762, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:80
void ad_swampling_runp6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp6, 2);
	// void() ad_swampling_runp6 =[ $idle6, ad_swampling_runp7 ] {ad_swampling_runpause();};
	QCPP_STATE(5.0f, G->ad_swampling_runp7);
	QCPP_CALL(585765, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:81
void ad_swampling_runp7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp7, 2);
	// void() ad_swampling_runp7 =[ $idle7, ad_swampling_runp8 ] {ad_swampling_runpause();};
	QCPP_STATE(6.0f, G->ad_swampling_runp8);
	QCPP_CALL(585768, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:82
void ad_swampling_runp8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp8, 2);
	// void() ad_swampling_runp8 =[ $idle8, ad_swampling_runp9 ] {ad_swampling_runpause();};
	QCPP_STATE(7.0f, G->ad_swampling_runp9);
	QCPP_CALL(585771, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:83
void ad_swampling_runp9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp9, 2);
	// void() ad_swampling_runp9 =[ $idle9, ad_swampling_runp10 ] {ad_swampling_runpause();};
	QCPP_STATE(8.0f, G->ad_swampling_runp10);
	QCPP_CALL(585774, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:84
void ad_swampling_runp10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp10, 2);
	// void() ad_swampling_runp10 =[ $idle10,ad_swampling_runp11 ] {ad_swampling_runpause();};
	QCPP_STATE(9.0f, G->ad_swampling_runp11);
	QCPP_CALL(585777, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:85
void ad_swampling_runp11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp11, 2);
	// void() ad_swampling_runp11 =[ $idle11,ad_swampling_runp12 ] {ad_swampling_runpause();};
	QCPP_STATE(10.0f, G->ad_swampling_runp12);
	QCPP_CALL(585780, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:86
void ad_swampling_runp12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp12, 2);
	// void() ad_swampling_runp12 =[ $idle12,ad_swampling_runp13 ] {ad_swampling_runpause();};
	QCPP_STATE(11.0f, G->ad_swampling_runp13);
	QCPP_CALL(585783, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:87
void ad_swampling_runp13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_runp13, 2);
	// void() ad_swampling_runp13 =[ $idle13,ad_swampling_runp1 ] {ad_swampling_runpause();};
	QCPP_STATE(12.0f, G->ad_swampling_runp1);
	QCPP_CALL(585786, 0, qct::ad_swampling_runpause);
}

// ad/ad_mon_swampling.qc:91
void ad_swampling_checkpause (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_checkpause, 2);
	int t0, t1;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// self.ad_movespeed = self.ad_movespeed + 1;
	t1 = QCPP_ADDRESS(G->self, fld::ad_movespeed, 585797);
	QCPP_STOREP(t1, QI(E(G->self)->ad_movespeed + 1.0f));
	// ad_ai_run(ad_dist + self.ad_movespeed);
	qc::ad_ai_run(ad_dist + E(G->self)->ad_movespeed);
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) return; // Too close
	if (E(G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		return;
	}
	// if (self.ad_movespeed > 7 && random() < 0.2) {
	t0 = QI(E(G->self)->ad_movespeed > 7.0f);
	if (t0)
	{
		t1 = QI(qbi::random() < 0.200000003f);
	}
	if (QF(t0) && QF(t1))
	{
		// self.jump_flag = time + random();
		F(OFS_RETURN) = qbi::random();
		game::self ().set (&qfields::jump_flag, G->time + F(OFS_RETURN));
		// self.think = ad_swampling_runp1;
		game::self ().set (&qfields::think, G->ad_swampling_runp1);
	}
	// };
}

// ad/ad_mon_swampling.qc:110
void ad_swampling_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_run1, 4);
	// void() ad_swampling_run1 =[ $run1, ad_swampling_run2 ] {self.ad_movespeed = 0;
	QCPP_STATE(39.0f, G->ad_swampling_run2);
	game::self ().set (&qfields::ad_movespeed, 0.0f);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// ad_swampling_checkpause(8);
	qc::ad_swampling_checkpause(8.0f);
	// ad_ai_resetangles();
	qc::ad_ai_resetangles();
	// };
}

// ad/ad_mon_swampling.qc:117
void ad_swampling_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_run2, 3);
	// void() ad_swampling_run2 =[ $run2, ad_swampling_run3 ] {ad_monster_footstep(ad_FALSE); ad_swampling_checkpause(6);};
	QCPP_STATE(40.0f, G->ad_swampling_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(585830, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585832, 1, qct::ad_swampling_checkpause);
}

// ad/ad_mon_swampling.qc:118
void ad_swampling_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_run3, 3);
	// void() ad_swampling_run3 =[ $run3, ad_swampling_run4 ] {ad_swampling_checkpause(8);};
	QCPP_STATE(41.0f, G->ad_swampling_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(585836, 1, qct::ad_swampling_checkpause);
}

// ad/ad_mon_swampling.qc:119
void ad_swampling_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_run4, 3);
	// void() ad_swampling_run4 =[ $run4, ad_swampling_run5 ] {ad_swampling_checkpause(10);};
	QCPP_STATE(42.0f, G->ad_swampling_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(585840, 1, qct::ad_swampling_checkpause);
}

// ad/ad_mon_swampling.qc:120
void ad_swampling_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_run5, 3);
	// void() ad_swampling_run5 =[ $run1, ad_swampling_run6 ] {ad_swampling_checkpause(8);};
	QCPP_STATE(39.0f, G->ad_swampling_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(585844, 1, qct::ad_swampling_checkpause);
}

// ad/ad_mon_swampling.qc:121
void ad_swampling_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_run6, 3);
	// void() ad_swampling_run6 =[ $run2, ad_swampling_run7 ] {ad_monster_footstep(ad_FALSE); ad_swampling_checkpause(6);};
	QCPP_STATE(40.0f, G->ad_swampling_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(585848, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585850, 1, qct::ad_swampling_checkpause);
}

// ad/ad_mon_swampling.qc:122
void ad_swampling_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_run7, 3);
	// void() ad_swampling_run7 =[ $run3, ad_swampling_run8 ] {ad_swampling_checkpause(8);};
	QCPP_STATE(41.0f, G->ad_swampling_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(585854, 1, qct::ad_swampling_checkpause);
}

// ad/ad_mon_swampling.qc:123
void ad_swampling_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_run8, 3);
	// void() ad_swampling_run8 =[ $run4, ad_swampling_run1 ] {ad_swampling_checkpause(10);};
	QCPP_STATE(42.0f, G->ad_swampling_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(585858, 1, qct::ad_swampling_checkpause);
}

// ad/ad_mon_swampling.qc:126
void ad_swampling_slide1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_slide1, 3);
	// void() ad_swampling_slide1 =[ $walk1,  ad_swampling_slide2 ] {ad_ai_run_slide(6); ad_monster_idle_sound();};
	QCPP_STATE(34.0f, G->ad_swampling_slide2);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585862, 1, qct::ad_ai_run_slide);
	QCPP_CALL(585863, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_swampling.qc:127
void ad_swampling_slide2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_slide2, 3);
	// void() ad_swampling_slide2 =[ $walk2,  ad_swampling_slide3 ] {ad_ai_run_slide(4);};
	QCPP_STATE(35.0f, G->ad_swampling_slide3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(585867, 1, qct::ad_ai_run_slide);
}

// ad/ad_mon_swampling.qc:128
void ad_swampling_slide3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_slide3, 3);
	// void() ad_swampling_slide3 =[ $walk3,  ad_swampling_slide4 ] {ad_ai_run_slide(6);};
	QCPP_STATE(36.0f, G->ad_swampling_slide4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585871, 1, qct::ad_ai_run_slide);
}

// ad/ad_mon_swampling.qc:129
void ad_swampling_slide4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_slide4, 3);
	// void() ad_swampling_slide4 =[ $walk4,  ad_swampling_slide5 ] {ad_ai_run_slide(4);};
	QCPP_STATE(37.0f, G->ad_swampling_slide5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(585875, 1, qct::ad_ai_run_slide);
}

// ad/ad_mon_swampling.qc:130
void ad_swampling_slide5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_slide5, 3);
	// void() ad_swampling_slide5 =[ $walk5,  ad_swampling_run1 ] {ad_ai_run(4);};
	QCPP_STATE(38.0f, G->ad_swampling_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(585879, 1, qct::ad_ai_run);
}

// ad/ad_mon_swampling.qc:136
void ad_swampling_spitacid (float ad_sideang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spitacid, 2);
	const Ent self = game::self ();
	glm::vec3 ad_org, ad_dir, ad_ang, ad_avel, v0;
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
	// if (ad_sideang < 0) sound (self, ad_CHAN_WEAPON, "swampling/spit4.wav", 1, ad_ATTN_NORM);
	if (ad_sideang < 0.0f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69585, "swampling/spit4.wav"), 1.0f, G->TRUE_);
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_ang = vectoangles(self.enemy.origin - ad_org);
	ad_ang = QBUILTINV(qb::vectoangles, E(self->enemy)->origin - ad_org);
	// ad_ang_x = -self.ad_attack_elev; // Negative = upwards angle
	ad_ang.x = 0.0f - self->ad_attack_elev;
	// makevectors (ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = (v_forward + (v_right * ad_sideang)) * ad_SPEED_SWAMPLING;
	ad_dir = (G->v_forward + (G->v_right * ad_sideang)) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_SWAMP);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_SWAMP);
	// };
}

// ad/ad_mon_swampling.qc:161
void ad_swampling_spit1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spit1, 2);
	const Ent self = game::self ();
	// void() ad_swampling_spit1 = [ $pain1, ad_swampling_spit2 ] {ad_ai_face();
	QCPP_STATE(56.0f, G->ad_swampling_spit2);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_SWAMPLING); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, E(self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_swampling.qc:163
void ad_swampling_spit2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spit2, 2);
	const Ent self = game::self ();
	// void() ad_swampling_spit2 = [ $pain2, ad_swampling_spit3 ] {ad_ai_face();
	QCPP_STATE(57.0f, G->ad_swampling_spit3);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_SWAMPLING); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_swampling.qc:165
void ad_swampling_spit3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spit3, 2);
	const Ent self = game::self ();
	// void() ad_swampling_spit3 = [ $bite1, ad_swampling_spit4 ] {ad_ai_face();
	QCPP_STATE(49.0f, G->ad_swampling_spit4);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_SWAMPLING); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_swampling.qc:167
void ad_swampling_spit4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spit4, 4);
	bool t0;
	// void() ad_swampling_spit4 = [ $bite2, ad_swampling_spit5 ] {
	QCPP_STATE(50.0f, G->ad_swampling_spit5);
	// if (VR_AimCone_Wait(ad_swampling_spit4, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_swampling_spit4.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_swampling_spitacid(-0.1);};
	qc::ad_swampling_spitacid(-0.100000001f);
}

// ad/ad_mon_swampling.qc:170
void ad_swampling_spit5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spit5, 3);
	// void() ad_swampling_spit5 = [ $bite3, ad_swampling_spit6 ] {ad_swampling_spitacid(0);};
	QCPP_STATE(51.0f, G->ad_swampling_spit6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(585974, 1, qct::ad_swampling_spitacid);
}

// ad/ad_mon_swampling.qc:171
void ad_swampling_spit6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spit6, 3);
	// void() ad_swampling_spit6 = [ $bite4, ad_swampling_spit7 ] {ad_swampling_spitacid(0.1);};
	QCPP_STATE(52.0f, G->ad_swampling_spit7);
	F(OFS_PARM0) = 0.100000001f;
	QCPP_CALL(585978, 1, qct::ad_swampling_spitacid);
}

// ad/ad_mon_swampling.qc:172
void ad_swampling_spit7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spit7, 2);
	// void() ad_swampling_spit7 = [ $bite5, ad_swampling_spit8 ] {};
	QCPP_STATE(53.0f, G->ad_swampling_spit8);
}

// ad/ad_mon_swampling.qc:173
void ad_swampling_spit8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spit8, 2);
	// void() ad_swampling_spit8 = [ $bite6, ad_swampling_spit9 ] {};
	QCPP_STATE(54.0f, G->ad_swampling_spit9);
}

// ad/ad_mon_swampling.qc:174
void ad_swampling_spit9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_spit9, 2);
	// void() ad_swampling_spit9 = [ $bite7, ad_swampling_run1 ] {};
	QCPP_STATE(55.0f, G->ad_swampling_run1);
}

// ad/ad_mon_swampling.qc:180
void ad_swampling_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_melee, 2);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_charge(10);          // Get closer for extra bite
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(10);        // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESWAMPLING,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc 
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(586003, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_VOICE, "swampling/attackmunch.wav", ad_TRUE, ad_TRUE);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69586, "swampling/attackmunch.wav"), G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_VOICE, "swampling/attacktear.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69587, "swampling/attacktear.wav"), G->TRUE_, G->TRUE_);
		// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	}
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
	}
	// ad_ldmg = (random() + random() + random()) * 3;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_swampling.qc:209
void ad_swampling_bite1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_bite1, 2);
	// void() ad_swampling_bite1 =[ $bite1, ad_swampling_bite2 ] {ad_ai_face();};
	QCPP_STATE(49.0f, G->ad_swampling_bite2);
	QCPP_CALL(586055, 0, qct::ad_ai_face);
}

// ad/ad_mon_swampling.qc:211
void ad_swampling_bite2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_bite2, 2);
	// void() ad_swampling_bite2 =[ $bite2, ad_swampling_bite3 ] {ad_ai_face();};
	QCPP_STATE(50.0f, G->ad_swampling_bite3);
	QCPP_CALL(586058, 0, qct::ad_ai_face);
}

// ad/ad_mon_swampling.qc:212
void ad_swampling_bite3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_bite3, 2);
	// void() ad_swampling_bite3 =[ $bite3, ad_swampling_bite4 ] {ad_ai_face();};
	QCPP_STATE(51.0f, G->ad_swampling_bite4);
	QCPP_CALL(586061, 0, qct::ad_ai_face);
}

// ad/ad_mon_swampling.qc:213
void ad_swampling_bite4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_bite4, 2);
	// void() ad_swampling_bite4 = [ $bite4, ad_swampling_bite5 ] {ad_swampling_melee();};
	QCPP_STATE(52.0f, G->ad_swampling_bite5);
	QCPP_CALL(586064, 0, qct::ad_swampling_melee);
}

// ad/ad_mon_swampling.qc:214
void ad_swampling_bite5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_bite5, 2);
	// void() ad_swampling_bite5 = [ $bite5, ad_swampling_bite6 ] {};
	QCPP_STATE(53.0f, G->ad_swampling_bite6);
}

// ad/ad_mon_swampling.qc:215
void ad_swampling_bite6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_bite6, 4);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_swampling_bite6 =[ $bite6, ad_swampling_bite7 ] {
	QCPP_STATE(54.0f, G->ad_swampling_bite7);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESWAMPLING,ad_FALSE) && self.enemy.health > 0) self.think = ad_swampling_bite2;};
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::think, G->ad_swampling_bite2);
	}
}

// ad/ad_mon_swampling.qc:218
void ad_swampling_bite7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_bite7, 2);
	// void() ad_swampling_bite7 =[ $bite7, ad_swampling_run1 ] {};
	QCPP_STATE(55.0f, G->ad_swampling_run1);
}

// ad/ad_mon_swampling.qc:224
void ad_swampling_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_JumpTouch, 3);
	float ad_ldmg, t0;
	// if (self.health <= 0) return;
	if (E(G->self)->health <= 0.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E(G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classgroup != other.ad_classgroup && other.takedamage) {
	t0 = E(G->self)->ad_classgroup != E(G->other)->ad_classgroup;
	if (t0 && E(G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 5 + 5*random();
			t0 = 5.0f * qbi::random();
			ad_ldmg = 5.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_ldmg * 3.0f);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E(G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_swampling.qc:260
void ad_swampling_leap1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_leap1, 2);
	const Ent self = game::self ();
	// void() ad_swampling_leap1 =[ $jump1, ad_swampling_leap2 ] {ad_ai_face();
	QCPP_STATE(43.0f, G->ad_swampling_leap2);
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// };
}

// ad/ad_mon_swampling.qc:264
void ad_swampling_leap2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_leap2, 2);
	// void() ad_swampling_leap2 =[ $jump2, ad_swampling_leap3 ] {ad_ai_face();};
	QCPP_STATE(44.0f, G->ad_swampling_leap3);
	QCPP_CALL(586156, 0, qct::ad_ai_face);
}

// ad/ad_mon_swampling.qc:265
void ad_swampling_leap3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_leap3, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// void() ad_swampling_leap3 =[ $jump3, ad_swampling_leap4 ] {
	QCPP_STATE(45.0f, G->ad_swampling_leap4);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_swampling_JumpTouch;
	self.set (&qfields::touch, G->ad_swampling_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF(G->self, fld::origin_z, 586176, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_swampling.qc:277
void ad_swampling_leap4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_leap4, 2);
	// void() ad_swampling_leap4 =[ $jump4, ad_swampling_leap5 ] {};
	QCPP_STATE(46.0f, G->ad_swampling_leap5);
}

// ad/ad_mon_swampling.qc:278
void ad_swampling_leap5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_leap5, 2);
	// void() ad_swampling_leap5 =[ $jump5, ad_swampling_leap6 ] {};
	QCPP_STATE(47.0f, G->ad_swampling_leap6);
}

// ad/ad_mon_swampling.qc:279
void ad_swampling_leap6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_leap6, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_swampling_leap6 =[ $jump6, ad_swampling_leap7 ] {
	QCPP_STATE(48.0f, G->ad_swampling_leap7);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(self->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random() * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_swampling_leap3;
		self.set (&qfields::think, G->ad_swampling_leap3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_swampling.qc:288
void ad_swampling_leap7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_leap7, 3);
	// void() ad_swampling_leap7 =[ $jump3, ad_swampling_leap8 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(45.0f, G->ad_swampling_leap8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(586215, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_swampling.qc:289
void ad_swampling_leap8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_leap8, 3);
	// void() ad_swampling_leap8 =[ $jump2, ad_swampling_leap9 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(44.0f, G->ad_swampling_leap9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(586219, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_swampling.qc:290
void ad_swampling_leap9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_leap9, 2);
	// void() ad_swampling_leap9 =[ $jump1, ad_swampling_run1 ] {ad_ai_resetangles();};
	QCPP_STATE(43.0f, G->ad_swampling_run1);
	QCPP_CALL(586222, 0, qct::ad_ai_resetangles);
}

// ad/ad_mon_swampling.qc:295
void ad_swampling_idleup1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idleup1, 2);
	// void() ad_swampling_idleup1 =[ $idleup1, ad_swampling_idleup2] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_swampling_idleup2);
	QCPP_CALL(586225, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(586226, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:296
void ad_swampling_idleup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idleup2, 2);
	// void() ad_swampling_idleup2 =[ $idleup2, ad_swampling_idleup3] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_swampling_idleup3);
	QCPP_CALL(586229, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:297
void ad_swampling_idleup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idleup3, 2);
	// void() ad_swampling_idleup3 =[ $idleup3, ad_swampling_idleup4] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_swampling_idleup4);
	QCPP_CALL(586232, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:298
void ad_swampling_idleup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idleup4, 2);
	// void() ad_swampling_idleup4 =[ $idleup4, ad_swampling_idleup5] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_swampling_idleup5);
	QCPP_CALL(586235, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:299
void ad_swampling_idleup5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idleup5, 2);
	// void() ad_swampling_idleup5 =[ $idleup5, ad_swampling_idleup6] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_swampling_idleup6);
	QCPP_CALL(586238, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:300
void ad_swampling_idleup6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_idleup6, 2);
	// void() ad_swampling_idleup6 =[ $idleup6, ad_swampling_idleup1] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_swampling_idleup1);
	QCPP_CALL(586241, 0, qct::ad_ai_stand);
}

// ad/ad_mon_swampling.qc:304
void ad_swampling_droptouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_droptouch, 2);
	const Ent self = game::self ();
	float t0;
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.flags = self.flags - ad_FL_ONGROUND;
			self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
			// self.origin_z = self.origin_z + 8;
			QSETF(G->self, fld::origin_z, 586257, self->origin.z + 8.0f);
			// setorigin(self, self.origin); // raise up
			QBUILTIN(qb::setorigin, G->self, self->origin);
			// self.ad_attack_timer = time + 1; // reset timer
			self.set (&qfields::ad_attack_timer, G->time + 1.0f);
			// makevectors (self.angles);
			QBUILTIN(qb::makevectors, self->angles);
			// self.velocity = v_forward * 100 + '0 0 200';
			self.set (&qfields::velocity, (G->v_forward * 100.0f) + glm::vec3(0.0f, 0.0f, 200.0f));
		}
		// return;
		return;
	}
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.view_ofs = '0 0 0';
	self.set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.view_ofs_z = self.maxs_z*0.5;
	QSETF(G->self, fld::view_ofs_z, 586284, self->maxs.z * 0.5f);
	// self.touch = ad_SUB_Null;   // No more jump touching
	self.set (&qfields::touch, G->ad_SUB_Null);
	// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and warn other monsters
	qc::ad_FoundHuntTarget(G->TRUE_);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_monster_sightsound();
	if ((float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::ad_monster_sightsound();
	}
	// self.ad_th_stand = ad_swampling_idle1;
	self.set (&qfields::ad_th_stand, G->ad_swampling_idle1);
	// self.ad_th_walk = ad_swampling_walk1;
	self.set (&qfields::ad_th_walk, G->ad_swampling_walk1);
	// self.ad_th_run = ad_swampling_run1;
	self.set (&qfields::ad_th_run, G->ad_swampling_run1);
	// self.ad_th_slide = ad_swampling_slide1;
	self.set (&qfields::ad_th_slide, G->ad_swampling_slide1);
	// self.ad_th_melee = ad_swampling_bite1;
	self.set (&qfields::ad_th_melee, G->ad_swampling_bite1);
	// if (self.spawnflags & ad_MON_SWAMPLING_LARGE) self.ad_th_missile = ad_swampling_spit1;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, G->ad_swampling_spit1);
		// else self.ad_th_jump = ad_swampling_leap1;
	}
	else
	{
		self.set (&qfields::ad_th_jump, G->ad_swampling_leap1);
		// if (!self.enemy) self.think = self.ad_th_stand;
	}
	if (!self->enemy)
	{
		self.set (&qfields::think, self->ad_th_stand);
		// else self.think = self.ad_th_run;
	}
	else
	{
		self.set (&qfields::think, self->ad_th_run);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_swampling.qc:351
void ad_swampling_drop1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_drop1, 2);
	// void() ad_swampling_drop1 =[ $drop1, ad_swampling_drop2 ] {};
	QCPP_STATE(19.0f, G->ad_swampling_drop2);
}

// ad/ad_mon_swampling.qc:352
void ad_swampling_drop2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_drop2, 2);
	// void() ad_swampling_drop2 =[ $drop2, ad_swampling_drop3 ] {};
	QCPP_STATE(20.0f, G->ad_swampling_drop3);
}

// ad/ad_mon_swampling.qc:353
void ad_swampling_drop3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_drop3, 2);
	// void() ad_swampling_drop3 =[ $drop3, ad_swampling_drop4 ] {};
	QCPP_STATE(21.0f, G->ad_swampling_drop4);
}

// ad/ad_mon_swampling.qc:354
void ad_swampling_drop4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_drop4, 2);
	// void() ad_swampling_drop4 =[ $drop4, ad_swampling_drop5 ] {};
	QCPP_STATE(22.0f, G->ad_swampling_drop5);
}

// ad/ad_mon_swampling.qc:355
void ad_swampling_drop5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_drop5, 4);
	const Ent self = game::self ();
	// void() ad_swampling_drop5 =[ $drop5, ad_swampling_drop5 ] {
	QCPP_STATE(23.0f, G->ad_swampling_drop5);
	// if (self.ad_attack_timer < time || self.velocity_z == 0) ad_swampling_droptouch();
	if (self->ad_attack_timer < G->time || self->velocity.z == 0.0f)
	{
		qc::ad_swampling_droptouch();
	}
	// };
}

// ad/ad_mon_swampling.qc:361
void ad_swampling_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_wakeup, 3);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ad_th_walk = self.ad_th_run = self.ad_th_slide = ad_SUB_Null;
	self.set (&qfields::ad_th_slide, G->ad_SUB_Null);
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SWAMPLING_CEILING);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	self.set (&qfields::spawnflags, t0);
	// self.flags = ad_FL_MONSTER;   // reset flags
	self.set (&qfields::flags, G->FL_MONSTER_);
	// if (ad_engine == ad_ENG_FITZ) self.origin_z = self.origin_z - 8;
	if (G->ad_engine == G->TRUE_)
	{
		QSETF(G->self, fld::origin_z, 586368, self->origin.z - 8.0f);
		// else self.origin_z = self.origin_z - 32; // Unstick from ceiling
	}
	else
	{
		QSETF(G->self, fld::origin_z, 586373, self->origin.z - 32.0f);
		// setorigin(self, self.origin);  // Move down slightly
	}
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.movetype = ad_MOVETYPE_TOSS;  // Affected by gravity
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_attack_timer = time + 1;  // Stuck timer
	self.set (&qfields::ad_attack_timer, G->time + 1.0f);
	// self.ad_classmove = ad_MON_MOVEWALK;  // Back to walking/running
	self.set (&qfields::ad_classmove, G->TRUE_);
	// self.ad_pain_finished = time + 1.5; // No pain
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// ad_SUB_AttackFinished(2 + random()); // No attacking
	qc::ad_SUB_AttackFinished(2.0f + qbi::random());
	// makevectors (self.angles);   // Move towards face direction
	QBUILTIN(qb::makevectors, self->angles);
	// self.velocity = v_forward * 50;  // Slight nudge forward
	self.set (&qfields::velocity, G->v_forward * 50.0f);
	// self.touch = ad_swampling_droptouch; // Touch something?
	self.set (&qfields::touch, G->ad_swampling_droptouch);
	// if (!self.jump_flag)
	if (!QI(self->jump_flag))
	{
		// self.jump_flag = time + 1 + random()*2; // Don't jump straight away
		t0 = G->time + 1.0f;
		t1 = qbi::random() * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::jump_flag, t0);
	}
	// ad_swampling_drop1();      // Turn around, cat tricks!
	qc::ad_swampling_drop1();
	// };
}

// ad/ad_mon_swampling.qc:397
void ad_swampling_growangle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_growangle, 6);
	const Ent self = game::self ();
	float t0;
	// void() ad_swampling_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = self->angles.y + self->lefty;
	QSETF(G->self, fld::angles_y, 586413, t0);
}

// ad/ad_mon_swampling.qc:398
void ad_swampling_grow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow1, 2);
	// void() ad_swampling_grow1 = [ $grow1, ad_swampling_grow2 ] {};
	QCPP_STATE(24.0f, G->ad_swampling_grow2);
}

// ad/ad_mon_swampling.qc:399
void ad_swampling_grow2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow2, 2);
	// void() ad_swampling_grow2 = [ $grow2, ad_swampling_grow3 ] {ad_swampling_growangle();};
	QCPP_STATE(25.0f, G->ad_swampling_grow3);
	QCPP_CALL(586419, 0, qct::ad_swampling_growangle);
}

// ad/ad_mon_swampling.qc:400
void ad_swampling_grow3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow3, 2);
	// void() ad_swampling_grow3 = [ $grow3, ad_swampling_grow4 ] {ad_swampling_growangle();};
	QCPP_STATE(26.0f, G->ad_swampling_grow4);
	QCPP_CALL(586422, 0, qct::ad_swampling_growangle);
}

// ad/ad_mon_swampling.qc:401
void ad_swampling_grow4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow4, 2);
	// void() ad_swampling_grow4 = [ $grow4, ad_swampling_grow5 ] {ad_swampling_growangle();};
	QCPP_STATE(27.0f, G->ad_swampling_grow5);
	QCPP_CALL(586425, 0, qct::ad_swampling_growangle);
}

// ad/ad_mon_swampling.qc:402
void ad_swampling_grow5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow5, 2);
	// void() ad_swampling_grow5 = [ $grow5, ad_swampling_grow6 ] {ad_swampling_growangle();};
	QCPP_STATE(28.0f, G->ad_swampling_grow6);
	QCPP_CALL(586428, 0, qct::ad_swampling_growangle);
}

// ad/ad_mon_swampling.qc:403
void ad_swampling_grow6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow6, 2);
	// void() ad_swampling_grow6 = [ $grow6, ad_swampling_grow7 ] {ad_swampling_growangle();};
	QCPP_STATE(29.0f, G->ad_swampling_grow7);
	QCPP_CALL(586431, 0, qct::ad_swampling_growangle);
}

// ad/ad_mon_swampling.qc:404
void ad_swampling_grow7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow7, 2);
	// void() ad_swampling_grow7 = [ $grow7, ad_swampling_grow8 ] {ad_swampling_growangle();};
	QCPP_STATE(30.0f, G->ad_swampling_grow8);
	QCPP_CALL(586434, 0, qct::ad_swampling_growangle);
}

// ad/ad_mon_swampling.qc:405
void ad_swampling_grow8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow8, 2);
	// void() ad_swampling_grow8 = [ $grow8, ad_swampling_grow9 ] {ad_swampling_growangle();};
	QCPP_STATE(31.0f, G->ad_swampling_grow9);
	QCPP_CALL(586437, 0, qct::ad_swampling_growangle);
}

// ad/ad_mon_swampling.qc:406
void ad_swampling_grow9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow9, 2);
	// void() ad_swampling_grow9 = [ $grow9, ad_swampling_grow10] {ad_swampling_growangle();};
	QCPP_STATE(32.0f, G->ad_swampling_grow10);
	QCPP_CALL(586440, 0, qct::ad_swampling_growangle);
}

// ad/ad_mon_swampling.qc:407
void ad_swampling_grow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow10, 3);
	const Ent self = game::self ();
	float t0;
	// void() ad_swampling_grow10= [ $grow10, ad_swampling_run1 ] {
	QCPP_STATE(33.0f, G->ad_swampling_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	QBUILTIN(qb::pointcontents, self->origin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed(G->self.ofs (), G->self.ofs ());
		// };
		return;
	}
	// self.angles_y = self.angles_y + self.lefty;
	t0 = self->angles.y + self->lefty;
	QSETF(G->self, fld::angles_y, 586457, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_swampling_idle1;
	self.set (&qfields::ad_th_stand, G->ad_swampling_idle1);
	// self.ad_th_walk = ad_swampling_walk1;
	self.set (&qfields::ad_th_walk, G->ad_swampling_walk1);
	// self.ad_th_run = ad_swampling_run1;
	self.set (&qfields::ad_th_run, G->ad_swampling_run1);
	// self.ad_th_slide = ad_swampling_slide1;
	self.set (&qfields::ad_th_slide, G->ad_swampling_slide1);
	// self.ad_th_melee = ad_swampling_bite1;
	self.set (&qfields::ad_th_melee, G->ad_swampling_bite1);
	// if (self.spawnflags & ad_MON_SWAMPLING_LARGE) self.ad_th_missile = ad_swampling_spit1;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, G->ad_swampling_spit1);
		// };
		return;
	}
	// self.ad_th_jump = ad_swampling_leap1;
	self.set (&qfields::ad_th_jump, G->ad_swampling_leap1);
	// self.ad_th_jumpexit = ad_swampling_leap7;
	self.set (&qfields::ad_th_jumpexit, G->ad_swampling_leap7);
	// };
}

// ad/ad_mon_swampling.qc:436
void ad_swampling_grow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_grow, 7);
	const Ent self = game::self ();
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		self.set (&qfields::lefty, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		self.set (&qfields::lefty, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound();
	// ad_swampling_grow1();
	qc::ad_swampling_grow1();
	// };
}

// ad/ad_mon_swampling.qc:446
void ad_swampling_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_pain1, 2);
	// void() ad_swampling_pain1 =[ $pain1, ad_swampling_pain2 ] {};
	QCPP_STATE(56.0f, G->ad_swampling_pain2);
}

// ad/ad_mon_swampling.qc:447
void ad_swampling_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_pain2, 2);
	// void() ad_swampling_pain2 =[ $pain2, ad_swampling_run1 ] {};
	QCPP_STATE(57.0f, G->ad_swampling_run1);
}

// ad/ad_mon_swampling.qc:451
void ad_swampling_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_pain, 4);
	const Ent self = game::self ();
	// if (self.spawnflags & ad_MON_SWAMPLING_CEILING) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// ad_swampling_wakeup();
		qc::ad_swampling_wakeup();
		// return;
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// if (self.ad_pain_check == 1) ad_swampling_pain1();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_swampling_pain1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.2;
			self.set (&qfields::ad_pain_finished, G->time + 0.200000003f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_swampling_pain1();
			qc::ad_swampling_pain1();
		}
		// };
	}
}

// ad/ad_mon_swampling.qc:478
void ad_swampling_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_die1, 2);
	// void() ad_swampling_die1 =[ $death1, ad_swampling_die2 ] {};
	QCPP_STATE(58.0f, G->ad_swampling_die2);
}

// ad/ad_mon_swampling.qc:479
void ad_swampling_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_die2, 2);
	// void() ad_swampling_die2 =[ $death2, ad_swampling_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(59.0f, G->ad_swampling_die3);
	QCPP_CALL(586546, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_swampling.qc:480
void ad_swampling_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_die3, 2);
	// void() ad_swampling_die3 =[ $death3, ad_swampling_die4 ] {ad_monster_check_gib();
	QCPP_STATE(60.0f, G->ad_swampling_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_swampling.qc:482
void ad_swampling_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_die4, 2);
	// void() ad_swampling_die4 =[ $death4, ad_swampling_die5 ] {};
	QCPP_STATE(61.0f, G->ad_swampling_die5);
}

// ad/ad_mon_swampling.qc:483
void ad_swampling_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_die5, 2);
	// void() ad_swampling_die5 =[ $death5, ad_swampling_die6 ] {ad_monster_death_postcheck();};
	QCPP_STATE(62.0f, G->ad_swampling_die6);
	QCPP_CALL(586556, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_swampling.qc:484
void ad_swampling_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_die6, 2);
	// void() ad_swampling_die6 =[ $death6, ad_swampling_die6 ] {ad_monster_deadbody_check();};
	QCPP_STATE(63.0f, G->ad_swampling_die6);
	QCPP_CALL(586559, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_swampling.qc:487
void ad_swampling_dieB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_dieB1, 2);
	// void() ad_swampling_dieB1 =[ $deathB1, ad_swampling_dieB2 ] {};
	QCPP_STATE(64.0f, G->ad_swampling_dieB2);
}

// ad/ad_mon_swampling.qc:488
void ad_swampling_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_dieB2, 2);
	// void() ad_swampling_dieB2 =[ $deathB2, ad_swampling_dieB3 ] {ad_monster_check_gib();};
	QCPP_STATE(65.0f, G->ad_swampling_dieB3);
	QCPP_CALL(586564, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_swampling.qc:489
void ad_swampling_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_dieB3, 2);
	// void() ad_swampling_dieB3 =[ $deathB3, ad_swampling_dieB4 ] {ad_monster_check_gib();
	QCPP_STATE(66.0f, G->ad_swampling_dieB4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_swampling.qc:491
void ad_swampling_dieB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_dieB4, 2);
	// void() ad_swampling_dieB4 =[ $deathB4, ad_swampling_dieB5 ] {};
	QCPP_STATE(67.0f, G->ad_swampling_dieB5);
}

// ad/ad_mon_swampling.qc:492
void ad_swampling_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_dieB5, 2);
	// void() ad_swampling_dieB5 =[ $deathB5, ad_swampling_dieB6 ] {};
	QCPP_STATE(68.0f, G->ad_swampling_dieB6);
}

// ad/ad_mon_swampling.qc:493
void ad_swampling_dieB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_dieB6, 2);
	// void() ad_swampling_dieB6 =[ $deathB6, ad_swampling_dieB7 ] {ad_monster_death_postcheck();};
	QCPP_STATE(69.0f, G->ad_swampling_dieB7);
	QCPP_CALL(586576, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_swampling.qc:494
void ad_swampling_dieB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_dieB7, 2);
	// void() ad_swampling_dieB7 =[ $deathB7, ad_swampling_dieB7 ] {ad_monster_deadbody_check();};
	QCPP_STATE(70.0f, G->ad_swampling_dieB7);
	QCPP_CALL(586579, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_swampling.qc:498
void ad_swampling_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swampling_die, 6);
	int t0;
	// self.max_health = ad_MON_NOGIBVELOCITY;
	game::self ().set (&qfields::max_health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// if (self.spawnflags & ad_MON_SWAMPLING_CEILING)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_gibondeath = ad_TRUE;
		game::self ().set (&qfields::ad_gibondeath, G->TRUE_);
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "swampling/death.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69588, "swampling/death.wav"), 1.0f, G->TRUE_);
		// if (random() < 0.6) ad_swampling_die1();
		t0 = QI(qbi::random() < 0.600000024f);
		if (t0)
		{
			qc::ad_swampling_die1();
			// };
			return;
		}
		// else ad_swampling_dieB1();
		qc::ad_swampling_dieB1();
	}
	// };
}

// ad/ad_mon_swampling.qc:521
void ad_monster_swampling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_swampling, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_SWAMPLING_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = "progs/mon_swamplingp.mdl";
		self.set (&qfields::mdl, game::Str (QSTR(69589, "progs/mon_swamplingp.mdl")));
		// self.ad_gib1mdl = "progs/gib_swamplegp.mdl"; // Single Leg
		self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69590, "progs/gib_swamplegp.mdl")));
		// else {
		// self.mdl = "progs/mon_swampling.mdl";
	}
	else
	{
		self.set (&qfields::mdl, game::Str (QSTR(69591, "progs/mon_swampling.mdl")));
		// self.ad_gib1mdl = "progs/gib_swampleg.mdl"; // Single Leg
		self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69592, "progs/gib_swampleg.mdl")));
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (ad_MODEL_PROJ_SWAMP);   // Spit Projectile
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SWAMP);
	// self.ad_idle_sound = "swampling/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69593, "swampling/idle1.wav")));
	// self.ad_idle_sound2 = "swampling/idle3.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69594, "swampling/idle3.wav")));
	// self.ad_idle_soundcom = "swampling/idle2.wav";
	self.set (&qfields::ad_idle_soundcom, game::Str (QSTR(69595, "swampling/idle2.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom.bits ());
	// precache_sound("swampling/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(69588, "swampling/death.wav"));
	// self.ad_pain_sound = "swampling/pain3.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69596, "swampling/pain3.wav")));
	// precache_sound(self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound("swampling/miss.wav"); // Spit misses
	QBUILTIN(qb::precache_sound, QSTR(67639, "swampling/miss.wav"));
	// precache_sound("swampling/spit4.wav"); // Spit attack
	QBUILTIN(qb::precache_sound, QSTR(69585, "swampling/spit4.wav"));
	// precache_sound("swampling/attackmunch.wav");
	QBUILTIN(qb::precache_sound, QSTR(69586, "swampling/attackmunch.wav"));
	// precache_sound("swampling/attacktear.wav");
	QBUILTIN(qb::precache_sound, QSTR(69587, "swampling/attacktear.wav"));
	// precache_sound("swampling/jumpland.wav");
	QBUILTIN(qb::precache_sound, QSTR(69597, "swampling/jumpland.wav"));
	// self.ad_sight_sound = "swampling/sight2.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69598, "swampling/sight2.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->TRUE_);
	}
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;    // Always flinch
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;
	self.set (&qfields::ad_steptype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '20 0 0';  // Bite attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3(20.0f, 0.0f, 0.0f));
	// self.ad_attack_offset = '14 0 8';  // Used by large swampling, at jaws
	self.set (&qfields::ad_attack_offset, glm::vec3(14.0f, 0.0f, 8.0f));
	// self.ad_movespeed = 1;     // Can never be a turret
	self.set (&qfields::ad_movespeed, 1.0f);
	// self.ad_poisonous = ad_TRUE;    // Always poisonous
	self.set (&qfields::ad_poisonous, G->TRUE_);
	// self.ad_deathstring = " was bitten by a Swampling\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69599, " was bitten by a Swampling\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_SwamplingCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_SwamplingCheckAttack);
	// self.ad_th_pain = ad_swampling_pain;
	self.set (&qfields::ad_th_pain, G->ad_swampling_pain);
	// self.ad_th_die = ad_swampling_die;
	self.set (&qfields::ad_th_die, G->ad_swampling_die);
	// self.ad_classtype = ad_CT_MONSWAMPLING;
	self.set (&qfields::ad_classtype, G->ad_CT_MONSWAMPLING);
	// self.ad_classgroup = ad_CG_SPIDER;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ad_MON_SWAMPLING_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.health < 1) self.health = 60;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 60.0f);
		}
		// self.ad_gibhealth = -25;
		self.set (&qfields::ad_gibhealth, -25.0f);
		// self.ad_th_missile = ad_swampling_spit1;
		self.set (&qfields::ad_th_missile, G->ad_swampling_spit1);
		// else {
		// if (self.health < 1) self.health = 30;
	}
	else
	{
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 30.0f);
		}
		// self.ad_gibhealth = -20;
		self.set (&qfields::ad_gibhealth, -20.0f);
		// self.ad_th_jump = ad_swampling_leap1;
		self.set (&qfields::ad_th_jump, G->ad_swampling_leap1);
		// self.ad_th_jumpexit = ad_swampling_leap7;
		self.set (&qfields::ad_th_jumpexit, G->ad_swampling_leap7);
		// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '500 0 200';
		t0 = qc::ad_CheckZeroVector(self->ad_jumpdist) != 0.0f;
		if (QI(t0))
		{
			self.set (&qfields::ad_jumpdist, glm::vec3(500.0f, 0.0f, 200.0f));
		}
		// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPSWAMPLINGNEAR;
		if (self->ad_jumprange.x <= 0.0f)
		{
			QSETF(G->self, fld::ad_jumprange_x, 586743, G->VR_TD_FROM_);
		}
		// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPSWAMPLINGFAR;
		if (self->ad_jumprange.y <= self->ad_jumprange.x)
		{
			QSETF(G->self, fld::ad_jumprange_y, 586749, G->MAX_CHARMER_DISTANCE_);
		}
		// if (self.ad_dangle) {
	}
	if (self->ad_dangle != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_MON_SWAMPLING_CEILING;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.spawnflags & ad_MON_SWAMPLING_CEILING) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_swampling_idleup1;
		self.set (&qfields::ad_th_walk, G->ad_swampling_idleup1);
		self.set (&qfields::ad_th_stand, G->ad_swampling_idleup1);
		// self.ad_th_run = self.ad_th_slide = ad_swampling_wakeup;
		self.set (&qfields::ad_th_slide, G->ad_swampling_wakeup);
		self.set (&qfields::ad_th_run, G->ad_swampling_wakeup);
		// self.ad_th_melee = self.ad_th_missile = self.ad_th_jump = ad_swampling_wakeup;
		self.set (&qfields::ad_th_jump, G->ad_swampling_wakeup);
		self.set (&qfields::ad_th_missile, G->ad_swampling_wakeup);
		self.set (&qfields::ad_th_melee, G->ad_swampling_wakeup);
		// else {
		// self.ad_th_stand = ad_swampling_idle1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_swampling_idle1);
		// self.ad_th_walk = ad_swampling_walk1;
		self.set (&qfields::ad_th_walk, G->ad_swampling_walk1);
		// self.ad_th_run = ad_swampling_run1;
		self.set (&qfields::ad_th_run, G->ad_swampling_run1);
		// self.ad_th_melee = ad_swampling_bite1;
		self.set (&qfields::ad_th_melee, G->ad_swampling_bite1);
		// self.ad_th_slide = ad_swampling_slide1;
		self.set (&qfields::ad_th_slide, G->ad_swampling_slide1);
		// ad_monster_start();
	}
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_swampling_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle1 ();
	QCPP_DONEG();
}
void ad_swampling_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle2 ();
	QCPP_DONEG();
}
void ad_swampling_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle3 ();
	QCPP_DONEG();
}
void ad_swampling_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle4 ();
	QCPP_DONEG();
}
void ad_swampling_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle5 ();
	QCPP_DONEG();
}
void ad_swampling_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle6 ();
	QCPP_DONEG();
}
void ad_swampling_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle7 ();
	QCPP_DONEG();
}
void ad_swampling_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle8 ();
	QCPP_DONEG();
}
void ad_swampling_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle9 ();
	QCPP_DONEG();
}
void ad_swampling_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle10 ();
	QCPP_DONEG();
}
void ad_swampling_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle11 ();
	QCPP_DONEG();
}
void ad_swampling_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle12 ();
	QCPP_DONEG();
}
void ad_swampling_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idle13 ();
	QCPP_DONEG();
}
void ad_swampling_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_walk1 ();
	QCPP_DONEG();
}
void ad_swampling_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_walk2 ();
	QCPP_DONEG();
}
void ad_swampling_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_walk3 ();
	QCPP_DONEG();
}
void ad_swampling_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_walk4 ();
	QCPP_DONEG();
}
void ad_swampling_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_walk5 ();
	QCPP_DONEG();
}
void ad_swampling_runpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runpause ();
	QCPP_DONEG();
}
void ad_swampling_runp1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp1 ();
	QCPP_DONEG();
}
void ad_swampling_runp2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp2 ();
	QCPP_DONEG();
}
void ad_swampling_runp3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp3 ();
	QCPP_DONEG();
}
void ad_swampling_runp4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp4 ();
	QCPP_DONEG();
}
void ad_swampling_runp5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp5 ();
	QCPP_DONEG();
}
void ad_swampling_runp6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp6 ();
	QCPP_DONEG();
}
void ad_swampling_runp7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp7 ();
	QCPP_DONEG();
}
void ad_swampling_runp8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp8 ();
	QCPP_DONEG();
}
void ad_swampling_runp9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp9 ();
	QCPP_DONEG();
}
void ad_swampling_runp10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp10 ();
	QCPP_DONEG();
}
void ad_swampling_runp11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp11 ();
	QCPP_DONEG();
}
void ad_swampling_runp12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp12 ();
	QCPP_DONEG();
}
void ad_swampling_runp13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_runp13 ();
	QCPP_DONEG();
}
void ad_swampling_checkpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_checkpause (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_swampling_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_run1 ();
	QCPP_DONEG();
}
void ad_swampling_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_run2 ();
	QCPP_DONEG();
}
void ad_swampling_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_run3 ();
	QCPP_DONEG();
}
void ad_swampling_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_run4 ();
	QCPP_DONEG();
}
void ad_swampling_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_run5 ();
	QCPP_DONEG();
}
void ad_swampling_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_run6 ();
	QCPP_DONEG();
}
void ad_swampling_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_run7 ();
	QCPP_DONEG();
}
void ad_swampling_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_run8 ();
	QCPP_DONEG();
}
void ad_swampling_slide1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_slide1 ();
	QCPP_DONEG();
}
void ad_swampling_slide2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_slide2 ();
	QCPP_DONEG();
}
void ad_swampling_slide3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_slide3 ();
	QCPP_DONEG();
}
void ad_swampling_slide4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_slide4 ();
	QCPP_DONEG();
}
void ad_swampling_slide5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_slide5 ();
	QCPP_DONEG();
}
void ad_swampling_spitacid ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spitacid (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_swampling_spit1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spit1 ();
	QCPP_DONEG();
}
void ad_swampling_spit2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spit2 ();
	QCPP_DONEG();
}
void ad_swampling_spit3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spit3 ();
	QCPP_DONEG();
}
void ad_swampling_spit4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spit4 ();
	QCPP_DONEG();
}
void ad_swampling_spit5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spit5 ();
	QCPP_DONEG();
}
void ad_swampling_spit6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spit6 ();
	QCPP_DONEG();
}
void ad_swampling_spit7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spit7 ();
	QCPP_DONEG();
}
void ad_swampling_spit8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spit8 ();
	QCPP_DONEG();
}
void ad_swampling_spit9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_spit9 ();
	QCPP_DONEG();
}
void ad_swampling_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_melee ();
	QCPP_DONEG();
}
void ad_swampling_bite1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_bite1 ();
	QCPP_DONEG();
}
void ad_swampling_bite2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_bite2 ();
	QCPP_DONEG();
}
void ad_swampling_bite3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_bite3 ();
	QCPP_DONEG();
}
void ad_swampling_bite4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_bite4 ();
	QCPP_DONEG();
}
void ad_swampling_bite5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_bite5 ();
	QCPP_DONEG();
}
void ad_swampling_bite6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_bite6 ();
	QCPP_DONEG();
}
void ad_swampling_bite7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_bite7 ();
	QCPP_DONEG();
}
void ad_swampling_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_JumpTouch ();
	QCPP_DONEG();
}
void ad_swampling_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_leap1 ();
	QCPP_DONEG();
}
void ad_swampling_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_leap2 ();
	QCPP_DONEG();
}
void ad_swampling_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_leap3 ();
	QCPP_DONEG();
}
void ad_swampling_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_leap4 ();
	QCPP_DONEG();
}
void ad_swampling_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_leap5 ();
	QCPP_DONEG();
}
void ad_swampling_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_leap6 ();
	QCPP_DONEG();
}
void ad_swampling_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_leap7 ();
	QCPP_DONEG();
}
void ad_swampling_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_leap8 ();
	QCPP_DONEG();
}
void ad_swampling_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_leap9 ();
	QCPP_DONEG();
}
void ad_swampling_idleup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idleup1 ();
	QCPP_DONEG();
}
void ad_swampling_idleup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idleup2 ();
	QCPP_DONEG();
}
void ad_swampling_idleup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idleup3 ();
	QCPP_DONEG();
}
void ad_swampling_idleup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idleup4 ();
	QCPP_DONEG();
}
void ad_swampling_idleup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idleup5 ();
	QCPP_DONEG();
}
void ad_swampling_idleup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_idleup6 ();
	QCPP_DONEG();
}
void ad_swampling_droptouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_droptouch ();
	QCPP_DONEG();
}
void ad_swampling_drop1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_drop1 ();
	QCPP_DONEG();
}
void ad_swampling_drop2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_drop2 ();
	QCPP_DONEG();
}
void ad_swampling_drop3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_drop3 ();
	QCPP_DONEG();
}
void ad_swampling_drop4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_drop4 ();
	QCPP_DONEG();
}
void ad_swampling_drop5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_drop5 ();
	QCPP_DONEG();
}
void ad_swampling_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_wakeup ();
	QCPP_DONEG();
}
void ad_swampling_growangle ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_growangle ();
	QCPP_DONEG();
}
void ad_swampling_grow1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow1 ();
	QCPP_DONEG();
}
void ad_swampling_grow2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow2 ();
	QCPP_DONEG();
}
void ad_swampling_grow3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow3 ();
	QCPP_DONEG();
}
void ad_swampling_grow4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow4 ();
	QCPP_DONEG();
}
void ad_swampling_grow5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow5 ();
	QCPP_DONEG();
}
void ad_swampling_grow6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow6 ();
	QCPP_DONEG();
}
void ad_swampling_grow7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow7 ();
	QCPP_DONEG();
}
void ad_swampling_grow8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow8 ();
	QCPP_DONEG();
}
void ad_swampling_grow9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow9 ();
	QCPP_DONEG();
}
void ad_swampling_grow10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow10 ();
	QCPP_DONEG();
}
void ad_swampling_grow ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_grow ();
	QCPP_DONEG();
}
void ad_swampling_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_pain1 ();
	QCPP_DONEG();
}
void ad_swampling_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_pain2 ();
	QCPP_DONEG();
}
void ad_swampling_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_swampling_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_die1 ();
	QCPP_DONEG();
}
void ad_swampling_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_die2 ();
	QCPP_DONEG();
}
void ad_swampling_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_die3 ();
	QCPP_DONEG();
}
void ad_swampling_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_die4 ();
	QCPP_DONEG();
}
void ad_swampling_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_die5 ();
	QCPP_DONEG();
}
void ad_swampling_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_die6 ();
	QCPP_DONEG();
}
void ad_swampling_dieB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_dieB1 ();
	QCPP_DONEG();
}
void ad_swampling_dieB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_dieB2 ();
	QCPP_DONEG();
}
void ad_swampling_dieB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_dieB3 ();
	QCPP_DONEG();
}
void ad_swampling_dieB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_dieB4 ();
	QCPP_DONEG();
}
void ad_swampling_dieB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_dieB5 ();
	QCPP_DONEG();
}
void ad_swampling_dieB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_dieB6 ();
	QCPP_DONEG();
}
void ad_swampling_dieB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_dieB7 ();
	QCPP_DONEG();
}
void ad_swampling_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_swampling_die ();
	QCPP_DONEG();
}
void ad_monster_swampling ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_swampling ();
	QCPP_DONEG();
}
} // namespace qct
