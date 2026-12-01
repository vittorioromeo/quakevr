// ad_misc_textbook.cpp -- the game code of QuakeC's ad/ad_misc_textbook.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_misc_textbook.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int lip = 528;
constexpr int nextthink = 46;
constexpr int spawnflags = 89;
constexpr int ad_message4 = 3219;
constexpr int movetype = 8;
constexpr int angles = 19;
constexpr int angles_y = 20;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_book_idleb1 = 11256;
constexpr int ad_book_idleb2 = 11257;
constexpr int ad_book_idleb3 = 11258;
constexpr int ad_book_idleb4 = 11259;
constexpr int ad_book_idleb5 = 11260;
constexpr int ad_book_idleb6 = 11261;
constexpr int ad_book_idleb7 = 11262;
constexpr int ad_book_idleb8 = 11263;
constexpr int ad_book_idleb9 = 11264;
constexpr int ad_book_idleb10 = 11265;
constexpr int ad_book_idleb11 = 11266;
constexpr int ad_book_idleb12 = 11267;
constexpr int ad_book_idleb13 = 11268;
constexpr int ad_book_idleb14 = 11269;
constexpr int ad_book_idleb15 = 11270;
constexpr int ad_book_idleb16 = 11271;
constexpr int ad_book_idleb17 = 11272;
constexpr int ad_book_idleb18 = 11273;
constexpr int ad_book_idleb19 = 11274;
constexpr int ad_book_idleb20 = 11275;
constexpr int ad_book_idlec1 = 11276;
constexpr int ad_book_idlec2 = 11277;
constexpr int ad_book_idlec3 = 11278;
constexpr int ad_book_idlec4 = 11279;
constexpr int ad_book_idlec5 = 11280;
constexpr int ad_book_idlec6 = 11281;
constexpr int ad_book_idlec7 = 11282;
constexpr int ad_book_idlec8 = 11283;
constexpr int ad_book_idlec9 = 11284;
constexpr int ad_book_idlec10 = 11285;
constexpr int ad_book_idlec11 = 11286;
constexpr int ad_book_idlec12 = 11287;
constexpr int ad_book_idlec13 = 11288;
constexpr int ad_book_idlec14 = 11289;
constexpr int ad_book_idlec15 = 11290;
constexpr int ad_book_idlec16 = 11291;
constexpr int ad_book_idlec17 = 11292;
constexpr int ad_book_idlec18 = 11293;
constexpr int ad_book_idlec19 = 11294;
constexpr int ad_book_idlec20 = 11295;
constexpr int ad_book_closed1 = 11296;
constexpr int ad_book_closed2 = 11297;
constexpr int ad_book_closed3 = 11298;
constexpr int ad_book_closed4 = 11299;
constexpr int ad_book_closed5 = 11300;
constexpr int ad_book_closed6 = 11301;
constexpr int ad_book_closed7 = 11302;
constexpr int ad_book_closed8 = 11303;
constexpr int ad_book_closed9 = 11304;
constexpr int ad_book_closed10 = 11305;
constexpr int ad_book_closing1 = 11306;
constexpr int ad_book_closing2 = 11307;
constexpr int ad_book_closing3 = 11308;
constexpr int ad_book_closing4 = 11309;
constexpr int ad_book_closing5 = 11310;
constexpr int ad_book_closing6 = 11311;
constexpr int ad_book_closing7 = 11312;
constexpr int ad_book_closing8 = 11313;
constexpr int ad_book_closing9 = 11314;
constexpr int ad_book_closing10 = 11315;
constexpr int ad_book_stayopen1 = 11316;
constexpr int ad_book_stayopen2 = 11317;
constexpr int ad_book_stayopen3 = 11318;
constexpr int ad_book_stayopen4 = 11319;
constexpr int ad_book_stayopen5 = 11320;
constexpr int ad_book_stayopen6 = 11321;
constexpr int ad_book_stayopen7 = 11322;
constexpr int ad_book_stayopen8 = 11323;
constexpr int ad_book_stayopen9 = 11324;
constexpr int ad_book_stayopen10 = 11325;
constexpr int ad_book_finish = 11326;
constexpr int ad_book_open1 = 11327;
constexpr int ad_book_open2 = 11328;
constexpr int ad_book_open3 = 11329;
constexpr int ad_book_open4 = 11330;
constexpr int ad_book_open5 = 11331;
constexpr int ad_book_open6 = 11332;
constexpr int ad_book_open7 = 11333;
constexpr int ad_book_open8 = 11334;
constexpr int ad_book_open9 = 11335;
constexpr int ad_book_open10 = 11336;
constexpr int ad_book_opening1 = 11337;
constexpr int ad_book_opening2 = 11338;
constexpr int ad_book_opening3 = 11339;
constexpr int ad_book_opening4 = 11340;
constexpr int ad_book_opening5 = 11341;
constexpr int ad_book_opening6 = 11342;
constexpr int ad_book_opening7 = 11343;
constexpr int ad_book_opening8 = 11344;
constexpr int ad_book_opening9 = 11345;
constexpr int ad_book_opening10 = 11346;
constexpr int ad_info_book_fade = 11347;
constexpr int ad_info_book_fadesetup = 11348;
constexpr int ad_info_book_displaystory = 11349;
constexpr int ad_info_book_touch = 11350;
constexpr int ad_info_book_on = 11351;
constexpr int ad_info_book_off = 11352;
constexpr int ad_info_book_setup = 11353;
constexpr int ad_misc_textbook = 11354;
constexpr int ad_info_bookcont_setup = 11355;
constexpr int ad_misc_textstoryctrl = 11356;
constexpr int ad_misc_textstory = 11357;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chapters_found {68562}; // "........... Chapters found ("
constexpr game::StrImm despite_the_awful_might_of_the {68550}; // "Despite the awful might of the Elder\nWorld, you have ach..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm first_chapter_wrong_entity_nl {68561}; // "........... First chapter wrong entity!\n"
constexpr game::StrImm missing_controller_nl {68548}; // "........... Missing controller!\n"
constexpr game::StrImm missing_start_chapter_nl {68560}; // "........... Missing start chapter!\n"
constexpr game::StrImm missing_story_start_nl {68563}; // "........... Missing story start!\n"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm nl_nl {68549}; // "........................\n\n"
constexpr game::StrImm progs_misc_plinth1_mdl {68558}; // "progs/misc_plinth1.mdl"
constexpr game::StrImm progs_misc_plinth2_mdl {68559}; // "progs/misc_plinth2.mdl"
constexpr game::StrImm progs_misc_textbook_mdl {68557}; // "progs/misc_textbook.mdl"
constexpr game::StrImm story_controller_broken_nl_nl {68540}; // "Story controller broken!\n\n"
constexpr game::StrImm v_cshift_0_0_0 {68539}; // "v_cshift 0 0 0 "
constexpr game::StrImm waiting_for_story {68547}; // "Waiting for story!"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_misc_textbook.qc:49
void ad_book_idleb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb1);
	// void() ad_book_idleb1 = [$idleb1, ad_book_idleb2 ] {};
	game::self ().state (10.0f, G->ad_book_idleb2);
}

// ad/ad_misc_textbook.qc:50
void ad_book_idleb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb2);
	// void() ad_book_idleb2 = [$idleb2, ad_book_idleb3 ] {};
	game::self ().state (11.0f, G->ad_book_idleb3);
}

// ad/ad_misc_textbook.qc:51
void ad_book_idleb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb3);
	// void() ad_book_idleb3 = [$idleb3, ad_book_idleb4 ] {};
	game::self ().state (12.0f, G->ad_book_idleb4);
}

// ad/ad_misc_textbook.qc:52
void ad_book_idleb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb4);
	// void() ad_book_idleb4 = [$idleb4, ad_book_idleb5 ] {};
	game::self ().state (13.0f, G->ad_book_idleb5);
}

// ad/ad_misc_textbook.qc:53
void ad_book_idleb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb5);
	// void() ad_book_idleb5 = [$idleb5, ad_book_idleb6 ] {};
	game::self ().state (14.0f, G->ad_book_idleb6);
}

// ad/ad_misc_textbook.qc:54
void ad_book_idleb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb6);
	// void() ad_book_idleb6 = [$idleb6, ad_book_idleb7 ] {};
	game::self ().state (15.0f, G->ad_book_idleb7);
}

// ad/ad_misc_textbook.qc:55
void ad_book_idleb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb7);
	// void() ad_book_idleb7 = [$idleb7, ad_book_idleb8 ] {};
	game::self ().state (16.0f, G->ad_book_idleb8);
}

// ad/ad_misc_textbook.qc:56
void ad_book_idleb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb8);
	// void() ad_book_idleb8 = [$idleb8, ad_book_idleb9 ] {};
	game::self ().state (17.0f, G->ad_book_idleb9);
}

