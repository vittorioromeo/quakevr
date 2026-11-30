// ad_mon_minotaur.cpp -- the game code of QuakeC's ad/ad_mon_minotaur.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_minotaur.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_gargoyle.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_minotaur.h"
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
constexpr int classname = 28;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int vectoyaw = 12;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_mino_stand1 = 16654;
constexpr int ad_mino_stand2 = 16655;
constexpr int ad_mino_stand3 = 16656;
constexpr int ad_mino_stand4 = 16657;
constexpr int ad_mino_stand5 = 16658;
constexpr int ad_mino_stand6 = 16659;
constexpr int ad_mino_stand7 = 16660;
constexpr int ad_mino_stand8 = 16661;
constexpr int ad_mino_stand9 = 16662;
constexpr int ad_mino_stand10 = 16663;
constexpr int ad_mino_stand11 = 16664;
constexpr int ad_mino_stand12 = 16665;
constexpr int ad_mino_walk1 = 16666;
constexpr int ad_mino_walk2 = 16667;
constexpr int ad_mino_walk3 = 16668;
constexpr int ad_mino_walk4 = 16669;
constexpr int ad_mino_walk5 = 16670;
constexpr int ad_mino_walk6 = 16671;
constexpr int ad_mino_walk7 = 16672;
constexpr int ad_mino_walk8 = 16673;
constexpr int ad_mino_walk9 = 16674;
constexpr int ad_mino_walk10 = 16675;
constexpr int ad_mino_walk11 = 16676;
constexpr int ad_mino_walk12 = 16677;
constexpr int ad_mino_rage1 = 16678;
constexpr int ad_mino_rage2 = 16679;
constexpr int ad_mino_rage3 = 16680;
constexpr int ad_mino_rage4 = 16681;
constexpr int ad_mino_rage5 = 16682;
constexpr int ad_mino_rage6 = 16683;
constexpr int ad_mino_run1 = 16684;
constexpr int ad_mino_run2 = 16685;
constexpr int ad_mino_run3 = 16686;
constexpr int ad_mino_run4 = 16687;
constexpr int ad_mino_run5 = 16688;
constexpr int ad_mino_run6 = 16689;
constexpr int ad_mino_run7 = 16690;
constexpr int ad_mino_run8 = 16691;
constexpr int ad_mino_run9 = 16692;
constexpr int ad_mino_run10 = 16693;
constexpr int ad_mino_run11 = 16694;
constexpr int ad_mino_run12 = 16695;
constexpr int ad_mino_run = 16696;
constexpr int ad_mino_howl1 = 16697;
constexpr int ad_mino_howl2 = 16698;
constexpr int ad_mino_howl3 = 16699;
constexpr int ad_mino_howl4 = 16700;
constexpr int ad_mino_howl5 = 16701;
constexpr int ad_mino_howl6 = 16702;
constexpr int ad_mino_howl7 = 16703;
constexpr int ad_mino_howl8 = 16704;
constexpr int ad_mino_howl9 = 16705;
constexpr int ad_mino_howl10 = 16706;
constexpr int ad_mino_howl11 = 16707;
constexpr int ad_mino_howl12 = 16708;
constexpr int ad_mino_claw = 16709;
constexpr int ad_mino_slapL1 = 16710;
constexpr int ad_mino_slapL2 = 16711;
constexpr int ad_mino_slapL3 = 16712;
constexpr int ad_mino_slapL4 = 16713;
constexpr int ad_mino_slapL5 = 16714;
constexpr int ad_mino_slapL6 = 16715;
constexpr int ad_mino_slapR1 = 16716;
constexpr int ad_mino_slapR2 = 16717;
constexpr int ad_mino_slapR3 = 16718;
constexpr int ad_mino_slapR4 = 16719;
constexpr int ad_mino_slapR5 = 16720;
constexpr int ad_mino_slapR6 = 16721;
constexpr int ad_mino_gore1 = 16722;
constexpr int ad_mino_gore2 = 16723;
constexpr int ad_mino_gore3 = 16724;
constexpr int ad_mino_gore4 = 16725;
constexpr int ad_mino_gore5 = 16726;
constexpr int ad_mino_gore6 = 16727;
constexpr int ad_mino_melee = 16728;
constexpr int ad_mino_JumpTouch = 16729;
constexpr int ad_mino_jump1 = 16730;
constexpr int ad_mino_jump2 = 16731;
constexpr int ad_mino_jump3 = 16732;
constexpr int ad_mino_jump4 = 16733;
constexpr int ad_mino_jump5 = 16734;
constexpr int ad_mino_jump6 = 16735;
constexpr int ad_mino_jump7 = 16736;
constexpr int ad_mino_jump8 = 16737;
constexpr int ad_mino_jump10 = 16738;
constexpr int ad_mino_jump12 = 16739;
constexpr int ad_minotaur_skin_type = 16740;
constexpr int ad_minotaur_create_attachment = 16741;
constexpr int ad_minotaur_finish_attachment = 16742;
constexpr int ad_minotaur_remove_attachment = 16743;
constexpr int ad_minotaur_handball = 16744;
constexpr int ad_minotaur_hands = 16745;
constexpr int ad_minotaur_fire = 16746;
constexpr int ad_mino_magic1 = 16747;
constexpr int ad_mino_magic2 = 16748;
constexpr int ad_mino_magic3 = 16749;
constexpr int ad_mino_magic4 = 16750;
constexpr int ad_mino_magic5 = 16751;
constexpr int ad_mino_magic6 = 16752;
constexpr int ad_mino_magic7 = 16753;
constexpr int ad_mino_magic8 = 16754;
constexpr int ad_mino_magic9 = 16755;
constexpr int ad_mino_magic10 = 16756;
constexpr int ad_mino_magic11 = 16757;
constexpr int ad_mino_magic12 = 16758;
constexpr int ad_mino_magic13 = 16759;
constexpr int ad_mino_magic14 = 16760;
constexpr int ad_mino_magic15 = 16761;
constexpr int ad_mino_magic16 = 16762;
constexpr int ad_mino_sumeffect = 16763;
constexpr int ad_mino_sumball = 16764;
constexpr int ad_mino_summon1 = 16765;
constexpr int ad_mino_summon2 = 16766;
constexpr int ad_mino_summon3 = 16767;
constexpr int ad_mino_summon4 = 16768;
constexpr int ad_mino_summon5 = 16769;
constexpr int ad_mino_summon6 = 16770;
constexpr int ad_mino_summon7 = 16771;
constexpr int ad_mino_summon8 = 16772;
constexpr int ad_mino_summon9 = 16773;
constexpr int ad_mino_summon10 = 16774;
constexpr int ad_mino_summon11 = 16775;
constexpr int ad_mino_summon12 = 16776;
constexpr int ad_mino_summon13 = 16777;
constexpr int ad_mino_summon14 = 16778;
constexpr int ad_mino_summon15 = 16779;
constexpr int ad_mino_summon16 = 16780;
constexpr int ad_mino_summon17 = 16781;
constexpr int ad_mino_summon18 = 16782;
constexpr int ad_mino_magic = 16783;
constexpr int ad_mino_chargecheck = 16784;
constexpr int ad_mino_charge1 = 16785;
constexpr int ad_mino_charge2 = 16786;
constexpr int ad_mino_charge3 = 16787;
constexpr int ad_mino_charge4 = 16788;
constexpr int ad_mino_charge5 = 16789;
constexpr int ad_mino_charge6 = 16790;
constexpr int ad_mino_charge = 16791;
constexpr int ad_mino_pain1 = 16792;
constexpr int ad_mino_pain2 = 16793;
constexpr int ad_mino_pain3 = 16794;
constexpr int ad_mino_pain4 = 16795;
constexpr int ad_mino_pain5 = 16796;
constexpr int ad_mino_pain6 = 16797;
constexpr int ad_mino_pain7 = 16798;
constexpr int ad_mino_pain8 = 16799;
constexpr int ad_mino_shake1 = 16800;
constexpr int ad_mino_shake2 = 16801;
constexpr int ad_mino_shake3 = 16802;
constexpr int ad_mino_shake4 = 16803;
constexpr int ad_mino_shake5 = 16804;
constexpr int ad_mino_shake6 = 16805;
constexpr int ad_mino_shake7 = 16806;
constexpr int ad_mino_shake8 = 16807;
constexpr int ad_mino_shake9 = 16808;
constexpr int ad_mino_shake10 = 16809;
constexpr int ad_mino_pain = 16810;
constexpr int ad_mino_death1 = 16811;
constexpr int ad_mino_death2 = 16812;
constexpr int ad_mino_death3 = 16813;
constexpr int ad_mino_death4 = 16814;
constexpr int ad_mino_death5 = 16815;
constexpr int ad_mino_death6 = 16816;
constexpr int ad_mino_death7 = 16817;
constexpr int ad_mino_death8 = 16818;
constexpr int ad_mino_death9 = 16819;
constexpr int ad_mino_death10 = 16820;
constexpr int ad_mino_death11 = 16821;
constexpr int ad_mino_death12 = 16822;
constexpr int ad_mino_death13 = 16823;
constexpr int ad_mino_death14 = 16824;
constexpr int ad_mino_die = 16825;
constexpr int ad_monster_minotaur = 16826;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_minotaur.qc:78
void ad_mino_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand1, 2);
	// void() ad_mino_stand1 =[ $stand1, ad_mino_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(203.0f, G->ad_mino_stand2);
	QCPP_CALL(576387, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(576388, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:79
void ad_mino_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand2, 2);
	// void() ad_mino_stand2 =[ $stand3, ad_mino_stand3 ] {ad_ai_stand();};
	QCPP_STATE(205.0f, G->ad_mino_stand3);
	QCPP_CALL(576391, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:80
void ad_mino_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand3, 2);
	// void() ad_mino_stand3 =[ $stand5, ad_mino_stand4 ] {ad_ai_stand();};
	QCPP_STATE(207.0f, G->ad_mino_stand4);
	QCPP_CALL(576394, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:81
void ad_mino_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand4, 2);
	// void() ad_mino_stand4 =[ $stand7, ad_mino_stand5 ] {ad_ai_stand();};
	QCPP_STATE(209.0f, G->ad_mino_stand5);
	QCPP_CALL(576397, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:82
void ad_mino_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand5, 2);
	// void() ad_mino_stand5 =[ $stand9, ad_mino_stand6 ] {ad_ai_stand();};
	QCPP_STATE(211.0f, G->ad_mino_stand6);
	QCPP_CALL(576400, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:83
void ad_mino_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand6, 2);
	// void() ad_mino_stand6 =[ $stand11, ad_mino_stand7 ] {ad_ai_stand();};
	QCPP_STATE(213.0f, G->ad_mino_stand7);
	QCPP_CALL(576403, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:84
void ad_mino_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand7, 2);
	// void() ad_mino_stand7 =[ $stand13, ad_mino_stand8 ] {ad_ai_stand();};
	QCPP_STATE(215.0f, G->ad_mino_stand8);
	QCPP_CALL(576406, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:85
void ad_mino_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand8, 2);
	// void() ad_mino_stand8 =[ $stand15, ad_mino_stand9 ] {ad_ai_stand();};
	QCPP_STATE(217.0f, G->ad_mino_stand9);
	QCPP_CALL(576409, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:86
void ad_mino_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand9, 2);
	// void() ad_mino_stand9 =[ $stand17, ad_mino_stand10 ] {ad_ai_stand();};
	QCPP_STATE(219.0f, G->ad_mino_stand10);
	QCPP_CALL(576412, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:87
void ad_mino_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand10, 2);
	// void() ad_mino_stand10 =[ $stand19, ad_mino_stand11 ] {ad_ai_stand();};
	QCPP_STATE(221.0f, G->ad_mino_stand11);
	QCPP_CALL(576415, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:88
void ad_mino_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand11, 2);
	// void() ad_mino_stand11 =[ $stand21, ad_mino_stand12 ] {ad_ai_stand();};
	QCPP_STATE(223.0f, G->ad_mino_stand12);
	QCPP_CALL(576418, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:89
void ad_mino_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand12, 2);
	// void() ad_mino_stand12 =[ $stand23, ad_mino_stand1 ] {ad_ai_stand();};
	QCPP_STATE(225.0f, G->ad_mino_stand1);
	QCPP_CALL(576421, 0, qct::ad_ai_stand);
}

