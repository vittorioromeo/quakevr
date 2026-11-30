// orig_mon_tarbaby.cpp -- the game code of QuakeC's orig_mon_tarbaby.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_tarbaby.h"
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
constexpr int velocity_z = 18;
constexpr int ideal_yaw = 85;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int WriteVec3 = 273;
constexpr int walkmove = 29;
constexpr int remove = 14;
constexpr int droptofloor = 30;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int tbaby_stand1 = 6113;
constexpr int tbaby_hang1 = 6114;
constexpr int tbaby_walk1 = 6115;
constexpr int tbaby_walk2 = 6116;
constexpr int tbaby_walk3 = 6117;
constexpr int tbaby_walk4 = 6118;
constexpr int tbaby_walk5 = 6119;
constexpr int tbaby_walk6 = 6120;
constexpr int tbaby_walk7 = 6121;
constexpr int tbaby_walk8 = 6122;
constexpr int tbaby_walk9 = 6123;
constexpr int tbaby_walk10 = 6124;
constexpr int tbaby_walk11 = 6125;
constexpr int tbaby_walk12 = 6126;
constexpr int tbaby_walk13 = 6127;
constexpr int tbaby_walk14 = 6128;
constexpr int tbaby_walk15 = 6129;
constexpr int tbaby_walk16 = 6130;
constexpr int tbaby_walk17 = 6131;
constexpr int tbaby_walk18 = 6132;
constexpr int tbaby_walk19 = 6133;
constexpr int tbaby_walk20 = 6134;
constexpr int tbaby_walk21 = 6135;
constexpr int tbaby_walk22 = 6136;
constexpr int tbaby_walk23 = 6137;
constexpr int tbaby_walk24 = 6138;
constexpr int tbaby_walk25 = 6139;
constexpr int tbaby_run1 = 6140;
constexpr int tbaby_run2 = 6141;
constexpr int tbaby_run3 = 6142;
constexpr int tbaby_run4 = 6143;
constexpr int tbaby_run5 = 6144;
constexpr int tbaby_run6 = 6145;
constexpr int tbaby_run7 = 6146;
constexpr int tbaby_run8 = 6147;
constexpr int tbaby_run9 = 6148;
constexpr int tbaby_run10 = 6149;
constexpr int tbaby_run11 = 6150;
constexpr int tbaby_run12 = 6151;
constexpr int tbaby_run13 = 6152;
constexpr int tbaby_run14 = 6153;
constexpr int tbaby_run15 = 6154;
constexpr int tbaby_run16 = 6155;
constexpr int tbaby_run17 = 6156;
constexpr int tbaby_run18 = 6157;
constexpr int tbaby_run19 = 6158;
constexpr int tbaby_run20 = 6159;
constexpr int tbaby_run21 = 6160;
constexpr int tbaby_run22 = 6161;
constexpr int tbaby_run23 = 6162;
constexpr int tbaby_run24 = 6163;
constexpr int tbaby_run25 = 6164;
constexpr int Tar_JumpTouch = 6165;
constexpr int tbaby_fly1 = 6166;
constexpr int tbaby_fly2 = 6167;
constexpr int tbaby_fly3 = 6168;
constexpr int tbaby_fly4 = 6169;
constexpr int tbaby_jump1 = 6170;
constexpr int tbaby_jump2 = 6171;
constexpr int tbaby_jump3 = 6172;
constexpr int tbaby_jump4 = 6173;
constexpr int tbaby_jump5 = 6174;
constexpr int tbaby_jump6 = 6175;
constexpr int tbaby_die1 = 6176;
constexpr int tbaby_die2 = 6177;
constexpr int tbaby_checknew = 6178;
constexpr int tbaby_mitosis = 6179;
constexpr int monster_tarbaby = 6180;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// orig_mon_tarbaby.qc:32
void tbaby_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_stand1, 2);
	// void()    tbaby_stand1    =[    $walk1,        tbaby_stand1    ] {ai_stand();};
	QCPP_STATE(0.0f, G->tbaby_stand1);
	QCPP_CALL(363329, 0, qct::ai_stand);
}

// orig_mon_tarbaby.qc:34
void tbaby_hang1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_hang1, 2);
	// void()    tbaby_hang1        =[    $walk1,        tbaby_hang1    ] {ai_stand();};
	QCPP_STATE(0.0f, G->tbaby_hang1);
	QCPP_CALL(363332, 0, qct::ai_stand);
}