// ad/ad_misc_textbook.qc:57
void ad_book_idleb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb9);
	// void() ad_book_idleb9 = [$idleb9, ad_book_idleb10 ] {};
	game::self ().state (18.0f, G->ad_book_idleb10);
}

// ad/ad_misc_textbook.qc:58
void ad_book_idleb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb10);
	// void() ad_book_idleb10 = [$idleb10, ad_book_idleb11 ] {};
	game::self ().state (19.0f, G->ad_book_idleb11);
}

// ad/ad_misc_textbook.qc:59
void ad_book_idleb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb11);
	// void() ad_book_idleb11 = [$idleb11, ad_book_idleb12 ] {};
	game::self ().state (20.0f, G->ad_book_idleb12);
}

// ad/ad_misc_textbook.qc:60
void ad_book_idleb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb12);
	// void() ad_book_idleb12 = [$idleb12, ad_book_idleb13 ] {};
	game::self ().state (21.0f, G->ad_book_idleb13);
}

// ad/ad_misc_textbook.qc:61
void ad_book_idleb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb13);
	// void() ad_book_idleb13 = [$idleb13, ad_book_idleb14 ] {};
	game::self ().state (22.0f, G->ad_book_idleb14);
}

// ad/ad_misc_textbook.qc:62
void ad_book_idleb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb14);
	// void() ad_book_idleb14 = [$idleb14, ad_book_idleb15 ] {};
	game::self ().state (23.0f, G->ad_book_idleb15);
}

// ad/ad_misc_textbook.qc:63
void ad_book_idleb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb15);
	// void() ad_book_idleb15 = [$idleb15, ad_book_idleb16 ] {};
	game::self ().state (24.0f, G->ad_book_idleb16);
}

// ad/ad_misc_textbook.qc:64
void ad_book_idleb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb16);
	// void() ad_book_idleb16 = [$idleb16, ad_book_idleb17 ] {};
	game::self ().state (25.0f, G->ad_book_idleb17);
}

// ad/ad_misc_textbook.qc:65
void ad_book_idleb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb17);
	// void() ad_book_idleb17 = [$idleb17, ad_book_idleb18 ] {};
	game::self ().state (26.0f, G->ad_book_idleb18);
}

// ad/ad_misc_textbook.qc:66
void ad_book_idleb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb18);
	// void() ad_book_idleb18 = [$idleb18, ad_book_idleb19 ] {};
	game::self ().state (27.0f, G->ad_book_idleb19);
}

// ad/ad_misc_textbook.qc:67
void ad_book_idleb19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb19);
	// void() ad_book_idleb19 = [$idleb19, ad_book_idleb20 ] {};
	game::self ().state (28.0f, G->ad_book_idleb20);
}

// ad/ad_misc_textbook.qc:68
void ad_book_idleb20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idleb20);
	// void() ad_book_idleb20 = [$idleb20, ad_book_closed1 ] {};
	game::self ().state (29.0f, G->ad_book_closed1);
}

// ad/ad_misc_textbook.qc:73
void ad_book_idlec1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec1);
	// void() ad_book_idlec1 = [$idlec1, ad_book_idlec2 ] {};
	game::self ().state (30.0f, G->ad_book_idlec2);
}

// ad/ad_misc_textbook.qc:74
void ad_book_idlec2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec2);
	// void() ad_book_idlec2 = [$idlec2, ad_book_idlec3 ] {};
	game::self ().state (31.0f, G->ad_book_idlec3);
}

// ad/ad_misc_textbook.qc:75
void ad_book_idlec3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec3);
	// void() ad_book_idlec3 = [$idlec3, ad_book_idlec4 ] {};
	game::self ().state (32.0f, G->ad_book_idlec4);
}

// ad/ad_misc_textbook.qc:76
void ad_book_idlec4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec4);
	// void() ad_book_idlec4 = [$idlec4, ad_book_idlec5 ] {};
	game::self ().state (33.0f, G->ad_book_idlec5);
}

// ad/ad_misc_textbook.qc:77
void ad_book_idlec5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec5);
	// void() ad_book_idlec5 = [$idlec5, ad_book_idlec6 ] {};
	game::self ().state (34.0f, G->ad_book_idlec6);
}

// ad/ad_misc_textbook.qc:78
void ad_book_idlec6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec6);
	// void() ad_book_idlec6 = [$idlec6, ad_book_idlec7 ] {};
	game::self ().state (35.0f, G->ad_book_idlec7);
}

// ad/ad_misc_textbook.qc:79
void ad_book_idlec7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec7);
	// void() ad_book_idlec7 = [$idlec7, ad_book_idlec8 ] {};
	game::self ().state (36.0f, G->ad_book_idlec8);
}

// ad/ad_misc_textbook.qc:80
void ad_book_idlec8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec8);
	// void() ad_book_idlec8 = [$idlec8, ad_book_idlec9 ] {};
	game::self ().state (37.0f, G->ad_book_idlec9);
}

// ad/ad_misc_textbook.qc:81
void ad_book_idlec9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec9);
	// void() ad_book_idlec9 = [$idlec9, ad_book_idlec10 ] {};
	game::self ().state (38.0f, G->ad_book_idlec10);
}

// ad/ad_misc_textbook.qc:82
void ad_book_idlec10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec10);
	// void() ad_book_idlec10 = [$idlec10, ad_book_idlec11 ] {};
	game::self ().state (39.0f, G->ad_book_idlec11);
}

// ad/ad_misc_textbook.qc:83
void ad_book_idlec11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec11);
	// void() ad_book_idlec11 = [$idlec11, ad_book_idlec12 ] {};
	game::self ().state (40.0f, G->ad_book_idlec12);
}

// ad/ad_misc_textbook.qc:84
void ad_book_idlec12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec12);
	// void() ad_book_idlec12 = [$idlec12, ad_book_idlec13 ] {};
	game::self ().state (41.0f, G->ad_book_idlec13);
}

// ad/ad_misc_textbook.qc:85
void ad_book_idlec13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec13);
	// void() ad_book_idlec13 = [$idlec13, ad_book_idlec14 ] {};
	game::self ().state (42.0f, G->ad_book_idlec14);
}

// ad/ad_misc_textbook.qc:86
void ad_book_idlec14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec14);
	// void() ad_book_idlec14 = [$idlec14, ad_book_idlec15 ] {};
	game::self ().state (43.0f, G->ad_book_idlec15);
}

// ad/ad_misc_textbook.qc:87
void ad_book_idlec15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec15);
	// void() ad_book_idlec15 = [$idlec15, ad_book_idlec16 ] {};
	game::self ().state (44.0f, G->ad_book_idlec16);
}

// ad/ad_misc_textbook.qc:88
void ad_book_idlec16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec16);
	// void() ad_book_idlec16 = [$idlec16, ad_book_idlec17 ] {};
	game::self ().state (45.0f, G->ad_book_idlec17);
}

// ad/ad_misc_textbook.qc:89
void ad_book_idlec17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec17);
	// void() ad_book_idlec17 = [$idlec17, ad_book_idlec18 ] {};
	game::self ().state (46.0f, G->ad_book_idlec18);
}

// ad/ad_misc_textbook.qc:90
void ad_book_idlec18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec18);
	// void() ad_book_idlec18 = [$idlec18, ad_book_idlec19 ] {};
	game::self ().state (47.0f, G->ad_book_idlec19);
}

// ad/ad_misc_textbook.qc:91
void ad_book_idlec19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec19);
	// void() ad_book_idlec19 = [$idlec19, ad_book_idlec20 ] {};
	game::self ().state (48.0f, G->ad_book_idlec20);
}

// ad/ad_misc_textbook.qc:92
void ad_book_idlec20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_idlec20);
	// void() ad_book_idlec20 = [$idlec20, ad_book_closed1 ] {};
	game::self ().state (49.0f, G->ad_book_closed1);
}

// ad/ad_misc_textbook.qc:97
void ad_book_closed1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed1);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_book_closed1 = [$closed1, ad_book_closed2 ] {self.state = ad_MISCBOOK_CLOSED;
	game::self ().state (0.0f, G->ad_book_closed2);
	self.set (&qfields::state, G->TRUE_);
	// if (random() < 0.1 && self.ad_search_time < time) {
	t0 = QI (qbi::random () < 0.100000001f);
	if (t0)
	{
		t1 = self->ad_search_time < G->time;
	}
	if (QF (t0) && t1)
	{
		// self.ad_search_time = time + 2 + (random()*5);
		t0 = QI (G->time + 2.0f);
		t1 = qbi::random () * 5.0f;
		t0 = QI (QF (t0) + t1);
		self.set (&qfields::ad_search_time, QF (t0));
		// self.lefty = 1 - self.lefty;
		self.set (&qfields::lefty, 1.0f - self->lefty);
		// if (self.lefty > 0) ad_book_idleb1(); // Turn left and right
		if (self->lefty > 0.0f)
		{
			qc::ad_book_idleb1 ();
			// };
			return;
		}
		// else ad_book_idlec1();     // spin around
		qc::ad_book_idlec1 ();
	}
	// };
}

