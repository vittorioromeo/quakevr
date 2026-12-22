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
#include "vr_to.h"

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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm assertion_failure_nl_wrathmissile_at_285 {
    62808}; // "Assertion failure!\n'WrathMissile' at 285\nExpression is ..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_super_wrath {53774}; // "monster_super_wrath"
constexpr game::StrImm monster_wrath {53644}; // "monster_wrath"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm progs_w_ball_mdl {62661}; // "progs/w_ball.mdl"
constexpr game::StrImm progs_wrath_mdl {56454}; // "progs/wrath.mdl"
constexpr game::StrImm progs_wrthgib1_mdl {62657}; // "progs/wrthgib1.mdl"
constexpr game::StrImm progs_wrthgib2_mdl {62658}; // "progs/wrthgib2.mdl"
constexpr game::StrImm progs_wrthgib3_mdl {62659}; // "progs/wrthgib3.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_wrath_watt_wav {62663}; // "sound/wrath/watt.wav"
constexpr game::StrImm sound_wrath_wdthc_wav {62664}; // "sound/wrath/wdthc.wav"
constexpr game::StrImm sound_wrath_wpain_wav {62665}; // "sound/wrath/wpain.wav"
constexpr game::StrImm sound_wrath_wsee_wav {62666}; // "sound/wrath/wsee.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
constexpr game::StrImm wrath_watt_wav {62667}; // "wrath/watt.wav"
constexpr game::StrImm wrath_wdthc_wav {62668}; // "wrath/wdthc.wav"
constexpr game::StrImm wrath_wpain_wav {62654}; // "wrath/wpain.wav"
constexpr game::StrImm wrath_wsee_wav {53645}; // "wrath/wsee.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_wrath.qc:29
void wrath_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_stand1);
	// void()    wrath_stand1 =[    $wrthwk01,    wrath_stand1 ] { ai_stand();};
	game::self ().state (1.0f, G->wrath_stand1);
	qc::ai_stand ();
}

// rogue_wrath.qc:31
void wrath_walk01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk01);
	// void()    wrath_walk01 =[    $wrthwk01,    wrath_walk02 ] { ai_walk(8); };
	game::self ().state (1.0f, G->wrath_walk02);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:32
void wrath_walk02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk02);
	// void()    wrath_walk02 =[    $wrthwk02,    wrath_walk03 ] { ai_walk(8); };
	game::self ().state (2.0f, G->wrath_walk03);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:33
void wrath_walk03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk03);
	// void()    wrath_walk03 =[    $wrthwk03,    wrath_walk04 ] { ai_walk(8); };
	game::self ().state (3.0f, G->wrath_walk04);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:34
void wrath_walk04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk04);
	// void()    wrath_walk04 =[    $wrthwk04,    wrath_walk05 ] { ai_walk(8); };
	game::self ().state (4.0f, G->wrath_walk05);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:35
void wrath_walk05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk05);
	// void()    wrath_walk05 =[    $wrthwk05,    wrath_walk06 ] { ai_walk(8); };
	game::self ().state (5.0f, G->wrath_walk06);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:36
void wrath_walk06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk06);
	// void()    wrath_walk06 =[    $wrthwk06,    wrath_walk07 ] { ai_walk(8); };
	game::self ().state (6.0f, G->wrath_walk07);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:37
void wrath_walk07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk07);
	// void()    wrath_walk07 =[    $wrthwk07,    wrath_walk08 ] { ai_walk(8); };
	game::self ().state (7.0f, G->wrath_walk08);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:38
void wrath_walk08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk08);
	// void()    wrath_walk08 =[    $wrthwk08,    wrath_walk09 ] { ai_walk(8); };
	game::self ().state (8.0f, G->wrath_walk09);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:39
void wrath_walk09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk09);
	// void()    wrath_walk09 =[    $wrthwk09,    wrath_walk10 ] { ai_walk(8); };
	game::self ().state (9.0f, G->wrath_walk10);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:40
void wrath_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk10);
	// void()    wrath_walk10 =[    $wrthwk10,    wrath_walk11 ] { ai_walk(8); };
	game::self ().state (10.0f, G->wrath_walk11);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:41
void wrath_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk11);
	// void()    wrath_walk11 =[    $wrthwk11,    wrath_walk12 ] { ai_walk(8); };
	game::self ().state (11.0f, G->wrath_walk12);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:42
void wrath_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_walk12);
	// void()    wrath_walk12 =[    $wrthwk12,    wrath_walk01 ] { ai_walk(8); };
	game::self ().state (12.0f, G->wrath_walk01);
	qc::ai_walk (8.0f);
}