// orig_mon_tarbaby.qc:36
void tbaby_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk1, 2);
	// void()    tbaby_walk1    =[    $walk1,        tbaby_walk2    ] {ai_turn();};
	QCPP_STATE(0.0f, G->tbaby_walk2);
	QCPP_CALL(363335, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:37
void tbaby_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk2, 2);
	// void()    tbaby_walk2    =[    $walk2,        tbaby_walk3    ] {ai_turn();};
	QCPP_STATE(1.0f, G->tbaby_walk3);
	QCPP_CALL(363338, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:38
void tbaby_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk3, 2);
	// void()    tbaby_walk3    =[    $walk3,        tbaby_walk4    ] {ai_turn();};
	QCPP_STATE(2.0f, G->tbaby_walk4);
	QCPP_CALL(363341, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:39
void tbaby_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk4, 2);
	// void()    tbaby_walk4    =[    $walk4,        tbaby_walk5    ] {ai_turn();};
	QCPP_STATE(3.0f, G->tbaby_walk5);
	QCPP_CALL(363344, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:40
void tbaby_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk5, 2);
	// void()    tbaby_walk5    =[    $walk5,        tbaby_walk6    ] {ai_turn();};
	QCPP_STATE(4.0f, G->tbaby_walk6);
	QCPP_CALL(363347, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:41
void tbaby_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk6, 2);
	// void()    tbaby_walk6    =[    $walk6,        tbaby_walk7    ] {ai_turn();};
	QCPP_STATE(5.0f, G->tbaby_walk7);
	QCPP_CALL(363350, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:42
void tbaby_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk7, 2);
	// void()    tbaby_walk7    =[    $walk7,        tbaby_walk8    ] {ai_turn();};
	QCPP_STATE(6.0f, G->tbaby_walk8);
	QCPP_CALL(363353, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:43
void tbaby_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk8, 2);
	// void()    tbaby_walk8    =[    $walk8,        tbaby_walk9    ] {ai_turn();};
	QCPP_STATE(7.0f, G->tbaby_walk9);
	QCPP_CALL(363356, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:44
void tbaby_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk9, 2);
	// void()    tbaby_walk9    =[    $walk9,        tbaby_walk10    ] {ai_turn();};
	QCPP_STATE(8.0f, G->tbaby_walk10);
	QCPP_CALL(363359, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:45
void tbaby_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk10, 2);
	// void()    tbaby_walk10    =[    $walk10,        tbaby_walk11    ] {ai_turn();};
	QCPP_STATE(9.0f, G->tbaby_walk11);
	QCPP_CALL(363362, 0, qct::ai_turn);
}

// orig_mon_tarbaby.qc:46
void tbaby_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk11, 3);
	// void()    tbaby_walk11    =[    $walk11,        tbaby_walk12    ] {ai_walk(2);};
	QCPP_STATE(10.0f, G->tbaby_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363366, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:47
void tbaby_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk12, 3);
	// void()    tbaby_walk12    =[    $walk12,        tbaby_walk13    ] {ai_walk(2);};
	QCPP_STATE(11.0f, G->tbaby_walk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363370, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:48
void tbaby_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk13, 3);
	// void()    tbaby_walk13    =[    $walk13,        tbaby_walk14    ] {ai_walk(2);};
	QCPP_STATE(12.0f, G->tbaby_walk14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363374, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:49
void tbaby_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk14, 3);
	// void()    tbaby_walk14    =[    $walk14,        tbaby_walk15    ] {ai_walk(2);};
	QCPP_STATE(13.0f, G->tbaby_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363378, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:50
void tbaby_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk15, 3);
	// void()    tbaby_walk15    =[    $walk15,        tbaby_walk16    ] {ai_walk(2);};
	QCPP_STATE(14.0f, G->tbaby_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363382, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:51
void tbaby_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk16, 3);
	// void()    tbaby_walk16    =[    $walk16,        tbaby_walk17    ] {ai_walk(2);};
	QCPP_STATE(15.0f, G->tbaby_walk17);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363386, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:52
void tbaby_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk17, 3);
	// void()    tbaby_walk17    =[    $walk17,        tbaby_walk18    ] {ai_walk(2);};
	QCPP_STATE(16.0f, G->tbaby_walk18);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363390, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:53
void tbaby_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk18, 3);
	// void()    tbaby_walk18    =[    $walk18,        tbaby_walk19    ] {ai_walk(2);};
	QCPP_STATE(17.0f, G->tbaby_walk19);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363394, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:54
void tbaby_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk19, 3);
	// void()    tbaby_walk19    =[    $walk19,        tbaby_walk20    ] {ai_walk(2);};
	QCPP_STATE(18.0f, G->tbaby_walk20);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363398, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:55
void tbaby_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk20, 3);
	// void()    tbaby_walk20    =[    $walk20,        tbaby_walk21    ] {ai_walk(2);};
	QCPP_STATE(19.0f, G->tbaby_walk21);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363402, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:56
void tbaby_walk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk21, 3);
	// void()    tbaby_walk21    =[    $walk21,        tbaby_walk22    ] {ai_walk(2);};
	QCPP_STATE(20.0f, G->tbaby_walk22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363406, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:57
void tbaby_walk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk22, 3);
	// void()    tbaby_walk22    =[    $walk22,        tbaby_walk23    ] {ai_walk(2);};
	QCPP_STATE(21.0f, G->tbaby_walk23);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363410, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:58
void tbaby_walk23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk23, 3);
	// void()    tbaby_walk23    =[    $walk23,        tbaby_walk24    ] {ai_walk(2);};
	QCPP_STATE(22.0f, G->tbaby_walk24);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363414, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:59
