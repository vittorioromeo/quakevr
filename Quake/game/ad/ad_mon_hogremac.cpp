// ad_mon_hogremac.cpp -- the game code of QuakeC's ad/ad_mon_hogremac.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogremac.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_hogreham.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_hogremac.h"
#include "decls/vr.h"
#include "game_fields.h"
#include "vr_ogrevariants.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_hogremac_stand1 = 16401;
constexpr int ad_hogremac_stand2 = 16402;
constexpr int ad_hogremac_stand3 = 16403;
constexpr int ad_hogremac_stand4 = 16404;
constexpr int ad_hogremac_stand5 = 16405;
constexpr int ad_hogremac_stand6 = 16406;
constexpr int ad_hogremac_stand7 = 16407;
constexpr int ad_hogremac_stand8 = 16408;
constexpr int ad_hogremac_walkB1 = 16409;
constexpr int ad_hogremac_walkB2 = 16410;
constexpr int ad_hogremac_walkB3 = 16411;
constexpr int ad_hogremac_walkB4 = 16412;
constexpr int ad_hogremac_walkB5 = 16413;
constexpr int ad_hogremac_walkB6 = 16414;
constexpr int ad_hogremac_walkB7 = 16415;
constexpr int ad_hogremac_walkB8 = 16416;
constexpr int ad_hogremac_walkB9 = 16417;
constexpr int ad_hogremac_walkB10 = 16418;
constexpr int ad_hogremac_walkB11 = 16419;
constexpr int ad_hogremac_walkB12 = 16420;
constexpr int ad_hogremac_walk1 = 16421;
constexpr int ad_hogremac_walk2 = 16422;
constexpr int ad_hogremac_walk3 = 16423;
constexpr int ad_hogremac_walk4 = 16424;
constexpr int ad_hogremac_walk5 = 16425;
constexpr int ad_hogremac_walk6 = 16426;
constexpr int ad_hogremac_walk7 = 16427;
constexpr int ad_hogremac_walk8 = 16428;
constexpr int ad_hogremac_walk9 = 16429;
constexpr int ad_hogremac_walk10 = 16430;
constexpr int ad_hogremac_walk11 = 16431;
constexpr int ad_hogremac_walk12 = 16432;
constexpr int ad_hogremac_run1 = 16433;
constexpr int ad_hogremac_run2 = 16434;
constexpr int ad_hogremac_run3 = 16435;
constexpr int ad_hogremac_run4 = 16436;
constexpr int ad_hogremac_run5 = 16437;
constexpr int ad_hogremac_run6 = 16438;
constexpr int ad_hogremac_run7 = 16439;
constexpr int ad_hogremac_run8 = 16440;
constexpr int ad_hogremac_swing1 = 16441;
constexpr int ad_hogremac_swing2 = 16442;
constexpr int ad_hogremac_swing3 = 16443;
constexpr int ad_hogremac_swing4 = 16444;
constexpr int ad_hogremac_swing5 = 16445;
constexpr int ad_hogremac_swing6 = 16446;
constexpr int ad_hogremac_swing7 = 16447;
constexpr int ad_hogremac_swing8 = 16448;
constexpr int ad_hogremac_swing9 = 16449;
constexpr int ad_hogremac_swing10 = 16450;
constexpr int ad_hogremac_swing11 = 16451;
constexpr int ad_hogremac_swing12 = 16452;
constexpr int ad_hogremac_swing13 = 16453;
constexpr int ad_hogremac_swing14 = 16454;
constexpr int ad_hogremac_smash1 = 16455;
constexpr int ad_hogremac_smash2 = 16456;
constexpr int ad_hogremac_smash3 = 16457;
constexpr int ad_hogremac_smash4 = 16458;
constexpr int ad_hogremac_smash5 = 16459;
constexpr int ad_hogremac_smash6 = 16460;
constexpr int ad_hogremac_smash7 = 16461;
constexpr int ad_hogremac_smash8 = 16462;
constexpr int ad_hogremac_smash9 = 16463;
constexpr int ad_hogremac_smash10 = 16464;
constexpr int ad_hogremac_smash11 = 16465;
constexpr int ad_hogremac_smash12 = 16466;
constexpr int ad_hogremac_smash13 = 16467;
constexpr int ad_hogremac_smash14 = 16468;
constexpr int ad_hogremac_melee = 16469;
constexpr int ad_hogremac_shoot1 = 16470;
constexpr int ad_hogremac_shoot2 = 16471;
constexpr int ad_hogremac_shoot3 = 16472;
constexpr int ad_hogremac_shoot4 = 16473;
constexpr int ad_hogremac_shoot5 = 16474;
constexpr int ad_hogremac_shoot6 = 16475;
constexpr int ad_hogremac_shoot7 = 16476;
constexpr int ad_hogremac_painA1 = 16477;
constexpr int ad_hogremac_painA2 = 16478;
constexpr int ad_hogremac_painA3 = 16479;
constexpr int ad_hogremac_painA4 = 16480;
constexpr int ad_hogremac_painA5 = 16481;
constexpr int ad_hogremac_painB1 = 16482;
constexpr int ad_hogremac_painB2 = 16483;
constexpr int ad_hogremac_painB3 = 16484;
constexpr int ad_hogremac_painB4 = 16485;
constexpr int ad_hogremac_painB5 = 16486;
constexpr int ad_hogremac_painB6 = 16487;
constexpr int ad_hogremac_painB7 = 16488;
constexpr int ad_hogremac_painB8 = 16489;
constexpr int ad_hogremac_painB9 = 16490;
constexpr int ad_hogremac_painB10 = 16491;
constexpr int ad_hogremac_painB11 = 16492;
constexpr int ad_hogremac_painB12 = 16493;
constexpr int ad_hogremac_painB13 = 16494;
constexpr int ad_hogremac_painC1 = 16495;
constexpr int ad_hogremac_painC2 = 16496;
constexpr int ad_hogremac_painC3 = 16497;
constexpr int ad_hogremac_painC4 = 16498;
constexpr int ad_hogremac_painC5 = 16499;
constexpr int ad_hogremac_painC6 = 16500;
constexpr int ad_hogremac_painC7 = 16501;
constexpr int ad_hogremac_painC8 = 16502;
constexpr int ad_hogremac_painC9 = 16503;
constexpr int ad_hogremac_painC10 = 16504;
constexpr int ad_hogremac_painC11 = 16505;
constexpr int ad_hogremac_painC12 = 16506;
constexpr int ad_hogremac_painC13 = 16507;
constexpr int ad_hogremac_painC14 = 16508;
constexpr int ad_hogremac_painC15 = 16509;
constexpr int ad_hogremac_painC16 = 16510;
constexpr int ad_hogremac_painC17 = 16511;
constexpr int ad_hogremac_pain = 16512;
constexpr int ad_hogremac_dieA1 = 16513;
constexpr int ad_hogremac_dieA2 = 16514;
constexpr int ad_hogremac_dieA3 = 16515;
constexpr int ad_hogremac_dieA4 = 16516;
constexpr int ad_hogremac_dieA5 = 16517;
constexpr int ad_hogremac_dieA6 = 16518;
constexpr int ad_hogremac_dieA7 = 16519;
constexpr int ad_hogremac_dieA8 = 16520;
constexpr int ad_hogremac_dieA9 = 16521;
constexpr int ad_hogremac_dieA10 = 16522;
constexpr int ad_hogremac_dieB1 = 16523;
constexpr int ad_hogremac_dieB2 = 16524;
constexpr int ad_hogremac_dieB3 = 16525;
constexpr int ad_hogremac_dieB4 = 16526;
constexpr int ad_hogremac_dieB5 = 16527;
constexpr int ad_hogremac_dieB6 = 16528;
constexpr int ad_hogremac_dieB7 = 16529;
constexpr int ad_hogremac_dieB8 = 16530;
constexpr int ad_hogremac_dieB9 = 16531;
constexpr int ad_hogremac_dieB10 = 16532;
constexpr int ad_hogremac_dieB11 = 16533;
constexpr int ad_hogremac_dieB12 = 16534;
constexpr int ad_hogremac_dieB13 = 16535;
constexpr int ad_hogremac_dieB14 = 16536;
constexpr int ad_hogremac_die = 16537;
constexpr int ad_hogremac_sound = 16538;
constexpr int ad_hogremac_wakeup1a = 16539;
constexpr int ad_hogremac_wakeup2a = 16540;
constexpr int ad_hogremac_wakeup3a = 16541;
constexpr int ad_hogremac_wakeup4a = 16542;
constexpr int ad_hogremac_wakeup5a = 16543;
constexpr int ad_hogremac_wakeup6a = 16544;
constexpr int ad_hogremac_wakeup7a = 16545;
constexpr int ad_hogremac_wakeup8a = 16546;
constexpr int ad_hogremac_wakeup9a = 16547;
constexpr int ad_monster_hogremac = 16548;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ogre_ham_hit_wav {69224}; // "ogre/ham_hit.wav"
constexpr game::StrImm ogre_ham_swipe_wav {69226}; // "ogre/ham_swipe.wav"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm progs_gib_ogfoot1_mdl {68742}; // "progs/gib_ogfoot1.mdl"
constexpr game::StrImm progs_gib_ogfoot2_mdl {68743}; // "progs/gib_ogfoot2.mdl"
constexpr game::StrImm progs_h_hogre_mdl {69222}; // "progs/h_hogre.mdl"
constexpr game::StrImm progs_mon_hogremac_mdl {69231}; // "progs/mon_hogremac.mdl"
constexpr game::StrImm progs_w_ogregl_mdl {68744}; // "progs/w_ogregl.mdl"
constexpr game::StrImm progs_w_ogremac_mdl {69232}; // "progs/w_ogremac.mdl"
constexpr game::StrImm was_smashed_by_a_mace_ogre {69233}; // " was smashed by a Mace Ogre\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_hogremac.qc:77
void ad_hogremac_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_stand1);
	// void() ad_hogremac_stand1 =[ $stand1, ad_hogremac_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (0.0f, G->ad_hogremac_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogremac.qc:78
