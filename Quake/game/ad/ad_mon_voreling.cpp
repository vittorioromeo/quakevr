// ad_mon_voreling.cpp -- the game code of QuakeC's ad/ad_mon_voreling.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_voreling.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_voreling.h"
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
constexpr int spawn = 13;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_voreling_idle1 = 17566;
constexpr int ad_voreling_idle2 = 17567;
constexpr int ad_voreling_idle3 = 17568;
constexpr int ad_voreling_idle4 = 17569;
constexpr int ad_voreling_idle5 = 17570;
constexpr int ad_voreling_idle6 = 17571;
constexpr int ad_voreling_idle7 = 17572;
constexpr int ad_voreling_idle8 = 17573;
constexpr int ad_voreling_idle9 = 17574;
constexpr int ad_voreling_idle10 = 17575;
constexpr int ad_voreling_idle11 = 17576;
constexpr int ad_voreling_idle12 = 17577;
constexpr int ad_voreling_idle13 = 17578;
constexpr int ad_voreling_walk1 = 17579;
constexpr int ad_voreling_walk2 = 17580;
constexpr int ad_voreling_walk3 = 17581;
constexpr int ad_voreling_walk4 = 17582;
constexpr int ad_voreling_walk5 = 17583;
constexpr int ad_voreling_runpause = 17584;
constexpr int ad_voreling_runp1 = 17585;
constexpr int ad_voreling_runp2 = 17586;
constexpr int ad_voreling_runp3 = 17587;
constexpr int ad_voreling_runp4 = 17588;
constexpr int ad_voreling_runp5 = 17589;
constexpr int ad_voreling_runp6 = 17590;
constexpr int ad_voreling_runp7 = 17591;
constexpr int ad_voreling_runp8 = 17592;
constexpr int ad_voreling_runp9 = 17593;
constexpr int ad_voreling_runp10 = 17594;
constexpr int ad_voreling_runp11 = 17595;
constexpr int ad_voreling_runp12 = 17596;
constexpr int ad_voreling_runp13 = 17597;
constexpr int ad_voreling_checkpause = 17598;
constexpr int ad_voreling_run1 = 17599;
constexpr int ad_voreling_run2 = 17600;
constexpr int ad_voreling_run3 = 17601;
constexpr int ad_voreling_run4 = 17602;
constexpr int ad_voreling_run5 = 17603;
constexpr int ad_voreling_run6 = 17604;
constexpr int ad_voreling_run7 = 17605;
constexpr int ad_voreling_run8 = 17606;
constexpr int ad_voreling_slide1 = 17607;
constexpr int ad_voreling_slide2 = 17608;
constexpr int ad_voreling_slide3 = 17609;
constexpr int ad_voreling_slide4 = 17610;
constexpr int ad_voreling_slide5 = 17611;
constexpr int ad_voreling_spitacid = 17612;
constexpr int ad_voreling_spit1 = 17613;
constexpr int ad_voreling_spit2 = 17614;
constexpr int ad_voreling_spit3 = 17615;
constexpr int ad_voreling_spit4 = 17616;
constexpr int ad_voreling_spit5 = 17617;
constexpr int ad_voreling_spit6 = 17618;
constexpr int ad_voreling_spit7 = 17619;
constexpr int ad_voreling_spit8 = 17620;
constexpr int ad_voreling_spit9 = 17621;
constexpr int ad_voreling_melee = 17622;
constexpr int ad_voreling_bite1 = 17623;
constexpr int ad_voreling_bite2 = 17624;
constexpr int ad_voreling_bite3 = 17625;
constexpr int ad_voreling_bite4 = 17626;
constexpr int ad_voreling_bite5 = 17627;
constexpr int ad_voreling_bite6 = 17628;
constexpr int ad_voreling_bite7 = 17629;
constexpr int ad_Voreling_JumpTouch = 17630;
constexpr int ad_voreling_leap1 = 17631;
constexpr int ad_voreling_leap2 = 17632;
constexpr int ad_voreling_leap3 = 17633;
constexpr int ad_voreling_leap4 = 17634;
constexpr int ad_voreling_leap5 = 17635;
constexpr int ad_voreling_leap6 = 17636;
constexpr int ad_voreling_leap7 = 17637;
constexpr int ad_voreling_leap8 = 17638;
constexpr int ad_voreling_leap9 = 17639;
constexpr int ad_voreling_idleup1 = 17640;
constexpr int ad_voreling_idleup2 = 17641;
constexpr int ad_voreling_idleup3 = 17642;
constexpr int ad_voreling_idleup4 = 17643;
constexpr int ad_voreling_idleup5 = 17644;
constexpr int ad_voreling_idleup6 = 17645;
constexpr int ad_voreling_droptouch = 17646;
constexpr int ad_voreling_drop1 = 17647;
constexpr int ad_voreling_drop2 = 17648;
constexpr int ad_voreling_drop3 = 17649;
constexpr int ad_voreling_drop4 = 17650;
constexpr int ad_voreling_drop5 = 17651;
constexpr int ad_voreling_wakeup = 17652;
constexpr int ad_voreling_growangle = 17653;
constexpr int ad_voreling_grow1 = 17654;
constexpr int ad_voreling_grow2 = 17655;
constexpr int ad_voreling_grow3 = 17656;
constexpr int ad_voreling_grow4 = 17657;
constexpr int ad_voreling_grow5 = 17658;
constexpr int ad_voreling_grow6 = 17659;
constexpr int ad_voreling_grow7 = 17660;
constexpr int ad_voreling_grow8 = 17661;
constexpr int ad_voreling_grow9 = 17662;
constexpr int ad_voreling_grow10 = 17663;
constexpr int ad_voreling_grow = 17664;
constexpr int ad_voreling_pain1 = 17665;
constexpr int ad_voreling_pain2 = 17666;
constexpr int ad_voreling_pain = 17667;
constexpr int ad_voreling_die1 = 17668;
constexpr int ad_voreling_die2 = 17669;
constexpr int ad_voreling_die3 = 17670;
constexpr int ad_voreling_die4 = 17671;
constexpr int ad_voreling_die5 = 17672;
constexpr int ad_voreling_die6 = 17673;
constexpr int ad_voreling_dieB1 = 17674;
constexpr int ad_voreling_dieB2 = 17675;
constexpr int ad_voreling_dieB3 = 17676;
constexpr int ad_voreling_dieB4 = 17677;
constexpr int ad_voreling_dieB5 = 17678;
constexpr int ad_voreling_dieB6 = 17679;
constexpr int ad_voreling_dieB7 = 17680;
constexpr int ad_voreling_die = 17681;
constexpr int ad_monster_voreling = 17682;
constexpr int ad_monster_shalrathminion = 17683;
constexpr int ad_setup_voreling = 17684;
constexpr int ad_minion_voreling = 17685;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_voreling.qc:40
void ad_voreling_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle1, 2);
	// void() ad_voreling_idle1 =[ $idle1, ad_voreling_idle2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_voreling_idle2);
	QCPP_CALL(586790, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(586791, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:41
void ad_voreling_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle2, 2);
	// void() ad_voreling_idle2 =[ $idle2, ad_voreling_idle3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_voreling_idle3);
	QCPP_CALL(586794, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:42
void ad_voreling_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle3, 2);
	// void() ad_voreling_idle3 =[ $idle3, ad_voreling_idle4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_voreling_idle4);
	QCPP_CALL(586797, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:43
void ad_voreling_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle4, 2);
	// void() ad_voreling_idle4 =[ $idle4, ad_voreling_idle5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_voreling_idle5);
	QCPP_CALL(586800, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:44
void ad_voreling_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle5, 2);
	// void() ad_voreling_idle5 =[ $idle5, ad_voreling_idle6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_voreling_idle6);
	QCPP_CALL(586803, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:45
void ad_voreling_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle6, 2);
	// void() ad_voreling_idle6 =[ $idle6, ad_voreling_idle7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_voreling_idle7);
	QCPP_CALL(586806, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:46
void ad_voreling_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle7, 2);
	// void() ad_voreling_idle7 =[ $idle7, ad_voreling_idle8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_voreling_idle8);
	QCPP_CALL(586809, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:47
void ad_voreling_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle8, 2);
	// void() ad_voreling_idle8 =[ $idle8, ad_voreling_idle9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_voreling_idle9);
	QCPP_CALL(586812, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:48
void ad_voreling_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle9, 2);
	// void() ad_voreling_idle9 =[ $idle9, ad_voreling_idle10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_voreling_idle10);
	QCPP_CALL(586815, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:49
void ad_voreling_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle10, 2);
	// void() ad_voreling_idle10 =[ $idle10,ad_voreling_idle11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_voreling_idle11);
	QCPP_CALL(586818, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:50
void ad_voreling_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle11, 2);
	// void() ad_voreling_idle11 =[ $idle11,ad_voreling_idle12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_voreling_idle12);
	QCPP_CALL(586821, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:51
void ad_voreling_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle12, 2);
	// void() ad_voreling_idle12 =[ $idle12,ad_voreling_idle13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_voreling_idle13);
	QCPP_CALL(586824, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:52
void ad_voreling_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle13, 2);
	// void() ad_voreling_idle13 =[ $idle13,ad_voreling_idle1 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_voreling_idle1);
	QCPP_CALL(586827, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:55
void ad_voreling_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk1, 2);
	// void() ad_voreling_walk1 =[ $walk1, ad_voreling_walk2 ] {ad_monster_idle_sound();ad_ai_walk(4);};
	QCPP_STATE(34.0f, G->ad_voreling_walk2);
	QCPP_CALL(586830, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(586832, 1, qct::ad_ai_walk);
}

// ad/ad_mon_voreling.qc:56
void ad_voreling_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk2, 3);
	// void() ad_voreling_walk2 =[ $walk2, ad_voreling_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(35.0f, G->ad_voreling_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(586836, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(586838, 1, qct::ad_ai_walk);
}

