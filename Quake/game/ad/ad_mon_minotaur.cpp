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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cannot_find_minion_template_nl {69351}; // ".......... Cannot find minion template!\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm minotaur_attack1end_wav {69350}; // "minotaur/attack1end.wav"
constexpr game::StrImm minotaur_attack1long_wav {69263}; // "minotaur/attack1long.wav"
constexpr game::StrImm minotaur_attack1start_wav {69267}; // "minotaur/attack1start.wav"
constexpr game::StrImm minotaur_bolt_fire_wav {69304}; // "minotaur/bolt_fire.wav"
constexpr game::StrImm minotaur_death_wav {69352}; // "minotaur/death.wav"
constexpr game::StrImm minotaur_idle1_wav {69359}; // "minotaur/idle1.wav"
constexpr game::StrImm minotaur_idle1com_wav {69361}; // "minotaur/idle1com.wav"
constexpr game::StrImm minotaur_idle2_wav {69360}; // "minotaur/idle2.wav"
constexpr game::StrImm minotaur_idle2com_wav {69362}; // "minotaur/idle2com.wav"
constexpr game::StrImm minotaur_pain1_wav {69363}; // "minotaur/pain1.wav"
constexpr game::StrImm minotaur_pain2_wav {69364}; // "minotaur/pain2.wav"
constexpr game::StrImm minotaur_sight1_wav {69365}; // "minotaur/sight1.wav"
constexpr game::StrImm minotaur_strike1_wav {69265}; // "minotaur/strike1.wav"
constexpr game::StrImm minotaur_strike2_wav {69266}; // "minotaur/strike2.wav"
constexpr game::StrImm minotaur_swipe_wav {69264}; // "minotaur/swipe.wav"
constexpr game::StrImm monster_minotaurminion {57120}; // "monster_minotaurminion"
constexpr game::StrImm progs_gib_minoclaw1_mdl {69355}; // "progs/gib_minoclaw1.mdl"
constexpr game::StrImm progs_gib_minoclaw2_mdl {69356}; // "progs/gib_minoclaw2.mdl"
constexpr game::StrImm progs_gib_minoleg1_mdl {69357}; // "progs/gib_minoleg1.mdl"
constexpr game::StrImm progs_gib_minoleg2_mdl {69358}; // "progs/gib_minoleg2.mdl"
constexpr game::StrImm progs_h_minotaur_mdl {69354}; // "progs/h_minotaur.mdl"
constexpr game::StrImm progs_mon_minotaur_mdl {69353}; // "progs/mon_minotaur.mdl"
constexpr game::StrImm was_gored_by_a_minotaur_nl {69366}; // " was gored by a Minotaur\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_minotaur.qc:78
void ad_mino_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand1);
	// void() ad_mino_stand1 =[ $stand1, ad_mino_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	game::self ().state (203.0f, G->ad_mino_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:79
void ad_mino_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand2);
	// void() ad_mino_stand2 =[ $stand3, ad_mino_stand3 ] {ad_ai_stand();};
	game::self ().state (205.0f, G->ad_mino_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:80
void ad_mino_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand3);
	// void() ad_mino_stand3 =[ $stand5, ad_mino_stand4 ] {ad_ai_stand();};
	game::self ().state (207.0f, G->ad_mino_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:81
void ad_mino_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand4);
	// void() ad_mino_stand4 =[ $stand7, ad_mino_stand5 ] {ad_ai_stand();};
	game::self ().state (209.0f, G->ad_mino_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:82
void ad_mino_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand5);
	// void() ad_mino_stand5 =[ $stand9, ad_mino_stand6 ] {ad_ai_stand();};
	game::self ().state (211.0f, G->ad_mino_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:83
void ad_mino_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand6);
	// void() ad_mino_stand6 =[ $stand11, ad_mino_stand7 ] {ad_ai_stand();};
	game::self ().state (213.0f, G->ad_mino_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:84
void ad_mino_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand7);
	// void() ad_mino_stand7 =[ $stand13, ad_mino_stand8 ] {ad_ai_stand();};
	game::self ().state (215.0f, G->ad_mino_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:85
void ad_mino_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand8);
	// void() ad_mino_stand8 =[ $stand15, ad_mino_stand9 ] {ad_ai_stand();};
	game::self ().state (217.0f, G->ad_mino_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:86
void ad_mino_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand9);
	// void() ad_mino_stand9 =[ $stand17, ad_mino_stand10 ] {ad_ai_stand();};
	game::self ().state (219.0f, G->ad_mino_stand10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:87
void ad_mino_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand10);
	// void() ad_mino_stand10 =[ $stand19, ad_mino_stand11 ] {ad_ai_stand();};
	game::self ().state (221.0f, G->ad_mino_stand11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:88
void ad_mino_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand11);
	// void() ad_mino_stand11 =[ $stand21, ad_mino_stand12 ] {ad_ai_stand();};
	game::self ().state (223.0f, G->ad_mino_stand12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:89
void ad_mino_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_stand12);
	// void() ad_mino_stand12 =[ $stand23, ad_mino_stand1 ] {ad_ai_stand();};
	game::self ().state (225.0f, G->ad_mino_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_minotaur.qc:92
void ad_mino_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk1);
	// void() ad_mino_walk1 =[ $walk1, ad_mino_walk2 ] {ad_monster_idle_sound();ad_ai_walk(12);};
	game::self ().state (227.0f, G->ad_mino_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (12.0f);
}

// ad/ad_mon_minotaur.qc:93
void ad_mino_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk2);
	// void() ad_mino_walk2 =[ $walk3, ad_mino_walk3 ] {ad_ai_walk(12);};
	game::self ().state (229.0f, G->ad_mino_walk3);
	qc::ad_ai_walk (12.0f);
}

// ad/ad_mon_minotaur.qc:94
void ad_mino_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk3);
	// void() ad_mino_walk3 =[ $walk5, ad_mino_walk4 ] {ad_ai_walk(9);};
	game::self ().state (231.0f, G->ad_mino_walk4);
	qc::ad_ai_walk (9.0f);
}

// ad/ad_mon_minotaur.qc:95
void ad_mino_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk4);
	// void() ad_mino_walk4 =[ $walk7, ad_mino_walk5 ] {ad_ai_walk(10);ad_monster_footstep(ad_FALSE);};
	game::self ().state (233.0f, G->ad_mino_walk5);
	qc::ad_ai_walk (10.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:96
void ad_mino_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk5);
	// void() ad_mino_walk5 =[ $walk9, ad_mino_walk6 ] {ad_ai_walk(4);};
	game::self ().state (235.0f, G->ad_mino_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_minotaur.qc:97
void ad_mino_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk6);
	// void() ad_mino_walk6 =[ $walk11, ad_mino_walk7 ] {ad_ai_walk(9);};
	game::self ().state (237.0f, G->ad_mino_walk7);
	qc::ad_ai_walk (9.0f);
}

// ad/ad_mon_minotaur.qc:98
void ad_mino_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk7);
	// void() ad_mino_walk7 =[ $walk13, ad_mino_walk8 ] {ad_ai_walk(12);};
	game::self ().state (239.0f, G->ad_mino_walk8);
	qc::ad_ai_walk (12.0f);
}

// ad/ad_mon_minotaur.qc:99
void ad_mino_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk8);
	// void() ad_mino_walk8 =[ $walk15, ad_mino_walk9 ] {ad_ai_walk(12);};
	game::self ().state (241.0f, G->ad_mino_walk9);
	qc::ad_ai_walk (12.0f);
}

// ad/ad_mon_minotaur.qc:100
void ad_mino_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk9);
	// void() ad_mino_walk9 =[ $walk17, ad_mino_walk10 ] {ad_ai_walk(9);};
	game::self ().state (243.0f, G->ad_mino_walk10);
	qc::ad_ai_walk (9.0f);
}

// ad/ad_mon_minotaur.qc:101
void ad_mino_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk10);
	// void() ad_mino_walk10 =[ $walk19, ad_mino_walk11 ] {ad_ai_walk(10);ad_monster_footstep(ad_FALSE);};
	game::self ().state (245.0f, G->ad_mino_walk11);
	qc::ad_ai_walk (10.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:102
void ad_mino_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk11);
	// void() ad_mino_walk11 =[ $walk21, ad_mino_walk12 ] {ad_ai_walk(4);};
	game::self ().state (247.0f, G->ad_mino_walk12);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_minotaur.qc:103
void ad_mino_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_walk12);
	// void() ad_mino_walk12 =[ $walk23, ad_mino_walk1 ] {ad_ai_walk(9);};
	game::self ().state (249.0f, G->ad_mino_walk1);
	qc::ad_ai_walk (9.0f);
}

// ad/ad_mon_minotaur.qc:110
void ad_mino_rage1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage1);
	// void() ad_mino_rage1 =[ $charge2, ad_mino_rage2 ] {ad_monster_idle_sound();ad_ai_run(34);};
	game::self ().state (25.0f, G->ad_mino_rage2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (34.0f);
}

// ad/ad_mon_minotaur.qc:111
void ad_mino_rage2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage2);
	// void() ad_mino_rage2 =[ $charge4, ad_mino_rage3 ] {ad_ai_run(28);ad_monster_footstep(ad_FALSE);};
	game::self ().state (27.0f, G->ad_mino_rage3);
	qc::ad_ai_run (28.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:112
void ad_mino_rage3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage3);
	// void() ad_mino_rage3 =[ $charge6, ad_mino_rage4 ] {ad_ai_run(26);};
	game::self ().state (29.0f, G->ad_mino_rage4);
	qc::ad_ai_run (26.0f);
}

// ad/ad_mon_minotaur.qc:113
void ad_mino_rage4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage4);
	// void() ad_mino_rage4 =[ $charge8, ad_mino_rage5 ] {ad_ai_run(34);};
	game::self ().state (31.0f, G->ad_mino_rage5);
	qc::ad_ai_run (34.0f);
}

// ad/ad_mon_minotaur.qc:114
void ad_mino_rage5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage5);
	// void() ad_mino_rage5 =[ $charge10, ad_mino_rage6 ] {ad_ai_run(28);ad_monster_footstep(ad_FALSE);};
	game::self ().state (33.0f, G->ad_mino_rage6);
	qc::ad_ai_run (28.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:115
void ad_mino_rage6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_rage6);
	// void() ad_mino_rage6 =[ $charge12, ad_mino_run ] {ad_ai_run(26);};
	game::self ().state (35.0f, G->ad_mino_run);
	qc::ad_ai_run (26.0f);
}

