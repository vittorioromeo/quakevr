// orig_mon_knight.cpp -- the game code of QuakeC's orig_mon_knight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_knight.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/orig_mon_knight.h"
#include "game_fields.h"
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
constexpr int knight_stand1 = 5502;
constexpr int knight_stand2 = 5503;
constexpr int knight_stand3 = 5504;
constexpr int knight_stand4 = 5505;
constexpr int knight_stand5 = 5506;
constexpr int knight_stand6 = 5507;
constexpr int knight_stand7 = 5508;
constexpr int knight_stand8 = 5509;
constexpr int knight_stand9 = 5510;
constexpr int kn_idle_sound = 5511;
constexpr int knight_walk1 = 5512;
constexpr int knight_walk2 = 5513;
constexpr int knight_walk3 = 5514;
constexpr int knight_walk4 = 5515;
constexpr int knight_walk5 = 5516;
constexpr int knight_walk6 = 5517;
constexpr int knight_walk7 = 5518;
constexpr int knight_walk8 = 5519;
constexpr int knight_walk9 = 5520;
constexpr int knight_walk10 = 5521;
constexpr int knight_walk11 = 5522;
constexpr int knight_walk12 = 5523;
constexpr int knight_walk13 = 5524;
constexpr int knight_walk14 = 5525;
constexpr int knight_run1 = 5526;
constexpr int knight_run2 = 5527;
constexpr int knight_run3 = 5528;
constexpr int knight_run4 = 5529;
constexpr int knight_run5 = 5530;
constexpr int knight_run6 = 5531;
constexpr int knight_run7 = 5532;
constexpr int knight_run8 = 5533;
constexpr int knight_runatk1 = 5534;
constexpr int knight_runatk2 = 5535;
constexpr int knight_runatk3 = 5536;
constexpr int knight_runatk4 = 5537;
constexpr int knight_runatk5 = 5538;
constexpr int knight_runatk6 = 5539;
constexpr int knight_runatk7 = 5540;
constexpr int knight_runatk8 = 5541;
constexpr int knight_runatk9 = 5542;
constexpr int knight_runatk10 = 5543;
constexpr int knight_runatk11 = 5544;
constexpr int knight_atk1 = 5545;
constexpr int knight_atk2 = 5546;
constexpr int knight_atk3 = 5547;
constexpr int knight_atk4 = 5548;
constexpr int knight_atk5 = 5549;
constexpr int knight_atk6 = 5550;
constexpr int knight_atk7 = 5551;
constexpr int knight_atk8 = 5552;
constexpr int knight_atk9 = 5553;
constexpr int knight_atk10 = 5554;
constexpr int knight_pain1 = 5555;
constexpr int knight_pain2 = 5556;
constexpr int knight_pain3 = 5557;
constexpr int knight_painb1 = 5558;
constexpr int knight_painb2 = 5559;
constexpr int knight_painb3 = 5560;
constexpr int knight_painb4 = 5561;
constexpr int knight_painb5 = 5562;
constexpr int knight_painb6 = 5563;
constexpr int knight_painb7 = 5564;
constexpr int knight_painb8 = 5565;
constexpr int knight_painb9 = 5566;
constexpr int knight_painb10 = 5567;
constexpr int knight_painb11 = 5568;
constexpr int knight_pain = 5569;
constexpr int knight_bow1 = 5570;
constexpr int knight_bow2 = 5571;
constexpr int knight_bow3 = 5572;
constexpr int knight_bow4 = 5573;
constexpr int knight_bow5 = 5574;
constexpr int knight_bow6 = 5575;
constexpr int knight_bow7 = 5576;
constexpr int knight_bow8 = 5577;
constexpr int knight_bow9 = 5578;
constexpr int knight_bow10 = 5579;
constexpr int knight_die1 = 5580;
constexpr int knight_die2 = 5581;
constexpr int knight_die3 = 5582;
constexpr int knight_die4 = 5583;
constexpr int knight_die5 = 5584;
constexpr int knight_die6 = 5585;
constexpr int knight_die7 = 5586;
constexpr int knight_die8 = 5587;
constexpr int knight_die9 = 5588;
constexpr int knight_die10 = 5589;
constexpr int knight_dieb1 = 5590;
constexpr int knight_dieb2 = 5591;
constexpr int knight_dieb3 = 5592;
constexpr int knight_dieb4 = 5593;
constexpr int knight_dieb5 = 5594;
constexpr int knight_dieb6 = 5595;
constexpr int knight_dieb7 = 5596;
constexpr int knight_dieb8 = 5597;
constexpr int knight_dieb9 = 5598;
constexpr int knight_dieb10 = 5599;
constexpr int knight_dieb11 = 5600;
constexpr int knight_die = 5601;
constexpr int knight_pause = 5602;
constexpr int knight_pause1 = 5603;
constexpr int monster_knight = 5604;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_knight_mdl {55473}; // "progs/knight.mdl"
constexpr game::StrImm progs_statgib1_mdl {53452}; // "progs/statgib1.mdl"
constexpr game::StrImm progs_statgib2_mdl {53453}; // "progs/statgib2.mdl"
constexpr game::StrImm progs_statgib3_mdl {53454}; // "progs/statgib3.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm statue_death_wav {61969}; // "statue/death.wav"
constexpr game::StrImm statue_idle_wav {61984}; // "statue/idle.wav"
constexpr game::StrImm statue_not_targeted_nl {61989}; // "statue not targeted\n"
constexpr game::StrImm statue_pain_wav {61968}; // "statue/pain.wav"
constexpr game::StrImm statue_see_wav {61985}; // "statue/see.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// orig_mon_knight.qc:50
void knight_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_stand1);
	// void()    knight_stand1    =[    $stand1,    knight_stand2    ] {ai_stand();};
	game::self ().state (0.0f, G->knight_stand2);
	qc::ai_stand ();
}

// orig_mon_knight.qc:51
void knight_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_stand2);
	// void()    knight_stand2    =[    $stand2,    knight_stand3    ] {ai_stand();};
	game::self ().state (1.0f, G->knight_stand3);
	qc::ai_stand ();
}

