// ad_mon_wizard.cpp -- the game code of QuakeC's ad/ad_mon_wizard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_wizard.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_wiz_stand1 = 12737;
constexpr int ad_wiz_stand2 = 12738;
constexpr int ad_wiz_stand3 = 12739;
constexpr int ad_wiz_stand4 = 12740;
constexpr int ad_wiz_stand5 = 12741;
constexpr int ad_wiz_stand6 = 12742;
constexpr int ad_wiz_stand7 = 12743;
constexpr int ad_wiz_stand8 = 12744;
constexpr int ad_wiz_walk1 = 12745;
constexpr int ad_wiz_walk2 = 12746;
constexpr int ad_wiz_walk3 = 12747;
constexpr int ad_wiz_walk4 = 12748;
constexpr int ad_wiz_walk5 = 12749;
constexpr int ad_wiz_walk6 = 12750;
constexpr int ad_wiz_walk7 = 12751;
constexpr int ad_wiz_walk8 = 12752;
constexpr int ad_wiz_side1 = 12753;
constexpr int ad_wiz_side2 = 12754;
constexpr int ad_wiz_side3 = 12755;
constexpr int ad_wiz_side4 = 12756;
constexpr int ad_wiz_side5 = 12757;
constexpr int ad_wiz_side6 = 12758;
constexpr int ad_wiz_side7 = 12759;
constexpr int ad_wiz_side8 = 12760;
constexpr int ad_wiz_run1 = 12761;
constexpr int ad_wiz_run2 = 12762;
constexpr int ad_wiz_run3 = 12763;
constexpr int ad_wiz_run4 = 12764;
constexpr int ad_wiz_run5 = 12765;
constexpr int ad_wiz_run6 = 12766;
constexpr int ad_wiz_run7 = 12767;
constexpr int ad_wiz_run8 = 12768;
constexpr int ad_wiz_run9 = 12769;
constexpr int ad_wiz_run10 = 12770;
constexpr int ad_wiz_run11 = 12771;
constexpr int ad_wiz_run12 = 12772;
constexpr int ad_wiz_run13 = 12773;
constexpr int ad_wiz_run14 = 12774;
constexpr int ad_WizardAttackFinished = 12775;
constexpr int ad_Wiz_FastFire = 12776;
constexpr int ad_Wiz_StartFast = 12777;
constexpr int ad_wiz_fast1 = 12778;
constexpr int ad_wiz_fast2 = 12779;
constexpr int ad_wiz_fast3 = 12780;
constexpr int ad_wiz_fast4 = 12781;
constexpr int ad_wiz_fast5 = 12782;
constexpr int ad_wiz_fast6 = 12783;
constexpr int ad_wiz_fast7 = 12784;
constexpr int ad_wiz_fast8 = 12785;
constexpr int ad_wiz_fast9 = 12786;
constexpr int ad_wiz_fast10 = 12787;
constexpr int ad_wiz_wakeup = 12788;
constexpr int ad_wiz_pain1 = 12789;
constexpr int ad_wiz_pain2 = 12790;
constexpr int ad_wiz_pain3 = 12791;
constexpr int ad_wiz_pain4 = 12792;
constexpr int ad_wiz_pain = 12793;
constexpr int ad_wiz_death1 = 12794;
constexpr int ad_wiz_death2 = 12795;
constexpr int ad_wiz_death3 = 12796;
constexpr int ad_wiz_death4 = 12797;
constexpr int ad_wiz_death5 = 12798;
constexpr int ad_wiz_death6 = 12799;
constexpr int ad_wiz_death7 = 12800;
constexpr int ad_wiz_death8 = 12801;
constexpr int ad_wiz_die = 12802;
constexpr int ad_monster_wizard = 12803;
constexpr int ad_monster_nourminion = 12804;
constexpr int ad_setup_wizard = 12805;
constexpr int ad_minion_wizard = 12806;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_wizard.qc:28
void ad_wiz_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_stand1, 2);
	// void() ad_wiz_stand1 =[ $hover1,  ad_wiz_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_wiz_stand2);
	QCPP_CALL(548042, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(548043, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wizard.qc:29
void ad_wiz_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_stand2, 2);
	// void() ad_wiz_stand2 =[ $hover2,  ad_wiz_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_wiz_stand3);
	QCPP_CALL(548046, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wizard.qc:30
void ad_wiz_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_stand3, 2);
	// void() ad_wiz_stand3 =[ $hover3,  ad_wiz_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_wiz_stand4);
	QCPP_CALL(548049, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wizard.qc:31
void ad_wiz_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_stand4, 2);
	// void() ad_wiz_stand4 =[ $hover4,  ad_wiz_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_wiz_stand5);
	QCPP_CALL(548052, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wizard.qc:32
void ad_wiz_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_stand5, 2);
	// void() ad_wiz_stand5 =[ $hover5,  ad_wiz_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_wiz_stand6);
	QCPP_CALL(548055, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wizard.qc:33
void ad_wiz_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_stand6, 2);
	// void() ad_wiz_stand6 =[ $hover6,  ad_wiz_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_wiz_stand7);
	QCPP_CALL(548058, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wizard.qc:34
void ad_wiz_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_stand7, 2);
	// void() ad_wiz_stand7 =[ $hover7,  ad_wiz_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_wiz_stand8);
	QCPP_CALL(548061, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wizard.qc:35
void ad_wiz_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_stand8, 2);
	// void() ad_wiz_stand8 =[ $hover8,  ad_wiz_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_wiz_stand1);
	QCPP_CALL(548064, 0, qct::ad_ai_stand);
}

