// orig_mon_shambler.cpp -- the game code of QuakeC's orig_mon_shambler.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_shambler.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_shambler.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"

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
constexpr int sham_stand1 = 5887;
constexpr int sham_stand2 = 5888;
constexpr int sham_stand3 = 5889;
constexpr int sham_stand4 = 5890;
constexpr int sham_stand5 = 5891;
constexpr int sham_stand6 = 5892;
constexpr int sham_stand7 = 5893;
constexpr int sham_stand8 = 5894;
constexpr int sham_stand9 = 5895;
constexpr int sham_stand10 = 5896;
constexpr int sham_stand11 = 5897;
constexpr int sham_stand12 = 5898;
constexpr int sham_stand13 = 5899;
constexpr int sham_stand14 = 5900;
constexpr int sham_stand15 = 5901;
constexpr int sham_stand16 = 5902;
constexpr int sham_stand17 = 5903;
constexpr int sham_walk1 = 5904;
constexpr int sham_walk2 = 5905;
constexpr int sham_walk3 = 5906;
constexpr int sham_walk4 = 5907;
constexpr int sham_walk5 = 5908;
constexpr int sham_walk6 = 5909;
constexpr int sham_walk7 = 5910;
constexpr int sham_walk8 = 5911;
constexpr int sham_walk9 = 5912;
constexpr int sham_walk10 = 5913;
constexpr int sham_walk11 = 5914;
constexpr int sham_walk12 = 5915;
constexpr int sham_run1 = 5916;
constexpr int sham_run2 = 5917;
constexpr int sham_run3 = 5918;
constexpr int sham_run4 = 5919;
constexpr int sham_run5 = 5920;
constexpr int sham_run6 = 5921;
constexpr int sham_smash1 = 5922;
constexpr int sham_smash2 = 5923;
constexpr int sham_smash3 = 5924;
constexpr int sham_smash4 = 5925;
constexpr int sham_smash5 = 5926;
constexpr int sham_smash6 = 5927;
constexpr int sham_smash7 = 5928;
constexpr int sham_smash8 = 5929;
constexpr int sham_smash9 = 5930;
constexpr int sham_smash10 = 5931;
constexpr int sham_smash11 = 5932;
constexpr int sham_smash12 = 5933;
constexpr int ShamClaw = 5934;
constexpr int sham_swingl1 = 5935;
constexpr int sham_swingl2 = 5936;
constexpr int sham_swingl3 = 5937;
constexpr int sham_swingl4 = 5938;
constexpr int sham_swingl5 = 5939;
constexpr int sham_swingl6 = 5940;
constexpr int sham_swingl7 = 5941;
constexpr int sham_swingl8 = 5942;
constexpr int sham_swingl9 = 5943;
constexpr int sham_swingr1 = 5944;
constexpr int sham_swingr2 = 5945;
constexpr int sham_swingr3 = 5946;
constexpr int sham_swingr4 = 5947;
constexpr int sham_swingr5 = 5948;
constexpr int sham_swingr6 = 5949;
constexpr int sham_swingr7 = 5950;
constexpr int sham_swingr8 = 5951;
constexpr int sham_swingr9 = 5952;
constexpr int sham_melee = 5953;
constexpr int CastLightning = 5954;
constexpr int sham_magic1 = 5955;
constexpr int sham_magic2 = 5956;
constexpr int sham_magic3 = 5957;
constexpr int sham_magic4 = 5958;
constexpr int sham_magic5 = 5959;
constexpr int sham_magic6 = 5960;
constexpr int sham_magic9 = 5961;
constexpr int sham_magic10 = 5962;
constexpr int sham_magic11 = 5963;
constexpr int sham_magic12 = 5964;
constexpr int sham_pain1 = 5965;
constexpr int sham_pain2 = 5966;
constexpr int sham_pain3 = 5967;
constexpr int sham_pain4 = 5968;
constexpr int sham_pain5 = 5969;
constexpr int sham_pain6 = 5970;
constexpr int sham_pain = 5971;
constexpr int ShamblerDropImpl = 5972;
constexpr int ShamblerDrop = 5973;
constexpr int sham_death1 = 5974;
constexpr int sham_death2 = 5975;
constexpr int sham_death3 = 5976;
constexpr int sham_death4 = 5977;
constexpr int sham_death5 = 5978;
constexpr int sham_death6 = 5979;
constexpr int sham_death7 = 5980;
constexpr int sham_death8 = 5981;
constexpr int sham_death9 = 5982;
constexpr int sham_death10 = 5983;
constexpr int sham_death11 = 5984;
constexpr int sham_die = 5985;
constexpr int monster_shambler_precache = 5986;
constexpr int monster_shambler = 5987;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_bolt_mdl {55595}; // "progs/bolt.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_shams_mdl {53716}; // "progs/h_shams.mdl"
constexpr game::StrImm progs_s_light_mdl {55594}; // "progs/s_light.mdl"
constexpr game::StrImm progs_shambler_mdl {55478}; // "progs/shambler.mdl"
constexpr game::StrImm shambler_melee1_wav {55601}; // "shambler/melee1.wav"
constexpr game::StrImm shambler_melee2_wav {55602}; // "shambler/melee2.wav"
constexpr game::StrImm shambler_sattck1_wav {55596}; // "shambler/sattck1.wav"
constexpr game::StrImm shambler_sboom_wav {55597}; // "shambler/sboom.wav"
constexpr game::StrImm shambler_sdeath_wav {55598}; // "shambler/sdeath.wav"
constexpr game::StrImm shambler_shurt2_wav {55599}; // "shambler/shurt2.wav"
constexpr game::StrImm shambler_sidle_wav {55600}; // "shambler/sidle.wav"
constexpr game::StrImm shambler_smack_wav {55603}; // "shambler/smack.wav"
constexpr game::StrImm shambler_ssight_wav {53631}; // "shambler/ssight.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_shambler.qc:39
void sham_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand1);
	// void() sham_stand1    =[    $stand1,    sham_stand2    ] {ai_stand();};
	game::self ().state (0.0f, G->sham_stand2);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:40
void sham_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand2);
	// void() sham_stand2    =[    $stand2,    sham_stand3    ] {ai_stand();};
	game::self ().state (1.0f, G->sham_stand3);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:41
void sham_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand3);
	// void() sham_stand3    =[    $stand3,    sham_stand4    ] {ai_stand();};
	game::self ().state (2.0f, G->sham_stand4);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:42