// orig_mon_knight.qc:52
void knight_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_stand3);
	// void()    knight_stand3    =[    $stand3,    knight_stand4    ] {ai_stand();};
	game::self ().state (2.0f, G->knight_stand4);
	qc::ai_stand ();
}

// orig_mon_knight.qc:53
void knight_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_stand4);
	// void()    knight_stand4    =[    $stand4,    knight_stand5    ] {ai_stand();};
	game::self ().state (3.0f, G->knight_stand5);
	qc::ai_stand ();
}

// orig_mon_knight.qc:54
void knight_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_stand5);
	// void()    knight_stand5    =[    $stand5,    knight_stand6    ] {ai_stand();};
	game::self ().state (4.0f, G->knight_stand6);
	qc::ai_stand ();
}

// orig_mon_knight.qc:55
void knight_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_stand6);
	// void()    knight_stand6    =[    $stand6,    knight_stand7    ] {ai_stand();};
	game::self ().state (5.0f, G->knight_stand7);
	qc::ai_stand ();
}

// orig_mon_knight.qc:56
void knight_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_stand7);
	// void()    knight_stand7    =[    $stand7,    knight_stand8    ] {ai_stand();};
	game::self ().state (6.0f, G->knight_stand8);
	qc::ai_stand ();
}

// orig_mon_knight.qc:57
void knight_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_stand8);
	// void()    knight_stand8    =[    $stand8,    knight_stand9    ] {ai_stand();};
	game::self ().state (7.0f, G->knight_stand9);
	qc::ai_stand ();
}

// orig_mon_knight.qc:58
void knight_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_stand9);
	// void()    knight_stand9    =[    $stand9,    knight_stand1    ] {ai_stand();};
	game::self ().state (8.0f, G->knight_stand1);
	qc::ai_stand ();
}

// orig_mon_knight.qc:61
void kn_idle_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::kn_idle_sound);
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
		{
			// sound(self, CHAN_VOICE, VR_StatueFile("statue/idle.wav", "knight/idle.wav"), 1, ATTN_IDLE);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_idle_wav, qstr::knight_idle_wav).id ();
			qc::sound (self, G->VR_ATT_DAGGER_, Str (QI (F (OFS_RETURN))), 1.0f, G->VR_ATT_DAGGER_);
			// };
			return;
		}
		// sound(self, CHAN_VOICE, "knight/idle.wav", 1, ATTN_IDLE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::knight_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// orig_mon_knight.qc:71
void knight_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk1);
	// void()    knight_walk1    =[    $walk1,        knight_walk2    ]
	game::self ().state (52.0f, G->knight_walk2);
	// { kn_idle_sound();    ai_walk(3);};
	qc::kn_idle_sound (game::self ());
	qc::ai_walk (3.0f);
}

// orig_mon_knight.qc:73
void knight_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk2);
	// void()    knight_walk2    =[    $walk2,        knight_walk3    ] {ai_walk(2);};
	game::self ().state (53.0f, G->knight_walk3);
	qc::ai_walk (2.0f);
}

// orig_mon_knight.qc:74
void knight_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk3);
	// void()    knight_walk3    =[    $walk3,        knight_walk4    ] {ai_walk(3);};
	game::self ().state (54.0f, G->knight_walk4);
	qc::ai_walk (3.0f);
}

// orig_mon_knight.qc:75
void knight_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk4);
	// void()    knight_walk4    =[    $walk4,        knight_walk5    ] {ai_walk(4);};
	game::self ().state (55.0f, G->knight_walk5);
	qc::ai_walk (4.0f);
}

// orig_mon_knight.qc:76
void knight_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk5);
	// void()    knight_walk5    =[    $walk5,        knight_walk6    ] {ai_walk(3);};
	game::self ().state (56.0f, G->knight_walk6);
	qc::ai_walk (3.0f);
}

// orig_mon_knight.qc:77
void knight_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk6);
	// void()    knight_walk6    =[    $walk6,        knight_walk7    ] {ai_walk(3);};
	game::self ().state (57.0f, G->knight_walk7);
	qc::ai_walk (3.0f);
}

// orig_mon_knight.qc:78
void knight_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk7);
	// void()    knight_walk7    =[    $walk7,        knight_walk8    ] {ai_walk(3);};
	game::self ().state (58.0f, G->knight_walk8);
	qc::ai_walk (3.0f);
}

// orig_mon_knight.qc:79
void knight_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk8);
	// void()    knight_walk8    =[    $walk8,        knight_walk9    ] {ai_walk(4);};
	game::self ().state (59.0f, G->knight_walk9);
	qc::ai_walk (4.0f);
}

// orig_mon_knight.qc:80
void knight_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk9);
	// void()    knight_walk9    =[    $walk9,        knight_walk10    ] {ai_walk(3);};
	game::self ().state (60.0f, G->knight_walk10);
	qc::ai_walk (3.0f);
}

// orig_mon_knight.qc:81
void knight_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk10);
	// void()    knight_walk10    =[    $walk10,    knight_walk11    ] {ai_walk(3);};
	game::self ().state (61.0f, G->knight_walk11);
	qc::ai_walk (3.0f);
}

// orig_mon_knight.qc:82
void knight_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk11);
	// void()    knight_walk11    =[    $walk11,    knight_walk12    ] {ai_walk(2);};
	game::self ().state (62.0f, G->knight_walk12);
	qc::ai_walk (2.0f);
}

// orig_mon_knight.qc:83
void knight_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk12);
	// void()    knight_walk12    =[    $walk12,    knight_walk13    ] {ai_walk(3);};
	game::self ().state (63.0f, G->knight_walk13);
	qc::ai_walk (3.0f);
}

// orig_mon_knight.qc:84
void knight_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk13);
	// void()    knight_walk13    =[    $walk13,    knight_walk14    ] {ai_walk(4);};
	game::self ().state (64.0f, G->knight_walk14);
	qc::ai_walk (4.0f);
}

// orig_mon_knight.qc:85
void knight_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_walk14);
	// void()    knight_walk14    =[    $walk14,    knight_walk1    ] {ai_walk(3);};
	game::self ().state (65.0f, G->knight_walk1);
	qc::ai_walk (3.0f);
}

