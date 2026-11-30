// rogue_mummy.cpp -- the game code of QuakeC's rogue_mummy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_mummy.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/orig_mon_zombie.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/rogue_mummy.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int walkmove = 29;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int mummy_stand1 = 7724;
constexpr int mummy_stand2 = 7725;
constexpr int mummy_stand3 = 7726;
constexpr int mummy_stand4 = 7727;
constexpr int mummy_stand5 = 7728;
constexpr int mummy_stand6 = 7729;
constexpr int mummy_stand7 = 7730;
constexpr int mummy_stand8 = 7731;
constexpr int mummy_stand9 = 7732;
constexpr int mummy_stand10 = 7733;
constexpr int mummy_stand11 = 7734;
constexpr int mummy_stand12 = 7735;
constexpr int mummy_stand13 = 7736;
constexpr int mummy_stand14 = 7737;
constexpr int mummy_stand15 = 7738;
constexpr int mummy_walk1 = 7739;
constexpr int mummy_walk2 = 7740;
constexpr int mummy_walk3 = 7741;
constexpr int mummy_walk4 = 7742;
constexpr int mummy_walk5 = 7743;
constexpr int mummy_walk6 = 7744;
constexpr int mummy_walk7 = 7745;
constexpr int mummy_walk8 = 7746;
constexpr int mummy_walk9 = 7747;
constexpr int mummy_walk10 = 7748;
constexpr int mummy_walk11 = 7749;
constexpr int mummy_walk12 = 7750;
constexpr int mummy_walk13 = 7751;
constexpr int mummy_walk14 = 7752;
constexpr int mummy_walk15 = 7753;
constexpr int mummy_walk16 = 7754;
constexpr int mummy_walk17 = 7755;
constexpr int mummy_walk18 = 7756;
constexpr int mummy_walk19 = 7757;
constexpr int mummy_run1 = 7758;
constexpr int mummy_run2 = 7759;
constexpr int mummy_run3 = 7760;
constexpr int mummy_run4 = 7761;
constexpr int mummy_run5 = 7762;
constexpr int mummy_run6 = 7763;
constexpr int mummy_run7 = 7764;
constexpr int mummy_run8 = 7765;
constexpr int mummy_run9 = 7766;
constexpr int mummy_run10 = 7767;
constexpr int mummy_run11 = 7768;
constexpr int mummy_run12 = 7769;
constexpr int mummy_run13 = 7770;
constexpr int mummy_run14 = 7771;
constexpr int mummy_run15 = 7772;
constexpr int mummy_run16 = 7773;
constexpr int mummy_run17 = 7774;
constexpr int mummy_run18 = 7775;
constexpr int mummyGrenadeTouch = 7776;
constexpr int mummyFireGrenade = 7777;
constexpr int mummy_atta1 = 7778;
constexpr int mummy_atta2 = 7779;
constexpr int mummy_atta3 = 7780;
constexpr int mummy_atta4 = 7781;
constexpr int mummy_atta5 = 7782;
constexpr int mummy_atta6 = 7783;
constexpr int mummy_atta7 = 7784;
constexpr int mummy_atta8 = 7785;
constexpr int mummy_atta9 = 7786;
constexpr int mummy_atta10 = 7787;
constexpr int mummy_atta11 = 7788;
constexpr int mummy_atta12 = 7789;
constexpr int mummy_atta13 = 7790;
constexpr int mummy_attb1 = 7791;
constexpr int mummy_attb2 = 7792;
constexpr int mummy_attb3 = 7793;
constexpr int mummy_attb4 = 7794;
constexpr int mummy_attb5 = 7795;
constexpr int mummy_attb6 = 7796;
constexpr int mummy_attb7 = 7797;
constexpr int mummy_attb8 = 7798;
constexpr int mummy_attb9 = 7799;
constexpr int mummy_attb10 = 7800;
constexpr int mummy_attb11 = 7801;
constexpr int mummy_attb12 = 7802;
constexpr int mummy_attb13 = 7803;
constexpr int mummy_attb14 = 7804;
constexpr int mummy_attc1 = 7805;
constexpr int mummy_attc2 = 7806;
constexpr int mummy_attc3 = 7807;
constexpr int mummy_attc4 = 7808;
constexpr int mummy_attc5 = 7809;
constexpr int mummy_attc6 = 7810;
constexpr int mummy_attc7 = 7811;
constexpr int mummy_attc8 = 7812;
constexpr int mummy_attc9 = 7813;
constexpr int mummy_attc10 = 7814;
constexpr int mummy_attc11 = 7815;
constexpr int mummy_attc12 = 7816;
constexpr int mummy_missile = 7817;
constexpr int mummy_paina1 = 7818;
constexpr int mummy_paina2 = 7819;
constexpr int mummy_paina3 = 7820;
constexpr int mummy_paina4 = 7821;
constexpr int mummy_paina5 = 7822;
constexpr int mummy_paina6 = 7823;
constexpr int mummy_paina7 = 7824;
constexpr int mummy_paina8 = 7825;
constexpr int mummy_paina9 = 7826;
constexpr int mummy_paina10 = 7827;
constexpr int mummy_paina11 = 7828;
constexpr int mummy_paina12 = 7829;
constexpr int mummy_painb1 = 7830;
constexpr int mummy_painb2 = 7831;
constexpr int mummy_painb3 = 7832;
constexpr int mummy_painb4 = 7833;
constexpr int mummy_painb5 = 7834;
constexpr int mummy_painb6 = 7835;
constexpr int mummy_painb7 = 7836;
constexpr int mummy_painb8 = 7837;
constexpr int mummy_painb9 = 7838;
constexpr int mummy_painb10 = 7839;
constexpr int mummy_painb11 = 7840;
constexpr int mummy_painb12 = 7841;
constexpr int mummy_painb13 = 7842;
constexpr int mummy_painb14 = 7843;
constexpr int mummy_painb15 = 7844;
constexpr int mummy_painb16 = 7845;
constexpr int mummy_painb17 = 7846;
constexpr int mummy_painb18 = 7847;
constexpr int mummy_painb19 = 7848;
constexpr int mummy_painb20 = 7849;
constexpr int mummy_painb21 = 7850;
constexpr int mummy_painb22 = 7851;
constexpr int mummy_painb23 = 7852;
constexpr int mummy_painb24 = 7853;
constexpr int mummy_painb25 = 7854;
constexpr int mummy_painb26 = 7855;
constexpr int mummy_painb27 = 7856;
constexpr int mummy_painb28 = 7857;
constexpr int mummy_painc1 = 7858;
constexpr int mummy_painc2 = 7859;
constexpr int mummy_painc3 = 7860;
constexpr int mummy_painc4 = 7861;
constexpr int mummy_painc5 = 7862;
constexpr int mummy_painc6 = 7863;
constexpr int mummy_painc7 = 7864;
constexpr int mummy_painc8 = 7865;
constexpr int mummy_painc9 = 7866;
constexpr int mummy_painc10 = 7867;
constexpr int mummy_painc11 = 7868;
constexpr int mummy_painc12 = 7869;
constexpr int mummy_painc13 = 7870;
constexpr int mummy_painc14 = 7871;
constexpr int mummy_painc15 = 7872;
constexpr int mummy_painc16 = 7873;
constexpr int mummy_painc17 = 7874;
constexpr int mummy_painc18 = 7875;
constexpr int mummy_paind1 = 7876;
constexpr int mummy_paind2 = 7877;
constexpr int mummy_paind3 = 7878;
constexpr int mummy_paind4 = 7879;
constexpr int mummy_paind5 = 7880;
constexpr int mummy_paind6 = 7881;
constexpr int mummy_paind7 = 7882;
constexpr int mummy_paind8 = 7883;
constexpr int mummy_paind9 = 7884;
constexpr int mummy_paind10 = 7885;
constexpr int mummy_paind11 = 7886;
constexpr int mummy_paind12 = 7887;
constexpr int mummy_paind13 = 7888;
constexpr int mummy_paine1 = 7889;
constexpr int mummy_paine2 = 7890;
constexpr int mummy_paine3 = 7891;
constexpr int mummy_paine4 = 7892;
constexpr int mummy_paine5 = 7893;
constexpr int mummy_paine6 = 7894;
constexpr int mummy_paine7 = 7895;
constexpr int mummy_paine8 = 7896;
constexpr int mummy_paine9 = 7897;
constexpr int mummy_paine10 = 7898;
constexpr int mummy_paine11 = 7899;
constexpr int mummy_paine12 = 7900;
constexpr int mummy_paine13 = 7901;
constexpr int mummy_paine14 = 7902;
constexpr int mummy_paine15 = 7903;
constexpr int mummy_paine16 = 7904;
constexpr int mummy_paine17 = 7905;
constexpr int mummy_paine18 = 7906;
constexpr int mummy_paine19 = 7907;
constexpr int mummy_paine20 = 7908;
constexpr int mummy_paine21 = 7909;
constexpr int mummy_paine22 = 7910;
constexpr int mummy_paine23 = 7911;
constexpr int mummy_paine24 = 7912;
constexpr int mummy_paine25 = 7913;
constexpr int mummy_paine26 = 7914;
constexpr int mummy_paine27 = 7915;
constexpr int mummy_paine28 = 7916;
constexpr int mummy_paine29 = 7917;
constexpr int mummy_paine30 = 7918;
constexpr int mummy_die = 7919;
constexpr int mummy_pain = 7920;
constexpr int mummy_sleep = 7921;
constexpr int mummy_wake = 7922;
constexpr int monster_mummy = 7923;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_mummy.qc:56
void mummy_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand1, 2);
	// void() mummy_stand1    =[  $stand1,        mummy_stand2   ] {ai_stand();};
	QCPP_STATE(0.0f, G->mummy_stand2);
	QCPP_CALL(386009, 0, qct::ai_stand);
}

// rogue_mummy.qc:57
void mummy_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand2, 2);
	// void() mummy_stand2    =[  $stand2,        mummy_stand3   ] {ai_stand();};
	QCPP_STATE(1.0f, G->mummy_stand3);
	QCPP_CALL(386012, 0, qct::ai_stand);
}

// rogue_mummy.qc:58
void mummy_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand3, 2);
	// void() mummy_stand3    =[  $stand3,        mummy_stand4   ] {ai_stand();};
	QCPP_STATE(2.0f, G->mummy_stand4);
	QCPP_CALL(386015, 0, qct::ai_stand);
}

// rogue_mummy.qc:59
void mummy_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand4, 2);
	// void() mummy_stand4    =[  $stand4,        mummy_stand5   ] {ai_stand();};
	QCPP_STATE(3.0f, G->mummy_stand5);
	QCPP_CALL(386018, 0, qct::ai_stand);
}

// rogue_mummy.qc:60
void mummy_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand5, 2);
	// void() mummy_stand5    =[  $stand5,        mummy_stand6   ] {ai_stand();};
	QCPP_STATE(4.0f, G->mummy_stand6);
	QCPP_CALL(386021, 0, qct::ai_stand);
}

