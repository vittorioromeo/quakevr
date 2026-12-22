// ad_mon_boil.cpp -- the game code of QuakeC's ad/ad_mon_boil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_boil.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_boil.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "../vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_enemytarget = 3376;
constexpr int dmg = 518;
constexpr int angles_y = 20;
constexpr int movedir_y = 97;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_boil_stand1 = 13017;
constexpr int ad_boil_stand2 = 13018;
constexpr int ad_boil_stand3 = 13019;
constexpr int ad_boil_stand4 = 13020;
constexpr int ad_boil_stand5 = 13021;
constexpr int ad_boil_stand6 = 13022;
constexpr int ad_boil_stand7 = 13023;
constexpr int ad_boil_stand8 = 13024;
constexpr int ad_boil_stand9 = 13025;
constexpr int ad_boil_stand10 = 13026;
constexpr int ad_boil_stand11 = 13027;
constexpr int ad_boil_stand12 = 13028;
constexpr int ad_boil_stand13 = 13029;
constexpr int ad_boil_stand14 = 13030;
constexpr int ad_boil_stand15 = 13031;
constexpr int ad_boil_stand16 = 13032;
constexpr int ad_boil_walk1 = 13033;
constexpr int ad_boil_walk2 = 13034;
constexpr int ad_boil_walk3 = 13035;
constexpr int ad_boil_walk4 = 13036;
constexpr int ad_boil_walk5 = 13037;
constexpr int ad_boil_walk6 = 13038;
constexpr int ad_boil_walk7 = 13039;
constexpr int ad_boil_walk8 = 13040;
constexpr int ad_boil_walk9 = 13041;
constexpr int ad_boil_walk10 = 13042;
constexpr int ad_boil_walk11 = 13043;
constexpr int ad_boil_walk12 = 13044;
constexpr int ad_boil_walk13 = 13045;
constexpr int ad_boil_walk14 = 13046;
constexpr int ad_boil_walk15 = 13047;
constexpr int ad_boil_walk16 = 13048;
constexpr int ad_boil_run1 = 13049;
constexpr int ad_boil_run2 = 13050;
constexpr int ad_boil_run3 = 13051;
constexpr int ad_boil_run4 = 13052;
constexpr int ad_boil_run5 = 13053;
constexpr int ad_boil_run6 = 13054;
constexpr int ad_boil_run7 = 13055;
constexpr int ad_boil_run8 = 13056;
constexpr int ad_boil_expl1 = 13057;
constexpr int ad_boil_expl2 = 13058;
constexpr int ad_boil_expl3 = 13059;
constexpr int ad_boil_expl4 = 13060;
constexpr int ad_boil_expl5 = 13061;
constexpr int ad_boil_expl6 = 13062;
constexpr int ad_boil_expl7 = 13063;
constexpr int ad_boil_expl8 = 13064;
constexpr int ad_boil_expl9 = 13065;
constexpr int ad_boil_suicide = 13066;
constexpr int ad_boil_checktarget = 13067;
constexpr int ad_boil_squirtblood = 13068;
constexpr int ad_boil_hoba1 = 13069;
constexpr int ad_boil_hoba2 = 13070;
constexpr int ad_boil_hoba3 = 13071;
constexpr int ad_boil_hoba4 = 13072;
constexpr int ad_boil_HexpA1 = 13073;
constexpr int ad_boil_HexpA2 = 13074;
constexpr int ad_boil_HexpA3 = 13075;
constexpr int ad_boil_HexpA4 = 13076;
constexpr int ad_boil_HexpA5 = 13077;
constexpr int ad_boil_HexpA6 = 13078;
constexpr int ad_boil_HexpA7 = 13079;
constexpr int ad_boil_HexpA8 = 13080;
constexpr int ad_boil_HexpA9 = 13081;
constexpr int ad_boil_hobb1 = 13082;
constexpr int ad_boil_hobb2 = 13083;
constexpr int ad_boil_hobb3 = 13084;
constexpr int ad_boil_hobb4 = 13085;
constexpr int ad_boil_HexpB1 = 13086;
constexpr int ad_boil_HexpB2 = 13087;
constexpr int ad_boil_HexpB3 = 13088;
constexpr int ad_boil_HexpB4 = 13089;
constexpr int ad_boil_HexpB5 = 13090;
constexpr int ad_boil_HexpB6 = 13091;
constexpr int ad_boil_HexpB7 = 13092;
constexpr int ad_boil_HexpB8 = 13093;
constexpr int ad_boil_HexpB9 = 13094;
constexpr int ad_boil_pain = 13095;
constexpr int ad_boil_explode = 13096;
constexpr int ad_boil_die = 13097;
constexpr int ad_monster_boil = 13098;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_mon_boil_mdl {68868}; // "progs/mon_boil.mdl"
constexpr game::StrImm was_blown_away_by_a_boil {68872}; // " was blown away by a Boil\n"
constexpr game::StrImm zombie_boil_explode_wav {68867}; // "zombie/boil_explode.wav"
constexpr game::StrImm zombie_boil_idle1_wav {68869}; // "zombie/boil_idle1.wav"
constexpr game::StrImm zombie_boil_idle2_wav {68870}; // "zombie/boil_idle2.wav"
constexpr game::StrImm zombie_boil_sight_wav {68871}; // "zombie/boil_sight.wav"
constexpr game::StrImm zombie_boil_squirt_wav {68866}; // "zombie/boil_squirt.wav"
constexpr game::StrImm zombie_boil_windup_wav {68865}; // "zombie/boil_windup.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_boil.qc:25
void ad_boil_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand1);
	// void() ad_boil_stand1 = [ $stand1, ad_boil_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();}
	game::self ().state (0.0f, G->ad_boil_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:26
void ad_boil_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand2);
	// void() ad_boil_stand2 = [ $stand2, ad_boil_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_boil_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:27
void ad_boil_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand3);
	// void() ad_boil_stand3 = [ $stand3, ad_boil_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_boil_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:28
void ad_boil_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand4);
	// void() ad_boil_stand4 = [ $stand4, ad_boil_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_boil_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:29
void ad_boil_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand5);
	// void() ad_boil_stand5 = [ $stand5, ad_boil_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_boil_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:30
void ad_boil_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand6);
	// void() ad_boil_stand6 = [ $stand6, ad_boil_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_boil_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:31
