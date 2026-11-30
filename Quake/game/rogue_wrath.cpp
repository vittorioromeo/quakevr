// rogue_wrath.cpp -- the game code of QuakeC's rogue_wrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_wrath.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_wrath.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int WriteVec3 = 273;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int bprint = 21;
constexpr int setorigin = 3;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int wrath_stand1 = 8193;
constexpr int wrath_walk01 = 8194;
constexpr int wrath_walk02 = 8195;
constexpr int wrath_walk03 = 8196;
constexpr int wrath_walk04 = 8197;
constexpr int wrath_walk05 = 8198;
constexpr int wrath_walk06 = 8199;
constexpr int wrath_walk07 = 8200;
constexpr int wrath_walk08 = 8201;
constexpr int wrath_walk09 = 8202;
constexpr int wrath_walk10 = 8203;
constexpr int wrath_walk11 = 8204;
constexpr int wrath_walk12 = 8205;
constexpr int wrath_run01 = 8206;
constexpr int wrath_run02 = 8207;
constexpr int wrath_run03 = 8208;
constexpr int wrath_run04 = 8209;
constexpr int wrath_run05 = 8210;
constexpr int wrath_run06 = 8211;
constexpr int wrath_run07 = 8212;
constexpr int wrath_run08 = 8213;
constexpr int wrath_run09 = 8214;
constexpr int wrath_run10 = 8215;
constexpr int wrath_run11 = 8216;
constexpr int wrath_run12 = 8217;
constexpr int wrath_at_a01 = 8218;
constexpr int wrath_at_a02 = 8219;
constexpr int wrath_at_a03 = 8220;
constexpr int wrath_at_a04 = 8221;
constexpr int wrath_at_a05 = 8222;
constexpr int wrath_at_a06 = 8223;
constexpr int wrath_at_a07 = 8224;
constexpr int wrath_at_a08 = 8225;
constexpr int wrath_at_a09 = 8226;
constexpr int wrath_at_a10 = 8227;
constexpr int wrath_at_a11 = 8228;
constexpr int wrath_at_a12 = 8229;
constexpr int wrath_at_a13 = 8230;
constexpr int wrath_at_a14 = 8231;
constexpr int wrath_at_b01 = 8232;
constexpr int wrath_at_b02 = 8233;
constexpr int wrath_at_b03 = 8234;
constexpr int wrath_at_b04 = 8235;
constexpr int wrath_at_b05 = 8236;
constexpr int wrath_at_b06 = 8237;
constexpr int wrath_at_b07 = 8238;
constexpr int wrath_at_b08 = 8239;
constexpr int wrath_at_b09 = 8240;
constexpr int wrath_at_b10 = 8241;
constexpr int wrath_at_b11 = 8242;
constexpr int wrath_at_b12 = 8243;
constexpr int wrath_at_b13 = 8244;
constexpr int wrath_at_c01 = 8245;
constexpr int wrath_at_c02 = 8246;
constexpr int wrath_at_c03 = 8247;
constexpr int wrath_at_c04 = 8248;
constexpr int wrath_at_c05 = 8249;
constexpr int wrath_at_c06 = 8250;
constexpr int wrath_at_c07 = 8251;
constexpr int wrath_at_c08 = 8252;
constexpr int wrath_at_c09 = 8253;
constexpr int wrath_at_c10 = 8254;
constexpr int wrath_at_c11 = 8255;
constexpr int wrath_at_c12 = 8256;
constexpr int wrath_at_c13 = 8257;
constexpr int wrath_at_c14 = 8258;
constexpr int wrath_at_c15 = 8259;
constexpr int wrath_attack = 8260;
constexpr int wrath_pn_a01 = 8261;
constexpr int wrath_pn_a02 = 8262;
constexpr int wrath_pn_a03 = 8263;
constexpr int wrath_pn_a04 = 8264;
constexpr int wrath_pn_a05 = 8265;
constexpr int wrath_pn_a06 = 8266;
constexpr int wrath_pn_b01 = 8267;
constexpr int wrath_pn_b02 = 8268;
constexpr int wrath_pn_b03 = 8269;
constexpr int wrath_pn_b04 = 8270;
constexpr int wrath_pn_b05 = 8271;
constexpr int wrath_pn_b06 = 8272;
constexpr int wrath_pn_b07 = 8273;
constexpr int wrath_pn_b08 = 8274;
constexpr int wrath_pn_b09 = 8275;
constexpr int wrath_pn_b10 = 8276;
constexpr int wrath_pn_b11 = 8277;
constexpr int wrath_pain = 8278;
constexpr int wrath_die02 = 8279;
constexpr int wrath_die03 = 8280;
constexpr int wrath_die04 = 8281;
constexpr int wrath_die05 = 8282;
constexpr int wrath_die07 = 8283;
constexpr int wrath_die09 = 8284;
constexpr int wrath_die11 = 8285;
constexpr int wrath_die13 = 8286;
constexpr int wrath_die15 = 8287;
constexpr int monster_wrath = 8288;
constexpr int WrathMissile = 8289;
constexpr int WrathHome = 8290;
constexpr int WrathMissileTouch = 8291;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_wrath.qc:29
void wrath_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_stand1, 2);
	// void()    wrath_stand1 =[    $wrthwk01,    wrath_stand1 ] { ai_stand();};
	QCPP_STATE(1.0f, G->wrath_stand1);
	QCPP_CALL(393915, 0, qct::ai_stand);
}

// rogue_wrath.qc:31
void wrath_walk01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk01, 3);
	// void()    wrath_walk01 =[    $wrthwk01,    wrath_walk02 ] { ai_walk(8); };
	QCPP_STATE(1.0f, G->wrath_walk02);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393919, 1, qct::ai_walk);
}

// rogue_wrath.qc:32
void wrath_walk02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk02, 3);
	// void()    wrath_walk02 =[    $wrthwk02,    wrath_walk03 ] { ai_walk(8); };
	QCPP_STATE(2.0f, G->wrath_walk03);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393923, 1, qct::ai_walk);
}

// rogue_wrath.qc:33
void wrath_walk03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk03, 3);
	// void()    wrath_walk03 =[    $wrthwk03,    wrath_walk04 ] { ai_walk(8); };
	QCPP_STATE(3.0f, G->wrath_walk04);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393927, 1, qct::ai_walk);
}

