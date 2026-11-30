// ad_mon_dog.cpp -- the game code of QuakeC's ad/ad_mon_dog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dog.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_idlebusy = 3502;
constexpr int lip = 528;
constexpr int think = 44;
constexpr int touch = 42;
constexpr int count = 527;
constexpr int jump_flag = 491;
constexpr int ad_jumptouch = 3533;
constexpr int nextthink = 46;
constexpr int velocity = 16;
constexpr int origin_z = 12;
constexpr int flags = 76;
constexpr int oldorigin = 13;
constexpr int ideal_yaw = 85;
constexpr int ad_pain_finished = 3035;
constexpr int solid = 9;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int movetype = 8;
constexpr int ad_idmins = 3209;
constexpr int ad_idmaxs = 3212;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_blockudeath = 3820;
constexpr int ad_meleeoffset = 3458;
constexpr int ad_deathstring = 3500;
constexpr int ad_jumpdist = 3537;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_jump = 3390;
constexpr int ad_th_jumpexit = 3391;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_dog.qc:49
void ad_dog_idlea1 ()
{
	QCPP_ENTERF(11534, 4);
	// void() ad_dog_idlea1 =[ $idlea1, ad_dog_idlea2 ] {self.ad_idlebusy = ad_TRUE;
	QCPP_STATE(86.0f, G->ad_dog_idlea2);
	QSETF(G->self, fld::ad_idlebusy, 538138, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound();
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:51
void ad_dog_idlea2 ()
{
	QCPP_ENTERF(11535, 2);
	// void() ad_dog_idlea2 =[ $idlea2, ad_dog_idlea3 ] {ad_ai_stand();};
	QCPP_STATE(87.0f, G->ad_dog_idlea3);
	QCPP_CALL(538144, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:52
void ad_dog_idlea3 ()
{
	QCPP_ENTERF(11536, 2);
	// void() ad_dog_idlea3 =[ $idlea3, ad_dog_idlea4 ] {ad_ai_stand();};
	QCPP_STATE(88.0f, G->ad_dog_idlea4);
	QCPP_CALL(538147, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:53
void ad_dog_idlea4 ()
{
	QCPP_ENTERF(11537, 2);
	// void() ad_dog_idlea4 =[ $idlea4, ad_dog_idlea5 ] {ad_ai_stand();};
	QCPP_STATE(89.0f, G->ad_dog_idlea5);
	QCPP_CALL(538150, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:54
void ad_dog_idlea5 ()
{
	QCPP_ENTERF(11538, 2);
	// void() ad_dog_idlea5 =[ $idlea5, ad_dog_idlea6 ] {ad_ai_stand();};
	QCPP_STATE(90.0f, G->ad_dog_idlea6);
	QCPP_CALL(538153, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:55
void ad_dog_idlea6 ()
{
	QCPP_ENTERF(11539, 2);
	// void() ad_dog_idlea6 =[ $idlea6, ad_dog_idlea7 ] {ad_ai_stand();};
	QCPP_STATE(91.0f, G->ad_dog_idlea7);
	QCPP_CALL(538156, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:56
void ad_dog_idlea7 ()
{
	QCPP_ENTERF(11540, 2);
	// void() ad_dog_idlea7 =[ $idlea7, ad_dog_idlea8 ] {ad_ai_stand();};
	QCPP_STATE(92.0f, G->ad_dog_idlea8);
	QCPP_CALL(538159, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:57
void ad_dog_idlea8 ()
{
	QCPP_ENTERF(11541, 2);
	// void() ad_dog_idlea8 =[ $idlea8, ad_dog_idlea9 ] {ad_ai_stand();};
	QCPP_STATE(93.0f, G->ad_dog_idlea9);
	QCPP_CALL(538162, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:58
void ad_dog_idlea9 ()
{
	QCPP_ENTERF(11542, 2);
	// void() ad_dog_idlea9 =[ $idlea9, ad_dog_idlea10 ] {ad_ai_stand();};
	QCPP_STATE(94.0f, G->ad_dog_idlea10);
	QCPP_CALL(538165, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:59
void ad_dog_idlea10 ()
{
	QCPP_ENTERF(11543, 2);
	// void() ad_dog_idlea10=[ $idlea10, ad_dog_idlea11 ] {ad_ai_stand();};
	QCPP_STATE(95.0f, G->ad_dog_idlea11);
	QCPP_CALL(538168, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:60
void ad_dog_idlea11 ()
{
	QCPP_ENTERF(11544, 2);
	// void() ad_dog_idlea11=[ $idlea11, ad_dog_idlea12 ] {ad_ai_stand();};
	QCPP_STATE(96.0f, G->ad_dog_idlea12);
	QCPP_CALL(538171, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:61
void ad_dog_idlea12 ()
{
	QCPP_ENTERF(11545, 2);
	// void() ad_dog_idlea12=[ $idlea12, ad_dog_idlea13 ] {ad_ai_stand();};
	QCPP_STATE(97.0f, G->ad_dog_idlea13);
	QCPP_CALL(538174, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:62
void ad_dog_idlea13 ()
{
	QCPP_ENTERF(11546, 2);
	// void() ad_dog_idlea13=[ $idlea13, ad_dog_idlea14 ] {ad_ai_stand();};
	QCPP_STATE(98.0f, G->ad_dog_idlea14);
	QCPP_CALL(538177, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:63
void ad_dog_idlea14 ()
{
	QCPP_ENTERF(11547, 2);
	// void() ad_dog_idlea14=[ $idlea14, ad_dog_idlea15 ] {ad_ai_stand();};
	QCPP_STATE(99.0f, G->ad_dog_idlea15);
	QCPP_CALL(538180, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:64
void ad_dog_idlea15 ()
{
	QCPP_ENTERF(11548, 2);
	// void() ad_dog_idlea15=[ $idlea15, ad_dog_idlea16 ] {ad_ai_stand();};
	QCPP_STATE(100.0f, G->ad_dog_idlea16);
	QCPP_CALL(538183, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:65
void ad_dog_idlea16 ()
{
	QCPP_ENTERF(11549, 2);
	// void() ad_dog_idlea16=[ $idlea16, ad_dog_idlea17 ] {ad_ai_stand();};
	QCPP_STATE(101.0f, G->ad_dog_idlea17);
	QCPP_CALL(538186, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:66
void ad_dog_idlea17 ()
{
	QCPP_ENTERF(11550, 2);
	// void() ad_dog_idlea17=[ $idlea17, ad_dog_idlea18 ] {ad_ai_stand();};
	QCPP_STATE(102.0f, G->ad_dog_idlea18);
	QCPP_CALL(538189, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:67
void ad_dog_idlea18 ()
{
	QCPP_ENTERF(11551, 2);
	// void() ad_dog_idlea18=[ $idlea18, ad_dog_stand1 ] {ad_ai_stand();};
	QCPP_STATE(103.0f, G->ad_dog_stand1);
	QCPP_CALL(538192, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:70
void ad_dog_idleb1 ()
{
	QCPP_ENTERF(11552, 4);
	// void() ad_dog_idleb1 =[ $idleb1, ad_dog_idleb2 ] {self.ad_idlebusy = ad_TRUE;
	QCPP_STATE(104.0f, G->ad_dog_idleb2);
	QSETF(G->self, fld::ad_idlebusy, 538195, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound();
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:72
void ad_dog_idleb2 ()
{
	QCPP_ENTERF(11553, 2);
	// void() ad_dog_idleb2 =[ $idleb2, ad_dog_idleb3 ] {ad_ai_stand();};
	QCPP_STATE(105.0f, G->ad_dog_idleb3);
	QCPP_CALL(538201, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:73
void ad_dog_idleb3 ()
{
	QCPP_ENTERF(11554, 2);
	// void() ad_dog_idleb3 =[ $idleb3, ad_dog_idleb4 ] {ad_ai_stand();};
	QCPP_STATE(106.0f, G->ad_dog_idleb4);
	QCPP_CALL(538204, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:74
void ad_dog_idleb4 ()
{
	QCPP_ENTERF(11555, 2);
	// void() ad_dog_idleb4 =[ $idleb4, ad_dog_idleb5 ] {ad_ai_stand();};
	QCPP_STATE(107.0f, G->ad_dog_idleb5);
	QCPP_CALL(538207, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:75
void ad_dog_idleb5 ()
{
	QCPP_ENTERF(11556, 2);
	// void() ad_dog_idleb5 =[ $idleb5, ad_dog_idleb6 ] {ad_ai_stand();};
	QCPP_STATE(108.0f, G->ad_dog_idleb6);
	QCPP_CALL(538210, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:76
void ad_dog_idleb6 ()
{
	QCPP_ENTERF(11557, 2);
	// void() ad_dog_idleb6 =[ $idleb6, ad_dog_idleb7 ] {ad_ai_stand();};
	QCPP_STATE(109.0f, G->ad_dog_idleb7);
	QCPP_CALL(538213, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:77
void ad_dog_idleb7 ()
{
	QCPP_ENTERF(11558, 2);
	// void() ad_dog_idleb7 =[ $idleb7, ad_dog_idleb8 ] {ad_ai_stand();};
	QCPP_STATE(110.0f, G->ad_dog_idleb8);
	QCPP_CALL(538216, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:78
void ad_dog_idleb8 ()
{
	QCPP_ENTERF(11559, 2);
	// void() ad_dog_idleb8 =[ $idleb8, ad_dog_idleb9 ] {ad_ai_stand();};
	QCPP_STATE(111.0f, G->ad_dog_idleb9);
	QCPP_CALL(538219, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:79
void ad_dog_idleb9 ()
{
	QCPP_ENTERF(11560, 2);
	// void() ad_dog_idleb9 =[ $idleb9, ad_dog_idleb10 ] {ad_ai_stand();};
	QCPP_STATE(112.0f, G->ad_dog_idleb10);
	QCPP_CALL(538222, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:80
void ad_dog_idleb10 ()
{
	QCPP_ENTERF(11561, 2);
	// void() ad_dog_idleb10=[ $idleb10, ad_dog_idleb11 ] {ad_ai_stand();};
	QCPP_STATE(113.0f, G->ad_dog_idleb11);
	QCPP_CALL(538225, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:81
void ad_dog_idleb11 ()
{
	QCPP_ENTERF(11562, 2);
	// void() ad_dog_idleb11=[ $idleb11, ad_dog_idleb12 ] {ad_ai_stand();};
	QCPP_STATE(114.0f, G->ad_dog_idleb12);
	QCPP_CALL(538228, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:82
void ad_dog_idleb12 ()
{
	QCPP_ENTERF(11563, 2);
	// void() ad_dog_idleb12=[ $idleb12, ad_dog_idleb13 ] {ad_ai_stand();};
	QCPP_STATE(115.0f, G->ad_dog_idleb13);
	QCPP_CALL(538231, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:83
void ad_dog_idleb13 ()
{
	QCPP_ENTERF(11564, 2);
	// void() ad_dog_idleb13=[ $idleb13, ad_dog_idleb14 ] {ad_ai_stand();};
	QCPP_STATE(116.0f, G->ad_dog_idleb14);
	QCPP_CALL(538234, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:84
void ad_dog_idleb14 ()
{
	QCPP_ENTERF(11565, 2);
	// void() ad_dog_idleb14=[ $idleb14, ad_dog_stand1 ] {ad_ai_stand();};
	QCPP_STATE(117.0f, G->ad_dog_stand1);
	QCPP_CALL(538237, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:87
void ad_dog_idlec1 ()
{
	QCPP_ENTERF(11566, 4);
	// void() ad_dog_idlec1 =[ $idlec1, ad_dog_idlec2 ] {self.ad_idlebusy = ad_TRUE;
	QCPP_STATE(126.0f, G->ad_dog_idlec2);
	QSETF(G->self, fld::ad_idlebusy, 538240, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound();
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:89
void ad_dog_idlec2 ()
{
	QCPP_ENTERF(11567, 2);
	// void() ad_dog_idlec2 =[ $idlec2, ad_dog_idlec3 ] {ad_ai_stand();};
	QCPP_STATE(127.0f, G->ad_dog_idlec3);
	QCPP_CALL(538246, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:90
void ad_dog_idlec3 ()
{
	QCPP_ENTERF(11568, 2);
	// void() ad_dog_idlec3 =[ $idlec3, ad_dog_idlec4 ] {ad_ai_stand();};
	QCPP_STATE(128.0f, G->ad_dog_idlec4);
	QCPP_CALL(538249, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:91
void ad_dog_idlec4 ()
{
	QCPP_ENTERF(11569, 2);
	// void() ad_dog_idlec4 =[ $idlec4, ad_dog_idlec5 ] {ad_ai_stand();};
	QCPP_STATE(129.0f, G->ad_dog_idlec5);
	QCPP_CALL(538252, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:92
void ad_dog_idlec5 ()
{
	QCPP_ENTERF(11570, 2);
	// void() ad_dog_idlec5 =[ $idlec5, ad_dog_idlec6 ] {ad_ai_stand();};
	QCPP_STATE(130.0f, G->ad_dog_idlec6);
	QCPP_CALL(538255, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:93
void ad_dog_idlec6 ()
{
	QCPP_ENTERF(11571, 2);
	// void() ad_dog_idlec6 =[ $idlec6, ad_dog_idlec7 ] {ad_ai_stand();};
	QCPP_STATE(131.0f, G->ad_dog_idlec7);
	QCPP_CALL(538258, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:94
void ad_dog_idlec7 ()
{
	QCPP_ENTERF(11572, 2);
	// void() ad_dog_idlec7 =[ $idlec7, ad_dog_idlec8 ] {ad_ai_stand();};
	QCPP_STATE(132.0f, G->ad_dog_idlec8);
	QCPP_CALL(538261, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:95
void ad_dog_idlec8 ()
{
	QCPP_ENTERF(11573, 2);
	// void() ad_dog_idlec8 =[ $idlec8, ad_dog_idlec9 ] {ad_ai_stand();};
	QCPP_STATE(133.0f, G->ad_dog_idlec9);
	QCPP_CALL(538264, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:96
void ad_dog_idlec9 ()
{
	QCPP_ENTERF(11574, 2);
	// void() ad_dog_idlec9 =[ $idlec9, ad_dog_idlec10 ] {ad_ai_stand();};
	QCPP_STATE(134.0f, G->ad_dog_idlec10);
	QCPP_CALL(538267, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:97
void ad_dog_idlec10 ()
{
	QCPP_ENTERF(11575, 2);
	// void() ad_dog_idlec10=[ $idlec10, ad_dog_idlec11 ] {ad_ai_stand();};
	QCPP_STATE(135.0f, G->ad_dog_idlec11);
	QCPP_CALL(538270, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:98
void ad_dog_idlec11 ()
{
	QCPP_ENTERF(11576, 2);
	// void() ad_dog_idlec11=[ $idlec11, ad_dog_idlec12 ] {ad_ai_stand();};
	QCPP_STATE(136.0f, G->ad_dog_idlec12);
	QCPP_CALL(538273, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:99
void ad_dog_idlec12 ()
{
	QCPP_ENTERF(11577, 2);
	// void() ad_dog_idlec12=[ $idlec12, ad_dog_idlec13 ] {ad_ai_stand();};
	QCPP_STATE(137.0f, G->ad_dog_idlec13);
	QCPP_CALL(538276, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:100
void ad_dog_idlec13 ()
{
	QCPP_ENTERF(11578, 2);
	// void() ad_dog_idlec13=[ $idlec13, ad_dog_idlec14 ] {ad_ai_stand();};
	QCPP_STATE(138.0f, G->ad_dog_idlec14);
	QCPP_CALL(538279, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:101
void ad_dog_idlec14 ()
{
	QCPP_ENTERF(11579, 2);
	// void() ad_dog_idlec14=[ $idlec14, ad_dog_stand1 ] {ad_ai_stand();};
	QCPP_STATE(139.0f, G->ad_dog_stand1);
	QCPP_CALL(538282, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:104
void ad_dog_stand1 ()
{
	QCPP_ENTERF(11580, 4);
	// void() ad_dog_stand1 =[ $stand1, ad_dog_stand2 ] {self.ad_idlebusy = ad_FALSE; ad_ai_stand();};
	QCPP_STATE(69.0f, G->ad_dog_stand2);
	QSETF(G->self, fld::ad_idlebusy, 538285, 0.0f);
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:105
void ad_dog_stand2 ()
{
	QCPP_ENTERF(11581, 2);
	// void() ad_dog_stand2 =[ $stand2, ad_dog_stand3 ] {ad_ai_stand();};
	QCPP_STATE(70.0f, G->ad_dog_stand3);
	QCPP_CALL(538290, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:106
void ad_dog_stand3 ()
{
	QCPP_ENTERF(11582, 2);
	// void() ad_dog_stand3 =[ $stand3, ad_dog_stand4 ] {ad_ai_stand();};
	QCPP_STATE(71.0f, G->ad_dog_stand4);
	QCPP_CALL(538293, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:107
void ad_dog_stand4 ()
{
	QCPP_ENTERF(11583, 2);
	// void() ad_dog_stand4 =[ $stand4, ad_dog_stand5 ] {ad_ai_stand();};
	QCPP_STATE(72.0f, G->ad_dog_stand5);
	QCPP_CALL(538296, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:108
void ad_dog_stand5 ()
{
	QCPP_ENTERF(11584, 2);
	// void() ad_dog_stand5 =[ $stand5, ad_dog_stand6 ] {ad_ai_stand();};
	QCPP_STATE(73.0f, G->ad_dog_stand6);
	QCPP_CALL(538299, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:109
void ad_dog_stand6 ()
{
	QCPP_ENTERF(11585, 2);
	// void() ad_dog_stand6 =[ $stand6, ad_dog_stand7 ] {ad_ai_stand();};
	QCPP_STATE(74.0f, G->ad_dog_stand7);
	QCPP_CALL(538302, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:110
void ad_dog_stand7 ()
{
	QCPP_ENTERF(11586, 2);
	// void() ad_dog_stand7 =[ $stand7, ad_dog_stand8 ] {ad_ai_stand();};
	QCPP_STATE(75.0f, G->ad_dog_stand8);
	QCPP_CALL(538305, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:111
void ad_dog_stand8 ()
{
	QCPP_ENTERF(11587, 2);
	// void() ad_dog_stand8 =[ $stand8, ad_dog_stand9 ] {ad_ai_stand();};
	QCPP_STATE(76.0f, G->ad_dog_stand9);
	QCPP_CALL(538308, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:112
void ad_dog_stand9 ()
{
	QCPP_ENTERF(11588, 2);
	// void() ad_dog_stand9 =[ $stand9, ad_dog_stand1 ] {
	QCPP_STATE(77.0f, G->ad_dog_stand1);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 538315, F(OFS_RETURN));
		// if (self.lip < 0.2) self.think = ad_dog_idlec1;   // Howling at moon
		if (E(G->self)->lip < 0.200000003f)
		{
			QSETI(G->self, fld::think, 538320, G->ad_dog_idlec1);
			// else if (self.lip < 0.4) self.think = ad_dog_idleb1; // sniff ground
		}
		else if (E(G->self)->lip < 0.400000006f)
		{
			QSETI(G->self, fld::think, 538326, G->ad_dog_idleb1);
			// else self.think = ad_dog_idlea1;           // Growling
		}
		else
		{
			QSETI(G->self, fld::think, 538329, G->ad_dog_idlea1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:123
void ad_dog_walk1 ()
{
	QCPP_ENTERF(11589, 2);
	// void() ad_dog_walk1 =[ $walk1 , ad_dog_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(8);};
	QCPP_STATE(78.0f, G->ad_dog_walk2);
	QCPP_CALL(538334, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538336, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:124
void ad_dog_walk2 ()
{
	QCPP_ENTERF(11590, 3);
	// void() ad_dog_walk2 =[ $walk2 , ad_dog_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(79.0f, G->ad_dog_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538340, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538342, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:125
void ad_dog_walk3 ()
{
	QCPP_ENTERF(11591, 3);
	// void() ad_dog_walk3 =[ $walk3 , ad_dog_walk4 ] {ad_ai_walk(8);};
	QCPP_STATE(80.0f, G->ad_dog_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538346, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:126
void ad_dog_walk4 ()
{
	QCPP_ENTERF(11592, 3);
	// void() ad_dog_walk4 =[ $walk4 , ad_dog_walk5 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(81.0f, G->ad_dog_walk5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538350, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538352, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:127
void ad_dog_walk5 ()
{
	QCPP_ENTERF(11593, 3);
	// void() ad_dog_walk5 =[ $walk5 , ad_dog_walk6 ] {ad_ai_walk(8);};
	QCPP_STATE(82.0f, G->ad_dog_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538356, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:128
void ad_dog_walk6 ()
{
	QCPP_ENTERF(11594, 3);
	// void() ad_dog_walk6 =[ $walk6 , ad_dog_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(83.0f, G->ad_dog_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538360, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538362, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:129
void ad_dog_walk7 ()
{
	QCPP_ENTERF(11595, 3);
	// void() ad_dog_walk7 =[ $walk7 , ad_dog_walk8 ] {ad_ai_walk(8);};
	QCPP_STATE(84.0f, G->ad_dog_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538366, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:130
void ad_dog_walk8 ()
{
	QCPP_ENTERF(11596, 2);
	// void() ad_dog_walk8 =[ $walk8 , ad_dog_walk1 ] {
	QCPP_STATE(85.0f, G->ad_dog_walk1);
	// if (random() < ad_MON_IDLE_ANIMATION) self.think = ad_dog_walkb1;
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		QSETI(G->self, fld::think, 538372, G->ad_dog_walkb1);
	}
	// ad_monster_footstep(ad_FALSE); ad_ai_walk(8);
	qc::ad_monster_footstep(G->cVR_OffHand);
	qc::ad_ai_walk(8.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:137
void ad_dog_walkb1 ()
{
	QCPP_ENTERF(11597, 4);
	// void() ad_dog_walkb1 =[ $walkb1 , ad_dog_walkb2 ] {self.ad_idlebusy = ad_TRUE; ad_monster_idle_sound();ad_ai_walk(8);};
	QCPP_STATE(118.0f, G->ad_dog_walkb2);
	QSETF(G->self, fld::ad_idlebusy, 538380, G->TRUE_);
	qc::ad_monster_idle_sound();
	qc::ad_ai_walk(8.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:138
void ad_dog_walkb2 ()
{
	QCPP_ENTERF(11598, 3);
	// void() ad_dog_walkb2 =[ $walkb2 , ad_dog_walkb3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(119.0f, G->ad_dog_walkb3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538388, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538390, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:139
void ad_dog_walkb3 ()
{
	QCPP_ENTERF(11599, 3);
	// void() ad_dog_walkb3 =[ $walkb3 , ad_dog_walkb4 ] {ad_ai_walk(8);};
	QCPP_STATE(120.0f, G->ad_dog_walkb4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538394, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:140
void ad_dog_walkb4 ()
{
	QCPP_ENTERF(11600, 3);
	// void() ad_dog_walkb4 =[ $walkb4 , ad_dog_walkb5 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(121.0f, G->ad_dog_walkb5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538398, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538400, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:141
void ad_dog_walkb5 ()
{
	QCPP_ENTERF(11601, 3);
	// void() ad_dog_walkb5 =[ $walkb5 , ad_dog_walkb6 ] {ad_ai_walk(8);};
	QCPP_STATE(122.0f, G->ad_dog_walkb6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538404, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:142
void ad_dog_walkb6 ()
{
	QCPP_ENTERF(11602, 3);
	// void() ad_dog_walkb6 =[ $walkb6 , ad_dog_walkb7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(123.0f, G->ad_dog_walkb7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538408, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538410, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:143
void ad_dog_walkb7 ()
{
	QCPP_ENTERF(11603, 3);
	// void() ad_dog_walkb7 =[ $walkb7 , ad_dog_walkb8 ] {ad_ai_walk(8);};
	QCPP_STATE(124.0f, G->ad_dog_walkb8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538414, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:144
void ad_dog_walkb8 ()
{
	QCPP_ENTERF(11604, 3);
	// void() ad_dog_walkb8 =[ $walkb8 , ad_dog_walk1 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(125.0f, G->ad_dog_walk1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538418, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538420, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:147
void ad_dog_run1 ()
{
	QCPP_ENTERF(11605, 2);
	// void() ad_dog_run1  =[ $run1  , ad_dog_run2 ] {ad_monster_idle_sound(); ad_ai_run(16);};
	QCPP_STATE(48.0f, G->ad_dog_run2);
	QCPP_CALL(538423, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(538425, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:148
void ad_dog_run2 ()
{
	QCPP_ENTERF(11606, 3);
	// void() ad_dog_run2  =[ $run2  , ad_dog_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(32);};
	QCPP_STATE(49.0f, G->ad_dog_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538429, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538431, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:149
void ad_dog_run3 ()
{
	QCPP_ENTERF(11607, 3);
	// void() ad_dog_run3  =[ $run3  , ad_dog_run4 ] {ad_ai_run(32);};
	QCPP_STATE(50.0f, G->ad_dog_run4);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538435, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:150
void ad_dog_run4 ()
{
	QCPP_ENTERF(11608, 3);
	// void() ad_dog_run4  =[ $run4  , ad_dog_run5 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(20);};
	QCPP_STATE(51.0f, G->ad_dog_run5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538439, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(538441, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:151
void ad_dog_run5 ()
{
	QCPP_ENTERF(11609, 3);
	// void() ad_dog_run5  =[ $run5  , ad_dog_run6 ] {ad_ai_run(64);};
	QCPP_STATE(52.0f, G->ad_dog_run6);
	F(OFS_PARM0) = 64.0f;
	QCPP_CALL(538445, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:152
void ad_dog_run6 ()
{
	QCPP_ENTERF(11610, 3);
	// void() ad_dog_run6  =[ $run6  , ad_dog_run7 ] {ad_ai_run(32);};
	QCPP_STATE(53.0f, G->ad_dog_run7);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538449, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:153
void ad_dog_run7 ()
{
	QCPP_ENTERF(11611, 3);
	// void() ad_dog_run7  =[ $run7  , ad_dog_run8 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	QCPP_STATE(54.0f, G->ad_dog_run8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538453, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(538455, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:154
void ad_dog_run8 ()
{
	QCPP_ENTERF(11612, 3);
	// void() ad_dog_run8  =[ $run8  , ad_dog_run9 ] {ad_ai_run(32);};
	QCPP_STATE(55.0f, G->ad_dog_run9);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538459, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:155
void ad_dog_run9 ()
{
	QCPP_ENTERF(11613, 3);
	// void() ad_dog_run9  =[ $run9  , ad_dog_run10 ] {ad_ai_run(32);};
	QCPP_STATE(56.0f, G->ad_dog_run10);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538463, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:156
void ad_dog_run10 ()
{
	QCPP_ENTERF(11614, 3);
	// void() ad_dog_run10 =[ $run10  , ad_dog_run11 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(20);};
	QCPP_STATE(57.0f, G->ad_dog_run11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538467, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(538469, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:157
void ad_dog_run11 ()
{
	QCPP_ENTERF(11615, 3);
	// void() ad_dog_run11 =[ $run11  , ad_dog_run12 ] {ad_ai_run(64);};
	QCPP_STATE(58.0f, G->ad_dog_run12);
	F(OFS_PARM0) = 64.0f;
	QCPP_CALL(538473, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:158
void ad_dog_run12 ()
{
	QCPP_ENTERF(11616, 3);
	// void() ad_dog_run12 =[ $run12  , ad_dog_run1 ] {ad_ai_run(32);};
	QCPP_STATE(59.0f, G->ad_dog_run1);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538477, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:168
void ad_dog_bite ()
{
	QCPP_ENTERF(11617, 2);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_charge(10);        // Get closer for extra bite
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(10);      // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDOG,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_Mel
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(538496, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		QCPP_LEAVE(); return;
	}
	// ad_ldmg = (random() + random() + random()) * 8;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 8.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(QF(E(G->self)->enemy)));
	}
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:194
void ad_dog_atta1 ()
{
	QCPP_ENTERF(11618, 3);
	// void() ad_dog_atta1 =[ $attack1, ad_dog_atta2 ] {ad_ai_charge(10);};
	QCPP_STATE(0.0f, G->ad_dog_atta2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538533, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:195
void ad_dog_atta2 ()
{
	QCPP_ENTERF(11619, 3);
	// void() ad_dog_atta2 =[ $attack2, ad_dog_atta3 ] {ad_ai_charge(10);};
	QCPP_STATE(1.0f, G->ad_dog_atta3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538537, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:196
void ad_dog_atta3 ()
{
	QCPP_ENTERF(11620, 3);
	// void() ad_dog_atta3 =[ $attack3, ad_dog_atta4 ] {ad_ai_charge(10);};
	QCPP_STATE(2.0f, G->ad_dog_atta4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538541, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:197
void ad_dog_atta4 ()
{
	QCPP_ENTERF(11621, 7);
	// void() ad_dog_atta4 =[ $attack4, ad_dog_atta5 ] {
	QCPP_STATE(3.0f, G->ad_dog_atta5);
	// sound (self, ad_CHAN_VOICE, "dog/dattack1.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55568, "dog/dattack1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(538549, 5, qct::sound);
	// ad_dog_bite();};
	QCPP_CALL(538550, 0, qct::ad_dog_bite);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:200
void ad_dog_atta5 ()
{
	QCPP_ENTERF(11622, 3);
	// void() ad_dog_atta5 =[ $attack5, ad_dog_atta6 ] {ad_ai_charge(10);};
	QCPP_STATE(4.0f, G->ad_dog_atta6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538554, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:201
void ad_dog_atta6 ()
{
	QCPP_ENTERF(11623, 3);
	// void() ad_dog_atta6 =[ $attack6, ad_dog_atta7 ] {ad_ai_charge(10);};
	QCPP_STATE(5.0f, G->ad_dog_atta7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538558, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:202
void ad_dog_atta7 ()
{
	QCPP_ENTERF(11624, 3);
	// void() ad_dog_atta7 =[ $attack7, ad_dog_atta8 ] {ad_monster_footstep(ad_FALSE);ad_ai_charge(10);};
	QCPP_STATE(6.0f, G->ad_dog_atta8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538562, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538564, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:203
void ad_dog_atta8 ()
{
	QCPP_ENTERF(11625, 3);
	// void() ad_dog_atta8 =[ $attack8, ad_dog_run1 ] {ad_ai_charge(10);};
	QCPP_STATE(7.0f, G->ad_dog_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538568, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:209
void ad_Dog_JumpTouch ()
{
	QCPP_ENTERF(11626, 3);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	QSETI(G->self, fld::touch, 538576, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	QSETF(G->self, fld::count, 538580, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	QSETI(G->self, fld::think, 538583, E(G->self)->ad_th_jumpexit);
	// if (self.ad_jumptouch == other) self.jump_flag = time + ad_MONAI_JUMPTIMEOUT;
	if (E(G->self)->ad_jumptouch == G->other)
	{
		QSETF(G->self, fld::jump_flag, 538589, G->time + G->VR_ATT_DAGGER_);
	}
	// self.ad_jumptouch = other;   // Keep track of touch target
	QSETI(G->self, fld::ad_jumptouch, 538591, G->other);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = E(G->self)->ad_classtype != E(G->other)->ad_classtype;
	if (t0 && E(G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random();
			ad_ldmg = 10.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self.enemy, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
			// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
			if (E(G->self)->ad_poisonous != 0.0f)
			{
				qc::ad_PoisonDeBuff(QI(QF(E(G->self)->enemy)));
			}
			// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
		}
	}
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E(G->self)->count < 2.0f)
			{
				QSETI(G->self, fld::think, 538638, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	QSETF(G->self, fld::nextthink, 538641, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:251
void ad_dog_leap1 ()
{
	QCPP_ENTERF(11627, 2);
	// void() ad_dog_leap1 =[ $leap1,  ad_dog_leap2 ] {ad_ai_face();};
	QCPP_STATE(60.0f, G->ad_dog_leap2);
	QCPP_CALL(538645, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:252
void ad_dog_leap2 ()
{
	QCPP_ENTERF(11628, 2);
	int t0;
	glm::vec3 v0;
	// void() ad_dog_leap2 =[ $leap2,  ad_dog_leap3 ] {
	QCPP_STATE(61.0f, G->ad_dog_leap3);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time; // No jump time limits
	QSETF(G->self, fld::jump_flag, 538649, G->time);
	// self.touch = ad_Dog_JumpTouch;
	QSETI(G->self, fld::touch, 538651, G->ad_Dog_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * E(G->self)->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->ad_jumpdist.z);
	QSETV3(G->self, fld::velocity, 538660, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF(G->self, fld::origin_z, 538664, E(G->self)->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	QSETF(G->self, fld::flags, 538670, QF(t0));
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 538673, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:264
void ad_dog_leap3 ()
{
	QCPP_ENTERF(11629, 2);
	// void() ad_dog_leap3 =[ $leap3,  ad_dog_leap4 ] {};
	QCPP_STATE(62.0f, G->ad_dog_leap4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:265
void ad_dog_leap4 ()
{
	QCPP_ENTERF(11630, 2);
	// void() ad_dog_leap4 =[ $leap4,  ad_dog_leap5 ] {};
	QCPP_STATE(63.0f, G->ad_dog_leap5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:266
void ad_dog_leap5 ()
{
	QCPP_ENTERF(11631, 2);
	// void() ad_dog_leap5 =[ $leap5,  ad_dog_leap6 ] {};
	QCPP_STATE(64.0f, G->ad_dog_leap6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:267
void ad_dog_leap6 ()
{
	QCPP_ENTERF(11632, 3);
	float t0, t1;
	// void() ad_dog_leap6 =[ $leap6,  ad_dog_leap6 ] {
	QCPP_STATE(65.0f, G->ad_dog_leap6);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(E(G->self)->oldorigin, E(G->self)->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random() * 360.0f;
		QSETF(G->self, fld::ideal_yaw, 538695, t0);
		// self.think = ad_dog_leap2;
		QSETI(G->self, fld::think, 538697, G->ad_dog_leap2);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 538700, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:275
void ad_dog_leap7 ()
{
	QCPP_ENTERF(11633, 3);
	// void() ad_dog_leap7 =[ $leap7,  ad_dog_leap8 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(66.0f, G->ad_dog_leap8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538705, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:276
void ad_dog_leap8 ()
{
	QCPP_ENTERF(11634, 3);
	// void() ad_dog_leap8 =[ $leap8,  ad_dog_leap9 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(67.0f, G->ad_dog_leap9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538709, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:277
void ad_dog_leap9 ()
{
	QCPP_ENTERF(11635, 2);
	// void() ad_dog_leap9 =[ $leap9,  ad_dog_run1 ] {ad_ai_resetangles();};
	QCPP_STATE(68.0f, G->ad_dog_run1);
	QCPP_CALL(538712, 0, qct::ad_ai_resetangles);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:282
void ad_dog_pain1 ()
{
	QCPP_ENTERF(11636, 2);
	// void() ad_dog_pain1 =[ $pain1 , ad_dog_pain2 ] {};
	QCPP_STATE(26.0f, G->ad_dog_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:283
void ad_dog_pain2 ()
{
	QCPP_ENTERF(11637, 2);
	// void() ad_dog_pain2 =[ $pain2 , ad_dog_pain3 ] {};
	QCPP_STATE(27.0f, G->ad_dog_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:284
void ad_dog_pain3 ()
{
	QCPP_ENTERF(11638, 2);
	// void() ad_dog_pain3 =[ $pain3 , ad_dog_pain4 ] {};
	QCPP_STATE(28.0f, G->ad_dog_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:285
void ad_dog_pain4 ()
{
	QCPP_ENTERF(11639, 2);
	// void() ad_dog_pain4 =[ $pain4 , ad_dog_pain5 ] {};
	QCPP_STATE(29.0f, G->ad_dog_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:286
void ad_dog_pain5 ()
{
	QCPP_ENTERF(11640, 2);
	// void() ad_dog_pain5 =[ $pain5 , ad_dog_pain6 ] {};
	QCPP_STATE(30.0f, G->ad_dog_pain6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:287
void ad_dog_pain6 ()
{
	QCPP_ENTERF(11641, 3);
	// void() ad_dog_pain6 =[ $pain6 , ad_dog_run1 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(31.0f, G->ad_dog_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538726, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:290
void ad_dog_painb1 ()
{
	QCPP_ENTERF(11642, 2);
	// void() ad_dog_painb1 =[ $painb1 , ad_dog_painb2 ] {};
	QCPP_STATE(32.0f, G->ad_dog_painb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:291
void ad_dog_painb2 ()
{
	QCPP_ENTERF(11643, 2);
	// void() ad_dog_painb2 =[ $painb2 , ad_dog_painb3 ] {};
	QCPP_STATE(33.0f, G->ad_dog_painb3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:292
void ad_dog_painb3 ()
{
	QCPP_ENTERF(11644, 3);
	// void() ad_dog_painb3 =[ $painb3 , ad_dog_painb4 ] {ad_ai_pain(4);};
	QCPP_STATE(34.0f, G->ad_dog_painb4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(538734, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:293
void ad_dog_painb4 ()
{
	QCPP_ENTERF(11645, 3);
	// void() ad_dog_painb4 =[ $painb4 , ad_dog_painb5 ] {ad_ai_pain(12);};
	QCPP_STATE(35.0f, G->ad_dog_painb5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(538738, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:294
void ad_dog_painb5 ()
{
	QCPP_ENTERF(11646, 3);
	// void() ad_dog_painb5 =[ $painb5 , ad_dog_painb6 ] {ad_ai_pain(12);};
	QCPP_STATE(36.0f, G->ad_dog_painb6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(538742, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:295
void ad_dog_painb6 ()
{
	QCPP_ENTERF(11647, 3);
	// void() ad_dog_painb6 =[ $painb6 , ad_dog_painb7 ] {ad_ai_pain(2);};
	QCPP_STATE(37.0f, G->ad_dog_painb7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(538746, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:296
void ad_dog_painb7 ()
{
	QCPP_ENTERF(11648, 2);
	// void() ad_dog_painb7 =[ $painb7 , ad_dog_painb8 ] {};
	QCPP_STATE(38.0f, G->ad_dog_painb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:297
void ad_dog_painb8 ()
{
	QCPP_ENTERF(11649, 3);
	// void() ad_dog_painb8 =[ $painb8 , ad_dog_painb9 ] {ad_ai_pain(4);};
	QCPP_STATE(39.0f, G->ad_dog_painb9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(538752, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:298
void ad_dog_painb9 ()
{
	QCPP_ENTERF(11650, 2);
	// void() ad_dog_painb9 =[ $painb9 , ad_dog_painb10 ] {};
	QCPP_STATE(40.0f, G->ad_dog_painb10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:299
void ad_dog_painb10 ()
{
	QCPP_ENTERF(11651, 3);
	// void() ad_dog_painb10 =[ $painb10 , ad_dog_painb11 ] {ad_ai_pain(10);};
	QCPP_STATE(41.0f, G->ad_dog_painb11);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538758, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:300
void ad_dog_painb11 ()
{
	QCPP_ENTERF(11652, 3);
	// void() ad_dog_painb11 =[ $painb11 , ad_dog_painb12 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(42.0f, G->ad_dog_painb12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538762, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:301
void ad_dog_painb12 ()
{
	QCPP_ENTERF(11653, 3);
	// void() ad_dog_painb12 =[ $painb12 , ad_dog_painb13 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(43.0f, G->ad_dog_painb13);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538766, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:302
void ad_dog_painb13 ()
{
	QCPP_ENTERF(11654, 2);
	// void() ad_dog_painb13 =[ $painb13 , ad_dog_painb14 ] {};
	QCPP_STATE(44.0f, G->ad_dog_painb14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:303
void ad_dog_painb14 ()
{
	QCPP_ENTERF(11655, 2);
	// void() ad_dog_painb14 =[ $painb14 , ad_dog_painb15 ] {};
	QCPP_STATE(45.0f, G->ad_dog_painb15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:304
void ad_dog_painb15 ()
{
	QCPP_ENTERF(11656, 2);
	// void() ad_dog_painb15 =[ $painb15 , ad_dog_painb16 ] {};
	QCPP_STATE(46.0f, G->ad_dog_painb16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:305
void ad_dog_painb16 ()
{
	QCPP_ENTERF(11657, 2);
	// void() ad_dog_painb16 =[ $painb16 , ad_dog_run1 ] {};
	QCPP_STATE(47.0f, G->ad_dog_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:309
void ad_dog_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(11658, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = E(G->self)->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() > 0.5) ad_dog_pain1 ();
			t0 = qbi::random() > 0.5f;
			if (QI(t0))
			{
				qc::ad_dog_pain1();
				// };
				QCPP_LEAVE(); return;
			}
			// ad_dog_painb1 ();      // roll over
			qc::ad_dog_painb1();
			// self.ad_pain_finished = time + 2;  // long animation
			QSETF(G->self, fld::ad_pain_finished, 538802, G->time + 2.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:328
void ad_dog_die1 ()
{
	QCPP_ENTERF(11659, 2);
	// void() ad_dog_die1  =[ $death1, ad_dog_die2 ] {};
	QCPP_STATE(8.0f, G->ad_dog_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:329
void ad_dog_die2 ()
{
	QCPP_ENTERF(11660, 2);
	// void() ad_dog_die2  =[ $death2, ad_dog_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(9.0f, G->ad_dog_die3);
	QCPP_CALL(538808, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:330
void ad_dog_die3 ()
{
	QCPP_ENTERF(11661, 2);
	// void() ad_dog_die3  =[ $death3, ad_dog_die4 ] {ad_monster_check_gib();
	QCPP_STATE(10.0f, G->ad_dog_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 538812, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:332
void ad_dog_die4 ()
{
	QCPP_ENTERF(11662, 2);
	// void() ad_dog_die4  =[ $death4, ad_dog_die5 ] {};
	QCPP_STATE(11.0f, G->ad_dog_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:333
void ad_dog_die5 ()
{
	QCPP_ENTERF(11663, 2);
	// void() ad_dog_die5  =[ $death5, ad_dog_die6 ] {};
	QCPP_STATE(12.0f, G->ad_dog_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:334
void ad_dog_die6 ()
{
	QCPP_ENTERF(11664, 2);
	// void() ad_dog_die6  =[ $death6, ad_dog_die7 ] {};
	QCPP_STATE(13.0f, G->ad_dog_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:335
void ad_dog_die7 ()
{
	QCPP_ENTERF(11665, 2);
	// void() ad_dog_die7  =[ $death7, ad_dog_die8 ] {};
	QCPP_STATE(14.0f, G->ad_dog_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:336
void ad_dog_die8 ()
{
	QCPP_ENTERF(11666, 2);
	// void() ad_dog_die8  =[ $death8, ad_dog_die9 ] {ad_monster_death_postcheck();};
	QCPP_STATE(15.0f, G->ad_dog_die9);
	QCPP_CALL(538824, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:337
void ad_dog_die9 ()
{
	QCPP_ENTERF(11667, 2);
	// void() ad_dog_die9  =[ $death9, ad_dog_die9 ] {ad_monster_deadbody_check();};
	QCPP_STATE(16.0f, G->ad_dog_die9);
	QCPP_CALL(538827, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:340
void ad_dog_dieb1 ()
{
	QCPP_ENTERF(11668, 2);
	// void() ad_dog_dieb1  =[ $deathb1, ad_dog_dieb2 ] {};
	QCPP_STATE(17.0f, G->ad_dog_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:341
void ad_dog_dieb2 ()
{
	QCPP_ENTERF(11669, 2);
	// void() ad_dog_dieb2  =[ $deathb2, ad_dog_dieb3 ] {ad_monster_check_gib();};
	QCPP_STATE(18.0f, G->ad_dog_dieb3);
	QCPP_CALL(538832, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:342
void ad_dog_dieb3 ()
{
	QCPP_ENTERF(11670, 2);
	// void() ad_dog_dieb3  =[ $deathb3, ad_dog_dieb4 ] {ad_monster_check_gib();
	QCPP_STATE(19.0f, G->ad_dog_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 538836, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:344
void ad_dog_dieb4 ()
{
	QCPP_ENTERF(11671, 2);
	// void() ad_dog_dieb4  =[ $deathb4, ad_dog_dieb5 ] {};
	QCPP_STATE(20.0f, G->ad_dog_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:345
void ad_dog_dieb5 ()
{
	QCPP_ENTERF(11672, 2);
	// void() ad_dog_dieb5  =[ $deathb5, ad_dog_dieb6 ] {};
	QCPP_STATE(21.0f, G->ad_dog_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:346
void ad_dog_dieb6 ()
{
	QCPP_ENTERF(11673, 2);
	// void() ad_dog_dieb6  =[ $deathb6, ad_dog_dieb7 ] {};
	QCPP_STATE(22.0f, G->ad_dog_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:347
void ad_dog_dieb7 ()
{
	QCPP_ENTERF(11674, 2);
	// void() ad_dog_dieb7  =[ $deathb7, ad_dog_dieb8 ] {};
	QCPP_STATE(23.0f, G->ad_dog_dieb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:348
void ad_dog_dieb8 ()
{
	QCPP_ENTERF(11675, 2);
	// void() ad_dog_dieb8  =[ $deathb8, ad_dog_dieb9 ] {ad_monster_death_postcheck();};
	QCPP_STATE(24.0f, G->ad_dog_dieb9);
	QCPP_CALL(538848, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:349
void ad_dog_dieb9 ()
{
	QCPP_ENTERF(11676, 2);
	// void() ad_dog_dieb9  =[ $deathb9, ad_dog_dieb9 ] {ad_monster_deadbody_check();};
	QCPP_STATE(25.0f, G->ad_dog_dieb9);
	QCPP_CALL(538851, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:353
void ad_dog_die ()
{
	QCPP_ENTERF(11677, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "dog/ddeath.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55569, "dog/ddeath.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dog_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_dog_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_dog_dieb1 ();
		qc::ad_dog_dieb1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dog.qc:370
void ad_monster_dog ()
{
	QCPP_ENTERF(11678, 1);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_dog.mdl";
	QSETI(G->self, fld::mdl, 538877, QSTR(68701, "progs/mon_dog.mdl"));
	// self.ad_headmdl = "progs/h_dog.mdl";
	QSETI(G->self, fld::ad_headmdl, 538879, QSTR(53707, "progs/h_dog.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// self.ad_idle_sound = "dog/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 538885, QSTR(55571, "dog/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("dog/dattack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55568, "dog/dattack1.wav"));
	// precache_sound ("dog/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55569, "dog/ddeath.wav"));
	// self.ad_pain_sound = "dog/dpain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 538893, QSTR(55570, "dog/dpain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_sight_sound = "dog/dsight.wav";
	QSETI(G->self, fld::ad_sight_sound, 538897, QSTR(53637, "dog/dsight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 538905, G->MOVETYPE_BOUNCE_);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 538907, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 538909, 0.0f);
	// self.ad_idmins = '-32 -32 -24';  // Original mega large bbox
	QSETV3(G->self, fld::ad_idmins, 538911, glm::vec3(-32.0f, -32.0f, -24.0f));
	// self.ad_idmaxs = '32 32 40';
	QSETV3(G->self, fld::ad_idmaxs, 538913, glm::vec3(32.0f, 32.0f, 40.0f));
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_DOG;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 538918, G->VR_MELEE_JUMP_);
	}
	// if (self.health < 1) self.health = ad_HP_MONDOG;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 538923, G->IID_ROCKETS_);
	}
	// self.ad_gibhealth = -35;
	QSETF(G->self, fld::ad_gibhealth, 538925, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 538927, 0.0f);
	// self.ad_pain_flinch = 10;    // Easy response to pain
	QSETF(G->self, fld::ad_pain_flinch, 538929, 10.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Tiny feet
	QSETF(G->self, fld::ad_steptype, 538931, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 538933, G->TRUE_);
	// self.ad_meleeoffset = '24 0 10';  // Bite attack offset
	QSETV3(G->self, fld::ad_meleeoffset, 538935, glm::vec3(24.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was mauled by a Rottweiler\n";
	QSETI(G->self, fld::ad_deathstring, 538937, QSTR(56658, " was mauled by a Rottweiler\n"));
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '300 0 200';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_jumpdist, 538943, glm::vec3(300.0f, 0.0f, 200.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPDOGNEAR;
	if (E(G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 538948, G->VR_TD_FROM_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPDOGFAR;
	if (E(G->self)->ad_jumprange.y <= E(G->self)->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 538954, G->MIN_CHARMER_DISTANCE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 538956, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 538958, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 538960, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 538962, 0.0f);
	// self.ad_th_checkattack = ad_DogCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 538964, G->ad_DogCheckAttack);
	// self.ad_th_stand = ad_dog_stand1;
	QSETI(G->self, fld::ad_th_stand, 538966, G->ad_dog_stand1);
	// self.ad_th_walk = ad_dog_walk1;
	QSETI(G->self, fld::ad_th_walk, 538968, G->ad_dog_walk1);
	// self.ad_th_run = ad_dog_run1;
	QSETI(G->self, fld::ad_th_run, 538970, G->ad_dog_run1);
	// self.ad_th_pain = ad_dog_pain;
	QSETI(G->self, fld::ad_th_pain, 538972, G->ad_dog_pain);
	// self.ad_th_die = ad_dog_die;
	QSETI(G->self, fld::ad_th_die, 538974, G->ad_dog_die);
	// self.ad_th_melee = ad_dog_atta1;
	QSETI(G->self, fld::ad_th_melee, 538976, G->ad_dog_atta1);
	// self.ad_th_jump = ad_dog_leap1;
	QSETI(G->self, fld::ad_th_jump, 538978, G->ad_dog_leap1);
	// self.ad_th_jumpexit = ad_dog_leap8;
	QSETI(G->self, fld::ad_th_jumpexit, 538980, G->ad_dog_leap8);
	// self.ad_classtype = ad_CT_MONDOG;
	QSETF(G->self, fld::ad_classtype, 538982, G->ad_CT_MONDOG);
	// self.ad_classgroup = ad_CG_DOG;
	QSETF(G->self, fld::ad_classgroup, 538984, G->ad_CT_STORYBOOK);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 538986, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dog_idlea1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea1 ();
	QCPP_DONEG();
}
void ad_dog_idlea2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea2 ();
	QCPP_DONEG();
}
void ad_dog_idlea3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea3 ();
	QCPP_DONEG();
}
void ad_dog_idlea4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea4 ();
	QCPP_DONEG();
}
void ad_dog_idlea5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea5 ();
	QCPP_DONEG();
}
void ad_dog_idlea6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea6 ();
	QCPP_DONEG();
}
void ad_dog_idlea7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea7 ();
	QCPP_DONEG();
}
void ad_dog_idlea8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea8 ();
	QCPP_DONEG();
}
void ad_dog_idlea9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea9 ();
	QCPP_DONEG();
}
void ad_dog_idlea10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea10 ();
	QCPP_DONEG();
}
void ad_dog_idlea11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea11 ();
	QCPP_DONEG();
}
void ad_dog_idlea12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea12 ();
	QCPP_DONEG();
}
void ad_dog_idlea13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea13 ();
	QCPP_DONEG();
}
void ad_dog_idlea14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea14 ();
	QCPP_DONEG();
}
void ad_dog_idlea15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea15 ();
	QCPP_DONEG();
}
void ad_dog_idlea16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea16 ();
	QCPP_DONEG();
}
void ad_dog_idlea17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea17 ();
	QCPP_DONEG();
}
void ad_dog_idlea18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea18 ();
	QCPP_DONEG();
}
void ad_dog_idleb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb1 ();
	QCPP_DONEG();
}
void ad_dog_idleb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb2 ();
	QCPP_DONEG();
}
void ad_dog_idleb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb3 ();
	QCPP_DONEG();
}
void ad_dog_idleb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb4 ();
	QCPP_DONEG();
}
void ad_dog_idleb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb5 ();
	QCPP_DONEG();
}
void ad_dog_idleb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb6 ();
	QCPP_DONEG();
}
void ad_dog_idleb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb7 ();
	QCPP_DONEG();
}
void ad_dog_idleb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb8 ();
	QCPP_DONEG();
}
void ad_dog_idleb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb9 ();
	QCPP_DONEG();
}
void ad_dog_idleb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb10 ();
	QCPP_DONEG();
}
void ad_dog_idleb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb11 ();
	QCPP_DONEG();
}
void ad_dog_idleb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb12 ();
	QCPP_DONEG();
}
void ad_dog_idleb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb13 ();
	QCPP_DONEG();
}
void ad_dog_idleb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb14 ();
	QCPP_DONEG();
}
void ad_dog_idlec1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec1 ();
	QCPP_DONEG();
}
void ad_dog_idlec2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec2 ();
	QCPP_DONEG();
}
void ad_dog_idlec3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec3 ();
	QCPP_DONEG();
}
void ad_dog_idlec4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec4 ();
	QCPP_DONEG();
}
void ad_dog_idlec5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec5 ();
	QCPP_DONEG();
}
void ad_dog_idlec6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec6 ();
	QCPP_DONEG();
}
void ad_dog_idlec7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec7 ();
	QCPP_DONEG();
}
void ad_dog_idlec8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec8 ();
	QCPP_DONEG();
}
void ad_dog_idlec9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec9 ();
	QCPP_DONEG();
}
void ad_dog_idlec10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec10 ();
	QCPP_DONEG();
}
void ad_dog_idlec11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec11 ();
	QCPP_DONEG();
}
void ad_dog_idlec12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec12 ();
	QCPP_DONEG();
}
void ad_dog_idlec13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec13 ();
	QCPP_DONEG();
}
void ad_dog_idlec14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec14 ();
	QCPP_DONEG();
}
void ad_dog_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand1 ();
	QCPP_DONEG();
}
void ad_dog_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand2 ();
	QCPP_DONEG();
}
void ad_dog_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand3 ();
	QCPP_DONEG();
}
void ad_dog_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand4 ();
	QCPP_DONEG();
}
void ad_dog_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand5 ();
	QCPP_DONEG();
}
void ad_dog_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand6 ();
	QCPP_DONEG();
}
void ad_dog_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand7 ();
	QCPP_DONEG();
}
void ad_dog_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand8 ();
	QCPP_DONEG();
}
void ad_dog_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand9 ();
	QCPP_DONEG();
}
void ad_dog_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk1 ();
	QCPP_DONEG();
}
void ad_dog_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk2 ();
	QCPP_DONEG();
}
void ad_dog_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk3 ();
	QCPP_DONEG();
}
void ad_dog_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk4 ();
	QCPP_DONEG();
}
void ad_dog_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk5 ();
	QCPP_DONEG();
}
void ad_dog_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk6 ();
	QCPP_DONEG();
}
void ad_dog_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk7 ();
	QCPP_DONEG();
}
void ad_dog_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk8 ();
	QCPP_DONEG();
}
void ad_dog_walkb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb1 ();
	QCPP_DONEG();
}
void ad_dog_walkb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb2 ();
	QCPP_DONEG();
}
void ad_dog_walkb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb3 ();
	QCPP_DONEG();
}
void ad_dog_walkb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb4 ();
	QCPP_DONEG();
}
void ad_dog_walkb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb5 ();
	QCPP_DONEG();
}
void ad_dog_walkb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb6 ();
	QCPP_DONEG();
}
void ad_dog_walkb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb7 ();
	QCPP_DONEG();
}
void ad_dog_walkb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb8 ();
	QCPP_DONEG();
}
void ad_dog_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run1 ();
	QCPP_DONEG();
}
void ad_dog_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run2 ();
	QCPP_DONEG();
}
void ad_dog_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run3 ();
	QCPP_DONEG();
}
void ad_dog_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run4 ();
	QCPP_DONEG();
}
void ad_dog_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run5 ();
	QCPP_DONEG();
}
void ad_dog_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run6 ();
	QCPP_DONEG();
}
void ad_dog_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run7 ();
	QCPP_DONEG();
}
void ad_dog_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run8 ();
	QCPP_DONEG();
}
void ad_dog_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run9 ();
	QCPP_DONEG();
}
void ad_dog_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run10 ();
	QCPP_DONEG();
}
void ad_dog_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run11 ();
	QCPP_DONEG();
}
void ad_dog_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run12 ();
	QCPP_DONEG();
}
void ad_dog_bite ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_bite ();
	QCPP_DONEG();
}
void ad_dog_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta1 ();
	QCPP_DONEG();
}
void ad_dog_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta2 ();
	QCPP_DONEG();
}
void ad_dog_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta3 ();
	QCPP_DONEG();
}
void ad_dog_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta4 ();
	QCPP_DONEG();
}
void ad_dog_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta5 ();
	QCPP_DONEG();
}
void ad_dog_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta6 ();
	QCPP_DONEG();
}
void ad_dog_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta7 ();
	QCPP_DONEG();
}
void ad_dog_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta8 ();
	QCPP_DONEG();
}
void ad_Dog_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_Dog_JumpTouch ();
	QCPP_DONEG();
}
void ad_dog_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap1 ();
	QCPP_DONEG();
}
void ad_dog_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap2 ();
	QCPP_DONEG();
}
void ad_dog_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap3 ();
	QCPP_DONEG();
}
void ad_dog_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap4 ();
	QCPP_DONEG();
}
void ad_dog_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap5 ();
	QCPP_DONEG();
}
void ad_dog_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap6 ();
	QCPP_DONEG();
}
void ad_dog_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap7 ();
	QCPP_DONEG();
}
void ad_dog_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap8 ();
	QCPP_DONEG();
}
void ad_dog_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap9 ();
	QCPP_DONEG();
}
void ad_dog_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain1 ();
	QCPP_DONEG();
}
void ad_dog_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain2 ();
	QCPP_DONEG();
}
void ad_dog_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain3 ();
	QCPP_DONEG();
}
void ad_dog_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain4 ();
	QCPP_DONEG();
}
void ad_dog_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain5 ();
	QCPP_DONEG();
}
void ad_dog_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain6 ();
	QCPP_DONEG();
}
void ad_dog_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb1 ();
	QCPP_DONEG();
}
void ad_dog_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb2 ();
	QCPP_DONEG();
}
void ad_dog_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb3 ();
	QCPP_DONEG();
}
void ad_dog_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb4 ();
	QCPP_DONEG();
}
void ad_dog_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb5 ();
	QCPP_DONEG();
}
void ad_dog_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb6 ();
	QCPP_DONEG();
}
void ad_dog_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb7 ();
	QCPP_DONEG();
}
void ad_dog_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb8 ();
	QCPP_DONEG();
}
void ad_dog_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb9 ();
	QCPP_DONEG();
}
void ad_dog_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb10 ();
	QCPP_DONEG();
}
void ad_dog_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb11 ();
	QCPP_DONEG();
}
void ad_dog_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb12 ();
	QCPP_DONEG();
}
void ad_dog_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb13 ();
	QCPP_DONEG();
}
void ad_dog_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb14 ();
	QCPP_DONEG();
}
void ad_dog_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb15 ();
	QCPP_DONEG();
}
void ad_dog_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb16 ();
	QCPP_DONEG();
}
void ad_dog_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_dog_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die1 ();
	QCPP_DONEG();
}
void ad_dog_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die2 ();
	QCPP_DONEG();
}
void ad_dog_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die3 ();
	QCPP_DONEG();
}
void ad_dog_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die4 ();
	QCPP_DONEG();
}
void ad_dog_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die5 ();
	QCPP_DONEG();
}
void ad_dog_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die6 ();
	QCPP_DONEG();
}
void ad_dog_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die7 ();
	QCPP_DONEG();
}
void ad_dog_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die8 ();
	QCPP_DONEG();
}
void ad_dog_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die9 ();
	QCPP_DONEG();
}
void ad_dog_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb1 ();
	QCPP_DONEG();
}
void ad_dog_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb2 ();
	QCPP_DONEG();
}
void ad_dog_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb3 ();
	QCPP_DONEG();
}
void ad_dog_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb4 ();
	QCPP_DONEG();
}
void ad_dog_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb5 ();
	QCPP_DONEG();
}
void ad_dog_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb6 ();
	QCPP_DONEG();
}
void ad_dog_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb7 ();
	QCPP_DONEG();
}
void ad_dog_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb8 ();
	QCPP_DONEG();
}
void ad_dog_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb9 ();
	QCPP_DONEG();
}
void ad_dog_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die ();
	QCPP_DONEG();
}
void ad_monster_dog ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_dog ();
	QCPP_DONEG();
}
} // namespace qct