void ad_boil_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand7);
	// void() ad_boil_stand7 = [ $stand7, ad_boil_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_boil_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:32
void ad_boil_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand8);
	// void() ad_boil_stand8 = [ $stand8, ad_boil_stand9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_boil_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:33
void ad_boil_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand9);
	// void() ad_boil_stand9 = [ $stand9, ad_boil_stand10 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_boil_stand10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:34
void ad_boil_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand10);
	// void() ad_boil_stand10 = [ $stand10, ad_boil_stand11 ] {ad_ai_stand();};
	game::self ().state (9.0f, G->ad_boil_stand11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:35
void ad_boil_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand11);
	// void() ad_boil_stand11 = [ $stand11, ad_boil_stand12 ] {ad_ai_stand();};
	game::self ().state (10.0f, G->ad_boil_stand12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:36
void ad_boil_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand12);
	// void() ad_boil_stand12 = [ $stand12, ad_boil_stand13 ] {ad_ai_stand();};
	game::self ().state (11.0f, G->ad_boil_stand13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:37
void ad_boil_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand13);
	// void() ad_boil_stand13 = [ $stand13, ad_boil_stand14 ] {ad_ai_stand();};
	game::self ().state (12.0f, G->ad_boil_stand14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:38
void ad_boil_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand14);
	// void() ad_boil_stand14 = [ $stand14, ad_boil_stand15 ] {ad_ai_stand();};
	game::self ().state (13.0f, G->ad_boil_stand15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:39
void ad_boil_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand15);
	// void() ad_boil_stand15 = [ $stand15, ad_boil_stand16 ] {ad_ai_stand();};
	game::self ().state (14.0f, G->ad_boil_stand16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:40
void ad_boil_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_stand16);
	// void() ad_boil_stand16 = [ $stand16, ad_boil_stand1 ] {ad_ai_stand();};
	game::self ().state (15.0f, G->ad_boil_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_boil.qc:43
void ad_boil_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk1);
	// void() ad_boil_walk1 = [ $walk1, ad_boil_walk2 ] {
	game::self ().state (16.0f, G->ad_boil_walk2);
	// ad_monster_idle_sound(); ad_ai_walk(0);};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_boil.qc:45
void ad_boil_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk2);
	// void() ad_boil_walk2 = [ $walk2, ad_boil_walk3 ] {ad_monster_footstep(ad_TRUE);ad_ai_walk(3);};
	game::self ().state (17.0f, G->ad_boil_walk3);
	qc::ad_monster_footstep (game::self (), G->TRUE_);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_boil.qc:46
void ad_boil_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk3);
	// void() ad_boil_walk3 = [ $walk3, ad_boil_walk4 ] {ad_ai_walk(4);};
	game::self ().state (18.0f, G->ad_boil_walk4);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_boil.qc:47
void ad_boil_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk4);
	// void() ad_boil_walk4 = [ $walk4, ad_boil_walk5 ] {ad_ai_walk(3);};
	game::self ().state (19.0f, G->ad_boil_walk5);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_boil.qc:48
void ad_boil_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk5);
	// void() ad_boil_walk5 = [ $walk5, ad_boil_walk6 ] {ad_ai_walk(3);};
	game::self ().state (20.0f, G->ad_boil_walk6);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_boil.qc:49
void ad_boil_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk6);
	// void() ad_boil_walk6 = [ $walk6, ad_boil_walk7 ] {ad_ai_walk(2);};
	game::self ().state (21.0f, G->ad_boil_walk7);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_boil.qc:50
void ad_boil_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk7);
	// void() ad_boil_walk7 = [ $walk7, ad_boil_walk8 ] {ad_ai_walk(1);};
	game::self ().state (22.0f, G->ad_boil_walk8);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_boil.qc:51
void ad_boil_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk8);
	// void() ad_boil_walk8 = [ $walk8, ad_boil_walk9 ] {ad_ai_walk(2);};
	game::self ().state (23.0f, G->ad_boil_walk9);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_boil.qc:53
void ad_boil_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk9);
	// void() ad_boil_walk9 = [ $walk9, ad_boil_walk10 ] {ad_ai_walk(0);};
	game::self ().state (24.0f, G->ad_boil_walk10);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_boil.qc:54
void ad_boil_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk10);
	// void() ad_boil_walk10 = [ $walk10, ad_boil_walk11 ] {ad_monster_footstep(ad_TRUE);ad_ai_walk(3);};
	game::self ().state (25.0f, G->ad_boil_walk11);
	qc::ad_monster_footstep (game::self (), G->TRUE_);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_boil.qc:55
void ad_boil_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk11);
	// void() ad_boil_walk11 = [ $walk11, ad_boil_walk12 ] {ad_ai_walk(1);};
	game::self ().state (26.0f, G->ad_boil_walk12);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_boil.qc:56
void ad_boil_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk12);
	// void() ad_boil_walk12 = [ $walk12, ad_boil_walk13 ] {ad_ai_walk(2);};
	game::self ().state (27.0f, G->ad_boil_walk13);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_boil.qc:57
void ad_boil_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk13);
	// void() ad_boil_walk13 = [ $walk13, ad_boil_walk14 ] {ad_ai_walk(3);};
	game::self ().state (28.0f, G->ad_boil_walk14);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_boil.qc:58
void ad_boil_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk14);
	// void() ad_boil_walk14 = [ $walk14, ad_boil_walk15 ] {ad_ai_walk(3);};
	game::self ().state (29.0f, G->ad_boil_walk15);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_boil.qc:59
void ad_boil_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk15);
	// void() ad_boil_walk15 = [ $walk15, ad_boil_walk16 ] {ad_ai_walk(2);};
	game::self ().state (30.0f, G->ad_boil_walk16);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_boil.qc:60
void ad_boil_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_walk16);
	// void() ad_boil_walk16 = [ $walk16, ad_boil_walk1 ] {ad_ai_walk(2);};
	game::self ().state (31.0f, G->ad_boil_walk1);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_boil.qc:75
void ad_boil_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_run1);
	// void() ad_boil_run1 = [ $run1, ad_boil_run2 ] {ad_monster_footstep(ad_TRUE);ad_ai_run(4);};
	game::self ().state (32.0f, G->ad_boil_run2);
	qc::ad_monster_footstep (game::self (), G->TRUE_);
	qc::ad_ai_run (4.0f);
}