// rogue_wrath.qc:34
void wrath_walk04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk04, 3);
	// void()    wrath_walk04 =[    $wrthwk04,    wrath_walk05 ] { ai_walk(8); };
	QCPP_STATE(4.0f, G->wrath_walk05);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393931, 1, qct::ai_walk);
}

// rogue_wrath.qc:35
void wrath_walk05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk05, 3);
	// void()    wrath_walk05 =[    $wrthwk05,    wrath_walk06 ] { ai_walk(8); };
	QCPP_STATE(5.0f, G->wrath_walk06);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393935, 1, qct::ai_walk);
}

// rogue_wrath.qc:36
void wrath_walk06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk06, 3);
	// void()    wrath_walk06 =[    $wrthwk06,    wrath_walk07 ] { ai_walk(8); };
	QCPP_STATE(6.0f, G->wrath_walk07);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393939, 1, qct::ai_walk);
}

// rogue_wrath.qc:37
void wrath_walk07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk07, 3);
	// void()    wrath_walk07 =[    $wrthwk07,    wrath_walk08 ] { ai_walk(8); };
	QCPP_STATE(7.0f, G->wrath_walk08);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393943, 1, qct::ai_walk);
}

// rogue_wrath.qc:38
void wrath_walk08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk08, 3);
	// void()    wrath_walk08 =[    $wrthwk08,    wrath_walk09 ] { ai_walk(8); };
	QCPP_STATE(8.0f, G->wrath_walk09);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393947, 1, qct::ai_walk);
}

// rogue_wrath.qc:39
void wrath_walk09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk09, 3);
	// void()    wrath_walk09 =[    $wrthwk09,    wrath_walk10 ] { ai_walk(8); };
	QCPP_STATE(9.0f, G->wrath_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393951, 1, qct::ai_walk);
}

// rogue_wrath.qc:40
void wrath_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk10, 3);
	// void()    wrath_walk10 =[    $wrthwk10,    wrath_walk11 ] { ai_walk(8); };
	QCPP_STATE(10.0f, G->wrath_walk11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393955, 1, qct::ai_walk);
}

// rogue_wrath.qc:41
void wrath_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk11, 3);
	// void()    wrath_walk11 =[    $wrthwk11,    wrath_walk12 ] { ai_walk(8); };
	QCPP_STATE(11.0f, G->wrath_walk12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393959, 1, qct::ai_walk);
}

// rogue_wrath.qc:42
void wrath_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk12, 3);
	// void()    wrath_walk12 =[    $wrthwk12,    wrath_walk01 ] { ai_walk(8); };
	QCPP_STATE(12.0f, G->wrath_walk01);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(393963, 1, qct::ai_walk);
}

// rogue_wrath.qc:44
void wrath_run01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run01, 3);
	// void()    wrath_run01    =[    $wrthwk01,    wrath_run02 ] { ai_run(12); };
	QCPP_STATE(1.0f, G->wrath_run02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(393967, 1, qct::ai_run);
}

// rogue_wrath.qc:45
void wrath_run02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run02, 3);
	// void()    wrath_run02    =[    $wrthwk02,    wrath_run03 ] { ai_run(12); };
	QCPP_STATE(2.0f, G->wrath_run03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(393971, 1, qct::ai_run);
}

// rogue_wrath.qc:46
void wrath_run03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run03, 3);
	// void()    wrath_run03    =[    $wrthwk03,    wrath_run04 ] { ai_run(12); };
	QCPP_STATE(3.0f, G->wrath_run04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(393975, 1, qct::ai_run);
}

// rogue_wrath.qc:47
void wrath_run04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run04, 3);
	// void()    wrath_run04    =[    $wrthwk04,    wrath_run05 ] { ai_run(12); };
	QCPP_STATE(4.0f, G->wrath_run05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(393979, 1, qct::ai_run);
}

// rogue_wrath.qc:48
void wrath_run05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run05, 3);
	// void()    wrath_run05    =[    $wrthwk05,    wrath_run06 ] { ai_run(12); };
	QCPP_STATE(5.0f, G->wrath_run06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(393983, 1, qct::ai_run);
}

// rogue_wrath.qc:49
void wrath_run06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run06, 3);
	// void()    wrath_run06    =[    $wrthwk06,    wrath_run07 ] { ai_run(12); };
	QCPP_STATE(6.0f, G->wrath_run07);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(393987, 1, qct::ai_run);
}

// rogue_wrath.qc:50
void wrath_run07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run07, 3);
	// void()    wrath_run07    =[    $wrthwk07,    wrath_run08 ] { ai_run(12); };
	QCPP_STATE(7.0f, G->wrath_run08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(393991, 1, qct::ai_run);
}

// rogue_wrath.qc:51
void wrath_run08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run08, 3);
	// void()    wrath_run08    =[    $wrthwk08,    wrath_run09 ] { ai_run(12); };
	QCPP_STATE(8.0f, G->wrath_run09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(393995, 1, qct::ai_run);
}

// rogue_wrath.qc:52
void wrath_run09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run09, 3);
	// void()    wrath_run09    =[    $wrthwk09,    wrath_run10 ] { ai_run(12); };
	QCPP_STATE(9.0f, G->wrath_run10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(393999, 1, qct::ai_run);
}

// rogue_wrath.qc:53
void wrath_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run10, 3);
	// void()    wrath_run10 =[    $wrthwk10,    wrath_run11 ] { ai_run(12); };
	QCPP_STATE(10.0f, G->wrath_run11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394003, 1, qct::ai_run);
}

// rogue_wrath.qc:54
void wrath_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run11, 3);
	// void()    wrath_run11 =[    $wrthwk11,    wrath_run12 ] { ai_run(12); };
	QCPP_STATE(11.0f, G->wrath_run12);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394007, 1, qct::ai_run);
}

// rogue_wrath.qc:55
void wrath_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run12, 3);
	// void()    wrath_run12 =[    $wrthwk12,    wrath_run01 ] { ai_run(12); };
	QCPP_STATE(12.0f, G->wrath_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394011, 1, qct::ai_run);
}

// rogue_wrath.qc:57
void wrath_at_a01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a01, 3);
	// void()    wrath_at_a01 =[    $wrthaa01,    wrath_at_a02 ] {ai_charge(12);};
	QCPP_STATE(13.0f, G->wrath_at_a02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394015, 1, qct::ai_charge);
}

// rogue_wrath.qc:58
void wrath_at_a02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a02, 3);
	// void()    wrath_at_a02 =[    $wrthaa02,    wrath_at_a03 ] {ai_charge(12);};
	QCPP_STATE(14.0f, G->wrath_at_a03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394019, 1, qct::ai_charge);
}