// orig_mon_knight.qc:88
void knight_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_run1);
	// void()    knight_run1    =[    $runb1,        knight_run2    ]
	game::self ().state (9.0f, G->knight_run2);
	// { kn_idle_sound(); ai_run(16); };
	qc::kn_idle_sound (game::self ());
	qc::ai_run (16.0f);
}

// orig_mon_knight.qc:90
void knight_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_run2);
	// void()    knight_run2    =[    $runb2,        knight_run3    ] {ai_run(20);};
	game::self ().state (10.0f, G->knight_run3);
	qc::ai_run (20.0f);
}

// orig_mon_knight.qc:91
void knight_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_run3);
	// void()    knight_run3    =[    $runb3,        knight_run4    ] {ai_run(13);};
	game::self ().state (11.0f, G->knight_run4);
	qc::ai_run (13.0f);
}

// orig_mon_knight.qc:92
void knight_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_run4);
	// void()    knight_run4    =[    $runb4,        knight_run5    ] {ai_run(7);};
	game::self ().state (12.0f, G->knight_run5);
	qc::ai_run (7.0f);
}

// orig_mon_knight.qc:93
void knight_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_run5);
	// void()    knight_run5    =[    $runb5,        knight_run6    ] {ai_run(16);};
	game::self ().state (13.0f, G->knight_run6);
	qc::ai_run (16.0f);
}

// orig_mon_knight.qc:94
void knight_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_run6);
	// void()    knight_run6    =[    $runb6,        knight_run7    ] {ai_run(20);};
	game::self ().state (14.0f, G->knight_run7);
	qc::ai_run (20.0f);
}

// orig_mon_knight.qc:95
void knight_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_run7);
	// void()    knight_run7    =[    $runb7,        knight_run8    ] {ai_run(14);};
	game::self ().state (15.0f, G->knight_run8);
	qc::ai_run (14.0f);
}

// orig_mon_knight.qc:96
void knight_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_run8);
	// void()    knight_run8    =[    $runb8,        knight_run1    ] {ai_run(6);};
	game::self ().state (16.0f, G->knight_run1);
	qc::ai_run (6.0f);
}

// orig_mon_knight.qc:99
void knight_runatk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk1);
	bool t0;
	// void()    knight_runatk1    =[    $runattack1,        knight_runatk2    ]
	self.state (17.0f, G->knight_runatk2);
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword2.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (self, G->TRUE_, qstr::knight_sword2_wav, 1.0f, G->TRUE_);
		// else
		// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::VR_SoundVaried (self, G->TRUE_, qstr::knight_sword1_wav, 1.0f, G->TRUE_);
		// ai_charge(20);
	}
	qc::ai_charge (self, 20.0f);
	// };
}

// orig_mon_knight.qc:107
void knight_runatk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk2);
	// void()    knight_runatk2    =[    $runattack2,    knight_runatk3    ] {ai_charge_side();};
	self.state (18.0f, G->knight_runatk3);
	qc::ai_charge_side (self);
}

// orig_mon_knight.qc:108
void knight_runatk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk3);
	// void()    knight_runatk3    =[    $runattack3,    knight_runatk4    ] {ai_charge_side();};
	self.state (19.0f, G->knight_runatk4);
	qc::ai_charge_side (self);
}

// orig_mon_knight.qc:109
void knight_runatk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk4);
	// void()    knight_runatk4    =[    $runattack4,    knight_runatk5    ] {ai_charge_side();};
	self.state (20.0f, G->knight_runatk5);
	qc::ai_charge_side (self);
}

// orig_mon_knight.qc:110
void knight_runatk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk5);
	// void()    knight_runatk5    =[    $runattack5,    knight_runatk6    ] {ai_melee_side();};
	game::self ().state (21.0f, G->knight_runatk6);
	qc::ai_melee_side ();
}

// orig_mon_knight.qc:111
void knight_runatk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk6);
	// void()    knight_runatk6    =[    $runattack6,    knight_runatk7    ] {ai_melee_side();};
	game::self ().state (22.0f, G->knight_runatk7);
	qc::ai_melee_side ();
}

// orig_mon_knight.qc:112
void knight_runatk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk7);
	// void()    knight_runatk7    =[    $runattack7,    knight_runatk8    ] {ai_melee_side();};
	game::self ().state (23.0f, G->knight_runatk8);
	qc::ai_melee_side ();
}

// orig_mon_knight.qc:113
void knight_runatk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk8);
	// void()    knight_runatk8    =[    $runattack8,    knight_runatk9    ] {ai_melee_side();};
	game::self ().state (24.0f, G->knight_runatk9);
	qc::ai_melee_side ();
}

// orig_mon_knight.qc:114
void knight_runatk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk9);
	// void()    knight_runatk9    =[    $runattack9,    knight_runatk10    ] {ai_melee_side();};
	game::self ().state (25.0f, G->knight_runatk10);
	qc::ai_melee_side ();
}

// orig_mon_knight.qc:115
void knight_runatk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk10);
	// void()    knight_runatk10    =[    $runattack10,    knight_runatk11    ] {ai_charge_side();};
	self.state (26.0f, G->knight_runatk11);
	qc::ai_charge_side (self);
}

// orig_mon_knight.qc:116
void knight_runatk11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_runatk11);
	// void()    knight_runatk11    =[    $runattack11,    knight_run1    ] {ai_charge(10);};
	self.state (27.0f, G->knight_run1);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_knight.qc:118
void knight_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk1);
	// void()    knight_atk1    =[    $attackb1,        knight_atk2    ]
	self.state (42.0f, G->knight_atk2);
	// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (self, G->TRUE_, qstr::knight_sword1_wav, 1.0f, G->TRUE_);
	// ai_charge(0);};
	qc::ai_charge (self, 0.0f);
}

// orig_mon_knight.qc:122
void knight_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk2);
	// void()    knight_atk2    =[    $attackb2,        knight_atk3    ] {ai_charge(7);};
	self.state (43.0f, G->knight_atk3);
	qc::ai_charge (self, 7.0f);
}

// orig_mon_knight.qc:123
void knight_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk3);
	// void()    knight_atk3    =[    $attackb3,        knight_atk4    ] {ai_charge(4);};
	self.state (44.0f, G->knight_atk4);
	qc::ai_charge (self, 4.0f);
}