// ad/ad_mon_wizard.qc:38
void ad_wiz_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_walk1, 2);
	// void() ad_wiz_walk1 =[ $hover1,  ad_wiz_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(8);};
	QCPP_STATE(0.0f, G->ad_wiz_walk2);
	QCPP_CALL(548067, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548069, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wizard.qc:39
void ad_wiz_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_walk2, 3);
	// void() ad_wiz_walk2 =[ $hover2,  ad_wiz_walk3 ] {ad_ai_walk(8);};
	QCPP_STATE(1.0f, G->ad_wiz_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548073, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wizard.qc:40
void ad_wiz_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_walk3, 3);
	// void() ad_wiz_walk3 =[ $hover3,  ad_wiz_walk4 ] {ad_ai_walk(8);};
	QCPP_STATE(2.0f, G->ad_wiz_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548077, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wizard.qc:41
void ad_wiz_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_walk4, 3);
	// void() ad_wiz_walk4 =[ $hover4,  ad_wiz_walk5 ] {ad_ai_walk(8);};
	QCPP_STATE(3.0f, G->ad_wiz_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548081, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wizard.qc:42
void ad_wiz_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_walk5, 3);
	// void() ad_wiz_walk5 =[ $hover5,  ad_wiz_walk6 ] {ad_ai_walk(8);};
	QCPP_STATE(4.0f, G->ad_wiz_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548085, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wizard.qc:43
void ad_wiz_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_walk6, 3);
	// void() ad_wiz_walk6 =[ $hover6,  ad_wiz_walk7 ] {ad_ai_walk(8);};
	QCPP_STATE(5.0f, G->ad_wiz_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548089, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wizard.qc:44
void ad_wiz_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_walk7, 3);
	// void() ad_wiz_walk7 =[ $hover7,  ad_wiz_walk8 ] {ad_ai_walk(8);};
	QCPP_STATE(6.0f, G->ad_wiz_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548093, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wizard.qc:45
void ad_wiz_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_walk8, 3);
	// void() ad_wiz_walk8 =[ $hover8,  ad_wiz_walk1 ] {ad_ai_walk(8);};
	QCPP_STATE(7.0f, G->ad_wiz_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548097, 1, qct::ad_ai_walk);
}

// ad/ad_mon_wizard.qc:48
void ad_wiz_side1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_side1, 2);
	// void() ad_wiz_side1 =[ $hover1,  ad_wiz_side2 ] {ad_monster_idle_sound(); ad_ai_run(8);};
	QCPP_STATE(0.0f, G->ad_wiz_side2);
	QCPP_CALL(548100, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548102, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:49
void ad_wiz_side2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_side2, 3);
	// void() ad_wiz_side2 =[ $hover2,  ad_wiz_side3 ] {ad_ai_run(8);};
	QCPP_STATE(1.0f, G->ad_wiz_side3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548106, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:50
void ad_wiz_side3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_side3, 3);
	// void() ad_wiz_side3 =[ $hover3,  ad_wiz_side4 ] {ad_ai_run(8);};
	QCPP_STATE(2.0f, G->ad_wiz_side4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548110, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:51
void ad_wiz_side4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_side4, 3);
	// void() ad_wiz_side4 =[ $hover4,  ad_wiz_side5 ] {ad_ai_run(8);};
	QCPP_STATE(3.0f, G->ad_wiz_side5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548114, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:52
void ad_wiz_side5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_side5, 3);
	// void() ad_wiz_side5 =[ $hover5,  ad_wiz_side6 ] {ad_ai_run(8);};
	QCPP_STATE(4.0f, G->ad_wiz_side6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548118, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:53
void ad_wiz_side6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_side6, 3);
	// void() ad_wiz_side6 =[ $hover6,  ad_wiz_side7 ] {ad_ai_run(8);};
	QCPP_STATE(5.0f, G->ad_wiz_side7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548122, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:54
void ad_wiz_side7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_side7, 3);
	// void() ad_wiz_side7 =[ $hover7,  ad_wiz_side8 ] {ad_ai_run(8);};
	QCPP_STATE(6.0f, G->ad_wiz_side8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548126, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:55
void ad_wiz_side8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_side8, 3);
	// void() ad_wiz_side8 =[ $hover8,  ad_wiz_side1 ] {ad_ai_run(8);};
	QCPP_STATE(7.0f, G->ad_wiz_side1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548130, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:58
void ad_wiz_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run1, 2);
	// void() ad_wiz_run1 =[ $fly1,  ad_wiz_run2 ] {ad_monster_idle_sound(); ad_ai_run(16);};
	QCPP_STATE(15.0f, G->ad_wiz_run2);
	QCPP_CALL(548133, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548135, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:59
void ad_wiz_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run2, 3);
	// void() ad_wiz_run2 =[ $fly2,  ad_wiz_run3 ] {ad_ai_run(16);};
	QCPP_STATE(16.0f, G->ad_wiz_run3);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548139, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:60
