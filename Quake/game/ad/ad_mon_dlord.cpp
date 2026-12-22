// ad_mon_dlord.cpp -- the game code of QuakeC's ad/ad_mon_dlord.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dlord.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dlord.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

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
constexpr int ad_dlord_shieldon = 14473;
constexpr int ad_dlord_shieldoff = 14474;
constexpr int ad_dlord_stand1 = 14475;
constexpr int ad_dlord_stand2 = 14476;
constexpr int ad_dlord_stand3 = 14477;
constexpr int ad_dlord_stand4 = 14478;
constexpr int ad_dlord_stand5 = 14479;
constexpr int ad_dlord_stand6 = 14480;
constexpr int ad_dlord_stand7 = 14481;
constexpr int ad_dlord_stand8 = 14482;
constexpr int ad_dlord_stand9 = 14483;
constexpr int ad_dlord_walk1 = 14484;
constexpr int ad_dlord_walk2 = 14485;
constexpr int ad_dlord_walk3 = 14486;
constexpr int ad_dlord_walk4 = 14487;
constexpr int ad_dlord_walk5 = 14488;
constexpr int ad_dlord_walk6 = 14489;
constexpr int ad_dlord_walk7 = 14490;
constexpr int ad_dlord_walk8 = 14491;
constexpr int ad_dlord_walk9 = 14492;
constexpr int ad_dlord_walk10 = 14493;
constexpr int ad_dlord_walk11 = 14494;
constexpr int ad_dlord_walk12 = 14495;
constexpr int ad_dlord_walk13 = 14496;
constexpr int ad_dlord_walk14 = 14497;
constexpr int ad_dlord_walk15 = 14498;
constexpr int ad_dlord_walk16 = 14499;
constexpr int ad_dlord_walk17 = 14500;
constexpr int ad_dlord_walk18 = 14501;
constexpr int ad_dlord_walk19 = 14502;
constexpr int ad_dlord_walk20 = 14503;
constexpr int ad_dlord_run = 14504;
constexpr int ad_dlord_slow1 = 14505;
constexpr int ad_dlord_slow2 = 14506;
constexpr int ad_dlord_slow3 = 14507;
constexpr int ad_dlord_slow4 = 14508;
constexpr int ad_dlord_slow5 = 14509;
constexpr int ad_dlord_slow6 = 14510;
constexpr int ad_dlord_slow7 = 14511;
constexpr int ad_dlord_slow8 = 14512;
constexpr int ad_dlord_slow9 = 14513;
constexpr int ad_dlord_slow10 = 14514;
constexpr int ad_dlord_slow11 = 14515;
constexpr int ad_dlord_slow12 = 14516;
constexpr int ad_dlord_slow13 = 14517;
constexpr int ad_dlord_slow14 = 14518;
constexpr int ad_dlord_slow15 = 14519;
constexpr int ad_dlord_slow16 = 14520;
constexpr int ad_dlord_slow17 = 14521;
constexpr int ad_dlord_slow18 = 14522;
constexpr int ad_dlord_slow19 = 14523;
constexpr int ad_dlord_slow20 = 14524;
constexpr int ad_dlord_fast1 = 14525;
constexpr int ad_dlord_fast2 = 14526;
constexpr int ad_dlord_fast3 = 14527;
constexpr int ad_dlord_fast4 = 14528;
constexpr int ad_dlord_fast5 = 14529;
constexpr int ad_dlord_fast6 = 14530;
constexpr int ad_dlord_fast7 = 14531;
constexpr int ad_dlord_fast8 = 14532;
constexpr int ad_dlord_lightning = 14533;
constexpr int ad_dlord_magica1 = 14534;
constexpr int ad_dlord_magica2 = 14535;
constexpr int ad_dlord_magica3 = 14536;
constexpr int ad_dlord_magica4 = 14537;
constexpr int ad_dlord_magica5 = 14538;
constexpr int ad_dlord_magica6 = 14539;
constexpr int ad_dlord_magica7 = 14540;
constexpr int ad_dlord_magica8 = 14541;
constexpr int ad_dlord_magica9 = 14542;
constexpr int ad_dlord_magica10 = 14543;
constexpr int ad_dlord_magica11 = 14544;
constexpr int ad_dlord_magica12 = 14545;
constexpr int ad_dlord_magica13 = 14546;
constexpr int ad_dlord_magica14 = 14547;
constexpr int ad_dlord_spike_think = 14548;
constexpr int ad_dlord_attackb = 14549;
constexpr int ad_dlord_magicb1 = 14550;
constexpr int ad_dlord_magicb2 = 14551;
constexpr int ad_dlord_magicb3 = 14552;
constexpr int ad_dlord_magicb4 = 14553;
constexpr int ad_dlord_magicb5 = 14554;
constexpr int ad_dlord_magicb6 = 14555;
constexpr int ad_dlord_magicb7 = 14556;
constexpr int ad_dlord_magicb8 = 14557;
constexpr int ad_dlord_magicb9 = 14558;
constexpr int ad_dlord_magicb10 = 14559;
constexpr int ad_dlord_magicb11 = 14560;
constexpr int ad_dlord_magicb12 = 14561;
constexpr int ad_dlord_magicb13 = 14562;
constexpr int ad_dlord_pain1 = 14563;
constexpr int ad_dlord_pain2 = 14564;
constexpr int ad_dlord_pain3 = 14565;
constexpr int ad_dlord_pain4 = 14566;
constexpr int ad_dlord_pain5 = 14567;
constexpr int ad_dlord_pain = 14568;
constexpr int ad_dlord_die1 = 14569;
constexpr int ad_dlord_die2 = 14570;
constexpr int ad_dlord_die3 = 14571;
constexpr int ad_dlord_die4 = 14572;
constexpr int ad_dlord_die5 = 14573;
constexpr int ad_dlord_die6 = 14574;
constexpr int ad_dlord_die7 = 14575;
constexpr int ad_dlord_die8 = 14576;
constexpr int ad_dlord_die9 = 14577;
constexpr int ad_dlord_die10 = 14578;
constexpr int ad_dlord_die11 = 14579;
constexpr int ad_dlord_die12 = 14580;
constexpr int ad_dlord_dieb1 = 14581;
constexpr int ad_dlord_dieb2 = 14582;
constexpr int ad_dlord_dieb3 = 14583;
constexpr int ad_dlord_dieb4 = 14584;
constexpr int ad_dlord_dieb5 = 14585;
constexpr int ad_dlord_dieb6 = 14586;
constexpr int ad_dlord_dieb7 = 14587;
constexpr int ad_dlord_dieb8 = 14588;
constexpr int ad_dlord_dieb9 = 14589;
constexpr int ad_dlord_die = 14590;
constexpr int ad_dlord_sword_sound = 14591;
constexpr int ad_monster_death_lord = 14592;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dlord_death_wav {68982}; // "dlord/death.wav"
constexpr game::StrImm dlord_idle_wav {68979}; // "dlord/idle.wav"
constexpr game::StrImm dlord_pain_wav {68981}; // "dlord/pain.wav"
constexpr game::StrImm dlord_sight_wav {68980}; // "dlord/sight.wav"
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dlord_mdl {68978}; // "progs/h_dlord.mdl"
constexpr game::StrImm progs_mon_dlord_mdl {68977}; // "progs/mon_dlord.mdl"
constexpr game::StrImm progs_w_hknightsword_mdl {68718}; // "progs/w_hknightsword.mdl"
constexpr game::StrImm was_executed_by_a_death_lord {68983}; // " was executed by a Death Lord\n"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_dlord.qc:84
void ad_dlord_shieldon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_shieldon);
	// self.effects = ad_EF_BRIGHTFIELD; // Glowing yellow particle effect
	self.set (&qfields::effects, G->TRUE_);
	// self.takedamage = ad_DAMAGE_YES; // Grenades bounce off
	self.set (&qfields::takedamage, G->TRUE_);
	// self.ad_bouncegrenade = ad_TRUE;  // Warning to other monsters
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// self.ad_resist_shells = self.ad_resist_nails = 0.5;
	self.set (&qfields::ad_resist_nails, 0.5f);
	self.set (&qfields::ad_resist_shells, 0.5f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0.5;
	self.set (&qfields::ad_resist_cells, 0.5f);
	self.set (&qfields::ad_resist_rockets, 0.5f);
	// };
}