// ad/ad_mon_voreling.qc:57
void ad_voreling_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk3, 3);
	// void() ad_voreling_walk3 =[ $walk3, ad_voreling_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(36.0f, G->ad_voreling_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(586842, 1, qct::ad_ai_walk);
}

// ad/ad_mon_voreling.qc:58
void ad_voreling_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk4, 3);
	// void() ad_voreling_walk4 =[ $walk4, ad_voreling_walk5 ] {ad_ai_walk(5);};
	QCPP_STATE(37.0f, G->ad_voreling_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(586846, 1, qct::ad_ai_walk);
}

// ad/ad_mon_voreling.qc:59
void ad_voreling_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk5, 3);
	// void() ad_voreling_walk5 =[ $walk5, ad_voreling_walk1 ] {ad_ai_walk(5);};
	QCPP_STATE(38.0f, G->ad_voreling_walk1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(586850, 1, qct::ad_ai_walk);
}

// ad/ad_mon_voreling.qc:63
void ad_voreling_runpause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runpause, 2);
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

// ad/ad_mon_voreling.qc:75
void ad_voreling_runp1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp1, 2);
	// void() ad_voreling_runp1 =[ $idle1, ad_voreling_runp2 ] {ad_voreling_runpause();};
	QCPP_STATE(0.0f, G->ad_voreling_runp2);
	QCPP_CALL(586876, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:76
void ad_voreling_runp2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp2, 2);
	// void() ad_voreling_runp2 =[ $idle2, ad_voreling_runp3 ] {ad_voreling_runpause();};
	QCPP_STATE(1.0f, G->ad_voreling_runp3);
	QCPP_CALL(586879, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:77
void ad_voreling_runp3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp3, 2);
	// void() ad_voreling_runp3 =[ $idle3, ad_voreling_runp4 ] {ad_voreling_runpause();};
	QCPP_STATE(2.0f, G->ad_voreling_runp4);
	QCPP_CALL(586882, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:78
void ad_voreling_runp4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp4, 2);
	// void() ad_voreling_runp4 =[ $idle4, ad_voreling_runp5 ] {ad_voreling_runpause();};
	QCPP_STATE(3.0f, G->ad_voreling_runp5);
	QCPP_CALL(586885, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:79
void ad_voreling_runp5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp5, 2);
	// void() ad_voreling_runp5 =[ $idle5, ad_voreling_runp6 ] {ad_voreling_runpause();};
	QCPP_STATE(4.0f, G->ad_voreling_runp6);
	QCPP_CALL(586888, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:80
void ad_voreling_runp6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp6, 2);
	// void() ad_voreling_runp6 =[ $idle6, ad_voreling_runp7 ] {ad_voreling_runpause();};
	QCPP_STATE(5.0f, G->ad_voreling_runp7);
	QCPP_CALL(586891, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:81
void ad_voreling_runp7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp7, 2);
	// void() ad_voreling_runp7 =[ $idle7, ad_voreling_runp8 ] {ad_voreling_runpause();};
	QCPP_STATE(6.0f, G->ad_voreling_runp8);
	QCPP_CALL(586894, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:82
void ad_voreling_runp8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp8, 2);
	// void() ad_voreling_runp8 =[ $idle8, ad_voreling_runp9 ] {ad_voreling_runpause();};
	QCPP_STATE(7.0f, G->ad_voreling_runp9);
	QCPP_CALL(586897, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:83
void ad_voreling_runp9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp9, 2);
	// void() ad_voreling_runp9 =[ $idle9, ad_voreling_runp10 ] {ad_voreling_runpause();};
	QCPP_STATE(8.0f, G->ad_voreling_runp10);
	QCPP_CALL(586900, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:84
void ad_voreling_runp10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp10, 2);
	// void() ad_voreling_runp10 =[ $idle10,ad_voreling_runp11 ] {ad_voreling_runpause();};
	QCPP_STATE(9.0f, G->ad_voreling_runp11);
	QCPP_CALL(586903, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:85
void ad_voreling_runp11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp11, 2);
	// void() ad_voreling_runp11 =[ $idle11,ad_voreling_runp12 ] {ad_voreling_runpause();};
	QCPP_STATE(10.0f, G->ad_voreling_runp12);
	QCPP_CALL(586906, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:86
void ad_voreling_runp12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp12, 2);
	// void() ad_voreling_runp12 =[ $idle12,ad_voreling_runp13 ] {ad_voreling_runpause();};
	QCPP_STATE(11.0f, G->ad_voreling_runp13);
	QCPP_CALL(586909, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:87
void ad_voreling_runp13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp13, 2);
	// void() ad_voreling_runp13 =[ $idle13,ad_voreling_runp1 ] {ad_voreling_runpause();};
	QCPP_STATE(12.0f, G->ad_voreling_runp1);
	QCPP_CALL(586912, 0, qct::ad_voreling_runpause);
}

// ad/ad_mon_voreling.qc:91
void ad_voreling_checkpause (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_checkpause, 2);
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
	t1 = QCPP_ADDRESS(G->self, fld::ad_movespeed, 586923);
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
		// self.think = ad_voreling_runp1;
		game::self ().set (&qfields::think, G->ad_voreling_runp1);
	}
	// };
}

// ad/ad_mon_voreling.qc:110
void ad_voreling_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run1, 4);
	// void() ad_voreling_run1 =[ $run1, ad_voreling_run2 ] {self.ad_movespeed = 0;
	QCPP_STATE(39.0f, G->ad_voreling_run2);
	game::self ().set (&qfields::ad_movespeed, 0.0f);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// ad_voreling_checkpause(8);
	qc::ad_voreling_checkpause(8.0f);
	// ad_ai_resetangles();
	qc::ad_ai_resetangles();
	// };
}

// ad/ad_mon_voreling.qc:117
void ad_voreling_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run2, 3);
	// void() ad_voreling_run2 =[ $run2, ad_voreling_run3 ] {ad_monster_footstep(ad_FALSE); ad_voreling_checkpause(6);};
	QCPP_STATE(40.0f, G->ad_voreling_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(586956, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(586958, 1, qct::ad_voreling_checkpause);
}

// ad/ad_mon_voreling.qc:118
void ad_voreling_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run3, 3);
	// void() ad_voreling_run3 =[ $run3, ad_voreling_run4 ] {ad_voreling_checkpause(8);};
	QCPP_STATE(41.0f, G->ad_voreling_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(586962, 1, qct::ad_voreling_checkpause);
}