void sham_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand4);
	// void() sham_stand4    =[    $stand4,    sham_stand5    ] {ai_stand();};
	game::self ().state (3.0f, G->sham_stand5);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:43
void sham_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand5);
	// void() sham_stand5    =[    $stand5,    sham_stand6    ] {ai_stand();};
	game::self ().state (4.0f, G->sham_stand6);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:44
void sham_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand6);
	// void() sham_stand6    =[    $stand6,    sham_stand7    ] {ai_stand();};
	game::self ().state (5.0f, G->sham_stand7);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:45
void sham_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand7);
	// void() sham_stand7    =[    $stand7,    sham_stand8    ] {ai_stand();};
	game::self ().state (6.0f, G->sham_stand8);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:46
void sham_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand8);
	// void() sham_stand8    =[    $stand8,    sham_stand9    ] {ai_stand();};
	game::self ().state (7.0f, G->sham_stand9);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:47
void sham_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand9);
	// void() sham_stand9    =[    $stand9,    sham_stand10] {ai_stand();};
	game::self ().state (8.0f, G->sham_stand10);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:48
void sham_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand10);
	// void() sham_stand10    =[    $stand10,    sham_stand11] {ai_stand();};
	game::self ().state (9.0f, G->sham_stand11);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:49
void sham_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand11);
	// void() sham_stand11    =[    $stand11,    sham_stand12] {ai_stand();};
	game::self ().state (10.0f, G->sham_stand12);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:50
void sham_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand12);
	// void() sham_stand12    =[    $stand12,    sham_stand13] {ai_stand();};
	game::self ().state (11.0f, G->sham_stand13);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:51
void sham_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand13);
	// void() sham_stand13    =[    $stand13,    sham_stand14] {ai_stand();};
	game::self ().state (12.0f, G->sham_stand14);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:52
void sham_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand14);
	// void() sham_stand14    =[    $stand14,    sham_stand15] {ai_stand();};
	game::self ().state (13.0f, G->sham_stand15);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:53
void sham_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand15);
	// void() sham_stand15    =[    $stand15,    sham_stand16] {ai_stand();};
	game::self ().state (14.0f, G->sham_stand16);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:54
void sham_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand16);
	// void() sham_stand16    =[    $stand16,    sham_stand17] {ai_stand();};
	game::self ().state (15.0f, G->sham_stand17);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:55
void sham_stand17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_stand17);
	// void() sham_stand17    =[    $stand17,    sham_stand1    ] {ai_stand();};
	game::self ().state (16.0f, G->sham_stand1);
	qc::ai_stand ();
}

// orig_mon_shambler.qc:57
void sham_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk1);
	// void() sham_walk1        =[      $walk1,        sham_walk2 ] {ai_walk(10);};
	game::self ().state (17.0f, G->sham_walk2);
	qc::ai_walk (10.0f);
}

// orig_mon_shambler.qc:58
void sham_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk2);
	// void() sham_walk2       =[      $walk2,        sham_walk3 ] {ai_walk(9);};
	game::self ().state (18.0f, G->sham_walk3);
	qc::ai_walk (9.0f);
}

// orig_mon_shambler.qc:59
void sham_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk3);
	// void() sham_walk3       =[      $walk3,        sham_walk4 ] {ai_walk(9);};
	game::self ().state (19.0f, G->sham_walk4);
	qc::ai_walk (9.0f);
}

// orig_mon_shambler.qc:60
void sham_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk4);
	// void() sham_walk4       =[      $walk4,        sham_walk5 ] {ai_walk(5);};
	game::self ().state (20.0f, G->sham_walk5);
	qc::ai_walk (5.0f);
}

// orig_mon_shambler.qc:61
void sham_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk5);
	// void() sham_walk5       =[      $walk5,        sham_walk6 ] {ai_walk(6);};
	game::self ().state (21.0f, G->sham_walk6);
	qc::ai_walk (6.0f);
}

// orig_mon_shambler.qc:62
void sham_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk6);
	// void() sham_walk6       =[      $walk6,        sham_walk7 ] {ai_walk(12);};
	game::self ().state (22.0f, G->sham_walk7);
	qc::ai_walk (12.0f);
}

// orig_mon_shambler.qc:63
void sham_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk7);
	// void() sham_walk7       =[      $walk7,        sham_walk8 ] {ai_walk(8);};
	game::self ().state (23.0f, G->sham_walk8);
	qc::ai_walk (8.0f);
}

// orig_mon_shambler.qc:64
void sham_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk8);
	// void() sham_walk8       =[      $walk8,        sham_walk9 ] {ai_walk(3);};
	game::self ().state (24.0f, G->sham_walk9);
	qc::ai_walk (3.0f);
}

// orig_mon_shambler.qc:65
void sham_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk9);
	// void() sham_walk9       =[      $walk9,        sham_walk10] {ai_walk(13);};
	game::self ().state (25.0f, G->sham_walk10);
	qc::ai_walk (13.0f);
}

// orig_mon_shambler.qc:66
void sham_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk10);
	// void() sham_walk10      =[      $walk10,       sham_walk11] {ai_walk(9);};
	game::self ().state (26.0f, G->sham_walk11);
	qc::ai_walk (9.0f);
}

// orig_mon_shambler.qc:67
void sham_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk11);
	// void() sham_walk11      =[      $walk11,       sham_walk12] {ai_walk(7);};
	game::self ().state (27.0f, G->sham_walk12);
	qc::ai_walk (7.0f);
}

// orig_mon_shambler.qc:68
void sham_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_walk12);
	bool t0;
	// void() sham_walk12      =[      $walk12,       sham_walk1 ] {ai_walk(7);
	game::self ().state (28.0f, G->sham_walk1);
	qc::ai_walk (7.0f);
	// if(random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shambler/sidle.wav", 1, ATTN_IDLE);};
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_sidle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
}

// orig_mon_shambler.qc:72
void sham_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_run1);
	// void() sham_run1       =[      $run1,        sham_run2      ] {ai_run(20);};
	game::self ().state (29.0f, G->sham_run2);
	qc::ai_run (20.0f);
}

// orig_mon_shambler.qc:73
void sham_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_run2);
	// void() sham_run2       =[      $run2,        sham_run3      ] {ai_run(24);};
	game::self ().state (30.0f, G->sham_run3);
	qc::ai_run (24.0f);
}