void ad_wiz_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run3, 3);
	// void() ad_wiz_run3 =[ $fly3,  ad_wiz_run4 ] {ad_ai_run(16);};
	QCPP_STATE(17.0f, G->ad_wiz_run4);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548143, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:61
void ad_wiz_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run4, 3);
	// void() ad_wiz_run4 =[ $fly4,  ad_wiz_run5 ] {ad_ai_run(16);};
	QCPP_STATE(18.0f, G->ad_wiz_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548147, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:62
void ad_wiz_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run5, 3);
	// void() ad_wiz_run5 =[ $fly5,  ad_wiz_run6 ] {ad_ai_run(16);};
	QCPP_STATE(19.0f, G->ad_wiz_run6);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548151, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:63
void ad_wiz_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run6, 3);
	// void() ad_wiz_run6 =[ $fly6,  ad_wiz_run7 ] {ad_ai_run(16);};
	QCPP_STATE(20.0f, G->ad_wiz_run7);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548155, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:64
void ad_wiz_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run7, 3);
	// void() ad_wiz_run7 =[ $fly7,  ad_wiz_run8 ] {ad_ai_run(16);};
	QCPP_STATE(21.0f, G->ad_wiz_run8);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548159, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:65
void ad_wiz_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run8, 3);
	// void() ad_wiz_run8 =[ $fly8,  ad_wiz_run9 ] {ad_ai_run(16);};
	QCPP_STATE(22.0f, G->ad_wiz_run9);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548163, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:66
void ad_wiz_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run9, 3);
	// void() ad_wiz_run9 =[ $fly9,  ad_wiz_run10 ] {ad_ai_run(16);};
	QCPP_STATE(23.0f, G->ad_wiz_run10);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548167, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:67
void ad_wiz_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run10, 3);
	// void() ad_wiz_run10 =[ $fly10,  ad_wiz_run11 ] {ad_ai_run(16);};
	QCPP_STATE(24.0f, G->ad_wiz_run11);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548171, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:68
void ad_wiz_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run11, 3);
	// void() ad_wiz_run11 =[ $fly11,  ad_wiz_run12 ] {ad_ai_run(16);};
	QCPP_STATE(25.0f, G->ad_wiz_run12);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548175, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:69
void ad_wiz_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run12, 3);
	// void() ad_wiz_run12 =[ $fly12,  ad_wiz_run13 ] {ad_ai_run(16);};
	QCPP_STATE(26.0f, G->ad_wiz_run13);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548179, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:70
void ad_wiz_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run13, 3);
	// void() ad_wiz_run13 =[ $fly13,  ad_wiz_run14 ] {ad_ai_run(16);};
	QCPP_STATE(27.0f, G->ad_wiz_run14);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548183, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:71
void ad_wiz_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_run14, 3);
	// void() ad_wiz_run14 =[ $fly14,  ad_wiz_run1 ] {ad_ai_run(16);};
	QCPP_STATE(28.0f, G->ad_wiz_run1);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(548187, 1, qct::ad_ai_run);
}

// ad/ad_mon_wizard.qc:77
void ad_WizardAttackFinished ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_WizardAttackFinished, 2);
	const Ent self = game::self ();
	// ad_SUB_AttackFinished(2);
	qc::ad_SUB_AttackFinished(2.0f);
	// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	if ((G->ad_enemy_range >= G->VR_ATT_DAGGER_) || (!G->ad_enemy_vis))
	{
		// self.ad_attack_state = ad_AS_STRAIGHT;
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// self.think = ad_wiz_run1;
		self.set (&qfields::think, G->ad_wiz_run1);
		// };
		return;
	}
	// self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// self.think = ad_wiz_side1;
	self.set (&qfields::think, G->ad_wiz_side1);
	// };
}