// ad/ad_mon_voreling.qc:119
void ad_voreling_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run4, 3);
	// void() ad_voreling_run4 =[ $run4, ad_voreling_run5 ] {ad_voreling_checkpause(10);};
	QCPP_STATE(42.0f, G->ad_voreling_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(586966, 1, qct::ad_voreling_checkpause);
}

// ad/ad_mon_voreling.qc:120
void ad_voreling_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run5, 3);
	// void() ad_voreling_run5 =[ $run1, ad_voreling_run6 ] {ad_voreling_checkpause(8);};
	QCPP_STATE(39.0f, G->ad_voreling_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(586970, 1, qct::ad_voreling_checkpause);
}

// ad/ad_mon_voreling.qc:121
void ad_voreling_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run6, 3);
	// void() ad_voreling_run6 =[ $run2, ad_voreling_run7 ] {ad_monster_footstep(ad_FALSE); ad_voreling_checkpause(6);};
	QCPP_STATE(40.0f, G->ad_voreling_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(586974, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(586976, 1, qct::ad_voreling_checkpause);
}

// ad/ad_mon_voreling.qc:122
void ad_voreling_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run7, 3);
	// void() ad_voreling_run7 =[ $run3, ad_voreling_run8 ] {ad_voreling_checkpause(8);};
	QCPP_STATE(41.0f, G->ad_voreling_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(586980, 1, qct::ad_voreling_checkpause);
}

// ad/ad_mon_voreling.qc:123
void ad_voreling_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run8, 3);
	// void() ad_voreling_run8 =[ $run4, ad_voreling_run1 ] {ad_voreling_checkpause(10);};
	QCPP_STATE(42.0f, G->ad_voreling_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(586984, 1, qct::ad_voreling_checkpause);
}

// ad/ad_mon_voreling.qc:126
void ad_voreling_slide1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide1, 3);
	// void() ad_voreling_slide1 =[ $walk1,  ad_voreling_slide2 ] {ad_ai_run_slide(6); ad_monster_idle_sound();};
	QCPP_STATE(34.0f, G->ad_voreling_slide2);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(586988, 1, qct::ad_ai_run_slide);
	QCPP_CALL(586989, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_voreling.qc:127
void ad_voreling_slide2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide2, 3);
	// void() ad_voreling_slide2 =[ $walk2,  ad_voreling_slide3 ] {ad_ai_run_slide(4);};
	QCPP_STATE(35.0f, G->ad_voreling_slide3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(586993, 1, qct::ad_ai_run_slide);
}

// ad/ad_mon_voreling.qc:128
void ad_voreling_slide3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide3, 3);
	// void() ad_voreling_slide3 =[ $walk3,  ad_voreling_slide4 ] {ad_ai_run_slide(6);};
	QCPP_STATE(36.0f, G->ad_voreling_slide4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(586997, 1, qct::ad_ai_run_slide);
}

// ad/ad_mon_voreling.qc:129
void ad_voreling_slide4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide4, 3);
	// void() ad_voreling_slide4 =[ $walk4,  ad_voreling_slide5 ] {ad_ai_run_slide(4);};
	QCPP_STATE(37.0f, G->ad_voreling_slide5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(587001, 1, qct::ad_ai_run_slide);
}

// ad/ad_mon_voreling.qc:130
void ad_voreling_slide5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide5, 3);
	// void() ad_voreling_slide5 =[ $walk5,  ad_voreling_run1 ] {ad_ai_run(4);};
	QCPP_STATE(38.0f, G->ad_voreling_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(587005, 1, qct::ad_ai_run);
}

// ad/ad_mon_voreling.qc:136
void ad_voreling_spitacid (float ad_sideang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spitacid, 2);
	const Ent self = game::self ();
	glm::vec3 ad_org, ad_ang, ad_dir, ad_avel, v0;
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
	// if (ad_sideang < 0) sound (self, ad_CHAN_WEAPON, "voreling/hiss2.wav", 1, ad_ATTN_NORM);
	if (ad_sideang < 0.0f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69603, "voreling/hiss2.wav"), 1.0f, G->TRUE_);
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
	// ad_dir = (v_forward + v_right * ad_sideang) * ad_SPEED_VORELING;
	ad_dir = (G->v_forward + (G->v_right * ad_sideang)) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_VORE);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_VORE);
	// };
}

// ad/ad_mon_voreling.qc:161
void ad_voreling_spit1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit1, 2);
	const Ent self = game::self ();
	// void() ad_voreling_spit1 = [ $pain1, ad_voreling_spit2 ] {ad_ai_face();
	QCPP_STATE(56.0f, G->ad_voreling_spit2);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_VORELING); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, E(self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_voreling.qc:163
void ad_voreling_spit2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit2, 2);
	const Ent self = game::self ();
	// void() ad_voreling_spit2 = [ $pain2, ad_voreling_spit3 ] {ad_ai_face();
	QCPP_STATE(57.0f, G->ad_voreling_spit3);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_VORELING); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_voreling.qc:165
void ad_voreling_spit3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit3, 2);
	const Ent self = game::self ();
	// void() ad_voreling_spit3 = [ $bite1, ad_voreling_spit4 ] {ad_ai_face();
	QCPP_STATE(49.0f, G->ad_voreling_spit4);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_VORELING); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_voreling.qc:167
void ad_voreling_spit4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit4, 4);
	bool t0;
	// void() ad_voreling_spit4 = [ $bite2, ad_voreling_spit5 ] {
	QCPP_STATE(50.0f, G->ad_voreling_spit5);
	// if (VR_AimCone_Wait(ad_voreling_spit4, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_voreling_spit4.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_voreling_spitacid(-0.1);};
	qc::ad_voreling_spitacid(-0.100000001f);
}

// ad/ad_mon_voreling.qc:170
void ad_voreling_spit5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit5, 3);
	// void() ad_voreling_spit5 = [ $bite3, ad_voreling_spit6 ] {ad_voreling_spitacid(0);};
	QCPP_STATE(51.0f, G->ad_voreling_spit6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(587100, 1, qct::ad_voreling_spitacid);
}

// ad/ad_mon_voreling.qc:171
void ad_voreling_spit6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit6, 3);
	// void() ad_voreling_spit6 = [ $bite4, ad_voreling_spit7 ] {ad_voreling_spitacid(0.1);};
	QCPP_STATE(52.0f, G->ad_voreling_spit7);
	F(OFS_PARM0) = 0.100000001f;
	QCPP_CALL(587104, 1, qct::ad_voreling_spitacid);
}

// ad/ad_mon_voreling.qc:172
void ad_voreling_spit7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit7, 2);
	// void() ad_voreling_spit7 = [ $bite5, ad_voreling_spit8 ] {};
	QCPP_STATE(53.0f, G->ad_voreling_spit8);
}

// ad/ad_mon_voreling.qc:173
void ad_voreling_spit8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit8, 2);
	// void() ad_voreling_spit8 = [ $bite6, ad_voreling_spit9 ] {};
	QCPP_STATE(54.0f, G->ad_voreling_spit9);
}

// ad/ad_mon_voreling.qc:174
void ad_voreling_spit9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit9, 2);
	// void() ad_voreling_spit9 = [ $bite7, ad_voreling_run1 ] {};
	QCPP_STATE(55.0f, G->ad_voreling_run1);
}

// ad/ad_mon_voreling.qc:180
void ad_voreling_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_melee, 2);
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
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEVORELING,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc V
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(587129, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_VOICE, "voreling/attackmunch.wav", ad_TRUE, ad_TRUE);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69604, "voreling/attackmunch.wav"), G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_VOICE, "voreling/attacktear.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69605, "voreling/attacktear.wav"), G->TRUE_, G->TRUE_);
		// ad_ldmg = (random() + random() + random()) * 3;
	}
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

// ad/ad_mon_voreling.qc:206
void ad_voreling_bite1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite1, 2);
	// void() ad_voreling_bite1 =[ $bite1, ad_voreling_bite2 ] {ad_ai_face();};
	QCPP_STATE(49.0f, G->ad_voreling_bite2);
	QCPP_CALL(587176, 0, qct::ad_ai_face);
}

// ad/ad_mon_voreling.qc:208
void ad_voreling_bite2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite2, 2);
	// void() ad_voreling_bite2 =[ $bite2, ad_voreling_bite3 ] {ad_ai_face();};
	QCPP_STATE(50.0f, G->ad_voreling_bite3);
	QCPP_CALL(587179, 0, qct::ad_ai_face);
}