// ad/ad_mon_dlord.qc:97
void ad_dlord_shieldoff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_shieldoff);
	// self.effects = ad_FALSE;   // No engine particle effects active
	self.set (&qfields::effects, 0.0f);
	// self.takedamage = ad_DAMAGE_AIM; // Grenades make contact
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_bouncegrenade = ad_FALSE;  // Reset to default
	self.set (&qfields::ad_bouncegrenade, 0.0f);
	// self.ad_reflectlightning = ad_FALSE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, 0.0f);
	// self.ad_reflectplasma = ad_FALSE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, 0.0f);
	// self.ad_reflectnails = ad_FALSE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// };
}

// ad/ad_mon_dlord.qc:109
void ad_dlord_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_stand1);
	// void() ad_dlord_stand1=[ $stand1, ad_dlord_stand2] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (0.0f, G->ad_dlord_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dlord.qc:110
void ad_dlord_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_stand2);
	// void() ad_dlord_stand2=[ $stand2, ad_dlord_stand3] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_dlord_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dlord.qc:111
void ad_dlord_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_stand3);
	// void() ad_dlord_stand3=[ $stand3, ad_dlord_stand4] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_dlord_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dlord.qc:112
void ad_dlord_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_stand4);
	// void() ad_dlord_stand4=[ $stand4, ad_dlord_stand5] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_dlord_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dlord.qc:113
void ad_dlord_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_stand5);
	// void() ad_dlord_stand5=[ $stand5, ad_dlord_stand6] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_dlord_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dlord.qc:114
void ad_dlord_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_stand6);
	// void() ad_dlord_stand6=[ $stand6, ad_dlord_stand7] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_dlord_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dlord.qc:115
void ad_dlord_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_stand7);
	// void() ad_dlord_stand7=[ $stand7, ad_dlord_stand8] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_dlord_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dlord.qc:116
void ad_dlord_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_stand8);
	// void() ad_dlord_stand8=[ $stand8, ad_dlord_stand9] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_dlord_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dlord.qc:117
void ad_dlord_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_stand9);
	// void() ad_dlord_stand9=[ $stand9, ad_dlord_stand1] {ad_ai_stand();};
	game::self ().state (8.0f, G->ad_dlord_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dlord.qc:120
void ad_dlord_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk1);
	// void() ad_dlord_walk1 =[ $walk1, ad_dlord_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	game::self ().state (9.0f, G->ad_dlord_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dlord.qc:121
void ad_dlord_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk2);
	// void() ad_dlord_walk2 =[ $walk2, ad_dlord_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	game::self ().state (10.0f, G->ad_dlord_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dlord.qc:122
void ad_dlord_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk3);
	// void() ad_dlord_walk3 =[ $walk3, ad_dlord_walk4 ] {ad_ai_walk(5);};
	game::self ().state (11.0f, G->ad_dlord_walk4);
	qc::ad_ai_walk (5.0f);
}

// ad/ad_mon_dlord.qc:123
void ad_dlord_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk4);
	// void() ad_dlord_walk4 =[ $walk4, ad_dlord_walk5 ] {ad_ai_walk(4);};
	game::self ().state (12.0f, G->ad_dlord_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dlord.qc:124
void ad_dlord_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk5);
	// void() ad_dlord_walk5 =[ $walk5, ad_dlord_walk6 ] {ad_ai_walk(4);};
	game::self ().state (13.0f, G->ad_dlord_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dlord.qc:125
void ad_dlord_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk6);
	// void() ad_dlord_walk6 =[ $walk6, ad_dlord_walk7 ] {ad_ai_walk(2);};
	game::self ().state (14.0f, G->ad_dlord_walk7);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dlord.qc:126
void ad_dlord_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk7);
	// void() ad_dlord_walk7 =[ $walk7, ad_dlord_walk8 ] {ad_ai_walk(2);};
	game::self ().state (15.0f, G->ad_dlord_walk8);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dlord.qc:127
void ad_dlord_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk8);
	// void() ad_dlord_walk8 =[ $walk8, ad_dlord_walk9 ] {ad_ai_walk(3);};
	game::self ().state (16.0f, G->ad_dlord_walk9);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dlord.qc:128
void ad_dlord_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk9);
	// void() ad_dlord_walk9 =[ $walk9, ad_dlord_walk10] {ad_ai_walk(3);};
	game::self ().state (17.0f, G->ad_dlord_walk10);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dlord.qc:129
void ad_dlord_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk10);
	// void() ad_dlord_walk10=[ $walk10, ad_dlord_walk11] {ad_ai_walk(4);};
	game::self ().state (18.0f, G->ad_dlord_walk11);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dlord.qc:130
void ad_dlord_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk11);
	// void() ad_dlord_walk11=[ $walk11, ad_dlord_walk12] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	game::self ().state (19.0f, G->ad_dlord_walk12);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dlord.qc:131
void ad_dlord_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk12);
	// void() ad_dlord_walk12=[ $walk12, ad_dlord_walk13] {ad_ai_walk(4);};
	game::self ().state (20.0f, G->ad_dlord_walk13);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dlord.qc:132
void ad_dlord_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk13);
	// void() ad_dlord_walk13=[ $walk13, ad_dlord_walk14] {ad_ai_walk(6);};
	game::self ().state (21.0f, G->ad_dlord_walk14);
	qc::ad_ai_walk (6.0f);
}

// ad/ad_mon_dlord.qc:133
void ad_dlord_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk14);
	// void() ad_dlord_walk14=[ $walk14, ad_dlord_walk15] {ad_ai_walk(2);};
	game::self ().state (22.0f, G->ad_dlord_walk15);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dlord.qc:134
void ad_dlord_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk15);
	// void() ad_dlord_walk15=[ $walk15, ad_dlord_walk16] {ad_ai_walk(2);};
	game::self ().state (23.0f, G->ad_dlord_walk16);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dlord.qc:135
void ad_dlord_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk16);
	// void() ad_dlord_walk16=[ $walk16, ad_dlord_walk17] {ad_ai_walk(4);};
	game::self ().state (24.0f, G->ad_dlord_walk17);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_dlord.qc:136
void ad_dlord_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk17);
	// void() ad_dlord_walk17=[ $walk17, ad_dlord_walk18] {ad_ai_walk(3);};
	game::self ().state (25.0f, G->ad_dlord_walk18);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dlord.qc:137
void ad_dlord_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk18);
	// void() ad_dlord_walk18=[ $walk18, ad_dlord_walk19] {ad_ai_walk(3);};
	game::self ().state (26.0f, G->ad_dlord_walk19);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dlord.qc:138
