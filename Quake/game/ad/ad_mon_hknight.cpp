// ad_mon_hknight.cpp -- the game code of QuakeC's ad/ad_mon_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hknight.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_hknight.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int ad_finaldest_x = 3068;
constexpr int ad_finaldest_y = 3069;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int vectoyaw = 12;
constexpr int ChangeYaw = 43;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_hknight_stand1 = 11704;
constexpr int ad_hknight_stand2 = 11705;
constexpr int ad_hknight_stand3 = 11706;
constexpr int ad_hknight_stand4 = 11707;
constexpr int ad_hknight_stand5 = 11708;
constexpr int ad_hknight_stand6 = 11709;
constexpr int ad_hknight_stand7 = 11710;
constexpr int ad_hknight_stand8 = 11711;
constexpr int ad_hknight_stand9 = 11712;
constexpr int ad_hknight_walk1 = 11713;
constexpr int ad_hknight_walk2 = 11714;
constexpr int ad_hknight_walk3 = 11715;
constexpr int ad_hknight_walk4 = 11716;
constexpr int ad_hknight_walk5 = 11717;
constexpr int ad_hknight_walk6 = 11718;
constexpr int ad_hknight_walk7 = 11719;
constexpr int ad_hknight_walk8 = 11720;
constexpr int ad_hknight_walk9 = 11721;
constexpr int ad_hknight_walk10 = 11722;
constexpr int ad_hknight_walk11 = 11723;
constexpr int ad_hknight_walk12 = 11724;
constexpr int ad_hknight_walk13 = 11725;
constexpr int ad_hknight_walk14 = 11726;
constexpr int ad_hknight_walk15 = 11727;
constexpr int ad_hknight_walk16 = 11728;
constexpr int ad_hknight_walk17 = 11729;
constexpr int ad_hknight_walk18 = 11730;
constexpr int ad_hknight_walk19 = 11731;
constexpr int ad_hknight_walk20 = 11732;
constexpr int ad_CheckForCharge = 11733;
constexpr int ad_hknight_run1 = 11734;
constexpr int ad_hknight_run2 = 11735;
constexpr int ad_hknight_run3 = 11736;
constexpr int ad_hknight_run4 = 11737;
constexpr int ad_hknight_run5 = 11738;
constexpr int ad_hknight_run6 = 11739;
constexpr int ad_hknight_run7 = 11740;
constexpr int ad_hknight_run8 = 11741;
constexpr int ad_hknight_char_a1 = 11742;
constexpr int ad_hknight_char_a2 = 11743;
constexpr int ad_hknight_char_a3 = 11744;
constexpr int ad_hknight_char_a4 = 11745;
constexpr int ad_hknight_char_a5 = 11746;
constexpr int ad_hknight_char_a6 = 11747;
constexpr int ad_hknight_char_a7 = 11748;
constexpr int ad_hknight_char_a8 = 11749;
constexpr int ad_hknight_char_a9 = 11750;
constexpr int ad_hknight_char_a10 = 11751;
constexpr int ad_hknight_char_a11 = 11752;
constexpr int ad_hknight_char_a12 = 11753;
constexpr int ad_hknight_char_a13 = 11754;
constexpr int ad_hknight_char_a14 = 11755;
constexpr int ad_hknight_char_a15 = 11756;
constexpr int ad_hknight_char_a16 = 11757;
constexpr int ad_CheckContinueCharge = 11758;
constexpr int ad_hknight_char_b1 = 11759;
constexpr int ad_hknight_char_b2 = 11760;
constexpr int ad_hknight_char_b3 = 11761;
constexpr int ad_hknight_char_b4 = 11762;
constexpr int ad_hknight_char_b5 = 11763;
constexpr int ad_hknight_char_b6 = 11764;
constexpr int ad_hknight_slice1 = 11765;
constexpr int ad_hknight_slice2 = 11766;
constexpr int ad_hknight_slice3 = 11767;
constexpr int ad_hknight_slice4 = 11768;
constexpr int ad_hknight_slice5 = 11769;
constexpr int ad_hknight_slice6 = 11770;
constexpr int ad_hknight_slice7 = 11771;
constexpr int ad_hknight_slice8 = 11772;
constexpr int ad_hknight_slice9 = 11773;
constexpr int ad_hknight_slice10 = 11774;
constexpr int ad_hknight_smash1 = 11775;
constexpr int ad_hknight_smash2 = 11776;
constexpr int ad_hknight_smash3 = 11777;
constexpr int ad_hknight_smash4 = 11778;
constexpr int ad_hknight_smash5 = 11779;
constexpr int ad_hknight_smash6 = 11780;
constexpr int ad_hknight_smash7 = 11781;
constexpr int ad_hknight_smash8 = 11782;
constexpr int ad_hknight_smash9 = 11783;
constexpr int ad_hknight_smash10 = 11784;
constexpr int ad_hknight_smash11 = 11785;
constexpr int ad_hknight_watk1 = 11786;
constexpr int ad_hknight_watk2 = 11787;
constexpr int ad_hknight_watk3 = 11788;
constexpr int ad_hknight_watk4 = 11789;
constexpr int ad_hknight_watk5 = 11790;
constexpr int ad_hknight_watk6 = 11791;
constexpr int ad_hknight_watk7 = 11792;
constexpr int ad_hknight_watk8 = 11793;
constexpr int ad_hknight_watk9 = 11794;
constexpr int ad_hknight_watk10 = 11795;
constexpr int ad_hknight_watk11 = 11796;
constexpr int ad_hknight_watk12 = 11797;
constexpr int ad_hknight_watk13 = 11798;
constexpr int ad_hknight_watk14 = 11799;
constexpr int ad_hknight_watk15 = 11800;
constexpr int ad_hknight_watk16 = 11801;
constexpr int ad_hknight_watk17 = 11802;
constexpr int ad_hknight_watk18 = 11803;
constexpr int ad_hknight_watk19 = 11804;
constexpr int ad_hknight_watk20 = 11805;
constexpr int ad_hknight_watk21 = 11806;
constexpr int ad_hknight_watk22 = 11807;
constexpr int ad_hknight_melee = 11808;
constexpr int ad_hknight_shot = 11809;
constexpr int ad_hknight_magica1 = 11810;
constexpr int ad_hknight_magica2 = 11811;
constexpr int ad_hknight_magica3 = 11812;
constexpr int ad_hknight_magica4 = 11813;
constexpr int ad_hknight_magica5 = 11814;
constexpr int ad_hknight_magica6 = 11815;
constexpr int ad_hknight_magica7 = 11816;
constexpr int ad_hknight_magica8 = 11817;
constexpr int ad_hknight_magica9 = 11818;
constexpr int ad_hknight_magica10 = 11819;
constexpr int ad_hknight_magica11 = 11820;
constexpr int ad_hknight_magica12 = 11821;
constexpr int ad_hknight_magica13 = 11822;
constexpr int ad_hknight_magica14 = 11823;
constexpr int ad_hknight_magicb1 = 11824;
constexpr int ad_hknight_magicb2 = 11825;
constexpr int ad_hknight_magicb3 = 11826;
constexpr int ad_hknight_magicb4 = 11827;
constexpr int ad_hknight_magicb5 = 11828;
constexpr int ad_hknight_magicb6 = 11829;
constexpr int ad_hknight_magicb7 = 11830;
constexpr int ad_hknight_magicb8 = 11831;
constexpr int ad_hknight_magicb9 = 11832;
constexpr int ad_hknight_magicb10 = 11833;
constexpr int ad_hknight_magicb11 = 11834;
constexpr int ad_hknight_magicb12 = 11835;
constexpr int ad_hknight_magicb13 = 11836;
constexpr int ad_hknight_magicc1 = 11837;
constexpr int ad_hknight_magicc2 = 11838;
constexpr int ad_hknight_magicc3 = 11839;
constexpr int ad_hknight_magicc4 = 11840;
constexpr int ad_hknight_magicc5 = 11841;
constexpr int ad_hknight_magicc6 = 11842;
constexpr int ad_hknight_magicc7 = 11843;
constexpr int ad_hknight_magicc8 = 11844;
constexpr int ad_hknight_magicc9 = 11845;
constexpr int ad_hknight_magicc10 = 11846;
constexpr int ad_hknight_magicc11 = 11847;
constexpr int ad_hknight_create_attachment = 11848;
constexpr int ad_hknight_remove_attachment = 11849;
constexpr int ad_hknight_pointfire = 11850;
constexpr int ad_hknight_pointsetup = 11851;
constexpr int ad_hknight_pain1 = 11852;
constexpr int ad_hknight_pain2 = 11853;
constexpr int ad_hknight_pain3 = 11854;
constexpr int ad_hknight_pain4 = 11855;
constexpr int ad_hknight_pain5 = 11856;
constexpr int ad_hknight_pain = 11857;
constexpr int ad_hknight_die1 = 11858;
constexpr int ad_hknight_die2 = 11859;
constexpr int ad_hknight_die3 = 11860;
constexpr int ad_hknight_die4 = 11861;
constexpr int ad_hknight_die5 = 11862;
constexpr int ad_hknight_die6 = 11863;
constexpr int ad_hknight_die7 = 11864;
constexpr int ad_hknight_die8 = 11865;
constexpr int ad_hknight_die9 = 11866;
constexpr int ad_hknight_die10 = 11867;
constexpr int ad_hknight_die11 = 11868;
constexpr int ad_hknight_die12 = 11869;
constexpr int ad_hknight_dieb1 = 11870;
constexpr int ad_hknight_dieb2 = 11871;
constexpr int ad_hknight_dieb3 = 11872;
constexpr int ad_hknight_dieb4 = 11873;
constexpr int ad_hknight_dieb5 = 11874;
constexpr int ad_hknight_dieb6 = 11875;
constexpr int ad_hknight_dieb7 = 11876;
constexpr int ad_hknight_dieb8 = 11877;
constexpr int ad_hknight_dieb9 = 11878;
constexpr int ad_hknight_die = 11879;
constexpr int ad_hknight_sword_sound = 11880;
constexpr int ad_hknight_aistates = 11881;
constexpr int ad_hknight_wakeup = 11882;
constexpr int ad_hknight_pointwakeup = 11883;
constexpr int ad_hknight_pointpain = 11884;
constexpr int ad_hknight_pointuse = 11885;
constexpr int ad_monster_hell_knight = 11886;
constexpr int ad_monster_hell_pointknight = 11887;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_hknight.qc:71
void ad_hknight_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand1, 2);
	// void() ad_hknight_stand1 =[ $stand1, ad_hknight_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_hknight_stand2);
	QCPP_CALL(539451, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(539452, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hknight.qc:72
void ad_hknight_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand2, 2);
	// void() ad_hknight_stand2 =[ $stand2, ad_hknight_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_hknight_stand3);
	QCPP_CALL(539455, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hknight.qc:73
void ad_hknight_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand3, 2);
	// void() ad_hknight_stand3 =[ $stand3, ad_hknight_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_hknight_stand4);
	QCPP_CALL(539458, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hknight.qc:74
void ad_hknight_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand4, 2);
	// void() ad_hknight_stand4 =[ $stand4, ad_hknight_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_hknight_stand5);
	QCPP_CALL(539461, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hknight.qc:75
void ad_hknight_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand5, 2);
	// void() ad_hknight_stand5 =[ $stand5, ad_hknight_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_hknight_stand6);
	QCPP_CALL(539464, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hknight.qc:76
void ad_hknight_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand6, 2);
	// void() ad_hknight_stand6 =[ $stand6, ad_hknight_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_hknight_stand7);
	QCPP_CALL(539467, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hknight.qc:77
void ad_hknight_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand7, 2);
	// void() ad_hknight_stand7 =[ $stand7, ad_hknight_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_hknight_stand8);
	QCPP_CALL(539470, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hknight.qc:78
void ad_hknight_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand8, 2);
	// void() ad_hknight_stand8 =[ $stand8, ad_hknight_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_hknight_stand9);
	QCPP_CALL(539473, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hknight.qc:79
void ad_hknight_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_stand9, 2);
	// void() ad_hknight_stand9 =[ $stand9, ad_hknight_stand1 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_hknight_stand1);
	QCPP_CALL(539476, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hknight.qc:82
void ad_hknight_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk1, 2);
	// void() ad_hknight_walk1 =[ $walk1,  ad_hknight_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	QCPP_STATE(9.0f, G->ad_hknight_walk2);
	QCPP_CALL(539479, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539481, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:83
void ad_hknight_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk2, 3);
	// void() ad_hknight_walk2 =[ $walk2,  ad_hknight_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	QCPP_STATE(10.0f, G->ad_hknight_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539485, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(539487, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:84
void ad_hknight_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk3, 3);
	// void() ad_hknight_walk3 =[ $walk3,  ad_hknight_walk4 ] {ad_ai_walk(5);};
	QCPP_STATE(11.0f, G->ad_hknight_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(539491, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:85
void ad_hknight_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk4, 3);
	// void() ad_hknight_walk4 =[ $walk4,  ad_hknight_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(12.0f, G->ad_hknight_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539495, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:86
void ad_hknight_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk5, 3);
	// void() ad_hknight_walk5 =[ $walk5,  ad_hknight_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(13.0f, G->ad_hknight_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539499, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:87