// ad/ad_mon_minotaur.qc:92
void ad_mino_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk1, 2);
	// void() ad_mino_walk1 =[ $walk1, ad_mino_walk2 ] {ad_monster_idle_sound();ad_ai_walk(12);};
	QCPP_STATE(227.0f, G->ad_mino_walk2);
	QCPP_CALL(576424, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576426, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:93
void ad_mino_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk2, 3);
	// void() ad_mino_walk2 =[ $walk3, ad_mino_walk3 ] {ad_ai_walk(12);};
	QCPP_STATE(229.0f, G->ad_mino_walk3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576430, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:94
void ad_mino_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk3, 3);
	// void() ad_mino_walk3 =[ $walk5, ad_mino_walk4 ] {ad_ai_walk(9);};
	QCPP_STATE(231.0f, G->ad_mino_walk4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576434, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:95
void ad_mino_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk4, 3);
	// void() ad_mino_walk4 =[ $walk7, ad_mino_walk5 ] {ad_ai_walk(10);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(233.0f, G->ad_mino_walk5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(576438, 1, qct::ad_ai_walk);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576440, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:96
void ad_mino_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk5, 3);
	// void() ad_mino_walk5 =[ $walk9, ad_mino_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(235.0f, G->ad_mino_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(576444, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:97
void ad_mino_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk6, 3);
	// void() ad_mino_walk6 =[ $walk11, ad_mino_walk7 ] {ad_ai_walk(9);};
	QCPP_STATE(237.0f, G->ad_mino_walk7);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576448, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:98
void ad_mino_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk7, 3);
	// void() ad_mino_walk7 =[ $walk13, ad_mino_walk8 ] {ad_ai_walk(12);};
	QCPP_STATE(239.0f, G->ad_mino_walk8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576452, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:99
void ad_mino_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk8, 3);
	// void() ad_mino_walk8 =[ $walk15, ad_mino_walk9 ] {ad_ai_walk(12);};
	QCPP_STATE(241.0f, G->ad_mino_walk9);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576456, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:100
void ad_mino_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk9, 3);
	// void() ad_mino_walk9 =[ $walk17, ad_mino_walk10 ] {ad_ai_walk(9);};
	QCPP_STATE(243.0f, G->ad_mino_walk10);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576460, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:101
void ad_mino_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk10, 3);
	// void() ad_mino_walk10 =[ $walk19, ad_mino_walk11 ] {ad_ai_walk(10);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(245.0f, G->ad_mino_walk11);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(576464, 1, qct::ad_ai_walk);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576466, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:102
void ad_mino_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk11, 3);
	// void() ad_mino_walk11 =[ $walk21, ad_mino_walk12 ] {ad_ai_walk(4);};
	QCPP_STATE(247.0f, G->ad_mino_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(576470, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:103
void ad_mino_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk12, 3);
	// void() ad_mino_walk12 =[ $walk23, ad_mino_walk1 ] {ad_ai_walk(9);};
	QCPP_STATE(249.0f, G->ad_mino_walk1);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576474, 1, qct::ad_ai_walk);
}

// ad/ad_mon_minotaur.qc:110
void ad_mino_rage1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage1, 2);
	// void() ad_mino_rage1 =[ $charge2, ad_mino_rage2 ] {ad_monster_idle_sound();ad_ai_run(34);};
	QCPP_STATE(25.0f, G->ad_mino_rage2);
	QCPP_CALL(576477, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 34.0f;
	QCPP_CALL(576479, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:111
void ad_mino_rage2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage2, 3);
	// void() ad_mino_rage2 =[ $charge4, ad_mino_rage3 ] {ad_ai_run(28);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(27.0f, G->ad_mino_rage3);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(576483, 1, qct::ad_ai_run);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576485, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:112
void ad_mino_rage3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage3, 3);
	// void() ad_mino_rage3 =[ $charge6, ad_mino_rage4 ] {ad_ai_run(26);};
	QCPP_STATE(29.0f, G->ad_mino_rage4);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(576489, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:113
void ad_mino_rage4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage4, 3);
	// void() ad_mino_rage4 =[ $charge8, ad_mino_rage5 ] {ad_ai_run(34);};
	QCPP_STATE(31.0f, G->ad_mino_rage5);
	F(OFS_PARM0) = 34.0f;
	QCPP_CALL(576493, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:114
void ad_mino_rage5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage5, 3);
	// void() ad_mino_rage5 =[ $charge10, ad_mino_rage6 ] {ad_ai_run(28);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(33.0f, G->ad_mino_rage6);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(576497, 1, qct::ad_ai_run);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576499, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:115
void ad_mino_rage6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage6, 3);
	// void() ad_mino_rage6 =[ $charge12, ad_mino_run ] {ad_ai_run(26);};
	QCPP_STATE(35.0f, G->ad_mino_run);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(576503, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:118
void ad_mino_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run1, 2);
	// void() ad_mino_run1 =[ $walk1, ad_mino_run2 ] {ad_monster_idle_sound();ad_ai_run(12);};
	QCPP_STATE(227.0f, G->ad_mino_run2);
	QCPP_CALL(576506, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576508, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:119
void ad_mino_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run2, 3);
	// void() ad_mino_run2 =[ $walk3, ad_mino_run3 ] {ad_ai_run(12);};
	QCPP_STATE(229.0f, G->ad_mino_run3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576512, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:120
void ad_mino_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run3, 3);
	// void() ad_mino_run3 =[ $walk5, ad_mino_run4 ] {ad_ai_run(9);};
	QCPP_STATE(231.0f, G->ad_mino_run4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576516, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:121
void ad_mino_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run4, 3);
	// void() ad_mino_run4 =[ $walk7, ad_mino_run5 ] {ad_ai_run(10);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(233.0f, G->ad_mino_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(576520, 1, qct::ad_ai_run);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576522, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:122
void ad_mino_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run5, 3);
	// void() ad_mino_run5 =[ $walk9, ad_mino_run6 ] {ad_ai_run(4);};
	QCPP_STATE(235.0f, G->ad_mino_run6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(576526, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:123
void ad_mino_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run6, 3);
	// void() ad_mino_run6 =[ $walk11, ad_mino_run7 ] {ad_ai_run(9);};
	QCPP_STATE(237.0f, G->ad_mino_run7);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576530, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:124
void ad_mino_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run7, 3);
	// void() ad_mino_run7 =[ $walk13, ad_mino_run8 ] {ad_ai_run(12);};
	QCPP_STATE(239.0f, G->ad_mino_run8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576534, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:125
void ad_mino_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run8, 3);
	// void() ad_mino_run8 =[ $walk15, ad_mino_run9 ] {ad_ai_run(12);};
	QCPP_STATE(241.0f, G->ad_mino_run9);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576538, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:126
void ad_mino_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run9, 3);
	// void() ad_mino_run9 =[ $walk17, ad_mino_run10 ] {ad_ai_run(9);};
	QCPP_STATE(243.0f, G->ad_mino_run10);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576542, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:127
void ad_mino_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run10, 3);
	// void() ad_mino_run10 =[ $walk19, ad_mino_run11 ] {ad_ai_run(10);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(245.0f, G->ad_mino_run11);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(576546, 1, qct::ad_ai_run);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576548, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:128
void ad_mino_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run11, 3);
	// void() ad_mino_run11 =[ $walk21, ad_mino_run12 ] {ad_ai_run(4);};
	QCPP_STATE(247.0f, G->ad_mino_run12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(576552, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:129
void ad_mino_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run12, 3);
	// void() ad_mino_run12 =[ $walk23, ad_mino_run ] {ad_ai_run(9);};
	QCPP_STATE(249.0f, G->ad_mino_run);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576556, 1, qct::ad_ai_run);
}

// ad/ad_mon_minotaur.qc:133
void ad_mino_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run, 3);
	// if (self.ad_attack_rage) ad_mino_rage1();
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		qc::ad_mino_rage1();
		// };
		return;
	}
	// else ad_mino_run1();
	qc::ad_mino_run1();
	// };
}

// ad/ad_mon_minotaur.qc:141
void ad_mino_howl1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl1, 7);
	// void() ad_mino_howl1 =[ $howl1, ad_mino_howl2 ] {
	QCPP_STATE(73.0f, G->ad_mino_howl2);
	// sound (self, ad_CHAN_WEAPON, "minotaur/attack1long.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(69263, "minotaur/attack1long.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(576571, 5, qct::sound);
}

// ad/ad_mon_minotaur.qc:143
void ad_mino_howl2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl2, 2);
	// void() ad_mino_howl2 =[ $howl3, ad_mino_howl3 ] {};
	QCPP_STATE(75.0f, G->ad_mino_howl3);
}

// ad/ad_mon_minotaur.qc:144
void ad_mino_howl3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl3, 2);
	// void() ad_mino_howl3 =[ $howl5, ad_mino_howl4 ] {};
	QCPP_STATE(77.0f, G->ad_mino_howl4);
}

// ad/ad_mon_minotaur.qc:145
void ad_mino_howl4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl4, 2);
	// void() ad_mino_howl4 =[ $howl7, ad_mino_howl5 ] {};
	QCPP_STATE(79.0f, G->ad_mino_howl5);
}

// ad/ad_mon_minotaur.qc:146
void ad_mino_howl5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl5, 2);
	// void() ad_mino_howl5 =[ $howl9, ad_mino_howl6 ] {};
	QCPP_STATE(81.0f, G->ad_mino_howl6);
}

// ad/ad_mon_minotaur.qc:147
void ad_mino_howl6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl6, 2);
	// void() ad_mino_howl6 =[ $howl19, ad_mino_howl7 ] {};
	QCPP_STATE(91.0f, G->ad_mino_howl7);
}

// ad/ad_mon_minotaur.qc:148
void ad_mino_howl7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl7, 2);
	// void() ad_mino_howl7 =[ $howl21, ad_mino_howl8 ] {};
	QCPP_STATE(93.0f, G->ad_mino_howl8);
}

// ad/ad_mon_minotaur.qc:149
void ad_mino_howl8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl8, 2);
	// void() ad_mino_howl8 =[ $howl23, ad_mino_howl9 ] {};
	QCPP_STATE(95.0f, G->ad_mino_howl9);
}

// ad/ad_mon_minotaur.qc:150
void ad_mino_howl9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl9, 2);
	// void() ad_mino_howl9 =[ $howl25, ad_mino_howl10 ] {};
	QCPP_STATE(97.0f, G->ad_mino_howl10);
}

// ad/ad_mon_minotaur.qc:151
void ad_mino_howl10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl10, 2);
	// void() ad_mino_howl10 =[ $howl27, ad_mino_howl11 ] {};
	QCPP_STATE(99.0f, G->ad_mino_howl11);
}

// ad/ad_mon_minotaur.qc:152
void ad_mino_howl11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl11, 2);
	// void() ad_mino_howl11 =[ $howl29, ad_mino_howl12 ] {};
	QCPP_STATE(101.0f, G->ad_mino_howl12);
}

// ad/ad_mon_minotaur.qc:153
void ad_mino_howl12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl12, 2);
	// void() ad_mino_howl12 =[ $howl31, ad_mino_run ] {};
	QCPP_STATE(103.0f, G->ad_mino_run);
}

// ad/ad_mon_minotaur.qc:159
void ad_mino_claw (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_claw, 2);
	float ad_ldmg;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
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
	// VR_MeleeArc_TurnBegin(); ad_ai_face (); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)      // Turn towards enemy target
	qc::VR_MeleeArc_TurnBegin();
	qc::ad_ai_face();
	qc::VR_MeleeArc_TurnEnd();
	// ad_ai_damagebreakable(50);   // Damage any breakables
	qc::ad_ai_damagebreakable(50.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR, ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE) || !self.enemy.takedamage) { // AD support: reach and m
	F(OFS_RETURN) = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI(!qc::VR_MeleeBlow(F(OFS_RETURN), float(ad_side != 0.0f), G->cVR_OffHand));
	if (!t0)
	{
		t1 = QI(!E(E(G->self)->enemy)->takedamage);
	}
	if (QF(t0) || QF(t1))
	{
		// sound (self, ad_CHAN_WEAPON, "minotaur/swipe.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69264, "minotaur/swipe.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (self.lefty) sound (self, ad_CHAN_WEAPON, "minotaur/strike1.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lefty != 0.0f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69265, "minotaur/strike1.wav"), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_WEAPON, "minotaur/strike2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69266, "minotaur/strike2.wav"), 1.0f, G->TRUE_);
		// self.lefty = 1 - self.lefty;
	}
	game::self ().set (&qfields::lefty, 1.0f - E(G->self)->lefty);
	// ad_ldmg = 12 + 6*random();
	t0 = QI(6.0f * qbi::random());
	ad_ldmg = 12.0f + QF(t0);
	// if (self.ad_attack_rage) ad_ldmg = ad_ldmg*2;
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		ad_ldmg = ad_ldmg * 2.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_side);
	// };
}

// ad/ad_mon_minotaur.qc:187
void ad_mino_slapL1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL1, 3);
	// void() ad_mino_slapL1 =[ $bwalk19, ad_mino_slapL2 ] {ad_ai_charge(10);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(18.0f, G->ad_mino_slapL2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(576669, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576671, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:188