void ad_dlord_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk19);
	// void() ad_dlord_walk19=[ $walk19, ad_dlord_walk20] {ad_ai_walk(3);};
	game::self ().state (27.0f, G->ad_dlord_walk20);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_dlord.qc:139
void ad_dlord_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_walk20);
	// void() ad_dlord_walk20=[ $walk20, ad_dlord_walk1 ] {ad_ai_walk(2);};
	game::self ().state (28.0f, G->ad_dlord_walk1);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dlord.qc:149
void ad_dlord_run (float ad_movespd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_run);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// if (self.ad_walkframe == 1) ad_dlord_shieldon();
	if (E (G->self)->ad_walkframe == 1.0f)
	{
		qc::ad_dlord_shieldon (game::self ());
	}
	// if (self.enemy) {
	if (E (G->self)->enemy)
	{
		// if (self.ad_walkframe > 0 && self.ad_attack_timer < time) {
		t0 = E (G->self)->ad_walkframe > 0.0f;
		if (QI (t0))
		{
			t1 = E (G->self)->ad_attack_timer < G->time;
		}
		if (t0 && t1)
		{
			// self.ad_attack_timer = time + 1 + random();
			t0 = G->time + 1.0f;
			t0 = t0 + qbi::random ();
			game::self ().set (&qfields::ad_attack_timer, t0);
			// ad_enemy_vis = ad_visible(self.enemy);
			G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
			// if (!ad_enemy_vis) self.think = ad_dlord_fast1;
			if (!QI (G->ad_enemy_vis))
			{
				game::self ().set (&qfields::think, G->ad_dlord_fast1);
				// else self.think = ad_dlord_slow1;
			}
			else
			{
				game::self ().set (&qfields::think, G->ad_dlord_slow1);
				// ad_ai_run(ad_movespd);
			}
		}
	}
	qc::ad_ai_run (ad_movespd);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// };
}

// ad/ad_mon_dlord.qc:177
void ad_dlord_slow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow1);
	// void() ad_dlord_slow1 =[ $walk1, ad_dlord_slow2 ] {self.ad_walkframe=0;ad_dlord_run(3);};
	game::self ().state (9.0f, G->ad_dlord_slow2);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_dlord_run (3.0f);
}

// ad/ad_mon_dlord.qc:178
void ad_dlord_slow2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow2);
	// void() ad_dlord_slow2 =[ $walk2, ad_dlord_slow3 ] {ad_monster_footstep(ad_FALSE);ad_dlord_run(7.5);};
	game::self ().state (10.0f, G->ad_dlord_slow3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_dlord_run (7.5f);
}

// ad/ad_mon_dlord.qc:179
void ad_dlord_slow3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow3);
	// void() ad_dlord_slow3 =[ $walk3, ad_dlord_slow4 ] {ad_dlord_run(7.5);};
	game::self ().state (11.0f, G->ad_dlord_slow4);
	qc::ad_dlord_run (7.5f);
}

// ad/ad_mon_dlord.qc:180
void ad_dlord_slow4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow4);
	// void() ad_dlord_slow4 =[ $walk4, ad_dlord_slow5 ] {ad_dlord_run(6);};
	game::self ().state (12.0f, G->ad_dlord_slow5);
	qc::ad_dlord_run (6.0f);
}

// ad/ad_mon_dlord.qc:181
void ad_dlord_slow5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow5);
	// void() ad_dlord_slow5 =[ $walk5, ad_dlord_slow6 ] {ad_dlord_run(6);};
	game::self ().state (13.0f, G->ad_dlord_slow6);
	qc::ad_dlord_run (6.0f);
}

// ad/ad_mon_dlord.qc:182
void ad_dlord_slow6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow6);
	// void() ad_dlord_slow6 =[ $walk6, ad_dlord_slow7 ] {ad_dlord_run(3);};
	game::self ().state (14.0f, G->ad_dlord_slow7);
	qc::ad_dlord_run (3.0f);
}

// ad/ad_mon_dlord.qc:183
void ad_dlord_slow7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow7);
	// void() ad_dlord_slow7 =[ $walk7, ad_dlord_slow8 ] {ad_dlord_run(3);};
	game::self ().state (15.0f, G->ad_dlord_slow8);
	qc::ad_dlord_run (3.0f);
}

// ad/ad_mon_dlord.qc:184
void ad_dlord_slow8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow8);
	// void() ad_dlord_slow8 =[ $walk8, ad_dlord_slow9 ] {ad_dlord_run(4.6);};
	game::self ().state (16.0f, G->ad_dlord_slow9);
	qc::ad_dlord_run (4.5999999f);
}

// ad/ad_mon_dlord.qc:185
void ad_dlord_slow9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow9);
	// void() ad_dlord_slow9 =[ $walk9, ad_dlord_slow10] {ad_dlord_run(4.5);};
	game::self ().state (17.0f, G->ad_dlord_slow10);
	qc::ad_dlord_run (4.5f);
}

// ad/ad_mon_dlord.qc:186
void ad_dlord_slow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow10);
	// void() ad_dlord_slow10=[ $walk10, ad_dlord_slow11] {ad_dlord_run(6);};
	game::self ().state (18.0f, G->ad_dlord_slow11);
	qc::ad_dlord_run (6.0f);
}

// ad/ad_mon_dlord.qc:187
void ad_dlord_slow11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow11);
	// void() ad_dlord_slow11=[ $walk11, ad_dlord_slow12] {ad_monster_footstep(ad_FALSE); ad_dlord_run(4.5);};
	game::self ().state (19.0f, G->ad_dlord_slow12);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_dlord_run (4.5f);
}

// ad/ad_mon_dlord.qc:188
void ad_dlord_slow12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow12);
	// void() ad_dlord_slow12=[ $walk12, ad_dlord_slow13] {ad_dlord_run(6);};
	game::self ().state (20.0f, G->ad_dlord_slow13);
	qc::ad_dlord_run (6.0f);
}

// ad/ad_mon_dlord.qc:189
void ad_dlord_slow13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow13);
	// void() ad_dlord_slow13=[ $walk13, ad_dlord_slow14] {ad_dlord_run(9);};
	game::self ().state (21.0f, G->ad_dlord_slow14);
	qc::ad_dlord_run (9.0f);
}

// ad/ad_mon_dlord.qc:190
void ad_dlord_slow14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow14);
	// void() ad_dlord_slow14=[ $walk14, ad_dlord_slow15] {ad_dlord_run(3);};
	game::self ().state (22.0f, G->ad_dlord_slow15);
	qc::ad_dlord_run (3.0f);
}

// ad/ad_mon_dlord.qc:191
void ad_dlord_slow15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow15);
	// void() ad_dlord_slow15=[ $walk15, ad_dlord_slow16] {ad_dlord_run(3);};
	game::self ().state (23.0f, G->ad_dlord_slow16);
	qc::ad_dlord_run (3.0f);
}

// ad/ad_mon_dlord.qc:192
void ad_dlord_slow16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow16);
	// void() ad_dlord_slow16=[ $walk16, ad_dlord_slow17] {ad_dlord_run(6);};
	game::self ().state (24.0f, G->ad_dlord_slow17);
	qc::ad_dlord_run (6.0f);
}

// ad/ad_mon_dlord.qc:193
void ad_dlord_slow17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow17);
	// void() ad_dlord_slow17=[ $walk17, ad_dlord_slow18] {ad_dlord_run(4.5);};
	game::self ().state (25.0f, G->ad_dlord_slow18);
	qc::ad_dlord_run (4.5f);
}

