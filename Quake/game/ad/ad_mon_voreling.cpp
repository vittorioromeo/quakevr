// ad_mon_voreling.cpp -- the game code of QuakeC's ad/ad_mon_voreling.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_voreling.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_voreling.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_movespeed = 3089;
constexpr int origin_z = 12;
constexpr int view_ofs_z = 64;
constexpr int angles_y = 20;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_voreling_idle1 = 17566;
constexpr int ad_voreling_idle2 = 17567;
constexpr int ad_voreling_idle3 = 17568;
constexpr int ad_voreling_idle4 = 17569;
constexpr int ad_voreling_idle5 = 17570;
constexpr int ad_voreling_idle6 = 17571;
constexpr int ad_voreling_idle7 = 17572;
constexpr int ad_voreling_idle8 = 17573;
constexpr int ad_voreling_idle9 = 17574;
constexpr int ad_voreling_idle10 = 17575;
constexpr int ad_voreling_idle11 = 17576;
constexpr int ad_voreling_idle12 = 17577;
constexpr int ad_voreling_idle13 = 17578;
constexpr int ad_voreling_walk1 = 17579;
constexpr int ad_voreling_walk2 = 17580;
constexpr int ad_voreling_walk3 = 17581;
constexpr int ad_voreling_walk4 = 17582;
constexpr int ad_voreling_walk5 = 17583;
constexpr int ad_voreling_runpause = 17584;
constexpr int ad_voreling_runp1 = 17585;
constexpr int ad_voreling_runp2 = 17586;
constexpr int ad_voreling_runp3 = 17587;
constexpr int ad_voreling_runp4 = 17588;
constexpr int ad_voreling_runp5 = 17589;
constexpr int ad_voreling_runp6 = 17590;
constexpr int ad_voreling_runp7 = 17591;
constexpr int ad_voreling_runp8 = 17592;
constexpr int ad_voreling_runp9 = 17593;
constexpr int ad_voreling_runp10 = 17594;
constexpr int ad_voreling_runp11 = 17595;
constexpr int ad_voreling_runp12 = 17596;
constexpr int ad_voreling_runp13 = 17597;
constexpr int ad_voreling_checkpause = 17598;
constexpr int ad_voreling_run1 = 17599;
constexpr int ad_voreling_run2 = 17600;
constexpr int ad_voreling_run3 = 17601;
constexpr int ad_voreling_run4 = 17602;
constexpr int ad_voreling_run5 = 17603;
constexpr int ad_voreling_run6 = 17604;
constexpr int ad_voreling_run7 = 17605;
constexpr int ad_voreling_run8 = 17606;
constexpr int ad_voreling_slide1 = 17607;
constexpr int ad_voreling_slide2 = 17608;
constexpr int ad_voreling_slide3 = 17609;
constexpr int ad_voreling_slide4 = 17610;
constexpr int ad_voreling_slide5 = 17611;
constexpr int ad_voreling_spitacid = 17612;
constexpr int ad_voreling_spit1 = 17613;
constexpr int ad_voreling_spit2 = 17614;
constexpr int ad_voreling_spit3 = 17615;
constexpr int ad_voreling_spit4 = 17616;
constexpr int ad_voreling_spit5 = 17617;
constexpr int ad_voreling_spit6 = 17618;
constexpr int ad_voreling_spit7 = 17619;
constexpr int ad_voreling_spit8 = 17620;
constexpr int ad_voreling_spit9 = 17621;
constexpr int ad_voreling_melee = 17622;
constexpr int ad_voreling_bite1 = 17623;
constexpr int ad_voreling_bite2 = 17624;
constexpr int ad_voreling_bite3 = 17625;
constexpr int ad_voreling_bite4 = 17626;
constexpr int ad_voreling_bite5 = 17627;
constexpr int ad_voreling_bite6 = 17628;
constexpr int ad_voreling_bite7 = 17629;
constexpr int ad_Voreling_JumpTouch = 17630;
constexpr int ad_voreling_leap1 = 17631;
constexpr int ad_voreling_leap2 = 17632;
constexpr int ad_voreling_leap3 = 17633;
constexpr int ad_voreling_leap4 = 17634;
constexpr int ad_voreling_leap5 = 17635;
constexpr int ad_voreling_leap6 = 17636;
constexpr int ad_voreling_leap7 = 17637;
constexpr int ad_voreling_leap8 = 17638;
constexpr int ad_voreling_leap9 = 17639;
constexpr int ad_voreling_idleup1 = 17640;
constexpr int ad_voreling_idleup2 = 17641;
constexpr int ad_voreling_idleup3 = 17642;
constexpr int ad_voreling_idleup4 = 17643;
constexpr int ad_voreling_idleup5 = 17644;
constexpr int ad_voreling_idleup6 = 17645;
constexpr int ad_voreling_droptouch = 17646;
constexpr int ad_voreling_drop1 = 17647;
constexpr int ad_voreling_drop2 = 17648;
constexpr int ad_voreling_drop3 = 17649;
constexpr int ad_voreling_drop4 = 17650;
constexpr int ad_voreling_drop5 = 17651;
constexpr int ad_voreling_wakeup = 17652;
constexpr int ad_voreling_growangle = 17653;
constexpr int ad_voreling_grow1 = 17654;
constexpr int ad_voreling_grow2 = 17655;
constexpr int ad_voreling_grow3 = 17656;
constexpr int ad_voreling_grow4 = 17657;
constexpr int ad_voreling_grow5 = 17658;
constexpr int ad_voreling_grow6 = 17659;
constexpr int ad_voreling_grow7 = 17660;
constexpr int ad_voreling_grow8 = 17661;
constexpr int ad_voreling_grow9 = 17662;
constexpr int ad_voreling_grow10 = 17663;
constexpr int ad_voreling_grow = 17664;
constexpr int ad_voreling_pain1 = 17665;
constexpr int ad_voreling_pain2 = 17666;
constexpr int ad_voreling_pain = 17667;
constexpr int ad_voreling_die1 = 17668;
constexpr int ad_voreling_die2 = 17669;
constexpr int ad_voreling_die3 = 17670;
constexpr int ad_voreling_die4 = 17671;
constexpr int ad_voreling_die5 = 17672;
constexpr int ad_voreling_die6 = 17673;
constexpr int ad_voreling_dieB1 = 17674;
constexpr int ad_voreling_dieB2 = 17675;
constexpr int ad_voreling_dieB3 = 17676;
constexpr int ad_voreling_dieB4 = 17677;
constexpr int ad_voreling_dieB5 = 17678;
constexpr int ad_voreling_dieB6 = 17679;
constexpr int ad_voreling_dieB7 = 17680;
constexpr int ad_voreling_die = 17681;
constexpr int ad_monster_voreling = 17682;
constexpr int ad_monster_shalrathminion = 17683;
constexpr int ad_setup_voreling = 17684;
constexpr int ad_minion_voreling = 17685;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_voreling {57081}; // "monster_voreling"
constexpr game::StrImm progs_gib_voreleg_mdl {69610}; // "progs/gib_voreleg.mdl"
constexpr game::StrImm progs_gib_vorelegp_mdl {69608}; // "progs/gib_vorelegp.mdl"
constexpr game::StrImm progs_mon_voreling_mdl {69609}; // "progs/mon_voreling.mdl"
constexpr game::StrImm progs_mon_vorelingp_mdl {69607}; // "progs/mon_vorelingp.mdl"
constexpr game::StrImm voreling_attackmunch_wav {69604}; // "voreling/attackmunch.wav"
constexpr game::StrImm voreling_attacktear_wav {69605}; // "voreling/attacktear.wav"
constexpr game::StrImm voreling_death_wav {69606}; // "voreling/death.wav"
constexpr game::StrImm voreling_hiss2_wav {69603}; // "voreling/hiss2.wav"
constexpr game::StrImm voreling_idle_wav {69611}; // "voreling/idle.wav"
constexpr game::StrImm voreling_jumpland_wav {69613}; // "voreling/jumpland.wav"
constexpr game::StrImm voreling_miss_wav {67640}; // "voreling/miss.wav"
constexpr game::StrImm voreling_pain_wav {69612}; // "voreling/pain.wav"
constexpr game::StrImm voreling_sight_wav {69614}; // "voreling/sight.wav"
constexpr game::StrImm was_nibbled_by_a_voreling_nl {69615}; // " was nibbled by a Voreling\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_voreling.qc:40
void ad_voreling_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle1);
	// void() ad_voreling_idle1 =[ $idle1, ad_voreling_idle2 ] {ad_monster_idle_sound();ad_ai_stand();};
	game::self ().state (0.0f, G->ad_voreling_idle2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:41
void ad_voreling_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle2);
	// void() ad_voreling_idle2 =[ $idle2, ad_voreling_idle3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_voreling_idle3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:42