void ad_hknight_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk6, 3);
	// void() ad_hknight_walk6 =[ $walk6,  ad_hknight_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(14.0f, G->ad_hknight_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539503, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:88
void ad_hknight_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk7, 3);
	// void() ad_hknight_walk7 =[ $walk7,  ad_hknight_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(15.0f, G->ad_hknight_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539507, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:89
void ad_hknight_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk8, 3);
	// void() ad_hknight_walk8 =[ $walk8,  ad_hknight_walk9 ] {ad_ai_walk(3);};
	QCPP_STATE(16.0f, G->ad_hknight_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539511, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:90
void ad_hknight_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk9, 3);
	// void() ad_hknight_walk9 =[ $walk9,  ad_hknight_walk10 ] {ad_ai_walk(3);};
	QCPP_STATE(17.0f, G->ad_hknight_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539515, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:91
void ad_hknight_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk10, 3);
	// void() ad_hknight_walk10 =[ $walk10, ad_hknight_walk11 ] {ad_ai_walk(4);};
	QCPP_STATE(18.0f, G->ad_hknight_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539519, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:92
void ad_hknight_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk11, 3);
	// void() ad_hknight_walk11 =[ $walk11, ad_hknight_walk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(19.0f, G->ad_hknight_walk12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539523, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539525, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:93
void ad_hknight_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk12, 3);
	// void() ad_hknight_walk12 =[ $walk12, ad_hknight_walk13 ] {ad_ai_walk(4);};
	QCPP_STATE(20.0f, G->ad_hknight_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539529, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:94
void ad_hknight_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk13, 3);
	// void() ad_hknight_walk13 =[ $walk13, ad_hknight_walk14 ] {ad_ai_walk(6);};
	QCPP_STATE(21.0f, G->ad_hknight_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(539533, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:95
void ad_hknight_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk14, 3);
	// void() ad_hknight_walk14 =[ $walk14, ad_hknight_walk15 ] {ad_ai_walk(2);};
	QCPP_STATE(22.0f, G->ad_hknight_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539537, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:96
void ad_hknight_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk15, 3);
	// void() ad_hknight_walk15 =[ $walk15, ad_hknight_walk16 ] {ad_ai_walk(2);};
	QCPP_STATE(23.0f, G->ad_hknight_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539541, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:97
void ad_hknight_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk16, 3);
	// void() ad_hknight_walk16 =[ $walk16, ad_hknight_walk17 ] {ad_ai_walk(4);};
	QCPP_STATE(24.0f, G->ad_hknight_walk17);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539545, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:98
void ad_hknight_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk17, 3);
	// void() ad_hknight_walk17 =[ $walk17, ad_hknight_walk18 ] {ad_ai_walk(3);};
	QCPP_STATE(25.0f, G->ad_hknight_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539549, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:99
void ad_hknight_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk18, 3);
	// void() ad_hknight_walk18 =[ $walk18, ad_hknight_walk19 ] {ad_ai_walk(3);};
	QCPP_STATE(26.0f, G->ad_hknight_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539553, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:100
void ad_hknight_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk19, 3);
	// void() ad_hknight_walk19 =[ $walk19, ad_hknight_walk20 ] {ad_ai_walk(3);};
	QCPP_STATE(27.0f, G->ad_hknight_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539557, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:101
void ad_hknight_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_walk20, 3);
	// void() ad_hknight_walk20 =[ $walk20, ad_hknight_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(28.0f, G->ad_hknight_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539561, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hknight.qc:105
void ad_CheckForCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckForCharge, 2);
	float t0;
	// ad_enemy_vis = ad_visible(self.enemy);
	G->ad_enemy_vis = qc::ad_visible(QI(E(G->self)->enemy.bits ()));
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		return;
	}
	// if (self.ad_movespeed < 0) return;
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		return;
	}
	// if (self.ad_tetherlock) return;
	if (E(G->self)->ad_tetherlock != 0.0f)
	{
		return;
	}
	// if ( fabs(self.origin_z - self.enemy.origin_z) > ad_MONAI_CHARGEZAXIS) return;
	if (qbi::fabs(E(G->self)->origin.z - E(E(G->self)->enemy)->origin.z) > G->VR_MELEE_JUMP_)
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) return;
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_SUB_AttackFinished (2);
	qc::ad_SUB_AttackFinished(2.0f);
	// if (self.ad_th_charge) self.ad_th_charge();
	if (E(G->self)->ad_th_charge)
	{
		QCALLD(E(G->self)->ad_th_charge);
		// };
		return;
	}
	// else self.ad_th_run();
	QCALLD(E(G->self)->ad_th_run);
	// };
}

// ad/ad_mon_hknight.qc:127
void ad_hknight_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run1, 2);
	// void() ad_hknight_run1 =[ $run1,  ad_hknight_run2 ] {ad_monster_idle_sound();
	QCPP_STATE(29.0f, G->ad_hknight_run2);
	QCPP_CALL(539605, 0, qct::ad_monster_idle_sound);
	// ad_ai_run (20); ad_CheckForCharge(); };
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539607, 1, qct::ad_ai_run);
	QCPP_CALL(539608, 0, qct::ad_CheckForCharge);
}

// ad/ad_mon_hknight.qc:129
void ad_hknight_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run2, 3);
	// void() ad_hknight_run2 =[ $run2,  ad_hknight_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(30.0f, G->ad_hknight_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539612, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(539614, 1, qct::ad_ai_run);
}

// ad/ad_mon_hknight.qc:130
void ad_hknight_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run3, 3);
	// void() ad_hknight_run3 =[ $run3,  ad_hknight_run4 ] {ad_ai_run(18);};
	QCPP_STATE(31.0f, G->ad_hknight_run4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(539618, 1, qct::ad_ai_run);
}

// ad/ad_mon_hknight.qc:131
void ad_hknight_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run4, 3);
	// void() ad_hknight_run4 =[ $run4,  ad_hknight_run5 ] {ad_ai_run(16);};
	QCPP_STATE(32.0f, G->ad_hknight_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(539622, 1, qct::ad_ai_run);
}

// ad/ad_mon_hknight.qc:132
void ad_hknight_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run5, 3);
	// void() ad_hknight_run5 =[ $run5,  ad_hknight_run6 ] {ad_ai_run(14);};
	QCPP_STATE(33.0f, G->ad_hknight_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(539626, 1, qct::ad_ai_run);
}

// ad/ad_mon_hknight.qc:133
void ad_hknight_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run6, 3);
	// void() ad_hknight_run6 =[ $run6,  ad_hknight_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(34.0f, G->ad_hknight_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539630, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(539632, 1, qct::ad_ai_run);
}

// ad/ad_mon_hknight.qc:134
void ad_hknight_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run7, 3);
	// void() ad_hknight_run7 =[ $run7,  ad_hknight_run8 ] {ad_ai_run(21);};
	QCPP_STATE(35.0f, G->ad_hknight_run8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(539636, 1, qct::ad_ai_run);
}

// ad/ad_mon_hknight.qc:135
void ad_hknight_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_run8, 3);
	// void() ad_hknight_run8 =[ $run8,  ad_hknight_run1 ] {ad_ai_run(13);};
	QCPP_STATE(36.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539640, 1, qct::ad_ai_run);
}

// ad/ad_mon_hknight.qc:138
void ad_hknight_char_a1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a1, 3);
	// void() ad_hknight_char_a1 =[ $char_a1, ad_hknight_char_a2 ] {ad_ai_charge(20);};
	QCPP_STATE(63.0f, G->ad_hknight_char_a2);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539644, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:139