// rogue_mummy.qc:61
void mummy_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand6, 2);
	// void() mummy_stand6    =[  $stand6,        mummy_stand7   ] {ai_stand();};
	QCPP_STATE(5.0f, G->mummy_stand7);
	QCPP_CALL(386024, 0, qct::ai_stand);
}

// rogue_mummy.qc:62
void mummy_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand7, 2);
	// void() mummy_stand7    =[  $stand7,        mummy_stand8   ] {ai_stand();};
	QCPP_STATE(6.0f, G->mummy_stand8);
	QCPP_CALL(386027, 0, qct::ai_stand);
}

// rogue_mummy.qc:63
void mummy_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand8, 2);
	// void() mummy_stand8    =[  $stand8,        mummy_stand9   ] {ai_stand();};
	QCPP_STATE(7.0f, G->mummy_stand9);
	QCPP_CALL(386030, 0, qct::ai_stand);
}

// rogue_mummy.qc:64
void mummy_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand9, 2);
	// void() mummy_stand9    =[  $stand9,        mummy_stand10  ] {ai_stand();};
	QCPP_STATE(8.0f, G->mummy_stand10);
	QCPP_CALL(386033, 0, qct::ai_stand);
}

// rogue_mummy.qc:65
void mummy_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand10, 2);
	// void() mummy_stand10   =[  $stand10,       mummy_stand11  ] {ai_stand();};
	QCPP_STATE(9.0f, G->mummy_stand11);
	QCPP_CALL(386036, 0, qct::ai_stand);
}

// rogue_mummy.qc:66
void mummy_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand11, 2);
	// void() mummy_stand11   =[  $stand11,       mummy_stand12  ] {ai_stand();};
	QCPP_STATE(10.0f, G->mummy_stand12);
	QCPP_CALL(386039, 0, qct::ai_stand);
}

// rogue_mummy.qc:67
void mummy_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand12, 2);
	// void() mummy_stand12   =[  $stand12,       mummy_stand13  ] {ai_stand();};
	QCPP_STATE(11.0f, G->mummy_stand13);
	QCPP_CALL(386042, 0, qct::ai_stand);
}

// rogue_mummy.qc:68
void mummy_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand13, 2);
	// void() mummy_stand13   =[  $stand13,       mummy_stand14  ] {ai_stand();};
	QCPP_STATE(12.0f, G->mummy_stand14);
	QCPP_CALL(386045, 0, qct::ai_stand);
}

// rogue_mummy.qc:69
void mummy_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand14, 2);
	// void() mummy_stand14   =[  $stand14,       mummy_stand15  ] {ai_stand();};
	QCPP_STATE(13.0f, G->mummy_stand15);
	QCPP_CALL(386048, 0, qct::ai_stand);
}

// rogue_mummy.qc:70
void mummy_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_stand15, 2);
	// void() mummy_stand15   =[  $stand15,       mummy_stand1   ] {ai_stand();};
	QCPP_STATE(14.0f, G->mummy_stand1);
	QCPP_CALL(386051, 0, qct::ai_stand);
}

// rogue_mummy.qc:72
void mummy_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk1, 3);
	// void() mummy_walk1     =[  $walk1,     mummy_walk2    ] {ai_walk(0);};
	QCPP_STATE(15.0f, G->mummy_walk2);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386055, 1, qct::ai_walk);
}

// rogue_mummy.qc:73
void mummy_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk2, 3);
	// void() mummy_walk2     =[  $walk2,     mummy_walk3    ] {ai_walk(3);};
	QCPP_STATE(16.0f, G->mummy_walk3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(386059, 1, qct::ai_walk);
}

// rogue_mummy.qc:74
void mummy_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk3, 3);
	// void() mummy_walk3     =[  $walk3,     mummy_walk4    ] {ai_walk(5);};
	QCPP_STATE(17.0f, G->mummy_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(386063, 1, qct::ai_walk);
}

// rogue_mummy.qc:75
void mummy_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk4, 3);
	// void() mummy_walk4     =[  $walk4,     mummy_walk5    ] {ai_walk(4);};
	QCPP_STATE(18.0f, G->mummy_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(386067, 1, qct::ai_walk);
}

// rogue_mummy.qc:76
void mummy_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk5, 3);
	// void() mummy_walk5     =[  $walk5,     mummy_walk6    ] {ai_walk(2);};
	QCPP_STATE(19.0f, G->mummy_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(386071, 1, qct::ai_walk);
}

// rogue_mummy.qc:77
void mummy_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk6, 3);
	// void() mummy_walk6     =[  $walk6,     mummy_walk7    ] {ai_walk(0);};
	QCPP_STATE(20.0f, G->mummy_walk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386075, 1, qct::ai_walk);
}

// rogue_mummy.qc:78
void mummy_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk7, 3);
	// void() mummy_walk7     =[  $walk7,     mummy_walk8    ] {ai_walk(0);};
	QCPP_STATE(21.0f, G->mummy_walk8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386079, 1, qct::ai_walk);
}

// rogue_mummy.qc:79
void mummy_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk8, 3);
	// void() mummy_walk8     =[  $walk8,     mummy_walk9    ] {ai_walk(0);};
	QCPP_STATE(22.0f, G->mummy_walk9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386083, 1, qct::ai_walk);
}

// rogue_mummy.qc:80
void mummy_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk9, 3);
	// void() mummy_walk9     =[  $walk9,     mummy_walk10   ] {ai_walk(0);};
	QCPP_STATE(23.0f, G->mummy_walk10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386087, 1, qct::ai_walk);
}

// rogue_mummy.qc:81
void mummy_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk10, 3);
	// void() mummy_walk10    =[  $walk10,    mummy_walk11   ] {ai_walk(0);};
	QCPP_STATE(24.0f, G->mummy_walk11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386091, 1, qct::ai_walk);
}

// rogue_mummy.qc:82
void mummy_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk11, 3);
	// void() mummy_walk11    =[  $walk11,    mummy_walk12   ] {ai_walk(3);};
	QCPP_STATE(25.0f, G->mummy_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(386095, 1, qct::ai_walk);
}

// rogue_mummy.qc:83
void mummy_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk12, 3);
	// void() mummy_walk12    =[  $walk12,    mummy_walk13   ] {ai_walk(4);};
	QCPP_STATE(26.0f, G->mummy_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(386099, 1, qct::ai_walk);
}

// rogue_mummy.qc:84
void mummy_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk13, 3);
	// void() mummy_walk13    =[  $walk13,    mummy_walk14   ] {ai_walk(2);};
	QCPP_STATE(27.0f, G->mummy_walk14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(386103, 1, qct::ai_walk);
}

// rogue_mummy.qc:85
void mummy_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk14, 3);
	// void() mummy_walk14    =[  $walk14,    mummy_walk15   ] {ai_walk(0);};
	QCPP_STATE(28.0f, G->mummy_walk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386107, 1, qct::ai_walk);
}

// rogue_mummy.qc:86
void mummy_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk15, 3);
	// void() mummy_walk15    =[  $walk15,    mummy_walk16   ] {ai_walk(0);};
	QCPP_STATE(29.0f, G->mummy_walk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386111, 1, qct::ai_walk);
}

// rogue_mummy.qc:87
void mummy_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk16, 3);
	// void() mummy_walk16    =[  $walk16,    mummy_walk17   ] {ai_walk(0);};
	QCPP_STATE(30.0f, G->mummy_walk17);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386115, 1, qct::ai_walk);
}

// rogue_mummy.qc:88
void mummy_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk17, 3);
	// void() mummy_walk17    =[  $walk17,    mummy_walk18   ] {ai_walk(0);};
	QCPP_STATE(31.0f, G->mummy_walk18);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386119, 1, qct::ai_walk);
}

// rogue_mummy.qc:89
void mummy_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk18, 3);
	// void() mummy_walk18    =[  $walk18,    mummy_walk19   ] {ai_walk(0);};
	QCPP_STATE(32.0f, G->mummy_walk19);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386123, 1, qct::ai_walk);
}

// rogue_mummy.qc:90
void mummy_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_walk19, 3);
	bool t0;
	// void() mummy_walk19    =[  $walk19,    mummy_walk1    ]
	QCPP_STATE(33.0f, G->mummy_walk1);
	// ai_walk(0);
	qc::ai_walk(0.0f);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// rogue_mummy.qc:97
void mummy_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run1, 3);
	// void() mummy_run1      =[  $run1,      mummy_run2 ] {ai_run(2);self.inpain = 0;};
	QCPP_STATE(34.0f, G->mummy_run2);
	qc::ai_run(2.0f);
	game::self ().set (&qfields::inpain, 0.0f);
}

// rogue_mummy.qc:98
void mummy_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run2, 3);
	// void() mummy_run2      =[  $run2,      mummy_run3 ] {ai_run(2);};
	QCPP_STATE(35.0f, G->mummy_run3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(386146, 1, qct::ai_run);
}

// rogue_mummy.qc:99
void mummy_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run3, 3);
	// void() mummy_run3      =[  $run3,      mummy_run4 ] {ai_run(0);};
	QCPP_STATE(36.0f, G->mummy_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386150, 1, qct::ai_run);
}

// rogue_mummy.qc:100
void mummy_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run4, 3);
	// void() mummy_run4      =[  $run4,      mummy_run5 ] {ai_run(2);};
	QCPP_STATE(37.0f, G->mummy_run5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(386154, 1, qct::ai_run);
}

// rogue_mummy.qc:101
void mummy_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run5, 3);
	// void() mummy_run5      =[  $run5,      mummy_run6 ] {ai_run(4);};
	QCPP_STATE(38.0f, G->mummy_run6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(386158, 1, qct::ai_run);
}

// rogue_mummy.qc:102
void mummy_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run6, 3);
	// void() mummy_run6      =[  $run6,      mummy_run7 ] {ai_run(6);};
	QCPP_STATE(39.0f, G->mummy_run7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(386162, 1, qct::ai_run);
}

// rogue_mummy.qc:103
void mummy_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run7, 3);
	// void() mummy_run7      =[  $run7,      mummy_run8 ] {ai_run(8);};
	QCPP_STATE(40.0f, G->mummy_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(386166, 1, qct::ai_run);
}

// rogue_mummy.qc:104
void mummy_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run8, 3);
	// void() mummy_run8      =[  $run8,      mummy_run9 ] {ai_run(8);};
	QCPP_STATE(41.0f, G->mummy_run9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(386170, 1, qct::ai_run);
}

// rogue_mummy.qc:105
void mummy_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run9, 3);
	// void() mummy_run9      =[  $run9,      mummy_run10    ] {ai_run(4);};
	QCPP_STATE(42.0f, G->mummy_run10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(386174, 1, qct::ai_run);
}

// rogue_mummy.qc:106
void mummy_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run10, 3);
	// void() mummy_run10     =[  $run10,     mummy_run11    ] {ai_run(0);};
	QCPP_STATE(43.0f, G->mummy_run11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386178, 1, qct::ai_run);
}