// ad/ad_mon_minotaur.qc:118
void ad_mino_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run1);
	// void() ad_mino_run1 =[ $walk1, ad_mino_run2 ] {ad_monster_idle_sound();ad_ai_run(12);};
	game::self ().state (227.0f, G->ad_mino_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_minotaur.qc:119
void ad_mino_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run2);
	// void() ad_mino_run2 =[ $walk3, ad_mino_run3 ] {ad_ai_run(12);};
	game::self ().state (229.0f, G->ad_mino_run3);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_minotaur.qc:120
void ad_mino_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run3);
	// void() ad_mino_run3 =[ $walk5, ad_mino_run4 ] {ad_ai_run(9);};
	game::self ().state (231.0f, G->ad_mino_run4);
	qc::ad_ai_run (9.0f);
}

// ad/ad_mon_minotaur.qc:121
void ad_mino_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run4);
	// void() ad_mino_run4 =[ $walk7, ad_mino_run5 ] {ad_ai_run(10);ad_monster_footstep(ad_FALSE);};
	game::self ().state (233.0f, G->ad_mino_run5);
	qc::ad_ai_run (10.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:122
void ad_mino_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run5);
	// void() ad_mino_run5 =[ $walk9, ad_mino_run6 ] {ad_ai_run(4);};
	game::self ().state (235.0f, G->ad_mino_run6);
	qc::ad_ai_run (4.0f);
}

// ad/ad_mon_minotaur.qc:123
void ad_mino_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run6);
	// void() ad_mino_run6 =[ $walk11, ad_mino_run7 ] {ad_ai_run(9);};
	game::self ().state (237.0f, G->ad_mino_run7);
	qc::ad_ai_run (9.0f);
}

// ad/ad_mon_minotaur.qc:124
void ad_mino_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run7);
	// void() ad_mino_run7 =[ $walk13, ad_mino_run8 ] {ad_ai_run(12);};
	game::self ().state (239.0f, G->ad_mino_run8);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_minotaur.qc:125
void ad_mino_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run8);
	// void() ad_mino_run8 =[ $walk15, ad_mino_run9 ] {ad_ai_run(12);};
	game::self ().state (241.0f, G->ad_mino_run9);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_minotaur.qc:126
void ad_mino_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run9);
	// void() ad_mino_run9 =[ $walk17, ad_mino_run10 ] {ad_ai_run(9);};
	game::self ().state (243.0f, G->ad_mino_run10);
	qc::ad_ai_run (9.0f);
}

// ad/ad_mon_minotaur.qc:127
void ad_mino_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run10);
	// void() ad_mino_run10 =[ $walk19, ad_mino_run11 ] {ad_ai_run(10);ad_monster_footstep(ad_FALSE);};
	game::self ().state (245.0f, G->ad_mino_run11);
	qc::ad_ai_run (10.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:128
void ad_mino_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run11);
	// void() ad_mino_run11 =[ $walk21, ad_mino_run12 ] {ad_ai_run(4);};
	game::self ().state (247.0f, G->ad_mino_run12);
	qc::ad_ai_run (4.0f);
}

// ad/ad_mon_minotaur.qc:129
void ad_mino_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run12);
	// void() ad_mino_run12 =[ $walk23, ad_mino_run ] {ad_ai_run(9);};
	game::self ().state (249.0f, G->ad_mino_run);
	qc::ad_ai_run (9.0f);
}

// ad/ad_mon_minotaur.qc:133
void ad_mino_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_run);
	// if (self.ad_attack_rage) ad_mino_rage1();
	if (E (G->self)->ad_attack_rage != 0.0f)
	{
		qc::ad_mino_rage1 ();
		// };
		return;
	}
	// else ad_mino_run1();
	qc::ad_mino_run1 ();
	// };
}

// ad/ad_mon_minotaur.qc:141
void ad_mino_howl1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl1);
	// void() ad_mino_howl1 =[ $howl1, ad_mino_howl2 ] {
	self.state (73.0f, G->ad_mino_howl2);
	// sound (self, ad_CHAN_WEAPON, "minotaur/attack1long.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::minotaur_attack1long_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_minotaur.qc:143
void ad_mino_howl2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl2);
	// void() ad_mino_howl2 =[ $howl3, ad_mino_howl3 ] {};
	game::self ().state (75.0f, G->ad_mino_howl3);
}

// ad/ad_mon_minotaur.qc:144
void ad_mino_howl3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl3);
	// void() ad_mino_howl3 =[ $howl5, ad_mino_howl4 ] {};
	game::self ().state (77.0f, G->ad_mino_howl4);
}

// ad/ad_mon_minotaur.qc:145
void ad_mino_howl4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl4);
	// void() ad_mino_howl4 =[ $howl7, ad_mino_howl5 ] {};
	game::self ().state (79.0f, G->ad_mino_howl5);
}

// ad/ad_mon_minotaur.qc:146
void ad_mino_howl5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl5);
	// void() ad_mino_howl5 =[ $howl9, ad_mino_howl6 ] {};
	game::self ().state (81.0f, G->ad_mino_howl6);
}

// ad/ad_mon_minotaur.qc:147
void ad_mino_howl6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl6);
	// void() ad_mino_howl6 =[ $howl19, ad_mino_howl7 ] {};
	game::self ().state (91.0f, G->ad_mino_howl7);
}

// ad/ad_mon_minotaur.qc:148
void ad_mino_howl7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl7);
	// void() ad_mino_howl7 =[ $howl21, ad_mino_howl8 ] {};
	game::self ().state (93.0f, G->ad_mino_howl8);
}

// ad/ad_mon_minotaur.qc:149
void ad_mino_howl8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl8);
	// void() ad_mino_howl8 =[ $howl23, ad_mino_howl9 ] {};
	game::self ().state (95.0f, G->ad_mino_howl9);
}

// ad/ad_mon_minotaur.qc:150
void ad_mino_howl9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl9);
	// void() ad_mino_howl9 =[ $howl25, ad_mino_howl10 ] {};
	game::self ().state (97.0f, G->ad_mino_howl10);
}

// ad/ad_mon_minotaur.qc:151
void ad_mino_howl10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl10);
	// void() ad_mino_howl10 =[ $howl27, ad_mino_howl11 ] {};
	game::self ().state (99.0f, G->ad_mino_howl11);
}

// ad/ad_mon_minotaur.qc:152
void ad_mino_howl11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl11);
	// void() ad_mino_howl11 =[ $howl29, ad_mino_howl12 ] {};
	game::self ().state (101.0f, G->ad_mino_howl12);
}

// ad/ad_mon_minotaur.qc:153
void ad_mino_howl12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_howl12);
	// void() ad_mino_howl12 =[ $howl31, ad_mino_run ] {};
	game::self ().state (103.0f, G->ad_mino_run);
}

// ad/ad_mon_minotaur.qc:159
void ad_mino_claw (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_claw);
	float ad_ldmg;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// VR_MeleeArc_TurnBegin(); ad_ai_face (); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)      // Turn towards enemy target
	qc::VR_MeleeArc_TurnBegin (game::self ());
	qc::ad_ai_face (game::self ());
	qc::VR_MeleeArc_TurnEnd (game::self ());
	// ad_ai_damagebreakable(50);   // Damage any breakables
	qc::ad_ai_damagebreakable (50.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR, ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE) || !self.enemy.takedamage) { // AD support: reach and m
	F (OFS_RETURN) = qc::ad_ai_checkmelee (game::self (), G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI (!qc::VR_MeleeBlow (game::self (), F (OFS_RETURN), float (ad_side != 0.0f), G->cVR_OffHand));
	if (!t0)
	{
		t1 = QI (!E (E (G->self)->enemy)->takedamage);
	}
	if (QF (t0) || QF (t1))
	{
		// sound (self, ad_CHAN_WEAPON, "minotaur/swipe.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::minotaur_swipe_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (self.lefty) sound (self, ad_CHAN_WEAPON, "minotaur/strike1.wav", 1, ad_ATTN_NORM);
	if (E (G->self)->lefty != 0.0f)
	{
		qc::sound (G->self, G->TRUE_, qstr::minotaur_strike1_wav, 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_WEAPON, "minotaur/strike2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::minotaur_strike2_wav, 1.0f, G->TRUE_);
		// self.lefty = 1 - self.lefty;
	}
	game::self ().set (&qfields::lefty, 1.0f - E (G->self)->lefty);
	// ad_ldmg = 12 + 6*random();
	t0 = QI (6.0f * qbi::random ());
	ad_ldmg = 12.0f + QF (t0);
	// if (self.ad_attack_rage) ad_ldmg = ad_ldmg*2;
	if (E (G->self)->ad_attack_rage != 0.0f)
	{
		ad_ldmg = ad_ldmg * 2.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// };
}

// ad/ad_mon_minotaur.qc:187
void ad_mino_slapL1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL1);
	// void() ad_mino_slapL1 =[ $bwalk19, ad_mino_slapL2 ] {ad_ai_charge(10);ad_monster_footstep(ad_FALSE);};
	self.state (18.0f, G->ad_mino_slapL2);
	qc::ad_ai_charge (self, 10.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:188
void ad_mino_slapL2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL2);
	// void() ad_mino_slapL2 =[ $bwalk21, ad_mino_slapL3 ] {ad_ai_charge(4);};
	self.state (20.0f, G->ad_mino_slapL3);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_minotaur.qc:189
void ad_mino_slapL3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL3);
	// void() ad_mino_slapL3 =[ $bwalk23, ad_mino_slapL4 ] {ad_ai_charge(9);};
	self.state (22.0f, G->ad_mino_slapL4);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_minotaur.qc:190
void ad_mino_slapL4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL4);
	// void() ad_mino_slapL4 =[ $bwalk1, ad_mino_slapL5 ] {ad_ai_charge(12);ad_mino_claw(-250);};
	game::self ().state (0.0f, G->ad_mino_slapL5);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_mino_claw (-250.0f);
}