// ad/ad_mon_wizard.qc:94
void ad_Wiz_FastFire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Wiz_FastFire, 3);
	float t0;
	int ad_twizard, ad_tmissile;
	glm::vec3 ad_vec, ad_dst;
	// if (VR_AimCone_Wait(ad_Wiz_FastFire, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_Wiz_FastFire.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (self.owner.health > 0) {
	if (E(E(G->self)->owner)->health > 0.0f)
	{
		// ad_tmissile = self;
		ad_tmissile = G->self.ofs ();
		// ad_twizard = self.owner;
		ad_twizard = E(G->self)->owner.ofs ();
		// self = ad_twizard;
		G->self = Ent (ad_twizard);
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
		game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
		// makevectors (ad_SUB_angEnemyTarget());
		QBUILTIN(qb::makevectors, qc::ad_SUB_angEnemyTarget());
		// ad_dst = ad_SUB_orgEnemyTarget() - 13 * ad_tmissile.movedir;
		QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
		ad_dst = QV(OFS_RETURN) - (13.0f * E(ad_tmissile)->movedir);
		// ad_vec = normalize(ad_dst - ad_tmissile.origin);
		ad_vec = qbi::normalize(ad_dst - E(ad_tmissile)->origin);
		// self.ad_attack_speed = ad_SPEED_WIZSPIKE + (ad_skill * ad_SPEED_WIZSKILL);
		game::self ().set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
		// sound (self, ad_CHAN_WEAPON, "wizard/wattack.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(53532, "wizard/wattack.wav"), 1.0f, G->TRUE_);
		// ad_launch_projectile (ad_tmissile.origin, ad_vec, ad_CT_PROJ_WIZ, self.ad_attack_speed);
		qc::ad_launch_projectile(E(ad_tmissile)->origin, ad_vec, G->ad_CT_PROJ_WIZ, E(G->self)->ad_attack_speed);
		// self = ad_tmissile;
		G->self = Ent (ad_tmissile);
	}
	// remove (self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// ad/ad_mon_wizard.qc:134
void ad_Wiz_StartFast ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Wiz_StartFast, 6);
	const Ent self = game::self ();
	int ad_missile;
	glm::vec3 v0;
	// sound (self, ad_CHAN_WEAPON, "wizard/wattack.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(53532, "wizard/wattack.wav"), 1.0f, G->TRUE_);
	// self.v_angle = self.angles;
	self.set (&qfields::v_angle, self->angles);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_missile = spawn ();
	ad_missile = QBUILTINI(qb::spawn);
	// ad_missile.owner = self;
	Ent (ad_missile).set (&qfields::owner, G->self);
	// ad_missile.nextthink = time + 0.6;
	Ent (ad_missile).set (&qfields::nextthink, G->time + 0.600000024f);
	// setsize (ad_missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, ad_missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin (ad_missile, self.origin + self.ad_attack_offset + v_forward*14 + v_right*14);
	v0 = self->origin + self->ad_attack_offset;
	v0 = v0 + (G->v_forward * 14.0f);
	QBUILTIN(qb::setorigin, ad_missile, v0 + (G->v_right * 14.0f));
	// ad_missile.enemy = ad_SUB_entEnemyTarget();
	I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
	Ent (ad_missile).set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// ad_missile.nextthink = time + 0.8;
	Ent (ad_missile).set (&qfields::nextthink, G->time + 0.800000012f);
	// ad_missile.think = ad_Wiz_FastFire;
	Ent (ad_missile).set (&qfields::think, G->ad_Wiz_FastFire);
	// ad_missile.movedir = v_right;
	Ent (ad_missile).set (&qfields::movedir, G->v_right);
	// ad_missile = spawn ();
	ad_missile = QBUILTINI(qb::spawn);
	// ad_missile.owner = self;
	Ent (ad_missile).set (&qfields::owner, G->self);
	// ad_missile.nextthink = time + 1;
	Ent (ad_missile).set (&qfields::nextthink, G->time + 1.0f);
	// setsize (ad_missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, ad_missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin (ad_missile, self.origin + self.ad_attack_offset + v_forward*14 + v_right* -14);
	v0 = self->origin + self->ad_attack_offset;
	v0 = v0 + (G->v_forward * 14.0f);
	QBUILTIN(qb::setorigin, ad_missile, v0 + (G->v_right * -14.0f));
	// ad_missile.enemy = ad_SUB_entEnemyTarget();
	I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
	Ent (ad_missile).set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// ad_missile.nextthink = time + 0.3;
	Ent (ad_missile).set (&qfields::nextthink, G->time + 0.300000012f);
	// ad_missile.think = ad_Wiz_FastFire;
	Ent (ad_missile).set (&qfields::think, G->ad_Wiz_FastFire);
	// ad_missile.movedir = ad_VEC_ORIGIN - v_right;
	Ent (ad_missile).set (&qfields::movedir, G->VEC_ORIGIN_ - G->v_right);
	// };
}

