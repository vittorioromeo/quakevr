// ad_mon_bossidshub.cpp -- the game code of QuakeC's ad/ad_mon_bossidshub.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossidshub.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int view_ofs = 62;
constexpr int view_ofs_y = 63;
constexpr int view_ofs_z = 64;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_idshub_idle1 = 18648;
constexpr int ad_idshub_idle2 = 18649;
constexpr int ad_idshub_idle3 = 18650;
constexpr int ad_idshub_idle4 = 18651;
constexpr int ad_idshub_idle5 = 18652;
constexpr int ad_idshub_idle6 = 18653;
constexpr int ad_idshub_idle7 = 18654;
constexpr int ad_idshub_idle8 = 18655;
constexpr int ad_idshub_idle9 = 18656;
constexpr int ad_idshub_idle10 = 18657;
constexpr int ad_idshub_idle11 = 18658;
constexpr int ad_idshub_idle12 = 18659;
constexpr int ad_idshub_idle13 = 18660;
constexpr int ad_idshub_idle14 = 18661;
constexpr int ad_idshub_idle15 = 18662;
constexpr int ad_idshub_idle16 = 18663;
constexpr int ad_idshub_idle17 = 18664;
constexpr int ad_idshub_idle18 = 18665;
constexpr int ad_idshub_idle19 = 18666;
constexpr int ad_idshub_idle20 = 18667;
constexpr int ad_idshub_idle21 = 18668;
constexpr int ad_idshub_idle22 = 18669;
constexpr int ad_idshub_idle23 = 18670;
constexpr int ad_idshub_idle24 = 18671;
constexpr int ad_idshub_idle25 = 18672;
constexpr int ad_idshub_idle26 = 18673;
constexpr int ad_idshub_idle27 = 18674;
constexpr int ad_idshub_idle28 = 18675;
constexpr int ad_idshub_idle29 = 18676;
constexpr int ad_idshub_idle30 = 18677;
constexpr int ad_idshub_idle31 = 18678;
constexpr int ad_idshub_idle32 = 18679;
constexpr int ad_idshub_idle33 = 18680;
constexpr int ad_idshub_idle34 = 18681;
constexpr int ad_idshub_idle35 = 18682;
constexpr int ad_idshub_idle36 = 18683;
constexpr int ad_idshub_idle37 = 18684;
constexpr int ad_idshub_idle38 = 18685;
constexpr int ad_idshub_idle39 = 18686;
constexpr int ad_idshub_idle40 = 18687;
constexpr int ad_idshub_idle41 = 18688;
constexpr int ad_idshub_idle42 = 18689;
constexpr int ad_idshub_idle43 = 18690;
constexpr int ad_idshub_idle44 = 18691;
constexpr int ad_idshub_idle45 = 18692;
constexpr int ad_idshub_idle46 = 18693;
constexpr int ad_idshub_pain1 = 18694;
constexpr int ad_idshub_pain2 = 18695;
constexpr int ad_idshub_pain3 = 18696;
constexpr int ad_idshub_pain4 = 18697;
constexpr int ad_idshub_pain5 = 18698;
constexpr int ad_idshub_pain6 = 18699;
constexpr int ad_idshub_pain7 = 18700;
constexpr int ad_idshub_pain8 = 18701;
constexpr int ad_idshub_pain9 = 18702;
constexpr int ad_idshub_pain10 = 18703;
constexpr int ad_idshub_pain11 = 18704;
constexpr int ad_idshub_pain12 = 18705;
constexpr int ad_idshub_pain13 = 18706;
constexpr int ad_idshub_pain14 = 18707;
constexpr int ad_idshub_pain15 = 18708;
constexpr int ad_idshub_pain16 = 18709;
constexpr int ad_idshub_pain17 = 18710;
constexpr int ad_idshub_pain18 = 18711;
constexpr int ad_idshub_pain19 = 18712;
constexpr int ad_idshub_pain20 = 18713;
constexpr int ad_finale_1 = 18714;
constexpr int ad_finale_2 = 18715;
constexpr int ad_finale_3 = 18716;
constexpr int ad_finale_4 = 18717;
constexpr int ad_idshub_pain = 18718;
constexpr int ad_idshub_die = 18719;
constexpr int ad_monster_oldone = 18720;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm abcdefghijklmlkjihgfedcb {62009}; // "abcdefghijklmlkjihgfedcb"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm became_one_with_shub_niggurath_nl {56661}; // " became one with Shub-Niggurath\n"
constexpr game::StrImm boss2_death_wav {62008}; // "boss2/death.wav"
constexpr game::StrImm boss2_funk_crush_wav {70013}; // "boss2/funk_crush.wav"
constexpr game::StrImm boss2_idle_wav {62021}; // "boss2/idle.wav"
constexpr game::StrImm boss2_pop2_wav {62010}; // "boss2/pop2.wav"
constexpr game::StrImm boss2_sight_wav {53662}; // "boss2/sight.wav"
constexpr game::StrImm c {55409}; // "c"
constexpr game::StrImm cannot_find_info_intermission {70000}; // "Cannot find info_intermission"
constexpr game::StrImm cannot_find_teleporttrain {70001}; // "Cannot find teleporttrain"
constexpr game::StrImm congratulations_and_well_done_you_have {
    70005}; // "Congratulations and well done! You have\nbeaten the hideo..."
constexpr game::StrImm congratulations_and_well_done_you_have_2 {
    70012}; // "Congratulations and well done! You have\nbeaten the hideo..."
constexpr game::StrImm e {55411}; // "e"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g {55413}; // "g"
constexpr game::StrImm i {55415}; // "i"
constexpr game::StrImm info_intermission {56502}; // "info_intermission"
constexpr game::StrImm k {55417}; // "k"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_teleporttrain {62003}; // "misc_teleporttrain"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_oldone_mdl {62020}; // "progs/oldone.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossidshub.qc:25
void ad_idshub_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle1);
	// void() ad_idshub_idle1 =[ $idle1, ad_idshub_idle2 ] {};
	game::self ().state (0.0f, G->ad_idshub_idle2);
}