// ad/ad_mon_minotaur.qc:191
void ad_mino_slapL5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL5);
	// void() ad_mino_slapL5 =[ $bwalk3, ad_mino_slapL6 ] {ad_ai_charge(12);};
	self.state (2.0f, G->ad_mino_slapL6);
	qc::ad_ai_charge (self, 12.0f);
}

// ad/ad_mon_minotaur.qc:192
void ad_mino_slapL6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapL6);
	// void() ad_mino_slapL6 =[ $bwalk5, ad_mino_slapR1 ] {ad_ai_charge(9);};
	self.state (4.0f, G->ad_mino_slapR1);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_minotaur.qc:194
void ad_mino_slapR1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR1);
	// void() ad_mino_slapR1 =[ $bwalk7, ad_mino_slapR2 ] {ad_ai_charge(10);ad_monster_footstep(ad_FALSE);};
	self.state (6.0f, G->ad_mino_slapR2);
	qc::ad_ai_charge (self, 10.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:195
void ad_mino_slapR2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR2);
	// void() ad_mino_slapR2 =[ $bwalk9, ad_mino_slapR3 ] {ad_ai_charge(4);};
	self.state (8.0f, G->ad_mino_slapR3);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_minotaur.qc:196
void ad_mino_slapR3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR3);
	// void() ad_mino_slapR3 =[ $bwalk11, ad_mino_slapR4 ] {ad_ai_charge(9);};
	self.state (10.0f, G->ad_mino_slapR4);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_minotaur.qc:197
void ad_mino_slapR4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR4);
	// void() ad_mino_slapR4 =[ $bwalk13, ad_mino_slapR5 ] {ad_ai_charge(12);ad_mino_claw(250);};
	game::self ().state (12.0f, G->ad_mino_slapR5);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_mino_claw (250.0f);
}

// ad/ad_mon_minotaur.qc:198
void ad_mino_slapR5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR5);
	// void() ad_mino_slapR5 =[ $bwalk15, ad_mino_slapR6 ] {ad_ai_charge(12);};
	self.state (14.0f, G->ad_mino_slapR6);
	qc::ad_ai_charge (self, 12.0f);
}

// ad/ad_mon_minotaur.qc:199
void ad_mino_slapR6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_slapR6);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// void() ad_mino_slapR6 =[ $bwalk17, ad_mino_run ] {ad_ai_charge(9);
	game::self ().state (16.0f, G->ad_mino_run);
	qc::ad_ai_charge (self, 9.0f);
	// if (random() < 0.5 && ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR, ad_MONAI_MELEEZTALL) &&
	t0 = qbi::random () < 0.5f && qc::ad_ai_checkmelee (self, G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (QI (t0))
	{
		// self.enemy.health > 0 && ad_visible(self.enemy)) self.think = ad_mino_slapL1;
		t1 = QI (E (self->enemy)->health > 0.0f);
	}
	if ((t0 && QF (t1)) && qc::ad_visible (self, self->enemy))
	{
		self.set (&qfields::think, G->ad_mino_slapL1);
	}
	// };
}

// ad/ad_mon_minotaur.qc:207
void ad_mino_gore1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore1);
	// void() ad_mino_gore1 =[ $gore2, ad_mino_gore2 ] {ad_ai_charge(34);};
	self.state (62.0f, G->ad_mino_gore2);
	qc::ad_ai_charge (self, 34.0f);
}

// ad/ad_mon_minotaur.qc:208
void ad_mino_gore2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore2);
	// void() ad_mino_gore2 =[ $gore4, ad_mino_gore3 ] {ad_ai_charge(28);ad_monster_footstep(ad_FALSE);};
	self.state (64.0f, G->ad_mino_gore3);
	qc::ad_ai_charge (self, 28.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:209
void ad_mino_gore3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore3);
	// void() ad_mino_gore3 =[ $gore6, ad_mino_gore4 ] {ad_ai_charge(26);ad_mino_claw(-250);};
	game::self ().state (66.0f, G->ad_mino_gore4);
	qc::ad_ai_charge (game::self (), 26.0f);
	qc::ad_mino_claw (-250.0f);
}

// ad/ad_mon_minotaur.qc:210
void ad_mino_gore4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore4);
	// void() ad_mino_gore4 =[ $gore8, ad_mino_gore5 ] {ad_ai_charge(34);};
	self.state (68.0f, G->ad_mino_gore5);
	qc::ad_ai_charge (self, 34.0f);
}

// ad/ad_mon_minotaur.qc:211
void ad_mino_gore5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore5);
	// void() ad_mino_gore5 =[ $gore10, ad_mino_gore6 ] {ad_ai_charge(28);ad_monster_footstep(ad_FALSE);};
	self.state (70.0f, G->ad_mino_gore6);
	qc::ad_ai_charge (self, 28.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:212
void ad_mino_gore6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_gore6);
	// void() ad_mino_gore6 =[ $gore12, ad_mino_run ] {ad_ai_charge(26);};
	self.state (72.0f, G->ad_mino_run);
	qc::ad_ai_charge (self, 26.0f);
}

// ad/ad_mon_minotaur.qc:216
void ad_mino_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_melee);
	float t0;
	// if (self.ad_attack_rage) ad_mino_gore1();
	if (self->ad_attack_rage != 0.0f)
	{
		qc::ad_mino_gore1 (self);
		// };
		return;
	}
	// if (random() < 0.5) ad_mino_slapR1();
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::ad_mino_slapR1 (self);
		// };
		return;
	}
	// else ad_mino_slapL1();
	qc::ad_mino_slapL1 (self);
	// };
}

// ad/ad_mon_minotaur.qc:230
void ad_mino_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(30);   // Damage any breakables
	qc::ad_ai_jumpbreakable (30.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// if (self.ad_jumptouch == other) self.jump_flag = time + ad_MONAI_JUMPTIMEOUT;
	if (E (G->self)->ad_jumptouch == G->other)
	{
		game::self ().set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	}
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if ( ad_CanDamage(other, self) ) {
	t0 = qc::ad_CanDamage (G->other, G->self) != 0.0f;
	if (QI (t0))
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 20 + 10*random();
			t0 = 10.0f * qbi::random ();
			ad_ldmg = 20.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_minotaur.qc:266
void ad_mino_jump1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump1);
	float t0;
	// void() ad_mino_jump1 =[ $jump1, ad_mino_jump2 ] {
	self.state (109.0f, G->ad_mino_jump2);
	// self.jump_flag = time + ad_MONAI_JUMPMINOTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_idle_soundcom, 1, ad_ATTN_NORM);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_idle_soundcom, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_VOICE, self.ad_idle_soundcom2, 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->ad_idle_soundcom2, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_minotaur.qc:272
void ad_mino_jump2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump2);
	// void() ad_mino_jump2 =[ $jump3, ad_mino_jump3 ] {ad_ai_face();};
	self.state (111.0f, G->ad_mino_jump3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_minotaur.qc:273
void ad_mino_jump3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump3);
	// void() ad_mino_jump3 =[ $jump5, ad_mino_jump4 ] {ad_ai_face();};
	self.state (113.0f, G->ad_mino_jump4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_minotaur.qc:274
void ad_mino_jump4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump4);
	float t0;
	glm::vec3 v0;
	// void() ad_mino_jump4 =[ $jump7, ad_mino_jump5 ] {
	self.state (115.0f, G->ad_mino_jump5);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPMINOTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_mino_JumpTouch;
	self.set (&qfields::touch, G->ad_mino_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_minotaur.qc:285
void ad_mino_jump5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump5);
	// void() ad_mino_jump5 =[ $jump9, ad_mino_jump6 ] {ad_ai_face();};
	self.state (117.0f, G->ad_mino_jump6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_minotaur.qc:286
void ad_mino_jump6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump6);
	// void() ad_mino_jump6 =[ $jump11, ad_mino_jump7 ] {};
	game::self ().state (119.0f, G->ad_mino_jump7);
}

// ad/ad_mon_minotaur.qc:287
void ad_mino_jump7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump7);
	// void() ad_mino_jump7 =[ $jump13, ad_mino_jump8 ] {ad_ai_face();};
	self.state (121.0f, G->ad_mino_jump8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_minotaur.qc:288
void ad_mino_jump8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump8);
	float t0, t1;
	// void() ad_mino_jump8 =[ $jump15, ad_mino_jump8 ] {
	self.state (123.0f, G->ad_mino_jump8);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360;  //random jump angle
		t0 = qbi::random () * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_mino_jump4;   // Keep jumping
		self.set (&qfields::think, G->ad_mino_jump4);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_minotaur.qc:297
void ad_mino_jump10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump10);
	// void() ad_mino_jump10 =[ $jump19, ad_mino_jump12 ] {ad_ai_charge(8);ad_monster_footstep(ad_FALSE);};
	self.state (127.0f, G->ad_mino_jump12);
	qc::ad_ai_charge (self, 8.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:298
void ad_mino_jump12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_jump12);
	float t0, t1;
	// void() ad_mino_jump12 =[ $jump23, ad_mino_run ] {ad_ai_charge(10);ad_ai_resetangles();
	self.state (131.0f, G->ad_mino_run);
	qc::ad_ai_charge (self, 10.0f);
	qc::ad_ai_resetangles (self);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR, ad_MONAI_MELEEZTALL) && self.enemy.health > 0)
	t0 = qc::ad_ai_checkmelee (self, G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.think = ad_mino_melee;
		self.set (&qfields::think, G->ad_mino_melee);
	}
	// };
}

// ad/ad_mon_minotaur.qc:308
float ad_minotaur_skin_type (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_skin_type);
	// if (ad_targ.spawnflags & ad_MON_MINOTAUR_MINIONS) {
	if ((float)((int)E (ad_targ)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (ad_targ.ad_poisonous) return ad_MINO_GREEN;
		if (E (ad_targ)->ad_poisonous != 0.0f)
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
void ad_minotaur_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = ad_MODEL_PROJ_MBALL;
		self->ad_attachment.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_MBALL));
	}
	// if (!self.ad_attachment2) {
	if (!self->ad_attachment2)
	{
		// self.ad_attachment2 = spawn();
		self.set (&qfields::ad_attachment2, bi::spawn ());
		// self.ad_attachment2.owner = self;
		self->ad_attachment2.set (&qfields::owner, self);
		// self.ad_attachment2.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment2.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment2.mdl = ad_MODEL_PROJ_MBALL;
		self->ad_attachment2.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_MBALL));
	}
	// };
}