// rogue_wrath.qc:59
void wrath_at_a03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a03, 3);
	// void()    wrath_at_a03 =[    $wrthaa03,    wrath_at_a04 ] {ai_charge(12);};
	QCPP_STATE(15.0f, G->wrath_at_a04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394023, 1, qct::ai_charge);
}

// rogue_wrath.qc:60
void wrath_at_a04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a04, 3);
	// void()    wrath_at_a04 =[    $wrthaa04,    wrath_at_a05 ] {ai_charge(12);};
	QCPP_STATE(16.0f, G->wrath_at_a05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394027, 1, qct::ai_charge);
}

// rogue_wrath.qc:61
void wrath_at_a05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a05, 3);
	// void()    wrath_at_a05 =[    $wrthaa05,    wrath_at_a06 ] {ai_charge(12);};
	QCPP_STATE(17.0f, G->wrath_at_a06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394031, 1, qct::ai_charge);
}

// rogue_wrath.qc:62
void wrath_at_a06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a06, 3);
	// void()    wrath_at_a06 =[    $wrthaa06,    wrath_at_a07 ] {ai_charge(12);};
	QCPP_STATE(18.0f, G->wrath_at_a07);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394035, 1, qct::ai_charge);
}

// rogue_wrath.qc:63
void wrath_at_a07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a07, 3);
	// void()    wrath_at_a07 =[    $wrthaa07,    wrath_at_a08 ] {ai_charge(12);};
	QCPP_STATE(19.0f, G->wrath_at_a08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394039, 1, qct::ai_charge);
}

// rogue_wrath.qc:64
void wrath_at_a08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a08, 3);
	// void()    wrath_at_a08 =[    $wrthaa08,    wrath_at_a09 ] {ai_charge(12);};
	QCPP_STATE(20.0f, G->wrath_at_a09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394043, 1, qct::ai_charge);
}

// rogue_wrath.qc:65
void wrath_at_a09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a09, 3);
	// void()    wrath_at_a09 =[    $wrthaa09,    wrath_at_a10 ] {ai_charge(12);};
	QCPP_STATE(21.0f, G->wrath_at_a10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394047, 1, qct::ai_charge);
}

// rogue_wrath.qc:66
void wrath_at_a10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a10, 3);
	// void()    wrath_at_a10 =[    $wrthaa10,    wrath_at_a11 ] {ai_charge(12);};
	QCPP_STATE(22.0f, G->wrath_at_a11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394051, 1, qct::ai_charge);
}

// rogue_wrath.qc:67
void wrath_at_a11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a11, 3);
	// void()    wrath_at_a11 =[    $wrthaa11,    wrath_at_a12 ] {WrathMissile(1);};
	QCPP_STATE(23.0f, G->wrath_at_a12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(394055, 1, qct::WrathMissile);
}

// rogue_wrath.qc:68
void wrath_at_a12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a12, 3);
	// void()    wrath_at_a12 =[    $wrthaa12,    wrath_at_a13 ] {ai_charge(12);};
	QCPP_STATE(24.0f, G->wrath_at_a13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394059, 1, qct::ai_charge);
}

// rogue_wrath.qc:69
void wrath_at_a13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a13, 3);
	// void()    wrath_at_a13 =[    $wrthaa13,    wrath_at_a14 ] {ai_charge(12);};
	QCPP_STATE(25.0f, G->wrath_at_a14);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394063, 1, qct::ai_charge);
}

// rogue_wrath.qc:70
void wrath_at_a14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a14, 3);
	// void()    wrath_at_a14 =[    $wrthaa14,    wrath_run01 ] {ai_charge(12);};
	QCPP_STATE(26.0f, G->wrath_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394067, 1, qct::ai_charge);
}

// rogue_wrath.qc:72
void wrath_at_b01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b01, 3);
	// void()    wrath_at_b01 =[    $wrthab01,    wrath_at_b02 ] {ai_charge(12);};
	QCPP_STATE(27.0f, G->wrath_at_b02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394071, 1, qct::ai_charge);
}

// rogue_wrath.qc:73
void wrath_at_b02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b02, 3);
	// void()    wrath_at_b02 =[    $wrthab02,    wrath_at_b03 ] {ai_charge(12);};
	QCPP_STATE(28.0f, G->wrath_at_b03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394075, 1, qct::ai_charge);
}

// rogue_wrath.qc:74
void wrath_at_b03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b03, 3);
	// void()    wrath_at_b03 =[    $wrthab03,    wrath_at_b04 ] {ai_charge(12);};
	QCPP_STATE(29.0f, G->wrath_at_b04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394079, 1, qct::ai_charge);
}

// rogue_wrath.qc:75
void wrath_at_b04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b04, 3);
	// void()    wrath_at_b04 =[    $wrthab04,    wrath_at_b05 ] {ai_charge(12);};
	QCPP_STATE(30.0f, G->wrath_at_b05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394083, 1, qct::ai_charge);
}

// rogue_wrath.qc:76
void wrath_at_b05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b05, 3);
	// void()    wrath_at_b05 =[    $wrthab05,    wrath_at_b06 ] {ai_charge(12);};
	QCPP_STATE(31.0f, G->wrath_at_b06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394087, 1, qct::ai_charge);
}

// rogue_wrath.qc:77
void wrath_at_b06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b06, 3);
	// void()    wrath_at_b06 =[    $wrthab06,    wrath_at_b07 ] {WrathMissile(2);};
	QCPP_STATE(32.0f, G->wrath_at_b07);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(394091, 1, qct::WrathMissile);
}

// rogue_wrath.qc:78
void wrath_at_b07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b07, 3);
	// void()    wrath_at_b07 =[    $wrthab07,    wrath_at_b08 ] {ai_charge(12);};
	QCPP_STATE(33.0f, G->wrath_at_b08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394095, 1, qct::ai_charge);
}

// rogue_wrath.qc:79
void wrath_at_b08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b08, 3);
	// void()    wrath_at_b08 =[    $wrthab08,    wrath_at_b09 ] {ai_charge(12);};
	QCPP_STATE(34.0f, G->wrath_at_b09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394099, 1, qct::ai_charge);
}

// rogue_wrath.qc:80
void wrath_at_b09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b09, 3);
	// void()    wrath_at_b09 =[    $wrthab09,    wrath_at_b10 ] {ai_charge(12);};
	QCPP_STATE(35.0f, G->wrath_at_b10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394103, 1, qct::ai_charge);
}