// ad/ad_mon_voreling.qc:209
void ad_voreling_bite3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite3, 2);
	// void() ad_voreling_bite3 =[ $bite3, ad_voreling_bite4 ] {ad_ai_face();};
	QCPP_STATE(51.0f, G->ad_voreling_bite4);
	QCPP_CALL(587182, 0, qct::ad_ai_face);
}

// ad/ad_mon_voreling.qc:210
void ad_voreling_bite4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite4, 2);
	// void() ad_voreling_bite4 = [ $bite4, ad_voreling_bite5 ] {ad_voreling_melee();};
	QCPP_STATE(52.0f, G->ad_voreling_bite5);
	QCPP_CALL(587185, 0, qct::ad_voreling_melee);
}

// ad/ad_mon_voreling.qc:211
void ad_voreling_bite5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite5, 2);
	// void() ad_voreling_bite5 = [ $bite5, ad_voreling_bite6 ] {};
	QCPP_STATE(53.0f, G->ad_voreling_bite6);
}

// ad/ad_mon_voreling.qc:212
void ad_voreling_bite6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite6, 4);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_voreling_bite6 =[ $bite6, ad_voreling_bite7 ] {
	QCPP_STATE(54.0f, G->ad_voreling_bite7);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEVORELING,ad_FALSE) && self.enemy.health > 0) self.think = ad_voreling_bite2;};
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::think, G->ad_voreling_bite2);
	}
}

// ad/ad_mon_voreling.qc:215
void ad_voreling_bite7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite7, 2);
	// void() ad_voreling_bite7 =[ $bite7, ad_voreling_run1 ] {};
	QCPP_STATE(55.0f, G->ad_voreling_run1);
}

// ad/ad_mon_voreling.qc:221
void ad_Voreling_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Voreling_JumpTouch, 3);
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

// ad/ad_mon_voreling.qc:257
void ad_voreling_leap1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap1, 2);
	const Ent self = game::self ();
	// void() ad_voreling_leap1 =[ $jump1, ad_voreling_leap2 ] {ad_ai_face();
	QCPP_STATE(43.0f, G->ad_voreling_leap2);
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// };
}

// ad/ad_mon_voreling.qc:261
void ad_voreling_leap2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap2, 2);
	// void() ad_voreling_leap2 =[ $jump2, ad_voreling_leap3 ] {ad_ai_face();};
	QCPP_STATE(44.0f, G->ad_voreling_leap3);
	QCPP_CALL(587277, 0, qct::ad_ai_face);
}

// ad/ad_mon_voreling.qc:262
void ad_voreling_leap3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap3, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// void() ad_voreling_leap3 =[ $jump3, ad_voreling_leap4 ] {
	QCPP_STATE(45.0f, G->ad_voreling_leap4);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_Voreling_JumpTouch;
	self.set (&qfields::touch, G->ad_Voreling_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF(G->self, fld::origin_z, 587297, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_voreling.qc:274
void ad_voreling_leap4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap4, 2);
	// void() ad_voreling_leap4 =[ $jump4, ad_voreling_leap5 ] {};
	QCPP_STATE(46.0f, G->ad_voreling_leap5);
}

// ad/ad_mon_voreling.qc:275
void ad_voreling_leap5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap5, 2);
	// void() ad_voreling_leap5 =[ $jump5, ad_voreling_leap6 ] {};
	QCPP_STATE(47.0f, G->ad_voreling_leap6);
}

// ad/ad_mon_voreling.qc:276
void ad_voreling_leap6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap6, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_voreling_leap6 =[ $jump6, ad_voreling_leap7 ] {
	QCPP_STATE(48.0f, G->ad_voreling_leap7);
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
		// self.think = ad_voreling_leap3;
		self.set (&qfields::think, G->ad_voreling_leap3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_voreling.qc:285
void ad_voreling_leap7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap7, 3);
	// void() ad_voreling_leap7 =[ $jump3, ad_voreling_leap8 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(45.0f, G->ad_voreling_leap8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(587336, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_voreling.qc:286
void ad_voreling_leap8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap8, 3);
	// void() ad_voreling_leap8 =[ $jump2, ad_voreling_leap9 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(44.0f, G->ad_voreling_leap9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(587340, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_voreling.qc:287
void ad_voreling_leap9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap9, 2);
	// void() ad_voreling_leap9 =[ $jump1, ad_voreling_run1 ] {ad_ai_resetangles();};
	QCPP_STATE(43.0f, G->ad_voreling_run1);
	QCPP_CALL(587343, 0, qct::ad_ai_resetangles);
}

// ad/ad_mon_voreling.qc:292
void ad_voreling_idleup1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup1, 2);
	// void() ad_voreling_idleup1 =[ $idleup1, ad_voreling_idleup2] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_voreling_idleup2);
	QCPP_CALL(587346, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(587347, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:293
void ad_voreling_idleup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup2, 2);
	// void() ad_voreling_idleup2 =[ $idleup2, ad_voreling_idleup3] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_voreling_idleup3);
	QCPP_CALL(587350, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:294
void ad_voreling_idleup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup3, 2);
	// void() ad_voreling_idleup3 =[ $idleup3, ad_voreling_idleup4] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_voreling_idleup4);
	QCPP_CALL(587353, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:295
void ad_voreling_idleup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup4, 2);
	// void() ad_voreling_idleup4 =[ $idleup4, ad_voreling_idleup5] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_voreling_idleup5);
	QCPP_CALL(587356, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:296
void ad_voreling_idleup5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup5, 2);
	// void() ad_voreling_idleup5 =[ $idleup5, ad_voreling_idleup6] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_voreling_idleup6);
	QCPP_CALL(587359, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:297
void ad_voreling_idleup6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup6, 2);
	// void() ad_voreling_idleup6 =[ $idleup6, ad_voreling_idleup1] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_voreling_idleup1);
	QCPP_CALL(587362, 0, qct::ad_ai_stand);
}

// ad/ad_mon_voreling.qc:301
void ad_voreling_droptouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_droptouch, 2);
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
			QSETF(G->self, fld::origin_z, 587378, self->origin.z + 8.0f);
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
	QSETF(G->self, fld::view_ofs_z, 587405, self->maxs.z * 0.5f);
	// self.touch = ad_SUB_Null;   // No more jump touching
	self.set (&qfields::touch, G->ad_SUB_Null);
	// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and warn other monsters
	qc::ad_FoundHuntTarget(G->TRUE_);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_monster_sightsound();
	if ((float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::ad_monster_sightsound();
	}
	// self.ad_th_stand = ad_voreling_idle1;
	self.set (&qfields::ad_th_stand, G->ad_voreling_idle1);
	// self.ad_th_walk = ad_voreling_walk1;
	self.set (&qfields::ad_th_walk, G->ad_voreling_walk1);
	// self.ad_th_run = ad_voreling_run1;
	self.set (&qfields::ad_th_run, G->ad_voreling_run1);
	// self.ad_th_slide = ad_voreling_slide1;
	self.set (&qfields::ad_th_slide, G->ad_voreling_slide1);
	// self.ad_th_melee = ad_voreling_bite1;
	self.set (&qfields::ad_th_melee, G->ad_voreling_bite1);
	// if (self.spawnflags & ad_MON_VORELING_LARGE) self.ad_th_missile = ad_voreling_spit1;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, G->ad_voreling_spit1);
		// else self.ad_th_jump = ad_voreling_leap1;
	}
	else
	{
		self.set (&qfields::ad_th_jump, G->ad_voreling_leap1);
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

// ad/ad_mon_voreling.qc:348
void ad_voreling_drop1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop1, 2);
	// void() ad_voreling_drop1 =[ $drop1, ad_voreling_drop2 ] {};
	QCPP_STATE(19.0f, G->ad_voreling_drop2);
}

// ad/ad_mon_voreling.qc:349
void ad_voreling_drop2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop2, 2);
	// void() ad_voreling_drop2 =[ $drop2, ad_voreling_drop3 ] {};
	QCPP_STATE(20.0f, G->ad_voreling_drop3);
}