// ad/ad_mon_boil.qc:76
void ad_boil_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_run2);
	// void() ad_boil_run2 = [ $run2, ad_boil_run3 ] {ad_monster_idle_sound(); ad_ai_run(16);};
	game::self ().state (33.0f, G->ad_boil_run3);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_boil.qc:77
void ad_boil_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_run3);
	// void() ad_boil_run3 = [ $run3, ad_boil_run4 ] {ad_ai_run(8);};
	game::self ().state (34.0f, G->ad_boil_run4);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_boil.qc:78
void ad_boil_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_run4);
	// void() ad_boil_run4 = [ $run4, ad_boil_run5 ] {ad_ai_run(4);};
	game::self ().state (35.0f, G->ad_boil_run5);
	qc::ad_ai_run (4.0f);
}

// ad/ad_mon_boil.qc:79
void ad_boil_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_run5);
	// void() ad_boil_run5 = [ $run5, ad_boil_run6 ] {ad_monster_footstep(ad_TRUE);ad_ai_run(4);};
	game::self ().state (36.0f, G->ad_boil_run6);
	qc::ad_monster_footstep (game::self (), G->TRUE_);
	qc::ad_ai_run (4.0f);
}

// ad/ad_mon_boil.qc:80
void ad_boil_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_run6);
	// void() ad_boil_run6 = [ $run6, ad_boil_run7 ] {ad_ai_run(16);};
	game::self ().state (37.0f, G->ad_boil_run7);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_boil.qc:81
void ad_boil_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_run7);
	// void() ad_boil_run7 = [ $run7, ad_boil_run8 ] {ad_ai_run(8);};
	game::self ().state (38.0f, G->ad_boil_run8);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_boil.qc:82
void ad_boil_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_run8);
	// void() ad_boil_run8 = [ $run8, ad_boil_run1 ] {ad_ai_run(4);};
	game::self ().state (39.0f, G->ad_boil_run1);
	qc::ad_ai_run (4.0f);
}

// ad/ad_mon_boil.qc:87
void ad_boil_expl1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_expl1);
	// void() ad_boil_expl1 = [ $explode1, ad_boil_expl2 ] {ad_ai_face();
	self.state (40.0f, G->ad_boil_expl2);
	qc::ad_ai_face (self);
	// sound (self, ad_CHAN_VOICE, "zombie/boil_windup.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_boil_windup_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_boil.qc:89
void ad_boil_expl2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_expl2);
	// void() ad_boil_expl2 = [ $explode2, ad_boil_expl3 ] {ad_ai_face();};
	self.state (41.0f, G->ad_boil_expl3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_boil.qc:90
void ad_boil_expl3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_expl3);
	// void() ad_boil_expl3 = [ $explode3, ad_boil_expl4 ] {ad_ai_face();};
	self.state (42.0f, G->ad_boil_expl4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_boil.qc:91
void ad_boil_expl4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_expl4);
	// void() ad_boil_expl4 = [ $explode4, ad_boil_expl5 ] {ad_ai_face();};
	self.state (43.0f, G->ad_boil_expl5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_boil.qc:92
void ad_boil_expl5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_expl5);
	// void() ad_boil_expl5 = [ $explode5, ad_boil_expl6 ] {ad_ai_face();};
	self.state (44.0f, G->ad_boil_expl6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_boil.qc:93
void ad_boil_expl6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_expl6);
	// void() ad_boil_expl6 = [ $explode6, ad_boil_expl7 ] {ad_ai_face();};
	self.state (45.0f, G->ad_boil_expl7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_boil.qc:94
void ad_boil_expl7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_expl7);
	// void() ad_boil_expl7 = [ $explode7, ad_boil_expl8 ] {ad_ai_face();};
	self.state (46.0f, G->ad_boil_expl8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_boil.qc:95
void ad_boil_expl8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_expl8);
	// void() ad_boil_expl8 = [ $explode8, ad_boil_expl9 ] {ad_ai_face();};
	self.state (47.0f, G->ad_boil_expl9);
	qc::ad_ai_face (self);
}

// ad/ad_mon_boil.qc:96
void ad_boil_expl9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_expl9);
	// void() ad_boil_expl9 = [ $explode9, ad_boil_expl9 ] {
	game::self ().state (48.0f, G->ad_boil_expl9);
	// ad_T_Damage (self, self, self, self.health+1, ad_NOARMOR);
	qc::ad_T_Damage (G->self, G->self, G->self, E (G->self)->health + 1.0f, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_boil.qc:104
void ad_boil_suicide ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_suicide);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;
	game::self ().set (&qfields::use, G->ad_SUB_Null);
	// ad_T_Damage (self, self, self.enemy, self.health+1, ad_NOARMOR);
	qc::ad_T_Damage (G->self, G->self, Ent (QI (E (G->self)->enemy.bits ())), E (G->self)->health + 1.0f, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_boil.qc:113
void ad_boil_checktarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_checktarget);
	int ad_client;
	// self.enemy = self.goalentity = world;
	game::self ().set (&qfields::goalentity, G->world);
	game::self ().set (&qfields::enemy, G->world);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		QCPP_DONE ();
		return;
	}
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		QCPP_DONE ();
		return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		QCPP_DONE ();
		return;
	}
	// ad_client = checkclient ();
	ad_client = bi::checkclient ().ofs ();
	// if (!ad_client) return ad_FALSE;
	if (!ad_client)
	{
		I (OFS_RETURN) = I (616);
		return;
	}
	// if (!(ad_client.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_DONE ();
		return;
	}
	// if (ad_client.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E (ad_client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QCPP_DONE ();
		return;
	}
	// if (ad_client.items & ad_IT_INVISIBILITY) return;
	if ((float)((int)E (ad_client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		QCPP_DONE ();
		return;
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (ad_client));
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		QCPP_DONE ();
		return;
	}
	// self.enemy = ad_client;
	game::self ().set (&qfields::enemy, Ent (ad_client));
	// self.ad_enemydist = ad_range_distance(ad_client, ad_FALSE);
	F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (ad_client), G->cVR_OffHand);
	game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
	// if (self.ad_enemydist < self.t_width) self.ad_th_melee();
	if (E (G->self)->ad_enemydist < E (G->self)->t_width)
	{
		QCALLD (E (G->self)->ad_th_melee);
	}
	// };
	QCPP_DONE ();
	return;
}