// ad/ad_mon_bossidshub.qc:26
void ad_idshub_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle2);
	// void() ad_idshub_idle2 =[ $idle2, ad_idshub_idle3 ] {};
	game::self ().state (1.0f, G->ad_idshub_idle3);
}

// ad/ad_mon_bossidshub.qc:27
void ad_idshub_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle3);
	// void() ad_idshub_idle3 =[ $idle3, ad_idshub_idle4 ] {};
	game::self ().state (2.0f, G->ad_idshub_idle4);
}

// ad/ad_mon_bossidshub.qc:28
void ad_idshub_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle4);
	// void() ad_idshub_idle4 =[ $idle4, ad_idshub_idle5 ] {};
	game::self ().state (3.0f, G->ad_idshub_idle5);
}

// ad/ad_mon_bossidshub.qc:29
void ad_idshub_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle5);
	// void() ad_idshub_idle5 =[ $idle5, ad_idshub_idle6 ] {};
	game::self ().state (4.0f, G->ad_idshub_idle6);
}

// ad/ad_mon_bossidshub.qc:30
void ad_idshub_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle6);
	// void() ad_idshub_idle6 =[ $idle6, ad_idshub_idle7 ] {};
	game::self ().state (5.0f, G->ad_idshub_idle7);
}

// ad/ad_mon_bossidshub.qc:31
void ad_idshub_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle7);
	// void() ad_idshub_idle7 =[ $idle7, ad_idshub_idle8 ] {};
	game::self ().state (6.0f, G->ad_idshub_idle8);
}

// ad/ad_mon_bossidshub.qc:32
void ad_idshub_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle8);
	// void() ad_idshub_idle8 =[ $idle8, ad_idshub_idle9 ] {};
	game::self ().state (7.0f, G->ad_idshub_idle9);
}

// ad/ad_mon_bossidshub.qc:33
void ad_idshub_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle9);
	// void() ad_idshub_idle9 =[ $idle9, ad_idshub_idle10 ] {};
	game::self ().state (8.0f, G->ad_idshub_idle10);
}

// ad/ad_mon_bossidshub.qc:34
void ad_idshub_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle10);
	// void() ad_idshub_idle10 =[ $idle10, ad_idshub_idle11 ] {};
	game::self ().state (9.0f, G->ad_idshub_idle11);
}

// ad/ad_mon_bossidshub.qc:35
void ad_idshub_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle11);
	// void() ad_idshub_idle11 =[ $idle11, ad_idshub_idle12 ] {};
	game::self ().state (10.0f, G->ad_idshub_idle12);
}

// ad/ad_mon_bossidshub.qc:36
void ad_idshub_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle12);
	// void() ad_idshub_idle12 =[ $idle12, ad_idshub_idle13 ] {};
	game::self ().state (11.0f, G->ad_idshub_idle13);
}

// ad/ad_mon_bossidshub.qc:37
void ad_idshub_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle13);
	// void() ad_idshub_idle13 =[ $idle13, ad_idshub_idle14 ] {};
	game::self ().state (12.0f, G->ad_idshub_idle14);
}

// ad/ad_mon_bossidshub.qc:38
void ad_idshub_idle14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle14);
	// void() ad_idshub_idle14 =[ $idle14, ad_idshub_idle15 ] {};
	game::self ().state (13.0f, G->ad_idshub_idle15);
}

// ad/ad_mon_bossidshub.qc:39
void ad_idshub_idle15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle15);
	// void() ad_idshub_idle15 =[ $idle15, ad_idshub_idle16 ] {};
	game::self ().state (14.0f, G->ad_idshub_idle16);
}

// ad/ad_mon_bossidshub.qc:40
void ad_idshub_idle16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle16);
	// void() ad_idshub_idle16 =[ $idle16, ad_idshub_idle17 ] {};
	game::self ().state (15.0f, G->ad_idshub_idle17);
}

// ad/ad_mon_bossidshub.qc:41
void ad_idshub_idle17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle17);
	// void() ad_idshub_idle17 =[ $idle17, ad_idshub_idle18 ] {};
	game::self ().state (16.0f, G->ad_idshub_idle18);
}

// ad/ad_mon_bossidshub.qc:42
void ad_idshub_idle18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle18);
	// void() ad_idshub_idle18 =[ $idle18, ad_idshub_idle19 ] {};
	game::self ().state (17.0f, G->ad_idshub_idle19);
}

// ad/ad_mon_bossidshub.qc:43
void ad_idshub_idle19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle19);
	// void() ad_idshub_idle19 =[ $idle19, ad_idshub_idle20 ] {};
	game::self ().state (18.0f, G->ad_idshub_idle20);
}

// ad/ad_mon_bossidshub.qc:44
void ad_idshub_idle20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle20);
	// void() ad_idshub_idle20 =[ $idle20, ad_idshub_idle21 ] {};
	game::self ().state (19.0f, G->ad_idshub_idle21);
}

// ad/ad_mon_bossidshub.qc:45
void ad_idshub_idle21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle21);
	// void() ad_idshub_idle21 =[ $idle21, ad_idshub_idle22 ] {};
	game::self ().state (20.0f, G->ad_idshub_idle22);
}

// ad/ad_mon_bossidshub.qc:46
void ad_idshub_idle22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle22);
	// void() ad_idshub_idle22 =[ $idle22, ad_idshub_idle23 ] {};
	game::self ().state (21.0f, G->ad_idshub_idle23);
}

// ad/ad_mon_bossidshub.qc:47
void ad_idshub_idle23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle23);
	// void() ad_idshub_idle23 =[ $idle23, ad_idshub_idle24 ] {};
	game::self ().state (22.0f, G->ad_idshub_idle24);
}

// ad/ad_mon_bossidshub.qc:48
void ad_idshub_idle24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle24);
	// void() ad_idshub_idle24 =[ $idle24, ad_idshub_idle25 ] {};
	game::self ().state (23.0f, G->ad_idshub_idle25);
}

// ad/ad_mon_bossidshub.qc:49
void ad_idshub_idle25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle25);
	// void() ad_idshub_idle25 =[ $idle25, ad_idshub_idle26 ] {};
	game::self ().state (24.0f, G->ad_idshub_idle26);
}

