// ad_mon_xmas_elf.cpp -- the game code of QuakeC's ad/ad_mon_xmas_elf.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_xmas.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_xmas_elf.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_elf_stand1 = 18099;
constexpr int ad_elf_stand2 = 18100;
constexpr int ad_elf_stand3 = 18101;
constexpr int ad_elf_stand4 = 18102;
constexpr int ad_elf_stand5 = 18103;
constexpr int ad_elf_stand6 = 18104;
constexpr int ad_elf_stand7 = 18105;
constexpr int ad_elf_stand8 = 18106;
constexpr int ad_elf_walk1 = 18107;
constexpr int ad_elf_walk2 = 18108;
constexpr int ad_elf_walk3 = 18109;
constexpr int ad_elf_walk4 = 18110;
constexpr int ad_elf_walk5 = 18111;
constexpr int ad_elf_walk6 = 18112;
constexpr int ad_elf_walk7 = 18113;
constexpr int ad_elf_walk8 = 18114;
constexpr int ad_elf_walk9 = 18115;
constexpr int ad_elf_walk10 = 18116;
constexpr int ad_elf_walk11 = 18117;
constexpr int ad_elf_walk12 = 18118;
constexpr int ad_elf_run1 = 18119;
constexpr int ad_elf_run2 = 18120;
constexpr int ad_elf_run3 = 18121;
constexpr int ad_elf_run4 = 18122;
constexpr int ad_elf_run5 = 18123;
constexpr int ad_elf_run6 = 18124;
constexpr int ad_elf_run7 = 18125;
constexpr int ad_elf_run8 = 18126;
constexpr int ad_elf_run9 = 18127;
constexpr int ad_elf_run10 = 18128;
constexpr int ad_elf_slide1 = 18129;
constexpr int ad_elf_slide2 = 18130;
constexpr int ad_elf_slide3 = 18131;
constexpr int ad_elf_slide4 = 18132;
constexpr int ad_elf_slide5 = 18133;
constexpr int ad_elf_slide6 = 18134;
constexpr int ad_elf_slide7 = 18135;
constexpr int ad_elf_shot = 18136;
constexpr int ad_elf_magic1 = 18137;
constexpr int ad_elf_magic2 = 18138;
constexpr int ad_elf_magic3 = 18139;
constexpr int ad_elf_magic4 = 18140;
constexpr int ad_elf_magic5 = 18141;
constexpr int ad_elf_magic6 = 18142;
constexpr int ad_elf_magic7 = 18143;
constexpr int ad_elf_magic8 = 18144;
constexpr int ad_elf_magic9 = 18145;
constexpr int ad_elf_magic10 = 18146;
constexpr int ad_elf_magic11 = 18147;
constexpr int ad_elf_magic12 = 18148;
constexpr int ad_elf_melee = 18149;
constexpr int ad_elf_cane1 = 18150;
constexpr int ad_elf_cane2 = 18151;
constexpr int ad_elf_cane3 = 18152;
constexpr int ad_elf_cane4 = 18153;
constexpr int ad_elf_cane5 = 18154;
constexpr int ad_Elf_JumpTouch = 18155;
constexpr int ad_elf_leap1 = 18156;
constexpr int ad_elf_leap2 = 18157;
constexpr int ad_elf_leap3 = 18158;
constexpr int ad_elf_leap4 = 18159;
constexpr int ad_elf_leap5 = 18160;
constexpr int ad_elf_leap6 = 18161;
constexpr int ad_elf_leap7 = 18162;
constexpr int ad_elf_leap8 = 18163;
constexpr int ad_elf_pain1 = 18164;
constexpr int ad_elf_pain2 = 18165;
constexpr int ad_elf_pain3 = 18166;
constexpr int ad_elf_pain4 = 18167;
constexpr int ad_elf_pain5 = 18168;
constexpr int ad_elf_pain = 18169;
constexpr int ad_elf_die1 = 18170;
constexpr int ad_elf_die2 = 18171;
constexpr int ad_elf_die3 = 18172;
constexpr int ad_elf_die4 = 18173;
constexpr int ad_elf_die5 = 18174;
constexpr int ad_elf_die6 = 18175;
constexpr int ad_elf_die7 = 18176;
constexpr int ad_elf_die8 = 18177;
constexpr int ad_elf_die9 = 18178;
constexpr int ad_elf_dieb1 = 18179;
constexpr int ad_elf_dieb2 = 18180;
constexpr int ad_elf_dieb3 = 18181;
constexpr int ad_elf_dieb4 = 18182;
constexpr int ad_elf_dieb5 = 18183;
constexpr int ad_elf_dieb6 = 18184;
constexpr int ad_elf_dieb7 = 18185;
constexpr int ad_elf_dieb8 = 18186;
constexpr int ad_elf_dieb9 = 18187;
constexpr int ad_elf_die = 18188;
constexpr int ad_monster_xmas_elf = 18189;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_xmas_gib_elfcane_mdl {69709}; // "progs/xmas/gib_elfcane.mdl"
constexpr game::StrImm progs_xmas_h_elf_mdl {58027}; // "progs/xmas/h_elf.mdl"
constexpr game::StrImm progs_xmas_mon_elf_mdl {69708}; // "progs/xmas/mon_elf.mdl"
constexpr game::StrImm was_torn_to_pieces_by_a {69721}; // " was torn to pieces by a Elf\n"
constexpr game::StrImm xmas_elf_attack1_wav {69700}; // "xmas/elf/attack1.wav"
constexpr game::StrImm xmas_elf_cane_hit1_wav {69702}; // "xmas/elf/cane_hit1.wav"
constexpr game::StrImm xmas_elf_cane_hit2_wav {69703}; // "xmas/elf/cane_hit2.wav"
constexpr game::StrImm xmas_elf_cane_swipe1_wav {69704}; // "xmas/elf/cane_swipe1.wav"
constexpr game::StrImm xmas_elf_cane_swipe2_wav {69705}; // "xmas/elf/cane_swipe2.wav"
constexpr game::StrImm xmas_elf_death1_wav {69716}; // "xmas/elf/death1.wav"
constexpr game::StrImm xmas_elf_death2_wav {69717}; // "xmas/elf/death2.wav"
constexpr game::StrImm xmas_elf_idle_wav {69710}; // "xmas/elf/idle.wav"
constexpr game::StrImm xmas_elf_jump1_wav {69706}; // "xmas/elf/jump1.wav"
constexpr game::StrImm xmas_elf_jump2_wav {69707}; // "xmas/elf/jump2.wav"
constexpr game::StrImm xmas_elf_magic_wav {69701}; // "xmas/elf/magic.wav"
constexpr game::StrImm xmas_elf_miss_wav {67641}; // "xmas/elf/miss.wav"
constexpr game::StrImm xmas_elf_pain_wav {69715}; // "xmas/elf/pain.wav"
constexpr game::StrImm xmas_elf_sight1_wav {69711}; // "xmas/elf/sight1.wav"
constexpr game::StrImm xmas_elf_sight2_wav {69712}; // "xmas/elf/sight2.wav"
constexpr game::StrImm xmas_elf_sight3_wav {69713}; // "xmas/elf/sight3.wav"
constexpr game::StrImm xmas_elf_sight4_wav {69714}; // "xmas/elf/sight4.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_xmas_elf.qc:52
void ad_elf_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_stand1);
	// void() ad_elf_stand1 = [ $stand1, ad_elf_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	game::self ().state (0.0f, G->ad_elf_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_elf.qc:53