// rogue_mummy.qc:107
void mummy_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run11, 3);
	// void() mummy_run11     =[  $run11,     mummy_run12    ] {ai_run(0);};
	QCPP_STATE(44.0f, G->mummy_run12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386182, 1, qct::ai_run);
}

// rogue_mummy.qc:108
void mummy_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run12, 3);
	// void() mummy_run12     =[  $run12,     mummy_run13    ] {ai_run(0);};
	QCPP_STATE(45.0f, G->mummy_run13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(386186, 1, qct::ai_run);
}

// rogue_mummy.qc:109
void mummy_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run13, 3);
	// void() mummy_run13     =[  $run13,     mummy_run14    ] {ai_run(4);};
	QCPP_STATE(46.0f, G->mummy_run14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(386190, 1, qct::ai_run);
}

// rogue_mummy.qc:110
void mummy_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run14, 3);
	// void() mummy_run14     =[  $run14,     mummy_run15    ] {ai_run(8);};
	QCPP_STATE(47.0f, G->mummy_run15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(386194, 1, qct::ai_run);
}

// rogue_mummy.qc:111
void mummy_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run15, 3);
	// void() mummy_run15     =[  $run15,     mummy_run16    ] {ai_run(12);};
	QCPP_STATE(48.0f, G->mummy_run16);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(386198, 1, qct::ai_run);
}

// rogue_mummy.qc:112
void mummy_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run16, 3);
	// void() mummy_run16     =[  $run16,     mummy_run17    ] {ai_run(14);};
	QCPP_STATE(49.0f, G->mummy_run17);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(386202, 1, qct::ai_run);
}

// rogue_mummy.qc:113
void mummy_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run17, 3);
	// void() mummy_run17     =[  $run17,     mummy_run18    ] {ai_run(6);};
	QCPP_STATE(50.0f, G->mummy_run18);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(386206, 1, qct::ai_run);
}

// rogue_mummy.qc:114
void mummy_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_run18, 3);
	bool t0;
	// void() mummy_run18     =[  $run18,     mummy_run1 ]
	QCPP_STATE(51.0f, G->mummy_run1);
	// ai_run(16);
	qc::ai_run(16.0f);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// if(random() > 0.8)
	t0 = qbi::random() > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle1.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55617, "zombie/z_idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// rogue_mummy.qc:132
void mummyGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummyGrenadeTouch, 3);
	float mummyDamage;
	int t0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;     // don't explode on owner
		return;
	}
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// mummyDamage = 15 + random() * 15;
		t0 = QI(qbi::random() * 15.0f);
		mummyDamage = 15.0f + QF(t0);
		// VR_Proj_Begin(QVR_PROJ_BOLT, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin(G->TRUE_, 0.0f);
		// T_Damage(other, self, self.owner, mummyDamage);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), mummyDamage);
		// sound(self, CHAN_WEAPON, "zombie/z_hit.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(55623, "zombie/z_hit.wav"), 1.0f, G->TRUE_);
		// VR_Proj_End();
		qc::VR_Proj_End();
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// sound(self, CHAN_WEAPON, "zombie/z_miss.wav", 1, ATTN_NORM);   // bounce sound
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55197, "zombie/z_miss.wav"), 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Remove;
	game::self ().set (&qfields::touch, G->SUB_Remove);
	// };
}

// rogue_mummy.qc:160
void mummyFireGrenade (glm::vec3 st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummyFireGrenade, 6);
	const Ent self = game::self ();
	int missile, t0;
	glm::vec3 org, v0;
	// sound(self, CHAN_WEAPON, "zombie/z_shot1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55618, "zombie/z_shot1.wav"), 1.0f, G->TRUE_);
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, G->self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag(missile);
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// org = self.origin + st_x * v_forward + st_y * v_right + (st_z - 24) * v_up;
	v0 = self->origin + (st.x * G->v_forward);
	v0 = v0 + (st.y * G->v_right);
	org = v0 + ((st.z - 24.0f) * G->v_up);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// if(!VR_AI_ShotReady(org)) { remove(missile); return; }
	t0 = QI(qc::VR_AI_ShotReady(org));
	if (!t0)
	{
		QBUILTIN(qb::remove, missile);
		return;
	}
	// missile.velocity = normalize(VR_AI_Origin(self.enemy) - org);
	QSETV(OFS_RETURN, qbi::normalize(qc::VR_AI_Origin(QI(self->enemy.bits ())) - org));
	Ent (missile).set (&qfields::velocity, QV(OFS_RETURN));
	// missile.velocity = missile.velocity * 600;
	Ent (missile).set (&qfields::velocity, E(missile)->velocity * 600.0f);
	// missile.velocity_z = 200;
	QSETF(missile, fld::velocity_z, 386314, 200.0f);
	// missile.velocity = VR_AimCone_Bend(missile.velocity, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	QSETV(OFS_RETURN, qc::VR_AimCone_Bend(E(missile)->velocity, G->VR_ATT_DAGGER_));
	Ent (missile).set (&qfields::velocity, QV(OFS_RETURN));
	// missile.avelocity = '3000 1000 2000';
	Ent (missile).set (&qfields::avelocity, glm::vec3(3000.0f, 1000.0f, 2000.0f));
	// missile.touch = mummyGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->mummyGrenadeTouch);
	// missile.nextthink = time + 2.5;
	Ent (missile).set (&qfields::nextthink, G->time + 2.5f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/zom_gib.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(55616, "progs/zom_gib.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, org);
	QBUILTIN(qb::setorigin, missile, org);
	// };
}

// rogue_mummy.qc:199
void mummy_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta1, 2);
	// void() mummy_atta1     =[  $atta1,     mummy_atta2    ] {ai_face();};
	QCPP_STATE(52.0f, G->mummy_atta2);
	QCPP_CALL(386342, 0, qct::ai_face);
}

// rogue_mummy.qc:200
void mummy_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta2, 2);
	// void() mummy_atta2     =[  $atta2,     mummy_atta3    ] {ai_face();};
	QCPP_STATE(53.0f, G->mummy_atta3);
	QCPP_CALL(386345, 0, qct::ai_face);
}

// rogue_mummy.qc:201
void mummy_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta3, 2);
	// void() mummy_atta3     =[  $atta3,     mummy_atta4    ] {ai_face();};
	QCPP_STATE(54.0f, G->mummy_atta4);
	QCPP_CALL(386348, 0, qct::ai_face);
}

// rogue_mummy.qc:202
void mummy_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta4, 2);
	// void() mummy_atta4     =[  $atta4,     mummy_atta5    ] {ai_face();};
	QCPP_STATE(55.0f, G->mummy_atta5);
	QCPP_CALL(386351, 0, qct::ai_face);
}

// rogue_mummy.qc:203
void mummy_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta5, 2);
	// void() mummy_atta5     =[  $atta5,     mummy_atta6    ] {ai_face();};
	QCPP_STATE(56.0f, G->mummy_atta6);
	QCPP_CALL(386354, 0, qct::ai_face);
}

// rogue_mummy.qc:204
void mummy_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta6, 2);
	// void() mummy_atta6     =[  $atta6,     mummy_atta7    ] {ai_face();};
	QCPP_STATE(57.0f, G->mummy_atta7);
	QCPP_CALL(386357, 0, qct::ai_face);
}

// rogue_mummy.qc:205
void mummy_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta7, 2);
	// void() mummy_atta7     =[  $atta7,     mummy_atta8    ] {ai_face();};
	QCPP_STATE(58.0f, G->mummy_atta8);
	QCPP_CALL(386360, 0, qct::ai_face);
}

// rogue_mummy.qc:206
void mummy_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta8, 2);
	// void() mummy_atta8     =[  $atta8,     mummy_atta9    ] {ai_face();};
	QCPP_STATE(59.0f, G->mummy_atta9);
	QCPP_CALL(386363, 0, qct::ai_face);
}

// rogue_mummy.qc:207
void mummy_atta9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta9, 2);
	// void() mummy_atta9     =[  $atta9,     mummy_atta10   ] {ai_face();};
	QCPP_STATE(60.0f, G->mummy_atta10);
	QCPP_CALL(386366, 0, qct::ai_face);
}

// rogue_mummy.qc:208
void mummy_atta10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta10, 2);
	// void() mummy_atta10    =[  $atta10,    mummy_atta11   ] {ai_face();};
	QCPP_STATE(61.0f, G->mummy_atta11);
	QCPP_CALL(386369, 0, qct::ai_face);
}

// rogue_mummy.qc:209
void mummy_atta11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta11, 2);
	// void() mummy_atta11    =[  $atta11,    mummy_atta12   ] {ai_face();};
	QCPP_STATE(62.0f, G->mummy_atta12);
	QCPP_CALL(386372, 0, qct::ai_face);
}

// rogue_mummy.qc:210
void mummy_atta12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta12, 2);
	// void() mummy_atta12    =[  $atta12,    mummy_atta13   ] {ai_face();};
	QCPP_STATE(63.0f, G->mummy_atta13);
	QCPP_CALL(386375, 0, qct::ai_face);
}

// rogue_mummy.qc:211
void mummy_atta13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_atta13, 2);
	// void() mummy_atta13    =[  $atta13,    mummy_run1 ]
	QCPP_STATE(64.0f, G->mummy_run1);
	// { ai_face(); mummyFireGrenade('-10 -22 30'); };
	QCPP_CALL(386378, 0, qct::ai_face);
	QSETV(OFS_PARM0, glm::vec3(-10.0f, -22.0f, 30.0f));
	QCPP_CALL(386380, 1, qct::mummyFireGrenade);
}

// rogue_mummy.qc:214
void mummy_attb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb1, 2);
	// void() mummy_attb1     =[  $attb1,     mummy_attb2    ] {ai_face();};
	QCPP_STATE(65.0f, G->mummy_attb2);
	QCPP_CALL(386383, 0, qct::ai_face);
}

// rogue_mummy.qc:215
void mummy_attb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb2, 2);
	// void() mummy_attb2     =[  $attb2,     mummy_attb3    ] {ai_face();};
	QCPP_STATE(66.0f, G->mummy_attb3);
	QCPP_CALL(386386, 0, qct::ai_face);
}

// rogue_mummy.qc:216
void mummy_attb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb3, 2);
	// void() mummy_attb3     =[  $attb3,     mummy_attb4    ] {ai_face();};
	QCPP_STATE(67.0f, G->mummy_attb4);
	QCPP_CALL(386389, 0, qct::ai_face);
}

// rogue_mummy.qc:217
void mummy_attb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb4, 2);
	// void() mummy_attb4     =[  $attb4,     mummy_attb5    ] {ai_face();};
	QCPP_STATE(68.0f, G->mummy_attb5);
	QCPP_CALL(386392, 0, qct::ai_face);
}

// rogue_mummy.qc:218
void mummy_attb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb5, 2);
	// void() mummy_attb5     =[  $attb5,     mummy_attb6    ] {ai_face();};
	QCPP_STATE(69.0f, G->mummy_attb6);
	QCPP_CALL(386395, 0, qct::ai_face);
}