// ad/ad_mon_dlord.qc:194
void ad_dlord_slow18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow18);
	// void() ad_dlord_slow18=[ $walk18, ad_dlord_slow19] {ad_dlord_run(4.5);};
	game::self ().state (26.0f, G->ad_dlord_slow19);
	qc::ad_dlord_run (4.5f);
}

// ad/ad_mon_dlord.qc:195
void ad_dlord_slow19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow19);
	// void() ad_dlord_slow19=[ $walk19, ad_dlord_slow20] {ad_dlord_run(4.5);};
	game::self ().state (27.0f, G->ad_dlord_slow20);
	qc::ad_dlord_run (4.5f);
}

// ad/ad_mon_dlord.qc:196
void ad_dlord_slow20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_slow20);
	// void() ad_dlord_slow20=[ $walk20, ad_dlord_slow1 ] {ad_dlord_run(3);};
	game::self ().state (28.0f, G->ad_dlord_slow1);
	qc::ad_dlord_run (3.0f);
}

// ad/ad_mon_dlord.qc:200
void ad_dlord_fast1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_fast1);
	// void() ad_dlord_fast1 =[ $run1, ad_dlord_fast2 ] {self.ad_walkframe=0;ad_dlord_run(20);};
	game::self ().state (29.0f, G->ad_dlord_fast2);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_dlord_run (20.0f);
}

// ad/ad_mon_dlord.qc:201
void ad_dlord_fast2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_fast2);
	// void() ad_dlord_fast2 =[ $run2, ad_dlord_fast3 ] {ad_monster_footstep(ad_FALSE); ad_dlord_run(25);};
	game::self ().state (30.0f, G->ad_dlord_fast3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_dlord_run (25.0f);
}

// ad/ad_mon_dlord.qc:202
void ad_dlord_fast3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_fast3);
	// void() ad_dlord_fast3 =[ $run3, ad_dlord_fast4 ] {ad_dlord_run(18);};
	game::self ().state (31.0f, G->ad_dlord_fast4);
	qc::ad_dlord_run (18.0f);
}

// ad/ad_mon_dlord.qc:203
void ad_dlord_fast4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_fast4);
	// void() ad_dlord_fast4 =[ $run4, ad_dlord_fast5 ] {ad_dlord_run(16);};
	game::self ().state (32.0f, G->ad_dlord_fast5);
	qc::ad_dlord_run (16.0f);
}

// ad/ad_mon_dlord.qc:204
void ad_dlord_fast5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_fast5);
	// void() ad_dlord_fast5 =[ $run5, ad_dlord_fast6 ] {ad_dlord_run(14);};
	game::self ().state (33.0f, G->ad_dlord_fast6);
	qc::ad_dlord_run (14.0f);
}

// ad/ad_mon_dlord.qc:205
void ad_dlord_fast6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_fast6);
	// void() ad_dlord_fast6 =[ $run6, ad_dlord_fast7 ] {ad_monster_footstep(ad_FALSE); ad_dlord_run(25);};
	game::self ().state (34.0f, G->ad_dlord_fast7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_dlord_run (25.0f);
}

// ad/ad_mon_dlord.qc:206
void ad_dlord_fast7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_fast7);
	// void() ad_dlord_fast7 =[ $run7, ad_dlord_fast8 ] {ad_dlord_run(21);};
	game::self ().state (35.0f, G->ad_dlord_fast8);
	qc::ad_dlord_run (21.0f);
}

// ad/ad_mon_dlord.qc:207
void ad_dlord_fast8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_fast8);
	// void() ad_dlord_fast8 =[ $run8, ad_dlord_fast1 ] {ad_dlord_run(13);};
	game::self ().state (36.0f, G->ad_dlord_fast1);
	qc::ad_dlord_run (13.0f);
}

// ad/ad_mon_dlord.qc:213
void ad_dlord_lightning (float ad_zoffset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_lightning);
	float t4;
	glm::vec3 ad_org, ad_dir, ad_sword_offset, v0;
	// if (self.health < 1) return; // Alive?
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!self.enemy) return;  // Something to fight?
	if (!E (G->self)->enemy)
	{
		return;
	}
	// ad_ai_damagebreakable(30);   // Damage any breakables
	qc::ad_ai_damagebreakable (30.0f);
	// ad_ai_face();
	qc::ad_ai_face (game::self ());
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// ad_sword_offset = self.ad_attack_offset; ad_sword_offset_z = ad_zoffset;
	ad_sword_offset = E (G->self)->ad_attack_offset;
	ad_sword_offset.z = ad_zoffset;
	// ad_org = self.origin + ad_attack_vector(ad_sword_offset);
	v0 = E (G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_sword_offset);
	// ad_dir = self.enemy.origin + '0 0 16' - ad_org;
	ad_dir = (E (E (G->self)->enemy)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) - ad_org;
	// ad_dir = normalize (ad_dir);
	ad_dir = qbi::normalize (ad_dir);
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->cVR_OffHand);
	game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
	// traceline (ad_org, self.origin + ad_dir*self.ad_enemydist, ad_TRUE, self);
	bi::traceline (ad_org, E (G->self)->origin + (ad_dir * E (G->self)->ad_enemydist), G->TRUE_, G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING1);
	qc::WriteByte (to::everyoneLossy (), G->AID_LAVA_NAILS_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
	// if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE)) {
	t4 = qc::ad_ai_foundbreakable (G->self, G->trace_ent, G->cVR_OffHand) != 0.0f;
	if (QI (t4))
	{
		// ad_T_Damage (trace_ent, self, self, 80, ad_DAMARMOR);
		qc::ad_T_Damage (G->trace_ent, G->self, G->self, 80.0f, G->TRUE_);
		// };
		return;
	}
	// else ad_LightningDamage (ad_org, trace_endpos, self, 5);
	qc::ad_LightningDamage (ad_org, G->trace_endpos, G->self, 5.0f);
	// };
}

// ad/ad_mon_dlord.qc:253
void ad_dlord_magica1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica1);
	// void() ad_dlord_magica1 =[ $magica1, ad_dlord_magica2 ] {ad_ai_face();ad_dlord_shieldoff();};
	self.state (79.0f, G->ad_dlord_magica2);
	qc::ad_ai_face (self);
	qc::ad_dlord_shieldoff (self);
}

// ad/ad_mon_dlord.qc:254
void ad_dlord_magica2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica2);
	// void() ad_dlord_magica2 =[ $magica2, ad_dlord_magica3 ] {ad_ai_face();};
	self.state (80.0f, G->ad_dlord_magica3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dlord.qc:255
void ad_dlord_magica3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica3);
	// void() ad_dlord_magica3 =[ $magica3, ad_dlord_magica4 ] {ad_ai_face();};
	self.state (81.0f, G->ad_dlord_magica4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dlord.qc:256
void ad_dlord_magica4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica4);
	// void() ad_dlord_magica4 =[ $magica4, ad_dlord_magica5 ] {ad_ai_face();};
	self.state (82.0f, G->ad_dlord_magica5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dlord.qc:257
void ad_dlord_magica5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica5);
	// void() ad_dlord_magica5 =[ $magica5, ad_dlord_magica6 ] {ad_ai_face();};
	self.state (83.0f, G->ad_dlord_magica6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dlord.qc:258
void ad_dlord_magica6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica6);
	// void() ad_dlord_magica6 =[ $magica6, ad_dlord_magica7 ] {ad_ai_face();};
	self.state (84.0f, G->ad_dlord_magica7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dlord.qc:259
void ad_dlord_magica7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica7);
	bool t0;
	// void() ad_dlord_magica7 =[ $magica7, ad_dlord_magica8 ] {
	game::self ().state (85.0f, G->ad_dlord_magica8);
	// if (VR_AimCone_Wait(ad_dlord_magica7, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->ad_dlord_magica7, G->TRUE_) != 0.0f;
	if (t0)
	{
		return;
	}
	// sound(self, ad_CHAN_AUTO, "weapons/lstart.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->cVR_OffHand, qstr::weapons_lstart_wav, 1.0f, G->TRUE_);
	// ad_dlord_lightning(40);};
	qc::ad_dlord_lightning (40.0f);
}