// rogue_wrath.qc:81
void wrath_at_b10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b10, 3);
	// void()    wrath_at_b10 =[    $wrthab10,    wrath_at_b11 ] {ai_charge(12);};
	QCPP_STATE(36.0f, G->wrath_at_b11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394107, 1, qct::ai_charge);
}

// rogue_wrath.qc:82
void wrath_at_b11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b11, 3);
	// void()    wrath_at_b11 =[    $wrthab11,    wrath_at_b12 ] {ai_charge(12);};
	QCPP_STATE(37.0f, G->wrath_at_b12);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394111, 1, qct::ai_charge);
}

// rogue_wrath.qc:83
void wrath_at_b12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b12, 3);
	// void()    wrath_at_b12 =[    $wrthab12,    wrath_at_b13 ] {ai_charge(12);};
	QCPP_STATE(38.0f, G->wrath_at_b13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394115, 1, qct::ai_charge);
}

// rogue_wrath.qc:84
void wrath_at_b13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b13, 3);
	// void()    wrath_at_b13 =[    $wrthab13,    wrath_run01 ] {ai_charge(12);};
	QCPP_STATE(39.0f, G->wrath_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394119, 1, qct::ai_charge);
}

// rogue_wrath.qc:86
void wrath_at_c01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c01, 3);
	// void()    wrath_at_c01 =[    $wrthac01,    wrath_at_c02 ] {ai_charge(12);};
	QCPP_STATE(40.0f, G->wrath_at_c02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394123, 1, qct::ai_charge);
}

// rogue_wrath.qc:87
void wrath_at_c02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c02, 3);
	// void()    wrath_at_c02 =[    $wrthac02,    wrath_at_c03 ] {ai_charge(12);};
	QCPP_STATE(41.0f, G->wrath_at_c03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394127, 1, qct::ai_charge);
}

// rogue_wrath.qc:88
void wrath_at_c03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c03, 3);
	// void()    wrath_at_c03 =[    $wrthac03,    wrath_at_c04 ] {ai_charge(12);};
	QCPP_STATE(42.0f, G->wrath_at_c04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394131, 1, qct::ai_charge);
}

// rogue_wrath.qc:89
void wrath_at_c04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c04, 3);
	// void()    wrath_at_c04 =[    $wrthac04,    wrath_at_c05 ] {ai_charge(12);};
	QCPP_STATE(43.0f, G->wrath_at_c05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394135, 1, qct::ai_charge);
}

// rogue_wrath.qc:90
void wrath_at_c05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c05, 3);
	// void()    wrath_at_c05 =[    $wrthac05,    wrath_at_c06 ] {ai_charge(12);};
	QCPP_STATE(44.0f, G->wrath_at_c06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394139, 1, qct::ai_charge);
}

// rogue_wrath.qc:91
void wrath_at_c06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c06, 3);
	// void()    wrath_at_c06 =[    $wrthac06,    wrath_at_c07 ] {ai_charge(12);};
	QCPP_STATE(45.0f, G->wrath_at_c07);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394143, 1, qct::ai_charge);
}

// rogue_wrath.qc:92
void wrath_at_c07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c07, 3);
	// void()    wrath_at_c07 =[    $wrthac07,    wrath_at_c08 ] {WrathMissile(3);};
	QCPP_STATE(46.0f, G->wrath_at_c08);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(394147, 1, qct::WrathMissile);
}

// rogue_wrath.qc:93
void wrath_at_c08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c08, 3);
	// void()    wrath_at_c08 =[    $wrthac08,    wrath_at_c09 ] {ai_charge(12);};
	QCPP_STATE(47.0f, G->wrath_at_c09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394151, 1, qct::ai_charge);
}

// rogue_wrath.qc:94
void wrath_at_c09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c09, 3);
	// void()    wrath_at_c09 =[    $wrthac09,    wrath_at_c10 ] {ai_charge(12);};
	QCPP_STATE(48.0f, G->wrath_at_c10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394155, 1, qct::ai_charge);
}

// rogue_wrath.qc:95
void wrath_at_c10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c10, 3);
	// void()    wrath_at_c10 =[    $wrthac10,    wrath_at_c11 ] {ai_charge(12);};
	QCPP_STATE(49.0f, G->wrath_at_c11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394159, 1, qct::ai_charge);
}

// rogue_wrath.qc:96
void wrath_at_c11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c11, 3);
	// void()    wrath_at_c11 =[    $wrthac11,    wrath_at_c12 ] {ai_charge(12);};
	QCPP_STATE(50.0f, G->wrath_at_c12);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394163, 1, qct::ai_charge);
}

// rogue_wrath.qc:97
void wrath_at_c12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c12, 3);
	// void()    wrath_at_c12 =[    $wrthac12,    wrath_at_c13 ] {ai_charge(12);};
	QCPP_STATE(51.0f, G->wrath_at_c13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394167, 1, qct::ai_charge);
}

// rogue_wrath.qc:98
void wrath_at_c13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c13, 3);
	// void()    wrath_at_c13 =[    $wrthac13,    wrath_at_c14 ] {ai_charge(12);};
	QCPP_STATE(52.0f, G->wrath_at_c14);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394171, 1, qct::ai_charge);
}

// rogue_wrath.qc:99
void wrath_at_c14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c14, 3);
	// void()    wrath_at_c14 =[    $wrthac14,    wrath_at_c15 ] {ai_charge(12);};
	QCPP_STATE(53.0f, G->wrath_at_c15);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394175, 1, qct::ai_charge);
}

// rogue_wrath.qc:100
void wrath_at_c15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c15, 3);
	// void()    wrath_at_c15 =[    $wrthac15,    wrath_run01 ] {ai_charge(12);};
	QCPP_STATE(54.0f, G->wrath_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(394179, 1, qct::ai_charge);
}

// rogue_wrath.qc:103
void wrath_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_attack, 1);
	float r;
	// r = random();
	r = qbi::random();
	// if(r < 0.25)
	if (r < 0.25f)
	{
		// wrath_at_a01();
		qc::wrath_at_a01();
		// else if(r < 0.65)
	}
	else if (r < 0.649999976f)
	{
		// wrath_at_b01();
		qc::wrath_at_b01();
		// else
		// wrath_at_c01();
	}
	else
	{
		qc::wrath_at_c01();
		// sound(self, CHAN_VOICE, "wrath/watt.wav", 1, ATTN_NORM);
	}
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62667, "wrath/watt.wav"), 1.0f, G->TRUE_);
	// };
}