// ad/ad_misc_textbook.qc:105
void ad_book_closed2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed2);
	// void() ad_book_closed2 = [$closed2, ad_book_closed3 ] {};
	game::self ().state (1.0f, G->ad_book_closed3);
}

// ad/ad_misc_textbook.qc:106
void ad_book_closed3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed3);
	// void() ad_book_closed3 = [$closed3, ad_book_closed4 ] {};
	game::self ().state (2.0f, G->ad_book_closed4);
}

// ad/ad_misc_textbook.qc:107
void ad_book_closed4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed4);
	// void() ad_book_closed4 = [$closed4, ad_book_closed5 ] {};
	game::self ().state (3.0f, G->ad_book_closed5);
}

// ad/ad_misc_textbook.qc:108
void ad_book_closed5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed5);
	// void() ad_book_closed5 = [$closed5, ad_book_closed6 ] {};
	game::self ().state (4.0f, G->ad_book_closed6);
}

// ad/ad_misc_textbook.qc:109
void ad_book_closed6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed6);
	// void() ad_book_closed6 = [$closed6, ad_book_closed7 ] {};
	game::self ().state (5.0f, G->ad_book_closed7);
}

// ad/ad_misc_textbook.qc:110
void ad_book_closed7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed7);
	// void() ad_book_closed7 = [$closed7, ad_book_closed8 ] {};
	game::self ().state (6.0f, G->ad_book_closed8);
}

// ad/ad_misc_textbook.qc:111
void ad_book_closed8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed8);
	// void() ad_book_closed8 = [$closed8, ad_book_closed9 ] {};
	game::self ().state (7.0f, G->ad_book_closed9);
}

// ad/ad_misc_textbook.qc:112
void ad_book_closed9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed9);
	// void() ad_book_closed9 = [$closed9, ad_book_closed10 ] {};
	game::self ().state (8.0f, G->ad_book_closed10);
}

// ad/ad_misc_textbook.qc:113
void ad_book_closed10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closed10);
	// void() ad_book_closed10 = [$closed10, ad_book_closed1 ] {};
	game::self ().state (9.0f, G->ad_book_closed1);
}

// ad/ad_misc_textbook.qc:118
void ad_book_closing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing1);
	float t1;
	int t0;
	// void() ad_book_closing1 = [$opening10, ad_book_closing2 ] {
	self.state (59.0f, G->ad_book_closing2);
	// self.state = ad_MISCBOOK_CLOSING;
	self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_search_time = time + 2 + (random()*5);
	t0 = QI (G->time + 2.0f);
	t1 = qbi::random () * 5.0f;
	t0 = QI (QF (t0) + t1);
	self.set (&qfields::ad_search_time, QF (t0));
	// };
}

// ad/ad_misc_textbook.qc:123
void ad_book_closing2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing2);
	// void() ad_book_closing2 = [$opening9, ad_book_closing3 ] {};
	game::self ().state (58.0f, G->ad_book_closing3);
}

// ad/ad_misc_textbook.qc:124
void ad_book_closing3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing3);
	// void() ad_book_closing3 = [$opening8, ad_book_closing4 ] {};
	game::self ().state (57.0f, G->ad_book_closing4);
}

// ad/ad_misc_textbook.qc:125
void ad_book_closing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing4);
	// void() ad_book_closing4 = [$opening7, ad_book_closing5 ] {};
	game::self ().state (56.0f, G->ad_book_closing5);
}

// ad/ad_misc_textbook.qc:126
void ad_book_closing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing5);
	// void() ad_book_closing5 = [$opening6, ad_book_closing6 ] {};
	game::self ().state (55.0f, G->ad_book_closing6);
}

// ad/ad_misc_textbook.qc:127
void ad_book_closing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing6);
	// void() ad_book_closing6 = [$opening5, ad_book_closing7 ] {};
	game::self ().state (54.0f, G->ad_book_closing7);
}

// ad/ad_misc_textbook.qc:128
void ad_book_closing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing7);
	// void() ad_book_closing7 = [$opening4, ad_book_closing8 ] {};
	game::self ().state (53.0f, G->ad_book_closing8);
}

// ad/ad_misc_textbook.qc:129
void ad_book_closing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing8);
	// void() ad_book_closing8 = [$opening3, ad_book_closing9 ] {};
	game::self ().state (52.0f, G->ad_book_closing9);
}

// ad/ad_misc_textbook.qc:130
void ad_book_closing9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing9);
	// void() ad_book_closing9 = [$opening2, ad_book_closing10 ] {};
	game::self ().state (51.0f, G->ad_book_closing10);
}

// ad/ad_misc_textbook.qc:131
void ad_book_closing10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_closing10);
	// void() ad_book_closing10= [$opening1, ad_book_closed1 ] {};
	game::self ().state (50.0f, G->ad_book_closed1);
}

// ad/ad_misc_textbook.qc:136
void ad_book_stayopen1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen1);
	// void() ad_book_stayopen1 = [$open1, ad_book_stayopen2 ] {self.state = ad_MISCBOOK_STAYOPEN;};
	self.state (60.0f, G->ad_book_stayopen2);
	self.set (&qfields::state, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
}

// ad/ad_misc_textbook.qc:137
void ad_book_stayopen2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen2);
	// void() ad_book_stayopen2 = [$open2, ad_book_stayopen3 ] {};
	game::self ().state (61.0f, G->ad_book_stayopen3);
}

// ad/ad_misc_textbook.qc:138
void ad_book_stayopen3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen3);
	// void() ad_book_stayopen3 = [$open3, ad_book_stayopen4 ] {};
	game::self ().state (62.0f, G->ad_book_stayopen4);
}

// ad/ad_misc_textbook.qc:139
void ad_book_stayopen4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen4);
	// void() ad_book_stayopen4 = [$open4, ad_book_stayopen5 ] {};
	game::self ().state (63.0f, G->ad_book_stayopen5);
}

// ad/ad_misc_textbook.qc:140
void ad_book_stayopen5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen5);
	// void() ad_book_stayopen5 = [$open5, ad_book_stayopen6 ] {};
	game::self ().state (64.0f, G->ad_book_stayopen6);
}

// ad/ad_misc_textbook.qc:141
void ad_book_stayopen6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen6);
	// void() ad_book_stayopen6 = [$open6, ad_book_stayopen7 ] {};
	game::self ().state (65.0f, G->ad_book_stayopen7);
}

// ad/ad_misc_textbook.qc:142
void ad_book_stayopen7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen7);
	// void() ad_book_stayopen7 = [$open7, ad_book_stayopen8 ] {};
	game::self ().state (66.0f, G->ad_book_stayopen8);
}

// ad/ad_misc_textbook.qc:143
void ad_book_stayopen8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen8);
	// void() ad_book_stayopen8 = [$open8, ad_book_stayopen9 ] {};
	game::self ().state (67.0f, G->ad_book_stayopen9);
}

// ad/ad_misc_textbook.qc:144
void ad_book_stayopen9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen9);
	// void() ad_book_stayopen9 = [$open9, ad_book_stayopen10 ] {};
	game::self ().state (68.0f, G->ad_book_stayopen10);
}

// ad/ad_misc_textbook.qc:145
void ad_book_stayopen10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_stayopen10);
	// void() ad_book_stayopen10 = [$open10, ad_book_stayopen1 ] {};
	game::self ().state (69.0f, G->ad_book_stayopen1);
}

// ad/ad_misc_textbook.qc:151
void ad_book_finish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_finish);
	// ad_info_book_fadesetup(-1);
	qc::ad_info_book_fadesetup (self, -1.0f);
	// if (self.enemy.flags & ad_FL_CLIENT) {
	if ((float)((int)E (self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.enemy.ad_suppressCenterPrint = ad_FALSE;
		self->enemy.set (&qfields::ad_suppressCenterPrint, 0.0f);
		// ad_centerprint(self.enemy, "");
		qc::ad_centerprint (self->enemy, qstr::empty);
	}
	// if (self.ad_pain_finished > 0) ad_book_stayopen1();
	if (self->ad_pain_finished > 0.0f)
	{
		qc::ad_book_stayopen1 (self);
		// };
		return;
	}
	// else ad_book_closing1();
	qc::ad_book_closing1 (self);
	// };
}

// ad/ad_misc_textbook.qc:165
void ad_book_open1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open1);
	// void() ad_book_open1 = [$open1, ad_book_open2 ] {self.state = ad_MISCBOOK_OPEN;};
	self.state (60.0f, G->ad_book_open2);
	self.set (&qfields::state, G->FL_CLIENT_);
}