// rogue_mummy.qc:219
void mummy_attb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb6, 2);
	// void() mummy_attb6     =[  $attb6,     mummy_attb7    ] {ai_face();};
	QCPP_STATE(70.0f, G->mummy_attb7);
	QCPP_CALL(386398, 0, qct::ai_face);
}

// rogue_mummy.qc:220
void mummy_attb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb7, 2);
	// void() mummy_attb7     =[  $attb7,     mummy_attb8    ] {ai_face();};
	QCPP_STATE(71.0f, G->mummy_attb8);
	QCPP_CALL(386401, 0, qct::ai_face);
}

// rogue_mummy.qc:221
void mummy_attb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb8, 2);
	// void() mummy_attb8     =[  $attb8,     mummy_attb9    ] {ai_face();};
	QCPP_STATE(72.0f, G->mummy_attb9);
	QCPP_CALL(386404, 0, qct::ai_face);
}

// rogue_mummy.qc:222
void mummy_attb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb9, 2);
	// void() mummy_attb9     =[  $attb9,     mummy_attb10   ] {ai_face();};
	QCPP_STATE(73.0f, G->mummy_attb10);
	QCPP_CALL(386407, 0, qct::ai_face);
}

// rogue_mummy.qc:223
void mummy_attb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb10, 2);
	// void() mummy_attb10    =[  $attb10,    mummy_attb11   ] {ai_face();};
	QCPP_STATE(74.0f, G->mummy_attb11);
	QCPP_CALL(386410, 0, qct::ai_face);
}

// rogue_mummy.qc:224
void mummy_attb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb11, 2);
	// void() mummy_attb11    =[  $attb11,    mummy_attb12   ] {ai_face();};
	QCPP_STATE(75.0f, G->mummy_attb12);
	QCPP_CALL(386413, 0, qct::ai_face);
}

// rogue_mummy.qc:225
void mummy_attb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb12, 2);
	// void() mummy_attb12    =[  $attb12,    mummy_attb13   ] {ai_face();};
	QCPP_STATE(76.0f, G->mummy_attb13);
	QCPP_CALL(386416, 0, qct::ai_face);
}

// rogue_mummy.qc:226
void mummy_attb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb13, 2);
	// void() mummy_attb13    =[  $attb13,    mummy_attb14   ] {ai_face();};
	QCPP_STATE(77.0f, G->mummy_attb14);
	QCPP_CALL(386419, 0, qct::ai_face);
}

// rogue_mummy.qc:227
void mummy_attb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attb14, 2);
	// void() mummy_attb14    =[  $attb13,    mummy_run1 ]
	QCPP_STATE(77.0f, G->mummy_run1);
	// { ai_face(); mummyFireGrenade('-10 -24 29'); };
	QCPP_CALL(386422, 0, qct::ai_face);
	QSETV(OFS_PARM0, glm::vec3(-10.0f, -24.0f, 29.0f));
	QCPP_CALL(386424, 1, qct::mummyFireGrenade);
}

// rogue_mummy.qc:230
void mummy_attc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc1, 2);
	// void() mummy_attc1     =[  $attc1,     mummy_attc2    ] {ai_face();};
	QCPP_STATE(79.0f, G->mummy_attc2);
	QCPP_CALL(386427, 0, qct::ai_face);
}

// rogue_mummy.qc:231
void mummy_attc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc2, 2);
	// void() mummy_attc2     =[  $attc2,     mummy_attc3    ] {ai_face();};
	QCPP_STATE(80.0f, G->mummy_attc3);
	QCPP_CALL(386430, 0, qct::ai_face);
}

// rogue_mummy.qc:232
void mummy_attc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc3, 2);
	// void() mummy_attc3     =[  $attc3,     mummy_attc4    ] {ai_face();};
	QCPP_STATE(81.0f, G->mummy_attc4);
	QCPP_CALL(386433, 0, qct::ai_face);
}

// rogue_mummy.qc:233
void mummy_attc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc4, 2);
	// void() mummy_attc4     =[  $attc4,     mummy_attc5    ] {ai_face();};
	QCPP_STATE(82.0f, G->mummy_attc5);
	QCPP_CALL(386436, 0, qct::ai_face);
}

// rogue_mummy.qc:234
void mummy_attc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc5, 2);
	// void() mummy_attc5     =[  $attc5,     mummy_attc6    ] {ai_face();};
	QCPP_STATE(83.0f, G->mummy_attc6);
	QCPP_CALL(386439, 0, qct::ai_face);
}

// rogue_mummy.qc:235
void mummy_attc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc6, 2);
	// void() mummy_attc6     =[  $attc6,     mummy_attc7    ] {ai_face();};
	QCPP_STATE(84.0f, G->mummy_attc7);
	QCPP_CALL(386442, 0, qct::ai_face);
}

// rogue_mummy.qc:236
void mummy_attc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc7, 2);
	// void() mummy_attc7     =[  $attc7,     mummy_attc8    ] {ai_face();};
	QCPP_STATE(85.0f, G->mummy_attc8);
	QCPP_CALL(386445, 0, qct::ai_face);
}

// rogue_mummy.qc:237
void mummy_attc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc8, 2);
	// void() mummy_attc8     =[  $attc8,     mummy_attc9    ] {ai_face();};
	QCPP_STATE(86.0f, G->mummy_attc9);
	QCPP_CALL(386448, 0, qct::ai_face);
}

// rogue_mummy.qc:238
void mummy_attc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc9, 2);
	// void() mummy_attc9     =[  $attc9,     mummy_attc10   ] {ai_face();};
	QCPP_STATE(87.0f, G->mummy_attc10);
	QCPP_CALL(386451, 0, qct::ai_face);
}

// rogue_mummy.qc:239
void mummy_attc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc10, 2);
	// void() mummy_attc10    =[  $attc10,    mummy_attc11   ] {ai_face();};
	QCPP_STATE(88.0f, G->mummy_attc11);
	QCPP_CALL(386454, 0, qct::ai_face);
}

// rogue_mummy.qc:240
void mummy_attc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc11, 2);
	// void() mummy_attc11    =[  $attc11,    mummy_attc12   ] {ai_face();};
	QCPP_STATE(89.0f, G->mummy_attc12);
	QCPP_CALL(386457, 0, qct::ai_face);
}

// rogue_mummy.qc:241
void mummy_attc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_attc12, 2);
	// void() mummy_attc12    =[  $attc12,    mummy_run1     ]
	QCPP_STATE(90.0f, G->mummy_run1);
	// { ai_face(); mummyFireGrenade('-12 -19 29'); };
	QCPP_CALL(386460, 0, qct::ai_face);
	QSETV(OFS_PARM0, glm::vec3(-12.0f, -19.0f, 29.0f));
	QCPP_CALL(386462, 1, qct::mummyFireGrenade);
}

// rogue_mummy.qc:245
void mummy_missile ()
{
	const FnFrame frame (fnum::mummy_missile, 1);
	float r;
	// r = random();
	r = qbi::random();
	// if(r < 0.3)
	if (r < 0.300000012f)
	{
		// mummy_atta1();
		qc::mummy_atta1();
		// };
		return;
	}
	// else if(r < 0.6)
	if (r < 0.600000024f)
	{
		// mummy_attb1();
		qc::mummy_attb1();
		// };
		return;
	}
	// mummy_attc1();
	qc::mummy_attc1();
	// };
}

// rogue_mummy.qc:267
void mummy_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina1, 7);
	// void() mummy_paina1    =[  $paina1,    mummy_paina2   ]
	QCPP_STATE(91.0f, G->mummy_paina2);
	// {sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55620, "zombie/z_pain.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(386482, 5, qct::sound);
}

// rogue_mummy.qc:269
void mummy_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina2, 3);
	// void() mummy_paina2    =[  $paina2,    mummy_paina3   ] {ai_painforward(3);};
	QCPP_STATE(92.0f, G->mummy_paina3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(386486, 1, qct::ai_painforward);
}

// rogue_mummy.qc:270
void mummy_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina3, 3);
	// void() mummy_paina3    =[  $paina3,    mummy_paina4   ] {ai_painforward(1);};
	QCPP_STATE(93.0f, G->mummy_paina4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386490, 1, qct::ai_painforward);
}

// rogue_mummy.qc:271
void mummy_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina4, 3);
	// void() mummy_paina4    =[  $paina4,    mummy_paina5   ] {ai_pain(1);};
	QCPP_STATE(94.0f, G->mummy_paina5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386494, 1, qct::ai_pain);
}

// rogue_mummy.qc:272
void mummy_paina5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina5, 3);
	// void() mummy_paina5    =[  $paina5,    mummy_paina6   ] {ai_pain(3);};
	QCPP_STATE(95.0f, G->mummy_paina6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(386498, 1, qct::ai_pain);
}

// rogue_mummy.qc:273
void mummy_paina6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina6, 3);
	// void() mummy_paina6    =[  $paina6,    mummy_paina7   ] {ai_pain(1);};
	QCPP_STATE(96.0f, G->mummy_paina7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386502, 1, qct::ai_pain);
}

// rogue_mummy.qc:274
void mummy_paina7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina7, 2);
	// void() mummy_paina7    =[  $paina7,    mummy_paina8   ] {};
	QCPP_STATE(97.0f, G->mummy_paina8);
}

// rogue_mummy.qc:275
void mummy_paina8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina8, 2);
	// void() mummy_paina8    =[  $paina8,    mummy_paina9   ] {};
	QCPP_STATE(98.0f, G->mummy_paina9);
}

// rogue_mummy.qc:276
void mummy_paina9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina9, 2);
	// void() mummy_paina9    =[  $paina9,    mummy_paina10  ] {};
	QCPP_STATE(99.0f, G->mummy_paina10);
}

// rogue_mummy.qc:277
void mummy_paina10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina10, 2);
	// void() mummy_paina10   =[  $paina10,   mummy_paina11  ] {};
	QCPP_STATE(100.0f, G->mummy_paina11);
}

// rogue_mummy.qc:278
void mummy_paina11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina11, 2);
	// void() mummy_paina11   =[  $paina11,   mummy_paina12  ] {};
	QCPP_STATE(101.0f, G->mummy_paina12);
}

// rogue_mummy.qc:279
void mummy_paina12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paina12, 2);
	// void() mummy_paina12   =[  $paina12,   mummy_run1     ] {};
	QCPP_STATE(102.0f, G->mummy_run1);
}

// rogue_mummy.qc:281
void mummy_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb1, 7);
	// void() mummy_painb1    =[  $painb1,    mummy_painb2   ]
	QCPP_STATE(103.0f, G->mummy_painb2);
	// {sound(self, CHAN_VOICE, "zombie/z_pain1.wav", 1, ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55621, "zombie/z_pain1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(386522, 5, qct::sound);
}

// rogue_mummy.qc:283
void mummy_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb2, 3);
	// void() mummy_painb2    =[  $painb2,    mummy_painb3   ] {ai_pain(2);};
	QCPP_STATE(104.0f, G->mummy_painb3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(386526, 1, qct::ai_pain);
}