// ad/ad_mon_minotaur.qc:338
void ad_minotaur_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_finish_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.state = ad_STATE_OFF;
		self->ad_attachment.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// setmodel(self.ad_attachment2, "");
		bi::setmodel (self->ad_attachment2, qstr::empty);
		// self.ad_attachment2.state = ad_STATE_OFF;
		self->ad_attachment2.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_minotaur.qc:351
void ad_minotaur_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// self.ad_attachment2.think = ad_SUB_Remove;
		self->ad_attachment2.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment2.nextthink = time + 0.1;
		self->ad_attachment2.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_minotaur.qc:364
void ad_minotaur_handball (Ent self, Ent ad_handent, glm::vec3 ad_orgofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_handball);
	glm::vec3 ad_org, v0;
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// ad_handent.state = ad_STATE_ON;
		ad_handent.set (&qfields::state, G->TRUE_);
		// setorigin(ad_handent, self.origin);
		bi::setorigin (ad_handent, self->origin);
		// setmodel(ad_handent, ad_handent.mdl);
		bi::setmodel (ad_handent, E (ad_handent)->mdl);
		// setsize (ad_handent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (ad_handent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_handent.movetype = ad_MOVETYPE_NONE;
		ad_handent.set (&qfields::movetype, 0.0f);
		// ad_handent.solid = ad_SOLID_NOT;
		ad_handent.set (&qfields::solid, 0.0f);
		// ad_handent.skin = ad_minotaur_skin_type(self);
		ad_handent.set (&qfields::skin, qc::ad_minotaur_skin_type (self));
		// ad_handent.alpha = 0.85;
		ad_handent.set (&qfields::alpha, 0.850000024f);
	}
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	// setorigin(ad_handent, ad_org);
	bi::setorigin (ad_handent, ad_org);
	// ad_handent.angles_y = rint(random()*359);
	F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
	QSETF (ad_handent, fld::angles_y, 577067, F (OFS_RETURN));
	// ad_handent.frame = ad_dbframe;
	ad_handent.set (&qfields::frame, ad_dbframe);
	// };
}

// ad/ad_mon_minotaur.qc:392
void ad_minotaur_hands (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_hands);
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_minotaur_handball(self.ad_attachment, ad_leftofs, ad_dbframe);
	qc::ad_minotaur_handball (self, self->ad_attachment, ad_leftofs, ad_dbframe);
	// ad_minotaur_handball(self.ad_attachment2, ad_rightofs, ad_dbframe);
	qc::ad_minotaur_handball (self, self->ad_attachment2, ad_rightofs, ad_dbframe);
	// };
}

// ad/ad_mon_minotaur.qc:408
void ad_minotaur_fire (Ent self, glm::vec3 ad_orgofs, float ad_angofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minotaur_fire);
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
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	// ad_dir = (self.enemy.origin - ad_org) + (v_right*(ad_angofs*30));
	v0 = E (self->enemy)->origin - ad_org;
	ad_dir = v0 + (G->v_right * (ad_angofs * 30.0f));
	// ad_dir = normalize (ad_dir);
	ad_dir = qbi::normalize (ad_dir);
	// if (self.spawnflags & ad_MON_MINOTAUR_MINIONS) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.ad_poisonous) ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MPOISON, self.ad_attack_speed);
		if (self->ad_poisonous != 0.0f)
		{
			qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_MPOISON, self->ad_attack_speed);
			// else ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MBLOOD, self.ad_attack_speed);
			return;
		}
		qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_MBLOOD, self->ad_attack_speed);
		// };
		return;
	}
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONMINOTAUR, self.ad_attack_speed);
	qc::ad_launch_plasma (self, ad_org, ad_dir, G->ad_CT_MONMINOTAUR, self->ad_attack_speed);
	// };
}

// ad/ad_mon_minotaur.qc:437
void ad_mino_magic1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic1);
	bool t0;
	// void() ad_mino_magic1 =[ $magic1, ad_mino_magic2 ] {ad_ai_face();
	self.state (161.0f, G->ad_mino_magic2);
	qc::ad_ai_face (self);
	// if (random() < 3) sound (self, ad_CHAN_BODY, "minotaur/attack1start.wav", 1, ad_ATTN_NORM);};
	t0 = qbi::random () < 3.0f;
	if (t0)
	{
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::minotaur_attack1start_wav, 1.0f, G->TRUE_);
	}
}

// ad/ad_mon_minotaur.qc:439
void ad_mino_magic2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic2);
	// void() ad_mino_magic2 =[ $magic3, ad_mino_magic3 ] {ad_minotaur_hands('34 0 44','-20 30 20',0);};
	self.state (163.0f, G->ad_mino_magic3);
	qc::ad_minotaur_hands (self, glm::vec3 (34.0f, 0.0f, 44.0f), glm::vec3 (-20.0f, 30.0f, 20.0f), 0.0f);
}

// ad/ad_mon_minotaur.qc:440
void ad_mino_magic3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic3);
	// void() ad_mino_magic3 =[ $magic5, ad_mino_magic4 ] {ad_minotaur_hands('30 -12 64','-20 44 28',1);};
	self.state (165.0f, G->ad_mino_magic4);
	qc::ad_minotaur_hands (self, glm::vec3 (30.0f, -12.0f, 64.0f), glm::vec3 (-20.0f, 44.0f, 28.0f), 1.0f);
}

// ad/ad_mon_minotaur.qc:441
void ad_mino_magic4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic4);
	// void() ad_mino_magic4 =[ $magic7, ad_mino_magic5 ] {ad_minotaur_hands('15 -16 88','-10 56 48',2);};
	self.state (167.0f, G->ad_mino_magic5);
	qc::ad_minotaur_hands (self, glm::vec3 (15.0f, -16.0f, 88.0f), glm::vec3 (-10.0f, 56.0f, 48.0f), 2.0f);
}

// ad/ad_mon_minotaur.qc:442
void ad_mino_magic5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic5);
	// void() ad_mino_magic5 =[ $magic9, ad_mino_magic6 ] {ad_minotaur_hands('0 -40 80','-10 48 76',3);};
	self.state (169.0f, G->ad_mino_magic6);
	qc::ad_minotaur_hands (self, glm::vec3 (0.0f, -40.0f, 80.0f), glm::vec3 (-10.0f, 48.0f, 76.0f), 3.0f);
}

// ad/ad_mon_minotaur.qc:443
void ad_mino_magic6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic6);
	// void() ad_mino_magic6 =[ $magic11, ad_mino_magic7 ] {ad_minotaur_hands('16 -36 72','-12 44 80',4);};
	self.state (171.0f, G->ad_mino_magic7);
	qc::ad_minotaur_hands (self, glm::vec3 (16.0f, -36.0f, 72.0f), glm::vec3 (-12.0f, 44.0f, 80.0f), 4.0f);
}

// ad/ad_mon_minotaur.qc:444
void ad_mino_magic7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic7);
	// void() ad_mino_magic7 =[ $magic13, ad_mino_magic8 ] {ad_minotaur_hands('36 -20 56','24 32 68',5);};
	self.state (173.0f, G->ad_mino_magic8);
	qc::ad_minotaur_hands (self, glm::vec3 (36.0f, -20.0f, 56.0f), glm::vec3 (24.0f, 32.0f, 68.0f), 5.0f);
}

// ad/ad_mon_minotaur.qc:446
void ad_mino_magic8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic8);
	bool t0;
	// void() ad_mino_magic8 =[ $magic15, ad_mino_magic9 ] {
	self.state (175.0f, G->ad_mino_magic9);
	// if (VR_AimCone_Wait(ad_mino_magic8, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_mino_magic8, G->TRUE_) != 0.0f;
	if (t0)
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "minotaur/bolt_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::minotaur_bolt_fire_wav, 1.0f, G->TRUE_);
	// ad_minotaur_hands('40 -3 46','40 1 44',6);ad_minotaur_fire('40 0 45',-2);};
	qc::ad_minotaur_hands (self, glm::vec3 (40.0f, -3.0f, 46.0f), glm::vec3 (40.0f, 1.0f, 44.0f), 6.0f);
	qc::ad_minotaur_fire (self, glm::vec3 (40.0f, 0.0f, 45.0f), -2.0f);
}

// ad/ad_mon_minotaur.qc:451
void ad_mino_magic9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic9);
	// void() ad_mino_magic9 =[ $magic17, ad_mino_magic10 ] {ad_ai_back(8);
	self.state (177.0f, G->ad_mino_magic10);
	qc::ad_ai_back (self, 8.0f);
	// ad_minotaur_hands('32 -2 44','32 2 44',5);ad_minotaur_fire('32 0 44',-1);};
	qc::ad_minotaur_hands (self, glm::vec3 (32.0f, -2.0f, 44.0f), glm::vec3 (32.0f, 2.0f, 44.0f), 5.0f);
	qc::ad_minotaur_fire (self, glm::vec3 (32.0f, 0.0f, 44.0f), -1.0f);
}

// ad/ad_mon_minotaur.qc:453
void ad_mino_magic10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic10);
	// void() ad_mino_magic10 =[ $magic19, ad_mino_magic11 ] {ad_ai_back(4);
	self.state (179.0f, G->ad_mino_magic11);
	qc::ad_ai_back (self, 4.0f);
	// ad_minotaur_hands('20 0 48','20 2 46',4);ad_minotaur_fire('20 0 47',0);};
	qc::ad_minotaur_hands (self, glm::vec3 (20.0f, 0.0f, 48.0f), glm::vec3 (20.0f, 2.0f, 46.0f), 4.0f);
	qc::ad_minotaur_fire (self, glm::vec3 (20.0f, 0.0f, 47.0f), 0.0f);
}

// ad/ad_mon_minotaur.qc:455
void ad_mino_magic11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic11);
	// void() ad_mino_magic11 =[ $magic21, ad_mino_magic12 ] {ad_ai_forward(4);ad_monster_footstep(ad_FALSE);
	self.state (181.0f, G->ad_mino_magic12);
	qc::ad_ai_forward (self, 4.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	// ad_minotaur_hands('28 0 50','28 2 48',3);ad_minotaur_fire('28 0 49',1);};
	qc::ad_minotaur_hands (self, glm::vec3 (28.0f, 0.0f, 50.0f), glm::vec3 (28.0f, 2.0f, 48.0f), 3.0f);
	qc::ad_minotaur_fire (self, glm::vec3 (28.0f, 0.0f, 49.0f), 1.0f);
}