// ad/ad_misc_textbook.qc:166
void ad_book_open2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open2);
	// void() ad_book_open2 = [$open2, ad_book_open3 ] {if (self.wait < time) ad_book_finish();};
	self.state (61.0f, G->ad_book_open3);
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:167
void ad_book_open3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open3);
	// void() ad_book_open3 = [$open3, ad_book_open4 ] {};
	game::self ().state (62.0f, G->ad_book_open4);
}

// ad/ad_misc_textbook.qc:168
void ad_book_open4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open4);
	// void() ad_book_open4 = [$open4, ad_book_open5 ] {if (self.wait < time) ad_book_finish();};
	self.state (63.0f, G->ad_book_open5);
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:169
void ad_book_open5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open5);
	// void() ad_book_open5 = [$open5, ad_book_open6 ] {};
	game::self ().state (64.0f, G->ad_book_open6);
}

// ad/ad_misc_textbook.qc:170
void ad_book_open6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open6);
	// void() ad_book_open6 = [$open6, ad_book_open7 ] {if (self.wait < time) ad_book_finish();};
	self.state (65.0f, G->ad_book_open7);
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:171
void ad_book_open7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open7);
	// void() ad_book_open7 = [$open7, ad_book_open8 ] {};
	game::self ().state (66.0f, G->ad_book_open8);
}

// ad/ad_misc_textbook.qc:172
void ad_book_open8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open8);
	// void() ad_book_open8 = [$open8, ad_book_open9 ] {if (self.wait < time) ad_book_finish();};
	self.state (67.0f, G->ad_book_open9);
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:173
void ad_book_open9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open9);
	// void() ad_book_open9 = [$open9, ad_book_open10 ] {};
	game::self ().state (68.0f, G->ad_book_open10);
}

// ad/ad_misc_textbook.qc:174
void ad_book_open10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_open10);
	// void() ad_book_open10= [$open10, ad_book_open1 ] {if (self.wait < time) ad_book_finish();};
	self.state (69.0f, G->ad_book_open1);
	if (self->wait < G->time)
	{
		qc::ad_book_finish (self);
	}
}

// ad/ad_misc_textbook.qc:179
void ad_book_opening1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening1);
	// void() ad_book_opening1 = [$opening1, ad_book_opening2 ] {self.state = ad_MISCBOOK_OPENING;};
	self.state (50.0f, G->ad_book_opening2);
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
}

// ad/ad_misc_textbook.qc:180
void ad_book_opening2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening2);
	// void() ad_book_opening2 = [$opening2, ad_book_opening3 ] {};
	game::self ().state (51.0f, G->ad_book_opening3);
}

// ad/ad_misc_textbook.qc:181
void ad_book_opening3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening3);
	// void() ad_book_opening3 = [$opening3, ad_book_opening4 ] {};
	game::self ().state (52.0f, G->ad_book_opening4);
}

// ad/ad_misc_textbook.qc:182
void ad_book_opening4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening4);
	// void() ad_book_opening4 = [$opening4, ad_book_opening5 ] {};
	game::self ().state (53.0f, G->ad_book_opening5);
}

// ad/ad_misc_textbook.qc:183
void ad_book_opening5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening5);
	// void() ad_book_opening5 = [$opening5, ad_book_opening6 ] {};
	game::self ().state (54.0f, G->ad_book_opening6);
}

// ad/ad_misc_textbook.qc:184
void ad_book_opening6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening6);
	// void() ad_book_opening6 = [$opening6, ad_book_opening7 ] {};
	game::self ().state (55.0f, G->ad_book_opening7);
}

// ad/ad_misc_textbook.qc:185
void ad_book_opening7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening7);
	// void() ad_book_opening7 = [$opening7, ad_book_opening8 ] {};
	game::self ().state (56.0f, G->ad_book_opening8);
}

// ad/ad_misc_textbook.qc:186
void ad_book_opening8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening8);
	// void() ad_book_opening8 = [$opening8, ad_book_opening9 ] {};
	game::self ().state (57.0f, G->ad_book_opening9);
}

// ad/ad_misc_textbook.qc:187
void ad_book_opening9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening9);
	// void() ad_book_opening9 = [$opening9, ad_book_opening10 ] {};
	game::self ().state (58.0f, G->ad_book_opening10);
}

// ad/ad_misc_textbook.qc:188
void ad_book_opening10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_book_opening10);
	// void() ad_book_opening10 = [$opening10, ad_book_open1 ] {};
	game::self ().state (59.0f, G->ad_book_open1);
}

// ad/ad_misc_textbook.qc:192
void ad_info_book_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_fade);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.lip = self.lip + (self.height * 4);
	t0 = self->lip + (self->height * 4.0f);
	t1 = QF (QCPP_ADDRESS (self, fld::lip, 532689));
	QCPP_STOREP (QI (t1), QI (t0));
	// if (self.lip <= 0) self.lip = 0;
	if (self->lip <= 0.0f)
	{
		self.set (&qfields::lip, 0.0f);
		// else if (self.lip >= ad_MISCBOOK_FADEOUT) self.lip = ad_MISCBOOK_FADEOUT;
	}
	else if (self->lip >= G->QVR_WPNFLAG_SSG_SPENT_)
	{
		self.set (&qfields::lip, G->QVR_WPNFLAG_SSG_SPENT_);
		// else self.nextthink = time + ad_MISCBOOK_LOOPADVANCE;
	}
	else
	{
		t1 = QF (QCPP_ADDRESS (self, fld::nextthink, 532704));
		QCPP_STOREP (QI (t1), QI (G->time + G->ad_FADEMODEL_TIME));
		// if ((!self.enemy.ad_cshift_upd) && ((self.enemy.items & ad_ALL_ITARTIFACTS) == 0)) {
	}
	t0 = !E (self->enemy)->ad_cshift_upd;
	if (QI (t0))
	{
		t1 = (float)((int)E (self->enemy)->items & (int)G->ad_ALL_ITARTIFACTS) == 0.0f;
	}
	if (t0 && t1)
	{
		// if (VR_AD_Tint(self.enemy, '0 0 0', self.lip, 0)) return;
		t0 = qc::VR_AD_Tint (self->enemy, glm::vec3 (0.0f, 0.0f, 0.0f), self->lip, 0.0f) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// stuffcmd(self.enemy, "v_cshift 0 0 0 ");
		qc::stuffcmd (self->enemy, qstr::v_cshift_0_0_0);
		// stuffcmd(self.enemy, ftos(self.lip));
		qc::stuffcmd (self->enemy, game::Str (QI (bi::ftos (self->lip).bits ())));
		// stuffcmd(self.enemy, "\n");
		qc::stuffcmd (self->enemy, qstr::nl);
	}
	// };
}

// ad/ad_misc_textbook.qc:215
void ad_info_book_fadesetup (Ent self, float ad_fadedir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_fadesetup);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// if (ad_fadedir > 0 && self.ad_attachment.lip == ad_MISCBOOK_FADEOUT) return;
		t0 = ad_fadedir > 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (self->ad_attachment)->lip == G->QVR_WPNFLAG_SSG_SPENT_);
		}
		if (t0 && QF (t1))
		{
			return;
		}
		// if (ad_fadedir < 0 && self.ad_attachment.lip == 0) return;
		t0 = ad_fadedir < 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (self->ad_attachment)->lip == 0.0f);
		}
		if (t0 && QF (t1))
		{
			return;
		}
		// self.ad_attachment.enemy = self.enemy;
		self->ad_attachment.set (&qfields::enemy, self->enemy);
		// self.ad_attachment.height = ad_fadedir;
		self->ad_attachment.set (&qfields::height, ad_fadedir);
		// self.ad_attachment.think = ad_info_book_fade;
		self->ad_attachment.set (&qfields::think, G->ad_info_book_fade);
		// self.ad_attachment.nextthink = time + ad_MISCBOOK_LOOPADVANCE;
		self->ad_attachment.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
		// self.ad_attachment.ltime = self.ad_attachment.nextthink;
		self->ad_attachment.set (&qfields::ltime, E (self->ad_attachment)->nextthink);
	}
	// };
}