void ad_elf_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_stand2);
	// void() ad_elf_stand2 = [ $stand2, ad_elf_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_elf_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_elf.qc:54
void ad_elf_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_stand3);
	// void() ad_elf_stand3 = [ $stand3, ad_elf_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_elf_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_elf.qc:55
void ad_elf_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_stand4);
	// void() ad_elf_stand4 = [ $stand4, ad_elf_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_elf_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_elf.qc:56
void ad_elf_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_stand5);
	// void() ad_elf_stand5 = [ $stand5, ad_elf_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_elf_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_elf.qc:57
void ad_elf_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_stand6);
	// void() ad_elf_stand6 = [ $stand6, ad_elf_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_elf_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_elf.qc:58
void ad_elf_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_stand7);
	// void() ad_elf_stand7 = [ $stand7, ad_elf_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_elf_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_elf.qc:59
void ad_elf_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_stand8);
	// void() ad_elf_stand8 = [ $stand8, ad_elf_stand1 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_elf_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_xmas_elf.qc:62
void ad_elf_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk1);
	// void() ad_elf_walk1 = [ $walk1, ad_elf_walk2 ] {ad_monster_idle_sound();ad_ai_walk(10);};
	game::self ().state (18.0f, G->ad_elf_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (10.0f);
}

// ad/ad_mon_xmas_elf.qc:63
void ad_elf_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk2);
	// void() ad_elf_walk2 = [ $walk2, ad_elf_walk3 ] {ad_ai_walk(6);};
	game::self ().state (19.0f, G->ad_elf_walk3);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_xmas_elf.qc:64
void ad_elf_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk3);
	// void() ad_elf_walk3 = [ $walk3, ad_elf_walk4 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(4);};
	game::self ().state (20.0f, G->ad_elf_walk4);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_xmas_elf.qc:65
void ad_elf_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk4);
	// void() ad_elf_walk4 = [ $walk4, ad_elf_walk5 ] {ad_ai_walk(0);};
	game::self ().state (21.0f, G->ad_elf_walk5);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_xmas_elf.qc:66
void ad_elf_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk5);
	// void() ad_elf_walk5 = [ $walk5, ad_elf_walk6 ] {ad_ai_walk(2);};
	game::self ().state (22.0f, G->ad_elf_walk6);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_xmas_elf.qc:67
void ad_elf_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk6);
	// void() ad_elf_walk6 = [ $walk6, ad_elf_walk7 ] {ad_ai_walk(3);};
	game::self ().state (23.0f, G->ad_elf_walk7);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_xmas_elf.qc:69
void ad_elf_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk7);
	// void() ad_elf_walk7 = [ $walk7, ad_elf_walk8 ] {ad_ai_walk(10);};
	game::self ().state (24.0f, G->ad_elf_walk8);
	qc::ad_ai_walk (10.0f);
}

// ad/ad_mon_xmas_elf.qc:70
void ad_elf_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk8);
	// void() ad_elf_walk8 = [ $walk8, ad_elf_walk9 ] {ad_ai_walk(6);};
	game::self ().state (25.0f, G->ad_elf_walk9);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_xmas_elf.qc:71
void ad_elf_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk9);
	// void() ad_elf_walk9 = [ $walk9, ad_elf_walk10 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(4);};
	game::self ().state (26.0f, G->ad_elf_walk10);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_xmas_elf.qc:72
void ad_elf_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk10);
	// void() ad_elf_walk10 = [ $walk10, ad_elf_walk11 ] {ad_ai_walk(0);};
	game::self ().state (27.0f, G->ad_elf_walk11);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_xmas_elf.qc:73
void ad_elf_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk11);
	// void() ad_elf_walk11 = [ $walk11, ad_elf_walk12 ] {ad_ai_walk(2);};
	game::self ().state (28.0f, G->ad_elf_walk12);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_xmas_elf.qc:74
void ad_elf_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_walk12);
	// void() ad_elf_walk12 = [ $walk12, ad_elf_walk1 ] {ad_ai_walk(3);};
	game::self ().state (29.0f, G->ad_elf_walk1);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_xmas_elf.qc:77