void ad_hknight_char_a2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a2, 3);
	// void() ad_hknight_char_a2 =[ $char_a2, ad_hknight_char_a3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(25);};
	QCPP_STATE(64.0f, G->ad_hknight_char_a3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539648, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(539650, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:140
void ad_hknight_char_a3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a3, 3);
	// void() ad_hknight_char_a3 =[ $char_a3, ad_hknight_char_a4 ] {ad_ai_charge(18);};
	QCPP_STATE(65.0f, G->ad_hknight_char_a4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(539654, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:141
void ad_hknight_char_a4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a4, 3);
	// void() ad_hknight_char_a4 =[ $char_a4, ad_hknight_char_a5 ] {ad_ai_charge(16);ad_hknight_sword_sound();};
	QCPP_STATE(66.0f, G->ad_hknight_char_a5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(539658, 1, qct::ad_ai_charge);
	QCPP_CALL(539659, 0, qct::ad_hknight_sword_sound);
}

// ad/ad_mon_hknight.qc:142
void ad_hknight_char_a5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a5, 3);
	// void() ad_hknight_char_a5 =[ $char_a5, ad_hknight_char_a6 ] {ad_ai_charge(14);};
	QCPP_STATE(67.0f, G->ad_hknight_char_a6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(539663, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:143
void ad_hknight_char_a6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a6, 3);
	// void() ad_hknight_char_a6 =[ $char_a6, ad_hknight_char_a7 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(68.0f, G->ad_hknight_char_a7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539667, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539669, 1, qct::ad_ai_charge);
	QCPP_CALL(539670, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:144
void ad_hknight_char_a7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a7, 3);
	// void() ad_hknight_char_a7 =[ $char_a7, ad_hknight_char_a8 ] {ad_ai_charge(21); ad_ai_melee();};
	QCPP_STATE(69.0f, G->ad_hknight_char_a8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(539674, 1, qct::ad_ai_charge);
	QCPP_CALL(539675, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:145
void ad_hknight_char_a8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a8, 3);
	// void() ad_hknight_char_a8 =[ $char_a8, ad_hknight_char_a9 ] {ad_ai_charge(13); ad_ai_melee();};
	QCPP_STATE(70.0f, G->ad_hknight_char_a9);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539679, 1, qct::ad_ai_charge);
	QCPP_CALL(539680, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:146
void ad_hknight_char_a9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a9, 3);
	// void() ad_hknight_char_a9 =[ $char_a9, ad_hknight_char_a10 ] {ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(71.0f, G->ad_hknight_char_a10);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539684, 1, qct::ad_ai_charge);
	QCPP_CALL(539685, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:147
void ad_hknight_char_a10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a10, 3);
	// void() ad_hknight_char_a10=[ $char_a10, ad_hknight_char_a11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(72.0f, G->ad_hknight_char_a11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539689, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(539691, 1, qct::ad_ai_charge);
	QCPP_CALL(539692, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:148
void ad_hknight_char_a11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a11, 3);
	// void() ad_hknight_char_a11=[ $char_a11, ad_hknight_char_a12 ] {ad_ai_charge(18); ad_ai_melee();};
	QCPP_STATE(73.0f, G->ad_hknight_char_a12);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(539696, 1, qct::ad_ai_charge);
	QCPP_CALL(539697, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:149
void ad_hknight_char_a12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a12, 3);
	// void() ad_hknight_char_a12=[ $char_a12, ad_hknight_char_a13 ] {ad_ai_charge(16);};
	QCPP_STATE(74.0f, G->ad_hknight_char_a13);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(539701, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:150
void ad_hknight_char_a13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a13, 3);
	// void() ad_hknight_char_a13=[ $char_a13, ad_hknight_char_a14 ] {ad_ai_charge(14);};
	QCPP_STATE(75.0f, G->ad_hknight_char_a14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(539705, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:151
void ad_hknight_char_a14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a14, 3);
	// void() ad_hknight_char_a14=[ $char_a14, ad_hknight_char_a15 ] {ad_monster_footstep(ad_FALSE);ad_ai_charge(25);};
	QCPP_STATE(76.0f, G->ad_hknight_char_a15);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539709, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(539711, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:152
void ad_hknight_char_a15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a15, 3);
	// void() ad_hknight_char_a15=[ $char_a15, ad_hknight_char_a16 ] {ad_ai_charge(21);};
	QCPP_STATE(77.0f, G->ad_hknight_char_a16);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(539715, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:153
void ad_hknight_char_a16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_a16, 3);
	// void() ad_hknight_char_a16=[ $char_a16, ad_hknight_run1 ] {ad_ai_charge(13);};
	QCPP_STATE(78.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539719, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:159
void ad_CheckContinueCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckContinueCharge, 3);
	// if (time > self.ad_attack_finished) {
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// ad_SUB_AttackFinished (3);
		qc::ad_SUB_AttackFinished(3.0f);
		// self.ad_th_run();
		QCALLD(E(G->self)->ad_th_run);
		// return;  // done charging
		return;
	}
	// };
}

// ad/ad_mon_hknight.qc:167
void ad_hknight_char_b1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b1, 2);
	// void() ad_hknight_char_b1 =[ $char_b1, ad_hknight_char_b2 ]
	QCPP_STATE(106.0f, G->ad_hknight_char_b2);
	// {ad_CheckContinueCharge (); ad_ai_charge(23); ad_ai_melee();};
	QCPP_CALL(539731, 0, qct::ad_CheckContinueCharge);
	F(OFS_PARM0) = 23.0f;
	QCPP_CALL(539733, 1, qct::ad_ai_charge);
	QCPP_CALL(539734, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:169
void ad_hknight_char_b2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b2, 2);
	// void() ad_hknight_char_b2 =[ $char_b2, ad_hknight_char_b3 ] {ad_hknight_sword_sound(); ad_ai_charge(17); ad_ai_melee();};
	QCPP_STATE(107.0f, G->ad_hknight_char_b3);
	QCPP_CALL(539737, 0, qct::ad_hknight_sword_sound);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(539739, 1, qct::ad_ai_charge);
	QCPP_CALL(539740, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:170
void ad_hknight_char_b3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b3, 3);
	// void() ad_hknight_char_b3 =[ $char_b3, ad_hknight_char_b4 ] {ad_ai_charge(12); ad_ai_melee();};
	QCPP_STATE(108.0f, G->ad_hknight_char_b4);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(539744, 1, qct::ad_ai_charge);
	QCPP_CALL(539745, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:171
void ad_hknight_char_b4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b4, 3);
	// void() ad_hknight_char_b4 =[ $char_b4, ad_hknight_char_b5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(22); ad_ai_melee();};
	QCPP_STATE(109.0f, G->ad_hknight_char_b5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539749, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(539751, 1, qct::ad_ai_charge);
	QCPP_CALL(539752, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:172
void ad_hknight_char_b5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b5, 3);
	// void() ad_hknight_char_b5 =[ $char_b5, ad_hknight_char_b6 ] {ad_ai_charge(18); ad_ai_melee();};
	QCPP_STATE(110.0f, G->ad_hknight_char_b6);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(539756, 1, qct::ad_ai_charge);
	QCPP_CALL(539757, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:173
void ad_hknight_char_b6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_char_b6, 3);
	// void() ad_hknight_char_b6 =[ $char_b6, ad_hknight_char_b1 ] {ad_ai_charge(8); ad_ai_melee();};
	QCPP_STATE(111.0f, G->ad_hknight_char_b1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(539761, 1, qct::ad_ai_charge);
	QCPP_CALL(539762, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:176
void ad_hknight_slice1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice1, 3);
	// void() ad_hknight_slice1 =[ $slice1, ad_hknight_slice2 ] {ad_ai_charge(9);};
	QCPP_STATE(112.0f, G->ad_hknight_slice2);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(539766, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:177
void ad_hknight_slice2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice2, 3);
	// void() ad_hknight_slice2 =[ $slice2, ad_hknight_slice3 ] {ad_ai_charge(6);};
	QCPP_STATE(113.0f, G->ad_hknight_slice3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(539770, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:178
void ad_hknight_slice3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice3, 3);
	// void() ad_hknight_slice3 =[ $slice3, ad_hknight_slice4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(13);};
	QCPP_STATE(114.0f, G->ad_hknight_slice4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539774, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539776, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:179
void ad_hknight_slice4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice4, 2);
	// void() ad_hknight_slice4 =[ $slice4, ad_hknight_slice5 ] {ad_hknight_sword_sound(); ad_ai_charge(4);};
	QCPP_STATE(115.0f, G->ad_hknight_slice5);
	QCPP_CALL(539779, 0, qct::ad_hknight_sword_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539781, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:180
void ad_hknight_slice5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice5, 3);
	// void() ad_hknight_slice5 =[ $slice5, ad_hknight_slice6 ] {ad_ai_charge(7); ad_ai_melee();};
	QCPP_STATE(116.0f, G->ad_hknight_slice6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(539785, 1, qct::ad_ai_charge);
	QCPP_CALL(539786, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:181
void ad_hknight_slice6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice6, 3);
	// void() ad_hknight_slice6 =[ $slice6, ad_hknight_slice7 ] {ad_ai_charge(15); ad_ai_melee();};
	QCPP_STATE(117.0f, G->ad_hknight_slice7);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(539790, 1, qct::ad_ai_charge);
	QCPP_CALL(539791, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:182
void ad_hknight_slice7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice7, 3);
	// void() ad_hknight_slice7 =[ $slice7, ad_hknight_slice8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(8); ad_ai_melee();};
	QCPP_STATE(118.0f, G->ad_hknight_slice8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539795, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(539797, 1, qct::ad_ai_charge);
	QCPP_CALL(539798, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:183
void ad_hknight_slice8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice8, 3);
	// void() ad_hknight_slice8 =[ $slice8, ad_hknight_slice9 ] {ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(119.0f, G->ad_hknight_slice9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539802, 1, qct::ad_ai_charge);
	QCPP_CALL(539803, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:184
void ad_hknight_slice9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice9, 2);
	// void() ad_hknight_slice9 =[ $slice9, ad_hknight_slice10 ] {ad_ai_melee();};
	QCPP_STATE(120.0f, G->ad_hknight_slice10);
	QCPP_CALL(539806, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:185
void ad_hknight_slice10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_slice10, 3);
	// void() ad_hknight_slice10 =[ $slice10, ad_hknight_run1 ] {ad_ai_charge(3);};
	QCPP_STATE(121.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539810, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:188
void ad_hknight_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash1, 3);
	// void() ad_hknight_smash1 =[ $smash1, ad_hknight_smash2 ] {ad_ai_charge(1);};
	QCPP_STATE(122.0f, G->ad_hknight_smash2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(539814, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:189
void ad_hknight_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash2, 3);
	// void() ad_hknight_smash2 =[ $smash2, ad_hknight_smash3 ] {ad_ai_charge(13);};
	QCPP_STATE(123.0f, G->ad_hknight_smash3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(539818, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:190
void ad_hknight_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash3, 2);
	// void() ad_hknight_smash3 =[ $smash3, ad_hknight_smash4 ] {ad_hknight_sword_sound(); ad_ai_charge(9);};
	QCPP_STATE(124.0f, G->ad_hknight_smash4);
	QCPP_CALL(539821, 0, qct::ad_hknight_sword_sound);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(539823, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:191
void ad_hknight_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash4, 3);
	// void() ad_hknight_smash4 =[ $smash4, ad_hknight_smash5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(11);};
	QCPP_STATE(125.0f, G->ad_hknight_smash5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539827, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(539829, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:192
void ad_hknight_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash5, 3);
	// void() ad_hknight_smash5 =[ $smash5, ad_hknight_smash6 ] {ad_ai_charge(10); ad_ai_melee();};
	QCPP_STATE(126.0f, G->ad_hknight_smash6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(539833, 1, qct::ad_ai_charge);
	QCPP_CALL(539834, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:193
void ad_hknight_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash6, 3);
	// void() ad_hknight_smash6 =[ $smash6, ad_hknight_smash7 ] {ad_ai_charge(7); ad_ai_melee();};
	QCPP_STATE(127.0f, G->ad_hknight_smash7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(539838, 1, qct::ad_ai_charge);
	QCPP_CALL(539839, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:194
void ad_hknight_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash7, 3);
	// void() ad_hknight_smash7 =[ $smash7, ad_hknight_smash8 ] {ad_ai_charge(12); ad_ai_melee();};
	QCPP_STATE(128.0f, G->ad_hknight_smash8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(539843, 1, qct::ad_ai_charge);
	QCPP_CALL(539844, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:195
void ad_hknight_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash8, 3);
	// void() ad_hknight_smash8 =[ $smash8, ad_hknight_smash9 ] {ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(129.0f, G->ad_hknight_smash9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539848, 1, qct::ad_ai_charge);
	QCPP_CALL(539849, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:196
void ad_hknight_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash9, 3);
	// void() ad_hknight_smash9 =[ $smash9, ad_hknight_smash10 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(130.0f, G->ad_hknight_smash10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539853, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539855, 1, qct::ad_ai_charge);
	QCPP_CALL(539856, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:197
void ad_hknight_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash10, 3);
	// void() ad_hknight_smash10 =[ $smash10, ad_hknight_smash11 ] {ad_ai_charge(0);};
	QCPP_STATE(131.0f, G->ad_hknight_smash11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539860, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:198
void ad_hknight_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_smash11, 3);
	// void() ad_hknight_smash11 =[ $smash11, ad_hknight_run1 ] {ad_ai_charge(0);};
	QCPP_STATE(132.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539864, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:201
void ad_hknight_watk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk1, 3);
	// void() ad_hknight_watk1 =[ $w_attack1, ad_hknight_watk2 ] {ad_ai_charge(2);};
	QCPP_STATE(133.0f, G->ad_hknight_watk2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539868, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:202
void ad_hknight_watk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk2, 3);
	// void() ad_hknight_watk2 =[ $w_attack2, ad_hknight_watk3 ] {ad_ai_charge(0);};
	QCPP_STATE(134.0f, G->ad_hknight_watk3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539872, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:203
void ad_hknight_watk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk3, 3);
	// void() ad_hknight_watk3 =[ $w_attack3, ad_hknight_watk4 ] {ad_ai_charge(0);};
	QCPP_STATE(135.0f, G->ad_hknight_watk4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539876, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:204
void ad_hknight_watk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk4, 2);
	// void() ad_hknight_watk4 =[ $w_attack4, ad_hknight_watk5 ] {ad_hknight_sword_sound(); ad_ai_melee();};
	QCPP_STATE(136.0f, G->ad_hknight_watk5);
	QCPP_CALL(539879, 0, qct::ad_hknight_sword_sound);
	QCPP_CALL(539880, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:205
void ad_hknight_watk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk5, 2);
	// void() ad_hknight_watk5 =[ $w_attack5, ad_hknight_watk6 ] {ad_ai_melee();};
	QCPP_STATE(137.0f, G->ad_hknight_watk6);
	QCPP_CALL(539883, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:206
void ad_hknight_watk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk6, 2);
	// void() ad_hknight_watk6 =[ $w_attack6, ad_hknight_watk7 ] {ad_ai_melee();};
	QCPP_STATE(138.0f, G->ad_hknight_watk7);
	QCPP_CALL(539886, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:207
void ad_hknight_watk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk7, 3);
	// void() ad_hknight_watk7 =[ $w_attack7, ad_hknight_watk8 ] {ad_ai_charge(1);};
	QCPP_STATE(139.0f, G->ad_hknight_watk8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(539890, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:208
void ad_hknight_watk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk8, 3);
	// void() ad_hknight_watk8 =[ $w_attack8, ad_hknight_watk9 ] {ad_ai_charge(4);};
	QCPP_STATE(140.0f, G->ad_hknight_watk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539894, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:209
void ad_hknight_watk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk9, 3);
	// void() ad_hknight_watk9 =[ $w_attack9, ad_hknight_watk10 ] {ad_ai_charge(5);};
	QCPP_STATE(141.0f, G->ad_hknight_watk10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(539898, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:210
void ad_hknight_watk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk10, 3);
	// void() ad_hknight_watk10 =[ $w_attack10, ad_hknight_watk11 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(142.0f, G->ad_hknight_watk11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539902, 1, qct::ad_ai_charge);
	QCPP_CALL(539903, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:211
void ad_hknight_watk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk11, 3);
	// void() ad_hknight_watk11 =[ $w_attack11, ad_hknight_watk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(143.0f, G->ad_hknight_watk12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539907, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539909, 1, qct::ad_ai_charge);
	QCPP_CALL(539910, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:212
void ad_hknight_watk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk12, 3);
	// void() ad_hknight_watk12 =[ $w_attack12, ad_hknight_watk13 ] {ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(144.0f, G->ad_hknight_watk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(539914, 1, qct::ad_ai_charge);
	QCPP_CALL(539915, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:213
void ad_hknight_watk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk13, 3);
	// void() ad_hknight_watk13 =[ $w_attack13, ad_hknight_watk14 ] {ad_ai_charge(0);};
	QCPP_STATE(145.0f, G->ad_hknight_watk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539919, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:214
void ad_hknight_watk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk14, 2);
	// void() ad_hknight_watk14 =[ $w_attack14, ad_hknight_watk15 ] {ad_hknight_sword_sound(); ad_ai_charge(0);};
	QCPP_STATE(146.0f, G->ad_hknight_watk15);
	QCPP_CALL(539922, 0, qct::ad_hknight_sword_sound);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539924, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:215
void ad_hknight_watk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk15, 3);
	// void() ad_hknight_watk15 =[ $w_attack15, ad_hknight_watk16 ] {ad_ai_charge(0);};
	QCPP_STATE(147.0f, G->ad_hknight_watk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(539928, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:216
void ad_hknight_watk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk16, 3);
	// void() ad_hknight_watk16 =[ $w_attack16, ad_hknight_watk17 ] {ad_ai_charge(1);};
	QCPP_STATE(148.0f, G->ad_hknight_watk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(539932, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:217
void ad_hknight_watk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk17, 3);
	// void() ad_hknight_watk17 =[ $w_attack17, ad_hknight_watk18 ] {ad_ai_charge(1); ad_ai_melee();};
	QCPP_STATE(149.0f, G->ad_hknight_watk18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(539936, 1, qct::ad_ai_charge);
	QCPP_CALL(539937, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:218
void ad_hknight_watk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk18, 3);
	// void() ad_hknight_watk18 =[ $w_attack18, ad_hknight_watk19 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(150.0f, G->ad_hknight_watk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539941, 1, qct::ad_ai_charge);
	QCPP_CALL(539942, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:219
void ad_hknight_watk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk19, 3);
	// void() ad_hknight_watk19 =[ $w_attack19, ad_hknight_watk20 ] {ad_ai_charge(4); ad_ai_melee();};
	QCPP_STATE(151.0f, G->ad_hknight_watk20);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(539946, 1, qct::ad_ai_charge);
	QCPP_CALL(539947, 0, qct::ad_ai_melee);
}

// ad/ad_mon_hknight.qc:220
void ad_hknight_watk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk20, 3);
	// void() ad_hknight_watk20 =[ $w_attack20, ad_hknight_watk21 ] {ad_ai_charge(6);};
	QCPP_STATE(152.0f, G->ad_hknight_watk21);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(539951, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:221
void ad_hknight_watk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk21, 3);
	// void() ad_hknight_watk21 =[ $w_attack21, ad_hknight_watk22 ] {ad_ai_charge(7);};
	QCPP_STATE(153.0f, G->ad_hknight_watk22);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(539955, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:222
void ad_hknight_watk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_watk22, 3);
	// void() ad_hknight_watk22 =[ $w_attack22, ad_hknight_run1 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3);};
	QCPP_STATE(154.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(539959, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(539961, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hknight.qc:232
void ad_hknight_melee ()
{
	const FnFrame frame (fnum::ad_hknight_melee, 7);
	const Ent self = game::self ();
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_hknight_slice1 ();
	if (self->ad_meleeattack == 1.0f)
	{
		qc::ad_hknight_slice1();
		// };
		return;
	}
	// else if (self.ad_meleeattack == 2) ad_hknight_smash1 ();
	if (self->ad_meleeattack == 2.0f)
	{
		qc::ad_hknight_smash1();
		// };
		return;
	}
	// ad_hknight_watk1 ();
	qc::ad_hknight_watk1();
	// self.ad_meleeattack = 0;
	self.set (&qfields::ad_meleeattack, 0.0f);
	// };
}

// ad/ad_mon_hknight.qc:245
void ad_hknight_shot (float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_shot, 2);
	const Ent self = game::self ();
	int t2, t3;
	glm::vec3 ad_offang, ad_org, ad_dir, v0;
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
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55561, "hknight/attack1.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_HKSPIKE + ( ad_skill * ad_SPEED_HKSKILL);
	self.set (&qfields::ad_attack_speed, G->MAX_CHARMER_DISTANCE_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = QBUILTINV(qb::vectoangles, E(self->enemy)->origin - self->origin);
	// ad_offang_y = ad_offang_y + ad_offset * 6;
	ad_offang.y = ad_offang.y + (ad_offset * 6.0f);
	// makevectors (ad_offang);
	QBUILTIN(qb::makevectors, ad_offang);
	// ad_org = self.origin + self.mins + self.size*0.5 + v_forward * 20;
	v0 = self->origin + self->mins;
	v0 = v0 + (self->size * 0.5f);
	ad_org = v0 + (G->v_forward * 20.0f);
	// ad_dir = normalize (v_forward);
	ad_dir = qbi::normalize(G->v_forward);
	// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1;
	t2 = QI(0.0f - ad_dir.z);
	t3 = QI(qbi::random() - 0.5f);
	ad_dir.z = QF(t2) + (QF(t3) * 0.100000001f);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_HKN, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_HKN, self->ad_attack_speed);
	// };
}

// ad/ad_mon_hknight.qc:267
void ad_hknight_magica1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica1, 2);
	// void() ad_hknight_magica1 =[ $magica1, ad_hknight_magica2 ] {ad_ai_face();};
	QCPP_STATE(79.0f, G->ad_hknight_magica2);
	QCPP_CALL(540031, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:268
void ad_hknight_magica2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica2, 2);
	// void() ad_hknight_magica2 =[ $magica2, ad_hknight_magica3 ] {ad_ai_face();};
	QCPP_STATE(80.0f, G->ad_hknight_magica3);
	QCPP_CALL(540034, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:269
void ad_hknight_magica3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica3, 2);
	// void() ad_hknight_magica3 =[ $magica3, ad_hknight_magica4 ] {ad_ai_face();};
	QCPP_STATE(81.0f, G->ad_hknight_magica4);
	QCPP_CALL(540037, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:270
void ad_hknight_magica4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica4, 2);
	// void() ad_hknight_magica4 =[ $magica4, ad_hknight_magica5 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_hknight_magica5);
	QCPP_CALL(540040, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:271
void ad_hknight_magica5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica5, 2);
	// void() ad_hknight_magica5 =[ $magica5, ad_hknight_magica6 ] {ad_ai_face();};
	QCPP_STATE(83.0f, G->ad_hknight_magica6);
	QCPP_CALL(540043, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:272
void ad_hknight_magica6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica6, 2);
	// void() ad_hknight_magica6 =[ $magica6, ad_hknight_magica7 ] {ad_ai_face();};
	QCPP_STATE(84.0f, G->ad_hknight_magica7);
	QCPP_CALL(540046, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:273
void ad_hknight_magica7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica7, 4);
	bool t0;
	// void() ad_hknight_magica7 =[ $magica7, ad_hknight_magica8 ] {
	QCPP_STATE(85.0f, G->ad_hknight_magica8);
	// if (VR_AimCone_Wait(ad_hknight_magica7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_hknight_magica7.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot(-2.0f);
}

// ad/ad_mon_hknight.qc:276
void ad_hknight_magica8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica8, 3);
	// void() ad_hknight_magica8 =[ $magica8, ad_hknight_magica9 ] {ad_hknight_shot(-1);};
	QCPP_STATE(86.0f, G->ad_hknight_magica9);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(540060, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:277
void ad_hknight_magica9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica9, 3);
	// void() ad_hknight_magica9 =[ $magica9, ad_hknight_magica10] {ad_hknight_shot(0);};
	QCPP_STATE(87.0f, G->ad_hknight_magica10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(540064, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:278
void ad_hknight_magica10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica10, 3);
	// void() ad_hknight_magica10 =[ $magica10, ad_hknight_magica11] {ad_hknight_shot(1);};
	QCPP_STATE(88.0f, G->ad_hknight_magica11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(540068, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:279
void ad_hknight_magica11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica11, 3);
	// void() ad_hknight_magica11 =[ $magica11, ad_hknight_magica12] {ad_hknight_shot(2);};
	QCPP_STATE(89.0f, G->ad_hknight_magica12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(540072, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:280
void ad_hknight_magica12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica12, 3);
	// void() ad_hknight_magica12 =[ $magica12, ad_hknight_magica13] {ad_hknight_shot(3);};
	QCPP_STATE(90.0f, G->ad_hknight_magica13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(540076, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:281
void ad_hknight_magica13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica13, 2);
	// void() ad_hknight_magica13 =[ $magica13, ad_hknight_magica14] {ad_ai_face();};
	QCPP_STATE(91.0f, G->ad_hknight_magica14);
	QCPP_CALL(540079, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:282
void ad_hknight_magica14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magica14, 2);
	// void() ad_hknight_magica14 =[ $magica14, ad_hknight_run1 ] {ad_ai_face();};
	QCPP_STATE(92.0f, G->ad_hknight_run1);
	QCPP_CALL(540082, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:286
void ad_hknight_magicb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb1, 2);
	// void() ad_hknight_magicb1 =[ $magicb1, ad_hknight_magicb2 ] {ad_ai_face();};
	QCPP_STATE(93.0f, G->ad_hknight_magicb2);
	QCPP_CALL(540085, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:287
void ad_hknight_magicb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb2, 2);
	// void() ad_hknight_magicb2 =[ $magicb2, ad_hknight_magicb3 ] {ad_ai_face();};
	QCPP_STATE(94.0f, G->ad_hknight_magicb3);
	QCPP_CALL(540088, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:288
void ad_hknight_magicb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb3, 2);
	// void() ad_hknight_magicb3 =[ $magicb3, ad_hknight_magicb4 ] {ad_ai_face();};
	QCPP_STATE(95.0f, G->ad_hknight_magicb4);
	QCPP_CALL(540091, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:289
void ad_hknight_magicb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb4, 2);
	// void() ad_hknight_magicb4 =[ $magicb4, ad_hknight_magicb5 ] {ad_ai_face();};
	QCPP_STATE(96.0f, G->ad_hknight_magicb5);
	QCPP_CALL(540094, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:290
void ad_hknight_magicb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb5, 2);
	// void() ad_hknight_magicb5 =[ $magicb5, ad_hknight_magicb6 ] {ad_ai_face();};
	QCPP_STATE(97.0f, G->ad_hknight_magicb6);
	QCPP_CALL(540097, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:291
void ad_hknight_magicb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb6, 2);
	// void() ad_hknight_magicb6 =[ $magicb6, ad_hknight_magicb7 ] {ad_ai_face();};
	QCPP_STATE(98.0f, G->ad_hknight_magicb7);
	QCPP_CALL(540100, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:292
void ad_hknight_magicb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb7, 4);
	bool t0;
	// void() ad_hknight_magicb7 =[ $magicb7, ad_hknight_magicb8 ] {
	QCPP_STATE(99.0f, G->ad_hknight_magicb8);
	// if (VR_AimCone_Wait(ad_hknight_magicb7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_hknight_magicb7.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot(-2.0f);
}

// ad/ad_mon_hknight.qc:295
void ad_hknight_magicb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb8, 3);
	// void() ad_hknight_magicb8 =[ $magicb8, ad_hknight_magicb9 ] {ad_hknight_shot(-1);};
	QCPP_STATE(100.0f, G->ad_hknight_magicb9);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(540114, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:296
void ad_hknight_magicb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb9, 3);
	// void() ad_hknight_magicb9 =[ $magicb9, ad_hknight_magicb10] {ad_hknight_shot(0);};
	QCPP_STATE(101.0f, G->ad_hknight_magicb10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(540118, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:297
void ad_hknight_magicb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb10, 3);
	// void() ad_hknight_magicb10 =[ $magicb10, ad_hknight_magicb11] {ad_hknight_shot(1);};
	QCPP_STATE(102.0f, G->ad_hknight_magicb11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(540122, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:298
void ad_hknight_magicb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb11, 3);
	// void() ad_hknight_magicb11 =[ $magicb11, ad_hknight_magicb12] {ad_hknight_shot(2);};
	QCPP_STATE(103.0f, G->ad_hknight_magicb12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(540126, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:299
void ad_hknight_magicb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb12, 3);
	// void() ad_hknight_magicb12 =[ $magicb12, ad_hknight_magicb13] {ad_hknight_shot(3);};
	QCPP_STATE(104.0f, G->ad_hknight_magicb13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(540130, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:300
void ad_hknight_magicb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicb13, 2);
	// void() ad_hknight_magicb13 =[ $magicb13, ad_hknight_run1] {ad_ai_face();};
	QCPP_STATE(105.0f, G->ad_hknight_run1);
	QCPP_CALL(540133, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:304
void ad_hknight_magicc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc1, 2);
	// void() ad_hknight_magicc1 =[ $magicc1, ad_hknight_magicc2 ] {ad_ai_face();};
	QCPP_STATE(155.0f, G->ad_hknight_magicc2);
	QCPP_CALL(540136, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:305
void ad_hknight_magicc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc2, 2);
	// void() ad_hknight_magicc2 =[ $magicc2, ad_hknight_magicc3 ] {ad_ai_face();};
	QCPP_STATE(156.0f, G->ad_hknight_magicc3);
	QCPP_CALL(540139, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:306
void ad_hknight_magicc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc3, 2);
	// void() ad_hknight_magicc3 =[ $magicc3, ad_hknight_magicc4 ] {ad_ai_face();};
	QCPP_STATE(157.0f, G->ad_hknight_magicc4);
	QCPP_CALL(540142, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:307
void ad_hknight_magicc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc4, 2);
	// void() ad_hknight_magicc4 =[ $magicc4, ad_hknight_magicc5 ] {ad_ai_face();};
	QCPP_STATE(158.0f, G->ad_hknight_magicc5);
	QCPP_CALL(540145, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:308
void ad_hknight_magicc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc5, 2);
	// void() ad_hknight_magicc5 =[ $magicc5, ad_hknight_magicc6 ] {ad_ai_face();};
	QCPP_STATE(159.0f, G->ad_hknight_magicc6);
	QCPP_CALL(540148, 0, qct::ad_ai_face);
}

// ad/ad_mon_hknight.qc:309
void ad_hknight_magicc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc6, 4);
	bool t0;
	// void() ad_hknight_magicc6 =[ $magicc6, ad_hknight_magicc7 ] {
	QCPP_STATE(160.0f, G->ad_hknight_magicc7);
	// if (VR_AimCone_Wait(ad_hknight_magicc6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_hknight_magicc6.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot(-2.0f);
}

// ad/ad_mon_hknight.qc:312
void ad_hknight_magicc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc7, 3);
	// void() ad_hknight_magicc7 =[ $magicc7, ad_hknight_magicc8 ] {ad_hknight_shot(-1);};
	QCPP_STATE(161.0f, G->ad_hknight_magicc8);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(540162, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:313
void ad_hknight_magicc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc8, 3);
	// void() ad_hknight_magicc8 =[ $magicc8, ad_hknight_magicc9 ] {ad_hknight_shot(0);};
	QCPP_STATE(162.0f, G->ad_hknight_magicc9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(540166, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:314
void ad_hknight_magicc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc9, 3);
	// void() ad_hknight_magicc9 =[ $magicc9, ad_hknight_magicc10] {ad_hknight_shot(1);};
	QCPP_STATE(163.0f, G->ad_hknight_magicc10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(540170, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:315
void ad_hknight_magicc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc10, 3);
	// void() ad_hknight_magicc10 =[ $magicc10, ad_hknight_magicc11] {ad_hknight_shot(2);};
	QCPP_STATE(164.0f, G->ad_hknight_magicc11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(540174, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:316
void ad_hknight_magicc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_magicc11, 3);
	// void() ad_hknight_magicc11 =[ $magicc11, ad_hknight_run1] {ad_hknight_shot(3);};
	QCPP_STATE(165.0f, G->ad_hknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(540178, 1, qct::ad_hknight_shot);
}

// ad/ad_mon_hknight.qc:322
void ad_hknight_create_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_create_attachment, 2);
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
		// self.ad_attachment.mdl = self.ad_weaponglow;
		Ent (self->ad_attachment).set (&qfields::mdl, self->ad_weaponglow);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), E(self->ad_attachment)->mdl.bits ());
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
	}
	// };
}

// ad/ad_mon_hknight.qc:338
void ad_hknight_remove_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_remove_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		Ent (self->ad_attachment).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// ad/ad_mon_hknight.qc:347
void ad_hknight_pointfire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointfire, 3);
	float t6;
	int t7;
	glm::vec3 ad_hkp_start, ad_hkp_rand, ad_hkp_end, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.t_width < time) {
	if (E(G->self)->t_width < G->time)
	{
		// sound (self, ad_CHAN_WEAPON, "weapons/lhit.wav", 0.75, ad_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(57012, "weapons/lhit.wav"), 0.75f, G->VR_ATT_DAGGER_);
		// self.t_width = time + 0.6;
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	// self.frame = self.frame + self.ad_pos3_z;
	t6 = E(G->self)->frame + E(G->self)->ad_pos3.z;
	game::self ().set (&qfields::frame, t6);
	// if (self.frame < self.ad_pos3_x) self.frame = self.ad_pos3_y;
	if (E(G->self)->frame < E(G->self)->ad_pos3.x)
	{
		game::self ().set (&qfields::frame, E(G->self)->ad_pos3.y);
	}
	// if (self.frame > self.ad_pos3_y) self.frame = self.ad_pos3_x;
	if (E(G->self)->frame > E(G->self)->ad_pos3.y)
	{
		game::self ().set (&qfields::frame, E(G->self)->ad_pos3.x);
	}
	// self.ideal_yaw = vectoyaw(self.ad_movetarget.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->ad_movetarget)->origin - E(G->self)->origin);
	game::self ().set (&qfields::ideal_yaw, F(OFS_RETURN));
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_hkp_start = v_forward*self.pos1_x + v_right*self.pos1_y + v_up*self.pos1_z;
	v0 = G->v_forward * E(G->self)->pos1.x;
	v0 = v0 + (G->v_right * E(G->self)->pos1.y);
	ad_hkp_start = v0 + (G->v_up * E(G->self)->pos1.z);
	// ad_hkp_rand = v_forward * (self.pos2_x * random());
	t6 = E(G->self)->pos2.x;
	t6 = t6 * qbi::random();
	ad_hkp_rand = G->v_forward * t6;
	// ad_hkp_rand = ad_hkp_rand + v_right * (self.pos2_y * random());
	t6 = E(G->self)->pos2.y;
	t6 = t6 * qbi::random();
	ad_hkp_rand = ad_hkp_rand + (G->v_right * t6);
	// ad_hkp_rand = ad_hkp_rand + v_up * (self.pos2_z * random());
	t6 = E(G->self)->pos2.z;
	t6 = t6 * qbi::random();
	ad_hkp_rand = ad_hkp_rand + (G->v_up * t6);
	// ad_hkp_start = ad_hkp_start + self.origin + ad_hkp_rand;
	ad_hkp_start = (ad_hkp_start + E(G->self)->origin) + ad_hkp_rand;
	// if (self.t_length > 0) {
	if (E(G->self)->t_length > 0.0f)
	{
		// ad_hkp_end = ad_vecrand(0,self.t_length,1);
		ad_hkp_end = qc::ad_vecrand(0.0f, E(G->self)->t_length, 1.0f);
		// ad_hkp_end = ad_hkp_end + self.ad_movetarget.origin;
		ad_hkp_end = ad_hkp_end + E(E(G->self)->ad_movetarget)->origin;
		// else ad_hkp_end = self.ad_movetarget.origin;
	}
	else
	{
		ad_hkp_end = E(E(G->self)->ad_movetarget)->origin;
		// if (self.ad_attachment) {
	}
	if (E(G->self)->ad_attachment)
	{
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, E(G->self)->ad_attachment.bits (), E(G->self)->origin);
		// self.ad_attachment.frame = self.frame;
		Ent (E(G->self)->ad_attachment).set (&qfields::frame, E(G->self)->frame);
		// self.ad_attachment.angles = self.angles;
		Ent (E(G->self)->ad_attachment).set (&qfields::angles, E(G->self)->angles);
		// self.ad_attachment.alpha = self.ad_attachment.alpha + random();
		t6 = E(G->self)->ad_attachment.bits ();
		t7 = QI(E(E(G->self)->ad_attachment)->alpha);
		t7 = QI(QF(t7) + qbi::random());
		Ent (QI(t6)).set (&qfields::alpha, QF(t7));
		// if (self.ad_attachment.alpha > 1) self.ad_attachment.alpha = 0.01;
		if (E(E(G->self)->ad_attachment)->alpha > 1.0f)
		{
			Ent (E(G->self)->ad_attachment).set (&qfields::alpha, 0.00999999978f);
		}
		// self.lip = self.ad_attachment.skin + 1;
		game::self ().set (&qfields::lip, E(E(G->self)->ad_attachment)->skin + 1.0f);
		// if (self.lip > 3) self.lip = 0;
		if (E(G->self)->lip > 3.0f)
		{
			game::self ().set (&qfields::lip, 0.0f);
		}
		// self.ad_attachment.skin = self.lip;
		Ent (E(G->self)->ad_attachment).set (&qfields::skin, E(G->self)->lip);
		// ad_particle_explode(ad_hkp_start, 2, 1, ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_LOSTUP);
		qc::ad_particle_explode(ad_hkp_start, 2.0f, 1.0f, G->FL_CLIENT_, G->QVR_VRBITS0_HANDSTRACKED_);
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_x);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_start.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_y);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_start.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_z);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_start.z);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_x);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_end.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_y);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_end.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_z);
	qc::WriteCoord(G->cVR_OffHand, ad_hkp_end.z);
	// if (self.dmg > 0)
	if (E(G->self)->dmg > 0.0f)
	{
		// ad_LightningDamage (ad_hkp_start, ad_hkp_end, self, self.dmg);
		qc::ad_LightningDamage(ad_hkp_start, ad_hkp_end, G->self.ofs (), E(G->self)->dmg);
	}
	// self.think = self.ad_th_run;
	game::self ().set (&qfields::think, E(G->self)->ad_th_run);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_hknight.qc:425
void ad_hknight_pointsetup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointsetup, 4);
	int t0;
	// self.ad_movetarget = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, E(G->self)->target.bits ());
	game::self ().set (&qfields::ad_movetarget, Ent (I(OFS_RETURN)));
	// if (!self.ad_movetarget) {
	if (!E(G->self)->ad_movetarget)
	{
		// dprint("\b[HKNIGHT]\b Pointing knight invalid target!\n");
		QBUILTIN(qb::dprint, QSTR(68715, "......... Pointing knight invalid target!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.ad_finaldest_x = self.ad_pain_flinch;
	QSETF(G->self, fld::ad_finaldest_x, 540413, E(G->self)->ad_pain_flinch);
	// self.ad_finaldest_y = self.ad_pain_timeout;
	QSETF(G->self, fld::ad_finaldest_y, 540416, E(G->self)->ad_pain_timeout);
	// self.ad_pain_flinch = self.ad_pain_timeout = 0;
	game::self ().set (&qfields::ad_pain_timeout, 0.0f);
	game::self ().set (&qfields::ad_pain_flinch, 0.0f);
	// self.ad_pain_finished = self.ad_pain_ignore = 0;
	game::self ().set (&qfields::ad_pain_ignore, 0.0f);
	game::self ().set (&qfields::ad_pain_finished, 0.0f);
	// self.ad_infightextra = self.ad_noinfighting = 0;
	game::self ().set (&qfields::ad_noinfighting, 0.0f);
	game::self ().set (&qfields::ad_infightextra, 0.0f);
	// self.flags = self.flags - (self.flags & ad_FL_MONSTER);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_));
	game::self ().set (&qfields::flags, QF(t0));
	// self.enemy = world;
	game::self ().set (&qfields::enemy, G->world);
	// ad_hknight_create_attachment();
	qc::ad_hknight_create_attachment();
	// self.ad_th_run();
	QCALLD(E(G->self)->ad_th_run);
	// };
}

// ad/ad_mon_hknight.qc:453
void ad_hknight_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain1, 2);
	// void() ad_hknight_pain1 =[ $pain1,  ad_hknight_pain2 ] {};
	QCPP_STATE(37.0f, G->ad_hknight_pain2);
}

// ad/ad_mon_hknight.qc:454
void ad_hknight_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain2, 2);
	// void() ad_hknight_pain2 =[ $pain2,  ad_hknight_pain3 ] {};
	QCPP_STATE(38.0f, G->ad_hknight_pain3);
}

// ad/ad_mon_hknight.qc:455
void ad_hknight_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain3, 2);
	// void() ad_hknight_pain3 =[ $pain3,  ad_hknight_pain4 ] {};
	QCPP_STATE(39.0f, G->ad_hknight_pain4);
}