void ad_mino_slapL2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL2, 3);
	// void() ad_mino_slapL2 =[ $bwalk21, ad_mino_slapL3 ] {ad_ai_charge(4);};
	QCPP_STATE(20.0f, G->ad_mino_slapL3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(576675, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:189
void ad_mino_slapL3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL3, 3);
	// void() ad_mino_slapL3 =[ $bwalk23, ad_mino_slapL4 ] {ad_ai_charge(9);};
	QCPP_STATE(22.0f, G->ad_mino_slapL4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576679, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:190
void ad_mino_slapL4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL4, 3);
	// void() ad_mino_slapL4 =[ $bwalk1, ad_mino_slapL5 ] {ad_ai_charge(12);ad_mino_claw(-250);};
	QCPP_STATE(0.0f, G->ad_mino_slapL5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576683, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = -250.0f;
	QCPP_CALL(576685, 1, qct::ad_mino_claw);
}

// ad/ad_mon_minotaur.qc:191
void ad_mino_slapL5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL5, 3);
	// void() ad_mino_slapL5 =[ $bwalk3, ad_mino_slapL6 ] {ad_ai_charge(12);};
	QCPP_STATE(2.0f, G->ad_mino_slapL6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576689, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:192
void ad_mino_slapL6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL6, 3);
	// void() ad_mino_slapL6 =[ $bwalk5, ad_mino_slapR1 ] {ad_ai_charge(9);};
	QCPP_STATE(4.0f, G->ad_mino_slapR1);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576693, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:194
void ad_mino_slapR1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR1, 3);
	// void() ad_mino_slapR1 =[ $bwalk7, ad_mino_slapR2 ] {ad_ai_charge(10);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(6.0f, G->ad_mino_slapR2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(576697, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576699, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:195
void ad_mino_slapR2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR2, 3);
	// void() ad_mino_slapR2 =[ $bwalk9, ad_mino_slapR3 ] {ad_ai_charge(4);};
	QCPP_STATE(8.0f, G->ad_mino_slapR3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(576703, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:196
void ad_mino_slapR3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR3, 3);
	// void() ad_mino_slapR3 =[ $bwalk11, ad_mino_slapR4 ] {ad_ai_charge(9);};
	QCPP_STATE(10.0f, G->ad_mino_slapR4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(576707, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:197
void ad_mino_slapR4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR4, 3);
	// void() ad_mino_slapR4 =[ $bwalk13, ad_mino_slapR5 ] {ad_ai_charge(12);ad_mino_claw(250);};
	QCPP_STATE(12.0f, G->ad_mino_slapR5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576711, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 250.0f;
	QCPP_CALL(576713, 1, qct::ad_mino_claw);
}

// ad/ad_mon_minotaur.qc:198
void ad_mino_slapR5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR5, 3);
	// void() ad_mino_slapR5 =[ $bwalk15, ad_mino_slapR6 ] {ad_ai_charge(12);};
	QCPP_STATE(14.0f, G->ad_mino_slapR6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(576717, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:199
void ad_mino_slapR6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR6, 3);
	const Ent self = game::self ();
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// void() ad_mino_slapR6 =[ $bwalk17, ad_mino_run ] {ad_ai_charge(9);
	QCPP_STATE(16.0f, G->ad_mino_run);
	qc::ad_ai_charge(9.0f);
	// if (random() < 0.5 && ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR, ad_MONAI_MELEEZTALL) &&
	t0 = qbi::random() < 0.5f && qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (QI(t0))
	{
		// self.enemy.health > 0 && ad_visible(self.enemy)) self.think = ad_mino_slapL1;
		t1 = QI(E(self->enemy)->health > 0.0f);
	}
	if ((t0 && QF(t1)) && qc::ad_visible(QI(self->enemy.bits ())))
	{
		self.set (&qfields::think, G->ad_mino_slapL1);
	}
	// };
}

// ad/ad_mon_minotaur.qc:207
void ad_mino_gore1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore1, 3);
	// void() ad_mino_gore1 =[ $gore2, ad_mino_gore2 ] {ad_ai_charge(34);};
	QCPP_STATE(62.0f, G->ad_mino_gore2);
	F(OFS_PARM0) = 34.0f;
	QCPP_CALL(576744, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:208
void ad_mino_gore2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore2, 3);
	// void() ad_mino_gore2 =[ $gore4, ad_mino_gore3 ] {ad_ai_charge(28);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(64.0f, G->ad_mino_gore3);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(576748, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576750, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:209
void ad_mino_gore3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore3, 3);
	// void() ad_mino_gore3 =[ $gore6, ad_mino_gore4 ] {ad_ai_charge(26);ad_mino_claw(-250);};
	QCPP_STATE(66.0f, G->ad_mino_gore4);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(576754, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = -250.0f;
	QCPP_CALL(576756, 1, qct::ad_mino_claw);
}

// ad/ad_mon_minotaur.qc:210
void ad_mino_gore4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore4, 3);
	// void() ad_mino_gore4 =[ $gore8, ad_mino_gore5 ] {ad_ai_charge(34);};
	QCPP_STATE(68.0f, G->ad_mino_gore5);
	F(OFS_PARM0) = 34.0f;
	QCPP_CALL(576760, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:211
void ad_mino_gore5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore5, 3);
	// void() ad_mino_gore5 =[ $gore10, ad_mino_gore6 ] {ad_ai_charge(28);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(70.0f, G->ad_mino_gore6);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(576764, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576766, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:212
void ad_mino_gore6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore6, 3);
	// void() ad_mino_gore6 =[ $gore12, ad_mino_run ] {ad_ai_charge(26);};
	QCPP_STATE(72.0f, G->ad_mino_run);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(576770, 1, qct::ad_ai_charge);
}

// ad/ad_mon_minotaur.qc:216
void ad_mino_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_melee, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_attack_rage) ad_mino_gore1();
	if (self->ad_attack_rage != 0.0f)
	{
		qc::ad_mino_gore1();
		// };
		return;
	}
	// if (random() < 0.5) ad_mino_slapR1();
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::ad_mino_slapR1();
		// };
		return;
	}
	// else ad_mino_slapL1();
	qc::ad_mino_slapL1();
	// };
}

// ad/ad_mon_minotaur.qc:230
void ad_mino_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_JumpTouch, 3);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(30);   // Damage any breakables
	qc::ad_ai_jumpbreakable(30.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E(G->self)->ad_th_jumpexit);
	// if (self.ad_jumptouch == other) self.jump_flag = time + ad_MONAI_JUMPTIMEOUT;
	if (E(G->self)->ad_jumptouch == G->other)
	{
		game::self ().set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	}
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if ( ad_CanDamage(other, self) ) {
	t0 = qc::ad_CanDamage(G->other.ofs (), G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 20 + 10*random();
			t0 = 10.0f * qbi::random();
			ad_ldmg = 20.0f + t0;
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

// ad/ad_mon_minotaur.qc:266
void ad_mino_jump1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump1, 5);
	const Ent self = game::self ();
	float t0;
	// void() ad_mino_jump1 =[ $jump1, ad_mino_jump2 ] {
	QCPP_STATE(109.0f, G->ad_mino_jump2);
	// self.jump_flag = time + ad_MONAI_JUMPMINOTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_idle_soundcom, 1, ad_ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_soundcom.bits ()), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_VOICE, self.ad_idle_soundcom2, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_soundcom2.bits ()), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_minotaur.qc:272
void ad_mino_jump2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump2, 2);
	// void() ad_mino_jump2 =[ $jump3, ad_mino_jump3 ] {ad_ai_face();};
	QCPP_STATE(111.0f, G->ad_mino_jump3);
	QCPP_CALL(576874, 0, qct::ad_ai_face);
}

// ad/ad_mon_minotaur.qc:273
void ad_mino_jump3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump3, 2);
	// void() ad_mino_jump3 =[ $jump5, ad_mino_jump4 ] {ad_ai_face();};
	QCPP_STATE(113.0f, G->ad_mino_jump4);
	QCPP_CALL(576877, 0, qct::ad_ai_face);
}

// ad/ad_mon_minotaur.qc:274
void ad_mino_jump4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump4, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// void() ad_mino_jump4 =[ $jump7, ad_mino_jump5 ] {
	QCPP_STATE(115.0f, G->ad_mino_jump5);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPMINOTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_mino_JumpTouch;
	self.set (&qfields::touch, G->ad_mino_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_minotaur.qc:285
void ad_mino_jump5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump5, 2);
	// void() ad_mino_jump5 =[ $jump9, ad_mino_jump6 ] {ad_ai_face();};
	QCPP_STATE(117.0f, G->ad_mino_jump6);
	QCPP_CALL(576906, 0, qct::ad_ai_face);
}

// ad/ad_mon_minotaur.qc:286
void ad_mino_jump6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump6, 2);
	// void() ad_mino_jump6 =[ $jump11, ad_mino_jump7 ] {};
	QCPP_STATE(119.0f, G->ad_mino_jump7);
}

// ad/ad_mon_minotaur.qc:287
void ad_mino_jump7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump7, 2);
	// void() ad_mino_jump7 =[ $jump13, ad_mino_jump8 ] {ad_ai_face();};
	QCPP_STATE(121.0f, G->ad_mino_jump8);
	QCPP_CALL(576911, 0, qct::ad_ai_face);
}

// ad/ad_mon_minotaur.qc:288
void ad_mino_jump8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump8, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_mino_jump8 =[ $jump15, ad_mino_jump8 ] {
	QCPP_STATE(123.0f, G->ad_mino_jump8);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(self->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360;  //random jump angle
		t0 = qbi::random() * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_mino_jump4;   // Keep jumping
		self.set (&qfields::think, G->ad_mino_jump4);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_minotaur.qc:297
void ad_mino_jump10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump10, 3);
	// void() ad_mino_jump10 =[ $jump19, ad_mino_jump12 ] {ad_ai_charge(8);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(127.0f, G->ad_mino_jump12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(576936, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(576938, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:298
void ad_mino_jump12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump12, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_mino_jump12 =[ $jump23, ad_mino_run ] {ad_ai_charge(10);ad_ai_resetangles();
	QCPP_STATE(131.0f, G->ad_mino_run);
	qc::ad_ai_charge(10.0f);
	qc::ad_ai_resetangles();
	// if (ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR, ad_MONAI_MELEEZTALL) && self.enemy.health > 0)
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.think = ad_mino_melee;
		self.set (&qfields::think, G->ad_mino_melee);
	}
	// };
}

// ad/ad_mon_minotaur.qc:308
float ad_minotaur_skin_type (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_skin_type, 4);
	// if (ad_targ.spawnflags & ad_MON_MINOTAUR_MINIONS) {
	if ((float)((int)E(ad_targ)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (ad_targ.ad_poisonous) return ad_MINO_GREEN;
		if (E(ad_targ)->ad_poisonous != 0.0f)
		{
			return G->TRUE_;
		}
		// else return ad_MINO_RED;
		return G->VR_ATT_DAGGER_;
	}
	// return ad_MINO_BLUE;
	return 0.0f;
}

// ad/ad_mon_minotaur.qc:320
void ad_minotaur_create_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_create_attachment, 2);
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
		// self.ad_attachment.mdl = ad_MODEL_PROJ_MBALL;
		Ent (self->ad_attachment).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_MBALL));
	}
	// if (!self.ad_attachment2) {
	if (!self->ad_attachment2)
	{
		// self.ad_attachment2 = spawn();
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_attachment2, Ent (I(OFS_RETURN)));
		// self.ad_attachment2.owner = self;
		Ent (self->ad_attachment2).set (&qfields::owner, G->self);
		// self.ad_attachment2.ad_classtype = ad_CT_ATTACHMENT;
		Ent (self->ad_attachment2).set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment2.mdl = ad_MODEL_PROJ_MBALL;
		Ent (self->ad_attachment2).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_MBALL));
	}
	// };
}

// ad/ad_mon_minotaur.qc:338
void ad_minotaur_finish_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_finish_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		Ent (self->ad_attachment).set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// setmodel(self.ad_attachment2, "");
		QBUILTIN(qb::setmodel, self->ad_attachment2.bits (), QSTR(53425, ""));
		// self.ad_attachment2.state = ad_STATE_OFF;
		Ent (self->ad_attachment2).set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_minotaur.qc:351
void ad_minotaur_remove_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_remove_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		Ent (self->ad_attachment).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// self.ad_attachment2.think = ad_SUB_Remove;
		Ent (self->ad_attachment2).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment2.nextthink = time + 0.1;
		Ent (self->ad_attachment2).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_minotaur.qc:364