// ad/ad_mon_bossidshub.qc:50
void ad_idshub_idle26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle26);
	// void() ad_idshub_idle26 =[ $idle26, ad_idshub_idle27 ] {};
	game::self ().state (25.0f, G->ad_idshub_idle27);
}

// ad/ad_mon_bossidshub.qc:51
void ad_idshub_idle27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle27);
	// void() ad_idshub_idle27 =[ $idle27, ad_idshub_idle28 ] {};
	game::self ().state (26.0f, G->ad_idshub_idle28);
}

// ad/ad_mon_bossidshub.qc:52
void ad_idshub_idle28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle28);
	// void() ad_idshub_idle28 =[ $idle28, ad_idshub_idle29 ] {};
	game::self ().state (27.0f, G->ad_idshub_idle29);
}

// ad/ad_mon_bossidshub.qc:53
void ad_idshub_idle29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle29);
	// void() ad_idshub_idle29 =[ $idle29, ad_idshub_idle30 ] {};
	game::self ().state (28.0f, G->ad_idshub_idle30);
}

// ad/ad_mon_bossidshub.qc:54
void ad_idshub_idle30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle30);
	// void() ad_idshub_idle30 =[ $idle30, ad_idshub_idle31 ] {};
	game::self ().state (29.0f, G->ad_idshub_idle31);
}

// ad/ad_mon_bossidshub.qc:55
void ad_idshub_idle31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle31);
	// void() ad_idshub_idle31 =[ $idle31, ad_idshub_idle32 ] {};
	game::self ().state (30.0f, G->ad_idshub_idle32);
}

// ad/ad_mon_bossidshub.qc:56
void ad_idshub_idle32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle32);
	// void() ad_idshub_idle32 =[ $idle32, ad_idshub_idle33 ] {};
	game::self ().state (31.0f, G->ad_idshub_idle33);
}

// ad/ad_mon_bossidshub.qc:57
void ad_idshub_idle33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle33);
	// void() ad_idshub_idle33 =[ $idle33, ad_idshub_idle34 ] {};
	game::self ().state (32.0f, G->ad_idshub_idle34);
}

// ad/ad_mon_bossidshub.qc:58
void ad_idshub_idle34 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle34);
	// void() ad_idshub_idle34 =[ $idle34, ad_idshub_idle35 ] {};
	game::self ().state (33.0f, G->ad_idshub_idle35);
}

// ad/ad_mon_bossidshub.qc:59
void ad_idshub_idle35 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle35);
	// void() ad_idshub_idle35 =[ $idle35, ad_idshub_idle36 ] {};
	game::self ().state (34.0f, G->ad_idshub_idle36);
}

// ad/ad_mon_bossidshub.qc:60
void ad_idshub_idle36 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle36);
	// void() ad_idshub_idle36 =[ $idle36, ad_idshub_idle37 ] {};
	game::self ().state (35.0f, G->ad_idshub_idle37);
}

// ad/ad_mon_bossidshub.qc:61
void ad_idshub_idle37 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle37);
	// void() ad_idshub_idle37 =[ $idle37, ad_idshub_idle38 ] {};
	game::self ().state (36.0f, G->ad_idshub_idle38);
}

// ad/ad_mon_bossidshub.qc:62
void ad_idshub_idle38 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle38);
	// void() ad_idshub_idle38 =[ $idle38, ad_idshub_idle39 ] {};
	game::self ().state (37.0f, G->ad_idshub_idle39);
}

// ad/ad_mon_bossidshub.qc:63
void ad_idshub_idle39 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle39);
	// void() ad_idshub_idle39 =[ $idle39, ad_idshub_idle40 ] {};
	game::self ().state (38.0f, G->ad_idshub_idle40);
}

// ad/ad_mon_bossidshub.qc:64
void ad_idshub_idle40 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle40);
	// void() ad_idshub_idle40 =[ $idle40, ad_idshub_idle41 ] {};
	game::self ().state (39.0f, G->ad_idshub_idle41);
}

// ad/ad_mon_bossidshub.qc:65
void ad_idshub_idle41 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle41);
	// void() ad_idshub_idle41 =[ $idle41, ad_idshub_idle42 ] {};
	game::self ().state (40.0f, G->ad_idshub_idle42);
}

// ad/ad_mon_bossidshub.qc:66
void ad_idshub_idle42 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle42);
	// void() ad_idshub_idle42 =[ $idle42, ad_idshub_idle43 ] {};
	game::self ().state (41.0f, G->ad_idshub_idle43);
}

// ad/ad_mon_bossidshub.qc:67
void ad_idshub_idle43 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle43);
	// void() ad_idshub_idle43 =[ $idle43, ad_idshub_idle44 ] {};
	game::self ().state (42.0f, G->ad_idshub_idle44);
}

// ad/ad_mon_bossidshub.qc:68
void ad_idshub_idle44 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle44);
	// void() ad_idshub_idle44 =[ $idle44, ad_idshub_idle45 ] {};
	game::self ().state (43.0f, G->ad_idshub_idle45);
}

// ad/ad_mon_bossidshub.qc:69
void ad_idshub_idle45 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle45);
	// void() ad_idshub_idle45 =[ $idle45, ad_idshub_idle46 ] {};
	game::self ().state (44.0f, G->ad_idshub_idle46);
}

// ad/ad_mon_bossidshub.qc:70
void ad_idshub_idle46 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_idle46);
	// void() ad_idshub_idle46 =[ $idle46, ad_idshub_idle1 ] {};
	game::self ().state (45.0f, G->ad_idshub_idle1);
}

// ad/ad_mon_bossidshub.qc:73
void ad_idshub_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain1);
	// void() ad_idshub_pain1 = [ $shake1,  ad_idshub_pain2 ] { lightstyle(0, "m");};
	game::self ().state (46.0f, G->ad_idshub_pain2);
	bi::lightstyle (0.0f, qstr::m);
}