void ad_voreling_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle3);
	// void() ad_voreling_idle3 =[ $idle3, ad_voreling_idle4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_voreling_idle4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:43
void ad_voreling_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle4);
	// void() ad_voreling_idle4 =[ $idle4, ad_voreling_idle5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_voreling_idle5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:44
void ad_voreling_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle5);
	// void() ad_voreling_idle5 =[ $idle5, ad_voreling_idle6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_voreling_idle6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:45
void ad_voreling_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle6);
	// void() ad_voreling_idle6 =[ $idle6, ad_voreling_idle7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_voreling_idle7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:46
void ad_voreling_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle7);
	// void() ad_voreling_idle7 =[ $idle7, ad_voreling_idle8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_voreling_idle8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:47
void ad_voreling_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle8);
	// void() ad_voreling_idle8 =[ $idle8, ad_voreling_idle9 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_voreling_idle9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:48
void ad_voreling_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle9);
	// void() ad_voreling_idle9 =[ $idle9, ad_voreling_idle10 ] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_voreling_idle10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:49
void ad_voreling_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle10);
	// void() ad_voreling_idle10 =[ $idle10,ad_voreling_idle11 ] {ad_ai_stand();};
	game::self ().state (9.0f, G->ad_voreling_idle11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:50
void ad_voreling_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle11);
	// void() ad_voreling_idle11 =[ $idle11,ad_voreling_idle12 ] {ad_ai_stand();};
	game::self ().state (10.0f, G->ad_voreling_idle12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:51
void ad_voreling_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle12);
	// void() ad_voreling_idle12 =[ $idle12,ad_voreling_idle13 ] {ad_ai_stand();};
	game::self ().state (11.0f, G->ad_voreling_idle13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:52
void ad_voreling_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idle13);
	// void() ad_voreling_idle13 =[ $idle13,ad_voreling_idle1 ] {ad_ai_stand();};
	game::self ().state (12.0f, G->ad_voreling_idle1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:55
void ad_voreling_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk1);
	// void() ad_voreling_walk1 =[ $walk1, ad_voreling_walk2 ] {ad_monster_idle_sound();ad_ai_walk(4);};
	game::self ().state (34.0f, G->ad_voreling_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_voreling.qc:56
void ad_voreling_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk2);
	// void() ad_voreling_walk2 =[ $walk2, ad_voreling_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	game::self ().state (35.0f, G->ad_voreling_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_voreling.qc:57
void ad_voreling_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk3);
	// void() ad_voreling_walk3 =[ $walk3, ad_voreling_walk4 ] {ad_ai_walk(4);};
	game::self ().state (36.0f, G->ad_voreling_walk4);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_voreling.qc:58
void ad_voreling_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk4);
	// void() ad_voreling_walk4 =[ $walk4, ad_voreling_walk5 ] {ad_ai_walk(5);};
	game::self ().state (37.0f, G->ad_voreling_walk5);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_voreling.qc:59
void ad_voreling_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_walk5);
	// void() ad_voreling_walk5 =[ $walk5, ad_voreling_walk1 ] {ad_ai_walk(5);};
	game::self ().state (38.0f, G->ad_voreling_walk1);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_voreling.qc:63
void ad_voreling_runpause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runpause);
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.jump_flag < time) self.ad_th_run();
	if (E (G->self)->jump_flag < G->time)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->cVR_OffHand);
	game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) self.ad_th_run();
	if (E (G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_voreling.qc:75
void ad_voreling_runp1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp1);
	// void() ad_voreling_runp1 =[ $idle1, ad_voreling_runp2 ] {ad_voreling_runpause();};
	game::self ().state (0.0f, G->ad_voreling_runp2);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:76
void ad_voreling_runp2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp2);
	// void() ad_voreling_runp2 =[ $idle2, ad_voreling_runp3 ] {ad_voreling_runpause();};
	game::self ().state (1.0f, G->ad_voreling_runp3);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:77
void ad_voreling_runp3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp3);
	// void() ad_voreling_runp3 =[ $idle3, ad_voreling_runp4 ] {ad_voreling_runpause();};
	game::self ().state (2.0f, G->ad_voreling_runp4);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:78
void ad_voreling_runp4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp4);
	// void() ad_voreling_runp4 =[ $idle4, ad_voreling_runp5 ] {ad_voreling_runpause();};
	game::self ().state (3.0f, G->ad_voreling_runp5);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:79
void ad_voreling_runp5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp5);
	// void() ad_voreling_runp5 =[ $idle5, ad_voreling_runp6 ] {ad_voreling_runpause();};
	game::self ().state (4.0f, G->ad_voreling_runp6);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:80
void ad_voreling_runp6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp6);
	// void() ad_voreling_runp6 =[ $idle6, ad_voreling_runp7 ] {ad_voreling_runpause();};
	game::self ().state (5.0f, G->ad_voreling_runp7);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:81
void ad_voreling_runp7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp7);
	// void() ad_voreling_runp7 =[ $idle7, ad_voreling_runp8 ] {ad_voreling_runpause();};
	game::self ().state (6.0f, G->ad_voreling_runp8);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:82
void ad_voreling_runp8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp8);
	// void() ad_voreling_runp8 =[ $idle8, ad_voreling_runp9 ] {ad_voreling_runpause();};
	game::self ().state (7.0f, G->ad_voreling_runp9);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:83
void ad_voreling_runp9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp9);
	// void() ad_voreling_runp9 =[ $idle9, ad_voreling_runp10 ] {ad_voreling_runpause();};
	game::self ().state (8.0f, G->ad_voreling_runp10);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:84
void ad_voreling_runp10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp10);
	// void() ad_voreling_runp10 =[ $idle10,ad_voreling_runp11 ] {ad_voreling_runpause();};
	game::self ().state (9.0f, G->ad_voreling_runp11);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:85
void ad_voreling_runp11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp11);
	// void() ad_voreling_runp11 =[ $idle11,ad_voreling_runp12 ] {ad_voreling_runpause();};
	game::self ().state (10.0f, G->ad_voreling_runp12);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:86
void ad_voreling_runp12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp12);
	// void() ad_voreling_runp12 =[ $idle12,ad_voreling_runp13 ] {ad_voreling_runpause();};
	game::self ().state (11.0f, G->ad_voreling_runp13);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:87
void ad_voreling_runp13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_runp13);
	// void() ad_voreling_runp13 =[ $idle13,ad_voreling_runp1 ] {ad_voreling_runpause();};
	game::self ().state (12.0f, G->ad_voreling_runp1);
	qc::ad_voreling_runpause ();
}

// ad/ad_mon_voreling.qc:91
void ad_voreling_checkpause (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_checkpause);
	int t0, t1;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.ad_movespeed = self.ad_movespeed + 1;
	t1 = QCPP_ADDRESS (G->self, fld::ad_movespeed, 586923);
	QCPP_STOREP (t1, QI (E (G->self)->ad_movespeed + 1.0f));
	// ad_ai_run(ad_dist + self.ad_movespeed);
	qc::ad_ai_run (ad_dist + E (G->self)->ad_movespeed);
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) return; // Too close
	if (E (G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		return;
	}
	// if (self.ad_movespeed > 7 && random() < 0.2) {
	t0 = QI (E (G->self)->ad_movespeed > 7.0f);
	if (t0)
	{
		t1 = QI (qbi::random () < 0.200000003f);
	}
	if (QF (t0) && QF (t1))
	{
		// self.jump_flag = time + random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::jump_flag, G->time + F (OFS_RETURN));
		// self.think = ad_voreling_runp1;
		game::self ().set (&qfields::think, G->ad_voreling_runp1);
	}
	// };
}

// ad/ad_mon_voreling.qc:110
void ad_voreling_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run1);
	// void() ad_voreling_run1 =[ $run1, ad_voreling_run2 ] {self.ad_movespeed = 0;
	game::self ().state (39.0f, G->ad_voreling_run2);
	game::self ().set (&qfields::ad_movespeed, 0.0f);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	// ad_voreling_checkpause(8);
	qc::ad_voreling_checkpause (8.0f);
	// ad_ai_resetangles();
	qc::ad_ai_resetangles (game::self ());
	// };
}