// orig_mon_shambler.qc:74
void sham_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_run3);
	// void() sham_run3       =[      $run3,        sham_run4      ] {ai_run(20);};
	game::self ().state (31.0f, G->sham_run4);
	qc::ai_run (20.0f);
}

// orig_mon_shambler.qc:75
void sham_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_run4);
	// void() sham_run4       =[      $run4,        sham_run5      ] {ai_run(20);};
	game::self ().state (32.0f, G->sham_run5);
	qc::ai_run (20.0f);
}

// orig_mon_shambler.qc:76
void sham_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_run5);
	// void() sham_run5       =[      $run5,        sham_run6      ] {ai_run(24);};
	game::self ().state (33.0f, G->sham_run6);
	qc::ai_run (24.0f);
}

// orig_mon_shambler.qc:77
void sham_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_run6);
	bool t0;
	// void() sham_run6       =[      $run6,        sham_run1      ] {ai_run(20);
	game::self ().state (34.0f, G->sham_run1);
	qc::ai_run (20.0f);
	// if(random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shambler/sidle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_sidle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// orig_mon_shambler.qc:82
void sham_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash1);
	// void() sham_smash1     =[      $smash1,       sham_smash2    ] {
	self.state (35.0f, G->sham_smash2);
	// sound(self, CHAN_VOICE, "shambler/melee1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_melee1_wav, 1.0f, G->TRUE_);
	// ai_charge(2);};
	qc::ai_charge (self, 2.0f);
}

// orig_mon_shambler.qc:85
void sham_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash2);
	// void() sham_smash2     =[      $smash2,       sham_smash3    ] {ai_charge(6);};
	self.state (36.0f, G->sham_smash3);
	qc::ai_charge (self, 6.0f);
}

// orig_mon_shambler.qc:86
void sham_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash3);
	// void() sham_smash3     =[      $smash3,       sham_smash4    ] {ai_charge(6);};
	self.state (37.0f, G->sham_smash4);
	qc::ai_charge (self, 6.0f);
}

// orig_mon_shambler.qc:87
void sham_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash4);
	// void() sham_smash4     =[      $smash4,       sham_smash5    ] {ai_charge(5);};
	self.state (38.0f, G->sham_smash5);
	qc::ai_charge (self, 5.0f);
}

// orig_mon_shambler.qc:88
void sham_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash5);
	// void() sham_smash5     =[      $smash5,       sham_smash6    ] {ai_charge(4);};
	self.state (39.0f, G->sham_smash6);
	qc::ai_charge (self, 4.0f);
}

// orig_mon_shambler.qc:89
void sham_smash6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash6);
	// void() sham_smash6     =[      $smash6,       sham_smash7    ] {ai_charge(1);};
	self.state (40.0f, G->sham_smash7);
	qc::ai_charge (self, 1.0f);
}

// orig_mon_shambler.qc:90
void sham_smash7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash7);
	// void() sham_smash7     =[      $smash7,       sham_smash8    ] {ai_charge(0);};
	self.state (41.0f, G->sham_smash8);
	qc::ai_charge (self, 0.0f);
}

// orig_mon_shambler.qc:91
void sham_smash8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash8);
	// void() sham_smash8     =[      $smash8,       sham_smash9    ] {ai_charge(0);};
	self.state (42.0f, G->sham_smash9);
	qc::ai_charge (self, 0.0f);
}

// orig_mon_shambler.qc:92
void sham_smash9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash9);
	// void() sham_smash9     =[      $smash9,       sham_smash10   ] {ai_charge(0);};
	self.state (43.0f, G->sham_smash10);
	qc::ai_charge (self, 0.0f);
}

// orig_mon_shambler.qc:93
void sham_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash10);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// void() sham_smash10    =[      $smash10,      sham_smash11   ] {
	game::self ().state (44.0f, G->sham_smash11);
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// ai_charge(0);
	qc::ai_charge (game::self (), 0.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, TRUE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, G->cVR_OffHand, G->TRUE_));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		return;
	}
	// ldmg = (random() + random() + random()) * 40;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 40.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// sound(self, CHAN_VOICE, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_smack_wav, 1.0f, G->TRUE_);
	// SpawnMeatSpray (self.origin + v_forward*16, crandom() * 100 * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI (qc::crandom () * 100.0f);
	qc::SpawnMeatSpray (game::self (), v0, QF (t0) * G->v_right);
	// SpawnMeatSpray (self.origin + v_forward*16, crandom() * 100 * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI (qc::crandom () * 100.0f);
	qc::SpawnMeatSpray (game::self (), v0, QF (t0) * G->v_right);
	// };
}

// orig_mon_shambler.qc:113
void sham_smash11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash11);
	// void() sham_smash11    =[      $smash11,      sham_smash12   ] {ai_charge(5);};
	self.state (45.0f, G->sham_smash12);
	qc::ai_charge (self, 5.0f);
}

// orig_mon_shambler.qc:114
void sham_smash12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_smash12);
	float t0;
	// void() sham_smash12    =[      $smash12,      sham_run1       ] {ai_charge(4); if(MG3_ShamblerCasts()) self.think = sham_magic1;}; // (Dawn of the Machine's ski
	self.state (46.0f, G->sham_run1);
	qc::ai_charge (self, 4.0f);
	t0 = qc::MG3_ShamblerCasts (self) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::think, G->sham_magic1);
	}
}

// orig_mon_shambler.qc:119
void ShamClaw (float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShamClaw);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// ai_charge(10);
	qc::ai_charge (game::self (), 10.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, TRUE, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, G->TRUE_, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// ldmg = (random() + random() + random()) * 20;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 20.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// sound(self, CHAN_VOICE, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_smack_wav, 1.0f, G->TRUE_);
	// if(side)
	if (side != 0.0f)
	{
		// makevectors(self.angles);
		bi::makevectors (E (G->self)->angles);
		// SpawnMeatSpray (self.origin + v_forward*16, side * v_right);
		v0 = E (G->self)->origin + (G->v_forward * 16.0f);
		qc::SpawnMeatSpray (game::self (), v0, side * G->v_right);
	}
	// };
}

// orig_mon_shambler.qc:143
void sham_swingl1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingl1);
	// void() sham_swingl1    =[      $swingl1,      sham_swingl2   ] {
	self.state (56.0f, G->sham_swingl2);
	// sound(self, CHAN_VOICE, "shambler/melee2.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_melee2_wav, 1.0f, G->TRUE_);
	// ai_charge(5);};
	qc::ai_charge (self, 5.0f);
}