// ad/ad_mon_hknight.qc:456
void ad_hknight_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain4, 2);
	// void() ad_hknight_pain4 =[ $pain4,  ad_hknight_pain5 ] {};
	QCPP_STATE(40.0f, G->ad_hknight_pain5);
}

// ad/ad_mon_hknight.qc:457
void ad_hknight_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain5, 2);
	// void() ad_hknight_pain5 =[ $pain5,  ad_hknight_run1 ] {};
	QCPP_STATE(41.0f, G->ad_hknight_run1);
}

// ad/ad_mon_hknight.qc:461
void ad_hknight_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain, 3);
	const Ent self = game::self ();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_hknight_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_hknight_pain1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.5;
			self.set (&qfields::ad_pain_finished, G->time + 0.5f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_hknight_pain1 ();
			qc::ad_hknight_pain1();
		}
		// };
	}
}

// ad/ad_mon_hknight.qc:479
void ad_hknight_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die1, 3);
	// void() ad_hknight_die1 =[ $death1, ad_hknight_die2 ] {ad_ai_forward(10);};
	QCPP_STATE(42.0f, G->ad_hknight_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(540481, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hknight.qc:480
void ad_hknight_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die2, 2);
	// void() ad_hknight_die2 =[ $death2, ad_hknight_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	QCPP_STATE(43.0f, G->ad_hknight_die3);
	QCPP_CALL(540484, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(540486, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hknight.qc:481
void ad_hknight_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die3, 2);
	// void() ad_hknight_die3 =[ $death3, ad_hknight_die4 ] {ad_monster_check_gib();
	QCPP_STATE(44.0f, G->ad_hknight_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward(7.0f);
}

// ad/ad_mon_hknight.qc:483
void ad_hknight_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die4, 2);
	// void() ad_hknight_die4 =[ $death4, ad_hknight_die5 ] {};
	QCPP_STATE(45.0f, G->ad_hknight_die5);
}