// ad/ad_mon_dlord.qc:264
void ad_dlord_magica8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica8);
	// void() ad_dlord_magica8 =[ $magica8, ad_dlord_magica9 ] {ad_dlord_lightning(25);};
	game::self ().state (86.0f, G->ad_dlord_magica9);
	qc::ad_dlord_lightning (25.0f);
}

// ad/ad_mon_dlord.qc:265
void ad_dlord_magica9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica9);
	// void() ad_dlord_magica9 =[ $magica9, ad_dlord_magica10 ] {ad_dlord_lightning(0);};
	game::self ().state (87.0f, G->ad_dlord_magica10);
	qc::ad_dlord_lightning (0.0f);
}

// ad/ad_mon_dlord.qc:266
void ad_dlord_magica10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica10);
	// void() ad_dlord_magica10 =[ $magica10, ad_dlord_magica11 ] {ad_dlord_lightning(-20);};
	game::self ().state (88.0f, G->ad_dlord_magica11);
	qc::ad_dlord_lightning (-20.0f);
}

// ad/ad_mon_dlord.qc:267
void ad_dlord_magica11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica11);
	// void() ad_dlord_magica11 =[ $magica11, ad_dlord_magica12 ] {ad_dlord_lightning(-24);};
	game::self ().state (89.0f, G->ad_dlord_magica12);
	qc::ad_dlord_lightning (-24.0f);
}

// ad/ad_mon_dlord.qc:268
void ad_dlord_magica12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica12);
	// void() ad_dlord_magica12 =[ $magica12, ad_dlord_magica13 ] {if (ad_skill == ad_SKILL_NIGHTMARE) ad_dlord_lightning(-14);};
	game::self ().state (90.0f, G->ad_dlord_magica13);
	if (G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_dlord_lightning (-14.0f);
	}
}

// ad/ad_mon_dlord.qc:269
void ad_dlord_magica13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica13);
	// void() ad_dlord_magica13 =[ $magica13, ad_dlord_magica14 ] {ad_ai_face();};
	self.state (91.0f, G->ad_dlord_magica14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dlord.qc:270
void ad_dlord_magica14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magica14);
	// void() ad_dlord_magica14 =[ $magica14, ad_dlord_slow1 ] {ad_ai_face();};
	self.state (92.0f, G->ad_dlord_slow1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dlord.qc:276
void ad_dlord_spike_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_spike_think);
	glm::vec3 v0;
	// if (self.enemy.health < 1) return;
	if (E (self->enemy)->health < 1.0f)
	{
		return;
	}
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// if (self.count < (5+ad_skill)) {
	if (self->count < (5.0f + G->ad_skill))
	{
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.pos1 = (self.enemy.origin - (self.origin + '0 0 -12')) * 0.6;
		v0 = (E (self->enemy)->origin - (self->origin + glm::vec3 (0.0f, 0.0f, -12.0f))) * 0.600000024f;
		self.set (&qfields::pos1, v0);
		// self.pos2 = self.pos1 + self.velocity * 0.4;
		self.set (&qfields::pos2, self->pos1 + (self->velocity * 0.400000006f));
		// self.ad_pos3 = normalize(self.pos2);
		self.set (&qfields::ad_pos3, qbi::normalize (self->pos2));
		// self.velocity = self.ad_pos3 * self.ad_attack_speed;
		v0 = self->ad_pos3 * self->ad_attack_speed;
		self.set (&qfields::velocity, v0);
		// };
		return;
	}
	// self.nextthink = time + ad_LIFE_PROJECTILE;
	self.set (&qfields::nextthink, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.think = ad_SUB_Remove;
	self.set (&qfields::think, G->ad_SUB_Remove);
	// };
}

// ad/ad_mon_dlord.qc:306
void ad_dlord_attackb (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_attackb);
	float t2;
	int t3;
	glm::vec3 ad_org, ad_dir, ad_offang, v0;
	// self.ad_attack_chance = self.ad_attack_chance + 1;
	self.set (&qfields::ad_attack_chance, self->ad_attack_chance + 1.0f);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::hknight_attack1_wav, 1.0f, G->TRUE_);
	// if (random() < 0.4) self.ad_weaponstate = 0;
	t2 = qbi::random () < 0.400000006f;
	if (QI (t2))
	{
		self.set (&qfields::ad_weaponstate, 0.0f);
		// else {
		// if (random() <= 0.7) self.ad_weaponstate = -1;
	}
	else
	{
		t2 = qbi::random () <= 0.699999988f;
		if (QI (t2))
		{
			self.set (&qfields::ad_weaponstate, -1.0f);
			// else self.ad_weaponstate = 1;
		}
		else
		{
			self.set (&qfields::ad_weaponstate, 1.0f);
			// ad_ai_trackenemy();
		}
	}
	qc::ad_ai_trackenemy (self);
	// ad_offang = vectoangles(self.ad_attack_track - self.origin);
	ad_offang = bi::vectoangles (self->ad_attack_track - self->origin);
	// ad_offang_y = ad_offang_y + (self.ad_weaponstate * 6);
	ad_offang.y = ad_offang.y + (self->ad_weaponstate * 6.0f);
	// makevectors (ad_offang);
	bi::makevectors (ad_offang);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = normalize (v_forward);
	ad_dir = qbi::normalize (G->v_forward);
	// ad_dir_z = 0 - ad_dir_z + (random() - 0.5) * 0.2;
	t2 = 0.0f - ad_dir.z;
	t3 = QI (qbi::random () - 0.5f);
	ad_dir.z = t2 + (QF (t3) * 0.200000003f);
	// self.ad_attack_speed = ad_SPEED_DLORDMISSILE + (ad_skill * ad_SPEED_DLORDSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_CG_OGRE + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_DLORD, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_DLORD, self->ad_attack_speed);
	// }
}

// ad/ad_mon_dlord.qc:342
void ad_dlord_magicb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb1);
	glm::vec3 v0;
	// void() ad_dlord_magicb1 = [ $magicb1, ad_dlord_magicb2 ] {
	self.state (93.0f, G->ad_dlord_magicb2);
	// self.ad_attack_track = self.enemy.origin;
	v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// self.ad_attack_chance = self.ad_attack_timer = 0;
	self.set (&qfields::ad_attack_timer, 0.0f);
	self.set (&qfields::ad_attack_chance, 0.0f);
	// ad_dlord_shieldoff();
	qc::ad_dlord_shieldoff (self);
	// };
}

// ad/ad_mon_dlord.qc:347
void ad_dlord_magicb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb2);
	// void() ad_dlord_magicb2 = [ $magicb2, ad_dlord_magicb3 ] {ad_ai_trackenemy();};
	self.state (94.0f, G->ad_dlord_magicb3);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dlord.qc:348