// orig_mon_shambler.qc:146
void sham_swingl2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingl2);
	// void() sham_swingl2 =[      $swingl2,      sham_swingl3   ] {ai_charge(3);};
	self.state (57.0f, G->sham_swingl3);
	qc::ai_charge (self, 3.0f);
}

// orig_mon_shambler.qc:147
void sham_swingl3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingl3);
	// void() sham_swingl3 =[      $swingl3,      sham_swingl4   ] {ai_charge(7);};
	self.state (58.0f, G->sham_swingl4);
	qc::ai_charge (self, 7.0f);
}

// orig_mon_shambler.qc:148
void sham_swingl4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingl4);
	// void() sham_swingl4 =[      $swingl4,      sham_swingl5   ] {ai_charge(3);};
	self.state (59.0f, G->sham_swingl5);
	qc::ai_charge (self, 3.0f);
}

// orig_mon_shambler.qc:149
void sham_swingl5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingl5);
	// void() sham_swingl5 =[      $swingl5,      sham_swingl6   ] {ai_charge(7);};
	self.state (60.0f, G->sham_swingl6);
	qc::ai_charge (self, 7.0f);
}

// orig_mon_shambler.qc:150
void sham_swingl6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingl6);
	// void() sham_swingl6 =[      $swingl6,      sham_swingl7   ] {ai_charge(9);};
	self.state (61.0f, G->sham_swingl7);
	qc::ai_charge (self, 9.0f);
}

// orig_mon_shambler.qc:151
void sham_swingl7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingl7);
	// void() sham_swingl7 =[      $swingl7,      sham_swingl8   ] {ai_charge(5); ShamClaw(250);};
	game::self ().state (62.0f, G->sham_swingl8);
	qc::ai_charge (game::self (), 5.0f);
	qc::ShamClaw (250.0f);
}

// orig_mon_shambler.qc:152
void sham_swingl8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingl8);
	// void() sham_swingl8 =[      $swingl8,      sham_swingl9   ] {ai_charge(4);};
	self.state (63.0f, G->sham_swingl9);
	qc::ai_charge (self, 4.0f);
}

// orig_mon_shambler.qc:153
void sham_swingl9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingl9);
	float t0;
	// void() sham_swingl9 =[      $swingl9,      sham_run1  ] {
	self.state (64.0f, G->sham_run1);
	// ai_charge(8);
	qc::ai_charge (self, 8.0f);
	// if(MG3_ShamblerCasts())
	t0 = qc::MG3_ShamblerCasts (self) != 0.0f;
	if (QI (t0))
	{
		// self.think = sham_magic1; // QVR: Dawn of the Machine's skill 3: its lightning after 3-4 blows (vr_mg3_bn.qc)
		self.set (&qfields::think, G->sham_magic1);
		// };
		return;
	}
	// else if(random()<0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// self.think = sham_swingr1;
		self.set (&qfields::think, G->sham_swingr1);
	}
	// };
}

// orig_mon_shambler.qc:161
void sham_swingr1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingr1);
	// void() sham_swingr1    =[      $swingr1,      sham_swingr2   ] {
	self.state (47.0f, G->sham_swingr2);
	// sound(self, CHAN_VOICE, "shambler/melee1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_melee1_wav, 1.0f, G->TRUE_);
	// ai_charge(1);};
	qc::ai_charge (self, 1.0f);
}

// orig_mon_shambler.qc:164
void sham_swingr2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingr2);
	// void() sham_swingr2    =[      $swingr2,      sham_swingr3   ] {ai_charge(8);};
	self.state (48.0f, G->sham_swingr3);
	qc::ai_charge (self, 8.0f);
}

// orig_mon_shambler.qc:165
void sham_swingr3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingr3);
	// void() sham_swingr3 =[      $swingr3,      sham_swingr4   ] {ai_charge(14);};
	self.state (49.0f, G->sham_swingr4);
	qc::ai_charge (self, 14.0f);
}

// orig_mon_shambler.qc:166
void sham_swingr4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingr4);
	// void() sham_swingr4 =[      $swingr4,      sham_swingr5   ] {ai_charge(7);};
	self.state (50.0f, G->sham_swingr5);
	qc::ai_charge (self, 7.0f);
}

// orig_mon_shambler.qc:167
void sham_swingr5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingr5);
	// void() sham_swingr5 =[      $swingr5,      sham_swingr6   ] {ai_charge(3);};
	self.state (51.0f, G->sham_swingr6);
	qc::ai_charge (self, 3.0f);
}

// orig_mon_shambler.qc:168
void sham_swingr6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingr6);
	// void() sham_swingr6 =[      $swingr6,      sham_swingr7   ] {ai_charge(6);};
	self.state (52.0f, G->sham_swingr7);
	qc::ai_charge (self, 6.0f);
}

// orig_mon_shambler.qc:169
void sham_swingr7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingr7);
	// void() sham_swingr7 =[      $swingr7,      sham_swingr8   ] {ai_charge(6); ShamClaw(-250);};
	game::self ().state (53.0f, G->sham_swingr8);
	qc::ai_charge (game::self (), 6.0f);
	qc::ShamClaw (-250.0f);
}

// orig_mon_shambler.qc:170
void sham_swingr8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingr8);
	// void() sham_swingr8 =[      $swingr8,      sham_swingr9   ] {ai_charge(3);};
	self.state (54.0f, G->sham_swingr9);
	qc::ai_charge (self, 3.0f);
}

// orig_mon_shambler.qc:171
void sham_swingr9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_swingr9);
	float t0;
	// void() sham_swingr9 =[      $swingr9,      sham_run1  ] {ai_charge(1);
	self.state (55.0f, G->sham_run1);
	qc::ai_charge (self, 1.0f);
	// ai_charge(10);
	qc::ai_charge (self, 10.0f);
	// if(MG3_ShamblerCasts())
	t0 = qc::MG3_ShamblerCasts (self) != 0.0f;
	if (QI (t0))
	{
		// self.think = sham_magic1; // QVR: Dawn of the Machine's skill 3 (vr_mg3_bn.qc)
		self.set (&qfields::think, G->sham_magic1);
		// };
		return;
	}
	// else if(random()<0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// self.think = sham_swingl1;
		self.set (&qfields::think, G->sham_swingl1);
	}
	// };
}