// ad/ad_mon_wizard.qc:163
void ad_wiz_fast1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast1, 2);
	// void() ad_wiz_fast1  =[ $magatt1, ad_wiz_fast2 ] {ad_ai_face();ad_Wiz_StartFast();};
	QCPP_STATE(29.0f, G->ad_wiz_fast2);
	QCPP_CALL(548328, 0, qct::ad_ai_face);
	QCPP_CALL(548329, 0, qct::ad_Wiz_StartFast);
}

// ad/ad_mon_wizard.qc:164
void ad_wiz_fast2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast2, 2);
	// void() ad_wiz_fast2  =[ $magatt2, ad_wiz_fast3 ] {ad_ai_face();};
	QCPP_STATE(30.0f, G->ad_wiz_fast3);
	QCPP_CALL(548332, 0, qct::ad_ai_face);
}

// ad/ad_mon_wizard.qc:165
void ad_wiz_fast3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast3, 2);
	// void() ad_wiz_fast3  =[ $magatt3, ad_wiz_fast4 ] {ad_ai_face();};
	QCPP_STATE(31.0f, G->ad_wiz_fast4);
	QCPP_CALL(548335, 0, qct::ad_ai_face);
}

// ad/ad_mon_wizard.qc:166
void ad_wiz_fast4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast4, 2);
	// void() ad_wiz_fast4  =[ $magatt4, ad_wiz_fast5 ] {ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_wiz_fast5);
	QCPP_CALL(548338, 0, qct::ad_ai_face);
}

// ad/ad_mon_wizard.qc:167
void ad_wiz_fast5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast5, 2);
	// void() ad_wiz_fast5  =[ $magatt5, ad_wiz_fast6 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_wiz_fast6);
	QCPP_CALL(548341, 0, qct::ad_ai_face);
}

// ad/ad_mon_wizard.qc:168
void ad_wiz_fast6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast6, 2);
	// void() ad_wiz_fast6  =[ $magatt6, ad_wiz_fast7 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_wiz_fast7);
	QCPP_CALL(548344, 0, qct::ad_ai_face);
}

// ad/ad_mon_wizard.qc:169
void ad_wiz_fast7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast7, 2);
	// void() ad_wiz_fast7  =[ $magatt5, ad_wiz_fast8 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_wiz_fast8);
	QCPP_CALL(548347, 0, qct::ad_ai_face);
}

// ad/ad_mon_wizard.qc:170
void ad_wiz_fast8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast8, 2);
	// void() ad_wiz_fast8  =[ $magatt4, ad_wiz_fast9 ] {ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_wiz_fast9);
	QCPP_CALL(548350, 0, qct::ad_ai_face);
}

// ad/ad_mon_wizard.qc:171
void ad_wiz_fast9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast9, 2);
	// void() ad_wiz_fast9  =[ $magatt3, ad_wiz_fast10] {ad_ai_face();};
	QCPP_STATE(31.0f, G->ad_wiz_fast10);
	QCPP_CALL(548353, 0, qct::ad_ai_face);
}

// ad/ad_mon_wizard.qc:172
void ad_wiz_fast10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_fast10, 2);
	// void() ad_wiz_fast10 =[ $magatt2, ad_wiz_run1  ] {ad_WizardAttackFinished (); ad_ai_face();};
	QCPP_STATE(30.0f, G->ad_wiz_run1);
	QCPP_CALL(548356, 0, qct::ad_WizardAttackFinished);
	QCPP_CALL(548357, 0, qct::ad_ai_face);
}

// ad/ad_mon_wizard.qc:175
void ad_wiz_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_wakeup, 3);
	const Ent self = game::self ();
	// void() ad_wiz_wakeup =[ $hover1, ad_wiz_run1 ] {
	QCPP_STATE(0.0f, G->ad_wiz_run1);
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
	// ad_monster_sightsound();
	qc::ad_monster_sightsound();
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_wiz_stand1;
	self.set (&qfields::ad_th_stand, G->ad_wiz_stand1);
	// self.ad_th_walk = ad_wiz_walk1;
	self.set (&qfields::ad_th_walk, G->ad_wiz_walk1);
	// self.ad_th_run = ad_wiz_run1;
	self.set (&qfields::ad_th_run, G->ad_wiz_run1);
	// self.ad_th_missile = ad_wiz_fast1;
	self.set (&qfields::ad_th_missile, G->ad_wiz_fast1);
	// self.ad_th_slide = ad_wiz_side1;
	self.set (&qfields::ad_th_slide, G->ad_wiz_side1);
	// };
}