// ad/ad_mon_voreling.qc:350
void ad_voreling_drop3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop3, 2);
	// void() ad_voreling_drop3 =[ $drop3, ad_voreling_drop4 ] {};
	QCPP_STATE(21.0f, G->ad_voreling_drop4);
}

// ad/ad_mon_voreling.qc:351
void ad_voreling_drop4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop4, 2);
	// void() ad_voreling_drop4 =[ $drop4, ad_voreling_drop5 ] {};
	QCPP_STATE(22.0f, G->ad_voreling_drop5);
}

// ad/ad_mon_voreling.qc:352
void ad_voreling_drop5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop5, 4);
	const Ent self = game::self ();
	// void() ad_voreling_drop5 =[ $drop5, ad_voreling_drop5 ] {
	QCPP_STATE(23.0f, G->ad_voreling_drop5);
	// if (self.ad_attack_timer < time || self.velocity_z == 0) ad_voreling_droptouch();
	if (self->ad_attack_timer < G->time || self->velocity.z == 0.0f)
	{
		qc::ad_voreling_droptouch();
	}
	// };
}

// ad/ad_mon_voreling.qc:358
void ad_voreling_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_wakeup, 3);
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
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_VORELING_CEILING);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	self.set (&qfields::spawnflags, t0);
	// self.flags = ad_FL_MONSTER;   // reset flags
	self.set (&qfields::flags, G->FL_MONSTER_);
	// if (ad_engine == ad_ENG_FITZ) self.origin_z = self.origin_z - 8;
	if (G->ad_engine == G->TRUE_)
	{
		QSETF(G->self, fld::origin_z, 587489, self->origin.z - 8.0f);
		// else self.origin_z = self.origin_z - 32; // Unstick from ceiling
	}
	else
	{
		QSETF(G->self, fld::origin_z, 587494, self->origin.z - 32.0f);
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
	// self.touch = ad_voreling_droptouch; // Touch something?
	self.set (&qfields::touch, G->ad_voreling_droptouch);
	// if (!self.jump_flag)
	if (!QI(self->jump_flag))
	{
		// self.jump_flag = time + 1 + random()*2; // Don't jump straight away
		t0 = G->time + 1.0f;
		t1 = qbi::random() * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::jump_flag, t0);
	}
	// ad_voreling_drop1();      // Turn around, cat tricks!
	qc::ad_voreling_drop1();
	// };
}

// ad/ad_mon_voreling.qc:394
void ad_voreling_growangle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_growangle, 6);
	const Ent self = game::self ();
	float t0;
	// void() ad_voreling_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = self->angles.y + self->lefty;
	QSETF(G->self, fld::angles_y, 587534, t0);
}

// ad/ad_mon_voreling.qc:395
void ad_voreling_grow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow1, 2);
	// void() ad_voreling_grow1 = [ $grow1, ad_voreling_grow2 ] {};
	QCPP_STATE(24.0f, G->ad_voreling_grow2);
}

// ad/ad_mon_voreling.qc:396
void ad_voreling_grow2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow2, 2);
	// void() ad_voreling_grow2 = [ $grow2, ad_voreling_grow3 ] {ad_voreling_growangle();};
	QCPP_STATE(25.0f, G->ad_voreling_grow3);
	QCPP_CALL(587540, 0, qct::ad_voreling_growangle);
}

// ad/ad_mon_voreling.qc:397
void ad_voreling_grow3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow3, 2);
	// void() ad_voreling_grow3 = [ $grow3, ad_voreling_grow4 ] {ad_voreling_growangle();};
	QCPP_STATE(26.0f, G->ad_voreling_grow4);
	QCPP_CALL(587543, 0, qct::ad_voreling_growangle);
}

// ad/ad_mon_voreling.qc:398
void ad_voreling_grow4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow4, 2);
	// void() ad_voreling_grow4 = [ $grow4, ad_voreling_grow5 ] {ad_voreling_growangle();};
	QCPP_STATE(27.0f, G->ad_voreling_grow5);
	QCPP_CALL(587546, 0, qct::ad_voreling_growangle);
}

// ad/ad_mon_voreling.qc:399
void ad_voreling_grow5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow5, 2);
	// void() ad_voreling_grow5 = [ $grow5, ad_voreling_grow6 ] {ad_voreling_growangle();};
	QCPP_STATE(28.0f, G->ad_voreling_grow6);
	QCPP_CALL(587549, 0, qct::ad_voreling_growangle);
}

// ad/ad_mon_voreling.qc:400
void ad_voreling_grow6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow6, 2);
	// void() ad_voreling_grow6 = [ $grow6, ad_voreling_grow7 ] {ad_voreling_growangle();};
	QCPP_STATE(29.0f, G->ad_voreling_grow7);
	QCPP_CALL(587552, 0, qct::ad_voreling_growangle);
}

// ad/ad_mon_voreling.qc:401
void ad_voreling_grow7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow7, 2);
	// void() ad_voreling_grow7 = [ $grow7, ad_voreling_grow8 ] {ad_voreling_growangle();};
	QCPP_STATE(30.0f, G->ad_voreling_grow8);
	QCPP_CALL(587555, 0, qct::ad_voreling_growangle);
}

// ad/ad_mon_voreling.qc:402
void ad_voreling_grow8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow8, 2);
	// void() ad_voreling_grow8 = [ $grow8, ad_voreling_grow9 ] {ad_voreling_growangle();};
	QCPP_STATE(31.0f, G->ad_voreling_grow9);
	QCPP_CALL(587558, 0, qct::ad_voreling_growangle);
}

// ad/ad_mon_voreling.qc:403
void ad_voreling_grow9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow9, 2);
	// void() ad_voreling_grow9 = [ $grow9, ad_voreling_grow10] {ad_voreling_growangle();};
	QCPP_STATE(32.0f, G->ad_voreling_grow10);
	QCPP_CALL(587561, 0, qct::ad_voreling_growangle);
}

// ad/ad_mon_voreling.qc:404
void ad_voreling_grow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow10, 3);
	const Ent self = game::self ();
	float t0;
	// void() ad_voreling_grow10= [ $grow10, ad_voreling_run1 ] {
	QCPP_STATE(33.0f, G->ad_voreling_run1);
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
	QSETF(G->self, fld::angles_y, 587578, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_voreling_idle1;
	self.set (&qfields::ad_th_stand, G->ad_voreling_idle1);
	// self.ad_th_walk = ad_voreling_walk1;
	self.set (&qfields::ad_th_walk, G->ad_voreling_walk1);
	// self.ad_th_run = ad_voreling_run1;
	self.set (&qfields::ad_th_run, G->ad_voreling_run1);
	// self.ad_th_slide = ad_voreling_slide1;
	self.set (&qfields::ad_th_slide, G->ad_voreling_slide1);
	// self.ad_th_melee = ad_voreling_bite1;
	self.set (&qfields::ad_th_melee, G->ad_voreling_bite1);
	// if (self.spawnflags & ad_MON_VORELING_LARGE) self.ad_th_missile = ad_voreling_spit1;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, G->ad_voreling_spit1);
		// };
		return;
	}
	// self.ad_th_jump = ad_voreling_leap1;
	self.set (&qfields::ad_th_jump, G->ad_voreling_leap1);
	// self.ad_th_jumpexit = ad_voreling_leap7;
	self.set (&qfields::ad_th_jumpexit, G->ad_voreling_leap7);
	// };
}

// ad/ad_mon_voreling.qc:433
void ad_voreling_grow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow, 7);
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
	// ad_voreling_grow1();
	qc::ad_voreling_grow1();
	// };
}

// ad/ad_mon_voreling.qc:443
void ad_voreling_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_pain1, 2);
	// void() ad_voreling_pain1 =[ $pain1, ad_voreling_pain2 ] {};
	QCPP_STATE(56.0f, G->ad_voreling_pain2);
}

// ad/ad_mon_voreling.qc:444
void ad_voreling_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_pain2, 2);
	// void() ad_voreling_pain2 =[ $pain2, ad_voreling_run1 ] {};
	QCPP_STATE(57.0f, G->ad_voreling_run1);
}