// orig_mon_shambler.qc:180
void sham_melee (Ent self)
{
	const FnFrame frame (fnum::sham_melee);
	float chance;
	// chance = random();
	chance = qbi::random ();
	// if(chance > 0.6 || self.health == 600)
	if (chance > 0.600000024f || self->health == 600.0f)
	{
		// sham_smash1();
		qc::sham_smash1 (self);
		// };
		return;
	}
	// else if(chance > 0.3)
	if (chance > 0.300000012f)
	{
		// sham_swingr1();
		qc::sham_swingr1 (self);
		// };
		return;
	}
	// sham_swingl1();
	qc::sham_swingl1 (self);
	// };
}

// orig_mon_shambler.qc:196
void CastLightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CastLightning);
	achieve::bolt (game::self ());
	glm::vec3 org, dir, ternary, v0;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// ai_face();
	qc::ai_face (game::self ());
	// org = self.origin + '0 0 40';
	org = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 40.0f);
	// dir = VR_AI_Origin(self.enemy) + (self.enemy.vr_prone ? '0 0 0' : '0 0 16') - org; // QVR: lying down, his box's middle
	v0 = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (E (E (G->self)->enemy)->vr_prone != 0.0f)
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 16.0f);
	}
	dir = (v0 + ternary) - org;
	// dir = VR_AimCone_Bend(normalize(dir), VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	dir = qc::VR_AimCone_Bend (game::self (), qbi::normalize (dir), G->TRUE_);
	// VR_AI_Lightning(org, dir, 600, TE_LIGHTNING1, 10);
	qc::VR_AI_Lightning (org, dir, 600.0f, G->AID_LAVA_NAILS_, 10.0f);
	// };
}

// orig_mon_shambler.qc:211
void sham_magic1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic1);
	// void() sham_magic1     =[      $magic1,       sham_magic2    ] {ai_face();
	self.state (65.0f, G->sham_magic2);
	qc::ai_face (self);
	// sound(self, CHAN_WEAPON, "shambler/sattck1.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::shambler_sattck1_wav, 1.0f, G->TRUE_);
	// };
}

// orig_mon_shambler.qc:214
void sham_magic2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic2);
	// void() sham_magic2     =[      $magic2,       sham_magic3    ] {ai_face();};
	self.state (66.0f, G->sham_magic3);
	qc::ai_face (self);
}

// orig_mon_shambler.qc:215
void sham_magic3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic3);
	int o;
	// void() sham_magic3     =[      $magic3,       sham_magic4    ] {ai_face();self.nextthink = self.nextthink + 0.2;
	self.state (67.0f, G->sham_magic4);
	qc::ai_face (self);
	self.set (&qfields::nextthink, self->nextthink + 0.200000003f);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// ai_face();
	qc::ai_face (self);
	// self.owner = spawn();
	self.set (&qfields::owner, bi::spawn ());
	// o = self.owner;
	o = self->owner.ofs ();
	// setmodel(o, "progs/s_light.mdl");
	bi::setmodel (Ent (o), qstr::progs_s_light_mdl);
	// setorigin(o, self.origin);
	bi::setorigin (Ent (o), self->origin);
	// o.angles = self.angles;
	Ent (o).set (&qfields::angles, self->angles);
	// o.nextthink = time + 0.7;
	Ent (o).set (&qfields::nextthink, G->time + 0.699999988f);
	// o.think = SUB_Remove;
	Ent (o).set (&qfields::think, G->SUB_Remove);
	// };
}

// orig_mon_shambler.qc:228
void sham_magic4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic4);
	// void() sham_magic4     =[      $magic4,       sham_magic5    ]
	self.state (68.0f, G->sham_magic5);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.owner.frame = 1;
	self->owner.set (&qfields::frame, 1.0f);
	// };
}

// orig_mon_shambler.qc:233
void sham_magic5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic5);
	float t0;
	// void() sham_magic5     =[      $magic5,       sham_magic6    ]
	self.state (69.0f, G->sham_magic6);
	// if(VR_AimCone_Wait(sham_magic5, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->sham_magic5, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.owner.frame = 2;
	self->owner.set (&qfields::frame, 2.0f);
	// };
}

// orig_mon_shambler.qc:240
void sham_magic6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic6);
	float t0;
	// void() sham_magic6     =[      $magic6,       sham_magic9    ]
	game::self ().state (70.0f, G->sham_magic9);
	// remove(self.owner);
	bi::remove (E (G->self)->owner);
	// if(MG3_Campaign()) self.count = 0; // (Dawn of the Machine's blows before its lightning: MG3_ShamblerCasts)
	t0 = qc::MG3_Campaign () != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::count, 0.0f);
	}
	// CastLightning();
	qc::CastLightning ();
	// sound(self, CHAN_WEAPON, "shambler/sboom.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::shambler_sboom_wav, 1.0f, G->TRUE_);
	// };
}

// orig_mon_shambler.qc:247
void sham_magic9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic9);
	// void() sham_magic9     =[      $magic9,       sham_magic10   ]
	game::self ().state (73.0f, G->sham_magic10);
	// {CastLightning();};
	qc::CastLightning ();
}

// orig_mon_shambler.qc:249
void sham_magic10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic10);
	// void() sham_magic10    =[      $magic10,      sham_magic11   ]
	game::self ().state (74.0f, G->sham_magic11);
	// {CastLightning();};
	qc::CastLightning ();
}

// orig_mon_shambler.qc:251
void sham_magic11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic11);
	// void() sham_magic11    =[      $magic11,      sham_magic12   ]
	game::self ().state (75.0f, G->sham_magic12);
	// if(skill == 3)
	if (G->skill == 3.0f)
	{
		// CastLightning();
		qc::CastLightning ();
	}
	// };
}

// orig_mon_shambler.qc:256
void sham_magic12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_magic12);
	// void() sham_magic12    =[      $magic12,      sham_run1       ] {};
	game::self ().state (76.0f, G->sham_run1);
}

// orig_mon_shambler.qc:260
void sham_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_pain1);
	// void() sham_pain1       =[      $pain1, sham_pain2      ] {};
	game::self ().state (77.0f, G->sham_pain2);
}