// rogue_wrath.qc:44
void wrath_run01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run01);
	// void()    wrath_run01    =[    $wrthwk01,    wrath_run02 ] { ai_run(12); };
	game::self ().state (1.0f, G->wrath_run02);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:45
void wrath_run02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run02);
	// void()    wrath_run02    =[    $wrthwk02,    wrath_run03 ] { ai_run(12); };
	game::self ().state (2.0f, G->wrath_run03);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:46
void wrath_run03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run03);
	// void()    wrath_run03    =[    $wrthwk03,    wrath_run04 ] { ai_run(12); };
	game::self ().state (3.0f, G->wrath_run04);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:47
void wrath_run04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run04);
	// void()    wrath_run04    =[    $wrthwk04,    wrath_run05 ] { ai_run(12); };
	game::self ().state (4.0f, G->wrath_run05);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:48
void wrath_run05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run05);
	// void()    wrath_run05    =[    $wrthwk05,    wrath_run06 ] { ai_run(12); };
	game::self ().state (5.0f, G->wrath_run06);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:49
void wrath_run06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run06);
	// void()    wrath_run06    =[    $wrthwk06,    wrath_run07 ] { ai_run(12); };
	game::self ().state (6.0f, G->wrath_run07);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:50
void wrath_run07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run07);
	// void()    wrath_run07    =[    $wrthwk07,    wrath_run08 ] { ai_run(12); };
	game::self ().state (7.0f, G->wrath_run08);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:51
void wrath_run08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run08);
	// void()    wrath_run08    =[    $wrthwk08,    wrath_run09 ] { ai_run(12); };
	game::self ().state (8.0f, G->wrath_run09);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:52
void wrath_run09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run09);
	// void()    wrath_run09    =[    $wrthwk09,    wrath_run10 ] { ai_run(12); };
	game::self ().state (9.0f, G->wrath_run10);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:53
void wrath_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run10);
	// void()    wrath_run10 =[    $wrthwk10,    wrath_run11 ] { ai_run(12); };
	game::self ().state (10.0f, G->wrath_run11);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:54
void wrath_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run11);
	// void()    wrath_run11 =[    $wrthwk11,    wrath_run12 ] { ai_run(12); };
	game::self ().state (11.0f, G->wrath_run12);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:55
void wrath_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_run12);
	// void()    wrath_run12 =[    $wrthwk12,    wrath_run01 ] { ai_run(12); };
	game::self ().state (12.0f, G->wrath_run01);
	qc::ai_run (12.0f);
}

// rogue_wrath.qc:57
void wrath_at_a01 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a01);
	// void()    wrath_at_a01 =[    $wrthaa01,    wrath_at_a02 ] {ai_charge(12);};
	self.state (13.0f, G->wrath_at_a02);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:58
void wrath_at_a02 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a02);
	// void()    wrath_at_a02 =[    $wrthaa02,    wrath_at_a03 ] {ai_charge(12);};
	self.state (14.0f, G->wrath_at_a03);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:59
void wrath_at_a03 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a03);
	// void()    wrath_at_a03 =[    $wrthaa03,    wrath_at_a04 ] {ai_charge(12);};
	self.state (15.0f, G->wrath_at_a04);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:60
void wrath_at_a04 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a04);
	// void()    wrath_at_a04 =[    $wrthaa04,    wrath_at_a05 ] {ai_charge(12);};
	self.state (16.0f, G->wrath_at_a05);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:61
void wrath_at_a05 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a05);
	// void()    wrath_at_a05 =[    $wrthaa05,    wrath_at_a06 ] {ai_charge(12);};
	self.state (17.0f, G->wrath_at_a06);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:62
void wrath_at_a06 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a06);
	// void()    wrath_at_a06 =[    $wrthaa06,    wrath_at_a07 ] {ai_charge(12);};
	self.state (18.0f, G->wrath_at_a07);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:63
void wrath_at_a07 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a07);
	// void()    wrath_at_a07 =[    $wrthaa07,    wrath_at_a08 ] {ai_charge(12);};
	self.state (19.0f, G->wrath_at_a08);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:64
void wrath_at_a08 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a08);
	// void()    wrath_at_a08 =[    $wrthaa08,    wrath_at_a09 ] {ai_charge(12);};
	self.state (20.0f, G->wrath_at_a09);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:65
void wrath_at_a09 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a09);
	// void()    wrath_at_a09 =[    $wrthaa09,    wrath_at_a10 ] {ai_charge(12);};
	self.state (21.0f, G->wrath_at_a10);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:66