void tbaby_walk24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk24, 3);
	// void()    tbaby_walk24    =[    $walk24,        tbaby_walk25    ] {ai_walk(2);};
	QCPP_STATE(23.0f, G->tbaby_walk25);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363418, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:60
void tbaby_walk25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_walk25, 3);
	// void()    tbaby_walk25    =[    $walk25,        tbaby_walk1    ] {ai_walk(2);};
	QCPP_STATE(24.0f, G->tbaby_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363422, 1, qct::ai_walk);
}

// orig_mon_tarbaby.qc:62
void tbaby_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run1, 2);
	// void()    tbaby_run1    =[    $run1,        tbaby_run2    ] {ai_face();};
	QCPP_STATE(25.0f, G->tbaby_run2);
	QCPP_CALL(363425, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:63
void tbaby_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run2, 2);
	// void()    tbaby_run2    =[    $run2,        tbaby_run3    ] {ai_face();};
	QCPP_STATE(26.0f, G->tbaby_run3);
	QCPP_CALL(363428, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:64
void tbaby_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run3, 2);
	// void()    tbaby_run3    =[    $run3,        tbaby_run4    ] {ai_face();};
	QCPP_STATE(27.0f, G->tbaby_run4);
	QCPP_CALL(363431, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:65
void tbaby_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run4, 2);
	// void()    tbaby_run4    =[    $run4,        tbaby_run5    ] {ai_face();};
	QCPP_STATE(28.0f, G->tbaby_run5);
	QCPP_CALL(363434, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:66
void tbaby_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run5, 2);
	// void()    tbaby_run5    =[    $run5,        tbaby_run6    ] {ai_face();};
	QCPP_STATE(29.0f, G->tbaby_run6);
	QCPP_CALL(363437, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:67
void tbaby_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run6, 2);
	// void()    tbaby_run6    =[    $run6,        tbaby_run7    ] {ai_face();};
	QCPP_STATE(30.0f, G->tbaby_run7);
	QCPP_CALL(363440, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:68
void tbaby_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run7, 2);
	// void()    tbaby_run7    =[    $run7,        tbaby_run8    ] {ai_face();};
	QCPP_STATE(31.0f, G->tbaby_run8);
	QCPP_CALL(363443, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:69
void tbaby_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run8, 2);
	// void()    tbaby_run8    =[    $run8,        tbaby_run9    ] {ai_face();};
	QCPP_STATE(32.0f, G->tbaby_run9);
	QCPP_CALL(363446, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:70
void tbaby_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run9, 2);
	// void()    tbaby_run9    =[    $run9,        tbaby_run10    ] {ai_face();};
	QCPP_STATE(33.0f, G->tbaby_run10);
	QCPP_CALL(363449, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:71
void tbaby_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run10, 2);
	// void()    tbaby_run10    =[    $run10,        tbaby_run11    ] {ai_face();};
	QCPP_STATE(34.0f, G->tbaby_run11);
	QCPP_CALL(363452, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:72
void tbaby_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run11, 3);
	// void()    tbaby_run11    =[    $run11,        tbaby_run12    ] {ai_run(2);};
	QCPP_STATE(35.0f, G->tbaby_run12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363456, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:73
void tbaby_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run12, 3);
	// void()    tbaby_run12    =[    $run12,        tbaby_run13    ] {ai_run(2);};
	QCPP_STATE(36.0f, G->tbaby_run13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363460, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:74
void tbaby_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run13, 3);
	// void()    tbaby_run13    =[    $run13,        tbaby_run14    ] {ai_run(2);};
	QCPP_STATE(37.0f, G->tbaby_run14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363464, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:75
void tbaby_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run14, 3);
	// void()    tbaby_run14    =[    $run14,        tbaby_run15    ] {ai_run(2);};
	QCPP_STATE(38.0f, G->tbaby_run15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363468, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:76
void tbaby_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run15, 3);
	// void()    tbaby_run15    =[    $run15,        tbaby_run16    ] {ai_run(2);};
	QCPP_STATE(39.0f, G->tbaby_run16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363472, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:77
void tbaby_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run16, 3);
	// void()    tbaby_run16    =[    $run16,        tbaby_run17    ] {ai_run(2);};
	QCPP_STATE(40.0f, G->tbaby_run17);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363476, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:78
void tbaby_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run17, 3);
	// void()    tbaby_run17    =[    $run17,        tbaby_run18    ] {ai_run(2);};
	QCPP_STATE(41.0f, G->tbaby_run18);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363480, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:79
void tbaby_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run18, 3);
	// void()    tbaby_run18    =[    $run18,        tbaby_run19    ] {ai_run(2);};
	QCPP_STATE(42.0f, G->tbaby_run19);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363484, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:80
void tbaby_run19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run19, 3);
	// void()    tbaby_run19    =[    $run19,        tbaby_run20    ] {ai_run(2);};
	QCPP_STATE(43.0f, G->tbaby_run20);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363488, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:81
void tbaby_run20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run20, 3);
	// void()    tbaby_run20    =[    $run20,        tbaby_run21    ] {ai_run(2);};
	QCPP_STATE(44.0f, G->tbaby_run21);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363492, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:82