void ad_dlord_magicb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb3);
	// void() ad_dlord_magicb3 = [ $magicb3, ad_dlord_magicb4 ] {ad_ai_trackenemy();};
	self.state (95.0f, G->ad_dlord_magicb4);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dlord.qc:349
void ad_dlord_magicb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb4);
	// void() ad_dlord_magicb4 = [ $magicb4, ad_dlord_magicb5 ] {ad_ai_trackenemy();};
	self.state (96.0f, G->ad_dlord_magicb5);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dlord.qc:350
void ad_dlord_magicb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb5);
	// void() ad_dlord_magicb5 = [ $magicb5, ad_dlord_magicb6 ] {ad_ai_trackenemy();};
	self.state (97.0f, G->ad_dlord_magicb6);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dlord.qc:351
void ad_dlord_magicb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb6);
	// void() ad_dlord_magicb6 = [ $magicb6, ad_dlord_magicb7 ] {ad_ai_trackenemy();};
	self.state (98.0f, G->ad_dlord_magicb7);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dlord.qc:352
void ad_dlord_magicb7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb7);
	// void() ad_dlord_magicb7 = [ $magicb7, ad_dlord_magicb8 ] {ad_ai_trackenemy();};
	self.state (99.0f, G->ad_dlord_magicb8);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dlord.qc:353
void ad_dlord_magicb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb8);
	// void() ad_dlord_magicb8 = [ $magicb8, ad_dlord_magicb9 ] {ad_ai_trackenemy();};
	self.state (100.0f, G->ad_dlord_magicb9);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_dlord.qc:354
void ad_dlord_magicb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb9);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// void() ad_dlord_magicb9 = [ $magicb9, ad_dlord_magicb10] {
	game::self ().state (101.0f, G->ad_dlord_magicb10);
	// if (VR_AimCone_Wait(ad_dlord_magicb9, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_dlord_magicb9, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.enemy && self.health > 0) {
	t0 = self->enemy.bits ();
	if (QI (t0))
	{
		t1 = self->health > 0.0f;
	}
	if (t0 && t1)
	{
		// ad_dlord_attackb(); // Fire projectile
		qc::ad_dlord_attackb (self);
		// if (self.ad_attack_chance < ad_MONAI_DLORDMAX) {
		if (self->ad_attack_chance < G->IID_LAVA_NAILGUN_)
		{
			// if ( ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE) ) {
			t0 = qc::ad_visxray (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f), G->cVR_OffHand) !=
			     0.0f;
			if (QI (t0))
			{
				// self.ad_attack_timer = time + 0.8;
				self.set (&qfields::ad_attack_timer, G->time + 0.800000012f);
			}
			// if (self.ad_attack_timer > time) self.think = ad_dlord_magicb8;
			if (self->ad_attack_timer > G->time)
			{
				self.set (&qfields::think, G->ad_dlord_magicb8);
			}
			// };
		}
	}
}

// ad/ad_mon_dlord.qc:372
void ad_dlord_magicb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb10);
	// void() ad_dlord_magicb10 = [ $magicb10, ad_dlord_magicb11 ] {};
	game::self ().state (102.0f, G->ad_dlord_magicb11);
}

// ad/ad_mon_dlord.qc:373
void ad_dlord_magicb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb11);
	// void() ad_dlord_magicb11 = [ $magicb11, ad_dlord_magicb12 ] {};
	game::self ().state (103.0f, G->ad_dlord_magicb12);
}

// ad/ad_mon_dlord.qc:374
void ad_dlord_magicb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb12);
	// void() ad_dlord_magicb12 = [ $magicb12, ad_dlord_magicb13 ] {};
	game::self ().state (104.0f, G->ad_dlord_magicb13);
}

// ad/ad_mon_dlord.qc:375
void ad_dlord_magicb13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_magicb13);
	// void() ad_dlord_magicb13 = [ $magicb13, ad_dlord_slow1 ] {ad_ai_face();};
	self.state (105.0f, G->ad_dlord_slow1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dlord.qc:378
void ad_dlord_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_pain1);
	// void() ad_dlord_pain1 =[ $pain1, ad_dlord_pain2 ] {};
	game::self ().state (37.0f, G->ad_dlord_pain2);
}

// ad/ad_mon_dlord.qc:379
void ad_dlord_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_pain2);
	// void() ad_dlord_pain2 =[ $pain2, ad_dlord_pain3 ] {};
	game::self ().state (38.0f, G->ad_dlord_pain3);
}

// ad/ad_mon_dlord.qc:380
void ad_dlord_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_pain3);
	// void() ad_dlord_pain3 =[ $pain3, ad_dlord_pain4 ] {};
	game::self ().state (39.0f, G->ad_dlord_pain4);
}

// ad/ad_mon_dlord.qc:381
void ad_dlord_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_pain4);
	// void() ad_dlord_pain4 =[ $pain4, ad_dlord_pain5 ] {};
	game::self ().state (40.0f, G->ad_dlord_pain5);
}

// ad/ad_mon_dlord.qc:382
void ad_dlord_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_pain5);
	// void() ad_dlord_pain5 =[ $pain5, ad_dlord_slow1 ] {};
	game::self ().state (41.0f, G->ad_dlord_slow1);
}

// ad/ad_mon_dlord.qc:386
void ad_dlord_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_dlord_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			qc::ad_dlord_pain1 ();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.5;
			self.set (&qfields::ad_pain_finished, G->time + 0.5f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_dlord_pain1 ();
			qc::ad_dlord_pain1 ();
		}
		// };
	}
}

// ad/ad_mon_dlord.qc:404
void ad_dlord_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die1);
	// void() ad_dlord_die1 =[ $death1, ad_dlord_die2 ] {ad_ai_forward(10);};
	self.state (42.0f, G->ad_dlord_die2);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dlord.qc:405
void ad_dlord_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die2);
	// void() ad_dlord_die2 =[ $death2, ad_dlord_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	game::self ().state (43.0f, G->ad_dlord_die3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 8.0f);
}

// ad/ad_mon_dlord.qc:406
void ad_dlord_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die3);
	// void() ad_dlord_die3 =[ $death3, ad_dlord_die4 ] {ad_monster_check_gib();
	game::self ().state (44.0f, G->ad_dlord_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dlord.qc:408
void ad_dlord_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die4);
	// void() ad_dlord_die4 =[ $death4, ad_dlord_die5 ] {};
	game::self ().state (45.0f, G->ad_dlord_die5);
}

// ad/ad_mon_dlord.qc:409
void ad_dlord_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die5);
	// void() ad_dlord_die5 =[ $death5, ad_dlord_die6 ] {};
	game::self ().state (46.0f, G->ad_dlord_die6);
}

// ad/ad_mon_dlord.qc:410
void ad_dlord_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die6);
	// void() ad_dlord_die6 =[ $death6, ad_dlord_die7 ] {};
	game::self ().state (47.0f, G->ad_dlord_die7);
}

// ad/ad_mon_dlord.qc:411
void ad_dlord_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die7);
	// void() ad_dlord_die7 =[ $death7, ad_dlord_die8 ] {};
	game::self ().state (48.0f, G->ad_dlord_die8);
}

// ad/ad_mon_dlord.qc:412
void ad_dlord_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die8);
	// void() ad_dlord_die8 =[ $death8, ad_dlord_die9 ] {ad_ai_forward(10);};
	self.state (49.0f, G->ad_dlord_die9);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dlord.qc:413