void wrath_at_a10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a10);
	// void()    wrath_at_a10 =[    $wrthaa10,    wrath_at_a11 ] {ai_charge(12);};
	self.state (22.0f, G->wrath_at_a11);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:67
void wrath_at_a11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a11);
	// void()    wrath_at_a11 =[    $wrthaa11,    wrath_at_a12 ] {WrathMissile(1);};
	self.state (23.0f, G->wrath_at_a12);
	qc::WrathMissile (self, 1.0f);
}

// rogue_wrath.qc:68
void wrath_at_a12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a12);
	// void()    wrath_at_a12 =[    $wrthaa12,    wrath_at_a13 ] {ai_charge(12);};
	self.state (24.0f, G->wrath_at_a13);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:69
void wrath_at_a13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a13);
	// void()    wrath_at_a13 =[    $wrthaa13,    wrath_at_a14 ] {ai_charge(12);};
	self.state (25.0f, G->wrath_at_a14);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:70
void wrath_at_a14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_a14);
	// void()    wrath_at_a14 =[    $wrthaa14,    wrath_run01 ] {ai_charge(12);};
	self.state (26.0f, G->wrath_run01);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:72
void wrath_at_b01 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b01);
	// void()    wrath_at_b01 =[    $wrthab01,    wrath_at_b02 ] {ai_charge(12);};
	self.state (27.0f, G->wrath_at_b02);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:73
void wrath_at_b02 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b02);
	// void()    wrath_at_b02 =[    $wrthab02,    wrath_at_b03 ] {ai_charge(12);};
	self.state (28.0f, G->wrath_at_b03);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:74
void wrath_at_b03 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b03);
	// void()    wrath_at_b03 =[    $wrthab03,    wrath_at_b04 ] {ai_charge(12);};
	self.state (29.0f, G->wrath_at_b04);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:75
void wrath_at_b04 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b04);
	// void()    wrath_at_b04 =[    $wrthab04,    wrath_at_b05 ] {ai_charge(12);};
	self.state (30.0f, G->wrath_at_b05);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:76
void wrath_at_b05 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b05);
	// void()    wrath_at_b05 =[    $wrthab05,    wrath_at_b06 ] {ai_charge(12);};
	self.state (31.0f, G->wrath_at_b06);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:77
void wrath_at_b06 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b06);
	// void()    wrath_at_b06 =[    $wrthab06,    wrath_at_b07 ] {WrathMissile(2);};
	self.state (32.0f, G->wrath_at_b07);
	qc::WrathMissile (self, 2.0f);
}

// rogue_wrath.qc:78
void wrath_at_b07 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b07);
	// void()    wrath_at_b07 =[    $wrthab07,    wrath_at_b08 ] {ai_charge(12);};
	self.state (33.0f, G->wrath_at_b08);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:79
void wrath_at_b08 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b08);
	// void()    wrath_at_b08 =[    $wrthab08,    wrath_at_b09 ] {ai_charge(12);};
	self.state (34.0f, G->wrath_at_b09);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:80
void wrath_at_b09 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b09);
	// void()    wrath_at_b09 =[    $wrthab09,    wrath_at_b10 ] {ai_charge(12);};
	self.state (35.0f, G->wrath_at_b10);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:81
void wrath_at_b10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b10);
	// void()    wrath_at_b10 =[    $wrthab10,    wrath_at_b11 ] {ai_charge(12);};
	self.state (36.0f, G->wrath_at_b11);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:82
void wrath_at_b11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b11);
	// void()    wrath_at_b11 =[    $wrthab11,    wrath_at_b12 ] {ai_charge(12);};
	self.state (37.0f, G->wrath_at_b12);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:83
void wrath_at_b12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b12);
	// void()    wrath_at_b12 =[    $wrthab12,    wrath_at_b13 ] {ai_charge(12);};
	self.state (38.0f, G->wrath_at_b13);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:84
void wrath_at_b13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_b13);
	// void()    wrath_at_b13 =[    $wrthab13,    wrath_run01 ] {ai_charge(12);};
	self.state (39.0f, G->wrath_run01);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:86
void wrath_at_c01 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c01);
	// void()    wrath_at_c01 =[    $wrthac01,    wrath_at_c02 ] {ai_charge(12);};
	self.state (40.0f, G->wrath_at_c02);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:87
void wrath_at_c02 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c02);
	// void()    wrath_at_c02 =[    $wrthac02,    wrath_at_c03 ] {ai_charge(12);};
	self.state (41.0f, G->wrath_at_c03);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:88
