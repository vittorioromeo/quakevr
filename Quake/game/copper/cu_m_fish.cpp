// cu_m_fish.cpp -- the game code of QuakeC's copper/cu_m_fish.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_fish.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_fish.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_customflags = 4335;
} // namespace fld
namespace qb
{
constexpr int particle = 42;
constexpr int remove = 14;
constexpr int pointcontents = 36;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_model2 = 51;
constexpr int precache_model = 19;
constexpr int precache_sound2 = 52;
constexpr int setorigin = 3;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_f_stand1 = 24117;
constexpr int cu_f_stand2 = 24118;
constexpr int cu_f_stand3 = 24119;
constexpr int cu_f_stand4 = 24120;
constexpr int cu_f_stand5 = 24121;
constexpr int cu_f_stand6 = 24122;
constexpr int cu_f_stand7 = 24123;
constexpr int cu_f_stand8 = 24124;
constexpr int cu_f_stand9 = 24125;
constexpr int cu_f_stand10 = 24126;
constexpr int cu_f_stand11 = 24127;
constexpr int cu_f_stand12 = 24128;
constexpr int cu_f_stand13 = 24129;
constexpr int cu_f_stand14 = 24130;
constexpr int cu_f_stand15 = 24131;
constexpr int cu_f_stand16 = 24132;
constexpr int cu_f_stand17 = 24133;
constexpr int cu_f_stand18 = 24134;
constexpr int cu_f_walk1 = 24135;
constexpr int cu_f_walk2 = 24136;
constexpr int cu_f_walk3 = 24137;
constexpr int cu_f_walk4 = 24138;
constexpr int cu_f_walk5 = 24139;
constexpr int cu_f_walk6 = 24140;
constexpr int cu_f_walk7 = 24141;
constexpr int cu_f_walk8 = 24142;
constexpr int cu_f_walk9 = 24143;
constexpr int cu_f_walk10 = 24144;
constexpr int cu_f_walk11 = 24145;
constexpr int cu_f_walk12 = 24146;
constexpr int cu_f_walk13 = 24147;
constexpr int cu_f_walk14 = 24148;
constexpr int cu_f_walk15 = 24149;
constexpr int cu_f_walk16 = 24150;
constexpr int cu_f_walk17 = 24151;
constexpr int cu_f_walk18 = 24152;
constexpr int cu_f_run1 = 24153;
constexpr int cu_f_run2 = 24154;
constexpr int cu_f_run3 = 24155;
constexpr int cu_f_run4 = 24156;
constexpr int cu_f_run5 = 24157;
constexpr int cu_f_run6 = 24158;
constexpr int cu_f_run7 = 24159;
constexpr int cu_f_run8 = 24160;
constexpr int cu_f_run9 = 24161;
constexpr int cu_fish_melee = 24162;
constexpr int cu_fish_checkdash = 24163;
constexpr int cu_fish_checkcontinuedash = 24164;
constexpr int cu_f_dash = 24165;
constexpr int cu_f_dash1 = 24166;
constexpr int cu_f_dash2 = 24167;
constexpr int cu_f_dash3 = 24168;
constexpr int cu_f_dash4 = 24169;
constexpr int cu_f_dash5 = 24170;
constexpr int cu_f_dash6 = 24171;
constexpr int cu_f_dash7 = 24172;
constexpr int cu_f_attack = 24173;
constexpr int cu_f_attack1 = 24174;
constexpr int cu_f_attack2 = 24175;
constexpr int cu_f_attack3 = 24176;
constexpr int cu_f_attack4 = 24177;
constexpr int cu_f_attack5 = 24178;
constexpr int cu_f_attack6 = 24179;
constexpr int cu_f_attack7 = 24180;
constexpr int cu_f_attack8 = 24181;
constexpr int cu_f_attack9 = 24182;
constexpr int cu_f_attack10 = 24183;
constexpr int cu_f_attack11 = 24184;
constexpr int cu_f_attack12 = 24185;
constexpr int cu_f_attack13 = 24186;
constexpr int cu_f_attack14 = 24187;
constexpr int cu_f_attack15 = 24188;
constexpr int cu_f_attack16 = 24189;
constexpr int cu_f_attack17 = 24190;
constexpr int cu_f_attack18 = 24191;
constexpr int cu_f_death1 = 24192;
constexpr int cu_f_death2 = 24193;
constexpr int cu_f_death3 = 24194;
constexpr int cu_f_death4 = 24195;
constexpr int cu_f_death5 = 24196;
constexpr int cu_f_death6 = 24197;
constexpr int cu_f_death7 = 24198;
constexpr int cu_f_death8 = 24199;
constexpr int cu_f_death9 = 24200;
constexpr int cu_f_death10 = 24201;
constexpr int cu_f_death11 = 24202;
constexpr int cu_f_death12 = 24203;
constexpr int cu_f_death13 = 24204;
constexpr int cu_f_death14 = 24205;
constexpr int cu_f_death15 = 24206;
constexpr int cu_f_death16 = 24207;
constexpr int cu_f_death17 = 24208;
constexpr int cu_f_death18 = 24209;
constexpr int cu_f_death19 = 24210;
constexpr int cu_f_death20 = 24211;
constexpr int cu_f_death21 = 24212;
constexpr int cu_f_pain1 = 24213;
constexpr int cu_f_pain2 = 24214;
constexpr int cu_f_pain3 = 24215;
constexpr int cu_f_pain4 = 24216;
constexpr int cu_f_pain5 = 24217;
constexpr int cu_f_pain6 = 24218;
constexpr int cu_f_pain7 = 24219;
constexpr int cu_f_pain8 = 24220;
constexpr int cu_f_pain9 = 24221;
constexpr int cu_fish_pain = 24222;
constexpr int cu_fish_throwgib = 24223;
constexpr int cu_fish_gib = 24224;
constexpr int cu_fish_die = 24225;
constexpr int cu_fish_check_attack = 24226;
constexpr int cu_monster_fish_spawn = 24227;
constexpr int cu_monster_fish_spawner = 24228;
constexpr int cu_monster_fish = 24229;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_m_fish.qc:33
void cu_f_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand1, 2);
	// void() cu_f_stand1 =[ $swim1, cu_f_stand2 ] {cu_ai_stand();}
	QCPP_STATE(39.0f, G->cu_f_stand2);
	QCPP_CALL(824459, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:34
void cu_f_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand2, 2);
	// void() cu_f_stand2 =[ $swim2, cu_f_stand3 ] {cu_ai_stand();}
	QCPP_STATE(40.0f, G->cu_f_stand3);
	QCPP_CALL(824462, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:35
void cu_f_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand3, 2);
	// void() cu_f_stand3 =[ $swim3, cu_f_stand4 ] {cu_ai_stand();}
	QCPP_STATE(41.0f, G->cu_f_stand4);
	QCPP_CALL(824465, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:36
void cu_f_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand4, 2);
	// void() cu_f_stand4 =[ $swim4, cu_f_stand5 ] {cu_ai_stand();}
	QCPP_STATE(42.0f, G->cu_f_stand5);
	QCPP_CALL(824468, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:37
void cu_f_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand5, 2);
	// void() cu_f_stand5 =[ $swim5, cu_f_stand6 ] {cu_ai_stand();}
	QCPP_STATE(43.0f, G->cu_f_stand6);
	QCPP_CALL(824471, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:38
void cu_f_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand6, 2);
	// void() cu_f_stand6 =[ $swim6, cu_f_stand7 ] {cu_ai_stand();}
	QCPP_STATE(44.0f, G->cu_f_stand7);
	QCPP_CALL(824474, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:39
void cu_f_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand7, 2);
	// void() cu_f_stand7 =[ $swim7, cu_f_stand8 ] {cu_ai_stand();}
	QCPP_STATE(45.0f, G->cu_f_stand8);
	QCPP_CALL(824477, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:40
void cu_f_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand8, 2);
	// void() cu_f_stand8 =[ $swim8, cu_f_stand9 ] {cu_ai_stand();}
	QCPP_STATE(46.0f, G->cu_f_stand9);
	QCPP_CALL(824480, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:41
void cu_f_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand9, 2);
	// void() cu_f_stand9 =[ $swim9, cu_f_stand10 ] {cu_ai_stand();}
	QCPP_STATE(47.0f, G->cu_f_stand10);
	QCPP_CALL(824483, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:42
void cu_f_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand10, 2);
	// void() cu_f_stand10 =[ $swim10, cu_f_stand11 ] {cu_ai_stand();}
	QCPP_STATE(48.0f, G->cu_f_stand11);
	QCPP_CALL(824486, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:43
void cu_f_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand11, 2);
	// void() cu_f_stand11 =[ $swim11, cu_f_stand12 ] {cu_ai_stand();}
	QCPP_STATE(49.0f, G->cu_f_stand12);
	QCPP_CALL(824489, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:44
void cu_f_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand12, 2);
	// void() cu_f_stand12 =[ $swim12, cu_f_stand13 ] {cu_ai_stand();}
	QCPP_STATE(50.0f, G->cu_f_stand13);
	QCPP_CALL(824492, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:45
void cu_f_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand13, 2);
	// void() cu_f_stand13 =[ $swim13, cu_f_stand14 ] {cu_ai_stand();}
	QCPP_STATE(51.0f, G->cu_f_stand14);
	QCPP_CALL(824495, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:46
void cu_f_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand14, 2);
	// void() cu_f_stand14 =[ $swim14, cu_f_stand15 ] {cu_ai_stand();}
	QCPP_STATE(52.0f, G->cu_f_stand15);
	QCPP_CALL(824498, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:47
void cu_f_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand15, 2);
	// void() cu_f_stand15 =[ $swim15, cu_f_stand16 ] {cu_ai_stand();}
	QCPP_STATE(53.0f, G->cu_f_stand16);
	QCPP_CALL(824501, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:48
void cu_f_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand16, 2);
	// void() cu_f_stand16 =[ $swim16, cu_f_stand17 ] {cu_ai_stand();}
	QCPP_STATE(54.0f, G->cu_f_stand17);
	QCPP_CALL(824504, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:49
void cu_f_stand17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand17, 2);
	// void() cu_f_stand17 =[ $swim17, cu_f_stand18 ] {cu_ai_stand();}
	QCPP_STATE(55.0f, G->cu_f_stand18);
	QCPP_CALL(824507, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:50
void cu_f_stand18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_stand18, 2);
	// void() cu_f_stand18 =[ $swim18, cu_f_stand1 ] {cu_ai_stand();}
	QCPP_STATE(56.0f, G->cu_f_stand1);
	QCPP_CALL(824510, 0, qct::cu_ai_stand);
}