// ad/ad_mon_hknight.qc:484
void ad_hknight_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die5, 2);
	// void() ad_hknight_die5 =[ $death5, ad_hknight_die6 ] {};
	QCPP_STATE(46.0f, G->ad_hknight_die6);
}

// ad/ad_mon_hknight.qc:485
void ad_hknight_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die6, 2);
	// void() ad_hknight_die6 =[ $death6, ad_hknight_die7 ] {};
	QCPP_STATE(47.0f, G->ad_hknight_die7);
}

// ad/ad_mon_hknight.qc:486
void ad_hknight_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die7, 2);
	// void() ad_hknight_die7 =[ $death7, ad_hknight_die8 ] {};
	QCPP_STATE(48.0f, G->ad_hknight_die8);
}

// ad/ad_mon_hknight.qc:487
void ad_hknight_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die8, 3);
	// void() ad_hknight_die8 =[ $death8, ad_hknight_die9 ] {ad_ai_forward(10);};
	QCPP_STATE(49.0f, G->ad_hknight_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(540505, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hknight.qc:488
void ad_hknight_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die9, 3);
	// void() ad_hknight_die9 =[ $death9, ad_hknight_die10 ] {ad_ai_forward(11);};
	QCPP_STATE(50.0f, G->ad_hknight_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(540509, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hknight.qc:489
void ad_hknight_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die10, 2);
	// void() ad_hknight_die10 =[ $death10, ad_hknight_die11 ] {};
	QCPP_STATE(51.0f, G->ad_hknight_die11);
}

// ad/ad_mon_hknight.qc:490
void ad_hknight_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die11, 2);
	// void() ad_hknight_die11 =[ $death11, ad_hknight_die12 ] {ad_monster_death_postcheck();};
	QCPP_STATE(52.0f, G->ad_hknight_die12);
	QCPP_CALL(540514, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_hknight.qc:491
void ad_hknight_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die12, 2);
	// void() ad_hknight_die12 =[ $death12, ad_hknight_die12 ] {ad_monster_deadbody_check();};
	QCPP_STATE(53.0f, G->ad_hknight_die12);
	QCPP_CALL(540517, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_hknight.qc:494
void ad_hknight_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb1, 2);
	// void() ad_hknight_dieb1 =[ $deathb1, ad_hknight_dieb2 ] {};
	QCPP_STATE(54.0f, G->ad_hknight_dieb2);
}