// rogue_wrath.qc:123
void wrath_pn_a01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a01, 2);
	// void()    wrath_pn_a01    =[    $wrthpa01,    wrath_pn_a02    ] {};
	QCPP_STATE(55.0f, G->wrath_pn_a02);
}

// rogue_wrath.qc:124
void wrath_pn_a02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a02, 2);
	// void()    wrath_pn_a02    =[    $wrthpa02,    wrath_pn_a03    ] {};
	QCPP_STATE(56.0f, G->wrath_pn_a03);
}

// rogue_wrath.qc:125
void wrath_pn_a03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a03, 2);
	// void()    wrath_pn_a03    =[    $wrthpa03,    wrath_pn_a04    ] {};
	QCPP_STATE(57.0f, G->wrath_pn_a04);
}

// rogue_wrath.qc:126
void wrath_pn_a04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a04, 2);
	// void()    wrath_pn_a04    =[    $wrthpa04,    wrath_pn_a05    ] {};
	QCPP_STATE(58.0f, G->wrath_pn_a05);
}

// rogue_wrath.qc:127
void wrath_pn_a05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a05, 2);
	// void()    wrath_pn_a05    =[    $wrthpa05,    wrath_pn_a06    ] {};
	QCPP_STATE(59.0f, G->wrath_pn_a06);
}

// rogue_wrath.qc:128
void wrath_pn_a06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a06, 2);
	// void()    wrath_pn_a06    =[    $wrthpa06,    wrath_run01        ] {};
	QCPP_STATE(60.0f, G->wrath_run01);
}

// rogue_wrath.qc:130
void wrath_pn_b01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b01, 2);
	// void()    wrath_pn_b01    =[    $wrthpb01,    wrath_pn_b02    ] {};
	QCPP_STATE(61.0f, G->wrath_pn_b02);
}

// rogue_wrath.qc:131
void wrath_pn_b02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b02, 2);
	// void()    wrath_pn_b02    =[    $wrthpb02,    wrath_pn_b03    ] {};
	QCPP_STATE(62.0f, G->wrath_pn_b03);
}

// rogue_wrath.qc:132
void wrath_pn_b03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b03, 2);
	// void()    wrath_pn_b03    =[    $wrthpb03,    wrath_pn_b04    ] {};
	QCPP_STATE(63.0f, G->wrath_pn_b04);
}

// rogue_wrath.qc:133
void wrath_pn_b04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b04, 2);
	// void()    wrath_pn_b04    =[    $wrthpb04,    wrath_pn_b05    ] {};
	QCPP_STATE(64.0f, G->wrath_pn_b05);
}

// rogue_wrath.qc:134
void wrath_pn_b05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b05, 2);
	// void()    wrath_pn_b05    =[    $wrthpb05,    wrath_pn_b06    ] {};
	QCPP_STATE(65.0f, G->wrath_pn_b06);
}

// rogue_wrath.qc:135
void wrath_pn_b06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b06, 2);
	// void()    wrath_pn_b06    =[    $wrthpb06,    wrath_pn_b07    ] {};
	QCPP_STATE(66.0f, G->wrath_pn_b07);
}

// rogue_wrath.qc:136
void wrath_pn_b07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b07, 2);
	// void()    wrath_pn_b07    =[    $wrthpb07,    wrath_pn_b08    ] {};
	QCPP_STATE(67.0f, G->wrath_pn_b08);
}

// rogue_wrath.qc:137
void wrath_pn_b08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b08, 2);
	// void()    wrath_pn_b08    =[    $wrthpb08,    wrath_pn_b09    ] {};
	QCPP_STATE(68.0f, G->wrath_pn_b09);
}

// rogue_wrath.qc:138
void wrath_pn_b09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b09, 2);
	// void()    wrath_pn_b09    =[    $wrthpb09,    wrath_pn_b10    ] {};
	QCPP_STATE(69.0f, G->wrath_pn_b10);
}

// rogue_wrath.qc:139
void wrath_pn_b10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b10, 2);
	// void()    wrath_pn_b10    =[    $wrthpb10,    wrath_pn_b11    ] {};
	QCPP_STATE(70.0f, G->wrath_pn_b11);
}

// rogue_wrath.qc:140
void wrath_pn_b11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b11, 2);
	// void()    wrath_pn_b11    =[    $wrthpb11,    wrath_run01        ] {};
	QCPP_STATE(71.0f, G->wrath_run01);
}

// rogue_wrath.qc:144
void wrath_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pain, 3);
	const Ent self = game::self ();
	float r;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// r = random();
	r = qbi::random();
	// if(r > 0.1)
	if (r > 0.100000001f)
	{
		// self.pain_finished = time + 0.5;
		self.set (&qfields::pain_finished, G->time + 0.5f);
		// return;
		return;
	}
	// if(r < 0.07)
	if (r < 0.0700000003f)
	{
		// wrath_pn_a01();
		qc::wrath_pn_a01();
		// else
		// wrath_pn_b01();
	}
	else
	{
		qc::wrath_pn_b01();
		// self.pain_finished = time + 3;
	}
	self.set (&qfields::pain_finished, G->time + 3.0f);
	// sound(self, CHAN_VOICE, "wrath/wpain.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62654, "wrath/wpain.wav"), 1.0f, G->TRUE_);
	// };
}

// rogue_wrath.qc:167
void wrath_die02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die02, 7);
	// void()    wrath_die02 =[ $wrthdt02, wrath_die03 ]
	QCPP_STATE(73.0f, G->wrath_die03);
	// { sound(self, CHAN_VOICE, "wrath/wdthc.wav", 1, ATTN_NORM); };
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(62668, "wrath/wdthc.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(394266, 5, qct::sound);
}

// rogue_wrath.qc:169
void wrath_die03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die03, 2);
	// void()    wrath_die03 =[ $wrthdt03, wrath_die04 ] {};
	QCPP_STATE(74.0f, G->wrath_die04);
}

// rogue_wrath.qc:170
void wrath_die04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die04, 2);
	// void()    wrath_die04 =[ $wrthdt04, wrath_die05 ] {};
	QCPP_STATE(75.0f, G->wrath_die05);
}

// rogue_wrath.qc:171
void wrath_die05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die05, 2);
	// void()    wrath_die05 =[ $wrthdt05, wrath_die07 ] {};
	QCPP_STATE(76.0f, G->wrath_die07);
}