// ad/ad_mon_bossidshub.qc:74
void ad_idshub_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain2);
	// void() ad_idshub_pain2 = [ $shake2,  ad_idshub_pain3 ] { lightstyle(0, "k");};
	game::self ().state (47.0f, G->ad_idshub_pain3);
	bi::lightstyle (0.0f, qstr::k);
}

// ad/ad_mon_bossidshub.qc:75
void ad_idshub_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain3);
	// void() ad_idshub_pain3 = [ $shake3,  ad_idshub_pain4 ] { lightstyle(0, "k");};
	game::self ().state (48.0f, G->ad_idshub_pain4);
	bi::lightstyle (0.0f, qstr::k);
}

// ad/ad_mon_bossidshub.qc:76
void ad_idshub_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain4);
	// void() ad_idshub_pain4 = [ $shake4,  ad_idshub_pain5 ] { lightstyle(0, "i");};
	game::self ().state (49.0f, G->ad_idshub_pain5);
	bi::lightstyle (0.0f, qstr::i);
}

// ad/ad_mon_bossidshub.qc:77
void ad_idshub_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain5);
	// void() ad_idshub_pain5 = [ $shake5,  ad_idshub_pain6 ] { lightstyle(0, "g");};
	game::self ().state (50.0f, G->ad_idshub_pain6);
	bi::lightstyle (0.0f, qstr::g);
}

// ad/ad_mon_bossidshub.qc:78
void ad_idshub_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain6);
	// void() ad_idshub_pain6 = [ $shake6,  ad_idshub_pain7 ] { lightstyle(0, "e");};
	game::self ().state (51.0f, G->ad_idshub_pain7);
	bi::lightstyle (0.0f, qstr::e);
}

// ad/ad_mon_bossidshub.qc:79
void ad_idshub_pain7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain7);
	// void() ad_idshub_pain7 = [ $shake7,  ad_idshub_pain8 ] { lightstyle(0, "c");};
	game::self ().state (52.0f, G->ad_idshub_pain8);
	bi::lightstyle (0.0f, qstr::c);
}

// ad/ad_mon_bossidshub.qc:80
void ad_idshub_pain8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain8);
	// void() ad_idshub_pain8 = [ $shake8,  ad_idshub_pain9 ] { lightstyle(0, "a");};
	game::self ().state (53.0f, G->ad_idshub_pain9);
	bi::lightstyle (0.0f, qstr::a);
}

// ad/ad_mon_bossidshub.qc:81
void ad_idshub_pain9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain9);
	// void() ad_idshub_pain9 = [ $shake9,  ad_idshub_pain10 ] {lightstyle(0, "c");};
	game::self ().state (54.0f, G->ad_idshub_pain10);
	bi::lightstyle (0.0f, qstr::c);
}

// ad/ad_mon_bossidshub.qc:82
void ad_idshub_pain10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain10);
	// void() ad_idshub_pain10 =[ $shake10, ad_idshub_pain11 ] {lightstyle(0, "e");};
	game::self ().state (55.0f, G->ad_idshub_pain11);
	bi::lightstyle (0.0f, qstr::e);
}

// ad/ad_mon_bossidshub.qc:84
void ad_idshub_pain11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain11);
	// void() ad_idshub_pain11 =[ $shake11, ad_idshub_pain12 ] {lightstyle(0, "g");};
	game::self ().state (56.0f, G->ad_idshub_pain12);
	bi::lightstyle (0.0f, qstr::g);
}

// ad/ad_mon_bossidshub.qc:85
void ad_idshub_pain12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain12);
	// void() ad_idshub_pain12 =[ $shake12, ad_idshub_pain13 ] {lightstyle(0, "i");};
	game::self ().state (57.0f, G->ad_idshub_pain13);
	bi::lightstyle (0.0f, qstr::i);
}

// ad/ad_mon_bossidshub.qc:86
void ad_idshub_pain13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain13);
	// void() ad_idshub_pain13 =[ $shake13, ad_idshub_pain14 ] {lightstyle(0, "k");};
	game::self ().state (58.0f, G->ad_idshub_pain14);
	bi::lightstyle (0.0f, qstr::k);
}

// ad/ad_mon_bossidshub.qc:87
void ad_idshub_pain14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain14);
	// void() ad_idshub_pain14 =[ $shake14, ad_idshub_pain15 ] {lightstyle(0, "m");};
	game::self ().state (59.0f, G->ad_idshub_pain15);
	bi::lightstyle (0.0f, qstr::m);
}

// ad/ad_mon_bossidshub.qc:88
void ad_idshub_pain15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain15);
	// void() ad_idshub_pain15 =[ $shake15, ad_idshub_pain16 ] {lightstyle(0, "m");
	self.state (60.0f, G->ad_idshub_pain16);
	bi::lightstyle (0.0f, qstr::m);
	// self.cnt = self.cnt + 1; if (self.cnt < 3) self.think = ad_idshub_pain1; };
	self.set (&qfields::cnt, self->cnt + 1.0f);
	if (self->cnt < 3.0f)
	{
		self.set (&qfields::think, G->ad_idshub_pain1);
	}
}

// ad/ad_mon_bossidshub.qc:91
void ad_idshub_pain16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain16);
	// void() ad_idshub_pain16 =[ $shake16, ad_idshub_pain17 ] {lightstyle(0, "g");};
	game::self ().state (61.0f, G->ad_idshub_pain17);
	bi::lightstyle (0.0f, qstr::g);
}

// ad/ad_mon_bossidshub.qc:92
void ad_idshub_pain17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain17);
	// void() ad_idshub_pain17 =[ $shake17, ad_idshub_pain18 ] {lightstyle(0, "c");};
	game::self ().state (62.0f, G->ad_idshub_pain18);
	bi::lightstyle (0.0f, qstr::c);
}

// ad/ad_mon_bossidshub.qc:93
void ad_idshub_pain18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain18);
	// void() ad_idshub_pain18 =[ $shake18, ad_idshub_pain19 ] {lightstyle(0, "b");};
	game::self ().state (63.0f, G->ad_idshub_pain19);
	bi::lightstyle (0.0f, qstr::b);
}