void ad_minotaur_handball (int ad_handent, glm::vec3 ad_orgofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_handball, 2);
	const Ent self = game::self ();
	glm::vec3 ad_org, v0;
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// ad_handent.state = ad_STATE_ON;
		Ent (ad_handent).set (&qfields::state, G->TRUE_);
		// setorigin(ad_handent, self.origin);
		QBUILTIN(qb::setorigin, ad_handent, self->origin);
		// setmodel(ad_handent, ad_handent.mdl);
		QBUILTIN(qb::setmodel, ad_handent, E(ad_handent)->mdl.bits ());
		// setsize (ad_handent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, ad_handent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_handent.movetype = ad_MOVETYPE_NONE;
		Ent (ad_handent).set (&qfields::movetype, 0.0f);
		// ad_handent.solid = ad_SOLID_NOT;
		Ent (ad_handent).set (&qfields::solid, 0.0f);
		// ad_handent.skin = ad_minotaur_skin_type(self);
		F(OFS_RETURN) = qc::ad_minotaur_skin_type(G->self.ofs ());
		Ent (ad_handent).set (&qfields::skin, F(OFS_RETURN));
		// ad_handent.alpha = 0.85;
		Ent (ad_handent).set (&qfields::alpha, 0.850000024f);
	}
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// setorigin(ad_handent, ad_org);
	QBUILTIN(qb::setorigin, ad_handent, ad_org);
	// ad_handent.angles_y = rint(random()*359);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(ad_handent, fld::angles_y, 577067, F(OFS_RETURN));
	// ad_handent.frame = ad_dbframe;
	Ent (ad_handent).set (&qfields::frame, ad_dbframe);
	// };
}

// ad/ad_mon_minotaur.qc:392
void ad_minotaur_hands (glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_hands, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_minotaur_handball(self.ad_attachment, ad_leftofs, ad_dbframe);
	qc::ad_minotaur_handball(QI(self->ad_attachment.bits ()), ad_leftofs, ad_dbframe);
	// ad_minotaur_handball(self.ad_attachment2, ad_rightofs, ad_dbframe);
	qc::ad_minotaur_handball(QI(self->ad_attachment2.bits ()), ad_rightofs, ad_dbframe);
	// };
}

// ad/ad_mon_minotaur.qc:408
void ad_minotaur_fire (glm::vec3 ad_orgofs, float ad_angofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_fire, 2);
	const Ent self = game::self ();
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
	// self.ad_attack_speed = ad_SPEED_MINOBOLT + (ad_skill * ad_SPEED_MINOSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// ad_dir = (self.enemy.origin - ad_org) + (v_right*(ad_angofs*30));
	v0 = E(self->enemy)->origin - ad_org;
	ad_dir = v0 + (G->v_right * (ad_angofs * 30.0f));
	// ad_dir = normalize (ad_dir);
	ad_dir = qbi::normalize(ad_dir);
	// if (self.spawnflags & ad_MON_MINOTAUR_MINIONS) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.ad_poisonous) ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MPOISON, self.ad_attack_speed);
		if (self->ad_poisonous != 0.0f)
		{
			qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_MPOISON, self->ad_attack_speed);
			// else ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MBLOOD, self.ad_attack_speed);
			goto s577142;
		}
		qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_MBLOOD, self->ad_attack_speed);
		// };
		return;
	}
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONMINOTAUR, self.ad_attack_speed);
	qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_MONMINOTAUR, self->ad_attack_speed);
	// };
s577142:
}

// ad/ad_mon_minotaur.qc:437
void ad_mino_magic1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic1, 2);
	bool t0;
	// void() ad_mino_magic1 =[ $magic1, ad_mino_magic2 ] {ad_ai_face();
	QCPP_STATE(161.0f, G->ad_mino_magic2);
	qc::ad_ai_face();
	// if (random() < 3) sound (self, ad_CHAN_BODY, "minotaur/attack1start.wav", 1, ad_ATTN_NORM);};
	t0 = qbi::random() < 3.0f;
	if (t0)
	{
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69267, "minotaur/attack1start.wav"), 1.0f, G->TRUE_);
	}
}

// ad/ad_mon_minotaur.qc:439
void ad_mino_magic2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic2, 5);
	// void() ad_mino_magic2 =[ $magic3, ad_mino_magic3 ] {ad_minotaur_hands('34 0 44','-20 30 20',0);};
	QCPP_STATE(163.0f, G->ad_mino_magic3);
	QSETV(OFS_PARM0, glm::vec3(34.0f, 0.0f, 44.0f));
	QSETV(OFS_PARM1, glm::vec3(-20.0f, 30.0f, 20.0f));
	F(OFS_PARM2) = 0.0f;
	QCPP_CALL(577159, 3, qct::ad_minotaur_hands);
}

// ad/ad_mon_minotaur.qc:440
void ad_mino_magic3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic3, 5);
	// void() ad_mino_magic3 =[ $magic5, ad_mino_magic4 ] {ad_minotaur_hands('30 -12 64','-20 44 28',1);};
	QCPP_STATE(165.0f, G->ad_mino_magic4);
	QSETV(OFS_PARM0, glm::vec3(30.0f, -12.0f, 64.0f));
	QSETV(OFS_PARM1, glm::vec3(-20.0f, 44.0f, 28.0f));
	F(OFS_PARM2) = 1.0f;
	QCPP_CALL(577165, 3, qct::ad_minotaur_hands);
}

// ad/ad_mon_minotaur.qc:441
void ad_mino_magic4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic4, 5);
	// void() ad_mino_magic4 =[ $magic7, ad_mino_magic5 ] {ad_minotaur_hands('15 -16 88','-10 56 48',2);};
	QCPP_STATE(167.0f, G->ad_mino_magic5);
	QSETV(OFS_PARM0, glm::vec3(15.0f, -16.0f, 88.0f));
	QSETV(OFS_PARM1, glm::vec3(-10.0f, 56.0f, 48.0f));
	F(OFS_PARM2) = 2.0f;
	QCPP_CALL(577171, 3, qct::ad_minotaur_hands);
}

// ad/ad_mon_minotaur.qc:442
void ad_mino_magic5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic5, 5);
	// void() ad_mino_magic5 =[ $magic9, ad_mino_magic6 ] {ad_minotaur_hands('0 -40 80','-10 48 76',3);};
	QCPP_STATE(169.0f, G->ad_mino_magic6);
	QSETV(OFS_PARM0, glm::vec3(0.0f, -40.0f, 80.0f));
	QSETV(OFS_PARM1, glm::vec3(-10.0f, 48.0f, 76.0f));
	F(OFS_PARM2) = 3.0f;
	QCPP_CALL(577177, 3, qct::ad_minotaur_hands);
}

// ad/ad_mon_minotaur.qc:443
void ad_mino_magic6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic6, 5);
	// void() ad_mino_magic6 =[ $magic11, ad_mino_magic7 ] {ad_minotaur_hands('16 -36 72','-12 44 80',4);};
	QCPP_STATE(171.0f, G->ad_mino_magic7);
	QSETV(OFS_PARM0, glm::vec3(16.0f, -36.0f, 72.0f));
	QSETV(OFS_PARM1, glm::vec3(-12.0f, 44.0f, 80.0f));
	F(OFS_PARM2) = 4.0f;
	QCPP_CALL(577183, 3, qct::ad_minotaur_hands);
}

// ad/ad_mon_minotaur.qc:444
void ad_mino_magic7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic7, 5);
	// void() ad_mino_magic7 =[ $magic13, ad_mino_magic8 ] {ad_minotaur_hands('36 -20 56','24 32 68',5);};
	QCPP_STATE(173.0f, G->ad_mino_magic8);
	QSETV(OFS_PARM0, glm::vec3(36.0f, -20.0f, 56.0f));
	QSETV(OFS_PARM1, glm::vec3(24.0f, 32.0f, 68.0f));
	F(OFS_PARM2) = 5.0f;
	QCPP_CALL(577189, 3, qct::ad_minotaur_hands);
}

// ad/ad_mon_minotaur.qc:446
void ad_mino_magic8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic8, 4);
	bool t0;
	// void() ad_mino_magic8 =[ $magic15, ad_mino_magic9 ] {
	QCPP_STATE(175.0f, G->ad_mino_magic9);
	// if (VR_AimCone_Wait(ad_mino_magic8, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_mino_magic8.num (), G->TRUE_) != 0.0f;
	if (t0)
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "minotaur/bolt_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69304, "minotaur/bolt_fire.wav"), 1.0f, G->TRUE_);
	// ad_minotaur_hands('40 -3 46','40 1 44',6);ad_minotaur_fire('40 0 45',-2);};
	qc::ad_minotaur_hands(glm::vec3(40.0f, -3.0f, 46.0f), glm::vec3(40.0f, 1.0f, 44.0f), 6.0f);
	qc::ad_minotaur_fire(glm::vec3(40.0f, 0.0f, 45.0f), -2.0f);
}

// ad/ad_mon_minotaur.qc:451
void ad_mino_magic9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic9, 3);
	// void() ad_mino_magic9 =[ $magic17, ad_mino_magic10 ] {ad_ai_back(8);
	QCPP_STATE(177.0f, G->ad_mino_magic10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(577214, 1, qct::ad_ai_back);
	// ad_minotaur_hands('32 -2 44','32 2 44',5);ad_minotaur_fire('32 0 44',-1);};
	QSETV(OFS_PARM0, glm::vec3(32.0f, -2.0f, 44.0f));
	QSETV(OFS_PARM1, glm::vec3(32.0f, 2.0f, 44.0f));
	F(OFS_PARM2) = 5.0f;
	QCPP_CALL(577218, 3, qct::ad_minotaur_hands);
	QSETV(OFS_PARM0, glm::vec3(32.0f, 0.0f, 44.0f));
	F(OFS_PARM1) = -1.0f;
	QCPP_CALL(577221, 2, qct::ad_minotaur_fire);
}

// ad/ad_mon_minotaur.qc:453
void ad_mino_magic10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic10, 3);
	// void() ad_mino_magic10 =[ $magic19, ad_mino_magic11 ] {ad_ai_back(4);
	QCPP_STATE(179.0f, G->ad_mino_magic11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(577225, 1, qct::ad_ai_back);
	// ad_minotaur_hands('20 0 48','20 2 46',4);ad_minotaur_fire('20 0 47',0);};
	QSETV(OFS_PARM0, glm::vec3(20.0f, 0.0f, 48.0f));
	QSETV(OFS_PARM1, glm::vec3(20.0f, 2.0f, 46.0f));
	F(OFS_PARM2) = 4.0f;
	QCPP_CALL(577229, 3, qct::ad_minotaur_hands);
	QSETV(OFS_PARM0, glm::vec3(20.0f, 0.0f, 47.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(577232, 2, qct::ad_minotaur_fire);
}

// ad/ad_mon_minotaur.qc:455
void ad_mino_magic11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic11, 3);
	// void() ad_mino_magic11 =[ $magic21, ad_mino_magic12 ] {ad_ai_forward(4);ad_monster_footstep(ad_FALSE);
	QCPP_STATE(181.0f, G->ad_mino_magic12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(577236, 1, qct::ad_ai_forward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(577238, 1, qct::ad_monster_footstep);
	// ad_minotaur_hands('28 0 50','28 2 48',3);ad_minotaur_fire('28 0 49',1);};
	QSETV(OFS_PARM0, glm::vec3(28.0f, 0.0f, 50.0f));
	QSETV(OFS_PARM1, glm::vec3(28.0f, 2.0f, 48.0f));
	F(OFS_PARM2) = 3.0f;
	QCPP_CALL(577242, 3, qct::ad_minotaur_hands);
	QSETV(OFS_PARM0, glm::vec3(28.0f, 0.0f, 49.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(577245, 2, qct::ad_minotaur_fire);
}

// ad/ad_mon_minotaur.qc:457
void ad_mino_magic12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic12, 3);
	// void() ad_mino_magic12 =[ $magic23, ad_mino_magic13 ] {ad_ai_forward(8);
	QCPP_STATE(183.0f, G->ad_mino_magic13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(577249, 1, qct::ad_ai_forward);
	// ad_minotaur_hands('44 0 46','44 2 44',2);ad_minotaur_fire('44 0 45',2);};
	QSETV(OFS_PARM0, glm::vec3(44.0f, 0.0f, 46.0f));
	QSETV(OFS_PARM1, glm::vec3(44.0f, 2.0f, 44.0f));
	F(OFS_PARM2) = 2.0f;
	QCPP_CALL(577253, 3, qct::ad_minotaur_hands);
	QSETV(OFS_PARM0, glm::vec3(44.0f, 0.0f, 45.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(577256, 2, qct::ad_minotaur_fire);
}

// ad/ad_mon_minotaur.qc:460
void ad_mino_magic13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic13, 2);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v0;
	// void() ad_mino_magic13 =[ $magic25, ad_mino_magic14 ] {
	QCPP_STATE(185.0f, G->ad_mino_magic14);
	// ad_minotaur_finish_attachment();
	qc::ad_minotaur_finish_attachment();
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.finalangle = self.origin + (v_forward * 44) + (v_up * 32);
	v0 = self->origin + (G->v_forward * 44.0f);
	self.set (&qfields::finalangle, v0 + (G->v_up * 32.0f));
	// ad_particle_explode(self.finalangle, 50, 3, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);
	qc::ad_particle_explode(self->finalangle, 50.0f, 3.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	// if (random() < 0.3) sound (self, ad_CHAN_BODY, "minotaur/attack1end.wav", 1, ad_ATTN_NORM);
	t0 = QI(qbi::random() < 0.300000012f);
	if (t0)
	{
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69350, "minotaur/attack1end.wav"), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_minotaur.qc:472
void ad_mino_magic14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic14, 2);
	// void() ad_mino_magic14 =[ $magic27, ad_mino_magic15 ] {};
	QCPP_STATE(187.0f, G->ad_mino_magic15);
}

// ad/ad_mon_minotaur.qc:473
void ad_mino_magic15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic15, 2);
	// void() ad_mino_magic15 =[ $magic29, ad_mino_magic16 ] {ad_ai_face();};
	QCPP_STATE(189.0f, G->ad_mino_magic16);
	QCPP_CALL(577289, 0, qct::ad_ai_face);
}

// ad/ad_mon_minotaur.qc:474
void ad_mino_magic16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic16, 2);
	// void() ad_mino_magic16 =[ $magic31, ad_mino_run ] {ad_ai_face();};
	QCPP_STATE(191.0f, G->ad_mino_run);
	QCPP_CALL(577292, 0, qct::ad_ai_face);
}