// rogue_wrath.qc:172
void wrath_die07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die07, 2);
	// void()    wrath_die07 =[ $wrthdt07, wrath_die09 ] {};
	QCPP_STATE(78.0f, G->wrath_die09);
}

// rogue_wrath.qc:173
void wrath_die09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die09, 2);
	// void()    wrath_die09 =[ $wrthdt09, wrath_die11 ] {};
	QCPP_STATE(80.0f, G->wrath_die11);
}

// rogue_wrath.qc:174
void wrath_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die11, 2);
	// void()    wrath_die11 =[ $wrthdt11, wrath_die13 ] {};
	QCPP_STATE(82.0f, G->wrath_die13);
}

// rogue_wrath.qc:175
void wrath_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die13, 2);
	// void()    wrath_die13 =[ $wrthdt13, wrath_die15 ] {};
	QCPP_STATE(84.0f, G->wrath_die15);
}

// rogue_wrath.qc:176
void wrath_die15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die15, 4);
	// void()    wrath_die15 =[ $wrthdt15, wrath_die15 ]
	QCPP_STATE(86.0f, G->wrath_die15);
	// ThrowGib("progs/wrthgib1.mdl", self.health);
	qc::ThrowGib(QSTR(62657, "progs/wrthgib1.mdl"), E(G->self)->health);
	// ThrowGib("progs/wrthgib2.mdl", self.health);
	qc::ThrowGib(QSTR(62658, "progs/wrthgib2.mdl"), E(G->self)->health);
	// ThrowGib("progs/wrthgib3.mdl", self.health);
	qc::ThrowGib(QSTR(62659, "progs/wrthgib3.mdl"), E(G->self)->health);
	// T_RadiusDamage(self, self, 80, world);
	qc::T_RadiusDamage(G->self.ofs (), G->self.ofs (), 80.0f, G->world.ofs ());
	// self.origin = self.origin + '0 0 24';
	game::self ().set (&qfields::origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 24.0f));
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte(G->cVR_OffHand, 4.0f);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

/*QUAKED monster_wrath (1 0 0) (-16 -16 -24) (16 16 32) Ambush
*/
// rogue_wrath.qc:197
void monster_wrath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_wrath, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/w_ball.mdl", "progs/wrath.mdl", "progs/wrthgib1.mdl", "progs/wrthgib2.mdl") && VR_Has4("progs/wrthgib3.mdl", "sound/wrat
	t0 = qc::VR_Has4(QSTR(62661, "progs/w_ball.mdl"), QSTR(56454, "progs/wrath.mdl"), QSTR(62657, "progs/wrthgib1.mdl"), QSTR(62658, "progs/wrthgib2.mdl"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62659, "progs/wrthgib3.mdl"), QSTR(62663, "sound/wrath/watt.wav"), QSTR(62664, "sound/wrath/wdthc.wav"), QSTR(62665, "sound/wrath/wpain.wav"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62666, "sound/wrath/wsee.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model("progs/wrath.mdl");
	QBUILTIN(qb::precache_model, QSTR(56454, "progs/wrath.mdl"));
	// precache_model("progs/w_ball.mdl");
	QBUILTIN(qb::precache_model, QSTR(62661, "progs/w_ball.mdl"));
	// precache_model("progs/wrthgib1.mdl");
	QBUILTIN(qb::precache_model, QSTR(62657, "progs/wrthgib1.mdl"));
	// precache_model("progs/wrthgib2.mdl");
	QBUILTIN(qb::precache_model, QSTR(62658, "progs/wrthgib2.mdl"));
	// precache_model("progs/wrthgib3.mdl");
	QBUILTIN(qb::precache_model, QSTR(62659, "progs/wrthgib3.mdl"));
	// precache_sound("wrath/wsee.wav");
	QBUILTIN(qb::precache_sound, QSTR(53645, "wrath/wsee.wav"));
	// precache_sound("wrath/watt.wav");
	QBUILTIN(qb::precache_sound, QSTR(62667, "wrath/watt.wav"));
	// precache_sound("wrath/wpain.wav");
	QBUILTIN(qb::precache_sound, QSTR(62654, "wrath/wpain.wav"));
	// precache_sound("wrath/wdthc.wav");
	QBUILTIN(qb::precache_sound, QSTR(62668, "wrath/wdthc.wav"));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/wrath.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56454, "progs/wrath.mdl"));
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.health = 400;
	self.set (&qfields::health, 400.0f);
	// self.yaw_speed = 35;
	self.set (&qfields::yaw_speed, 35.0f);
	// self.th_stand = wrath_stand1;
	self.set (&qfields::th_stand, G->wrath_stand1);
	// self.th_walk = wrath_walk01;
	self.set (&qfields::th_walk, G->wrath_walk01);
	// self.th_run = wrath_run01;
	self.set (&qfields::th_run, G->wrath_run01);
	// self.th_missile = wrath_attack;
	self.set (&qfields::th_missile, G->wrath_attack);
	// self.th_pain = wrath_pain;
	self.set (&qfields::th_pain, G->wrath_pain);
	// self.th_die = wrath_die02;
	self.set (&qfields::th_die, G->wrath_die02);
	// flymonster_start();
	qc::flymonster_start();
	// };
}