void ad_hogremac_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_stand2);
	// void() ad_hogremac_stand2 =[ $stand2, ad_hogremac_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_hogremac_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogremac.qc:79
void ad_hogremac_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_stand3);
	// void() ad_hogremac_stand3 =[ $stand3, ad_hogremac_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_hogremac_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogremac.qc:80
void ad_hogremac_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_stand4);
	// void() ad_hogremac_stand4 =[ $stand4, ad_hogremac_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_hogremac_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogremac.qc:81
void ad_hogremac_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_stand5);
	// void() ad_hogremac_stand5 =[ $stand5, ad_hogremac_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_hogremac_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogremac.qc:82
void ad_hogremac_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_stand6);
	// void() ad_hogremac_stand6 =[ $stand6, ad_hogremac_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_hogremac_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogremac.qc:83
void ad_hogremac_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_stand7);
	// void() ad_hogremac_stand7 =[ $stand7, ad_hogremac_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_hogremac_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogremac.qc:84
void ad_hogremac_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_stand8);
	// void() ad_hogremac_stand8 =[ $stand8, ad_hogremac_stand1 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_hogremac_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_hogremac.qc:87
void ad_hogremac_walkB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB1);
	// void() ad_hogremac_walkB1 =[ $walkB1, ad_hogremac_walkB2 ] {ad_ai_walk(4);};
	game::self ().state (20.0f, G->ad_hogremac_walkB2);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:88
void ad_hogremac_walkB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB2);
	// void() ad_hogremac_walkB2 =[ $walkB2, ad_hogremac_walkB3 ] {ad_ai_walk(6);};
	game::self ().state (21.0f, G->ad_hogremac_walkB3);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_hogremac.qc:89
void ad_hogremac_walkB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB3);
	// void() ad_hogremac_walkB3 =[ $walkB3, ad_hogremac_walkB4 ] {ad_monster_idle_sound(); ad_ai_walk(6);};
	game::self ().state (22.0f, G->ad_hogremac_walkB4);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_hogremac.qc:90
void ad_hogremac_walkB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB4);
	// void() ad_hogremac_walkB4 =[ $walkB4, ad_hogremac_walkB5 ] {ad_ai_walk(4);};
	game::self ().state (23.0f, G->ad_hogremac_walkB5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:91
void ad_hogremac_walkB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB5);
	// void() ad_hogremac_walkB5 =[ $walkB5, ad_hogremac_walkB6 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(0);};
	game::self ().state (24.0f, G->ad_hogremac_walkB6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_hogremac.qc:92
void ad_hogremac_walkB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB6);
	// void() ad_hogremac_walkB6 =[ $walkB6, ad_hogremac_walkB7 ] {ad_ai_walk(0);};
	game::self ().state (25.0f, G->ad_hogremac_walkB7);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_hogremac.qc:93
void ad_hogremac_walkB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB7);
	// void() ad_hogremac_walkB7 =[ $walkB7, ad_hogremac_walkB8 ] {ad_ai_walk(6);};
	game::self ().state (26.0f, G->ad_hogremac_walkB8);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_hogremac.qc:94
void ad_hogremac_walkB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB8);
	bool t0;
	// void() ad_hogremac_walkB8 =[ $walkB8, ad_hogremac_walkB9 ] {ad_ai_walk(7);
	game::self ().state (27.0f, G->ad_hogremac_walkB9);
	qc::ad_ai_walk (7.0f);
	// if (random() < 0.1) ad_hogremac_sound(1);};
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		qc::ad_hogremac_sound (game::self (), 1.0f);
	}
}

// ad/ad_mon_hogremac.qc:96
void ad_hogremac_walkB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB9);
	// void() ad_hogremac_walkB9 =[ $walkB9, ad_hogremac_walkB10] {ad_ai_walk(6);};
	game::self ().state (28.0f, G->ad_hogremac_walkB10);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_hogremac.qc:97
void ad_hogremac_walkB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB10);
	// void() ad_hogremac_walkB10 =[ $walkB10, ad_hogremac_walkB11] {ad_ai_walk(2);};
	game::self ().state (29.0f, G->ad_hogremac_walkB11);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_hogremac.qc:98
void ad_hogremac_walkB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB11);
	// void() ad_hogremac_walkB11 =[ $walkB11, ad_hogremac_walkB12] {ad_monster_footstep(ad_FALSE);ad_ai_walk(0);};
	game::self ().state (30.0f, G->ad_hogremac_walkB12);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_hogremac.qc:99
void ad_hogremac_walkB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walkB12);
	// void() ad_hogremac_walkB12 =[ $walkB12, ad_hogremac_walk1 ] {ad_ai_walk(0);};
	game::self ().state (31.0f, G->ad_hogremac_walk1);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_hogremac.qc:102
void ad_hogremac_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk1);
	// void() ad_hogremac_walk1 =[ $walk1,  ad_hogremac_walk2 ] {ad_ai_walk(4);};
	game::self ().state (8.0f, G->ad_hogremac_walk2);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:103
void ad_hogremac_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk2);
	// void() ad_hogremac_walk2 =[ $walk2,  ad_hogremac_walk3 ] {ad_ai_walk(4);};
	game::self ().state (9.0f, G->ad_hogremac_walk3);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:104
void ad_hogremac_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk3);
	// void() ad_hogremac_walk3 =[ $walk3,  ad_hogremac_walk4 ] {ad_monster_idle_sound(); ad_ai_walk(4);};
	game::self ().state (10.0f, G->ad_hogremac_walk4);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:105