// ad/ad_misc_textbook.qc:235
void ad_info_book_displaystory ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_displaystory);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.spawnflags & ad_MISCBOOK_STORY) {
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISCBOOK_STORY);
		t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->FL_CLIENT_);
		t1 = QF (QCPP_ADDRESS (G->self, fld::spawnflags, 532787));
		QCPP_STOREP (QI (t1), QI (t0));
		// if (self.ad_attachment.ad_estate == ad_ESTATE_OFF) {
		if (E (self->ad_attachment)->ad_estate == G->VR_ATT_DAGGER_)
		{
			// self.message = "Story controller broken!\n\n";
			self.set (&qfields::message, qstr::story_controller_broken_nl_nl);
			// else {
			// self.message = self.ad_attachment.ad_oldenemy.message;
		}
		else
		{
			self.set (&qfields::message, E (E (self->ad_attachment)->ad_oldenemy)->message);
			// self.ad_message2 = self.ad_attachment.ad_oldenemy.ad_message2;
			self.set (&qfields::ad_message2, E (E (self->ad_attachment)->ad_oldenemy)->ad_message2);
			// self.ad_message3 = self.ad_attachment.ad_oldenemy.ad_message3;
			self.set (&qfields::ad_message3, E (E (self->ad_attachment)->ad_oldenemy)->ad_message3);
			// self.ad_message4 = self.ad_attachment.ad_oldenemy.ad_message4;
			t1 = QF (QCPP_ADDRESS (G->self, fld::ad_message4, 532814));
			QCPP_STOREP (QI (t1), E (E (self->ad_attachment)->ad_oldenemy)->ad_message4);
			// if (self.ad_message3 != "" && self.ad_message4 != "") self.cnt = 2;
		}
		t0 = QCPP_SNE (self->ad_message3, qstr::empty);
		if (QI (t0))
		{
			t1 = QCPP_SNE (self->ad_message4, qstr::empty);
		}
		if (t0 && t1)
		{
			self.set (&qfields::cnt, 2.0f);
			// else if (self.ad_message3 != "") self.cnt = 1;
		}
		else if (QI (QCPP_SNE (self->ad_message3, qstr::empty)))
		{
			self.set (&qfields::cnt, 1.0f);
			// else self.cnt = 0;
		}
		else
		{
			self.set (&qfields::cnt, 0.0f);
			// if (self.ad_attachment.height < self.ad_attachment.count) {
		}
		if (E (self->ad_attachment)->height < E (self->ad_attachment)->count)
		{
			// self.ad_attachment.count = self.ad_attachment.count + 1;
			self->ad_attachment.set (&qfields::count, E (self->ad_attachment)->count + 1.0f);
			// self.ad_attachment.ad_oldenemy = self.ad_attachment.ad_oldenemy.ad_oldenemy;
			self->ad_attachment.set (&qfields::ad_oldenemy, E (E (self->ad_attachment)->ad_oldenemy)->ad_oldenemy);
		}
		// self.enemy.ad_suppressCenterPrint = ad_TRUE;
	}
	self->enemy.set (&qfields::ad_suppressCenterPrint, G->TRUE_);
	// if (self.cnt == 1) ad_centerprint_msg3(self.enemy, self.message, self.ad_message2, self.ad_message3);
	if (self->cnt == 1.0f)
	{
		bi::ad_centerprint_msg3 (self->enemy, self->message, self->ad_message2, self->ad_message3);
		// else if (self.cnt == 2) ad_centerprint_msg4(self.enemy, self.message, self.ad_message2, self.ad_message3, self.ad_message4);
	}
	else if (self->cnt == 2.0f)
	{
		bi::ad_centerprint_msg4 (self->enemy.bits (),
		                         self->message.bits (),
		                         self->ad_message2.bits (),
		                         self->ad_message3.bits (),
		                         self->ad_message4.bits ());
		// else ad_centerprint_msg(self.enemy, self.message, self.ad_message2);
	}
	else
	{
		bi::ad_centerprint_msg (self->enemy.bits (), self->message.bits (), self->ad_message2.bits ());
		// if (self.target != "") {
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// ad_trigger_strs(self.target, self.enemy);
		qc::ad_trigger_strs (self->target, self->enemy);
		// self.target = "";
		self.set (&qfields::target, qstr::empty);
	}
	// };
}

// ad/ad_misc_textbook.qc:282
void ad_info_book_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_touch);
	const Ent self = game::self ();
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ad_book_yaw, ad_book_angle1, ad_book_angle2, ad_play_yaw, ad_play_angle;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (other.health < 1) return;
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	// if (other.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E (G->other)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return;
	}
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// if (self.spawnflags & ad_MISCBOOK_ANGLEONLY) {
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// ad_play_angle = ad_anglemod(self.enemy.v_angle_y+360);
		ad_play_angle = qc::ad_anglemod (E (self->enemy)->v_angle.y + 360.0f);
		// ad_book_yaw = fabs(self.v_angle_y - self.v_angle_x);
		ad_book_yaw = qbi::fabs (self->v_angle.y - self->v_angle.x);
		// ad_book_angle1 = ad_anglemod(self.angles_y + 180 + (360-ad_book_yaw));
		ad_book_angle1 = qc::ad_anglemod ((self->angles.y + 180.0f) + (360.0f - ad_book_yaw));
		// ad_book_angle2 = ad_anglemod(self.angles_y + 180 + ad_book_yaw);
		ad_book_angle2 = qc::ad_anglemod ((self->angles.y + 180.0f) + ad_book_yaw);
		// if (ad_play_angle < ad_book_angle1 || ad_play_angle > ad_book_angle2) return;
		t1 = ad_play_angle > ad_book_angle2;
		if ((ad_play_angle < ad_book_angle1) || t1)
		{
			return;
		}
		// ad_play_yaw = vectoyaw(self.origin - self.enemy.origin);
	}
	ad_play_yaw = bi::vectoyaw (self->origin - E (self->enemy)->origin);
	// ad_play_angle = ad_anglemod((self.enemy.v_angle_y - ad_play_yaw) + 45);
	ad_play_angle = qc::ad_anglemod ((E (self->enemy)->v_angle.y - ad_play_yaw) + 45.0f);
	// if (ad_play_angle > self.v_angle_x && ad_play_angle < self.v_angle_y) {
	if (ad_play_angle > self->v_angle.x && ad_play_angle < self->v_angle.y)
	{
		// if (self.state == ad_MISCBOOK_CLOSED) {
		if (self->state == G->TRUE_)
		{
			// self.wait = time + 1.3;
			self.set (&qfields::wait, G->time + 1.29999995f);
			// ad_book_opening1();
			qc::ad_book_opening1 (self);
			// };
			return;
		}
		// else if (self.state == ad_MISCBOOK_STAYOPEN) {
		if (self->state == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// ad_info_book_fadesetup(1);
			qc::ad_info_book_fadesetup (self, 1.0f);
			// self.wait = time + 0.3;
			self.set (&qfields::wait, G->time + 0.300000012f);
			// self.ad_attack_finished = time + 0.2;
			self.set (&qfields::ad_attack_finished, G->time + 0.200000003f);
			// ad_book_open1();
			qc::ad_book_open1 (self);
			// };
			return;
		}
		// else if (self.state == ad_MISCBOOK_OPEN && self.ad_pain_finished == ad_FALSE) {
		if (self->state == G->FL_CLIENT_ && self->ad_pain_finished == G->cVR_OffHand)
		{
			// self.ad_pain_finished = ad_TRUE;
			self.set (&qfields::ad_pain_finished, G->TRUE_);
			// ad_info_book_fadesetup(1);
			qc::ad_info_book_fadesetup (self, 1.0f);
			// self.wait = time + 0.3;
			self.set (&qfields::wait, G->time + 0.300000012f);
			// self.ad_attack_finished = time + 0.2;
			self.set (&qfields::ad_attack_finished, G->time + 0.200000003f);
			// if (self.ad_part_emitter) ad_misc_particle_update(self.ad_part_emitter, ad_PARTICLE_STYLE_OPENBOOK);
			if (self->ad_part_emitter)
			{
				qc::ad_misc_particle_update (self->ad_part_emitter, G->ad_BMODTYPE_BRICK6);
			}
			// ad_info_book_displaystory();
			qc::ad_info_book_displaystory ();
			// };
			return;
		}
		// else if (self.state == ad_MISCBOOK_OPEN) {
		if (self->state == G->FL_CLIENT_)
		{
			// ad_info_book_fadesetup(1);
			qc::ad_info_book_fadesetup (self, 1.0f);
			// self.wait = time + 0.3;
			self.set (&qfields::wait, G->time + 0.300000012f);
			// if (self.ad_attack_finished < time) {
			if (self->ad_attack_finished < G->time)
			{
				// self.ad_attack_finished = time + 0.2;
				self.set (&qfields::ad_attack_finished, G->time + 0.200000003f);
				// ad_info_book_displaystory();
				qc::ad_info_book_displaystory ();
			}
			// };
		}
	}
}