// orig_mon_shambler.qc:261
void sham_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_pain2);
	// void() sham_pain2       =[      $pain2, sham_pain3      ] {};
	game::self ().state (78.0f, G->sham_pain3);
}

// orig_mon_shambler.qc:262
void sham_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_pain3);
	// void() sham_pain3       =[      $pain3, sham_pain4      ] {};
	game::self ().state (79.0f, G->sham_pain4);
}

// orig_mon_shambler.qc:263
void sham_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_pain4);
	// void() sham_pain4       =[      $pain4, sham_pain5      ] {};
	game::self ().state (80.0f, G->sham_pain5);
}

// orig_mon_shambler.qc:264
void sham_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_pain5);
	// void() sham_pain5       =[      $pain5, sham_pain6      ] {};
	game::self ().state (81.0f, G->sham_pain6);
}

// orig_mon_shambler.qc:265
void sham_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_pain6);
	// void() sham_pain6       =[      $pain6, sham_run1      ] {};
	game::self ().state (82.0f, G->sham_run1);
}

// orig_mon_shambler.qc:268
void sham_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_pain);
	float t0;
	// sound(self, CHAN_VOICE, "shambler/shurt2.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_shurt2_wav, 1.0f, G->TRUE_);
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;        // allready dying, don't go into pain frame
		return;
	}
	// if(random()*400 > damage)
	t0 = qbi::random () * 400.0f;
	if (t0 > damage)
	{
		// return;        // didn't flinch
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 2;
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// sham_pain1();
	qc::sham_pain1 ();
	// };
}

// orig_mon_shambler.qc:288
void ShamblerDropImpl (Ent entPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShamblerDropImpl);
	float t0;
	// if(!TryEnemyDrop(self, entPlayer, WID_LIGHTNING, 0.5))
	t0 = qc::TryEnemyDrop (G->self, entPlayer, 11.0f, 0.5f);
	if (!QI (t0))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_PROXIMITY_GUN, 0.4))
		t0 = qc::TryEnemyDrop (G->self, entPlayer, 9.0f, 0.400000006f);
		if (!QI (t0))
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_ROCKET_LAUNCHER, 0.4))
			t0 = qc::TryEnemyDrop (G->self, entPlayer, 10.0f, 0.400000006f);
			if (!QI (t0))
			{
				// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_NAILGUN, 0.2))
				t0 = qc::TryEnemyDrop (G->self, entPlayer, 7.0f, 0.200000003f);
				if (!QI (t0))
				{
					// if(!TryEnemyDrop(self, entPlayer, WID_NAILGUN, 0.2))
					t0 = qc::TryEnemyDrop (G->self, entPlayer, 6.0f, 0.200000003f);
					if (!QI (t0))
					{
						// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_SHOTGUN, 0.1))
						t0 = qc::TryEnemyDrop (G->self, entPlayer, 5.0f, 0.100000001f);
						if (!QI (t0))
						{
							// if(!TryEnemyDrop(self, entPlayer, WID_SHOTGUN, 0.1))
							t0 = qc::TryEnemyDrop (G->self, entPlayer, 4.0f, 0.100000001f);
							if (!QI (t0))
							{
								// if(!TryEnemyDrop(self, entPlayer, WID_AXE, 0.1))
								t0 = qc::TryEnemyDrop (G->self, entPlayer, 2.0f, 0.100000001f);
								if (!QI (t0))
								{
									// if(!TryEnemyDrop(self, entPlayer, WID_MJOLNIR, 0.1))
									t0 = qc::TryEnemyDrop (G->self, entPlayer, 3.0f, 0.100000001f);
									if (!QI (t0))
									{
									}
									// }
								}
							}
						}
					}
				}
			}
		}
	}
}

// orig_mon_shambler.qc:302
void ShamblerDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShamblerDrop);
	const Ent self = game::self ();
	int entPlayer, t0;
	// entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop ().ofs ();
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(entPlayer != world)
	if (entPlayer != G->world.ofs ())
	{
		// if(ShouldDropEnemyWpn(0.45)) { ShamblerDropImpl(entPlayer); }
		t0 = QI (qc::ShouldDropEnemyWpn (0.449999988f) != 0.0f);
		if (t0)
		{
			qc::ShamblerDropImpl (Ent (entPlayer));
		}
		// if(ShouldDropEnemyWpn(0.45)) { ShamblerDropImpl(entPlayer); }
		t0 = QI (qc::ShouldDropEnemyWpn (0.449999988f) != 0.0f);
		if (t0)
		{
			qc::ShamblerDropImpl (Ent (entPlayer));
		}
		// }
	}
}

// orig_mon_shambler.qc:316
void sham_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death1);
	// void() sham_death1      =[      $death1,       sham_death2     ] {};
	game::self ().state (83.0f, G->sham_death2);
}

// orig_mon_shambler.qc:317
void sham_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death2);
	// void() sham_death2      =[      $death2,       sham_death3     ] {};
	game::self ().state (84.0f, G->sham_death3);
}

// orig_mon_shambler.qc:318
void sham_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death3);
	// void() sham_death3      =[      $death3,       sham_death4     ] {ShamblerDrop();};
	game::self ().state (85.0f, G->sham_death4);
	qc::ShamblerDrop ();
}

// orig_mon_shambler.qc:319
void sham_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death4);
	// void() sham_death4      =[      $death4,       sham_death5     ] {};
	game::self ().state (86.0f, G->sham_death5);
}

// orig_mon_shambler.qc:320
void sham_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death5);
	// void() sham_death5      =[      $death5,       sham_death6     ] {};
	game::self ().state (87.0f, G->sham_death6);
}

// orig_mon_shambler.qc:321
void sham_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death6);
	// void() sham_death6      =[      $death6,       sham_death7     ] {};
	game::self ().state (88.0f, G->sham_death7);
}

// orig_mon_shambler.qc:322
void sham_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death7);
	// void() sham_death7      =[      $death7,       sham_death8     ] {};
	game::self ().state (89.0f, G->sham_death8);
}

// orig_mon_shambler.qc:323
void sham_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death8);
	// void() sham_death8      =[      $death8,       sham_death9     ] {};
	game::self ().state (90.0f, G->sham_death9);
}

// orig_mon_shambler.qc:324
void sham_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death9);
	// void() sham_death9      =[      $death9,       sham_death10    ] {};
	game::self ().state (91.0f, G->sham_death10);
}