void ad_hogremac_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk4);
	// void() ad_hogremac_walk4 =[ $walk4,  ad_hogremac_walk5 ] {ad_ai_walk(4);};
	game::self ().state (11.0f, G->ad_hogremac_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:106
void ad_hogremac_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk5);
	// void() ad_hogremac_walk5 =[ $walk5,  ad_hogremac_walk6 ] {ad_ai_walk(4);};
	game::self ().state (12.0f, G->ad_hogremac_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:107
void ad_hogremac_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk6);
	// void() ad_hogremac_walk6 =[ $walk6,  ad_hogremac_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	game::self ().state (13.0f, G->ad_hogremac_walk7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:108
void ad_hogremac_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk7);
	// void() ad_hogremac_walk7 =[ $walk7,  ad_hogremac_walk8 ] {ad_ai_walk(4);};
	game::self ().state (14.0f, G->ad_hogremac_walk8);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:109
void ad_hogremac_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk8);
	// void() ad_hogremac_walk8 =[ $walk8,  ad_hogremac_walk9 ] {ad_ai_walk(4);};
	game::self ().state (15.0f, G->ad_hogremac_walk9);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:110
void ad_hogremac_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk9);
	bool t0;
	// void() ad_hogremac_walk9 =[ $walk9,  ad_hogremac_walk10] {ad_ai_walk(4);
	game::self ().state (16.0f, G->ad_hogremac_walk10);
	qc::ad_ai_walk (4.0f);
	// if (random() < 0.1) ad_hogremac_sound(1);};
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		qc::ad_hogremac_sound (game::self (), 1.0f);
	}
}

// ad/ad_mon_hogremac.qc:112
void ad_hogremac_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk10);
	// void() ad_hogremac_walk10 =[ $walk10, ad_hogremac_walk11] {ad_ai_walk(4);};
	game::self ().state (17.0f, G->ad_hogremac_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:113
void ad_hogremac_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk11);
	// void() ad_hogremac_walk11 =[ $walk11, ad_hogremac_walk12] {ad_ai_walk(3);};
	game::self ().state (18.0f, G->ad_hogremac_walk12);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_hogremac.qc:114
void ad_hogremac_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_walk12);
	float t0;
	// void() ad_hogremac_walk12 =[ $walk12, ad_hogremac_walk1 ] {ad_monster_footstep(ad_FALSE);
	game::self ().state (19.0f, G->ad_hogremac_walk1);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// if (random() < 0.05) self.think = ad_hogremac_walkB1;
	t0 = qbi::random () < 0.0500000007f;
	if (QI (t0))
	{
		game::self ().set (&qfields::think, G->ad_hogremac_walkB1);
	}
	// ad_ai_walk(4);};
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:119
void ad_hogremac_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_run1);
	// void() ad_hogremac_run1 =[ $run1,  ad_hogremac_run2 ] {ad_monster_idle_sound(); ad_ai_run(8);};
	game::self ().state (32.0f, G->ad_hogremac_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_hogremac.qc:120
void ad_hogremac_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_run2);
	// void() ad_hogremac_run2 =[ $run2,  ad_hogremac_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(13);};
	game::self ().state (33.0f, G->ad_hogremac_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogremac.qc:121
void ad_hogremac_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_run3);
	// void() ad_hogremac_run3 =[ $run3,  ad_hogremac_run4 ] {ad_ai_run(13);};
	game::self ().state (34.0f, G->ad_hogremac_run4);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogremac.qc:122
void ad_hogremac_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_run4);
	// void() ad_hogremac_run4 =[ $run4,  ad_hogremac_run5 ] {ad_ai_run(13);};
	game::self ().state (35.0f, G->ad_hogremac_run5);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogremac.qc:123
void ad_hogremac_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_run5);
	// void() ad_hogremac_run5 =[ $run5,  ad_hogremac_run6 ] {ad_ai_run(8);};
	game::self ().state (36.0f, G->ad_hogremac_run6);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_hogremac.qc:124
void ad_hogremac_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_run6);
	// void() ad_hogremac_run6 =[ $run6,  ad_hogremac_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	game::self ().state (37.0f, G->ad_hogremac_run7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_hogremac.qc:125
void ad_hogremac_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_run7);
	// void() ad_hogremac_run7 =[ $run7,  ad_hogremac_run8 ] {ad_ai_run(18);};
	game::self ().state (38.0f, G->ad_hogremac_run8);
	qc::ad_ai_run (18.0f);
}

// ad/ad_mon_hogremac.qc:126
void ad_hogremac_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_run8);
	// void() ad_hogremac_run8 =[ $run8,  ad_hogremac_run1 ] {ad_ai_run(13);};
	game::self ().state (39.0f, G->ad_hogremac_run1);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_hogremac.qc:131
void ad_hogremac_swing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing1);
	// void() ad_hogremac_swing1 =[ $swing1, ad_hogremac_swing2 ] {ad_ai_charge(10);};
	self.state (40.0f, G->ad_hogremac_swing2);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_hogremac.qc:132
void ad_hogremac_swing2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing2);
	// void() ad_hogremac_swing2 =[ $swing2, ad_hogremac_swing3 ] {ad_ai_charge(10);ad_hogremac_sound(4);};
	self.state (41.0f, G->ad_hogremac_swing3);
	qc::ad_ai_charge (self, 10.0f);
	qc::ad_hogremac_sound (self, 4.0f);
}

// ad/ad_mon_hogremac.qc:133
void ad_hogremac_swing3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing3);
	// void() ad_hogremac_swing3 =[ $swing3, ad_hogremac_swing4 ] {ad_ai_charge(6);};
	self.state (42.0f, G->ad_hogremac_swing4);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_hogremac.qc:134
void ad_hogremac_swing4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing4);
	// void() ad_hogremac_swing4 =[ $swing4, ad_hogremac_swing5 ] {ad_ai_charge(6);};
	self.state (43.0f, G->ad_hogremac_swing5);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_hogremac.qc:135
void ad_hogremac_swing5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing5);
	// void() ad_hogremac_swing5 =[ $swing5, ad_hogremac_swing6 ] {ad_ai_charge(7);};
	self.state (44.0f, G->ad_hogremac_swing6);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_hogremac.qc:136
void ad_hogremac_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing6);
	// void() ad_hogremac_swing6 =[ $swing6, ad_hogremac_swing7 ] {ad_ai_forward(7);
	game::self ().state (45.0f, G->ad_hogremac_swing7);
	qc::ad_ai_forward (game::self (), 7.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);self.ad_meleecontact = ad_FALSE;};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
}

// ad/ad_mon_hogremac.qc:138
void ad_hogremac_swing7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing7);
	// void() ad_hogremac_swing7 =[ $swing7, ad_hogremac_swing8 ] {ad_ai_forward(4);ad_monster_footstep(ad_FALSE);};
	self.state (46.0f, G->ad_hogremac_swing8);
	qc::ad_ai_forward (self, 4.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogremac.qc:139
void ad_hogremac_swing8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing8);
	// void() ad_hogremac_swing8 =[ $swing8, ad_hogremac_swing9 ] {ad_ai_forward(4);};
	self.state (47.0f, G->ad_hogremac_swing9);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogremac.qc:140
void ad_hogremac_swing9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing9);
	// void() ad_hogremac_swing9 =[ $swing9, ad_hogremac_swing10 ] {ad_ai_forward(4);};
	self.state (48.0f, G->ad_hogremac_swing10);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogremac.qc:141
void ad_hogremac_swing10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing10);
	// void() ad_hogremac_swing10=[ $swing10, ad_hogremac_swing11 ] {ad_ai_forward(4);};
	self.state (49.0f, G->ad_hogremac_swing11);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogremac.qc:142
void ad_hogremac_swing11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing11);
	// void() ad_hogremac_swing11=[ $swing11, ad_hogremac_swing12 ] {ad_ai_forward(4);};
	self.state (50.0f, G->ad_hogremac_swing12);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogremac.qc:143