void ad_elf_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run1);
	// void() ad_elf_run1 = [ $skip1, ad_elf_run2 ] {ad_monster_idle_sound();ad_ai_run(1);};
	game::self ().state (8.0f, G->ad_elf_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (1.0f);
}

// ad/ad_mon_xmas_elf.qc:78
void ad_elf_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run2);
	// void() ad_elf_run2 = [ $skip2, ad_elf_run3 ] {ad_ai_run(6);};
	game::self ().state (9.0f, G->ad_elf_run3);
	qc::ad_ai_run (6.0f);
}

// ad/ad_mon_xmas_elf.qc:79
void ad_elf_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run3);
	// void() ad_elf_run3 = [ $skip3, ad_elf_run4 ] {ad_ai_run(20);};
	game::self ().state (10.0f, G->ad_elf_run4);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_xmas_elf.qc:80
void ad_elf_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run4);
	// void() ad_elf_run4 = [ $skip4, ad_elf_run5 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(12);};
	game::self ().state (11.0f, G->ad_elf_run5);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_xmas_elf.qc:81
void ad_elf_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run5);
	// void() ad_elf_run5 = [ $skip5, ad_elf_run6 ] {ad_ai_run(8);};
	game::self ().state (12.0f, G->ad_elf_run6);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_xmas_elf.qc:83
void ad_elf_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run6);
	// void() ad_elf_run6 = [ $skip6, ad_elf_run7 ] {ad_ai_run(1);};
	game::self ().state (13.0f, G->ad_elf_run7);
	qc::ad_ai_run (1.0f);
}

// ad/ad_mon_xmas_elf.qc:84
void ad_elf_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run7);
	// void() ad_elf_run7 = [ $skip7, ad_elf_run8 ] {ad_ai_run(6);};
	game::self ().state (14.0f, G->ad_elf_run8);
	qc::ad_ai_run (6.0f);
}

// ad/ad_mon_xmas_elf.qc:85
void ad_elf_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run8);
	// void() ad_elf_run8 = [ $skip8, ad_elf_run9 ] {ad_ai_run(20);};
	game::self ().state (15.0f, G->ad_elf_run9);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_xmas_elf.qc:86
void ad_elf_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run9);
	// void() ad_elf_run9 = [ $skip9, ad_elf_run10 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(12);};
	game::self ().state (16.0f, G->ad_elf_run10);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_xmas_elf.qc:87
void ad_elf_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_run10);
	// void() ad_elf_run10 = [ $skip10, ad_elf_run1 ] {ad_ai_run(8);};
	game::self ().state (17.0f, G->ad_elf_run1);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_xmas_elf.qc:90
void ad_elf_slide1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_slide1);
	// void() ad_elf_slide1 = [ $surprise1, ad_elf_slide2 ] {ad_ai_run_slide(2);ad_monster_idle_sound();};
	self.state (30.0f, G->ad_elf_slide2);
	qc::ad_ai_run_slide (self, 2.0f);
	qc::ad_monster_idle_sound (self);
}

// ad/ad_mon_xmas_elf.qc:91
void ad_elf_slide2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_slide2);
	// void() ad_elf_slide2 = [ $surprise2, ad_elf_slide3 ] {ad_ai_run_slide(4);};
	self.state (31.0f, G->ad_elf_slide3);
	qc::ad_ai_run_slide (self, 4.0f);
}

// ad/ad_mon_xmas_elf.qc:92
void ad_elf_slide3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_slide3);
	// void() ad_elf_slide3 = [ $surprise3, ad_elf_slide4 ] {ad_ai_run_slide(6);};
	self.state (32.0f, G->ad_elf_slide4);
	qc::ad_ai_run_slide (self, 6.0f);
}

// ad/ad_mon_xmas_elf.qc:93
void ad_elf_slide4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_slide4);
	// void() ad_elf_slide4 = [ $surprise4, ad_elf_slide5 ] {ad_ai_run_slide(6);};
	self.state (33.0f, G->ad_elf_slide5);
	qc::ad_ai_run_slide (self, 6.0f);
}

// ad/ad_mon_xmas_elf.qc:94
void ad_elf_slide5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_slide5);
	// void() ad_elf_slide5 = [ $surprise5, ad_elf_slide6 ] {ad_ai_run_slide(4);};
	self.state (34.0f, G->ad_elf_slide6);
	qc::ad_ai_run_slide (self, 4.0f);
}

// ad/ad_mon_xmas_elf.qc:95
void ad_elf_slide6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_slide6);
	// void() ad_elf_slide6 = [ $surprise6, ad_elf_slide7 ] {ad_ai_run_slide(3);};
	self.state (35.0f, G->ad_elf_slide7);
	qc::ad_ai_run_slide (self, 3.0f);
}

// ad/ad_mon_xmas_elf.qc:96
void ad_elf_slide7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_slide7);
	// void() ad_elf_slide7 = [ $surprise7, ad_elf_run1 ] {ad_ai_run(2);};
	game::self ().state (36.0f, G->ad_elf_run1);
	qc::ad_ai_run (2.0f);
}

// ad/ad_mon_xmas_elf.qc:102
void ad_elf_shot (Ent self, float ad_sideang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_shot);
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
	// if (ad_sideang < 0) sound (self, ad_CHAN_WEAPON, "xmas/elf/attack1.wav", 1, ad_ATTN_NORM);
	if (ad_sideang < 0.0f)
	{
		qc::sound (self, G->TRUE_, qstr::xmas_elf_attack1_wav, 1.0f, G->TRUE_);
	}
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_ang = vectoangles(self.enemy.origin - ad_org);
	ad_ang = bi::vectoangles (E (self->enemy)->origin - ad_org);
	// ad_ang_x = -self.ad_attack_elev; // Negative = upwards angle
	ad_ang.x = 0.0f - self->ad_attack_elev;
	// makevectors (ad_ang);
	bi::makevectors (ad_ang);
	// ad_dir = (v_forward + v_right * ad_sideang) * ad_SPEED_ELF;
	ad_dir = (G->v_forward + (G->v_right * ad_sideang)) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_ELF);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_ELF);
	// };
}