void tbaby_run21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run21, 3);
	// void()    tbaby_run21    =[    $run21,        tbaby_run22    ] {ai_run(2);};
	QCPP_STATE(45.0f, G->tbaby_run22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363496, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:83
void tbaby_run22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run22, 3);
	// void()    tbaby_run22    =[    $run22,        tbaby_run23    ] {ai_run(2);};
	QCPP_STATE(46.0f, G->tbaby_run23);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363500, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:84
void tbaby_run23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run23, 3);
	// void()    tbaby_run23    =[    $run23,        tbaby_run24    ] {ai_run(2);};
	QCPP_STATE(47.0f, G->tbaby_run24);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363504, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:85
void tbaby_run24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run24, 3);
	// void()    tbaby_run24    =[    $run24,        tbaby_run25    ] {ai_run(2);};
	QCPP_STATE(48.0f, G->tbaby_run25);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363508, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:86
void tbaby_run25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_run25, 3);
	// void()    tbaby_run25    =[    $run25,        tbaby_run1    ] {ai_run(2);};
	QCPP_STATE(49.0f, G->tbaby_run1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363512, 1, qct::ai_run);
}

// orig_mon_tarbaby.qc:92
void Tar_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Tar_JumpTouch, 3);
	float ldmg, t0, t1;
	// if(other.takedamage && other.classname != self.classname)
	t0 = E(G->other)->takedamage;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SNE(E(G->other)->classname, E(G->self)->classname);
	}
	if (t0 && t1)
	{
		// if(vlen(self.velocity) > 400)
		t0 = qbi::vlen(E(G->self)->velocity) > 400.0f;
		if (QI(t0))
		{
			// ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random();
			ldmg = 10.0f + t0;
			// VR_MeleeBlow_Leap(); // QVR: (printed: vr_enemy_melee_arc_debug)
			qc::VR_MeleeBlow_Leap();
			// T_Damage(other, self, self, ldmg);
			qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), ldmg);
			// if(VR_Leap_BlowEnded())
			t0 = qc::VR_Leap_BlowEnded() != 0.0f;
			if (QI(t0))
			{
				// return; // a parry owns the recovery think, its death its dying (VR_Leap_BlowEnded)
				return;
			}
			// sound(self, CHAN_WEAPON, "blob/hit1.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->TRUE_, QSTR(62045, "blob/hit1.wav"), 1.0f, G->TRUE_);
		}
		// else
		// sound(self, CHAN_WEAPON, "blob/land1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(62046, "blob/land1.wav"), 1.0f, G->TRUE_);
		// if(!checkbottom(self))
	}
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = SUB_Null;
			game::self ().set (&qfields::touch, G->SUB_Null);
			// self.think = tbaby_run1;
			game::self ().set (&qfields::think, G->tbaby_run1);
			// self.movetype = MOVETYPE_STEP;
			game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return;    // not on ground yet
		return;
	}
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// self.think = tbaby_jump1;
	game::self ().set (&qfields::think, G->tbaby_jump1);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// orig_mon_tarbaby.qc:136
void tbaby_fly1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_fly1, 2);
	// void()    tbaby_fly1        =[    $fly1,    tbaby_fly2    ] {};
	QCPP_STATE(56.0f, G->tbaby_fly2);
}

// orig_mon_tarbaby.qc:137
void tbaby_fly2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_fly2, 2);
	// void()    tbaby_fly2        =[    $fly2,    tbaby_fly3    ] {};
	QCPP_STATE(57.0f, G->tbaby_fly3);
}

// orig_mon_tarbaby.qc:138
void tbaby_fly3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_fly3, 2);
	// void()    tbaby_fly3        =[    $fly3,    tbaby_fly4    ] {};
	QCPP_STATE(58.0f, G->tbaby_fly4);
}

// orig_mon_tarbaby.qc:139
void tbaby_fly4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_fly4, 8);
	const Ent self = game::self ();
	// void()    tbaby_fly4        =[    $fly4,    tbaby_fly1    ] {
	QCPP_STATE(59.0f, G->tbaby_fly1);
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if(self.cnt == 4)
	if (self->cnt == 4.0f)
	{
		// tbaby_jump5();
		qc::tbaby_jump5();
	}
	// };
}

// orig_mon_tarbaby.qc:148
void tbaby_jump1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_jump1, 2);
	// void()    tbaby_jump1        =[    $jump1,    tbaby_jump2        ] {ai_face();};
	QCPP_STATE(50.0f, G->tbaby_jump2);
	QCPP_CALL(363595, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:149
void tbaby_jump2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_jump2, 2);
	// void()    tbaby_jump2        =[    $jump2,    tbaby_jump3        ] {ai_face();};
	QCPP_STATE(51.0f, G->tbaby_jump3);
	QCPP_CALL(363598, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:150
void tbaby_jump3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_jump3, 2);
	// void()    tbaby_jump3        =[    $jump3,    tbaby_jump4        ] {ai_face();};
	QCPP_STATE(52.0f, G->tbaby_jump4);
	QCPP_CALL(363601, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:151
void tbaby_jump4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_jump4, 2);
	// void()    tbaby_jump4        =[    $jump4,    tbaby_jump5        ] {ai_face();};
	QCPP_STATE(53.0f, G->tbaby_jump5);
	QCPP_CALL(363604, 0, qct::ai_face);
}

// orig_mon_tarbaby.qc:152
void tbaby_jump5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_jump5, 2);
	const Ent self = game::self ();
	float t2 = F(86279); // (read before written on a path: the VM's slot)
	float t1;
	glm::vec3 power;
	// void()    tbaby_jump5        =[    $jump5,    tbaby_jump6        ]
	QCPP_STATE(54.0f, G->tbaby_jump6);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_LIVID))){
	if (!qc::VR_OtherFlags() && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_))
	{
		// self.th_missile = tbaby_jump1; //Reset
		self.set (&qfields::th_missile, G->tbaby_jump1);
		// self.spawnflags = self.spawnflags - SPAWNFLAG_TBABY_LIVID;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	}
	// self.movetype = MOVETYPE_BOUNCE;
	self.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// self.touch = Tar_JumpTouch;
	self.set (&qfields::touch, G->Tar_JumpTouch);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.origin_z = self.origin_z + 1;
	t2 = QF(QCPP_ADDRESS(G->self, fld::origin_z, 363628));
	QCPP_STOREP(QI(t2), QI(self->origin.z + 1.0f));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_HIPHOP))){// Makes it start off by jumping really high the first time
	t1 = !qc::VR_OtherFlags();
	if (QI(t1))
	{
		t2 = (float)((int)self->spawnflags & (int)G->FL_ONGROUND_);
	}
	if (t1 && t2)
	{
		// self.velocity = v_forward * 150 + '0 0 700';
		self.set (&qfields::velocity, (G->v_forward * 150.0f) + glm::vec3(0.0f, 0.0f, 700.0f));
		// self.spawnflags = self.spawnflags - SPAWNFLAG_TBABY_HIPHOP;
		self.set (&qfields::spawnflags, self->spawnflags - G->FL_ONGROUND_);
		// }else{
		// power = '0 0 0' ;
	}
	else
	{
		power = glm::vec3(0.0f, 0.0f, 0.0f);
		// power_z = self.distance;
		power.z = self->distance;
		// self.velocity = v_forward * 600 + power;
		self.set (&qfields::velocity, (G->v_forward * 600.0f) + power);
		// self.velocity_z = self.velocity_z + random()*150;
		t1 = self->velocity.z;
		t2 = qbi::random() * 150.0f;
		t1 = t1 + t2;
		QSETF(G->self, fld::velocity_z, 363656, t1);
		// self.distance = 200;
		self.set (&qfields::distance, 200.0f);
		// self.velocity_z = self.velocity_z + random()*150;
	}
	t1 = self->velocity.z;
	t2 = qbi::random() * 150.0f;
	t1 = t1 + t2;
	QSETF(G->self, fld::velocity_z, 363664, t1);
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	}
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// };
}

// orig_mon_tarbaby.qc:183
void tbaby_jump6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_jump6, 2);
	// void()    tbaby_jump6    =[    $jump6,tbaby_fly1    ] {};
	QCPP_STATE(55.0f, G->tbaby_fly1);
}

// orig_mon_tarbaby.qc:189
void tbaby_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_die1, 4);
	const Ent self = game::self ();
	// void()    tbaby_die1    =[    $exp,        tbaby_die2    ] {
	QCPP_STATE(60.0f, G->tbaby_die2);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// };
}

// orig_mon_tarbaby.qc:192
void tbaby_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_die2, 6);
	glm::vec3 v0, v1;
	// void()    tbaby_die2    =[    $exp,        tbaby_run1    ]
	QCPP_STATE(60.0f, G->tbaby_run1);
	// T_RadiusDamage(self, self, 120, world);
	qc::T_RadiusDamage(G->self.ofs (), G->self.ofs (), 120.0f, G->world.ofs ());
	// sound(self, CHAN_VOICE, "blob/death1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62050, "blob/death1.wav"), 1.0f, G->TRUE_);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TAREXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// MG3_Slime_Split(); // QVR: Dawn of the Machine's slime throws its next generation (vr_mg3_slime.qc)
	qc::MG3_Slime_Split();
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
}

// orig_mon_tarbaby.qc:211
void tbaby_checknew ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_checknew, 3);
	float t0;
	int t1;
	// if(!walkmove(0,0))
	t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f);
	if (!QI(t0))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.enemy = self.enemy;
	game::self ().set (&qfields::enemy, E(G->self)->enemy);
	// self.th_stand = tbaby_stand1;
	game::self ().set (&qfields::th_stand, G->tbaby_stand1);
	// self.th_walk = tbaby_walk1;
	game::self ().set (&qfields::th_walk, G->tbaby_walk1);
	// self.th_run = tbaby_run1;
	game::self ().set (&qfields::th_run, G->tbaby_run1);
	// self.th_missile = tbaby_jump1;
	game::self ().set (&qfields::th_missile, G->tbaby_jump1);
	// self.th_melee = tbaby_jump1;
	game::self ().set (&qfields::th_melee, G->tbaby_jump1);
	// self.th_die = tbaby_die1;
	game::self ().set (&qfields::th_die, G->tbaby_die1);
	// self.origin_z = self.origin_z + 1;      // raise off floor a bit
	QSETF(G->self, fld::origin_z, 363739, E(G->self)->origin.z + 1.0f);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if(!walkmove(0,0))
	t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f);
	if (!QI(t0))
	{
		// self.owner.th_pain = tbaby_mitosis;
		Ent (E(G->self)->owner).set (&qfields::th_pain, G->tbaby_mitosis);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.takedamage = DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles * '0 1 0';
	QSETF(G->self, fld::ideal_yaw, 363757, qdot(E(G->self)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// if(!self.yaw_speed)
	if (!QI(E(G->self)->yaw_speed))
	{
		// self.yaw_speed = 20;
		game::self ().set (&qfields::yaw_speed, 20.0f);
	}
	// self.view_ofs = '0 0 25';
	game::self ().set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 25.0f));
	// self.use = monster_use;
	game::self ().set (&qfields::use, G->monster_use);
	// self.flags = self.flags | FL_MONSTER;
	game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.pausetime = 99999999;
	game::self ().set (&qfields::pausetime, 100000000.0f);
	// self.th_stand ();
	QCALLD(E(G->self)->th_stand);
	// self.nextthink = self.nextthink + random()*0.5;
	t0 = E(G->self)->nextthink;
	t1 = QI(qbi::random() * 0.5f);
	t0 = t0 + QF(t1);
	game::self ().set (&qfields::nextthink, t0);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// WriteByte(MSG_BROADCAST, SVC_UPDATESTAT);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteLong (MSG_BROADCAST, total_monsters);
	qc::WriteLong(G->cVR_OffHand, G->total_monsters);
	// };
}

// orig_mon_tarbaby.qc:254
void tbaby_mitosis (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_mitosis, 1);
	const Ent self = game::self ();
	float t0;
	int newSpawn;
	// if(random() < 0.35)
	t0 = qbi::random() < 0.349999994f;
	if (QI(t0))
	{
		// newSpawn = spawn();
		newSpawn = QBUILTINI(qb::spawn);
		// newSpawn.classname = self.classname;
		Ent (newSpawn).set (&qfields::classname, self->classname);
		// newSpawn.movetype = MOVETYPE_STEP;
		Ent (newSpawn).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setsize(newSpawn, '-16 -16 -24', '16 16 40');
		QBUILTIN(qb::setsize, newSpawn, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
		// newSpawn.health = 80;
		Ent (newSpawn).set (&qfields::health, 80.0f);
		// if(self.skin == 1)
		if (self->skin == 1.0f)
		{
			// newSpawn.health = 60;
			Ent (newSpawn).set (&qfields::health, 60.0f);
			// else if(self.skin == 2)
		}
		else if (self->skin == 2.0f)
		{
			// newSpawn.health = 100;
			Ent (newSpawn).set (&qfields::health, 100.0f);
		}
		// newSpawn.owner = self;
		Ent (newSpawn).set (&qfields::owner, G->self);
		// self.th_pain = SUB_NullPain;
		self.set (&qfields::th_pain, G->SUB_NullPain);
		// setmodel(newSpawn, "progs/tarbaby.mdl");
		QBUILTIN(qb::setmodel, newSpawn, QSTR(56450, "progs/tarbaby.mdl"));
		// newSpawn.solid = SOLID_SLIDEBOX;
		Ent (newSpawn).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// newSpawn.skin = self.skin;
		Ent (newSpawn).set (&qfields::skin, self->skin);
		// setorigin(newSpawn, self.origin);
		QBUILTIN(qb::setorigin, newSpawn, self->origin);
		// newSpawn.think = tbaby_checknew;
		Ent (newSpawn).set (&qfields::think, G->tbaby_checknew);
		// newSpawn.nextthink = time + 0.5;
		Ent (newSpawn).set (&qfields::nextthink, G->time + 0.5f);
		// sound(newSpawn, CHAN_VOICE, VR_SoundOr("blob/mytosis.wav", "blob/sight1.wav", "sound/blob/mytosis.wav"), 1, ATTN_NORM);
		I(OFS_RETURN) = qc::VR_SoundOr(QSTR(62051, "blob/mytosis.wav"), QSTR(53641, "blob/sight1.wav"), QSTR(62052, "sound/blob/mytosis.wav"));
		qc::sound(newSpawn, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
	}
	// };
}

/*QUAKED monster_tarbaby (1 0 0) (-16 -16 -24) (16 16 24) Ambush Blue Green Spots
The Spawn (and hellspawn)

The spawn type is random by default.
If you want a specific type, select "Blue", "Green", or "Spots".
*/
// orig_mon_tarbaby.qc:291
void monster_tarbaby ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_tarbaby, 1);
	const Ent self = game::self ();
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float myRand, skillLevel, t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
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
	// precache_model2("progs/tarbaby.mdl");
	QBUILTIN(qb::precache_model2, QSTR(56450, "progs/tarbaby.mdl"));
	// precache_sound2("blob/death1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62050, "blob/death1.wav"));
	// precache_sound2("blob/hit1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62045, "blob/hit1.wav"));
	// precache_sound2("blob/land1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62046, "blob/land1.wav"));
	// precache_sound2("blob/sight1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53641, "blob/sight1.wav"));
	// precache_sound2(VR_SoundOr("blob/mytosis.wav", "blob/sight1.wav", "sound/blob/mytosis.wav")); // (Rogue's, else the spawn's own)
	QBUILTIN(qb::precache_sound2, QF(qc::VR_SoundOr(QSTR(62051, "blob/mytosis.wav"), QSTR(53641, "blob/sight1.wav"), QSTR(62052, "sound/blob/mytosis.wav"))));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !self->cnt;
	}
	if (t0 && t1)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 80;
	self.set (&qfields::health, 80.0f);
	// self.th_stand = tbaby_stand1;
	self.set (&qfields::th_stand, G->tbaby_stand1);
	// self.th_walk = tbaby_walk1;
	self.set (&qfields::th_walk, G->tbaby_walk1);
	// self.th_run = tbaby_run1;
	self.set (&qfields::th_run, G->tbaby_run1);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_LIVID))) { self.th_missile = tbaby_jump5; } // Really go flying
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	}
	if (t0 && t1)
	{
		self.set (&qfields::th_missile, G->tbaby_jump5);
		// else                                        { self.th_missile = tbaby_jump1; }
	}
	else
	{
		self.set (&qfields::th_missile, G->tbaby_jump1);
		// self.th_melee = tbaby_jump1;
	}
	self.set (&qfields::th_melee, G->tbaby_jump1);
	// self.th_die = tbaby_die1;
	self.set (&qfields::th_die, G->tbaby_die1);
	// if(MG_WorldCampaign())
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (QI(t0))
	{
		// self.skin = 0;
		self.set (&qfields::skin, 0.0f);
		// else if(!VR_OtherFlags() && (self.spawnflags & 8))
	}
	else
	{
		t0 = !qc::VR_OtherFlags();
		if (QI(t0))
		{
			t1 = (float)((int)self->spawnflags & (int)8.0f);
		}
		if (t0 && t1)
		{
			// self.th_pain = tbaby_mitosis;
			self.set (&qfields::th_pain, G->tbaby_mitosis);
			// self.skin = 2;
			self.set (&qfields::skin, 2.0f);
			// self.health = 100;
			self.set (&qfields::health, 100.0f);
			// else if(!VR_OtherFlags() && (self.spawnflags & 4))
		}
		else
		{
			t0 = !qc::VR_OtherFlags();
			if (QI(t0))
			{
				t1 = (float)((int)self->spawnflags & (int)4.0f);
			}
			if (t0 && t1)
			{
				// self.th_pain = tbaby_mitosis;
				self.set (&qfields::th_pain, G->tbaby_mitosis);
				// self.skin = 1;
				self.set (&qfields::skin, 1.0f);
				// self.health = 60;
				self.set (&qfields::health, 60.0f);
				// else if(!VR_OtherFlags() && (self.spawnflags & 2))
			}
			else
			{
				t0 = !qc::VR_OtherFlags();
				if (QI(t0))
				{
					t1 = (float)((int)self->spawnflags & (int)2.0f);
				}
				if (t0 && t1)
				{
					// self.skin = 0;
					self.set (&qfields::skin, 0.0f);
					// else
					// skillLevel = cvar_hget(cvarh_skill);
				}
				else
				{
					skillLevel = qbi::cvar_hget(G->cvarh_skill);
					// myRand = skillLevel * 0.2;
					myRand = skillLevel * 0.200000003f;
					// myRand = myRand + random();
					myRand = myRand + qbi::random();
					// if(myRand > 0.8 && skillLevel > 1)
					t1 = skillLevel > 1.0f;
					if ((myRand > 0.800000012f) && t1)
					{
						// self.th_pain = tbaby_mitosis;
						self.set (&qfields::th_pain, G->tbaby_mitosis);
						// self.skin = 2;
						self.set (&qfields::skin, 2.0f);
						// self.health = 100;
						self.set (&qfields::health, 100.0f);
						// else if(myRand > 0.5)
					}
					else if (myRand > 0.5f)
					{
						// self.th_pain = tbaby_mitosis;
						self.set (&qfields::th_pain, G->tbaby_mitosis);
						// self.skin = 1;
						self.set (&qfields::skin, 1.0f);
						// self.health = 60;
						self.set (&qfields::health, 60.0f);
						// else
						// self.skin = 0;
					}
					else
					{
						self.set (&qfields::skin, 0.0f);
						// monster_add_to_counter();
					}
				}
			}
		}
	}
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = tarbaby_start;
		self.set (&qfields::use, G->tarbaby_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/tarbaby.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56450, "progs/tarbaby.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 24');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 24.0f));
	// walkmonster_start();
	qc::walkmonster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void tbaby_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_stand1 ();
	QCPP_DONEG();
}
void tbaby_hang1 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_hang1 ();
	QCPP_DONEG();
}
void tbaby_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk1 ();
	QCPP_DONEG();
}
void tbaby_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk2 ();
	QCPP_DONEG();
}
void tbaby_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk3 ();
	QCPP_DONEG();
}
void tbaby_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk4 ();
	QCPP_DONEG();
}
void tbaby_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk5 ();
	QCPP_DONEG();
}
void tbaby_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk6 ();
	QCPP_DONEG();
}
void tbaby_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk7 ();
	QCPP_DONEG();
}
void tbaby_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk8 ();
	QCPP_DONEG();
}
void tbaby_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk9 ();
	QCPP_DONEG();
}
void tbaby_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk10 ();
	QCPP_DONEG();
}
void tbaby_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk11 ();
	QCPP_DONEG();
}
void tbaby_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk12 ();
	QCPP_DONEG();
}
void tbaby_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk13 ();
	QCPP_DONEG();
}
void tbaby_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk14 ();
	QCPP_DONEG();
}
void tbaby_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk15 ();
	QCPP_DONEG();
}
void tbaby_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk16 ();
	QCPP_DONEG();
}
void tbaby_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk17 ();
	QCPP_DONEG();
}
void tbaby_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk18 ();
	QCPP_DONEG();
}
void tbaby_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk19 ();
	QCPP_DONEG();
}
void tbaby_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk20 ();
	QCPP_DONEG();
}
void tbaby_walk21 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk21 ();
	QCPP_DONEG();
}
void tbaby_walk22 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk22 ();
	QCPP_DONEG();
}
void tbaby_walk23 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk23 ();
	QCPP_DONEG();
}
void tbaby_walk24 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk24 ();
	QCPP_DONEG();
}
void tbaby_walk25 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_walk25 ();
	QCPP_DONEG();
}
void tbaby_run1 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run1 ();
	QCPP_DONEG();
}
void tbaby_run2 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run2 ();
	QCPP_DONEG();
}
void tbaby_run3 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run3 ();
	QCPP_DONEG();
}
void tbaby_run4 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run4 ();
	QCPP_DONEG();
}
void tbaby_run5 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run5 ();
	QCPP_DONEG();
}
void tbaby_run6 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run6 ();
	QCPP_DONEG();
}
void tbaby_run7 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run7 ();
	QCPP_DONEG();
}
void tbaby_run8 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run8 ();
	QCPP_DONEG();
}
void tbaby_run9 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run9 ();
	QCPP_DONEG();
}
void tbaby_run10 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run10 ();
	QCPP_DONEG();
}
void tbaby_run11 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run11 ();
	QCPP_DONEG();
}
void tbaby_run12 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run12 ();
	QCPP_DONEG();
}
void tbaby_run13 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run13 ();
	QCPP_DONEG();
}
void tbaby_run14 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run14 ();
	QCPP_DONEG();
}
void tbaby_run15 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run15 ();
	QCPP_DONEG();
}
void tbaby_run16 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run16 ();
	QCPP_DONEG();
}
void tbaby_run17 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run17 ();
	QCPP_DONEG();
}
void tbaby_run18 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run18 ();
	QCPP_DONEG();
}
void tbaby_run19 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run19 ();
	QCPP_DONEG();
}
void tbaby_run20 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run20 ();
	QCPP_DONEG();
}
void tbaby_run21 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run21 ();
	QCPP_DONEG();
}
void tbaby_run22 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run22 ();
	QCPP_DONEG();
}
void tbaby_run23 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run23 ();
	QCPP_DONEG();
}
void tbaby_run24 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run24 ();
	QCPP_DONEG();
}
void tbaby_run25 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_run25 ();
	QCPP_DONEG();
}
void Tar_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::Tar_JumpTouch ();
	QCPP_DONEG();
}
void tbaby_fly1 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_fly1 ();
	QCPP_DONEG();
}
void tbaby_fly2 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_fly2 ();
	QCPP_DONEG();
}
void tbaby_fly3 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_fly3 ();
	QCPP_DONEG();
}
void tbaby_fly4 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_fly4 ();
	QCPP_DONEG();
}
void tbaby_jump1 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_jump1 ();
	QCPP_DONEG();
}
void tbaby_jump2 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_jump2 ();
	QCPP_DONEG();
}
void tbaby_jump3 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_jump3 ();
	QCPP_DONEG();
}
void tbaby_jump4 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_jump4 ();
	QCPP_DONEG();
}
void tbaby_jump5 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_jump5 ();
	QCPP_DONEG();
}
void tbaby_jump6 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_jump6 ();
	QCPP_DONEG();
}
void tbaby_die1 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_die1 ();
	QCPP_DONEG();
}
void tbaby_die2 ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_die2 ();
	QCPP_DONEG();
}
void tbaby_checknew ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_checknew ();
	QCPP_DONEG();
}
void tbaby_mitosis ()
{
	float *const qg = qcvm->globals;
	qc::tbaby_mitosis (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void monster_tarbaby ()
{
	float *const qg = qcvm->globals;
	qc::monster_tarbaby ();
	QCPP_DONEG();
}
} // namespace qct