// ad/ad_mon_boil.qc:147
void ad_boil_squirtblood (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_squirtblood);
	float t0;
	// if (self.waitmin < time) {
	if (self->waitmin < G->time)
	{
		// self.waitmin = time + self.wait + random() * self.wait;
		t0 = G->time + self->wait;
		F (OFS_RETURN) = qbi::random ();
		t0 = t0 + (F (OFS_RETURN) * self->wait);
		self.set (&qfields::waitmin, t0);
		// sound (self, ad_CHAN_WEAPON, "zombie/boil_squirt.wav", 1, ad_ATTN_IDLE);
		qc::sound (self, G->TRUE_, qstr::zombie_boil_squirt_wav, 1.0f, G->VR_ATT_DAGGER_);
		// ad_SpawnProjectileMeat(self,self.origin,self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		qc::ad_SpawnProjectileMeat (self,
		                            self->origin,
		                            self->ad_brkvelbase.x,
		                            self->ad_brkvelbase.y,
		                            self->ad_brkvelbase.z);
		// if (random() < 0.25) ad_SpawnProjectileMeat(self,self.origin,self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		t0 = qbi::random () < 0.25f;
		if (QI (t0))
		{
			qc::ad_SpawnProjectileMeat (self,
			                            self->origin,
			                            self->ad_brkvelbase.x,
			                            self->ad_brkvelbase.y,
			                            self->ad_brkvelbase.z);
		}
		// };
	}
}

// ad/ad_mon_boil.qc:159
void ad_boil_hoba1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_hoba1);
	float t0, t1;
	// void() ad_boil_hoba1 = [ $hobA1, ad_boil_hoba2 ] {
	game::self ().state (49.0f, G->ad_boil_hoba2);
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
	// ad_monster_idle_sound();ad_boil_squirtblood();ad_boil_checktarget();
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_boil_squirtblood (game::self ());
	qc::ad_boil_checktarget ();
	// };
}

// ad/ad_mon_boil.qc:163
void ad_boil_hoba2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_hoba2);
	// void() ad_boil_hoba2 = [ $hobA2, ad_boil_hoba3 ] {ad_boil_checktarget();};
	game::self ().state (50.0f, G->ad_boil_hoba3);
	QCPP_CALL (550549, 0, qct::ad_boil_checktarget);
}

// ad/ad_mon_boil.qc:164
void ad_boil_hoba3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_hoba3);
	float t0, t1;
	// void() ad_boil_hoba3 = [ $hobA3, ad_boil_hoba4 ] {
	game::self ().state (51.0f, G->ad_boil_hoba4);
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
	// ad_boil_checktarget();};
	qc::ad_boil_checktarget ();
}

// ad/ad_mon_boil.qc:167
void ad_boil_hoba4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_hoba4);
	// void() ad_boil_hoba4 = [ $hobA2, ad_boil_hoba1 ] {ad_boil_checktarget();};
	game::self ().state (50.0f, G->ad_boil_hoba1);
	QCPP_CALL (550561, 0, qct::ad_boil_checktarget);
}

// ad/ad_mon_boil.qc:170
void ad_boil_HexpA1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpA1);
	// void() ad_boil_HexpA1 = [ $hobA2, ad_boil_HexpA2 ] {
	self.state (50.0f, G->ad_boil_HexpA2);
	// sound (self, ad_CHAN_VOICE, "zombie/boil_windup.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_boil_windup_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_boil.qc:172
void ad_boil_HexpA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpA2);
	// void() ad_boil_HexpA2 = [ $hobA3, ad_boil_HexpA3 ] {};
	game::self ().state (51.0f, G->ad_boil_HexpA3);
}

// ad/ad_mon_boil.qc:173
void ad_boil_HexpA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpA3);
	// void() ad_boil_HexpA3 = [ $hobA4, ad_boil_HexpA4 ] {};
	game::self ().state (52.0f, G->ad_boil_HexpA4);
}

// ad/ad_mon_boil.qc:174
void ad_boil_HexpA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpA4);
	// void() ad_boil_HexpA4 = [ $hobA5, ad_boil_HexpA5 ] {};
	game::self ().state (53.0f, G->ad_boil_HexpA5);
}

// ad/ad_mon_boil.qc:175
void ad_boil_HexpA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpA5);
	// void() ad_boil_HexpA5 = [ $hobA6, ad_boil_HexpA6 ] {};
	game::self ().state (54.0f, G->ad_boil_HexpA6);
}

// ad/ad_mon_boil.qc:176
void ad_boil_HexpA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpA6);
	// void() ad_boil_HexpA6 = [ $hobA7, ad_boil_HexpA7 ] {};
	game::self ().state (55.0f, G->ad_boil_HexpA7);
}

// ad/ad_mon_boil.qc:177
void ad_boil_HexpA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpA7);
	// void() ad_boil_HexpA7 = [ $hobA8, ad_boil_HexpA8 ] {};
	game::self ().state (56.0f, G->ad_boil_HexpA8);
}

// ad/ad_mon_boil.qc:178
void ad_boil_HexpA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpA8);
	// void() ad_boil_HexpA8 = [ $hobA9, ad_boil_HexpA9 ] {};
	game::self ().state (57.0f, G->ad_boil_HexpA9);
}

// ad/ad_mon_boil.qc:179
void ad_boil_HexpA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpA9);
	// void() ad_boil_HexpA9 = [ $hobA10, ad_boil_HexpA9 ] {ad_boil_suicide();};
	game::self ().state (58.0f, G->ad_boil_HexpA9);
	qc::ad_boil_suicide ();
}

// ad/ad_mon_boil.qc:182
void ad_boil_hobb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_hobb1);
	float t0, t1;
	// void() ad_boil_hobb1 = [ $hobB1, ad_boil_hobb2 ] {
	game::self ().state (59.0f, G->ad_boil_hobb2);
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
	// ad_monster_idle_sound();ad_boil_squirtblood();ad_boil_checktarget();
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_boil_squirtblood (game::self ());
	qc::ad_boil_checktarget ();
	// };
}

// ad/ad_mon_boil.qc:186
void ad_boil_hobb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_hobb2);
	// void() ad_boil_hobb2 = [ $hobB2, ad_boil_hobb3 ] {ad_boil_checktarget();};
	game::self ().state (60.0f, G->ad_boil_hobb3);
	QCPP_CALL (550600, 0, qct::ad_boil_checktarget);
}