// orig_mon_knight.qc:124
void knight_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk4);
	// void()    knight_atk4    =[    $attackb4,        knight_atk5    ] {ai_charge(0);};
	self.state (45.0f, G->knight_atk5);
	qc::ai_charge (self, 0.0f);
}

// orig_mon_knight.qc:125
void knight_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk5);
	// void()    knight_atk5    =[    $attackb5,        knight_atk6    ] {ai_charge(3);};
	self.state (46.0f, G->knight_atk6);
	qc::ai_charge (self, 3.0f);
}

// orig_mon_knight.qc:126
void knight_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk6);
	// void()    knight_atk6    =[    $attackb6,        knight_atk7    ] {ai_charge(4); ai_melee();};
	game::self ().state (47.0f, G->knight_atk7);
	qc::ai_charge (game::self (), 4.0f);
	qc::ai_melee ();
}

// orig_mon_knight.qc:127
void knight_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk7);
	// void()    knight_atk7    =[    $attackb7,        knight_atk8    ] {ai_charge(1); ai_melee();};
	game::self ().state (48.0f, G->knight_atk8);
	qc::ai_charge (game::self (), 1.0f);
	qc::ai_melee ();
}

// orig_mon_knight.qc:128
void knight_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk8);
	// void()    knight_atk8    =[    $attackb8,        knight_atk9    ] {ai_charge(3);
	game::self ().state (49.0f, G->knight_atk9);
	qc::ai_charge (game::self (), 3.0f);
	// ai_melee();};
	qc::ai_melee ();
}

// orig_mon_knight.qc:130
void knight_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk9);
	// void()    knight_atk9    =[    $attackb9,        knight_atk10] {ai_charge(1);};
	self.state (50.0f, G->knight_atk10);
	qc::ai_charge (self, 1.0f);
}

// orig_mon_knight.qc:131
void knight_atk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_atk10);
	// void()    knight_atk10=[    $attackb10,        knight_run1    ] {ai_charge(5);};
	self.state (51.0f, G->knight_run1);
	qc::ai_charge (self, 5.0f);
}

// orig_mon_knight.qc:139
void knight_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_pain1);
	// void()    knight_pain1    =[    $pain1,        knight_pain2    ] {};
	game::self ().state (28.0f, G->knight_pain2);
}

// orig_mon_knight.qc:140
void knight_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_pain2);
	// void()    knight_pain2    =[    $pain2,        knight_pain3    ] {};
	game::self ().state (29.0f, G->knight_pain3);
}

// orig_mon_knight.qc:141
void knight_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_pain3);
	// void()    knight_pain3    =[    $pain3,        knight_run1    ] {};
	game::self ().state (30.0f, G->knight_run1);
}

// orig_mon_knight.qc:143
void knight_painb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb1);
	// void()    knight_painb1    =[    $painb1,    knight_painb2    ] {ai_painforward(0);};
	self.state (31.0f, G->knight_painb2);
	qc::ai_painforward (self, 0.0f);
}

// orig_mon_knight.qc:144
void knight_painb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb2);
	// void()    knight_painb2    =[    $painb2,    knight_painb3    ] {ai_painforward(3);};
	self.state (32.0f, G->knight_painb3);
	qc::ai_painforward (self, 3.0f);
}

// orig_mon_knight.qc:145
void knight_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb3);
	// void()    knight_painb3    =[    $painb3,    knight_painb4    ] {};
	game::self ().state (33.0f, G->knight_painb4);
}

// orig_mon_knight.qc:146
void knight_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb4);
	// void()    knight_painb4    =[    $painb4,    knight_painb5    ] {};
	game::self ().state (34.0f, G->knight_painb5);
}

// orig_mon_knight.qc:147
void knight_painb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb5);
	// void()    knight_painb5    =[    $painb5,    knight_painb6    ] {ai_painforward(2);};
	self.state (35.0f, G->knight_painb6);
	qc::ai_painforward (self, 2.0f);
}

// orig_mon_knight.qc:148
void knight_painb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb6);
	// void()    knight_painb6    =[    $painb6,    knight_painb7    ] {ai_painforward(4);};
	self.state (36.0f, G->knight_painb7);
	qc::ai_painforward (self, 4.0f);
}

// orig_mon_knight.qc:149
void knight_painb7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb7);
	// void()    knight_painb7    =[    $painb7,    knight_painb8    ] {ai_painforward(2);};
	self.state (37.0f, G->knight_painb8);
	qc::ai_painforward (self, 2.0f);
}

// orig_mon_knight.qc:150
void knight_painb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb8);
	// void()    knight_painb8    =[    $painb8,    knight_painb9    ] {ai_painforward(5);};
	self.state (38.0f, G->knight_painb9);
	qc::ai_painforward (self, 5.0f);
}

// orig_mon_knight.qc:151
void knight_painb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb9);
	// void()    knight_painb9    =[    $painb9,    knight_painb10    ] {ai_painforward(5);};
	self.state (39.0f, G->knight_painb10);
	qc::ai_painforward (self, 5.0f);
}

// orig_mon_knight.qc:152
void knight_painb10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb10);
	// void()    knight_painb10    =[    $painb10,    knight_painb11    ] {ai_painforward(0);};
	self.state (40.0f, G->knight_painb11);
	qc::ai_painforward (self, 0.0f);
}

// orig_mon_knight.qc:153
void knight_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_painb11);
	// void()    knight_painb11    =[    $painb11,    knight_run1    ] {};
	game::self ().state (41.0f, G->knight_run1);
}

// orig_mon_knight.qc:156
void knight_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_pain);
	float r;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// r = random();
	r = qbi::random ();
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/pain.wav", "knight/khurt.wav"), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_pain_wav, qstr::knight_khurt_wav).id ();
		qc::sound (self, G->VR_ATT_DAGGER_, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, "knight/khurt.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::knight_khurt_wav, 1.0f, G->TRUE_);
		// if(r < 0.85)
	}
	if (r < 0.850000024f)
	{
		// knight_pain1();
		qc::knight_pain1 ();
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// };
		return;
	}
	// knight_painb1();
	qc::knight_painb1 (self);
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// };
}