// ad/ad_mon_hknight.qc:495
void ad_hknight_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb2, 2);
	// void() ad_hknight_dieb2 =[ $deathb2, ad_hknight_dieb3 ] {ad_monster_check_gib();};
	QCPP_STATE(55.0f, G->ad_hknight_dieb3);
	QCPP_CALL(540522, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_hknight.qc:496
void ad_hknight_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb3, 2);
	// void() ad_hknight_dieb3 =[ $deathb3, ad_hknight_dieb4 ] {ad_monster_check_gib();
	QCPP_STATE(56.0f, G->ad_hknight_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_hknight.qc:498
void ad_hknight_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb4, 2);
	// void() ad_hknight_dieb4 =[ $deathb4, ad_hknight_dieb5 ] {};
	QCPP_STATE(57.0f, G->ad_hknight_dieb5);
}

// ad/ad_mon_hknight.qc:499
void ad_hknight_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb5, 2);
	// void() ad_hknight_dieb5 =[ $deathb5, ad_hknight_dieb6 ] {};
	QCPP_STATE(58.0f, G->ad_hknight_dieb6);
}

// ad/ad_mon_hknight.qc:500
void ad_hknight_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb6, 2);
	// void() ad_hknight_dieb6 =[ $deathb6, ad_hknight_dieb7 ] {};
	QCPP_STATE(59.0f, G->ad_hknight_dieb7);
}

// ad/ad_mon_hknight.qc:501
void ad_hknight_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb7, 2);
	// void() ad_hknight_dieb7 =[ $deathb7, ad_hknight_dieb8 ] {};
	QCPP_STATE(60.0f, G->ad_hknight_dieb8);
}

// ad/ad_mon_hknight.qc:502
void ad_hknight_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb8, 2);
	// void() ad_hknight_dieb8 =[ $deathb8, ad_hknight_dieb9 ] {ad_monster_death_postcheck();};
	QCPP_STATE(61.0f, G->ad_hknight_dieb9);
	QCPP_CALL(540538, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_hknight.qc:503
void ad_hknight_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_dieb9, 2);
	// void() ad_hknight_dieb9 =[ $deathb9, ad_hknight_dieb9 ] {ad_monster_deadbody_check();};
	QCPP_STATE(62.0f, G->ad_hknight_dieb9);
	QCPP_CALL(540541, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_hknight.qc:507
void ad_hknight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_hknight_remove_attachment();
	qc::ad_hknight_remove_attachment();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_death_sound.bits ()), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_hknight_die1 (); // Forward - standard
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_hknight_die1();
			// };
			return;
		}
		// else ad_hknight_dieb1 ();     // Backward - standard
		qc::ad_hknight_dieb1();
	}
	// };
}

// ad/ad_mon_hknight.qc:523
void ad_hknight_sword_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_sword_sound, 1);
	const Ent self = game::self ();
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.25f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68693, "weapons/sword1a.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.5f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68716, "weapons/sword2a.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.75f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68694, "weapons/sword1b.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68717, "weapons/sword2b.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_hknight.qc:535
void ad_hknight_aistates ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_aistates, 17);
	const Ent self = game::self ();
	// self.ad_th_stand = ad_hknight_stand1;  // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_hknight_stand1);
	// self.ad_th_walk = ad_hknight_walk1;  // Walking
	self.set (&qfields::ad_th_walk, G->ad_hknight_walk1);
	// self.ad_th_run = ad_hknight_run1;   // Running
	self.set (&qfields::ad_th_run, G->ad_hknight_run1);
	// self.ad_th_melee = ad_hknight_melee;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_hknight_melee);
	// self.ad_th_missile = ad_hknight_magicc1; // Fire spikes
	self.set (&qfields::ad_th_missile, G->ad_hknight_magicc1);
	// self.ad_th_charge = ad_hknight_char_a1; // Run + melee
	self.set (&qfields::ad_th_charge, G->ad_hknight_char_a1);
	// self.ad_th_pain = ad_hknight_pain;  // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_hknight_pain);
	// self.ad_th_die = ad_hknight_die;   // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_hknight_die);
	// };
}

// ad/ad_mon_hknight.qc:548
void ad_hknight_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_wakeup, 3);
	const Ent self = game::self ();
	// if (self.health < 0) return;  // Check for sudden death!
	if (self->health < 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // no re-trigger
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_spawnstatue = ad_FALSE;   // No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// ad_hknight_aistates();     // Restore AI state functions
	qc::ad_hknight_aistates();
	// ad_monster_targets();     // Check for targets
	qc::ad_monster_targets();
	// };
}

// ad/ad_mon_hknight.qc:563
void ad_hknight_pointwakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointwakeup, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.health = self.max_health = self.ad_reset_health;
	t0 = self->ad_reset_health;
	self.set (&qfields::max_health, t0);
	self.set (&qfields::health, t0);
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(self->ad_target2, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.ad_target2, self.enemy);
		qc::ad_trigger_strs(QI(self->ad_target2.bits ()), QI(self->enemy.bits ()));
		// self.ad_target2 = "";  // Trigger once
		self.set (&qfields::ad_target2, game::Str (QSTR(53425, "")));
	}
	// self.ad_pain_flinch = self.ad_finaldest_x;
	self.set (&qfields::ad_pain_flinch, self->ad_finaldest.x);
	// self.ad_pain_timeout = self.ad_finaldest_y;
	self.set (&qfields::ad_pain_timeout, self->ad_finaldest.y);
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// self.flags = self.flags | ad_FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// if (self.spawnflags & ad_MON_STATUE) self.ad_resist_nails = 0.2;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_resist_nails, 0.200000003f);
	}
	// ad_hknight_remove_attachment();  // Remove glowing sword
	qc::ad_hknight_remove_attachment();
	// ad_hknight_aistates();     // Restore AI state functions
	qc::ad_hknight_aistates();
	// if (self.enemy) {
	if (self->enemy)
	{
		// ad_monster_sightsound();   // Sword sounds!
		qc::ad_monster_sightsound();
		// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and targets
		qc::ad_FoundHuntTarget(G->TRUE_);
		// self.think = self.ad_th_run;  // Move to running
		self.set (&qfields::think, self->ad_th_run);
		// else self.think = self.ad_th_stand; // Stand around
	}
	else
	{
		self.set (&qfields::think, self->ad_th_stand);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_hknight.qc:599
void ad_hknight_pointpain (int, int ad_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointpain, 5);
	const Ent self = game::self ();
	// self.ad_pain_finished = 0;
	self.set (&qfields::ad_pain_finished, 0.0f);
	// if (!(ad_attacker.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_attacker)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// self.enemy = ad_attacker;
	self.set (&qfields::enemy, Ent (ad_attacker));
	// ad_hknight_pointwakeup();
	qc::ad_hknight_pointwakeup();
	// };
}

// ad/ad_mon_hknight.qc:610
void ad_hknight_pointuse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointuse, 2);
	const Ent self = game::self ();
	// if (self.enemy) return;
	if (self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_activator.items & ad_IT_INVISIBILITY) return;
	if ((float)((int)E(G->ad_activator)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return;
	}
	// if (ad_activator.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E(G->ad_activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;
	self.set (&qfields::use, G->ad_SUB_Null);
	// if (ad_activator.flags & ad_FL_CLIENT) self.enemy = ad_activator;
	if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::enemy, G->ad_activator);
		// else self.enemy = world;
	}
	else
	{
		self.set (&qfields::enemy, G->world);
		// ad_hknight_pointwakeup();
	}
	qc::ad_hknight_pointwakeup();
	// };
}