// ad/ad_mon_minotaur.qc:457
void ad_mino_magic12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic12);
	// void() ad_mino_magic12 =[ $magic23, ad_mino_magic13 ] {ad_ai_forward(8);
	self.state (183.0f, G->ad_mino_magic13);
	qc::ad_ai_forward (self, 8.0f);
	// ad_minotaur_hands('44 0 46','44 2 44',2);ad_minotaur_fire('44 0 45',2);};
	qc::ad_minotaur_hands (self, glm::vec3 (44.0f, 0.0f, 46.0f), glm::vec3 (44.0f, 2.0f, 44.0f), 2.0f);
	qc::ad_minotaur_fire (self, glm::vec3 (44.0f, 0.0f, 45.0f), 2.0f);
}

// ad/ad_mon_minotaur.qc:460
void ad_mino_magic13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic13);
	int t0;
	glm::vec3 v0;
	// void() ad_mino_magic13 =[ $magic25, ad_mino_magic14 ] {
	self.state (185.0f, G->ad_mino_magic14);
	// ad_minotaur_finish_attachment();
	qc::ad_minotaur_finish_attachment (self);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.finalangle = self.origin + (v_forward * 44) + (v_up * 32);
	v0 = self->origin + (G->v_forward * 44.0f);
	self.set (&qfields::finalangle, v0 + (G->v_up * 32.0f));
	// ad_particle_explode(self.finalangle, 50, 3, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);
	qc::ad_particle_explode (self, self->finalangle, 50.0f, 3.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	// if (random() < 0.3) sound (self, ad_CHAN_BODY, "minotaur/attack1end.wav", 1, ad_ATTN_NORM);
	t0 = QI (qbi::random () < 0.300000012f);
	if (t0)
	{
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::minotaur_attack1end_wav, 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_minotaur.qc:472
void ad_mino_magic14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic14);
	// void() ad_mino_magic14 =[ $magic27, ad_mino_magic15 ] {};
	game::self ().state (187.0f, G->ad_mino_magic15);
}

// ad/ad_mon_minotaur.qc:473
void ad_mino_magic15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic15);
	// void() ad_mino_magic15 =[ $magic29, ad_mino_magic16 ] {ad_ai_face();};
	self.state (189.0f, G->ad_mino_magic16);
	qc::ad_ai_face (self);
}

// ad/ad_mon_minotaur.qc:474
void ad_mino_magic16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic16);
	// void() ad_mino_magic16 =[ $magic31, ad_mino_run ] {ad_ai_face();};
	self.state (191.0f, G->ad_mino_run);
	qc::ad_ai_face (self);
}

// ad/ad_mon_minotaur.qc:480
void ad_mino_sumeffect (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_sumeffect);
	float t0;
	glm::vec3 v0;
	// { ad_particle_debuff(self.origin+'0 0 64', 16, rint(4+random()*4), self.ad_part_style);};
	v0 = self->origin + glm::vec3 (0.0f, 0.0f, 64.0f);
	t0 = qbi::random () * 4.0f;
	qc::ad_particle_debuff (self, v0, 16.0f, qbi::rint (4.0f + t0), self->ad_part_style);
}

// ad/ad_mon_minotaur.qc:486
void ad_mino_sumball (Ent self, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_sumball);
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
		self->ad_attachment.set (&qfields::state, G->TRUE_);
		// setorigin(self.ad_attachment, self.pos2);
		bi::setorigin (self->ad_attachment, self->pos2);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// self.ad_attachment.skin = ad_minotaur_skin_type(self);
		t0 = self->ad_attachment.bits ();
		F (OFS_RETURN) = qc::ad_minotaur_skin_type (self);
		Ent (QI (t0)).set (&qfields::skin, F (OFS_RETURN));
	}
	// self.ad_attachment.angles_y = rint(random()*359);
	t0 = self->ad_attachment.bits ();
	F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
	QSETF (QI (t0), fld::angles_y, 577341, F (OFS_RETURN));
	// self.ad_attachment.frame = ad_dbframe;
	self->ad_attachment.set (&qfields::frame, ad_dbframe);
	// self.ad_attachment.lip = 0.3 + ((7-ad_dbframe) * 0.1);
	self->ad_attachment.set (&qfields::lip, 0.300000012f + ((7.0f - ad_dbframe) * 0.100000001f));
	// self.ad_attachment.alpha = self.ad_attachment.lip;
	self->ad_attachment.set (&qfields::alpha, E (self->ad_attachment)->lip);
	// ad_particle_explode(self.pos2, 5+random()*10, 3, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);
	t0 = qbi::random () * 10.0f;
	qc::ad_particle_explode (self, self->pos2, 5.0f + t0, 3.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	// };
}

// ad/ad_mon_minotaur.qc:514
void ad_mino_summon1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon1);
	// void() ad_mino_summon1 =[ $howl1, ad_mino_summon2 ] {ad_ai_face();self.ad_pain_finished = time + 2;};
	self.state (73.0f, G->ad_mino_summon2);
	qc::ad_ai_face (self);
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
}

// ad/ad_mon_minotaur.qc:515
void ad_mino_summon2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon2);
	// void() ad_mino_summon2 =[ $howl3, ad_mino_summon3 ] {ad_ai_face();};
	self.state (75.0f, G->ad_mino_summon3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_minotaur.qc:516
void ad_mino_summon3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon3);
	// void() ad_mino_summon3 =[ $howl5, ad_mino_summon4 ] {ad_ai_face();ad_mino_sumeffect();
	self.state (77.0f, G->ad_mino_summon4);
	qc::ad_ai_face (self);
	qc::ad_mino_sumeffect (self);
	// sound (self, ad_CHAN_BODY, "minotaur/attack1long.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::minotaur_attack1long_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_minotaur.qc:518
void ad_mino_summon4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon4);
	// void() ad_mino_summon4 =[ $howl7, ad_mino_summon5 ] {ad_mino_sumeffect();};
	self.state (79.0f, G->ad_mino_summon5);
	qc::ad_mino_sumeffect (self);
}

// ad/ad_mon_minotaur.qc:519
void ad_mino_summon5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon5);
	// void() ad_mino_summon5 =[ $howl9, ad_mino_summon6 ] {ad_mino_sumeffect();};
	self.state (81.0f, G->ad_mino_summon6);
	qc::ad_mino_sumeffect (self);
}

// ad/ad_mon_minotaur.qc:520
void ad_mino_summon6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon6);
	// void() ad_mino_summon6 =[ $howl11, ad_mino_summon7 ] {ad_mino_sumeffect();};
	self.state (83.0f, G->ad_mino_summon7);
	qc::ad_mino_sumeffect (self);
}

// ad/ad_mon_minotaur.qc:521
void ad_mino_summon7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon7);
	const Ent self = game::self ();
	glm::vec3 v0;
	// void() ad_mino_summon7 =[ $howl13, ad_mino_summon8 ] {ad_mino_sumeffect();
	self.state (85.0f, G->ad_mino_summon8);
	qc::ad_mino_sumeffect (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.pos1 = self.origin + self.view_ofs + v_forward*64 + v_up*32;
	v0 = self->origin + self->view_ofs;
	v0 = v0 + (G->v_forward * 64.0f);
	self.set (&qfields::pos1, v0 + (G->v_up * 32.0f));
	// self.aflag = ad_find_minionspace(self.pos1);
	self.set (&qfields::aflag, qc::ad_find_minionspace (self->pos1));
	// if (self.aflag == ad_TRUE) {
	if (self->aflag == G->TRUE_)
	{
		// ad_minion_gargoyle(self.pos1, self.enemy);
		qc::ad_minion_gargoyle (self->pos1, self->enemy);
		// self.pos2 = self.pos1 - '0 0 16'; // Origin of gargoyle
		self.set (&qfields::pos2, self->pos1 - glm::vec3 (0.0f, 0.0f, 16.0f));
		// ad_mino_sumball(0);
		qc::ad_mino_sumball (self, 0.0f);
	}
	// };
}

// ad/ad_mon_minotaur.qc:535
void ad_mino_summon8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon8);
	// void() ad_mino_summon8 =[ $howl15, ad_mino_summon9 ] {ad_mino_sumeffect();ad_mino_sumball(1);};
	self.state (87.0f, G->ad_mino_summon9);
	qc::ad_mino_sumeffect (self);
	qc::ad_mino_sumball (self, 1.0f);
}

// ad/ad_mon_minotaur.qc:536
void ad_mino_summon9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon9);
	// void() ad_mino_summon9 =[ $howl17, ad_mino_summon10 ] {ad_mino_sumeffect();ad_mino_sumball(2);};
	self.state (89.0f, G->ad_mino_summon10);
	qc::ad_mino_sumeffect (self);
	qc::ad_mino_sumball (self, 2.0f);
}

// ad/ad_mon_minotaur.qc:537
void ad_mino_summon10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon10);
	// void() ad_mino_summon10 =[ $howl19, ad_mino_summon11 ] {ad_mino_sumeffect();ad_mino_sumball(3);};
	self.state (91.0f, G->ad_mino_summon11);
	qc::ad_mino_sumeffect (self);
	qc::ad_mino_sumball (self, 3.0f);
}

// ad/ad_mon_minotaur.qc:538
void ad_mino_summon11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon11);
	// void() ad_mino_summon11 =[ $howl21, ad_mino_summon12 ] {ad_mino_sumeffect();ad_mino_sumball(4);};
	self.state (93.0f, G->ad_mino_summon12);
	qc::ad_mino_sumeffect (self);
	qc::ad_mino_sumball (self, 4.0f);
}

// ad/ad_mon_minotaur.qc:539
void ad_mino_summon12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon12);
	// void() ad_mino_summon12 =[ $howl23, ad_mino_summon13 ] {ad_mino_sumeffect();ad_mino_sumball(5);};
	self.state (95.0f, G->ad_mino_summon13);
	qc::ad_mino_sumeffect (self);
	qc::ad_mino_sumball (self, 5.0f);
}