void wrath_at_c03 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c03);
	// void()    wrath_at_c03 =[    $wrthac03,    wrath_at_c04 ] {ai_charge(12);};
	self.state (42.0f, G->wrath_at_c04);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:89
void wrath_at_c04 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c04);
	// void()    wrath_at_c04 =[    $wrthac04,    wrath_at_c05 ] {ai_charge(12);};
	self.state (43.0f, G->wrath_at_c05);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:90
void wrath_at_c05 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c05);
	// void()    wrath_at_c05 =[    $wrthac05,    wrath_at_c06 ] {ai_charge(12);};
	self.state (44.0f, G->wrath_at_c06);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:91
void wrath_at_c06 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c06);
	// void()    wrath_at_c06 =[    $wrthac06,    wrath_at_c07 ] {ai_charge(12);};
	self.state (45.0f, G->wrath_at_c07);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:92
void wrath_at_c07 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c07);
	// void()    wrath_at_c07 =[    $wrthac07,    wrath_at_c08 ] {WrathMissile(3);};
	self.state (46.0f, G->wrath_at_c08);
	qc::WrathMissile (self, 3.0f);
}

// rogue_wrath.qc:93
void wrath_at_c08 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c08);
	// void()    wrath_at_c08 =[    $wrthac08,    wrath_at_c09 ] {ai_charge(12);};
	self.state (47.0f, G->wrath_at_c09);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:94
void wrath_at_c09 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c09);
	// void()    wrath_at_c09 =[    $wrthac09,    wrath_at_c10 ] {ai_charge(12);};
	self.state (48.0f, G->wrath_at_c10);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:95
void wrath_at_c10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c10);
	// void()    wrath_at_c10 =[    $wrthac10,    wrath_at_c11 ] {ai_charge(12);};
	self.state (49.0f, G->wrath_at_c11);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:96
void wrath_at_c11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c11);
	// void()    wrath_at_c11 =[    $wrthac11,    wrath_at_c12 ] {ai_charge(12);};
	self.state (50.0f, G->wrath_at_c12);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:97
void wrath_at_c12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c12);
	// void()    wrath_at_c12 =[    $wrthac12,    wrath_at_c13 ] {ai_charge(12);};
	self.state (51.0f, G->wrath_at_c13);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:98
void wrath_at_c13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c13);
	// void()    wrath_at_c13 =[    $wrthac13,    wrath_at_c14 ] {ai_charge(12);};
	self.state (52.0f, G->wrath_at_c14);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:99
void wrath_at_c14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c14);
	// void()    wrath_at_c14 =[    $wrthac14,    wrath_at_c15 ] {ai_charge(12);};
	self.state (53.0f, G->wrath_at_c15);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:100
void wrath_at_c15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_at_c15);
	// void()    wrath_at_c15 =[    $wrthac15,    wrath_run01 ] {ai_charge(12);};
	self.state (54.0f, G->wrath_run01);
	qc::ai_charge (self, 12.0f);
}

// rogue_wrath.qc:103
void wrath_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_attack);
	float r;
	// r = random();
	r = qbi::random ();
	// if(r < 0.25)
	if (r < 0.25f)
	{
		// wrath_at_a01();
		qc::wrath_at_a01 (self);
		// else if(r < 0.65)
	}
	else if (r < 0.649999976f)
	{
		// wrath_at_b01();
		qc::wrath_at_b01 (self);
		// else
		// wrath_at_c01();
	}
	else
	{
		qc::wrath_at_c01 (self);
		// sound(self, CHAN_VOICE, "wrath/watt.wav", 1, ATTN_NORM);
	}
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wrath_watt_wav, 1.0f, G->TRUE_);
	// };
}

// rogue_wrath.qc:123
void wrath_pn_a01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a01);
	// void()    wrath_pn_a01    =[    $wrthpa01,    wrath_pn_a02    ] {};
	game::self ().state (55.0f, G->wrath_pn_a02);
}

// rogue_wrath.qc:124
void wrath_pn_a02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a02);
	// void()    wrath_pn_a02    =[    $wrthpa02,    wrath_pn_a03    ] {};
	game::self ().state (56.0f, G->wrath_pn_a03);
}

// rogue_wrath.qc:125
void wrath_pn_a03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a03);
	// void()    wrath_pn_a03    =[    $wrthpa03,    wrath_pn_a04    ] {};
	game::self ().state (57.0f, G->wrath_pn_a04);
}

// rogue_wrath.qc:126
void wrath_pn_a04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a04);
	// void()    wrath_pn_a04    =[    $wrthpa04,    wrath_pn_a05    ] {};
	game::self ().state (58.0f, G->wrath_pn_a05);
}