// ad/ad_mon_wizard.qc:196
void ad_wiz_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_pain1, 2);
	// void() ad_wiz_pain1 =[ $pain1, ad_wiz_pain2] {};
	QCPP_STATE(42.0f, G->ad_wiz_pain2);
}

// ad/ad_mon_wizard.qc:197
void ad_wiz_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_pain2, 2);
	// void() ad_wiz_pain2 =[ $pain2, ad_wiz_pain3] {};
	QCPP_STATE(43.0f, G->ad_wiz_pain3);
}

// ad/ad_mon_wizard.qc:198
void ad_wiz_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_pain3, 2);
	// void() ad_wiz_pain3 =[ $pain3, ad_wiz_pain4] {};
	QCPP_STATE(44.0f, G->ad_wiz_pain4);
}

// ad/ad_mon_wizard.qc:199
void ad_wiz_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_pain4, 2);
	// void() ad_wiz_pain4 =[ $pain4, ad_wiz_run1 ] {};
	QCPP_STATE(45.0f, G->ad_wiz_run1);
}

// ad/ad_mon_wizard.qc:203
void ad_wiz_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_pain, 3);
	const Ent self = game::self ();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_wiz_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_wiz_pain1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.4;
			self.set (&qfields::ad_pain_finished, G->time + 0.400000006f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_wiz_pain1 ();
			qc::ad_wiz_pain1();
		}
		// };
	}
}

// ad/ad_mon_wizard.qc:221
void ad_wiz_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_death1, 2);
	// void() ad_wiz_death1 =[ $death1, ad_wiz_death2 ] {};
	QCPP_STATE(46.0f, G->ad_wiz_death2);
}

// ad/ad_mon_wizard.qc:222
void ad_wiz_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_death2, 2);
	// void() ad_wiz_death2 =[ $death2, ad_wiz_death3 ] {ad_monster_check_gib();};
	QCPP_STATE(47.0f, G->ad_wiz_death3);
	QCPP_CALL(548423, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_wizard.qc:223
void ad_wiz_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_death3, 2);
	// void() ad_wiz_death3 =[ $death3, ad_wiz_death4 ] {ad_monster_check_gib();
	QCPP_STATE(48.0f, G->ad_wiz_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_wizard.qc:225
void ad_wiz_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_death4, 2);
	// void() ad_wiz_death4 =[ $death4, ad_wiz_death5 ] {};
	QCPP_STATE(49.0f, G->ad_wiz_death5);
}

// ad/ad_mon_wizard.qc:226
void ad_wiz_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_death5, 2);
	// void() ad_wiz_death5 =[ $death5, ad_wiz_death6 ] {};
	QCPP_STATE(50.0f, G->ad_wiz_death6);
}

// ad/ad_mon_wizard.qc:227
void ad_wiz_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_death6, 2);
	// void() ad_wiz_death6 =[ $death6, ad_wiz_death7 ] {};
	QCPP_STATE(51.0f, G->ad_wiz_death7);
}

// ad/ad_mon_wizard.qc:228
void ad_wiz_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_death7, 2);
	// void() ad_wiz_death7 =[ $death7, ad_wiz_death8 ] {ad_monster_death_postcheck();};
	QCPP_STATE(52.0f, G->ad_wiz_death8);
	QCPP_CALL(548437, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_wizard.qc:229
void ad_wiz_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_death8, 2);
	// void() ad_wiz_death8 =[ $death8, ad_wiz_death8 ] {ad_monster_deadbody_check();};
	QCPP_STATE(53.0f, G->ad_wiz_death8);
	QCPP_CALL(548440, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_wizard.qc:233
void ad_wiz_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_die, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_death_sound.bits ()), 1.0f, G->TRUE_);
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
		game::self ().set (&qfields::flags, t0);
		// ad_wiz_death1 ();
		qc::ad_wiz_death1();
	}
	// };
}