// ad/ad_mon_voreling.qc:448
void ad_voreling_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_pain, 4);
	const Ent self = game::self ();
	// if (self.spawnflags & ad_MON_VORELING_CEILING) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// ad_voreling_wakeup();
		qc::ad_voreling_wakeup();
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
		// if (self.ad_pain_check == 1) ad_voreling_pain1();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_voreling_pain1();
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
			// ad_voreling_pain1();
			qc::ad_voreling_pain1();
		}
		// };
	}
}

// ad/ad_mon_voreling.qc:475
void ad_voreling_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die1, 2);
	// void() ad_voreling_die1 =[ $death1, ad_voreling_die2 ] {};
	QCPP_STATE(58.0f, G->ad_voreling_die2);
}

// ad/ad_mon_voreling.qc:476
void ad_voreling_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die2, 2);
	// void() ad_voreling_die2 =[ $death2, ad_voreling_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(59.0f, G->ad_voreling_die3);
	QCPP_CALL(587667, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_voreling.qc:477
void ad_voreling_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die3, 2);
	// void() ad_voreling_die3 =[ $death3, ad_voreling_die4 ] {ad_monster_check_gib();
	QCPP_STATE(60.0f, G->ad_voreling_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_voreling.qc:479
void ad_voreling_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die4, 2);
	// void() ad_voreling_die4 =[ $death4, ad_voreling_die5 ] {};
	QCPP_STATE(61.0f, G->ad_voreling_die5);
}

// ad/ad_mon_voreling.qc:480
void ad_voreling_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die5, 2);
	// void() ad_voreling_die5 =[ $death5, ad_voreling_die6 ] {ad_monster_death_postcheck();};
	QCPP_STATE(62.0f, G->ad_voreling_die6);
	QCPP_CALL(587677, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_voreling.qc:481
void ad_voreling_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die6, 2);
	// void() ad_voreling_die6 =[ $death6, ad_voreling_die6 ] {ad_monster_deadbody_check();};
	QCPP_STATE(63.0f, G->ad_voreling_die6);
	QCPP_CALL(587680, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_voreling.qc:484
void ad_voreling_dieB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB1, 2);
	// void() ad_voreling_dieB1 =[ $deathB1, ad_voreling_dieB2 ] {};
	QCPP_STATE(64.0f, G->ad_voreling_dieB2);
}

// ad/ad_mon_voreling.qc:485
void ad_voreling_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB2, 2);
	// void() ad_voreling_dieB2 =[ $deathB2, ad_voreling_dieB3 ] {ad_monster_check_gib();};
	QCPP_STATE(65.0f, G->ad_voreling_dieB3);
	QCPP_CALL(587685, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_voreling.qc:486
void ad_voreling_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB3, 2);
	// void() ad_voreling_dieB3 =[ $deathB3, ad_voreling_dieB4 ] {ad_monster_check_gib();
	QCPP_STATE(66.0f, G->ad_voreling_dieB4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_voreling.qc:488
void ad_voreling_dieB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB4, 2);
	// void() ad_voreling_dieB4 =[ $deathB4, ad_voreling_dieB5 ] {};
	QCPP_STATE(67.0f, G->ad_voreling_dieB5);
}

// ad/ad_mon_voreling.qc:489
void ad_voreling_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB5, 2);
	// void() ad_voreling_dieB5 =[ $deathB5, ad_voreling_dieB6 ] {};
	QCPP_STATE(68.0f, G->ad_voreling_dieB6);
}

// ad/ad_mon_voreling.qc:490
void ad_voreling_dieB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB6, 2);
	// void() ad_voreling_dieB6 =[ $deathB6, ad_voreling_dieB7 ] {ad_monster_death_postcheck();};
	QCPP_STATE(69.0f, G->ad_voreling_dieB7);
	QCPP_CALL(587697, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_voreling.qc:491
void ad_voreling_dieB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB7, 2);
	// void() ad_voreling_dieB7 =[ $deathB7, ad_voreling_dieB7 ] {ad_monster_deadbody_check();};
	QCPP_STATE(70.0f, G->ad_voreling_dieB7);
	QCPP_CALL(587700, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_voreling.qc:495
void ad_voreling_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die, 6);
	int t0;
	// self.max_health = ad_MON_NOGIBVELOCITY;
	game::self ().set (&qfields::max_health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// if (self.spawnflags & ad_MON_VORELING_CEILING)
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
		// sound (self, ad_CHAN_VOICE, "voreling/death.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69606, "voreling/death.wav"), 1.0f, G->TRUE_);
		// if (random() < 0.6) ad_voreling_die1();
		t0 = QI(qbi::random() < 0.600000024f);
		if (t0)
		{
			qc::ad_voreling_die1();
			// };
			return;
		}
		// else ad_voreling_dieB1();
		qc::ad_voreling_dieB1();
	}
	// };
}

// ad/ad_mon_voreling.qc:519
void ad_monster_voreling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_voreling, 1);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_VORELING_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = "progs/mon_vorelingp.mdl";
		self.set (&qfields::mdl, game::Str (QSTR(69607, "progs/mon_vorelingp.mdl")));
		// self.ad_gib1mdl = "progs/gib_vorelegp.mdl"; // Single Leg
		self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69608, "progs/gib_vorelegp.mdl")));
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, self->mdl.bits ());
		// precache_model (self.ad_gib1mdl);
		QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
		// precache_model (ad_MODEL_PROJ_VORE);   // Spit Projectile
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_VORE);
	}
	// if (!(self.spawnflags & ad_MON_VORELING_LARGE) ||
	t0 = !(float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	if (!QI(t0))
	{
		// self.ad_classtype == ad_CT_CACHEVORELING) {
		t1 = self->ad_classtype == G->ad_CT_CACHEVORELING;
	}
	if (t0 || t1)
	{
		// self.mdl = "progs/mon_voreling.mdl";
		self.set (&qfields::mdl, game::Str (QSTR(69609, "progs/mon_voreling.mdl")));
		// self.ad_gib1mdl = "progs/gib_voreleg.mdl";  // Single Leg
		self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69610, "progs/gib_voreleg.mdl")));
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, self->mdl.bits ());
		// precache_model (self.ad_gib1mdl);
		QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	}
	// self.ad_idle_sound = "voreling/idle.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69611, "voreling/idle.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound("voreling/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(69606, "voreling/death.wav"));
	// self.ad_pain_sound = "voreling/pain.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69612, "voreling/pain.wav")));
	// precache_sound(self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound("voreling/miss.wav"); // Spit misses
	QBUILTIN(qb::precache_sound, QSTR(67640, "voreling/miss.wav"));
	// precache_sound("voreling/hiss2.wav"); // Spit attack
	QBUILTIN(qb::precache_sound, QSTR(69603, "voreling/hiss2.wav"));
	// precache_sound("voreling/attackmunch.wav");
	QBUILTIN(qb::precache_sound, QSTR(69604, "voreling/attackmunch.wav"));
	// precache_sound("voreling/attacktear.wav");
	QBUILTIN(qb::precache_sound, QSTR(69605, "voreling/attacktear.wav"));
	// precache_sound("voreling/jumpland.wav");
	QBUILTIN(qb::precache_sound, QSTR(69613, "voreling/jumpland.wav"));
	// self.ad_sight_sound = "voreling/sight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69614, "voreling/sight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// if (self.ad_classtype != ad_CT_CACHEVORELING) ad_setup_voreling();
	if (self->ad_classtype != G->ad_CT_CACHEVORELING)
	{
		qc::ad_setup_voreling();
	}
	// };
}

// ad/ad_mon_voreling.qc:563
void ad_monster_shalrathminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_shalrathminion, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_CACHEVORELING;
	self.set (&qfields::ad_classtype, G->ad_CT_CACHEVORELING);
	// self.spawnflags = ad_MON_VORELING_LARGE; // Precache both vorelings
	self.set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
	// ad_monster_voreling();
	qc::ad_monster_voreling();
	// };
}