// ad/ad_mon_boil.qc:187
void ad_boil_hobb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_hobb3);
	float t0, t1;
	// void() ad_boil_hobb3 = [ $hobB3, ad_boil_hobb4 ] {
	game::self ().state (61.0f, G->ad_boil_hobb4);
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
	// ad_boil_checktarget();};
	qc::ad_boil_checktarget ();
}

// ad/ad_mon_boil.qc:190
void ad_boil_hobb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_hobb4);
	// void() ad_boil_hobb4 = [ $hobB2, ad_boil_hobb1 ] {ad_boil_checktarget();};
	game::self ().state (60.0f, G->ad_boil_hobb1);
	QCPP_CALL (550612, 0, qct::ad_boil_checktarget);
}

// ad/ad_mon_boil.qc:193
void ad_boil_HexpB1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpB1);
	// void() ad_boil_HexpB1 = [ $hobB2, ad_boil_HexpB2 ] {
	self.state (60.0f, G->ad_boil_HexpB2);
	// sound (self, ad_CHAN_VOICE, "zombie/boil_windup.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_boil_windup_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_boil.qc:195
void ad_boil_HexpB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpB2);
	// void() ad_boil_HexpB2 = [ $hobB3, ad_boil_HexpB3 ] {};
	game::self ().state (61.0f, G->ad_boil_HexpB3);
}

// ad/ad_mon_boil.qc:196
void ad_boil_HexpB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpB3);
	// void() ad_boil_HexpB3 = [ $hobB4, ad_boil_HexpB4 ] {};
	game::self ().state (62.0f, G->ad_boil_HexpB4);
}

// ad/ad_mon_boil.qc:197
void ad_boil_HexpB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpB4);
	// void() ad_boil_HexpB4 = [ $hobB5, ad_boil_HexpB5 ] {};
	game::self ().state (63.0f, G->ad_boil_HexpB5);
}

// ad/ad_mon_boil.qc:198
void ad_boil_HexpB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpB5);
	// void() ad_boil_HexpB5 = [ $hobB6, ad_boil_HexpB6 ] {};
	game::self ().state (64.0f, G->ad_boil_HexpB6);
}

// ad/ad_mon_boil.qc:199
void ad_boil_HexpB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpB6);
	// void() ad_boil_HexpB6 = [ $hobB7, ad_boil_HexpB7 ] {};
	game::self ().state (65.0f, G->ad_boil_HexpB7);
}

// ad/ad_mon_boil.qc:200
void ad_boil_HexpB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpB7);
	// void() ad_boil_HexpB7 = [ $hobB8, ad_boil_HexpB8 ] {};
	game::self ().state (66.0f, G->ad_boil_HexpB8);
}

// ad/ad_mon_boil.qc:201
void ad_boil_HexpB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpB8);
	// void() ad_boil_HexpB8 = [ $hobB9, ad_boil_HexpB9 ] {};
	game::self ().state (67.0f, G->ad_boil_HexpB9);
}

// ad/ad_mon_boil.qc:202
void ad_boil_HexpB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_HexpB9);
	// void() ad_boil_HexpB9 = [ $hobB10, ad_boil_HexpB9 ] {ad_boil_suicide();};
	game::self ().state (68.0f, G->ad_boil_HexpB9);
	qc::ad_boil_suicide ();
}

// ad/ad_mon_boil.qc:208
void ad_boil_pain (Ent self, Ent, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_pain);
	bool t0;
	// ad_SpawnProjectileSmoke(self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
	qc::ad_SpawnProjectileSmoke (self->origin, self->ad_brkvelbase.x, self->ad_brkvelbase.y, self->ad_brkvelbase.z);
	// ad_SpawnProjectileMeat(self,self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
	qc::ad_SpawnProjectileMeat (self, self->origin, self->ad_brkvelbase.x, self->ad_brkvelbase.y, self->ad_brkvelbase.z);
	// if (random() < 0.5) {
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		// ad_SpawnProjectileSmoke(self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		qc::ad_SpawnProjectileSmoke (self->origin, self->ad_brkvelbase.x, self->ad_brkvelbase.y, self->ad_brkvelbase.z);
		// ad_SpawnProjectileMeat(self,self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		qc::ad_SpawnProjectileMeat (self,
		                            self->origin,
		                            self->ad_brkvelbase.x,
		                            self->ad_brkvelbase.y,
		                            self->ad_brkvelbase.z);
	}
	// return;
}