// ad/ad_mon_voreling.qc:117
void ad_voreling_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run2);
	// void() ad_voreling_run2 =[ $run2, ad_voreling_run3 ] {ad_monster_footstep(ad_FALSE); ad_voreling_checkpause(6);};
	game::self ().state (40.0f, G->ad_voreling_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_voreling_checkpause (6.0f);
}

// ad/ad_mon_voreling.qc:118
void ad_voreling_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run3);
	// void() ad_voreling_run3 =[ $run3, ad_voreling_run4 ] {ad_voreling_checkpause(8);};
	game::self ().state (41.0f, G->ad_voreling_run4);
	qc::ad_voreling_checkpause (8.0f);
}

// ad/ad_mon_voreling.qc:119
void ad_voreling_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run4);
	// void() ad_voreling_run4 =[ $run4, ad_voreling_run5 ] {ad_voreling_checkpause(10);};
	game::self ().state (42.0f, G->ad_voreling_run5);
	qc::ad_voreling_checkpause (10.0f);
}

// ad/ad_mon_voreling.qc:120
void ad_voreling_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run5);
	// void() ad_voreling_run5 =[ $run1, ad_voreling_run6 ] {ad_voreling_checkpause(8);};
	game::self ().state (39.0f, G->ad_voreling_run6);
	qc::ad_voreling_checkpause (8.0f);
}

// ad/ad_mon_voreling.qc:121
void ad_voreling_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run6);
	// void() ad_voreling_run6 =[ $run2, ad_voreling_run7 ] {ad_monster_footstep(ad_FALSE); ad_voreling_checkpause(6);};
	game::self ().state (40.0f, G->ad_voreling_run7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_voreling_checkpause (6.0f);
}

// ad/ad_mon_voreling.qc:122
void ad_voreling_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run7);
	// void() ad_voreling_run7 =[ $run3, ad_voreling_run8 ] {ad_voreling_checkpause(8);};
	game::self ().state (41.0f, G->ad_voreling_run8);
	qc::ad_voreling_checkpause (8.0f);
}

// ad/ad_mon_voreling.qc:123
void ad_voreling_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_run8);
	// void() ad_voreling_run8 =[ $run4, ad_voreling_run1 ] {ad_voreling_checkpause(10);};
	game::self ().state (42.0f, G->ad_voreling_run1);
	qc::ad_voreling_checkpause (10.0f);
}

// ad/ad_mon_voreling.qc:126
void ad_voreling_slide1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide1);
	// void() ad_voreling_slide1 =[ $walk1,  ad_voreling_slide2 ] {ad_ai_run_slide(6); ad_monster_idle_sound();};
	self.state (34.0f, G->ad_voreling_slide2);
	qc::ad_ai_run_slide (self, 6.0f);
	qc::ad_monster_idle_sound (self);
}

// ad/ad_mon_voreling.qc:127
void ad_voreling_slide2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide2);
	// void() ad_voreling_slide2 =[ $walk2,  ad_voreling_slide3 ] {ad_ai_run_slide(4);};
	self.state (35.0f, G->ad_voreling_slide3);
	qc::ad_ai_run_slide (self, 4.0f);
}

// ad/ad_mon_voreling.qc:128
void ad_voreling_slide3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide3);
	// void() ad_voreling_slide3 =[ $walk3,  ad_voreling_slide4 ] {ad_ai_run_slide(6);};
	self.state (36.0f, G->ad_voreling_slide4);
	qc::ad_ai_run_slide (self, 6.0f);
}

// ad/ad_mon_voreling.qc:129
void ad_voreling_slide4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide4);
	// void() ad_voreling_slide4 =[ $walk4,  ad_voreling_slide5 ] {ad_ai_run_slide(4);};
	self.state (37.0f, G->ad_voreling_slide5);
	qc::ad_ai_run_slide (self, 4.0f);
}

// ad/ad_mon_voreling.qc:130
void ad_voreling_slide5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_slide5);
	// void() ad_voreling_slide5 =[ $walk5,  ad_voreling_run1 ] {ad_ai_run(4);};
	game::self ().state (38.0f, G->ad_voreling_run1);
	qc::ad_ai_run (4.0f);
}

// ad/ad_mon_voreling.qc:136
void ad_voreling_spitacid (Ent self, float ad_sideang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spitacid);
	glm::vec3 ad_org, ad_ang, ad_dir, ad_avel, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// if (ad_sideang < 0) sound (self, ad_CHAN_WEAPON, "voreling/hiss2.wav", 1, ad_ATTN_NORM);
	if (ad_sideang < 0.0f)
	{
		qc::sound (self, G->TRUE_, qstr::voreling_hiss2_wav, 1.0f, G->TRUE_);
	}
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_ang = vectoangles(self.enemy.origin - ad_org);
	ad_ang = bi::vectoangles (E (self->enemy)->origin - ad_org);
	// ad_ang_x = -self.ad_attack_elev; // Negative = upwards angle
	ad_ang.x = 0.0f - self->ad_attack_elev;
	// makevectors (ad_ang);
	bi::makevectors (ad_ang);
	// ad_dir = (v_forward + v_right * ad_sideang) * ad_SPEED_VORELING;
	ad_dir = (G->v_forward + (G->v_right * ad_sideang)) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_VORE);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_VORE);
	// };
}

// ad/ad_mon_voreling.qc:161
void ad_voreling_spit1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit1);
	// void() ad_voreling_spit1 = [ $pain1, ad_voreling_spit2 ] {ad_ai_face();
	self.state (56.0f, G->ad_voreling_spit2);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_VORELING); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_));
}

// ad/ad_mon_voreling.qc:163
void ad_voreling_spit2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit2);
	// void() ad_voreling_spit2 = [ $pain2, ad_voreling_spit3 ] {ad_ai_face();
	self.state (57.0f, G->ad_voreling_spit3);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_VORELING); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_));
}

// ad/ad_mon_voreling.qc:165
void ad_voreling_spit3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit3);
	// void() ad_voreling_spit3 = [ $bite1, ad_voreling_spit4 ] {ad_ai_face();
	self.state (49.0f, G->ad_voreling_spit4);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_VORELING); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_));
}

// ad/ad_mon_voreling.qc:167
void ad_voreling_spit4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit4);
	bool t0;
	// void() ad_voreling_spit4 = [ $bite2, ad_voreling_spit5 ] {
	self.state (50.0f, G->ad_voreling_spit5);
	// if (VR_AimCone_Wait(ad_voreling_spit4, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_voreling_spit4, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_voreling_spitacid(-0.1);};
	qc::ad_voreling_spitacid (self, -0.100000001f);
}

// ad/ad_mon_voreling.qc:170
void ad_voreling_spit5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit5);
	// void() ad_voreling_spit5 = [ $bite3, ad_voreling_spit6 ] {ad_voreling_spitacid(0);};
	self.state (51.0f, G->ad_voreling_spit6);
	qc::ad_voreling_spitacid (self, 0.0f);
}

// ad/ad_mon_voreling.qc:171
void ad_voreling_spit6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit6);
	// void() ad_voreling_spit6 = [ $bite4, ad_voreling_spit7 ] {ad_voreling_spitacid(0.1);};
	self.state (52.0f, G->ad_voreling_spit7);
	qc::ad_voreling_spitacid (self, 0.100000001f);
}

// ad/ad_mon_voreling.qc:172
void ad_voreling_spit7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit7);
	// void() ad_voreling_spit7 = [ $bite5, ad_voreling_spit8 ] {};
	game::self ().state (53.0f, G->ad_voreling_spit8);
}

// ad/ad_mon_voreling.qc:173
void ad_voreling_spit8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit8);
	// void() ad_voreling_spit8 = [ $bite6, ad_voreling_spit9 ] {};
	game::self ().state (54.0f, G->ad_voreling_spit9);
}

// ad/ad_mon_voreling.qc:174
void ad_voreling_spit9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_spit9);
	// void() ad_voreling_spit9 = [ $bite7, ad_voreling_run1 ] {};
	game::self ().state (55.0f, G->ad_voreling_run1);
}