// rogue_mummy.qc:284
void mummy_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb3, 3);
	// void() mummy_painb3    =[  $painb3,    mummy_painb4   ] {ai_pain(8);};
	QCPP_STATE(105.0f, G->mummy_painb4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(386530, 1, qct::ai_pain);
}

// rogue_mummy.qc:285
void mummy_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb4, 3);
	// void() mummy_painb4    =[  $painb4,    mummy_painb5   ] {ai_pain(6);};
	QCPP_STATE(106.0f, G->mummy_painb5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(386534, 1, qct::ai_pain);
}

// rogue_mummy.qc:286
void mummy_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb5, 3);
	// void() mummy_painb5    =[  $painb5,    mummy_painb6   ] {ai_pain(2);};
	QCPP_STATE(107.0f, G->mummy_painb6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(386538, 1, qct::ai_pain);
}

// rogue_mummy.qc:287
void mummy_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb6, 2);
	// void() mummy_painb6    =[  $painb6,    mummy_painb7   ] {};
	QCPP_STATE(108.0f, G->mummy_painb7);
}

// rogue_mummy.qc:288
void mummy_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb7, 2);
	// void() mummy_painb7    =[  $painb7,    mummy_painb8   ] {};
	QCPP_STATE(109.0f, G->mummy_painb8);
}

// rogue_mummy.qc:289
void mummy_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb8, 2);
	// void() mummy_painb8    =[  $painb8,    mummy_painb9   ] {};
	QCPP_STATE(110.0f, G->mummy_painb9);
}

// rogue_mummy.qc:290
void mummy_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb9, 7);
	// void() mummy_painb9    =[  $painb9,    mummy_painb10  ]
	QCPP_STATE(111.0f, G->mummy_painb10);
	// {sound(self, CHAN_BODY, "zombie/z_fall.wav", 1, ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(55622, "zombie/z_fall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(386552, 5, qct::sound);
}

// rogue_mummy.qc:292
void mummy_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb10, 2);
	// void() mummy_painb10   =[  $painb10,   mummy_painb11  ] {};
	QCPP_STATE(112.0f, G->mummy_painb11);
}

// rogue_mummy.qc:293
void mummy_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb11, 2);
	// void() mummy_painb11   =[  $painb11,   mummy_painb12  ] {};
	QCPP_STATE(113.0f, G->mummy_painb12);
}

// rogue_mummy.qc:294
void mummy_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb12, 2);
	// void() mummy_painb12   =[  $painb12,   mummy_painb13  ] {};
	QCPP_STATE(114.0f, G->mummy_painb13);
}

// rogue_mummy.qc:295
void mummy_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb13, 2);
	// void() mummy_painb13   =[  $painb13,   mummy_painb14  ] {};
	QCPP_STATE(115.0f, G->mummy_painb14);
}

// rogue_mummy.qc:296
void mummy_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb14, 2);
	// void() mummy_painb14   =[  $painb14,   mummy_painb15  ] {};
	QCPP_STATE(116.0f, G->mummy_painb15);
}

// rogue_mummy.qc:297
void mummy_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb15, 2);
	// void() mummy_painb15   =[  $painb15,   mummy_painb16  ] {};
	QCPP_STATE(117.0f, G->mummy_painb16);
}

// rogue_mummy.qc:298
void mummy_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb16, 2);
	// void() mummy_painb16   =[  $painb16,   mummy_painb17  ] {};
	QCPP_STATE(118.0f, G->mummy_painb17);
}

// rogue_mummy.qc:299
void mummy_painb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb17, 2);
	// void() mummy_painb17   =[  $painb17,   mummy_painb18  ] {};
	QCPP_STATE(119.0f, G->mummy_painb18);
}

// rogue_mummy.qc:300
void mummy_painb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb18, 2);
	// void() mummy_painb18   =[  $painb18,   mummy_painb19  ] {};
	QCPP_STATE(120.0f, G->mummy_painb19);
}

// rogue_mummy.qc:301
void mummy_painb19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb19, 2);
	// void() mummy_painb19   =[  $painb19,   mummy_painb20  ] {};
	QCPP_STATE(121.0f, G->mummy_painb20);
}

// rogue_mummy.qc:302
void mummy_painb20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb20, 2);
	// void() mummy_painb20   =[  $painb20,   mummy_painb21  ] {};
	QCPP_STATE(122.0f, G->mummy_painb21);
}

// rogue_mummy.qc:303
void mummy_painb21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb21, 2);
	// void() mummy_painb21   =[  $painb21,   mummy_painb22  ] {};
	QCPP_STATE(123.0f, G->mummy_painb22);
}

// rogue_mummy.qc:304
void mummy_painb22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb22, 2);
	// void() mummy_painb22   =[  $painb22,   mummy_painb23  ] {};
	QCPP_STATE(124.0f, G->mummy_painb23);
}

// rogue_mummy.qc:305
void mummy_painb23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb23, 2);
	// void() mummy_painb23   =[  $painb23,   mummy_painb24  ] {};
	QCPP_STATE(125.0f, G->mummy_painb24);
}

// rogue_mummy.qc:306
void mummy_painb24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb24, 2);
	// void() mummy_painb24   =[  $painb24,   mummy_painb25  ] {};
	QCPP_STATE(126.0f, G->mummy_painb25);
}

// rogue_mummy.qc:307
void mummy_painb25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb25, 3);
	// void() mummy_painb25   =[  $painb25,   mummy_painb26  ] {ai_painforward(1);};
	QCPP_STATE(127.0f, G->mummy_painb26);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386586, 1, qct::ai_painforward);
}

// rogue_mummy.qc:308
void mummy_painb26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb26, 2);
	// void() mummy_painb26   =[  $painb26,   mummy_painb27  ] {};
	QCPP_STATE(128.0f, G->mummy_painb27);
}

// rogue_mummy.qc:309
void mummy_painb27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb27, 2);
	// void() mummy_painb27   =[  $painb27,   mummy_painb28  ] {};
	QCPP_STATE(129.0f, G->mummy_painb28);
}

// rogue_mummy.qc:310
void mummy_painb28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painb28, 2);
	// void() mummy_painb28   =[  $painb28,   mummy_run1     ] {};
	QCPP_STATE(130.0f, G->mummy_run1);
}

// rogue_mummy.qc:312
void mummy_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc1, 7);
	// void() mummy_painc1    =[  $painc1,    mummy_painc2   ]
	QCPP_STATE(131.0f, G->mummy_painc2);
	// {sound(self, CHAN_VOICE, "zombie/z_pain1.wav", 1, ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55621, "zombie/z_pain1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(386600, 5, qct::sound);
}

// rogue_mummy.qc:314
void mummy_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc2, 2);
	// void() mummy_painc2    =[  $painc2,    mummy_painc3   ] {};
	QCPP_STATE(132.0f, G->mummy_painc3);
}

// rogue_mummy.qc:315
void mummy_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc3, 3);
	// void() mummy_painc3    =[  $painc3,    mummy_painc4   ] {ai_pain(3);};
	QCPP_STATE(133.0f, G->mummy_painc4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(386606, 1, qct::ai_pain);
}

// rogue_mummy.qc:316
void mummy_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc4, 3);
	// void() mummy_painc4    =[  $painc4,    mummy_painc5   ] {ai_pain(1);};
	QCPP_STATE(134.0f, G->mummy_painc5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386610, 1, qct::ai_pain);
}

// rogue_mummy.qc:317
void mummy_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc5, 2);
	// void() mummy_painc5    =[  $painc5,    mummy_painc6   ] {};
	QCPP_STATE(135.0f, G->mummy_painc6);
}

// rogue_mummy.qc:318
void mummy_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc6, 2);
	// void() mummy_painc6    =[  $painc6,    mummy_painc7   ] {};
	QCPP_STATE(136.0f, G->mummy_painc7);
}

// rogue_mummy.qc:319
void mummy_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc7, 2);
	// void() mummy_painc7    =[  $painc7,    mummy_painc8   ] {};
	QCPP_STATE(137.0f, G->mummy_painc8);
}

// rogue_mummy.qc:320
void mummy_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc8, 2);
	// void() mummy_painc8    =[  $painc8,    mummy_painc9   ] {};
	QCPP_STATE(138.0f, G->mummy_painc9);
}

// rogue_mummy.qc:321
void mummy_painc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc9, 2);
	// void() mummy_painc9    =[  $painc9,    mummy_painc10  ] {};
	QCPP_STATE(139.0f, G->mummy_painc10);
}

// rogue_mummy.qc:322
void mummy_painc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc10, 2);
	// void() mummy_painc10   =[  $painc10,   mummy_painc11  ] {};
	QCPP_STATE(140.0f, G->mummy_painc11);
}

// rogue_mummy.qc:323
void mummy_painc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc11, 3);
	// void() mummy_painc11   =[  $painc11,   mummy_painc12  ] {ai_painforward(1);};
	QCPP_STATE(141.0f, G->mummy_painc12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386626, 1, qct::ai_painforward);
}

// rogue_mummy.qc:324
void mummy_painc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc12, 3);
	// void() mummy_painc12   =[  $painc12,   mummy_painc13  ] {ai_painforward(1);};
	QCPP_STATE(142.0f, G->mummy_painc13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386630, 1, qct::ai_painforward);
}

// rogue_mummy.qc:325
void mummy_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc13, 2);
	// void() mummy_painc13   =[  $painc13,   mummy_painc14  ] {};
	QCPP_STATE(143.0f, G->mummy_painc14);
}

// rogue_mummy.qc:326
void mummy_painc14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc14, 2);
	// void() mummy_painc14   =[  $painc14,   mummy_painc15  ] {};
	QCPP_STATE(144.0f, G->mummy_painc15);
}

// rogue_mummy.qc:327
void mummy_painc15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc15, 2);
	// void() mummy_painc15   =[  $painc15,   mummy_painc16  ] {};
	QCPP_STATE(145.0f, G->mummy_painc16);
}

// rogue_mummy.qc:328
void mummy_painc16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc16, 2);
	// void() mummy_painc16   =[  $painc16,   mummy_painc17  ] {};
	QCPP_STATE(146.0f, G->mummy_painc17);
}

// rogue_mummy.qc:329
void mummy_painc17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc17, 2);
	// void() mummy_painc17   =[  $painc17,   mummy_painc18  ] {};
	QCPP_STATE(147.0f, G->mummy_painc18);
}

// rogue_mummy.qc:330
void mummy_painc18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_painc18, 2);
	// void() mummy_painc18   =[  $painc18,   mummy_run1 ] {};
	QCPP_STATE(148.0f, G->mummy_run1);
}

// rogue_mummy.qc:332
void mummy_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind1, 7);
	// void() mummy_paind1    =[  $paind1,    mummy_paind2   ]
	QCPP_STATE(149.0f, G->mummy_paind2);
	// {sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55620, "zombie/z_pain.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(386650, 5, qct::sound);
}