// ad/ad_misc_textbook.qc:352
void ad_info_book_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_on);
	int t0, t1;
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// if ( !(self.spawnflags & ad_MISCBOOK_NOMODEL) ) {
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// setmodel (self, self.mdl);
		bi::setmodel (self, self->mdl);
		// self.skin = self.ad_exactskin;
		self.set (&qfields::skin, self->ad_exactskin);
	}
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_on (self->ad_part_emitter);
	}
	// self.touch = ad_info_book_touch;
	self.set (&qfields::touch, G->ad_info_book_touch);
	// setsize (self, self.pos1, self.pos2);
	bi::setsize (self, self->pos1, self->pos2);
	// if ( !(self.spawnflags & ad_MISCBOOK_NOMODEL) ) {
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// if (self.ad_attachment2) {
		if (self->ad_attachment2)
		{
			// if (self.spawnflags & ad_MISCBOOK_COLLISION) self.ad_attachment2.solid = ad_SOLID_BBOX;
			if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
			{
				self->ad_attachment2.set (&qfields::solid, G->VR_ATT_DAGGER_);
				// else self.ad_attachment2.solid = ad_SOLID_NOT;
			}
			else
			{
				self->ad_attachment2.set (&qfields::solid, 0.0f);
				// setmodel (self.ad_attachment2, self.noise1);
			}
			bi::setmodel (self->ad_attachment2, self->noise1);
		}
		// self.ad_search_time = time + 5 + (random()*5); // delay idle animation
		t0 = QI (G->time + 5.0f);
		t1 = QI (qbi::random () * 5.0f);
		t0 = QI (QF (t0) + QF (t1));
		self.set (&qfields::ad_search_time, QF (t0));
		// if (self.state == ad_MISCBOOK_CLOSED) ad_book_closed1();
		if (self->state == G->TRUE_)
		{
			qc::ad_book_closed1 (self);
			// };
			return;
		}
		// else ad_book_stayopen1();
		qc::ad_book_stayopen1 (self);
	}
	// };
}

// ad/ad_misc_textbook.qc:387
void ad_info_book_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_off);
	int t0, t1;
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	bi::setmodel (self, qstr::empty);
	// self.touch = self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	self.set (&qfields::touch, G->ad_SUB_Null);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// if (self.ad_attachment.lip != 0) {
		if (E (self->ad_attachment)->lip != 0.0f)
		{
			// self.ad_attachment.lip = 0;
			t1 = QCPP_ADDRESS (self->ad_attachment, fld::lip, 533098);
			QCPP_STOREP (t1, I (616));
			// if ((!self.enemy.ad_cshift_upd) && ((self.enemy.items & ad_ALL_ITARTIFACTS) == 0)) {
			t0 = QI (!E (self->enemy)->ad_cshift_upd);
			if (t0)
			{
				t1 = QI ((float)((int)E (self->enemy)->items & (int)G->ad_ALL_ITARTIFACTS) == 0.0f);
			}
			if (QF (t0) && QF (t1))
			{
				// VR_AD_Tint(self.enemy, '0 0 0', 0, 0);
				qc::VR_AD_Tint (self->enemy, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 0.0f);
			}
			// if (self.ad_attachment2) {
		}
	}
	if (self->ad_attachment2)
	{
		// setmodel(self.ad_attachment2, "");
		bi::setmodel (self->ad_attachment2, qstr::empty);
		// self.ad_attachment2.solid = ad_SOLID_NOT;
		self->ad_attachment2.set (&qfields::solid, 0.0f);
	}
	// };
}

// ad/ad_misc_textbook.qc:414
void ad_info_book_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_book_setup);
	int t0, t1;
	// self.ad_attachment = spawn();
	game::self ().set (&qfields::ad_attachment, bi::spawn ());
	// self.ad_attachment.owner = self;
	Ent (E (G->self)->ad_attachment).set (&qfields::owner, G->self);
	// self.ad_attachment.ad_classtype = ad_CT_CONTROL;
	Ent (E (G->self)->ad_attachment).set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	t1 = QCPP_ADDRESS (E (G->self)->ad_attachment, fld::movetype, 533134);
	QCPP_STOREP (t1, I (616));
	// setorigin(self.ad_attachment,self.origin + '0 0 32');
	bi::setorigin (E (G->self)->ad_attachment, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 32.0f));
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (E (G->self)->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.mdl != "" && self.noise1 != "") {
	t0 = QI (QCPP_SNE (E (G->self)->mdl, qstr::empty));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (G->self)->noise1, qstr::empty));
	}
	if (QF (t0) && QF (t1))
	{
		// self.ad_attachment2 = spawn();
		game::self ().set (&qfields::ad_attachment2, bi::spawn ());
		// self.ad_attachment2.owner = self;
		Ent (E (G->self)->ad_attachment2).set (&qfields::owner, G->self);
		// self.ad_attachment2.ad_classtype = ad_CT_MISCMODEL;
		Ent (E (G->self)->ad_attachment2).set (&qfields::ad_classtype, G->ad_CT_MISCMODEL);
		// self.ad_attachment2.movetype = ad_MOVETYPE_NONE;
		Ent (E (G->self)->ad_attachment2).set (&qfields::movetype, 0.0f);
		// traceline (self.origin, self.origin + '0 0 -512', ad_TRUE, self);
		bi::traceline (E (G->self)->origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, -512.0f), G->TRUE_, G->self);
		// self.origin = trace_endpos + '0 0 32';
		game::self ().set (&qfields::origin, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 32.0f));
		// setorigin(self.ad_attachment2, self.origin);
		bi::setorigin (E (G->self)->ad_attachment2, E (G->self)->origin);
		// self.ad_attachment2.angles = self.angles;
		t1 = QCPP_ADDRESS (E (G->self)->ad_attachment2, fld::angles, 533179);
		QCPP_STOREPV3 (t1, E (G->self)->angles);
		// if (self.spawnflags & ad_MISCBOOK_PLINTH2) self.origin = self.origin + '0 0 4';
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 4.0f));
		}
		// if (self.ad_randomskin > 1)
	}
	if (E (G->self)->ad_randomskin > 1.0f)
	{
		// self.ad_exactskin = rint(random()*(self.ad_randomskin-1));
		F (OFS_RETURN) = qbi::random ();
		F (OFS_RETURN) = qbi::rint (F (OFS_RETURN) * (E (G->self)->ad_randomskin + -1.0f));
		game::self ().set (&qfields::ad_exactskin, F (OFS_RETURN));
	}
	// if (self.ad_exactskin < 1) self.ad_exactskin = 0;
	if (E (G->self)->ad_exactskin < 1.0f)
	{
		game::self ().set (&qfields::ad_exactskin, 0.0f);
	}
	// if (self.ad_exactskin >= 6) self.style = ad_MISCBOOK_RED;
	if (E (G->self)->ad_exactskin >= 6.0f)
	{
		game::self ().set (&qfields::style, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// else if (self.ad_exactskin >= 4) self.style = ad_MISCBOOK_BLUE;
	}
	else if (E (G->self)->ad_exactskin >= 4.0f)
	{
		game::self ().set (&qfields::style, G->VR_ATT_DAGGER_);
		// else self.style = ad_MISCBOOK_GREEN;
	}
	else
	{
		game::self ().set (&qfields::style, G->TRUE_);
		// if (ad_CheckZeroVector(self.v_angle)) self.v_angle = '30 60 0';
	}
	t0 = QI (qc::ad_CheckZeroVector (E (G->self)->v_angle) != 0.0f);
	if (t0)
	{
		game::self ().set (&qfields::v_angle, glm::vec3 (30.0f, 60.0f, 0.0f));
	}
	// if (self.angles_y == 0) self.angles_y = 360;
	if (E (G->self)->angles.y == 0.0f)
	{
		QSETF (G->self, fld::angles_y, 533227, 360.0f);
	}
	// if (self.spawnflags & ad_MISCBOOK_STORY) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.message = "Waiting for story!";
		game::self ().set (&qfields::message, qstr::waiting_for_story);
		// self.ad_message2 = "";
		game::self ().set (&qfields::ad_message2, qstr::empty);
		// self.ad_message3 = ""; self.ad_message4 = "";
		game::self ().set (&qfields::ad_message3, qstr::empty);
		game::self ().set (&qfields::ad_message4, qstr::empty);
		// self.cnt = 0;
		game::self ().set (&qfields::cnt, 0.0f);
		// self.ad_attachment = find(world, targetname, self.ad_target2);
		game::self ().set (&qfields::ad_attachment, bi::find (G->world, fld::targetname, E (G->self)->ad_target2));
		// if (!self.ad_attachment || self.ad_attachment.ad_classtype != ad_CT_STORYCONTROL)
		t0 = QI (QCPP_ENOT (E (G->self)->ad_attachment));
		if (!t0)
		{
			t1 = QI (E (E (G->self)->ad_attachment)->ad_classtype != G->VR_TRAILER_CLEAN_RADIUS_);
		}
		if (!(QF (t0) || QF (t1)))
			goto s533294;
		// dprint("\b[STORYBOOK]\b Missing controller!\n");
		bi::dprint (qstr::missing_controller_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
	// if (self.message == "") self.message = "\b--[ Dark Elder Magic ]--\b\n\n";
	if (QCPP_SEQ (E (G->self)->message, qstr::empty))
	{
		game::self ().set (&qfields::message, qstr::nl_nl);
	}
	// if (self.ad_message2 == "") self.ad_message2 = "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types o
	if (QCPP_SEQ (E (G->self)->ad_message2, qstr::empty))
	{
		game::self ().set (&qfields::ad_message2, qstr::despite_the_awful_might_of_the);
	}
	// if (self.ad_message3 != "" && self.ad_message4 != "") self.cnt = 2;
	t0 = QI (QCPP_SNE (E (G->self)->ad_message3, qstr::empty));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (G->self)->ad_message4, qstr::empty));
	}
	if (QF (t0) && QF (t1))
	{
		game::self ().set (&qfields::cnt, 2.0f);
		// else if (self.ad_message3 != "") self.cnt = 1;
	}
	else if (QI (QCPP_SNE (E (G->self)->ad_message3, qstr::empty)))
	{
		game::self ().set (&qfields::cnt, 1.0f);
		// else self.cnt = 0;
	}
	else
	{
		game::self ().set (&qfields::cnt, 0.0f);
		// if ( !(self.spawnflags & ad_MISCBOOK_NOMODEL) ) {
	}
