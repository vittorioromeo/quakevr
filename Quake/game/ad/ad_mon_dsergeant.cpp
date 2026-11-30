// ad_mon_dsergeant.cpp -- the game code of QuakeC's ad/ad_mon_dsergeant.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dsergeant.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_hknight.h"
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
constexpr int lefty = 471;
constexpr int lip = 528;
constexpr int think = 44;
constexpr int ad_attack_timer = 3424;
constexpr int height = 536;
constexpr int ad_attack_state = 3032;
constexpr int ad_meleecontact = 3457;
constexpr int ad_meleeattack = 3453;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int ad_weaponswitch = 3463;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib3skin = 3788;
constexpr int ad_gib2skin = 3787;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int ad_meleehitsound = 3456;
constexpr int ad_gibtype = 3819;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_infightextra = 3529;
constexpr int ad_steptype = 3559;
constexpr int ad_meleerange = 3454;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_th_charge = 3387;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_dsergeant.qc:91
void ad_dsergeant_standA1 ()
{
	QCPP_ENTERF(15033, 2);
	// void() ad_dsergeant_standA1 =[ $standA1, ad_dsergeant_standA2 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_dsergeant_standA2);
	QCPP_CALL(563277, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:92
void ad_dsergeant_standA2 ()
{
	QCPP_ENTERF(15034, 2);
	// void() ad_dsergeant_standA2 =[ $standA2, ad_dsergeant_standA3 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_dsergeant_standA3);
	QCPP_CALL(563280, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:93
void ad_dsergeant_standA3 ()
{
	QCPP_ENTERF(15035, 2);
	// void() ad_dsergeant_standA3 =[ $standA3, ad_dsergeant_standA4 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_dsergeant_standA4);
	QCPP_CALL(563283, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:94
void ad_dsergeant_standA4 ()
{
	QCPP_ENTERF(15036, 2);
	// void() ad_dsergeant_standA4 =[ $standA4, ad_dsergeant_standA5 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_dsergeant_standA5);
	QCPP_CALL(563286, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:95
void ad_dsergeant_standA5 ()
{
	QCPP_ENTERF(15037, 2);
	// void() ad_dsergeant_standA5 =[ $standA5, ad_dsergeant_standA6 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_dsergeant_standA6);
	QCPP_CALL(563289, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:96
void ad_dsergeant_standA6 ()
{
	QCPP_ENTERF(15038, 2);
	// void() ad_dsergeant_standA6 =[ $standA6, ad_dsergeant_standA7 ] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_dsergeant_standA7);
	QCPP_CALL(563292, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:97
void ad_dsergeant_standA7 ()
{
	QCPP_ENTERF(15039, 2);
	// void() ad_dsergeant_standA7 =[ $standA7, ad_dsergeant_standA8 ] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_dsergeant_standA8);
	QCPP_CALL(563295, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:98
void ad_dsergeant_standA8 ()
{
	QCPP_ENTERF(15040, 2);
	// void() ad_dsergeant_standA8 =[ $standA8, ad_dsergeant_standA9 ] {ad_ai_stand();};
	QCPP_STATE(19.0f, G->ad_dsergeant_standA9);
	QCPP_CALL(563298, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:99
void ad_dsergeant_standA9 ()
{
	QCPP_ENTERF(15041, 2);
	// void() ad_dsergeant_standA9 =[ $standA9, ad_dsergeant_standA10 ] {ad_ai_stand();};
	QCPP_STATE(20.0f, G->ad_dsergeant_standA10);
	QCPP_CALL(563301, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:100
void ad_dsergeant_standA10 ()
{
	QCPP_ENTERF(15042, 2);
	// void() ad_dsergeant_standA10 =[ $standA10, ad_dsergeant_standA11 ] {ad_ai_stand();};
	QCPP_STATE(21.0f, G->ad_dsergeant_standA11);
	QCPP_CALL(563304, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:101
void ad_dsergeant_standA11 ()
{
	QCPP_ENTERF(15043, 2);
	// void() ad_dsergeant_standA11 =[ $standA11, ad_dsergeant_standA12 ] {ad_ai_stand();};
	QCPP_STATE(22.0f, G->ad_dsergeant_standA12);
	QCPP_CALL(563307, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:102
void ad_dsergeant_standA12 ()
{
	QCPP_ENTERF(15044, 2);
	// void() ad_dsergeant_standA12 =[ $standA12, ad_dsergeant_stand1 ] {ad_ai_stand();};
	QCPP_STATE(23.0f, G->ad_dsergeant_stand1);
	QCPP_CALL(563310, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:105
void ad_dsergeant_standB1 ()
{
	QCPP_ENTERF(15045, 2);
	// void() ad_dsergeant_standB1 =[ $standB1, ad_dsergeant_standB2 ] {ad_ai_stand();};
	QCPP_STATE(24.0f, G->ad_dsergeant_standB2);
	QCPP_CALL(563313, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:106
void ad_dsergeant_standB2 ()
{
	QCPP_ENTERF(15046, 2);
	// void() ad_dsergeant_standB2 =[ $standB2, ad_dsergeant_standB3 ] {ad_ai_stand();};
	QCPP_STATE(25.0f, G->ad_dsergeant_standB3);
	QCPP_CALL(563316, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:107
void ad_dsergeant_standB3 ()
{
	QCPP_ENTERF(15047, 2);
	// void() ad_dsergeant_standB3 =[ $standB3, ad_dsergeant_standB4 ] {ad_ai_stand();};
	QCPP_STATE(26.0f, G->ad_dsergeant_standB4);
	QCPP_CALL(563319, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:108
void ad_dsergeant_standB4 ()
{
	QCPP_ENTERF(15048, 2);
	// void() ad_dsergeant_standB4 =[ $standB4, ad_dsergeant_standB5 ] {ad_ai_stand();};
	QCPP_STATE(27.0f, G->ad_dsergeant_standB5);
	QCPP_CALL(563322, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:109
void ad_dsergeant_standB5 ()
{
	QCPP_ENTERF(15049, 2);
	// void() ad_dsergeant_standB5 =[ $standB5, ad_dsergeant_standB6 ] {ad_ai_stand();};
	QCPP_STATE(28.0f, G->ad_dsergeant_standB6);
	QCPP_CALL(563325, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:110
void ad_dsergeant_standB6 ()
{
	QCPP_ENTERF(15050, 2);
	// void() ad_dsergeant_standB6 =[ $standB6, ad_dsergeant_standB7 ] {ad_ai_stand();};
	QCPP_STATE(29.0f, G->ad_dsergeant_standB7);
	QCPP_CALL(563328, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:111
void ad_dsergeant_standB7 ()
{
	QCPP_ENTERF(15051, 2);
	// void() ad_dsergeant_standB7 =[ $standB7, ad_dsergeant_standB8 ] {ad_ai_stand();};
	QCPP_STATE(30.0f, G->ad_dsergeant_standB8);
	QCPP_CALL(563331, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:112
void ad_dsergeant_standB8 ()
{
	QCPP_ENTERF(15052, 2);
	// void() ad_dsergeant_standB8 =[ $standB8, ad_dsergeant_standB9 ] {ad_ai_stand();};
	QCPP_STATE(31.0f, G->ad_dsergeant_standB9);
	QCPP_CALL(563334, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:113
void ad_dsergeant_standB9 ()
{
	QCPP_ENTERF(15053, 2);
	// void() ad_dsergeant_standB9 =[ $standB9, ad_dsergeant_standB10 ] {ad_ai_stand();};
	QCPP_STATE(32.0f, G->ad_dsergeant_standB10);
	QCPP_CALL(563337, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:114
void ad_dsergeant_standB10 ()
{
	QCPP_ENTERF(15054, 2);
	// void() ad_dsergeant_standB10 =[ $standB10, ad_dsergeant_standB11 ] {ad_ai_stand();};
	QCPP_STATE(33.0f, G->ad_dsergeant_standB11);
	QCPP_CALL(563340, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:115
void ad_dsergeant_standB11 ()
{
	QCPP_ENTERF(15055, 2);
	// void() ad_dsergeant_standB11 =[ $standB11, ad_dsergeant_standB12 ] {ad_ai_stand();};
	QCPP_STATE(34.0f, G->ad_dsergeant_standB12);
	QCPP_CALL(563343, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:116
void ad_dsergeant_standB12 ()
{
	QCPP_ENTERF(15056, 2);
	// void() ad_dsergeant_standB12 =[ $standB12, ad_dsergeant_standB13 ] {ad_ai_stand();};
	QCPP_STATE(35.0f, G->ad_dsergeant_standB13);
	QCPP_CALL(563346, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:117
void ad_dsergeant_standB13 ()
{
	QCPP_ENTERF(15057, 2);
	// void() ad_dsergeant_standB13 =[ $standB13, ad_dsergeant_standB14 ] {ad_ai_stand();};
	QCPP_STATE(36.0f, G->ad_dsergeant_standB14);
	QCPP_CALL(563349, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:118
void ad_dsergeant_standB14 ()
{
	QCPP_ENTERF(15058, 2);
	// void() ad_dsergeant_standB14 =[ $standB14, ad_dsergeant_standB15 ] {ad_ai_stand();};
	QCPP_STATE(37.0f, G->ad_dsergeant_standB15);
	QCPP_CALL(563352, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:119
void ad_dsergeant_standB15 ()
{
	QCPP_ENTERF(15059, 2);
	// void() ad_dsergeant_standB15 =[ $standB15, ad_dsergeant_standB16 ] {ad_ai_stand();};
	QCPP_STATE(38.0f, G->ad_dsergeant_standB16);
	QCPP_CALL(563355, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:120
void ad_dsergeant_standB16 ()
{
	QCPP_ENTERF(15060, 2);
	// void() ad_dsergeant_standB16 =[ $standB16, ad_dsergeant_standB17 ] {ad_ai_stand();};
	QCPP_STATE(39.0f, G->ad_dsergeant_standB17);
	QCPP_CALL(563358, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:121
void ad_dsergeant_standB17 ()
{
	QCPP_ENTERF(15061, 2);
	// void() ad_dsergeant_standB17 =[ $standB17, ad_dsergeant_standB18 ] {ad_ai_stand();};
	QCPP_STATE(40.0f, G->ad_dsergeant_standB18);
	QCPP_CALL(563361, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:122
void ad_dsergeant_standB18 ()
{
	QCPP_ENTERF(15062, 2);
	// void() ad_dsergeant_standB18 =[ $standB18, ad_dsergeant_standB19 ] {ad_ai_stand();};
	QCPP_STATE(41.0f, G->ad_dsergeant_standB19);
	QCPP_CALL(563364, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:123
void ad_dsergeant_standB19 ()
{
	QCPP_ENTERF(15063, 2);
	// void() ad_dsergeant_standB19 =[ $standB19, ad_dsergeant_standB20 ] {ad_ai_stand();};
	QCPP_STATE(42.0f, G->ad_dsergeant_standB20);
	QCPP_CALL(563367, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:124
void ad_dsergeant_standB20 ()
{
	QCPP_ENTERF(15064, 2);
	// void() ad_dsergeant_standB20 =[ $standB20, ad_dsergeant_standB21 ] {ad_ai_stand();};
	QCPP_STATE(43.0f, G->ad_dsergeant_standB21);
	QCPP_CALL(563370, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:125
void ad_dsergeant_standB21 ()
{
	QCPP_ENTERF(15065, 2);
	// void() ad_dsergeant_standB21 =[ $standB21, ad_dsergeant_standB22 ] {ad_ai_stand();};
	QCPP_STATE(44.0f, G->ad_dsergeant_standB22);
	QCPP_CALL(563373, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:126
void ad_dsergeant_standB22 ()
{
	QCPP_ENTERF(15066, 2);
	// void() ad_dsergeant_standB22 =[ $standB22, ad_dsergeant_standB23 ] {ad_ai_stand();};
	QCPP_STATE(45.0f, G->ad_dsergeant_standB23);
	QCPP_CALL(563376, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:127
void ad_dsergeant_standB23 ()
{
	QCPP_ENTERF(15067, 2);
	// void() ad_dsergeant_standB23 =[ $standB23, ad_dsergeant_standB24 ] {ad_ai_stand();};
	QCPP_STATE(46.0f, G->ad_dsergeant_standB24);
	QCPP_CALL(563379, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:128
void ad_dsergeant_standB24 ()
{
	QCPP_ENTERF(15068, 2);
	// void() ad_dsergeant_standB24 =[ $standB24, ad_dsergeant_stand1 ] {ad_ai_stand();};
	QCPP_STATE(47.0f, G->ad_dsergeant_stand1);
	QCPP_CALL(563382, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:131
void ad_dsergeant_standC1 ()
{
	QCPP_ENTERF(15069, 2);
	// void() ad_dsergeant_standC1 =[ $standC1, ad_dsergeant_standC2 ] {ad_ai_stand();};
	QCPP_STATE(48.0f, G->ad_dsergeant_standC2);
	QCPP_CALL(563385, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:132
void ad_dsergeant_standC2 ()
{
	QCPP_ENTERF(15070, 2);
	// void() ad_dsergeant_standC2 =[ $standC2, ad_dsergeant_standC3 ] {ad_ai_stand();};
	QCPP_STATE(49.0f, G->ad_dsergeant_standC3);
	QCPP_CALL(563388, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:133
void ad_dsergeant_standC3 ()
{
	QCPP_ENTERF(15071, 2);
	// void() ad_dsergeant_standC3 =[ $standC3, ad_dsergeant_standC4 ] {ad_ai_stand();};
	QCPP_STATE(50.0f, G->ad_dsergeant_standC4);
	QCPP_CALL(563391, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:134
void ad_dsergeant_standC4 ()
{
	QCPP_ENTERF(15072, 2);
	// void() ad_dsergeant_standC4 =[ $standC4, ad_dsergeant_standC5 ] {ad_ai_stand();};
	QCPP_STATE(51.0f, G->ad_dsergeant_standC5);
	QCPP_CALL(563394, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:135
void ad_dsergeant_standC5 ()
{
	QCPP_ENTERF(15073, 2);
	// void() ad_dsergeant_standC5 =[ $standC5, ad_dsergeant_standC6 ] {ad_ai_stand();};
	QCPP_STATE(52.0f, G->ad_dsergeant_standC6);
	QCPP_CALL(563397, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:136
void ad_dsergeant_standC6 ()
{
	QCPP_ENTERF(15074, 2);
	// void() ad_dsergeant_standC6 =[ $standC6, ad_dsergeant_standC7 ] {ad_ai_stand();};
	QCPP_STATE(53.0f, G->ad_dsergeant_standC7);
	QCPP_CALL(563400, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:137
void ad_dsergeant_standC7 ()
{
	QCPP_ENTERF(15075, 2);
	// void() ad_dsergeant_standC7 =[ $standC7, ad_dsergeant_standC8 ] {ad_ai_stand();};
	QCPP_STATE(54.0f, G->ad_dsergeant_standC8);
	QCPP_CALL(563403, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:138
void ad_dsergeant_standC8 ()
{
	QCPP_ENTERF(15076, 2);
	// void() ad_dsergeant_standC8 =[ $standC8, ad_dsergeant_standC9 ] {ad_ai_stand();};
	QCPP_STATE(55.0f, G->ad_dsergeant_standC9);
	QCPP_CALL(563406, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:139
void ad_dsergeant_standC9 ()
{
	QCPP_ENTERF(15077, 2);
	// void() ad_dsergeant_standC9 =[ $standC9, ad_dsergeant_standC10 ] {ad_ai_stand();};
	QCPP_STATE(56.0f, G->ad_dsergeant_standC10);
	QCPP_CALL(563409, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:140
void ad_dsergeant_standC10 ()
{
	QCPP_ENTERF(15078, 2);
	// void() ad_dsergeant_standC10 =[ $standC10, ad_dsergeant_standC11 ] {ad_ai_stand();};
	QCPP_STATE(57.0f, G->ad_dsergeant_standC11);
	QCPP_CALL(563412, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:141
void ad_dsergeant_standC11 ()
{
	QCPP_ENTERF(15079, 2);
	// void() ad_dsergeant_standC11 =[ $standC11, ad_dsergeant_standC12 ] {ad_ai_stand();};
	QCPP_STATE(58.0f, G->ad_dsergeant_standC12);
	QCPP_CALL(563415, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:142
void ad_dsergeant_standC12 ()
{
	QCPP_ENTERF(15080, 2);
	// void() ad_dsergeant_standC12 =[ $standC12, ad_dsergeant_standC13 ] {ad_ai_stand();};
	QCPP_STATE(59.0f, G->ad_dsergeant_standC13);
	QCPP_CALL(563418, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:143
void ad_dsergeant_standC13 ()
{
	QCPP_ENTERF(15081, 2);
	// void() ad_dsergeant_standC13 =[ $standC13, ad_dsergeant_standC14 ] {ad_ai_stand();};
	QCPP_STATE(60.0f, G->ad_dsergeant_standC14);
	QCPP_CALL(563421, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:144
void ad_dsergeant_standC14 ()
{
	QCPP_ENTERF(15082, 2);
	// void() ad_dsergeant_standC14 =[ $standC14, ad_dsergeant_standC15 ] {ad_ai_stand();};
	QCPP_STATE(61.0f, G->ad_dsergeant_standC15);
	QCPP_CALL(563424, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:145
void ad_dsergeant_standC15 ()
{
	QCPP_ENTERF(15083, 2);
	// void() ad_dsergeant_standC15 =[ $standC15, ad_dsergeant_standC16 ] {ad_ai_stand();};
	QCPP_STATE(62.0f, G->ad_dsergeant_standC16);
	QCPP_CALL(563427, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:146
void ad_dsergeant_standC16 ()
{
	QCPP_ENTERF(15084, 2);
	// void() ad_dsergeant_standC16 =[ $standC16, ad_dsergeant_standC17 ] {ad_ai_stand();};
	QCPP_STATE(63.0f, G->ad_dsergeant_standC17);
	QCPP_CALL(563430, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:147
void ad_dsergeant_standC17 ()
{
	QCPP_ENTERF(15085, 2);
	// void() ad_dsergeant_standC17 =[ $standC17, ad_dsergeant_standC18 ] {ad_ai_stand();};
	QCPP_STATE(64.0f, G->ad_dsergeant_standC18);
	QCPP_CALL(563433, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:148
void ad_dsergeant_standC18 ()
{
	QCPP_ENTERF(15086, 2);
	// void() ad_dsergeant_standC18 =[ $standC18, ad_dsergeant_standC19 ] {ad_ai_stand();};
	QCPP_STATE(65.0f, G->ad_dsergeant_standC19);
	QCPP_CALL(563436, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:149
void ad_dsergeant_standC19 ()
{
	QCPP_ENTERF(15087, 2);
	// void() ad_dsergeant_standC19 =[ $standC19, ad_dsergeant_standC20 ] {ad_ai_stand();};
	QCPP_STATE(66.0f, G->ad_dsergeant_standC20);
	QCPP_CALL(563439, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:150
void ad_dsergeant_standC20 ()
{
	QCPP_ENTERF(15088, 2);
	// void() ad_dsergeant_standC20 =[ $standC20, ad_dsergeant_standC21 ] {ad_ai_stand();};
	QCPP_STATE(67.0f, G->ad_dsergeant_standC21);
	QCPP_CALL(563442, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:151
void ad_dsergeant_standC21 ()
{
	QCPP_ENTERF(15089, 2);
	// void() ad_dsergeant_standC21 =[ $standC21, ad_dsergeant_standC22 ] {ad_ai_stand();};
	QCPP_STATE(68.0f, G->ad_dsergeant_standC22);
	QCPP_CALL(563445, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:152
void ad_dsergeant_standC22 ()
{
	QCPP_ENTERF(15090, 2);
	// void() ad_dsergeant_standC22 =[ $standC22, ad_dsergeant_standC23 ] {ad_ai_stand();};
	QCPP_STATE(69.0f, G->ad_dsergeant_standC23);
	QCPP_CALL(563448, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:153
void ad_dsergeant_standC23 ()
{
	QCPP_ENTERF(15091, 2);
	// void() ad_dsergeant_standC23 =[ $standC23, ad_dsergeant_standC24 ] {ad_ai_stand();};
	QCPP_STATE(70.0f, G->ad_dsergeant_standC24);
	QCPP_CALL(563451, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:154
void ad_dsergeant_standC24 ()
{
	QCPP_ENTERF(15092, 2);
	// void() ad_dsergeant_standC24 =[ $standC24, ad_dsergeant_stand1 ] {ad_ai_stand();};
	QCPP_STATE(71.0f, G->ad_dsergeant_stand1);
	QCPP_CALL(563454, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:158
void ad_dsergeant_standD1 ()
{
	QCPP_ENTERF(15093, 2);
	// void() ad_dsergeant_standD1 =[ $standD1, ad_dsergeant_standD2 ] {ad_ai_stand();
	QCPP_STATE(72.0f, G->ad_dsergeant_standD2);
	QCPP_CALL(563457, 0, qct::ad_ai_stand);
	// sound (self, ad_CHAN_VOICE, "dknight/dserg_hbreath.wav", 1,  ad_ATTN_IDLE);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69009, "dknight/dserg_hbreath.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(563463, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:160
void ad_dsergeant_standD2 ()
{
	QCPP_ENTERF(15094, 2);
	// void() ad_dsergeant_standD2 =[ $standD2, ad_dsergeant_standD3 ] {ad_ai_stand();};
	QCPP_STATE(73.0f, G->ad_dsergeant_standD3);
	QCPP_CALL(563466, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:161
void ad_dsergeant_standD3 ()
{
	QCPP_ENTERF(15095, 2);
	// void() ad_dsergeant_standD3 =[ $standD4, ad_dsergeant_standD4 ] {ad_ai_stand();};
	QCPP_STATE(75.0f, G->ad_dsergeant_standD4);
	QCPP_CALL(563469, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:162
void ad_dsergeant_standD4 ()
{
	QCPP_ENTERF(15096, 2);
	// void() ad_dsergeant_standD4 =[ $standD6, ad_dsergeant_standD5 ] {ad_ai_stand();};
	QCPP_STATE(77.0f, G->ad_dsergeant_standD5);
	QCPP_CALL(563472, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:163
void ad_dsergeant_standD5 ()
{
	QCPP_ENTERF(15097, 2);
	// void() ad_dsergeant_standD5 =[ $standD8, ad_dsergeant_standD6 ] {ad_ai_stand();};
	QCPP_STATE(79.0f, G->ad_dsergeant_standD6);
	QCPP_CALL(563475, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:164
void ad_dsergeant_standD6 ()
{
	QCPP_ENTERF(15098, 2);
	// void() ad_dsergeant_standD6 =[ $standD9, ad_dsergeant_standD7 ] {ad_ai_stand();};
	QCPP_STATE(80.0f, G->ad_dsergeant_standD7);
	QCPP_CALL(563478, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:165
void ad_dsergeant_standD7 ()
{
	QCPP_ENTERF(15099, 2);
	// void() ad_dsergeant_standD7 =[ $standD10, ad_dsergeant_standD8 ] {ad_ai_stand();};
	QCPP_STATE(81.0f, G->ad_dsergeant_standD8);
	QCPP_CALL(563481, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:166
void ad_dsergeant_standD8 ()
{
	QCPP_ENTERF(15100, 2);
	// void() ad_dsergeant_standD8 =[ $standD11, ad_dsergeant_standD9 ] {ad_ai_stand();};
	QCPP_STATE(82.0f, G->ad_dsergeant_standD9);
	QCPP_CALL(563484, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:167
void ad_dsergeant_standD9 ()
{
	QCPP_ENTERF(15101, 2);
	// void() ad_dsergeant_standD9 =[ $standD12, ad_dsergeant_standD10 ] {ad_ai_stand();};
	QCPP_STATE(83.0f, G->ad_dsergeant_standD10);
	QCPP_CALL(563487, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:168
void ad_dsergeant_standD10 ()
{
	QCPP_ENTERF(15102, 2);
	// void() ad_dsergeant_standD10 =[ $standD13, ad_dsergeant_standD11 ] {ad_ai_stand();};
	QCPP_STATE(84.0f, G->ad_dsergeant_standD11);
	QCPP_CALL(563490, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:169
void ad_dsergeant_standD11 ()
{
	QCPP_ENTERF(15103, 2);
	// void() ad_dsergeant_standD11 =[ $standD14, ad_dsergeant_standD12 ] {ad_ai_stand();};
	QCPP_STATE(85.0f, G->ad_dsergeant_standD12);
	QCPP_CALL(563493, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:170
void ad_dsergeant_standD12 ()
{
	QCPP_ENTERF(15104, 2);
	// void() ad_dsergeant_standD12 =[ $standD15, ad_dsergeant_standD13 ] {ad_ai_stand();};
	QCPP_STATE(86.0f, G->ad_dsergeant_standD13);
	QCPP_CALL(563496, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:171
void ad_dsergeant_standD13 ()
{
	QCPP_ENTERF(15105, 2);
	// void() ad_dsergeant_standD13 =[ $standD16, ad_dsergeant_standD14 ] {ad_ai_stand();};
	QCPP_STATE(87.0f, G->ad_dsergeant_standD14);
	QCPP_CALL(563499, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:172
void ad_dsergeant_standD14 ()
{
	QCPP_ENTERF(15106, 2);
	// void() ad_dsergeant_standD14 =[ $standD17, ad_dsergeant_standD15 ] {ad_ai_stand();};
	QCPP_STATE(88.0f, G->ad_dsergeant_standD15);
	QCPP_CALL(563502, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:173
void ad_dsergeant_standD15 ()
{
	QCPP_ENTERF(15107, 2);
	// void() ad_dsergeant_standD15 =[ $standD19, ad_dsergeant_standD16 ] {ad_ai_stand();};
	QCPP_STATE(90.0f, G->ad_dsergeant_standD16);
	QCPP_CALL(563505, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:174
void ad_dsergeant_standD16 ()
{
	QCPP_ENTERF(15108, 2);
	// void() ad_dsergeant_standD16 =[ $standD21, ad_dsergeant_standD17 ] {ad_ai_stand();};
	QCPP_STATE(92.0f, G->ad_dsergeant_standD17);
	QCPP_CALL(563508, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:175
void ad_dsergeant_standD17 ()
{
	QCPP_ENTERF(15109, 2);
	// void() ad_dsergeant_standD17 =[ $standD23, ad_dsergeant_standD18 ] {ad_ai_stand();};
	QCPP_STATE(94.0f, G->ad_dsergeant_standD18);
	QCPP_CALL(563511, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:176
void ad_dsergeant_standD18 ()
{
	QCPP_ENTERF(15110, 2);
	// void() ad_dsergeant_standD18 =[ $standD24, ad_dsergeant_standD19 ] {ad_ai_stand();};
	QCPP_STATE(95.0f, G->ad_dsergeant_standD19);
	QCPP_CALL(563514, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:177
void ad_dsergeant_standD19 ()
{
	QCPP_ENTERF(15111, 2);
	// void() ad_dsergeant_standD19 =[ $standD25, ad_dsergeant_standD20 ] {ad_ai_stand();};
	QCPP_STATE(96.0f, G->ad_dsergeant_standD20);
	QCPP_CALL(563517, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:178
void ad_dsergeant_standD20 ()
{
	QCPP_ENTERF(15112, 2);
	// void() ad_dsergeant_standD20 =[ $standD26, ad_dsergeant_standD21 ] {ad_ai_stand();};
	QCPP_STATE(97.0f, G->ad_dsergeant_standD21);
	QCPP_CALL(563520, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:179
void ad_dsergeant_standD21 ()
{
	QCPP_ENTERF(15113, 2);
	// void() ad_dsergeant_standD21 =[ $standD27, ad_dsergeant_standD22 ] {ad_ai_stand();};
	QCPP_STATE(98.0f, G->ad_dsergeant_standD22);
	QCPP_CALL(563523, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:180
void ad_dsergeant_standD22 ()
{
	QCPP_ENTERF(15114, 2);
	// void() ad_dsergeant_standD22 =[ $standD28, ad_dsergeant_standD23 ] {ad_ai_stand();};
	QCPP_STATE(99.0f, G->ad_dsergeant_standD23);
	QCPP_CALL(563526, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:181
void ad_dsergeant_standD23 ()
{
	QCPP_ENTERF(15115, 2);
	// void() ad_dsergeant_standD23 =[ $standD29, ad_dsergeant_standD24 ] {ad_ai_stand();};
	QCPP_STATE(100.0f, G->ad_dsergeant_standD24);
	QCPP_CALL(563529, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:182
void ad_dsergeant_standD24 ()
{
	QCPP_ENTERF(15116, 2);
	// void() ad_dsergeant_standD24 =[ $standD30, ad_dsergeant_stand1 ] {ad_ai_stand();};
	QCPP_STATE(101.0f, G->ad_dsergeant_stand1);
	QCPP_CALL(563532, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:185
void ad_dsergeant_stand1 ()
{
	QCPP_ENTERF(15117, 2);
	// void() ad_dsergeant_stand1 =[ $stand1, ad_dsergeant_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_dsergeant_stand2);
	QCPP_CALL(563535, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(563536, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:186
void ad_dsergeant_stand2 ()
{
	QCPP_ENTERF(15118, 2);
	// void() ad_dsergeant_stand2 =[ $stand2, ad_dsergeant_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_dsergeant_stand3);
	QCPP_CALL(563539, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:187
void ad_dsergeant_stand3 ()
{
	QCPP_ENTERF(15119, 2);
	// void() ad_dsergeant_stand3 =[ $stand3, ad_dsergeant_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_dsergeant_stand4);
	QCPP_CALL(563542, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:188
void ad_dsergeant_stand4 ()
{
	QCPP_ENTERF(15120, 2);
	// void() ad_dsergeant_stand4 =[ $stand4, ad_dsergeant_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_dsergeant_stand5);
	QCPP_CALL(563545, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:189
void ad_dsergeant_stand5 ()
{
	QCPP_ENTERF(15121, 2);
	// void() ad_dsergeant_stand5 =[ $stand5, ad_dsergeant_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_dsergeant_stand6);
	QCPP_CALL(563548, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:190
void ad_dsergeant_stand6 ()
{
	QCPP_ENTERF(15122, 2);
	// void() ad_dsergeant_stand6 =[ $stand6, ad_dsergeant_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_dsergeant_stand7);
	QCPP_CALL(563551, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:191
void ad_dsergeant_stand7 ()
{
	QCPP_ENTERF(15123, 2);
	// void() ad_dsergeant_stand7 =[ $stand7, ad_dsergeant_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_dsergeant_stand8);
	QCPP_CALL(563554, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:192
void ad_dsergeant_stand8 ()
{
	QCPP_ENTERF(15124, 2);
	// void() ad_dsergeant_stand8 =[ $stand8, ad_dsergeant_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_dsergeant_stand9);
	QCPP_CALL(563557, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:193
void ad_dsergeant_stand9 ()
{
	QCPP_ENTERF(15125, 2);
	// void() ad_dsergeant_stand9 =[ $stand9, ad_dsergeant_stand10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_dsergeant_stand10);
	QCPP_CALL(563560, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:194
void ad_dsergeant_stand10 ()
{
	QCPP_ENTERF(15126, 2);
	// void() ad_dsergeant_stand10 =[ $stand10, ad_dsergeant_stand11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_dsergeant_stand11);
	QCPP_CALL(563563, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:195
void ad_dsergeant_stand11 ()
{
	QCPP_ENTERF(15127, 2);
	// void() ad_dsergeant_stand11 =[ $stand11, ad_dsergeant_stand12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_dsergeant_stand12);
	QCPP_CALL(563566, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:196
void ad_dsergeant_stand12 ()
{
	QCPP_ENTERF(15128, 4);
	// void() ad_dsergeant_stand12 =[ $stand12, ad_dsergeant_stand1 ] {
	QCPP_STATE(11.0f, G->ad_dsergeant_stand1);
	// self.ad_idlebusy = ad_FALSE;
	QSETF(G->self, fld::ad_idlebusy, 563569, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		QSETF(G->self, fld::ad_idlebusy, 563574, G->TRUE_);
		// self.lefty = self.lip;
		QSETF(G->self, fld::lefty, 563577, E(G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			QCPP_LOOP(4);
			if (!(E(G->self)->lefty == E(G->self)->lip)) break;
			F(OFS_RETURN) = qbi::rint(qbi::random() * 4.0f);
			QSETF(G->self, fld::lefty, 563586, F(OFS_RETURN));
		}
		// self.lip = self.lefty;
		QSETF(G->self, fld::lip, 563590, E(G->self)->lefty);
		// if (self.lip < 1) self.think = ad_dsergeant_standD1;    // Big Sigh
		if (E(G->self)->lip < 1.0f)
		{
			QSETI(G->self, fld::think, 563595, G->ad_dsergeant_standD1);
			// else if (self.lip < 2) self.think = ad_dsergeant_standC1; // Look at weapon
		}
		else if (E(G->self)->lip < 2.0f)
		{
			QSETI(G->self, fld::think, 563601, G->ad_dsergeant_standC1);
			// else if (self.lip < 3) self.think = ad_dsergeant_standA1; // Shoulder hunch
		}
		else if (E(G->self)->lip < 3.0f)
		{
			QSETI(G->self, fld::think, 563607, G->ad_dsergeant_standA1);
			// else self.think = ad_dsergeant_standB1;           // Look around
		}
		else
		{
			QSETI(G->self, fld::think, 563610, G->ad_dsergeant_standB1);
			// ad_ai_stand();};
		}
	}
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:212
void ad_dsergeant_walk1 ()
{
	QCPP_ENTERF(15129, 2);
	// void() ad_dsergeant_walk1 =[ $walk1,  ad_dsergeant_walk2 ] {ad_monster_idle_sound();
	QCPP_STATE(103.0f, G->ad_dsergeant_walk2);
	qc::ad_monster_idle_sound();
	// self.ad_idlebusy = ad_FALSE; ad_ai_walk(2);};
	QSETF(G->self, fld::ad_idlebusy, 563616, 0.0f);
	qc::ad_ai_walk(2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:214
void ad_dsergeant_walk2 ()
{
	QCPP_ENTERF(15130, 3);
	// void() ad_dsergeant_walk2 =[ $walk2,  ad_dsergeant_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	QCPP_STATE(104.0f, G->ad_dsergeant_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563623, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(563625, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:215
void ad_dsergeant_walk3 ()
{
	QCPP_ENTERF(15131, 3);
	// void() ad_dsergeant_walk3 =[ $walk3,  ad_dsergeant_walk4 ] {ad_ai_walk(5);};
	QCPP_STATE(105.0f, G->ad_dsergeant_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(563629, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:216
void ad_dsergeant_walk4 ()
{
	QCPP_ENTERF(15132, 3);
	// void() ad_dsergeant_walk4 =[ $walk4,  ad_dsergeant_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(106.0f, G->ad_dsergeant_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(563633, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:217
void ad_dsergeant_walk5 ()
{
	QCPP_ENTERF(15133, 3);
	// void() ad_dsergeant_walk5 =[ $walk5,  ad_dsergeant_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(107.0f, G->ad_dsergeant_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(563637, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:218
void ad_dsergeant_walk6 ()
{
	QCPP_ENTERF(15134, 3);
	// void() ad_dsergeant_walk6 =[ $walk6,  ad_dsergeant_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(108.0f, G->ad_dsergeant_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(563641, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:219
void ad_dsergeant_walk7 ()
{
	QCPP_ENTERF(15135, 3);
	// void() ad_dsergeant_walk7 =[ $walk7,  ad_dsergeant_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(109.0f, G->ad_dsergeant_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(563645, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:220
void ad_dsergeant_walk8 ()
{
	QCPP_ENTERF(15136, 3);
	// void() ad_dsergeant_walk8 =[ $walk8,  ad_dsergeant_walk9 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(110.0f, G->ad_dsergeant_walk9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563649, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(563651, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:221
void ad_dsergeant_walk9 ()
{
	QCPP_ENTERF(15137, 3);
	// void() ad_dsergeant_walk9 =[ $walk9,  ad_dsergeant_walk10] {ad_ai_walk(3);};
	QCPP_STATE(111.0f, G->ad_dsergeant_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(563655, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:222
void ad_dsergeant_walk10 ()
{
	QCPP_ENTERF(15138, 3);
	// void() ad_dsergeant_walk10=[ $walk10, ad_dsergeant_walk11] {ad_ai_walk(4);};
	QCPP_STATE(112.0f, G->ad_dsergeant_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(563659, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:223
void ad_dsergeant_walk11 ()
{
	QCPP_ENTERF(15139, 3);
	// void() ad_dsergeant_walk11=[ $walk11, ad_dsergeant_walk12] {ad_ai_walk(3);};
	QCPP_STATE(113.0f, G->ad_dsergeant_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(563663, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:224
void ad_dsergeant_walk12 ()
{
	QCPP_ENTERF(15140, 3);
	// void() ad_dsergeant_walk12=[ $walk12, ad_dsergeant_walk13] {ad_ai_walk(4);};
	QCPP_STATE(114.0f, G->ad_dsergeant_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(563667, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:225
void ad_dsergeant_walk13 ()
{
	QCPP_ENTERF(15141, 3);
	// void() ad_dsergeant_walk13=[ $walk13, ad_dsergeant_walk14] {ad_ai_walk(6);};
	QCPP_STATE(115.0f, G->ad_dsergeant_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(563671, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:226
void ad_dsergeant_walk14 ()
{
	QCPP_ENTERF(15142, 3);
	// void() ad_dsergeant_walk14=[ $walk14, ad_dsergeant_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(116.0f, G->ad_dsergeant_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(563675, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:229
void ad_dsergeant_run1 ()
{
	QCPP_ENTERF(15143, 2);
	// void() ad_dsergeant_run1 =[ $run1, ad_dsergeant_run2 ] {ad_monster_idle_sound();
	QCPP_STATE(117.0f, G->ad_dsergeant_run2);
	qc::ad_monster_idle_sound();
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (20); ad_CheckForCharge(); };
	QSETF(G->self, fld::ad_idlebusy, 563679, 0.0f);
	qc::ad_ai_run(20.0f);
	qc::ad_CheckForCharge();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:231
void ad_dsergeant_run2 ()
{
	QCPP_ENTERF(15144, 3);
	// void() ad_dsergeant_run2 =[ $run2, ad_dsergeant_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(118.0f, G->ad_dsergeant_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563687, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(563689, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:232
void ad_dsergeant_run3 ()
{
	QCPP_ENTERF(15145, 3);
	// void() ad_dsergeant_run3 =[ $run3, ad_dsergeant_run4 ] {ad_ai_run(16);};
	QCPP_STATE(119.0f, G->ad_dsergeant_run4);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(563693, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:233
void ad_dsergeant_run4 ()
{
	QCPP_ENTERF(15146, 3);
	// void() ad_dsergeant_run4 =[ $run4, ad_dsergeant_run5 ] {ad_ai_run(14);};
	QCPP_STATE(120.0f, G->ad_dsergeant_run5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(563697, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:234
void ad_dsergeant_run5 ()
{
	QCPP_ENTERF(15147, 3);
	// void() ad_dsergeant_run5 =[ $run5, ad_dsergeant_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(121.0f, G->ad_dsergeant_run6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563701, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(563703, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:235
void ad_dsergeant_run6 ()
{
	QCPP_ENTERF(15148, 3);
	// void() ad_dsergeant_run6 =[ $run6, ad_dsergeant_run1 ] {ad_ai_run(13);};
	QCPP_STATE(122.0f, G->ad_dsergeant_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(563707, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:239
void ad_CheckForSergeantCharge ()
{
	QCPP_ENTERF(15149, 8);
	float t0;
	int t1;
	// self.ad_attack_timer = time + 0.3;
	QSETF(G->self, fld::ad_attack_timer, 563710, G->time + 0.300000012f);
	// self.height = fabs(self.origin_z - self.enemy.origin_z);
	F(OFS_RETURN) = qbi::fabs(E(G->self)->origin.z - E(E(G->self)->enemy)->origin.z);
	QSETF(G->self, fld::height, 563717, F(OFS_RETURN));
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 563724, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.think = self.ad_th_melee;
		QSETI(G->self, fld::think, 563727, E(G->self)->ad_th_melee);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_visblocked(self.enemy) || self.height > ad_MONAI_CHARGEZAXIS) {
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy)));
	t1 = QI(t0 != 0.0f);
	if (!t1)
	{
		t1 = QI(E(G->self)->height > G->VR_MELEE_JUMP_);
	}
	if (t0 || QF(t1))
	{
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 563739, G->TRUE_);
		// self.think = ad_dsergeant_run1;
		QSETI(G->self, fld::think, 563741, G->ad_dsergeant_run1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:257
void ad_dsergeant_char_b1 ()
{
	QCPP_ENTERF(15150, 3);
	// void() ad_dsergeant_char_b1 =[ $char_b1, ad_dsergeant_char_b2 ] {ad_ai_charge(23);
	QCPP_STATE(217.0f, G->ad_dsergeant_char_b2);
	F(OFS_PARM0) = 23.0f;
	QCPP_CALL(563746, 1, qct::ad_ai_charge);
	// ad_dsergeant_sword_sound();ad_CheckForSergeantCharge();};
	QCPP_CALL(563747, 0, qct::ad_dsergeant_sword_sound);
	QCPP_CALL(563748, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:259
void ad_dsergeant_char_b2 ()
{
	QCPP_ENTERF(15151, 3);
	// void() ad_dsergeant_char_b2 =[ $char_b2, ad_dsergeant_char_b3 ] {ad_ai_charge(17);
	QCPP_STATE(218.0f, G->ad_dsergeant_char_b3);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(563752, 1, qct::ad_ai_charge);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563754, 1, qct::ad_monster_footstep);
	QCPP_CALL(563755, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:261
void ad_dsergeant_char_b3 ()
{
	QCPP_ENTERF(15152, 3);
	// void() ad_dsergeant_char_b3 =[ $char_b3, ad_dsergeant_char_b4 ] {ad_ai_charge(12);
	QCPP_STATE(219.0f, G->ad_dsergeant_char_b4);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(563759, 1, qct::ad_ai_charge);
	// ad_CheckForSergeantCharge();};
	QCPP_CALL(563760, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:263
void ad_dsergeant_char_b4 ()
{
	QCPP_ENTERF(15153, 3);
	// void() ad_dsergeant_char_b4 =[ $char_b4, ad_dsergeant_char_b5 ] {ad_ai_charge(22);
	QCPP_STATE(220.0f, G->ad_dsergeant_char_b5);
	qc::ad_ai_charge(22.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_CheckForSergeantCharge();};
	QSETF(G->self, fld::ad_meleecontact, 563765, G->TRUE_);
	qc::ad_ai_meleesmash(20.0f);
	qc::ad_CheckForSergeantCharge();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:265
void ad_dsergeant_char_b5 ()
{
	QCPP_ENTERF(15154, 3);
	// void() ad_dsergeant_char_b5 =[ $char_b5, ad_dsergeant_char_b6 ] {ad_ai_charge(18);
	QCPP_STATE(221.0f, G->ad_dsergeant_char_b6);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(563773, 1, qct::ad_ai_charge);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563775, 1, qct::ad_monster_footstep);
	QCPP_CALL(563776, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:267
void ad_dsergeant_char_b6 ()
{
	QCPP_ENTERF(15155, 3);
	// void() ad_dsergeant_char_b6 =[ $char_b6, ad_dsergeant_char_b1 ] {ad_ai_charge(8);
	QCPP_STATE(222.0f, G->ad_dsergeant_char_b1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(563780, 1, qct::ad_ai_charge);
	// ad_CheckForSergeantCharge();};
	QCPP_CALL(563781, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:272
void ad_dsergeant_char_a1 ()
{
	QCPP_ENTERF(15156, 3);
	// void() ad_dsergeant_char_a1 =[ $char_a1, ad_dsergeant_char_a2 ] {ad_ai_charge(20);
	QCPP_STATE(205.0f, G->ad_dsergeant_char_a2);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(563785, 1, qct::ad_ai_charge);
	// ad_dsergeant_sword_sound();ad_CheckForSergeantCharge();};
	QCPP_CALL(563786, 0, qct::ad_dsergeant_sword_sound);
	QCPP_CALL(563787, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:274
void ad_dsergeant_char_a2 ()
{
	QCPP_ENTERF(15157, 3);
	// void() ad_dsergeant_char_a2 =[ $char_a2, ad_dsergeant_char_a3 ] {ad_ai_charge(25);
	QCPP_STATE(206.0f, G->ad_dsergeant_char_a3);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(563791, 1, qct::ad_ai_charge);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563793, 1, qct::ad_monster_footstep);
	QCPP_CALL(563794, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:276
void ad_dsergeant_char_a3 ()
{
	QCPP_ENTERF(15158, 3);
	// void() ad_dsergeant_char_a3 =[ $char_a3, ad_dsergeant_char_a4 ] {ad_ai_charge(18);
	QCPP_STATE(207.0f, G->ad_dsergeant_char_a4);
	qc::ad_ai_charge(18.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_CheckForSergeantCharge();};
	QSETF(G->self, fld::ad_meleecontact, 563799, G->TRUE_);
	qc::ad_ai_meleesmash(20.0f);
	qc::ad_CheckForSergeantCharge();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:278
void ad_dsergeant_char_a4 ()
{
	QCPP_ENTERF(15159, 3);
	// void() ad_dsergeant_char_a4 =[ $char_a4, ad_dsergeant_char_a5 ] {ad_ai_charge(16);
	QCPP_STATE(208.0f, G->ad_dsergeant_char_a5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(563807, 1, qct::ad_ai_charge);
	// ad_CheckForSergeantCharge();};
	QCPP_CALL(563808, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:280
void ad_dsergeant_char_a5 ()
{
	QCPP_ENTERF(15160, 3);
	// void() ad_dsergeant_char_a5 =[ $char_a5, ad_dsergeant_char_a6 ] {ad_ai_charge(14);
	QCPP_STATE(209.0f, G->ad_dsergeant_char_a6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(563812, 1, qct::ad_ai_charge);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563814, 1, qct::ad_monster_footstep);
	QCPP_CALL(563815, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:282
void ad_dsergeant_char_a6 ()
{
	QCPP_ENTERF(15161, 3);
	// void() ad_dsergeant_char_a6 =[ $char_a6, ad_dsergeant_char_a7 ] {ad_ai_charge(20);
	QCPP_STATE(210.0f, G->ad_dsergeant_char_a7);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(563819, 1, qct::ad_ai_charge);
	// ad_CheckForSergeantCharge();};
	QCPP_CALL(563820, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:284
void ad_dsergeant_char_a7 ()
{
	QCPP_ENTERF(15162, 3);
	// void() ad_dsergeant_char_a7 =[ $char_a7, ad_dsergeant_char_a8 ] {ad_ai_charge(21);
	QCPP_STATE(211.0f, G->ad_dsergeant_char_a8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(563824, 1, qct::ad_ai_charge);
	// ad_dsergeant_sword_sound();ad_CheckForSergeantCharge();};
	QCPP_CALL(563825, 0, qct::ad_dsergeant_sword_sound);
	QCPP_CALL(563826, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:286
void ad_dsergeant_char_a8 ()
{
	QCPP_ENTERF(15163, 3);
	// void() ad_dsergeant_char_a8 =[ $char_a8, ad_dsergeant_char_a9 ] {ad_ai_charge(13);
	QCPP_STATE(212.0f, G->ad_dsergeant_char_a9);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(563830, 1, qct::ad_ai_charge);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563832, 1, qct::ad_monster_footstep);
	QCPP_CALL(563833, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:288
void ad_dsergeant_char_a9 ()
{
	QCPP_ENTERF(15164, 3);
	// void() ad_dsergeant_char_a9 =[ $char_a9, ad_dsergeant_char_a10] { ad_ai_charge(20);
	QCPP_STATE(213.0f, G->ad_dsergeant_char_a10);
	qc::ad_ai_charge(20.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_CheckForSergeantCharge();};
	QSETF(G->self, fld::ad_meleecontact, 563838, G->TRUE_);
	qc::ad_ai_meleesmash(20.0f);
	qc::ad_CheckForSergeantCharge();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:290
void ad_dsergeant_char_a10 ()
{
	QCPP_ENTERF(15165, 3);
	// void() ad_dsergeant_char_a10=[ $char_a10,ad_dsergeant_char_a11] {ad_ai_charge(20);
	QCPP_STATE(214.0f, G->ad_dsergeant_char_a11);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(563846, 1, qct::ad_ai_charge);
	// ad_CheckForSergeantCharge();};
	QCPP_CALL(563847, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:292
void ad_dsergeant_char_a11 ()
{
	QCPP_ENTERF(15166, 3);
	// void() ad_dsergeant_char_a11=[ $char_a11,ad_dsergeant_char_a12] {ad_ai_charge(18);
	QCPP_STATE(215.0f, G->ad_dsergeant_char_a12);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(563851, 1, qct::ad_ai_charge);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563853, 1, qct::ad_monster_footstep);
	QCPP_CALL(563854, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:294
void ad_dsergeant_char_a12 ()
{
	QCPP_ENTERF(15167, 3);
	// void() ad_dsergeant_char_a12=[ $char_a12,ad_dsergeant_char_b1 ] {ad_ai_charge(16);
	QCPP_STATE(216.0f, G->ad_dsergeant_char_b1);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(563858, 1, qct::ad_ai_charge);
	// ad_CheckForSergeantCharge();};
	QCPP_CALL(563859, 0, qct::ad_CheckForSergeantCharge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:299
void ad_dsergeant_charging ()
{
	QCPP_ENTERF(15168, 1);
	bool t0;
	// if (random() < 0.35) ad_dsergeant_char_a1 (); // Slow left+right swing
	t0 = qbi::random() < 0.349999994f;
	if (t0)
	{
		qc::ad_dsergeant_char_a1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_dsergeant_char_b1 ();         // fast spin around head
	qc::ad_dsergeant_char_b1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:306
void ad_dsergeant_slice1 ()
{
	QCPP_ENTERF(15169, 3);
	// void() ad_dsergeant_slice1 =[ $slice2, ad_dsergeant_slice2 ] {ad_ai_charge(9);};
	QCPP_STATE(124.0f, G->ad_dsergeant_slice2);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(563870, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:307
void ad_dsergeant_slice2 ()
{
	QCPP_ENTERF(15170, 3);
	// void() ad_dsergeant_slice2 =[ $slice4, ad_dsergeant_slice3 ] {ad_ai_charge(6);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(126.0f, G->ad_dsergeant_slice3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(563874, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563876, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:308
void ad_dsergeant_slice3 ()
{
	QCPP_ENTERF(15171, 3);
	// void() ad_dsergeant_slice3 =[ $slice5, ad_dsergeant_slice4 ] {ad_ai_charge(13);};
	QCPP_STATE(127.0f, G->ad_dsergeant_slice4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(563880, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:309
void ad_dsergeant_slice4 ()
{
	QCPP_ENTERF(15172, 3);
	// void() ad_dsergeant_slice4 =[ $slice6, ad_dsergeant_slice5 ] {ad_ai_charge(4);
	QCPP_STATE(128.0f, G->ad_dsergeant_slice5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(563884, 1, qct::ad_ai_charge);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_SIDESWING);};
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(563886, 1, qct::ad_dsergeant_grunt_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:311
void ad_dsergeant_slice5 ()
{
	QCPP_ENTERF(15173, 3);
	// void() ad_dsergeant_slice5 =[ $slice7, ad_dsergeant_slice6 ] {ad_ai_charge(7);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(129.0f, G->ad_dsergeant_slice6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(563890, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563892, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:312
void ad_dsergeant_slice6 ()
{
	QCPP_ENTERF(15174, 3);
	// void() ad_dsergeant_slice6 =[ $slice8, ad_dsergeant_slice7 ] {ad_ai_charge(15);ad_dsergeant_sword_sound();};
	QCPP_STATE(130.0f, G->ad_dsergeant_slice7);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(563896, 1, qct::ad_ai_charge);
	QCPP_CALL(563897, 0, qct::ad_dsergeant_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:313
void ad_dsergeant_slice7 ()
{
	QCPP_ENTERF(15175, 3);
	// void() ad_dsergeant_slice7 =[ $slice9, ad_dsergeant_slice8 ] {ad_ai_charge(8);
	QCPP_STATE(131.0f, G->ad_dsergeant_slice8);
	qc::ad_ai_charge(8.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);};
	QSETF(G->self, fld::ad_meleecontact, 563902, G->TRUE_);
	qc::ad_ai_meleesmash(30.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:315
void ad_dsergeant_slice8 ()
{
	QCPP_ENTERF(15176, 3);
	// void() ad_dsergeant_slice8 =[ $slice10, ad_dsergeant_slice9 ] {ad_ai_charge(2);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(132.0f, G->ad_dsergeant_slice9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(563909, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563911, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:316
void ad_dsergeant_slice9 ()
{
	QCPP_ENTERF(15177, 3);
	// void() ad_dsergeant_slice9 =[ $slice11, ad_dsergeant_slice10 ] {ad_ai_charge(0);};
	QCPP_STATE(133.0f, G->ad_dsergeant_slice10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(563915, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:317
void ad_dsergeant_slice10 ()
{
	QCPP_ENTERF(15178, 3);
	// void() ad_dsergeant_slice10 =[ $slice13, ad_dsergeant_slice11 ] {ad_ai_charge(0);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(135.0f, G->ad_dsergeant_slice11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(563919, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563921, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:318
void ad_dsergeant_slice11 ()
{
	QCPP_ENTERF(15179, 3);
	// void() ad_dsergeant_slice11 =[ $slice14, ad_dsergeant_run1 ] {ad_ai_charge(3);};
	QCPP_STATE(136.0f, G->ad_dsergeant_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(563925, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:322
void ad_dsergeant_smash1 ()
{
	QCPP_ENTERF(15180, 3);
	// void() ad_dsergeant_smash1 =[ $smash2, ad_dsergeant_smash3 ] {ad_ai_charge(1);};
	QCPP_STATE(139.0f, G->ad_dsergeant_smash3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(563929, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:323
void ad_dsergeant_smash3 ()
{
	QCPP_ENTERF(15181, 3);
	// void() ad_dsergeant_smash3 =[ $smash3, ad_dsergeant_smash4 ] {ad_ai_charge(13);};
	QCPP_STATE(140.0f, G->ad_dsergeant_smash4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(563933, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:324
void ad_dsergeant_smash4 ()
{
	QCPP_ENTERF(15182, 3);
	// void() ad_dsergeant_smash4 =[ $smash4, ad_dsergeant_smash5 ] {ad_ai_charge(9);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(141.0f, G->ad_dsergeant_smash5);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(563937, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563939, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:325
void ad_dsergeant_smash5 ()
{
	QCPP_ENTERF(15183, 3);
	// void() ad_dsergeant_smash5 =[ $smash5, ad_dsergeant_smash6 ] {ad_ai_charge(11);
	QCPP_STATE(142.0f, G->ad_dsergeant_smash6);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(563943, 1, qct::ad_ai_charge);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_OVERSMASH);};
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	QCPP_CALL(563945, 1, qct::ad_dsergeant_grunt_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:327
void ad_dsergeant_smash6 ()
{
	QCPP_ENTERF(15184, 3);
	// void() ad_dsergeant_smash6 =[ $smash6, ad_dsergeant_smash7 ] {ad_ai_charge(10);ad_dsergeant_sword_sound();};
	QCPP_STATE(143.0f, G->ad_dsergeant_smash7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(563949, 1, qct::ad_ai_charge);
	QCPP_CALL(563950, 0, qct::ad_dsergeant_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:328
void ad_dsergeant_smash7 ()
{
	QCPP_ENTERF(15185, 3);
	// void() ad_dsergeant_smash7 =[ $smash7, ad_dsergeant_smash8 ] {ad_ai_charge(7);};
	QCPP_STATE(144.0f, G->ad_dsergeant_smash8);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(563954, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:329
void ad_dsergeant_smash8 ()
{
	QCPP_ENTERF(15186, 3);
	// void() ad_dsergeant_smash8 =[ $smash8, ad_dsergeant_smash9 ] {ad_ai_charge(12);
	QCPP_STATE(145.0f, G->ad_dsergeant_smash9);
	qc::ad_ai_charge(12.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);ad_monster_footstep(ad_FALSE);};
	QSETF(G->self, fld::ad_meleecontact, 563959, G->TRUE_);
	qc::ad_ai_meleesmash(30.0f);
	qc::ad_monster_footstep(G->cVR_OffHand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:331
void ad_dsergeant_smash9 ()
{
	QCPP_ENTERF(15187, 3);
	// void() ad_dsergeant_smash9 =[ $smash9, ad_dsergeant_smash10 ] {ad_ai_charge(2);};
	QCPP_STATE(146.0f, G->ad_dsergeant_smash10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(563968, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:332
void ad_dsergeant_smash10 ()
{
	QCPP_ENTERF(15188, 3);
	// void() ad_dsergeant_smash10 =[ $smash10, ad_dsergeant_smash11 ] {ad_ai_charge(3);};
	QCPP_STATE(147.0f, G->ad_dsergeant_smash11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(563972, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:333
void ad_dsergeant_smash11 ()
{
	QCPP_ENTERF(15189, 3);
	// void() ad_dsergeant_smash11 =[ $smash11, ad_dsergeant_smash12 ] {ad_ai_charge(0);};
	QCPP_STATE(148.0f, G->ad_dsergeant_smash12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(563976, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:334
void ad_dsergeant_smash12 ()
{
	QCPP_ENTERF(15190, 3);
	// void() ad_dsergeant_smash12 =[ $smash12, ad_dsergeant_smash13 ] {ad_ai_charge(0);};
	QCPP_STATE(149.0f, G->ad_dsergeant_smash13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(563980, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:335
void ad_dsergeant_smash13 ()
{
	QCPP_ENTERF(15191, 3);
	// void() ad_dsergeant_smash13 =[ $smash13, ad_dsergeant_smash14 ] {ad_ai_charge(0);};
	QCPP_STATE(150.0f, G->ad_dsergeant_smash14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(563984, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:336
void ad_dsergeant_smash14 ()
{
	QCPP_ENTERF(15192, 3);
	// void() ad_dsergeant_smash14 =[ $smash14, ad_dsergeant_run1 ] {ad_ai_charge(0);};
	QCPP_STATE(151.0f, G->ad_dsergeant_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(563988, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:340
void ad_dsergeant_watk1 ()
{
	QCPP_ENTERF(15193, 3);
	// void() ad_dsergeant_watk1 =[ $w_attack1, ad_dsergeant_watk2 ] {ad_ai_charge(2);};
	QCPP_STATE(153.0f, G->ad_dsergeant_watk2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(563992, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:341
void ad_dsergeant_watk2 ()
{
	QCPP_ENTERF(15194, 3);
	// void() ad_dsergeant_watk2 =[ $w_attack2, ad_dsergeant_watk3 ] {ad_ai_charge(0);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(154.0f, G->ad_dsergeant_watk3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(563996, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(563998, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:342
void ad_dsergeant_watk3 ()
{
	QCPP_ENTERF(15195, 3);
	// void() ad_dsergeant_watk3 =[ $w_attack3, ad_dsergeant_watk4 ] {ad_ai_charge(0);};
	QCPP_STATE(155.0f, G->ad_dsergeant_watk4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(564002, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:343
void ad_dsergeant_watk4 ()
{
	QCPP_ENTERF(15196, 3);
	// void() ad_dsergeant_watk4 =[ $w_attack4, ad_dsergeant_watk5 ] {ad_ai_charge(0);ad_dsergeant_sword_sound();};
	QCPP_STATE(156.0f, G->ad_dsergeant_watk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(564006, 1, qct::ad_ai_charge);
	QCPP_CALL(564007, 0, qct::ad_dsergeant_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:344
void ad_dsergeant_watk5 ()
{
	QCPP_ENTERF(15197, 3);
	// void() ad_dsergeant_watk5 =[ $w_attack5, ad_dsergeant_watk6 ] {ad_ai_charge(0);
	QCPP_STATE(157.0f, G->ad_dsergeant_watk6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(564011, 1, qct::ad_ai_charge);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_RUNSWING);};
	F(OFS_PARM0) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_CALL(564013, 1, qct::ad_dsergeant_grunt_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:346
void ad_dsergeant_watk6 ()
{
	QCPP_ENTERF(15198, 3);
	// void() ad_dsergeant_watk6 =[ $w_attack6, ad_dsergeant_watk7 ] {ad_ai_charge(0);};
	QCPP_STATE(158.0f, G->ad_dsergeant_watk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(564017, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:347
void ad_dsergeant_watk7 ()
{
	QCPP_ENTERF(15199, 3);
	// void() ad_dsergeant_watk7 =[ $w_attack7, ad_dsergeant_watk8 ] {ad_ai_charge(1);
	QCPP_STATE(159.0f, G->ad_dsergeant_watk8);
	qc::ad_ai_charge(1.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_monster_footstep(ad_FALSE);};
	QSETF(G->self, fld::ad_meleecontact, 564022, G->TRUE_);
	qc::ad_ai_meleesmash(20.0f);
	qc::ad_monster_footstep(G->cVR_OffHand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:349
void ad_dsergeant_watk8 ()
{
	QCPP_ENTERF(15200, 3);
	// void() ad_dsergeant_watk8 =[ $w_attack8, ad_dsergeant_watk9 ] {ad_ai_charge(4);};
	QCPP_STATE(160.0f, G->ad_dsergeant_watk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(564031, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:350
void ad_dsergeant_watk9 ()
{
	QCPP_ENTERF(15201, 3);
	// void() ad_dsergeant_watk9 =[ $w_attack9, ad_dsergeant_watk10] {ad_ai_charge(5);};
	QCPP_STATE(161.0f, G->ad_dsergeant_watk10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(564035, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:351
void ad_dsergeant_watk10 ()
{
	QCPP_ENTERF(15202, 3);
	// void() ad_dsergeant_watk10=[ $w_attack10,ad_dsergeant_watk11] {ad_ai_charge(3);};
	QCPP_STATE(162.0f, G->ad_dsergeant_watk11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(564039, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:352
void ad_dsergeant_watk11 ()
{
	QCPP_ENTERF(15203, 3);
	// void() ad_dsergeant_watk11=[ $w_attack11,ad_dsergeant_watk12] {ad_ai_charge(2);};
	QCPP_STATE(163.0f, G->ad_dsergeant_watk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(564043, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:353
void ad_dsergeant_watk12 ()
{
	QCPP_ENTERF(15204, 3);
	// void() ad_dsergeant_watk12=[ $w_attack12,ad_dsergeant_watk13] {ad_ai_charge(2);};
	QCPP_STATE(164.0f, G->ad_dsergeant_watk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(564047, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:354
void ad_dsergeant_watk13 ()
{
	QCPP_ENTERF(15205, 3);
	// void() ad_dsergeant_watk13=[ $w_attack13,ad_dsergeant_watk14] {ad_ai_charge(0);};
	QCPP_STATE(165.0f, G->ad_dsergeant_watk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(564051, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:355
void ad_dsergeant_watk14 ()
{
	QCPP_ENTERF(15206, 3);
	// void() ad_dsergeant_watk14=[ $w_attack14,ad_dsergeant_watk15] {ad_ai_charge(0);
	QCPP_STATE(166.0f, G->ad_dsergeant_watk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(564055, 1, qct::ad_ai_charge);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_RUNSWING);};
	F(OFS_PARM0) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_CALL(564057, 1, qct::ad_dsergeant_grunt_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:357
void ad_dsergeant_watk15 ()
{
	QCPP_ENTERF(15207, 3);
	// void() ad_dsergeant_watk15=[ $w_attack15,ad_dsergeant_watk16] {ad_ai_charge(0);ad_dsergeant_sword_sound();};
	QCPP_STATE(167.0f, G->ad_dsergeant_watk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(564061, 1, qct::ad_ai_charge);
	QCPP_CALL(564062, 0, qct::ad_dsergeant_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:358
void ad_dsergeant_watk16 ()
{
	QCPP_ENTERF(15208, 3);
	// void() ad_dsergeant_watk16=[ $w_attack16,ad_dsergeant_watk17] {ad_ai_charge(1);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(168.0f, G->ad_dsergeant_watk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(564066, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(564068, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:359
void ad_dsergeant_watk17 ()
{
	QCPP_ENTERF(15209, 3);
	// void() ad_dsergeant_watk17=[ $w_attack17,ad_dsergeant_watk18] {ad_ai_charge(1);
	QCPP_STATE(169.0f, G->ad_dsergeant_watk18);
	qc::ad_ai_charge(1.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);};
	QSETF(G->self, fld::ad_meleecontact, 564073, G->TRUE_);
	qc::ad_ai_meleesmash(20.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:361
void ad_dsergeant_watk18 ()
{
	QCPP_ENTERF(15210, 3);
	// void() ad_dsergeant_watk18=[ $w_attack18,ad_dsergeant_watk19] {ad_ai_charge(3);};
	QCPP_STATE(170.0f, G->ad_dsergeant_watk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(564080, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:362
void ad_dsergeant_watk19 ()
{
	QCPP_ENTERF(15211, 3);
	// void() ad_dsergeant_watk19=[ $w_attack19,ad_dsergeant_watk20] {ad_ai_charge(4);};
	QCPP_STATE(171.0f, G->ad_dsergeant_watk20);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(564084, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:363
void ad_dsergeant_watk20 ()
{
	QCPP_ENTERF(15212, 3);
	// void() ad_dsergeant_watk20=[ $w_attack20,ad_dsergeant_watk21] {ad_ai_charge(6);};
	QCPP_STATE(172.0f, G->ad_dsergeant_watk21);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(564088, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:364
void ad_dsergeant_watk21 ()
{
	QCPP_ENTERF(15213, 3);
	// void() ad_dsergeant_watk21=[ $w_attack21,ad_dsergeant_watk22] {ad_ai_charge(7);};
	QCPP_STATE(173.0f, G->ad_dsergeant_watk22);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(564092, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:365
void ad_dsergeant_watk22 ()
{
	QCPP_ENTERF(15214, 3);
	// void() ad_dsergeant_watk22=[ $w_attack22,ad_dsergeant_run1 ] {ad_ai_charge(3);};
	QCPP_STATE(174.0f, G->ad_dsergeant_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(564096, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:369
void ad_dsergeant_melee ()
{
	QCPP_ENTERF(15215, 1);
	// self.ad_meleeattack = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::ad_meleeattack, 564099, F(OFS_RETURN));
	// if (self.ad_meleeattack < 0.4) ad_dsergeant_slice1 ();
	if (E(G->self)->ad_meleeattack < 0.400000006f)
	{
		qc::ad_dsergeant_slice1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_meleeattack < 0.9) ad_dsergeant_smash1 ();
	if (E(G->self)->ad_meleeattack < 0.899999976f)
	{
		qc::ad_dsergeant_smash1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_dsergeant_watk1 ();
	qc::ad_dsergeant_watk1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:380
void ad_SergMissile ()
{
	QCPP_ENTERF(15216, 2);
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 564122, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "dknight/dserg_magic.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69010, "dknight/dserg_magic.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_SERGMISSILE + (ad_skill * ad_SPEED_SERGSKILL);
	QSETF(G->self, fld::ad_attack_speed, 564132, G->ad_PARTICLE_STYLE_SRING + (G->ad_skill * G->VR_MELEE_JUMP_));
	// ad_Launch_HomingMissile (self.ad_attack_offset, '0 0 10', ad_CT_PROJ_SERG, self.ad_attack_speed);
	qc::ad_Launch_HomingMissile(E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 10.0f), G->ad_CT_PROJ_SERG, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:396
void ad_dsergeant_magicc1 ()
{
	QCPP_ENTERF(15217, 2);
	float t0;
	// void() ad_dsergeant_magicc1 =[ $magicc2, ad_dsergeant_magicc2 ] {ad_ai_face();
	QCPP_STATE(176.0f, G->ad_dsergeant_magicc2);
	qc::ad_ai_face();
	// ad_SUB_AttackFinished (2 + random()*2);
	t0 = qbi::random() * 2.0f;
	qc::ad_SUB_AttackFinished(2.0f + t0);
	// self.ad_pain_finished = time + 1;
	QSETF(G->self, fld::ad_pain_finished, 564147, G->time + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:400
void ad_dsergeant_magicc2 ()
{
	QCPP_ENTERF(15218, 2);
	// void() ad_dsergeant_magicc2 =[ $magicc3, ad_dsergeant_magicc3 ] {ad_ai_face();};
	QCPP_STATE(177.0f, G->ad_dsergeant_magicc3);
	QCPP_CALL(564151, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:401
void ad_dsergeant_magicc3 ()
{
	QCPP_ENTERF(15219, 2);
	// void() ad_dsergeant_magicc3 =[ $magicc4, ad_dsergeant_magicc4 ] {ad_ai_face();};
	QCPP_STATE(178.0f, G->ad_dsergeant_magicc4);
	QCPP_CALL(564154, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:402
void ad_dsergeant_magicc4 ()
{
	QCPP_ENTERF(15220, 2);
	// void() ad_dsergeant_magicc4 =[ $magicc5, ad_dsergeant_magicc5 ] {ad_ai_face();};
	QCPP_STATE(179.0f, G->ad_dsergeant_magicc5);
	QCPP_CALL(564157, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:403
void ad_dsergeant_magicc5 ()
{
	QCPP_ENTERF(15221, 2);
	// void() ad_dsergeant_magicc5 =[ $magicc6, ad_dsergeant_magicc6 ] {ad_ai_face();};
	QCPP_STATE(180.0f, G->ad_dsergeant_magicc6);
	QCPP_CALL(564160, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:404
void ad_dsergeant_magicc6 ()
{
	QCPP_ENTERF(15222, 2);
	// void() ad_dsergeant_magicc6 =[ $magicc7, ad_dsergeant_magicc7 ] {ad_ai_face();};
	QCPP_STATE(181.0f, G->ad_dsergeant_magicc7);
	QCPP_CALL(564163, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:405
void ad_dsergeant_magicc7 ()
{
	QCPP_ENTERF(15223, 2);
	// void() ad_dsergeant_magicc7 =[ $magicc8, ad_dsergeant_magicc8 ] {ad_ai_face();};
	QCPP_STATE(182.0f, G->ad_dsergeant_magicc8);
	QCPP_CALL(564166, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:406
void ad_dsergeant_magicc8 ()
{
	QCPP_ENTERF(15224, 2);
	// void() ad_dsergeant_magicc8 =[ $magicc9, ad_dsergeant_magicc9 ] {ad_SergMissile();};
	QCPP_STATE(183.0f, G->ad_dsergeant_magicc9);
	QCPP_CALL(564169, 0, qct::ad_SergMissile);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:407
void ad_dsergeant_magicc9 ()
{
	QCPP_ENTERF(15225, 2);
	// void() ad_dsergeant_magicc9 =[ $magicc11, ad_dsergeant_magicc10] {ad_ai_face();};
	QCPP_STATE(185.0f, G->ad_dsergeant_magicc10);
	QCPP_CALL(564172, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:408
void ad_dsergeant_magicc10 ()
{
	QCPP_ENTERF(15226, 2);
	// void() ad_dsergeant_magicc10 =[ $magicc12, ad_dsergeant_magicc11] {ad_ai_face();};
	QCPP_STATE(186.0f, G->ad_dsergeant_magicc11);
	QCPP_CALL(564175, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:409
void ad_dsergeant_magicc11 ()
{
	QCPP_ENTERF(15227, 2);
	// void() ad_dsergeant_magicc11 =[ $magicc13, ad_dsergeant_run1] {ad_ai_face();};
	QCPP_STATE(187.0f, G->ad_dsergeant_run1);
	QCPP_CALL(564178, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:413
void ad_dsergeant_painA1 ()
{
	QCPP_ENTERF(15228, 2);
	// void() ad_dsergeant_painA1 =[ $painA1,  ad_dsergeant_painA2 ] {};
	QCPP_STATE(189.0f, G->ad_dsergeant_painA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:414
void ad_dsergeant_painA2 ()
{
	QCPP_ENTERF(15229, 2);
	// void() ad_dsergeant_painA2 =[ $painA2,  ad_dsergeant_painA3 ] {};
	QCPP_STATE(190.0f, G->ad_dsergeant_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:415
void ad_dsergeant_painA3 ()
{
	QCPP_ENTERF(15230, 2);
	// void() ad_dsergeant_painA3 =[ $painA3,  ad_dsergeant_painA4 ] {};
	QCPP_STATE(191.0f, G->ad_dsergeant_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:416
void ad_dsergeant_painA4 ()
{
	QCPP_ENTERF(15231, 2);
	// void() ad_dsergeant_painA4 =[ $painA4,  ad_dsergeant_painA5 ] {};
	QCPP_STATE(192.0f, G->ad_dsergeant_painA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:417
void ad_dsergeant_painA5 ()
{
	QCPP_ENTERF(15232, 2);
	// void() ad_dsergeant_painA5 =[ $painA5,  ad_dsergeant_run1 ] {};
	QCPP_STATE(193.0f, G->ad_dsergeant_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:420
void ad_dsergeant_painD1 ()
{
	QCPP_ENTERF(15233, 2);
	// void() ad_dsergeant_painD1 =[ $painD1,  ad_dsergeant_painD2 ] {};
	QCPP_STATE(194.0f, G->ad_dsergeant_painD2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:421
void ad_dsergeant_painD2 ()
{
	QCPP_ENTERF(15234, 2);
	// void() ad_dsergeant_painD2 =[ $painD2,  ad_dsergeant_painD3 ] {};
	QCPP_STATE(195.0f, G->ad_dsergeant_painD3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:422
void ad_dsergeant_painD3 ()
{
	QCPP_ENTERF(15235, 2);
	// void() ad_dsergeant_painD3 =[ $painD3,  ad_dsergeant_painD4 ] {};
	QCPP_STATE(196.0f, G->ad_dsergeant_painD4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:423
void ad_dsergeant_painD4 ()
{
	QCPP_ENTERF(15236, 3);
	// void() ad_dsergeant_painD4 =[ $painD4,  ad_dsergeant_painD5 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(197.0f, G->ad_dsergeant_painD5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(564198, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:424
void ad_dsergeant_painD5 ()
{
	QCPP_ENTERF(15237, 2);
	// void() ad_dsergeant_painD5 =[ $painD5,  ad_dsergeant_painD6 ] {};
	QCPP_STATE(198.0f, G->ad_dsergeant_painD6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:425
void ad_dsergeant_painD6 ()
{
	QCPP_ENTERF(15238, 2);
	// void() ad_dsergeant_painD6 =[ $painD6,  ad_dsergeant_painD7 ] {};
	QCPP_STATE(199.0f, G->ad_dsergeant_painD7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:426
void ad_dsergeant_painD7 ()
{
	QCPP_ENTERF(15239, 2);
	// void() ad_dsergeant_painD7 =[ $painD7,  ad_dsergeant_painD8 ] {};
	QCPP_STATE(200.0f, G->ad_dsergeant_painD8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:427
void ad_dsergeant_painD8 ()
{
	QCPP_ENTERF(15240, 3);
	// void() ad_dsergeant_painD8 =[ $painD8,  ad_dsergeant_painD9 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(201.0f, G->ad_dsergeant_painD9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(564208, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:428
void ad_dsergeant_painD9 ()
{
	QCPP_ENTERF(15241, 2);
	// void() ad_dsergeant_painD9 =[ $painD9,  ad_dsergeant_painD10 ] {};
	QCPP_STATE(202.0f, G->ad_dsergeant_painD10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:429
void ad_dsergeant_painD10 ()
{
	QCPP_ENTERF(15242, 2);
	// void() ad_dsergeant_painD10 =[ $painD10,  ad_dsergeant_painD11 ] {};
	QCPP_STATE(203.0f, G->ad_dsergeant_painD11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:430
void ad_dsergeant_painD11 ()
{
	QCPP_ENTERF(15243, 2);
	// void() ad_dsergeant_painD11 =[ $painD11,  ad_dsergeant_run1 ] {};
	QCPP_STATE(204.0f, G->ad_dsergeant_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:433
void ad_dsergeant_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(15244, 3);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			// if (random() < 0.85) ad_dsergeant_painA1 (); // classic, body recoil
			t0 = qbi::random() < 0.850000024f;
			if (QI(t0))
			{
				qc::ad_dsergeant_painA1();
				// else {
				goto s564250;
			}
			// ad_dsergeant_painD1 ();     // Cool stumble
			qc::ad_dsergeant_painD1();
			// self.ad_pain_finished = time + 2;   // long animation
			QSETF(G->self, fld::ad_pain_finished, 564238, G->time + 2.0f);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.1;
			QSETF(G->self, fld::ad_pain_finished, 564245, G->time + 1.10000002f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 564247, 0.0f);
			// ad_dsergeant_painD1 ();
			qc::ad_dsergeant_painD1();
		}
		// };
	}
s564250:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:459
void ad_dsergeant_die1 ()
{
	QCPP_ENTERF(15245, 3);
	// void() ad_dsergeant_die1 =[ $death1, ad_dsergeant_die2 ] {ad_ai_forward(10);};
	QCPP_STATE(223.0f, G->ad_dsergeant_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(564253, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:460
void ad_dsergeant_die2 ()
{
	QCPP_ENTERF(15246, 2);
	// void() ad_dsergeant_die2 =[ $death2, ad_dsergeant_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	QCPP_STATE(224.0f, G->ad_dsergeant_die3);
	QCPP_CALL(564256, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(564258, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:461
void ad_dsergeant_die3 ()
{
	QCPP_ENTERF(15247, 2);
	// void() ad_dsergeant_die3 =[ $death3, ad_dsergeant_die4 ] {ad_monster_check_gib();
	QCPP_STATE(225.0f, G->ad_dsergeant_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	QSETF(G->self, fld::solid, 564262, 0.0f);
	qc::ad_ai_forward(7.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:463
void ad_dsergeant_die4 ()
{
	QCPP_ENTERF(15248, 2);
	// void() ad_dsergeant_die4 =[ $death4, ad_dsergeant_die5 ] {};
	QCPP_STATE(226.0f, G->ad_dsergeant_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:464
void ad_dsergeant_die5 ()
{
	QCPP_ENTERF(15249, 2);
	// void() ad_dsergeant_die5 =[ $death5, ad_dsergeant_die6 ] {};
	QCPP_STATE(227.0f, G->ad_dsergeant_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:465
void ad_dsergeant_die6 ()
{
	QCPP_ENTERF(15250, 7);
	// void() ad_dsergeant_die6 =[ $death6, ad_dsergeant_die7 ] {
	QCPP_STATE(228.0f, G->ad_dsergeant_die7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_CHAIN, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_CHAIN;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(564277, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:467
void ad_dsergeant_die7 ()
{
	QCPP_ENTERF(15251, 2);
	// void() ad_dsergeant_die7 =[ $death7, ad_dsergeant_die8 ] {};
	QCPP_STATE(229.0f, G->ad_dsergeant_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:468
void ad_dsergeant_die8 ()
{
	QCPP_ENTERF(15252, 3);
	// void() ad_dsergeant_die8 =[ $death8, ad_dsergeant_die9 ] {ad_ai_forward(10);};
	QCPP_STATE(230.0f, G->ad_dsergeant_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(564283, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:469
void ad_dsergeant_die9 ()
{
	QCPP_ENTERF(15253, 3);
	// void() ad_dsergeant_die9 =[ $death9, ad_dsergeant_die10 ] {ad_ai_forward(11);};
	QCPP_STATE(231.0f, G->ad_dsergeant_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(564287, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:470
void ad_dsergeant_die10 ()
{
	QCPP_ENTERF(15254, 2);
	// void() ad_dsergeant_die10 =[ $death10, ad_dsergeant_die11 ] {};
	QCPP_STATE(232.0f, G->ad_dsergeant_die11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:471
void ad_dsergeant_die11 ()
{
	QCPP_ENTERF(15255, 2);
	// void() ad_dsergeant_die11 =[ $death11, ad_dsergeant_die12 ] {ad_monster_death_postcheck();};
	QCPP_STATE(233.0f, G->ad_dsergeant_die12);
	QCPP_CALL(564292, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:472
void ad_dsergeant_die12 ()
{
	QCPP_ENTERF(15256, 2);
	// void() ad_dsergeant_die12 =[ $death12, ad_dsergeant_die12 ] {ad_monster_deadbody_check();};
	QCPP_STATE(234.0f, G->ad_dsergeant_die12);
	QCPP_CALL(564295, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:474
void ad_dsergeant_dieb1 ()
{
	QCPP_ENTERF(15257, 2);
	// void() ad_dsergeant_dieb1 =[ $deathb1, ad_dsergeant_dieb2 ] {};
	QCPP_STATE(235.0f, G->ad_dsergeant_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:475
void ad_dsergeant_dieb2 ()
{
	QCPP_ENTERF(15258, 2);
	// void() ad_dsergeant_dieb2 =[ $deathb2, ad_dsergeant_dieb3 ] {ad_monster_check_gib();};
	QCPP_STATE(236.0f, G->ad_dsergeant_dieb3);
	QCPP_CALL(564300, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:476
void ad_dsergeant_dieb3 ()
{
	QCPP_ENTERF(15259, 2);
	// void() ad_dsergeant_dieb3 =[ $deathb3, ad_dsergeant_dieb4 ] {ad_monster_check_gib();
	QCPP_STATE(237.0f, G->ad_dsergeant_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 564304, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:478
void ad_dsergeant_dieb4 ()
{
	QCPP_ENTERF(15260, 2);
	// void() ad_dsergeant_dieb4 =[ $deathb4, ad_dsergeant_dieb5 ] {};
	QCPP_STATE(238.0f, G->ad_dsergeant_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:479
void ad_dsergeant_dieb5 ()
{
	QCPP_ENTERF(15261, 2);
	// void() ad_dsergeant_dieb5 =[ $deathb5, ad_dsergeant_dieb6 ] {};
	QCPP_STATE(239.0f, G->ad_dsergeant_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:480
void ad_dsergeant_dieb6 ()
{
	QCPP_ENTERF(15262, 2);
	// void() ad_dsergeant_dieb6 =[ $deathb6, ad_dsergeant_dieb7 ] {};
	QCPP_STATE(240.0f, G->ad_dsergeant_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:481
void ad_dsergeant_dieb7 ()
{
	QCPP_ENTERF(15263, 2);
	// void() ad_dsergeant_dieb7 =[ $deathb7, ad_dsergeant_dieb8 ] {};
	QCPP_STATE(241.0f, G->ad_dsergeant_dieb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:482
void ad_dsergeant_dieb8 ()
{
	QCPP_ENTERF(15264, 2);
	// void() ad_dsergeant_dieb8 =[ $deathb8, ad_dsergeant_dieb9 ] {};
	QCPP_STATE(242.0f, G->ad_dsergeant_dieb9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:483
void ad_dsergeant_dieb9 ()
{
	QCPP_ENTERF(15265, 7);
	// void() ad_dsergeant_dieb9 =[ $deathb9, ad_dsergeant_dieb10 ] {
	QCPP_STATE(243.0f, G->ad_dsergeant_dieb10);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_CHAIN, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_CHAIN;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(564323, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:485
void ad_dsergeant_dieb10 ()
{
	QCPP_ENTERF(15266, 2);
	// void() ad_dsergeant_dieb10 =[ $deathb10, ad_dsergeant_dieb11 ] {};
	QCPP_STATE(244.0f, G->ad_dsergeant_dieb11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:486
void ad_dsergeant_dieb11 ()
{
	QCPP_ENTERF(15267, 2);
	// void() ad_dsergeant_dieb11 =[ $deathb11, ad_dsergeant_dieb12 ] {};
	QCPP_STATE(245.0f, G->ad_dsergeant_dieb12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:487
void ad_dsergeant_dieb12 ()
{
	QCPP_ENTERF(15268, 2);
	// void() ad_dsergeant_dieb12 =[ $deathb12, ad_dsergeant_dieb13 ] {};
	QCPP_STATE(246.0f, G->ad_dsergeant_dieb13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:488
void ad_dsergeant_dieb13 ()
{
	QCPP_ENTERF(15269, 2);
	// void() ad_dsergeant_dieb13 =[ $deathb13, ad_dsergeant_dieb14 ] {};
	QCPP_STATE(247.0f, G->ad_dsergeant_dieb14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:489
void ad_dsergeant_dieb14 ()
{
	QCPP_ENTERF(15270, 2);
	// void() ad_dsergeant_dieb14 =[ $deathb14, ad_dsergeant_dieb15 ] {};
	QCPP_STATE(248.0f, G->ad_dsergeant_dieb15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:490
void ad_dsergeant_dieb15 ()
{
	QCPP_ENTERF(15271, 2);
	// void() ad_dsergeant_dieb15 =[ $deathb15, ad_dsergeant_dieb16 ] {};
	QCPP_STATE(249.0f, G->ad_dsergeant_dieb16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:491
void ad_dsergeant_dieb16 ()
{
	QCPP_ENTERF(15272, 2);
	// void() ad_dsergeant_dieb16 =[ $deathb16, ad_dsergeant_dieb17 ] {};
	QCPP_STATE(250.0f, G->ad_dsergeant_dieb17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:492
void ad_dsergeant_dieb17 ()
{
	QCPP_ENTERF(15273, 2);
	// void() ad_dsergeant_dieb17 =[ $deathb17, ad_dsergeant_dieb18 ] {};
	QCPP_STATE(251.0f, G->ad_dsergeant_dieb18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:493
void ad_dsergeant_dieb18 ()
{
	QCPP_ENTERF(15274, 2);
	// void() ad_dsergeant_dieb18 =[ $deathb18, ad_dsergeant_dieb19 ] {};
	QCPP_STATE(252.0f, G->ad_dsergeant_dieb19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:494
void ad_dsergeant_dieb19 ()
{
	QCPP_ENTERF(15275, 2);
	// void() ad_dsergeant_dieb19 =[ $deathb19, ad_dsergeant_dieb20 ] {ad_monster_death_postcheck();};
	QCPP_STATE(253.0f, G->ad_dsergeant_dieb20);
	QCPP_CALL(564344, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:495
void ad_dsergeant_dieb20 ()
{
	QCPP_ENTERF(15276, 2);
	// void() ad_dsergeant_dieb20 =[ $deathb20, ad_dsergeant_dieb20 ] {ad_monster_deadbody_check();};
	QCPP_STATE(254.0f, G->ad_dsergeant_dieb20);
	QCPP_CALL(564347, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:498
void ad_dsergeant_die ()
{
	QCPP_ENTERF(15277, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "hknight/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55562, "hknight/death1.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dsergeant_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_dsergeant_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_dsergeant_dieb1 ();
		qc::ad_dsergeant_dieb1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:512
void ad_dsergeant_sword_sound ()
{
	QCPP_ENTERF(15278, 3);
	// self.ad_meleecontact = ad_TRUE;
	QSETF(G->self, fld::ad_meleecontact, 564365, G->TRUE_);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 564368, F(OFS_RETURN));
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lip < 0.25f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(68693, "weapons/sword1a.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lip < 0.5f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(68716, "weapons/sword2a.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lip < 0.75f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(68694, "weapons/sword1b.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68717, "weapons/sword2b.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:523
void ad_dsergeant_grunt_sound (float ad_soundtype)
{
	QCPP_ENTERF(15279, 2);
	float t0;
	// if (ad_soundtype == ad_DSERG_SOUND_SIDESWING)
	if (ad_soundtype == G->TRUE_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt2.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(68934, "dknight/dfury_grunt2.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_soundtype == ad_DSERG_SOUND_OVERSMASH)
	if (ad_soundtype == G->VR_ATT_DAGGER_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_leap.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(68932, "dknight/dfury_leap.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_weaponswitch = 0.6 + random()*0.4;
	t0 = qbi::random() * 0.400000006f;
	QSETF(G->self, fld::ad_weaponswitch, 564428, 0.600000024f + t0);
	// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt3.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::sound(G->self, G->TRUE_, QSTR(68930, "dknight/dfury_grunt3.wav"), E(G->self)->ad_weaponswitch, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt4.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68931, "dknight/dfury_grunt4.wav"), E(G->self)->ad_weaponswitch, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dsergeant.qc:539
void ad_monster_dsergeant ()
{
	QCPP_ENTERF(15280, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_dsergeant.mdl";   // Blue badass!
	QSETI(G->self, fld::mdl, 564451, QSTR(69011, "progs/mon_dsergeant.mdl"));
	// self.ad_headmdl = "progs/h_dknight.mdl";
	QSETI(G->self, fld::ad_headmdl, 564453, QSTR(58022, "progs/h_dknight.mdl"));
	// self.ad_gib1mdl = "progs/w_blueflail.mdl";   // Unique weapon
	QSETI(G->self, fld::ad_gib1mdl, 564455, QSTR(69012, "progs/w_blueflail.mdl"));
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl";  // left foot
	QSETI(G->self, fld::ad_gib2mdl, 564457, QSTR(68455, "progs/gib_knfoot_l.mdl"));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	QSETI(G->self, fld::ad_gib3mdl, 564459, QSTR(68456, "progs/gib_knfoot_r.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_SERG);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SERG);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_gib2skin = self.ad_gib3skin = 3;    // Sergeant skin
	QSETF(G->self, fld::ad_gib3skin, 564473, 3.0f);
	QSETF(G->self, fld::ad_gib2skin, 564475, 3.0f);
	// self.ad_gib1sound = ad_GIB_IMPACT_CHAIN;
	QSETF(G->self, fld::ad_gib1sound, 564477, G->IID_V_SPHERE_);
	// self.ad_idle_sound = "hknight/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 564479, QSTR(55566, "hknight/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("dknight/dserg_hbreath.wav"); // Special long sigh (idle animation)
	QBUILTIN(qb::precache_sound, QSTR(69009, "dknight/dserg_hbreath.wav"));
	// precache_sound ("dknight/dserg_magic.wav");  // New Spike ball launch sound
	QBUILTIN(qb::precache_sound, QSTR(69010, "dknight/dserg_magic.wav"));
	// precache_sound ("hknight/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55562, "hknight/death1.wav"));
	// self.ad_pain_sound = "hknight/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 564489, QSTR(55563, "hknight/pain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_sight_sound = "dknight/dserg_sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 564493, QSTR(69013, "dknight/dserg_sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY2;
	QSETI(G->self, fld::ad_meleehitsound, 564497, G->ad_GIB_SOUND_HEAVY2);
	// precache_sound (self.ad_meleehitsound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_meleehitsound));
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// precache_sound ("dknight/dfury_grunt2.wav");
	QBUILTIN(qb::precache_sound, QSTR(68934, "dknight/dfury_grunt2.wav"));
	// precache_sound ("dknight/dfury_grunt3.wav");
	QBUILTIN(qb::precache_sound, QSTR(68930, "dknight/dfury_grunt3.wav"));
	// precache_sound ("dknight/dfury_grunt4.wav");
	QBUILTIN(qb::precache_sound, QSTR(68931, "dknight/dfury_grunt4.wav"));
	// precache_sound ("dknight/dfury_leap.wav");
	QBUILTIN(qb::precache_sound, QSTR(68932, "dknight/dfury_leap.wav"));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 564521, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_SHALGRN); // Green voreball
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHALGRN);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 564525, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 564527, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 564532, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 400;  // Shalrath level
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 564537, 400.0f);
	}
	// self.ad_gibhealth = -60;
	QSETF(G->self, fld::ad_gibhealth, 564539, -60.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 564541, 0.0f);
	// self.ad_pain_flinch = 80;    // Take a lot to go into pain
	QSETF(G->self, fld::ad_pain_flinch, 564543, 80.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 564545, G->TRUE_);
	// self.ad_pain_timeout = 2;    // Shambler like pain level
	QSETF(G->self, fld::ad_pain_timeout, 564547, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 2; // Double damage to other monsters
	if (E(G->self)->ad_infightextra <= 0.0f)
	{
		QSETF(G->self, fld::ad_infightextra, 564552, 2.0f);
	}
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy Player feet
	QSETF(G->self, fld::ad_steptype, 564554, G->AID_LAVA_NAILS_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	QSETF(G->self, fld::ad_meleecontact, 564556, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	QSETF(G->self, fld::ad_meleerange, 564558, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_attack_offset = '0 0 10';
	QSETV3(G->self, fld::ad_attack_offset, 564560, glm::vec3(0.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was crushed by a Blue Flail Knight\n";
	QSETI(G->self, fld::ad_deathstring, 564562, QSTR(69014, " was crushed by a Blue Flail Knight\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 564564, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 564566, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 564568, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 564570, 0.0f);
	// self.ad_th_checkattack = ad_DSergeantCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 564572, G->ad_DSergeantCheckAttack);
	// self.ad_th_stand = ad_dsergeant_stand1;
	QSETI(G->self, fld::ad_th_stand, 564574, G->ad_dsergeant_stand1);
	// self.ad_th_walk = ad_dsergeant_walk1;
	QSETI(G->self, fld::ad_th_walk, 564576, G->ad_dsergeant_walk1);
	// self.ad_th_run = ad_dsergeant_run1;
	QSETI(G->self, fld::ad_th_run, 564578, G->ad_dsergeant_run1);
	// self.ad_th_melee = ad_dsergeant_melee;
	QSETI(G->self, fld::ad_th_melee, 564580, G->ad_dsergeant_melee);
	// self.ad_th_missile = ad_dsergeant_magicc1;
	QSETI(G->self, fld::ad_th_missile, 564582, G->ad_dsergeant_magicc1);
	// self.ad_th_pain = ad_dsergeant_pain;
	QSETI(G->self, fld::ad_th_pain, 564584, G->ad_dsergeant_pain);
	// self.ad_th_die = ad_dsergeant_die;
	QSETI(G->self, fld::ad_th_die, 564586, G->ad_dsergeant_die);
	// self.ad_th_charge = ad_dsergeant_charging;
	QSETI(G->self, fld::ad_th_charge, 564588, G->ad_dsergeant_charging);
	// self.ad_meleeattack = rint(random()*3); // randomize last melee attack
	F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
	QSETF(G->self, fld::ad_meleeattack, 564593, F(OFS_RETURN));
	// self.ad_classtype = ad_CT_MONDSERG;
	QSETF(G->self, fld::ad_classtype, 564595, G->ad_CT_MONDSERG);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	QSETF(G->self, fld::ad_classgroup, 564597, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 564599, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dsergeant_standA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA1 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA2 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA3 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA4 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA5 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA6 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA7 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA8 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA9 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA10 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA11 ();
	QCPP_DONEG();
}
void ad_dsergeant_standA12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standA12 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB1 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB2 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB3 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB4 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB5 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB6 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB7 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB8 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB9 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB10 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB11 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB12 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB13 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB14 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB15 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB16 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB17 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB18 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB19 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB20 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB21 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB22 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB23 ();
	QCPP_DONEG();
}
void ad_dsergeant_standB24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standB24 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC1 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC2 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC3 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC4 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC5 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC6 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC7 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC8 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC9 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC10 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC11 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC12 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC13 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC14 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC15 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC16 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC17 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC18 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC19 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC20 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC21 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC22 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC23 ();
	QCPP_DONEG();
}
void ad_dsergeant_standC24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standC24 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD1 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD2 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD3 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD4 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD5 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD6 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD7 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD8 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD9 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD10 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD11 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD12 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD13 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD14 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD15 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD16 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD17 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD18 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD19 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD20 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD21 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD22 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD23 ();
	QCPP_DONEG();
}
void ad_dsergeant_standD24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_standD24 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand1 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand2 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand3 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand4 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand5 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand6 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand7 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand8 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand9 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand10 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand11 ();
	QCPP_DONEG();
}
void ad_dsergeant_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_stand12 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk1 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk2 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk3 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk4 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk5 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk6 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk7 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk8 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk9 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk10 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk11 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk12 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk13 ();
	QCPP_DONEG();
}
void ad_dsergeant_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_walk14 ();
	QCPP_DONEG();
}
void ad_dsergeant_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_run1 ();
	QCPP_DONEG();
}
void ad_dsergeant_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_run2 ();
	QCPP_DONEG();
}
void ad_dsergeant_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_run3 ();
	QCPP_DONEG();
}
void ad_dsergeant_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_run4 ();
	QCPP_DONEG();
}
void ad_dsergeant_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_run5 ();
	QCPP_DONEG();
}
void ad_dsergeant_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_run6 ();
	QCPP_DONEG();
}
void ad_CheckForSergeantCharge ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckForSergeantCharge ();
	QCPP_DONEG();
}
void ad_dsergeant_char_b1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_b1 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_b2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_b2 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_b3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_b3 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_b4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_b4 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_b5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_b5 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_b6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_b6 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a1 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a2 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a3 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a4 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a5 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a6 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a7 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a8 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a9 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a10 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a11 ();
	QCPP_DONEG();
}
void ad_dsergeant_char_a12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_char_a12 ();
	QCPP_DONEG();
}
void ad_dsergeant_charging ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_charging ();
	QCPP_DONEG();
}
void ad_dsergeant_slice1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice1 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice2 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice3 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice4 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice5 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice6 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice7 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice8 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice9 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice10 ();
	QCPP_DONEG();
}
void ad_dsergeant_slice11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_slice11 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash1 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash3 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash4 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash5 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash6 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash7 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash8 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash9 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash10 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash11 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash12 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash13 ();
	QCPP_DONEG();
}
void ad_dsergeant_smash14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_smash14 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk1 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk2 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk3 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk4 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk5 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk6 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk7 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk8 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk9 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk10 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk11 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk12 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk13 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk14 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk15 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk16 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk17 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk18 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk19 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk20 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk21 ();
	QCPP_DONEG();
}
void ad_dsergeant_watk22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_watk22 ();
	QCPP_DONEG();
}
void ad_dsergeant_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_melee ();
	QCPP_DONEG();
}
void ad_SergMissile ()
{
	float *const qg = qcvm->globals;
	qc::ad_SergMissile ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc1 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc2 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc3 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc4 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc5 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc6 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc7 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc8 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc9 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc10 ();
	QCPP_DONEG();
}
void ad_dsergeant_magicc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_magicc11 ();
	QCPP_DONEG();
}
void ad_dsergeant_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painA1 ();
	QCPP_DONEG();
}
void ad_dsergeant_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painA2 ();
	QCPP_DONEG();
}
void ad_dsergeant_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painA3 ();
	QCPP_DONEG();
}
void ad_dsergeant_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painA4 ();
	QCPP_DONEG();
}
void ad_dsergeant_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painA5 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD1 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD2 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD3 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD4 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD5 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD6 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD7 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD8 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD9 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD10 ();
	QCPP_DONEG();
}
void ad_dsergeant_painD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_painD11 ();
	QCPP_DONEG();
}
void ad_dsergeant_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_dsergeant_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die1 ();
	QCPP_DONEG();
}
void ad_dsergeant_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die2 ();
	QCPP_DONEG();
}
void ad_dsergeant_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die3 ();
	QCPP_DONEG();
}
void ad_dsergeant_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die4 ();
	QCPP_DONEG();
}
void ad_dsergeant_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die5 ();
	QCPP_DONEG();
}
void ad_dsergeant_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die6 ();
	QCPP_DONEG();
}
void ad_dsergeant_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die7 ();
	QCPP_DONEG();
}
void ad_dsergeant_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die8 ();
	QCPP_DONEG();
}
void ad_dsergeant_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die9 ();
	QCPP_DONEG();
}
void ad_dsergeant_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die10 ();
	QCPP_DONEG();
}
void ad_dsergeant_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die11 ();
	QCPP_DONEG();
}
void ad_dsergeant_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die12 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb1 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb2 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb3 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb4 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb5 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb6 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb7 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb8 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb9 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb10 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb11 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb12 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb13 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb14 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb15 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb16 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb17 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb18 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb19 ();
	QCPP_DONEG();
}
void ad_dsergeant_dieb20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_dieb20 ();
	QCPP_DONEG();
}
void ad_dsergeant_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_die ();
	QCPP_DONEG();
}
void ad_dsergeant_sword_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_sword_sound ();
	QCPP_DONEG();
}
void ad_dsergeant_grunt_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_dsergeant_grunt_sound (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_monster_dsergeant ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_dsergeant ();
	QCPP_DONEG();
}
} // namespace qct