// rogue_mummy.qc:334
void mummy_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind2, 2);
	// void() mummy_paind2    =[  $paind2,    mummy_paind3   ] {};
	QCPP_STATE(150.0f, G->mummy_paind3);
}

// rogue_mummy.qc:335
void mummy_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind3, 2);
	// void() mummy_paind3    =[  $paind3,    mummy_paind4   ] {};
	QCPP_STATE(151.0f, G->mummy_paind4);
}

// rogue_mummy.qc:336
void mummy_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind4, 2);
	// void() mummy_paind4    =[  $paind4,    mummy_paind5   ] {};
	QCPP_STATE(152.0f, G->mummy_paind5);
}

// rogue_mummy.qc:337
void mummy_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind5, 2);
	// void() mummy_paind5    =[  $paind5,    mummy_paind6   ] {};
	QCPP_STATE(153.0f, G->mummy_paind6);
}

// rogue_mummy.qc:338
void mummy_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind6, 2);
	// void() mummy_paind6    =[  $paind6,    mummy_paind7   ] {};
	QCPP_STATE(154.0f, G->mummy_paind7);
}

// rogue_mummy.qc:339
void mummy_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind7, 2);
	// void() mummy_paind7    =[  $paind7,    mummy_paind8   ] {};
	QCPP_STATE(155.0f, G->mummy_paind8);
}

// rogue_mummy.qc:340
void mummy_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind8, 2);
	// void() mummy_paind8    =[  $paind8,    mummy_paind9   ] {};
	QCPP_STATE(156.0f, G->mummy_paind9);
}

// rogue_mummy.qc:341
void mummy_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind9, 3);
	// void() mummy_paind9    =[  $paind9,    mummy_paind10  ] {ai_pain(1);};
	QCPP_STATE(157.0f, G->mummy_paind10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386668, 1, qct::ai_pain);
}

// rogue_mummy.qc:342
void mummy_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind10, 2);
	// void() mummy_paind10   =[  $paind10,   mummy_paind11  ] {};
	QCPP_STATE(158.0f, G->mummy_paind11);
}

// rogue_mummy.qc:343
void mummy_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind11, 2);
	// void() mummy_paind11   =[  $paind11,   mummy_paind12  ] {};
	QCPP_STATE(159.0f, G->mummy_paind12);
}

// rogue_mummy.qc:344
void mummy_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind12, 2);
	// void() mummy_paind12   =[  $paind12,   mummy_paind13  ] {};
	QCPP_STATE(160.0f, G->mummy_paind13);
}

// rogue_mummy.qc:345
void mummy_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paind13, 2);
	// void() mummy_paind13   =[  $paind13,   mummy_run1 ] {};
	QCPP_STATE(161.0f, G->mummy_run1);
}

// rogue_mummy.qc:347
void mummy_paine1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine1, 7);
	// void() mummy_paine1    =[  $paine1,    mummy_paine2   ]
	QCPP_STATE(162.0f, G->mummy_paine2);
	// { sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM); };
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55620, "zombie/z_pain.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(386684, 5, qct::sound);
}

// rogue_mummy.qc:349
void mummy_paine2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine2, 3);
	// void() mummy_paine2    =[  $paine2,    mummy_paine3   ] {ai_pain(8);};
	QCPP_STATE(163.0f, G->mummy_paine3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(386688, 1, qct::ai_pain);
}

// rogue_mummy.qc:350
void mummy_paine3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine3, 3);
	// void() mummy_paine3    =[  $paine3,    mummy_paine4   ] {ai_pain(5);};
	QCPP_STATE(164.0f, G->mummy_paine4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(386692, 1, qct::ai_pain);
}

// rogue_mummy.qc:351
void mummy_paine4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine4, 3);
	// void() mummy_paine4    =[  $paine4,    mummy_paine5   ] {ai_pain(3);};
	QCPP_STATE(165.0f, G->mummy_paine5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(386696, 1, qct::ai_pain);
}

// rogue_mummy.qc:352
void mummy_paine5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine5, 3);
	// void() mummy_paine5    =[  $paine5,    mummy_paine6   ] {ai_pain(1);};
	QCPP_STATE(166.0f, G->mummy_paine6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386700, 1, qct::ai_pain);
}

// rogue_mummy.qc:353
void mummy_paine6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine6, 3);
	// void() mummy_paine6    =[  $paine6,    mummy_paine7   ] {ai_pain(2);};
	QCPP_STATE(167.0f, G->mummy_paine7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(386704, 1, qct::ai_pain);
}

// rogue_mummy.qc:354
void mummy_paine7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine7, 3);
	// void() mummy_paine7    =[  $paine7,    mummy_paine8   ] {ai_pain(1);};
	QCPP_STATE(168.0f, G->mummy_paine8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386708, 1, qct::ai_pain);
}

// rogue_mummy.qc:355
void mummy_paine8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine8, 3);
	// void() mummy_paine8    =[  $paine8,    mummy_paine9   ] {ai_pain(1);};
	QCPP_STATE(169.0f, G->mummy_paine9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386712, 1, qct::ai_pain);
}

// rogue_mummy.qc:356
void mummy_paine9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine9, 3);
	// void() mummy_paine9    =[  $paine9,    mummy_paine10  ] {ai_pain(2);};
	QCPP_STATE(170.0f, G->mummy_paine10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(386716, 1, qct::ai_pain);
}

// rogue_mummy.qc:357
void mummy_paine10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine10, 7);
	// void() mummy_paine10   =[  $paine10,   mummy_paine11  ]
	QCPP_STATE(171.0f, G->mummy_paine11);
	// sound(self, CHAN_BODY, "zombie/z_fall.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(55622, "zombie/z_fall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(386724, 5, qct::sound);
	// zombie_lie(); // QVR: lying in reach of shots (orig_mon_zombie.qc; stock: not solid)
	QCPP_CALL(386725, 0, qct::zombie_lie);
	// };
}

// rogue_mummy.qc:362
void mummy_paine11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine11, 6);
	const Ent self = game::self ();
	// void() mummy_paine11   =[  $paine11,   mummy_paine12  ]
	QCPP_STATE(172.0f, G->mummy_paine12);
	// { self.nextthink = self.nextthink + 5; };
	self.set (&qfields::nextthink, self->nextthink + 5.0f);
}

// rogue_mummy.qc:364
void mummy_paine12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine12, 7);
	const Ent self = game::self ();
	int t0;
	// void() mummy_paine12   =[  $paine12,   mummy_paine13  ]
	QCPP_STATE(173.0f, G->mummy_paine13);
	// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(!walkmove(0, 0))
	t0 = QI(QBUILTINF(qb::walkmove, 0.0f, 0.0f));
	if (!t0)
	{
		// self.think = mummy_paine11;
		self.set (&qfields::think, G->mummy_paine11);
		// zombie_lie(); // QVR: waiting for room, solid (stock: not solid, out of reach for good if it never fit)
		qc::zombie_lie();
		// return;
		return;
	}
	// };
}

// rogue_mummy.qc:377
void mummy_paine13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine13, 2);
	// void() mummy_paine13   =[  $paine13,   mummy_paine14  ] {};
	QCPP_STATE(174.0f, G->mummy_paine14);
}

// rogue_mummy.qc:378
void mummy_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine14, 2);
	// void() mummy_paine14   =[  $paine14,   mummy_paine15  ] {};
	QCPP_STATE(175.0f, G->mummy_paine15);
}

// rogue_mummy.qc:379
void mummy_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine15, 2);
	// void() mummy_paine15   =[  $paine15,   mummy_paine16  ] {};
	QCPP_STATE(176.0f, G->mummy_paine16);
}

// rogue_mummy.qc:380
void mummy_paine16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine16, 2);
	// void() mummy_paine16   =[  $paine16,   mummy_paine17  ] {};
	QCPP_STATE(177.0f, G->mummy_paine17);
}

// rogue_mummy.qc:381
void mummy_paine17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine17, 2);
	// void() mummy_paine17   =[  $paine17,   mummy_paine18  ] {};
	QCPP_STATE(178.0f, G->mummy_paine18);
}

// rogue_mummy.qc:382
void mummy_paine18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine18, 2);
	// void() mummy_paine18   =[  $paine18,   mummy_paine19  ] {};
	QCPP_STATE(179.0f, G->mummy_paine19);
}

// rogue_mummy.qc:383
void mummy_paine19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine19, 2);
	// void() mummy_paine19   =[  $paine19,   mummy_paine20  ] {};
	QCPP_STATE(180.0f, G->mummy_paine20);
}

// rogue_mummy.qc:384
void mummy_paine20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine20, 2);
	// void() mummy_paine20   =[  $paine20,   mummy_paine21  ] {};
	QCPP_STATE(181.0f, G->mummy_paine21);
}

// rogue_mummy.qc:385
void mummy_paine21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine21, 2);
	// void() mummy_paine21   =[  $paine21,   mummy_paine22  ] {};
	QCPP_STATE(182.0f, G->mummy_paine22);
}

// rogue_mummy.qc:386
void mummy_paine22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine22, 2);
	// void() mummy_paine22   =[  $paine22,   mummy_paine23  ] {};
	QCPP_STATE(183.0f, G->mummy_paine23);
}

// rogue_mummy.qc:387
void mummy_paine23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine23, 2);
	// void() mummy_paine23   =[  $paine23,   mummy_paine24  ] {};
	QCPP_STATE(184.0f, G->mummy_paine24);
}

// rogue_mummy.qc:388
void mummy_paine24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine24, 2);
	// void() mummy_paine24   =[  $paine24,   mummy_paine25  ] {};
	QCPP_STATE(185.0f, G->mummy_paine25);
}

// rogue_mummy.qc:389
void mummy_paine25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine25, 3);
	// void() mummy_paine25   =[  $paine25,   mummy_paine26  ] {ai_painforward(5);};
	QCPP_STATE(186.0f, G->mummy_paine26);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(386782, 1, qct::ai_painforward);
}

// rogue_mummy.qc:390
void mummy_paine26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine26, 3);
	// void() mummy_paine26   =[  $paine26,   mummy_paine27  ] {ai_painforward(3);};
	QCPP_STATE(187.0f, G->mummy_paine27);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(386786, 1, qct::ai_painforward);
}

// rogue_mummy.qc:391
void mummy_paine27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine27, 3);
	// void() mummy_paine27   =[  $paine27,   mummy_paine28  ] {ai_painforward(1);};
	QCPP_STATE(188.0f, G->mummy_paine28);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386790, 1, qct::ai_painforward);
}

// rogue_mummy.qc:392
void mummy_paine28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine28, 3);
	// void() mummy_paine28   =[  $paine28,   mummy_paine29  ] {ai_pain(1);};
	QCPP_STATE(189.0f, G->mummy_paine29);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(386794, 1, qct::ai_pain);
}

// rogue_mummy.qc:393
void mummy_paine29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine29, 2);
	// void() mummy_paine29   =[  $paine29,   mummy_paine30  ] {};
	QCPP_STATE(190.0f, G->mummy_paine30);
}