// ad/ad_mon_minotaur.qc:540
void ad_mino_summon13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon13);
	// void() ad_mino_summon13 =[ $howl25, ad_mino_summon14 ] {ad_mino_sumeffect();ad_mino_sumball(6);};
	self.state (97.0f, G->ad_mino_summon14);
	qc::ad_mino_sumeffect (self);
	qc::ad_mino_sumball (self, 6.0f);
}

// ad/ad_mon_minotaur.qc:541
void ad_mino_summon14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon14);
	// void() ad_mino_summon14 =[ $howl27, ad_mino_summon15 ] {ad_mino_sumeffect();ad_mino_sumball(7);};
	self.state (99.0f, G->ad_mino_summon15);
	qc::ad_mino_sumeffect (self);
	qc::ad_mino_sumball (self, 7.0f);
}

// ad/ad_mon_minotaur.qc:542
void ad_mino_summon15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon15);
	// void() ad_mino_summon15 =[ $howl29, ad_mino_summon16 ] {ad_minotaur_finish_attachment();
	self.state (101.0f, G->ad_mino_summon16);
	qc::ad_minotaur_finish_attachment (self);
	// if (self.aflag == ad_TRUE) ad_particle_explode(self.pos1, 50, 3, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);};
	if (self->aflag == G->TRUE_)
	{
		qc::ad_particle_explode (self, self->pos1, 50.0f, 3.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	}
}

// ad/ad_mon_minotaur.qc:544
void ad_mino_summon16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon16);
	// void() ad_mino_summon16 =[ $howl31, ad_mino_summon17 ] {};
	game::self ().state (103.0f, G->ad_mino_summon17);
}

// ad/ad_mon_minotaur.qc:545
void ad_mino_summon17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon17);
	// void() ad_mino_summon17 =[ $howl33, ad_mino_summon18 ] {ad_ai_face();};
	self.state (105.0f, G->ad_mino_summon18);
	qc::ad_ai_face (self);
}

// ad/ad_mon_minotaur.qc:546
void ad_mino_summon18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_summon18);
	float t0;
	// void() ad_mino_summon18 =[ $howl35, ad_mino_run ] {ad_ai_face();ad_SUB_AttackFinished (1 + 2*random());};
	self.state (107.0f, G->ad_mino_run);
	qc::ad_ai_face (self);
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 1.0f + t0);
}

// ad/ad_mon_minotaur.qc:552
void ad_mino_magic ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_magic);
	float t0, t1;
	int ad_miniondef;
	// ad_minotaur_create_attachment();
	qc::ad_minotaur_create_attachment (game::self ());
	// if (self.spawnflags & ad_MON_MINOTAUR_MINIONS && !self.ad_minion_active) {
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !E (G->self)->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_minotaurminion");
		ad_miniondef = bi::find (G->world, fld::classname, qstr::monster_minotaurminion).ofs ();
		// if (ad_miniondef.ad_classtype == ad_CT_CACHEGARGOYLE) ad_setup_minionsupport();
		if (E (ad_miniondef)->ad_classtype == G->ad_CT_CACHEGARGOYLE)
		{
			qc::ad_setup_minionsupport (game::self ());
			// else {
			// dprint("\b[MINOTAUR]\b Cannot find minion template!\n");
		}
		else
		{
			bi::dprint (qstr::cannot_find_minion_template_nl);
			// self.spawnflags = self.spawnflags - ad_MON_MINOTAUR_MINIONS;
			game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
			// if (self.enemy.flags & ad_FL_CLIENT) {
		}
	}
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.spawnflags & ad_MON_MINOTAUR_MINIONS) {
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// if (ad_query_minionactive(self) == ad_TRUE) ad_mino_summon1();
			F (OFS_RETURN) = qc::ad_query_minionactive (G->self);
			if (F (OFS_RETURN) == G->TRUE_)
			{
				qc::ad_mino_summon1 (game::self ());
				// else {
				return;
			}
			// if (self.ad_minion_baseattack > 0 ) ad_mino_magic1();
			if (E (G->self)->ad_minion_baseattack > 0.0f)
			{
				qc::ad_mino_magic1 (game::self ());
				// else ad_mino_run();
				return;
			}
			qc::ad_mino_run ();
			// else ad_mino_magic1();
			return;
		}
		qc::ad_mino_magic1 (game::self ());
		// };
		return;
	}
	// else ad_mino_magic1();
	qc::ad_mino_magic1 (game::self ());
	// };
}

// ad/ad_mon_minotaur.qc:592
void ad_mino_chargecheck (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_chargecheck);
	float t0;
	// ad_ai_charge(ad_dist);
	qc::ad_ai_charge (game::self (), ad_dist);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR, ad_MONAI_MELEEZTALL)) self.ad_th_melee();
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		QCALLD (E (G->self)->ad_th_melee);
	}
	// if (self.enemy.health < 1) self.think = ad_mino_run;
	if (E (E (G->self)->enemy)->health < 1.0f)
	{
		game::self ().set (&qfields::think, G->ad_mino_run);
		// };
		return;
	}
	// else if (self.ad_attack_finished < time) self.think = ad_mino_run;
	if (E (G->self)->ad_attack_finished < G->time)
	{
		game::self ().set (&qfields::think, G->ad_mino_run);
		// };
		return;
	}
	// else if (!ad_infront(self.enemy)) self.think = ad_mino_run;
	t0 = qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (!QI (t0))
	{
		game::self ().set (&qfields::think, G->ad_mino_run);
	}
	// };
}

// ad/ad_mon_minotaur.qc:604
void ad_mino_charge1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge1);
	// void() ad_mino_charge1 =[ $charge1, ad_mino_charge2 ] {ad_mino_chargecheck(34);};
	game::self ().state (24.0f, G->ad_mino_charge2);
	qc::ad_mino_chargecheck (34.0f);
}

// ad/ad_mon_minotaur.qc:605
void ad_mino_charge2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge2);
	// void() ad_mino_charge2 =[ $charge3, ad_mino_charge3 ] {ad_mino_chargecheck(28);ad_monster_footstep(ad_FALSE);};
	game::self ().state (26.0f, G->ad_mino_charge3);
	qc::ad_mino_chargecheck (28.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:606
void ad_mino_charge3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge3);
	// void() ad_mino_charge3 =[ $charge5, ad_mino_charge4 ] {ad_mino_chargecheck(26);};
	game::self ().state (28.0f, G->ad_mino_charge4);
	qc::ad_mino_chargecheck (26.0f);
}

// ad/ad_mon_minotaur.qc:607
void ad_mino_charge4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge4);
	// void() ad_mino_charge4 =[ $charge7, ad_mino_charge5 ] {ad_mino_chargecheck(34);};
	game::self ().state (30.0f, G->ad_mino_charge5);
	qc::ad_mino_chargecheck (34.0f);
}

// ad/ad_mon_minotaur.qc:608
void ad_mino_charge5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge5);
	// void() ad_mino_charge5 =[ $charge9, ad_mino_charge6 ] {ad_mino_chargecheck(28);ad_monster_footstep(ad_FALSE);};
	game::self ().state (32.0f, G->ad_mino_charge6);
	qc::ad_mino_chargecheck (28.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_minotaur.qc:609
void ad_mino_charge6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge6);
	// void() ad_mino_charge6 =[ $charge11, ad_mino_charge1 ] {ad_mino_chargecheck(26);};
	game::self ().state (34.0f, G->ad_mino_charge1);
	qc::ad_mino_chargecheck (26.0f);
}

// ad/ad_mon_minotaur.qc:613
void ad_mino_charge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_charge);
	int t0;
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->enemy)->origin - E (G->self)->origin));
	// self.ad_attack_finished = time + 2 + random();
	t0 = QI (G->time + 2.0f);
	t0 = QI (QF (t0) + qbi::random ());
	game::self ().set (&qfields::ad_attack_finished, QF (t0));
	// ad_mino_charge1();
	qc::ad_mino_charge1 ();
	// };
}

// ad/ad_mon_minotaur.qc:621
void ad_mino_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain1);
	// void() ad_mino_pain1 = [ $pain1, ad_mino_pain2 ] {};
	game::self ().state (133.0f, G->ad_mino_pain2);
}

// ad/ad_mon_minotaur.qc:622
void ad_mino_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain2);
	// void() ad_mino_pain2 = [ $pain2, ad_mino_pain3 ] {};
	game::self ().state (134.0f, G->ad_mino_pain3);
}

// ad/ad_mon_minotaur.qc:623
void ad_mino_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain3);
	// void() ad_mino_pain3 = [ $pain3, ad_mino_pain4 ] {};
	game::self ().state (135.0f, G->ad_mino_pain4);
}

// ad/ad_mon_minotaur.qc:624
void ad_mino_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain4);
	// void() ad_mino_pain4 = [ $pain4, ad_mino_pain5 ] {};
	game::self ().state (136.0f, G->ad_mino_pain5);
}

// ad/ad_mon_minotaur.qc:625
void ad_mino_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain5);
	// void() ad_mino_pain5 = [ $pain5, ad_mino_pain6 ] {};
	game::self ().state (137.0f, G->ad_mino_pain6);
}

// ad/ad_mon_minotaur.qc:626
void ad_mino_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain6);
	// void() ad_mino_pain6 = [ $pain6, ad_mino_pain7 ] {};
	game::self ().state (138.0f, G->ad_mino_pain7);
}

// ad/ad_mon_minotaur.qc:627
void ad_mino_pain7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain7);
	// void() ad_mino_pain7 = [ $pain7, ad_mino_pain8 ] {};
	game::self ().state (139.0f, G->ad_mino_pain8);
}

// ad/ad_mon_minotaur.qc:628
void ad_mino_pain8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain8);
	// void() ad_mino_pain8 = [ $pain8, ad_mino_run ] {};
	game::self ().state (140.0f, G->ad_mino_run);
}

// ad/ad_mon_minotaur.qc:633
void ad_mino_shake1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake1);
	// void() ad_mino_shake1 = [ $shake1, ad_mino_shake2 ] {self.ad_pain_finished = time + 2;};
	self.state (141.0f, G->ad_mino_shake2);
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
}

// ad/ad_mon_minotaur.qc:634
void ad_mino_shake2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake2);
	// void() ad_mino_shake2 = [ $shake3, ad_mino_shake3 ] {};
	game::self ().state (143.0f, G->ad_mino_shake3);
}