// ad/ad_mon_minotaur.qc:480
void ad_mino_sumeffect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_sumeffect, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// { ad_particle_debuff(self.origin+'0 0 64', 16, rint(4+random()*4), self.ad_part_style);};
	v0 = self->origin + glm::vec3(0.0f, 0.0f, 64.0f);
	t0 = qbi::random() * 4.0f;
	F(OFS_RETURN) = qbi::rint(4.0f + t0);
	qc::ad_particle_debuff(v0, 16.0f, F(OFS_RETURN), self->ad_part_style);
}

// ad/ad_mon_minotaur.qc:486
void ad_mino_sumball (float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_sumball, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.aflag == ad_FALSE) return;
	if (self->aflag == G->cVR_OffHand)
	{
		return;
	}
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
		// self.ad_attachment.skin = ad_minotaur_skin_type(self);
		t0 = self->ad_attachment.bits ();
		F(OFS_RETURN) = qc::ad_minotaur_skin_type(G->self.ofs ());
		Ent (QI(t0)).set (&qfields::skin, F(OFS_RETURN));
	}
	// self.ad_attachment.angles_y = rint(random()*359);
	t0 = self->ad_attachment.bits ();
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(QI(t0), fld::angles_y, 577341, F(OFS_RETURN));
	// self.ad_attachment.frame = ad_dbframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_dbframe);
	// self.ad_attachment.lip = 0.3 + ((7-ad_dbframe) * 0.1);
	Ent (self->ad_attachment).set (&qfields::lip, 0.300000012f + ((7.0f - ad_dbframe) * 0.100000001f));
	// self.ad_attachment.alpha = self.ad_attachment.lip;
	Ent (self->ad_attachment).set (&qfields::alpha, E(self->ad_attachment)->lip);
	// ad_particle_explode(self.pos2, 5+random()*10, 3, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);
	t0 = qbi::random() * 10.0f;
	qc::ad_particle_explode(self->pos2, 5.0f + t0, 3.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	// };
}

// ad/ad_mon_minotaur.qc:514
void ad_mino_summon1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon1, 2);
	const Ent self = game::self ();
	// void() ad_mino_summon1 =[ $howl1, ad_mino_summon2 ] {ad_ai_face();self.ad_pain_finished = time + 2;};
	QCPP_STATE(73.0f, G->ad_mino_summon2);
	qc::ad_ai_face();
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
}

// ad/ad_mon_minotaur.qc:515
void ad_mino_summon2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon2, 2);
	// void() ad_mino_summon2 =[ $howl3, ad_mino_summon3 ] {ad_ai_face();};
	QCPP_STATE(75.0f, G->ad_mino_summon3);
	QCPP_CALL(577374, 0, qct::ad_ai_face);
}

// ad/ad_mon_minotaur.qc:516
void ad_mino_summon3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon3, 2);
	// void() ad_mino_summon3 =[ $howl5, ad_mino_summon4 ] {ad_ai_face();ad_mino_sumeffect();
	QCPP_STATE(77.0f, G->ad_mino_summon4);
	QCPP_CALL(577377, 0, qct::ad_ai_face);
	QCPP_CALL(577378, 0, qct::ad_mino_sumeffect);
	// sound (self, ad_CHAN_BODY, "minotaur/attack1long.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69263, "minotaur/attack1long.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(577384, 5, qct::sound);
}

// ad/ad_mon_minotaur.qc:518
void ad_mino_summon4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon4, 2);
	// void() ad_mino_summon4 =[ $howl7, ad_mino_summon5 ] {ad_mino_sumeffect();};
	QCPP_STATE(79.0f, G->ad_mino_summon5);
	QCPP_CALL(577387, 0, qct::ad_mino_sumeffect);
}

// ad/ad_mon_minotaur.qc:519
void ad_mino_summon5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon5, 2);
	// void() ad_mino_summon5 =[ $howl9, ad_mino_summon6 ] {ad_mino_sumeffect();};
	QCPP_STATE(81.0f, G->ad_mino_summon6);
	QCPP_CALL(577390, 0, qct::ad_mino_sumeffect);
}

// ad/ad_mon_minotaur.qc:520
void ad_mino_summon6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon6, 2);
	// void() ad_mino_summon6 =[ $howl11, ad_mino_summon7 ] {ad_mino_sumeffect();};
	QCPP_STATE(83.0f, G->ad_mino_summon7);
	QCPP_CALL(577393, 0, qct::ad_mino_sumeffect);
}

// ad/ad_mon_minotaur.qc:521
void ad_mino_summon7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon7, 2);
	const Ent self = game::self ();
	glm::vec3 v0;
	// void() ad_mino_summon7 =[ $howl13, ad_mino_summon8 ] {ad_mino_sumeffect();
	QCPP_STATE(85.0f, G->ad_mino_summon8);
	qc::ad_mino_sumeffect();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.pos1 = self.origin + self.view_ofs + v_forward*64 + v_up*32;
	v0 = self->origin + self->view_ofs;
	v0 = v0 + (G->v_forward * 64.0f);
	self.set (&qfields::pos1, v0 + (G->v_up * 32.0f));
	// self.aflag = ad_find_minionspace(self.pos1);
	F(OFS_RETURN) = qc::ad_find_minionspace(self->pos1);
	self.set (&qfields::aflag, F(OFS_RETURN));
	// if (self.aflag == ad_TRUE) {
	if (self->aflag == G->TRUE_)
	{
		// ad_minion_gargoyle(self.pos1, self.enemy);
		qc::ad_minion_gargoyle(self->pos1, QI(self->enemy.bits ()));
		// self.pos2 = self.pos1 - '0 0 16'; // Origin of gargoyle
		self.set (&qfields::pos2, self->pos1 - glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_mino_sumball(0);
		qc::ad_mino_sumball(0.0f);
	}
	// };
}

// ad/ad_mon_minotaur.qc:535
void ad_mino_summon8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon8, 2);
	// void() ad_mino_summon8 =[ $howl15, ad_mino_summon9 ] {ad_mino_sumeffect();ad_mino_sumball(1);};
	QCPP_STATE(87.0f, G->ad_mino_summon9);
	QCPP_CALL(577426, 0, qct::ad_mino_sumeffect);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(577428, 1, qct::ad_mino_sumball);
}

// ad/ad_mon_minotaur.qc:536
void ad_mino_summon9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon9, 2);
	// void() ad_mino_summon9 =[ $howl17, ad_mino_summon10 ] {ad_mino_sumeffect();ad_mino_sumball(2);};
	QCPP_STATE(89.0f, G->ad_mino_summon10);
	QCPP_CALL(577431, 0, qct::ad_mino_sumeffect);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(577433, 1, qct::ad_mino_sumball);
}

// ad/ad_mon_minotaur.qc:537
void ad_mino_summon10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon10, 2);
	// void() ad_mino_summon10 =[ $howl19, ad_mino_summon11 ] {ad_mino_sumeffect();ad_mino_sumball(3);};
	QCPP_STATE(91.0f, G->ad_mino_summon11);
	QCPP_CALL(577436, 0, qct::ad_mino_sumeffect);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(577438, 1, qct::ad_mino_sumball);
}

// ad/ad_mon_minotaur.qc:538
void ad_mino_summon11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon11, 2);
	// void() ad_mino_summon11 =[ $howl21, ad_mino_summon12 ] {ad_mino_sumeffect();ad_mino_sumball(4);};
	QCPP_STATE(93.0f, G->ad_mino_summon12);
	QCPP_CALL(577441, 0, qct::ad_mino_sumeffect);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(577443, 1, qct::ad_mino_sumball);
}

// ad/ad_mon_minotaur.qc:539
void ad_mino_summon12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon12, 2);
	// void() ad_mino_summon12 =[ $howl23, ad_mino_summon13 ] {ad_mino_sumeffect();ad_mino_sumball(5);};
	QCPP_STATE(95.0f, G->ad_mino_summon13);
	QCPP_CALL(577446, 0, qct::ad_mino_sumeffect);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(577448, 1, qct::ad_mino_sumball);
}

// ad/ad_mon_minotaur.qc:540
void ad_mino_summon13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon13, 2);
	// void() ad_mino_summon13 =[ $howl25, ad_mino_summon14 ] {ad_mino_sumeffect();ad_mino_sumball(6);};
	QCPP_STATE(97.0f, G->ad_mino_summon14);
	QCPP_CALL(577451, 0, qct::ad_mino_sumeffect);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(577453, 1, qct::ad_mino_sumball);
}

// ad/ad_mon_minotaur.qc:541
void ad_mino_summon14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon14, 2);
	// void() ad_mino_summon14 =[ $howl27, ad_mino_summon15 ] {ad_mino_sumeffect();ad_mino_sumball(7);};
	QCPP_STATE(99.0f, G->ad_mino_summon15);
	QCPP_CALL(577456, 0, qct::ad_mino_sumeffect);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(577458, 1, qct::ad_mino_sumball);
}

// ad/ad_mon_minotaur.qc:542
void ad_mino_summon15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon15, 2);
	const Ent self = game::self ();
	// void() ad_mino_summon15 =[ $howl29, ad_mino_summon16 ] {ad_minotaur_finish_attachment();
	QCPP_STATE(101.0f, G->ad_mino_summon16);
	qc::ad_minotaur_finish_attachment();
	// if (self.aflag == ad_TRUE) ad_particle_explode(self.pos1, 50, 3, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);};
	if (self->aflag == G->TRUE_)
	{
		qc::ad_particle_explode(self->pos1, 50.0f, 3.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	}
}

// ad/ad_mon_minotaur.qc:544
void ad_mino_summon16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon16, 2);
	// void() ad_mino_summon16 =[ $howl31, ad_mino_summon17 ] {};
	QCPP_STATE(103.0f, G->ad_mino_summon17);
}

// ad/ad_mon_minotaur.qc:545
void ad_mino_summon17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon17, 2);
	// void() ad_mino_summon17 =[ $howl33, ad_mino_summon18 ] {ad_ai_face();};
	QCPP_STATE(105.0f, G->ad_mino_summon18);
	QCPP_CALL(577475, 0, qct::ad_ai_face);
}

// ad/ad_mon_minotaur.qc:546
void ad_mino_summon18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon18, 2);
	float t0;
	// void() ad_mino_summon18 =[ $howl35, ad_mino_run ] {ad_ai_face();ad_SUB_AttackFinished (1 + 2*random());};
	QCPP_STATE(107.0f, G->ad_mino_run);
	qc::ad_ai_face();
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
}