// ad/ad_mon_voreling.qc:180
void ad_voreling_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_melee);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_charge(10);          // Get closer for extra bite
	qc::ad_ai_charge (game::self (), 10.0f);
	// ad_ai_damagebreakable(10);        // Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEVORELING,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc V
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (587129, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_VOICE, "voreling/attackmunch.wav", ad_TRUE, ad_TRUE);
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::voreling_attackmunch_wav, G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_VOICE, "voreling/attacktear.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::voreling_attacktear_wav, G->TRUE_, G->TRUE_);
		// ad_ldmg = (random() + random() + random()) * 3;
	}
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_voreling.qc:206
void ad_voreling_bite1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite1);
	// void() ad_voreling_bite1 =[ $bite1, ad_voreling_bite2 ] {ad_ai_face();};
	self.state (49.0f, G->ad_voreling_bite2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_voreling.qc:208
void ad_voreling_bite2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite2);
	// void() ad_voreling_bite2 =[ $bite2, ad_voreling_bite3 ] {ad_ai_face();};
	self.state (50.0f, G->ad_voreling_bite3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_voreling.qc:209
void ad_voreling_bite3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite3);
	// void() ad_voreling_bite3 =[ $bite3, ad_voreling_bite4 ] {ad_ai_face();};
	self.state (51.0f, G->ad_voreling_bite4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_voreling.qc:210
void ad_voreling_bite4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite4);
	// void() ad_voreling_bite4 = [ $bite4, ad_voreling_bite5 ] {ad_voreling_melee();};
	game::self ().state (52.0f, G->ad_voreling_bite5);
	qc::ad_voreling_melee ();
}

// ad/ad_mon_voreling.qc:211
void ad_voreling_bite5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite5);
	// void() ad_voreling_bite5 = [ $bite5, ad_voreling_bite6 ] {};
	game::self ().state (53.0f, G->ad_voreling_bite6);
}

// ad/ad_mon_voreling.qc:212
void ad_voreling_bite6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite6);
	float t0, t1;
	// void() ad_voreling_bite6 =[ $bite6, ad_voreling_bite7 ] {
	self.state (54.0f, G->ad_voreling_bite7);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEVORELING,ad_FALSE) && self.enemy.health > 0) self.think = ad_voreling_bite2;};
	t0 = qc::ad_ai_checkmelee (self, G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::think, G->ad_voreling_bite2);
	}
}

// ad/ad_mon_voreling.qc:215
void ad_voreling_bite7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_bite7);
	// void() ad_voreling_bite7 =[ $bite7, ad_voreling_run1 ] {};
	game::self ().state (55.0f, G->ad_voreling_run1);
}

// ad/ad_mon_voreling.qc:221
void ad_Voreling_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Voreling_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health <= 0) return;
	if (E (G->self)->health <= 0.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classgroup != other.ad_classgroup && other.takedamage) {
	t0 = E (G->self)->ad_classgroup != E (G->other)->ad_classgroup;
	if (t0 && E (G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 5 + 5*random();
			t0 = 5.0f * qbi::random ();
			ad_ldmg = 5.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_voreling.qc:257
void ad_voreling_leap1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap1);
	// void() ad_voreling_leap1 =[ $jump1, ad_voreling_leap2 ] {ad_ai_face();
	self.state (43.0f, G->ad_voreling_leap2);
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound (self);
	// };
}

// ad/ad_mon_voreling.qc:261
void ad_voreling_leap2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap2);
	// void() ad_voreling_leap2 =[ $jump2, ad_voreling_leap3 ] {ad_ai_face();};
	self.state (44.0f, G->ad_voreling_leap3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_voreling.qc:262
void ad_voreling_leap3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap3);
	float t0;
	glm::vec3 v0;
	// void() ad_voreling_leap3 =[ $jump3, ad_voreling_leap4 ] {
	self.state (45.0f, G->ad_voreling_leap4);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_Voreling_JumpTouch;
	self.set (&qfields::touch, G->ad_Voreling_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF (self, fld::origin_z, 587297, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_voreling.qc:274
void ad_voreling_leap4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap4);
	// void() ad_voreling_leap4 =[ $jump4, ad_voreling_leap5 ] {};
	game::self ().state (46.0f, G->ad_voreling_leap5);
}

// ad/ad_mon_voreling.qc:275
void ad_voreling_leap5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap5);
	// void() ad_voreling_leap5 =[ $jump5, ad_voreling_leap6 ] {};
	game::self ().state (47.0f, G->ad_voreling_leap6);
}

// ad/ad_mon_voreling.qc:276
void ad_voreling_leap6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap6);
	float t0, t1;
	// void() ad_voreling_leap6 =[ $jump6, ad_voreling_leap7 ] {
	self.state (48.0f, G->ad_voreling_leap7);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random () * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_voreling_leap3;
		self.set (&qfields::think, G->ad_voreling_leap3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_voreling.qc:285
void ad_voreling_leap7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap7);
	// void() ad_voreling_leap7 =[ $jump3, ad_voreling_leap8 ] {ad_monster_footstep(ad_FALSE);};
	self.state (45.0f, G->ad_voreling_leap8);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_voreling.qc:286
void ad_voreling_leap8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap8);
	// void() ad_voreling_leap8 =[ $jump2, ad_voreling_leap9 ] {ad_monster_footstep(ad_FALSE);};
	self.state (44.0f, G->ad_voreling_leap9);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_voreling.qc:287
void ad_voreling_leap9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_leap9);
	// void() ad_voreling_leap9 =[ $jump1, ad_voreling_run1 ] {ad_ai_resetangles();};
	self.state (43.0f, G->ad_voreling_run1);
	qc::ad_ai_resetangles (self);
}

// ad/ad_mon_voreling.qc:292
void ad_voreling_idleup1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup1);
	// void() ad_voreling_idleup1 =[ $idleup1, ad_voreling_idleup2] {ad_monster_idle_sound();ad_ai_stand();};
	game::self ().state (13.0f, G->ad_voreling_idleup2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:293
void ad_voreling_idleup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup2);
	// void() ad_voreling_idleup2 =[ $idleup2, ad_voreling_idleup3] {ad_ai_stand();};
	game::self ().state (14.0f, G->ad_voreling_idleup3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:294
void ad_voreling_idleup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup3);
	// void() ad_voreling_idleup3 =[ $idleup3, ad_voreling_idleup4] {ad_ai_stand();};
	game::self ().state (15.0f, G->ad_voreling_idleup4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:295
void ad_voreling_idleup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup4);
	// void() ad_voreling_idleup4 =[ $idleup4, ad_voreling_idleup5] {ad_ai_stand();};
	game::self ().state (16.0f, G->ad_voreling_idleup5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:296
void ad_voreling_idleup5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup5);
	// void() ad_voreling_idleup5 =[ $idleup5, ad_voreling_idleup6] {ad_ai_stand();};
	game::self ().state (17.0f, G->ad_voreling_idleup6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:297
void ad_voreling_idleup6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_idleup6);
	// void() ad_voreling_idleup6 =[ $idleup6, ad_voreling_idleup1] {ad_ai_stand();};
	game::self ().state (18.0f, G->ad_voreling_idleup1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_voreling.qc:301
void ad_voreling_droptouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_droptouch);
	float t0;
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.flags = self.flags - ad_FL_ONGROUND;
			self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
			// self.origin_z = self.origin_z + 8;
			QSETF (self, fld::origin_z, 587378, self->origin.z + 8.0f);
			// setorigin(self, self.origin); // raise up
			bi::setorigin (self, self->origin);
			// self.ad_attack_timer = time + 1; // reset timer
			self.set (&qfields::ad_attack_timer, G->time + 1.0f);
			// makevectors (self.angles);
			bi::makevectors (self->angles);
			// self.velocity = v_forward * 100 + '0 0 200';
			self.set (&qfields::velocity, (G->v_forward * 100.0f) + glm::vec3 (0.0f, 0.0f, 200.0f));
		}
		// return;
		return;
	}
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// self.view_ofs = '0 0 0';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.view_ofs_z = self.maxs_z*0.5;
	QSETF (self, fld::view_ofs_z, 587405, self->maxs.z * 0.5f);
	// self.touch = ad_SUB_Null;   // No more jump touching
	self.set (&qfields::touch, G->ad_SUB_Null);
	// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and warn other monsters
	qc::ad_FoundHuntTarget (self, G->TRUE_);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_monster_sightsound();
	if ((float)((int)E (self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::ad_monster_sightsound (self);
	}
	// self.ad_th_stand = ad_voreling_idle1;
	self.set (&qfields::ad_th_stand, G->ad_voreling_idle1);
	// self.ad_th_walk = ad_voreling_walk1;
	self.set (&qfields::ad_th_walk, G->ad_voreling_walk1);
	// self.ad_th_run = ad_voreling_run1;
	self.set (&qfields::ad_th_run, G->ad_voreling_run1);
	// self.ad_th_slide = ad_voreling_slide1;
	self.set (&qfields::ad_th_slide, G->ad_voreling_slide1);
	// self.ad_th_melee = ad_voreling_bite1;
	self.set (&qfields::ad_th_melee, G->ad_voreling_bite1);
	// if (self.spawnflags & ad_MON_VORELING_LARGE) self.ad_th_missile = ad_voreling_spit1;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, G->ad_voreling_spit1);
		// else self.ad_th_jump = ad_voreling_leap1;
	}
	else
	{
		self.set (&qfields::ad_th_jump, G->ad_voreling_leap1);
		// if (!self.enemy) self.think = self.ad_th_stand;
	}
	if (!self->enemy)
	{
		self.set (&qfields::think, self->ad_th_stand);
		// else self.think = self.ad_th_run;
	}
	else
	{
		self.set (&qfields::think, self->ad_th_run);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_voreling.qc:348
void ad_voreling_drop1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop1);
	// void() ad_voreling_drop1 =[ $drop1, ad_voreling_drop2 ] {};
	game::self ().state (19.0f, G->ad_voreling_drop2);
}