void ad_hogremac_swing12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing12);
	// void() ad_hogremac_swing12=[ $swing12, ad_hogremac_swing13 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	self.state (51.0f, G->ad_hogremac_swing13);
	qc::ad_ai_face (self);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogremac.qc:144
void ad_hogremac_swing13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing13);
	// void() ad_hogremac_swing13=[ $swing13, ad_hogremac_swing14 ] {ad_ai_face();};
	self.state (52.0f, G->ad_hogremac_swing14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogremac.qc:145
void ad_hogremac_swing14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_swing14);
	// void() ad_hogremac_swing14=[ $swing14, ad_hogremac_run1 ] {ad_ai_face();};
	self.state (53.0f, G->ad_hogremac_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogremac.qc:148
void ad_hogremac_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash1);
	// void() ad_hogremac_smash1 =[ $smash1, ad_hogremac_smash2 ] {ad_ai_charge(9);};
	self.state (54.0f, G->ad_hogremac_smash2);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_hogremac.qc:149
void ad_hogremac_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash2);
	// void() ad_hogremac_smash2 =[ $smash2, ad_hogremac_smash3 ] {ad_ai_charge(9);ad_hogreham_sound(1);};
	self.state (55.0f, G->ad_hogremac_smash3);
	qc::ad_ai_charge (self, 9.0f);
	qc::ad_hogreham_sound (self, 1.0f);
}

// ad/ad_mon_hogremac.qc:150
void ad_hogremac_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash3);
	// void() ad_hogremac_smash3 =[ $smash3, ad_hogremac_smash4 ] {ad_ai_charge(9);};
	self.state (56.0f, G->ad_hogremac_smash4);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_hogremac.qc:151
void ad_hogremac_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash4);
	// void() ad_hogremac_smash4 =[ $smash4, ad_hogremac_smash5 ] {ad_ai_charge(12);};
	self.state (57.0f, G->ad_hogremac_smash5);
	qc::ad_ai_charge (self, 12.0f);
}

// ad/ad_mon_hogremac.qc:152
void ad_hogremac_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash5);
	// void() ad_hogremac_smash5 =[ $smash5, ad_hogremac_smash6 ] {ad_ai_charge(12);};
	self.state (58.0f, G->ad_hogremac_smash6);
	qc::ad_ai_charge (self, 12.0f);
}

// ad/ad_mon_hogremac.qc:153
void ad_hogremac_smash6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash6);
	// void() ad_hogremac_smash6 =[ $smash6, ad_hogremac_smash7 ] {ad_ai_charge(5);};
	self.state (59.0f, G->ad_hogremac_smash7);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_hogremac.qc:154
void ad_hogremac_smash7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash7);
	// void() ad_hogremac_smash7 =[ $smash7, ad_hogremac_smash8 ] {ad_ai_charge(5);};
	self.state (60.0f, G->ad_hogremac_smash8);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_hogremac.qc:155
void ad_hogremac_smash8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash8);
	// void() ad_hogremac_smash8 =[ $smash8, ad_hogremac_smash9 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	self.state (61.0f, G->ad_hogremac_smash9);
	qc::ad_ai_face (self);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogremac.qc:156
void ad_hogremac_smash9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash9);
	// void() ad_hogremac_smash9 =[ $smash9, ad_hogremac_smash10 ] {ad_ai_face();};
	self.state (62.0f, G->ad_hogremac_smash10);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogremac.qc:157
void ad_hogremac_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash10);
	glm::vec3 v0;
	// void() ad_hogremac_smash10=[ $smash10, ad_hogremac_smash11 ] {ad_ai_face();
	game::self ().state (63.0f, G->ad_hogremac_smash11);
	qc::ad_ai_face (game::self ());
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (30.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// makevectors (self.angles);    // Put impact infront of ogre
	bi::makevectors (E (G->self)->angles);
	// self.finalangle = self.origin + (v_forward * 56) + (-v_up * 22);
	v0 = E (G->self)->origin + (G->v_forward * 56.0f);
	game::self ().set (&qfields::finalangle, v0 + ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 22.0f));
	// ad_particle_explode(self.finalangle, 24, 0.5, ad_PARTICLE_BURST_FIRE, ad_PARTICLE_BURST_SHOCKWAVE);
	qc::ad_particle_explode (game::self (), E (G->self)->finalangle, 24.0f, 0.5f, G->FL_MONSTER_, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// sound (self, ad_CHAN_WEAPON, "ogre/ham_hit.wav", 1, ad_ATTN_IDLE);
	qc::sound (G->self, G->TRUE_, qstr::ogre_ham_hit_wav, 1.0f, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_hogremac.qc:164
void ad_hogremac_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash11);
	// void() ad_hogremac_smash11=[ $smash11, ad_hogremac_smash12 ] {};
	game::self ().state (64.0f, G->ad_hogremac_smash12);
}

// ad/ad_mon_hogremac.qc:165
void ad_hogremac_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash12);
	// void() ad_hogremac_smash12=[ $smash12, ad_hogremac_smash13 ] {};
	game::self ().state (65.0f, G->ad_hogremac_smash13);
}

// ad/ad_mon_hogremac.qc:166
void ad_hogremac_smash13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash13);
	// void() ad_hogremac_smash13=[ $smash13, ad_hogremac_smash14 ] {ad_ai_face();};
	self.state (66.0f, G->ad_hogremac_smash14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogremac.qc:167
void ad_hogremac_smash14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_smash14);
	// void() ad_hogremac_smash14=[ $smash14, ad_hogremac_run1 ] {ad_ai_face();};
	self.state (67.0f, G->ad_hogremac_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogremac.qc:171
void ad_hogremac_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_melee);
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.5) ad_hogremac_smash1();
	if (self->lip < 0.5f)
	{
		qc::ad_hogremac_smash1 (self);
		// };
		return;
	}
	// else ad_hogremac_swing1();
	qc::ad_hogremac_swing1 (self);
	// };
}

// ad/ad_mon_hogremac.qc:235
void ad_hogremac_shoot1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_shoot1);
	// void() ad_hogremac_shoot1 =[ $shoot1,  ad_hogremac_shoot2 ] {ad_ai_face();
	self.state (76.0f, G->ad_hogremac_shoot2);
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogremac.qc:238
void ad_hogremac_shoot2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_shoot2);
	// void() ad_hogremac_shoot2 =[ $shoot2,  ad_hogremac_shoot3 ] {ad_ai_face();
	self.state (77.0f, G->ad_hogremac_shoot3);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogremac.qc:240
void ad_hogremac_shoot3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_shoot3);
	// void() ad_hogremac_shoot3 =[ $shoot3,  ad_hogremac_shoot4 ] {ad_ai_face();
	self.state (78.0f, G->ad_hogremac_shoot4);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogremac.qc:242
void ad_hogremac_shoot4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_shoot4);
	// void() ad_hogremac_shoot4 =[ $shoot4,  ad_hogremac_shoot5 ] {ad_ai_face();
	self.state (79.0f, G->ad_hogremac_shoot5);
	qc::ad_ai_face (self);
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);};
	qc::ad_MonsterFireGrenade (self, self->origin, E (self->enemy)->origin);
}

// ad/ad_mon_hogremac.qc:244
void ad_hogremac_shoot5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_shoot5);
	// void() ad_hogremac_shoot5 =[ $shoot5,  ad_hogremac_shoot6 ] {ad_ai_face();};
	self.state (80.0f, G->ad_hogremac_shoot6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogremac.qc:245
void ad_hogremac_shoot6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_shoot6);
	// void() ad_hogremac_shoot6 =[ $shoot6,  ad_hogremac_shoot7 ] {ad_ai_face();};
	self.state (81.0f, G->ad_hogremac_shoot7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogremac.qc:246
void ad_hogremac_shoot7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_shoot7);
	// void() ad_hogremac_shoot7 =[ $shoot7,  ad_hogremac_run1 ] {ad_ai_face();};
	self.state (82.0f, G->ad_hogremac_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_hogremac.qc:251
void ad_hogremac_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painA1);
	// void() ad_hogremac_painA1 =[ $painA1, ad_hogremac_painA2 ] {};
	game::self ().state (89.0f, G->ad_hogremac_painA2);
}