// ad/ad_mon_minotaur.qc:552
void ad_mino_magic ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic, 1);
	float t0, t1;
	int ad_miniondef;
	// ad_minotaur_create_attachment();
	qc::ad_minotaur_create_attachment();
	// if (self.spawnflags & ad_MON_MINOTAUR_MINIONS && !self.ad_minion_active) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(G->self)->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_minotaurminion");
		ad_miniondef = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57120, "monster_minotaurminion"));
		// if (ad_miniondef.ad_classtype == ad_CT_CACHEGARGOYLE) ad_setup_minionsupport();
		if (E(ad_miniondef)->ad_classtype == G->ad_CT_CACHEGARGOYLE)
		{
			qc::ad_setup_minionsupport();
			// else {
			// dprint("\b[MINOTAUR]\b Cannot find minion template!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(69351, ".......... Cannot find minion template!\n"));
			// self.spawnflags = self.spawnflags - ad_MON_MINOTAUR_MINIONS;
			game::self ().set (&qfields::spawnflags, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// if (self.enemy.flags & ad_FL_CLIENT) {
		}
	}
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.spawnflags & ad_MON_MINOTAUR_MINIONS) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// if (ad_query_minionactive(self) == ad_TRUE) ad_mino_summon1();
			F(OFS_RETURN) = qc::ad_query_minionactive(G->self.ofs ());
			if (F(OFS_RETURN) == G->TRUE_)
			{
				qc::ad_mino_summon1();
				// else {
				goto s577537;
			}
			// if (self.ad_minion_baseattack > 0 ) ad_mino_magic1();
			if (E(G->self)->ad_minion_baseattack > 0.0f)
			{
				qc::ad_mino_magic1();
				// else ad_mino_run();
				goto s577537;
			}
			qc::ad_mino_run();
			// else ad_mino_magic1();
			goto s577537;
		}
		qc::ad_mino_magic1();
		// };
		return;
	}
	// else ad_mino_magic1();
	qc::ad_mino_magic1();
	// };
s577537:
}

// ad/ad_mon_minotaur.qc:592
void ad_mino_chargecheck (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_chargecheck, 2);
	float t0;
	// ad_ai_charge(ad_dist);
	qc::ad_ai_charge(ad_dist);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR, ad_MONAI_MELEEZTALL)) self.ad_th_melee();
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		QCALLD(E(G->self)->ad_th_melee);
	}
	// if (self.enemy.health < 1) self.think = ad_mino_run;
	if (E(E(G->self)->enemy)->health < 1.0f)
	{
		game::self ().set (&qfields::think, G->ad_mino_run);
		// };
		return;
	}
	// else if (self.ad_attack_finished < time) self.think = ad_mino_run;
	if (E(G->self)->ad_attack_finished < G->time)
	{
		game::self ().set (&qfields::think, G->ad_mino_run);
		// };
		return;
	}
	// else if (!ad_infront(self.enemy)) self.think = ad_mino_run;
	t0 = qc::ad_infront(QI(E(G->self)->enemy.bits ()));
	if (!QI(t0))
	{
		game::self ().set (&qfields::think, G->ad_mino_run);
	}
	// };
}

// ad/ad_mon_minotaur.qc:604
void ad_mino_charge1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge1, 3);
	// void() ad_mino_charge1 =[ $charge1, ad_mino_charge2 ] {ad_mino_chargecheck(34);};
	QCPP_STATE(24.0f, G->ad_mino_charge2);
	F(OFS_PARM0) = 34.0f;
	QCPP_CALL(577569, 1, qct::ad_mino_chargecheck);
}

// ad/ad_mon_minotaur.qc:605
void ad_mino_charge2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge2, 3);
	// void() ad_mino_charge2 =[ $charge3, ad_mino_charge3 ] {ad_mino_chargecheck(28);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(26.0f, G->ad_mino_charge3);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(577573, 1, qct::ad_mino_chargecheck);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(577575, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:606
void ad_mino_charge3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge3, 3);
	// void() ad_mino_charge3 =[ $charge5, ad_mino_charge4 ] {ad_mino_chargecheck(26);};
	QCPP_STATE(28.0f, G->ad_mino_charge4);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(577579, 1, qct::ad_mino_chargecheck);
}

// ad/ad_mon_minotaur.qc:607
void ad_mino_charge4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge4, 3);
	// void() ad_mino_charge4 =[ $charge7, ad_mino_charge5 ] {ad_mino_chargecheck(34);};
	QCPP_STATE(30.0f, G->ad_mino_charge5);
	F(OFS_PARM0) = 34.0f;
	QCPP_CALL(577583, 1, qct::ad_mino_chargecheck);
}

// ad/ad_mon_minotaur.qc:608
void ad_mino_charge5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge5, 3);
	// void() ad_mino_charge5 =[ $charge9, ad_mino_charge6 ] {ad_mino_chargecheck(28);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(32.0f, G->ad_mino_charge6);
	F(OFS_PARM0) = 28.0f;
	QCPP_CALL(577587, 1, qct::ad_mino_chargecheck);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(577589, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_minotaur.qc:609
void ad_mino_charge6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge6, 3);
	// void() ad_mino_charge6 =[ $charge11, ad_mino_charge1 ] {ad_mino_chargecheck(26);};
	QCPP_STATE(34.0f, G->ad_mino_charge1);
	F(OFS_PARM0) = 26.0f;
	QCPP_CALL(577593, 1, qct::ad_mino_chargecheck);
}

// ad/ad_mon_minotaur.qc:613
void ad_mino_charge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge, 5);
	int t0;
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	game::self ().set (&qfields::ideal_yaw, F(OFS_RETURN));
	// self.ad_attack_finished = time + 2 + random();
	t0 = QI(G->time + 2.0f);
	t0 = QI(QF(t0) + qbi::random());
	game::self ().set (&qfields::ad_attack_finished, QF(t0));
	// ad_mino_charge1();
	qc::ad_mino_charge1();
	// };
}

// ad/ad_mon_minotaur.qc:621
void ad_mino_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain1, 2);
	// void() ad_mino_pain1 = [ $pain1, ad_mino_pain2 ] {};
	QCPP_STATE(133.0f, G->ad_mino_pain2);
}

// ad/ad_mon_minotaur.qc:622
void ad_mino_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain2, 2);
	// void() ad_mino_pain2 = [ $pain2, ad_mino_pain3 ] {};
	QCPP_STATE(134.0f, G->ad_mino_pain3);
}

// ad/ad_mon_minotaur.qc:623
void ad_mino_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain3, 2);
	// void() ad_mino_pain3 = [ $pain3, ad_mino_pain4 ] {};
	QCPP_STATE(135.0f, G->ad_mino_pain4);
}

// ad/ad_mon_minotaur.qc:624
void ad_mino_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain4, 2);
	// void() ad_mino_pain4 = [ $pain4, ad_mino_pain5 ] {};
	QCPP_STATE(136.0f, G->ad_mino_pain5);
}

// ad/ad_mon_minotaur.qc:625
void ad_mino_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain5, 2);
	// void() ad_mino_pain5 = [ $pain5, ad_mino_pain6 ] {};
	QCPP_STATE(137.0f, G->ad_mino_pain6);
}

// ad/ad_mon_minotaur.qc:626
void ad_mino_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain6, 2);
	// void() ad_mino_pain6 = [ $pain6, ad_mino_pain7 ] {};
	QCPP_STATE(138.0f, G->ad_mino_pain7);
}

// ad/ad_mon_minotaur.qc:627
void ad_mino_pain7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain7, 2);
	// void() ad_mino_pain7 = [ $pain7, ad_mino_pain8 ] {};
	QCPP_STATE(139.0f, G->ad_mino_pain8);
}

// ad/ad_mon_minotaur.qc:628
void ad_mino_pain8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain8, 2);
	// void() ad_mino_pain8 = [ $pain8, ad_mino_run ] {};
	QCPP_STATE(140.0f, G->ad_mino_run);
}

// ad/ad_mon_minotaur.qc:633
void ad_mino_shake1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake1, 5);
	const Ent self = game::self ();
	// void() ad_mino_shake1 = [ $shake1, ad_mino_shake2 ] {self.ad_pain_finished = time + 2;};
	QCPP_STATE(141.0f, G->ad_mino_shake2);
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
}

// ad/ad_mon_minotaur.qc:634
void ad_mino_shake2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake2, 2);
	// void() ad_mino_shake2 = [ $shake3, ad_mino_shake3 ] {};
	QCPP_STATE(143.0f, G->ad_mino_shake3);
}

// ad/ad_mon_minotaur.qc:635
void ad_mino_shake3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake3, 2);
	// void() ad_mino_shake3 = [ $shake5, ad_mino_shake4 ] {};
	QCPP_STATE(145.0f, G->ad_mino_shake4);
}

// ad/ad_mon_minotaur.qc:636
void ad_mino_shake4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake4, 2);
	// void() ad_mino_shake4 = [ $shake7, ad_mino_shake5 ] {};
	QCPP_STATE(147.0f, G->ad_mino_shake5);
}

// ad/ad_mon_minotaur.qc:637
void ad_mino_shake5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake5, 2);
	// void() ad_mino_shake5 = [ $shake9, ad_mino_shake6 ] {};
	QCPP_STATE(149.0f, G->ad_mino_shake6);
}

// ad/ad_mon_minotaur.qc:638
void ad_mino_shake6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake6, 2);
	// void() ad_mino_shake6 = [ $shake11, ad_mino_shake7 ] {};
	QCPP_STATE(151.0f, G->ad_mino_shake7);
}

// ad/ad_mon_minotaur.qc:639
void ad_mino_shake7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake7, 2);
	// void() ad_mino_shake7 = [ $shake13, ad_mino_shake8 ] {};
	QCPP_STATE(153.0f, G->ad_mino_shake8);
}

// ad/ad_mon_minotaur.qc:640
void ad_mino_shake8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake8, 2);
	// void() ad_mino_shake8 = [ $shake15, ad_mino_shake9 ] {};
	QCPP_STATE(155.0f, G->ad_mino_shake9);
}

// ad/ad_mon_minotaur.qc:641
void ad_mino_shake9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake9, 2);
	// void() ad_mino_shake9 = [ $shake17, ad_mino_shake10 ] {};
	QCPP_STATE(157.0f, G->ad_mino_shake10);
}

// ad/ad_mon_minotaur.qc:642
void ad_mino_shake10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake10, 4);
	const Ent self = game::self ();
	// void() ad_mino_shake10 = [ $shake19, ad_mino_run ] {
	QCPP_STATE(159.0f, G->ad_mino_run);
	// if (self.ad_attack_rage == ad_FALSE && ad_infront(self.enemy)) self.think = ad_mino_charge;
	if (self->ad_attack_rage == G->cVR_OffHand && qc::ad_infront(QI(self->enemy.bits ())))
	{
		self.set (&qfields::think, G->ad_mino_charge);
	}
	// };
}

// ad/ad_mon_minotaur.qc:649
void ad_mino_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain, 3);
	const Ent self = game::self ();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// ad_minotaur_finish_attachment();
	qc::ad_minotaur_finish_attachment();
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::lip, F(OFS_RETURN));
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) {
		}
		if (self->ad_pain_check == 1.0f)
		{
			// if (self.spawnflags & ad_MON_MINOTAUR_MINIONS) ad_mino_pain1();
			if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				qc::ad_mino_pain1();
				// else {
				goto s577708;
			}
			// if (self.lip < 0.4) ad_mino_pain1();
			if (self->lip < 0.400000006f)
			{
				qc::ad_mino_pain1();
				// else ad_mino_shake1();
				goto s577708;
			}
			qc::ad_mino_shake1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.8;
			self.set (&qfields::ad_pain_finished, G->time + 0.800000012f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_mino_pain1();
			qc::ad_mino_pain1();
		}
		// };
	}
s577708:
}

// ad/ad_mon_minotaur.qc:678
void ad_mino_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death1, 2);
	// void() ad_mino_death1 = [ $death1, ad_mino_death2 ] {};
	QCPP_STATE(36.0f, G->ad_mino_death2);
}

// ad/ad_mon_minotaur.qc:679
void ad_mino_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death2, 3);
	// void() ad_mino_death2 = [ $death3, ad_mino_death3 ] {ad_ai_forward(2);ad_monster_check_gib();};
	QCPP_STATE(38.0f, G->ad_mino_death3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(577713, 1, qct::ad_ai_forward);
	QCPP_CALL(577714, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_minotaur.qc:680
void ad_mino_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death3, 3);
	// void() ad_mino_death3 = [ $death5, ad_mino_death4 ] {ad_ai_forward(4);ad_monster_check_gib();
	QCPP_STATE(40.0f, G->ad_mino_death4);
	qc::ad_ai_forward(4.0f);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_minotaur.qc:682
void ad_mino_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death4, 3);
	// void() ad_mino_death4 = [ $death7, ad_mino_death5 ] {ad_ai_forward(8);};
	QCPP_STATE(42.0f, G->ad_mino_death5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(577725, 1, qct::ad_ai_forward);
}