// rogue_wrath.qc:245
void WrathMissile (float AttackNumber)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WrathMissile, 4);
	const Ent self = game::self ();
	float dist, flytime, t0;
	int missile;
	glm::vec3 dir, org, v0;
	// if(!VR_AI_ShotReady(self.origin + self.view_ofs)) { return; }
	t0 = qc::VR_AI_ShotReady(self->origin + self->view_ofs);
	if (!QI(t0))
	{
		return;
	}
	// dir = normalize((VR_AI_Origin(self.enemy) + '0 0 10') - self.origin);
	v0 = qc::VR_AI_Origin(QI(self->enemy.bits ())) + glm::vec3(0.0f, 0.0f, 10.0f);
	dir = qbi::normalize(v0 - self->origin);
	// dist = vlen(VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	dist = qbi::vlen(QV(OFS_RETURN) - self->origin);
	// flytime = dist * 0.002;
	flytime = dist * 0.00200000009f;
	// if(flytime < 0.1)
	if (flytime < 0.100000001f)
	{
		// flytime = 0.1;
		flytime = 0.100000001f;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, G->self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag(missile);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// setmodel(missile, "progs/w_ball.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(62661, "progs/w_ball.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// if(AttackNumber == 1)
	switch (qcpp_case(AttackNumber))
	{
	case 1:
		// org = self.origin + v_forward*20 + v_up*12; // 20 // 44;
		v0 = self->origin + (G->v_forward * 20.0f);
		org = v0 + (G->v_up * 12.0f);
		// else if(AttackNumber == 2)
		break;
	case 2:
		// org = self.origin + v_forward*18 + v_up*10; // 18 // 42;
		v0 = self->origin + (G->v_forward * 18.0f);
		org = v0 + (G->v_up * 10.0f);
		// else if(AttackNumber == 3)
		break;
	case 3:
		// org = self.origin + v_forward*12 + v_up*12 + v_right*20;
		v0 = self->origin + (G->v_forward * 12.0f);
		v0 = v0 + (G->v_up * 12.0f);
		org = v0 + (G->v_right * 20.0f);
		// else
		// ASSERT(AttackNumber == 4);
		break;
	default:
		if (!(AttackNumber == 4.0f))
		{
			QBUILTIN(qb::bprint, QSTR(62808, "Assertion failure!\n'WrathMissile' at 285\nExpression is false..."));
		}
		// org = self.origin + v_forward*20 + v_up*16;
		v0 = self->origin + (G->v_forward * 20.0f);
		org = v0 + (G->v_up * 16.0f);
		// if(!VR_AI_ShotReady(org)) { remove(missile); return; }
		break;
	}
	t0 = qc::VR_AI_ShotReady(org);
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, missile);
		return;
	}
	// setorigin(missile, org);
	QBUILTIN(qb::setorigin, missile, org);
	// missile.velocity = dir * 400;
	Ent (missile).set (&qfields::velocity, dir * 400.0f);
	// missile.avelocity = '300 300 300';
	Ent (missile).set (&qfields::avelocity, glm::vec3(300.0f, 300.0f, 300.0f));
	// missile.enemy = self.enemy;
	Ent (missile).set (&qfields::enemy, self->enemy);
	// missile.touch = WrathMissileTouch;
	Ent (missile).set (&qfields::touch, G->WrathMissileTouch);
	// missile.nextthink = time + 0.1;
	Ent (missile).set (&qfields::nextthink, G->time + 0.100000001f);
	// missile.think = WrathHome;
	Ent (missile).set (&qfields::think, G->WrathHome);
	// self.attack_finished = time + 2;
	self.set (&qfields::attack_finished, G->time + 2.0f);
	// };
}