// ad/ad_mon_xmas_elf.qc:127
void ad_elf_magic1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic1);
	// void() ad_elf_magic1 = [ $magic12, ad_elf_magic2 ] {
	self.state (48.0f, G->ad_elf_magic2);
	// sound(self, ad_CHAN_WEAPON, "xmas/elf/magic.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::xmas_elf_magic_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_xmas_elf.qc:129
void ad_elf_magic2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic2);
	// void() ad_elf_magic2 = [ $magic11, ad_elf_magic3 ] {ad_ai_face();};
	self.state (47.0f, G->ad_elf_magic3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_xmas_elf.qc:130
void ad_elf_magic3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic3);
	// void() ad_elf_magic3 = [ $magic10, ad_elf_magic4 ] {ad_ai_face();};
	self.state (46.0f, G->ad_elf_magic4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_xmas_elf.qc:131
void ad_elf_magic4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic4);
	// void() ad_elf_magic4 = [ $magic9, ad_elf_magic5 ] {ad_ai_face();};
	self.state (45.0f, G->ad_elf_magic5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_xmas_elf.qc:132
void ad_elf_magic5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic5);
	// void() ad_elf_magic5 = [ $magic8, ad_elf_magic6 ] {ad_ai_face();
	self.state (44.0f, G->ad_elf_magic6);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_ELF); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_));
}

// ad/ad_mon_xmas_elf.qc:134
void ad_elf_magic6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic6);
	// void() ad_elf_magic6 = [ $magic7, ad_elf_magic7 ] {ad_ai_face();
	self.state (43.0f, G->ad_elf_magic7);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ELF); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_));
}

// ad/ad_mon_xmas_elf.qc:136
void ad_elf_magic7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic7);
	// void() ad_elf_magic7 = [ $magic6, ad_elf_magic8 ] {ad_ai_face();
	self.state (42.0f, G->ad_elf_magic8);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ELF); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_));
}

// ad/ad_mon_xmas_elf.qc:138
void ad_elf_magic8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic8);
	// void() ad_elf_magic8 = [ $magic5, ad_elf_magic9 ] {ad_elf_shot(-0.1);};
	self.state (41.0f, G->ad_elf_magic9);
	qc::ad_elf_shot (self, -0.100000001f);
}

// ad/ad_mon_xmas_elf.qc:139
void ad_elf_magic9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic9);
	// void() ad_elf_magic9 = [ $magic4, ad_elf_magic10 ] {ad_elf_shot(0);};
	self.state (40.0f, G->ad_elf_magic10);
	qc::ad_elf_shot (self, 0.0f);
}

// ad/ad_mon_xmas_elf.qc:140
void ad_elf_magic10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic10);
	// void() ad_elf_magic10 = [ $magic3, ad_elf_magic11 ] {ad_elf_shot(0.1);};
	self.state (39.0f, G->ad_elf_magic11);
	qc::ad_elf_shot (self, 0.100000001f);
}

// ad/ad_mon_xmas_elf.qc:141
void ad_elf_magic11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic11);
	// void() ad_elf_magic11 = [ $magic2, ad_elf_magic12 ] {};
	game::self ().state (38.0f, G->ad_elf_magic12);
}

// ad/ad_mon_xmas_elf.qc:142
void ad_elf_magic12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_magic12);
	// void() ad_elf_magic12 = [ $magic1, ad_elf_run1 ] {};
	game::self ().state (37.0f, G->ad_elf_run1);
}

// ad/ad_mon_xmas_elf.qc:148
void ad_elf_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_melee);
	float ad_ldmg;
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
	// ad_ai_charge(10);
	qc::ad_ai_charge (game::self (), 10.0f);
	// ad_ai_damagebreakable(10);
	qc::ad_ai_damagebreakable (10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEELF,ad_FALSE), ad_FALSE, ad_FALSE)) return; // AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (591605, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_VOICE, "xmas/elf/cane_hit1.wav", 1, ad_ATTN_NORM);
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::xmas_elf_cane_hit1_wav, 1.0f, G->TRUE_);
		// else sound(self, ad_CHAN_VOICE, "xmas/elf/cane_hit2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::xmas_elf_cane_hit2_wav, 1.0f, G->TRUE_);
		// ad_ldmg = (random() + random() + random()) * 3;
	}
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	// }
}

// ad/ad_mon_xmas_elf.qc:174
void ad_elf_cane1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_cane1);
	bool t0;
	// void() ad_elf_cane1 = [ $attack1, ad_elf_cane2 ] {ad_ai_charge(5);
	self.state (57.0f, G->ad_elf_cane2);
	qc::ad_ai_charge (self, 5.0f);
	// if (random() < 0.5) sound(self, ad_CHAN_WEAPON, "xmas/elf/cane_swipe1.wav", 1, ad_ATTN_NORM);
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		qc::sound (self, G->TRUE_, qstr::xmas_elf_cane_swipe1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound(self, ad_CHAN_WEAPON, "xmas/elf/cane_swipe2.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::xmas_elf_cane_swipe2_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_xmas_elf.qc:178
void ad_elf_cane2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_cane2);
	// void() ad_elf_cane2 = [ $attack2, ad_elf_cane3 ] {ad_ai_charge(5);};
	self.state (58.0f, G->ad_elf_cane3);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_xmas_elf.qc:179
void ad_elf_cane3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_cane3);
	// void() ad_elf_cane3 = [ $attack3, ad_elf_cane4 ] {ad_elf_melee();};
	game::self ().state (59.0f, G->ad_elf_cane4);
	qc::ad_elf_melee ();
}

