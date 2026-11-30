// ad_mon_dknight.cpp -- the game code of QuakeC's ad/ad_mon_dknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dknight.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_hknight.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int movetype = 8;
constexpr int ad_idlebusy = 3502;
constexpr int lefty = 471;
constexpr int lip = 528;
constexpr int think = 44;
constexpr int ad_enemydist = 3518;
constexpr int targetname = 91;
constexpr int ad_movetarget = 3064;
constexpr int goalentity = 88;
constexpr int ideal_yaw = 85;
constexpr int ad_meleeattack = 3453;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int frame = 30;
constexpr int alpha = 662;
constexpr int angles = 19;
constexpr int velocity = 16;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int ad_idletimer = 3504;
constexpr int target = 90;
constexpr int ad_target2 = 3220;
constexpr int ad_estate = 3338;
constexpr int nextthink = 46;
constexpr int effects = 32;
constexpr int flags = 76;
constexpr int takedamage = 59;
constexpr int avelocity = 22;
constexpr int skin = 31;
constexpr int ad_attachment = 3257;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_gibtype = 3819;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_steptype = 3559;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_exactskin = 3383;
constexpr int ad_nomonstercount = 3531;
constexpr int yaw_speed = 86;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_charge = 3387;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int vectoyaw = 12;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int spawn = 13;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_dknight.qc:87
void ad_dk_stand ()
{
	QCPP_ENTERF(14224, 4);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if (self.movetype != ad_MOVETYPE_NONE) self.movetype = ad_MOVETYPE_NONE;
		if (E(G->self)->movetype != G->cVR_OffHand)
		{
			QSETF(G->self, fld::movetype, 558237, 0.0f);
		}
		// ad_dknight_ghost_particle();
		qc::ad_dknight_ghost_particle();
		// ad_dknight_ghost_glow();
		qc::ad_dknight_ghost_glow();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:97
void ad_dknight_standA1 ()
{
	QCPP_ENTERF(14225, 2);
	// void() ad_dknight_standA1 =[ $standA1, ad_dknight_standA2 ] {ad_dk_stand();};
	QCPP_STATE(12.0f, G->ad_dknight_standA2);
	QCPP_CALL(558245, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:98
void ad_dknight_standA2 ()
{
	QCPP_ENTERF(14226, 2);
	// void() ad_dknight_standA2 =[ $standA2, ad_dknight_standA3 ] {ad_dk_stand();};
	QCPP_STATE(13.0f, G->ad_dknight_standA3);
	QCPP_CALL(558248, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:99
void ad_dknight_standA3 ()
{
	QCPP_ENTERF(14227, 2);
	// void() ad_dknight_standA3 =[ $standA3, ad_dknight_standA4 ] {ad_dk_stand();};
	QCPP_STATE(14.0f, G->ad_dknight_standA4);
	QCPP_CALL(558251, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:100
void ad_dknight_standA4 ()
{
	QCPP_ENTERF(14228, 2);
	// void() ad_dknight_standA4 =[ $standA4, ad_dknight_standA5 ] {ad_dk_stand();};
	QCPP_STATE(15.0f, G->ad_dknight_standA5);
	QCPP_CALL(558254, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:101
void ad_dknight_standA5 ()
{
	QCPP_ENTERF(14229, 2);
	// void() ad_dknight_standA5 =[ $standA5, ad_dknight_standA6 ] {ad_dk_stand();};
	QCPP_STATE(16.0f, G->ad_dknight_standA6);
	QCPP_CALL(558257, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:102
void ad_dknight_standA6 ()
{
	QCPP_ENTERF(14230, 2);
	// void() ad_dknight_standA6 =[ $standA6, ad_dknight_standA7 ] {ad_dk_stand();};
	QCPP_STATE(17.0f, G->ad_dknight_standA7);
	QCPP_CALL(558260, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:103
void ad_dknight_standA7 ()
{
	QCPP_ENTERF(14231, 2);
	// void() ad_dknight_standA7 =[ $standA7, ad_dknight_standA8 ] {ad_dk_stand();};
	QCPP_STATE(18.0f, G->ad_dknight_standA8);
	QCPP_CALL(558263, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:104
void ad_dknight_standA8 ()
{
	QCPP_ENTERF(14232, 2);
	// void() ad_dknight_standA8 =[ $standA8, ad_dknight_standA9 ] {ad_dk_stand();};
	QCPP_STATE(19.0f, G->ad_dknight_standA9);
	QCPP_CALL(558266, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:105
void ad_dknight_standA9 ()
{
	QCPP_ENTERF(14233, 2);
	// void() ad_dknight_standA9 =[ $standA9, ad_dknight_standA10] {ad_dk_stand();};
	QCPP_STATE(20.0f, G->ad_dknight_standA10);
	QCPP_CALL(558269, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:106
void ad_dknight_standA10 ()
{
	QCPP_ENTERF(14234, 2);
	// void() ad_dknight_standA10=[ $standA10, ad_dknight_standA11] {ad_dk_stand();};
	QCPP_STATE(21.0f, G->ad_dknight_standA11);
	QCPP_CALL(558272, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:107
void ad_dknight_standA11 ()
{
	QCPP_ENTERF(14235, 2);
	// void() ad_dknight_standA11=[ $standA11, ad_dknight_standA12] {ad_dk_stand();};
	QCPP_STATE(22.0f, G->ad_dknight_standA12);
	QCPP_CALL(558275, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:108
void ad_dknight_standA12 ()
{
	QCPP_ENTERF(14236, 2);
	// void() ad_dknight_standA12=[ $standA12, ad_dknight_stand1 ] {ad_dk_stand();};
	QCPP_STATE(23.0f, G->ad_dknight_stand1);
	QCPP_CALL(558278, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:111
void ad_dknight_standB1 ()
{
	QCPP_ENTERF(14237, 2);
	// void() ad_dknight_standB1 =[ $standB1, ad_dknight_standB2 ] {ad_dk_stand();};
	QCPP_STATE(24.0f, G->ad_dknight_standB2);
	QCPP_CALL(558281, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:112
void ad_dknight_standB2 ()
{
	QCPP_ENTERF(14238, 2);
	// void() ad_dknight_standB2 =[ $standB2, ad_dknight_standB3 ] {ad_dk_stand();};
	QCPP_STATE(25.0f, G->ad_dknight_standB3);
	QCPP_CALL(558284, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:113
void ad_dknight_standB3 ()
{
	QCPP_ENTERF(14239, 2);
	// void() ad_dknight_standB3 =[ $standB3, ad_dknight_standB4 ] {ad_dk_stand();};
	QCPP_STATE(26.0f, G->ad_dknight_standB4);
	QCPP_CALL(558287, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:114
void ad_dknight_standB4 ()
{
	QCPP_ENTERF(14240, 2);
	// void() ad_dknight_standB4 =[ $standB4, ad_dknight_standB5 ] {ad_dk_stand();};
	QCPP_STATE(27.0f, G->ad_dknight_standB5);
	QCPP_CALL(558290, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:115
void ad_dknight_standB5 ()
{
	QCPP_ENTERF(14241, 2);
	// void() ad_dknight_standB5 =[ $standB5, ad_dknight_standB6 ] {ad_dk_stand();};
	QCPP_STATE(28.0f, G->ad_dknight_standB6);
	QCPP_CALL(558293, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:116
void ad_dknight_standB6 ()
{
	QCPP_ENTERF(14242, 2);
	// void() ad_dknight_standB6 =[ $standB6, ad_dknight_standB7 ] {ad_dk_stand();};
	QCPP_STATE(29.0f, G->ad_dknight_standB7);
	QCPP_CALL(558296, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:117
void ad_dknight_standB7 ()
{
	QCPP_ENTERF(14243, 2);
	// void() ad_dknight_standB7 =[ $standB7, ad_dknight_standB8 ] {ad_dk_stand();};
	QCPP_STATE(30.0f, G->ad_dknight_standB8);
	QCPP_CALL(558299, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:118
void ad_dknight_standB8 ()
{
	QCPP_ENTERF(14244, 2);
	// void() ad_dknight_standB8 =[ $standB8, ad_dknight_standB9 ] {ad_dk_stand();};
	QCPP_STATE(31.0f, G->ad_dknight_standB9);
	QCPP_CALL(558302, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:119
void ad_dknight_standB9 ()
{
	QCPP_ENTERF(14245, 2);
	// void() ad_dknight_standB9 =[ $standB9, ad_dknight_standB10] {ad_dk_stand();};
	QCPP_STATE(32.0f, G->ad_dknight_standB10);
	QCPP_CALL(558305, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:120
void ad_dknight_standB10 ()
{
	QCPP_ENTERF(14246, 2);
	// void() ad_dknight_standB10=[ $standB10, ad_dknight_standB11] {ad_dk_stand();};
	QCPP_STATE(33.0f, G->ad_dknight_standB11);
	QCPP_CALL(558308, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:121
void ad_dknight_standB11 ()
{
	QCPP_ENTERF(14247, 2);
	// void() ad_dknight_standB11=[ $standB11, ad_dknight_standB12] {ad_dk_stand();};
	QCPP_STATE(34.0f, G->ad_dknight_standB12);
	QCPP_CALL(558311, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:122
void ad_dknight_standB12 ()
{
	QCPP_ENTERF(14248, 2);
	// void() ad_dknight_standB12=[ $standB12, ad_dknight_standB13] {ad_dk_stand();};
	QCPP_STATE(35.0f, G->ad_dknight_standB13);
	QCPP_CALL(558314, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:123
void ad_dknight_standB13 ()
{
	QCPP_ENTERF(14249, 2);
	// void() ad_dknight_standB13=[ $standB13, ad_dknight_standB14] {ad_dk_stand();};
	QCPP_STATE(36.0f, G->ad_dknight_standB14);
	QCPP_CALL(558317, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:124
void ad_dknight_standB14 ()
{
	QCPP_ENTERF(14250, 2);
	// void() ad_dknight_standB14=[ $standB14, ad_dknight_standB15] {ad_dk_stand();};
	QCPP_STATE(37.0f, G->ad_dknight_standB15);
	QCPP_CALL(558320, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:125
void ad_dknight_standB15 ()
{
	QCPP_ENTERF(14251, 2);
	// void() ad_dknight_standB15=[ $standB15, ad_dknight_standB16] {ad_dk_stand();};
	QCPP_STATE(38.0f, G->ad_dknight_standB16);
	QCPP_CALL(558323, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:126
void ad_dknight_standB16 ()
{
	QCPP_ENTERF(14252, 2);
	// void() ad_dknight_standB16=[ $standB16, ad_dknight_standB17] {ad_dk_stand();};
	QCPP_STATE(39.0f, G->ad_dknight_standB17);
	QCPP_CALL(558326, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:127
void ad_dknight_standB17 ()
{
	QCPP_ENTERF(14253, 2);
	// void() ad_dknight_standB17=[ $standB17, ad_dknight_standB18] {ad_dk_stand();};
	QCPP_STATE(40.0f, G->ad_dknight_standB18);
	QCPP_CALL(558329, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:128
void ad_dknight_standB18 ()
{
	QCPP_ENTERF(14254, 2);
	// void() ad_dknight_standB18=[ $standB18, ad_dknight_standB19] {ad_dk_stand();};
	QCPP_STATE(41.0f, G->ad_dknight_standB19);
	QCPP_CALL(558332, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:129
void ad_dknight_standB19 ()
{
	QCPP_ENTERF(14255, 2);
	// void() ad_dknight_standB19=[ $standB19, ad_dknight_standB20] {ad_dk_stand();};
	QCPP_STATE(42.0f, G->ad_dknight_standB20);
	QCPP_CALL(558335, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:130
void ad_dknight_standB20 ()
{
	QCPP_ENTERF(14256, 2);
	// void() ad_dknight_standB20=[ $standB20, ad_dknight_standB21] {ad_dk_stand();};
	QCPP_STATE(43.0f, G->ad_dknight_standB21);
	QCPP_CALL(558338, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:131
void ad_dknight_standB21 ()
{
	QCPP_ENTERF(14257, 2);
	// void() ad_dknight_standB21=[ $standB21, ad_dknight_standB22] {ad_dk_stand();};
	QCPP_STATE(44.0f, G->ad_dknight_standB22);
	QCPP_CALL(558341, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:132
void ad_dknight_standB22 ()
{
	QCPP_ENTERF(14258, 2);
	// void() ad_dknight_standB22=[ $standB22, ad_dknight_standB23] {ad_dk_stand();};
	QCPP_STATE(45.0f, G->ad_dknight_standB23);
	QCPP_CALL(558344, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:133
void ad_dknight_standB23 ()
{
	QCPP_ENTERF(14259, 2);
	// void() ad_dknight_standB23=[ $standB23, ad_dknight_standB24] {ad_dk_stand();};
	QCPP_STATE(46.0f, G->ad_dknight_standB24);
	QCPP_CALL(558347, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:134
void ad_dknight_standB24 ()
{
	QCPP_ENTERF(14260, 2);
	// void() ad_dknight_standB24=[ $standB24, ad_dknight_stand1 ] {ad_dk_stand();};
	QCPP_STATE(47.0f, G->ad_dknight_stand1);
	QCPP_CALL(558350, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:137
void ad_dknight_standC1 ()
{
	QCPP_ENTERF(14261, 2);
	// void() ad_dknight_standC1 =[ $standC1, ad_dknight_standC2 ] {ad_dk_stand();};
	QCPP_STATE(48.0f, G->ad_dknight_standC2);
	QCPP_CALL(558353, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:138
void ad_dknight_standC2 ()
{
	QCPP_ENTERF(14262, 2);
	// void() ad_dknight_standC2 =[ $standC2, ad_dknight_standC3 ] {ad_dk_stand();};
	QCPP_STATE(49.0f, G->ad_dknight_standC3);
	QCPP_CALL(558356, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:139
void ad_dknight_standC3 ()
{
	QCPP_ENTERF(14263, 2);
	// void() ad_dknight_standC3 =[ $standC3, ad_dknight_standC4 ] {ad_dk_stand();};
	QCPP_STATE(50.0f, G->ad_dknight_standC4);
	QCPP_CALL(558359, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:140
void ad_dknight_standC4 ()
{
	QCPP_ENTERF(14264, 2);
	// void() ad_dknight_standC4 =[ $standC4, ad_dknight_standC5 ] {ad_dk_stand();};
	QCPP_STATE(51.0f, G->ad_dknight_standC5);
	QCPP_CALL(558362, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:141
void ad_dknight_standC5 ()
{
	QCPP_ENTERF(14265, 2);
	// void() ad_dknight_standC5 =[ $standC5, ad_dknight_standC6 ] {ad_dk_stand();};
	QCPP_STATE(52.0f, G->ad_dknight_standC6);
	QCPP_CALL(558365, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:142
void ad_dknight_standC6 ()
{
	QCPP_ENTERF(14266, 2);
	// void() ad_dknight_standC6 =[ $standC6, ad_dknight_standC7 ] {ad_dk_stand();};
	QCPP_STATE(53.0f, G->ad_dknight_standC7);
	QCPP_CALL(558368, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:143
void ad_dknight_standC7 ()
{
	QCPP_ENTERF(14267, 2);
	// void() ad_dknight_standC7 =[ $standC7, ad_dknight_standC8 ] {ad_dk_stand();};
	QCPP_STATE(54.0f, G->ad_dknight_standC8);
	QCPP_CALL(558371, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:144
void ad_dknight_standC8 ()
{
	QCPP_ENTERF(14268, 2);
	// void() ad_dknight_standC8 =[ $standC8, ad_dknight_standC9 ] {ad_dk_stand();};
	QCPP_STATE(55.0f, G->ad_dknight_standC9);
	QCPP_CALL(558374, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:145
void ad_dknight_standC9 ()
{
	QCPP_ENTERF(14269, 2);
	// void() ad_dknight_standC9 =[ $standC9, ad_dknight_standC10] {ad_dk_stand();};
	QCPP_STATE(56.0f, G->ad_dknight_standC10);
	QCPP_CALL(558377, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:146
void ad_dknight_standC10 ()
{
	QCPP_ENTERF(14270, 2);
	// void() ad_dknight_standC10=[ $standC10, ad_dknight_standC11] {ad_dk_stand();};
	QCPP_STATE(57.0f, G->ad_dknight_standC11);
	QCPP_CALL(558380, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:147
void ad_dknight_standC11 ()
{
	QCPP_ENTERF(14271, 2);
	// void() ad_dknight_standC11=[ $standC11, ad_dknight_standC12] {ad_dk_stand();};
	QCPP_STATE(58.0f, G->ad_dknight_standC12);
	QCPP_CALL(558383, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:148
void ad_dknight_standC12 ()
{
	QCPP_ENTERF(14272, 2);
	// void() ad_dknight_standC12=[ $standC12, ad_dknight_standC13] {ad_dk_stand();};
	QCPP_STATE(59.0f, G->ad_dknight_standC13);
	QCPP_CALL(558386, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:149
void ad_dknight_standC13 ()
{
	QCPP_ENTERF(14273, 2);
	// void() ad_dknight_standC13=[ $standC13, ad_dknight_standC14] {ad_dk_stand();};
	QCPP_STATE(60.0f, G->ad_dknight_standC14);
	QCPP_CALL(558389, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:150
void ad_dknight_standC14 ()
{
	QCPP_ENTERF(14274, 2);
	// void() ad_dknight_standC14=[ $standC14, ad_dknight_standC15] {ad_dk_stand();};
	QCPP_STATE(61.0f, G->ad_dknight_standC15);
	QCPP_CALL(558392, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:151
void ad_dknight_standC15 ()
{
	QCPP_ENTERF(14275, 2);
	// void() ad_dknight_standC15=[ $standC15, ad_dknight_standC16] {ad_dk_stand();};
	QCPP_STATE(62.0f, G->ad_dknight_standC16);
	QCPP_CALL(558395, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:152
void ad_dknight_standC16 ()
{
	QCPP_ENTERF(14276, 2);
	// void() ad_dknight_standC16=[ $standC16, ad_dknight_standC17] {ad_dk_stand();};
	QCPP_STATE(63.0f, G->ad_dknight_standC17);
	QCPP_CALL(558398, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:153
void ad_dknight_standC17 ()
{
	QCPP_ENTERF(14277, 2);
	// void() ad_dknight_standC17=[ $standC17, ad_dknight_standC18] {ad_dk_stand();};
	QCPP_STATE(64.0f, G->ad_dknight_standC18);
	QCPP_CALL(558401, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:154
void ad_dknight_standC18 ()
{
	QCPP_ENTERF(14278, 2);
	// void() ad_dknight_standC18=[ $standC18, ad_dknight_standC19] {ad_dk_stand();};
	QCPP_STATE(65.0f, G->ad_dknight_standC19);
	QCPP_CALL(558404, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:155
void ad_dknight_standC19 ()
{
	QCPP_ENTERF(14279, 2);
	// void() ad_dknight_standC19=[ $standC19, ad_dknight_standC20] {ad_dk_stand();};
	QCPP_STATE(66.0f, G->ad_dknight_standC20);
	QCPP_CALL(558407, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:156
void ad_dknight_standC20 ()
{
	QCPP_ENTERF(14280, 2);
	// void() ad_dknight_standC20=[ $standC20, ad_dknight_standC21] {ad_dk_stand();};
	QCPP_STATE(67.0f, G->ad_dknight_standC21);
	QCPP_CALL(558410, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:157
void ad_dknight_standC21 ()
{
	QCPP_ENTERF(14281, 2);
	// void() ad_dknight_standC21=[ $standC21, ad_dknight_standC22] {ad_dk_stand();};
	QCPP_STATE(68.0f, G->ad_dknight_standC22);
	QCPP_CALL(558413, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:158
void ad_dknight_standC22 ()
{
	QCPP_ENTERF(14282, 2);
	// void() ad_dknight_standC22=[ $standC22, ad_dknight_standC23] {ad_dk_stand();};
	QCPP_STATE(69.0f, G->ad_dknight_standC23);
	QCPP_CALL(558416, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:159
void ad_dknight_standC23 ()
{
	QCPP_ENTERF(14283, 2);
	// void() ad_dknight_standC23=[ $standC23, ad_dknight_standC24] {ad_dk_stand();};
	QCPP_STATE(70.0f, G->ad_dknight_standC24);
	QCPP_CALL(558419, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:160
void ad_dknight_standC24 ()
{
	QCPP_ENTERF(14284, 2);
	// void() ad_dknight_standC24=[ $standC24, ad_dknight_stand1 ] {ad_dk_stand();};
	QCPP_STATE(71.0f, G->ad_dknight_stand1);
	QCPP_CALL(558422, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:163
void ad_dknight_standD1 ()
{
	QCPP_ENTERF(14285, 2);
	// void() ad_dknight_standD1 =[ $standD1, ad_dknight_standD2 ] {ad_dk_stand();};
	QCPP_STATE(72.0f, G->ad_dknight_standD2);
	QCPP_CALL(558425, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:164
void ad_dknight_standD2 ()
{
	QCPP_ENTERF(14286, 2);
	// void() ad_dknight_standD2 =[ $standD2, ad_dknight_standD3 ] {ad_dk_stand();};
	QCPP_STATE(73.0f, G->ad_dknight_standD3);
	QCPP_CALL(558428, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:165
void ad_dknight_standD3 ()
{
	QCPP_ENTERF(14287, 2);
	// void() ad_dknight_standD3 =[ $standD3, ad_dknight_standD4 ] {ad_dk_stand();};
	QCPP_STATE(74.0f, G->ad_dknight_standD4);
	QCPP_CALL(558431, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:166
void ad_dknight_standD4 ()
{
	QCPP_ENTERF(14288, 2);
	// void() ad_dknight_standD4 =[ $standD4, ad_dknight_standD5 ] {ad_dk_stand();};
	QCPP_STATE(75.0f, G->ad_dknight_standD5);
	QCPP_CALL(558434, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:167
void ad_dknight_standD5 ()
{
	QCPP_ENTERF(14289, 2);
	// void() ad_dknight_standD5 =[ $standD5, ad_dknight_standD6 ] {ad_dk_stand();};
	QCPP_STATE(76.0f, G->ad_dknight_standD6);
	QCPP_CALL(558437, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:168
void ad_dknight_standD6 ()
{
	QCPP_ENTERF(14290, 2);
	// void() ad_dknight_standD6 =[ $standD6, ad_dknight_standD7 ] {ad_dk_stand();};
	QCPP_STATE(77.0f, G->ad_dknight_standD7);
	QCPP_CALL(558440, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:169
void ad_dknight_standD7 ()
{
	QCPP_ENTERF(14291, 2);
	// void() ad_dknight_standD7 =[ $standD7, ad_dknight_standD8 ] {ad_dk_stand();};
	QCPP_STATE(78.0f, G->ad_dknight_standD8);
	QCPP_CALL(558443, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:170
void ad_dknight_standD8 ()
{
	QCPP_ENTERF(14292, 2);
	// void() ad_dknight_standD8 =[ $standD8, ad_dknight_standD9 ] {ad_dk_stand();};
	QCPP_STATE(79.0f, G->ad_dknight_standD9);
	QCPP_CALL(558446, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:171
void ad_dknight_standD9 ()
{
	QCPP_ENTERF(14293, 2);
	// void() ad_dknight_standD9 =[ $standD9, ad_dknight_standD10] {ad_dk_stand();};
	QCPP_STATE(80.0f, G->ad_dknight_standD10);
	QCPP_CALL(558449, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:172
void ad_dknight_standD10 ()
{
	QCPP_ENTERF(14294, 2);
	// void() ad_dknight_standD10=[ $standD10, ad_dknight_standD11] {ad_dk_stand();};
	QCPP_STATE(81.0f, G->ad_dknight_standD11);
	QCPP_CALL(558452, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:173
void ad_dknight_standD11 ()
{
	QCPP_ENTERF(14295, 2);
	// void() ad_dknight_standD11=[ $standD11, ad_dknight_standD12] {ad_dk_stand();};
	QCPP_STATE(82.0f, G->ad_dknight_standD12);
	QCPP_CALL(558455, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:174
void ad_dknight_standD12 ()
{
	QCPP_ENTERF(14296, 2);
	// void() ad_dknight_standD12=[ $standD12, ad_dknight_standD13] {ad_dk_stand();};
	QCPP_STATE(83.0f, G->ad_dknight_standD13);
	QCPP_CALL(558458, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:175
void ad_dknight_standD13 ()
{
	QCPP_ENTERF(14297, 2);
	// void() ad_dknight_standD13=[ $standD13, ad_dknight_standD14] {ad_dk_stand();};
	QCPP_STATE(84.0f, G->ad_dknight_standD14);
	QCPP_CALL(558461, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:176
void ad_dknight_standD14 ()
{
	QCPP_ENTERF(14298, 2);
	// void() ad_dknight_standD14=[ $standD14, ad_dknight_standD15] {ad_dk_stand();};
	QCPP_STATE(85.0f, G->ad_dknight_standD15);
	QCPP_CALL(558464, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:177
void ad_dknight_standD15 ()
{
	QCPP_ENTERF(14299, 2);
	// void() ad_dknight_standD15=[ $standD15, ad_dknight_standD16] {ad_dk_stand();};
	QCPP_STATE(86.0f, G->ad_dknight_standD16);
	QCPP_CALL(558467, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:178
void ad_dknight_standD16 ()
{
	QCPP_ENTERF(14300, 2);
	// void() ad_dknight_standD16=[ $standD16, ad_dknight_standD17] {ad_dk_stand();};
	QCPP_STATE(87.0f, G->ad_dknight_standD17);
	QCPP_CALL(558470, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:179
void ad_dknight_standD17 ()
{
	QCPP_ENTERF(14301, 2);
	// void() ad_dknight_standD17=[ $standD17, ad_dknight_standD18] {ad_dk_stand();};
	QCPP_STATE(88.0f, G->ad_dknight_standD18);
	QCPP_CALL(558473, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:180
void ad_dknight_standD18 ()
{
	QCPP_ENTERF(14302, 2);
	// void() ad_dknight_standD18=[ $standD18, ad_dknight_standD19] {ad_dk_stand();};
	QCPP_STATE(89.0f, G->ad_dknight_standD19);
	QCPP_CALL(558476, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:181
void ad_dknight_standD19 ()
{
	QCPP_ENTERF(14303, 2);
	// void() ad_dknight_standD19=[ $standD19, ad_dknight_standD20] {ad_dk_stand();};
	QCPP_STATE(90.0f, G->ad_dknight_standD20);
	QCPP_CALL(558479, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:182
void ad_dknight_standD20 ()
{
	QCPP_ENTERF(14304, 2);
	// void() ad_dknight_standD20=[ $standD20, ad_dknight_stand1 ] {ad_dk_stand();};
	QCPP_STATE(91.0f, G->ad_dknight_stand1);
	QCPP_CALL(558482, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:185
void ad_dknight_stand1 ()
{
	QCPP_ENTERF(14305, 2);
	// void() ad_dknight_stand1 =[ $stand1, ad_dknight_stand2 ] {ad_monster_idle_sound();ad_dk_stand();};
	QCPP_STATE(0.0f, G->ad_dknight_stand2);
	QCPP_CALL(558485, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(558486, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:186
void ad_dknight_stand2 ()
{
	QCPP_ENTERF(14306, 2);
	// void() ad_dknight_stand2 =[ $stand2, ad_dknight_stand3 ] {ad_dk_stand();};
	QCPP_STATE(1.0f, G->ad_dknight_stand3);
	QCPP_CALL(558489, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:187
void ad_dknight_stand3 ()
{
	QCPP_ENTERF(14307, 2);
	// void() ad_dknight_stand3 =[ $stand3, ad_dknight_stand4 ] {ad_dk_stand();};
	QCPP_STATE(2.0f, G->ad_dknight_stand4);
	QCPP_CALL(558492, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:188
void ad_dknight_stand4 ()
{
	QCPP_ENTERF(14308, 2);
	// void() ad_dknight_stand4 =[ $stand4, ad_dknight_stand5 ] {ad_dk_stand();};
	QCPP_STATE(3.0f, G->ad_dknight_stand5);
	QCPP_CALL(558495, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:189
void ad_dknight_stand5 ()
{
	QCPP_ENTERF(14309, 2);
	// void() ad_dknight_stand5 =[ $stand5, ad_dknight_stand6 ] {ad_dk_stand();};
	QCPP_STATE(4.0f, G->ad_dknight_stand6);
	QCPP_CALL(558498, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:190
void ad_dknight_stand6 ()
{
	QCPP_ENTERF(14310, 2);
	// void() ad_dknight_stand6 =[ $stand6, ad_dknight_stand7 ] {ad_dk_stand();};
	QCPP_STATE(5.0f, G->ad_dknight_stand7);
	QCPP_CALL(558501, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:191
void ad_dknight_stand7 ()
{
	QCPP_ENTERF(14311, 2);
	// void() ad_dknight_stand7 =[ $stand7, ad_dknight_stand8 ] {ad_dk_stand();};
	QCPP_STATE(6.0f, G->ad_dknight_stand8);
	QCPP_CALL(558504, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:192
void ad_dknight_stand8 ()
{
	QCPP_ENTERF(14312, 2);
	// void() ad_dknight_stand8 =[ $stand8, ad_dknight_stand9 ] {ad_dk_stand();};
	QCPP_STATE(7.0f, G->ad_dknight_stand9);
	QCPP_CALL(558507, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:193
void ad_dknight_stand9 ()
{
	QCPP_ENTERF(14313, 2);
	// void() ad_dknight_stand9 =[ $stand9, ad_dknight_stand10 ] {ad_dk_stand();};
	QCPP_STATE(8.0f, G->ad_dknight_stand10);
	QCPP_CALL(558510, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:194
void ad_dknight_stand10 ()
{
	QCPP_ENTERF(14314, 2);
	// void() ad_dknight_stand10 =[ $stand10, ad_dknight_stand11 ] {ad_dk_stand();};
	QCPP_STATE(9.0f, G->ad_dknight_stand11);
	QCPP_CALL(558513, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:195
void ad_dknight_stand11 ()
{
	QCPP_ENTERF(14315, 2);
	// void() ad_dknight_stand11 =[ $stand11, ad_dknight_stand12 ] {ad_dk_stand();};
	QCPP_STATE(10.0f, G->ad_dknight_stand12);
	QCPP_CALL(558516, 0, qct::ad_dk_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:196
void ad_dknight_stand12 ()
{
	QCPP_ENTERF(14316, 4);
	// void() ad_dknight_stand12 =[ $stand12, ad_dknight_stand1 ] {
	QCPP_STATE(11.0f, G->ad_dknight_stand1);
	// self.ad_idlebusy = ad_FALSE;
	QSETF(G->self, fld::ad_idlebusy, 558519, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		QSETF(G->self, fld::ad_idlebusy, 558524, G->TRUE_);
		// self.lefty = self.lip;
		QSETF(G->self, fld::lefty, 558527, E(G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			QCPP_LOOP(4);
			if (!(E(G->self)->lefty == E(G->self)->lip)) break;
			F(OFS_RETURN) = qbi::rint(qbi::random() * 4.0f);
			QSETF(G->self, fld::lefty, 558536, F(OFS_RETURN));
		}
		// self.lip = self.lefty;
		QSETF(G->self, fld::lip, 558540, E(G->self)->lefty);
		// if (self.lip < 1) self.think = ad_dknight_standD1;   // Scratch chin
		if (E(G->self)->lip < 1.0f)
		{
			QSETI(G->self, fld::think, 558545, G->ad_dknight_standD1);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.lip < 2) self.think = ad_dknight_standC1; // Look at weapon
		if (E(G->self)->lip < 2.0f)
		{
			QSETI(G->self, fld::think, 558551, G->ad_dknight_standC1);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.lip < 3) self.think = ad_dknight_standA1; // Shoulder hunch
		if (E(G->self)->lip < 3.0f)
		{
			QSETI(G->self, fld::think, 558557, G->ad_dknight_standA1);
			// };
			QCPP_LEAVE(); return;
		}
		// else self.think = ad_dknight_standB1;      // Look around
		QSETI(G->self, fld::think, 558560, G->ad_dknight_standB1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:212
void ad_dk_walk (float ad_dist)
{
	QCPP_ENTERF(14317, 4);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if (self.movetype != ad_MOVETYPE_STEP) self.movetype = ad_MOVETYPE_STEP;
		if (E(G->self)->movetype != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			QSETF(G->self, fld::movetype, 558570, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// ad_movetogoal (ad_dist);
		qc::ad_movetogoal(ad_dist);
		// ad_dknight_ghost_particle();
		qc::ad_dknight_ghost_particle();
		// ad_dknight_ghost_glow();
		qc::ad_dknight_ghost_glow();
		// self.ad_enemydist = ad_range_distance(self.goalentity, ad_FALSE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->goalentity)), G->cVR_OffHand);
		QSETF(G->self, fld::ad_enemydist, 558579, F(OFS_RETURN));
		// if (self.ad_enemydist < 64) {
		if (!(E(G->self)->ad_enemydist < 64.0f)) goto s558624;
		// if (self.goalentity.target != "") {
		if (QI(QCPP_SNE(E(E(G->self)->goalentity)->target, QSTR(53425, ""))))
		{
			// self.ad_movetarget = find(world, targetname, self.goalentity.target);
			QBUILTIN(qb::find, G->world, fld::targetname, QF(E(E(G->self)->goalentity)->target));
			QSETI(G->self, fld::ad_movetarget, 558593, I(OFS_RETURN));
			// if (self.ad_movetarget) {
			if (E(G->self)->ad_movetarget)
			{
				// if (self.ad_movetarget.ad_classtype == ad_CT_PATHCORNER) {
				if (E(E(G->self)->ad_movetarget)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.goalentity = self.ad_movetarget;
					QSETI(G->self, fld::goalentity, 558602, E(G->self)->ad_movetarget);
					// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
					QBUILTIN(qb::vectoyaw, E(E(G->self)->goalentity)->origin - E(G->self)->origin);
					QSETF(G->self, fld::ideal_yaw, 558609, F(OFS_RETURN));
					// return;
					QCPP_LEAVE(); return;
				}
				// self.ad_th_stand();
			}
		}
		QCALLD(E(G->self)->ad_th_stand);
		// if (self.goalentity.ad_corner_event)
		if (!E(E(G->self)->goalentity)->ad_corner_event) goto s558624;
		// ad_trigger_strs(self.goalentity.ad_corner_event, self);
		qc::ad_trigger_strs(QI(QF(E(E(G->self)->goalentity)->ad_corner_event)), G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_walk(ad_dist);
	qc::ad_ai_walk(ad_dist);
	// };
s558624:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:247
void ad_dknight_walk1 ()
{
	QCPP_ENTERF(14318, 4);
	// void() ad_dknight_walk1 =[ $walk1,  ad_dknight_walk2 ] {self.ad_idlebusy = ad_FALSE;
	QCPP_STATE(92.0f, G->ad_dknight_walk2);
	QSETF(G->self, fld::ad_idlebusy, 558626, 0.0f);
	// ad_monster_idle_sound(); ad_dk_walk(2);};
	qc::ad_monster_idle_sound();
	qc::ad_dk_walk(2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:249
void ad_dknight_walk2 ()
{
	QCPP_ENTERF(14319, 3);
	// void() ad_dknight_walk2 =[ $walk2,  ad_dknight_walk3 ] {ad_monster_footstep(ad_FALSE);ad_dk_walk(5);};
	QCPP_STATE(93.0f, G->ad_dknight_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558634, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(558636, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:250
void ad_dknight_walk3 ()
{
	QCPP_ENTERF(14320, 3);
	// void() ad_dknight_walk3 =[ $walk3,  ad_dknight_walk4 ] {ad_dk_walk(5);};
	QCPP_STATE(94.0f, G->ad_dknight_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(558640, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:251
void ad_dknight_walk4 ()
{
	QCPP_ENTERF(14321, 3);
	// void() ad_dknight_walk4 =[ $walk4,  ad_dknight_walk5 ] {ad_dk_walk(4);};
	QCPP_STATE(95.0f, G->ad_dknight_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(558644, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:252
void ad_dknight_walk5 ()
{
	QCPP_ENTERF(14322, 3);
	// void() ad_dknight_walk5 =[ $walk5,  ad_dknight_walk6 ] {ad_dk_walk(4);};
	QCPP_STATE(96.0f, G->ad_dknight_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(558648, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:253
void ad_dknight_walk6 ()
{
	QCPP_ENTERF(14323, 3);
	// void() ad_dknight_walk6 =[ $walk6,  ad_dknight_walk7 ] {ad_dk_walk(2);};
	QCPP_STATE(97.0f, G->ad_dknight_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(558652, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:254
void ad_dknight_walk7 ()
{
	QCPP_ENTERF(14324, 3);
	// void() ad_dknight_walk7 =[ $walk7,  ad_dknight_walk8 ] {ad_dk_walk(2);};
	QCPP_STATE(98.0f, G->ad_dknight_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(558656, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:255
void ad_dknight_walk8 ()
{
	QCPP_ENTERF(14325, 3);
	// void() ad_dknight_walk8 =[ $walk8,  ad_dknight_walk9 ] {ad_monster_footstep(ad_FALSE); ad_dk_walk(3);};
	QCPP_STATE(99.0f, G->ad_dknight_walk9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558660, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(558662, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:256
void ad_dknight_walk9 ()
{
	QCPP_ENTERF(14326, 3);
	// void() ad_dknight_walk9 =[ $walk9,  ad_dknight_walk10 ] {ad_dk_walk(3);};
	QCPP_STATE(100.0f, G->ad_dknight_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(558666, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:257
void ad_dknight_walk10 ()
{
	QCPP_ENTERF(14327, 3);
	// void() ad_dknight_walk10 =[ $walk10, ad_dknight_walk11 ] {ad_dk_walk(4);};
	QCPP_STATE(101.0f, G->ad_dknight_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(558670, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:258
void ad_dknight_walk11 ()
{
	QCPP_ENTERF(14328, 3);
	// void() ad_dknight_walk11 =[ $walk11, ad_dknight_walk12 ] {ad_dk_walk(3);};
	QCPP_STATE(102.0f, G->ad_dknight_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(558674, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:259
void ad_dknight_walk12 ()
{
	QCPP_ENTERF(14329, 3);
	// void() ad_dknight_walk12 =[ $walk12, ad_dknight_walk13 ] {ad_dk_walk(4);};
	QCPP_STATE(103.0f, G->ad_dknight_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(558678, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:260
void ad_dknight_walk13 ()
{
	QCPP_ENTERF(14330, 3);
	// void() ad_dknight_walk13 =[ $walk13, ad_dknight_walk14 ] {ad_dk_walk(6);};
	QCPP_STATE(104.0f, G->ad_dknight_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(558682, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:261
void ad_dknight_walk14 ()
{
	QCPP_ENTERF(14331, 3);
	// void() ad_dknight_walk14 =[ $walk14, ad_dknight_walk1 ] {ad_dk_walk(2);};
	QCPP_STATE(105.0f, G->ad_dknight_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(558686, 1, qct::ad_dk_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:264
void ad_dknight_run1 ()
{
	QCPP_ENTERF(14332, 2);
	// void() ad_dknight_run1 =[ $run1, ad_dknight_run2 ] {ad_monster_idle_sound();
	QCPP_STATE(106.0f, G->ad_dknight_run2);
	qc::ad_monster_idle_sound();
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (20); ad_CheckForCharge(); };
	QSETF(G->self, fld::ad_idlebusy, 558690, 0.0f);
	qc::ad_ai_run(20.0f);
	qc::ad_CheckForCharge();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:266
void ad_dknight_run2 ()
{
	QCPP_ENTERF(14333, 3);
	// void() ad_dknight_run2 =[ $run2, ad_dknight_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(107.0f, G->ad_dknight_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558698, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(558700, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:267
void ad_dknight_run3 ()
{
	QCPP_ENTERF(14334, 3);
	// void() ad_dknight_run3 =[ $run3, ad_dknight_run4 ] {ad_ai_run(16);};
	QCPP_STATE(108.0f, G->ad_dknight_run4);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(558704, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:268
void ad_dknight_run4 ()
{
	QCPP_ENTERF(14335, 3);
	// void() ad_dknight_run4 =[ $run4, ad_dknight_run5 ] {ad_ai_run(14);};
	QCPP_STATE(109.0f, G->ad_dknight_run5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(558708, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:269
void ad_dknight_run5 ()
{
	QCPP_ENTERF(14336, 3);
	// void() ad_dknight_run5 =[ $run5, ad_dknight_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(110.0f, G->ad_dknight_run6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558712, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(558714, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:270
void ad_dknight_run6 ()
{
	QCPP_ENTERF(14337, 3);
	// void() ad_dknight_run6 =[ $run6, ad_dknight_run1 ] {ad_ai_run(13);};
	QCPP_STATE(111.0f, G->ad_dknight_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(558718, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:278
void ad_dknight_char_a1 ()
{
	QCPP_ENTERF(14338, 3);
	// void() ad_dknight_char_a1 =[ $char_a1, ad_dknight_char_a2 ] {ad_ai_charge(20); ad_dknight_sword_sound();};
	QCPP_STATE(194.0f, G->ad_dknight_char_a2);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(558722, 1, qct::ad_ai_charge);
	QCPP_CALL(558723, 0, qct::ad_dknight_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:279
void ad_dknight_char_a2 ()
{
	QCPP_ENTERF(14339, 3);
	// void() ad_dknight_char_a2 =[ $char_a2, ad_dknight_char_a3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(25);ad_ai_melee(); };
	QCPP_STATE(195.0f, G->ad_dknight_char_a3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558727, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(558729, 1, qct::ad_ai_charge);
	QCPP_CALL(558730, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:280
void ad_dknight_char_a3 ()
{
	QCPP_ENTERF(14340, 3);
	// void() ad_dknight_char_a3 =[ $char_a3, ad_dknight_char_a4 ] {ad_ai_charge(18);ad_ai_melee(); };
	QCPP_STATE(196.0f, G->ad_dknight_char_a4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(558734, 1, qct::ad_ai_charge);
	QCPP_CALL(558735, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:281
void ad_dknight_char_a4 ()
{
	QCPP_ENTERF(14341, 3);
	// void() ad_dknight_char_a4 =[ $char_a4, ad_dknight_char_a5 ] {ad_ai_charge(16);};
	QCPP_STATE(197.0f, G->ad_dknight_char_a5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(558739, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:282
void ad_dknight_char_a5 ()
{
	QCPP_ENTERF(14342, 3);
	// void() ad_dknight_char_a5 =[ $char_a5, ad_dknight_char_a6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(14);};
	QCPP_STATE(198.0f, G->ad_dknight_char_a6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558743, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(558745, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:283
void ad_dknight_char_a6 ()
{
	QCPP_ENTERF(14343, 3);
	// void() ad_dknight_char_a6 =[ $char_a6, ad_dknight_char_a7 ] {ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(199.0f, G->ad_dknight_char_a7);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(558749, 1, qct::ad_ai_charge);
	QCPP_CALL(558750, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:284
void ad_dknight_char_a7 ()
{
	QCPP_ENTERF(14344, 3);
	// void() ad_dknight_char_a7 =[ $char_a7, ad_dknight_char_a8 ] {ad_ai_charge(21); ad_ai_melee(); ad_dknight_sword_sound();};
	QCPP_STATE(200.0f, G->ad_dknight_char_a8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(558754, 1, qct::ad_ai_charge);
	QCPP_CALL(558755, 0, qct::ad_ai_melee);
	QCPP_CALL(558756, 0, qct::ad_dknight_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:285
void ad_dknight_char_a8 ()
{
	QCPP_ENTERF(14345, 3);
	// void() ad_dknight_char_a8 =[ $char_a8, ad_dknight_char_a9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(13); ad_ai_melee();};
	QCPP_STATE(201.0f, G->ad_dknight_char_a9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558760, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(558762, 1, qct::ad_ai_charge);
	QCPP_CALL(558763, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:286
void ad_dknight_char_a9 ()
{
	QCPP_ENTERF(14346, 3);
	// void() ad_dknight_char_a9 =[ $char_a9, ad_dknight_char_a10 ] {ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(202.0f, G->ad_dknight_char_a10);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(558767, 1, qct::ad_ai_charge);
	QCPP_CALL(558768, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:287
void ad_dknight_char_a10 ()
{
	QCPP_ENTERF(14347, 3);
	// void() ad_dknight_char_a10=[ $char_a10, ad_dknight_char_a11 ] {ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(203.0f, G->ad_dknight_char_a11);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(558772, 1, qct::ad_ai_charge);
	QCPP_CALL(558773, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:288
void ad_dknight_char_a11 ()
{
	QCPP_ENTERF(14348, 3);
	// void() ad_dknight_char_a11=[ $char_a11, ad_dknight_char_a12 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(18);};
	QCPP_STATE(204.0f, G->ad_dknight_char_a12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558777, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(558779, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:289
void ad_dknight_char_a12 ()
{
	QCPP_ENTERF(14349, 3);
	// void() ad_dknight_char_a12=[ $char_a12, ad_dknight_run1 ] {ad_ai_charge(16);};
	QCPP_STATE(205.0f, G->ad_dknight_run1);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(558783, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:294
void ad_dknight_char_b1 ()
{
	QCPP_ENTERF(14350, 2);
	// void() ad_dknight_char_b1 =[ $char_b1, ad_dknight_char_b2 ] {
	QCPP_STATE(206.0f, G->ad_dknight_char_b2);
	// ad_CheckContinueCharge (); ad_ai_charge(23); ad_ai_melee(); ad_dknight_sword_sound();};
	QCPP_CALL(558786, 0, qct::ad_CheckContinueCharge);
	F(OFS_PARM0) = 23.0f;
	QCPP_CALL(558788, 1, qct::ad_ai_charge);
	QCPP_CALL(558789, 0, qct::ad_ai_melee);
	QCPP_CALL(558790, 0, qct::ad_dknight_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:296
void ad_dknight_char_b2 ()
{
	QCPP_ENTERF(14351, 3);
	// void() ad_dknight_char_b2 =[ $char_b2, ad_dknight_char_b3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(17); ad_ai_melee();};
	QCPP_STATE(207.0f, G->ad_dknight_char_b3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558794, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(558796, 1, qct::ad_ai_charge);
	QCPP_CALL(558797, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:297
void ad_dknight_char_b3 ()
{
	QCPP_ENTERF(14352, 3);
	// void() ad_dknight_char_b3 =[ $char_b3, ad_dknight_char_b4 ] {ad_ai_charge(12); ad_ai_melee();};
	QCPP_STATE(208.0f, G->ad_dknight_char_b4);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(558801, 1, qct::ad_ai_charge);
	QCPP_CALL(558802, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:298
void ad_dknight_char_b4 ()
{
	QCPP_ENTERF(14353, 3);
	// void() ad_dknight_char_b4 =[ $char_b4, ad_dknight_char_b5 ] {ad_ai_charge(22); ad_ai_melee();};
	QCPP_STATE(209.0f, G->ad_dknight_char_b5);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(558806, 1, qct::ad_ai_charge);
	QCPP_CALL(558807, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:299
void ad_dknight_char_b5 ()
{
	QCPP_ENTERF(14354, 3);
	// void() ad_dknight_char_b5 =[ $char_b5, ad_dknight_char_b6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(18); ad_ai_melee();};
	QCPP_STATE(210.0f, G->ad_dknight_char_b6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558811, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(558813, 1, qct::ad_ai_charge);
	QCPP_CALL(558814, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:300
void ad_dknight_char_b6 ()
{
	QCPP_ENTERF(14355, 3);
	// void() ad_dknight_char_b6 =[ $char_b6, ad_dknight_char_b1 ] {ad_ai_charge(8); ad_ai_melee();};
	QCPP_STATE(211.0f, G->ad_dknight_char_b1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(558818, 1, qct::ad_ai_charge);
	QCPP_CALL(558819, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:307
void ad_dknight_slice1 ()
{
	QCPP_ENTERF(14356, 3);
	// void() ad_dknight_slice1 =[ $slice2, ad_dknight_slice2 ] {ad_ai_charge(9);};
	QCPP_STATE(113.0f, G->ad_dknight_slice2);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(558823, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:308
void ad_dknight_slice2 ()
{
	QCPP_ENTERF(14357, 3);
	// void() ad_dknight_slice2 =[ $slice4, ad_dknight_slice3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(6);};
	QCPP_STATE(115.0f, G->ad_dknight_slice3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558827, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(558829, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:309
void ad_dknight_slice3 ()
{
	QCPP_ENTERF(14358, 3);
	// void() ad_dknight_slice3 =[ $slice5, ad_dknight_slice4 ] {ad_ai_charge(13);};
	QCPP_STATE(116.0f, G->ad_dknight_slice4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(558833, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:310
void ad_dknight_slice4 ()
{
	QCPP_ENTERF(14359, 3);
	// void() ad_dknight_slice4 =[ $slice6, ad_dknight_slice5 ] {ad_ai_charge(4); ad_dknight_sword_sound();};
	QCPP_STATE(117.0f, G->ad_dknight_slice5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(558837, 1, qct::ad_ai_charge);
	QCPP_CALL(558838, 0, qct::ad_dknight_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:311
void ad_dknight_slice5 ()
{
	QCPP_ENTERF(14360, 3);
	// void() ad_dknight_slice5 =[ $slice7, ad_dknight_slice6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(7); ad_ai_melee();};
	QCPP_STATE(118.0f, G->ad_dknight_slice6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558842, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(558844, 1, qct::ad_ai_charge);
	QCPP_CALL(558845, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:312
void ad_dknight_slice6 ()
{
	QCPP_ENTERF(14361, 3);
	// void() ad_dknight_slice6 =[ $slice8, ad_dknight_slice7 ] {ad_ai_charge(15); ad_ai_melee();};
	QCPP_STATE(119.0f, G->ad_dknight_slice7);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(558849, 1, qct::ad_ai_charge);
	QCPP_CALL(558850, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:313
void ad_dknight_slice7 ()
{
	QCPP_ENTERF(14362, 3);
	// void() ad_dknight_slice7 =[ $slice9, ad_dknight_slice8 ] {ad_ai_charge(8); ad_ai_melee();};
	QCPP_STATE(120.0f, G->ad_dknight_slice8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(558854, 1, qct::ad_ai_charge);
	QCPP_CALL(558855, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:314
void ad_dknight_slice8 ()
{
	QCPP_ENTERF(14363, 3);
	// void() ad_dknight_slice8 =[ $slice10, ad_dknight_slice9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(121.0f, G->ad_dknight_slice9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558859, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(558861, 1, qct::ad_ai_charge);
	QCPP_CALL(558862, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:315
void ad_dknight_slice9 ()
{
	QCPP_ENTERF(14364, 2);
	// void() ad_dknight_slice9 =[ $slice11, ad_dknight_slice10 ] {ad_ai_melee();};
	QCPP_STATE(122.0f, G->ad_dknight_slice10);
	QCPP_CALL(558865, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:316
void ad_dknight_slice10 ()
{
	QCPP_ENTERF(14365, 3);
	// void() ad_dknight_slice10 =[ $slice13, ad_dknight_slice11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(0);};
	QCPP_STATE(124.0f, G->ad_dknight_slice11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558869, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(558871, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:317
void ad_dknight_slice11 ()
{
	QCPP_ENTERF(14366, 3);
	// void() ad_dknight_slice11 =[ $slice14, ad_dknight_run1 ] {ad_ai_charge(3);};
	QCPP_STATE(125.0f, G->ad_dknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(558875, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:324
void ad_dknight_smash1 ()
{
	QCPP_ENTERF(14367, 3);
	// void() ad_dknight_smash1 =[ $smash2, ad_dknight_smash2 ] {ad_ai_charge(1);};
	QCPP_STATE(128.0f, G->ad_dknight_smash2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(558879, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:325
void ad_dknight_smash2 ()
{
	QCPP_ENTERF(14368, 3);
	// void() ad_dknight_smash2 =[ $smash3, ad_dknight_smash3 ] {ad_ai_charge(13);};
	QCPP_STATE(129.0f, G->ad_dknight_smash3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(558883, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:326
void ad_dknight_smash3 ()
{
	QCPP_ENTERF(14369, 3);
	// void() ad_dknight_smash3 =[ $smash4, ad_dknight_smash4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(9);};
	QCPP_STATE(130.0f, G->ad_dknight_smash4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558887, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(558889, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:327
void ad_dknight_smash4 ()
{
	QCPP_ENTERF(14370, 3);
	// void() ad_dknight_smash4 =[ $smash5, ad_dknight_smash5 ] {ad_ai_charge(11);ad_dknight_sword_sound();};
	QCPP_STATE(131.0f, G->ad_dknight_smash5);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(558893, 1, qct::ad_ai_charge);
	QCPP_CALL(558894, 0, qct::ad_dknight_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:328
void ad_dknight_smash5 ()
{
	QCPP_ENTERF(14371, 3);
	// void() ad_dknight_smash5 =[ $smash6, ad_dknight_smash6 ] {ad_ai_charge(10);};
	QCPP_STATE(132.0f, G->ad_dknight_smash6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(558898, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:329
void ad_dknight_smash6 ()
{
	QCPP_ENTERF(14372, 3);
	// void() ad_dknight_smash6 =[ $smash7, ad_dknight_smash7 ] {ad_ai_charge(7); ad_ai_melee();};
	QCPP_STATE(133.0f, G->ad_dknight_smash7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(558902, 1, qct::ad_ai_charge);
	QCPP_CALL(558903, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:330
void ad_dknight_smash7 ()
{
	QCPP_ENTERF(14373, 3);
	// void() ad_dknight_smash7 =[ $smash8, ad_dknight_smash8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(12); ad_ai_melee();};
	QCPP_STATE(134.0f, G->ad_dknight_smash8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558907, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(558909, 1, qct::ad_ai_charge);
	QCPP_CALL(558910, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:331
void ad_dknight_smash8 ()
{
	QCPP_ENTERF(14374, 3);
	// void() ad_dknight_smash8 =[ $smash9, ad_dknight_smash9 ] {ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(135.0f, G->ad_dknight_smash9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(558914, 1, qct::ad_ai_charge);
	QCPP_CALL(558915, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:332
void ad_dknight_smash9 ()
{
	QCPP_ENTERF(14375, 3);
	// void() ad_dknight_smash9 =[ $smash10, ad_dknight_smash10 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(136.0f, G->ad_dknight_smash10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(558919, 1, qct::ad_ai_charge);
	QCPP_CALL(558920, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:333
void ad_dknight_smash10 ()
{
	QCPP_ENTERF(14376, 3);
	// void() ad_dknight_smash10 =[ $smash12, ad_dknight_smash11 ] {ad_ai_charge(0);ad_ai_melee();};
	QCPP_STATE(138.0f, G->ad_dknight_smash11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(558924, 1, qct::ad_ai_charge);
	QCPP_CALL(558925, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:334
void ad_dknight_smash11 ()
{
	QCPP_ENTERF(14377, 3);
	// void() ad_dknight_smash11 =[ $smash13, ad_dknight_run1 ] {ad_ai_charge(0);};
	QCPP_STATE(139.0f, G->ad_dknight_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(558929, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:340
void ad_dknight_watk1 ()
{
	QCPP_ENTERF(14378, 3);
	// void() ad_dknight_watk1 =[ $w_attack1, ad_dknight_watk2 ] {ad_ai_charge(2);};
	QCPP_STATE(142.0f, G->ad_dknight_watk2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(558933, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:341
void ad_dknight_watk2 ()
{
	QCPP_ENTERF(14379, 3);
	// void() ad_dknight_watk2 =[ $w_attack2, ad_dknight_watk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(0);};
	QCPP_STATE(143.0f, G->ad_dknight_watk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558937, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(558939, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:342
void ad_dknight_watk3 ()
{
	QCPP_ENTERF(14380, 3);
	// void() ad_dknight_watk3 =[ $w_attack3, ad_dknight_watk4 ] {ad_ai_charge(0);};
	QCPP_STATE(144.0f, G->ad_dknight_watk4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(558943, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:343
void ad_dknight_watk4 ()
{
	QCPP_ENTERF(14381, 3);
	// void() ad_dknight_watk4 =[ $w_attack4, ad_dknight_watk5 ] {ad_ai_charge(0); ad_dknight_sword_sound();};
	QCPP_STATE(145.0f, G->ad_dknight_watk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(558947, 1, qct::ad_ai_charge);
	QCPP_CALL(558948, 0, qct::ad_dknight_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:344
void ad_dknight_watk5 ()
{
	QCPP_ENTERF(14382, 2);
	// void() ad_dknight_watk5 =[ $w_attack5, ad_dknight_watk6 ] {ad_ai_melee();};
	QCPP_STATE(146.0f, G->ad_dknight_watk6);
	QCPP_CALL(558951, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:345
void ad_dknight_watk6 ()
{
	QCPP_ENTERF(14383, 2);
	// void() ad_dknight_watk6 =[ $w_attack6, ad_dknight_watk7 ] {ad_ai_melee();};
	QCPP_STATE(147.0f, G->ad_dknight_watk7);
	QCPP_CALL(558954, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:346
void ad_dknight_watk7 ()
{
	QCPP_ENTERF(14384, 3);
	// void() ad_dknight_watk7 =[ $w_attack7, ad_dknight_watk8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1);};
	QCPP_STATE(148.0f, G->ad_dknight_watk8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(558958, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(558960, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:347
void ad_dknight_watk8 ()
{
	QCPP_ENTERF(14385, 3);
	// void() ad_dknight_watk8 =[ $w_attack8, ad_dknight_watk9 ] {ad_ai_charge(4);};
	QCPP_STATE(149.0f, G->ad_dknight_watk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(558964, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:348
void ad_dknight_watk9 ()
{
	QCPP_ENTERF(14386, 3);
	// void() ad_dknight_watk9 =[ $w_attack9, ad_dknight_watk10 ] {ad_ai_charge(5);};
	QCPP_STATE(150.0f, G->ad_dknight_watk10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(558968, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:349
void ad_dknight_watk10 ()
{
	QCPP_ENTERF(14387, 3);
	// void() ad_dknight_watk10 =[ $w_attack10, ad_dknight_watk11 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(151.0f, G->ad_dknight_watk11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(558972, 1, qct::ad_ai_charge);
	QCPP_CALL(558973, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:350
void ad_dknight_watk11 ()
{
	QCPP_ENTERF(14388, 3);
	// void() ad_dknight_watk11 =[ $w_attack11, ad_dknight_watk12 ] {ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(152.0f, G->ad_dknight_watk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(558977, 1, qct::ad_ai_charge);
	QCPP_CALL(558978, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:351
void ad_dknight_watk12 ()
{
	QCPP_ENTERF(14389, 3);
	// void() ad_dknight_watk12 =[ $w_attack12, ad_dknight_watk13 ] {ad_ai_charge(2); ad_ai_melee();};
	QCPP_STATE(153.0f, G->ad_dknight_watk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(558982, 1, qct::ad_ai_charge);
	QCPP_CALL(558983, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:352
void ad_dknight_watk13 ()
{
	QCPP_ENTERF(14390, 3);
	// void() ad_dknight_watk13 =[ $w_attack13, ad_dknight_watk14 ] {ad_ai_charge(0);};
	QCPP_STATE(154.0f, G->ad_dknight_watk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(558987, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:353
void ad_dknight_watk14 ()
{
	QCPP_ENTERF(14391, 3);
	// void() ad_dknight_watk14 =[ $w_attack14, ad_dknight_watk15 ] {ad_ai_charge(0);};
	QCPP_STATE(155.0f, G->ad_dknight_watk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(558991, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:354
void ad_dknight_watk15 ()
{
	QCPP_ENTERF(14392, 3);
	// void() ad_dknight_watk15 =[ $w_attack15, ad_dknight_watk16 ] {ad_ai_charge(0); ad_dknight_sword_sound();};
	QCPP_STATE(156.0f, G->ad_dknight_watk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(558995, 1, qct::ad_ai_charge);
	QCPP_CALL(558996, 0, qct::ad_dknight_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:355
void ad_dknight_watk16 ()
{
	QCPP_ENTERF(14393, 3);
	// void() ad_dknight_watk16 =[ $w_attack16, ad_dknight_watk17 ] {ad_ai_charge(1);};
	QCPP_STATE(157.0f, G->ad_dknight_watk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(559000, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:356
void ad_dknight_watk17 ()
{
	QCPP_ENTERF(14394, 3);
	// void() ad_dknight_watk17 =[ $w_attack17, ad_dknight_watk18 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1); ad_ai_melee();};
	QCPP_STATE(158.0f, G->ad_dknight_watk18);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(559004, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(559006, 1, qct::ad_ai_charge);
	QCPP_CALL(559007, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:357
void ad_dknight_watk18 ()
{
	QCPP_ENTERF(14395, 3);
	// void() ad_dknight_watk18 =[ $w_attack18, ad_dknight_watk19 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(159.0f, G->ad_dknight_watk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(559011, 1, qct::ad_ai_charge);
	QCPP_CALL(559012, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:358
void ad_dknight_watk19 ()
{
	QCPP_ENTERF(14396, 3);
	// void() ad_dknight_watk19 =[ $w_attack19, ad_dknight_watk20 ] {ad_ai_charge(4); ad_ai_melee();};
	QCPP_STATE(160.0f, G->ad_dknight_watk20);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(559016, 1, qct::ad_ai_charge);
	QCPP_CALL(559017, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:359
void ad_dknight_watk20 ()
{
	QCPP_ENTERF(14397, 3);
	// void() ad_dknight_watk20 =[ $w_attack20, ad_dknight_watk21 ] {ad_ai_charge(6);};
	QCPP_STATE(161.0f, G->ad_dknight_watk21);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(559021, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:360
void ad_dknight_watk21 ()
{
	QCPP_ENTERF(14398, 3);
	// void() ad_dknight_watk21 =[ $w_attack21, ad_dknight_watk22 ] {ad_ai_charge(7);};
	QCPP_STATE(162.0f, G->ad_dknight_watk22);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(559025, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:361
void ad_dknight_watk22 ()
{
	QCPP_ENTERF(14399, 3);
	// void() ad_dknight_watk22 =[ $w_attack22, ad_dknight_run1 ] {ad_ai_charge(3);};
	QCPP_STATE(163.0f, G->ad_dknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(559029, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:371
void ad_dknight_melee ()
{
	QCPP_ENTERF(14400, 7);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	QSETF(G->self, fld::ad_meleeattack, 559033, E(G->self)->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_dknight_slice1 ();
	if (E(G->self)->ad_meleeattack == 1.0f)
	{
		qc::ad_dknight_slice1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_meleeattack == 2) ad_dknight_smash1 ();
	if (E(G->self)->ad_meleeattack == 2.0f)
	{
		qc::ad_dknight_smash1();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_dknight_watk1 ();
	qc::ad_dknight_watk1();
	// self.ad_meleeattack = 0;
	QSETF(G->self, fld::ad_meleeattack, 559046, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:386
void ad_dknight_magicc1 ()
{
	QCPP_ENTERF(14401, 2);
	// void() ad_dknight_magicc1 =[ $magicc2, ad_dknight_magicc2 ] {ad_ai_face();};
	QCPP_STATE(165.0f, G->ad_dknight_magicc2);
	QCPP_CALL(559050, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:387
void ad_dknight_magicc2 ()
{
	QCPP_ENTERF(14402, 2);
	// void() ad_dknight_magicc2 =[ $magicc3, ad_dknight_magicc3 ] {ad_ai_face();};
	QCPP_STATE(166.0f, G->ad_dknight_magicc3);
	QCPP_CALL(559053, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:388
void ad_dknight_magicc3 ()
{
	QCPP_ENTERF(14403, 2);
	// void() ad_dknight_magicc3 =[ $magicc4, ad_dknight_magicc4 ] {ad_ai_face();};
	QCPP_STATE(167.0f, G->ad_dknight_magicc4);
	QCPP_CALL(559056, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:389
void ad_dknight_magicc4 ()
{
	QCPP_ENTERF(14404, 2);
	// void() ad_dknight_magicc4 =[ $magicc5, ad_dknight_magicc5 ] {ad_ai_face();};
	QCPP_STATE(168.0f, G->ad_dknight_magicc5);
	QCPP_CALL(559059, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:390
void ad_dknight_magicc5 ()
{
	QCPP_ENTERF(14405, 2);
	// void() ad_dknight_magicc5 =[ $magicc6, ad_dknight_magicc6 ] {ad_ai_face();};
	QCPP_STATE(169.0f, G->ad_dknight_magicc6);
	QCPP_CALL(559062, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:391
void ad_dknight_magicc6 ()
{
	QCPP_ENTERF(14406, 4);
	bool t0;
	// void() ad_dknight_magicc6 =[ $magicc7, ad_dknight_magicc7 ] {
	QCPP_STATE(170.0f, G->ad_dknight_magicc7);
	// if (VR_AimCone_Wait(ad_dknight_magicc6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_dknight_magicc6, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot(-2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:394
void ad_dknight_magicc7 ()
{
	QCPP_ENTERF(14407, 3);
	// void() ad_dknight_magicc7 =[ $magicc8, ad_dknight_magicc8 ] {ad_hknight_shot(-1);};
	QCPP_STATE(171.0f, G->ad_dknight_magicc8);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(559076, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:395
void ad_dknight_magicc8 ()
{
	QCPP_ENTERF(14408, 3);
	// void() ad_dknight_magicc8 =[ $magicc9, ad_dknight_magicc9 ] {ad_hknight_shot(0);};
	QCPP_STATE(172.0f, G->ad_dknight_magicc9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(559080, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:396
void ad_dknight_magicc9 ()
{
	QCPP_ENTERF(14409, 3);
	// void() ad_dknight_magicc9 =[ $magicc11, ad_dknight_magicc10] {ad_hknight_shot(1);};
	QCPP_STATE(174.0f, G->ad_dknight_magicc10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(559084, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:397
void ad_dknight_magicc10 ()
{
	QCPP_ENTERF(14410, 3);
	// void() ad_dknight_magicc10 =[ $magicc12, ad_dknight_magicc11] {ad_hknight_shot(2);};
	QCPP_STATE(175.0f, G->ad_dknight_magicc11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(559088, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:398
void ad_dknight_magicc11 ()
{
	QCPP_ENTERF(14411, 3);
	// void() ad_dknight_magicc11 =[ $magicc13, ad_dknight_run1] {ad_hknight_shot(3);};
	QCPP_STATE(176.0f, G->ad_dknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(559092, 1, qct::ad_hknight_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:401
void ad_dknight_painA1 ()
{
	QCPP_ENTERF(14412, 2);
	// void() ad_dknight_painA1 =[ $painA1,  ad_dknight_painA2 ] {};
	QCPP_STATE(178.0f, G->ad_dknight_painA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:402
void ad_dknight_painA2 ()
{
	QCPP_ENTERF(14413, 2);
	// void() ad_dknight_painA2 =[ $painA2,  ad_dknight_painA3 ] {};
	QCPP_STATE(179.0f, G->ad_dknight_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:403
void ad_dknight_painA3 ()
{
	QCPP_ENTERF(14414, 2);
	// void() ad_dknight_painA3 =[ $painA3,  ad_dknight_painA4 ] {};
	QCPP_STATE(180.0f, G->ad_dknight_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:404
void ad_dknight_painA4 ()
{
	QCPP_ENTERF(14415, 2);
	// void() ad_dknight_painA4 =[ $painA4,  ad_dknight_painA5 ] {};
	QCPP_STATE(181.0f, G->ad_dknight_painA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:405
void ad_dknight_painA5 ()
{
	QCPP_ENTERF(14416, 2);
	// void() ad_dknight_painA5 =[ $painA5,  ad_dknight_run1 ] {};
	QCPP_STATE(182.0f, G->ad_dknight_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:408
void ad_dknight_painD1 ()
{
	QCPP_ENTERF(14417, 2);
	// void() ad_dknight_painD1 =[ $painD1,  ad_dknight_painD2 ] {};
	QCPP_STATE(183.0f, G->ad_dknight_painD2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:409
void ad_dknight_painD2 ()
{
	QCPP_ENTERF(14418, 2);
	// void() ad_dknight_painD2 =[ $painD2,  ad_dknight_painD3 ] {};
	QCPP_STATE(184.0f, G->ad_dknight_painD3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:410
void ad_dknight_painD3 ()
{
	QCPP_ENTERF(14419, 2);
	// void() ad_dknight_painD3 =[ $painD3,  ad_dknight_painD4 ] {};
	QCPP_STATE(185.0f, G->ad_dknight_painD4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:411
void ad_dknight_painD4 ()
{
	QCPP_ENTERF(14420, 3);
	// void() ad_dknight_painD4 =[ $painD4,  ad_dknight_painD5 ] {ad_monster_footstep(ad_FALSE); };
	QCPP_STATE(186.0f, G->ad_dknight_painD5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(559112, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:412
void ad_dknight_painD5 ()
{
	QCPP_ENTERF(14421, 2);
	// void() ad_dknight_painD5 =[ $painD5,  ad_dknight_painD6 ] {};
	QCPP_STATE(187.0f, G->ad_dknight_painD6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:413
void ad_dknight_painD6 ()
{
	QCPP_ENTERF(14422, 2);
	// void() ad_dknight_painD6 =[ $painD6,  ad_dknight_painD7 ] {};
	QCPP_STATE(188.0f, G->ad_dknight_painD7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:414
void ad_dknight_painD7 ()
{
	QCPP_ENTERF(14423, 2);
	// void() ad_dknight_painD7 =[ $painD7,  ad_dknight_painD8 ] {};
	QCPP_STATE(189.0f, G->ad_dknight_painD8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:415
void ad_dknight_painD8 ()
{
	QCPP_ENTERF(14424, 3);
	// void() ad_dknight_painD8 =[ $painD8,  ad_dknight_painD9 ] {ad_monster_footstep(ad_FALSE); };
	QCPP_STATE(190.0f, G->ad_dknight_painD9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(559122, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:416
void ad_dknight_painD9 ()
{
	QCPP_ENTERF(14425, 2);
	// void() ad_dknight_painD9 =[ $painD9,  ad_dknight_painD10 ] {};
	QCPP_STATE(191.0f, G->ad_dknight_painD10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:417
void ad_dknight_painD10 ()
{
	QCPP_ENTERF(14426, 2);
	// void() ad_dknight_painD10 =[ $painD10,  ad_dknight_painD11 ] {};
	QCPP_STATE(192.0f, G->ad_dknight_painD11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:418
void ad_dknight_painD11 ()
{
	QCPP_ENTERF(14427, 2);
	// void() ad_dknight_painD11 =[ $painD11,  ad_dknight_run1 ] {};
	QCPP_STATE(193.0f, G->ad_dknight_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:422
void ad_dknight_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(14428, 4);
	float t0;
	// if (self.spawnflags & ad_MON_GHOST_ONLY) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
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
			// if (random() < 0.85) ad_dknight_painA1 (); // classic, body recoil
			t0 = qbi::random() < 0.850000024f;
			if (QI(t0))
			{
				qc::ad_dknight_painA1();
				// else {
				goto s559169;
			}
			// ad_dknight_painD1 ();    // Cool stumble, hand over mouth
			qc::ad_dknight_painD1();
			// self.ad_pain_finished = time + 2; // long animation
			QSETF(G->self, fld::ad_pain_finished, 559157, G->time + 2.0f);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.1;
			QSETF(G->self, fld::ad_pain_finished, 559164, G->time + 1.10000002f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 559166, 0.0f);
			// ad_dknight_painD1 ();
			qc::ad_dknight_painD1();
		}
		// };
	}
s559169:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:449
void ad_dknight_die1 ()
{
	QCPP_ENTERF(14429, 3);
	// void() ad_dknight_die1 =[ $death1, ad_dknight_die2 ] {ad_ai_forward(10);};
	QCPP_STATE(212.0f, G->ad_dknight_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(559172, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:450
void ad_dknight_die2 ()
{
	QCPP_ENTERF(14430, 2);
	// void() ad_dknight_die2 =[ $death2, ad_dknight_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	QCPP_STATE(213.0f, G->ad_dknight_die3);
	QCPP_CALL(559175, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(559177, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:451
void ad_dknight_die3 ()
{
	QCPP_ENTERF(14431, 2);
	// void() ad_dknight_die3 =[ $death3, ad_dknight_die4 ] {ad_monster_check_gib();
	QCPP_STATE(214.0f, G->ad_dknight_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	QSETF(G->self, fld::solid, 559181, 0.0f);
	qc::ad_ai_forward(7.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:453
void ad_dknight_die4 ()
{
	QCPP_ENTERF(14432, 2);
	// void() ad_dknight_die4 =[ $death4, ad_dknight_die5 ] {};
	QCPP_STATE(215.0f, G->ad_dknight_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:454
void ad_dknight_die5 ()
{
	QCPP_ENTERF(14433, 2);
	// void() ad_dknight_die5 =[ $death5, ad_dknight_die6 ] {};
	QCPP_STATE(216.0f, G->ad_dknight_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:455
void ad_dknight_die6 ()
{
	QCPP_ENTERF(14434, 7);
	// void() ad_dknight_die6 =[ $death6, ad_dknight_die7 ] {
	QCPP_STATE(217.0f, G->ad_dknight_die7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALA;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(559196, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:457
void ad_dknight_die7 ()
{
	QCPP_ENTERF(14435, 2);
	// void() ad_dknight_die7 =[ $death7, ad_dknight_die8 ] {};
	QCPP_STATE(218.0f, G->ad_dknight_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:458
void ad_dknight_die8 ()
{
	QCPP_ENTERF(14436, 3);
	// void() ad_dknight_die8 =[ $death8, ad_dknight_die9 ] {ad_ai_forward(10);};
	QCPP_STATE(219.0f, G->ad_dknight_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(559202, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:459
void ad_dknight_die9 ()
{
	QCPP_ENTERF(14437, 3);
	// void() ad_dknight_die9 =[ $death9, ad_dknight_die10 ] {ad_ai_forward(11);};
	QCPP_STATE(220.0f, G->ad_dknight_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(559206, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:460
void ad_dknight_die10 ()
{
	QCPP_ENTERF(14438, 2);
	// void() ad_dknight_die10 =[ $death10, ad_dknight_die11 ] {};
	QCPP_STATE(221.0f, G->ad_dknight_die11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:461
void ad_dknight_die11 ()
{
	QCPP_ENTERF(14439, 2);
	// void() ad_dknight_die11 =[ $death11, ad_dknight_die12 ] {ad_monster_death_postcheck();};
	QCPP_STATE(222.0f, G->ad_dknight_die12);
	QCPP_CALL(559211, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:462
void ad_dknight_die12 ()
{
	QCPP_ENTERF(14440, 2);
	// void() ad_dknight_die12 =[ $death12, ad_dknight_die12 ] {ad_monster_deadbody_check();};
	QCPP_STATE(223.0f, G->ad_dknight_die12);
	QCPP_CALL(559214, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:465
void ad_dknight_dieb1 ()
{
	QCPP_ENTERF(14441, 2);
	// void() ad_dknight_dieb1 =[ $deathb1, ad_dknight_dieb2 ] {};
	QCPP_STATE(224.0f, G->ad_dknight_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:466
void ad_dknight_dieb2 ()
{
	QCPP_ENTERF(14442, 2);
	// void() ad_dknight_dieb2 =[ $deathb2, ad_dknight_dieb3 ] {ad_monster_check_gib();};
	QCPP_STATE(225.0f, G->ad_dknight_dieb3);
	QCPP_CALL(559219, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:467
void ad_dknight_dieb3 ()
{
	QCPP_ENTERF(14443, 2);
	// void() ad_dknight_dieb3 =[ $deathb3, ad_dknight_dieb4 ] {ad_monster_check_gib();
	QCPP_STATE(226.0f, G->ad_dknight_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 559223, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:469
void ad_dknight_dieb4 ()
{
	QCPP_ENTERF(14444, 2);
	// void() ad_dknight_dieb4 =[ $deathb4, ad_dknight_dieb5 ] {};
	QCPP_STATE(227.0f, G->ad_dknight_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:470
void ad_dknight_dieb5 ()
{
	QCPP_ENTERF(14445, 2);
	// void() ad_dknight_dieb5 =[ $deathb5, ad_dknight_dieb6 ] {};
	QCPP_STATE(228.0f, G->ad_dknight_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:471
void ad_dknight_dieb6 ()
{
	QCPP_ENTERF(14446, 2);
	// void() ad_dknight_dieb6 =[ $deathb6, ad_dknight_dieb7 ] {};
	QCPP_STATE(229.0f, G->ad_dknight_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:472
void ad_dknight_dieb7 ()
{
	QCPP_ENTERF(14447, 2);
	// void() ad_dknight_dieb7 =[ $deathb7, ad_dknight_dieb8 ] {};
	QCPP_STATE(230.0f, G->ad_dknight_dieb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:473
void ad_dknight_dieb8 ()
{
	QCPP_ENTERF(14448, 2);
	// void() ad_dknight_dieb8 =[ $deathb8, ad_dknight_dieb9 ] {};
	QCPP_STATE(231.0f, G->ad_dknight_dieb9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:474
void ad_dknight_dieb9 ()
{
	QCPP_ENTERF(14449, 7);
	// void() ad_dknight_dieb9 =[ $deathb9, ad_dknight_dieb10 ] {
	QCPP_STATE(232.0f, G->ad_dknight_dieb10);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALB;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(559242, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:476
void ad_dknight_dieb10 ()
{
	QCPP_ENTERF(14450, 2);
	// void() ad_dknight_dieb10 =[ $deathb10, ad_dknight_dieb11 ] {};
	QCPP_STATE(233.0f, G->ad_dknight_dieb11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:477
void ad_dknight_dieb11 ()
{
	QCPP_ENTERF(14451, 2);
	// void() ad_dknight_dieb11 =[ $deathb11, ad_dknight_dieb12 ] {};
	QCPP_STATE(234.0f, G->ad_dknight_dieb12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:478
void ad_dknight_dieb12 ()
{
	QCPP_ENTERF(14452, 2);
	// void() ad_dknight_dieb12 =[ $deathb12, ad_dknight_dieb13 ] {};
	QCPP_STATE(235.0f, G->ad_dknight_dieb13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:479
void ad_dknight_dieb13 ()
{
	QCPP_ENTERF(14453, 2);
	// void() ad_dknight_dieb13 =[ $deathb13, ad_dknight_dieb14 ] {};
	QCPP_STATE(236.0f, G->ad_dknight_dieb14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:480
void ad_dknight_dieb14 ()
{
	QCPP_ENTERF(14454, 2);
	// void() ad_dknight_dieb14 =[ $deathb14, ad_dknight_dieb15 ] {};
	QCPP_STATE(237.0f, G->ad_dknight_dieb15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:481
void ad_dknight_dieb15 ()
{
	QCPP_ENTERF(14455, 2);
	// void() ad_dknight_dieb15 =[ $deathb15, ad_dknight_dieb16 ] {};
	QCPP_STATE(238.0f, G->ad_dknight_dieb16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:482
void ad_dknight_dieb16 ()
{
	QCPP_ENTERF(14456, 2);
	// void() ad_dknight_dieb16 =[ $deathb16, ad_dknight_dieb17 ] {};
	QCPP_STATE(239.0f, G->ad_dknight_dieb17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:483
void ad_dknight_dieb17 ()
{
	QCPP_ENTERF(14457, 2);
	// void() ad_dknight_dieb17 =[ $deathb17, ad_dknight_dieb18 ] {};
	QCPP_STATE(240.0f, G->ad_dknight_dieb18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:484
void ad_dknight_dieb18 ()
{
	QCPP_ENTERF(14458, 2);
	// void() ad_dknight_dieb18 =[ $deathb18, ad_dknight_dieb19 ] {};
	QCPP_STATE(241.0f, G->ad_dknight_dieb19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:485
void ad_dknight_dieb19 ()
{
	QCPP_ENTERF(14459, 2);
	// void() ad_dknight_dieb19 =[ $deathb19, ad_dknight_dieb20 ] {ad_monster_death_postcheck();};
	QCPP_STATE(242.0f, G->ad_dknight_dieb20);
	QCPP_CALL(559263, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:486
void ad_dknight_dieb20 ()
{
	QCPP_ENTERF(14460, 2);
	// void() ad_dknight_dieb20 =[ $deathb20, ad_dknight_dieb20 ] {ad_monster_deadbody_check();};
	QCPP_STATE(243.0f, G->ad_dknight_dieb20);
	QCPP_CALL(559266, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:490
void ad_dknight_die ()
{
	QCPP_ENTERF(14461, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dknight_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_dknight_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_dknight_dieb1 ();
		qc::ad_dknight_dieb1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:506
void ad_dknight_ghostnull ()
{
	QCPP_ENTERF(14462, 1);
	// void() ad_dknight_ghostnull = {};
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:509
void ad_dknight_ghost_glow ()
{
	QCPP_ENTERF(14463, 2);
	int t0;
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.frame = self.frame;
		QSETF(E(G->self)->ad_attachment, fld::frame, 559289, E(G->self)->frame);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// if (random() < 0.5) self.ad_attachment.alpha = 0.02;
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			QSETF(E(G->self)->ad_attachment, fld::alpha, 559298, 0.0199999996f);
			// else self.ad_attachment.alpha = 0.05;
		}
		else
		{
			QSETF(E(G->self)->ad_attachment, fld::alpha, 559302, 0.0500000007f);
			// self.ad_attachment.angles = self.angles;
		}
		QSETV3(E(G->self)->ad_attachment, fld::angles, 559306, E(G->self)->angles);
		// self.ad_attachment.velocity = self.velocity;
		QSETV3(E(G->self)->ad_attachment, fld::velocity, 559310, E(G->self)->velocity);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:521
void ad_dknight_ghost_particle ()
{
	QCPP_ENTERF(14464, 1);
	float t0;
	int t1;
	// self.alpha = 0.5 + (0.1*random());
	t0 = 0.100000001f * qbi::random();
	QSETF(G->self, fld::alpha, 559316, 0.5f + t0);
	// self.pos1 = '0 0 0';
	QSETV3(G->self, fld::pos1, 559318, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.pos1_x = ad_crandom()*16;
	t0 = qc::ad_crandom() * 16.0f;
	QSETF(G->self, fld::pos1, 559322, t0);
	// self.pos1_y = ad_crandom()*16;
	t0 = qc::ad_crandom() * 16.0f;
	QSETF(G->self, fld::pos1_y, 559326, t0);
	// self.pos1_z = ad_crandom()*24;
	t0 = qc::ad_crandom() * 24.0f;
	QSETF(G->self, fld::pos1_z, 559330, t0);
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// ad_particle_explode(self.origin+self.pos1, 2, 1, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_LOSTUP);
		qc::ad_particle_explode(E(G->self)->origin + E(G->self)->pos1, 2.0f, 1.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_HANDSTRACKED_);
	}
	// if (self.ad_idletimer < time) {
	if (E(G->self)->ad_idletimer < G->time)
	{
		// self.ad_idletimer = time + 7 + (random() * 3);
		t0 = G->time + 7.0f;
		t1 = QI(qbi::random() * 3.0f);
		t0 = t0 + QF(t1);
		QSETF(G->self, fld::ad_idletimer, 559350, t0);
		// self.lefty = 1 - self.lefty;
		QSETF(G->self, fld::lefty, 559354, 1.0f - E(G->self)->lefty);
		// if (self.lefty) sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
		if (E(G->self)->lefty != 0.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_idle_sound)), 1.0f, G->TRUE_);
			// };
			QCPP_LEAVE(); return;
		}
		// else sound (self, ad_CHAN_VOICE, self.ad_idle_sound2, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_idle_sound2)), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:539
void ad_dknight_ghost_use ()
{
	QCPP_ENTERF(14465, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.ad_estate == ad_ESTATE_ON && self.ad_target2 != "") {
	t0 = E(G->self)->ad_estate == G->TRUE_;
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// self.target = self.ad_target2;
		QSETI(G->self, fld::target, 559381, E(G->self)->ad_target2);
		// self.ad_target2 = "";
		QSETI(G->self, fld::ad_target2, 559383, QSTR(53425, ""));
		// self.ad_estate = ad_ESTATE_OFF;
		QSETF(G->self, fld::ad_estate, 559385, G->VR_ATT_DAGGER_);
	}
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:552
void ad_dknight_ghost_fade ()
{
	QCPP_ENTERF(14466, 3);
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.alpha = self.alpha - ad_FADEMODEL_TIME;
	QSETF(G->self, fld::alpha, 559396, E(G->self)->alpha - G->ad_FADEMODEL_TIME);
	// if (self.alpha <= 0) setmodel (self, "");
	if (E(G->self)->alpha <= 0.0f)
	{
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// };
		QCPP_LEAVE(); return;
	}
	// else self.nextthink = time + ad_FADEMODEL_TIME;
	QSETF(G->self, fld::nextthink, 559406, G->time + G->ad_FADEMODEL_TIME);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:560
void ad_dknight_ghost_off ()
{
	QCPP_ENTERF(14467, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 559413, G->VR_ATT_DAGGER_);
	// ad_particle_explode(self.origin+'0 0 -20', 75, 2, ad_PARTICLE_BURST_FIRE, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode(E(G->self)->origin + glm::vec3(0.0f, 0.0f, -20.0f), 75.0f, 2.0f, G->FL_MONSTER_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// self.flags = self.effects = 0;  // Always reset
	QSETF(G->self, fld::effects, 559422, 0.0f);
	QSETF(G->self, fld::flags, 559424, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;  // No pain/death triggers
	QSETF(G->self, fld::takedamage, 559426, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Stationary
	QSETF(G->self, fld::movetype, 559428, 0.0f);
	// self.solid = ad_SOLID_NOT;    // no world interaction
	QSETF(G->self, fld::solid, 559430, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);  // No size, no impact
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.velocity = self.avelocity = '0 0 0'; // Reset velocity
	QSETV3(G->self, fld::avelocity, 559436, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 559438, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE; // Stationary
		QSETF(E(G->self)->ad_attachment, fld::movetype, 559443, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;   // no world interaction
		QSETF(E(G->self)->ad_attachment, fld::solid, 559446, 0.0f);
		// setmodel(self.ad_attachment,"");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.velocity = '0 0 0';
		QSETV3(E(G->self)->ad_attachment, fld::velocity, 559452, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// self.think = ad_dknight_ghost_fade;
	QSETI(G->self, fld::think, 559460, G->ad_dknight_ghost_fade);
	// self.nextthink = time + ad_FADEMODEL_TIME;
	QSETF(G->self, fld::nextthink, 559463, G->time + G->ad_FADEMODEL_TIME);
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:584
void ad_dknight_ghost_on ()
{
	QCPP_ENTERF(14468, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 559470, G->TRUE_);
	// ad_particle_explode(self.origin, 30, 2, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode(E(G->self)->origin, 30.0f, 2.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// self.flags = self.effects = 0;  // Always reset
	QSETF(G->self, fld::effects, 559478, 0.0f);
	QSETF(G->self, fld::flags, 559480, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;  // No pain/death triggers
	QSETF(G->self, fld::takedamage, 559482, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Regular walking
	QSETF(G->self, fld::movetype, 559484, 0.0f);
	// self.solid = ad_SOLID_NOT;    // no world interaction
	QSETF(G->self, fld::solid, 559486, 0.0f);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// if (self.ad_exactskin) self.skin = self.ad_exactskin;
	if (E(G->self)->ad_exactskin != 0.0f)
	{
		QSETF(G->self, fld::skin, 559495, E(G->self)->ad_exactskin);
	}
	// if (ad_CheckZeroVector(self.ad_bbmins)) ad_monster_bbox();
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f;
	if (QI(t0))
	{
		qc::ad_monster_bbox();
	}
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.velocity = self.avelocity = '0 0 0'; // Reset velocity
	QSETV3(G->self, fld::avelocity, 559506, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 559508, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (!self.ad_attachment) self.ad_attachment = spawn();
	if (!E(G->self)->ad_attachment)
	{
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 559513, I(OFS_RETURN));
	}
	// self.ad_attachment.movetype = ad_MOVETYPE_NOCLIP; // No movement
	QSETF(E(G->self)->ad_attachment, fld::movetype, 559516, G->FL_CLIENT_);
	// self.ad_attachment.solid = ad_SOLID_NOT;   // no world interaction
	QSETF(E(G->self)->ad_attachment, fld::solid, 559519, 0.0f);
	// setmodel(self.ad_attachment, self.ad_headmdl);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(G->self)->ad_headmdl));
	// setsize(self.ad_attachment,ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.ad_movetarget = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::ad_movetarget, 559538, I(OFS_RETURN));
		// if (self.ad_movetarget) {
		if (E(G->self)->ad_movetarget)
		{
			// if (self.ad_movetarget.ad_classtype == ad_CT_PATHCORNER) {
			if (E(E(G->self)->ad_movetarget)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
			{
				// self.goalentity = self.ad_movetarget;
				QSETI(G->self, fld::goalentity, 559547, E(G->self)->ad_movetarget);
				// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
				QBUILTIN(qb::vectoyaw, E(E(G->self)->goalentity)->origin - E(G->self)->origin);
				QSETF(G->self, fld::ideal_yaw, 559554, F(OFS_RETURN));
				// self.ad_th_walk();
				QCALLD(E(G->self)->ad_th_walk);
				// return;
				QCPP_LEAVE(); return;
			}
			// self.ad_movetarget = self.goalentity = world;
		}
	}
	QSETI(G->self, fld::goalentity, 559559, G->world);
	QSETI(G->self, fld::ad_movetarget, 559561, G->world);
	// self.ad_th_stand();
	QCALLD(E(G->self)->ad_th_stand);
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:627
void ad_dknight_sword_sound ()
{
	QCPP_ENTERF(14469, 1);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 559567, F(OFS_RETURN));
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

// ad/ad_mon_dknight.qc:639
void ad_monster_dknight ()
{
	QCPP_ENTERF(14470, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_dknight.mdl";   // New Hell Knight
	QSETI(G->self, fld::mdl, 559610, QSTR(68453, "progs/mon_dknight.mdl"));
	// self.ad_headmdl = "progs/h_dknight.mdl";
	QSETI(G->self, fld::ad_headmdl, 559612, QSTR(58022, "progs/h_dknight.mdl"));
	// self.ad_gib1mdl = "progs/w_dknightsword.mdl"; // Unique sword
	QSETI(G->self, fld::ad_gib1mdl, 559614, QSTR(68454, "progs/w_dknightsword.mdl"));
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	QSETI(G->self, fld::ad_gib2mdl, 559616, QSTR(68455, "progs/gib_knfoot_l.mdl"));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	QSETI(G->self, fld::ad_gib3mdl, 559618, QSTR(68456, "progs/gib_knfoot_r.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_HKN);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_HKN);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 559632, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib2mdl, 559637, QSTR(53425, ""));
	}
	// if (random() < 0.5) self.ad_gib3mdl = "";
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib3mdl, 559642, QSTR(53425, ""));
	}
	// self.ad_idle_sound = "hknight/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 559644, QSTR(55566, "hknight/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("hknight/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55561, "hknight/attack1.wav"));
	// precache_sound ("hknight/hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55564, "hknight/hit.wav"));
	// self.ad_sight_sound = "hknight/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 559652, QSTR(53639, "hknight/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.ad_pain_sound = "hknight/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 559656, QSTR(55563, "hknight/pain1.wav"));
	// self.ad_death_sound = "hknight/death1.wav";
	QSETI(G->self, fld::ad_death_sound, 559658, QSTR(55562, "hknight/death1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 559676, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_HKNGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_HKNGRN);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 559680, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 559682, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 559687, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 250;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 559692, 250.0f);
	}
	// self.ad_gibhealth = -40;
	QSETF(G->self, fld::ad_gibhealth, 559694, -40.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 559696, 0.0f);
	// self.ad_pain_flinch = 40;
	QSETF(G->self, fld::ad_pain_flinch, 559698, 40.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 559700, G->TRUE_);
	// self.ad_pain_timeout = 1.5;   // Higher than a knight
	QSETF(G->self, fld::ad_pain_timeout, 559702, 1.5f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;
	QSETF(G->self, fld::ad_steptype, 559704, G->AID_LAVA_NAILS_);
	// self.ad_deathstring = " was cleaved by a Death Knight\n";
	QSETI(G->self, fld::ad_deathstring, 559706, QSTR(68972, " was cleaved by a Death Knight\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 559708, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 559710, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 559712, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 559714, 0.0f);
	// self.ad_meleeattack = rint(random()*3);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
	QSETF(G->self, fld::ad_meleeattack, 559719, F(OFS_RETURN));
	// self.ad_classtype = ad_CT_MONDKNIGHT;
	QSETF(G->self, fld::ad_classtype, 559721, G->ad_CT_MONDKNIGHT);
	// self.ad_classgroup = ad_CG_DKNIGHT;
	QSETF(G->self, fld::ad_classgroup, 559723, G->ad_CG_DKNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 559725, G->TRUE_);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// self.ad_headmdl = "progs/mon_dknight_glow.mdl";
		QSETI(G->self, fld::ad_headmdl, 559731, QSTR(68973, "progs/mon_dknight_glow.mdl"));
		// precache_model (self.ad_headmdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
		// self.ad_idle_sound = "dknight/ghost_idle1.wav";
		QSETI(G->self, fld::ad_idle_sound, 559735, QSTR(68974, "dknight/ghost_idle1.wav"));
		// self.ad_idle_sound2 = "dknight/ghost_idle2.wav";
		QSETI(G->self, fld::ad_idle_sound2, 559737, QSTR(68975, "dknight/ghost_idle2.wav"));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
		// precache_sound (self.ad_idle_sound2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
		// self.ad_steptype = ad_FS_FLYING;
		QSETF(G->self, fld::ad_steptype, 559743, G->MOVETYPE_BOUNCE_);
		// self.ad_exactskin = 2;
		QSETF(G->self, fld::ad_exactskin, 559745, 2.0f);
		// self.alpha = 0.1;
		QSETF(G->self, fld::alpha, 559747, 0.100000001f);
		// self.ad_nomonstercount = ad_TRUE;
		QSETF(G->self, fld::ad_nomonstercount, 559749, G->TRUE_);
		// self.ad_gibhealth = ad_MON_NEVERGIB;
		QSETF(G->self, fld::ad_gibhealth, 559751, G->ad_MON_NEVERGIB);
		// self.health = ad_LARGE_TIMER;
		QSETF(G->self, fld::health, 559753, G->ad_LARGE_TIMER);
		// self.yaw_speed = 20;
		QSETF(G->self, fld::yaw_speed, 559755, 20.0f);
		// self.ad_th_stand = ad_dknight_stand1;
		QSETI(G->self, fld::ad_th_stand, 559757, G->ad_dknight_stand1);
		// self.ad_th_walk = ad_dknight_walk1;
		QSETI(G->self, fld::ad_th_walk, 559759, G->ad_dknight_walk1);
		// self.ad_th_run = ad_dknight_walk1;
		QSETI(G->self, fld::ad_th_run, 559761, G->ad_dknight_walk1);
		// if (self.targetname != "") self.use = ad_entity_state_use;
		if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
		{
			QSETI(G->self, fld::use, 559766, G->ad_entity_state_use);
		}
		// self.ad_estate_on = ad_dknight_ghost_on;
		QSETI(G->self, fld::ad_estate_on, 559768, G->ad_dknight_ghost_on);
		// self.ad_estate_off = ad_dknight_ghost_off;
		QSETI(G->self, fld::ad_estate_off, 559770, G->ad_dknight_ghost_off);
		// self.ad_estate_use = ad_dknight_ghost_use;
		QSETI(G->self, fld::ad_estate_use, 559772, G->ad_dknight_ghost_use);
		// self.ad_estate = ad_ESTATE_OFF;
		QSETF(G->self, fld::ad_estate, 559774, G->VR_ATT_DAGGER_);
		// self.takedamage = ad_DAMAGE_NO;  // No pain/death triggers
		QSETF(G->self, fld::takedamage, 559776, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE;  // Stationary
		QSETF(G->self, fld::movetype, 559778, 0.0f);
		// self.solid = ad_SOLID_NOT;    // no world interaction
		QSETF(G->self, fld::solid, 559780, 0.0f);
		// setmodel (self, "");    // invisible
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_th_stand = ad_dknight_stand1;
	QSETI(G->self, fld::ad_th_stand, 559786, G->ad_dknight_stand1);
	// self.ad_th_walk = ad_dknight_walk1;
	QSETI(G->self, fld::ad_th_walk, 559788, G->ad_dknight_walk1);
	// self.ad_th_run = ad_dknight_run1;
	QSETI(G->self, fld::ad_th_run, 559790, G->ad_dknight_run1);
	// self.ad_th_melee = ad_dknight_melee;
	QSETI(G->self, fld::ad_th_melee, 559792, G->ad_dknight_melee);
	// self.ad_th_charge = ad_dknight_char_a1;
	QSETI(G->self, fld::ad_th_charge, 559794, G->ad_dknight_char_a1);
	// self.ad_th_missile = ad_dknight_magicc1;
	QSETI(G->self, fld::ad_th_missile, 559796, G->ad_dknight_magicc1);
	// self.ad_th_pain = ad_dknight_pain;
	QSETI(G->self, fld::ad_th_pain, 559798, G->ad_dknight_pain);
	// self.ad_th_die = ad_dknight_die;
	QSETI(G->self, fld::ad_th_die, 559800, G->ad_dknight_die);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:769
void ad_monster_dknightghost ()
{
	QCPP_ENTERF(14471, 3);
	// self.spawnflags = ad_MON_GHOST_ONLY;
	QSETF(G->self, fld::spawnflags, 559804, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// ad_monster_dknight();
	qc::ad_monster_dknight();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dknight.qc:777
void ad_monster_death_knight ()
{
	QCPP_ENTERF(14472, 1);
	// ad_monster_dknight();
	QCPP_CALL(559808, 0, qct::ad_monster_dknight);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dk_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_dk_stand ();
	QCPP_DONEG();
}
void ad_dknight_standA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA1 ();
	QCPP_DONEG();
}
void ad_dknight_standA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA2 ();
	QCPP_DONEG();
}
void ad_dknight_standA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA3 ();
	QCPP_DONEG();
}
void ad_dknight_standA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA4 ();
	QCPP_DONEG();
}
void ad_dknight_standA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA5 ();
	QCPP_DONEG();
}
void ad_dknight_standA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA6 ();
	QCPP_DONEG();
}
void ad_dknight_standA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA7 ();
	QCPP_DONEG();
}
void ad_dknight_standA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA8 ();
	QCPP_DONEG();
}
void ad_dknight_standA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA9 ();
	QCPP_DONEG();
}
void ad_dknight_standA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA10 ();
	QCPP_DONEG();
}
void ad_dknight_standA11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA11 ();
	QCPP_DONEG();
}
void ad_dknight_standA12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standA12 ();
	QCPP_DONEG();
}
void ad_dknight_standB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB1 ();
	QCPP_DONEG();
}
void ad_dknight_standB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB2 ();
	QCPP_DONEG();
}
void ad_dknight_standB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB3 ();
	QCPP_DONEG();
}
void ad_dknight_standB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB4 ();
	QCPP_DONEG();
}
void ad_dknight_standB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB5 ();
	QCPP_DONEG();
}
void ad_dknight_standB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB6 ();
	QCPP_DONEG();
}
void ad_dknight_standB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB7 ();
	QCPP_DONEG();
}
void ad_dknight_standB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB8 ();
	QCPP_DONEG();
}
void ad_dknight_standB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB9 ();
	QCPP_DONEG();
}
void ad_dknight_standB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB10 ();
	QCPP_DONEG();
}
void ad_dknight_standB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB11 ();
	QCPP_DONEG();
}
void ad_dknight_standB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB12 ();
	QCPP_DONEG();
}
void ad_dknight_standB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB13 ();
	QCPP_DONEG();
}
void ad_dknight_standB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB14 ();
	QCPP_DONEG();
}
void ad_dknight_standB15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB15 ();
	QCPP_DONEG();
}
void ad_dknight_standB16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB16 ();
	QCPP_DONEG();
}
void ad_dknight_standB17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB17 ();
	QCPP_DONEG();
}
void ad_dknight_standB18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB18 ();
	QCPP_DONEG();
}
void ad_dknight_standB19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB19 ();
	QCPP_DONEG();
}
void ad_dknight_standB20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB20 ();
	QCPP_DONEG();
}
void ad_dknight_standB21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB21 ();
	QCPP_DONEG();
}
void ad_dknight_standB22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB22 ();
	QCPP_DONEG();
}
void ad_dknight_standB23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB23 ();
	QCPP_DONEG();
}
void ad_dknight_standB24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standB24 ();
	QCPP_DONEG();
}
void ad_dknight_standC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC1 ();
	QCPP_DONEG();
}
void ad_dknight_standC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC2 ();
	QCPP_DONEG();
}
void ad_dknight_standC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC3 ();
	QCPP_DONEG();
}
void ad_dknight_standC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC4 ();
	QCPP_DONEG();
}
void ad_dknight_standC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC5 ();
	QCPP_DONEG();
}
void ad_dknight_standC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC6 ();
	QCPP_DONEG();
}
void ad_dknight_standC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC7 ();
	QCPP_DONEG();
}
void ad_dknight_standC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC8 ();
	QCPP_DONEG();
}
void ad_dknight_standC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC9 ();
	QCPP_DONEG();
}
void ad_dknight_standC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC10 ();
	QCPP_DONEG();
}
void ad_dknight_standC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC11 ();
	QCPP_DONEG();
}
void ad_dknight_standC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC12 ();
	QCPP_DONEG();
}
void ad_dknight_standC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC13 ();
	QCPP_DONEG();
}
void ad_dknight_standC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC14 ();
	QCPP_DONEG();
}
void ad_dknight_standC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC15 ();
	QCPP_DONEG();
}
void ad_dknight_standC16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC16 ();
	QCPP_DONEG();
}
void ad_dknight_standC17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC17 ();
	QCPP_DONEG();
}
void ad_dknight_standC18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC18 ();
	QCPP_DONEG();
}
void ad_dknight_standC19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC19 ();
	QCPP_DONEG();
}
void ad_dknight_standC20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC20 ();
	QCPP_DONEG();
}
void ad_dknight_standC21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC21 ();
	QCPP_DONEG();
}
void ad_dknight_standC22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC22 ();
	QCPP_DONEG();
}
void ad_dknight_standC23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC23 ();
	QCPP_DONEG();
}
void ad_dknight_standC24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standC24 ();
	QCPP_DONEG();
}
void ad_dknight_standD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD1 ();
	QCPP_DONEG();
}
void ad_dknight_standD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD2 ();
	QCPP_DONEG();
}
void ad_dknight_standD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD3 ();
	QCPP_DONEG();
}
void ad_dknight_standD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD4 ();
	QCPP_DONEG();
}
void ad_dknight_standD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD5 ();
	QCPP_DONEG();
}
void ad_dknight_standD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD6 ();
	QCPP_DONEG();
}
void ad_dknight_standD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD7 ();
	QCPP_DONEG();
}
void ad_dknight_standD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD8 ();
	QCPP_DONEG();
}
void ad_dknight_standD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD9 ();
	QCPP_DONEG();
}
void ad_dknight_standD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD10 ();
	QCPP_DONEG();
}
void ad_dknight_standD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD11 ();
	QCPP_DONEG();
}
void ad_dknight_standD12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD12 ();
	QCPP_DONEG();
}
void ad_dknight_standD13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD13 ();
	QCPP_DONEG();
}
void ad_dknight_standD14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD14 ();
	QCPP_DONEG();
}
void ad_dknight_standD15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD15 ();
	QCPP_DONEG();
}
void ad_dknight_standD16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD16 ();
	QCPP_DONEG();
}
void ad_dknight_standD17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD17 ();
	QCPP_DONEG();
}
void ad_dknight_standD18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD18 ();
	QCPP_DONEG();
}
void ad_dknight_standD19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD19 ();
	QCPP_DONEG();
}
void ad_dknight_standD20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_standD20 ();
	QCPP_DONEG();
}
void ad_dknight_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand1 ();
	QCPP_DONEG();
}
void ad_dknight_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand2 ();
	QCPP_DONEG();
}
void ad_dknight_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand3 ();
	QCPP_DONEG();
}
void ad_dknight_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand4 ();
	QCPP_DONEG();
}
void ad_dknight_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand5 ();
	QCPP_DONEG();
}
void ad_dknight_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand6 ();
	QCPP_DONEG();
}
void ad_dknight_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand7 ();
	QCPP_DONEG();
}
void ad_dknight_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand8 ();
	QCPP_DONEG();
}
void ad_dknight_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand9 ();
	QCPP_DONEG();
}
void ad_dknight_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand10 ();
	QCPP_DONEG();
}
void ad_dknight_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand11 ();
	QCPP_DONEG();
}
void ad_dknight_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_stand12 ();
	QCPP_DONEG();
}
void ad_dk_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_dk_walk (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_dknight_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk1 ();
	QCPP_DONEG();
}
void ad_dknight_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk2 ();
	QCPP_DONEG();
}
void ad_dknight_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk3 ();
	QCPP_DONEG();
}
void ad_dknight_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk4 ();
	QCPP_DONEG();
}
void ad_dknight_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk5 ();
	QCPP_DONEG();
}
void ad_dknight_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk6 ();
	QCPP_DONEG();
}
void ad_dknight_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk7 ();
	QCPP_DONEG();
}
void ad_dknight_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk8 ();
	QCPP_DONEG();
}
void ad_dknight_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk9 ();
	QCPP_DONEG();
}
void ad_dknight_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk10 ();
	QCPP_DONEG();
}
void ad_dknight_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk11 ();
	QCPP_DONEG();
}
void ad_dknight_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk12 ();
	QCPP_DONEG();
}
void ad_dknight_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk13 ();
	QCPP_DONEG();
}
void ad_dknight_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_walk14 ();
	QCPP_DONEG();
}
void ad_dknight_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_run1 ();
	QCPP_DONEG();
}
void ad_dknight_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_run2 ();
	QCPP_DONEG();
}
void ad_dknight_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_run3 ();
	QCPP_DONEG();
}
void ad_dknight_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_run4 ();
	QCPP_DONEG();
}
void ad_dknight_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_run5 ();
	QCPP_DONEG();
}
void ad_dknight_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_run6 ();
	QCPP_DONEG();
}
void ad_dknight_char_a1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a1 ();
	QCPP_DONEG();
}
void ad_dknight_char_a2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a2 ();
	QCPP_DONEG();
}
void ad_dknight_char_a3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a3 ();
	QCPP_DONEG();
}
void ad_dknight_char_a4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a4 ();
	QCPP_DONEG();
}
void ad_dknight_char_a5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a5 ();
	QCPP_DONEG();
}
void ad_dknight_char_a6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a6 ();
	QCPP_DONEG();
}
void ad_dknight_char_a7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a7 ();
	QCPP_DONEG();
}
void ad_dknight_char_a8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a8 ();
	QCPP_DONEG();
}
void ad_dknight_char_a9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a9 ();
	QCPP_DONEG();
}
void ad_dknight_char_a10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a10 ();
	QCPP_DONEG();
}
void ad_dknight_char_a11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a11 ();
	QCPP_DONEG();
}
void ad_dknight_char_a12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_a12 ();
	QCPP_DONEG();
}
void ad_dknight_char_b1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_b1 ();
	QCPP_DONEG();
}
void ad_dknight_char_b2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_b2 ();
	QCPP_DONEG();
}
void ad_dknight_char_b3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_b3 ();
	QCPP_DONEG();
}
void ad_dknight_char_b4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_b4 ();
	QCPP_DONEG();
}
void ad_dknight_char_b5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_b5 ();
	QCPP_DONEG();
}
void ad_dknight_char_b6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_char_b6 ();
	QCPP_DONEG();
}
void ad_dknight_slice1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice1 ();
	QCPP_DONEG();
}
void ad_dknight_slice2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice2 ();
	QCPP_DONEG();
}
void ad_dknight_slice3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice3 ();
	QCPP_DONEG();
}
void ad_dknight_slice4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice4 ();
	QCPP_DONEG();
}
void ad_dknight_slice5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice5 ();
	QCPP_DONEG();
}
void ad_dknight_slice6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice6 ();
	QCPP_DONEG();
}
void ad_dknight_slice7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice7 ();
	QCPP_DONEG();
}
void ad_dknight_slice8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice8 ();
	QCPP_DONEG();
}
void ad_dknight_slice9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice9 ();
	QCPP_DONEG();
}
void ad_dknight_slice10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice10 ();
	QCPP_DONEG();
}
void ad_dknight_slice11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_slice11 ();
	QCPP_DONEG();
}
void ad_dknight_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash1 ();
	QCPP_DONEG();
}
void ad_dknight_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash2 ();
	QCPP_DONEG();
}
void ad_dknight_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash3 ();
	QCPP_DONEG();
}
void ad_dknight_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash4 ();
	QCPP_DONEG();
}
void ad_dknight_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash5 ();
	QCPP_DONEG();
}
void ad_dknight_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash6 ();
	QCPP_DONEG();
}
void ad_dknight_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash7 ();
	QCPP_DONEG();
}
void ad_dknight_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash8 ();
	QCPP_DONEG();
}
void ad_dknight_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash9 ();
	QCPP_DONEG();
}
void ad_dknight_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash10 ();
	QCPP_DONEG();
}
void ad_dknight_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_smash11 ();
	QCPP_DONEG();
}
void ad_dknight_watk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk1 ();
	QCPP_DONEG();
}
void ad_dknight_watk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk2 ();
	QCPP_DONEG();
}
void ad_dknight_watk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk3 ();
	QCPP_DONEG();
}
void ad_dknight_watk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk4 ();
	QCPP_DONEG();
}
void ad_dknight_watk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk5 ();
	QCPP_DONEG();
}
void ad_dknight_watk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk6 ();
	QCPP_DONEG();
}
void ad_dknight_watk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk7 ();
	QCPP_DONEG();
}
void ad_dknight_watk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk8 ();
	QCPP_DONEG();
}
void ad_dknight_watk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk9 ();
	QCPP_DONEG();
}
void ad_dknight_watk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk10 ();
	QCPP_DONEG();
}
void ad_dknight_watk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk11 ();
	QCPP_DONEG();
}
void ad_dknight_watk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk12 ();
	QCPP_DONEG();
}
void ad_dknight_watk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk13 ();
	QCPP_DONEG();
}
void ad_dknight_watk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk14 ();
	QCPP_DONEG();
}
void ad_dknight_watk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk15 ();
	QCPP_DONEG();
}
void ad_dknight_watk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk16 ();
	QCPP_DONEG();
}
void ad_dknight_watk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk17 ();
	QCPP_DONEG();
}
void ad_dknight_watk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk18 ();
	QCPP_DONEG();
}
void ad_dknight_watk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk19 ();
	QCPP_DONEG();
}
void ad_dknight_watk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk20 ();
	QCPP_DONEG();
}
void ad_dknight_watk21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk21 ();
	QCPP_DONEG();
}
void ad_dknight_watk22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_watk22 ();
	QCPP_DONEG();
}
void ad_dknight_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_melee ();
	QCPP_DONEG();
}
void ad_dknight_magicc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc1 ();
	QCPP_DONEG();
}
void ad_dknight_magicc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc2 ();
	QCPP_DONEG();
}
void ad_dknight_magicc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc3 ();
	QCPP_DONEG();
}
void ad_dknight_magicc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc4 ();
	QCPP_DONEG();
}
void ad_dknight_magicc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc5 ();
	QCPP_DONEG();
}
void ad_dknight_magicc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc6 ();
	QCPP_DONEG();
}
void ad_dknight_magicc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc7 ();
	QCPP_DONEG();
}
void ad_dknight_magicc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc8 ();
	QCPP_DONEG();
}
void ad_dknight_magicc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc9 ();
	QCPP_DONEG();
}
void ad_dknight_magicc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc10 ();
	QCPP_DONEG();
}
void ad_dknight_magicc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_magicc11 ();
	QCPP_DONEG();
}
void ad_dknight_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painA1 ();
	QCPP_DONEG();
}
void ad_dknight_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painA2 ();
	QCPP_DONEG();
}
void ad_dknight_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painA3 ();
	QCPP_DONEG();
}
void ad_dknight_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painA4 ();
	QCPP_DONEG();
}
void ad_dknight_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painA5 ();
	QCPP_DONEG();
}
void ad_dknight_painD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD1 ();
	QCPP_DONEG();
}
void ad_dknight_painD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD2 ();
	QCPP_DONEG();
}
void ad_dknight_painD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD3 ();
	QCPP_DONEG();
}
void ad_dknight_painD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD4 ();
	QCPP_DONEG();
}
void ad_dknight_painD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD5 ();
	QCPP_DONEG();
}
void ad_dknight_painD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD6 ();
	QCPP_DONEG();
}
void ad_dknight_painD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD7 ();
	QCPP_DONEG();
}
void ad_dknight_painD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD8 ();
	QCPP_DONEG();
}
void ad_dknight_painD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD9 ();
	QCPP_DONEG();
}
void ad_dknight_painD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD10 ();
	QCPP_DONEG();
}
void ad_dknight_painD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_painD11 ();
	QCPP_DONEG();
}
void ad_dknight_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_dknight_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die1 ();
	QCPP_DONEG();
}
void ad_dknight_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die2 ();
	QCPP_DONEG();
}
void ad_dknight_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die3 ();
	QCPP_DONEG();
}
void ad_dknight_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die4 ();
	QCPP_DONEG();
}
void ad_dknight_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die5 ();
	QCPP_DONEG();
}
void ad_dknight_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die6 ();
	QCPP_DONEG();
}
void ad_dknight_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die7 ();
	QCPP_DONEG();
}
void ad_dknight_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die8 ();
	QCPP_DONEG();
}
void ad_dknight_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die9 ();
	QCPP_DONEG();
}
void ad_dknight_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die10 ();
	QCPP_DONEG();
}
void ad_dknight_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die11 ();
	QCPP_DONEG();
}
void ad_dknight_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die12 ();
	QCPP_DONEG();
}
void ad_dknight_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb1 ();
	QCPP_DONEG();
}
void ad_dknight_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb2 ();
	QCPP_DONEG();
}
void ad_dknight_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb3 ();
	QCPP_DONEG();
}
void ad_dknight_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb4 ();
	QCPP_DONEG();
}
void ad_dknight_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb5 ();
	QCPP_DONEG();
}
void ad_dknight_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb6 ();
	QCPP_DONEG();
}
void ad_dknight_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb7 ();
	QCPP_DONEG();
}
void ad_dknight_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb8 ();
	QCPP_DONEG();
}
void ad_dknight_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb9 ();
	QCPP_DONEG();
}
void ad_dknight_dieb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb10 ();
	QCPP_DONEG();
}
void ad_dknight_dieb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb11 ();
	QCPP_DONEG();
}
void ad_dknight_dieb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb12 ();
	QCPP_DONEG();
}
void ad_dknight_dieb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb13 ();
	QCPP_DONEG();
}
void ad_dknight_dieb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb14 ();
	QCPP_DONEG();
}
void ad_dknight_dieb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb15 ();
	QCPP_DONEG();
}
void ad_dknight_dieb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb16 ();
	QCPP_DONEG();
}
void ad_dknight_dieb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb17 ();
	QCPP_DONEG();
}
void ad_dknight_dieb18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb18 ();
	QCPP_DONEG();
}
void ad_dknight_dieb19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb19 ();
	QCPP_DONEG();
}
void ad_dknight_dieb20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_dieb20 ();
	QCPP_DONEG();
}
void ad_dknight_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_die ();
	QCPP_DONEG();
}
void ad_dknight_ghostnull ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_ghostnull ();
	QCPP_DONEG();
}
void ad_dknight_ghost_glow ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_ghost_glow ();
	QCPP_DONEG();
}
void ad_dknight_ghost_particle ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_ghost_particle ();
	QCPP_DONEG();
}
void ad_dknight_ghost_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_ghost_use ();
	QCPP_DONEG();
}
void ad_dknight_ghost_fade ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_ghost_fade ();
	QCPP_DONEG();
}
void ad_dknight_ghost_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_ghost_off ();
	QCPP_DONEG();
}
void ad_dknight_ghost_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_ghost_on ();
	QCPP_DONEG();
}
void ad_dknight_sword_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_dknight_sword_sound ();
	QCPP_DONEG();
}
void ad_monster_dknight ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_dknight ();
	QCPP_DONEG();
}
void ad_monster_dknightghost ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_dknightghost ();
	QCPP_DONEG();
}
void ad_monster_death_knight ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_death_knight ();
	QCPP_DONEG();
}
} // namespace qct