// orig_mon_knight.qc:184
void knight_bow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow1);
	// void()    knight_bow1    =[    $kneel1,        knight_bow2    ] {ai_turn();};
	game::self ().state (66.0f, G->knight_bow2);
	qc::ai_turn ();
}

// orig_mon_knight.qc:185
void knight_bow2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow2);
	// void()    knight_bow2    =[    $kneel2,        knight_bow3    ] {ai_turn();};
	game::self ().state (67.0f, G->knight_bow3);
	qc::ai_turn ();
}

// orig_mon_knight.qc:186
void knight_bow3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow3);
	// void()    knight_bow3    =[    $kneel3,        knight_bow4    ] {ai_turn();};
	game::self ().state (68.0f, G->knight_bow4);
	qc::ai_turn ();
}

// orig_mon_knight.qc:187
void knight_bow4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow4);
	// void()    knight_bow4    =[    $kneel4,        knight_bow5    ] {ai_turn();};
	game::self ().state (69.0f, G->knight_bow5);
	qc::ai_turn ();
}

// orig_mon_knight.qc:189
void knight_bow5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow5);
	// void()    knight_bow5    =[    $kneel5,        knight_bow5    ] {ai_turn();};
	game::self ().state (70.0f, G->knight_bow5);
	qc::ai_turn ();
}

// orig_mon_knight.qc:191
void knight_bow6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow6);
	// void()    knight_bow6    =[    $kneel4,        knight_bow7    ] {ai_turn();};
	game::self ().state (69.0f, G->knight_bow7);
	qc::ai_turn ();
}

// orig_mon_knight.qc:192
void knight_bow7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow7);
	// void()    knight_bow7    =[    $kneel3,        knight_bow8    ] {ai_turn();};
	game::self ().state (68.0f, G->knight_bow8);
	qc::ai_turn ();
}

// orig_mon_knight.qc:193
void knight_bow8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow8);
	// void()    knight_bow8    =[    $kneel2,        knight_bow9    ] {ai_turn();};
	game::self ().state (67.0f, G->knight_bow9);
	qc::ai_turn ();
}

// orig_mon_knight.qc:194
void knight_bow9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow9);
	// void()    knight_bow9    =[    $kneel1,        knight_bow10    ] {ai_turn();};
	game::self ().state (66.0f, G->knight_bow10);
	qc::ai_turn ();
}

// orig_mon_knight.qc:195
void knight_bow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_bow10);
	// void()    knight_bow10    =[    $walk1,        knight_walk1    ] {ai_turn();};
	game::self ().state (52.0f, G->knight_walk1);
	qc::ai_turn ();
}

// orig_mon_knight.qc:199
void knight_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die1);
	// void()    knight_die1    =[    $death1,    knight_die2    ] {};
	game::self ().state (75.0f, G->knight_die2);
}

// orig_mon_knight.qc:200
void knight_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die2);
	// void()    knight_die2    =[    $death2,    knight_die3    ] {};
	game::self ().state (76.0f, G->knight_die3);
}

// orig_mon_knight.qc:201
void knight_die3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die3);
	// void()    knight_die3    =[    $death3,    knight_die4    ]
	self.state (77.0f, G->knight_die4);
	// {self.solid = SOLID_NOT;};
	self.set (&qfields::solid, 0.0f);
}

// orig_mon_knight.qc:203
void knight_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die4);
	// void()    knight_die4    =[    $death4,    knight_die5    ] {};
	game::self ().state (78.0f, G->knight_die5);
}

// orig_mon_knight.qc:204
void knight_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die5);
	// void()    knight_die5    =[    $death5,    knight_die6    ] {};
	game::self ().state (79.0f, G->knight_die6);
}

// orig_mon_knight.qc:205
void knight_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die6);
	// void()    knight_die6    =[    $death6,    knight_die7    ] {};
	game::self ().state (80.0f, G->knight_die7);
}

// orig_mon_knight.qc:206
void knight_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die7);
	// void()    knight_die7    =[    $death7,    knight_die8    ] {};
	game::self ().state (81.0f, G->knight_die8);
}

// orig_mon_knight.qc:207
void knight_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die8);
	// void()    knight_die8    =[    $death8,    knight_die9    ] {};
	game::self ().state (82.0f, G->knight_die9);
}

// orig_mon_knight.qc:208
void knight_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die9);
	// void()    knight_die9    =[    $death9,    knight_die10] {};
	game::self ().state (83.0f, G->knight_die10);
}

// orig_mon_knight.qc:209
void knight_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die10);
	// void()    knight_die10=[    $death10,    knight_die10] {monster_check_remove_corpse();};
	game::self ().state (84.0f, G->knight_die10);
	qc::monster_check_remove_corpse ();
}

// orig_mon_knight.qc:212
void knight_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb1);
	// void()    knight_dieb1    =[    $deathb1,    knight_dieb2    ] {};
	game::self ().state (85.0f, G->knight_dieb2);
}

// orig_mon_knight.qc:213
void knight_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb2);
	// void()    knight_dieb2    =[    $deathb2,    knight_dieb3    ] {};
	game::self ().state (86.0f, G->knight_dieb3);
}

// orig_mon_knight.qc:214
void knight_dieb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb3);
	// void()    knight_dieb3    =[    $deathb3,    knight_dieb4    ]
	self.state (87.0f, G->knight_dieb4);
	// {self.solid = SOLID_NOT;};
	self.set (&qfields::solid, 0.0f);
}

// orig_mon_knight.qc:216
void knight_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb4);
	// void()    knight_dieb4    =[    $deathb4,    knight_dieb5    ] {};
	game::self ().state (88.0f, G->knight_dieb5);
}

// orig_mon_knight.qc:217
void knight_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb5);
	// void()    knight_dieb5    =[    $deathb5,    knight_dieb6    ] {};
	game::self ().state (89.0f, G->knight_dieb6);
}

// orig_mon_knight.qc:218
void knight_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb6);
	// void()    knight_dieb6    =[    $deathb6,    knight_dieb7    ] {};
	game::self ().state (90.0f, G->knight_dieb7);
}