// rogue_wrath.qc:127
void wrath_pn_a05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a05);
	// void()    wrath_pn_a05    =[    $wrthpa05,    wrath_pn_a06    ] {};
	game::self ().state (59.0f, G->wrath_pn_a06);
}

// rogue_wrath.qc:128
void wrath_pn_a06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_a06);
	// void()    wrath_pn_a06    =[    $wrthpa06,    wrath_run01        ] {};
	game::self ().state (60.0f, G->wrath_run01);
}

// rogue_wrath.qc:130
void wrath_pn_b01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b01);
	// void()    wrath_pn_b01    =[    $wrthpb01,    wrath_pn_b02    ] {};
	game::self ().state (61.0f, G->wrath_pn_b02);
}

// rogue_wrath.qc:131
void wrath_pn_b02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b02);
	// void()    wrath_pn_b02    =[    $wrthpb02,    wrath_pn_b03    ] {};
	game::self ().state (62.0f, G->wrath_pn_b03);
}

// rogue_wrath.qc:132
void wrath_pn_b03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b03);
	// void()    wrath_pn_b03    =[    $wrthpb03,    wrath_pn_b04    ] {};
	game::self ().state (63.0f, G->wrath_pn_b04);
}

// rogue_wrath.qc:133
void wrath_pn_b04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b04);
	// void()    wrath_pn_b04    =[    $wrthpb04,    wrath_pn_b05    ] {};
	game::self ().state (64.0f, G->wrath_pn_b05);
}

// rogue_wrath.qc:134
void wrath_pn_b05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b05);
	// void()    wrath_pn_b05    =[    $wrthpb05,    wrath_pn_b06    ] {};
	game::self ().state (65.0f, G->wrath_pn_b06);
}

// rogue_wrath.qc:135
void wrath_pn_b06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b06);
	// void()    wrath_pn_b06    =[    $wrthpb06,    wrath_pn_b07    ] {};
	game::self ().state (66.0f, G->wrath_pn_b07);
}

// rogue_wrath.qc:136
void wrath_pn_b07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b07);
	// void()    wrath_pn_b07    =[    $wrthpb07,    wrath_pn_b08    ] {};
	game::self ().state (67.0f, G->wrath_pn_b08);
}

// rogue_wrath.qc:137
void wrath_pn_b08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b08);
	// void()    wrath_pn_b08    =[    $wrthpb08,    wrath_pn_b09    ] {};
	game::self ().state (68.0f, G->wrath_pn_b09);
}

// rogue_wrath.qc:138
void wrath_pn_b09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b09);
	// void()    wrath_pn_b09    =[    $wrthpb09,    wrath_pn_b10    ] {};
	game::self ().state (69.0f, G->wrath_pn_b10);
}

// rogue_wrath.qc:139
void wrath_pn_b10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b10);
	// void()    wrath_pn_b10    =[    $wrthpb10,    wrath_pn_b11    ] {};
	game::self ().state (70.0f, G->wrath_pn_b11);
}

// rogue_wrath.qc:140
void wrath_pn_b11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pn_b11);
	// void()    wrath_pn_b11    =[    $wrthpb11,    wrath_run01        ] {};
	game::self ().state (71.0f, G->wrath_run01);
}

// rogue_wrath.qc:144
void wrath_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pain);
	float r;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// r = random();
	r = qbi::random ();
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
		qc::wrath_pn_a01 ();
		// else
		// wrath_pn_b01();
	}
	else
	{
		qc::wrath_pn_b01 ();
		// self.pain_finished = time + 3;
	}
	self.set (&qfields::pain_finished, G->time + 3.0f);
	// sound(self, CHAN_VOICE, "wrath/wpain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wrath_wpain_wav, 1.0f, G->TRUE_);
	// };
}

// rogue_wrath.qc:167
void wrath_die02 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die02);
	// void()    wrath_die02 =[ $wrthdt02, wrath_die03 ]
	self.state (73.0f, G->wrath_die03);
	// { sound(self, CHAN_VOICE, "wrath/wdthc.wav", 1, ATTN_NORM); };
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wrath_wdthc_wav, 1.0f, G->TRUE_);
}

// rogue_wrath.qc:169
void wrath_die03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die03);
	// void()    wrath_die03 =[ $wrthdt03, wrath_die04 ] {};
	game::self ().state (74.0f, G->wrath_die04);
}

// rogue_wrath.qc:170
void wrath_die04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die04);
	// void()    wrath_die04 =[ $wrthdt04, wrath_die05 ] {};
	game::self ().state (75.0f, G->wrath_die05);
}