// rogue_mummy.qc:394
void mummy_paine30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_paine30, 2);
	// void() mummy_paine30   =[  $paine30,   mummy_run1     ]
	QCPP_STATE(191.0f, G->mummy_run1);
	// { };
}

// rogue_mummy.qc:398
void mummy_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_die, 8);
	const Ent self = game::self ();
	// self.health = -35;
	self.set (&qfields::health, -35.0f);
	// sound(self, CHAN_VOICE, "zombie/z_gib.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55619, "zombie/z_gib.wav"), 1.0f, G->TRUE_);
	// ThrowHead ("progs/h_zombie.mdl", self.health);
	qc::ThrowHead(QSTR(53720, "progs/h_zombie.mdl"), self->health);
	// ThrowGib("progs/gib1.mdl", self.health);
	qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
	// ThrowGib("progs/gib2.mdl", self.health);
	qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), self->health);
	// ThrowGib("progs/gib3.mdl", self.health);
	qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), self->health);
	// };
}

// rogue_mummy.qc:413
void mummy_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_pain, 3);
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
	// if(r > 0.24)
	if (r > 0.239999995f)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 2.5;
	self.set (&qfields::pain_finished, G->time + 2.5f);
	// if(r < 0.06)
	if (r < 0.0599999987f)
	{
		// mummy_paina1();
		qc::mummy_paina1();
		// };
		return;
	}
	// else if(r <  0.12)
	if (r < 0.119999997f)
	{
		// mummy_painb1();
		qc::mummy_painb1();
		// };
		return;
	}
	// else if(r <  0.18)
	if (r < 0.180000007f)
	{
		// mummy_painc1();
		qc::mummy_painc1();
		// };
		return;
	}
	// mummy_paind1();
	qc::mummy_paind1();
	// };
}

// rogue_mummy.qc:435
void mummy_sleep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_sleep, 2);
	// void() mummy_sleep = [ $paine11, mummy_sleep ] { ai_stand(); };
	QCPP_STATE(172.0f, G->mummy_sleep);
	QCPP_CALL(386848, 0, qct::ai_stand);
}

// rogue_mummy.qc:438
void mummy_wake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mummy_wake, 11);
	const Ent self = game::self ();
	// self.th_stand = mummy_stand1;
	self.set (&qfields::th_stand, G->mummy_stand1);
	// self.th_walk = mummy_walk1;
	self.set (&qfields::th_walk, G->mummy_walk1);
	// self.th_pain = mummy_pain;
	self.set (&qfields::th_pain, G->mummy_pain);
	// self.th_run = mummy_run1;
	self.set (&qfields::th_run, G->mummy_run1);
	// self.th_missile = mummy_missile;
	self.set (&qfields::th_missile, G->mummy_missile);
	// mummy_paine12();
	qc::mummy_paine12();
	// };
}