// ad/ad_mon_bossidshub.qc:94
void ad_idshub_pain19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain19);
	// void() ad_idshub_pain19 =[ $shake19, ad_idshub_pain20 ] {lightstyle(0, "a");};
	game::self ().state (64.0f, G->ad_idshub_pain20);
	bi::lightstyle (0.0f, qstr::a);
}

// ad/ad_mon_bossidshub.qc:95
void ad_idshub_pain20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_pain20);
	// void() ad_idshub_pain20 =[ $shake20, ad_idshub_pain20 ] {ad_finale_4();};
	game::self ().state (65.0f, G->ad_idshub_pain20);
	qc::ad_finale_4 ();
}

// ad/ad_mon_bossidshub.qc:101
void ad_finale_1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_finale_1);
	int t0;
	glm::vec3 v0;
	// ad_intermission_running = ad_INTERMISSION_ENDGAME; //End of the game!
	G->ad_intermission_running = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// ad_intermission_exittime = time + 100000;   // never allow exit
	G->ad_intermission_exittime = G->time + 100000.0f;
	// self.owner = find (world, classname, "info_intermission");
	self.set (&qfields::owner, bi::find (G->world, fld::classname, qstr::info_intermission));
	// if (!self.owner) dprint("Cannot find info_intermission");
	if (!self->owner)
	{
		bi::dprint (qstr::cannot_find_info_intermission);
	}
	// self.enemy = find (world, classname, "misc_teleporttrain");
	self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::misc_teleporttrain));
	// if (!self.enemy) dprint("Cannot find teleporttrain");
	if (!self->enemy)
	{
		bi::dprint (qstr::cannot_find_teleporttrain);
		// else remove (self.enemy);
	}
	else
	{
		bi::remove (self->enemy);
		// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
	}
	qc::WriteByte (to::everyone (), G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (ad_MSG_ALL, "");
	qc::WriteString (to::everyone (), qstr::empty);
	// self.enemy = find (world, classname, "player");
	self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	// while (self.enemy != world) {
	for (;;)
	{
		frame.loop ();
		if (!(self->enemy != G->world))
			break;
		// self.enemy.view_ofs = '0 0 0';
		self->enemy.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.enemy.angles = self.enemy.v_angle = self.owner.mangle;
		t0 = self->enemy.ofs ();
		v0 = E (self->owner)->mangle;
		self->enemy.set (&qfields::v_angle, v0);
		Ent (t0).set (&qfields::angles, v0);
		// self.enemy.fixangle = ad_TRUE;  // turn this way immediately
		self->enemy.set (&qfields::fixangle, G->TRUE_);
		// self.enemy.map = self.map;
		self->enemy.set (&qfields::map, self->map);
		// self.enemy.nextthink = time + 0.5;
		self->enemy.set (&qfields::nextthink, G->time + 0.5f);
		// self.enemy.takedamage = ad_DAMAGE_NO;
		self->enemy.set (&qfields::takedamage, 0.0f);
		// self.enemy.solid = ad_SOLID_NOT;
		self->enemy.set (&qfields::solid, 0.0f);
		// self.enemy.movetype = ad_MOVETYPE_NONE;
		self->enemy.set (&qfields::movetype, 0.0f);
		// self.enemy.modelindex = 0;
		self->enemy.set (&qfields::modelindex, 0.0f);
		// setorigin (self.enemy, self.owner.origin);
		bi::setorigin (self->enemy, E (self->owner)->origin);
		// self.enemy = find (self.enemy, classname, "player");
		self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
	}
	// }
	// self.nextthink = time + 0.3;
	self.set (&qfields::nextthink, G->time + 0.300000012f);
	// self.think = ad_finale_2;
	self.set (&qfields::think, G->ad_finale_2);
	// self.count = 10;
	self.set (&qfields::count, 10.0f);
	// };
}

// ad/ad_mon_bossidshub.qc:142
void ad_finale_2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_finale_2);
	float t0;
	// if (self.count < 0) ad_finale_3();
	if (self->count < 0.0f)
	{
		qc::ad_finale_3 (self);
		// };
		return;
	}
	// sound (self, ad_CHAN_VOICE, "misc/r_tele1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::misc_r_tele1_wav, 1.0f, G->TRUE_);
	// self.view_ofs_x = ad_crandom()*50;
	t0 = qc::ad_crandom () * 50.0f;
	QSETF (self, fld::view_ofs, 601591, t0);
	// self.view_ofs_y = -100;
	QSETF (self, fld::view_ofs_y, 601593, -100.0f);
	// self.view_ofs_z = random()*100;
	t0 = qbi::random () * 100.0f;
	QSETF (self, fld::view_ofs_z, 601597, t0);
	// self.oldorigin = self.origin + self.view_ofs;
	self.set (&qfields::oldorigin, self->origin + self->view_ofs);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TELEPORT);
	qc::WriteByte (to::everyoneLossy (), G->IID_WETSUIT_);
	// WriteCoord (ad_MSG_BROADCAST, self.oldorigin_x);
	qc::WriteCoord (to::everyoneLossy (), self->oldorigin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.oldorigin_y);
	qc::WriteCoord (to::everyoneLossy (), self->oldorigin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.oldorigin_z);
	qc::WriteCoord (to::everyoneLossy (), self->oldorigin.z);
	// self.count = self.count - 1;
	self.set (&qfields::count, self->count - 1.0f);
	// self.nextthink = time + random()*0.5;
	t0 = qbi::random () * 0.5f;
	self.set (&qfields::nextthink, G->time + t0);
	// self.think = ad_finale_2;
	self.set (&qfields::think, G->ad_finale_2);
	// };
}

// ad/ad_mon_bossidshub.qc:166
void ad_finale_3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_finale_3);
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
	F (OFS_PARM2) = self->ad_death_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (601636, 5, qct::sound);
	// lightstyle(0, "abcdefghijklmlkjihgfedcb");
	bi::lightstyle (0.0f, qstr::abcdefghijklmlkjihgfedcb);
	// ad_idshub_pain1();
	qc::ad_idshub_pain1 ();
	// };
}