// orig_mon_shambler.qc:325
void sham_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death10);
	// void() sham_death10     =[      $death10,      sham_death11    ] {};
	game::self ().state (92.0f, G->sham_death11);
}

// orig_mon_shambler.qc:326
void sham_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_death11);
	// void() sham_death11     =[      $death11,      sham_death11    ] {monster_check_remove_corpse();};
	game::self ().state (93.0f, G->sham_death11);
	qc::monster_check_remove_corpse ();
}

// orig_mon_shambler.qc:329
void sham_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sham_die);
	const Ent self = game::self ();
	// if(self.health < -60)
	if (self->health < -60.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_shams.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_shams_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// ShamblerDrop();
		qc::ShamblerDrop ();
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "shambler/sdeath.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_sdeath_wav, 1.0f, G->TRUE_);
	// sham_death1();
	qc::sham_death1 ();
	// };
}

// orig_mon_shambler.qc:350
void monster_shambler_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shambler_precache);
	// precache_model("progs/shambler.mdl");
	bi::precache_model (qstr::progs_shambler_mdl);
	// precache_model("progs/s_light.mdl");
	bi::precache_model (qstr::progs_s_light_mdl);
	// precache_model("progs/h_shams.mdl");
	bi::precache_model (qstr::progs_h_shams_mdl);
	// precache_model("progs/bolt.mdl");
	bi::precache_model (qstr::progs_bolt_mdl);
	// precache_sound("shambler/sattck1.wav");
	bi::precache_sound (qstr::shambler_sattck1_wav);
	// precache_sound("shambler/sboom.wav");
	bi::precache_sound (qstr::shambler_sboom_wav);
	// precache_sound("shambler/sdeath.wav");
	bi::precache_sound (qstr::shambler_sdeath_wav);
	// precache_sound("shambler/shurt2.wav");
	bi::precache_sound (qstr::shambler_shurt2_wav);
	// precache_sound("shambler/sidle.wav");
	bi::precache_sound (qstr::shambler_sidle_wav);
	// precache_sound("shambler/ssight.wav");
	bi::precache_sound (qstr::shambler_ssight_wav);
	// precache_sound("shambler/melee1.wav");
	bi::precache_sound (qstr::shambler_melee1_wav);
	// precache_sound("shambler/melee2.wav");
	bi::precache_sound (qstr::shambler_melee2_wav);
	// precache_sound("shambler/smack.wav");
	bi::precache_sound (qstr::shambler_smack_wav);
	// }
}