// ad/ad_mon_boil.qc:223
void ad_boil_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_explode);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0, v1;
	// self.ad_enemytarget = findradius(self.origin, self.ad_death_dmg+40);
	// (Listed first, as ad_T_RadiusDamage's: what blows up at once here, a loose fuel tank or id1's own box, links .chain
	// anew. AD's boxes burst a moment later, so AD's boil never lost a victim to one.)
	RadiusList victims (E (G->self)->origin, E (G->self)->ad_death_dmg + 40.0f);
	game::self ().set (&qfields::ad_enemytarget, Ent (victims.next ()));
	// while(self.ad_enemytarget) {
	for (;;)
	{
		frame.loop ();
		if (!E (G->self)->ad_enemytarget)
			break;
		// if (self.ad_enemytarget != world && self.ad_enemytarget != self && self.ad_enemytarget.ad_bossflag == 0) {
		t0 = E (G->self)->ad_enemytarget != G->world;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_enemytarget != G->self);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (E (G->self)->ad_enemytarget)->ad_bossflag == 0.0f);
		}
		if (t0 && QF (t1))
		{
			// if (ad_ai_foundbreakable(self.enemy, self.ad_enemytarget,ad_TRUE) &&
			t0 = qc::ad_ai_foundbreakable (Ent (QI (E (G->self)->enemy.bits ())),
			                               Ent (QI (E (G->self)->ad_enemytarget.bits ())),
			                               G->TRUE_);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				// self.ad_enemytarget.ad_brktrigmissile != 0) {
				t1 = QI (E (E (G->self)->ad_enemytarget)->ad_brktrigmissile != 0.0f);
			}
			if (t0 && QF (t1))
			{
				// ad_trigger_ent(self.ad_enemytarget, self.enemy);
				qc::ad_trigger_ent (Ent (QI (E (G->self)->ad_enemytarget.bits ())), Ent (QI (E (G->self)->enemy.bits ())));
				// else {
				// if (self.ad_enemytarget.takedamage > 0 && self.ad_enemytarget.ad_noradiusdmg == 0) {
			}
			else
			{
				t0 = E (E (G->self)->ad_enemytarget)->takedamage > 0.0f;
				if (QI (t0))
				{
					t1 = QI (E (E (G->self)->ad_enemytarget)->ad_noradiusdmg == 0.0f);
				}
				if (t0 && QF (t1))
				{
					// if (self.ad_enemytarget.flags & ad_FL_MONSTER)
					if ((float)((int)E (E (G->self)->ad_enemytarget)->flags & (int)G->FL_MONSTER_) != 0.0f)
					{
						// self.dmg = self.ad_death_dmg * self.ad_infightextra;
						t0 = E (G->self)->ad_death_dmg * E (G->self)->ad_infightextra;
						t1 = QCPP_ADDRESS (G->self, fld::dmg, 550719);
						QCPP_STOREP (t1, QI (t0));
						// else {
						// self.pos1 = self.ad_enemytarget.origin + (self.ad_enemytarget.mins + self.ad_enemytarget.maxs)*0.5;
					}
					else
					{
						v0 = E (E (G->self)->ad_enemytarget)->origin;
						v1 = E (E (G->self)->ad_enemytarget)->mins;
						v0 = v0 + ((v1 + E (E (G->self)->ad_enemytarget)->maxs) * 0.5f);
						game::self ().set (&qfields::pos1, v0);
						// self.dmg = 0.5*vlen (self.origin - self.pos1);
						t0 = 0.5f * qbi::vlen (E (G->self)->origin - E (G->self)->pos1);
						game::self ().set (&qfields::dmg, t0);
						// if (self.dmg < 0) self.dmg = 0;
						if (E (G->self)->dmg < 0.0f)
						{
							game::self ().set (&qfields::dmg, 0.0f);
						}
						// self.dmg = self.ad_death_dmg - self.dmg;
						t0 = E (G->self)->ad_death_dmg - E (G->self)->dmg;
						t1 = QCPP_ADDRESS (G->self, fld::dmg, 550748);
						QCPP_STOREP (t1, QI (t0));
						// if (self.dmg > 0 && self.ad_enemytarget.health > 0) {
					}
					t0 = E (G->self)->dmg > 0.0f;
					if (QI (t0))
					{
						t1 = QI (E (E (G->self)->ad_enemytarget)->health > 0.0f);
					}
					if (t0 && QF (t1))
					{
						// if (ad_CanDamage (self.ad_enemytarget, self))
						t0 = qc::ad_CanDamage (Ent (QI (E (G->self)->ad_enemytarget.bits ())), G->self) != 0.0f;
						if (QI (t0))
						{
							// ad_T_Damage (self.ad_enemytarget, self, self.enemy, self.dmg, ad_DAMARMOR);
							qc::ad_T_Damage (Ent (QI (E (G->self)->ad_enemytarget.bits ())),
							                 G->self,
							                 Ent (QI (E (G->self)->enemy.bits ())),
							                 E (G->self)->dmg,
							                 G->TRUE_);
						}
						// if (self.dmg > 0 && self.ad_poisonous == ad_TRUE) ad_PoisonDeBuff(self.ad_enemytarget);
						t0 = E (G->self)->dmg > 0.0f;
						if (QI (t0))
						{
							t1 = QI (E (G->self)->ad_poisonous == G->TRUE_);
						}
						if (t0 && QF (t1))
						{
							qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->ad_enemytarget.bits ())));
						}
						// self.ad_enemytarget = self.ad_enemytarget.chain;
					}
				}
			}
		}
		game::self ().set (&qfields::ad_enemytarget, Ent (victims.next ()));
	}
	// }
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
		qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		// WriteByte (ad_MSG_BROADCAST, 51);
		qc::WriteByte (to::everyoneLossy (), 51.0f);
		// WriteByte (ad_MSG_BROADCAST, 8);
		qc::WriteByte (to::everyoneLossy (), 8.0f);
		// else {
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		// if (self.healamount > 0) ad_DropHealthpack();
	}
	if (E (G->self)->healamount > 0.0f)
	{
		qc::ad_DropHealthpack (game::self ());
	}
	// };
}