// ad/ad_mon_bossidshub.qc:177
void ad_finale_4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_finale_4);
	float t1;
	int ad_entlist, t0;
	glm::vec3 v0;
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound2, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound2.bits ())), 1.0f, G->TRUE_);
	// self.oldorigin = self.origin;
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	// ad_entlist = nextent(world);
	ad_entlist = bi::nextent (G->world).ofs ();
	// while (ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// if (ad_entlist.flags & ad_FL_MONSTER && ad_entlist.health > 0) {
		t0 = QI ((float)((int)E (ad_entlist)->flags & (int)G->FL_MONSTER_));
		t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = E (ad_entlist)->health > 0.0f;
		}
		if (QF (t0) && t1)
		{
			// self.view_ofs = self.origin + ad_vecrand(0,64,ad_TRUE);
			v0 = E (G->self)->origin;
			v0 = v0 + qc::ad_vecrand (0.0f, 64.0f, G->TRUE_);
			game::self ().set (&qfields::view_ofs, v0);
			// self.view_ofs_z = 50 + random()*200;
			t0 = QI (qbi::random () * 200.0f);
			QSETF (G->self, fld::view_ofs_z, 601674, 50.0f + QF (t0));
			// setorigin(ad_entlist, self.view_ofs);
			bi::setorigin (Ent (ad_entlist), E (G->self)->view_ofs);
			// ad_entlist.max_health = ad_MON_GIBFOUNTAIN;
			Ent (ad_entlist).set (&qfields::max_health, G->CONTENT_WATER_);
			// ad_monster_remove_kill(ad_entlist, ad_TRUE, ad_TRUE);
			qc::ad_monster_remove_kill (Ent (ad_entlist), G->TRUE_, G->TRUE_);
		}
		// ad_entlist = nextent(ad_entlist);
		ad_entlist = bi::nextent (Ent (ad_entlist)).ofs ();
	}
	// }
	// self.ad_movelast = spawn();
	game::self ().set (&qfields::ad_movelast, bi::spawn ());
	// self.ad_movelast.oldorigin = self.origin - '0 0 -300';
	Ent (E (G->self)->ad_movelast).set (&qfields::oldorigin, E (G->self)->origin - glm::vec3 (0.0f, 0.0f, -300.0f));
	// setorigin (self.ad_movelast, self.ad_movelast.oldorigin);
	bi::setorigin (E (G->self)->ad_movelast, E (E (G->self)->ad_movelast)->oldorigin);
	// setmodel (self.ad_movelast, ad_MODEL_BROKEN);
	bi::setmodel (E (G->self)->ad_movelast, Str (G->ad_MODEL_BROKEN));
	// self.enemy = self.ad_movelast;
	game::self ().set (&qfields::enemy, E (G->self)->ad_movelast);
	// self.count = 16;
	game::self ().set (&qfields::count, 16.0f);
	// while (self.count > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(E (G->self)->count > 0.0f))
			break;
		// self.view_ofs = ad_vecrand(0,64,ad_TRUE);    // random xyz volume loc
		QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 64.0f, G->TRUE_));
		QSETV3 (G->self, fld::view_ofs, 601716, QV (OFS_RETURN));
		// self.view_ofs_z = 50 + random()*200;   // Extra lift up
		t0 = QI (qbi::random () * 200.0f);
		QSETF (G->self, fld::view_ofs_z, 601721, 50.0f + QF (t0));
		// self.origin = self.oldorigin + self.view_ofs; // Move origin around
		game::self ().set (&qfields::origin, E (G->self)->oldorigin + E (G->self)->view_ofs);
		// self.health = 0 - random()*200;     // Velocity boast
		t0 = QI (qbi::random () * 200.0f);
		game::self ().set (&qfields::health, 0.0f - QF (t0));
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.1) ad_ThrowGib(1, 1);
		if (E (G->self)->lip < 0.100000001f)
		{
			qc::ad_ThrowGib (game::self (), 1.0f, 1.0f);
			// else if (self.lip < 0.3) ad_ThrowGib(2, 1);
		}
		else if (E (G->self)->lip < 0.300000012f)
		{
			qc::ad_ThrowGib (game::self (), 2.0f, 1.0f);
			// else if (self.lip < 0.5) ad_ThrowGib(4, 1+random()*3);
		}
		else if (E (G->self)->lip < 0.5f)
		{
			t0 = QI (qbi::random () * 3.0f);
			qc::ad_ThrowGib (game::self (), 4.0f, 1.0f + QF (t0));
			// else ad_ThrowGib(5, 1+random()*3);
		}
		else
		{
			t0 = QI (qbi::random () * 3.0f);
			qc::ad_ThrowGib (game::self (), 5.0f, 1.0f + QF (t0));
			// self.count = self.count - 1;
		}
		game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
	}
	// }
	// if (ad_Client_QueryEvilmode()) {
	t0 = QI (qc::ad_Client_QueryEvilmode () != 0.0f);
	if (t0)
	{
		// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
		qc::WriteByte (to::everyone (), G->IID_LAVA_SUPER_NAILGUN_);
		// WriteString (ad_MSG_ALL, "Congratulations and well done! You have\nbeaten the hideous Shub-Niggurath, and\nher hundreds of ugly changelings and\nmonsters. You h
		qc::WriteString (to::everyone (), qstr::congratulations_and_well_done_you_have);
		// self.oldorigin = self.oldorigin - '32 235 0';
		game::self ().set (&qfields::oldorigin, E (G->self)->oldorigin - glm::vec3 (32.0f, 235.0f, 0.0f));
		// setorigin (self.ad_movelast, self.oldorigin);
		bi::setorigin (E (G->self)->ad_movelast, E (G->self)->oldorigin);
		// setmodel (self.ad_movelast, ad_MODEL_PLAYER_DANCE);
		bi::setmodel (E (G->self)->ad_movelast, Str (G->ad_MODEL_PLAYER_DANCE));
		// self.ad_movelast.angles = '0 330 0';
		Ent (E (G->self)->ad_movelast).set (&qfields::angles, glm::vec3 (0.0f, 330.0f, 0.0f));
		// self.ad_movelast.frame = 0;
		Ent (E (G->self)->ad_movelast).set (&qfields::frame, 0.0f);
		// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
		qc::WriteByte (to::everyone (), G->FL_MONSTER_);
		// WriteByte (ad_MSG_ALL, 35);
		qc::WriteByte (to::everyone (), 35.0f);
		// WriteByte (ad_MSG_ALL, 35);
		qc::WriteByte (to::everyone (), 35.0f);
		// lightstyle(0, "m");
		bi::lightstyle (0.0f, qstr::m);
		// else {
		// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
	}
	else
	{
		qc::WriteByte (to::everyone (), G->IID_LAVA_SUPER_NAILGUN_);
		// WriteString (ad_MSG_ALL, "Congratulations and well done! You have\nbeaten the hideous Shub-Niggurath, and\nher hundreds of ugly changelings and\nmonsters. You h
		qc::WriteString (to::everyone (), qstr::congratulations_and_well_done_you_have_2);
		// self.oldorigin = self.oldorigin - '32 264 0';
		game::self ().set (&qfields::oldorigin, E (G->self)->oldorigin - glm::vec3 (32.0f, 264.0f, 0.0f));
		// setorigin (self.ad_movelast, self.oldorigin);
		bi::setorigin (E (G->self)->ad_movelast, E (G->self)->oldorigin);
		// setmodel (self.ad_movelast, ad_MODEL_PLAYER);
		bi::setmodel (E (G->self)->ad_movelast, Str (G->ad_MODEL_PLAYER));
		// self.ad_movelast.angles = '0 290 0';
		Ent (E (G->self)->ad_movelast).set (&qfields::angles, glm::vec3 (0.0f, 290.0f, 0.0f));
		// self.ad_movelast.frame = 1;
		Ent (E (G->self)->ad_movelast).set (&qfields::frame, 1.0f);
		// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
		qc::WriteByte (to::everyone (), G->FL_MONSTER_);
		// WriteByte (ad_MSG_ALL, 3);
		qc::WriteByte (to::everyone (), 3.0f);
		// WriteByte (ad_MSG_ALL, 3);
		qc::WriteByte (to::everyone (), 3.0f);
		// lightstyle(0, "m");
		bi::lightstyle (0.0f, qstr::m);
		// ad_entity_hide(self);
	}
	qc::ad_entity_hide (G->self);
	// };
}