// ad/ad_mon_hogremac.qc:252
void ad_hogremac_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painA2);
	// void() ad_hogremac_painA2 =[ $painA2, ad_hogremac_painA3 ] {};
	game::self ().state (90.0f, G->ad_hogremac_painA3);
}

// ad/ad_mon_hogremac.qc:253
void ad_hogremac_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painA3);
	// void() ad_hogremac_painA3 =[ $painA3, ad_hogremac_painA4 ] {};
	game::self ().state (91.0f, G->ad_hogremac_painA4);
}

// ad/ad_mon_hogremac.qc:254
void ad_hogremac_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painA4);
	// void() ad_hogremac_painA4 =[ $painA4, ad_hogremac_painA5 ] {};
	game::self ().state (92.0f, G->ad_hogremac_painA5);
}

// ad/ad_mon_hogremac.qc:255
void ad_hogremac_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painA5);
	// void() ad_hogremac_painA5 =[ $painA5, ad_hogremac_run1  ] {};
	game::self ().state (93.0f, G->ad_hogremac_run1);
}

// ad/ad_mon_hogremac.qc:260
void ad_hogremac_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB1);
	// void() ad_hogremac_painB1 =[ $painB1, ad_hogremac_painB2 ] {ad_ai_pain(7);};
	game::self ().state (94.0f, G->ad_hogremac_painB2);
	qc::ad_ai_pain (game::self (), 7.0f);
}

// ad/ad_mon_hogremac.qc:261
void ad_hogremac_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB2);
	// void() ad_hogremac_painB2 =[ $painB2, ad_hogremac_painB3 ] {ad_ai_pain(5);};
	game::self ().state (95.0f, G->ad_hogremac_painB3);
	qc::ad_ai_pain (game::self (), 5.0f);
}

// ad/ad_mon_hogremac.qc:262
void ad_hogremac_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB3);
	// void() ad_hogremac_painB3 =[ $painB3, ad_hogremac_painB4 ] {};
	game::self ().state (96.0f, G->ad_hogremac_painB4);
}

// ad/ad_mon_hogremac.qc:263
void ad_hogremac_painB4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB4);
	// void() ad_hogremac_painB4 =[ $painB4, ad_hogremac_painB5 ] {ad_monster_footstep(ad_FALSE); };
	self.state (97.0f, G->ad_hogremac_painB5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogremac.qc:264
void ad_hogremac_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB5);
	// void() ad_hogremac_painB5 =[ $painB5, ad_hogremac_painB6 ] {};
	game::self ().state (98.0f, G->ad_hogremac_painB6);
}

// ad/ad_mon_hogremac.qc:265
void ad_hogremac_painB6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB6);
	// void() ad_hogremac_painB6 =[ $painB6, ad_hogremac_painB7 ] {ad_ai_forward(2);};
	self.state (99.0f, G->ad_hogremac_painB7);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogremac.qc:266
void ad_hogremac_painB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB7);
	// void() ad_hogremac_painB7 =[ $painB7, ad_hogremac_painB8 ] {ad_ai_forward(2);};
	self.state (100.0f, G->ad_hogremac_painB8);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogremac.qc:267
void ad_hogremac_painB8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB8);
	// void() ad_hogremac_painB8 =[ $painB8, ad_hogremac_painB9 ] {ad_ai_forward(2);};
	self.state (101.0f, G->ad_hogremac_painB9);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogremac.qc:268
void ad_hogremac_painB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB9);
	// void() ad_hogremac_painB9 =[ $painB9, ad_hogremac_painB10 ] {ad_ai_forward(2);};
	self.state (102.0f, G->ad_hogremac_painB10);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogremac.qc:269
void ad_hogremac_painB10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB10);
	// void() ad_hogremac_painB10=[ $painB10, ad_hogremac_painB11 ] {ad_ai_forward(2);};
	self.state (103.0f, G->ad_hogremac_painB11);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogremac.qc:270
void ad_hogremac_painB11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB11);
	// void() ad_hogremac_painB11=[ $painB11, ad_hogremac_painB12 ] {ad_ai_forward(2);};
	self.state (104.0f, G->ad_hogremac_painB12);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogremac.qc:271
void ad_hogremac_painB12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB12);
	// void() ad_hogremac_painB12=[ $painB12, ad_hogremac_painB13 ] {ad_ai_forward(2);};
	self.state (105.0f, G->ad_hogremac_painB13);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogremac.qc:272
void ad_hogremac_painB13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painB13);
	// void() ad_hogremac_painB13=[ $painB13, ad_hogremac_run1    ] {ad_monster_footstep(ad_FALSE); ad_ai_forward(2);};
	self.state (106.0f, G->ad_hogremac_run1);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_forward (self, 2.0f);
}

// ad/ad_mon_hogremac.qc:277
void ad_hogremac_painC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC1);
	// void() ad_hogremac_painC1 =[ $painC1, ad_hogremac_painC2 ] {ad_ai_pain(5);};
	game::self ().state (107.0f, G->ad_hogremac_painC2);
	qc::ad_ai_pain (game::self (), 5.0f);
}

// ad/ad_mon_hogremac.qc:278
void ad_hogremac_painC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC2);
	// void() ad_hogremac_painC2 =[ $painC2, ad_hogremac_painC3 ] {ad_ai_pain(2);};
	game::self ().state (108.0f, G->ad_hogremac_painC3);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_hogremac.qc:279
void ad_hogremac_painC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC3);
	// void() ad_hogremac_painC3 =[ $painC3, ad_hogremac_painC4 ] {};
	game::self ().state (109.0f, G->ad_hogremac_painC4);
}

// ad/ad_mon_hogremac.qc:280
void ad_hogremac_painC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC4);
	// void() ad_hogremac_painC4 =[ $painC4, ad_hogremac_painC5 ] {};
	game::self ().state (110.0f, G->ad_hogremac_painC5);
}

// ad/ad_mon_hogremac.qc:281
void ad_hogremac_painC5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC5);
	// void() ad_hogremac_painC5 =[ $painC5, ad_hogremac_painC6 ] {ad_hogremac_sound(3);}; // Ogre hits floor
	self.state (111.0f, G->ad_hogremac_painC6);
	qc::ad_hogremac_sound (self, 3.0f);
}

// ad/ad_mon_hogremac.qc:282
void ad_hogremac_painC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC6);
	// void() ad_hogremac_painC6 =[ $painC6, ad_hogremac_painC7 ] {};
	game::self ().state (112.0f, G->ad_hogremac_painC7);
}

// ad/ad_mon_hogremac.qc:283
void ad_hogremac_painC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC7);
	// void() ad_hogremac_painC7 =[ $painC7, ad_hogremac_painC8 ] {};
	game::self ().state (113.0f, G->ad_hogremac_painC8);
}

// ad/ad_mon_hogremac.qc:284
void ad_hogremac_painC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC8);
	// void() ad_hogremac_painC8 =[ $painC8, ad_hogremac_painC9 ] {};
	game::self ().state (114.0f, G->ad_hogremac_painC9);
}

// ad/ad_mon_hogremac.qc:285
void ad_hogremac_painC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC9);
	// void() ad_hogremac_painC9 =[ $painC9, ad_hogremac_painC10] {};
	game::self ().state (115.0f, G->ad_hogremac_painC10);
}