// ad/ad_mon_wizard.qc:252
void ad_monster_wizard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_wizard, 1);
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_wizard.mdl";
	game::self ().set (&qfields::mdl, game::Str (QSTR(68578, "progs/mon_wizard.mdl")));
	// self.ad_headmdl = "progs/h_wizard.mdl";
	game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(53717, "progs/h_wizard.mdl")));
	// self.ad_gib1mdl = "progs/gib_wzarm1.mdl"; // Left arm/stump
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(68852, "progs/gib_wzarm1.mdl")));
	// self.ad_gib2mdl = "progs/gib_wzarm2.mdl"; // Right arm/stump
	game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(68853, "progs/gib_wzarm2.mdl")));
	// self.ad_gib3mdl = "progs/gib_wztail.mdl"; // Tail section
	game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(68854, "progs/gib_wztail.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_WIZ);  // Originally progs/w_spike.mdl
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WIZ);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib3mdl.bits ());
	// self.ad_idle_sound = "wizard/widle1.wav";
	game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(55612, "wizard/widle1.wav")));
	// self.ad_idle_sound2 = "wizard/widle2.wav";
	game::self ().set (&qfields::ad_idle_sound2, game::Str (QSTR(55613, "wizard/widle2.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound2.bits ());
	// precache_sound ("wizard/hit.wav");  // used by c code
	QBUILTIN(qb::precache_sound, QSTR(55610, "wizard/hit.wav"));
	// precache_sound ("wizard/wattack.wav");
	QBUILTIN(qb::precache_sound, QSTR(53532, "wizard/wattack.wav"));
	// self.ad_pain_sound = "wizard/wpain.wav";
	game::self ().set (&qfields::ad_pain_sound, game::Str (QSTR(55614, "wizard/wpain.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_pain_sound.bits ());
	// self.ad_death_sound = "wizard/wdeath.wav";
	game::self ().set (&qfields::ad_death_sound, game::Str (QSTR(55611, "wizard/wdeath.wav")));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_death_sound.bits ());
	// self.ad_sight_sound = "wizard/wsight.wav";
	game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(53634, "wizard/wsight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound.bits ());
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.ad_exactskin = 1;    // Greener version
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = 1;
		game::self ().set (&qfields::ad_gib3skin, 1.0f);
		game::self ().set (&qfields::ad_gib2skin, 1.0f);
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
	}
	// if (self.ad_classtype != ad_CT_CACHEWIZARD) ad_setup_wizard();
	if (E(G->self)->ad_classtype != G->ad_CT_CACHEWIZARD)
	{
		qc::ad_setup_wizard();
	}
	// };
}

// ad/ad_mon_wizard.qc:301
void ad_monster_nourminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_nourminion, 5);
	// self.ad_classtype = ad_CT_CACHEWIZARD;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_CACHEWIZARD);
	// self.ad_poisonous = ad_TRUE; // Cache poison stuff (just in case)
	game::self ().set (&qfields::ad_poisonous, G->TRUE_);
	// ad_monster_wizard();
	qc::ad_monster_wizard();
	// };
}

// ad/ad_mon_wizard.qc:309
void ad_setup_wizard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_wizard, 7);
	const Ent self = game::self ();
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = ad_HP_MONWIZARD;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, G->VR_TD_FROM_);
	}
	// self.ad_gibhealth = -30;
	self.set (&qfields::ad_gibhealth, -30.0f);
	// self.ad_gibbed = ad_FALSE;    // Not falling apart
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 70;    // high pain threshold
	self.set (&qfields::ad_pain_flinch, 70.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Has long pain animation for Shadow Axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_steptype = ad_FS_FLYING;   // Wandering around!
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	}
	// self.ad_enemymaxdist = ad_TRUE;   // Really high distance checks
	self.set (&qfields::ad_enemymaxdist, G->TRUE_);
	// self.ad_attack_offset = '0 0 30';  // Acid spit start location
	self.set (&qfields::ad_attack_offset, glm::vec3(0.0f, 0.0f, 30.0f));
	// self.ad_deathstring = " was wrecked by a Wizard\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(68855, " was wrecked by a Wizard\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_WizardCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_WizardCheckAttack);
	// self.ad_th_pain = ad_wiz_pain;
	self.set (&qfields::ad_th_pain, G->ad_wiz_pain);
	// self.ad_th_die = ad_wiz_die;
	self.set (&qfields::ad_th_die, G->ad_wiz_die);
	// if (self.ad_classtype == ad_CT_MINIONWIZARD) {
	if (self->ad_classtype == G->ad_CT_MINIONWIZARD)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_wiz_wakeup;
		self.set (&qfields::ad_th_run, G->ad_wiz_wakeup);
		self.set (&qfields::ad_th_walk, G->ad_wiz_wakeup);
		self.set (&qfields::ad_th_stand, G->ad_wiz_wakeup);
		// self.ad_th_missile = self.ad_th_slide = ad_wiz_wakeup;
		self.set (&qfields::ad_th_slide, G->ad_wiz_wakeup);
		self.set (&qfields::ad_th_missile, G->ad_wiz_wakeup);
		// else {
		// self.ad_th_stand = ad_wiz_stand1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_wiz_stand1);
		// self.ad_th_walk = ad_wiz_walk1;
		self.set (&qfields::ad_th_walk, G->ad_wiz_walk1);
		// self.ad_th_run = ad_wiz_run1;
		self.set (&qfields::ad_th_run, G->ad_wiz_run1);
		// self.ad_th_missile = ad_wiz_fast1;
		self.set (&qfields::ad_th_missile, G->ad_wiz_fast1);
		// self.ad_th_slide = ad_wiz_side1;
		self.set (&qfields::ad_th_slide, G->ad_wiz_side1);
		// if (!self.ad_classtype) self.ad_classtype = ad_CT_MONWIZARD;
	}
	if (!QI(self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONWIZARD);
	}
	// if (!self.ad_classgroup) self.ad_classgroup = ad_CG_WIZARD;
	if (!QI(self->ad_classgroup))
	{
		self.set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	}
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_wizard.qc:359
void ad_minion_wizard (glm::vec3 ad_minion_org, int ad_minion_targ, float ad_minion_sflag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_wizard, 2);
	const Ent self = game::self ();
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent(ad_minion_org) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_update_minioncount(self, 1);   // Update spawn counters
	qc::ad_update_minioncount(G->self.ofs (), 1.0f);
	// ad_minion = spawn();
	ad_minion = QBUILTINI(qb::spawn);
	// ad_minion.classname = "monster_wizard"; // For function searching
	Ent (ad_minion).set (&qfields::classname, game::Str (QSTR(53633, "monster_wizard")));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self;     // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, G->self);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONWIZARD;  // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONWIZARD);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, Ent (ad_minion_targ));
	// ad_minion.spawnflags = ad_minion_sflag;  // Spawnflags
	Ent (ad_minion).set (&qfields::spawnflags, ad_minion_sflag);
	// ad_minion.ad_classgroup = ad_CG_WIZARD;   // Don't turn on master
	Ent (ad_minion).set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, G->TRUE_);
	// if (ad_gibpoison && self.ad_poisonous == ad_TRUE) {
	t0 = G->ad_gibpoison != 0.0f;
	if (QI(t0))
	{
		t0 = self->ad_poisonous == G->TRUE_;
	}
	if (G->ad_gibpoison && t0)
	{
		// ad_minion.ad_poisonous = self.ad_poisonous; // carry over from host spawner
		Ent (ad_minion).set (&qfields::ad_poisonous, self->ad_poisonous);
		// ad_minion.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		Ent (ad_minion).set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// ad_minion.mdl = "progs/mon_wizard.mdl";
	Ent (ad_minion).set (&qfields::mdl, game::Str (QSTR(68578, "progs/mon_wizard.mdl")));
	// ad_minion.ad_headmdl = "progs/h_wizard.mdl";
	Ent (ad_minion).set (&qfields::ad_headmdl, game::Str (QSTR(53717, "progs/h_wizard.mdl")));
	// ad_minion.ad_gib1mdl = "progs/gib_wzarm1.mdl"; // Left arm/stump
	Ent (ad_minion).set (&qfields::ad_gib1mdl, game::Str (QSTR(68852, "progs/gib_wzarm1.mdl")));
	// ad_minion.ad_gib2mdl = "progs/gib_wzarm2.mdl"; // Right arm/stump
	Ent (ad_minion).set (&qfields::ad_gib2mdl, game::Str (QSTR(68853, "progs/gib_wzarm2.mdl")));
	// ad_minion.ad_gib3mdl = "progs/gib_wztail.mdl"; // Tail section
	Ent (ad_minion).set (&qfields::ad_gib3mdl, game::Str (QSTR(68854, "progs/gib_wztail.mdl")));
	// ad_minion.ad_idle_sound = "wizard/widle1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound, game::Str (QSTR(55612, "wizard/widle1.wav")));
	// ad_minion.ad_idle_sound2 = "wizard/widle2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound2, game::Str (QSTR(55613, "wizard/widle2.wav")));
	// ad_minion.ad_sight_sound = "wizard/wsight.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, game::Str (QSTR(53634, "wizard/wsight.wav")));
	// ad_minion.ad_pain_sound = "wizard/wpain.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, game::Str (QSTR(55614, "wizard/wpain.wav")));
	// ad_minion.ad_death_sound = "wizard/wdeath.wav";
	Ent (ad_minion).set (&qfields::ad_death_sound, game::Str (QSTR(55611, "wizard/wdeath.wav")));
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_wizard;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_wizard);
	// };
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