// ad/ad_mon_xmas_elf.qc:180
void ad_elf_cane4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_cane4);
	// void() ad_elf_cane4 = [ $attack4, ad_elf_cane5 ] {};
	game::self ().state (60.0f, G->ad_elf_cane5);
}

// ad/ad_mon_xmas_elf.qc:181
void ad_elf_cane5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_cane5);
	float t0, t1;
	// void() ad_elf_cane5 = [ $attack5, ad_elf_run1 ] {
	self.state (61.0f, G->ad_elf_run1);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEELF,ad_FALSE) && self.enemy.health > 0) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.health > 0) self.think = ad_elf_cane1;
		if (self->health > 0.0f)
		{
			self.set (&qfields::think, G->ad_elf_cane1);
		}
		// };
	}
}

// ad/ad_mon_xmas_elf.qc:191
void ad_Elf_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Elf_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health <= 0) return;
	if (E (G->self)->health <= 0.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = E (G->self)->ad_classtype != E (G->other)->ad_classtype;
	if (t0 && E (G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 5 + 5*random();
			t0 = 5.0f * qbi::random ();
			ad_ldmg = 5.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self.enemy, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood (Ent (QI (E (G->self)->enemy.bits ())),
			                         Ent (QI (E (G->self)->enemy.bits ())),
			                         ad_ldmg * 3.0f);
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

// ad/ad_mon_xmas_elf.qc:227
void ad_elf_leap1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_leap1);
	float t0;
	// void() ad_elf_leap1 =[ $jump1, ad_elf_leap2 ] {ad_ai_face();
	self.state (49.0f, G->ad_elf_leap2);
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// if (random() < 0.5) sound(self, ad_CHAN_WEAPON, "xmas/elf/jump1.wav", 1, ad_ATTN_NORM);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::sound (self, G->TRUE_, qstr::xmas_elf_jump1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound(self, ad_CHAN_WEAPON, "xmas/elf/jump2.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::xmas_elf_jump2_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_xmas_elf.qc:232
void ad_elf_leap2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_leap2);
	// void() ad_elf_leap2 =[ $jump2, ad_elf_leap3 ] {ad_ai_face();};
	self.state (50.0f, G->ad_elf_leap3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_xmas_elf.qc:233
void ad_elf_leap3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_leap3);
	float t0;
	glm::vec3 v0;
	// void() ad_elf_leap3 =[ $jump3, ad_elf_leap4 ] {
	self.state (51.0f, G->ad_elf_leap4);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_Elf_JumpTouch;
	self.set (&qfields::touch, G->ad_Elf_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF (self, fld::origin_z, 591804, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_xmas_elf.qc:243
void ad_elf_leap4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_leap4);
	// void() ad_elf_leap4 =[ $jump4, ad_elf_leap5 ] {};
	game::self ().state (52.0f, G->ad_elf_leap5);
}

// ad/ad_mon_xmas_elf.qc:244
void ad_elf_leap5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_leap5);
	// void() ad_elf_leap5 =[ $jump5, ad_elf_leap6 ] {};
	game::self ().state (53.0f, G->ad_elf_leap6);
}

// ad/ad_mon_xmas_elf.qc:245
void ad_elf_leap6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_leap6);
	float t0, t1;
	// void() ad_elf_leap6 =[ $jump6, ad_elf_leap7 ] {
	self.state (54.0f, G->ad_elf_leap7);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random () * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_elf_leap3;
		self.set (&qfields::think, G->ad_elf_leap3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_xmas_elf.qc:255
void ad_elf_leap7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_leap7);
	// void() ad_elf_leap7 =[ $jump7, ad_elf_leap8] {ad_monster_footstep(ad_FALSE);};
	self.state (55.0f, G->ad_elf_leap8);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_xmas_elf.qc:256
void ad_elf_leap8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_leap8);
	// void() ad_elf_leap8 =[ $jump8, ad_elf_run1] {ad_ai_resetangles();};
	self.state (56.0f, G->ad_elf_run1);
	qc::ad_ai_resetangles (self);
}

// ad/ad_mon_xmas_elf.qc:261
void ad_elf_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_pain1);
	// void() ad_elf_pain1 = [ $pain1, ad_elf_pain2 ] {};
	game::self ().state (62.0f, G->ad_elf_pain2);
}

// ad/ad_mon_xmas_elf.qc:262
void ad_elf_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_pain2);
	// void() ad_elf_pain2 = [ $pain2, ad_elf_pain3 ] {};
	game::self ().state (63.0f, G->ad_elf_pain3);
}

// ad/ad_mon_xmas_elf.qc:263
void ad_elf_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_pain3);
	// void() ad_elf_pain3 = [ $pain3, ad_elf_pain4 ] {};
	game::self ().state (64.0f, G->ad_elf_pain4);
}

// ad/ad_mon_xmas_elf.qc:264
void ad_elf_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_pain4);
	// void() ad_elf_pain4 = [ $pain4, ad_elf_pain5 ] {};
	game::self ().state (65.0f, G->ad_elf_pain5);
}

// ad/ad_mon_xmas_elf.qc:265
void ad_elf_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_pain5);
	// void() ad_elf_pain5 = [ $pain5, ad_elf_run1 ] {};
	game::self ().state (66.0f, G->ad_elf_run1);
}

// ad/ad_mon_xmas_elf.qc:269
void ad_elf_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_elf_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_elf_pain1 ();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// self.ad_pain_finished = time + 1;
			self.set (&qfields::ad_pain_finished, G->time + 1.0f);
			// ad_elf_pain1 ();
			qc::ad_elf_pain1 ();
		}
		// };
	}
}

// ad/ad_mon_xmas_elf.qc:289
void ad_elf_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die1);
	// void() ad_elf_die1 =[ $death1, ad_elf_die2] {};
	game::self ().state (94.0f, G->ad_elf_die2);
}