s533294:
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.ad_part_active = ad_PARTICLE_STYLE_BOOK;
		game::self ().set (&qfields::ad_part_active, G->MG3_BASE_HEALTH_);
		// if (self.spawnflags & ad_ENT_STARTOFF) self.count = ad_PARTICLE_START_OFF;
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			game::self ().set (&qfields::count, G->TRUE_);
			// else self.count = ad_PARTICLE_START_ON;
		}
		else
		{
			game::self ().set (&qfields::count, G->VR_ATT_DAGGER_);
			// if (ad_query_configflag(ad_SVR_PARTICLES) == ad_SVR_PARTICLES) {
		}
		F (OFS_RETURN) = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
		if (F (OFS_RETURN) == G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
		{
			// if (!(self.spawnflags & ad_MISCBOOK_NOEFFECTS) && self.ad_part_active > 0)
			t0 = QI (!(float)((int)E (G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_));
			if (t0)
			{
				t1 = QI (E (G->self)->ad_part_active > 0.0f);
			}
			if (QF (t0) && QF (t1))
			{
				// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, self.count);
				I (OFS_RETURN) = qc::ad_spawn_pemitter (G->self, G->self, E (G->self)->ad_part_active, E (G->self)->count)
				                     .ofs ();
				game::self ().set (&qfields::ad_part_emitter, Ent (I (OFS_RETURN)));
			}
			// if (self.targetname != "") self.use = ad_entity_state_use;
		}
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_info_book_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_info_book_on);
	// self.ad_estate_off = ad_info_book_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_info_book_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// };
}

// ad/ad_misc_textbook.qc:533
void ad_misc_textbook (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_textbook);
	float t1;
	int t0;
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.ad_classtype = ad_CT_STORYBOOK;
	self.set (&qfields::ad_classtype, G->ad_CT_STORYBOOK);
	// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '-48 -48 -32';
	t0 = QI (qc::ad_CheckZeroVector (self->pos1) != 0.0f);
	if (t0)
	{
		self.set (&qfields::pos1, glm::vec3 (-48.0f, -48.0f, -32.0f));
	}
	// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '48 48 32';
	t0 = QI (qc::ad_CheckZeroVector (self->pos2) != 0.0f);
	if (t0)
	{
		self.set (&qfields::pos2, glm::vec3 (48.0f, 48.0f, 32.0f));
	}
	// self.takedamage = ad_DAMAGE_NO; // No damage from anything
	self.set (&qfields::takedamage, 0.0f);
	// if (self.spawnflags & ad_MISCBOOK_NOMODEL) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.mdl = "";
		self.set (&qfields::mdl, qstr::empty);
		// self.state = ad_MISCBOOK_STAYOPEN; // no book animation
		self.set (&qfields::state, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// self.ad_pain_finished = ad_TRUE;  // No read delay
		self.set (&qfields::ad_pain_finished, G->TRUE_);
		// else {
		// self.state = ad_MISCBOOK_CLOSED; // Current state
	}
	else
	{
		self.set (&qfields::state, G->TRUE_);
		// self.ad_pain_finished = ad_FALSE;  // Book not read yet
		self.set (&qfields::ad_pain_finished, 0.0f);
		// self.mdl = "progs/misc_textbook.mdl";
		self.set (&qfields::mdl, qstr::progs_misc_textbook_mdl);
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// self.noise1 = "";
		self.set (&qfields::noise1, qstr::empty);
		// if (self.spawnflags & ad_MISCBOOK_PLINTH1) {
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.noise1 = "progs/misc_plinth1.mdl";
			self.set (&qfields::noise1, qstr::progs_misc_plinth1_mdl);
			// precache_model(self.noise1);
			bi::precache_model (self->noise1);
			// else if (self.spawnflags & ad_MISCBOOK_PLINTH2) {
		}
		else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.noise1 = "progs/misc_plinth2.mdl";
			self.set (&qfields::noise1, qstr::progs_misc_plinth2_mdl);
			// precache_model(self.noise1);
			bi::precache_model (self->noise1);
		}
		// self.nextthink = time + 0.1 + random()*0.4;
	}
	t0 = QI (G->time + 0.100000001f);
	t1 = qbi::random () * 0.400000006f;
	t0 = QI (QF (t0) + t1);
	self.set (&qfields::nextthink, QF (t0));
	// self.think = ad_info_book_setup;
	self.set (&qfields::think, G->ad_info_book_setup);
	// };
}