// orig_mon_knight.qc:219
void knight_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb7);
	// void()    knight_dieb7    =[    $deathb7,    knight_dieb8    ] {};
	game::self ().state (91.0f, G->knight_dieb8);
}

// orig_mon_knight.qc:220
void knight_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb8);
	// void()    knight_dieb8    =[    $deathb8,    knight_dieb9    ] {};
	game::self ().state (92.0f, G->knight_dieb9);
}

// orig_mon_knight.qc:221
void knight_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb9);
	// void()    knight_dieb9    =[    $deathb9,    knight_dieb10] {};
	game::self ().state (93.0f, G->knight_dieb10);
}

// orig_mon_knight.qc:222
void knight_dieb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb10);
	// void()    knight_dieb10 = [    $deathb10,    knight_dieb11] {};
	game::self ().state (94.0f, G->knight_dieb11);
}

// orig_mon_knight.qc:223
void knight_dieb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_dieb11);
	// void()    knight_dieb11 = [    $deathb11,    knight_dieb11] {monster_check_remove_corpse();};
	game::self ().state (95.0f, G->knight_dieb11);
	qc::monster_check_remove_corpse ();
}

// orig_mon_knight.qc:227
void knight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_die);
	const Ent self = game::self ();
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t2 = F (86275); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_AG_Dying() && !(!VR_OtherFlags() && (self.spawnflags & 2)))
	t0 = !qc::VR_AG_Dying ();
	if (QI (t0))
	{
		t1 = !qc::VR_OtherFlags ();
		if (QI (t1))
		{
			t2 = (float)((int)self->spawnflags & (int)2.0f);
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// VR_DropKnightSword(FALSE);
		qc::VR_DropKnightSword (self, G->cVR_OffHand);
	}
	// if(self.health < -40)
	if (self->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_knight.mdl", self.health);
		// (adhead: an armed AD knight's own head, the Death Guard's, the Crossbow Knight's: VR_AM_HeadOf)
		qc::ThrowHead (self, qc::VR_AM_HeadOf (self, qstr::progs_h_knight_mdl), self->health);
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
		{
			// ThrowGib(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"), self.health);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::progs_statgib1_mdl, qstr::progs_vr_rock1_mdl).id ();
			qc::ThrowGib (self, Str (QI (F (OFS_RETURN))), self->health);
			// ThrowGib(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"), self.health);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::progs_statgib2_mdl, qstr::progs_vr_rock2_mdl).id ();
			qc::ThrowGib (self, Str (QI (F (OFS_RETURN))), self->health);
			// ThrowGib(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"), self.health);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::progs_statgib3_mdl, qstr::progs_vr_rock3_mdl).id ();
			qc::ThrowGib (self, Str (QI (F (OFS_RETURN))), self->health);
			// return;
			return;
		}
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// return;
		return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/death.wav", "knight/kdeath.wav"), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_death_wav, qstr::knight_kdeath_wav).id ();
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, "knight/kdeath.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::knight_kdeath_wav, 1.0f, G->TRUE_);
		// if(random() < 0.5)
	}
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// knight_die1();
		qc::knight_die1 ();
		// };
		return;
	}
	// knight_dieb1();
	qc::knight_dieb1 ();
	// };
}

// orig_mon_knight.qc:269
void knight_pause (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_pause);
	// sound(self, CHAN_VOICE, VR_StatueFile("statue/see.wav", "knight/ksight.wav"), 1, ATTN_NORM);
	I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_see_wav, qstr::knight_ksight_wav).id ();
	qc::sound (self, G->VR_ATT_DAGGER_, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.th_stand = knight_stand1;
	self.set (&qfields::th_stand, G->knight_stand1);
	// self.th_walk = knight_walk1;
	self.set (&qfields::th_walk, G->knight_walk1);
	// self.th_run = knight_run1;
	self.set (&qfields::th_run, G->knight_run1);
	// self.th_melee = knight_atk1;
	self.set (&qfields::th_melee, G->knight_atk1);
	// self.th_pain = knight_pain;
	self.set (&qfields::th_pain, G->knight_pain);
	// self.th_die = knight_die;
	self.set (&qfields::th_die, G->knight_die);
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// self.think = knight_run1;
	self.set (&qfields::think, G->knight_run1);
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = FoundTarget;
	self.set (&qfields::think, G->FoundTarget);
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// };
}