/*QUAKED monster_shambler (1 0 0) (-32 -32 -24) (32 32 64) Ambush
*/
// orig_mon_shambler.qc:370
void monster_shambler (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shambler);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_shambler, $death11, $death1, -1, -1); // VR: knocked down (vr_knockdown.qc): its death backwards
	qc::VR_Knockdown_SetupReverse (self, G->cvarh_vr_knockdown_chance_shambler, 93.0f, 83.0f, -1.0f, -1.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// monster_shambler_precache();
	qc::monster_shambler_precache ();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !self->cnt)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 600;
	self.set (&qfields::health, 600.0f);
	// self.th_stand = sham_stand1;
	self.set (&qfields::th_stand, G->sham_stand1);
	// self.th_walk = sham_walk1;
	self.set (&qfields::th_walk, G->sham_walk1);
	// self.th_run = sham_run1;
	self.set (&qfields::th_run, G->sham_run1);
	// self.th_die = sham_die;
	self.set (&qfields::th_die, G->sham_die);
	// self.th_melee = sham_melee;
	self.set (&qfields::th_melee, G->sham_melee);
	// self.th_missile = sham_magic1;
	self.set (&qfields::th_missile, G->sham_magic1);
	// self.th_pain = sham_pain;
	self.set (&qfields::th_pain, G->sham_pain);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = shambler_start;
		self.set (&qfields::use, G->shambler_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/shambler.mdl");
	bi::setmodel (self, qstr::progs_shambler_mdl);
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	bi::setsize (self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void sham_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand1 ();
	QCPP_DONEG ();
}
void sham_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand2 ();
	QCPP_DONEG ();
}
void sham_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand3 ();
	QCPP_DONEG ();
}
void sham_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand4 ();
	QCPP_DONEG ();
}
void sham_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand5 ();
	QCPP_DONEG ();
}
void sham_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand6 ();
	QCPP_DONEG ();
}
void sham_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand7 ();
	QCPP_DONEG ();
}
void sham_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand8 ();
	QCPP_DONEG ();
}
void sham_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand9 ();
	QCPP_DONEG ();
}
void sham_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand10 ();
	QCPP_DONEG ();
}
void sham_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand11 ();
	QCPP_DONEG ();
}
void sham_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand12 ();
	QCPP_DONEG ();
}
void sham_stand13 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand13 ();
	QCPP_DONEG ();
}
void sham_stand14 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand14 ();
	QCPP_DONEG ();
}
void sham_stand15 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand15 ();
	QCPP_DONEG ();
}
void sham_stand16 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand16 ();
	QCPP_DONEG ();
}
void sham_stand17 ()
{
	float* const qg = qcvm->globals;
	qc::sham_stand17 ();
	QCPP_DONEG ();
}
void sham_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk1 ();
	QCPP_DONEG ();
}
void sham_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk2 ();
	QCPP_DONEG ();
}
void sham_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk3 ();
	QCPP_DONEG ();
}
void sham_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk4 ();
	QCPP_DONEG ();
}
void sham_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk5 ();
	QCPP_DONEG ();
}
void sham_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk6 ();
	QCPP_DONEG ();
}
void sham_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk7 ();
	QCPP_DONEG ();
}
void sham_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk8 ();
	QCPP_DONEG ();
}
void sham_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk9 ();
	QCPP_DONEG ();
}
void sham_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk10 ();
	QCPP_DONEG ();
}
void sham_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk11 ();
	QCPP_DONEG ();
}
void sham_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::sham_walk12 ();
	QCPP_DONEG ();
}
void sham_run1 ()
{
	float* const qg = qcvm->globals;
	qc::sham_run1 ();
	QCPP_DONEG ();
}
void sham_run2 ()
{
	float* const qg = qcvm->globals;
	qc::sham_run2 ();
	QCPP_DONEG ();
}
void sham_run3 ()
{
	float* const qg = qcvm->globals;
	qc::sham_run3 ();
	QCPP_DONEG ();
}
void sham_run4 ()
{
	float* const qg = qcvm->globals;
	qc::sham_run4 ();
	QCPP_DONEG ();
}
void sham_run5 ()
{
	float* const qg = qcvm->globals;
	qc::sham_run5 ();
	QCPP_DONEG ();
}
void sham_run6 ()
{
	float* const qg = qcvm->globals;
	qc::sham_run6 ();
	QCPP_DONEG ();
}
void sham_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash1 (game::self ());
	QCPP_DONEG ();
}
void sham_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash2 (game::self ());
	QCPP_DONEG ();
}
void sham_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash3 (game::self ());
	QCPP_DONEG ();
}
void sham_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash4 (game::self ());
	QCPP_DONEG ();
}
void sham_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash5 (game::self ());
	QCPP_DONEG ();
}
void sham_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash6 (game::self ());
	QCPP_DONEG ();
}
void sham_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash7 (game::self ());
	QCPP_DONEG ();
}
void sham_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash8 (game::self ());
	QCPP_DONEG ();
}
void sham_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash9 (game::self ());
	QCPP_DONEG ();
}
void sham_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash10 ();
	QCPP_DONEG ();
}
void sham_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash11 (game::self ());
	QCPP_DONEG ();
}
void sham_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::sham_smash12 (game::self ());
	QCPP_DONEG ();
}
void ShamClaw ()
{
	float* const qg = qcvm->globals;
	qc::ShamClaw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void sham_swingl1 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingl1 (game::self ());
	QCPP_DONEG ();
}
void sham_swingl2 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingl2 (game::self ());
	QCPP_DONEG ();
}
void sham_swingl3 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingl3 (game::self ());
	QCPP_DONEG ();
}
void sham_swingl4 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingl4 (game::self ());
	QCPP_DONEG ();
}
void sham_swingl5 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingl5 (game::self ());
	QCPP_DONEG ();
}
void sham_swingl6 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingl6 (game::self ());
	QCPP_DONEG ();
}
void sham_swingl7 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingl7 ();
	QCPP_DONEG ();
}
void sham_swingl8 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingl8 (game::self ());
	QCPP_DONEG ();
}
void sham_swingl9 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingl9 (game::self ());
	QCPP_DONEG ();
}
void sham_swingr1 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingr1 (game::self ());
	QCPP_DONEG ();
}
void sham_swingr2 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingr2 (game::self ());
	QCPP_DONEG ();
}
void sham_swingr3 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingr3 (game::self ());
	QCPP_DONEG ();
}
void sham_swingr4 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingr4 (game::self ());
	QCPP_DONEG ();
}
void sham_swingr5 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingr5 (game::self ());
	QCPP_DONEG ();
}
void sham_swingr6 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingr6 (game::self ());
	QCPP_DONEG ();
}
void sham_swingr7 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingr7 ();
	QCPP_DONEG ();
}
void sham_swingr8 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingr8 (game::self ());
	QCPP_DONEG ();
}
void sham_swingr9 ()
{
	float* const qg = qcvm->globals;
	qc::sham_swingr9 (game::self ());
	QCPP_DONEG ();
}
void sham_melee ()
{
	float* const qg = qcvm->globals;
	qc::sham_melee (game::self ());
	QCPP_DONEG ();
}
void CastLightning ()
{
	float* const qg = qcvm->globals;
	qc::CastLightning ();
	QCPP_DONEG ();
}
void sham_magic1 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic1 (game::self ());
	QCPP_DONEG ();
}
void sham_magic2 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic2 (game::self ());
	QCPP_DONEG ();
}
void sham_magic3 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic3 (game::self ());
	QCPP_DONEG ();
}
void sham_magic4 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic4 (game::self ());
	QCPP_DONEG ();
}
void sham_magic5 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic5 (game::self ());
	QCPP_DONEG ();
}
void sham_magic6 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic6 ();
	QCPP_DONEG ();
}
void sham_magic9 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic9 ();
	QCPP_DONEG ();
}
void sham_magic10 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic10 ();
	QCPP_DONEG ();
}
void sham_magic11 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic11 ();
	QCPP_DONEG ();
}
void sham_magic12 ()
{
	float* const qg = qcvm->globals;
	qc::sham_magic12 ();
	QCPP_DONEG ();
}
void sham_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::sham_pain1 ();
	QCPP_DONEG ();
}
void sham_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::sham_pain2 ();
	QCPP_DONEG ();
}
void sham_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::sham_pain3 ();
	QCPP_DONEG ();
}
void sham_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::sham_pain4 ();
	QCPP_DONEG ();
}
void sham_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::sham_pain5 ();
	QCPP_DONEG ();
}
void sham_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::sham_pain6 ();
	QCPP_DONEG ();
}
void sham_pain ()
{
	float* const qg = qcvm->globals;
	qc::sham_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ShamblerDropImpl ()
{
	float* const qg = qcvm->globals;
	qc::ShamblerDropImpl (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ShamblerDrop ()
{
	float* const qg = qcvm->globals;
	qc::ShamblerDrop ();
	QCPP_DONEG ();
}
void sham_death1 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death1 ();
	QCPP_DONEG ();
}
void sham_death2 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death2 ();
	QCPP_DONEG ();
}
void sham_death3 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death3 ();
	QCPP_DONEG ();
}
void sham_death4 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death4 ();
	QCPP_DONEG ();
}
void sham_death5 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death5 ();
	QCPP_DONEG ();
}
void sham_death6 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death6 ();
	QCPP_DONEG ();
}
void sham_death7 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death7 ();
	QCPP_DONEG ();
}
void sham_death8 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death8 ();
	QCPP_DONEG ();
}
void sham_death9 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death9 ();
	QCPP_DONEG ();
}
void sham_death10 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death10 ();
	QCPP_DONEG ();
}
void sham_death11 ()
{
	float* const qg = qcvm->globals;
	qc::sham_death11 ();
	QCPP_DONEG ();
}
void sham_die ()
{
	float* const qg = qcvm->globals;
	qc::sham_die ();
	QCPP_DONEG ();
}
void monster_shambler_precache ()
{
	float* const qg = qcvm->globals;
	qc::monster_shambler_precache ();
	QCPP_DONEG ();
}
void monster_shambler ()
{
	float* const qg = qcvm->globals;
	qc::monster_shambler (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