// copper/cu_m_fish.qc:52
void cu_f_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk1, 3);
	// void() cu_f_walk1 =[ $swim1, cu_f_walk2 ] {cu_ai_walk(5);}
	QCPP_STATE(39.0f, G->cu_f_walk2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(824514, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:53
void cu_f_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk2, 3);
	// void() cu_f_walk2 =[ $swim2, cu_f_walk3 ] {cu_ai_walk(6);}
	QCPP_STATE(40.0f, G->cu_f_walk3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824518, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:54
void cu_f_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk3, 3);
	// void() cu_f_walk3 =[ $swim3, cu_f_walk4 ] {cu_ai_walk(7);}
	QCPP_STATE(41.0f, G->cu_f_walk4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(824522, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:55
void cu_f_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk4, 3);
	// void() cu_f_walk4 =[ $swim4, cu_f_walk5 ] {cu_ai_walk(8);}
	QCPP_STATE(42.0f, G->cu_f_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(824526, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:56
void cu_f_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk5, 3);
	// void() cu_f_walk5 =[ $swim5, cu_f_walk6 ] {cu_ai_walk(9);}
	QCPP_STATE(43.0f, G->cu_f_walk6);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(824530, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:57
void cu_f_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk6, 3);
	// void() cu_f_walk6 =[ $swim6, cu_f_walk7 ] {cu_ai_walk(10);}
	QCPP_STATE(44.0f, G->cu_f_walk7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824534, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:58
void cu_f_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk7, 3);
	// void() cu_f_walk7 =[ $swim7, cu_f_walk8 ] {cu_ai_walk(9);}
	QCPP_STATE(45.0f, G->cu_f_walk8);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(824538, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:59
void cu_f_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk8, 3);
	// void() cu_f_walk8 =[ $swim8, cu_f_walk9 ] {cu_ai_walk(8);}
	QCPP_STATE(46.0f, G->cu_f_walk9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(824542, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:60
void cu_f_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk9, 3);
	// void() cu_f_walk9 =[ $swim9, cu_f_walk10 ] {cu_ai_walk(7);}
	QCPP_STATE(47.0f, G->cu_f_walk10);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(824546, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:61
void cu_f_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk10, 3);
	// void() cu_f_walk10 =[ $swim10, cu_f_walk11 ] {cu_ai_walk(6);}
	QCPP_STATE(48.0f, G->cu_f_walk11);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824550, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:62
void cu_f_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk11, 3);
	// void() cu_f_walk11 =[ $swim11, cu_f_walk12 ] {cu_ai_walk(5);}
	QCPP_STATE(49.0f, G->cu_f_walk12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(824554, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:63
void cu_f_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk12, 3);
	// void() cu_f_walk12 =[ $swim12, cu_f_walk13 ] {cu_ai_walk(6);}
	QCPP_STATE(50.0f, G->cu_f_walk13);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824558, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:64
void cu_f_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk13, 3);
	// void() cu_f_walk13 =[ $swim13, cu_f_walk14 ] {cu_ai_walk(7);}
	QCPP_STATE(51.0f, G->cu_f_walk14);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(824562, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:65
void cu_f_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk14, 3);
	// void() cu_f_walk14 =[ $swim14, cu_f_walk15 ] {cu_ai_walk(8);}
	QCPP_STATE(52.0f, G->cu_f_walk15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(824566, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:66
void cu_f_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk15, 3);
	// void() cu_f_walk15 =[ $swim15, cu_f_walk16 ] {cu_ai_walk(9);}
	QCPP_STATE(53.0f, G->cu_f_walk16);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(824570, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:67
void cu_f_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk16, 3);
	// void() cu_f_walk16 =[ $swim16, cu_f_walk17 ] {cu_ai_walk(8);}
	QCPP_STATE(54.0f, G->cu_f_walk17);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(824574, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:68
void cu_f_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk17, 3);
	// void() cu_f_walk17 =[ $swim17, cu_f_walk18 ] {cu_ai_walk(7);}
	QCPP_STATE(55.0f, G->cu_f_walk18);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(824578, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:69
void cu_f_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_walk18, 3);
	// void() cu_f_walk18 =[ $swim18, cu_f_walk1 ] {cu_ai_walk(6);}
	QCPP_STATE(56.0f, G->cu_f_walk1);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824582, 1, qct::cu_ai_walk);
}

// copper/cu_m_fish.qc:71
void cu_f_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_run1, 2);
	float cu_r;
	bool t0;
	// void() cu_f_run1 =[ $swim1, cu_f_run2 ] {cu_nmfast(); cu_ai_run(12);
	QCPP_STATE(39.0f, G->cu_f_run2);
	qc::cu_nmfast();
	qc::cu_ai_run(12.0f);
	// float cu_r = 0.33;
	cu_r = 0.330000013f;
	// if (cu_skill == 3) cu_r = 0.2; // lots of fast fish on nightmare makes a racket
	if (G->cu_skill == 3.0f)
	{
		cu_r = 0.200000003f;
	}
	// if (random() < cu_r)
	t0 = qbi::random() < cu_r;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "fish/idle.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(61965, "fish/idle.wav"), 1.0f, G->TRUE_);
	}
	// cu_fish_check_attack(); // calling this after ai_run is such a hack
	qc::cu_fish_check_attack();
	// }
}