// ad/ad_mon_voreling.qc:349
void ad_voreling_drop2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop2);
	// void() ad_voreling_drop2 =[ $drop2, ad_voreling_drop3 ] {};
	game::self ().state (20.0f, G->ad_voreling_drop3);
}

// ad/ad_mon_voreling.qc:350
void ad_voreling_drop3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop3);
	// void() ad_voreling_drop3 =[ $drop3, ad_voreling_drop4 ] {};
	game::self ().state (21.0f, G->ad_voreling_drop4);
}

// ad/ad_mon_voreling.qc:351
void ad_voreling_drop4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop4);
	// void() ad_voreling_drop4 =[ $drop4, ad_voreling_drop5 ] {};
	game::self ().state (22.0f, G->ad_voreling_drop5);
}

// ad/ad_mon_voreling.qc:352
void ad_voreling_drop5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_drop5);
	// void() ad_voreling_drop5 =[ $drop5, ad_voreling_drop5 ] {
	self.state (23.0f, G->ad_voreling_drop5);
	// if (self.ad_attack_timer < time || self.velocity_z == 0) ad_voreling_droptouch();
	if (self->ad_attack_timer < G->time || self->velocity.z == 0.0f)
	{
		qc::ad_voreling_droptouch (self);
	}
	// };
}

// ad/ad_mon_voreling.qc:358
void ad_voreling_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_wakeup);
	float t0, t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ad_th_walk = self.ad_th_run = self.ad_th_slide = ad_SUB_Null;
	self.set (&qfields::ad_th_slide, G->ad_SUB_Null);
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_VORELING_CEILING);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	self.set (&qfields::spawnflags, t0);
	// self.flags = ad_FL_MONSTER;   // reset flags
	self.set (&qfields::flags, G->FL_MONSTER_);
	// if (ad_engine == ad_ENG_FITZ) self.origin_z = self.origin_z - 8;
	if (G->ad_engine == G->TRUE_)
	{
		QSETF (self, fld::origin_z, 587489, self->origin.z - 8.0f);
		// else self.origin_z = self.origin_z - 32; // Unstick from ceiling
	}
	else
	{
		QSETF (self, fld::origin_z, 587494, self->origin.z - 32.0f);
		// setorigin(self, self.origin);  // Move down slightly
	}
	bi::setorigin (self, self->origin);
	// self.movetype = ad_MOVETYPE_TOSS;  // Affected by gravity
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_attack_timer = time + 1;  // Stuck timer
	self.set (&qfields::ad_attack_timer, G->time + 1.0f);
	// self.ad_classmove = ad_MON_MOVEWALK;  // Back to walking/running
	self.set (&qfields::ad_classmove, G->TRUE_);
	// self.ad_pain_finished = time + 1.5; // No pain
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// ad_SUB_AttackFinished(2 + random()); // No attacking
	qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
	// makevectors (self.angles);   // Move towards face direction
	bi::makevectors (self->angles);
	// self.velocity = v_forward * 50;  // Slight nudge forward
	self.set (&qfields::velocity, G->v_forward * 50.0f);
	// self.touch = ad_voreling_droptouch; // Touch something?
	self.set (&qfields::touch, G->ad_voreling_droptouch);
	// if (!self.jump_flag)
	if (!QI (self->jump_flag))
	{
		// self.jump_flag = time + 1 + random()*2; // Don't jump straight away
		t0 = G->time + 1.0f;
		t1 = qbi::random () * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::jump_flag, t0);
	}
	// ad_voreling_drop1();      // Turn around, cat tricks!
	qc::ad_voreling_drop1 ();
	// };
}

// ad/ad_mon_voreling.qc:394
void ad_voreling_growangle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_growangle);
	float t0;
	// void() ad_voreling_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = self->angles.y + self->lefty;
	QSETF (self, fld::angles_y, 587534, t0);
}

// ad/ad_mon_voreling.qc:395
void ad_voreling_grow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow1);
	// void() ad_voreling_grow1 = [ $grow1, ad_voreling_grow2 ] {};
	game::self ().state (24.0f, G->ad_voreling_grow2);
}

// ad/ad_mon_voreling.qc:396
void ad_voreling_grow2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow2);
	// void() ad_voreling_grow2 = [ $grow2, ad_voreling_grow3 ] {ad_voreling_growangle();};
	self.state (25.0f, G->ad_voreling_grow3);
	qc::ad_voreling_growangle (self);
}

// ad/ad_mon_voreling.qc:397
void ad_voreling_grow3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow3);
	// void() ad_voreling_grow3 = [ $grow3, ad_voreling_grow4 ] {ad_voreling_growangle();};
	self.state (26.0f, G->ad_voreling_grow4);
	qc::ad_voreling_growangle (self);
}

// ad/ad_mon_voreling.qc:398
void ad_voreling_grow4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow4);
	// void() ad_voreling_grow4 = [ $grow4, ad_voreling_grow5 ] {ad_voreling_growangle();};
	self.state (27.0f, G->ad_voreling_grow5);
	qc::ad_voreling_growangle (self);
}

// ad/ad_mon_voreling.qc:399
void ad_voreling_grow5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow5);
	// void() ad_voreling_grow5 = [ $grow5, ad_voreling_grow6 ] {ad_voreling_growangle();};
	self.state (28.0f, G->ad_voreling_grow6);
	qc::ad_voreling_growangle (self);
}

// ad/ad_mon_voreling.qc:400
void ad_voreling_grow6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow6);
	// void() ad_voreling_grow6 = [ $grow6, ad_voreling_grow7 ] {ad_voreling_growangle();};
	self.state (29.0f, G->ad_voreling_grow7);
	qc::ad_voreling_growangle (self);
}

// ad/ad_mon_voreling.qc:401
void ad_voreling_grow7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow7);
	// void() ad_voreling_grow7 = [ $grow7, ad_voreling_grow8 ] {ad_voreling_growangle();};
	self.state (30.0f, G->ad_voreling_grow8);
	qc::ad_voreling_growangle (self);
}

// ad/ad_mon_voreling.qc:402
void ad_voreling_grow8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow8);
	// void() ad_voreling_grow8 = [ $grow8, ad_voreling_grow9 ] {ad_voreling_growangle();};
	self.state (31.0f, G->ad_voreling_grow9);
	qc::ad_voreling_growangle (self);
}

// ad/ad_mon_voreling.qc:403
void ad_voreling_grow9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow9);
	// void() ad_voreling_grow9 = [ $grow9, ad_voreling_grow10] {ad_voreling_growangle();};
	self.state (32.0f, G->ad_voreling_grow10);
	qc::ad_voreling_growangle (self);
}