// ad/ad_mon_hogremac.qc:286
void ad_hogremac_painC10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC10);
	// void() ad_hogremac_painC10=[ $painC10, ad_hogremac_painC11] {ad_monster_footstep(ad_FALSE);};
	self.state (116.0f, G->ad_hogremac_painC11);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_hogremac.qc:287
void ad_hogremac_painC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC11);
	// void() ad_hogremac_painC11=[ $painC11, ad_hogremac_painC12] {};
	game::self ().state (117.0f, G->ad_hogremac_painC12);
}

// ad/ad_mon_hogremac.qc:288
void ad_hogremac_painC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC12);
	// void() ad_hogremac_painC12=[ $painC12, ad_hogremac_painC13] {};
	game::self ().state (118.0f, G->ad_hogremac_painC13);
}

// ad/ad_mon_hogremac.qc:289
void ad_hogremac_painC13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC13);
	// void() ad_hogremac_painC13=[ $painC13, ad_hogremac_painC14] {ad_monster_footstep(ad_FALSE);ad_ai_forward(3);};
	self.state (119.0f, G->ad_hogremac_painC14);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_forward (self, 3.0f);
}

// ad/ad_mon_hogremac.qc:290
void ad_hogremac_painC14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC14);
	// void() ad_hogremac_painC14=[ $painC14, ad_hogremac_painC15] {ad_ai_forward(4);};
	self.state (120.0f, G->ad_hogremac_painC15);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogremac.qc:291
void ad_hogremac_painC15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC15);
	// void() ad_hogremac_painC15=[ $painC15, ad_hogremac_painC16] {ad_ai_forward(4);};
	self.state (121.0f, G->ad_hogremac_painC16);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogremac.qc:292
void ad_hogremac_painC16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC16);
	// void() ad_hogremac_painC16=[ $painC16, ad_hogremac_painC17] {ad_ai_forward(5);};
	self.state (122.0f, G->ad_hogremac_painC17);
	qc::ad_ai_forward (self, 5.0f);
}

// ad/ad_mon_hogremac.qc:293
void ad_hogremac_painC17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_painC17);
	// void() ad_hogremac_painC17=[ $painC17, ad_hogremac_run1 ] {ad_ai_forward(4);};
	self.state (123.0f, G->ad_hogremac_run1);
	qc::ad_ai_forward (self, 4.0f);
}

// ad/ad_mon_hogremac.qc:297
void ad_hogremac_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			self.set (&qfields::lip, qbi::random ());
			// if (self.lip < 0.65) ad_hogremac_painA1 ();
			if (self->lip < 0.649999976f)
			{
				qc::ad_hogremac_painA1 ();
				// else if (self.lip < 0.85) {
			}
			else if (self->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogremac_painB1 ();
				qc::ad_hogremac_painB1 ();
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogremac_painC1 ();
				qc::ad_hogremac_painC1 ();
				// if (self.ad_pain_check == 2) {
			}
		}
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				// self.ad_pain_finished = time + 1.3;
				self.set (&qfields::ad_pain_finished, G->time + 1.29999995f);
				// ad_hogremac_painC1 (); // Fall to ground
				qc::ad_hogremac_painC1 ();
				// };
				return;
			}
			// self.ad_pain_finished = time + 1.7;
			self.set (&qfields::ad_pain_finished, G->time + 1.70000005f);
			// ad_hogremac_painB1 (); // Stagger backwards
			qc::ad_hogremac_painB1 ();
		}
		// };
	}
}

// ad/ad_mon_hogremac.qc:338
void ad_hogremac_dieA1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA1);
	// void() ad_hogremac_dieA1 =[ $deathA1, ad_hogremac_dieA2 ] {ad_ai_forward(14);};
	self.state (132.0f, G->ad_hogremac_dieA2);
	qc::ad_ai_forward (self, 14.0f);
}

// ad/ad_mon_hogremac.qc:339
void ad_hogremac_dieA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA2);
	// void() ad_hogremac_dieA2 =[ $deathA2, ad_hogremac_dieA3 ] {ad_monster_check_gib();ad_ai_forward(14);};
	game::self ().state (133.0f, G->ad_hogremac_dieA3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 14.0f);
}

// ad/ad_mon_hogremac.qc:340
void ad_hogremac_dieA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA3);
	// void() ad_hogremac_dieA3 =[ $deathA3, ad_hogremac_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	game::self ().state (134.0f, G->ad_hogremac_dieA4);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogremac.qc:342
void ad_hogremac_dieA4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA4);
	// void() ad_hogremac_dieA4 =[ $deathA4, ad_hogremac_dieA5 ] {ad_ai_forward(1);};
	self.state (135.0f, G->ad_hogremac_dieA5);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogremac.qc:343
void ad_hogremac_dieA5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA5);
	// void() ad_hogremac_dieA5 =[ $deathA5, ad_hogremac_dieA6 ] {ad_ai_forward(1);};
	self.state (136.0f, G->ad_hogremac_dieA6);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogremac.qc:344
void ad_hogremac_dieA6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA6);
	// void() ad_hogremac_dieA6 =[ $deathA6, ad_hogremac_dieA7 ] {ad_ai_forward(1);};
	self.state (137.0f, G->ad_hogremac_dieA7);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_hogremac.qc:345
void ad_hogremac_dieA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA7);
	// void() ad_hogremac_dieA7 =[ $deathA7, ad_hogremac_dieA8 ] {};
	game::self ().state (138.0f, G->ad_hogremac_dieA8);
}

// ad/ad_mon_hogremac.qc:346
void ad_hogremac_dieA8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA8);
	// void() ad_hogremac_dieA8 =[ $deathA8, ad_hogremac_dieA9 ] {ad_hogremac_sound(3);}; // Chainsaw hits floor
	self.state (139.0f, G->ad_hogremac_dieA9);
	qc::ad_hogremac_sound (self, 3.0f);
}

// ad/ad_mon_hogremac.qc:347
void ad_hogremac_dieA9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA9);
	// void() ad_hogremac_dieA9 =[ $deathA9, ad_hogremac_dieA10 ] {ad_monster_death_postcheck();};
	self.state (140.0f, G->ad_hogremac_dieA10);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_hogremac.qc:348
void ad_hogremac_dieA10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieA10);
	// void() ad_hogremac_dieA10 =[ $deathA10, ad_hogremac_dieA10 ] {ad_monster_deadbody_check();};
	self.state (141.0f, G->ad_hogremac_dieA10);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_hogremac.qc:353
void ad_hogremac_dieB1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB1);
	// void() ad_hogremac_dieB1 =[ $deathB1, ad_hogremac_dieB2 ] {ad_ai_back(4);};
	self.state (142.0f, G->ad_hogremac_dieB2);
	qc::ad_ai_back (self, 4.0f);
}

// ad/ad_mon_hogremac.qc:354
void ad_hogremac_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB2);
	// void() ad_hogremac_dieB2 =[ $deathB2, ad_hogremac_dieB3 ] {ad_monster_check_gib();ad_ai_back(10);};
	game::self ().state (143.0f, G->ad_hogremac_dieB3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_back (game::self (), 10.0f);
}

// ad/ad_mon_hogremac.qc:355
void ad_hogremac_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB3);
	// void() ad_hogremac_dieB3 =[ $deathB3, ad_hogremac_dieB4 ] {ad_monster_check_gib();ad_ai_back(3);
	game::self ().state (144.0f, G->ad_hogremac_dieB4);
	qc::ad_monster_check_gib ();
	qc::ad_ai_back (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogremac.qc:357
void ad_hogremac_dieB4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB4);
	// void() ad_hogremac_dieB4 =[ $deathB4, ad_hogremac_dieB5 ] {ad_ai_back(1);};
	self.state (145.0f, G->ad_hogremac_dieB5);
	qc::ad_ai_back (self, 1.0f);
}