// copper/cu_m_fish.qc:82
void cu_f_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_run2, 2);
	// void() cu_f_run2 =[ $swim3, cu_f_run3 ] {cu_nmfast(); cu_ai_run(14); cu_fish_check_attack();}
	QCPP_STATE(41.0f, G->cu_f_run3);
	QCPP_CALL(824604, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(824606, 1, qct::cu_ai_run);
	QCPP_CALL(824607, 0, qct::cu_fish_check_attack);
}

// copper/cu_m_fish.qc:83
void cu_f_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_run3, 2);
	// void() cu_f_run3 =[ $swim5, cu_f_run4 ] {cu_nmfast(); cu_ai_run(16); cu_fish_check_attack();}
	QCPP_STATE(43.0f, G->cu_f_run4);
	QCPP_CALL(824610, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(824612, 1, qct::cu_ai_run);
	QCPP_CALL(824613, 0, qct::cu_fish_check_attack);
}

// copper/cu_m_fish.qc:84
void cu_f_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_run4, 2);
	// void() cu_f_run4 =[ $swim7, cu_f_run5 ] {cu_nmfast(); cu_ai_run(14); cu_fish_check_attack();}
	QCPP_STATE(45.0f, G->cu_f_run5);
	QCPP_CALL(824616, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(824618, 1, qct::cu_ai_run);
	QCPP_CALL(824619, 0, qct::cu_fish_check_attack);
}

// copper/cu_m_fish.qc:85
void cu_f_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_run5, 2);
	// void() cu_f_run5 =[ $swim9, cu_f_run6 ] {cu_nmfast(); cu_ai_run(12); cu_fish_check_attack();}
	QCPP_STATE(47.0f, G->cu_f_run6);
	QCPP_CALL(824622, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(824624, 1, qct::cu_ai_run);
	QCPP_CALL(824625, 0, qct::cu_fish_check_attack);
}

// copper/cu_m_fish.qc:86
void cu_f_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_run6, 2);
	// void() cu_f_run6 =[ $swim11, cu_f_run7 ] {cu_nmfast(); cu_ai_run(14); cu_fish_check_attack();}
	QCPP_STATE(49.0f, G->cu_f_run7);
	QCPP_CALL(824628, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(824630, 1, qct::cu_ai_run);
	QCPP_CALL(824631, 0, qct::cu_fish_check_attack);
}

// copper/cu_m_fish.qc:87
void cu_f_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_run7, 2);
	// void() cu_f_run7 =[ $swim13, cu_f_run8 ] {cu_nmfast(); cu_ai_run(16); cu_fish_check_attack();}
	QCPP_STATE(51.0f, G->cu_f_run8);
	QCPP_CALL(824634, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(824636, 1, qct::cu_ai_run);
	QCPP_CALL(824637, 0, qct::cu_fish_check_attack);
}

// copper/cu_m_fish.qc:88
void cu_f_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_run8, 2);
	// void() cu_f_run8 =[ $swim15, cu_f_run9 ] {cu_nmfast(); cu_ai_run(14); cu_fish_check_attack();}
	QCPP_STATE(53.0f, G->cu_f_run9);
	QCPP_CALL(824640, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(824642, 1, qct::cu_ai_run);
	QCPP_CALL(824643, 0, qct::cu_fish_check_attack);
}

// copper/cu_m_fish.qc:89
void cu_f_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_run9, 2);
	// void() cu_f_run9 =[ $swim17, cu_f_run1 ] {cu_nmfast(); cu_ai_run(12); cu_fish_check_attack();}
	QCPP_STATE(55.0f, G->cu_f_run1);
	QCPP_CALL(824646, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(824648, 1, qct::cu_ai_run);
	QCPP_CALL(824649, 0, qct::cu_fish_check_attack);
}

// copper/cu_m_fish.qc:92
void cu_fish_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_melee, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_ldmg;
	int t0;
	// if (!self.enemy || !cu_alive(self.enemy))
	t0 = QI(QCPP_ENOT(E(G->self)->enemy));
	if (!t0)
	{
		t1 = !qc::cu_alive(QI(E(G->self)->enemy.bits ()));
	}
	if (QF(t0) || t1)
	{
		// return;  // removed before stroke
		return;
	}
	// if (vlen(self.enemy.origin - self.origin) > 60)
	t0 = QI(qbi::vlen(E(E(G->self)->enemy)->origin - E(G->self)->origin) > 60.0f);
	if (t0)
	{
		// self.think = cu_f_run1;
		game::self ().set (&qfields::think, G->cu_f_run1);
		// cu_ai_attack_finished(1);
		qc::cu_ai_attack_finished(1.0f);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "fish/bite.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(61966, "fish/bite.wav"), 1.0f, G->TRUE_);
	// cu_ldmg = 6 + random() * 6;
	t0 = QI(qbi::random() * 6.0f);
	cu_ldmg = 6.0f + QF(t0);
	// cu_T_Damage (self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), cu_ldmg, G->FL_CLIENT_);
	// }
}

// copper/cu_m_fish.qc:116
float cu_fish_checkdash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_checkdash, 2);
	const Ent self = game::self ();
	bool t0;
	// if (cu_skill != 3)
	if (G->cu_skill != 3.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_enemy_range != cu_RANGE_NEAR || !cu_infront(self.enemy))
	if (G->cu_enemy_range != G->TRUE_ || !qc::cu_infront(QI(self->enemy.bits ())))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (random() < 0.3)
	t0 = qbi::random() < 0.300000012f;
	if (t0)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_fish.qc:127