// ad/ad_mon_voreling.qc:404
void ad_voreling_grow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow10);
	const Ent self = game::self ();
	float t0;
	// void() ad_voreling_grow10= [ $grow10, ad_voreling_run1 ] {
	self.state (33.0f, G->ad_voreling_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	if (bi::pointcontents (self->origin) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed (G->self, G->self);
		// };
		return;
	}
	// self.angles_y = self.angles_y + self.lefty;
	t0 = self->angles.y + self->lefty;
	QSETF (G->self, fld::angles_y, 587578, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget (self, G->TRUE_);
	// self.ad_th_stand = ad_voreling_idle1;
	self.set (&qfields::ad_th_stand, G->ad_voreling_idle1);
	// self.ad_th_walk = ad_voreling_walk1;
	self.set (&qfields::ad_th_walk, G->ad_voreling_walk1);
	// self.ad_th_run = ad_voreling_run1;
	self.set (&qfields::ad_th_run, G->ad_voreling_run1);
	// self.ad_th_slide = ad_voreling_slide1;
	self.set (&qfields::ad_th_slide, G->ad_voreling_slide1);
	// self.ad_th_melee = ad_voreling_bite1;
	self.set (&qfields::ad_th_melee, G->ad_voreling_bite1);
	// if (self.spawnflags & ad_MON_VORELING_LARGE) self.ad_th_missile = ad_voreling_spit1;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, G->ad_voreling_spit1);
		// };
		return;
	}
	// self.ad_th_jump = ad_voreling_leap1;
	self.set (&qfields::ad_th_jump, G->ad_voreling_leap1);
	// self.ad_th_jumpexit = ad_voreling_leap7;
	self.set (&qfields::ad_th_jumpexit, G->ad_voreling_leap7);
	// };
}

// ad/ad_mon_voreling.qc:433
void ad_voreling_grow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_grow);
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		self.set (&qfields::lefty, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		self.set (&qfields::lefty, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound (self);
	// ad_voreling_grow1();
	qc::ad_voreling_grow1 ();
	// };
}

// ad/ad_mon_voreling.qc:443
void ad_voreling_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_pain1);
	// void() ad_voreling_pain1 =[ $pain1, ad_voreling_pain2 ] {};
	game::self ().state (56.0f, G->ad_voreling_pain2);
}

// ad/ad_mon_voreling.qc:444
void ad_voreling_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_pain2);
	// void() ad_voreling_pain2 =[ $pain2, ad_voreling_run1 ] {};
	game::self ().state (57.0f, G->ad_voreling_run1);
}

// ad/ad_mon_voreling.qc:448
void ad_voreling_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_pain);
	// if (self.spawnflags & ad_MON_VORELING_CEILING) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// ad_voreling_wakeup();
		qc::ad_voreling_wakeup (self);
		// return;
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// if (self.ad_pain_check == 1) ad_voreling_pain1();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_voreling_pain1 ();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.2;
			self.set (&qfields::ad_pain_finished, G->time + 0.200000003f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_voreling_pain1();
			qc::ad_voreling_pain1 ();
		}
		// };
	}
}

// ad/ad_mon_voreling.qc:475
void ad_voreling_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die1);
	// void() ad_voreling_die1 =[ $death1, ad_voreling_die2 ] {};
	game::self ().state (58.0f, G->ad_voreling_die2);
}

// ad/ad_mon_voreling.qc:476
void ad_voreling_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die2);
	// void() ad_voreling_die2 =[ $death2, ad_voreling_die3 ] {ad_monster_check_gib();};
	game::self ().state (59.0f, G->ad_voreling_die3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_voreling.qc:477
void ad_voreling_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die3);
	// void() ad_voreling_die3 =[ $death3, ad_voreling_die4 ] {ad_monster_check_gib();
	game::self ().state (60.0f, G->ad_voreling_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_voreling.qc:479
void ad_voreling_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die4);
	// void() ad_voreling_die4 =[ $death4, ad_voreling_die5 ] {};
	game::self ().state (61.0f, G->ad_voreling_die5);
}

// ad/ad_mon_voreling.qc:480
void ad_voreling_die5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die5);
	// void() ad_voreling_die5 =[ $death5, ad_voreling_die6 ] {ad_monster_death_postcheck();};
	self.state (62.0f, G->ad_voreling_die6);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_voreling.qc:481
void ad_voreling_die6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die6);
	// void() ad_voreling_die6 =[ $death6, ad_voreling_die6 ] {ad_monster_deadbody_check();};
	self.state (63.0f, G->ad_voreling_die6);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_voreling.qc:484
void ad_voreling_dieB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB1);
	// void() ad_voreling_dieB1 =[ $deathB1, ad_voreling_dieB2 ] {};
	game::self ().state (64.0f, G->ad_voreling_dieB2);
}

// ad/ad_mon_voreling.qc:485
void ad_voreling_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB2);
	// void() ad_voreling_dieB2 =[ $deathB2, ad_voreling_dieB3 ] {ad_monster_check_gib();};
	game::self ().state (65.0f, G->ad_voreling_dieB3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_voreling.qc:486
void ad_voreling_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB3);
	// void() ad_voreling_dieB3 =[ $deathB3, ad_voreling_dieB4 ] {ad_monster_check_gib();
	game::self ().state (66.0f, G->ad_voreling_dieB4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_voreling.qc:488
void ad_voreling_dieB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB4);
	// void() ad_voreling_dieB4 =[ $deathB4, ad_voreling_dieB5 ] {};
	game::self ().state (67.0f, G->ad_voreling_dieB5);
}

// ad/ad_mon_voreling.qc:489
void ad_voreling_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB5);
	// void() ad_voreling_dieB5 =[ $deathB5, ad_voreling_dieB6 ] {};
	game::self ().state (68.0f, G->ad_voreling_dieB6);
}

// ad/ad_mon_voreling.qc:490
void ad_voreling_dieB6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB6);
	// void() ad_voreling_dieB6 =[ $deathB6, ad_voreling_dieB7 ] {ad_monster_death_postcheck();};
	self.state (69.0f, G->ad_voreling_dieB7);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_voreling.qc:491
void ad_voreling_dieB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_dieB7);
	// void() ad_voreling_dieB7 =[ $deathB7, ad_voreling_dieB7 ] {ad_monster_deadbody_check();};
	self.state (70.0f, G->ad_voreling_dieB7);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_voreling.qc:495
void ad_voreling_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_voreling_die);
	int t0;
	// self.max_health = ad_MON_NOGIBVELOCITY;
	game::self ().set (&qfields::max_health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// if (self.spawnflags & ad_MON_VORELING_CEILING)
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_gibondeath = ad_TRUE;
		game::self ().set (&qfields::ad_gibondeath, G->TRUE_);
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "voreling/death.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::voreling_death_wav, 1.0f, G->TRUE_);
		// if (random() < 0.6) ad_voreling_die1();
		t0 = QI (qbi::random () < 0.600000024f);
		if (t0)
		{
			qc::ad_voreling_die1 ();
			// };
			return;
		}
		// else ad_voreling_dieB1();
		qc::ad_voreling_dieB1 ();
	}
	// };
}

// ad/ad_mon_voreling.qc:519
void ad_monster_voreling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_voreling);
	const Ent self = game::self ();
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_VORELING_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = "progs/mon_vorelingp.mdl";
		self.set (&qfields::mdl, qstr::progs_mon_vorelingp_mdl);
		// self.ad_gib1mdl = "progs/gib_vorelegp.mdl"; // Single Leg
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_vorelegp_mdl);
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// precache_model (self.ad_gib1mdl);
		bi::precache_model (self->ad_gib1mdl);
		// precache_model (ad_MODEL_PROJ_VORE);   // Spit Projectile
		bi::precache_model (Str (G->ad_MODEL_PROJ_VORE));
	}
	// if (!(self.spawnflags & ad_MON_VORELING_LARGE) ||
	t0 = !(float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	if (!QI (t0))
	{
		// self.ad_classtype == ad_CT_CACHEVORELING) {
		t1 = self->ad_classtype == G->ad_CT_CACHEVORELING;
	}
	if (t0 || t1)
	{
		// self.mdl = "progs/mon_voreling.mdl";
		self.set (&qfields::mdl, qstr::progs_mon_voreling_mdl);
		// self.ad_gib1mdl = "progs/gib_voreleg.mdl";  // Single Leg
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_voreleg_mdl);
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// precache_model (self.ad_gib1mdl);
		bi::precache_model (self->ad_gib1mdl);
	}
	// self.ad_idle_sound = "voreling/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::voreling_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound("voreling/death.wav");
	bi::precache_sound (qstr::voreling_death_wav);
	// self.ad_pain_sound = "voreling/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::voreling_pain_wav);
	// precache_sound(self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound("voreling/miss.wav"); // Spit misses
	bi::precache_sound (qstr::voreling_miss_wav);
	// precache_sound("voreling/hiss2.wav"); // Spit attack
	bi::precache_sound (qstr::voreling_hiss2_wav);
	// precache_sound("voreling/attackmunch.wav");
	bi::precache_sound (qstr::voreling_attackmunch_wav);
	// precache_sound("voreling/attacktear.wav");
	bi::precache_sound (qstr::voreling_attacktear_wav);
	// precache_sound("voreling/jumpland.wav");
	bi::precache_sound (qstr::voreling_jumpland_wav);
	// self.ad_sight_sound = "voreling/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::voreling_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.ad_classtype != ad_CT_CACHEVORELING) ad_setup_voreling();
	if (self->ad_classtype != G->ad_CT_CACHEVORELING)
	{
		qc::ad_setup_voreling ();
	}
	// };
}

