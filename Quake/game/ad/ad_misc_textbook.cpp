// ad_misc_textbook.cpp -- the game code of QuakeC's ad/ad_misc_textbook.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int state = 529;
constexpr int ad_search_time = 3031;
constexpr int lefty = 471;
constexpr int ad_suppressCenterPrint = 3094;
constexpr int lip = 528;
constexpr int nextthink = 46;
constexpr int enemy = 75;
constexpr int height = 536;
constexpr int think = 44;
constexpr int ltime = 7;
constexpr int spawnflags = 89;
constexpr int message = 99;
constexpr int ad_message2 = 3217;
constexpr int ad_message3 = 3218;
constexpr int ad_message4 = 3219;
constexpr int cnt = 519;
constexpr int count = 527;
constexpr int ad_oldenemy = 3030;
constexpr int target = 90;
constexpr int wait = 511;
constexpr int ad_attack_finished = 3034;
constexpr int ad_pain_finished = 3035;
constexpr int ad_estate = 3338;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int skin = 31;
constexpr int touch = 42;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int ad_attachment2 = 3258;
constexpr int origin = 10;
constexpr int angles = 19;
constexpr int ad_exactskin = 3383;
constexpr int style = 461;
constexpr int v_angle = 70;
constexpr int angles_y = 20;
constexpr int targetname = 91;
constexpr int ad_part_active = 3711;
constexpr int ad_part_emitter = 3704;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int takedamage = 59;
constexpr int mdl = 496;
constexpr int noise1 = 102;
} // namespace fld
namespace qb
{
constexpr int ftos = 23;
constexpr int ad_centerprint_msg3 = 9666;
constexpr int ad_centerprint_msg4 = 9667;
constexpr int ad_centerprint_msg = 9665;
constexpr int vectoyaw = 12;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int traceline = 15;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int precache_model = 19;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_misc_textbook.qc:49
void ad_book_idleb1 ()
{
	QCPP_ENTERF(11256, 2);
	// void() ad_book_idleb1 = [$idleb1, ad_book_idleb2 ] {};
	QCPP_STATE(10.0f, G->ad_book_idleb2);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:50
void ad_book_idleb2 ()
{
	QCPP_ENTERF(11257, 2);
	// void() ad_book_idleb2 = [$idleb2, ad_book_idleb3 ] {};
	QCPP_STATE(11.0f, G->ad_book_idleb3);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:51
void ad_book_idleb3 ()
{
	QCPP_ENTERF(11258, 2);
	// void() ad_book_idleb3 = [$idleb3, ad_book_idleb4 ] {};
	QCPP_STATE(12.0f, G->ad_book_idleb4);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:52
void ad_book_idleb4 ()
{
	QCPP_ENTERF(11259, 2);
	// void() ad_book_idleb4 = [$idleb4, ad_book_idleb5 ] {};
	QCPP_STATE(13.0f, G->ad_book_idleb5);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:53
void ad_book_idleb5 ()
{
	QCPP_ENTERF(11260, 2);
	// void() ad_book_idleb5 = [$idleb5, ad_book_idleb6 ] {};
	QCPP_STATE(14.0f, G->ad_book_idleb6);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:54
void ad_book_idleb6 ()
{
	QCPP_ENTERF(11261, 2);
	// void() ad_book_idleb6 = [$idleb6, ad_book_idleb7 ] {};
	QCPP_STATE(15.0f, G->ad_book_idleb7);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:55
void ad_book_idleb7 ()
{
	QCPP_ENTERF(11262, 2);
	// void() ad_book_idleb7 = [$idleb7, ad_book_idleb8 ] {};
	QCPP_STATE(16.0f, G->ad_book_idleb8);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:56
void ad_book_idleb8 ()
{
	QCPP_ENTERF(11263, 2);
	// void() ad_book_idleb8 = [$idleb8, ad_book_idleb9 ] {};
	QCPP_STATE(17.0f, G->ad_book_idleb9);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:57
void ad_book_idleb9 ()
{
	QCPP_ENTERF(11264, 2);
	// void() ad_book_idleb9 = [$idleb9, ad_book_idleb10 ] {};
	QCPP_STATE(18.0f, G->ad_book_idleb10);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:58
void ad_book_idleb10 ()
{
	QCPP_ENTERF(11265, 2);
	// void() ad_book_idleb10 = [$idleb10, ad_book_idleb11 ] {};
	QCPP_STATE(19.0f, G->ad_book_idleb11);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:59
void ad_book_idleb11 ()
{
	QCPP_ENTERF(11266, 2);
	// void() ad_book_idleb11 = [$idleb11, ad_book_idleb12 ] {};
	QCPP_STATE(20.0f, G->ad_book_idleb12);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:60
void ad_book_idleb12 ()
{
	QCPP_ENTERF(11267, 2);
	// void() ad_book_idleb12 = [$idleb12, ad_book_idleb13 ] {};
	QCPP_STATE(21.0f, G->ad_book_idleb13);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:61
void ad_book_idleb13 ()
{
	QCPP_ENTERF(11268, 2);
	// void() ad_book_idleb13 = [$idleb13, ad_book_idleb14 ] {};
	QCPP_STATE(22.0f, G->ad_book_idleb14);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:62
void ad_book_idleb14 ()
{
	QCPP_ENTERF(11269, 2);
	// void() ad_book_idleb14 = [$idleb14, ad_book_idleb15 ] {};
	QCPP_STATE(23.0f, G->ad_book_idleb15);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:63
void ad_book_idleb15 ()
{
	QCPP_ENTERF(11270, 2);
	// void() ad_book_idleb15 = [$idleb15, ad_book_idleb16 ] {};
	QCPP_STATE(24.0f, G->ad_book_idleb16);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:64
void ad_book_idleb16 ()
{
	QCPP_ENTERF(11271, 2);
	// void() ad_book_idleb16 = [$idleb16, ad_book_idleb17 ] {};
	QCPP_STATE(25.0f, G->ad_book_idleb17);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:65
void ad_book_idleb17 ()
{
	QCPP_ENTERF(11272, 2);
	// void() ad_book_idleb17 = [$idleb17, ad_book_idleb18 ] {};
	QCPP_STATE(26.0f, G->ad_book_idleb18);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:66
void ad_book_idleb18 ()
{
	QCPP_ENTERF(11273, 2);
	// void() ad_book_idleb18 = [$idleb18, ad_book_idleb19 ] {};
	QCPP_STATE(27.0f, G->ad_book_idleb19);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:67
void ad_book_idleb19 ()
{
	QCPP_ENTERF(11274, 2);
	// void() ad_book_idleb19 = [$idleb19, ad_book_idleb20 ] {};
	QCPP_STATE(28.0f, G->ad_book_idleb20);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:68
void ad_book_idleb20 ()
{
	QCPP_ENTERF(11275, 2);
	// void() ad_book_idleb20 = [$idleb20, ad_book_closed1 ] {};
	QCPP_STATE(29.0f, G->ad_book_closed1);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:73
void ad_book_idlec1 ()
{
	QCPP_ENTERF(11276, 2);
	// void() ad_book_idlec1 = [$idlec1, ad_book_idlec2 ] {};
	QCPP_STATE(30.0f, G->ad_book_idlec2);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:74
void ad_book_idlec2 ()
{
	QCPP_ENTERF(11277, 2);
	// void() ad_book_idlec2 = [$idlec2, ad_book_idlec3 ] {};
	QCPP_STATE(31.0f, G->ad_book_idlec3);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:75
void ad_book_idlec3 ()
{
	QCPP_ENTERF(11278, 2);
	// void() ad_book_idlec3 = [$idlec3, ad_book_idlec4 ] {};
	QCPP_STATE(32.0f, G->ad_book_idlec4);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:76
void ad_book_idlec4 ()
{
	QCPP_ENTERF(11279, 2);
	// void() ad_book_idlec4 = [$idlec4, ad_book_idlec5 ] {};
	QCPP_STATE(33.0f, G->ad_book_idlec5);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:77
void ad_book_idlec5 ()
{
	QCPP_ENTERF(11280, 2);
	// void() ad_book_idlec5 = [$idlec5, ad_book_idlec6 ] {};
	QCPP_STATE(34.0f, G->ad_book_idlec6);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:78
void ad_book_idlec6 ()
{
	QCPP_ENTERF(11281, 2);
	// void() ad_book_idlec6 = [$idlec6, ad_book_idlec7 ] {};
	QCPP_STATE(35.0f, G->ad_book_idlec7);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:79
void ad_book_idlec7 ()
{
	QCPP_ENTERF(11282, 2);
	// void() ad_book_idlec7 = [$idlec7, ad_book_idlec8 ] {};
	QCPP_STATE(36.0f, G->ad_book_idlec8);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:80
void ad_book_idlec8 ()
{
	QCPP_ENTERF(11283, 2);
	// void() ad_book_idlec8 = [$idlec8, ad_book_idlec9 ] {};
	QCPP_STATE(37.0f, G->ad_book_idlec9);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:81
void ad_book_idlec9 ()
{
	QCPP_ENTERF(11284, 2);
	// void() ad_book_idlec9 = [$idlec9, ad_book_idlec10 ] {};
	QCPP_STATE(38.0f, G->ad_book_idlec10);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:82
void ad_book_idlec10 ()
{
	QCPP_ENTERF(11285, 2);
	// void() ad_book_idlec10 = [$idlec10, ad_book_idlec11 ] {};
	QCPP_STATE(39.0f, G->ad_book_idlec11);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:83
void ad_book_idlec11 ()
{
	QCPP_ENTERF(11286, 2);
	// void() ad_book_idlec11 = [$idlec11, ad_book_idlec12 ] {};
	QCPP_STATE(40.0f, G->ad_book_idlec12);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:84
void ad_book_idlec12 ()
{
	QCPP_ENTERF(11287, 2);
	// void() ad_book_idlec12 = [$idlec12, ad_book_idlec13 ] {};
	QCPP_STATE(41.0f, G->ad_book_idlec13);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:85
void ad_book_idlec13 ()
{
	QCPP_ENTERF(11288, 2);
	// void() ad_book_idlec13 = [$idlec13, ad_book_idlec14 ] {};
	QCPP_STATE(42.0f, G->ad_book_idlec14);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:86
void ad_book_idlec14 ()
{
	QCPP_ENTERF(11289, 2);
	// void() ad_book_idlec14 = [$idlec14, ad_book_idlec15 ] {};
	QCPP_STATE(43.0f, G->ad_book_idlec15);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:87
void ad_book_idlec15 ()
{
	QCPP_ENTERF(11290, 2);
	// void() ad_book_idlec15 = [$idlec15, ad_book_idlec16 ] {};
	QCPP_STATE(44.0f, G->ad_book_idlec16);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:88
void ad_book_idlec16 ()
{
	QCPP_ENTERF(11291, 2);
	// void() ad_book_idlec16 = [$idlec16, ad_book_idlec17 ] {};
	QCPP_STATE(45.0f, G->ad_book_idlec17);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:89
void ad_book_idlec17 ()
{
	QCPP_ENTERF(11292, 2);
	// void() ad_book_idlec17 = [$idlec17, ad_book_idlec18 ] {};
	QCPP_STATE(46.0f, G->ad_book_idlec18);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:90
void ad_book_idlec18 ()
{
	QCPP_ENTERF(11293, 2);
	// void() ad_book_idlec18 = [$idlec18, ad_book_idlec19 ] {};
	QCPP_STATE(47.0f, G->ad_book_idlec19);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:91
void ad_book_idlec19 ()
{
	QCPP_ENTERF(11294, 2);
	// void() ad_book_idlec19 = [$idlec19, ad_book_idlec20 ] {};
	QCPP_STATE(48.0f, G->ad_book_idlec20);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:92
void ad_book_idlec20 ()
{
	QCPP_ENTERF(11295, 2);
	// void() ad_book_idlec20 = [$idlec20, ad_book_closed1 ] {};
	QCPP_STATE(49.0f, G->ad_book_closed1);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:97
void ad_book_closed1 ()
{
	QCPP_ENTERF(11296, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_book_closed1 = [$closed1, ad_book_closed2 ] {self.state = ad_MISCBOOK_CLOSED;
	QCPP_STATE(0.0f, G->ad_book_closed2);
	QSETF(G->self, fld::state, 532502, G->TRUE_);
	// if (random() < 0.1 && self.ad_search_time < time) {
	t0 = QI(qbi::random() < 0.100000001f);
	if (t0)
	{
		t1 = E(G->self)->ad_search_time < G->time;
	}
	if (QF(t0) && t1)
	{
		// self.ad_search_time = time + 2 + (random()*5);
		t0 = QI(G->time + 2.0f);
		t1 = qbi::random() * 5.0f;
		t0 = QI(QF(t0) + t1);
		QSETF(G->self, fld::ad_search_time, 532515, QF(t0));
		// self.lefty = 1 - self.lefty;
		QSETF(G->self, fld::lefty, 532519, 1.0f - E(G->self)->lefty);
		// if (self.lefty > 0) ad_book_idleb1(); // Turn left and right
		if (E(G->self)->lefty > 0.0f)
		{
			qc::ad_book_idleb1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_book_idlec1();     // spin around
		qc::ad_book_idlec1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:105
void ad_book_closed2 ()
{
	QCPP_ENTERF(11297, 2);
	// void() ad_book_closed2 = [$closed2, ad_book_closed3 ] {};
	QCPP_STATE(1.0f, G->ad_book_closed3);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:106
void ad_book_closed3 ()
{
	QCPP_ENTERF(11298, 2);
	// void() ad_book_closed3 = [$closed3, ad_book_closed4 ] {};
	QCPP_STATE(2.0f, G->ad_book_closed4);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:107
void ad_book_closed4 ()
{
	QCPP_ENTERF(11299, 2);
	// void() ad_book_closed4 = [$closed4, ad_book_closed5 ] {};
	QCPP_STATE(3.0f, G->ad_book_closed5);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:108
void ad_book_closed5 ()
{
	QCPP_ENTERF(11300, 2);
	// void() ad_book_closed5 = [$closed5, ad_book_closed6 ] {};
	QCPP_STATE(4.0f, G->ad_book_closed6);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:109
void ad_book_closed6 ()
{
	QCPP_ENTERF(11301, 2);
	// void() ad_book_closed6 = [$closed6, ad_book_closed7 ] {};
	QCPP_STATE(5.0f, G->ad_book_closed7);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:110
void ad_book_closed7 ()
{
	QCPP_ENTERF(11302, 2);
	// void() ad_book_closed7 = [$closed7, ad_book_closed8 ] {};
	QCPP_STATE(6.0f, G->ad_book_closed8);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:111
void ad_book_closed8 ()
{
	QCPP_ENTERF(11303, 2);
	// void() ad_book_closed8 = [$closed8, ad_book_closed9 ] {};
	QCPP_STATE(7.0f, G->ad_book_closed9);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:112
void ad_book_closed9 ()
{
	QCPP_ENTERF(11304, 2);
	// void() ad_book_closed9 = [$closed9, ad_book_closed10 ] {};
	QCPP_STATE(8.0f, G->ad_book_closed10);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:113
void ad_book_closed10 ()
{
	QCPP_ENTERF(11305, 2);
	// void() ad_book_closed10 = [$closed10, ad_book_closed1 ] {};
	QCPP_STATE(9.0f, G->ad_book_closed1);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:118
void ad_book_closing1 ()
{
	QCPP_ENTERF(11306, 5);
	float t1;
	int t0;
	// void() ad_book_closing1 = [$opening10, ad_book_closing2 ] {
	QCPP_STATE(59.0f, G->ad_book_closing2);
	// self.state = ad_MISCBOOK_CLOSING;
	QSETF(G->self, fld::state, 532547, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_search_time = time + 2 + (random()*5);
	t0 = QI(G->time + 2.0f);
	t1 = qbi::random() * 5.0f;
	t0 = QI(QF(t0) + t1);
	QSETF(G->self, fld::ad_search_time, 532553, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:123
void ad_book_closing2 ()
{
	QCPP_ENTERF(11307, 2);
	// void() ad_book_closing2 = [$opening9, ad_book_closing3 ] {};
	QCPP_STATE(58.0f, G->ad_book_closing3);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:124
void ad_book_closing3 ()
{
	QCPP_ENTERF(11308, 2);
	// void() ad_book_closing3 = [$opening8, ad_book_closing4 ] {};
	QCPP_STATE(57.0f, G->ad_book_closing4);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:125
void ad_book_closing4 ()
{
	QCPP_ENTERF(11309, 2);
	// void() ad_book_closing4 = [$opening7, ad_book_closing5 ] {};
	QCPP_STATE(56.0f, G->ad_book_closing5);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:126
void ad_book_closing5 ()
{
	QCPP_ENTERF(11310, 2);
	// void() ad_book_closing5 = [$opening6, ad_book_closing6 ] {};
	QCPP_STATE(55.0f, G->ad_book_closing6);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:127
void ad_book_closing6 ()
{
	QCPP_ENTERF(11311, 2);
	// void() ad_book_closing6 = [$opening5, ad_book_closing7 ] {};
	QCPP_STATE(54.0f, G->ad_book_closing7);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:128
void ad_book_closing7 ()
{
	QCPP_ENTERF(11312, 2);
	// void() ad_book_closing7 = [$opening4, ad_book_closing8 ] {};
	QCPP_STATE(53.0f, G->ad_book_closing8);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:129
void ad_book_closing8 ()
{
	QCPP_ENTERF(11313, 2);
	// void() ad_book_closing8 = [$opening3, ad_book_closing9 ] {};
	QCPP_STATE(52.0f, G->ad_book_closing9);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:130
void ad_book_closing9 ()
{
	QCPP_ENTERF(11314, 2);
	// void() ad_book_closing9 = [$opening2, ad_book_closing10 ] {};
	QCPP_STATE(51.0f, G->ad_book_closing10);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:131
void ad_book_closing10 ()
{
	QCPP_ENTERF(11315, 2);
	// void() ad_book_closing10= [$opening1, ad_book_closed1 ] {};
	QCPP_STATE(50.0f, G->ad_book_closed1);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:136
void ad_book_stayopen1 ()
{
	QCPP_ENTERF(11316, 4);
	// void() ad_book_stayopen1 = [$open1, ad_book_stayopen2 ] {self.state = ad_MISCBOOK_STAYOPEN;};
	QCPP_STATE(60.0f, G->ad_book_stayopen2);
	QSETF(G->self, fld::state, 532575, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:137
void ad_book_stayopen2 ()
{
	QCPP_ENTERF(11317, 2);
	// void() ad_book_stayopen2 = [$open2, ad_book_stayopen3 ] {};
	QCPP_STATE(61.0f, G->ad_book_stayopen3);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:138
void ad_book_stayopen3 ()
{
	QCPP_ENTERF(11318, 2);
	// void() ad_book_stayopen3 = [$open3, ad_book_stayopen4 ] {};
	QCPP_STATE(62.0f, G->ad_book_stayopen4);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:139
void ad_book_stayopen4 ()
{
	QCPP_ENTERF(11319, 2);
	// void() ad_book_stayopen4 = [$open4, ad_book_stayopen5 ] {};
	QCPP_STATE(63.0f, G->ad_book_stayopen5);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:140
void ad_book_stayopen5 ()
{
	QCPP_ENTERF(11320, 2);
	// void() ad_book_stayopen5 = [$open5, ad_book_stayopen6 ] {};
	QCPP_STATE(64.0f, G->ad_book_stayopen6);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:141
void ad_book_stayopen6 ()
{
	QCPP_ENTERF(11321, 2);
	// void() ad_book_stayopen6 = [$open6, ad_book_stayopen7 ] {};
	QCPP_STATE(65.0f, G->ad_book_stayopen7);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:142
void ad_book_stayopen7 ()
{
	QCPP_ENTERF(11322, 2);
	// void() ad_book_stayopen7 = [$open7, ad_book_stayopen8 ] {};
	QCPP_STATE(66.0f, G->ad_book_stayopen8);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:143
void ad_book_stayopen8 ()
{
	QCPP_ENTERF(11323, 2);
	// void() ad_book_stayopen8 = [$open8, ad_book_stayopen9 ] {};
	QCPP_STATE(67.0f, G->ad_book_stayopen9);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:144
void ad_book_stayopen9 ()
{
	QCPP_ENTERF(11324, 2);
	// void() ad_book_stayopen9 = [$open9, ad_book_stayopen10 ] {};
	QCPP_STATE(68.0f, G->ad_book_stayopen10);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:145
void ad_book_stayopen10 ()
{
	QCPP_ENTERF(11325, 2);
	// void() ad_book_stayopen10 = [$open10, ad_book_stayopen1 ] {};
	QCPP_STATE(69.0f, G->ad_book_stayopen1);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:151
void ad_book_finish ()
{
	QCPP_ENTERF(11326, 2);
	// ad_info_book_fadesetup(-1);
	qc::ad_info_book_fadesetup(-1.0f);
	// if (self.enemy.flags & ad_FL_CLIENT) {
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.enemy.ad_suppressCenterPrint = ad_FALSE;
		QSETF(E(G->self)->enemy, fld::ad_suppressCenterPrint, 532604, 0.0f);
		// ad_centerprint(self.enemy, "");
		qc::ad_centerprint(QI(QF(E(G->self)->enemy)), QSTR(53425, ""));
	}
	// if (self.ad_pain_finished > 0) ad_book_stayopen1();
	if (E(G->self)->ad_pain_finished > 0.0f)
	{
		qc::ad_book_stayopen1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_book_closing1();
	qc::ad_book_closing1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:165
void ad_book_open1 ()
{
	QCPP_ENTERF(11327, 4);
	// void() ad_book_open1 = [$open1, ad_book_open2 ] {self.state = ad_MISCBOOK_OPEN;};
	QCPP_STATE(60.0f, G->ad_book_open2);
	QSETF(G->self, fld::state, 532617, G->FL_CLIENT_);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:166
void ad_book_open2 ()
{
	QCPP_ENTERF(11328, 4);
	// void() ad_book_open2 = [$open2, ad_book_open3 ] {if (self.wait < time) ad_book_finish();};
	QCPP_STATE(61.0f, G->ad_book_open3);
	if (E(G->self)->wait < G->time)
	{
		qc::ad_book_finish();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:167
void ad_book_open3 ()
{
	QCPP_ENTERF(11329, 2);
	// void() ad_book_open3 = [$open3, ad_book_open4 ] {};
	QCPP_STATE(62.0f, G->ad_book_open4);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:168
void ad_book_open4 ()
{
	QCPP_ENTERF(11330, 4);
	// void() ad_book_open4 = [$open4, ad_book_open5 ] {if (self.wait < time) ad_book_finish();};
	QCPP_STATE(63.0f, G->ad_book_open5);
	if (E(G->self)->wait < G->time)
	{
		qc::ad_book_finish();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:169
void ad_book_open5 ()
{
	QCPP_ENTERF(11331, 2);
	// void() ad_book_open5 = [$open5, ad_book_open6 ] {};
	QCPP_STATE(64.0f, G->ad_book_open6);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:170
void ad_book_open6 ()
{
	QCPP_ENTERF(11332, 4);
	// void() ad_book_open6 = [$open6, ad_book_open7 ] {if (self.wait < time) ad_book_finish();};
	QCPP_STATE(65.0f, G->ad_book_open7);
	if (E(G->self)->wait < G->time)
	{
		qc::ad_book_finish();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:171
void ad_book_open7 ()
{
	QCPP_ENTERF(11333, 2);
	// void() ad_book_open7 = [$open7, ad_book_open8 ] {};
	QCPP_STATE(66.0f, G->ad_book_open8);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:172
void ad_book_open8 ()
{
	QCPP_ENTERF(11334, 4);
	// void() ad_book_open8 = [$open8, ad_book_open9 ] {if (self.wait < time) ad_book_finish();};
	QCPP_STATE(67.0f, G->ad_book_open9);
	if (E(G->self)->wait < G->time)
	{
		qc::ad_book_finish();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:173
void ad_book_open9 ()
{
	QCPP_ENTERF(11335, 2);
	// void() ad_book_open9 = [$open9, ad_book_open10 ] {};
	QCPP_STATE(68.0f, G->ad_book_open10);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:174
void ad_book_open10 ()
{
	QCPP_ENTERF(11336, 4);
	// void() ad_book_open10= [$open10, ad_book_open1 ] {if (self.wait < time) ad_book_finish();};
	QCPP_STATE(69.0f, G->ad_book_open1);
	if (E(G->self)->wait < G->time)
	{
		qc::ad_book_finish();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:179
void ad_book_opening1 ()
{
	QCPP_ENTERF(11337, 4);
	// void() ad_book_opening1 = [$opening1, ad_book_opening2 ] {self.state = ad_MISCBOOK_OPENING;};
	QCPP_STATE(50.0f, G->ad_book_opening2);
	QSETF(G->self, fld::state, 532659, G->VR_ATT_DAGGER_);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:180
void ad_book_opening2 ()
{
	QCPP_ENTERF(11338, 2);
	// void() ad_book_opening2 = [$opening2, ad_book_opening3 ] {};
	QCPP_STATE(51.0f, G->ad_book_opening3);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:181
void ad_book_opening3 ()
{
	QCPP_ENTERF(11339, 2);
	// void() ad_book_opening3 = [$opening3, ad_book_opening4 ] {};
	QCPP_STATE(52.0f, G->ad_book_opening4);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:182
void ad_book_opening4 ()
{
	QCPP_ENTERF(11340, 2);
	// void() ad_book_opening4 = [$opening4, ad_book_opening5 ] {};
	QCPP_STATE(53.0f, G->ad_book_opening5);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:183
void ad_book_opening5 ()
{
	QCPP_ENTERF(11341, 2);
	// void() ad_book_opening5 = [$opening5, ad_book_opening6 ] {};
	QCPP_STATE(54.0f, G->ad_book_opening6);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:184
void ad_book_opening6 ()
{
	QCPP_ENTERF(11342, 2);
	// void() ad_book_opening6 = [$opening6, ad_book_opening7 ] {};
	QCPP_STATE(55.0f, G->ad_book_opening7);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:185
void ad_book_opening7 ()
{
	QCPP_ENTERF(11343, 2);
	// void() ad_book_opening7 = [$opening7, ad_book_opening8 ] {};
	QCPP_STATE(56.0f, G->ad_book_opening8);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:186
void ad_book_opening8 ()
{
	QCPP_ENTERF(11344, 2);
	// void() ad_book_opening8 = [$opening8, ad_book_opening9 ] {};
	QCPP_STATE(57.0f, G->ad_book_opening9);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:187
void ad_book_opening9 ()
{
	QCPP_ENTERF(11345, 2);
	// void() ad_book_opening9 = [$opening9, ad_book_opening10 ] {};
	QCPP_STATE(58.0f, G->ad_book_opening10);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:188
void ad_book_opening10 ()
{
	QCPP_ENTERF(11346, 2);
	// void() ad_book_opening10 = [$opening10, ad_book_open1 ] {};
	QCPP_STATE(59.0f, G->ad_book_open1);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:192
void ad_info_book_fade ()
{
	QCPP_ENTERF(11347, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.lip = self.lip + (self.height * 4);
	t0 = E(G->self)->lip + (E(G->self)->height * 4.0f);
	t1 = QF(QCPP_ADDRESS(G->self, fld::lip, 532689));
	QCPP_STOREP(QI(t1), QI(t0));
	// if (self.lip <= 0) self.lip = 0;
	if (E(G->self)->lip <= 0.0f)
	{
		QSETF(G->self, fld::lip, 532694, 0.0f);
		// else if (self.lip >= ad_MISCBOOK_FADEOUT) self.lip = ad_MISCBOOK_FADEOUT;
	}
	else if (E(G->self)->lip >= G->QVR_WPNFLAG_SSG_SPENT_)
	{
		QSETF(G->self, fld::lip, 532700, G->QVR_WPNFLAG_SSG_SPENT_);
		// else self.nextthink = time + ad_MISCBOOK_LOOPADVANCE;
	}
	else
	{
		t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink, 532704));
		QCPP_STOREP(QI(t1), QI(G->time + G->ad_FADEMODEL_TIME));
		// if ((!self.enemy.ad_cshift_upd) && ((self.enemy.items & ad_ALL_ITARTIFACTS) == 0)) {
	}
	t0 = !E(E(G->self)->enemy)->ad_cshift_upd;
	if (QI(t0))
	{
		t1 = (float)((int)E(E(G->self)->enemy)->items & (int)G->ad_ALL_ITARTIFACTS) == 0.0f;
	}
	if (t0 && t1)
	{
		// if (VR_AD_Tint(self.enemy, '0 0 0', self.lip, 0)) return;
		t0 = qc::VR_AD_Tint(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->lip, 0.0f) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// stuffcmd(self.enemy, "v_cshift 0 0 0 ");
		qc::stuffcmd(QI(QF(E(G->self)->enemy)), QSTR(68539, "v_cshift 0 0 0 "));
		// stuffcmd(self.enemy, ftos(self.lip));
		QBUILTIN(qb::ftos, E(G->self)->lip);
		qc::stuffcmd(QI(QF(E(G->self)->enemy)), QI(F(OFS_RETURN)));
		// stuffcmd(self.enemy, "\n");
		qc::stuffcmd(QI(QF(E(G->self)->enemy)), QSTR(53510, "\n"));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:215
void ad_info_book_fadesetup (float ad_fadedir)
{
	QCPP_ENTERF(11348, 4);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// if (ad_fadedir > 0 && self.ad_attachment.lip == ad_MISCBOOK_FADEOUT) return;
		t0 = ad_fadedir > 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(E(G->self)->ad_attachment)->lip == G->QVR_WPNFLAG_SSG_SPENT_);
		}
		if (t0 && QF(t1))
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_fadedir < 0 && self.ad_attachment.lip == 0) return;
		t0 = ad_fadedir < 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(E(G->self)->ad_attachment)->lip == 0.0f);
		}
		if (t0 && QF(t1))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attachment.enemy = self.enemy;
		QSETI(E(G->self)->ad_attachment, fld::enemy, 532761, E(G->self)->enemy);
		// self.ad_attachment.height = ad_fadedir;
		QSETF(E(G->self)->ad_attachment, fld::height, 532764, ad_fadedir);
		// self.ad_attachment.think = ad_info_book_fade;
		QSETI(E(G->self)->ad_attachment, fld::think, 532767, G->ad_info_book_fade);
		// self.ad_attachment.nextthink = time + ad_MISCBOOK_LOOPADVANCE;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 532771, G->time + G->ad_FADEMODEL_TIME);
		// self.ad_attachment.ltime = self.ad_attachment.nextthink;
		QSETF(E(G->self)->ad_attachment, fld::ltime, 532776, E(E(G->self)->ad_attachment)->nextthink);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:235
void ad_info_book_displaystory ()
{
	QCPP_ENTERF(11349, 4);
	float t0, t1;
	// if (self.spawnflags & ad_MISCBOOK_STORY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISCBOOK_STORY);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
		t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 532787));
		QCPP_STOREP(QI(t1), QI(t0));
		// if (self.ad_attachment.ad_estate == ad_ESTATE_OFF) {
		if (E(E(G->self)->ad_attachment)->ad_estate == G->VR_ATT_DAGGER_)
		{
			// self.message = "Story controller broken!\n\n";
			QSETI(G->self, fld::message, 532793, QSTR(68540, "Story controller broken!\n\n"));
			// else {
			// self.message = self.ad_attachment.ad_oldenemy.message;
		}
		else
		{
			QSETI(G->self, fld::message, 532799, E(E(E(G->self)->ad_attachment)->ad_oldenemy)->message);
			// self.ad_message2 = self.ad_attachment.ad_oldenemy.ad_message2;
			QSETI(G->self, fld::ad_message2, 532804, E(E(E(G->self)->ad_attachment)->ad_oldenemy)->ad_message2);
			// self.ad_message3 = self.ad_attachment.ad_oldenemy.ad_message3;
			QSETI(G->self, fld::ad_message3, 532809, E(E(E(G->self)->ad_attachment)->ad_oldenemy)->ad_message3);
			// self.ad_message4 = self.ad_attachment.ad_oldenemy.ad_message4;
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_message4, 532814));
			QCPP_STOREP(QI(t1), E(E(E(G->self)->ad_attachment)->ad_oldenemy)->ad_message4);
			// if (self.ad_message3 != "" && self.ad_message4 != "") self.cnt = 2;
		}
		t0 = QCPP_SNE(E(G->self)->ad_message3, QSTR(53425, ""));
		if (QI(t0))
		{
			t1 = QCPP_SNE(E(G->self)->ad_message4, QSTR(53425, ""));
		}
		if (t0 && t1)
		{
			QSETF(G->self, fld::cnt, 532823, 2.0f);
			// else if (self.ad_message3 != "") self.cnt = 1;
		}
		else if (QI(QCPP_SNE(E(G->self)->ad_message3, QSTR(53425, ""))))
		{
			QSETF(G->self, fld::cnt, 532829, 1.0f);
			// else self.cnt = 0;
		}
		else
		{
			QSETF(G->self, fld::cnt, 532832, 0.0f);
			// if (self.ad_attachment.height < self.ad_attachment.count) {
		}
		if (E(E(G->self)->ad_attachment)->height < E(E(G->self)->ad_attachment)->count)
		{
			// self.ad_attachment.count = self.ad_attachment.count + 1;
			QSETF(E(G->self)->ad_attachment, fld::count, 532844, E(E(G->self)->ad_attachment)->count + 1.0f);
			// self.ad_attachment.ad_oldenemy = self.ad_attachment.ad_oldenemy.ad_oldenemy;
			QSETI(E(G->self)->ad_attachment, fld::ad_oldenemy, 532850, E(E(E(G->self)->ad_attachment)->ad_oldenemy)->ad_oldenemy);
		}
		// self.enemy.ad_suppressCenterPrint = ad_TRUE;
	}
	QSETF(E(G->self)->enemy, fld::ad_suppressCenterPrint, 532853, G->TRUE_);
	// if (self.cnt == 1) ad_centerprint_msg3(self.enemy, self.message, self.ad_message2, self.ad_message3);
	if (E(G->self)->cnt == 1.0f)
	{
		QBUILTIN(qb::ad_centerprint_msg3, QF(E(G->self)->enemy), QF(E(G->self)->message), QF(E(G->self)->ad_message2), QF(E(G->self)->ad_message3));
		// else if (self.cnt == 2) ad_centerprint_msg4(self.enemy, self.message, self.ad_message2, self.ad_message3, self.ad_message4);
	}
	else if (E(G->self)->cnt == 2.0f)
	{
		QBUILTIN(qb::ad_centerprint_msg4, QF(E(G->self)->enemy), QF(E(G->self)->message), QF(E(G->self)->ad_message2), QF(E(G->self)->ad_message3), QF(E(G->self)->ad_message4));
		// else ad_centerprint_msg(self.enemy, self.message, self.ad_message2);
	}
	else
	{
		QBUILTIN(qb::ad_centerprint_msg, QF(E(G->self)->enemy), QF(E(G->self)->message), QF(E(G->self)->ad_message2));
		// if (self.target != "") {
	}
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.target, self.enemy);
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), QI(QF(E(G->self)->enemy)));
		// self.target = "";
		QSETI(G->self, fld::target, 532884, QSTR(53425, ""));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:282
void ad_info_book_touch ()
{
	QCPP_ENTERF(11350, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_book_yaw, ad_book_angle1, ad_book_angle2, ad_play_yaw, ad_play_angle;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1) return;
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E(G->other)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = other;
	QSETI(G->self, fld::enemy, 532911, G->other);
	// if (self.spawnflags & ad_MISCBOOK_ANGLEONLY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// ad_play_angle = ad_anglemod(self.enemy.v_angle_y+360);
		ad_play_angle = qc::ad_anglemod(E(E(G->self)->enemy)->v_angle.y + 360.0f);
		// ad_book_yaw = fabs(self.v_angle_y - self.v_angle_x);
		ad_book_yaw = qbi::fabs(E(G->self)->v_angle.y - E(G->self)->v_angle.x);
		// ad_book_angle1 = ad_anglemod(self.angles_y + 180 + (360-ad_book_yaw));
		ad_book_angle1 = qc::ad_anglemod((E(G->self)->angles.y + 180.0f) + (360.0f - ad_book_yaw));
		// ad_book_angle2 = ad_anglemod(self.angles_y + 180 + ad_book_yaw);
		ad_book_angle2 = qc::ad_anglemod((E(G->self)->angles.y + 180.0f) + ad_book_yaw);
		// if (ad_play_angle < ad_book_angle1 || ad_play_angle > ad_book_angle2) return;
		t1 = ad_play_angle > ad_book_angle2;
		if ((ad_play_angle < ad_book_angle1) || t1)
		{
			QCPP_LEAVE(); return;
		}
		// ad_play_yaw = vectoyaw(self.origin - self.enemy.origin);
	}
	ad_play_yaw = QBUILTINF(qb::vectoyaw, E(G->self)->origin - E(E(G->self)->enemy)->origin);
	// ad_play_angle = ad_anglemod((self.enemy.v_angle_y - ad_play_yaw) + 45);
	ad_play_angle = qc::ad_anglemod((E(E(G->self)->enemy)->v_angle.y - ad_play_yaw) + 45.0f);
	// if (ad_play_angle > self.v_angle_x && ad_play_angle < self.v_angle_y) {
	if (ad_play_angle > E(G->self)->v_angle.x && ad_play_angle < E(G->self)->v_angle.y)
	{
		// if (self.state == ad_MISCBOOK_CLOSED) {
		if (E(G->self)->state == G->TRUE_)
		{
			// self.wait = time + 1.3;
			QSETF(G->self, fld::wait, 532966, G->time + 1.29999995f);
			// ad_book_opening1();
			qc::ad_book_opening1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.state == ad_MISCBOOK_STAYOPEN) {
		if (E(G->self)->state == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// ad_info_book_fadesetup(1);
			qc::ad_info_book_fadesetup(1.0f);
			// self.wait = time + 0.3;
			QSETF(G->self, fld::wait, 532976, G->time + 0.300000012f);
			// self.ad_attack_finished = time + 0.2;
			QSETF(G->self, fld::ad_attack_finished, 532979, G->time + 0.200000003f);
			// ad_book_open1();
			qc::ad_book_open1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.state == ad_MISCBOOK_OPEN && self.ad_pain_finished == ad_FALSE) {
		if (E(G->self)->state == G->FL_CLIENT_ && E(G->self)->ad_pain_finished == G->cVR_OffHand)
		{
			// self.ad_pain_finished = ad_TRUE;
			QSETF(G->self, fld::ad_pain_finished, 532990, G->TRUE_);
			// ad_info_book_fadesetup(1);
			qc::ad_info_book_fadesetup(1.0f);
			// self.wait = time + 0.3;
			QSETF(G->self, fld::wait, 532995, G->time + 0.300000012f);
			// self.ad_attack_finished = time + 0.2;
			QSETF(G->self, fld::ad_attack_finished, 532998, G->time + 0.200000003f);
			// if (self.ad_part_emitter) ad_misc_particle_update(self.ad_part_emitter, ad_PARTICLE_STYLE_OPENBOOK);
			if (E(G->self)->ad_part_emitter)
			{
				qc::ad_misc_particle_update(QI(QF(E(G->self)->ad_part_emitter)), G->ad_BMODTYPE_BRICK6);
			}
			// ad_info_book_displaystory();
			qc::ad_info_book_displaystory();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.state == ad_MISCBOOK_OPEN) {
		if (E(G->self)->state == G->FL_CLIENT_)
		{
			// ad_info_book_fadesetup(1);
			qc::ad_info_book_fadesetup(1.0f);
			// self.wait = time + 0.3;
			QSETF(G->self, fld::wait, 533013, G->time + 0.300000012f);
			// if (self.ad_attack_finished < time) {
			if (E(G->self)->ad_attack_finished < G->time)
			{
				// self.ad_attack_finished = time + 0.2;
				QSETF(G->self, fld::ad_attack_finished, 533019, G->time + 0.200000003f);
				// ad_info_book_displaystory();
				qc::ad_info_book_displaystory();
			}
			// };
		}
	}
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:352
void ad_info_book_on ()
{
	QCPP_ENTERF(11351, 9);
	int t0, t1;
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 533023, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 533025, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 533027, G->TRUE_);
	// if ( !(self.spawnflags & ad_MISCBOOK_NOMODEL) ) {
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// self.skin = self.ad_exactskin;
		QSETF(G->self, fld::skin, 533036, E(G->self)->ad_exactskin);
	}
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (E(G->self)->ad_part_emitter)
	{
		qc::ad_misc_particle_on(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// self.touch = ad_info_book_touch;
	QSETI(G->self, fld::touch, 533042, G->ad_info_book_touch);
	// setsize (self, self.pos1, self.pos2);
	QBUILTIN(qb::setsize, G->self, E(G->self)->pos1, E(G->self)->pos2);
	// if ( !(self.spawnflags & ad_MISCBOOK_NOMODEL) ) {
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// if (self.ad_attachment2) {
		if (E(G->self)->ad_attachment2)
		{
			// if (self.spawnflags & ad_MISCBOOK_COLLISION) self.ad_attachment2.solid = ad_SOLID_BBOX;
			if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
			{
				QSETF(E(G->self)->ad_attachment2, fld::solid, 533058, G->VR_ATT_DAGGER_);
				// else self.ad_attachment2.solid = ad_SOLID_NOT;
			}
			else
			{
				QSETF(E(G->self)->ad_attachment2, fld::solid, 533062, 0.0f);
				// setmodel (self.ad_attachment2, self.noise1);
			}
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment2), QF(E(G->self)->noise1));
		}
		// self.ad_search_time = time + 5 + (random()*5); // delay idle animation
		t0 = QI(G->time + 5.0f);
		t1 = QI(qbi::random() * 5.0f);
		t0 = QI(QF(t0) + QF(t1));
		QSETF(G->self, fld::ad_search_time, 533071, QF(t0));
		// if (self.state == ad_MISCBOOK_CLOSED) ad_book_closed1();
		if (E(G->self)->state == G->TRUE_)
		{
			qc::ad_book_closed1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_book_stayopen1();
		qc::ad_book_stayopen1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:387
void ad_info_book_off ()
{
	QCPP_ENTERF(11352, 7);
	int t0, t1;
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 533080, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 533082, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.touch = self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 533087, G->ad_SUB_Null);
	QSETI(G->self, fld::touch, 533089, G->ad_SUB_Null);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// if (self.ad_attachment.lip != 0) {
		if (E(E(G->self)->ad_attachment)->lip != 0.0f)
		{
			// self.ad_attachment.lip = 0;
			t1 = QCPP_ADDRESS(E(G->self)->ad_attachment, fld::lip, 533098);
			QCPP_STOREP(t1, I(616));
			// if ((!self.enemy.ad_cshift_upd) && ((self.enemy.items & ad_ALL_ITARTIFACTS) == 0)) {
			t0 = QI(!E(E(G->self)->enemy)->ad_cshift_upd);
			if (t0)
			{
				t1 = QI((float)((int)E(E(G->self)->enemy)->items & (int)G->ad_ALL_ITARTIFACTS) == 0.0f);
			}
			if (QF(t0) && QF(t1))
			{
				// VR_AD_Tint(self.enemy, '0 0 0', 0, 0);
				qc::VR_AD_Tint(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, 0.0f);
			}
			// if (self.ad_attachment2) {
		}
	}
	if (E(G->self)->ad_attachment2)
	{
		// setmodel(self.ad_attachment2, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment2), QSTR(53425, ""));
		// self.ad_attachment2.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment2, fld::solid, 533121, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:414
void ad_info_book_setup ()
{
	QCPP_ENTERF(11353, 1);
	int t0, t1;
	// self.ad_attachment = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::ad_attachment, 533125, I(OFS_RETURN));
	// self.ad_attachment.owner = self;
	QSETI(E(G->self)->ad_attachment, fld::owner, 533128, G->self);
	// self.ad_attachment.ad_classtype = ad_CT_CONTROL;
	QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 533131, G->MIN_CHARMER_DISTANCE_);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	t1 = QCPP_ADDRESS(E(G->self)->ad_attachment, fld::movetype, 533134);
	QCPP_STOREP(t1, I(616));
	// setorigin(self.ad_attachment,self.origin + '0 0 32');
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f));
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.mdl != "" && self.noise1 != "") {
	t0 = QI(QCPP_SNE(E(G->self)->mdl, QSTR(53425, "")));
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, "")));
	}
	if (QF(t0) && QF(t1))
	{
		// self.ad_attachment2 = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment2, 533153, I(OFS_RETURN));
		// self.ad_attachment2.owner = self;
		QSETI(E(G->self)->ad_attachment2, fld::owner, 533156, G->self);
		// self.ad_attachment2.ad_classtype = ad_CT_MISCMODEL;
		QSETF(E(G->self)->ad_attachment2, fld::ad_classtype, 533159, G->ad_CT_MISCMODEL);
		// self.ad_attachment2.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment2, fld::movetype, 533162, 0.0f);
		// traceline (self.origin, self.origin + '0 0 -512', ad_TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, -512.0f), G->TRUE_, G->self);
		// self.origin = trace_endpos + '0 0 32';
		QSETV3(G->self, fld::origin, 533172, G->trace_endpos + glm::vec3(0.0f, 0.0f, 32.0f));
		// setorigin(self.ad_attachment2, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment2), E(G->self)->origin);
		// self.ad_attachment2.angles = self.angles;
		t1 = QCPP_ADDRESS(E(G->self)->ad_attachment2, fld::angles, 533179);
		QCPP_STOREPV3(t1, E(G->self)->angles);
		// if (self.spawnflags & ad_MISCBOOK_PLINTH2) self.origin = self.origin + '0 0 4';
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QSETV3(G->self, fld::origin, 533187, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 4.0f));
		}
		// if (self.ad_randomskin > 1)
	}
	if (E(G->self)->ad_randomskin > 1.0f)
	{
		// self.ad_exactskin = rint(random()*(self.ad_randomskin-1));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * (E(G->self)->ad_randomskin + -1.0f));
		QSETF(G->self, fld::ad_exactskin, 533197, F(OFS_RETURN));
	}
	// if (self.ad_exactskin < 1) self.ad_exactskin = 0;
	if (E(G->self)->ad_exactskin < 1.0f)
	{
		QSETF(G->self, fld::ad_exactskin, 533202, 0.0f);
	}
	// if (self.ad_exactskin >= 6) self.style = ad_MISCBOOK_RED;
	if (E(G->self)->ad_exactskin >= 6.0f)
	{
		QSETF(G->self, fld::style, 533207, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// else if (self.ad_exactskin >= 4) self.style = ad_MISCBOOK_BLUE;
	}
	else if (E(G->self)->ad_exactskin >= 4.0f)
	{
		QSETF(G->self, fld::style, 533213, G->VR_ATT_DAGGER_);
		// else self.style = ad_MISCBOOK_GREEN;
	}
	else
	{
		QSETF(G->self, fld::style, 533216, G->TRUE_);
		// if (ad_CheckZeroVector(self.v_angle)) self.v_angle = '30 60 0';
	}
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->v_angle) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::v_angle, 533222, glm::vec3(30.0f, 60.0f, 0.0f));
	}
	// if (self.angles_y == 0) self.angles_y = 360;
	if (E(G->self)->angles.y == 0.0f)
	{
		QSETF(G->self, fld::angles_y, 533227, 360.0f);
	}
	// if (self.spawnflags & ad_MISCBOOK_STORY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.message = "Waiting for story!";
		QSETI(G->self, fld::message, 533233, QSTR(68547, "Waiting for story!"));
		// self.ad_message2 = "";
		QSETI(G->self, fld::ad_message2, 533235, QSTR(53425, ""));
		// self.ad_message3 = ""; self.ad_message4 = "";
		QSETI(G->self, fld::ad_message3, 533237, QSTR(53425, ""));
		QSETI(G->self, fld::ad_message4, 533239, QSTR(53425, ""));
		// self.cnt = 0;
		QSETF(G->self, fld::cnt, 533241, 0.0f);
		// self.ad_attachment = find(world, targetname, self.ad_target2);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
		QSETI(G->self, fld::ad_attachment, 533247, I(OFS_RETURN));
		// if (!self.ad_attachment || self.ad_attachment.ad_classtype != ad_CT_STORYCONTROL)
		t0 = QI(QCPP_ENOT(E(G->self)->ad_attachment));
		if (!t0)
		{
			t1 = QI(E(E(G->self)->ad_attachment)->ad_classtype != G->VR_TRAILER_CLEAN_RADIUS_);
		}
		if (!(QF(t0) || QF(t1))) goto s533294;
		// dprint("\b[STORYBOOK]\b Missing controller!\n");
		QBUILTIN(qb::dprint, QSTR(68548, "........... Missing controller!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.message == "") self.message = "\b--[ Dark Elder Magic ]--\b\n\n";
	if (QCPP_SEQ(E(G->self)->message, QSTR(53425, "")))
	{
		QSETI(G->self, fld::message, 533269, QSTR(68549, "........................\n\n"));
	}
	// if (self.ad_message2 == "") self.ad_message2 = "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types o
	if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_message2, 533274, QSTR(68550, "Despite the awful might of the Elder\nWorld, you have achieve..."));
	}
	// if (self.ad_message3 != "" && self.ad_message4 != "") self.cnt = 2;
	t0 = QI(QCPP_SNE(E(G->self)->ad_message3, QSTR(53425, "")));
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(G->self)->ad_message4, QSTR(53425, "")));
	}
	if (QF(t0) && QF(t1))
	{
		QSETF(G->self, fld::cnt, 533283, 2.0f);
		// else if (self.ad_message3 != "") self.cnt = 1;
	}
	else if (QI(QCPP_SNE(E(G->self)->ad_message3, QSTR(53425, ""))))
	{
		QSETF(G->self, fld::cnt, 533289, 1.0f);
		// else self.cnt = 0;
	}
	else
	{
		QSETF(G->self, fld::cnt, 533292, 0.0f);
		// if ( !(self.spawnflags & ad_MISCBOOK_NOMODEL) ) {
	}
s533294:
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.ad_part_active = ad_PARTICLE_STYLE_BOOK;
		QSETF(G->self, fld::ad_part_active, 533297, G->MG3_BASE_HEALTH_);
		// if (self.spawnflags & ad_ENT_STARTOFF) self.count = ad_PARTICLE_START_OFF;
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			QSETF(G->self, fld::count, 533303, G->TRUE_);
			// else self.count = ad_PARTICLE_START_ON;
		}
		else
		{
			QSETF(G->self, fld::count, 533306, G->VR_ATT_DAGGER_);
			// if (ad_query_configflag(ad_SVR_PARTICLES) == ad_SVR_PARTICLES) {
		}
		F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
		if (F(OFS_RETURN) == G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
		{
			// if (!(self.spawnflags & ad_MISCBOOK_NOEFFECTS) && self.ad_part_active > 0)
			t0 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_));
			if (t0)
			{
				t1 = QI(E(G->self)->ad_part_active > 0.0f);
			}
			if (QF(t0) && QF(t1))
			{
				// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, self.count);
				I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, E(G->self)->ad_part_active, E(G->self)->count);
				QSETI(G->self, fld::ad_part_emitter, 533325, I(OFS_RETURN));
			}
			// if (self.targetname != "") self.use = ad_entity_state_use;
		}
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 533330, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_info_book_on;
	QSETI(G->self, fld::ad_estate_on, 533332, G->ad_info_book_on);
	// self.ad_estate_off = ad_info_book_off;
	QSETI(G->self, fld::ad_estate_off, 533334, G->ad_info_book_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:533
void ad_misc_textbook ()
{
	QCPP_ENTERF(11354, 8);
	float t1;
	int t0;
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 533346, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 533348, 0.0f);
	// self.ad_classtype = ad_CT_STORYBOOK;
	QSETF(G->self, fld::ad_classtype, 533350, G->ad_CT_STORYBOOK);
	// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '-48 -48 -32';
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::pos1, 533356, glm::vec3(-48.0f, -48.0f, -32.0f));
	}
	// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '48 48 32';
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::pos2, 533362, glm::vec3(48.0f, 48.0f, 32.0f));
	}
	// self.takedamage = ad_DAMAGE_NO; // No damage from anything
	QSETF(G->self, fld::takedamage, 533364, 0.0f);
	// if (self.spawnflags & ad_MISCBOOK_NOMODEL) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.mdl = "";
		QSETI(G->self, fld::mdl, 533370, QSTR(53425, ""));
		// self.state = ad_MISCBOOK_STAYOPEN; // no book animation
		QSETF(G->self, fld::state, 533372, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// self.ad_pain_finished = ad_TRUE;  // No read delay
		QSETF(G->self, fld::ad_pain_finished, 533374, G->TRUE_);
		// else {
		// self.state = ad_MISCBOOK_CLOSED; // Current state
	}
	else
	{
		QSETF(G->self, fld::state, 533377, G->TRUE_);
		// self.ad_pain_finished = ad_FALSE;  // Book not read yet
		QSETF(G->self, fld::ad_pain_finished, 533379, 0.0f);
		// self.mdl = "progs/misc_textbook.mdl";
		QSETI(G->self, fld::mdl, 533381, QSTR(68557, "progs/misc_textbook.mdl"));
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
		// self.noise1 = "";
		QSETI(G->self, fld::noise1, 533385, QSTR(53425, ""));
		// if (self.spawnflags & ad_MISCBOOK_PLINTH1) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.noise1 = "progs/misc_plinth1.mdl";
			QSETI(G->self, fld::noise1, 533391, QSTR(68558, "progs/misc_plinth1.mdl"));
			// precache_model(self.noise1);
			QBUILTIN(qb::precache_model, QF(E(G->self)->noise1));
			// else if (self.spawnflags & ad_MISCBOOK_PLINTH2) {
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.noise1 = "progs/misc_plinth2.mdl";
			QSETI(G->self, fld::noise1, 533400, QSTR(68559, "progs/misc_plinth2.mdl"));
			// precache_model(self.noise1);
			QBUILTIN(qb::precache_model, QF(E(G->self)->noise1));
		}
		// self.nextthink = time + 0.1 + random()*0.4;
	}
	t0 = QI(G->time + 0.100000001f);
	t1 = qbi::random() * 0.400000006f;
	t0 = QI(QF(t0) + t1);
	QSETF(G->self, fld::nextthink, 533408, QF(t0));
	// self.think = ad_info_book_setup;
	QSETI(G->self, fld::think, 533410, G->ad_info_book_setup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:597
void ad_info_bookcont_setup ()
{
	QCPP_ENTERF(11355, 4);
	int ad_storychap, ad_prevchap;
	// ad_storychap = find(world, targetname, self.target);
	ad_storychap = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// if (!ad_storychap) {
	if (!ad_storychap)
	{
		// dprint("\b[STORYCTRL]\b Missing start chapter!\n");
		QBUILTIN(qb::dprint, QSTR(68560, "........... Missing start chapter!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_storychap.ad_classtype != ad_CT_STORYCHAPTER) {
	if (E(ad_storychap)->ad_classtype != G->ad_CG_DCAPTAIN)
	{
		// dprint("\b[STORYCTRL]\b First chapter wrong entity!\n");
		QBUILTIN(qb::dprint, QSTR(68561, "........... First chapter wrong entity!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_prevchap = self; // Start controller at chapter 1
	ad_prevchap = G->self;
	// self.count = 0;  // Total chapters in story
	QSETF(G->self, fld::count, 533435, 0.0f);
	// self.height = 1; // Current chapter in story
	QSETF(G->self, fld::height, 533437, 1.0f);
	// while (ad_storychap) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_storychap) break;
		// ad_spawn_marker(ad_storychap.origin, ad_SPNMARK_BLUE);
		qc::ad_spawn_marker(E(ad_storychap)->origin, G->TRUE_);
		// ad_prevchap.ad_oldenemy = ad_storychap;
		QSETI(ad_prevchap, fld::ad_oldenemy, 533443, ad_storychap);
		// ad_prevchap = ad_storychap;
		ad_prevchap = ad_storychap;
		// self.count = self.count + 1;
		QSETF(G->self, fld::count, 533448, E(G->self)->count + 1.0f);
		// if (ad_prevchap.target == "") ad_storychap = world;
		if (QCPP_SEQ(E(ad_prevchap)->target, QSTR(53425, "")))
		{
			ad_storychap = G->world;
			// else ad_storychap = find(world, targetname, ad_prevchap.target);
			continue;
		}
		ad_storychap = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(ad_prevchap)->target));
	}
	// }
	// ad_prevchap.ad_oldenemy = ad_prevchap;
	QSETI(ad_prevchap, fld::ad_oldenemy, 533461, ad_prevchap);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 533463, G->TRUE_);
	// ad_spawn_marker(self.origin, ad_SPNMARK_GREEN);
	qc::ad_spawn_marker(E(G->self)->origin, G->VR_ATT_DAGGER_);
	// dprint("\b[STORYCTRL]\b Chapters found (");
	QBUILTIN(qb::dprint, QSTR(68562, "........... Chapters found ("));
	// dprint(ftos(self.count));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->count));
	// dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:649
void ad_misc_textstoryctrl ()
{
	QCPP_ENTERF(11356, 11);
	int t0;
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 533477, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 533479, 0.0f);
	// self.ad_classtype = ad_CT_STORYCONTROL;
	QSETF(G->self, fld::ad_classtype, 533481, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 533483, G->VR_ATT_DAGGER_);
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[STORYCTRL]\b Missing story start!\n");
		QBUILTIN(qb::dprint, QSTR(68563, "........... Missing story start!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 1 + random();
	t0 = QI(G->time + 1.0f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 533497, QF(t0));
	// self.think = ad_info_bookcont_setup;
	QSETI(G->self, fld::think, 533499, G->ad_info_bookcont_setup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_textbook.qc:669
void ad_misc_textstory ()
{
	QCPP_ENTERF(11357, 7);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 533502, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 533504, 0.0f);
	// self.ad_classtype = ad_CT_STORYCHAPTER;
	QSETF(G->self, fld::ad_classtype, 533506, G->ad_CG_DCAPTAIN);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_book_idleb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb1 ();
	QCPP_DONEG();
}
void ad_book_idleb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb2 ();
	QCPP_DONEG();
}
void ad_book_idleb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb3 ();
	QCPP_DONEG();
}
void ad_book_idleb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb4 ();
	QCPP_DONEG();
}
void ad_book_idleb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb5 ();
	QCPP_DONEG();
}
void ad_book_idleb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb6 ();
	QCPP_DONEG();
}
void ad_book_idleb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb7 ();
	QCPP_DONEG();
}
void ad_book_idleb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb8 ();
	QCPP_DONEG();
}
void ad_book_idleb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb9 ();
	QCPP_DONEG();
}
void ad_book_idleb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb10 ();
	QCPP_DONEG();
}
void ad_book_idleb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb11 ();
	QCPP_DONEG();
}
void ad_book_idleb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb12 ();
	QCPP_DONEG();
}
void ad_book_idleb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb13 ();
	QCPP_DONEG();
}
void ad_book_idleb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb14 ();
	QCPP_DONEG();
}
void ad_book_idleb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb15 ();
	QCPP_DONEG();
}
void ad_book_idleb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb16 ();
	QCPP_DONEG();
}
void ad_book_idleb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb17 ();
	QCPP_DONEG();
}
void ad_book_idleb18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb18 ();
	QCPP_DONEG();
}
void ad_book_idleb19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb19 ();
	QCPP_DONEG();
}
void ad_book_idleb20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idleb20 ();
	QCPP_DONEG();
}
void ad_book_idlec1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec1 ();
	QCPP_DONEG();
}
void ad_book_idlec2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec2 ();
	QCPP_DONEG();
}
void ad_book_idlec3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec3 ();
	QCPP_DONEG();
}
void ad_book_idlec4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec4 ();
	QCPP_DONEG();
}
void ad_book_idlec5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec5 ();
	QCPP_DONEG();
}
void ad_book_idlec6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec6 ();
	QCPP_DONEG();
}
void ad_book_idlec7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec7 ();
	QCPP_DONEG();
}
void ad_book_idlec8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec8 ();
	QCPP_DONEG();
}
void ad_book_idlec9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec9 ();
	QCPP_DONEG();
}
void ad_book_idlec10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec10 ();
	QCPP_DONEG();
}
void ad_book_idlec11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec11 ();
	QCPP_DONEG();
}
void ad_book_idlec12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec12 ();
	QCPP_DONEG();
}
void ad_book_idlec13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec13 ();
	QCPP_DONEG();
}
void ad_book_idlec14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec14 ();
	QCPP_DONEG();
}
void ad_book_idlec15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec15 ();
	QCPP_DONEG();
}
void ad_book_idlec16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec16 ();
	QCPP_DONEG();
}
void ad_book_idlec17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec17 ();
	QCPP_DONEG();
}
void ad_book_idlec18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec18 ();
	QCPP_DONEG();
}
void ad_book_idlec19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec19 ();
	QCPP_DONEG();
}
void ad_book_idlec20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_idlec20 ();
	QCPP_DONEG();
}
void ad_book_closed1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed1 ();
	QCPP_DONEG();
}
void ad_book_closed2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed2 ();
	QCPP_DONEG();
}
void ad_book_closed3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed3 ();
	QCPP_DONEG();
}
void ad_book_closed4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed4 ();
	QCPP_DONEG();
}
void ad_book_closed5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed5 ();
	QCPP_DONEG();
}
void ad_book_closed6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed6 ();
	QCPP_DONEG();
}
void ad_book_closed7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed7 ();
	QCPP_DONEG();
}
void ad_book_closed8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed8 ();
	QCPP_DONEG();
}
void ad_book_closed9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed9 ();
	QCPP_DONEG();
}
void ad_book_closed10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closed10 ();
	QCPP_DONEG();
}
void ad_book_closing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing1 ();
	QCPP_DONEG();
}
void ad_book_closing2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing2 ();
	QCPP_DONEG();
}
void ad_book_closing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing3 ();
	QCPP_DONEG();
}
void ad_book_closing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing4 ();
	QCPP_DONEG();
}
void ad_book_closing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing5 ();
	QCPP_DONEG();
}
void ad_book_closing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing6 ();
	QCPP_DONEG();
}
void ad_book_closing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing7 ();
	QCPP_DONEG();
}
void ad_book_closing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing8 ();
	QCPP_DONEG();
}
void ad_book_closing9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing9 ();
	QCPP_DONEG();
}
void ad_book_closing10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_closing10 ();
	QCPP_DONEG();
}
void ad_book_stayopen1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen1 ();
	QCPP_DONEG();
}
void ad_book_stayopen2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen2 ();
	QCPP_DONEG();
}
void ad_book_stayopen3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen3 ();
	QCPP_DONEG();
}
void ad_book_stayopen4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen4 ();
	QCPP_DONEG();
}
void ad_book_stayopen5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen5 ();
	QCPP_DONEG();
}
void ad_book_stayopen6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen6 ();
	QCPP_DONEG();
}
void ad_book_stayopen7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen7 ();
	QCPP_DONEG();
}
void ad_book_stayopen8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen8 ();
	QCPP_DONEG();
}
void ad_book_stayopen9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen9 ();
	QCPP_DONEG();
}
void ad_book_stayopen10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_stayopen10 ();
	QCPP_DONEG();
}
void ad_book_finish ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_finish ();
	QCPP_DONEG();
}
void ad_book_open1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open1 ();
	QCPP_DONEG();
}
void ad_book_open2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open2 ();
	QCPP_DONEG();
}
void ad_book_open3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open3 ();
	QCPP_DONEG();
}
void ad_book_open4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open4 ();
	QCPP_DONEG();
}
void ad_book_open5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open5 ();
	QCPP_DONEG();
}
void ad_book_open6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open6 ();
	QCPP_DONEG();
}
void ad_book_open7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open7 ();
	QCPP_DONEG();
}
void ad_book_open8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open8 ();
	QCPP_DONEG();
}
void ad_book_open9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open9 ();
	QCPP_DONEG();
}
void ad_book_open10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_open10 ();
	QCPP_DONEG();
}
void ad_book_opening1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening1 ();
	QCPP_DONEG();
}
void ad_book_opening2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening2 ();
	QCPP_DONEG();
}
void ad_book_opening3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening3 ();
	QCPP_DONEG();
}
void ad_book_opening4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening4 ();
	QCPP_DONEG();
}
void ad_book_opening5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening5 ();
	QCPP_DONEG();
}
void ad_book_opening6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening6 ();
	QCPP_DONEG();
}
void ad_book_opening7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening7 ();
	QCPP_DONEG();
}
void ad_book_opening8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening8 ();
	QCPP_DONEG();
}
void ad_book_opening9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening9 ();
	QCPP_DONEG();
}
void ad_book_opening10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_book_opening10 ();
	QCPP_DONEG();
}
void ad_info_book_fade ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_book_fade ();
	QCPP_DONEG();
}
void ad_info_book_fadesetup ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_book_fadesetup (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_info_book_displaystory ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_book_displaystory ();
	QCPP_DONEG();
}
void ad_info_book_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_book_touch ();
	QCPP_DONEG();
}
void ad_info_book_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_book_on ();
	QCPP_DONEG();
}
void ad_info_book_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_book_off ();
	QCPP_DONEG();
}
void ad_info_book_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_book_setup ();
	QCPP_DONEG();
}
void ad_misc_textbook ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_textbook ();
	QCPP_DONEG();
}
void ad_info_bookcont_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_bookcont_setup ();
	QCPP_DONEG();
}
void ad_misc_textstoryctrl ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_textstoryctrl ();
	QCPP_DONEG();
}
void ad_misc_textstory ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_textstory ();
	QCPP_DONEG();
}
} // namespace qct