// ad/ad_misc_textbook.qc:597
void ad_info_bookcont_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_bookcont_setup);
	int ad_storychap, ad_prevchap;
	// ad_storychap = find(world, targetname, self.target);
	ad_storychap = bi::find (G->world, fld::targetname, self->target).ofs ();
	// if (!ad_storychap) {
	if (!ad_storychap)
	{
		// dprint("\b[STORYCTRL]\b Missing start chapter!\n");
		bi::dprint (qstr::missing_start_chapter_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// if (ad_storychap.ad_classtype != ad_CT_STORYCHAPTER) {
	if (E (ad_storychap)->ad_classtype != G->ad_CG_DCAPTAIN)
	{
		// dprint("\b[STORYCTRL]\b First chapter wrong entity!\n");
		bi::dprint (qstr::first_chapter_wrong_entity_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// ad_prevchap = self; // Start controller at chapter 1
	ad_prevchap = self.ofs ();
	// self.count = 0;  // Total chapters in story
	self.set (&qfields::count, 0.0f);
	// self.height = 1; // Current chapter in story
	self.set (&qfields::height, 1.0f);
	// while (ad_storychap) {
	for (;;)
	{
		frame.loop ();
		if (!ad_storychap)
			break;
		// ad_spawn_marker(ad_storychap.origin, ad_SPNMARK_BLUE);
		qc::ad_spawn_marker (E (ad_storychap)->origin, G->TRUE_);
		// ad_prevchap.ad_oldenemy = ad_storychap;
		Ent (ad_prevchap).set (&qfields::ad_oldenemy, Ent (ad_storychap));
		// ad_prevchap = ad_storychap;
		ad_prevchap = ad_storychap;
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
		// if (ad_prevchap.target == "") ad_storychap = world;
		if (QCPP_SEQ (E (ad_prevchap)->target, qstr::empty))
		{
			ad_storychap = G->world.ofs ();
			// else ad_storychap = find(world, targetname, ad_prevchap.target);
			continue;
		}
		ad_storychap = bi::find (G->world, fld::targetname, E (ad_prevchap)->target).ofs ();
	}
	// }
	// ad_prevchap.ad_oldenemy = ad_prevchap;
	Ent (ad_prevchap).set (&qfields::ad_oldenemy, Ent (ad_prevchap));
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// ad_spawn_marker(self.origin, ad_SPNMARK_GREEN);
	qc::ad_spawn_marker (self->origin, G->VR_ATT_DAGGER_);
	// dprint("\b[STORYCTRL]\b Chapters found (");
	// dprint(ftos(self.count));
	// dprint(")\n");
	game::dprint (qstr::chapters_found, self->count, qstr::nl_2);
	// };
}

// ad/ad_misc_textbook.qc:649
void ad_misc_textstoryctrl (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_textstoryctrl);
	int t0;
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.ad_classtype = ad_CT_STORYCONTROL;
	self.set (&qfields::ad_classtype, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (self.target == "") {
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		// dprint("\b[STORYCTRL]\b Missing story start!\n");
		bi::dprint (qstr::missing_story_start_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// self.nextthink = time + 1 + random();
	t0 = QI (G->time + 1.0f);
	t0 = QI (QF (t0) + qbi::random ());
	self.set (&qfields::nextthink, QF (t0));
	// self.think = ad_info_bookcont_setup;
	self.set (&qfields::think, G->ad_info_bookcont_setup);
	// };
}

// ad/ad_misc_textbook.qc:669
void ad_misc_textstory (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_textstory);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.ad_classtype = ad_CT_STORYCHAPTER;
	self.set (&qfields::ad_classtype, G->ad_CG_DCAPTAIN);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_book_idleb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb1 ();
	QCPP_DONEG ();
}
void ad_book_idleb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb2 ();
	QCPP_DONEG ();
}
void ad_book_idleb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb3 ();
	QCPP_DONEG ();
}
void ad_book_idleb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb4 ();
	QCPP_DONEG ();
}
void ad_book_idleb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb5 ();
	QCPP_DONEG ();
}
void ad_book_idleb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb6 ();
	QCPP_DONEG ();
}
void ad_book_idleb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb7 ();
	QCPP_DONEG ();
}
void ad_book_idleb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb8 ();
	QCPP_DONEG ();
}
void ad_book_idleb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb9 ();
	QCPP_DONEG ();
}
void ad_book_idleb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb10 ();
	QCPP_DONEG ();
}
void ad_book_idleb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb11 ();
	QCPP_DONEG ();
}
void ad_book_idleb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb12 ();
	QCPP_DONEG ();
}
void ad_book_idleb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb13 ();
	QCPP_DONEG ();
}
void ad_book_idleb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb14 ();
	QCPP_DONEG ();
}
void ad_book_idleb15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb15 ();
	QCPP_DONEG ();
}
void ad_book_idleb16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb16 ();
	QCPP_DONEG ();
}
void ad_book_idleb17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb17 ();
	QCPP_DONEG ();
}
void ad_book_idleb18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb18 ();
	QCPP_DONEG ();
}
void ad_book_idleb19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb19 ();
	QCPP_DONEG ();
}
void ad_book_idleb20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idleb20 ();
	QCPP_DONEG ();
}
void ad_book_idlec1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec1 ();
	QCPP_DONEG ();
}
void ad_book_idlec2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec2 ();
	QCPP_DONEG ();
}
void ad_book_idlec3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec3 ();
	QCPP_DONEG ();
}
void ad_book_idlec4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec4 ();
	QCPP_DONEG ();
}
void ad_book_idlec5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec5 ();
	QCPP_DONEG ();
}
void ad_book_idlec6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec6 ();
	QCPP_DONEG ();
}
void ad_book_idlec7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec7 ();
	QCPP_DONEG ();
}
void ad_book_idlec8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec8 ();
	QCPP_DONEG ();
}
void ad_book_idlec9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec9 ();
	QCPP_DONEG ();
}
void ad_book_idlec10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec10 ();
	QCPP_DONEG ();
}
void ad_book_idlec11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec11 ();
	QCPP_DONEG ();
}
void ad_book_idlec12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec12 ();
	QCPP_DONEG ();
}
void ad_book_idlec13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec13 ();
	QCPP_DONEG ();
}
void ad_book_idlec14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec14 ();
	QCPP_DONEG ();
}
void ad_book_idlec15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec15 ();
	QCPP_DONEG ();
}
void ad_book_idlec16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec16 ();
	QCPP_DONEG ();
}
void ad_book_idlec17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec17 ();
	QCPP_DONEG ();
}
void ad_book_idlec18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec18 ();
	QCPP_DONEG ();
}
void ad_book_idlec19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec19 ();
	QCPP_DONEG ();
}
void ad_book_idlec20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_idlec20 ();
	QCPP_DONEG ();
}
void ad_book_closed1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed1 (game::self ());
	QCPP_DONEG ();
}
void ad_book_closed2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed2 ();
	QCPP_DONEG ();
}
void ad_book_closed3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed3 ();
	QCPP_DONEG ();
}
void ad_book_closed4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed4 ();
	QCPP_DONEG ();
}
void ad_book_closed5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed5 ();
	QCPP_DONEG ();
}
void ad_book_closed6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed6 ();
	QCPP_DONEG ();
}
void ad_book_closed7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed7 ();
	QCPP_DONEG ();
}
void ad_book_closed8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed8 ();
	QCPP_DONEG ();
}
void ad_book_closed9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed9 ();
	QCPP_DONEG ();
}
void ad_book_closed10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closed10 ();
	QCPP_DONEG ();
}
void ad_book_closing1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing1 (game::self ());
	QCPP_DONEG ();
}
void ad_book_closing2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing2 ();
	QCPP_DONEG ();
}
void ad_book_closing3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing3 ();
	QCPP_DONEG ();
}
void ad_book_closing4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing4 ();
	QCPP_DONEG ();
}
void ad_book_closing5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing5 ();
	QCPP_DONEG ();
}
void ad_book_closing6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing6 ();
	QCPP_DONEG ();
}
void ad_book_closing7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing7 ();
	QCPP_DONEG ();
}
void ad_book_closing8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing8 ();
	QCPP_DONEG ();
}
void ad_book_closing9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing9 ();
	QCPP_DONEG ();
}
void ad_book_closing10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_closing10 ();
	QCPP_DONEG ();
}
void ad_book_stayopen1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen1 (game::self ());
	QCPP_DONEG ();
}
void ad_book_stayopen2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen2 ();
	QCPP_DONEG ();
}
void ad_book_stayopen3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen3 ();
	QCPP_DONEG ();
}
void ad_book_stayopen4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen4 ();
	QCPP_DONEG ();
}
void ad_book_stayopen5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen5 ();
	QCPP_DONEG ();
}
void ad_book_stayopen6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen6 ();
	QCPP_DONEG ();
}
void ad_book_stayopen7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen7 ();
	QCPP_DONEG ();
}
void ad_book_stayopen8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen8 ();
	QCPP_DONEG ();
}
void ad_book_stayopen9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen9 ();
	QCPP_DONEG ();
}
void ad_book_stayopen10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_stayopen10 ();
	QCPP_DONEG ();
}
void ad_book_finish ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_finish (game::self ());
	QCPP_DONEG ();
}
void ad_book_open1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open1 (game::self ());
	QCPP_DONEG ();
}
void ad_book_open2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open2 (game::self ());
	QCPP_DONEG ();
}
void ad_book_open3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open3 ();
	QCPP_DONEG ();
}
void ad_book_open4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open4 (game::self ());
	QCPP_DONEG ();
}
void ad_book_open5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open5 ();
	QCPP_DONEG ();
}
void ad_book_open6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open6 (game::self ());
	QCPP_DONEG ();
}
void ad_book_open7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open7 ();
	QCPP_DONEG ();
}
void ad_book_open8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open8 (game::self ());
	QCPP_DONEG ();
}
void ad_book_open9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open9 ();
	QCPP_DONEG ();
}
void ad_book_open10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_open10 (game::self ());
	QCPP_DONEG ();
}
void ad_book_opening1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening1 (game::self ());
	QCPP_DONEG ();
}
void ad_book_opening2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening2 ();
	QCPP_DONEG ();
}
void ad_book_opening3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening3 ();
	QCPP_DONEG ();
}
void ad_book_opening4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening4 ();
	QCPP_DONEG ();
}
void ad_book_opening5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening5 ();
	QCPP_DONEG ();
}
void ad_book_opening6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening6 ();
	QCPP_DONEG ();
}
void ad_book_opening7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening7 ();
	QCPP_DONEG ();
}
void ad_book_opening8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening8 ();
	QCPP_DONEG ();
}
void ad_book_opening9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening9 ();
	QCPP_DONEG ();
}
void ad_book_opening10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_book_opening10 ();
	QCPP_DONEG ();
}
void ad_info_book_fade ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_fade (game::self ());
	QCPP_DONEG ();
}
void ad_info_book_fadesetup ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_fadesetup (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_info_book_displaystory ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_displaystory ();
	QCPP_DONEG ();
}
void ad_info_book_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_touch ();
	QCPP_DONEG ();
}
void ad_info_book_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_on (game::self ());
	QCPP_DONEG ();
}
void ad_info_book_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_off (game::self ());
	QCPP_DONEG ();
}
void ad_info_book_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_book_setup ();
	QCPP_DONEG ();
}
void ad_misc_textbook ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_textbook (game::self ());
	QCPP_DONEG ();
}
void ad_info_bookcont_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_bookcont_setup (game::self ());
	QCPP_DONEG ();
}
void ad_misc_textstoryctrl ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_textstoryctrl (game::self ());
	QCPP_DONEG ();
}
void ad_misc_textstory ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_textstory (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