/*QUAKED monster_mummy (1 0 0) (-16 -16 -24) (16 16 32) Ambush Lying Stronger

Lying - mummy will start lying down, and stand when player spotted.
Stronger - mummy starts with 1000 hitpoints, rather than 500.
*/
// rogue_mummy.qc:458
void monster_mummy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_mummy, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/mummy.mdl", "sound/zombie/idle_w2.wav", "sound/zombie/z_fall.wav", "sound/zombie/z_gib.wav") && VR_Has4("sound/zombie/z_
	t0 = qc::VR_Has4(QSTR(56453, "progs/mummy.mdl"), QSTR(62426, "sound/zombie/idle_w2.wav"), QSTR(62427, "sound/zombie/z_fall.wav"), QSTR(62428, "sound/zombie/z_gib.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62429, "sound/zombie/z_hit.wav"), QSTR(62430, "sound/zombie/z_idle.wav"), QSTR(62431, "sound/zombie/z_idle1.wav"), QSTR(62432, "sound/zombie/z_miss.wav"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62433, "sound/zombie/z_pain.wav"), QSTR(62434, "sound/zombie/z_pain1.wav"), QSTR(62435, "sound/zombie/z_shot1.wav"), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_mummy, $paine12, mummy_paine13); // VR: knocked down (vr_knockdown.qc): lying: paine13 on rises
	qc::VR_Knockdown_SetupOwn(G->cvarh_vr_knockdown_chance_mummy, 173.0f, G->mummy_paine13.num ());
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model("progs/mummy.mdl");
	QBUILTIN(qb::precache_model, QSTR(56453, "progs/mummy.mdl"));
	// precache_model("progs/h_zombie.mdl");
	QBUILTIN(qb::precache_model, QSTR(53720, "progs/h_zombie.mdl"));
	// precache_model("progs/zom_gib.mdl");
	QBUILTIN(qb::precache_model, QSTR(55616, "progs/zom_gib.mdl"));
	// precache_sound("zombie/z_idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(53636, "zombie/z_idle.wav"));
	// precache_sound("zombie/z_idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55617, "zombie/z_idle1.wav"));
	// precache_sound("zombie/z_shot1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55618, "zombie/z_shot1.wav"));
	// precache_sound("zombie/z_gib.wav");
	QBUILTIN(qb::precache_sound, QSTR(55619, "zombie/z_gib.wav"));
	// precache_sound("zombie/z_pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(55620, "zombie/z_pain.wav"));
	// precache_sound("zombie/z_pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55621, "zombie/z_pain1.wav"));
	// precache_sound("zombie/z_fall.wav");
	QBUILTIN(qb::precache_sound, QSTR(55622, "zombie/z_fall.wav"));
	// precache_sound("zombie/z_miss.wav");
	QBUILTIN(qb::precache_sound, QSTR(55197, "zombie/z_miss.wav"));
	// precache_sound("zombie/z_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// precache_sound("zombie/idle_w2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55624, "zombie/idle_w2.wav"));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/mummy.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56453, "progs/mummy.mdl"));
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// if(self.spawnflags & MUMMY_STRONG)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = 1000;
		self.set (&qfields::health, 1000.0f);
		// else
		// self.health = 500;
	}
	else
	{
		self.set (&qfields::health, 500.0f);
		// self.th_stand = mummy_stand1;
	}
	self.set (&qfields::th_stand, G->mummy_stand1);
	// self.th_walk = mummy_walk1;
	self.set (&qfields::th_walk, G->mummy_walk1);
	// self.th_run = mummy_run1;
	self.set (&qfields::th_run, G->mummy_run1);
	// self.th_pain = mummy_pain;
	self.set (&qfields::th_pain, G->mummy_pain);
	// self.th_die = mummy_die;
	self.set (&qfields::th_die, G->mummy_die);
	// self.th_missile = mummy_missile;
	self.set (&qfields::th_missile, G->mummy_missile);
	// if(self.spawnflags & SPAWN_LYING)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setsize(self, '-16 -16 -24', '16 16 -16');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, -16.0f));
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// self.th_stand = mummy_sleep;
		self.set (&qfields::th_stand, G->mummy_sleep);
		// self.th_run = mummy_wake;
		self.set (&qfields::th_run, G->mummy_wake);
		// self.th_walk = mummy_wake;
		self.set (&qfields::th_walk, G->mummy_wake);
		// self.th_pain = asPainFn(mummy_wake);
		I(OFS_RETURN) = qc::asPainFn(G->mummy_wake.num ());
		self.set (&qfields::th_pain, game::Fn (I(OFS_RETURN)));
		// self.th_missile = mummy_wake;
		self.set (&qfields::th_missile, G->mummy_wake);
		// walkmonster_start();
		qc::walkmonster_start();
		// };
		return;
	}
	// walkmonster_start();
	qc::walkmonster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void mummy_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand1 ();
	QCPP_DONEG();
}
void mummy_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand2 ();
	QCPP_DONEG();
}
void mummy_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand3 ();
	QCPP_DONEG();
}
void mummy_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand4 ();
	QCPP_DONEG();
}
void mummy_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand5 ();
	QCPP_DONEG();
}
void mummy_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand6 ();
	QCPP_DONEG();
}
void mummy_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand7 ();
	QCPP_DONEG();
}
void mummy_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand8 ();
	QCPP_DONEG();
}
void mummy_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand9 ();
	QCPP_DONEG();
}
void mummy_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand10 ();
	QCPP_DONEG();
}
void mummy_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand11 ();
	QCPP_DONEG();
}
void mummy_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand12 ();
	QCPP_DONEG();
}
void mummy_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand13 ();
	QCPP_DONEG();
}
void mummy_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand14 ();
	QCPP_DONEG();
}
void mummy_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_stand15 ();
	QCPP_DONEG();
}
void mummy_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk1 ();
	QCPP_DONEG();
}
void mummy_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk2 ();
	QCPP_DONEG();
}
void mummy_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk3 ();
	QCPP_DONEG();
}
void mummy_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk4 ();
	QCPP_DONEG();
}
void mummy_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk5 ();
	QCPP_DONEG();
}
void mummy_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk6 ();
	QCPP_DONEG();
}
void mummy_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk7 ();
	QCPP_DONEG();
}
void mummy_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk8 ();
	QCPP_DONEG();
}
void mummy_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk9 ();
	QCPP_DONEG();
}
void mummy_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk10 ();
	QCPP_DONEG();
}
void mummy_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk11 ();
	QCPP_DONEG();
}
void mummy_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk12 ();
	QCPP_DONEG();
}
void mummy_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk13 ();
	QCPP_DONEG();
}
void mummy_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk14 ();
	QCPP_DONEG();
}
void mummy_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk15 ();
	QCPP_DONEG();
}
void mummy_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk16 ();
	QCPP_DONEG();
}
void mummy_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk17 ();
	QCPP_DONEG();
}
void mummy_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk18 ();
	QCPP_DONEG();
}
void mummy_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_walk19 ();
	QCPP_DONEG();
}
void mummy_run1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run1 ();
	QCPP_DONEG();
}
void mummy_run2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run2 ();
	QCPP_DONEG();
}
void mummy_run3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run3 ();
	QCPP_DONEG();
}
void mummy_run4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run4 ();
	QCPP_DONEG();
}
void mummy_run5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run5 ();
	QCPP_DONEG();
}
void mummy_run6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run6 ();
	QCPP_DONEG();
}
void mummy_run7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run7 ();
	QCPP_DONEG();
}
void mummy_run8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run8 ();
	QCPP_DONEG();
}
void mummy_run9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run9 ();
	QCPP_DONEG();
}
void mummy_run10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run10 ();
	QCPP_DONEG();
}
void mummy_run11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run11 ();
	QCPP_DONEG();
}
void mummy_run12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run12 ();
	QCPP_DONEG();
}
void mummy_run13 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run13 ();
	QCPP_DONEG();
}
void mummy_run14 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run14 ();
	QCPP_DONEG();
}
void mummy_run15 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run15 ();
	QCPP_DONEG();
}
void mummy_run16 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run16 ();
	QCPP_DONEG();
}
void mummy_run17 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run17 ();
	QCPP_DONEG();
}
void mummy_run18 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_run18 ();
	QCPP_DONEG();
}
void mummyGrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::mummyGrenadeTouch ();
	QCPP_DONEG();
}
void mummyFireGrenade ()
{
	float *const qg = qcvm->globals;
	qc::mummyFireGrenade (QV(OFS_PARM0));
	QCPP_DONEG();
}
void mummy_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta1 ();
	QCPP_DONEG();
}
void mummy_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta2 ();
	QCPP_DONEG();
}
void mummy_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta3 ();
	QCPP_DONEG();
}
void mummy_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta4 ();
	QCPP_DONEG();
}
void mummy_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta5 ();
	QCPP_DONEG();
}
void mummy_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta6 ();
	QCPP_DONEG();
}
void mummy_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta7 ();
	QCPP_DONEG();
}
void mummy_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta8 ();
	QCPP_DONEG();
}
void mummy_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta9 ();
	QCPP_DONEG();
}
void mummy_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta10 ();
	QCPP_DONEG();
}
void mummy_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta11 ();
	QCPP_DONEG();
}
void mummy_atta12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta12 ();
	QCPP_DONEG();
}
void mummy_atta13 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_atta13 ();
	QCPP_DONEG();
}
void mummy_attb1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb1 ();
	QCPP_DONEG();
}
void mummy_attb2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb2 ();
	QCPP_DONEG();
}
void mummy_attb3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb3 ();
	QCPP_DONEG();
}
void mummy_attb4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb4 ();
	QCPP_DONEG();
}
void mummy_attb5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb5 ();
	QCPP_DONEG();
}
void mummy_attb6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb6 ();
	QCPP_DONEG();
}
void mummy_attb7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb7 ();
	QCPP_DONEG();
}
void mummy_attb8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb8 ();
	QCPP_DONEG();
}
void mummy_attb9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb9 ();
	QCPP_DONEG();
}
void mummy_attb10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb10 ();
	QCPP_DONEG();
}
void mummy_attb11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb11 ();
	QCPP_DONEG();
}
void mummy_attb12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb12 ();
	QCPP_DONEG();
}
void mummy_attb13 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb13 ();
	QCPP_DONEG();
}
void mummy_attb14 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attb14 ();
	QCPP_DONEG();
}
void mummy_attc1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc1 ();
	QCPP_DONEG();
}
void mummy_attc2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc2 ();
	QCPP_DONEG();
}
void mummy_attc3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc3 ();
	QCPP_DONEG();
}
void mummy_attc4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc4 ();
	QCPP_DONEG();
}
void mummy_attc5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc5 ();
	QCPP_DONEG();
}
void mummy_attc6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc6 ();
	QCPP_DONEG();
}
void mummy_attc7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc7 ();
	QCPP_DONEG();
}
void mummy_attc8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc8 ();
	QCPP_DONEG();
}
void mummy_attc9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc9 ();
	QCPP_DONEG();
}
void mummy_attc10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc10 ();
	QCPP_DONEG();
}
void mummy_attc11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc11 ();
	QCPP_DONEG();
}
void mummy_attc12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_attc12 ();
	QCPP_DONEG();
}
void mummy_missile ()
{
	float *const qg = qcvm->globals;
	qc::mummy_missile ();
	QCPP_DONEG();
}
void mummy_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina1 ();
	QCPP_DONEG();
}
void mummy_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina2 ();
	QCPP_DONEG();
}
void mummy_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina3 ();
	QCPP_DONEG();
}
void mummy_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina4 ();
	QCPP_DONEG();
}
void mummy_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina5 ();
	QCPP_DONEG();
}
void mummy_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina6 ();
	QCPP_DONEG();
}
void mummy_paina7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina7 ();
	QCPP_DONEG();
}
void mummy_paina8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina8 ();
	QCPP_DONEG();
}
void mummy_paina9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina9 ();
	QCPP_DONEG();
}
void mummy_paina10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina10 ();
	QCPP_DONEG();
}
void mummy_paina11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina11 ();
	QCPP_DONEG();
}
void mummy_paina12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paina12 ();
	QCPP_DONEG();
}
void mummy_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb1 ();
	QCPP_DONEG();
}
void mummy_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb2 ();
	QCPP_DONEG();
}
void mummy_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb3 ();
	QCPP_DONEG();
}
void mummy_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb4 ();
	QCPP_DONEG();
}
void mummy_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb5 ();
	QCPP_DONEG();
}
void mummy_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb6 ();
	QCPP_DONEG();
}
void mummy_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb7 ();
	QCPP_DONEG();
}
void mummy_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb8 ();
	QCPP_DONEG();
}
void mummy_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb9 ();
	QCPP_DONEG();
}
void mummy_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb10 ();
	QCPP_DONEG();
}
void mummy_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb11 ();
	QCPP_DONEG();
}
void mummy_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb12 ();
	QCPP_DONEG();
}
void mummy_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb13 ();
	QCPP_DONEG();
}
void mummy_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb14 ();
	QCPP_DONEG();
}
void mummy_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb15 ();
	QCPP_DONEG();
}
void mummy_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb16 ();
	QCPP_DONEG();
}
void mummy_painb17 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb17 ();
	QCPP_DONEG();
}
void mummy_painb18 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb18 ();
	QCPP_DONEG();
}
void mummy_painb19 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb19 ();
	QCPP_DONEG();
}
void mummy_painb20 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb20 ();
	QCPP_DONEG();
}
void mummy_painb21 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb21 ();
	QCPP_DONEG();
}
void mummy_painb22 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb22 ();
	QCPP_DONEG();
}
void mummy_painb23 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb23 ();
	QCPP_DONEG();
}
void mummy_painb24 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb24 ();
	QCPP_DONEG();
}
void mummy_painb25 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb25 ();
	QCPP_DONEG();
}
void mummy_painb26 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb26 ();
	QCPP_DONEG();
}
void mummy_painb27 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb27 ();
	QCPP_DONEG();
}
void mummy_painb28 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painb28 ();
	QCPP_DONEG();
}
void mummy_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc1 ();
	QCPP_DONEG();
}
void mummy_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc2 ();
	QCPP_DONEG();
}
void mummy_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc3 ();
	QCPP_DONEG();
}
void mummy_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc4 ();
	QCPP_DONEG();
}
void mummy_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc5 ();
	QCPP_DONEG();
}
void mummy_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc6 ();
	QCPP_DONEG();
}
void mummy_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc7 ();
	QCPP_DONEG();
}
void mummy_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc8 ();
	QCPP_DONEG();
}
void mummy_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc9 ();
	QCPP_DONEG();
}
void mummy_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc10 ();
	QCPP_DONEG();
}
void mummy_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc11 ();
	QCPP_DONEG();
}
void mummy_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc12 ();
	QCPP_DONEG();
}
void mummy_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc13 ();
	QCPP_DONEG();
}
void mummy_painc14 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc14 ();
	QCPP_DONEG();
}
void mummy_painc15 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc15 ();
	QCPP_DONEG();
}
void mummy_painc16 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc16 ();
	QCPP_DONEG();
}
void mummy_painc17 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc17 ();
	QCPP_DONEG();
}
void mummy_painc18 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_painc18 ();
	QCPP_DONEG();
}
void mummy_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind1 ();
	QCPP_DONEG();
}
void mummy_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind2 ();
	QCPP_DONEG();
}
void mummy_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind3 ();
	QCPP_DONEG();
}
void mummy_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind4 ();
	QCPP_DONEG();
}
void mummy_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind5 ();
	QCPP_DONEG();
}
void mummy_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind6 ();
	QCPP_DONEG();
}
void mummy_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind7 ();
	QCPP_DONEG();
}
void mummy_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind8 ();
	QCPP_DONEG();
}
void mummy_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind9 ();
	QCPP_DONEG();
}
void mummy_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind10 ();
	QCPP_DONEG();
}
void mummy_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind11 ();
	QCPP_DONEG();
}
void mummy_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind12 ();
	QCPP_DONEG();
}
void mummy_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paind13 ();
	QCPP_DONEG();
}
void mummy_paine1 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine1 ();
	QCPP_DONEG();
}
void mummy_paine2 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine2 ();
	QCPP_DONEG();
}
void mummy_paine3 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine3 ();
	QCPP_DONEG();
}
void mummy_paine4 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine4 ();
	QCPP_DONEG();
}
void mummy_paine5 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine5 ();
	QCPP_DONEG();
}
void mummy_paine6 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine6 ();
	QCPP_DONEG();
}
void mummy_paine7 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine7 ();
	QCPP_DONEG();
}
void mummy_paine8 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine8 ();
	QCPP_DONEG();
}
void mummy_paine9 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine9 ();
	QCPP_DONEG();
}
void mummy_paine10 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine10 ();
	QCPP_DONEG();
}
void mummy_paine11 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine11 ();
	QCPP_DONEG();
}
void mummy_paine12 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine12 ();
	QCPP_DONEG();
}
void mummy_paine13 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine13 ();
	QCPP_DONEG();
}
void mummy_paine14 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine14 ();
	QCPP_DONEG();
}
void mummy_paine15 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine15 ();
	QCPP_DONEG();
}
void mummy_paine16 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine16 ();
	QCPP_DONEG();
}
void mummy_paine17 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine17 ();
	QCPP_DONEG();
}
void mummy_paine18 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine18 ();
	QCPP_DONEG();
}
void mummy_paine19 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine19 ();
	QCPP_DONEG();
}
void mummy_paine20 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine20 ();
	QCPP_DONEG();
}
void mummy_paine21 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine21 ();
	QCPP_DONEG();
}
void mummy_paine22 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine22 ();
	QCPP_DONEG();
}
void mummy_paine23 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine23 ();
	QCPP_DONEG();
}
void mummy_paine24 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine24 ();
	QCPP_DONEG();
}
void mummy_paine25 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine25 ();
	QCPP_DONEG();
}
void mummy_paine26 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine26 ();
	QCPP_DONEG();
}
void mummy_paine27 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine27 ();
	QCPP_DONEG();
}
void mummy_paine28 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine28 ();
	QCPP_DONEG();
}
void mummy_paine29 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine29 ();
	QCPP_DONEG();
}
void mummy_paine30 ()
{
	float *const qg = qcvm->globals;
	qc::mummy_paine30 ();
	QCPP_DONEG();
}
void mummy_die ()
{
	float *const qg = qcvm->globals;
	qc::mummy_die ();
	QCPP_DONEG();
}
void mummy_pain ()
{
	float *const qg = qcvm->globals;
	qc::mummy_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void mummy_sleep ()
{
	float *const qg = qcvm->globals;
	qc::mummy_sleep ();
	QCPP_DONEG();
}
void mummy_wake ()
{
	float *const qg = qcvm->globals;
	qc::mummy_wake ();
	QCPP_DONEG();
}
void monster_mummy ()
{
	float *const qg = qcvm->globals;
	qc::monster_mummy ();
	QCPP_DONEG();
}
} // namespace qct