// ad/ad_mon_xmas_elf.qc:290
void ad_elf_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die2);
	// void() ad_elf_die2 =[ $death2, ad_elf_die3] {ad_monster_check_gib();};
	game::self ().state (95.0f, G->ad_elf_die3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_xmas_elf.qc:291
void ad_elf_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die3);
	// void() ad_elf_die3 =[ $death3, ad_elf_die4] {ad_monster_check_gib();
	game::self ().state (96.0f, G->ad_elf_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_xmas_elf.qc:293
void ad_elf_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die4);
	// void() ad_elf_die4 =[ $death4, ad_elf_die5] {};
	game::self ().state (97.0f, G->ad_elf_die5);
}

// ad/ad_mon_xmas_elf.qc:294
void ad_elf_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die5);
	// void() ad_elf_die5 =[ $death5, ad_elf_die6] {};
	game::self ().state (98.0f, G->ad_elf_die6);
}

// ad/ad_mon_xmas_elf.qc:295
void ad_elf_die6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die6);
	// void() ad_elf_die6 =[ $death6, ad_elf_die7] {
	self.state (99.0f, G->ad_elf_die7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_xmas_elf.qc:299
void ad_elf_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die7);
	// void() ad_elf_die7 =[ $death7, ad_elf_die8] {};
	game::self ().state (100.0f, G->ad_elf_die8);
}

// ad/ad_mon_xmas_elf.qc:300
void ad_elf_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die8);
	// void() ad_elf_die8 =[ $death8, ad_elf_die9] {ad_monster_death_postcheck();};
	self.state (101.0f, G->ad_elf_die9);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_xmas_elf.qc:301
void ad_elf_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die9);
	// void() ad_elf_die9 =[ $death9, ad_elf_die9] {ad_monster_deadbody_check();};
	self.state (102.0f, G->ad_elf_die9);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_xmas_elf.qc:304
void ad_elf_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_dieb1);
	// void() ad_elf_dieb1 =[ $bdeath1, ad_elf_dieb2] {};
	game::self ().state (79.0f, G->ad_elf_dieb2);
}

// ad/ad_mon_xmas_elf.qc:305
void ad_elf_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_dieb2);
	// void() ad_elf_dieb2 =[ $bdeath2, ad_elf_dieb3] {ad_monster_check_gib();};
	game::self ().state (80.0f, G->ad_elf_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_xmas_elf.qc:306
void ad_elf_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_dieb3);
	// void() ad_elf_dieb3 =[ $bdeath3, ad_elf_dieb4] {ad_monster_check_gib();
	game::self ().state (81.0f, G->ad_elf_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_xmas_elf.qc:308
void ad_elf_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_dieb4);
	// void() ad_elf_dieb4 =[ $bdeath4, ad_elf_dieb5] {};
	game::self ().state (82.0f, G->ad_elf_dieb5);
}

// ad/ad_mon_xmas_elf.qc:309
void ad_elf_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_dieb5);
	// void() ad_elf_dieb5 =[ $bdeath5, ad_elf_dieb6] {};
	game::self ().state (83.0f, G->ad_elf_dieb6);
}

// ad/ad_mon_xmas_elf.qc:310
void ad_elf_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_dieb6);
	// void() ad_elf_dieb6 =[ $bdeath6, ad_elf_dieb7] {};
	game::self ().state (84.0f, G->ad_elf_dieb7);
}

// ad/ad_mon_xmas_elf.qc:311
void ad_elf_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_dieb7);
	// void() ad_elf_dieb7 =[ $bdeath7, ad_elf_dieb8] {};
	game::self ().state (85.0f, G->ad_elf_dieb8);
}

// ad/ad_mon_xmas_elf.qc:312
void ad_elf_dieb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_dieb8);
	// void() ad_elf_dieb8 =[ $bdeath8, ad_elf_dieb9] {ad_ai_back(4);ad_monster_death_postcheck();};
	self.state (86.0f, G->ad_elf_dieb9);
	qc::ad_ai_back (self, 4.0f);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_xmas_elf.qc:313
void ad_elf_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_dieb9);
	// void() ad_elf_dieb9 =[ $bdeath9, ad_elf_dieb9] {ad_monster_deadbody_check();};
	self.state (87.0f, G->ad_elf_dieb9);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_xmas_elf.qc:317
void ad_elf_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elf_die);
	float t0;
	// self.ad_gib1skin = self.ad_exactskin;
	game::self ().set (&qfields::ad_gib1skin, E (G->self)->ad_exactskin);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// if (random() > 0.5)
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
			// else
			// sound (self, ad_CHAN_VOICE, self.ad_death_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound2.bits ())), 1.0f, G->TRUE_);
			// if (random() > 0.5) ad_elf_die1 ();
		}
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_elf_die1 ();
			// };
			return;
		}
		// else ad_elf_dieb1 ();
		qc::ad_elf_dieb1 ();
	}
	// };
}