// ad/ad_mon_minotaur.qc:635
void ad_mino_shake3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake3);
	// void() ad_mino_shake3 = [ $shake5, ad_mino_shake4 ] {};
	game::self ().state (145.0f, G->ad_mino_shake4);
}

// ad/ad_mon_minotaur.qc:636
void ad_mino_shake4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake4);
	// void() ad_mino_shake4 = [ $shake7, ad_mino_shake5 ] {};
	game::self ().state (147.0f, G->ad_mino_shake5);
}

// ad/ad_mon_minotaur.qc:637
void ad_mino_shake5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake5);
	// void() ad_mino_shake5 = [ $shake9, ad_mino_shake6 ] {};
	game::self ().state (149.0f, G->ad_mino_shake6);
}

// ad/ad_mon_minotaur.qc:638
void ad_mino_shake6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake6);
	// void() ad_mino_shake6 = [ $shake11, ad_mino_shake7 ] {};
	game::self ().state (151.0f, G->ad_mino_shake7);
}

// ad/ad_mon_minotaur.qc:639
void ad_mino_shake7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake7);
	// void() ad_mino_shake7 = [ $shake13, ad_mino_shake8 ] {};
	game::self ().state (153.0f, G->ad_mino_shake8);
}

// ad/ad_mon_minotaur.qc:640
void ad_mino_shake8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake8);
	// void() ad_mino_shake8 = [ $shake15, ad_mino_shake9 ] {};
	game::self ().state (155.0f, G->ad_mino_shake9);
}

// ad/ad_mon_minotaur.qc:641
void ad_mino_shake9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake9);
	// void() ad_mino_shake9 = [ $shake17, ad_mino_shake10 ] {};
	game::self ().state (157.0f, G->ad_mino_shake10);
}

// ad/ad_mon_minotaur.qc:642
void ad_mino_shake10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_shake10);
	// void() ad_mino_shake10 = [ $shake19, ad_mino_run ] {
	self.state (159.0f, G->ad_mino_run);
	// if (self.ad_attack_rage == ad_FALSE && ad_infront(self.enemy)) self.think = ad_mino_charge;
	if (self->ad_attack_rage == G->cVR_OffHand && qc::ad_infront (self, self->enemy))
	{
		self.set (&qfields::think, G->ad_mino_charge);
	}
	// };
}

// ad/ad_mon_minotaur.qc:649
void ad_mino_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// ad_minotaur_finish_attachment();
	qc::ad_minotaur_finish_attachment (self);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random();
		self.set (&qfields::lip, qbi::random ());
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) {
		}
		if (self->ad_pain_check == 1.0f)
		{
			// if (self.spawnflags & ad_MON_MINOTAUR_MINIONS) ad_mino_pain1();
			if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				qc::ad_mino_pain1 ();
				// else {
				return;
			}
			// if (self.lip < 0.4) ad_mino_pain1();
			if (self->lip < 0.400000006f)
			{
				qc::ad_mino_pain1 ();
				// else ad_mino_shake1();
				return;
			}
			qc::ad_mino_shake1 (self);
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
			qc::ad_mino_pain1 ();
		}
		// };
	}
}

// ad/ad_mon_minotaur.qc:678
void ad_mino_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death1);
	// void() ad_mino_death1 = [ $death1, ad_mino_death2 ] {};
	game::self ().state (36.0f, G->ad_mino_death2);
}

// ad/ad_mon_minotaur.qc:679
void ad_mino_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death2);
	// void() ad_mino_death2 = [ $death3, ad_mino_death3 ] {ad_ai_forward(2);ad_monster_check_gib();};
	game::self ().state (38.0f, G->ad_mino_death3);
	qc::ad_ai_forward (game::self (), 2.0f);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_minotaur.qc:680
void ad_mino_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death3);
	// void() ad_mino_death3 = [ $death5, ad_mino_death4 ] {ad_ai_forward(4);ad_monster_check_gib();
	game::self ().state (40.0f, G->ad_mino_death4);
	qc::ad_ai_forward (game::self (), 4.0f);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_minotaur.qc:682
void ad_mino_death4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death4);
	// void() ad_mino_death4 = [ $death7, ad_mino_death5 ] {ad_ai_forward(8);};
	self.state (42.0f, G->ad_mino_death5);
	qc::ad_ai_forward (self, 8.0f);
}

// ad/ad_mon_minotaur.qc:683
void ad_mino_death5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death5);
	// void() ad_mino_death5 = [ $death9, ad_mino_death6 ] {ad_ai_forward(10);};
	self.state (44.0f, G->ad_mino_death6);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_minotaur.qc:684
void ad_mino_death6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death6);
	// void() ad_mino_death6 = [ $death11, ad_mino_death7 ] {ad_ai_forward(11);};
	self.state (46.0f, G->ad_mino_death7);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_minotaur.qc:685
void ad_mino_death7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death7);
	// void() ad_mino_death7 = [ $death13, ad_mino_death8 ] {ad_ai_forward(11);};
	self.state (48.0f, G->ad_mino_death8);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_minotaur.qc:686
void ad_mino_death8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death8);
	// void() ad_mino_death8 = [ $death15, ad_mino_death9 ] {ad_ai_forward(10);};
	self.state (50.0f, G->ad_mino_death9);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_minotaur.qc:687
void ad_mino_death9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death9);
	// void() ad_mino_death9 = [ $death17, ad_mino_death10 ] {ad_ai_forward(8);};
	self.state (52.0f, G->ad_mino_death10);
	qc::ad_ai_forward (self, 8.0f);
}

// ad/ad_mon_minotaur.qc:688
void ad_mino_death10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death10);
	// void() ad_mino_death10 = [ $death19, ad_mino_death11 ] {ad_ai_forward(4);};
	self.state (54.0f, G->ad_mino_death11);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_minotaur.qc:689
void ad_mino_death11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death11);
	// void() ad_mino_death11 = [ $death21, ad_mino_death12 ] {ad_ai_forward(7);};
	self.state (56.0f, G->ad_mino_death12);
	qc::ad_ai_forward (self, 7.0f);
}

// ad/ad_mon_minotaur.qc:690
void ad_mino_death12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death12);
	// void() ad_mino_death12 = [ $death23, ad_mino_death13 ] {ad_ai_forward(4);};
	self.state (58.0f, G->ad_mino_death13);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_minotaur.qc:691
void ad_mino_death13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death13);
	// void() ad_mino_death13 = [ $death25, ad_mino_death14 ] {ad_monster_death_postcheck();};
	self.state (60.0f, G->ad_mino_death14);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_minotaur.qc:692
void ad_mino_death14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_death14);
	// void() ad_mino_death14 = [ $death25, ad_mino_death14 ] {ad_monster_deadbody_check();};
	self.state (60.0f, G->ad_mino_death14);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_minotaur.qc:696
void ad_mino_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mino_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// ad_minotaur_remove_attachment();
	qc::ad_minotaur_remove_attachment (game::self ());
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "minotaur/death.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::minotaur_death_wav, 1.0f, G->TRUE_);
		// ad_mino_death1 ();
		qc::ad_mino_death1 ();
	}
	// };
}