// rogue_wrath.qc:171
void wrath_die05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die05);
	// void()    wrath_die05 =[ $wrthdt05, wrath_die07 ] {};
	game::self ().state (76.0f, G->wrath_die07);
}

// rogue_wrath.qc:172
void wrath_die07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die07);
	// void()    wrath_die07 =[ $wrthdt07, wrath_die09 ] {};
	game::self ().state (78.0f, G->wrath_die09);
}

// rogue_wrath.qc:173
void wrath_die09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die09);
	// void()    wrath_die09 =[ $wrthdt09, wrath_die11 ] {};
	game::self ().state (80.0f, G->wrath_die11);
}

// rogue_wrath.qc:174
void wrath_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die11);
	// void()    wrath_die11 =[ $wrthdt11, wrath_die13 ] {};
	game::self ().state (82.0f, G->wrath_die13);
}

// rogue_wrath.qc:175
void wrath_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die13);
	// void()    wrath_die13 =[ $wrthdt13, wrath_die15 ] {};
	game::self ().state (84.0f, G->wrath_die15);
}

// rogue_wrath.qc:176
void wrath_die15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_die15);
	// void()    wrath_die15 =[ $wrthdt15, wrath_die15 ]
	game::self ().state (86.0f, G->wrath_die15);
	// ThrowGib("progs/wrthgib1.mdl", self.health);
	qc::ThrowGib (game::self (), qstr::progs_wrthgib1_mdl, E (G->self)->health);
	// ThrowGib("progs/wrthgib2.mdl", self.health);
	qc::ThrowGib (game::self (), qstr::progs_wrthgib2_mdl, E (G->self)->health);
	// ThrowGib("progs/wrthgib3.mdl", self.health);
	qc::ThrowGib (game::self (), qstr::progs_wrthgib3_mdl, E (G->self)->health);
	// T_RadiusDamage(self, self, 80, world);
	qc::T_RadiusDamage (G->self, G->self, 80.0f, G->world);
	// self.origin = self.origin + '0 0 24';
	game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte (to::everyoneLossy (), 4.0f);
	// remove(self);
	bi::remove (G->self);
	// };
}

/*QUAKED monster_wrath (1 0 0) (-16 -16 -24) (16 16 32) Ambush
*/
// rogue_wrath.qc:197
void monster_wrath (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_wrath);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/w_ball.mdl", "progs/wrath.mdl", "progs/wrthgib1.mdl", "progs/wrthgib2.mdl") && VR_Has4("progs/wrthgib3.mdl", "sound/wrat
	t0 = qc::VR_Has4 (qstr::progs_w_ball_mdl, qstr::progs_wrath_mdl, qstr::progs_wrthgib1_mdl, qstr::progs_wrthgib2_mdl);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::progs_wrthgib3_mdl,
		                              qstr::sound_wrath_watt_wav,
		                              qstr::sound_wrath_wdthc_wav,
		                              qstr::sound_wrath_wpain_wav);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_wrath_wsee_wav, qstr::empty, qstr::empty, qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/wrath.mdl");
	bi::precache_model (qstr::progs_wrath_mdl);
	// precache_model("progs/w_ball.mdl");
	bi::precache_model (qstr::progs_w_ball_mdl);
	// precache_model("progs/wrthgib1.mdl");
	bi::precache_model (qstr::progs_wrthgib1_mdl);
	// precache_model("progs/wrthgib2.mdl");
	bi::precache_model (qstr::progs_wrthgib2_mdl);
	// precache_model("progs/wrthgib3.mdl");
	bi::precache_model (qstr::progs_wrthgib3_mdl);
	// precache_sound("wrath/wsee.wav");
	bi::precache_sound (qstr::wrath_wsee_wav);
	// precache_sound("wrath/watt.wav");
	bi::precache_sound (qstr::wrath_watt_wav);
	// precache_sound("wrath/wpain.wav");
	bi::precache_sound (qstr::wrath_wpain_wav);
	// precache_sound("wrath/wdthc.wav");
	bi::precache_sound (qstr::wrath_wdthc_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/wrath.mdl");
	bi::setmodel (self, qstr::progs_wrath_mdl);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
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
	qc::flymonster_start (self);
	// };
}