// ad/ad_mon_hogremac.qc:358
void ad_hogremac_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB5);
	// void() ad_hogremac_dieB5 =[ $deathB5, ad_hogremac_dieB6 ] {};
	game::self ().state (146.0f, G->ad_hogremac_dieB6);
}

// ad/ad_mon_hogremac.qc:359
void ad_hogremac_dieB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB6);
	// void() ad_hogremac_dieB6 =[ $deathB6, ad_hogremac_dieB7 ] {};
	game::self ().state (147.0f, G->ad_hogremac_dieB7);
}

// ad/ad_mon_hogremac.qc:360
void ad_hogremac_dieB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB7);
	// void() ad_hogremac_dieB7 =[ $deathB7, ad_hogremac_dieB8 ] {ad_ai_back(1);};
	self.state (148.0f, G->ad_hogremac_dieB8);
	qc::ad_ai_back (self, 1.0f);
}

// ad/ad_mon_hogremac.qc:361
void ad_hogremac_dieB8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB8);
	// void() ad_hogremac_dieB8 =[ $deathB8, ad_hogremac_dieB9 ] {ad_ai_back(1);};
	self.state (149.0f, G->ad_hogremac_dieB9);
	qc::ad_ai_back (self, 1.0f);
}

// ad/ad_mon_hogremac.qc:362
void ad_hogremac_dieB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB9);
	// void() ad_hogremac_dieB9 =[ $deathB9, ad_hogremac_dieB10] {ad_hogremac_sound(3);}; // Chainsaw hits floor
	self.state (150.0f, G->ad_hogremac_dieB10);
	qc::ad_hogremac_sound (self, 3.0f);
}

// ad/ad_mon_hogremac.qc:363
void ad_hogremac_dieB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB10);
	// void() ad_hogremac_dieB10=[ $deathB10, ad_hogremac_dieB11] {};
	game::self ().state (151.0f, G->ad_hogremac_dieB11);
}

// ad/ad_mon_hogremac.qc:364
void ad_hogremac_dieB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB11);
	// void() ad_hogremac_dieB11=[ $deathB11, ad_hogremac_dieB12] {};
	game::self ().state (152.0f, G->ad_hogremac_dieB12);
}

// ad/ad_mon_hogremac.qc:365
void ad_hogremac_dieB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB12);
	// void() ad_hogremac_dieB12=[ $deathB12, ad_hogremac_dieB13] {};
	game::self ().state (153.0f, G->ad_hogremac_dieB13);
}

// ad/ad_mon_hogremac.qc:366
void ad_hogremac_dieB13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB13);
	// void() ad_hogremac_dieB13=[ $deathB13, ad_hogremac_dieB14] {ad_monster_death_postcheck();};
	self.state (154.0f, G->ad_hogremac_dieB14);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_hogremac.qc:367
void ad_hogremac_dieB14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_dieB14);
	// void() ad_hogremac_dieB14=[ $deathB14, ad_hogremac_dieB14] {ad_monster_deadbody_check();};
	self.state (155.0f, G->ad_hogremac_dieB14);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_hogremac.qc:371
void ad_hogremac_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (self.lip < 0.5) ad_hogremac_dieA1();
		if (E (G->self)->lip < 0.5f)
		{
			qc::ad_hogremac_dieA1 (game::self ());
			// };
			return;
		}
		// else ad_hogremac_dieB1();
		qc::ad_hogremac_dieB1 (game::self ());
	}
	// };
}

// ad/ad_mon_hogremac.qc:384
void ad_hogremac_sound (Ent self, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_sound);
	// if (ad_soundtype == 1) sound (self, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 1.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_soundtype == 2) sound (self, ad_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ad_ATTN_NORM);
	if (ad_soundtype == 2.0f)
	{
		qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 3) sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
	if (ad_soundtype == 3.0f)
	{
		qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_WOOD), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 4) sound (self, ad_CHAN_VOICE, "ogre/ham_swipe.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 4.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ham_swipe_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_hogremac.qc:396
void ad_hogremac_wakeup1a (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_wakeup1a);
	// void() ad_hogremac_wakeup1a =[ $smash7,  ad_hogremac_wakeup2a ] {ad_monster_sightsound();};
	self.state (60.0f, G->ad_hogremac_wakeup2a);
	qc::ad_monster_sightsound (self);
}

// ad/ad_mon_hogremac.qc:397
void ad_hogremac_wakeup2a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_wakeup2a);
	// void() ad_hogremac_wakeup2a =[ $smash6,  ad_hogremac_wakeup3a ] {};
	game::self ().state (59.0f, G->ad_hogremac_wakeup3a);
}

// ad/ad_mon_hogremac.qc:398
void ad_hogremac_wakeup3a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_wakeup3a);
	// void() ad_hogremac_wakeup3a =[ $smash8,  ad_hogremac_wakeup4a ] {};
	game::self ().state (61.0f, G->ad_hogremac_wakeup4a);
}

// ad/ad_mon_hogremac.qc:399
void ad_hogremac_wakeup4a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_wakeup4a);
	// void() ad_hogremac_wakeup4a =[ $smash9,  ad_hogremac_wakeup5a ] {};
	game::self ().state (62.0f, G->ad_hogremac_wakeup5a);
}

// ad/ad_mon_hogremac.qc:400
void ad_hogremac_wakeup5a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_wakeup5a);
	// void() ad_hogremac_wakeup5a =[ $smash10,  ad_hogremac_wakeup6a ] {};
	game::self ().state (63.0f, G->ad_hogremac_wakeup6a);
}

// ad/ad_mon_hogremac.qc:401
void ad_hogremac_wakeup6a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_wakeup6a);
	// void() ad_hogremac_wakeup6a =[ $smash11,  ad_hogremac_wakeup7a ] {};
	game::self ().state (64.0f, G->ad_hogremac_wakeup7a);
}

// ad/ad_mon_hogremac.qc:402
void ad_hogremac_wakeup7a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_wakeup7a);
	// void() ad_hogremac_wakeup7a =[ $smash12,  ad_hogremac_wakeup8a ] {};
	game::self ().state (65.0f, G->ad_hogremac_wakeup8a);
}

// ad/ad_mon_hogremac.qc:403
void ad_hogremac_wakeup8a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_wakeup8a);
	// void() ad_hogremac_wakeup8a =[ $smash13,  ad_hogremac_wakeup9a ] {};
	game::self ().state (66.0f, G->ad_hogremac_wakeup9a);
}

// ad/ad_mon_hogremac.qc:404
void ad_hogremac_wakeup9a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_wakeup9a);
	// void() ad_hogremac_wakeup9a =[ $smash14,  ad_hogremac_run1 ] {};
	game::self ().state (67.0f, G->ad_hogremac_run1);
}