// ad/ad_mon_hknight.qc:629
void ad_monster_hell_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hell_knight, 1);
	float t0;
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
	// self.mdl = "progs/mon_hknight.mdl";   // Original ID Knight + extra skins
	game::self ().set (&qfields::mdl, game::Str (QSTR(68581, "progs/mon_hknight.mdl")));
	// self.ad_headmdl = "progs/h_hellkn.mdl";
	game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(53710, "progs/h_hellkn.mdl")));
	// self.ad_gib1mdl = "progs/w_hknightsword.mdl"; // Unique sword
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(68718, "progs/w_hknightsword.mdl")));
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(68455, "progs/gib_knfoot_l.mdl")));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(68456, "progs/gib_knfoot_r.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_HKN);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_HKN);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib3mdl.bits ());
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	game::self ().set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// precache_sound ("hknight/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55561, "hknight/attack1.wav"));
	// precache_sound ("hknight/hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55564, "hknight/hit.wav"));
	// if (self.spawnflags & ad_MON_STATUE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_idle_sound = "statue/idle1.wav";
		game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(68719, "statue/idle1.wav")));
		// self.ad_idle_sound2 = "statue/idle2.wav";
		game::self ().set (&qfields::ad_idle_sound2, game::Str (QSTR(68720, "statue/idle2.wav")));
		// self.ad_idle_soundcom = "statue/comidle.wav";
		game::self ().set (&qfields::ad_idle_soundcom, game::Str (QSTR(68721, "statue/comidle.wav")));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
		// precache_sound (self.ad_idle_sound2);
		QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound2.bits ());
		// precache_sound (self.ad_idle_soundcom);
		QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_soundcom.bits ());
		// self.ad_sight_sound = "statue/sight.wav";
		game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(68722, "statue/sight.wav")));
		// self.ad_pain_sound = "statue/hurt.wav";
		game::self ().set (&qfields::ad_pain_sound, game::Str (QSTR(68723, "statue/hurt.wav")));
		// self.ad_death_sound = "statue/death.wav";
		game::self ().set (&qfields::ad_death_sound, game::Str (QSTR(61969, "statue/death.wav")));
		// self.ad_gib1skin = 1;     // Stoney sword
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
		// ad_precache_stonegibs();    // Cache gib models
		qc::ad_precache_stonegibs();
		// self.ad_gibtype = ad_GIBTYPE_STONE;  // Stoney gibs!
		game::self ().set (&qfields::ad_gibtype, G->TRUE_);
		// self.ad_gib2mdl = self.ad_gib3mdl = ad_string_null;
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
		// else {
		// self.ad_idle_sound = "hknight/idle.wav";
	}
	else
	{
		game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(55566, "hknight/idle.wav")));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
		// self.ad_sight_sound = "hknight/sight1.wav";
		game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(53639, "hknight/sight1.wav")));
		// self.ad_pain_sound = "hknight/pain1.wav";
		game::self ().set (&qfields::ad_pain_sound, game::Str (QSTR(55563, "hknight/pain1.wav")));
		// self.ad_death_sound = "hknight/death1.wav";
		game::self ().set (&qfields::ad_death_sound, game::Str (QSTR(55562, "hknight/death1.wav")));
		// if (self.ad_poisonous) {
		if (E(G->self)->ad_poisonous != 0.0f)
		{
			// ad_precache_poisongibs();   // precache gibs
			qc::ad_precache_poisongibs();
			// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
			game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
			// precache_model (ad_MODEL_PROJ_HKNGRN);
			QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_HKNGRN);
		}
		// precache_sound (self.ad_sight_sound);
	}
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound.bits ());
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_pain_sound.bits ());
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_death_sound.bits ());
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = ad_HP_MONHELLK;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_THROW_MISSILE_SPEED_);
	}
	// self.ad_gibhealth = -40;     // Not easy to gib
	game::self ().set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = ad_FALSE;     // Still in one piece
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 40;     // Medium pain threshold
	game::self ().set (&qfields::ad_pain_flinch, 40.0f);
	// self.ad_pain_timeout = 1.5;    // Higher than a knight
	game::self ().set (&qfields::ad_pain_timeout, 1.5f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;   // Heavy player
	game::self ().set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_meleeattack = rint(random()*3); // randomize last melee attack
	F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
	game::self ().set (&qfields::ad_meleeattack, F(OFS_RETURN));
	// self.ad_th_die = ad_hknight_die;    // Face meets floor
	game::self ().set (&qfields::ad_th_die, G->ad_hknight_die);
	// self.ad_deathstring = " was slain by a Hell Knight\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(68724, " was slain by a Hell Knight\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.spawnflags & ad_MON_POINT_KNIGHT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// self.ad_weaponglow = "progs/mon_hknight_glow.mdl";
		game::self ().set (&qfields::ad_weaponglow, game::Str (QSTR(68725, "progs/mon_hknight_glow.mdl")));
		// precache_model (self.ad_weaponglow); // Glowing magical swords
		QBUILTIN(qb::precache_model, E(G->self)->ad_weaponglow.bits ());
		// if (self.spawnflags & ad_MON_STATUE) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
			game::self ().set (&qfields::ad_classgroup, G->ad_CG_STONE);
			// self.skin = self.ad_exactskin = 1; // Stone skin
			game::self ().set (&qfields::ad_exactskin, 1.0f);
			game::self ().set (&qfields::skin, 1.0f);
			// self.ad_pain_flinch = 60;   // Higher resistance
			game::self ().set (&qfields::ad_pain_flinch, 60.0f);
			// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
			game::self ().set (&qfields::ad_pain_longanim, 0.0f);
			// self.ad_pain_timeout = 2;   // high pain threshold
			game::self ().set (&qfields::ad_pain_timeout, 2.0f);
			// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
			game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
		}
		// self.ad_th_stand = ad_hknight_pointsetup; // Find target before shoot
		game::self ().set (&qfields::ad_th_stand, G->ad_hknight_pointsetup);
		// self.ad_th_run = ad_hknight_pointfire; // Keep Looping
		game::self ().set (&qfields::ad_th_run, G->ad_hknight_pointfire);
		// self.ad_th_pain = ad_hknight_pointpain; // Release from pointing
		game::self ().set (&qfields::ad_th_pain, G->ad_hknight_pointpain);
		// self.ad_think1 = ad_hknight_pointuse;  // Special trigger event
		game::self ().set (&qfields::ad_think1, G->ad_hknight_pointuse);
		// self.ad_reset_health = self.health; // Save for later
		game::self ().set (&qfields::ad_reset_health, E(G->self)->health);
		// self.health = ad_MEGADEATH;   // Should be impossible to kill
		game::self ().set (&qfields::health, G->ad_MEGADEATH);
		// if (self.t_length < 0) self.t_length = 5; // Random target factor
		if (E(G->self)->t_length < 0.0f)
		{
			game::self ().set (&qfields::t_length, 5.0f);
		}
		// if (self.dmg < 0) self.dmg = 5;    // Contact damage
		if (E(G->self)->dmg < 0.0f)
		{
			game::self ().set (&qfields::dmg, 5.0f);
		}
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '20 0 24';
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f;
		if (QI(t0))
		{
			game::self ().set (&qfields::pos1, glm::vec3(20.0f, 0.0f, 24.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '30 0 2';
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f;
		if (QI(t0))
		{
			game::self ().set (&qfields::pos2, glm::vec3(30.0f, 0.0f, 2.0f));
		}
		// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '98 103 1';
		t0 = qc::ad_CheckZeroVector(E(G->self)->ad_pos3) != 0.0f;
		if (QI(t0))
		{
			game::self ().set (&qfields::ad_pos3, glm::vec3(98.0f, 103.0f, 1.0f));
		}
		// else if (self.spawnflags & ad_MON_STATUE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_STONE);
		// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous and stone!
		game::self ().set (&qfields::ad_poisonous, 0.0f);
		// self.ad_resist_nails = 0.5;  // Tough skin for nails
		game::self ().set (&qfields::ad_resist_nails, 0.5f);
		// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
		game::self ().set (&qfields::ad_reflectnails, G->TRUE_);
		// self.skin = self.ad_exactskin = 1; // Stone skin
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		game::self ().set (&qfields::skin, 1.0f);
		// self.ad_pain_flinch = 60;   // Higher resistance
		game::self ().set (&qfields::ad_pain_flinch, 60.0f);
		// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
		game::self ().set (&qfields::ad_pain_longanim, 0.0f);
		// self.ad_pain_timeout = 2;   // high pain threshold
		game::self ().set (&qfields::ad_pain_timeout, 2.0f);
		// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
		game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
		// self.ad_deathstring = " was smashed by a Stone Hell Knight\n";
		game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(68735, " was smashed by a Stone Hell Knight\n")));
		// if (self.spawnflags & ad_MON_NOTFROZEN) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.spawnflags = self.spawnflags - ad_MON_STATUE;
			game::self ().set (&qfields::spawnflags, E(G->self)->spawnflags - G->VR_ATT_DAGGER_);
			// ad_hknight_aistates();   // setup AI state functions
			qc::ad_hknight_aistates();
			// else {
			// self.ad_spawnstatue = ad_TRUE;  // Start as a statue
		}
		else
		{
			game::self ().set (&qfields::ad_spawnstatue, G->TRUE_);
			// self.ad_th_stand = ad_knight_statue; // Stone idle sound
			game::self ().set (&qfields::ad_th_stand, G->ad_knight_statue);
			// self.ad_think1 = ad_hknight_wakeup; // Wakeup function when triggered
			game::self ().set (&qfields::ad_think1, G->ad_hknight_wakeup);
			// if (!self.pos1_x) {
			if (!QI(E(G->self)->pos1.x))
			{
				// self.pos1_x = $w_attack1;  // Default pose (attacking)
				QSETF(G->self, fld::pos1, 540987, 133.0f);
				// self.pos1_y = $w_attack15;
				QSETF(G->self, fld::pos1_y, 540989, 147.0f);
			}
			// if (self.frame > 0) {
			if (E(G->self)->frame > 0.0f)
			{
				// self.pos1_x = self.pos1_y = self.frame;
				t0 = E(G->self)->frame;
				QSETF(G->self, fld::pos1_y, 540995, t0);
				QSETF(G->self, fld::pos1, 540997, t0);
			}
			// self.pos1_z = fabs(self.pos1_y - self.pos1_x);
			F(OFS_RETURN) = qbi::fabs(E(G->self)->pos1.y - E(G->self)->pos1.x);
			QSETF(G->self, fld::pos1_z, 541003, F(OFS_RETURN));
			// self.frame = self.pos1_x;  // Setup frame / pose
			game::self ().set (&qfields::frame, E(G->self)->pos1.x);
			// else {
			// self.ad_pain_longanim = ad_TRUE;  // can be chopped with shadow axe
		}
	}
	else
	{
		game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
		// self.ad_classgroup = ad_CG_DKNIGHT; // Classic tincan!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_DKNIGHT);
		// ad_hknight_aistates();    // setup AI state functions
		qc::ad_hknight_aistates();
		// self.ad_classtype = ad_CT_MONHELLK;
	}
	game::self ().set (&qfields::ad_classtype, G->VR_ESHOVE_DECEL_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_hknight.qc:836
void ad_monster_hell_pointknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hell_pointknight, 21);
	float t0;
	// self.spawnflags = self.spawnflags | ad_MON_POINT_KNIGHT;
	game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_NOTFROZEN);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	game::self ().set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SPAWN_ANGRY);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	game::self ().set (&qfields::spawnflags, t0);
	// self.ad_poisonous = ad_FALSE;   // Never poisonous
	game::self ().set (&qfields::ad_poisonous, 0.0f);
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[HKNIGHT]\b Pointing knight needs target!\n");
		QBUILTIN(qb::dprint, QSTR(68736, "......... Pointing knight needs target!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// else ad_monster_hell_knight();
	qc::ad_monster_hell_knight();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hknight_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand1 ();
	QCPP_DONEG();
}
void ad_hknight_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand2 ();
	QCPP_DONEG();
}
void ad_hknight_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand3 ();
	QCPP_DONEG();
}
void ad_hknight_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand4 ();
	QCPP_DONEG();
}
void ad_hknight_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand5 ();
	QCPP_DONEG();
}
void ad_hknight_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand6 ();
	QCPP_DONEG();
}
void ad_hknight_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand7 ();
	QCPP_DONEG();
}
void ad_hknight_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand8 ();
	QCPP_DONEG();
}
void ad_hknight_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_stand9 ();
	QCPP_DONEG();
}
void ad_hknight_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk1 ();
	QCPP_DONEG();
}
void ad_hknight_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk2 ();
	QCPP_DONEG();
}
void ad_hknight_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk3 ();
	QCPP_DONEG();
}
void ad_hknight_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk4 ();
	QCPP_DONEG();
}
void ad_hknight_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk5 ();
	QCPP_DONEG();
}
void ad_hknight_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk6 ();
	QCPP_DONEG();
}
void ad_hknight_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk7 ();
	QCPP_DONEG();
}
void ad_hknight_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk8 ();
	QCPP_DONEG();
}
void ad_hknight_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk9 ();
	QCPP_DONEG();
}
void ad_hknight_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk10 ();
	QCPP_DONEG();
}
void ad_hknight_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk11 ();
	QCPP_DONEG();
}
void ad_hknight_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk12 ();
	QCPP_DONEG();
}
void ad_hknight_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk13 ();
	QCPP_DONEG();
}
void ad_hknight_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk14 ();
	QCPP_DONEG();
}
void ad_hknight_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk15 ();
	QCPP_DONEG();
}
void ad_hknight_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk16 ();
	QCPP_DONEG();
}
void ad_hknight_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk17 ();
	QCPP_DONEG();
}
void ad_hknight_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk18 ();
	QCPP_DONEG();
}
void ad_hknight_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk19 ();
	QCPP_DONEG();
}
void ad_hknight_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_walk20 ();
	QCPP_DONEG();
}
void ad_CheckForCharge ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckForCharge ();
	QCPP_DONEG();
}
void ad_hknight_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run1 ();
	QCPP_DONEG();
}
void ad_hknight_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run2 ();
	QCPP_DONEG();
}
void ad_hknight_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run3 ();
	QCPP_DONEG();
}
void ad_hknight_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run4 ();
	QCPP_DONEG();
}
void ad_hknight_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run5 ();
	QCPP_DONEG();
}
void ad_hknight_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run6 ();
	QCPP_DONEG();
}
void ad_hknight_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run7 ();
	QCPP_DONEG();
}
void ad_hknight_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_run8 ();
	QCPP_DONEG();
}
void ad_hknight_char_a1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a1 ();
	QCPP_DONEG();
}
void ad_hknight_char_a2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a2 ();
	QCPP_DONEG();
}
void ad_hknight_char_a3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a3 ();
	QCPP_DONEG();
}
void ad_hknight_char_a4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a4 ();
	QCPP_DONEG();
}
void ad_hknight_char_a5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a5 ();
	QCPP_DONEG();
}
void ad_hknight_char_a6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a6 ();
	QCPP_DONEG();
}
void ad_hknight_char_a7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a7 ();
	QCPP_DONEG();
}
void ad_hknight_char_a8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a8 ();
	QCPP_DONEG();
}
void ad_hknight_char_a9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a9 ();
	QCPP_DONEG();
}
void ad_hknight_char_a10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a10 ();
	QCPP_DONEG();
}
void ad_hknight_char_a11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a11 ();
	QCPP_DONEG();
}
void ad_hknight_char_a12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a12 ();
	QCPP_DONEG();
}
void ad_hknight_char_a13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a13 ();
	QCPP_DONEG();
}
void ad_hknight_char_a14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a14 ();
	QCPP_DONEG();
}
void ad_hknight_char_a15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a15 ();
	QCPP_DONEG();
}
void ad_hknight_char_a16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_a16 ();
	QCPP_DONEG();
}
void ad_CheckContinueCharge ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckContinueCharge ();
	QCPP_DONEG();
}
void ad_hknight_char_b1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b1 ();
	QCPP_DONEG();
}
void ad_hknight_char_b2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b2 ();
	QCPP_DONEG();
}
void ad_hknight_char_b3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b3 ();
	QCPP_DONEG();
}
void ad_hknight_char_b4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b4 ();
	QCPP_DONEG();
}
void ad_hknight_char_b5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b5 ();
	QCPP_DONEG();
}
void ad_hknight_char_b6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_char_b6 ();
	QCPP_DONEG();
}
void ad_hknight_slice1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice1 ();
	QCPP_DONEG();
}
void ad_hknight_slice2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice2 ();
	QCPP_DONEG();
}
void ad_hknight_slice3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice3 ();
	QCPP_DONEG();
}
void ad_hknight_slice4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice4 ();
	QCPP_DONEG();
}
void ad_hknight_slice5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice5 ();
	QCPP_DONEG();
}
void ad_hknight_slice6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice6 ();
	QCPP_DONEG();
}
void ad_hknight_slice7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice7 ();
	QCPP_DONEG();
}
void ad_hknight_slice8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice8 ();
	QCPP_DONEG();
}
void ad_hknight_slice9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice9 ();
	QCPP_DONEG();
}
void ad_hknight_slice10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_slice10 ();
	QCPP_DONEG();
}
void ad_hknight_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash1 ();
	QCPP_DONEG();
}
void ad_hknight_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash2 ();
	QCPP_DONEG();
}
void ad_hknight_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash3 ();
	QCPP_DONEG();
}
void ad_hknight_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash4 ();
	QCPP_DONEG();
}
void ad_hknight_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash5 ();
	QCPP_DONEG();
}
void ad_hknight_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash6 ();
	QCPP_DONEG();
}
void ad_hknight_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash7 ();
	QCPP_DONEG();
}
void ad_hknight_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash8 ();
	QCPP_DONEG();
}
void ad_hknight_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash9 ();
	QCPP_DONEG();
}
void ad_hknight_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash10 ();
	QCPP_DONEG();
}
void ad_hknight_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_smash11 ();
	QCPP_DONEG();
}
void ad_hknight_watk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk1 ();
	QCPP_DONEG();
}
void ad_hknight_watk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk2 ();
	QCPP_DONEG();
}
void ad_hknight_watk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk3 ();
	QCPP_DONEG();
}
void ad_hknight_watk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk4 ();
	QCPP_DONEG();
}
void ad_hknight_watk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk5 ();
	QCPP_DONEG();
}
void ad_hknight_watk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk6 ();
	QCPP_DONEG();
}
void ad_hknight_watk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk7 ();
	QCPP_DONEG();
}
void ad_hknight_watk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk8 ();
	QCPP_DONEG();
}
void ad_hknight_watk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk9 ();
	QCPP_DONEG();
}
void ad_hknight_watk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk10 ();
	QCPP_DONEG();
}
void ad_hknight_watk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk11 ();
	QCPP_DONEG();
}
void ad_hknight_watk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk12 ();
	QCPP_DONEG();
}
void ad_hknight_watk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk13 ();
	QCPP_DONEG();
}
void ad_hknight_watk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk14 ();
	QCPP_DONEG();
}
void ad_hknight_watk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk15 ();
	QCPP_DONEG();
}
void ad_hknight_watk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk16 ();
	QCPP_DONEG();
}
void ad_hknight_watk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk17 ();
	QCPP_DONEG();
}
void ad_hknight_watk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk18 ();
	QCPP_DONEG();
}
void ad_hknight_watk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk19 ();
	QCPP_DONEG();
}
void ad_hknight_watk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk20 ();
	QCPP_DONEG();
}
void ad_hknight_watk21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk21 ();
	QCPP_DONEG();
}
void ad_hknight_watk22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_watk22 ();
	QCPP_DONEG();
}
void ad_hknight_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_melee ();
	QCPP_DONEG();
}
void ad_hknight_shot ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_shot (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_hknight_magica1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica1 ();
	QCPP_DONEG();
}
void ad_hknight_magica2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica2 ();
	QCPP_DONEG();
}
void ad_hknight_magica3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica3 ();
	QCPP_DONEG();
}
void ad_hknight_magica4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica4 ();
	QCPP_DONEG();
}
void ad_hknight_magica5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica5 ();
	QCPP_DONEG();
}
void ad_hknight_magica6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica6 ();
	QCPP_DONEG();
}
void ad_hknight_magica7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica7 ();
	QCPP_DONEG();
}
void ad_hknight_magica8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica8 ();
	QCPP_DONEG();
}
void ad_hknight_magica9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica9 ();
	QCPP_DONEG();
}
void ad_hknight_magica10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica10 ();
	QCPP_DONEG();
}
void ad_hknight_magica11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica11 ();
	QCPP_DONEG();
}
void ad_hknight_magica12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica12 ();
	QCPP_DONEG();
}
void ad_hknight_magica13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica13 ();
	QCPP_DONEG();
}
void ad_hknight_magica14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magica14 ();
	QCPP_DONEG();
}
void ad_hknight_magicb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb1 ();
	QCPP_DONEG();
}
void ad_hknight_magicb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb2 ();
	QCPP_DONEG();
}
void ad_hknight_magicb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb3 ();
	QCPP_DONEG();
}
void ad_hknight_magicb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb4 ();
	QCPP_DONEG();
}
void ad_hknight_magicb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb5 ();
	QCPP_DONEG();
}
void ad_hknight_magicb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb6 ();
	QCPP_DONEG();
}
void ad_hknight_magicb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb7 ();
	QCPP_DONEG();
}
void ad_hknight_magicb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb8 ();
	QCPP_DONEG();
}
void ad_hknight_magicb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb9 ();
	QCPP_DONEG();
}
void ad_hknight_magicb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb10 ();
	QCPP_DONEG();
}
void ad_hknight_magicb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb11 ();
	QCPP_DONEG();
}
void ad_hknight_magicb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb12 ();
	QCPP_DONEG();
}
void ad_hknight_magicb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicb13 ();
	QCPP_DONEG();
}
void ad_hknight_magicc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc1 ();
	QCPP_DONEG();
}
void ad_hknight_magicc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc2 ();
	QCPP_DONEG();
}
void ad_hknight_magicc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc3 ();
	QCPP_DONEG();
}
void ad_hknight_magicc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc4 ();
	QCPP_DONEG();
}
void ad_hknight_magicc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc5 ();
	QCPP_DONEG();
}
void ad_hknight_magicc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc6 ();
	QCPP_DONEG();
}
void ad_hknight_magicc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc7 ();
	QCPP_DONEG();
}
void ad_hknight_magicc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc8 ();
	QCPP_DONEG();
}
void ad_hknight_magicc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc9 ();
	QCPP_DONEG();
}
void ad_hknight_magicc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc10 ();
	QCPP_DONEG();
}
void ad_hknight_magicc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_magicc11 ();
	QCPP_DONEG();
}
void ad_hknight_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_create_attachment ();
	QCPP_DONEG();
}
void ad_hknight_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_remove_attachment ();
	QCPP_DONEG();
}
void ad_hknight_pointfire ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointfire ();
	QCPP_DONEG();
}
void ad_hknight_pointsetup ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointsetup ();
	QCPP_DONEG();
}
void ad_hknight_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain1 ();
	QCPP_DONEG();
}
void ad_hknight_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain2 ();
	QCPP_DONEG();
}
void ad_hknight_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain3 ();
	QCPP_DONEG();
}
void ad_hknight_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain4 ();
	QCPP_DONEG();
}
void ad_hknight_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain5 ();
	QCPP_DONEG();
}
void ad_hknight_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_hknight_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die1 ();
	QCPP_DONEG();
}
void ad_hknight_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die2 ();
	QCPP_DONEG();
}
void ad_hknight_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die3 ();
	QCPP_DONEG();
}
void ad_hknight_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die4 ();
	QCPP_DONEG();
}
void ad_hknight_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die5 ();
	QCPP_DONEG();
}
void ad_hknight_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die6 ();
	QCPP_DONEG();
}
void ad_hknight_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die7 ();
	QCPP_DONEG();
}
void ad_hknight_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die8 ();
	QCPP_DONEG();
}
void ad_hknight_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die9 ();
	QCPP_DONEG();
}
void ad_hknight_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die10 ();
	QCPP_DONEG();
}
void ad_hknight_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die11 ();
	QCPP_DONEG();
}
void ad_hknight_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die12 ();
	QCPP_DONEG();
}
void ad_hknight_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb1 ();
	QCPP_DONEG();
}
void ad_hknight_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb2 ();
	QCPP_DONEG();
}
void ad_hknight_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb3 ();
	QCPP_DONEG();
}
void ad_hknight_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb4 ();
	QCPP_DONEG();
}
void ad_hknight_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb5 ();
	QCPP_DONEG();
}
void ad_hknight_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb6 ();
	QCPP_DONEG();
}
void ad_hknight_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb7 ();
	QCPP_DONEG();
}
void ad_hknight_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb8 ();
	QCPP_DONEG();
}
void ad_hknight_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_dieb9 ();
	QCPP_DONEG();
}
void ad_hknight_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_die ();
	QCPP_DONEG();
}
void ad_hknight_sword_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_sword_sound ();
	QCPP_DONEG();
}
void ad_hknight_aistates ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_aistates ();
	QCPP_DONEG();
}
void ad_hknight_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_wakeup ();
	QCPP_DONEG();
}
void ad_hknight_pointwakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointwakeup ();
	QCPP_DONEG();
}
void ad_hknight_pointpain ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointpain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_hknight_pointuse ()
{
	float *const qg = qcvm->globals;
	qc::ad_hknight_pointuse ();
	QCPP_DONEG();
}
void ad_monster_hell_knight ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_hell_knight ();
	QCPP_DONEG();
}
void ad_monster_hell_pointknight ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_hell_pointknight ();
	QCPP_DONEG();
}
} // namespace qct