// ad/ad_mon_minotaur.qc:683
void ad_mino_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death5, 3);
	// void() ad_mino_death5 = [ $death9, ad_mino_death6 ] {ad_ai_forward(10);};
	QCPP_STATE(44.0f, G->ad_mino_death6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(577729, 1, qct::ad_ai_forward);
}

// ad/ad_mon_minotaur.qc:684
void ad_mino_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death6, 3);
	// void() ad_mino_death6 = [ $death11, ad_mino_death7 ] {ad_ai_forward(11);};
	QCPP_STATE(46.0f, G->ad_mino_death7);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(577733, 1, qct::ad_ai_forward);
}

// ad/ad_mon_minotaur.qc:685
void ad_mino_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death7, 3);
	// void() ad_mino_death7 = [ $death13, ad_mino_death8 ] {ad_ai_forward(11);};
	QCPP_STATE(48.0f, G->ad_mino_death8);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(577737, 1, qct::ad_ai_forward);
}

// ad/ad_mon_minotaur.qc:686
void ad_mino_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death8, 3);
	// void() ad_mino_death8 = [ $death15, ad_mino_death9 ] {ad_ai_forward(10);};
	QCPP_STATE(50.0f, G->ad_mino_death9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(577741, 1, qct::ad_ai_forward);
}

// ad/ad_mon_minotaur.qc:687
void ad_mino_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death9, 3);
	// void() ad_mino_death9 = [ $death17, ad_mino_death10 ] {ad_ai_forward(8);};
	QCPP_STATE(52.0f, G->ad_mino_death10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(577745, 1, qct::ad_ai_forward);
}

// ad/ad_mon_minotaur.qc:688
void ad_mino_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death10, 3);
	// void() ad_mino_death10 = [ $death19, ad_mino_death11 ] {ad_ai_forward(4);};
	QCPP_STATE(54.0f, G->ad_mino_death11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(577749, 1, qct::ad_ai_forward);
}

// ad/ad_mon_minotaur.qc:689
void ad_mino_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death11, 3);
	// void() ad_mino_death11 = [ $death21, ad_mino_death12 ] {ad_ai_forward(7);};
	QCPP_STATE(56.0f, G->ad_mino_death12);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(577753, 1, qct::ad_ai_forward);
}

// ad/ad_mon_minotaur.qc:690
void ad_mino_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death12, 3);
	// void() ad_mino_death12 = [ $death23, ad_mino_death13 ] {ad_ai_forward(4);};
	QCPP_STATE(58.0f, G->ad_mino_death13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(577757, 1, qct::ad_ai_forward);
}

// ad/ad_mon_minotaur.qc:691
void ad_mino_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death13, 2);
	// void() ad_mino_death13 = [ $death25, ad_mino_death14 ] {ad_monster_death_postcheck();};
	QCPP_STATE(60.0f, G->ad_mino_death14);
	QCPP_CALL(577760, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_minotaur.qc:692
void ad_mino_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death14, 2);
	// void() ad_mino_death14 = [ $death25, ad_mino_death14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(60.0f, G->ad_mino_death14);
	QCPP_CALL(577763, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_minotaur.qc:696
void ad_mino_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_die, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_minotaur_remove_attachment();
	qc::ad_minotaur_remove_attachment();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "minotaur/death.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69352, "minotaur/death.wav"), 1.0f, G->TRUE_);
		// ad_mino_death1 ();
		qc::ad_mino_death1();
	}
	// };
}