// ad/ad_mon_hogremac.qc:417
void ad_monster_hogremac ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hogremac);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	if (qc::VR_HUM_Replace (armed::ogreMace) != 0.0f)
	{
		return; // AD support: an armed ogre with its weapon (vr_agogre: vr_humrepl.cpp)
	}
	// self.mdl = "progs/mon_hogremac.mdl";  // New Ogre Model
	self.set (&qfields::mdl, qstr::progs_mon_hogremac_mdl);
	// self.ad_headmdl = "progs/h_hogre.mdl";   // Large Head
	self.set (&qfields::ad_headmdl, qstr::progs_h_hogre_mdl);
	// self.ad_gib1mdl = "progs/w_ogremac.mdl";  // Heavy Mace
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_ogremac_mdl);
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl";  // Left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_ogfoot1_mdl);
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl";  // Right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_ogfoot2_mdl);
	// self.ad_gib4mdl = "progs/w_ogregl.mdl";  // Grenade Launcher
	self.set (&qfields::ad_gib4mdl, qstr::progs_w_ogregl_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
	}
	// self.ad_gib4mdl = "";
	self.set (&qfields::ad_gib4mdl, qstr::empty);
	// self.ad_idle_sound = "ogre/ogidle.wav";
	self.set (&qfields::ad_idle_sound, qstr::ogre_ogidle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::ogre_ogidle2_wav);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound ("ogre/ogdrag.wav");  // Chainsaw scrap on floor sound
	bi::precache_sound (qstr::ogre_ogdrag_wav);
	// self.ad_death_sound = "ogre/ogdth.wav";
	self.set (&qfields::ad_death_sound, qstr::ogre_ogdth_wav);
	// precache_sound (self.ad_death_sound);  // Death sound
	bi::precache_sound (self->ad_death_sound);
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::ogre_ogpain1_wav);
	// precache_sound (self.ad_pain_sound);  // Pain
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("ogre/ogsawatk.wav"); // Attack
	bi::precache_sound (qstr::ogre_ogsawatk_wav);
	// precache_sound ("ogre/ham_swipe.wav"); // mace swipe
	bi::precache_sound (qstr::ogre_ham_swipe_wav);
	// precache_sound ("ogre/ham_hit.wav"); // mace hit ground
	bi::precache_sound (qstr::ogre_ham_hit_wav);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	self.set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// precache_sound (self.ad_meleehitsound); // mace hit
	bi::precache_sound (self->ad_meleehitsound);
	// self.ad_sight_sound = "ogre/ogwake.wav";
	self.set (&qfields::ad_sight_sound, qstr::ogre_ogwake_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// if (self.health < 1) self.health = 200;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		self.set (&qfields::health, self->health + G->MG3_BASE_HEALTH_);
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
	}
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// self.ad_gibhealth = -80;
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_TRUE;
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;    // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEBLUNTOGRE; // Blunt mace attack
	self.set (&qfields::ad_meleerange, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_deathstring = " was smashed by a Mace Ogre\n";
	self.set (&qfields::ad_deathstring, qstr::was_smashed_by_a_mace_ogre);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_OgreCheckAttack);
	// self.ad_th_stand = ad_hogremac_stand1;
	self.set (&qfields::ad_th_stand, G->ad_hogremac_stand1);
	// self.ad_th_walk = ad_hogremac_walk1;
	self.set (&qfields::ad_th_walk, G->ad_hogremac_walk1);
	// self.ad_th_run = ad_hogremac_run1;
	self.set (&qfields::ad_th_run, G->ad_hogremac_run1);
	// self.ad_th_die = ad_hogremac_die;
	self.set (&qfields::ad_th_die, G->ad_hogremac_die);
	// self.ad_th_melee = ad_hogremac_melee;
	self.set (&qfields::ad_th_melee, G->ad_hogremac_melee);
	// self.ad_th_missile = ad_hogremac_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_hogremac_shoot1);
	// self.ad_th_pain = ad_hogremac_pain;
	self.set (&qfields::ad_th_pain, G->ad_hogremac_pain);
	// self.ad_th_wakeup = ad_hogremac_wakeup1a;
	self.set (&qfields::ad_th_wakeup, G->ad_hogremac_wakeup1a);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 2;
	}
	else if (self->ammo_rockets == 0.0f)
	{
		self.set (&qfields::ammo_rockets, 2.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGREMAC; // new style hunter ogre
	self.set (&qfields::ad_classtype, G->VR_RT_GIVEUP_);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	self.set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hogremac_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_stand1 ();
	QCPP_DONEG ();
}
void ad_hogremac_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_stand2 ();
	QCPP_DONEG ();
}
void ad_hogremac_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_stand3 ();
	QCPP_DONEG ();
}
void ad_hogremac_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_stand4 ();
	QCPP_DONEG ();
}
void ad_hogremac_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_stand5 ();
	QCPP_DONEG ();
}
void ad_hogremac_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_stand6 ();
	QCPP_DONEG ();
}
void ad_hogremac_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_stand7 ();
	QCPP_DONEG ();
}
void ad_hogremac_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_stand8 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB1 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB2 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB3 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB4 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB5 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB6 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB7 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB8 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB9 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB10 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB11 ();
	QCPP_DONEG ();
}
void ad_hogremac_walkB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walkB12 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk1 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk2 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk3 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk4 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk5 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk6 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk7 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk8 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk9 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk10 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk11 ();
	QCPP_DONEG ();
}
void ad_hogremac_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_walk12 ();
	QCPP_DONEG ();
}
void ad_hogremac_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_run1 ();
	QCPP_DONEG ();
}
void ad_hogremac_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_run2 ();
	QCPP_DONEG ();
}
void ad_hogremac_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_run3 ();
	QCPP_DONEG ();
}
void ad_hogremac_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_run4 ();
	QCPP_DONEG ();
}
void ad_hogremac_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_run5 ();
	QCPP_DONEG ();
}
void ad_hogremac_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_run6 ();
	QCPP_DONEG ();
}
void ad_hogremac_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_run7 ();
	QCPP_DONEG ();
}
void ad_hogremac_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_run8 ();
	QCPP_DONEG ();
}
void ad_hogremac_swing1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing6 ();
	QCPP_DONEG ();
}
void ad_hogremac_swing7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing11 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing12 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_swing14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_swing14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash10 ();
	QCPP_DONEG ();
}
void ad_hogremac_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash11 ();
	QCPP_DONEG ();
}
void ad_hogremac_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash12 ();
	QCPP_DONEG ();
}
void ad_hogremac_smash13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_smash14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_smash14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_melee (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_shoot1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_shoot1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_shoot2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_shoot2 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_shoot3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_shoot3 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_shoot4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_shoot4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_shoot5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_shoot5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_shoot6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_shoot6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_shoot7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_shoot7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painA1 ();
	QCPP_DONEG ();
}
void ad_hogremac_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painA2 ();
	QCPP_DONEG ();
}
void ad_hogremac_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painA3 ();
	QCPP_DONEG ();
}
void ad_hogremac_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painA4 ();
	QCPP_DONEG ();
}
void ad_hogremac_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painA5 ();
	QCPP_DONEG ();
}
void ad_hogremac_painB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB1 ();
	QCPP_DONEG ();
}
void ad_hogremac_painB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB2 ();
	QCPP_DONEG ();
}
void ad_hogremac_painB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB3 ();
	QCPP_DONEG ();
}
void ad_hogremac_painB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB5 ();
	QCPP_DONEG ();
}
void ad_hogremac_painB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB11 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB12 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painB13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC1 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC2 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC3 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC4 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC6 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC7 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC8 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC9 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC11 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC12 ();
	QCPP_DONEG ();
}
void ad_hogremac_painC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC15 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painC16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC16 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_painC17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_painC17 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hogremac_dieA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA2 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA3 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA5 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA6 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA7 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieA10 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB1 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB2 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB3 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB4 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB5 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB6 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB7 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB8 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB9 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB10 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB11 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB12 ();
	QCPP_DONEG ();
}
void ad_hogremac_dieB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB13 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_dieB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_dieB14 (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_die ();
	QCPP_DONEG ();
}
void ad_hogremac_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_hogremac_wakeup1a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_wakeup1a (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_wakeup2a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_wakeup2a ();
	QCPP_DONEG ();
}
void ad_hogremac_wakeup3a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_wakeup3a ();
	QCPP_DONEG ();
}
void ad_hogremac_wakeup4a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_wakeup4a ();
	QCPP_DONEG ();
}
void ad_hogremac_wakeup5a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_wakeup5a ();
	QCPP_DONEG ();
}
void ad_hogremac_wakeup6a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_wakeup6a ();
	QCPP_DONEG ();
}
void ad_hogremac_wakeup7a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_wakeup7a ();
	QCPP_DONEG ();
}
void ad_hogremac_wakeup8a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_wakeup8a ();
	QCPP_DONEG ();
}
void ad_hogremac_wakeup9a ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_wakeup9a ();
	QCPP_DONEG ();
}
void ad_monster_hogremac ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hogremac ();
	QCPP_DONEG ();
}
} // namespace qct