// rogue_wrath.qc:245
void WrathMissile (Ent self, float AttackNumber)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WrathMissile);
	float dist, flytime, t0;
	int missile;
	glm::vec3 dir, org, v0;
	// if(!VR_AI_ShotReady(self.origin + self.view_ofs)) { return; }
	t0 = qc::VR_AI_ShotReady (self, self->origin + self->view_ofs);
	if (!QI (t0))
	{
		return;
	}
	// dir = normalize((VR_AI_Origin(self.enemy) + '0 0 10') - self.origin);
	v0 = qc::VR_AI_Origin (self, self->enemy) + glm::vec3 (0.0f, 0.0f, 10.0f);
	dir = qbi::normalize (v0 - self->origin);
	// dist = vlen(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	dist = qbi::vlen (QV (OFS_RETURN) - self->origin);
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
	bi::makevectors (self->angles);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// setmodel(missile, "progs/w_ball.mdl");
	bi::setmodel (Ent (missile), qstr::progs_w_ball_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(AttackNumber == 1)
	switch (qcpp_case (AttackNumber))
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
				bi::bprint (qstr::assertion_failure_nl_wrathmissile_at_285);
			}
			// org = self.origin + v_forward*20 + v_up*16;
			v0 = self->origin + (G->v_forward * 20.0f);
			org = v0 + (G->v_up * 16.0f);
			// if(!VR_AI_ShotReady(org)) { remove(missile); return; }
			break;
	}
	t0 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t0))
	{
		bi::remove (Ent (missile));
		return;
	}
	// setorigin(missile, org);
	bi::setorigin (Ent (missile), org);
	// missile.velocity = dir * 400;
	Ent (missile).set (&qfields::velocity, dir * 400.0f);
	// missile.avelocity = '300 300 300';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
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
void WrathHome (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WrathHome);
	float ternary;
	glm::vec3 aim, v0;
	// if(self.enemy.health < 1)
	if (E (self->enemy)->health < 1.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// vector aim = VR_AI_HomePoint(self.enemy.origin);
	aim = qc::VR_AI_HomePoint (self, E (self->enemy)->origin);
	// if(self.vr_ai_gate > 0)
	if (self->vr_ai_gate > 0.0f)
	{
		// self.velocity = normalize(aim - self.origin) * (skill == 3 ? 550 : 400);
		v0 = qbi::normalize (aim - self->origin);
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
		qc::ai_track (self, self->enemy, 550.0f);
		// else
		// ai_track(self.enemy, 400);
	}
	else
	{
		qc::ai_track (self, self->enemy, 400.0f);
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
	const FnFrame frame (fnum::WrathMissileTouch);
	int t1 = I (86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(other == self.owner ||
	t0 = QI (G->other == E (G->self)->owner);
	if (!t0)
	{
		// other.classname == "monster_wrath" ||
		t1 = QI (QCPP_SEQ (E (G->other)->classname, qstr::monster_wrath));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// other.classname == "monster_super_wrath")
		t1 = QI (QCPP_SEQ (E (G->other)->classname, qstr::monster_super_wrath));
	}
	if (QF (t0) || QF (t1))
	{
		// remove(self);
		bi::remove (G->self);
		// return;        // don't explode on any wraths
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if(other.classname == "monster_zombie")
	if (QCPP_SEQ (E (G->other)->classname, qstr::monster_zombie))
	{
		// T_Damage(other, self, self, 110);
		qc::T_Damage (G->other, G->self, G->self, 110.0f);
	}
	// T_RadiusDamage(self, self.owner, 20, world);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 20.0f, G->world);
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_r_exp3_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// setmodel(self, "progs/s_explod.spr");
	bi::setmodel (G->self, qstr::progs_s_explod_spr);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// s_explode1();
	qc::s_explode1 ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void wrath_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_stand1 ();
	QCPP_DONEG ();
}
void wrath_walk01 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk01 ();
	QCPP_DONEG ();
}
void wrath_walk02 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk02 ();
	QCPP_DONEG ();
}
void wrath_walk03 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk03 ();
	QCPP_DONEG ();
}
void wrath_walk04 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk04 ();
	QCPP_DONEG ();
}
void wrath_walk05 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk05 ();
	QCPP_DONEG ();
}
void wrath_walk06 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk06 ();
	QCPP_DONEG ();
}
void wrath_walk07 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk07 ();
	QCPP_DONEG ();
}
void wrath_walk08 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk08 ();
	QCPP_DONEG ();
}
void wrath_walk09 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk09 ();
	QCPP_DONEG ();
}
void wrath_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk10 ();
	QCPP_DONEG ();
}
void wrath_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk11 ();
	QCPP_DONEG ();
}
void wrath_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_walk12 ();
	QCPP_DONEG ();
}
void wrath_run01 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run01 ();
	QCPP_DONEG ();
}
void wrath_run02 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run02 ();
	QCPP_DONEG ();
}
void wrath_run03 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run03 ();
	QCPP_DONEG ();
}
void wrath_run04 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run04 ();
	QCPP_DONEG ();
}
void wrath_run05 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run05 ();
	QCPP_DONEG ();
}
void wrath_run06 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run06 ();
	QCPP_DONEG ();
}
void wrath_run07 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run07 ();
	QCPP_DONEG ();
}
void wrath_run08 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run08 ();
	QCPP_DONEG ();
}
void wrath_run09 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run09 ();
	QCPP_DONEG ();
}
void wrath_run10 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run10 ();
	QCPP_DONEG ();
}
void wrath_run11 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run11 ();
	QCPP_DONEG ();
}
void wrath_run12 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_run12 ();
	QCPP_DONEG ();
}
void wrath_at_a01 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a01 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a02 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a02 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a03 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a03 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a04 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a04 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a05 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a05 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a06 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a06 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a07 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a07 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a08 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a08 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a09 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a09 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a10 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a10 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a11 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a11 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a12 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a12 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a13 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a13 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_a14 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_a14 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b01 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b01 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b02 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b02 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b03 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b03 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b04 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b04 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b05 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b05 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b06 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b06 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b07 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b07 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b08 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b08 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b09 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b09 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b10 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b10 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b11 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b11 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b12 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b12 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_b13 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_b13 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c01 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c01 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c02 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c02 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c03 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c03 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c04 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c04 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c05 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c05 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c06 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c06 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c07 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c07 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c08 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c08 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c09 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c09 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c10 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c10 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c11 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c11 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c12 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c12 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c13 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c13 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c14 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c14 (game::self ());
	QCPP_DONEG ();
}
void wrath_at_c15 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_at_c15 (game::self ());
	QCPP_DONEG ();
}
void wrath_attack ()
{
	float* const qg = qcvm->globals;
	qc::wrath_attack (game::self ());
	QCPP_DONEG ();
}
void wrath_pn_a01 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_a01 ();
	QCPP_DONEG ();
}
void wrath_pn_a02 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_a02 ();
	QCPP_DONEG ();
}
void wrath_pn_a03 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_a03 ();
	QCPP_DONEG ();
}
void wrath_pn_a04 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_a04 ();
	QCPP_DONEG ();
}
void wrath_pn_a05 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_a05 ();
	QCPP_DONEG ();
}
void wrath_pn_a06 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_a06 ();
	QCPP_DONEG ();
}
void wrath_pn_b01 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b01 ();
	QCPP_DONEG ();
}
void wrath_pn_b02 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b02 ();
	QCPP_DONEG ();
}
void wrath_pn_b03 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b03 ();
	QCPP_DONEG ();
}
void wrath_pn_b04 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b04 ();
	QCPP_DONEG ();
}
void wrath_pn_b05 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b05 ();
	QCPP_DONEG ();
}
void wrath_pn_b06 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b06 ();
	QCPP_DONEG ();
}
void wrath_pn_b07 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b07 ();
	QCPP_DONEG ();
}
void wrath_pn_b08 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b08 ();
	QCPP_DONEG ();
}
void wrath_pn_b09 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b09 ();
	QCPP_DONEG ();
}
void wrath_pn_b10 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b10 ();
	QCPP_DONEG ();
}
void wrath_pn_b11 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pn_b11 ();
	QCPP_DONEG ();
}
void wrath_pain ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void wrath_die02 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_die02 (game::self ());
	QCPP_DONEG ();
}
void wrath_die03 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_die03 ();
	QCPP_DONEG ();
}
void wrath_die04 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_die04 ();
	QCPP_DONEG ();
}
void wrath_die05 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_die05 ();
	QCPP_DONEG ();
}
void wrath_die07 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_die07 ();
	QCPP_DONEG ();
}
void wrath_die09 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_die09 ();
	QCPP_DONEG ();
}
void wrath_die11 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_die11 ();
	QCPP_DONEG ();
}
void wrath_die13 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_die13 ();
	QCPP_DONEG ();
}
void wrath_die15 ()
{
	float* const qg = qcvm->globals;
	qc::wrath_die15 ();
	QCPP_DONEG ();
}
void monster_wrath ()
{
	float* const qg = qcvm->globals;
	qc::monster_wrath (game::self ());
	QCPP_DONEG ();
}
void WrathMissile ()
{
	float* const qg = qcvm->globals;
	qc::WrathMissile (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void WrathHome ()
{
	float* const qg = qcvm->globals;
	qc::WrathHome (game::self ());
	QCPP_DONEG ();
}
void WrathMissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::WrathMissileTouch ();
	QCPP_DONEG ();
}
} // namespace qct