// ad/ad_mon_bossidshub.qc:269
void ad_idshub_pain (Ent self, Ent, Ent, float)
{
	const FnFrame frame (fnum::ad_idshub_pain);
	// self.health = self.max_health;  // reset health
	self.set (&qfields::health, self->max_health);
	// };
}

// ad/ad_mon_bossidshub.qc:275
void ad_idshub_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idshub_die);
	// self.deadflag = ad_DEAD_DEAD; // Nour bites the dust
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.effects = 0;   // Remove effects on death
	self.set (&qfields::effects, 0.0f);
	// self.max_health = ad_MON_GIBEXPLOSION;
	self.set (&qfields::max_health, G->CONTENT_SLIME_);
	// ad_finale_1();
	qc::ad_finale_1 (self);
	// };
}

// ad/ad_mon_bossidshub.qc:286
void ad_monster_oldone (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_oldone);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/oldone.mdl";
	self.set (&qfields::mdl, qstr::progs_oldone_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// self.ad_idle_sound = "boss2/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::boss2_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_sight_sound = "boss2/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::boss2_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = ad_SOUND_EMPTY;
	self.set (&qfields::ad_pain_sound, game::Str (G->ad_SOUND_EMPTY));
	// self.ad_death_sound = "boss2/death.wav";
	self.set (&qfields::ad_death_sound, qstr::boss2_death_wav);
	// self.ad_death_sound2 = "boss2/pop2.wav";
	self.set (&qfields::ad_death_sound2, qstr::boss2_pop2_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (self.ad_death_sound2);
	bi::precache_sound (self->ad_death_sound2);
	// precache_model (ad_MODEL_PLAYER_DANCE);
	bi::precache_model (Str (G->ad_MODEL_PLAYER_DANCE));
	// precache_sound ("boss2/funk_crush.wav");
	bi::precache_sound (qstr::boss2_funk_crush_wav);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-96 -96 -24'; // has own entity setup
	self.set (&qfields::ad_bbmins, glm::vec3 (-96.0f, -96.0f, -24.0f));
	// self.ad_bbmaxs = '96 96 192';
	self.set (&qfields::ad_bbmaxs, glm::vec3 (96.0f, 96.0f, 192.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM; // Custom BBox size
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.health = self.max_health = 40000; // kill ONLY by telefrag
	self.set (&qfields::max_health, 40000.0f);
	self.set (&qfields::health, 40000.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No special axe animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_blockudeath = ad_TRUE;  // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_steptype = ad_FS_FLYING;  // Stationary, no feet sound
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// self.ad_deathstring = " became one with Shub-Niggurath\n";
	self.set (&qfields::ad_deathstring, qstr::became_one_with_shub_niggurath_nl);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss (self);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 1;
	self.set (&qfields::ad_resist_cells, 1.0f);
	self.set (&qfields::ad_resist_rockets, 1.0f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
	self.set (&qfields::ad_reflectaxe, G->TRUE_);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_idshub_idle1;
	self.set (&qfields::ad_th_run, G->ad_idshub_idle1);
	self.set (&qfields::ad_th_walk, G->ad_idshub_idle1);
	self.set (&qfields::ad_th_stand, G->ad_idshub_idle1);
	// self.ad_th_pain = ad_idshub_pain;
	self.set (&qfields::ad_th_pain, G->ad_idshub_pain);
	// self.ad_th_die = ad_idshub_die;
	self.set (&qfields::ad_th_die, G->ad_idshub_die);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.ad_classtype = ad_CT_MONIDSHUB;
	self.set (&qfields::ad_classtype, G->ad_CT_MONIDSHUB);
	// self.ad_classgroup = ad_CG_BOSS;
	self.set (&qfields::ad_classgroup, G->ad_CG_BOSS);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// self.takedamage = ad_DAMAGE_YES;    // Can be telefragged!
	self.set (&qfields::takedamage, G->TRUE_);
	// self.think = ad_idshub_idle1;
	self.set (&qfields::think, G->ad_idshub_idle1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_idshub_idle1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle1 ();
	QCPP_DONEG ();
}
void ad_idshub_idle2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle2 ();
	QCPP_DONEG ();
}
void ad_idshub_idle3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle3 ();
	QCPP_DONEG ();
}
void ad_idshub_idle4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle4 ();
	QCPP_DONEG ();
}
void ad_idshub_idle5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle5 ();
	QCPP_DONEG ();
}
void ad_idshub_idle6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle6 ();
	QCPP_DONEG ();
}
void ad_idshub_idle7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle7 ();
	QCPP_DONEG ();
}
void ad_idshub_idle8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle8 ();
	QCPP_DONEG ();
}
void ad_idshub_idle9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle9 ();
	QCPP_DONEG ();
}
void ad_idshub_idle10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle10 ();
	QCPP_DONEG ();
}
void ad_idshub_idle11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle11 ();
	QCPP_DONEG ();
}
void ad_idshub_idle12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle12 ();
	QCPP_DONEG ();
}
void ad_idshub_idle13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle13 ();
	QCPP_DONEG ();
}
void ad_idshub_idle14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle14 ();
	QCPP_DONEG ();
}
void ad_idshub_idle15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle15 ();
	QCPP_DONEG ();
}
void ad_idshub_idle16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle16 ();
	QCPP_DONEG ();
}
void ad_idshub_idle17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle17 ();
	QCPP_DONEG ();
}
void ad_idshub_idle18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle18 ();
	QCPP_DONEG ();
}
void ad_idshub_idle19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle19 ();
	QCPP_DONEG ();
}
void ad_idshub_idle20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle20 ();
	QCPP_DONEG ();
}
void ad_idshub_idle21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle21 ();
	QCPP_DONEG ();
}
void ad_idshub_idle22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle22 ();
	QCPP_DONEG ();
}
void ad_idshub_idle23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle23 ();
	QCPP_DONEG ();
}
void ad_idshub_idle24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle24 ();
	QCPP_DONEG ();
}
void ad_idshub_idle25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle25 ();
	QCPP_DONEG ();
}
void ad_idshub_idle26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle26 ();
	QCPP_DONEG ();
}
void ad_idshub_idle27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle27 ();
	QCPP_DONEG ();
}
void ad_idshub_idle28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle28 ();
	QCPP_DONEG ();
}
void ad_idshub_idle29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle29 ();
	QCPP_DONEG ();
}
void ad_idshub_idle30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle30 ();
	QCPP_DONEG ();
}
void ad_idshub_idle31 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle31 ();
	QCPP_DONEG ();
}
void ad_idshub_idle32 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle32 ();
	QCPP_DONEG ();
}
void ad_idshub_idle33 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle33 ();
	QCPP_DONEG ();
}
void ad_idshub_idle34 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle34 ();
	QCPP_DONEG ();
}
void ad_idshub_idle35 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle35 ();
	QCPP_DONEG ();
}
void ad_idshub_idle36 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle36 ();
	QCPP_DONEG ();
}
void ad_idshub_idle37 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle37 ();
	QCPP_DONEG ();
}
void ad_idshub_idle38 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle38 ();
	QCPP_DONEG ();
}
void ad_idshub_idle39 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle39 ();
	QCPP_DONEG ();
}
void ad_idshub_idle40 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle40 ();
	QCPP_DONEG ();
}
void ad_idshub_idle41 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle41 ();
	QCPP_DONEG ();
}
void ad_idshub_idle42 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle42 ();
	QCPP_DONEG ();
}
void ad_idshub_idle43 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle43 ();
	QCPP_DONEG ();
}
void ad_idshub_idle44 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle44 ();
	QCPP_DONEG ();
}
void ad_idshub_idle45 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle45 ();
	QCPP_DONEG ();
}
void ad_idshub_idle46 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_idle46 ();
	QCPP_DONEG ();
}
void ad_idshub_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain1 ();
	QCPP_DONEG ();
}
void ad_idshub_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain2 ();
	QCPP_DONEG ();
}
void ad_idshub_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain3 ();
	QCPP_DONEG ();
}
void ad_idshub_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain4 ();
	QCPP_DONEG ();
}
void ad_idshub_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain5 ();
	QCPP_DONEG ();
}
void ad_idshub_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain6 ();
	QCPP_DONEG ();
}
void ad_idshub_pain7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain7 ();
	QCPP_DONEG ();
}
void ad_idshub_pain8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain8 ();
	QCPP_DONEG ();
}
void ad_idshub_pain9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain9 ();
	QCPP_DONEG ();
}
void ad_idshub_pain10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain10 ();
	QCPP_DONEG ();
}
void ad_idshub_pain11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain11 ();
	QCPP_DONEG ();
}
void ad_idshub_pain12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain12 ();
	QCPP_DONEG ();
}
void ad_idshub_pain13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain13 ();
	QCPP_DONEG ();
}
void ad_idshub_pain14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain14 ();
	QCPP_DONEG ();
}
void ad_idshub_pain15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain15 (game::self ());
	QCPP_DONEG ();
}
void ad_idshub_pain16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain16 ();
	QCPP_DONEG ();
}
void ad_idshub_pain17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain17 ();
	QCPP_DONEG ();
}
void ad_idshub_pain18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain18 ();
	QCPP_DONEG ();
}
void ad_idshub_pain19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain19 ();
	QCPP_DONEG ();
}
void ad_idshub_pain20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain20 ();
	QCPP_DONEG ();
}
void ad_finale_1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_finale_1 (game::self ());
	QCPP_DONEG ();
}
void ad_finale_2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_finale_2 (game::self ());
	QCPP_DONEG ();
}
void ad_finale_3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_finale_3 (game::self ());
	QCPP_DONEG ();
}
void ad_finale_4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_finale_4 ();
	QCPP_DONEG ();
}
void ad_idshub_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_idshub_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_idshub_die (game::self ());
	QCPP_DONEG ();
}
void ad_monster_oldone ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_oldone (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