void ad_dlord_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die9);
	// void() ad_dlord_die9 =[ $death9, ad_dlord_die10 ] {ad_ai_forward(11);};
	self.state (50.0f, G->ad_dlord_die10);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_dlord.qc:414
void ad_dlord_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die10);
	// void() ad_dlord_die10 =[ $death10, ad_dlord_die11 ] {};
	game::self ().state (51.0f, G->ad_dlord_die11);
}

// ad/ad_mon_dlord.qc:415
void ad_dlord_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die11);
	// void() ad_dlord_die11 =[ $death11, ad_dlord_die12 ] {ad_monster_death_postcheck();};
	self.state (52.0f, G->ad_dlord_die12);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dlord.qc:416
void ad_dlord_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die12);
	// void() ad_dlord_die12 =[ $death12, ad_dlord_die12 ] {ad_monster_deadbody_check();};
	self.state (53.0f, G->ad_dlord_die12);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dlord.qc:419
void ad_dlord_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_dieb1);
	// void() ad_dlord_dieb1 =[ $deathb1, ad_dlord_dieb2 ] {};
	game::self ().state (54.0f, G->ad_dlord_dieb2);
}

// ad/ad_mon_dlord.qc:420
void ad_dlord_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_dieb2);
	// void() ad_dlord_dieb2 =[ $deathb2, ad_dlord_dieb3 ] {ad_monster_check_gib();};
	game::self ().state (55.0f, G->ad_dlord_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dlord.qc:421
void ad_dlord_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_dieb3);
	// void() ad_dlord_dieb3 =[ $deathb3, ad_dlord_dieb4 ] {ad_monster_check_gib();
	game::self ().state (56.0f, G->ad_dlord_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dlord.qc:423
void ad_dlord_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_dieb4);
	// void() ad_dlord_dieb4 =[ $deathb4, ad_dlord_dieb5 ] {};
	game::self ().state (57.0f, G->ad_dlord_dieb5);
}

// ad/ad_mon_dlord.qc:424
void ad_dlord_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_dieb5);
	// void() ad_dlord_dieb5 =[ $deathb5, ad_dlord_dieb6 ] {};
	game::self ().state (58.0f, G->ad_dlord_dieb6);
}

// ad/ad_mon_dlord.qc:425
void ad_dlord_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_dieb6);
	// void() ad_dlord_dieb6 =[ $deathb6, ad_dlord_dieb7 ] {};
	game::self ().state (59.0f, G->ad_dlord_dieb7);
}

// ad/ad_mon_dlord.qc:426
void ad_dlord_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_dieb7);
	// void() ad_dlord_dieb7 =[ $deathb7, ad_dlord_dieb8 ] {};
	game::self ().state (60.0f, G->ad_dlord_dieb8);
}

// ad/ad_mon_dlord.qc:427
void ad_dlord_dieb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_dieb8);
	// void() ad_dlord_dieb8 =[ $deathb8, ad_dlord_dieb9 ] {ad_monster_death_postcheck();};
	self.state (61.0f, G->ad_dlord_dieb9);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dlord.qc:428
void ad_dlord_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_dieb9);
	// void() ad_dlord_dieb9 =[ $deathb9, ad_dlord_dieb9 ] {ad_monster_deadbody_check();};
	self.state (62.0f, G->ad_dlord_dieb9);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dlord.qc:432
void ad_dlord_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dlord_die1 (); // Forward - standard
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_dlord_die1 (game::self ());
			// };
			return;
		}
		// else ad_dlord_dieb1 ();    // Backward - standard
		qc::ad_dlord_dieb1 ();
	}
	// };
}