void cu_fish_checkcontinuedash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_checkcontinuedash, 5);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (vlen(self.origin - self.enemy.origin) < 60)
	t0 = QI(qbi::vlen(E(G->self)->origin - E(E(G->self)->enemy)->origin) < 60.0f);
	if (t0)
	{
		// if(cu_infront(self.enemy))
		t0 = QI(qc::cu_infront(QI(E(G->self)->enemy.bits ())) != 0.0f);
		if (t0)
		{
			// cu_f_attack3();
			qc::cu_f_attack3();
			// return;
			return;
		}
		// cu_f_run1();
		qc::cu_f_run1();
		// return;
		return;
	}
	// if (!cu_ai_fishmovecheck() || self.velocity != self.cu_oldvelocity)
	t0 = QI(!qc::cu_ai_fishmovecheck());
	if (!t0)
	{
		t1 = qvne(E(G->self)->velocity, E(G->self)->cu_oldvelocity);
	}
	if (QF(t0) || t1)
	{
		// cu_f_run1();
		qc::cu_f_run1();
		// return;
		return;
	}
	// }
}

// copper/cu_m_fish.qc:144
void cu_f_dash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_dash, 1);
	const Ent self = game::self ();
	glm::vec3 v0;
	// cu_ai_face();
	qc::cu_ai_face();
	// cu_ai_face();
	qc::cu_ai_face();
	// self.velocity = normalize(cu_enemy_vispos() - self.origin) * 300;
	QSETV(OFS_RETURN, qc::cu_enemy_vispos());
	v0 = qbi::normalize(QV(OFS_RETURN) - self->origin) * 300.0f;
	self.set (&qfields::velocity, v0);
	// self.cu_oldvelocity = self.velocity;
	self.set (&qfields::cu_oldvelocity, self->velocity);
	// cu_f_dash1();
	qc::cu_f_dash1();
	// }
}

// copper/cu_m_fish.qc:153
void cu_f_dash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_dash1, 2);
	bool t0;
	// void() cu_f_dash1 =[ $swim1, cu_f_dash2 ] {
	QCPP_STATE(39.0f, G->cu_f_dash2);
	// if (random() < 0.1)
	t0 = qbi::random() < 0.100000001f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "fish/idle.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(61965, "fish/idle.wav"), 1.0f, G->TRUE_);
	}
	// }
}

// copper/cu_m_fish.qc:158
void cu_f_dash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_dash2, 2);
	// void() cu_f_dash2 =[ $swim3, cu_f_dash3 ] {cu_fish_checkcontinuedash();}
	QCPP_STATE(41.0f, G->cu_f_dash3);
	QCPP_CALL(824756, 0, qct::cu_fish_checkcontinuedash);
}

// copper/cu_m_fish.qc:159
void cu_f_dash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_dash3, 2);
	// void() cu_f_dash3 =[ $swim6, cu_f_dash4 ] {cu_fish_checkcontinuedash();}
	QCPP_STATE(44.0f, G->cu_f_dash4);
	QCPP_CALL(824759, 0, qct::cu_fish_checkcontinuedash);
}

// copper/cu_m_fish.qc:160
void cu_f_dash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_dash4, 2);
	// void() cu_f_dash4 =[ $swim10, cu_f_dash5 ] {cu_fish_checkcontinuedash();}
	QCPP_STATE(48.0f, G->cu_f_dash5);
	QCPP_CALL(824762, 0, qct::cu_fish_checkcontinuedash);
}

// copper/cu_m_fish.qc:161
void cu_f_dash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_dash5, 2);
	// void() cu_f_dash5 =[ $swim12, cu_f_dash6 ] {cu_fish_checkcontinuedash();}
	QCPP_STATE(50.0f, G->cu_f_dash6);
	QCPP_CALL(824765, 0, qct::cu_fish_checkcontinuedash);
}

// copper/cu_m_fish.qc:162
void cu_f_dash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_dash6, 2);
	// void() cu_f_dash6 =[ $swim14, cu_f_dash7 ] {cu_fish_checkcontinuedash();}
	QCPP_STATE(52.0f, G->cu_f_dash7);
	QCPP_CALL(824768, 0, qct::cu_fish_checkcontinuedash);
}

// copper/cu_m_fish.qc:163
void cu_f_dash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_dash7, 2);
	// void() cu_f_dash7 =[ $swim16, cu_f_dash1 ] {cu_fish_checkcontinuedash();}
	QCPP_STATE(54.0f, G->cu_f_dash1);
	QCPP_CALL(824771, 0, qct::cu_fish_checkcontinuedash);
}

// copper/cu_m_fish.qc:166
void cu_f_attack ()
{
	const FnFrame frame (fnum::cu_f_attack, 1);
	float cu_r;
	// cu_r = random();
	cu_r = qbi::random();
	// if (cu_r<0.33)
	if (cu_r < 0.330000013f)
	{
		// cu_f_attack1();
		qc::cu_f_attack1();
		// }
		return;
	}
	// else if (cu_r<0.66)
	if (cu_r < 0.660000026f)
	{
		// cu_f_attack7();
		qc::cu_f_attack7();
		// }
		return;
	}
	// cu_f_attack13();
	qc::cu_f_attack13();
	// }
}

// copper/cu_m_fish.qc:177
void cu_f_attack1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack1, 2);
	// void() cu_f_attack1 = [ $attack1, cu_f_attack2 ]  {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(0.0f, G->cu_f_attack2);
	QCPP_CALL(824786, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824788, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:178
void cu_f_attack2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack2, 2);
	// void() cu_f_attack2 = [ $attack2, cu_f_attack3 ]  {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(1.0f, G->cu_f_attack3);
	QCPP_CALL(824791, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824793, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:179
void cu_f_attack3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack3, 2);
	// void() cu_f_attack3 = [ $attack3, cu_f_attack4 ]  {cu_nmfast(); cu_fish_melee();}
	QCPP_STATE(2.0f, G->cu_f_attack4);
	QCPP_CALL(824796, 0, qct::cu_nmfast);
	QCPP_CALL(824797, 0, qct::cu_fish_melee);
}

// copper/cu_m_fish.qc:180
void cu_f_attack4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack4, 2);
	// void() cu_f_attack4 = [ $attack4, cu_f_attack5 ]  {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(3.0f, G->cu_f_attack5);
	QCPP_CALL(824800, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824802, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:181
void cu_f_attack5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack5, 2);
	// void() cu_f_attack5 = [ $attack5, cu_f_attack6 ]  {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(4.0f, G->cu_f_attack6);
	QCPP_CALL(824805, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824807, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:182
void cu_f_attack6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack6, 2);
	// void() cu_f_attack6 = [ $attack6, cu_f_attack7 ]  {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(5.0f, G->cu_f_attack7);
	QCPP_CALL(824810, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824812, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:183
void cu_f_attack7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack7, 2);
	// void() cu_f_attack7 = [ $attack7, cu_f_attack8 ]  {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(6.0f, G->cu_f_attack8);
	QCPP_CALL(824815, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824817, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:184
void cu_f_attack8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack8, 2);
	// void() cu_f_attack8 = [ $attack8, cu_f_attack9 ]  {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(7.0f, G->cu_f_attack9);
	QCPP_CALL(824820, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824822, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:185
void cu_f_attack9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack9, 2);
	// void() cu_f_attack9 = [ $attack9, cu_f_attack10]  {cu_nmfast(); cu_fish_melee();}
	QCPP_STATE(8.0f, G->cu_f_attack10);
	QCPP_CALL(824825, 0, qct::cu_nmfast);
	QCPP_CALL(824826, 0, qct::cu_fish_melee);
}