// ad/ad_mon_boil.qc:327
void ad_boil_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_boil_die);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound (self, ad_CHAN_AUTO, "zombie/boil_explode.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->cVR_OffHand, qstr::zombie_boil_explode_wav, 1.0f, G->TRUE_);
	// self.think = ad_boil_explode;
	game::self ().set (&qfields::think, G->ad_boil_explode);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_boil.qc:345
void ad_monster_boil ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_boil);
	const Ent self = game::self ();
	float t0, t1;
	glm::vec3 v0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_boil.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_boil_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// self.ad_idle_sound = "zombie/boil_idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::zombie_boil_idle1_wav);
	// self.ad_idle_sound2 = "zombie/boil_idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::zombie_boil_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// self.ad_sight_sound = "zombie/boil_sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::zombie_boil_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = ad_SOUND_EMPTY;
	self.set (&qfields::ad_pain_sound, game::Str (G->ad_SOUND_EMPTY));
	// precache_sound ("zombie/boil_squirt.wav");
	bi::precache_sound (qstr::zombie_boil_squirt_wav);
	// precache_sound ("zombie/boil_windup.wav");
	bi::precache_sound (qstr::zombie_boil_windup_wav);
	// precache_sound ("zombie/boil_explode.wav");
	bi::precache_sound (qstr::zombie_boil_explode_wav);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// if (self.healamount > 0) ad_CacheHealthpacks();
	if (self->healamount > 0.0f)
	{
		qc::ad_CacheHealthpacks ();
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 40;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 40.0f);
	}
	// self.ad_gibhealth = -60;    // Never used
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // In one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;    // Has gib splash
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Tiny feet
	self.set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_gibondeath = ad_TRUE;    // Always blow up!
	self.set (&qfields::ad_gibondeath, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_BOIL;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, G->VR_PROP_BREAK_HEALTH_);
	}
	// if (self.ad_infightextra < 1) self.ad_infightextra = 16;
	if (self->ad_infightextra < 1.0f)
	{
		self.set (&qfields::ad_infightextra, 16.0f);
	}
	// self.ad_attack_instant = 1;   // Start moving right away
	self.set (&qfields::ad_attack_instant, 1.0f);
	// self.ad_deathstring = " was blown away by a Boil\n";
	self.set (&qfields::ad_deathstring, qstr::was_blown_away_by_a_boil);
	// if (self.wait < 1) self.wait = 4;
	if (self->wait < 1.0f)
	{
		self.set (&qfields::wait, 4.0f);
	}
	// self.waitmin = time + self.wait + random() * self.wait;
	t0 = G->time + self->wait;
	F (OFS_RETURN) = qbi::random ();
	t0 = t0 + (F (OFS_RETURN) * self->wait);
	self.set (&qfields::waitmin, t0);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI (self->ad_exactskin))
	{
		self.set (&qfields::ad_randomskin, 4.0f);
	}
	// self.ad_brkvelbase = '200 50 150';
	self.set (&qfields::ad_brkvelbase, glm::vec3 (200.0f, 50.0f, 150.0f));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_BoilCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_BoilCheckAttack);
	// self.ad_th_pain = ad_boil_pain;
	self.set (&qfields::ad_th_pain, G->ad_boil_pain);
	// self.ad_th_die = ad_boil_die;
	self.set (&qfields::ad_th_die, G->ad_boil_die);
	// self.ad_classtype = ad_CT_MONBOIL;
	self.set (&qfields::ad_classtype, G->ad_CT_MONBOIL);
	// self.ad_classgroup = ad_CG_SPAWN;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPAWN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ( ad_MON_BOIL_HOBBLED | ad_MON_BOIL_HANGING)) {
	if ((float)((int)self->spawnflags & (int)6.0f) != 0.0f)
	{
		// if (random() < 0.5) {
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_boil_hoba1;
			self.set (&qfields::ad_th_run, G->ad_boil_hoba1);
			self.set (&qfields::ad_th_walk, G->ad_boil_hoba1);
			self.set (&qfields::ad_th_stand, G->ad_boil_hoba1);
			// self.ad_th_melee = ad_boil_HexpA1;
			self.set (&qfields::ad_th_melee, G->ad_boil_HexpA1);
			// else {
			// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_boil_hobb1;
		}
		else
		{
			self.set (&qfields::ad_th_run, G->ad_boil_hobb1);
			self.set (&qfields::ad_th_walk, G->ad_boil_hobb1);
			self.set (&qfields::ad_th_stand, G->ad_boil_hobb1);
			// self.ad_th_melee = ad_boil_HexpB1;
			self.set (&qfields::ad_th_melee, G->ad_boil_HexpB1);
			// self.ad_movespeed = -1;
		}
		self.set (&qfields::ad_movespeed, -1.0f);
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SPAWN_ANGRY);
		t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
		self.set (&qfields::spawnflags, t0);
		// self.ad_angrytarget = "";
		self.set (&qfields::ad_angrytarget, qstr::empty);
		// self.ad_think1 = ad_boil_suicide;
		self.set (&qfields::ad_think1, G->ad_boil_suicide);
		// self.ad_sight_sound = ad_SOUND_EMPTY;
		self.set (&qfields::ad_sight_sound, game::Str (G->ad_SOUND_EMPTY));
		// if (self.t_width < 1) self.t_width = ad_MONAI_HOBBLEBOIL;
		if (self->t_width < 1.0f)
		{
			self.set (&qfields::t_width, G->TOOCLOSE_CHARMER_DISTANCE_);
		}
		// if (self.spawnflags & ad_MON_BOIL_HANGING) {
	}
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.angles_y < 0) self.angles_y = 360;
		if (self->angles.y < 0.0f)
		{
			QSETF (G->self, fld::angles_y, 551010, 360.0f);
		}
		// self.movedir = '0 0 0';
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.movedir_y = ad_anglemod(self.angles_y + 180);
		F (OFS_RETURN) = qc::ad_anglemod (self->angles.y + 180.0f);
		QSETF (G->self, fld::movedir_y, 551017, F (OFS_RETURN));
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// self.angles = self.movedir + vectoangles(v_up);
		v0 = self->movedir;
		v0 = v0 + bi::vectoangles (G->v_up);
		self.set (&qfields::angles, v0);
		// self.origin = self.origin + v_forward*10;
		self.set (&qfields::origin, self->origin + (G->v_forward * 10.0f));
		// self.ad_classmove = ad_MON_MOVEFLY;
		self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
		// self.flags = self.flags | ad_FL_FLY;
		self.set (&qfields::flags, (float)((int)self->flags | (int)G->TRUE_));
		// self.ad_brkvelbase = '100 50 150';
		self.set (&qfields::ad_brkvelbase, glm::vec3 (100.0f, 50.0f, 150.0f));
		// else if (self.spawnflags & ad_MON_BOIL_HOBBLED) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.angles_y < 0) self.angles_y = rint(random()*360);
		if (self->angles.y < 0.0f)
		{
			F (OFS_RETURN) = qbi::rint (qbi::random () * 360.0f);
			QSETF (G->self, fld::angles_y, 551051, F (OFS_RETURN));
		}
		// self.ad_brkvelbase = '100 300 100';
		self.set (&qfields::ad_brkvelbase, glm::vec3 (100.0f, 300.0f, 100.0f));
		// else {
		// if (self.t_width < 1) self.t_width = ad_MONAI_MELEEBOIL;
	}
	else
	{
		if (self->t_width < 1.0f)
		{
			self.set (&qfields::t_width, G->VR_TD_FROM_);
		}
		// self.ad_th_stand = ad_boil_stand1;
		self.set (&qfields::ad_th_stand, G->ad_boil_stand1);
		// self.ad_th_walk = ad_boil_walk1;
		self.set (&qfields::ad_th_walk, G->ad_boil_walk1);
		// self.ad_th_run = ad_boil_run1;
		self.set (&qfields::ad_th_run, G->ad_boil_run1);
		// self.ad_th_melee = ad_boil_expl1;
		self.set (&qfields::ad_th_melee, G->ad_boil_expl1);
		// if (self.ad_randomized > 0) {
	}
	if (self->ad_randomized > 0.0f)
	{
		// self.nextthink = time + 0.1 + (random()*0.2);
		t0 = G->time + 0.100000001f;
		t1 = qbi::random () * 0.200000003f;
		t0 = t0 + t1;
		self.set (&qfields::nextthink, t0);
		// self.think = ad_monster_start;
		self.set (&qfields::think, G->ad_monster_start);
		// };
		return;
	}
	// else ad_monster_start();
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_boil_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand1 ();
	QCPP_DONEG ();
}
void ad_boil_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand2 ();
	QCPP_DONEG ();
}
void ad_boil_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand3 ();
	QCPP_DONEG ();
}
void ad_boil_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand4 ();
	QCPP_DONEG ();
}
void ad_boil_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand5 ();
	QCPP_DONEG ();
}
void ad_boil_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand6 ();
	QCPP_DONEG ();
}
void ad_boil_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand7 ();
	QCPP_DONEG ();
}
void ad_boil_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand8 ();
	QCPP_DONEG ();
}
void ad_boil_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand9 ();
	QCPP_DONEG ();
}
void ad_boil_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand10 ();
	QCPP_DONEG ();
}
void ad_boil_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand11 ();
	QCPP_DONEG ();
}
void ad_boil_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand12 ();
	QCPP_DONEG ();
}
void ad_boil_stand13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand13 ();
	QCPP_DONEG ();
}
void ad_boil_stand14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand14 ();
	QCPP_DONEG ();
}
void ad_boil_stand15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand15 ();
	QCPP_DONEG ();
}
void ad_boil_stand16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_stand16 ();
	QCPP_DONEG ();
}
void ad_boil_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk1 ();
	QCPP_DONEG ();
}
void ad_boil_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk2 ();
	QCPP_DONEG ();
}
void ad_boil_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk3 ();
	QCPP_DONEG ();
}
void ad_boil_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk4 ();
	QCPP_DONEG ();
}
void ad_boil_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk5 ();
	QCPP_DONEG ();
}
void ad_boil_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk6 ();
	QCPP_DONEG ();
}
void ad_boil_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk7 ();
	QCPP_DONEG ();
}
void ad_boil_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk8 ();
	QCPP_DONEG ();
}
void ad_boil_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk9 ();
	QCPP_DONEG ();
}
void ad_boil_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk10 ();
	QCPP_DONEG ();
}
void ad_boil_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk11 ();
	QCPP_DONEG ();
}
void ad_boil_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk12 ();
	QCPP_DONEG ();
}
void ad_boil_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk13 ();
	QCPP_DONEG ();
}
void ad_boil_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk14 ();
	QCPP_DONEG ();
}
void ad_boil_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk15 ();
	QCPP_DONEG ();
}
void ad_boil_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_walk16 ();
	QCPP_DONEG ();
}
void ad_boil_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_run1 ();
	QCPP_DONEG ();
}
void ad_boil_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_run2 ();
	QCPP_DONEG ();
}
void ad_boil_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_run3 ();
	QCPP_DONEG ();
}
void ad_boil_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_run4 ();
	QCPP_DONEG ();
}
void ad_boil_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_run5 ();
	QCPP_DONEG ();
}
void ad_boil_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_run6 ();
	QCPP_DONEG ();
}
void ad_boil_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_run7 ();
	QCPP_DONEG ();
}
void ad_boil_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_run8 ();
	QCPP_DONEG ();
}
void ad_boil_expl1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_expl1 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_expl2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_expl2 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_expl3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_expl3 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_expl4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_expl4 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_expl5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_expl5 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_expl6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_expl6 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_expl7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_expl7 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_expl8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_expl8 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_expl9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_expl9 ();
	QCPP_DONEG ();
}
void ad_boil_suicide ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_suicide ();
	QCPP_DONEG ();
}
void ad_boil_checktarget ()
{
	qc::ad_boil_checktarget ();
}
void ad_boil_squirtblood ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_squirtblood (game::self ());
	QCPP_DONEG ();
}
void ad_boil_hoba1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_hoba1 ();
	QCPP_DONEG ();
}
void ad_boil_hoba2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_hoba2 ();
	QCPP_DONEG ();
}
void ad_boil_hoba3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_hoba3 ();
	QCPP_DONEG ();
}
void ad_boil_hoba4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_hoba4 ();
	QCPP_DONEG ();
}
void ad_boil_HexpA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpA1 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_HexpA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpA2 ();
	QCPP_DONEG ();
}
void ad_boil_HexpA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpA3 ();
	QCPP_DONEG ();
}
void ad_boil_HexpA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpA4 ();
	QCPP_DONEG ();
}
void ad_boil_HexpA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpA5 ();
	QCPP_DONEG ();
}
void ad_boil_HexpA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpA6 ();
	QCPP_DONEG ();
}
void ad_boil_HexpA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpA7 ();
	QCPP_DONEG ();
}
void ad_boil_HexpA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpA8 ();
	QCPP_DONEG ();
}
void ad_boil_HexpA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpA9 ();
	QCPP_DONEG ();
}
void ad_boil_hobb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_hobb1 ();
	QCPP_DONEG ();
}
void ad_boil_hobb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_hobb2 ();
	QCPP_DONEG ();
}
void ad_boil_hobb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_hobb3 ();
	QCPP_DONEG ();
}
void ad_boil_hobb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_hobb4 ();
	QCPP_DONEG ();
}
void ad_boil_HexpB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpB1 (game::self ());
	QCPP_DONEG ();
}
void ad_boil_HexpB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpB2 ();
	QCPP_DONEG ();
}
void ad_boil_HexpB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpB3 ();
	QCPP_DONEG ();
}
void ad_boil_HexpB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpB4 ();
	QCPP_DONEG ();
}
void ad_boil_HexpB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpB5 ();
	QCPP_DONEG ();
}
void ad_boil_HexpB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpB6 ();
	QCPP_DONEG ();
}
void ad_boil_HexpB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpB7 ();
	QCPP_DONEG ();
}
void ad_boil_HexpB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpB8 ();
	QCPP_DONEG ();
}
void ad_boil_HexpB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_HexpB9 ();
	QCPP_DONEG ();
}
void ad_boil_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_boil_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_explode ();
	QCPP_DONEG ();
}
void ad_boil_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_boil_die ();
	QCPP_DONEG ();
}
void ad_monster_boil ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_boil ();
	QCPP_DONEG ();
}
} // namespace qct