// ad/ad_mon_xmas_elf.qc:342
void ad_monster_xmas_elf ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_xmas_elf);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/xmas/mon_elf.mdl";  // Crazy Grinning Fool
	self.set (&qfields::mdl, qstr::progs_xmas_mon_elf_mdl);
	// self.ad_headmdl = "progs/xmas/h_elf.mdl";  // Shrunken Head
	self.set (&qfields::ad_headmdl, qstr::progs_xmas_h_elf_mdl);
	// self.ad_gib1mdl = "progs/xmas/gib_elfcane.mdl";// Candy Cane
	self.set (&qfields::ad_gib1mdl, qstr::progs_xmas_gib_elfcane_mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);    // Grinning Pointy Hat
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);    // Sugar Cane
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (ad_MODEL_PROJ_ELF);   // Magic ice
	bi::precache_model (Str (G->ad_MODEL_PROJ_ELF));
	// self.ad_idle_sound = "xmas/elf/idle.wav";  // Lots of giggling
	self.set (&qfields::ad_idle_sound, qstr::xmas_elf_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_sight_sound = "xmas/elf/sight1.wav"; // Snarling sound
	self.set (&qfields::ad_sight_sound, qstr::xmas_elf_sight1_wav);
	// self.ad_sight_sound2 = "xmas/elf/sight2.wav"; // DIE HUMAN!?!
	self.set (&qfields::ad_sight_sound2, qstr::xmas_elf_sight2_wav);
	// self.ad_sight_sound3 = "xmas/elf/sight3.wav"; // Screams
	self.set (&qfields::ad_sight_sound3, qstr::xmas_elf_sight3_wav);
	// self.ad_sight_sound4 = "xmas/elf/sight4.wav"; // Screams
	self.set (&qfields::ad_sight_sound4, qstr::xmas_elf_sight4_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound (self.ad_sight_sound2);
	bi::precache_sound (self->ad_sight_sound2);
	// precache_sound (self.ad_sight_sound3);
	bi::precache_sound (self->ad_sight_sound3);
	// precache_sound (self.ad_sight_sound4);
	bi::precache_sound (self->ad_sight_sound4);
	// self.ad_sight_count = 4;
	self.set (&qfields::ad_sight_count, 4.0f);
	// precache_sound ("xmas/elf/cane_swipe1.wav");
	bi::precache_sound (qstr::xmas_elf_cane_swipe1_wav);
	// precache_sound ("xmas/elf/cane_swipe2.wav");
	bi::precache_sound (qstr::xmas_elf_cane_swipe2_wav);
	// precache_sound ("xmas/elf/cane_hit1.wav");
	bi::precache_sound (qstr::xmas_elf_cane_hit1_wav);
	// precache_sound ("xmas/elf/cane_hit2.wav");
	bi::precache_sound (qstr::xmas_elf_cane_hit2_wav);
	// precache_sound ("xmas/elf/jump1.wav");
	bi::precache_sound (qstr::xmas_elf_jump1_wav);
	// precache_sound ("xmas/elf/jump2.wav");
	bi::precache_sound (qstr::xmas_elf_jump2_wav);
	// precache_sound ("xmas/elf/magic.wav");
	bi::precache_sound (qstr::xmas_elf_magic_wav);
	// precache_sound ("xmas/elf/attack1.wav");
	bi::precache_sound (qstr::xmas_elf_attack1_wav);
	// precache_sound ("xmas/elf/miss.wav");
	bi::precache_sound (qstr::xmas_elf_miss_wav);
	// self.ad_pain_sound = "xmas/elf/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::xmas_elf_pain_wav);
	// self.ad_death_sound = "xmas/elf/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::xmas_elf_death1_wav);
	// self.ad_death_sound2 = "xmas/elf/death2.wav";
	self.set (&qfields::ad_death_sound2, qstr::xmas_elf_death2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (self.ad_death_sound2);
	bi::precache_sound (self->ad_death_sound2);
	// if (self.spawnflags & ad_MON_ELF_MAGIC) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.health < 1) self.health = 75;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 75.0f);
		}
		// self.ad_gibhealth = -25;
		self.set (&qfields::ad_gibhealth, -25.0f);
		// self.ad_th_missile = ad_elf_magic1;
		self.set (&qfields::ad_th_missile, G->ad_elf_magic1);
		// self.ad_exactskin = 2;
		self.set (&qfields::ad_exactskin, 2.0f);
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
		// self.ad_th_jump = ad_elf_leap1;
		self.set (&qfields::ad_th_jump, G->ad_elf_leap1);
		// self.ad_th_jumpexit = ad_elf_leap7;
		self.set (&qfields::ad_th_jumpexit, G->ad_elf_leap7);
		// if (self.ad_exactskin < 0 || self.ad_exactskin > 1) self.ad_exactskin = 0;
		if (self->ad_exactskin < 0.0f || self->ad_exactskin > 1.0f)
		{
			self.set (&qfields::ad_exactskin, 0.0f);
		}
		// if (self.ad_exactskin == 0 && random() < 0.5) self.ad_exactskin = 1;
		if (self->ad_exactskin == 0.0f && qbi::random () < 0.5f)
		{
			self.set (&qfields::ad_exactskin, 1.0f);
		}
		// self.solid = ad_SOLID_NOT;    // No interaction with world
	}
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->TRUE_);
	}
	// self.ad_gibbed = ad_FALSE;    // Still in one peice
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_pain_flinch = 10;    // Light pain threshold
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;  // Very light feet
	self.set (&qfields::ad_steptype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_meleeoffset = '20 0 20';  // Cane attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3 (20.0f, 0.0f, 20.0f));
	// self.ad_attack_offset = '10 0 4';  // Magic attack offset
	self.set (&qfields::ad_attack_offset, glm::vec3 (10.0f, 0.0f, 4.0f));
	// self.ad_poisonous = ad_FALSE;    // Not Supported
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was torn to pieces by a Elf\n";
	self.set (&qfields::ad_deathstring, qstr::was_torn_to_pieces_by_a);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '400 0 200';
	t0 = qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (400.0f, 0.0f, 200.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPELFNEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 592121, G->VR_TD_FROM_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPELFFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 592127, G->MAX_CHARMER_DISTANCE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_ElfCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_ElfCheckAttack);
	// self.ad_th_stand = ad_elf_stand1;
	self.set (&qfields::ad_th_stand, G->ad_elf_stand1);
	// self.ad_th_walk = ad_elf_walk1;
	self.set (&qfields::ad_th_walk, G->ad_elf_walk1);
	// self.ad_th_run = ad_elf_run1;
	self.set (&qfields::ad_th_run, G->ad_elf_run1);
	// self.ad_th_melee = ad_elf_cane1;
	self.set (&qfields::ad_th_melee, G->ad_elf_cane1);
	// self.ad_th_slide = ad_elf_slide1;
	self.set (&qfields::ad_th_slide, G->ad_elf_slide1);
	// self.ad_th_pain = ad_elf_pain;
	self.set (&qfields::ad_th_pain, G->ad_elf_pain);
	// self.ad_th_die = ad_elf_die;
	self.set (&qfields::ad_th_die, G->ad_elf_die);
	// self.ad_classtype = ad_CT_MONELF;
	self.set (&qfields::ad_classtype, G->ad_CT_MONELF);
	// self.ad_classgroup = ad_CG_XMAS;
	self.set (&qfields::ad_classgroup, G->ad_CG_XMAS);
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
void ad_elf_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_stand1 ();
	QCPP_DONEG ();
}
void ad_elf_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_stand2 ();
	QCPP_DONEG ();
}
void ad_elf_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_stand3 ();
	QCPP_DONEG ();
}
void ad_elf_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_stand4 ();
	QCPP_DONEG ();
}
void ad_elf_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_stand5 ();
	QCPP_DONEG ();
}
void ad_elf_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_stand6 ();
	QCPP_DONEG ();
}
void ad_elf_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_stand7 ();
	QCPP_DONEG ();
}
void ad_elf_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_stand8 ();
	QCPP_DONEG ();
}
void ad_elf_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk1 ();
	QCPP_DONEG ();
}
void ad_elf_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk2 ();
	QCPP_DONEG ();
}
void ad_elf_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk3 ();
	QCPP_DONEG ();
}
void ad_elf_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk4 ();
	QCPP_DONEG ();
}
void ad_elf_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk5 ();
	QCPP_DONEG ();
}
void ad_elf_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk6 ();
	QCPP_DONEG ();
}
void ad_elf_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk7 ();
	QCPP_DONEG ();
}
void ad_elf_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk8 ();
	QCPP_DONEG ();
}
void ad_elf_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk9 ();
	QCPP_DONEG ();
}
void ad_elf_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk10 ();
	QCPP_DONEG ();
}
void ad_elf_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk11 ();
	QCPP_DONEG ();
}
void ad_elf_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_walk12 ();
	QCPP_DONEG ();
}
void ad_elf_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run1 ();
	QCPP_DONEG ();
}
void ad_elf_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run2 ();
	QCPP_DONEG ();
}
void ad_elf_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run3 ();
	QCPP_DONEG ();
}
void ad_elf_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run4 ();
	QCPP_DONEG ();
}
void ad_elf_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run5 ();
	QCPP_DONEG ();
}
void ad_elf_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run6 ();
	QCPP_DONEG ();
}
void ad_elf_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run7 ();
	QCPP_DONEG ();
}
void ad_elf_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run8 ();
	QCPP_DONEG ();
}
void ad_elf_run9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run9 ();
	QCPP_DONEG ();
}
void ad_elf_run10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_run10 ();
	QCPP_DONEG ();
}
void ad_elf_slide1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_slide1 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_slide2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_slide2 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_slide3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_slide3 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_slide4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_slide4 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_slide5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_slide5 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_slide6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_slide6 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_slide7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_slide7 ();
	QCPP_DONEG ();
}
void ad_elf_shot ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_shot (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_elf_magic1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic1 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic2 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic3 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic4 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic5 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic6 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic7 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic8 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic9 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic10 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_magic11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic11 ();
	QCPP_DONEG ();
}
void ad_elf_magic12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_magic12 ();
	QCPP_DONEG ();
}
void ad_elf_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_melee ();
	QCPP_DONEG ();
}
void ad_elf_cane1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_cane1 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_cane2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_cane2 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_cane3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_cane3 ();
	QCPP_DONEG ();
}
void ad_elf_cane4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_cane4 ();
	QCPP_DONEG ();
}
void ad_elf_cane5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_cane5 (game::self ());
	QCPP_DONEG ();
}
void ad_Elf_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_Elf_JumpTouch ();
	QCPP_DONEG ();
}
void ad_elf_leap1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_leap1 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_leap2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_leap2 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_leap3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_leap3 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_leap4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_leap4 ();
	QCPP_DONEG ();
}
void ad_elf_leap5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_leap5 ();
	QCPP_DONEG ();
}
void ad_elf_leap6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_leap6 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_leap7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_leap7 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_leap8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_leap8 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_pain1 ();
	QCPP_DONEG ();
}
void ad_elf_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_pain2 ();
	QCPP_DONEG ();
}
void ad_elf_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_pain3 ();
	QCPP_DONEG ();
}
void ad_elf_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_pain4 ();
	QCPP_DONEG ();
}
void ad_elf_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_pain5 ();
	QCPP_DONEG ();
}
void ad_elf_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_elf_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die1 ();
	QCPP_DONEG ();
}
void ad_elf_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die2 ();
	QCPP_DONEG ();
}
void ad_elf_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die3 ();
	QCPP_DONEG ();
}
void ad_elf_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die4 ();
	QCPP_DONEG ();
}
void ad_elf_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die5 ();
	QCPP_DONEG ();
}
void ad_elf_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die6 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die7 ();
	QCPP_DONEG ();
}
void ad_elf_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_dieb1 ();
	QCPP_DONEG ();
}
void ad_elf_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_dieb2 ();
	QCPP_DONEG ();
}
void ad_elf_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_dieb3 ();
	QCPP_DONEG ();
}
void ad_elf_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_dieb4 ();
	QCPP_DONEG ();
}
void ad_elf_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_dieb5 ();
	QCPP_DONEG ();
}
void ad_elf_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_dieb6 ();
	QCPP_DONEG ();
}
void ad_elf_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_dieb7 ();
	QCPP_DONEG ();
}
void ad_elf_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_dieb8 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_dieb9 (game::self ());
	QCPP_DONEG ();
}
void ad_elf_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_elf_die ();
	QCPP_DONEG ();
}
void ad_monster_xmas_elf ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_xmas_elf ();
	QCPP_DONEG ();
}
} // namespace qct