// ad/ad_mon_voreling.qc:571
void ad_setup_voreling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_voreling, 7);
	const Ent self = game::self ();
	int t0;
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
	// self.ad_attack_offset = '14 0 8';  // Used by purple voreling, at jaws
	self.set (&qfields::ad_attack_offset, glm::vec3(14.0f, 0.0f, 8.0f));
	// self.ad_movespeed = 1;     // Can never be a turret
	self.set (&qfields::ad_movespeed, 1.0f);
	// self.ad_poisonous = ad_FALSE;    // Use swamplings if wanting poison
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was nibbled by a Voreling\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69615, " was nibbled by a Voreling\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_VorelingCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_VorelingCheckAttack);
	// self.ad_th_pain = ad_voreling_pain;
	self.set (&qfields::ad_th_pain, G->ad_voreling_pain);
	// self.ad_th_die = ad_voreling_die;
	self.set (&qfields::ad_th_die, G->ad_voreling_die);
	// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONVORELING;
	if (!QI(self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONVORELING);
	}
	// self.ad_classgroup = ad_CG_SPIDER;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ad_MON_VORELING_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.health < 1) self.health = 60;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 60.0f);
		}
		// self.ad_gibhealth = -25;
		self.set (&qfields::ad_gibhealth, -25.0f);
		// self.ad_th_missile = ad_voreling_spit1;
		self.set (&qfields::ad_th_missile, G->ad_voreling_spit1);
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
		// self.ad_th_jump = ad_voreling_leap1;
		self.set (&qfields::ad_th_jump, G->ad_voreling_leap1);
		// self.ad_th_jumpexit = ad_voreling_leap7;
		self.set (&qfields::ad_th_jumpexit, G->ad_voreling_leap7);
		// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '500 0 200';
		t0 = QI(qc::ad_CheckZeroVector(self->ad_jumpdist) != 0.0f);
		if (t0)
		{
			self.set (&qfields::ad_jumpdist, glm::vec3(500.0f, 0.0f, 200.0f));
		}
		// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPVORELINGNEAR;
		if (self->ad_jumprange.x <= 0.0f)
		{
			QSETF(G->self, fld::ad_jumprange_x, 587880, G->VR_TD_FROM_);
		}
		// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPVORELINGFAR;
		if (self->ad_jumprange.y <= self->ad_jumprange.x)
		{
			QSETF(G->self, fld::ad_jumprange_y, 587886, G->MAX_CHARMER_DISTANCE_);
		}
		// if (self.ad_dangle) {
	}
	if (self->ad_dangle != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_MON_VORELING_CEILING;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.spawnflags & ad_MON_VORELING_CEILING) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_voreling_idleup1;
		self.set (&qfields::ad_th_walk, G->ad_voreling_idleup1);
		self.set (&qfields::ad_th_stand, G->ad_voreling_idleup1);
		// self.ad_th_run = self.ad_th_slide = ad_voreling_wakeup;
		self.set (&qfields::ad_th_slide, G->ad_voreling_wakeup);
		self.set (&qfields::ad_th_run, G->ad_voreling_wakeup);
		// self.ad_th_melee = self.ad_th_missile = self.ad_th_jump = ad_voreling_wakeup;
		self.set (&qfields::ad_th_jump, G->ad_voreling_wakeup);
		self.set (&qfields::ad_th_missile, G->ad_voreling_wakeup);
		self.set (&qfields::ad_th_melee, G->ad_voreling_wakeup);
		// else if (self.ad_classtype == ad_CT_MINIONVORELING) {
	}
	else if (self->ad_classtype == G->ad_CT_MINIONVORELING)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_voreling_grow;
		self.set (&qfields::ad_th_run, G->ad_voreling_grow);
		self.set (&qfields::ad_th_walk, G->ad_voreling_grow);
		self.set (&qfields::ad_th_stand, G->ad_voreling_grow);
		// self.ad_th_melee = self.ad_th_slide = ad_SUB_Null;
		self.set (&qfields::ad_th_slide, G->ad_SUB_Null);
		self.set (&qfields::ad_th_melee, G->ad_SUB_Null);
		// self.ad_th_missile = self.ad_th_jump = ad_SUB_Null;
		self.set (&qfields::ad_th_jump, G->ad_SUB_Null);
		self.set (&qfields::ad_th_missile, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_voreling_idle1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_voreling_idle1);
		// self.ad_th_walk = ad_voreling_walk1;
		self.set (&qfields::ad_th_walk, G->ad_voreling_walk1);
		// self.ad_th_run = ad_voreling_run1;
		self.set (&qfields::ad_th_run, G->ad_voreling_run1);
		// self.ad_th_melee = ad_voreling_bite1;
		self.set (&qfields::ad_th_melee, G->ad_voreling_bite1);
		// self.ad_th_slide = ad_voreling_slide1;
		self.set (&qfields::ad_th_slide, G->ad_voreling_slide1);
		// ad_monster_start();
	}
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_voreling.qc:655
void ad_minion_voreling (glm::vec3 ad_minion_org, int ad_minion_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_voreling, 2);
	const Ent self = game::self ();
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent(ad_minion_org) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_update_minioncount(self.owner, 1);  // Update spawn counters
	qc::ad_update_minioncount(QI(self->owner.bits ()), 1.0f);
	// ad_minion = spawn();
	ad_minion = QBUILTINI(qb::spawn);
	// ad_minion.classname = "monster_voreling"; // For function searching
	Ent (ad_minion).set (&qfields::classname, game::Str (QSTR(57081, "monster_voreling")));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self.owner;    // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, self->owner);
	// self.owner = ad_minion;     // Stop gibs interacting with minion
	self.set (&qfields::owner, Ent (ad_minion));
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONVORELING; // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONVORELING);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, Ent (ad_minion_targ));
	// ad_minion.spawnflags = 0;
	Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, G->TRUE_);
	// if (random() < 0.2) ad_minion.spawnflags = ad_MON_VORELING_LARGE;
	t0 = qbi::random() < 0.200000003f;
	if (QI(t0))
	{
		Ent (ad_minion).set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
		// else ad_minion.spawnflags = 0;
	}
	else
	{
		Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
		// if (ad_minion.spawnflags & ad_MON_VORELING_LARGE) {
	}
	if ((float)((int)E(ad_minion)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// ad_minion.mdl = "progs/mon_vorelingp.mdl";  // Purpler horror
		Ent (ad_minion).set (&qfields::mdl, game::Str (QSTR(69607, "progs/mon_vorelingp.mdl")));
		// ad_minion.ad_gib1mdl = "progs/gib_vorelegp.mdl"; // Single Leg
		Ent (ad_minion).set (&qfields::ad_gib1mdl, game::Str (QSTR(69608, "progs/gib_vorelegp.mdl")));
		// else {
		// ad_minion.mdl = "progs/mon_voreling.mdl";  // Creamy delight
	}
	else
	{
		Ent (ad_minion).set (&qfields::mdl, game::Str (QSTR(69609, "progs/mon_voreling.mdl")));
		// ad_minion.ad_gib1mdl = "progs/gib_voreleg.mdl"; // Single Leg
		Ent (ad_minion).set (&qfields::ad_gib1mdl, game::Str (QSTR(69610, "progs/gib_voreleg.mdl")));
		// ad_minion.ad_idle_sound = "voreling/idle.wav";
	}
	Ent (ad_minion).set (&qfields::ad_idle_sound, game::Str (QSTR(69611, "voreling/idle.wav")));
	// ad_minion.ad_sight_sound = "voreling/sight.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, game::Str (QSTR(69614, "voreling/sight.wav")));
	// ad_minion.ad_pain_sound = "voreling/pain.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, game::Str (QSTR(69612, "voreling/pain.wav")));
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_voreling;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_voreling);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_voreling_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle1 ();
	QCPP_DONEG();
}
void ad_voreling_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle2 ();
	QCPP_DONEG();
}
void ad_voreling_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle3 ();
	QCPP_DONEG();
}
void ad_voreling_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle4 ();
	QCPP_DONEG();
}
void ad_voreling_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle5 ();
	QCPP_DONEG();
}
void ad_voreling_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle6 ();
	QCPP_DONEG();
}
void ad_voreling_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle7 ();
	QCPP_DONEG();
}
void ad_voreling_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle8 ();
	QCPP_DONEG();
}
void ad_voreling_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle9 ();
	QCPP_DONEG();
}
void ad_voreling_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle10 ();
	QCPP_DONEG();
}
void ad_voreling_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle11 ();
	QCPP_DONEG();
}
void ad_voreling_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle12 ();
	QCPP_DONEG();
}
void ad_voreling_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle13 ();
	QCPP_DONEG();
}
void ad_voreling_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk1 ();
	QCPP_DONEG();
}
void ad_voreling_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk2 ();
	QCPP_DONEG();
}
void ad_voreling_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk3 ();
	QCPP_DONEG();
}
void ad_voreling_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk4 ();
	QCPP_DONEG();
}
void ad_voreling_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk5 ();
	QCPP_DONEG();
}
void ad_voreling_runpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runpause ();
	QCPP_DONEG();
}
void ad_voreling_runp1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp1 ();
	QCPP_DONEG();
}
void ad_voreling_runp2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp2 ();
	QCPP_DONEG();
}
void ad_voreling_runp3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp3 ();
	QCPP_DONEG();
}
void ad_voreling_runp4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp4 ();
	QCPP_DONEG();
}
void ad_voreling_runp5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp5 ();
	QCPP_DONEG();
}
void ad_voreling_runp6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp6 ();
	QCPP_DONEG();
}
void ad_voreling_runp7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp7 ();
	QCPP_DONEG();
}
void ad_voreling_runp8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp8 ();
	QCPP_DONEG();
}
void ad_voreling_runp9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp9 ();
	QCPP_DONEG();
}
void ad_voreling_runp10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp10 ();
	QCPP_DONEG();
}
void ad_voreling_runp11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp11 ();
	QCPP_DONEG();
}
void ad_voreling_runp12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp12 ();
	QCPP_DONEG();
}
void ad_voreling_runp13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp13 ();
	QCPP_DONEG();
}
void ad_voreling_checkpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_checkpause (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_voreling_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run1 ();
	QCPP_DONEG();
}
void ad_voreling_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run2 ();
	QCPP_DONEG();
}
void ad_voreling_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run3 ();
	QCPP_DONEG();
}
void ad_voreling_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run4 ();
	QCPP_DONEG();
}
void ad_voreling_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run5 ();
	QCPP_DONEG();
}
void ad_voreling_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run6 ();
	QCPP_DONEG();
}
void ad_voreling_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run7 ();
	QCPP_DONEG();
}
void ad_voreling_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run8 ();
	QCPP_DONEG();
}
void ad_voreling_slide1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide1 ();
	QCPP_DONEG();
}
void ad_voreling_slide2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide2 ();
	QCPP_DONEG();
}
void ad_voreling_slide3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide3 ();
	QCPP_DONEG();
}
void ad_voreling_slide4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide4 ();
	QCPP_DONEG();
}
void ad_voreling_slide5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide5 ();
	QCPP_DONEG();
}
void ad_voreling_spitacid ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spitacid (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_voreling_spit1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit1 ();
	QCPP_DONEG();
}
void ad_voreling_spit2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit2 ();
	QCPP_DONEG();
}
void ad_voreling_spit3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit3 ();
	QCPP_DONEG();
}
void ad_voreling_spit4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit4 ();
	QCPP_DONEG();
}
void ad_voreling_spit5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit5 ();
	QCPP_DONEG();
}
void ad_voreling_spit6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit6 ();
	QCPP_DONEG();
}
void ad_voreling_spit7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit7 ();
	QCPP_DONEG();
}
void ad_voreling_spit8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit8 ();
	QCPP_DONEG();
}
void ad_voreling_spit9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit9 ();
	QCPP_DONEG();
}
void ad_voreling_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_melee ();
	QCPP_DONEG();
}
void ad_voreling_bite1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite1 ();
	QCPP_DONEG();
}
void ad_voreling_bite2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite2 ();
	QCPP_DONEG();
}
void ad_voreling_bite3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite3 ();
	QCPP_DONEG();
}
void ad_voreling_bite4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite4 ();
	QCPP_DONEG();
}
void ad_voreling_bite5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite5 ();
	QCPP_DONEG();
}
void ad_voreling_bite6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite6 ();
	QCPP_DONEG();
}
void ad_voreling_bite7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite7 ();
	QCPP_DONEG();
}
void ad_Voreling_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_Voreling_JumpTouch ();
	QCPP_DONEG();
}
void ad_voreling_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap1 ();
	QCPP_DONEG();
}
void ad_voreling_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap2 ();
	QCPP_DONEG();
}
void ad_voreling_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap3 ();
	QCPP_DONEG();
}
void ad_voreling_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap4 ();
	QCPP_DONEG();
}
void ad_voreling_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap5 ();
	QCPP_DONEG();
}
void ad_voreling_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap6 ();
	QCPP_DONEG();
}
void ad_voreling_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap7 ();
	QCPP_DONEG();
}
void ad_voreling_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap8 ();
	QCPP_DONEG();
}
void ad_voreling_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap9 ();
	QCPP_DONEG();
}
void ad_voreling_idleup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup1 ();
	QCPP_DONEG();
}
void ad_voreling_idleup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup2 ();
	QCPP_DONEG();
}
void ad_voreling_idleup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup3 ();
	QCPP_DONEG();
}
void ad_voreling_idleup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup4 ();
	QCPP_DONEG();
}
void ad_voreling_idleup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup5 ();
	QCPP_DONEG();
}
void ad_voreling_idleup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup6 ();
	QCPP_DONEG();
}
void ad_voreling_droptouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_droptouch ();
	QCPP_DONEG();
}
void ad_voreling_drop1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop1 ();
	QCPP_DONEG();
}
void ad_voreling_drop2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop2 ();
	QCPP_DONEG();
}
void ad_voreling_drop3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop3 ();
	QCPP_DONEG();
}
void ad_voreling_drop4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop4 ();
	QCPP_DONEG();
}
void ad_voreling_drop5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop5 ();
	QCPP_DONEG();
}
void ad_voreling_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_wakeup ();
	QCPP_DONEG();
}
void ad_voreling_growangle ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_growangle ();
	QCPP_DONEG();
}
void ad_voreling_grow1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow1 ();
	QCPP_DONEG();
}
void ad_voreling_grow2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow2 ();
	QCPP_DONEG();
}
void ad_voreling_grow3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow3 ();
	QCPP_DONEG();
}
void ad_voreling_grow4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow4 ();
	QCPP_DONEG();
}
void ad_voreling_grow5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow5 ();
	QCPP_DONEG();
}
void ad_voreling_grow6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow6 ();
	QCPP_DONEG();
}
void ad_voreling_grow7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow7 ();
	QCPP_DONEG();
}
void ad_voreling_grow8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow8 ();
	QCPP_DONEG();
}
void ad_voreling_grow9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow9 ();
	QCPP_DONEG();
}
void ad_voreling_grow10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow10 ();
	QCPP_DONEG();
}
void ad_voreling_grow ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow ();
	QCPP_DONEG();
}
void ad_voreling_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_pain1 ();
	QCPP_DONEG();
}
void ad_voreling_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_pain2 ();
	QCPP_DONEG();
}
void ad_voreling_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_voreling_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die1 ();
	QCPP_DONEG();
}
void ad_voreling_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die2 ();
	QCPP_DONEG();
}
void ad_voreling_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die3 ();
	QCPP_DONEG();
}
void ad_voreling_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die4 ();
	QCPP_DONEG();
}
void ad_voreling_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die5 ();
	QCPP_DONEG();
}
void ad_voreling_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die6 ();
	QCPP_DONEG();
}
void ad_voreling_dieB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB1 ();
	QCPP_DONEG();
}
void ad_voreling_dieB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB2 ();
	QCPP_DONEG();
}
void ad_voreling_dieB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB3 ();
	QCPP_DONEG();
}
void ad_voreling_dieB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB4 ();
	QCPP_DONEG();
}
void ad_voreling_dieB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB5 ();
	QCPP_DONEG();
}
void ad_voreling_dieB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB6 ();
	QCPP_DONEG();
}
void ad_voreling_dieB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB7 ();
	QCPP_DONEG();
}
void ad_voreling_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die ();
	QCPP_DONEG();
}
void ad_monster_voreling ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_voreling ();
	QCPP_DONEG();
}
void ad_monster_shalrathminion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_shalrathminion ();
	QCPP_DONEG();
}
void ad_setup_voreling ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_voreling ();
	QCPP_DONEG();
}
void ad_minion_voreling ()
{
	float *const qg = qcvm->globals;
	qc::ad_minion_voreling (QV(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