// ad/ad_mon_minotaur.qc:713
void ad_monster_minotaur ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_minotaur, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_minotaur.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69353, "progs/mon_minotaur.mdl")));
	// self.ad_headmdl = "progs/h_minotaur.mdl";  // Large head
	self.set (&qfields::ad_headmdl, game::Str (QSTR(69354, "progs/h_minotaur.mdl")));
	// self.ad_gib1mdl = "progs/gib_minoclaw1.mdl"; // Left claw
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69355, "progs/gib_minoclaw1.mdl")));
	// self.ad_gib2mdl = "progs/gib_minoclaw2.mdl"; // Right claw
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(69356, "progs/gib_minoclaw2.mdl")));
	// self.ad_gib3mdl = "progs/gib_minoleg1.mdl"; // foot
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(69357, "progs/gib_minoleg1.mdl")));
	// self.ad_gib4mdl = "progs/gib_minoleg2.mdl"; // foot
	self.set (&qfields::ad_gib4mdl, game::Str (QSTR(69358, "progs/gib_minoleg2.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_MBALL);  // Creating attachment
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_MBALL);
	// precache_model (ad_MODEL_PROJ_MPLASMA); // Plasma bolt
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_MPLASMA);
	// precache_model (ad_MODEL_PROJ_MPOISON); // Poison bolt
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_MPOISON);
	// precache_model (ad_MODEL_PROJ_MBLOOD);  // Blood bolt
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_MBLOOD);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
	// precache_model (self.ad_gib4mdl);
	QBUILTIN(qb::precache_model, self->ad_gib4mdl.bits ());
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip < 0.25) self.ad_gib1mdl = self.ad_gib4mdl;
	if (self->lip < 0.25f)
	{
		self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
		// else if (self.lip < 0.5) self.ad_gib2mdl = self.ad_gib4mdl;
	}
	else if (self->lip < 0.5f)
	{
		self.set (&qfields::ad_gib2mdl, self->ad_gib4mdl);
		// else if (self.lip < 0.75) self.ad_gib3mdl = self.ad_gib4mdl;
	}
	else if (self->lip < 0.75f)
	{
		self.set (&qfields::ad_gib3mdl, self->ad_gib4mdl);
	}
	// self.ad_idle_sound = "minotaur/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69359, "minotaur/idle1.wav")));
	// self.ad_idle_sound2 = "minotaur/idle2.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69360, "minotaur/idle2.wav")));
	// self.ad_idle_soundcom = "minotaur/idle1com.wav";
	self.set (&qfields::ad_idle_soundcom, game::Str (QSTR(69361, "minotaur/idle1com.wav")));
	// self.ad_idle_soundcom2 = "minotaur/idle2com.wav";
	self.set (&qfields::ad_idle_soundcom2, game::Str (QSTR(69362, "minotaur/idle2com.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom.bits ());
	// precache_sound (self.ad_idle_soundcom2);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom2.bits ());
	// precache_sound ("minotaur/swipe.wav");  // claw misses
	QBUILTIN(qb::precache_sound, QSTR(69264, "minotaur/swipe.wav"));
	// precache_sound ("minotaur/strike1.wav"); // claw hit1
	QBUILTIN(qb::precache_sound, QSTR(69265, "minotaur/strike1.wav"));
	// precache_sound ("minotaur/strike2.wav"); // claw hit2
	QBUILTIN(qb::precache_sound, QSTR(69266, "minotaur/strike2.wav"));
	// precache_sound ("minotaur/attack1start.wav"); // Short roar
	QBUILTIN(qb::precache_sound, QSTR(69267, "minotaur/attack1start.wav"));
	// precache_sound ("minotaur/attack1end.wav");  // Short roar
	QBUILTIN(qb::precache_sound, QSTR(69350, "minotaur/attack1end.wav"));
	// precache_sound ("minotaur/attack1long.wav"); // Enter rage mode
	QBUILTIN(qb::precache_sound, QSTR(69263, "minotaur/attack1long.wav"));
	// precache_sound ("minotaur/bolt_fire.wav");  // fire projectile
	QBUILTIN(qb::precache_sound, QSTR(69304, "minotaur/bolt_fire.wav"));
	// precache_sound (ad_SOUND_PLASMA_HIT);    // impact sounds
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// precache_sound ("minotaur/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(69352, "minotaur/death.wav"));
	// self.ad_pain_sound = "minotaur/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69363, "minotaur/pain1.wav")));
	// self.ad_pain_sound2 = "minotaur/pain2.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(69364, "minotaur/pain2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// self.ad_sight_sound = "minotaur/sight1.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69365, "minotaur/sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GIANT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->FL_CLIENT_);
	}
	// if (self.health < 1) self.health = 500;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 500.0f);
	}
	// self.ad_gibhealth = -60;   // Same as Shambler
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;   // Demon level
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_longanim = ad_TRUE;  // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;   // Does not repeat pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (!self.ad_infightextra) self.ad_infightextra = 2;
	if (!QI(self->ad_infightextra))
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// self.ad_steptype = ad_FS_TYPELARGE; // Giant sound
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_blockudeath = ad_TRUE;  // No humanoid death
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_deathstring = " was gored by a Minotaur\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69366, " was gored by a Minotaur\n")));
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '450 0 250';
	t0 = qc::ad_CheckZeroVector(self->ad_jumpdist) != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::ad_jumpdist, glm::vec3(450.0f, 0.0f, 250.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPMINONEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 577925, G->MIN_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPMINOFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 577931, G->VR_GRENSHOT_KNOCK_MIN_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = 0; self.ad_resist_cells = 0.5;
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.5f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_th_checkattack = ad_MinotaurCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_MinotaurCheckAttack);
	// self.ad_th_stand = ad_mino_stand1;
	self.set (&qfields::ad_th_stand, G->ad_mino_stand1);
	// self.ad_th_walk = ad_mino_walk1;
	self.set (&qfields::ad_th_walk, G->ad_mino_walk1);
	// self.ad_th_run = ad_mino_run;
	self.set (&qfields::ad_th_run, G->ad_mino_run);
	// self.ad_th_melee = ad_mino_melee;
	self.set (&qfields::ad_th_melee, G->ad_mino_melee);
	// self.ad_th_missile = ad_mino_magic;
	self.set (&qfields::ad_th_missile, G->ad_mino_magic);
	// self.ad_th_pain = ad_mino_pain;
	self.set (&qfields::ad_th_pain, G->ad_mino_pain);
	// self.ad_th_die = ad_mino_die;
	self.set (&qfields::ad_th_die, G->ad_mino_die);
	// self.ad_th_jump = ad_mino_jump1;
	self.set (&qfields::ad_th_jump, G->ad_mino_jump1);
	// self.ad_th_jumpexit = ad_mino_jump10;
	self.set (&qfields::ad_th_jumpexit, G->ad_mino_jump10);
	// self.ad_th_charge = ad_mino_howl1;
	self.set (&qfields::ad_th_charge, G->ad_mino_howl1);
	// if (self.spawnflags & ad_MON_MINOTAUR_MINIONS) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.ad_poisonous < 0) {
		if (self->ad_poisonous < 0.0f)
		{
			// self.ad_poisonous = ad_FALSE;   // Special version (blood/fire)
			self.set (&qfields::ad_poisonous, 0.0f);
			// self.ad_gibtype = ad_GIBTYPE_BLOOD; // blood trails
			self.set (&qfields::ad_gibtype, 0.0f);
			// self.ad_part_style = ad_PARTICLE_BURST_RED;
			self.set (&qfields::ad_part_style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else {
			// self.ad_poisonous = ad_TRUE;   // Poison version (default)
		}
		else
		{
			self.set (&qfields::ad_poisonous, G->TRUE_);
			// ad_precache_poisongibs();   // precache gibs
			qc::ad_precache_poisongibs();
			// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
			self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
			// self.ad_part_style = ad_PARTICLE_BURST_GREEN;
			self.set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
			// self.ad_exactskin = 1;    // Black skin + yellow eyes
		}
		self.set (&qfields::ad_exactskin, 1.0f);
		// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = 1;
		self.set (&qfields::ad_gib3skin, 1.0f);
		self.set (&qfields::ad_gib2skin, 1.0f);
		self.set (&qfields::ad_gib1skin, 1.0f);
		// if (!self.ad_minion_maxcount) self.ad_minion_maxcount = 3;
		if (!QI(self->ad_minion_maxcount))
		{
			self.set (&qfields::ad_minion_maxcount, 3.0f);
		}
		// else {
		// self.ad_poisonous = ad_FALSE;   // Default White version
	}
	else
	{
		self.set (&qfields::ad_poisonous, 0.0f);
		// self.ad_gibtype = ad_GIBTYPE_BLOOD; // blood trails
		self.set (&qfields::ad_gibtype, 0.0f);
		// self.ad_part_style = ad_PARTICLE_BURST_BLUE;
		self.set (&qfields::ad_part_style, G->FL_CLIENT_);
		// self.ad_classtype = ad_CT_MONMINOTAUR;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_MONMINOTAUR);
	// self.ad_classgroup = ad_CG_DEMON;
	self.set (&qfields::ad_classgroup, G->ad_CG_DEMON);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_mino_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand1 ();
	QCPP_DONEG();
}
void ad_mino_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand2 ();
	QCPP_DONEG();
}
void ad_mino_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand3 ();
	QCPP_DONEG();
}
void ad_mino_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand4 ();
	QCPP_DONEG();
}
void ad_mino_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand5 ();
	QCPP_DONEG();
}
void ad_mino_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand6 ();
	QCPP_DONEG();
}
void ad_mino_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand7 ();
	QCPP_DONEG();
}
void ad_mino_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand8 ();
	QCPP_DONEG();
}
void ad_mino_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand9 ();
	QCPP_DONEG();
}
void ad_mino_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand10 ();
	QCPP_DONEG();
}
void ad_mino_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand11 ();
	QCPP_DONEG();
}
void ad_mino_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_stand12 ();
	QCPP_DONEG();
}
void ad_mino_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk1 ();
	QCPP_DONEG();
}
void ad_mino_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk2 ();
	QCPP_DONEG();
}
void ad_mino_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk3 ();
	QCPP_DONEG();
}
void ad_mino_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk4 ();
	QCPP_DONEG();
}
void ad_mino_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk5 ();
	QCPP_DONEG();
}
void ad_mino_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk6 ();
	QCPP_DONEG();
}
void ad_mino_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk7 ();
	QCPP_DONEG();
}
void ad_mino_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk8 ();
	QCPP_DONEG();
}
void ad_mino_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk9 ();
	QCPP_DONEG();
}
void ad_mino_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk10 ();
	QCPP_DONEG();
}
void ad_mino_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk11 ();
	QCPP_DONEG();
}
void ad_mino_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_walk12 ();
	QCPP_DONEG();
}
void ad_mino_rage1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_rage1 ();
	QCPP_DONEG();
}
void ad_mino_rage2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_rage2 ();
	QCPP_DONEG();
}
void ad_mino_rage3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_rage3 ();
	QCPP_DONEG();
}
void ad_mino_rage4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_rage4 ();
	QCPP_DONEG();
}
void ad_mino_rage5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_rage5 ();
	QCPP_DONEG();
}
void ad_mino_rage6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_rage6 ();
	QCPP_DONEG();
}
void ad_mino_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run1 ();
	QCPP_DONEG();
}
void ad_mino_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run2 ();
	QCPP_DONEG();
}
void ad_mino_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run3 ();
	QCPP_DONEG();
}
void ad_mino_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run4 ();
	QCPP_DONEG();
}
void ad_mino_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run5 ();
	QCPP_DONEG();
}
void ad_mino_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run6 ();
	QCPP_DONEG();
}
void ad_mino_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run7 ();
	QCPP_DONEG();
}
void ad_mino_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run8 ();
	QCPP_DONEG();
}
void ad_mino_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run9 ();
	QCPP_DONEG();
}
void ad_mino_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run10 ();
	QCPP_DONEG();
}
void ad_mino_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run11 ();
	QCPP_DONEG();
}
void ad_mino_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run12 ();
	QCPP_DONEG();
}
void ad_mino_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_run ();
	QCPP_DONEG();
}
void ad_mino_howl1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl1 ();
	QCPP_DONEG();
}
void ad_mino_howl2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl2 ();
	QCPP_DONEG();
}
void ad_mino_howl3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl3 ();
	QCPP_DONEG();
}
void ad_mino_howl4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl4 ();
	QCPP_DONEG();
}
void ad_mino_howl5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl5 ();
	QCPP_DONEG();
}
void ad_mino_howl6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl6 ();
	QCPP_DONEG();
}
void ad_mino_howl7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl7 ();
	QCPP_DONEG();
}
void ad_mino_howl8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl8 ();
	QCPP_DONEG();
}
void ad_mino_howl9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl9 ();
	QCPP_DONEG();
}
void ad_mino_howl10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl10 ();
	QCPP_DONEG();
}
void ad_mino_howl11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl11 ();
	QCPP_DONEG();
}
void ad_mino_howl12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_howl12 ();
	QCPP_DONEG();
}
void ad_mino_claw ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_claw (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_mino_slapL1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapL1 ();
	QCPP_DONEG();
}
void ad_mino_slapL2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapL2 ();
	QCPP_DONEG();
}
void ad_mino_slapL3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapL3 ();
	QCPP_DONEG();
}
void ad_mino_slapL4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapL4 ();
	QCPP_DONEG();
}
void ad_mino_slapL5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapL5 ();
	QCPP_DONEG();
}
void ad_mino_slapL6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapL6 ();
	QCPP_DONEG();
}
void ad_mino_slapR1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapR1 ();
	QCPP_DONEG();
}
void ad_mino_slapR2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapR2 ();
	QCPP_DONEG();
}
void ad_mino_slapR3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapR3 ();
	QCPP_DONEG();
}
void ad_mino_slapR4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapR4 ();
	QCPP_DONEG();
}
void ad_mino_slapR5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapR5 ();
	QCPP_DONEG();
}
void ad_mino_slapR6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_slapR6 ();
	QCPP_DONEG();
}
void ad_mino_gore1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_gore1 ();
	QCPP_DONEG();
}
void ad_mino_gore2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_gore2 ();
	QCPP_DONEG();
}
void ad_mino_gore3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_gore3 ();
	QCPP_DONEG();
}
void ad_mino_gore4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_gore4 ();
	QCPP_DONEG();
}
void ad_mino_gore5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_gore5 ();
	QCPP_DONEG();
}
void ad_mino_gore6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_gore6 ();
	QCPP_DONEG();
}
void ad_mino_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_melee ();
	QCPP_DONEG();
}
void ad_mino_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_JumpTouch ();
	QCPP_DONEG();
}
void ad_mino_jump1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump1 ();
	QCPP_DONEG();
}
void ad_mino_jump2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump2 ();
	QCPP_DONEG();
}
void ad_mino_jump3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump3 ();
	QCPP_DONEG();
}
void ad_mino_jump4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump4 ();
	QCPP_DONEG();
}
void ad_mino_jump5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump5 ();
	QCPP_DONEG();
}
void ad_mino_jump6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump6 ();
	QCPP_DONEG();
}
void ad_mino_jump7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump7 ();
	QCPP_DONEG();
}
void ad_mino_jump8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump8 ();
	QCPP_DONEG();
}
void ad_mino_jump10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump10 ();
	QCPP_DONEG();
}
void ad_mino_jump12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_jump12 ();
	QCPP_DONEG();
}
void ad_minotaur_skin_type ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_minotaur_skin_type (I(OFS_PARM0));
}
void ad_minotaur_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_minotaur_create_attachment ();
	QCPP_DONEG();
}
void ad_minotaur_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_minotaur_finish_attachment ();
	QCPP_DONEG();
}
void ad_minotaur_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_minotaur_remove_attachment ();
	QCPP_DONEG();
}
void ad_minotaur_handball ()
{
	float *const qg = qcvm->globals;
	qc::ad_minotaur_handball (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_minotaur_hands ()
{
	float *const qg = qcvm->globals;
	qc::ad_minotaur_hands (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_minotaur_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_minotaur_fire (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_mino_magic1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic1 ();
	QCPP_DONEG();
}
void ad_mino_magic2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic2 ();
	QCPP_DONEG();
}
void ad_mino_magic3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic3 ();
	QCPP_DONEG();
}
void ad_mino_magic4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic4 ();
	QCPP_DONEG();
}
void ad_mino_magic5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic5 ();
	QCPP_DONEG();
}
void ad_mino_magic6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic6 ();
	QCPP_DONEG();
}
void ad_mino_magic7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic7 ();
	QCPP_DONEG();
}
void ad_mino_magic8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic8 ();
	QCPP_DONEG();
}
void ad_mino_magic9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic9 ();
	QCPP_DONEG();
}
void ad_mino_magic10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic10 ();
	QCPP_DONEG();
}
void ad_mino_magic11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic11 ();
	QCPP_DONEG();
}
void ad_mino_magic12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic12 ();
	QCPP_DONEG();
}
void ad_mino_magic13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic13 ();
	QCPP_DONEG();
}
void ad_mino_magic14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic14 ();
	QCPP_DONEG();
}
void ad_mino_magic15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic15 ();
	QCPP_DONEG();
}
void ad_mino_magic16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic16 ();
	QCPP_DONEG();
}
void ad_mino_sumeffect ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_sumeffect ();
	QCPP_DONEG();
}
void ad_mino_sumball ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_sumball (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_mino_summon1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon1 ();
	QCPP_DONEG();
}
void ad_mino_summon2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon2 ();
	QCPP_DONEG();
}
void ad_mino_summon3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon3 ();
	QCPP_DONEG();
}
void ad_mino_summon4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon4 ();
	QCPP_DONEG();
}
void ad_mino_summon5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon5 ();
	QCPP_DONEG();
}
void ad_mino_summon6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon6 ();
	QCPP_DONEG();
}
void ad_mino_summon7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon7 ();
	QCPP_DONEG();
}
void ad_mino_summon8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon8 ();
	QCPP_DONEG();
}
void ad_mino_summon9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon9 ();
	QCPP_DONEG();
}
void ad_mino_summon10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon10 ();
	QCPP_DONEG();
}
void ad_mino_summon11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon11 ();
	QCPP_DONEG();
}
void ad_mino_summon12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon12 ();
	QCPP_DONEG();
}
void ad_mino_summon13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon13 ();
	QCPP_DONEG();
}
void ad_mino_summon14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon14 ();
	QCPP_DONEG();
}
void ad_mino_summon15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon15 ();
	QCPP_DONEG();
}
void ad_mino_summon16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon16 ();
	QCPP_DONEG();
}
void ad_mino_summon17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon17 ();
	QCPP_DONEG();
}
void ad_mino_summon18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_summon18 ();
	QCPP_DONEG();
}
void ad_mino_magic ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_magic ();
	QCPP_DONEG();
}
void ad_mino_chargecheck ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_chargecheck (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_mino_charge1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_charge1 ();
	QCPP_DONEG();
}
void ad_mino_charge2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_charge2 ();
	QCPP_DONEG();
}
void ad_mino_charge3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_charge3 ();
	QCPP_DONEG();
}
void ad_mino_charge4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_charge4 ();
	QCPP_DONEG();
}
void ad_mino_charge5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_charge5 ();
	QCPP_DONEG();
}
void ad_mino_charge6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_charge6 ();
	QCPP_DONEG();
}
void ad_mino_charge ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_charge ();
	QCPP_DONEG();
}
void ad_mino_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_pain1 ();
	QCPP_DONEG();
}
void ad_mino_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_pain2 ();
	QCPP_DONEG();
}
void ad_mino_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_pain3 ();
	QCPP_DONEG();
}
void ad_mino_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_pain4 ();
	QCPP_DONEG();
}
void ad_mino_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_pain5 ();
	QCPP_DONEG();
}
void ad_mino_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_pain6 ();
	QCPP_DONEG();
}
void ad_mino_pain7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_pain7 ();
	QCPP_DONEG();
}
void ad_mino_pain8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_pain8 ();
	QCPP_DONEG();
}
void ad_mino_shake1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake1 ();
	QCPP_DONEG();
}
void ad_mino_shake2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake2 ();
	QCPP_DONEG();
}
void ad_mino_shake3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake3 ();
	QCPP_DONEG();
}
void ad_mino_shake4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake4 ();
	QCPP_DONEG();
}
void ad_mino_shake5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake5 ();
	QCPP_DONEG();
}
void ad_mino_shake6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake6 ();
	QCPP_DONEG();
}
void ad_mino_shake7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake7 ();
	QCPP_DONEG();
}
void ad_mino_shake8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake8 ();
	QCPP_DONEG();
}
void ad_mino_shake9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake9 ();
	QCPP_DONEG();
}
void ad_mino_shake10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_shake10 ();
	QCPP_DONEG();
}
void ad_mino_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_mino_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death1 ();
	QCPP_DONEG();
}
void ad_mino_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death2 ();
	QCPP_DONEG();
}
void ad_mino_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death3 ();
	QCPP_DONEG();
}
void ad_mino_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death4 ();
	QCPP_DONEG();
}
void ad_mino_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death5 ();
	QCPP_DONEG();
}
void ad_mino_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death6 ();
	QCPP_DONEG();
}
void ad_mino_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death7 ();
	QCPP_DONEG();
}
void ad_mino_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death8 ();
	QCPP_DONEG();
}
void ad_mino_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death9 ();
	QCPP_DONEG();
}
void ad_mino_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death10 ();
	QCPP_DONEG();
}
void ad_mino_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death11 ();
	QCPP_DONEG();
}
void ad_mino_death12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death12 ();
	QCPP_DONEG();
}
void ad_mino_death13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death13 ();
	QCPP_DONEG();
}
void ad_mino_death14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_death14 ();
	QCPP_DONEG();
}
void ad_mino_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_mino_die ();
	QCPP_DONEG();
}
void ad_monster_minotaur ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_minotaur ();
	QCPP_DONEG();
}
} // namespace qct