// rogue_wrath.qc:302
void WrathHome ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WrathHome, 4);
	const Ent self = game::self ();
	float ternary;
	glm::vec3 aim, v0;
	// if(self.enemy.health < 1)
	if (E(self->enemy)->health < 1.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// vector aim = VR_AI_HomePoint(self.enemy.origin);
	aim = qc::VR_AI_HomePoint(E(self->enemy)->origin);
	// if(self.vr_ai_gate > 0)
	if (self->vr_ai_gate > 0.0f)
	{
		// self.velocity = normalize(aim - self.origin) * (skill == 3 ? 550 : 400);
		QSETV(OFS_RETURN, qbi::normalize(aim - self->origin));
		v0 = QV(OFS_RETURN);
		if (G->skill == 3.0f)
		{
			ternary = 550.0f;
		}
		else
		{
			ternary = 400.0f;
		}
		self.set (&qfields::velocity, v0 * ternary);
		// else if(skill == 3)
	}
	else if (G->skill == 3.0f)
	{
		// ai_track(self.enemy, 550);
		qc::ai_track(QI(self->enemy.bits ()), 550.0f);
		// else
		// ai_track(self.enemy, 400);
	}
	else
	{
		qc::ai_track(QI(self->enemy.bits ()), 400.0f);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = WrathHome;
	self.set (&qfields::think, G->WrathHome);
	// };
}

// rogue_wrath.qc:322
void WrathMissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WrathMissileTouch, 3);
	int t1 = I(86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(other == self.owner ||
	t0 = QI(G->other == E(G->self)->owner);
	if (!t0)
	{
		// other.classname == "monster_wrath" ||
		t1 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53644, "monster_wrath")));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// other.classname == "monster_super_wrath")
		t1 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53774, "monster_super_wrath")));
	}
	if (QF(t0) || QF(t1))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;        // don't explode on any wraths
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if(other.classname == "monster_zombie")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53635, "monster_zombie")))
	{
		// T_Damage(other, self, self, 110);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 110.0f);
	}
	// T_RadiusDamage(self, self.owner, 20, world);
	qc::T_RadiusDamage(G->self.ofs (), QI(E(G->self)->owner.bits ()), 20.0f, G->world.ofs ());
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// setmodel(self, "progs/s_explod.spr");
	QBUILTIN(qb::setmodel, G->self, QSTR(57005, "progs/s_explod.spr"));
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// s_explode1();
	qc::s_explode1();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void wrath_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_stand1 ();
	QCPP_DONEG();
}
void wrath_walk01 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk01 ();
	QCPP_DONEG();
}
void wrath_walk02 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk02 ();
	QCPP_DONEG();
}
void wrath_walk03 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk03 ();
	QCPP_DONEG();
}
void wrath_walk04 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk04 ();
	QCPP_DONEG();
}
void wrath_walk05 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk05 ();
	QCPP_DONEG();
}
void wrath_walk06 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk06 ();
	QCPP_DONEG();
}
void wrath_walk07 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk07 ();
	QCPP_DONEG();
}
void wrath_walk08 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk08 ();
	QCPP_DONEG();
}
void wrath_walk09 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk09 ();
	QCPP_DONEG();
}
void wrath_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk10 ();
	QCPP_DONEG();
}
void wrath_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk11 ();
	QCPP_DONEG();
}
void wrath_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_walk12 ();
	QCPP_DONEG();
}
void wrath_run01 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run01 ();
	QCPP_DONEG();
}
void wrath_run02 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run02 ();
	QCPP_DONEG();
}
void wrath_run03 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run03 ();
	QCPP_DONEG();
}
void wrath_run04 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run04 ();
	QCPP_DONEG();
}
void wrath_run05 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run05 ();
	QCPP_DONEG();
}
void wrath_run06 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run06 ();
	QCPP_DONEG();
}
void wrath_run07 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run07 ();
	QCPP_DONEG();
}
void wrath_run08 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run08 ();
	QCPP_DONEG();
}
void wrath_run09 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run09 ();
	QCPP_DONEG();
}
void wrath_run10 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run10 ();
	QCPP_DONEG();
}
void wrath_run11 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run11 ();
	QCPP_DONEG();
}
void wrath_run12 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_run12 ();
	QCPP_DONEG();
}
void wrath_at_a01 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a01 ();
	QCPP_DONEG();
}
void wrath_at_a02 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a02 ();
	QCPP_DONEG();
}
void wrath_at_a03 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a03 ();
	QCPP_DONEG();
}
void wrath_at_a04 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a04 ();
	QCPP_DONEG();
}
void wrath_at_a05 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a05 ();
	QCPP_DONEG();
}
void wrath_at_a06 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a06 ();
	QCPP_DONEG();
}
void wrath_at_a07 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a07 ();
	QCPP_DONEG();
}
void wrath_at_a08 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a08 ();
	QCPP_DONEG();
}
void wrath_at_a09 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a09 ();
	QCPP_DONEG();
}
void wrath_at_a10 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a10 ();
	QCPP_DONEG();
}
void wrath_at_a11 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a11 ();
	QCPP_DONEG();
}
void wrath_at_a12 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a12 ();
	QCPP_DONEG();
}
void wrath_at_a13 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a13 ();
	QCPP_DONEG();
}
void wrath_at_a14 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_a14 ();
	QCPP_DONEG();
}
void wrath_at_b01 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b01 ();
	QCPP_DONEG();
}
void wrath_at_b02 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b02 ();
	QCPP_DONEG();
}
void wrath_at_b03 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b03 ();
	QCPP_DONEG();
}
void wrath_at_b04 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b04 ();
	QCPP_DONEG();
}
void wrath_at_b05 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b05 ();
	QCPP_DONEG();
}
void wrath_at_b06 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b06 ();
	QCPP_DONEG();
}
void wrath_at_b07 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b07 ();
	QCPP_DONEG();
}
void wrath_at_b08 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b08 ();
	QCPP_DONEG();
}
void wrath_at_b09 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b09 ();
	QCPP_DONEG();
}
void wrath_at_b10 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b10 ();
	QCPP_DONEG();
}
void wrath_at_b11 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b11 ();
	QCPP_DONEG();
}
void wrath_at_b12 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b12 ();
	QCPP_DONEG();
}
void wrath_at_b13 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_b13 ();
	QCPP_DONEG();
}
void wrath_at_c01 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c01 ();
	QCPP_DONEG();
}
void wrath_at_c02 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c02 ();
	QCPP_DONEG();
}
void wrath_at_c03 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c03 ();
	QCPP_DONEG();
}
void wrath_at_c04 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c04 ();
	QCPP_DONEG();
}
void wrath_at_c05 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c05 ();
	QCPP_DONEG();
}
void wrath_at_c06 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c06 ();
	QCPP_DONEG();
}
void wrath_at_c07 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c07 ();
	QCPP_DONEG();
}
void wrath_at_c08 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c08 ();
	QCPP_DONEG();
}
void wrath_at_c09 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c09 ();
	QCPP_DONEG();
}
void wrath_at_c10 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c10 ();
	QCPP_DONEG();
}
void wrath_at_c11 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c11 ();
	QCPP_DONEG();
}
void wrath_at_c12 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c12 ();
	QCPP_DONEG();
}
void wrath_at_c13 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c13 ();
	QCPP_DONEG();
}
void wrath_at_c14 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c14 ();
	QCPP_DONEG();
}
void wrath_at_c15 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_at_c15 ();
	QCPP_DONEG();
}
void wrath_attack ()
{
	float *const qg = qcvm->globals;
	qc::wrath_attack ();
	QCPP_DONEG();
}
void wrath_pn_a01 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_a01 ();
	QCPP_DONEG();
}
void wrath_pn_a02 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_a02 ();
	QCPP_DONEG();
}
void wrath_pn_a03 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_a03 ();
	QCPP_DONEG();
}
void wrath_pn_a04 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_a04 ();
	QCPP_DONEG();
}
void wrath_pn_a05 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_a05 ();
	QCPP_DONEG();
}
void wrath_pn_a06 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_a06 ();
	QCPP_DONEG();
}
void wrath_pn_b01 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b01 ();
	QCPP_DONEG();
}
void wrath_pn_b02 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b02 ();
	QCPP_DONEG();
}
void wrath_pn_b03 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b03 ();
	QCPP_DONEG();
}
void wrath_pn_b04 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b04 ();
	QCPP_DONEG();
}
void wrath_pn_b05 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b05 ();
	QCPP_DONEG();
}
void wrath_pn_b06 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b06 ();
	QCPP_DONEG();
}
void wrath_pn_b07 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b07 ();
	QCPP_DONEG();
}
void wrath_pn_b08 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b08 ();
	QCPP_DONEG();
}
void wrath_pn_b09 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b09 ();
	QCPP_DONEG();
}
void wrath_pn_b10 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b10 ();
	QCPP_DONEG();
}
void wrath_pn_b11 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pn_b11 ();
	QCPP_DONEG();
}
void wrath_pain ()
{
	float *const qg = qcvm->globals;
	qc::wrath_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void wrath_die02 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_die02 ();
	QCPP_DONEG();
}
void wrath_die03 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_die03 ();
	QCPP_DONEG();
}
void wrath_die04 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_die04 ();
	QCPP_DONEG();
}
void wrath_die05 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_die05 ();
	QCPP_DONEG();
}
void wrath_die07 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_die07 ();
	QCPP_DONEG();
}
void wrath_die09 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_die09 ();
	QCPP_DONEG();
}
void wrath_die11 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_die11 ();
	QCPP_DONEG();
}
void wrath_die13 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_die13 ();
	QCPP_DONEG();
}
void wrath_die15 ()
{
	float *const qg = qcvm->globals;
	qc::wrath_die15 ();
	QCPP_DONEG();
}
void monster_wrath ()
{
	float *const qg = qcvm->globals;
	qc::monster_wrath ();
	QCPP_DONEG();
}
void WrathMissile ()
{
	float *const qg = qcvm->globals;
	qc::WrathMissile (F(OFS_PARM0));
	QCPP_DONEG();
}
void WrathHome ()
{
	float *const qg = qcvm->globals;
	qc::WrathHome ();
	QCPP_DONEG();
}
void WrathMissileTouch ()
{
	float *const qg = qcvm->globals;
	qc::WrathMissileTouch ();
	QCPP_DONEG();
}
} // namespace qct