// copper/cu_m_fish.qc:186
void cu_f_attack10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack10, 2);
	// void() cu_f_attack10 =[ $attack10, cu_f_attack11] {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(9.0f, G->cu_f_attack11);
	QCPP_CALL(824829, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824831, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:187
void cu_f_attack11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack11, 2);
	// void() cu_f_attack11 =[ $attack11, cu_f_attack12] {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(10.0f, G->cu_f_attack12);
	QCPP_CALL(824834, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824836, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:188
void cu_f_attack12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack12, 2);
	// void() cu_f_attack12 =[ $attack12, cu_f_attack13] {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(11.0f, G->cu_f_attack13);
	QCPP_CALL(824839, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824841, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:189
void cu_f_attack13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack13, 2);
	// void() cu_f_attack13 =[ $attack13, cu_f_attack14] {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(12.0f, G->cu_f_attack14);
	QCPP_CALL(824844, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824846, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:190
void cu_f_attack14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack14, 2);
	// void() cu_f_attack14 =[ $attack14, cu_f_attack15] {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(13.0f, G->cu_f_attack15);
	QCPP_CALL(824849, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824851, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:191
void cu_f_attack15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack15, 2);
	// void() cu_f_attack15 =[ $attack15, cu_f_attack16] {cu_nmfast(); cu_fish_melee();}
	QCPP_STATE(14.0f, G->cu_f_attack16);
	QCPP_CALL(824854, 0, qct::cu_nmfast);
	QCPP_CALL(824855, 0, qct::cu_fish_melee);
}

// copper/cu_m_fish.qc:192
void cu_f_attack16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack16, 2);
	// void() cu_f_attack16 =[ $attack16, cu_f_attack17] {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(15.0f, G->cu_f_attack17);
	QCPP_CALL(824858, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824860, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:193
void cu_f_attack17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack17, 2);
	// void() cu_f_attack17 =[ $attack17, cu_f_attack18] {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(16.0f, G->cu_f_attack18);
	QCPP_CALL(824863, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824865, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:194
void cu_f_attack18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack18, 2);
	// void() cu_f_attack18 =[ $attack18, cu_f_attack1 ] {cu_nmfast(); cu_ai_charge(10);}
	QCPP_STATE(17.0f, G->cu_f_attack1);
	QCPP_CALL(824868, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824870, 1, qct::cu_ai_charge);
}

// copper/cu_m_fish.qc:196
void cu_f_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death1, 2);
	// void() cu_f_death1 =[ $death1, cu_f_death2 ] {}
	QCPP_STATE(18.0f, G->cu_f_death2);
}

// copper/cu_m_fish.qc:197
void cu_f_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death2, 2);
	// void() cu_f_death2 =[ $death2, cu_f_death3 ] {}
	QCPP_STATE(19.0f, G->cu_f_death3);
}

// copper/cu_m_fish.qc:198
void cu_f_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death3, 2);
	// void() cu_f_death3 =[ $death3, cu_f_death4 ] {}
	QCPP_STATE(20.0f, G->cu_f_death4);
}

// copper/cu_m_fish.qc:199
void cu_f_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death4, 2);
	// void() cu_f_death4 =[ $death4, cu_f_death5 ] {}
	QCPP_STATE(21.0f, G->cu_f_death5);
}

// copper/cu_m_fish.qc:200
void cu_f_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death5, 2);
	// void() cu_f_death5 =[ $death5, cu_f_death6 ] {}
	QCPP_STATE(22.0f, G->cu_f_death6);
}

// copper/cu_m_fish.qc:201
void cu_f_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death6, 2);
	// void() cu_f_death6 =[ $death6, cu_f_death7 ] {}
	QCPP_STATE(23.0f, G->cu_f_death7);
}

// copper/cu_m_fish.qc:202
void cu_f_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death7, 2);
	// void() cu_f_death7 =[ $death7, cu_f_death8 ] {}
	QCPP_STATE(24.0f, G->cu_f_death8);
}

// copper/cu_m_fish.qc:203
void cu_f_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death8, 2);
	// void() cu_f_death8 =[ $death8, cu_f_death9 ] {}
	QCPP_STATE(25.0f, G->cu_f_death9);
}

// copper/cu_m_fish.qc:204
void cu_f_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death9, 2);
	// void() cu_f_death9 =[ $death9, cu_f_death10 ] {}
	QCPP_STATE(26.0f, G->cu_f_death10);
}

// copper/cu_m_fish.qc:205
void cu_f_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death10, 2);
	// void() cu_f_death10 =[ $death10, cu_f_death11 ] {}
	QCPP_STATE(27.0f, G->cu_f_death11);
}

// copper/cu_m_fish.qc:206
void cu_f_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death11, 2);
	// void() cu_f_death11 =[ $death11, cu_f_death12 ] {}
	QCPP_STATE(28.0f, G->cu_f_death12);
}

// copper/cu_m_fish.qc:207
void cu_f_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death12, 2);
	// void() cu_f_death12 =[ $death12, cu_f_death13 ] {}
	QCPP_STATE(29.0f, G->cu_f_death13);
}

// copper/cu_m_fish.qc:208
void cu_f_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death13, 2);
	// void() cu_f_death13 =[ $death13, cu_f_death14 ] {}
	QCPP_STATE(30.0f, G->cu_f_death14);
}

// copper/cu_m_fish.qc:209
void cu_f_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death14, 2);
	// void() cu_f_death14 =[ $death14, cu_f_death15 ] {}
	QCPP_STATE(31.0f, G->cu_f_death15);
}

// copper/cu_m_fish.qc:210
void cu_f_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death15, 2);
	// void() cu_f_death15 =[ $death15, cu_f_death16 ] {}
	QCPP_STATE(32.0f, G->cu_f_death16);
}

// copper/cu_m_fish.qc:211
void cu_f_death16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death16, 2);
	// void() cu_f_death16 =[ $death16, cu_f_death17 ] {}
	QCPP_STATE(33.0f, G->cu_f_death17);
}

// copper/cu_m_fish.qc:212
void cu_f_death17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death17, 2);
	// void() cu_f_death17 =[ $death17, cu_f_death18 ] {}
	QCPP_STATE(34.0f, G->cu_f_death18);
}

// copper/cu_m_fish.qc:213
void cu_f_death18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death18, 2);
	// void() cu_f_death18 =[ $death18, cu_f_death19 ] {}
	QCPP_STATE(35.0f, G->cu_f_death19);
}

// copper/cu_m_fish.qc:214
void cu_f_death19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death19, 2);
	// void() cu_f_death19 =[ $death19, cu_f_death20 ] {}
	QCPP_STATE(36.0f, G->cu_f_death20);
}

// copper/cu_m_fish.qc:215
void cu_f_death20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death20, 2);
	// void() cu_f_death20 =[ $death20, cu_f_death21 ] {}
	QCPP_STATE(37.0f, G->cu_f_death21);
}

// copper/cu_m_fish.qc:216
void cu_f_death21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_death21, 2);
	// void() cu_f_death21 =[ $death21, cu_SUB_Null ] {}
	QCPP_STATE(38.0f, G->cu_SUB_Null);
}

// copper/cu_m_fish.qc:218
void cu_f_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_pain1, 2);
	// void() cu_f_pain1 =[ $pain1, cu_f_pain2 ] {cu_nmfast(); cu_ai_nop();}
	QCPP_STATE(57.0f, G->cu_f_pain2);
	QCPP_CALL(824915, 0, qct::cu_nmfast);
	QCPP_CALL(824916, 0, qct::cu_ai_nop);
}

// copper/cu_m_fish.qc:219
void cu_f_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_pain2, 2);
	// void() cu_f_pain2 =[ $pain2, cu_f_pain3 ] {cu_nmfast(); cu_ai_pain(6);}
	QCPP_STATE(58.0f, G->cu_f_pain3);
	QCPP_CALL(824919, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824921, 1, qct::cu_ai_pain);
}

// copper/cu_m_fish.qc:220
void cu_f_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_pain3, 2);
	// void() cu_f_pain3 =[ $pain3, cu_f_pain4 ] {cu_nmfast(); cu_ai_pain(6);}
	QCPP_STATE(59.0f, G->cu_f_pain4);
	QCPP_CALL(824924, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824926, 1, qct::cu_ai_pain);
}

// copper/cu_m_fish.qc:221
void cu_f_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_pain4, 2);
	// void() cu_f_pain4 =[ $pain4, cu_f_pain5 ] {cu_nmfast(); cu_ai_pain(6);}
	QCPP_STATE(60.0f, G->cu_f_pain5);
	QCPP_CALL(824929, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824931, 1, qct::cu_ai_pain);
}

// copper/cu_m_fish.qc:222
void cu_f_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_pain5, 2);
	// void() cu_f_pain5 =[ $pain5, cu_f_pain6 ] {cu_nmfast(); cu_ai_pain(6);}
	QCPP_STATE(61.0f, G->cu_f_pain6);
	QCPP_CALL(824934, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824936, 1, qct::cu_ai_pain);
}

// copper/cu_m_fish.qc:223
void cu_f_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_pain6, 2);
	// void() cu_f_pain6 =[ $pain6, cu_f_pain7 ] {cu_nmfast(); cu_ai_pain(6);}
	QCPP_STATE(62.0f, G->cu_f_pain7);
	QCPP_CALL(824939, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824941, 1, qct::cu_ai_pain);
}

// copper/cu_m_fish.qc:224
void cu_f_pain7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_pain7, 2);
	// void() cu_f_pain7 =[ $pain7, cu_f_pain8 ] {cu_nmfast(); cu_ai_pain(6);}
	QCPP_STATE(63.0f, G->cu_f_pain8);
	QCPP_CALL(824944, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824946, 1, qct::cu_ai_pain);
}

// copper/cu_m_fish.qc:225
void cu_f_pain8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_pain8, 2);
	// void() cu_f_pain8 =[ $pain8, cu_f_pain9 ] {cu_nmfast(); cu_ai_pain(6);}
	QCPP_STATE(64.0f, G->cu_f_pain9);
	QCPP_CALL(824949, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824951, 1, qct::cu_ai_pain);
}

// copper/cu_m_fish.qc:226
void cu_f_pain9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_pain9, 2);
	// void() cu_f_pain9 =[ $pain9, cu_f_run1 ]  {cu_nmfast(); cu_ai_pain(6);}
	QCPP_STATE(65.0f, G->cu_f_run1);
	QCPP_CALL(824954, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824956, 1, qct::cu_ai_pain);
}

// copper/cu_m_fish.qc:229
void cu_fish_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_pain, 3);
	const Ent self = game::self ();
	// if (time < self.cu_pain_finished) return;
	if (G->time < self->cu_pain_finished)
	{
		return;
	}
	// cu_f_pain1 ();
	qc::cu_f_pain1();
	// cu_PainFinished(1);
	qc::cu_PainFinished(1.0f);
	// }
}

// copper/cu_m_fish.qc:236
void cu_fish_throwgib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_throwgib, 1);
	float t3;
	int cu_meat;
	glm::vec3 cu_mvel;
	// cu_mvel_x = random() * 256 - 128;
	t3 = qbi::random() * 256.0f;
	cu_mvel.x = t3 - 128.0f;
	// cu_mvel_y = random() * 256 - 128;
	t3 = qbi::random() * 256.0f;
	cu_mvel.y = t3 - 128.0f;
	// cu_mvel_z = random() * 256;
	cu_mvel.z = qbi::random() * 256.0f;
	// cu_meat = cu_ThrowGib("progs/zom_gib.mdl", cu_mvel);
	cu_meat = qc::cu_ThrowGib(QSTR(55616, "progs/zom_gib.mdl"), cu_mvel);
	// cu_meat.cu_lifetime_finished = time + 1;
	Ent (cu_meat).set (&qfields::cu_lifetime_finished, G->time + 1.0f);
	// }
}

// copper/cu_m_fish.qc:249
void cu_fish_gib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_gib, 7);
	const Ent self = game::self ();
	glm::vec3 cu_org;
	// cu_org = self.origin - '0 0 8';
	cu_org = self->origin - glm::vec3(0.0f, 0.0f, 8.0f);
	// particle(cu_org + '-12 12 12', '-24 24 24', 73, 24);
	QBUILTIN(qb::particle, cu_org + glm::vec3(-12.0f, 12.0f, 12.0f), glm::vec3(-24.0f, 24.0f, 24.0f), 73.0f, 24.0f);
	// particle(cu_org + '12 12 12',  '24 24 24', 73, 24);
	QBUILTIN(qb::particle, cu_org + glm::vec3(12.0f, 12.0f, 12.0f), glm::vec3(24.0f, 24.0f, 24.0f), 73.0f, 24.0f);
	// particle(cu_org + '-12 -12 12', '-24 -24 24', 73, 24);
	QBUILTIN(qb::particle, cu_org + glm::vec3(-12.0f, -12.0f, 12.0f), glm::vec3(-24.0f, -24.0f, 24.0f), 73.0f, 24.0f);
	// particle(cu_org + '12 -12 12', '24 -24 24', 73, 24);
	QBUILTIN(qb::particle, cu_org + glm::vec3(12.0f, -12.0f, 12.0f), glm::vec3(24.0f, -24.0f, 24.0f), 73.0f, 24.0f);
	// particle(cu_org + '-12 12 -12', '-24 24 -24', 73, 24);
	QBUILTIN(qb::particle, cu_org + glm::vec3(-12.0f, 12.0f, -12.0f), glm::vec3(-24.0f, 24.0f, -24.0f), 73.0f, 24.0f);
	// particle(cu_org + '12 12 -12', '24 24 -24', 73, 24);
	QBUILTIN(qb::particle, cu_org + glm::vec3(12.0f, 12.0f, -12.0f), glm::vec3(24.0f, 24.0f, -24.0f), 73.0f, 24.0f);
	// particle(cu_org + '-12 -12 -12', '-24 -24 -24', 73, 24);
	QBUILTIN(qb::particle, cu_org + glm::vec3(-12.0f, -12.0f, -12.0f), glm::vec3(-24.0f, -24.0f, -24.0f), 73.0f, 24.0f);
	// particle(cu_org + '12 -12 -12', '24 -24 -24', 73, 24);
	QBUILTIN(qb::particle, cu_org + glm::vec3(12.0f, -12.0f, -12.0f), glm::vec3(24.0f, -24.0f, -24.0f), 73.0f, 24.0f);
	// sound (self, cu_CHAN_VOICE, "player/tornoff2.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55763, "player/tornoff2.wav"), 1.0f, G->TRUE_);
	// cu_fish_throwgib();
	qc::cu_fish_throwgib();
	// cu_fish_throwgib();
	qc::cu_fish_throwgib();
	// cu_fish_throwgib();
	qc::cu_fish_throwgib();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// }
}

// copper/cu_m_fish.qc:272
void cu_fish_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_die, 5);
	const Ent self = game::self ();
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if (self.health < -30)
	if (self->health < -30.0f)
	{
		// self.think = cu_fish_gib;
		self.set (&qfields::think, G->cu_fish_gib);
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "fish/death.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(61967, "fish/death.wav"), 1.0f, G->TRUE_);
	// cu_f_death1();
	qc::cu_f_death1();
	// }
}

// copper/cu_m_fish.qc:291
float cu_fish_check_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_check_attack, 5);
	float t2;
	int t1;
	glm::vec3 cu_tgt;
	// if (self.enemy.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO) || self.enemy.deadflag == cu_DEAD_SPECTATING)
	t1 = QI((float)((int)E(E(G->self)->enemy)->cu_customflags & (int)2112.0f));
	t2 = QF(t1) != 0.0f;
	if (!QI(t2))
	{
		t2 = E(E(G->self)->enemy)->deadflag == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF(t1) || t2)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (pointcontents(self.origin) == cu_CONTENT_EMPTY) // airfish
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.enemy.waterlevel >= cu_WL_EYES) return cu_FALSE; // enemy is in a liquid and i'm not
		if (!(E(E(G->self)->enemy)->waterlevel >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)) goto s825080;
		return 0.0f;
	}
	// if (self.enemy.waterlevel <= cu_WL_FEET) return cu_FALSE; // enemy is out of liquid
	if (E(E(G->self)->enemy)->waterlevel <= G->TRUE_)
	{
		return 0.0f;
	}
	// if (cu_enemy_range > cu_RANGE_MELEE) return cu_FALSE;
s825080:
	if (G->cu_enemy_range > G->cVR_OffHand)
	{
		return 0.0f;
	}
	// vector cu_tgt = self.enemy.origin - self.origin;
	cu_tgt = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// cu_tgt_z *= 0.75; // fish can bite from above or below
	cu_tgt.z = cu_tgt.z * 0.75f;
	// if (vlen((cu_tgt)) > 60) return cu_FALSE;
	t1 = QI(qbi::vlen(cu_tgt) > 60.0f);
	if (t1)
	{
		return 0.0f;
	}
	// self.cu_th_melee();
	QCALLD(E(G->self)->cu_th_melee);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_fish.qc:322
void cu_monster_fish_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_fish_spawn, 7);
	int t0, t1;
	// self.classname = "monster_fish";
	game::self ().set (&qfields::classname, game::Str (QSTR(53523, "monster_fish")));
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/fish.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55471, "progs/fish.mdl"));
	// setsize (self, '-16 -16 -16', '16 16 16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	t1 = QCPP_ADDRESS(G->self, fld::cu_customflags, 825111);
	QCPP_STOREP(t1, QI((float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)));
	// self.cu_th_stand = cu_f_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_f_stand1);
	// self.cu_th_walk = cu_f_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_f_walk1);
	// self.cu_th_run = cu_f_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_f_run1);
	// self.cu_th_die = cu_fish_die;
	game::self ().set (&qfields::cu_th_die, G->cu_fish_die);
	// self.cu_th_pain = cu_fish_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_fish_pain);
	// self.cu_th_melee = cu_f_attack;
	game::self ().set (&qfields::cu_th_melee, G->cu_f_attack);
	// self.cu_th_checkattack = cu_fish_check_attack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_fish_check_attack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// if (cu_skill == 3 && random() < 0.5)
		t0 = QI(G->cu_skill == 3.0f);
		if (t0)
		{
			t1 = QI(qbi::random() < 0.5f);
		}
		if (QF(t0) && QF(t1))
		{
			// self.deathtype = "died from fish damage";
			game::self ().set (&qfields::deathtype, game::Str (QSTR(76130, "died from fish damage")));
			// else
			// self.deathtype = "was fed to the Rotfish";
		}
		else
		{
			game::self ().set (&qfields::deathtype, game::Str (QSTR(76131, "was fed to the Rotfish")));
			// cu_nmspeed(0.055); // look at 'em go
		}
	}
	qc::cu_nmspeed(0.0549999997f);
	// cu_swimmonster_start ();
	qc::cu_swimmonster_start();
	// }
}

// copper/cu_m_fish.qc:357
void cu_monster_fish_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_fish_spawner, 2);
	// void() cu_monster_fish_spawner = {cu_mon_spawner_use(cu_monster_fish_spawn);}
	I(OFS_PARM0) = G->cu_monster_fish_spawn.num ();
	QCPP_CALL(825146, 1, qct::cu_mon_spawner_use);
}

/*cu:QUAKED monster_fish (1 0 0) (-16 -16 -16) (16 16 16) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Rotfish, 35 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry
"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
*/
// copper/cu_m_fish.qc:378
void cu_monster_fish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_fish, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model2 ("progs/fish.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55471, "progs/fish.mdl"));
	// precache_model ("progs/zom_gib.mdl");
	QBUILTIN(qb::precache_model, QSTR(55616, "progs/zom_gib.mdl"));
	// precache_sound2 ("fish/death.wav");
	QBUILTIN(qb::precache_sound2, QSTR(61967, "fish/death.wav"));
	// precache_sound2 ("fish/bite.wav");
	QBUILTIN(qb::precache_sound2, QSTR(61966, "fish/bite.wav"));
	// precache_sound2 ("fish/idle.wav");
	QBUILTIN(qb::precache_sound2, QSTR(61965, "fish/idle.wav"));
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// setsize (self, '-16 -16 -16', '16 16 16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// setorigin(self,self.origin - '0 0 8');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 8.0f));
	// if ( cu_monster_spawnsetup( cu_monster_fish_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_fish_spawner.num ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_fish_spawn();
	qc::cu_monster_fish_spawn();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_f_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand1 ();
	QCPP_DONEG();
}
void cu_f_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand2 ();
	QCPP_DONEG();
}
void cu_f_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand3 ();
	QCPP_DONEG();
}
void cu_f_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand4 ();
	QCPP_DONEG();
}
void cu_f_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand5 ();
	QCPP_DONEG();
}
void cu_f_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand6 ();
	QCPP_DONEG();
}
void cu_f_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand7 ();
	QCPP_DONEG();
}
void cu_f_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand8 ();
	QCPP_DONEG();
}
void cu_f_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand9 ();
	QCPP_DONEG();
}
void cu_f_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand10 ();
	QCPP_DONEG();
}
void cu_f_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand11 ();
	QCPP_DONEG();
}
void cu_f_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand12 ();
	QCPP_DONEG();
}
void cu_f_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand13 ();
	QCPP_DONEG();
}
void cu_f_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand14 ();
	QCPP_DONEG();
}
void cu_f_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand15 ();
	QCPP_DONEG();
}
void cu_f_stand16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand16 ();
	QCPP_DONEG();
}
void cu_f_stand17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand17 ();
	QCPP_DONEG();
}
void cu_f_stand18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_stand18 ();
	QCPP_DONEG();
}
void cu_f_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk1 ();
	QCPP_DONEG();
}
void cu_f_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk2 ();
	QCPP_DONEG();
}
void cu_f_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk3 ();
	QCPP_DONEG();
}
void cu_f_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk4 ();
	QCPP_DONEG();
}
void cu_f_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk5 ();
	QCPP_DONEG();
}
void cu_f_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk6 ();
	QCPP_DONEG();
}
void cu_f_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk7 ();
	QCPP_DONEG();
}
void cu_f_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk8 ();
	QCPP_DONEG();
}
void cu_f_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk9 ();
	QCPP_DONEG();
}
void cu_f_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk10 ();
	QCPP_DONEG();
}
void cu_f_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk11 ();
	QCPP_DONEG();
}
void cu_f_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk12 ();
	QCPP_DONEG();
}
void cu_f_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk13 ();
	QCPP_DONEG();
}
void cu_f_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk14 ();
	QCPP_DONEG();
}
void cu_f_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk15 ();
	QCPP_DONEG();
}
void cu_f_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk16 ();
	QCPP_DONEG();
}
void cu_f_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk17 ();
	QCPP_DONEG();
}
void cu_f_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_walk18 ();
	QCPP_DONEG();
}
void cu_f_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_run1 ();
	QCPP_DONEG();
}
void cu_f_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_run2 ();
	QCPP_DONEG();
}
void cu_f_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_run3 ();
	QCPP_DONEG();
}
void cu_f_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_run4 ();
	QCPP_DONEG();
}
void cu_f_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_run5 ();
	QCPP_DONEG();
}
void cu_f_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_run6 ();
	QCPP_DONEG();
}
void cu_f_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_run7 ();
	QCPP_DONEG();
}
void cu_f_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_run8 ();
	QCPP_DONEG();
}
void cu_f_run9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_run9 ();
	QCPP_DONEG();
}
void cu_fish_melee ()
{
	float *const qg = qcvm->globals;
	qc::cu_fish_melee ();
	QCPP_DONEG();
}
void cu_fish_checkdash ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_fish_checkdash ();
}
void cu_fish_checkcontinuedash ()
{
	float *const qg = qcvm->globals;
	qc::cu_fish_checkcontinuedash ();
	QCPP_DONEG();
}
void cu_f_dash ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_dash ();
	QCPP_DONEG();
}
void cu_f_dash1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_dash1 ();
	QCPP_DONEG();
}
void cu_f_dash2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_dash2 ();
	QCPP_DONEG();
}
void cu_f_dash3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_dash3 ();
	QCPP_DONEG();
}
void cu_f_dash4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_dash4 ();
	QCPP_DONEG();
}
void cu_f_dash5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_dash5 ();
	QCPP_DONEG();
}
void cu_f_dash6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_dash6 ();
	QCPP_DONEG();
}
void cu_f_dash7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_dash7 ();
	QCPP_DONEG();
}
void cu_f_attack ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack ();
	QCPP_DONEG();
}
void cu_f_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack1 ();
	QCPP_DONEG();
}
void cu_f_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack2 ();
	QCPP_DONEG();
}
void cu_f_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack3 ();
	QCPP_DONEG();
}
void cu_f_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack4 ();
	QCPP_DONEG();
}
void cu_f_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack5 ();
	QCPP_DONEG();
}
void cu_f_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack6 ();
	QCPP_DONEG();
}
void cu_f_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack7 ();
	QCPP_DONEG();
}
void cu_f_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack8 ();
	QCPP_DONEG();
}
void cu_f_attack9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack9 ();
	QCPP_DONEG();
}
void cu_f_attack10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack10 ();
	QCPP_DONEG();
}
void cu_f_attack11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack11 ();
	QCPP_DONEG();
}
void cu_f_attack12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack12 ();
	QCPP_DONEG();
}
void cu_f_attack13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack13 ();
	QCPP_DONEG();
}
void cu_f_attack14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack14 ();
	QCPP_DONEG();
}
void cu_f_attack15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack15 ();
	QCPP_DONEG();
}
void cu_f_attack16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack16 ();
	QCPP_DONEG();
}
void cu_f_attack17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack17 ();
	QCPP_DONEG();
}
void cu_f_attack18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_attack18 ();
	QCPP_DONEG();
}
void cu_f_death1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death1 ();
	QCPP_DONEG();
}
void cu_f_death2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death2 ();
	QCPP_DONEG();
}
void cu_f_death3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death3 ();
	QCPP_DONEG();
}
void cu_f_death4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death4 ();
	QCPP_DONEG();
}
void cu_f_death5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death5 ();
	QCPP_DONEG();
}
void cu_f_death6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death6 ();
	QCPP_DONEG();
}
void cu_f_death7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death7 ();
	QCPP_DONEG();
}
void cu_f_death8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death8 ();
	QCPP_DONEG();
}
void cu_f_death9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death9 ();
	QCPP_DONEG();
}
void cu_f_death10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death10 ();
	QCPP_DONEG();
}
void cu_f_death11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death11 ();
	QCPP_DONEG();
}
void cu_f_death12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death12 ();
	QCPP_DONEG();
}
void cu_f_death13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death13 ();
	QCPP_DONEG();
}
void cu_f_death14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death14 ();
	QCPP_DONEG();
}
void cu_f_death15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death15 ();
	QCPP_DONEG();
}
void cu_f_death16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death16 ();
	QCPP_DONEG();
}
void cu_f_death17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death17 ();
	QCPP_DONEG();
}
void cu_f_death18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death18 ();
	QCPP_DONEG();
}
void cu_f_death19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death19 ();
	QCPP_DONEG();
}
void cu_f_death20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death20 ();
	QCPP_DONEG();
}
void cu_f_death21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_death21 ();
	QCPP_DONEG();
}
void cu_f_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_pain1 ();
	QCPP_DONEG();
}
void cu_f_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_pain2 ();
	QCPP_DONEG();
}
void cu_f_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_pain3 ();
	QCPP_DONEG();
}
void cu_f_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_pain4 ();
	QCPP_DONEG();
}
void cu_f_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_pain5 ();
	QCPP_DONEG();
}
void cu_f_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_pain6 ();
	QCPP_DONEG();
}
void cu_f_pain7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_pain7 ();
	QCPP_DONEG();
}
void cu_f_pain8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_pain8 ();
	QCPP_DONEG();
}
void cu_f_pain9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_f_pain9 ();
	QCPP_DONEG();
}
void cu_fish_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_fish_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_fish_throwgib ()
{
	float *const qg = qcvm->globals;
	qc::cu_fish_throwgib ();
	QCPP_DONEG();
}
void cu_fish_gib ()
{
	float *const qg = qcvm->globals;
	qc::cu_fish_gib ();
	QCPP_DONEG();
}
void cu_fish_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_fish_die ();
	QCPP_DONEG();
}
void cu_fish_check_attack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_fish_check_attack ();
}
void cu_monster_fish_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_fish_spawn ();
	QCPP_DONEG();
}
void cu_monster_fish_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_fish_spawner ();
	QCPP_DONEG();
}
void cu_monster_fish ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_fish ();
	QCPP_DONEG();
}
} // namespace qct