// orig_mon_knight.qc:291
void knight_pause1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_pause1);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.use = knight_pause;
	self.set (&qfields::use, G->knight_pause);
	// self.think = knight_pause1;
	self.set (&qfields::think, G->knight_pause1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED monster_knight (1 0 0) (-16 -16 -24) (16 16 40) Ambush Statue

Statue - select this to use the stone skin and have him frozen in place.

delay: time from sight to attack (default 5)
frame: frame to be frozen in. (default 44)
*/
// orig_mon_knight.qc:306
void monster_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_knight);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_AKN_Replace()) return; // VR: its armed version, a sword in its hand (vr_agknight: vr_armedrepl.qc)
	t0 = qc::VR_AKN_Replace () != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_knight, $painb9, knight_painb9); // VR: knocked down (vr_knockdown.qc): low: painb9 on rises
	qc::VR_Knockdown_SetupOwn (game::self (), G->cvarh_vr_knockdown_chance_knight, 39.0f, G->knight_painb9);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model("progs/knight.mdl");
	bi::precache_model (qstr::progs_knight_mdl);
	// precache_model("progs/h_knight.mdl");
	bi::precache_model (qstr::progs_h_knight_mdl);
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)2.0f);
	}
	if (t0 && t1)
	{
		// precache_model(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"));
		bi::precache_model (Str (QI (qc::VR_StatueFile (qstr::progs_statgib1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
		// precache_model(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"));
		bi::precache_model (Str (QI (qc::VR_StatueFile (qstr::progs_statgib2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
		// precache_model(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"));
		bi::precache_model (Str (QI (qc::VR_StatueFile (qstr::progs_statgib3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
		// precache_sound(VR_StatueFile("statue/see.wav", "knight/ksight.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_see_wav, qstr::knight_ksight_wav).bits ())));
		// precache_sound(VR_StatueFile("statue/idle.wav", "knight/idle.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_idle_wav, qstr::knight_idle_wav).bits ())));
		// precache_sound(VR_StatueFile("statue/pain.wav", "knight/khurt.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_pain_wav, qstr::knight_khurt_wav).bits ())));
		// precache_sound(VR_StatueFile("statue/death.wav", "knight/kdeath.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_death_wav, qstr::knight_kdeath_wav).bits ())));
		// else
		// precache_sound("knight/kdeath.wav");
	}
	else
	{
		bi::precache_sound (qstr::knight_kdeath_wav);
		// precache_sound("knight/khurt.wav");
		bi::precache_sound (qstr::knight_khurt_wav);
		// precache_sound("knight/ksight.wav");
		bi::precache_sound (qstr::knight_ksight_wav);
		// precache_sound("knight/idle.wav");
		bi::precache_sound (qstr::knight_idle_wav);
		// precache_sound("knight/sword1.wav");
	}
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E (G->self)->cnt)
	{
		// self.cnt = -1;
		game::self ().set (&qfields::cnt, -1.0f);
	}
	// self.health = 75;
	game::self ().set (&qfields::health, 75.0f);
	// monster_add_to_counter();
	qc::monster_add_to_counter (game::self ());
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = knight_start;
		game::self ().set (&qfields::use, G->knight_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/knight.mdl");
	bi::setmodel (G->self, qstr::progs_knight_mdl);
	// setsize(self, '-12 -12 -24', '12 12 26');
	bi::setsize (G->self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 26.0f));
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)2.0f))
	{
		// if(self.frame == 0)
		if (E (G->self)->frame == 0.0f)
		{
			// self.frame = 44;
			game::self ().set (&qfields::frame, 44.0f);
		}
		// self.skin = 1;
		game::self ().set (&qfields::skin, 1.0f);
		// if(!self.targetname)
		if (QCPP_SNOT (E (G->self)->targetname))
		{
			// dprint("statue not targeted\n");
			bi::dprint (qstr::statue_not_targeted_nl);
			// dprint(self.classname);
			bi::dprint (E (G->self)->classname);
			// dprint(" at ");
			bi::dprint (qstr::at);
			// dprint(vtos(self.origin));
			bi::dprint (bi::vtos (E (G->self)->origin));
			// dprint("\n");
			bi::dprint (qstr::nl);
			// return;
			return;
		}
		// self.use = knight_pause;
		game::self ().set (&qfields::use, G->knight_pause);
		// self.th_stand = knight_pause1;
		game::self ().set (&qfields::th_stand, G->knight_pause1);
		// self.th_walk = knight_pause1;
		game::self ().set (&qfields::th_walk, G->knight_pause1);
		// self.th_run = knight_pause1;
		game::self ().set (&qfields::th_run, G->knight_pause1);
		// walkmonster_start();
		qc::walkmonster_start (game::self ());
		// };
		return;
	}
	// self.th_stand = knight_stand1;
	game::self ().set (&qfields::th_stand, G->knight_stand1);
	// self.th_walk = knight_walk1;
	game::self ().set (&qfields::th_walk, G->knight_walk1);
	// self.th_run = knight_run1;
	game::self ().set (&qfields::th_run, G->knight_run1);
	// self.th_melee = knight_atk1;
	game::self ().set (&qfields::th_melee, G->knight_atk1);
	// self.th_pain = knight_pain;
	game::self ().set (&qfields::th_pain, G->knight_pain);
	// self.th_die = knight_die;
	game::self ().set (&qfields::th_die, G->knight_die);
	// walkmonster_start();
	qc::walkmonster_start (game::self ());
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void knight_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_stand1 ();
	QCPP_DONEG ();
}
void knight_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_stand2 ();
	QCPP_DONEG ();
}
void knight_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_stand3 ();
	QCPP_DONEG ();
}
void knight_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::knight_stand4 ();
	QCPP_DONEG ();
}
void knight_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::knight_stand5 ();
	QCPP_DONEG ();
}
void knight_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::knight_stand6 ();
	QCPP_DONEG ();
}
void knight_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::knight_stand7 ();
	QCPP_DONEG ();
}
void knight_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::knight_stand8 ();
	QCPP_DONEG ();
}
void knight_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::knight_stand9 ();
	QCPP_DONEG ();
}
void kn_idle_sound ()
{
	float* const qg = qcvm->globals;
	qc::kn_idle_sound (game::self ());
	QCPP_DONEG ();
}
void knight_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk1 ();
	QCPP_DONEG ();
}
void knight_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk2 ();
	QCPP_DONEG ();
}
void knight_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk3 ();
	QCPP_DONEG ();
}
void knight_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk4 ();
	QCPP_DONEG ();
}
void knight_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk5 ();
	QCPP_DONEG ();
}
void knight_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk6 ();
	QCPP_DONEG ();
}
void knight_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk7 ();
	QCPP_DONEG ();
}
void knight_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk8 ();
	QCPP_DONEG ();
}
void knight_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk9 ();
	QCPP_DONEG ();
}
void knight_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk10 ();
	QCPP_DONEG ();
}
void knight_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk11 ();
	QCPP_DONEG ();
}
void knight_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk12 ();
	QCPP_DONEG ();
}
void knight_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk13 ();
	QCPP_DONEG ();
}
void knight_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::knight_walk14 ();
	QCPP_DONEG ();
}
void knight_run1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_run1 ();
	QCPP_DONEG ();
}
void knight_run2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_run2 ();
	QCPP_DONEG ();
}
void knight_run3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_run3 ();
	QCPP_DONEG ();
}
void knight_run4 ()
{
	float* const qg = qcvm->globals;
	qc::knight_run4 ();
	QCPP_DONEG ();
}
void knight_run5 ()
{
	float* const qg = qcvm->globals;
	qc::knight_run5 ();
	QCPP_DONEG ();
}
void knight_run6 ()
{
	float* const qg = qcvm->globals;
	qc::knight_run6 ();
	QCPP_DONEG ();
}
void knight_run7 ()
{
	float* const qg = qcvm->globals;
	qc::knight_run7 ();
	QCPP_DONEG ();
}
void knight_run8 ()
{
	float* const qg = qcvm->globals;
	qc::knight_run8 ();
	QCPP_DONEG ();
}
void knight_runatk1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk1 (game::self ());
	QCPP_DONEG ();
}
void knight_runatk2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk2 (game::self ());
	QCPP_DONEG ();
}
void knight_runatk3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk3 (game::self ());
	QCPP_DONEG ();
}
void knight_runatk4 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk4 (game::self ());
	QCPP_DONEG ();
}
void knight_runatk5 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk5 ();
	QCPP_DONEG ();
}
void knight_runatk6 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk6 ();
	QCPP_DONEG ();
}
void knight_runatk7 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk7 ();
	QCPP_DONEG ();
}
void knight_runatk8 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk8 ();
	QCPP_DONEG ();
}
void knight_runatk9 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk9 ();
	QCPP_DONEG ();
}
void knight_runatk10 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk10 (game::self ());
	QCPP_DONEG ();
}
void knight_runatk11 ()
{
	float* const qg = qcvm->globals;
	qc::knight_runatk11 (game::self ());
	QCPP_DONEG ();
}
void knight_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk1 (game::self ());
	QCPP_DONEG ();
}
void knight_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk2 (game::self ());
	QCPP_DONEG ();
}
void knight_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk3 (game::self ());
	QCPP_DONEG ();
}
void knight_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk4 (game::self ());
	QCPP_DONEG ();
}
void knight_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk5 (game::self ());
	QCPP_DONEG ();
}
void knight_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk6 ();
	QCPP_DONEG ();
}
void knight_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk7 ();
	QCPP_DONEG ();
}
void knight_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk8 ();
	QCPP_DONEG ();
}
void knight_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk9 (game::self ());
	QCPP_DONEG ();
}
void knight_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::knight_atk10 (game::self ());
	QCPP_DONEG ();
}
void knight_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_pain1 ();
	QCPP_DONEG ();
}
void knight_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_pain2 ();
	QCPP_DONEG ();
}
void knight_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_pain3 ();
	QCPP_DONEG ();
}
void knight_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb1 (game::self ());
	QCPP_DONEG ();
}
void knight_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb2 (game::self ());
	QCPP_DONEG ();
}
void knight_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb3 ();
	QCPP_DONEG ();
}
void knight_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb4 ();
	QCPP_DONEG ();
}
void knight_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb5 (game::self ());
	QCPP_DONEG ();
}
void knight_painb6 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb6 (game::self ());
	QCPP_DONEG ();
}
void knight_painb7 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb7 (game::self ());
	QCPP_DONEG ();
}
void knight_painb8 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb8 (game::self ());
	QCPP_DONEG ();
}
void knight_painb9 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb9 (game::self ());
	QCPP_DONEG ();
}
void knight_painb10 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb10 (game::self ());
	QCPP_DONEG ();
}
void knight_painb11 ()
{
	float* const qg = qcvm->globals;
	qc::knight_painb11 ();
	QCPP_DONEG ();
}
void knight_pain ()
{
	float* const qg = qcvm->globals;
	qc::knight_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void knight_bow1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow1 ();
	QCPP_DONEG ();
}
void knight_bow2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow2 ();
	QCPP_DONEG ();
}
void knight_bow3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow3 ();
	QCPP_DONEG ();
}
void knight_bow4 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow4 ();
	QCPP_DONEG ();
}
void knight_bow5 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow5 ();
	QCPP_DONEG ();
}
void knight_bow6 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow6 ();
	QCPP_DONEG ();
}
void knight_bow7 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow7 ();
	QCPP_DONEG ();
}
void knight_bow8 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow8 ();
	QCPP_DONEG ();
}
void knight_bow9 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow9 ();
	QCPP_DONEG ();
}
void knight_bow10 ()
{
	float* const qg = qcvm->globals;
	qc::knight_bow10 ();
	QCPP_DONEG ();
}
void knight_die1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die1 ();
	QCPP_DONEG ();
}
void knight_die2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die2 ();
	QCPP_DONEG ();
}
void knight_die3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die3 (game::self ());
	QCPP_DONEG ();
}
void knight_die4 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die4 ();
	QCPP_DONEG ();
}
void knight_die5 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die5 ();
	QCPP_DONEG ();
}
void knight_die6 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die6 ();
	QCPP_DONEG ();
}
void knight_die7 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die7 ();
	QCPP_DONEG ();
}
void knight_die8 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die8 ();
	QCPP_DONEG ();
}
void knight_die9 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die9 ();
	QCPP_DONEG ();
}
void knight_die10 ()
{
	float* const qg = qcvm->globals;
	qc::knight_die10 ();
	QCPP_DONEG ();
}
void knight_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb1 ();
	QCPP_DONEG ();
}
void knight_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb2 ();
	QCPP_DONEG ();
}
void knight_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb3 (game::self ());
	QCPP_DONEG ();
}
void knight_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb4 ();
	QCPP_DONEG ();
}
void knight_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb5 ();
	QCPP_DONEG ();
}
void knight_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb6 ();
	QCPP_DONEG ();
}
void knight_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb7 ();
	QCPP_DONEG ();
}
void knight_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb8 ();
	QCPP_DONEG ();
}
void knight_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb9 ();
	QCPP_DONEG ();
}
void knight_dieb10 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb10 ();
	QCPP_DONEG ();
}
void knight_dieb11 ()
{
	float* const qg = qcvm->globals;
	qc::knight_dieb11 ();
	QCPP_DONEG ();
}
void knight_die ()
{
	float* const qg = qcvm->globals;
	qc::knight_die ();
	QCPP_DONEG ();
}
void knight_pause ()
{
	float* const qg = qcvm->globals;
	qc::knight_pause (game::self ());
	QCPP_DONEG ();
}
void knight_pause1 ()
{
	float* const qg = qcvm->globals;
	qc::knight_pause1 (game::self ());
	QCPP_DONEG ();
}
void monster_knight ()
{
	float* const qg = qcvm->globals;
	qc::monster_knight ();
	QCPP_DONEG ();
}
} // namespace qct