// ad/ad_mon_voreling.qc:563
void ad_monster_shalrathminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_shalrathminion);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_CACHEVORELING;
	self.set (&qfields::ad_classtype, G->ad_CT_CACHEVORELING);
	// self.spawnflags = ad_MON_VORELING_LARGE; // Precache both vorelings
	self.set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
	// ad_monster_voreling();
	qc::ad_monster_voreling ();
	// };
}

// ad/ad_mon_voreling.qc:571
void ad_setup_voreling ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_voreling);
	const Ent self = game::self ();
	int t0;
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->TRUE_);
	}
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;    // Always flinch
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;
	self.set (&qfields::ad_steptype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '20 0 0';  // Bite attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3 (20.0f, 0.0f, 0.0f));
	// self.ad_attack_offset = '14 0 8';  // Used by purple voreling, at jaws
	self.set (&qfields::ad_attack_offset, glm::vec3 (14.0f, 0.0f, 8.0f));
	// self.ad_movespeed = 1;     // Can never be a turret
	self.set (&qfields::ad_movespeed, 1.0f);
	// self.ad_poisonous = ad_FALSE;    // Use swamplings if wanting poison
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was nibbled by a Voreling\n";
	self.set (&qfields::ad_deathstring, qstr::was_nibbled_by_a_voreling_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_VorelingCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_VorelingCheckAttack);
	// self.ad_th_pain = ad_voreling_pain;
	self.set (&qfields::ad_th_pain, G->ad_voreling_pain);
	// self.ad_th_die = ad_voreling_die;
	self.set (&qfields::ad_th_die, G->ad_voreling_die);
	// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONVORELING;
	if (!QI (self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONVORELING);
	}
	// self.ad_classgroup = ad_CG_SPIDER;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ad_MON_VORELING_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.health < 1) self.health = 60;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 60.0f);
		}
		// self.ad_gibhealth = -25;
		self.set (&qfields::ad_gibhealth, -25.0f);
		// self.ad_th_missile = ad_voreling_spit1;
		self.set (&qfields::ad_th_missile, G->ad_voreling_spit1);
		// else {
		// if (self.health < 1) self.health = 30;
	}
	else
	{
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 30.0f);
		}
		// self.ad_gibhealth = -20;
		self.set (&qfields::ad_gibhealth, -20.0f);
		// self.ad_th_jump = ad_voreling_leap1;
		self.set (&qfields::ad_th_jump, G->ad_voreling_leap1);
		// self.ad_th_jumpexit = ad_voreling_leap7;
		self.set (&qfields::ad_th_jumpexit, G->ad_voreling_leap7);
		// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '500 0 200';
		t0 = QI (qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f);
		if (t0)
		{
			self.set (&qfields::ad_jumpdist, glm::vec3 (500.0f, 0.0f, 200.0f));
		}
		// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPVORELINGNEAR;
		if (self->ad_jumprange.x <= 0.0f)
		{
			QSETF (G->self, fld::ad_jumprange_x, 587880, G->VR_TD_FROM_);
		}
		// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPVORELINGFAR;
		if (self->ad_jumprange.y <= self->ad_jumprange.x)
		{
			QSETF (G->self, fld::ad_jumprange_y, 587886, G->MAX_CHARMER_DISTANCE_);
		}
		// if (self.ad_dangle) {
	}
	if (self->ad_dangle != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_MON_VORELING_CEILING;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.spawnflags & ad_MON_VORELING_CEILING) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_voreling_idleup1;
		self.set (&qfields::ad_th_walk, G->ad_voreling_idleup1);
		self.set (&qfields::ad_th_stand, G->ad_voreling_idleup1);
		// self.ad_th_run = self.ad_th_slide = ad_voreling_wakeup;
		self.set (&qfields::ad_th_slide, G->ad_voreling_wakeup);
		self.set (&qfields::ad_th_run, G->ad_voreling_wakeup);
		// self.ad_th_melee = self.ad_th_missile = self.ad_th_jump = ad_voreling_wakeup;
		self.set (&qfields::ad_th_jump, G->ad_voreling_wakeup);
		self.set (&qfields::ad_th_missile, G->ad_voreling_wakeup);
		self.set (&qfields::ad_th_melee, G->ad_voreling_wakeup);
		// else if (self.ad_classtype == ad_CT_MINIONVORELING) {
	}
	else if (self->ad_classtype == G->ad_CT_MINIONVORELING)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_voreling_grow;
		self.set (&qfields::ad_th_run, G->ad_voreling_grow);
		self.set (&qfields::ad_th_walk, G->ad_voreling_grow);
		self.set (&qfields::ad_th_stand, G->ad_voreling_grow);
		// self.ad_th_melee = self.ad_th_slide = ad_SUB_Null;
		self.set (&qfields::ad_th_slide, G->ad_SUB_Null);
		self.set (&qfields::ad_th_melee, G->ad_SUB_Null);
		// self.ad_th_missile = self.ad_th_jump = ad_SUB_Null;
		self.set (&qfields::ad_th_jump, G->ad_SUB_Null);
		self.set (&qfields::ad_th_missile, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_voreling_idle1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_voreling_idle1);
		// self.ad_th_walk = ad_voreling_walk1;
		self.set (&qfields::ad_th_walk, G->ad_voreling_walk1);
		// self.ad_th_run = ad_voreling_run1;
		self.set (&qfields::ad_th_run, G->ad_voreling_run1);
		// self.ad_th_melee = ad_voreling_bite1;
		self.set (&qfields::ad_th_melee, G->ad_voreling_bite1);
		// self.ad_th_slide = ad_voreling_slide1;
		self.set (&qfields::ad_th_slide, G->ad_voreling_slide1);
		// ad_monster_start();
	}
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_voreling.qc:655
void ad_minion_voreling (glm::vec3 ad_minion_org, Ent ad_minion_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_voreling);
	const Ent self = game::self ();
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent (self, ad_minion_org) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_update_minioncount(self.owner, 1);  // Update spawn counters
	qc::ad_update_minioncount (self->owner, 1.0f);
	// ad_minion = spawn();
	ad_minion = bi::spawn ().ofs ();
	// ad_minion.classname = "monster_voreling"; // For function searching
	Ent (ad_minion).set (&qfields::classname, qstr::monster_voreling);
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	bi::setorigin (Ent (ad_minion), ad_minion_org);
	// ad_minion.owner = self.owner;    // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, self->owner);
	// self.owner = ad_minion;     // Stop gibs interacting with minion
	self.set (&qfields::owner, Ent (ad_minion));
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONVORELING; // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONVORELING);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, ad_minion_targ);
	// ad_minion.spawnflags = 0;
	Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, G->TRUE_);
	// if (random() < 0.2) ad_minion.spawnflags = ad_MON_VORELING_LARGE;
	t0 = qbi::random () < 0.200000003f;
	if (QI (t0))
	{
		Ent (ad_minion).set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
		// else ad_minion.spawnflags = 0;
	}
	else
	{
		Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
		// if (ad_minion.spawnflags & ad_MON_VORELING_LARGE) {
	}
	if ((float)((int)E (ad_minion)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// ad_minion.mdl = "progs/mon_vorelingp.mdl";  // Purpler horror
		Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_vorelingp_mdl);
		// ad_minion.ad_gib1mdl = "progs/gib_vorelegp.mdl"; // Single Leg
		Ent (ad_minion).set (&qfields::ad_gib1mdl, qstr::progs_gib_vorelegp_mdl);
		// else {
		// ad_minion.mdl = "progs/mon_voreling.mdl";  // Creamy delight
	}
	else
	{
		Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_voreling_mdl);
		// ad_minion.ad_gib1mdl = "progs/gib_voreleg.mdl"; // Single Leg
		Ent (ad_minion).set (&qfields::ad_gib1mdl, qstr::progs_gib_voreleg_mdl);
		// ad_minion.ad_idle_sound = "voreling/idle.wav";
	}
	Ent (ad_minion).set (&qfields::ad_idle_sound, qstr::voreling_idle_wav);
	// ad_minion.ad_sight_sound = "voreling/sight.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, qstr::voreling_sight_wav);
	// ad_minion.ad_pain_sound = "voreling/pain.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, qstr::voreling_pain_wav);
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_voreling;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_voreling);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_voreling_idle1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle1 ();
	QCPP_DONEG ();
}
void ad_voreling_idle2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle2 ();
	QCPP_DONEG ();
}
void ad_voreling_idle3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle3 ();
	QCPP_DONEG ();
}
void ad_voreling_idle4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle4 ();
	QCPP_DONEG ();
}
void ad_voreling_idle5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle5 ();
	QCPP_DONEG ();
}
void ad_voreling_idle6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle6 ();
	QCPP_DONEG ();
}
void ad_voreling_idle7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle7 ();
	QCPP_DONEG ();
}
void ad_voreling_idle8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle8 ();
	QCPP_DONEG ();
}
void ad_voreling_idle9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle9 ();
	QCPP_DONEG ();
}
void ad_voreling_idle10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle10 ();
	QCPP_DONEG ();
}
void ad_voreling_idle11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle11 ();
	QCPP_DONEG ();
}
void ad_voreling_idle12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle12 ();
	QCPP_DONEG ();
}
void ad_voreling_idle13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idle13 ();
	QCPP_DONEG ();
}
void ad_voreling_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_walk1 ();
	QCPP_DONEG ();
}
void ad_voreling_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_walk2 ();
	QCPP_DONEG ();
}
void ad_voreling_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_walk3 ();
	QCPP_DONEG ();
}
void ad_voreling_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_walk4 ();
	QCPP_DONEG ();
}
void ad_voreling_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_walk5 ();
	QCPP_DONEG ();
}
void ad_voreling_runpause ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runpause ();
	QCPP_DONEG ();
}
void ad_voreling_runp1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp1 ();
	QCPP_DONEG ();
}
void ad_voreling_runp2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp2 ();
	QCPP_DONEG ();
}
void ad_voreling_runp3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp3 ();
	QCPP_DONEG ();
}
void ad_voreling_runp4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp4 ();
	QCPP_DONEG ();
}
void ad_voreling_runp5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp5 ();
	QCPP_DONEG ();
}
void ad_voreling_runp6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp6 ();
	QCPP_DONEG ();
}
void ad_voreling_runp7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp7 ();
	QCPP_DONEG ();
}
void ad_voreling_runp8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp8 ();
	QCPP_DONEG ();
}
void ad_voreling_runp9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp9 ();
	QCPP_DONEG ();
}
void ad_voreling_runp10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp10 ();
	QCPP_DONEG ();
}
void ad_voreling_runp11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp11 ();
	QCPP_DONEG ();
}
void ad_voreling_runp12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp12 ();
	QCPP_DONEG ();
}
void ad_voreling_runp13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_runp13 ();
	QCPP_DONEG ();
}
void ad_voreling_checkpause ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_checkpause (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_voreling_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_run1 ();
	QCPP_DONEG ();
}
void ad_voreling_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_run2 ();
	QCPP_DONEG ();
}
void ad_voreling_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_run3 ();
	QCPP_DONEG ();
}
void ad_voreling_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_run4 ();
	QCPP_DONEG ();
}
void ad_voreling_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_run5 ();
	QCPP_DONEG ();
}
void ad_voreling_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_run6 ();
	QCPP_DONEG ();
}
void ad_voreling_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_run7 ();
	QCPP_DONEG ();
}
void ad_voreling_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_run8 ();
	QCPP_DONEG ();
}
void ad_voreling_slide1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_slide1 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_slide2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_slide2 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_slide3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_slide3 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_slide4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_slide4 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_slide5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_slide5 ();
	QCPP_DONEG ();
}
void ad_voreling_spitacid ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spitacid (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_voreling_spit1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spit1 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_spit2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spit2 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_spit3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spit3 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_spit4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spit4 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_spit5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spit5 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_spit6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spit6 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_spit7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spit7 ();
	QCPP_DONEG ();
}
void ad_voreling_spit8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spit8 ();
	QCPP_DONEG ();
}
void ad_voreling_spit9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_spit9 ();
	QCPP_DONEG ();
}
void ad_voreling_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_melee ();
	QCPP_DONEG ();
}
void ad_voreling_bite1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_bite1 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_bite2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_bite2 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_bite3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_bite3 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_bite4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_bite4 ();
	QCPP_DONEG ();
}
void ad_voreling_bite5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_bite5 ();
	QCPP_DONEG ();
}
void ad_voreling_bite6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_bite6 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_bite7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_bite7 ();
	QCPP_DONEG ();
}
void ad_Voreling_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_Voreling_JumpTouch ();
	QCPP_DONEG ();
}
void ad_voreling_leap1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_leap1 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_leap2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_leap2 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_leap3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_leap3 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_leap4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_leap4 ();
	QCPP_DONEG ();
}
void ad_voreling_leap5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_leap5 ();
	QCPP_DONEG ();
}
void ad_voreling_leap6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_leap6 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_leap7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_leap7 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_leap8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_leap8 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_leap9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_leap9 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_idleup1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idleup1 ();
	QCPP_DONEG ();
}
void ad_voreling_idleup2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idleup2 ();
	QCPP_DONEG ();
}
void ad_voreling_idleup3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idleup3 ();
	QCPP_DONEG ();
}
void ad_voreling_idleup4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idleup4 ();
	QCPP_DONEG ();
}
void ad_voreling_idleup5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idleup5 ();
	QCPP_DONEG ();
}
void ad_voreling_idleup6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_idleup6 ();
	QCPP_DONEG ();
}
void ad_voreling_droptouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_droptouch (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_drop1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_drop1 ();
	QCPP_DONEG ();
}
void ad_voreling_drop2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_drop2 ();
	QCPP_DONEG ();
}
void ad_voreling_drop3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_drop3 ();
	QCPP_DONEG ();
}
void ad_voreling_drop4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_drop4 ();
	QCPP_DONEG ();
}
void ad_voreling_drop5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_drop5 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_growangle ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_growangle (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_grow1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow1 ();
	QCPP_DONEG ();
}
void ad_voreling_grow2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow2 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_grow3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow3 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_grow4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow4 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_grow5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow5 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_grow6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow6 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_grow7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow7 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_grow8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow8 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_grow9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow9 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_grow10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow10 ();
	QCPP_DONEG ();
}
void ad_voreling_grow ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_grow (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_pain1 ();
	QCPP_DONEG ();
}
void ad_voreling_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_pain2 ();
	QCPP_DONEG ();
}
void ad_voreling_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_voreling_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_die1 ();
	QCPP_DONEG ();
}
void ad_voreling_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_die2 ();
	QCPP_DONEG ();
}
void ad_voreling_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_die3 ();
	QCPP_DONEG ();
}
void ad_voreling_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_die4 ();
	QCPP_DONEG ();
}
void ad_voreling_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_die5 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_die6 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_dieB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_dieB1 ();
	QCPP_DONEG ();
}
void ad_voreling_dieB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_dieB2 ();
	QCPP_DONEG ();
}
void ad_voreling_dieB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_dieB3 ();
	QCPP_DONEG ();
}
void ad_voreling_dieB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_dieB4 ();
	QCPP_DONEG ();
}
void ad_voreling_dieB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_dieB5 ();
	QCPP_DONEG ();
}
void ad_voreling_dieB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_dieB6 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_dieB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_dieB7 (game::self ());
	QCPP_DONEG ();
}
void ad_voreling_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_voreling_die ();
	QCPP_DONEG ();
}
void ad_monster_voreling ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_voreling ();
	QCPP_DONEG ();
}
void ad_monster_shalrathminion ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_shalrathminion ();
	QCPP_DONEG ();
}
void ad_setup_voreling ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_voreling ();
	QCPP_DONEG ();
}
void ad_minion_voreling ()
{
	float* const qg = qcvm->globals;
	qc::ad_minion_voreling (QV (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct
