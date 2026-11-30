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
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int touch = 42;
constexpr int think = 44;
constexpr int movetype = 8;
constexpr int nextthink = 46;
constexpr int cnt = 519;
constexpr int th_missile = 465;
constexpr int spawnflags = 89;
constexpr int origin_z = 12;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int distance = 539;
constexpr int flags = 76;
constexpr int takedamage = 59;
constexpr int origin = 10;
constexpr int enemy = 75;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_melee = 466;
constexpr int th_die = 468;
constexpr int th_pain = 467;
constexpr int ideal_yaw = 85;
constexpr int yaw_speed = 86;
constexpr int view_ofs = 62;
constexpr int use = 43;
constexpr int pausetime = 515;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int owner = 95;
constexpr int solid = 9;
constexpr int skin = 31;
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
} // namespace

namespace qc
{

// orig_mon_tarbaby.qc:32
void tbaby_stand1 ()
{
	QCPP_ENTERF(6113, 2);
	// void()    tbaby_stand1    =[    $walk1,        tbaby_stand1    ] {ai_stand();};
	QCPP_STATE(0.0f, G->tbaby_stand1);
	QCPP_CALL(363329, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:34
void tbaby_hang1 ()
{
	QCPP_ENTERF(6114, 2);
	// void()    tbaby_hang1        =[    $walk1,        tbaby_hang1    ] {ai_stand();};
	QCPP_STATE(0.0f, G->tbaby_hang1);
	QCPP_CALL(363332, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:36
void tbaby_walk1 ()
{
	QCPP_ENTERF(6115, 2);
	// void()    tbaby_walk1    =[    $walk1,        tbaby_walk2    ] {ai_turn();};
	QCPP_STATE(0.0f, G->tbaby_walk2);
	QCPP_CALL(363335, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:37
void tbaby_walk2 ()
{
	QCPP_ENTERF(6116, 2);
	// void()    tbaby_walk2    =[    $walk2,        tbaby_walk3    ] {ai_turn();};
	QCPP_STATE(1.0f, G->tbaby_walk3);
	QCPP_CALL(363338, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:38
void tbaby_walk3 ()
{
	QCPP_ENTERF(6117, 2);
	// void()    tbaby_walk3    =[    $walk3,        tbaby_walk4    ] {ai_turn();};
	QCPP_STATE(2.0f, G->tbaby_walk4);
	QCPP_CALL(363341, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:39
void tbaby_walk4 ()
{
	QCPP_ENTERF(6118, 2);
	// void()    tbaby_walk4    =[    $walk4,        tbaby_walk5    ] {ai_turn();};
	QCPP_STATE(3.0f, G->tbaby_walk5);
	QCPP_CALL(363344, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:40
void tbaby_walk5 ()
{
	QCPP_ENTERF(6119, 2);
	// void()    tbaby_walk5    =[    $walk5,        tbaby_walk6    ] {ai_turn();};
	QCPP_STATE(4.0f, G->tbaby_walk6);
	QCPP_CALL(363347, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:41
void tbaby_walk6 ()
{
	QCPP_ENTERF(6120, 2);
	// void()    tbaby_walk6    =[    $walk6,        tbaby_walk7    ] {ai_turn();};
	QCPP_STATE(5.0f, G->tbaby_walk7);
	QCPP_CALL(363350, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:42
void tbaby_walk7 ()
{
	QCPP_ENTERF(6121, 2);
	// void()    tbaby_walk7    =[    $walk7,        tbaby_walk8    ] {ai_turn();};
	QCPP_STATE(6.0f, G->tbaby_walk8);
	QCPP_CALL(363353, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:43
void tbaby_walk8 ()
{
	QCPP_ENTERF(6122, 2);
	// void()    tbaby_walk8    =[    $walk8,        tbaby_walk9    ] {ai_turn();};
	QCPP_STATE(7.0f, G->tbaby_walk9);
	QCPP_CALL(363356, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:44
void tbaby_walk9 ()
{
	QCPP_ENTERF(6123, 2);
	// void()    tbaby_walk9    =[    $walk9,        tbaby_walk10    ] {ai_turn();};
	QCPP_STATE(8.0f, G->tbaby_walk10);
	QCPP_CALL(363359, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:45
void tbaby_walk10 ()
{
	QCPP_ENTERF(6124, 2);
	// void()    tbaby_walk10    =[    $walk10,        tbaby_walk11    ] {ai_turn();};
	QCPP_STATE(9.0f, G->tbaby_walk11);
	QCPP_CALL(363362, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:46
void tbaby_walk11 ()
{
	QCPP_ENTERF(6125, 3);
	// void()    tbaby_walk11    =[    $walk11,        tbaby_walk12    ] {ai_walk(2);};
	QCPP_STATE(10.0f, G->tbaby_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363366, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:47
void tbaby_walk12 ()
{
	QCPP_ENTERF(6126, 3);
	// void()    tbaby_walk12    =[    $walk12,        tbaby_walk13    ] {ai_walk(2);};
	QCPP_STATE(11.0f, G->tbaby_walk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363370, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:48
void tbaby_walk13 ()
{
	QCPP_ENTERF(6127, 3);
	// void()    tbaby_walk13    =[    $walk13,        tbaby_walk14    ] {ai_walk(2);};
	QCPP_STATE(12.0f, G->tbaby_walk14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363374, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:49
void tbaby_walk14 ()
{
	QCPP_ENTERF(6128, 3);
	// void()    tbaby_walk14    =[    $walk14,        tbaby_walk15    ] {ai_walk(2);};
	QCPP_STATE(13.0f, G->tbaby_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363378, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:50
void tbaby_walk15 ()
{
	QCPP_ENTERF(6129, 3);
	// void()    tbaby_walk15    =[    $walk15,        tbaby_walk16    ] {ai_walk(2);};
	QCPP_STATE(14.0f, G->tbaby_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363382, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:51
void tbaby_walk16 ()
{
	QCPP_ENTERF(6130, 3);
	// void()    tbaby_walk16    =[    $walk16,        tbaby_walk17    ] {ai_walk(2);};
	QCPP_STATE(15.0f, G->tbaby_walk17);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363386, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:52
void tbaby_walk17 ()
{
	QCPP_ENTERF(6131, 3);
	// void()    tbaby_walk17    =[    $walk17,        tbaby_walk18    ] {ai_walk(2);};
	QCPP_STATE(16.0f, G->tbaby_walk18);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363390, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:53
void tbaby_walk18 ()
{
	QCPP_ENTERF(6132, 3);
	// void()    tbaby_walk18    =[    $walk18,        tbaby_walk19    ] {ai_walk(2);};
	QCPP_STATE(17.0f, G->tbaby_walk19);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363394, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:54
void tbaby_walk19 ()
{
	QCPP_ENTERF(6133, 3);
	// void()    tbaby_walk19    =[    $walk19,        tbaby_walk20    ] {ai_walk(2);};
	QCPP_STATE(18.0f, G->tbaby_walk20);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363398, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:55
void tbaby_walk20 ()
{
	QCPP_ENTERF(6134, 3);
	// void()    tbaby_walk20    =[    $walk20,        tbaby_walk21    ] {ai_walk(2);};
	QCPP_STATE(19.0f, G->tbaby_walk21);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363402, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:56
void tbaby_walk21 ()
{
	QCPP_ENTERF(6135, 3);
	// void()    tbaby_walk21    =[    $walk21,        tbaby_walk22    ] {ai_walk(2);};
	QCPP_STATE(20.0f, G->tbaby_walk22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363406, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:57
void tbaby_walk22 ()
{
	QCPP_ENTERF(6136, 3);
	// void()    tbaby_walk22    =[    $walk22,        tbaby_walk23    ] {ai_walk(2);};
	QCPP_STATE(21.0f, G->tbaby_walk23);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363410, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:58
void tbaby_walk23 ()
{
	QCPP_ENTERF(6137, 3);
	// void()    tbaby_walk23    =[    $walk23,        tbaby_walk24    ] {ai_walk(2);};
	QCPP_STATE(22.0f, G->tbaby_walk24);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363414, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:59
void tbaby_walk24 ()
{
	QCPP_ENTERF(6138, 3);
	// void()    tbaby_walk24    =[    $walk24,        tbaby_walk25    ] {ai_walk(2);};
	QCPP_STATE(23.0f, G->tbaby_walk25);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363418, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:60
void tbaby_walk25 ()
{
	QCPP_ENTERF(6139, 3);
	// void()    tbaby_walk25    =[    $walk25,        tbaby_walk1    ] {ai_walk(2);};
	QCPP_STATE(24.0f, G->tbaby_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363422, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:62
void tbaby_run1 ()
{
	QCPP_ENTERF(6140, 2);
	// void()    tbaby_run1    =[    $run1,        tbaby_run2    ] {ai_face();};
	QCPP_STATE(25.0f, G->tbaby_run2);
	QCPP_CALL(363425, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:63
void tbaby_run2 ()
{
	QCPP_ENTERF(6141, 2);
	// void()    tbaby_run2    =[    $run2,        tbaby_run3    ] {ai_face();};
	QCPP_STATE(26.0f, G->tbaby_run3);
	QCPP_CALL(363428, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:64
void tbaby_run3 ()
{
	QCPP_ENTERF(6142, 2);
	// void()    tbaby_run3    =[    $run3,        tbaby_run4    ] {ai_face();};
	QCPP_STATE(27.0f, G->tbaby_run4);
	QCPP_CALL(363431, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:65
void tbaby_run4 ()
{
	QCPP_ENTERF(6143, 2);
	// void()    tbaby_run4    =[    $run4,        tbaby_run5    ] {ai_face();};
	QCPP_STATE(28.0f, G->tbaby_run5);
	QCPP_CALL(363434, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:66
void tbaby_run5 ()
{
	QCPP_ENTERF(6144, 2);
	// void()    tbaby_run5    =[    $run5,        tbaby_run6    ] {ai_face();};
	QCPP_STATE(29.0f, G->tbaby_run6);
	QCPP_CALL(363437, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:67
void tbaby_run6 ()
{
	QCPP_ENTERF(6145, 2);
	// void()    tbaby_run6    =[    $run6,        tbaby_run7    ] {ai_face();};
	QCPP_STATE(30.0f, G->tbaby_run7);
	QCPP_CALL(363440, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:68
void tbaby_run7 ()
{
	QCPP_ENTERF(6146, 2);
	// void()    tbaby_run7    =[    $run7,        tbaby_run8    ] {ai_face();};
	QCPP_STATE(31.0f, G->tbaby_run8);
	QCPP_CALL(363443, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:69
void tbaby_run8 ()
{
	QCPP_ENTERF(6147, 2);
	// void()    tbaby_run8    =[    $run8,        tbaby_run9    ] {ai_face();};
	QCPP_STATE(32.0f, G->tbaby_run9);
	QCPP_CALL(363446, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:70
void tbaby_run9 ()
{
	QCPP_ENTERF(6148, 2);
	// void()    tbaby_run9    =[    $run9,        tbaby_run10    ] {ai_face();};
	QCPP_STATE(33.0f, G->tbaby_run10);
	QCPP_CALL(363449, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:71
void tbaby_run10 ()
{
	QCPP_ENTERF(6149, 2);
	// void()    tbaby_run10    =[    $run10,        tbaby_run11    ] {ai_face();};
	QCPP_STATE(34.0f, G->tbaby_run11);
	QCPP_CALL(363452, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:72
void tbaby_run11 ()
{
	QCPP_ENTERF(6150, 3);
	// void()    tbaby_run11    =[    $run11,        tbaby_run12    ] {ai_run(2);};
	QCPP_STATE(35.0f, G->tbaby_run12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363456, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:73
void tbaby_run12 ()
{
	QCPP_ENTERF(6151, 3);
	// void()    tbaby_run12    =[    $run12,        tbaby_run13    ] {ai_run(2);};
	QCPP_STATE(36.0f, G->tbaby_run13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363460, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:74
void tbaby_run13 ()
{
	QCPP_ENTERF(6152, 3);
	// void()    tbaby_run13    =[    $run13,        tbaby_run14    ] {ai_run(2);};
	QCPP_STATE(37.0f, G->tbaby_run14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363464, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:75
void tbaby_run14 ()
{
	QCPP_ENTERF(6153, 3);
	// void()    tbaby_run14    =[    $run14,        tbaby_run15    ] {ai_run(2);};
	QCPP_STATE(38.0f, G->tbaby_run15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363468, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:76
void tbaby_run15 ()
{
	QCPP_ENTERF(6154, 3);
	// void()    tbaby_run15    =[    $run15,        tbaby_run16    ] {ai_run(2);};
	QCPP_STATE(39.0f, G->tbaby_run16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363472, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:77
void tbaby_run16 ()
{
	QCPP_ENTERF(6155, 3);
	// void()    tbaby_run16    =[    $run16,        tbaby_run17    ] {ai_run(2);};
	QCPP_STATE(40.0f, G->tbaby_run17);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363476, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:78
void tbaby_run17 ()
{
	QCPP_ENTERF(6156, 3);
	// void()    tbaby_run17    =[    $run17,        tbaby_run18    ] {ai_run(2);};
	QCPP_STATE(41.0f, G->tbaby_run18);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363480, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:79
void tbaby_run18 ()
{
	QCPP_ENTERF(6157, 3);
	// void()    tbaby_run18    =[    $run18,        tbaby_run19    ] {ai_run(2);};
	QCPP_STATE(42.0f, G->tbaby_run19);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363484, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:80
void tbaby_run19 ()
{
	QCPP_ENTERF(6158, 3);
	// void()    tbaby_run19    =[    $run19,        tbaby_run20    ] {ai_run(2);};
	QCPP_STATE(43.0f, G->tbaby_run20);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363488, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:81
void tbaby_run20 ()
{
	QCPP_ENTERF(6159, 3);
	// void()    tbaby_run20    =[    $run20,        tbaby_run21    ] {ai_run(2);};
	QCPP_STATE(44.0f, G->tbaby_run21);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363492, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:82
void tbaby_run21 ()
{
	QCPP_ENTERF(6160, 3);
	// void()    tbaby_run21    =[    $run21,        tbaby_run22    ] {ai_run(2);};
	QCPP_STATE(45.0f, G->tbaby_run22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363496, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:83
void tbaby_run22 ()
{
	QCPP_ENTERF(6161, 3);
	// void()    tbaby_run22    =[    $run22,        tbaby_run23    ] {ai_run(2);};
	QCPP_STATE(46.0f, G->tbaby_run23);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363500, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:84
void tbaby_run23 ()
{
	QCPP_ENTERF(6162, 3);
	// void()    tbaby_run23    =[    $run23,        tbaby_run24    ] {ai_run(2);};
	QCPP_STATE(47.0f, G->tbaby_run24);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363504, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:85
void tbaby_run24 ()
{
	QCPP_ENTERF(6163, 3);
	// void()    tbaby_run24    =[    $run24,        tbaby_run25    ] {ai_run(2);};
	QCPP_STATE(48.0f, G->tbaby_run25);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363508, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:86
void tbaby_run25 ()
{
	QCPP_ENTERF(6164, 3);
	// void()    tbaby_run25    =[    $run25,        tbaby_run1    ] {ai_run(2);};
	QCPP_STATE(49.0f, G->tbaby_run1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(363512, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:92
void Tar_JumpTouch ()
{
	QCPP_ENTERF(6165, 3);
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
			qc::T_Damage(G->other, G->self, G->self, ldmg);
			// if(VR_Leap_BlowEnded())
			t0 = qc::VR_Leap_BlowEnded() != 0.0f;
			if (QI(t0))
			{
				// return; // a parry owns the recovery think, its death its dying (VR_Leap_BlowEnded)
				QCPP_LEAVE(); return;
			}
			// sound(self, CHAN_WEAPON, "blob/hit1.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->TRUE_, QSTR(62045, "blob/hit1.wav"), 1.0f, G->TRUE_);
		}
		// else
		// sound(self, CHAN_WEAPON, "blob/land1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->TRUE_, QSTR(62046, "blob/land1.wav"), 1.0f, G->TRUE_);
		// if(!checkbottom(self))
	}
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = SUB_Null;
			QSETI(G->self, fld::touch, 363560, G->SUB_Null);
			// self.think = tbaby_run1;
			QSETI(G->self, fld::think, 363562, G->tbaby_run1);
			// self.movetype = MOVETYPE_STEP;
			QSETF(G->self, fld::movetype, 363564, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.nextthink = time + 0.1;
			QSETF(G->self, fld::nextthink, 363567, G->time + 0.100000001f);
		}
		// return;    // not on ground yet
		QCPP_LEAVE(); return;
	}
	// self.touch = SUB_Null;
	QSETI(G->self, fld::touch, 363570, G->SUB_Null);
	// self.think = tbaby_jump1;
	QSETI(G->self, fld::think, 363572, G->tbaby_jump1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 363575, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:136
void tbaby_fly1 ()
{
	QCPP_ENTERF(6166, 2);
	// void()    tbaby_fly1        =[    $fly1,    tbaby_fly2    ] {};
	QCPP_STATE(56.0f, G->tbaby_fly2);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:137
void tbaby_fly2 ()
{
	QCPP_ENTERF(6167, 2);
	// void()    tbaby_fly2        =[    $fly2,    tbaby_fly3    ] {};
	QCPP_STATE(57.0f, G->tbaby_fly3);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:138
void tbaby_fly3 ()
{
	QCPP_ENTERF(6168, 2);
	// void()    tbaby_fly3        =[    $fly3,    tbaby_fly4    ] {};
	QCPP_STATE(58.0f, G->tbaby_fly4);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:139
void tbaby_fly4 ()
{
	QCPP_ENTERF(6169, 8);
	// void()    tbaby_fly4        =[    $fly4,    tbaby_fly1    ] {
	QCPP_STATE(59.0f, G->tbaby_fly1);
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 363587, E(G->self)->cnt + 1.0f);
	// if(self.cnt == 4)
	if (E(G->self)->cnt == 4.0f)
	{
		// tbaby_jump5();
		qc::tbaby_jump5();
	}
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:148
void tbaby_jump1 ()
{
	QCPP_ENTERF(6170, 2);
	// void()    tbaby_jump1        =[    $jump1,    tbaby_jump2        ] {ai_face();};
	QCPP_STATE(50.0f, G->tbaby_jump2);
	QCPP_CALL(363595, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:149
void tbaby_jump2 ()
{
	QCPP_ENTERF(6171, 2);
	// void()    tbaby_jump2        =[    $jump2,    tbaby_jump3        ] {ai_face();};
	QCPP_STATE(51.0f, G->tbaby_jump3);
	QCPP_CALL(363598, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:150
void tbaby_jump3 ()
{
	QCPP_ENTERF(6172, 2);
	// void()    tbaby_jump3        =[    $jump3,    tbaby_jump4        ] {ai_face();};
	QCPP_STATE(52.0f, G->tbaby_jump4);
	QCPP_CALL(363601, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:151
void tbaby_jump4 ()
{
	QCPP_ENTERF(6173, 2);
	// void()    tbaby_jump4        =[    $jump4,    tbaby_jump5        ] {ai_face();};
	QCPP_STATE(53.0f, G->tbaby_jump5);
	QCPP_CALL(363604, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:152
void tbaby_jump5 ()
{
	QCPP_ENTERF(6174, 2);
	float t2 = F(86279); // (read before written on a path: the VM's slot)
	float t1;
	glm::vec3 power;
	// void()    tbaby_jump5        =[    $jump5,    tbaby_jump6        ]
	QCPP_STATE(54.0f, G->tbaby_jump6);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_LIVID))){
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_))
	{
		// self.th_missile = tbaby_jump1; //Reset
		QSETI(G->self, fld::th_missile, 363614, G->tbaby_jump1);
		// self.spawnflags = self.spawnflags - SPAWNFLAG_TBABY_LIVID;
		QSETF(G->self, fld::spawnflags, 363618, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	}
	// self.movetype = MOVETYPE_BOUNCE;
	QSETF(G->self, fld::movetype, 363620, G->MOVETYPE_BOUNCE_);
	// self.touch = Tar_JumpTouch;
	QSETI(G->self, fld::touch, 363622, G->Tar_JumpTouch);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.origin_z = self.origin_z + 1;
	t2 = QF(QCPP_ADDRESS(G->self, fld::origin_z, 363628));
	QCPP_STOREP(QI(t2), QI(E(G->self)->origin.z + 1.0f));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_HIPHOP))){// Makes it start off by jumping really high the first time
	t1 = !qc::VR_OtherFlags();
	if (QI(t1))
	{
		t2 = (float)((int)E(G->self)->spawnflags & (int)G->FL_ONGROUND_);
	}
	if (t1 && t2)
	{
		// self.velocity = v_forward * 150 + '0 0 700';
		QSETV3(G->self, fld::velocity, 363639, (G->v_forward * 150.0f) + glm::vec3(0.0f, 0.0f, 700.0f));
		// self.spawnflags = self.spawnflags - SPAWNFLAG_TBABY_HIPHOP;
		QSETF(G->self, fld::spawnflags, 363643, E(G->self)->spawnflags - G->FL_ONGROUND_);
		// }else{
		// power = '0 0 0' ;
	}
	else
	{
		power = glm::vec3(0.0f, 0.0f, 0.0f);
		// power_z = self.distance;
		power.z = E(G->self)->distance;
		// self.velocity = v_forward * 600 + power;
		QSETV3(G->self, fld::velocity, 363650, (G->v_forward * 600.0f) + power);
		// self.velocity_z = self.velocity_z + random()*150;
		t1 = E(G->self)->velocity.z;
		t2 = qbi::random() * 150.0f;
		t1 = t1 + t2;
		QSETF(G->self, fld::velocity_z, 363656, t1);
		// self.distance = 200;
		QSETF(G->self, fld::distance, 363658, 200.0f);
		// self.velocity_z = self.velocity_z + random()*150;
	}
	t1 = E(G->self)->velocity.z;
	t2 = qbi::random() * 150.0f;
	t1 = t1 + t2;
	QSETF(G->self, fld::velocity_z, 363664, t1);
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - FL_ONGROUND;
		QSETF(G->self, fld::flags, 363672, E(G->self)->flags - G->FL_ONGROUND_);
	}
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 363674, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:183
void tbaby_jump6 ()
{
	QCPP_ENTERF(6175, 2);
	// void()    tbaby_jump6    =[    $jump6,tbaby_fly1    ] {};
	QCPP_STATE(55.0f, G->tbaby_fly1);
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:189
void tbaby_die1 ()
{
	QCPP_ENTERF(6176, 4);
	// void()    tbaby_die1    =[    $exp,        tbaby_die2    ] {
	QCPP_STATE(60.0f, G->tbaby_die2);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 363680, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:192
void tbaby_die2 ()
{
	QCPP_ENTERF(6177, 6);
	glm::vec3 v0, v1;
	// void()    tbaby_die2    =[    $exp,        tbaby_run1    ]
	QCPP_STATE(60.0f, G->tbaby_run1);
	// T_RadiusDamage(self, self, 120, world);
	qc::T_RadiusDamage(G->self, G->self, 120.0f, G->world);
	// sound(self, CHAN_VOICE, "blob/death1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62050, "blob/death1.wav"), 1.0f, G->TRUE_);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	QSETV3(G->self, fld::origin, 363700, v0 - v1);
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
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:211
void tbaby_checknew ()
{
	QCPP_ENTERF(6178, 3);
	float t0;
	int t1;
	// if(!walkmove(0,0))
	t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f);
	if (!QI(t0))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.enemy = self.enemy;
	QSETI(G->self, fld::enemy, 363723, E(G->self)->enemy);
	// self.th_stand = tbaby_stand1;
	QSETI(G->self, fld::th_stand, 363725, G->tbaby_stand1);
	// self.th_walk = tbaby_walk1;
	QSETI(G->self, fld::th_walk, 363727, G->tbaby_walk1);
	// self.th_run = tbaby_run1;
	QSETI(G->self, fld::th_run, 363729, G->tbaby_run1);
	// self.th_missile = tbaby_jump1;
	QSETI(G->self, fld::th_missile, 363731, G->tbaby_jump1);
	// self.th_melee = tbaby_jump1;
	QSETI(G->self, fld::th_melee, 363733, G->tbaby_jump1);
	// self.th_die = tbaby_die1;
	QSETI(G->self, fld::th_die, 363735, G->tbaby_die1);
	// self.origin_z = self.origin_z + 1;      // raise off floor a bit
	QSETF(G->self, fld::origin_z, 363739, E(G->self)->origin.z + 1.0f);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if(!walkmove(0,0))
	t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f);
	if (!QI(t0))
	{
		// self.owner.th_pain = tbaby_mitosis;
		QSETI(E(G->self)->owner, fld::th_pain, 363748, G->tbaby_mitosis);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 363753, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles * '0 1 0';
	QSETF(G->self, fld::ideal_yaw, 363757, qdot(E(G->self)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// if(!self.yaw_speed)
	if (!QI(E(G->self)->yaw_speed))
	{
		// self.yaw_speed = 20;
		QSETF(G->self, fld::yaw_speed, 363761, 20.0f);
	}
	// self.view_ofs = '0 0 25';
	QSETV3(G->self, fld::view_ofs, 363763, glm::vec3(0.0f, 0.0f, 25.0f));
	// self.use = monster_use;
	QSETI(G->self, fld::use, 363765, G->monster_use);
	// self.flags = self.flags | FL_MONSTER;
	QSETF(G->self, fld::flags, 363769, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.pausetime = 99999999;
	QSETF(G->self, fld::pausetime, 363771, 100000000.0f);
	// self.th_stand ();
	QCALLD(E(G->self)->th_stand);
	// self.nextthink = self.nextthink + random()*0.5;
	t0 = E(G->self)->nextthink;
	t1 = QI(qbi::random() * 0.5f);
	t0 = t0 + QF(t1);
	QSETF(G->self, fld::nextthink, 363779, t0);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// WriteByte(MSG_BROADCAST, SVC_UPDATESTAT);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteLong (MSG_BROADCAST, total_monsters);
	qc::WriteLong(G->cVR_OffHand, G->total_monsters);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_tarbaby.qc:254
void tbaby_mitosis (int, float)
{
	QCPP_ENTERF(6179, 1);
	float t0;
	int newSpawn;
	// if(random() < 0.35)
	t0 = qbi::random() < 0.349999994f;
	if (QI(t0))
	{
		// newSpawn = spawn();
		newSpawn = QBUILTINI(qb::spawn);
		// newSpawn.classname = self.classname;
		QSETI(newSpawn, fld::classname, 363798, E(G->self)->classname);
		// newSpawn.movetype = MOVETYPE_STEP;
		QSETF(newSpawn, fld::movetype, 363800, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setsize(newSpawn, '-16 -16 -24', '16 16 40');
		QBUILTIN(qb::setsize, newSpawn, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
		// newSpawn.health = 80;
		QSETF(newSpawn, fld::health, 363806, 80.0f);
		// if(self.skin == 1)
		if (E(G->self)->skin == 1.0f)
		{
			// newSpawn.health = 60;
			QSETF(newSpawn, fld::health, 363811, 60.0f);
			// else if(self.skin == 2)
		}
		else if (E(G->self)->skin == 2.0f)
		{
			// newSpawn.health = 100;
			QSETF(newSpawn, fld::health, 363817, 100.0f);
		}
		// newSpawn.owner = self;
		QSETI(newSpawn, fld::owner, 363819, G->self);
		// self.th_pain = SUB_NullPain;
		QSETI(G->self, fld::th_pain, 363821, G->SUB_NullPain);
		// setmodel(newSpawn, "progs/tarbaby.mdl");
		QBUILTIN(qb::setmodel, newSpawn, QSTR(56450, "progs/tarbaby.mdl"));
		// newSpawn.solid = SOLID_SLIDEBOX;
		QSETF(newSpawn, fld::solid, 363826, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// newSpawn.skin = self.skin;
		QSETF(newSpawn, fld::skin, 363829, E(G->self)->skin);
		// setorigin(newSpawn, self.origin);
		QBUILTIN(qb::setorigin, newSpawn, E(G->self)->origin);
		// newSpawn.think = tbaby_checknew;
		QSETI(newSpawn, fld::think, 363834, G->tbaby_checknew);
		// newSpawn.nextthink = time + 0.5;
		QSETF(newSpawn, fld::nextthink, 363837, G->time + 0.5f);
		// sound(newSpawn, CHAN_VOICE, VR_SoundOr("blob/mytosis.wav", "blob/sight1.wav", "sound/blob/mytosis.wav"), 1, ATTN_NORM);
		I(OFS_RETURN) = qc::VR_SoundOr(QSTR(62051, "blob/mytosis.wav"), QSTR(53641, "blob/sight1.wav"), QSTR(62052, "sound/blob/mytosis.wav"));
		qc::sound(newSpawn, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_tarbaby (1 0 0) (-16 -16 -24) (16 16 24) Ambush Blue Green Spots
The Spawn (and hellspawn)

The spawn type is random by default.
If you want a specific type, select "Blue", "Green", or "Spots".
*/
// orig_mon_tarbaby.qc:291
void monster_tarbaby ()
{
	QCPP_ENTERF(6180, 1);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float myRand, skillLevel, t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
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
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(G->self)->cnt;
	}
	if (t0 && t1)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 363886, -1.0f);
	}
	// self.health = 80;
	QSETF(G->self, fld::health, 363888, 80.0f);
	// self.th_stand = tbaby_stand1;
	QSETI(G->self, fld::th_stand, 363890, G->tbaby_stand1);
	// self.th_walk = tbaby_walk1;
	QSETI(G->self, fld::th_walk, 363892, G->tbaby_walk1);
	// self.th_run = tbaby_run1;
	QSETI(G->self, fld::th_run, 363894, G->tbaby_run1);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_LIVID))) { self.th_missile = tbaby_jump5; } // Really go flying
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	}
	if (t0 && t1)
	{
		QSETI(G->self, fld::th_missile, 363903, G->tbaby_jump5);
		// else                                        { self.th_missile = tbaby_jump1; }
	}
	else
	{
		QSETI(G->self, fld::th_missile, 363906, G->tbaby_jump1);
		// self.th_melee = tbaby_jump1;
	}
	QSETI(G->self, fld::th_melee, 363908, G->tbaby_jump1);
	// self.th_die = tbaby_die1;
	QSETI(G->self, fld::th_die, 363910, G->tbaby_die1);
	// if(MG_WorldCampaign())
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (QI(t0))
	{
		// self.skin = 0;
		QSETF(G->self, fld::skin, 363915, 0.0f);
		// else if(!VR_OtherFlags() && (self.spawnflags & 8))
	}
	else
	{
		t0 = !qc::VR_OtherFlags();
		if (QI(t0))
		{
			t1 = (float)((int)E(G->self)->spawnflags & (int)8.0f);
		}
		if (t0 && t1)
		{
			// self.th_pain = tbaby_mitosis;
			QSETI(G->self, fld::th_pain, 363925, G->tbaby_mitosis);
			// self.skin = 2;
			QSETF(G->self, fld::skin, 363927, 2.0f);
			// self.health = 100;
			QSETF(G->self, fld::health, 363929, 100.0f);
			// else if(!VR_OtherFlags() && (self.spawnflags & 4))
		}
		else
		{
			t0 = !qc::VR_OtherFlags();
			if (QI(t0))
			{
				t1 = (float)((int)E(G->self)->spawnflags & (int)4.0f);
			}
			if (t0 && t1)
			{
				// self.th_pain = tbaby_mitosis;
				QSETI(G->self, fld::th_pain, 363939, G->tbaby_mitosis);
				// self.skin = 1;
				QSETF(G->self, fld::skin, 363941, 1.0f);
				// self.health = 60;
				QSETF(G->self, fld::health, 363943, 60.0f);
				// else if(!VR_OtherFlags() && (self.spawnflags & 2))
			}
			else
			{
				t0 = !qc::VR_OtherFlags();
				if (QI(t0))
				{
					t1 = (float)((int)E(G->self)->spawnflags & (int)2.0f);
				}
				if (t0 && t1)
				{
					// self.skin = 0;
					QSETF(G->self, fld::skin, 363953, 0.0f);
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
						QSETI(G->self, fld::th_pain, 363966, G->tbaby_mitosis);
						// self.skin = 2;
						QSETF(G->self, fld::skin, 363968, 2.0f);
						// self.health = 100;
						QSETF(G->self, fld::health, 363970, 100.0f);
						// else if(myRand > 0.5)
					}
					else if (myRand > 0.5f)
					{
						// self.th_pain = tbaby_mitosis;
						QSETI(G->self, fld::th_pain, 363975, G->tbaby_mitosis);
						// self.skin = 1;
						QSETF(G->self, fld::skin, 363977, 1.0f);
						// self.health = 60;
						QSETF(G->self, fld::health, 363979, 60.0f);
						// else
						// self.skin = 0;
					}
					else
					{
						QSETF(G->self, fld::skin, 363982, 0.0f);
						// monster_add_to_counter();
					}
				}
			}
		}
	}
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = tarbaby_start;
		QSETI(G->self, fld::use, 363992, G->tarbaby_start);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 363995, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 363997, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/tarbaby.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56450, "progs/tarbaby.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 24');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 24.0f));
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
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