// ad/ad_mon_dlord.qc:446
void ad_dlord_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_sword_sound);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.25f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.5f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword2a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.75f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1b_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_sword2b_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_dlord.qc:458
void ad_monster_death_lord ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_lord);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dlord.mdl";   // hknight.mdl (quoth)
	self.set (&qfields::mdl, qstr::progs_mon_dlord_mdl);
	// self.ad_gib1mdl = "progs/h_dlord.mdl";   // h_dlord.mdl (quoth)
	self.set (&qfields::ad_gib1mdl, qstr::progs_h_dlord_mdl);
	// self.ad_gib2mdl = "progs/w_hknightsword.mdl"; // Unique sword
	self.set (&qfields::ad_gib2mdl, qstr::progs_w_hknightsword_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_l.mdl"; // left foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib4mdl = "progs/gib_knfoot_r.mdl"; // right foot
	self.set (&qfields::ad_gib4mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_DLORD1);   // Copy of proj_serg.mdl
	bi::precache_model (Str (G->ad_MODEL_PROJ_DLORD1));
	// precache_model (self.ad_gib1mdl);    // Head gib (skin probs)
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);    // Old HK Sword
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);    // HK foot
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// self.ad_gib2sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib2sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib4mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib4mdl, G->ad_string_null);
	}
	// self.ad_idle_sound = "dlord/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::dlord_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound ("hknight/hit.wav");
	bi::precache_sound (qstr::hknight_hit_wav);
	// self.ad_sight_sound = "dlord/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::dlord_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = "dlord/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::dlord_pain_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_death_sound = "dlord/death.wav";
	self.set (&qfields::ad_death_sound, qstr::dlord_death_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 400;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 400.0f);
	}
	// self.ad_gibhealth = -50;     // Not easy to gib
	self.set (&qfields::ad_gibhealth, -50.0f);
	// self.ad_gibbed = ad_FALSE;     // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 60;     // Medium pain threshold
	self.set (&qfields::ad_pain_flinch, 60.0f);
	// self.ad_pain_timeout = 2;     // High pain threshold
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_pain_longanim = ad_TRUE;    // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEHEAVY;   // Heavy Hell Knight
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_offset = '20 0 24';   // End of sword
	self.set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 0.0f, 24.0f));
	// self.ad_exactskin = 1;      // Rotting Lord skin
	self.set (&qfields::ad_exactskin, 1.0f);
	// self.ad_poisonous = ad_FALSE;     // No support for this
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was executed by a Death Lord\n";
	self.set (&qfields::ad_deathstring, qstr::was_executed_by_a_death_lord);
	// ad_dlord_shieldoff();
	qc::ad_dlord_shieldoff (self);
	// self.ad_th_checkattack = ad_DLordCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DLordCheckAttack);
	// self.ad_th_stand = ad_dlord_stand1;  // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_dlord_stand1);
	// self.ad_th_walk = ad_dlord_walk1;   // Walking
	self.set (&qfields::ad_th_walk, G->ad_dlord_walk1);
	// self.ad_th_run = ad_dlord_slow1;   // Running
	self.set (&qfields::ad_th_run, G->ad_dlord_slow1);
	// self.ad_th_melee = ad_dlord_magica1;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_dlord_magica1);
	// self.ad_th_missile = ad_dlord_magicb1; // Spike ball attack
	self.set (&qfields::ad_th_missile, G->ad_dlord_magicb1);
	// self.ad_th_updmissile = ad_dlord_spike_think; // Update flying spikeball
	self.set (&qfields::ad_th_updmissile, G->ad_dlord_spike_think);
	// self.ad_th_pain = ad_dlord_pain;   // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_dlord_pain);
	// self.ad_th_die = ad_dlord_die;   // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_dlord_die);
	// self.ad_classtype = ad_CT_MONDLORD;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDLORD);
	// self.ad_classgroup = ad_CG_DCAPTAIN;  // Classic tincan!
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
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
void ad_dlord_shieldon ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_shieldon (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_shieldoff ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_shieldoff (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_stand1 ();
	QCPP_DONEG ();
}
void ad_dlord_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_stand2 ();
	QCPP_DONEG ();
}
void ad_dlord_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_stand3 ();
	QCPP_DONEG ();
}
void ad_dlord_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_stand4 ();
	QCPP_DONEG ();
}
void ad_dlord_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_stand5 ();
	QCPP_DONEG ();
}
void ad_dlord_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_stand6 ();
	QCPP_DONEG ();
}
void ad_dlord_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_stand7 ();
	QCPP_DONEG ();
}
void ad_dlord_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_stand8 ();
	QCPP_DONEG ();
}
void ad_dlord_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_stand9 ();
	QCPP_DONEG ();
}
void ad_dlord_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk1 ();
	QCPP_DONEG ();
}
void ad_dlord_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk2 ();
	QCPP_DONEG ();
}
void ad_dlord_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk3 ();
	QCPP_DONEG ();
}
void ad_dlord_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk4 ();
	QCPP_DONEG ();
}
void ad_dlord_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk5 ();
	QCPP_DONEG ();
}
void ad_dlord_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk6 ();
	QCPP_DONEG ();
}
void ad_dlord_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk7 ();
	QCPP_DONEG ();
}
void ad_dlord_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk8 ();
	QCPP_DONEG ();
}
void ad_dlord_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk9 ();
	QCPP_DONEG ();
}
void ad_dlord_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk10 ();
	QCPP_DONEG ();
}
void ad_dlord_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk11 ();
	QCPP_DONEG ();
}
void ad_dlord_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk12 ();
	QCPP_DONEG ();
}
void ad_dlord_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk13 ();
	QCPP_DONEG ();
}
void ad_dlord_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk14 ();
	QCPP_DONEG ();
}
void ad_dlord_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk15 ();
	QCPP_DONEG ();
}
void ad_dlord_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk16 ();
	QCPP_DONEG ();
}
void ad_dlord_walk17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk17 ();
	QCPP_DONEG ();
}
void ad_dlord_walk18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk18 ();
	QCPP_DONEG ();
}
void ad_dlord_walk19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk19 ();
	QCPP_DONEG ();
}
void ad_dlord_walk20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_walk20 ();
	QCPP_DONEG ();
}
void ad_dlord_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_run (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dlord_slow1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow1 ();
	QCPP_DONEG ();
}
void ad_dlord_slow2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow2 ();
	QCPP_DONEG ();
}
void ad_dlord_slow3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow3 ();
	QCPP_DONEG ();
}
void ad_dlord_slow4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow4 ();
	QCPP_DONEG ();
}
void ad_dlord_slow5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow5 ();
	QCPP_DONEG ();
}
void ad_dlord_slow6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow6 ();
	QCPP_DONEG ();
}
void ad_dlord_slow7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow7 ();
	QCPP_DONEG ();
}
void ad_dlord_slow8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow8 ();
	QCPP_DONEG ();
}
void ad_dlord_slow9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow9 ();
	QCPP_DONEG ();
}
void ad_dlord_slow10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow10 ();
	QCPP_DONEG ();
}
void ad_dlord_slow11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow11 ();
	QCPP_DONEG ();
}
void ad_dlord_slow12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow12 ();
	QCPP_DONEG ();
}
void ad_dlord_slow13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow13 ();
	QCPP_DONEG ();
}
void ad_dlord_slow14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow14 ();
	QCPP_DONEG ();
}
void ad_dlord_slow15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow15 ();
	QCPP_DONEG ();
}
void ad_dlord_slow16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow16 ();
	QCPP_DONEG ();
}
void ad_dlord_slow17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow17 ();
	QCPP_DONEG ();
}
void ad_dlord_slow18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow18 ();
	QCPP_DONEG ();
}
void ad_dlord_slow19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow19 ();
	QCPP_DONEG ();
}
void ad_dlord_slow20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_slow20 ();
	QCPP_DONEG ();
}
void ad_dlord_fast1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_fast1 ();
	QCPP_DONEG ();
}
void ad_dlord_fast2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_fast2 ();
	QCPP_DONEG ();
}
void ad_dlord_fast3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_fast3 ();
	QCPP_DONEG ();
}
void ad_dlord_fast4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_fast4 ();
	QCPP_DONEG ();
}
void ad_dlord_fast5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_fast5 ();
	QCPP_DONEG ();
}
void ad_dlord_fast6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_fast6 ();
	QCPP_DONEG ();
}
void ad_dlord_fast7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_fast7 ();
	QCPP_DONEG ();
}
void ad_dlord_fast8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_fast8 ();
	QCPP_DONEG ();
}
void ad_dlord_lightning ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_lightning (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dlord_magica1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica1 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magica2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica2 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magica3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica3 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magica4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica4 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magica5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica5 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magica6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica6 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magica7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica7 ();
	QCPP_DONEG ();
}
void ad_dlord_magica8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica8 ();
	QCPP_DONEG ();
}
void ad_dlord_magica9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica9 ();
	QCPP_DONEG ();
}
void ad_dlord_magica10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica10 ();
	QCPP_DONEG ();
}
void ad_dlord_magica11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica11 ();
	QCPP_DONEG ();
}
void ad_dlord_magica12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica12 ();
	QCPP_DONEG ();
}
void ad_dlord_magica13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica13 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magica14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magica14 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_spike_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_spike_think (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_attackb ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_attackb (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb1 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb2 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb3 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb4 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb5 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb6 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb7 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb8 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb9 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_magicb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb10 ();
	QCPP_DONEG ();
}
void ad_dlord_magicb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb11 ();
	QCPP_DONEG ();
}
void ad_dlord_magicb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb12 ();
	QCPP_DONEG ();
}
void ad_dlord_magicb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_magicb13 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_pain1 ();
	QCPP_DONEG ();
}
void ad_dlord_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_pain2 ();
	QCPP_DONEG ();
}
void ad_dlord_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_pain3 ();
	QCPP_DONEG ();
}
void ad_dlord_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_pain4 ();
	QCPP_DONEG ();
}
void ad_dlord_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_pain5 ();
	QCPP_DONEG ();
}
void ad_dlord_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dlord_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die1 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die2 ();
	QCPP_DONEG ();
}
void ad_dlord_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die3 ();
	QCPP_DONEG ();
}
void ad_dlord_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die4 ();
	QCPP_DONEG ();
}
void ad_dlord_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die5 ();
	QCPP_DONEG ();
}
void ad_dlord_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die6 ();
	QCPP_DONEG ();
}
void ad_dlord_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die7 ();
	QCPP_DONEG ();
}
void ad_dlord_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die10 ();
	QCPP_DONEG ();
}
void ad_dlord_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die11 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die12 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_dieb1 ();
	QCPP_DONEG ();
}
void ad_dlord_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_dieb2 ();
	QCPP_DONEG ();
}
void ad_dlord_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_dieb3 ();
	QCPP_DONEG ();
}
void ad_dlord_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_dieb4 ();
	QCPP_DONEG ();
}
void ad_dlord_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_dieb5 ();
	QCPP_DONEG ();
}
void ad_dlord_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_dieb6 ();
	QCPP_DONEG ();
}
void ad_dlord_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_dieb7 ();
	QCPP_DONEG ();
}
void ad_dlord_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_dieb8 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_dieb9 (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die ();
	QCPP_DONEG ();
}
void ad_dlord_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_death_lord ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_death_lord ();
	QCPP_DONEG ();
}
} // namespace qct