// ad/ad_mon_minotaur.qc:713
void ad_monster_minotaur ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_minotaur);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_minotaur.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_minotaur_mdl);
	// self.ad_headmdl = "progs/h_minotaur.mdl";  // Large head
	self.set (&qfields::ad_headmdl, qstr::progs_h_minotaur_mdl);
	// self.ad_gib1mdl = "progs/gib_minoclaw1.mdl"; // Left claw
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_minoclaw1_mdl);
	// self.ad_gib2mdl = "progs/gib_minoclaw2.mdl"; // Right claw
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_minoclaw2_mdl);
	// self.ad_gib3mdl = "progs/gib_minoleg1.mdl"; // foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_minoleg1_mdl);
	// self.ad_gib4mdl = "progs/gib_minoleg2.mdl"; // foot
	self.set (&qfields::ad_gib4mdl, qstr::progs_gib_minoleg2_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_MBALL);  // Creating attachment
	bi::precache_model (Str (G->ad_MODEL_PROJ_MBALL));
	// precache_model (ad_MODEL_PROJ_MPLASMA); // Plasma bolt
	bi::precache_model (Str (G->ad_MODEL_PROJ_MPLASMA));
	// precache_model (ad_MODEL_PROJ_MPOISON); // Poison bolt
	bi::precache_model (Str (G->ad_MODEL_PROJ_MPOISON));
	// precache_model (ad_MODEL_PROJ_MBLOOD);  // Blood bolt
	bi::precache_model (Str (G->ad_MODEL_PROJ_MBLOOD));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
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
	self.set (&qfields::ad_idle_sound, qstr::minotaur_idle1_wav);
	// self.ad_idle_sound2 = "minotaur/idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::minotaur_idle2_wav);
	// self.ad_idle_soundcom = "minotaur/idle1com.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::minotaur_idle1com_wav);
	// self.ad_idle_soundcom2 = "minotaur/idle2com.wav";
	self.set (&qfields::ad_idle_soundcom2, qstr::minotaur_idle2com_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound (self.ad_idle_soundcom2);
	bi::precache_sound (self->ad_idle_soundcom2);
	// precache_sound ("minotaur/swipe.wav");  // claw misses
	bi::precache_sound (qstr::minotaur_swipe_wav);
	// precache_sound ("minotaur/strike1.wav"); // claw hit1
	bi::precache_sound (qstr::minotaur_strike1_wav);
	// precache_sound ("minotaur/strike2.wav"); // claw hit2
	bi::precache_sound (qstr::minotaur_strike2_wav);
	// precache_sound ("minotaur/attack1start.wav"); // Short roar
	bi::precache_sound (qstr::minotaur_attack1start_wav);
	// precache_sound ("minotaur/attack1end.wav");  // Short roar
	bi::precache_sound (qstr::minotaur_attack1end_wav);
	// precache_sound ("minotaur/attack1long.wav"); // Enter rage mode
	bi::precache_sound (qstr::minotaur_attack1long_wav);
	// precache_sound ("minotaur/bolt_fire.wav");  // fire projectile
	bi::precache_sound (qstr::minotaur_bolt_fire_wav);
	// precache_sound (ad_SOUND_PLASMA_HIT);    // impact sounds
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// precache_sound ("minotaur/death.wav");
	bi::precache_sound (qstr::minotaur_death_wav);
	// self.ad_pain_sound = "minotaur/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::minotaur_pain1_wav);
	// self.ad_pain_sound2 = "minotaur/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::minotaur_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_sight_sound = "minotaur/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::minotaur_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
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
	if (!QI (self->ad_infightextra))
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// self.ad_steptype = ad_FS_TYPELARGE; // Giant sound
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_blockudeath = ad_TRUE;  // No humanoid death
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_deathstring = " was gored by a Minotaur\n";
	self.set (&qfields::ad_deathstring, qstr::was_gored_by_a_minotaur_nl);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '450 0 250';
	t0 = qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (450.0f, 0.0f, 250.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPMINONEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 577925, G->MIN_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPMINOFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 577931, G->VR_GRENSHOT_KNOCK_MIN_);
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
			qc::ad_precache_poisongibs ();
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
		if (!QI (self->ad_minion_maxcount))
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
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_mino_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand1 ();
	QCPP_DONEG ();
}
void ad_mino_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand2 ();
	QCPP_DONEG ();
}
void ad_mino_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand3 ();
	QCPP_DONEG ();
}
void ad_mino_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand4 ();
	QCPP_DONEG ();
}
void ad_mino_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand5 ();
	QCPP_DONEG ();
}
void ad_mino_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand6 ();
	QCPP_DONEG ();
}
void ad_mino_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand7 ();
	QCPP_DONEG ();
}
void ad_mino_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand8 ();
	QCPP_DONEG ();
}
void ad_mino_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand9 ();
	QCPP_DONEG ();
}
void ad_mino_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand10 ();
	QCPP_DONEG ();
}
void ad_mino_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand11 ();
	QCPP_DONEG ();
}
void ad_mino_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_stand12 ();
	QCPP_DONEG ();
}
void ad_mino_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk1 ();
	QCPP_DONEG ();
}
void ad_mino_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk2 ();
	QCPP_DONEG ();
}
void ad_mino_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk3 ();
	QCPP_DONEG ();
}
void ad_mino_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk4 ();
	QCPP_DONEG ();
}
void ad_mino_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk5 ();
	QCPP_DONEG ();
}
void ad_mino_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk6 ();
	QCPP_DONEG ();
}
void ad_mino_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk7 ();
	QCPP_DONEG ();
}
void ad_mino_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk8 ();
	QCPP_DONEG ();
}
void ad_mino_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk9 ();
	QCPP_DONEG ();
}
void ad_mino_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk10 ();
	QCPP_DONEG ();
}
void ad_mino_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk11 ();
	QCPP_DONEG ();
}
void ad_mino_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_walk12 ();
	QCPP_DONEG ();
}
void ad_mino_rage1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_rage1 ();
	QCPP_DONEG ();
}
void ad_mino_rage2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_rage2 ();
	QCPP_DONEG ();
}
void ad_mino_rage3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_rage3 ();
	QCPP_DONEG ();
}
void ad_mino_rage4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_rage4 ();
	QCPP_DONEG ();
}
void ad_mino_rage5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_rage5 ();
	QCPP_DONEG ();
}
void ad_mino_rage6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_rage6 ();
	QCPP_DONEG ();
}
void ad_mino_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run1 ();
	QCPP_DONEG ();
}
void ad_mino_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run2 ();
	QCPP_DONEG ();
}
void ad_mino_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run3 ();
	QCPP_DONEG ();
}
void ad_mino_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run4 ();
	QCPP_DONEG ();
}
void ad_mino_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run5 ();
	QCPP_DONEG ();
}
void ad_mino_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run6 ();
	QCPP_DONEG ();
}
void ad_mino_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run7 ();
	QCPP_DONEG ();
}
void ad_mino_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run8 ();
	QCPP_DONEG ();
}
void ad_mino_run9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run9 ();
	QCPP_DONEG ();
}
void ad_mino_run10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run10 ();
	QCPP_DONEG ();
}
void ad_mino_run11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run11 ();
	QCPP_DONEG ();
}
void ad_mino_run12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run12 ();
	QCPP_DONEG ();
}
void ad_mino_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_run ();
	QCPP_DONEG ();
}
void ad_mino_howl1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl1 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_howl2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl2 ();
	QCPP_DONEG ();
}
void ad_mino_howl3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl3 ();
	QCPP_DONEG ();
}
void ad_mino_howl4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl4 ();
	QCPP_DONEG ();
}
void ad_mino_howl5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl5 ();
	QCPP_DONEG ();
}
void ad_mino_howl6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl6 ();
	QCPP_DONEG ();
}
void ad_mino_howl7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl7 ();
	QCPP_DONEG ();
}
void ad_mino_howl8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl8 ();
	QCPP_DONEG ();
}
void ad_mino_howl9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl9 ();
	QCPP_DONEG ();
}
void ad_mino_howl10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl10 ();
	QCPP_DONEG ();
}
void ad_mino_howl11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl11 ();
	QCPP_DONEG ();
}
void ad_mino_howl12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_howl12 ();
	QCPP_DONEG ();
}
void ad_mino_claw ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_claw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_mino_slapL1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapL1 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_slapL2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapL2 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_slapL3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapL3 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_slapL4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapL4 ();
	QCPP_DONEG ();
}
void ad_mino_slapL5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapL5 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_slapL6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapL6 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_slapR1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapR1 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_slapR2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapR2 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_slapR3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapR3 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_slapR4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapR4 ();
	QCPP_DONEG ();
}
void ad_mino_slapR5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapR5 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_slapR6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_slapR6 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_gore1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_gore1 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_gore2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_gore2 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_gore3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_gore3 ();
	QCPP_DONEG ();
}
void ad_mino_gore4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_gore4 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_gore5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_gore5 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_gore6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_gore6 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_melee (game::self ());
	QCPP_DONEG ();
}
void ad_mino_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_JumpTouch ();
	QCPP_DONEG ();
}
void ad_mino_jump1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump1 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_jump2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump2 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_jump3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump3 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_jump4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump4 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_jump5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump5 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_jump6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump6 ();
	QCPP_DONEG ();
}
void ad_mino_jump7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump7 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_jump8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump8 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_jump10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump10 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_jump12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_jump12 (game::self ());
	QCPP_DONEG ();
}
void ad_minotaur_skin_type ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_minotaur_skin_type (Ent (I (OFS_PARM0)));
}
void ad_minotaur_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_minotaur_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_minotaur_finish_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_minotaur_finish_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_minotaur_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_minotaur_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_minotaur_handball ()
{
	float* const qg = qcvm->globals;
	qc::ad_minotaur_handball (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_minotaur_hands ()
{
	float* const qg = qcvm->globals;
	qc::ad_minotaur_hands (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_minotaur_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_minotaur_fire (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_mino_magic1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic1 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic2 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic3 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic4 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic5 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic6 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic7 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic8 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic9 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic10 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic11 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic12 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic13 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic14 ();
	QCPP_DONEG ();
}
void ad_mino_magic15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic15 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic16 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_sumeffect ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_sumeffect (game::self ());
	QCPP_DONEG ();
}
void ad_mino_sumball ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_sumball (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_mino_summon1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon1 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon2 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon3 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon4 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon5 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon6 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon7 ();
	QCPP_DONEG ();
}
void ad_mino_summon8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon8 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon9 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon10 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon11 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon12 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon13 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon14 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon15 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon16 ();
	QCPP_DONEG ();
}
void ad_mino_summon17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon17 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_summon18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_summon18 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_magic ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_magic ();
	QCPP_DONEG ();
}
void ad_mino_chargecheck ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_chargecheck (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_mino_charge1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_charge1 ();
	QCPP_DONEG ();
}
void ad_mino_charge2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_charge2 ();
	QCPP_DONEG ();
}
void ad_mino_charge3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_charge3 ();
	QCPP_DONEG ();
}
void ad_mino_charge4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_charge4 ();
	QCPP_DONEG ();
}
void ad_mino_charge5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_charge5 ();
	QCPP_DONEG ();
}
void ad_mino_charge6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_charge6 ();
	QCPP_DONEG ();
}
void ad_mino_charge ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_charge ();
	QCPP_DONEG ();
}
void ad_mino_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_pain1 ();
	QCPP_DONEG ();
}
void ad_mino_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_pain2 ();
	QCPP_DONEG ();
}
void ad_mino_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_pain3 ();
	QCPP_DONEG ();
}
void ad_mino_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_pain4 ();
	QCPP_DONEG ();
}
void ad_mino_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_pain5 ();
	QCPP_DONEG ();
}
void ad_mino_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_pain6 ();
	QCPP_DONEG ();
}
void ad_mino_pain7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_pain7 ();
	QCPP_DONEG ();
}
void ad_mino_pain8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_pain8 ();
	QCPP_DONEG ();
}
void ad_mino_shake1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake1 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_shake2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake2 ();
	QCPP_DONEG ();
}
void ad_mino_shake3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake3 ();
	QCPP_DONEG ();
}
void ad_mino_shake4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake4 ();
	QCPP_DONEG ();
}
void ad_mino_shake5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake5 ();
	QCPP_DONEG ();
}
void ad_mino_shake6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake6 ();
	QCPP_DONEG ();
}
void ad_mino_shake7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake7 ();
	QCPP_DONEG ();
}
void ad_mino_shake8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake8 ();
	QCPP_DONEG ();
}
void ad_mino_shake9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake9 ();
	QCPP_DONEG ();
}
void ad_mino_shake10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_shake10 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_mino_death1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death1 ();
	QCPP_DONEG ();
}
void ad_mino_death2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death2 ();
	QCPP_DONEG ();
}
void ad_mino_death3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death3 ();
	QCPP_DONEG ();
}
void ad_mino_death4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death4 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death5 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death6 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death7 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death8 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death9 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death10 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death11 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death12 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death13 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_death14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_death14 (game::self ());
	QCPP_DONEG ();
}
void ad_mino_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_mino_die ();
	QCPP_DONEG ();
}
void ad_monster_minotaur ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_minotaur ();
	QCPP_DONEG ();
}
} // namespace qct
