// rogue_lavaman.cpp -- the game code of QuakeC's rogue_lavaman.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_lavaman.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/rogue_lavaman.h"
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
constexpr int classname = 28;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int LavaManCheckAttack = 7399;
constexpr int lavaman_hunt = 7400;
constexpr int lavaman_rise1 = 7401;
constexpr int lavaman_rise2 = 7402;
constexpr int lavaman_rise3 = 7403;
constexpr int lavaman_rise4 = 7404;
constexpr int lavaman_rise5 = 7405;
constexpr int lavaman_rise6 = 7406;
constexpr int lavaman_rise7 = 7407;
constexpr int lavaman_rise8 = 7408;
constexpr int lavaman_rise9 = 7409;
constexpr int lavaman_rise10 = 7410;
constexpr int lavaman_rise11 = 7411;
constexpr int lavaman_rise12 = 7412;
constexpr int lavaman_rise13 = 7413;
constexpr int lavaman_rise14 = 7414;
constexpr int lavaman_rise15 = 7415;
constexpr int lavaman_rise16 = 7416;
constexpr int lavaman_rise17 = 7417;
constexpr int lavaman_stand = 7418;
constexpr int lavaman_idle1 = 7419;
constexpr int lavaman_idle2 = 7420;
constexpr int lavaman_idle3 = 7421;
constexpr int lavaman_idle4 = 7422;
constexpr int lavaman_idle5 = 7423;
constexpr int lavaman_idle6 = 7424;
constexpr int lavaman_idle7 = 7425;
constexpr int lavaman_idle8 = 7426;
constexpr int lavaman_idle9 = 7427;
constexpr int lavaman_walk = 7428;
constexpr int lavaman_walk1 = 7429;
constexpr int lavaman_walk2 = 7430;
constexpr int lavaman_walk3 = 7431;
constexpr int lavaman_walk4 = 7432;
constexpr int lavaman_walk5 = 7433;
constexpr int lavaman_walk6 = 7434;
constexpr int lavaman_walk7 = 7435;
constexpr int lavaman_walk8 = 7436;
constexpr int lavaman_walk9 = 7437;
constexpr int lavaman_walk10 = 7438;
constexpr int lavaman_walk11 = 7439;
constexpr int lavaman_walk12 = 7440;
constexpr int lavaman_walk13 = 7441;
constexpr int lavaman_walk14 = 7442;
constexpr int lavaman_walk15 = 7443;
constexpr int lavaman_walk16 = 7444;
constexpr int lavaman_walk17 = 7445;
constexpr int lavaman_walk18 = 7446;
constexpr int lavaman_walk19 = 7447;
constexpr int lavaman_walk20 = 7448;
constexpr int lavaman_walk21 = 7449;
constexpr int lavaman_walk22 = 7450;
constexpr int lavaman_walk23 = 7451;
constexpr int lavaman_walk24 = 7452;
constexpr int lavaman_walk25 = 7453;
constexpr int lavaman_walk26 = 7454;
constexpr int lavaman_walk27 = 7455;
constexpr int lavaman_walk28 = 7456;
constexpr int lavaman_walk29 = 7457;
constexpr int lavaman_walk30 = 7458;
constexpr int lavaman_walk31 = 7459;
constexpr int lavaman_run = 7460;
constexpr int lavaman_run1 = 7461;
constexpr int lavaman_run2 = 7462;
constexpr int lavaman_run3 = 7463;
constexpr int lavaman_run4 = 7464;
constexpr int lavaman_run5 = 7465;
constexpr int lavaman_run6 = 7466;
constexpr int lavaman_run7 = 7467;
constexpr int lavaman_run8 = 7468;
constexpr int lavaman_run9 = 7469;
constexpr int lavaman_run10 = 7470;
constexpr int lavaman_run11 = 7471;
constexpr int lavaman_run12 = 7472;
constexpr int lavaman_run13 = 7473;
constexpr int lavaman_run14 = 7474;
constexpr int lavaman_run15 = 7475;
constexpr int lavaman_run16 = 7476;
constexpr int lavaman_run17 = 7477;
constexpr int lavaman_run18 = 7478;
constexpr int lavaman_run19 = 7479;
constexpr int lavaman_run20 = 7480;
constexpr int lavaman_run21 = 7481;
constexpr int lavaman_run22 = 7482;
constexpr int lavaman_run23 = 7483;
constexpr int lavaman_run24 = 7484;
constexpr int lavaman_run25 = 7485;
constexpr int lavaman_run26 = 7486;
constexpr int lavaman_run27 = 7487;
constexpr int lavaman_run28 = 7488;
constexpr int lavaman_run29 = 7489;
constexpr int lavaman_run30 = 7490;
constexpr int lavaman_run31 = 7491;
constexpr int lavaman_charge = 7492;
constexpr int lavaman_fire1 = 7493;
constexpr int lavaman_fire2 = 7494;
constexpr int lavaman_fire3 = 7495;
constexpr int lavaman_fire4 = 7496;
constexpr int lavaman_fire5 = 7497;
constexpr int lavaman_fire6 = 7498;
constexpr int lavaman_fire7 = 7499;
constexpr int lavaman_fire8 = 7500;
constexpr int lavaman_fire9 = 7501;
constexpr int lavaman_fire10 = 7502;
constexpr int lavaman_fire11 = 7503;
constexpr int lavaman_fire12 = 7504;
constexpr int lavaman_fire13 = 7505;
constexpr int lavaman_fire14 = 7506;
constexpr int lavaman_fire15 = 7507;
constexpr int lavaman_fire16 = 7508;
constexpr int lavaman_fire17 = 7509;
constexpr int lavaman_fire18 = 7510;
constexpr int lavaman_fire19 = 7511;
constexpr int lavaman_fire20 = 7512;
constexpr int lavaman_fire21 = 7513;
constexpr int lavaman_fire22 = 7514;
constexpr int lavaman_fire23 = 7515;
constexpr int lavaman_shocka1 = 7516;
constexpr int lavaman_shocka2 = 7517;
constexpr int lavaman_shocka3 = 7518;
constexpr int lavaman_shocka4 = 7519;
constexpr int lavaman_shocka5 = 7520;
constexpr int lavaman_shocka6 = 7521;
constexpr int lavaman_shocka7 = 7522;
constexpr int lavaman_shocka8 = 7523;
constexpr int lavaman_shocka9 = 7524;
constexpr int lavaman_shocka10 = 7525;
constexpr int lavaman_pain = 7526;
constexpr int lavaman_death1 = 7527;
constexpr int lavaman_death2 = 7528;
constexpr int lavaman_death3 = 7529;
constexpr int lavaman_death4 = 7530;
constexpr int lavaman_death5 = 7531;
constexpr int lavaman_death6 = 7532;
constexpr int lavaman_death7 = 7533;
constexpr int lavaman_death8 = 7534;
constexpr int lavaman_death9 = 7535;
constexpr int lavaman_death10 = 7536;
constexpr int lavaman_touch = 7537;
constexpr int lavaman_missile = 7538;
constexpr int lavaman_awake = 7539;
constexpr int monster_lava_man = 7540;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm assertion_failure_nl_lavaman_missile_at {
    62396}; // "Assertion failure!\n'lavaman_missile' at 378\nExpression ..."
constexpr game::StrImm boss1_death_wav {61930}; // "boss1/death.wav"
constexpr game::StrImm boss1_out1_wav {61922}; // "boss1/out1.wav"
constexpr game::StrImm boss1_pain_wav {61941}; // "boss1/pain.wav"
constexpr game::StrImm boss1_sight1_wav {61923}; // "boss1/sight1.wav"
constexpr game::StrImm boss1_throw_wav {61934}; // "boss1/throw.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm lavaman_ball {62398}; // "lavaman_ball"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm owned_mg3_progs_lavaman_mdl {56463}; // "owned/mg3/progs/lavaman.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm progs_lavaman_mdl {62399}; // "progs/lavaman.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_boss1_death_wav {62401}; // "sound/boss1/death.wav"
constexpr game::StrImm sound_boss1_out1_wav {62402}; // "sound/boss1/out1.wav"
constexpr game::StrImm sound_boss1_pain_wav {62403}; // "sound/boss1/pain.wav"
constexpr game::StrImm sound_boss1_sight1_wav {62404}; // "sound/boss1/sight1.wav"
constexpr game::StrImm sound_boss1_throw_wav {62405}; // "sound/boss1/throw.wav"
constexpr game::StrImm sound_misc_power_wav {62406}; // "sound/misc/power.wav"
constexpr game::StrImm sound_weapons_rocket1i_wav {62242}; // "sound/weapons/rocket1i.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// rogue_lavaman.qc:43
float LavaManCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LavaManCheckAttack);
	float ternary;
	int targ;
	glm::vec3 spot1, v0;
	// ai_face();
	qc::ai_face (game::self ());
	// targ = self.enemy;
	targ = E (G->self)->enemy.ofs ();
	// spot1 = self.origin + '0 0 64';
	spot1 = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 64.0f);
	// visible(targ);
	qc::visible (game::self (), Ent (targ));
	// traceline(spot1, VR_AI_Origin(targ), self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	v0 = qc::VR_AI_Origin (game::self (), Ent (targ));
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	bi::traceline (spot1, v0, ternary, G->self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return 0.0f;
	}
	// if(trace_ent != targ)
	if (G->trace_ent.ofs () != targ)
	{
		// return FALSE;            // don't have a clear shot
		return 0.0f;
	}
	// if(time < self.attack_finished)
	if (G->time < E (G->self)->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// self.th_missile ();
	QCALLD (E (G->self)->th_missile);
	// SUB_AttackFinished (1 + random());
	qc::SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
	// return TRUE;
	return G->TRUE_;
}

// rogue_lavaman.qc:74
void lavaman_hunt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_hunt);
	int possibleEnemy;
	glm::vec3 viewPoint;
	// if(self.enemy.health <= 0)
	if (E (self->enemy)->health <= 0.0f)
	{
		// viewPoint = self.origin + '0 0 96';
		viewPoint = self->origin + glm::vec3 (0.0f, 0.0f, 96.0f);
		// possibleEnemy = VR_NextPlayer(self.enemy);
		possibleEnemy = bi::find (self->enemy, fld::classname, qstr::player).ofs ();
		// traceline (viewPoint, possibleEnemy.origin, TRUE, world);
		bi::traceline (viewPoint, E (possibleEnemy)->origin, G->TRUE_, G->world);
		// if(trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// self.enemy = possibleEnemy;
			self.set (&qfields::enemy, Ent (possibleEnemy));
		}
		// if(self.enemy)
	}
	if (self->enemy)
	{
		// ai_face();
		qc::ai_face (self);
		// self.movetarget = self.enemy;
		self.set (&qfields::movetarget, self->enemy);
		// self.goalentity = self.enemy;
		self.set (&qfields::goalentity, self->enemy);
	}
	// };
}

// rogue_lavaman.qc:102
void lavaman_rise1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise1);
	// void() lavaman_rise1    =[    $rise1, lavaman_rise2 ]
	self.state (0.0f, G->lavaman_rise2);
	// { sound(self, CHAN_WEAPON, "boss1/out1.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
	// };
}

// rogue_lavaman.qc:105
void lavaman_rise2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise2);
	// void() lavaman_rise2    =[    $rise2, lavaman_rise3 ]
	self.state (1.0f, G->lavaman_rise3);
	// sound(self, CHAN_VOICE, "boss1/sight1.wav", 1, ATTN_NORM); };
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_sight1_wav, 1.0f, G->TRUE_);
}

// rogue_lavaman.qc:108
void lavaman_rise3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise3);
	// void() lavaman_rise3    =[    $rise3, lavaman_rise4 ] {};
	game::self ().state (2.0f, G->lavaman_rise4);
}

// rogue_lavaman.qc:109
void lavaman_rise4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise4);
	// void() lavaman_rise4    =[    $rise4, lavaman_rise5 ] {};
	game::self ().state (3.0f, G->lavaman_rise5);
}

// rogue_lavaman.qc:110
void lavaman_rise5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise5);
	// void() lavaman_rise5    =[    $rise5, lavaman_rise6 ] {};
	game::self ().state (4.0f, G->lavaman_rise6);
}

// rogue_lavaman.qc:111
void lavaman_rise6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise6);
	// void() lavaman_rise6    =[    $rise6, lavaman_rise7 ] {};
	game::self ().state (5.0f, G->lavaman_rise7);
}

// rogue_lavaman.qc:112
void lavaman_rise7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise7);
	// void() lavaman_rise7    =[    $rise7, lavaman_rise8 ] {};
	game::self ().state (6.0f, G->lavaman_rise8);
}

// rogue_lavaman.qc:113
void lavaman_rise8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise8);
	// void() lavaman_rise8    =[    $rise8, lavaman_rise9 ] {};
	game::self ().state (7.0f, G->lavaman_rise9);
}

// rogue_lavaman.qc:114
void lavaman_rise9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise9);
	// void() lavaman_rise9    =[    $rise9, lavaman_rise10 ] {};
	game::self ().state (8.0f, G->lavaman_rise10);
}

// rogue_lavaman.qc:115
void lavaman_rise10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise10);
	// void() lavaman_rise10    =[    $rise10, lavaman_rise11 ] {};
	game::self ().state (9.0f, G->lavaman_rise11);
}

// rogue_lavaman.qc:116
void lavaman_rise11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise11);
	// void() lavaman_rise11    =[    $rise11, lavaman_rise12 ] {};
	game::self ().state (10.0f, G->lavaman_rise12);
}

// rogue_lavaman.qc:117
void lavaman_rise12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise12);
	// void() lavaman_rise12    =[    $rise12, lavaman_rise13 ] {};
	game::self ().state (11.0f, G->lavaman_rise13);
}

// rogue_lavaman.qc:118
void lavaman_rise13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise13);
	// void() lavaman_rise13    =[    $rise13, lavaman_rise14 ] {};
	game::self ().state (12.0f, G->lavaman_rise14);
}

// rogue_lavaman.qc:119
void lavaman_rise14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise14);
	// void() lavaman_rise14    =[    $rise14, lavaman_rise15 ] {};
	game::self ().state (13.0f, G->lavaman_rise15);
}

// rogue_lavaman.qc:120
void lavaman_rise15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise15);
	// void() lavaman_rise15    =[    $rise15, lavaman_rise16 ] {};
	game::self ().state (14.0f, G->lavaman_rise16);
}

// rogue_lavaman.qc:121
void lavaman_rise16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise16);
	// void() lavaman_rise16    =[    $rise16, lavaman_rise17 ] {};
	game::self ().state (15.0f, G->lavaman_rise17);
}

// rogue_lavaman.qc:122
void lavaman_rise17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_rise17);
	// void() lavaman_rise17    =[    $rise17, lavaman_fire1 ] {};
	game::self ().state (16.0f, G->lavaman_fire1);
}

// rogue_lavaman.qc:127
void lavaman_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_stand);
	// if(self.enemy)
	if (E (G->self)->enemy)
	{
		// LavaManCheckAttack();
		qc::LavaManCheckAttack ();
		// else
		// lavaman_hunt();
	}
	else
	{
		qc::lavaman_hunt (game::self ());
		// ai_stand ();
	}
	qc::ai_stand ();
	// };
}

// rogue_lavaman.qc:136
void lavaman_idle1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_idle1);
	bool t0;
	// void() lavaman_idle1    =[    $walk1, lavaman_idle2 ]
	self.state (17.0f, G->lavaman_idle2);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "boss1/sight1.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_sight1_wav, 1.0f, G->TRUE_);
	}
	// };
}

// rogue_lavaman.qc:142
void lavaman_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_idle2);
	// void() lavaman_idle2    =[    $walk2, lavaman_idle3 ] {lavaman_stand();};
	game::self ().state (18.0f, G->lavaman_idle3);
	qc::lavaman_stand ();
}

// rogue_lavaman.qc:143
void lavaman_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_idle3);
	// void() lavaman_idle3    =[    $walk3, lavaman_idle4 ] {lavaman_stand();};
	game::self ().state (19.0f, G->lavaman_idle4);
	qc::lavaman_stand ();
}

// rogue_lavaman.qc:144
void lavaman_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_idle4);
	// void() lavaman_idle4    =[    $walk4, lavaman_idle5 ] {lavaman_stand();};
	game::self ().state (20.0f, G->lavaman_idle5);
	qc::lavaman_stand ();
}

// rogue_lavaman.qc:145
void lavaman_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_idle5);
	// void() lavaman_idle5    =[    $walk5, lavaman_idle6 ] {lavaman_stand();};
	game::self ().state (21.0f, G->lavaman_idle6);
	qc::lavaman_stand ();
}

// rogue_lavaman.qc:146
void lavaman_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_idle6);
	// void() lavaman_idle6    =[    $walk4, lavaman_idle7 ] {lavaman_stand();};
	game::self ().state (20.0f, G->lavaman_idle7);
	qc::lavaman_stand ();
}

// rogue_lavaman.qc:147
void lavaman_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_idle7);
	// void() lavaman_idle7    =[    $walk3, lavaman_idle8 ] {lavaman_stand();};
	game::self ().state (19.0f, G->lavaman_idle8);
	qc::lavaman_stand ();
}

// rogue_lavaman.qc:148
void lavaman_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_idle8);
	// void() lavaman_idle8    =[    $walk2, lavaman_idle9 ] {lavaman_stand();};
	game::self ().state (18.0f, G->lavaman_idle9);
	qc::lavaman_stand ();
}

// rogue_lavaman.qc:149
void lavaman_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_idle9);
	// void() lavaman_idle9    =[    $walk1, lavaman_idle1 ] {lavaman_stand();};
	game::self ().state (17.0f, G->lavaman_idle1);
	qc::lavaman_stand ();
}

// rogue_lavaman.qc:154
void lavaman_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk);
	// if(self.enemy)
	if (E (G->self)->enemy)
	{
		// LavaManCheckAttack();
		qc::LavaManCheckAttack ();
		// else
		// lavaman_hunt();
	}
	else
	{
		qc::lavaman_hunt (game::self ());
		// ai_walk (2);
	}
	qc::ai_walk (2.0f);
	// };
}

// rogue_lavaman.qc:162
void lavaman_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk1);
	// void() lavaman_walk1    =[    $walk1, lavaman_walk2 ] {lavaman_walk();};
	game::self ().state (17.0f, G->lavaman_walk2);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:163
void lavaman_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk2);
	// void() lavaman_walk2    =[    $walk2, lavaman_walk3 ] {lavaman_walk();};
	game::self ().state (18.0f, G->lavaman_walk3);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:164
void lavaman_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk3);
	// void() lavaman_walk3    =[    $walk3, lavaman_walk4 ] {lavaman_walk();};
	game::self ().state (19.0f, G->lavaman_walk4);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:165
void lavaman_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk4);
	// void() lavaman_walk4    =[    $walk4, lavaman_walk5 ] {lavaman_walk();};
	game::self ().state (20.0f, G->lavaman_walk5);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:166
void lavaman_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk5);
	// void() lavaman_walk5    =[    $walk5, lavaman_walk6 ] {lavaman_walk();};
	game::self ().state (21.0f, G->lavaman_walk6);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:167
void lavaman_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk6);
	// void() lavaman_walk6    =[    $walk6, lavaman_walk7 ] {lavaman_walk();};
	game::self ().state (22.0f, G->lavaman_walk7);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:168
void lavaman_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk7);
	// void() lavaman_walk7    =[    $walk7, lavaman_walk8 ] {lavaman_walk();};
	game::self ().state (23.0f, G->lavaman_walk8);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:169
void lavaman_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk8);
	// void() lavaman_walk8    =[    $walk8, lavaman_walk9 ] {lavaman_walk();};
	game::self ().state (24.0f, G->lavaman_walk9);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:170
void lavaman_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk9);
	// void() lavaman_walk9    =[    $walk9, lavaman_walk10 ] {lavaman_walk();};
	game::self ().state (25.0f, G->lavaman_walk10);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:171
void lavaman_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk10);
	// void() lavaman_walk10    =[    $walk10, lavaman_walk11 ] {lavaman_walk();};
	game::self ().state (26.0f, G->lavaman_walk11);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:172
void lavaman_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk11);
	// void() lavaman_walk11    =[    $walk11, lavaman_walk12 ] {lavaman_walk();};
	game::self ().state (27.0f, G->lavaman_walk12);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:173
void lavaman_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk12);
	// void() lavaman_walk12    =[    $walk12, lavaman_walk13 ] {lavaman_walk();};
	game::self ().state (28.0f, G->lavaman_walk13);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:174
void lavaman_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk13);
	// void() lavaman_walk13    =[    $walk13, lavaman_walk14 ] {lavaman_walk();};
	game::self ().state (29.0f, G->lavaman_walk14);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:175
void lavaman_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk14);
	// void() lavaman_walk14    =[    $walk14, lavaman_walk15 ] {lavaman_walk();};
	game::self ().state (30.0f, G->lavaman_walk15);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:176
void lavaman_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk15);
	// void() lavaman_walk15    =[    $walk15, lavaman_walk16 ] {lavaman_walk();};
	game::self ().state (31.0f, G->lavaman_walk16);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:177
void lavaman_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk16);
	// void() lavaman_walk16    =[    $walk16, lavaman_walk17 ] {lavaman_walk();};
	game::self ().state (32.0f, G->lavaman_walk17);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:178
void lavaman_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk17);
	// void() lavaman_walk17    =[    $walk17, lavaman_walk18 ] {lavaman_walk();};
	game::self ().state (33.0f, G->lavaman_walk18);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:179
void lavaman_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk18);
	// void() lavaman_walk18    =[    $walk18, lavaman_walk19 ] {lavaman_walk();};
	game::self ().state (34.0f, G->lavaman_walk19);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:180
void lavaman_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk19);
	// void() lavaman_walk19    =[    $walk19, lavaman_walk20 ] {lavaman_walk();};
	game::self ().state (35.0f, G->lavaman_walk20);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:181
void lavaman_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk20);
	// void() lavaman_walk20    =[    $walk20, lavaman_walk21 ] {lavaman_walk();};
	game::self ().state (36.0f, G->lavaman_walk21);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:182
void lavaman_walk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk21);
	// void() lavaman_walk21    =[    $walk21, lavaman_walk22 ] {lavaman_walk();};
	game::self ().state (37.0f, G->lavaman_walk22);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:183
void lavaman_walk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk22);
	// void() lavaman_walk22    =[    $walk22, lavaman_walk23 ] {lavaman_walk();};
	game::self ().state (38.0f, G->lavaman_walk23);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:184
void lavaman_walk23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk23);
	// void() lavaman_walk23    =[    $walk23, lavaman_walk24 ] {lavaman_walk();};
	game::self ().state (39.0f, G->lavaman_walk24);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:185
void lavaman_walk24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk24);
	// void() lavaman_walk24    =[    $walk24, lavaman_walk25 ] {lavaman_walk();};
	game::self ().state (40.0f, G->lavaman_walk25);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:186
void lavaman_walk25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk25);
	// void() lavaman_walk25    =[    $walk25, lavaman_walk26 ] {lavaman_walk();};
	game::self ().state (41.0f, G->lavaman_walk26);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:187
void lavaman_walk26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk26);
	// void() lavaman_walk26    =[    $walk26, lavaman_walk27 ] {lavaman_walk();};
	game::self ().state (42.0f, G->lavaman_walk27);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:188
void lavaman_walk27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk27);
	// void() lavaman_walk27    =[    $walk27, lavaman_walk28 ] {lavaman_walk();};
	game::self ().state (43.0f, G->lavaman_walk28);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:189
void lavaman_walk28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk28);
	// void() lavaman_walk28    =[    $walk28, lavaman_walk29 ] {lavaman_walk();};
	game::self ().state (44.0f, G->lavaman_walk29);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:190
void lavaman_walk29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk29);
	// void() lavaman_walk29    =[    $walk29, lavaman_walk30 ] {lavaman_walk();};
	game::self ().state (45.0f, G->lavaman_walk30);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:191
void lavaman_walk30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk30);
	// void() lavaman_walk30    =[    $walk30, lavaman_walk31 ] {lavaman_walk();};
	game::self ().state (46.0f, G->lavaman_walk31);
	qc::lavaman_walk ();
}

// rogue_lavaman.qc:192
void lavaman_walk31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_walk31);
	// void() lavaman_walk31    =[    $walk31, lavaman_walk1 ] {};
	game::self ().state (47.0f, G->lavaman_walk1);
}

// rogue_lavaman.qc:195
void lavaman_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run);
	// if(self.enemy)
	if (E (G->self)->enemy)
	{
		// LavaManCheckAttack();
		qc::LavaManCheckAttack ();
		// else
		// lavaman_hunt();
	}
	else
	{
		qc::lavaman_hunt (game::self ());
		// ai_run (2);
	}
	qc::ai_run (2.0f);
	// };
}

// rogue_lavaman.qc:203
void lavaman_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run1);
	// void() lavaman_run1    =[    $walk1, lavaman_run2 ] {lavaman_run();};
	game::self ().state (17.0f, G->lavaman_run2);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:204
void lavaman_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run2);
	// void() lavaman_run2    =[    $walk2, lavaman_run3 ] {lavaman_run();};
	game::self ().state (18.0f, G->lavaman_run3);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:205
void lavaman_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run3);
	// void() lavaman_run3    =[    $walk3, lavaman_run4 ] {lavaman_run();};
	game::self ().state (19.0f, G->lavaman_run4);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:206
void lavaman_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run4);
	// void() lavaman_run4    =[    $walk4, lavaman_run5 ] {lavaman_run();};
	game::self ().state (20.0f, G->lavaman_run5);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:207
void lavaman_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run5);
	// void() lavaman_run5    =[    $walk5, lavaman_run6 ] {lavaman_run();};
	game::self ().state (21.0f, G->lavaman_run6);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:208
void lavaman_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run6);
	// void() lavaman_run6    =[    $walk6, lavaman_run7 ] {lavaman_run();};
	game::self ().state (22.0f, G->lavaman_run7);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:209
void lavaman_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run7);
	// void() lavaman_run7    =[    $walk7, lavaman_run8 ] {lavaman_run();};
	game::self ().state (23.0f, G->lavaman_run8);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:210
void lavaman_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run8);
	// void() lavaman_run8    =[    $walk8, lavaman_run9 ] {lavaman_run();};
	game::self ().state (24.0f, G->lavaman_run9);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:211
void lavaman_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run9);
	// void() lavaman_run9    =[    $walk9, lavaman_run10 ] {lavaman_run();};
	game::self ().state (25.0f, G->lavaman_run10);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:212
void lavaman_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run10);
	// void() lavaman_run10 =[    $walk10, lavaman_run11 ] {lavaman_run ();};
	game::self ().state (26.0f, G->lavaman_run11);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:213
void lavaman_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run11);
	// void() lavaman_run11 =[    $walk11, lavaman_run12 ] {lavaman_run ();};
	game::self ().state (27.0f, G->lavaman_run12);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:214
void lavaman_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run12);
	// void() lavaman_run12 =[    $walk12, lavaman_run13 ] {lavaman_run ();};
	game::self ().state (28.0f, G->lavaman_run13);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:215
void lavaman_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run13);
	// void() lavaman_run13 =[    $walk13, lavaman_run14 ] {lavaman_run ();};
	game::self ().state (29.0f, G->lavaman_run14);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:216
void lavaman_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run14);
	// void() lavaman_run14 =[    $walk14, lavaman_run15 ] {lavaman_run ();};
	game::self ().state (30.0f, G->lavaman_run15);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:217
void lavaman_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run15);
	// void() lavaman_run15 =[    $walk15, lavaman_run16 ] {lavaman_run ();};
	game::self ().state (31.0f, G->lavaman_run16);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:218
void lavaman_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run16);
	// void() lavaman_run16 =[    $walk16, lavaman_run17 ] {lavaman_run ();};
	game::self ().state (32.0f, G->lavaman_run17);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:219
void lavaman_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run17);
	// void() lavaman_run17 =[    $walk17, lavaman_run18 ] {lavaman_run ();};
	game::self ().state (33.0f, G->lavaman_run18);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:220
void lavaman_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run18);
	// void() lavaman_run18 =[    $walk18, lavaman_run19 ] {lavaman_run ();};
	game::self ().state (34.0f, G->lavaman_run19);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:221
void lavaman_run19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run19);
	// void() lavaman_run19 =[    $walk19, lavaman_run20 ] {lavaman_run ();};
	game::self ().state (35.0f, G->lavaman_run20);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:222
void lavaman_run20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run20);
	// void() lavaman_run20 =[    $walk20, lavaman_run21 ] {lavaman_run ();};
	game::self ().state (36.0f, G->lavaman_run21);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:223
void lavaman_run21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run21);
	// void() lavaman_run21 =[    $walk21, lavaman_run22 ] {lavaman_run ();};
	game::self ().state (37.0f, G->lavaman_run22);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:224
void lavaman_run22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run22);
	// void() lavaman_run22 =[    $walk22, lavaman_run23 ] {lavaman_run ();};
	game::self ().state (38.0f, G->lavaman_run23);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:225
void lavaman_run23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run23);
	// void() lavaman_run23 =[    $walk23, lavaman_run24 ] {lavaman_run ();};
	game::self ().state (39.0f, G->lavaman_run24);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:226
void lavaman_run24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run24);
	// void() lavaman_run24 =[    $walk24, lavaman_run25 ] {lavaman_run ();};
	game::self ().state (40.0f, G->lavaman_run25);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:227
void lavaman_run25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run25);
	// void() lavaman_run25 =[    $walk25, lavaman_run26 ] {lavaman_run ();};
	game::self ().state (41.0f, G->lavaman_run26);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:228
void lavaman_run26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run26);
	// void() lavaman_run26 =[    $walk26, lavaman_run27 ] {lavaman_run ();};
	game::self ().state (42.0f, G->lavaman_run27);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:229
void lavaman_run27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run27);
	// void() lavaman_run27 =[    $walk27, lavaman_run28 ] {lavaman_run ();};
	game::self ().state (43.0f, G->lavaman_run28);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:230
void lavaman_run28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run28);
	// void() lavaman_run28 =[    $walk28, lavaman_run29 ] {lavaman_run ();};
	game::self ().state (44.0f, G->lavaman_run29);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:231
void lavaman_run29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run29);
	// void() lavaman_run29 =[    $walk29, lavaman_run30 ] {lavaman_run ();};
	game::self ().state (45.0f, G->lavaman_run30);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:232
void lavaman_run30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run30);
	// void() lavaman_run30 =[    $walk30, lavaman_run31 ] {lavaman_run ();};
	game::self ().state (46.0f, G->lavaman_run31);
	qc::lavaman_run ();
}

// rogue_lavaman.qc:233
void lavaman_run31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_run31);
	// void() lavaman_run31 =[    $walk31, lavaman_run1 ] {};
	game::self ().state (47.0f, G->lavaman_run1);
}

// rogue_lavaman.qc:235
void lavaman_charge (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_charge);
	// void() lavaman_charge = { if(!self.mg3_lavaman) ai_charge(1); }; // (MG3's stands still as it throws)
	if (!QI (self->mg3_lavaman))
	{
		qc::ai_charge (self, 1.0f);
	}
}

// rogue_lavaman.qc:237
void lavaman_fire1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire1);
	// void() lavaman_fire1 =[ $attack1, lavaman_fire2 ] { ai_face();};
	self.state (57.0f, G->lavaman_fire2);
	qc::ai_face (self);
}

// rogue_lavaman.qc:238
void lavaman_fire2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire2);
	// void() lavaman_fire2 =[ $attack2, lavaman_fire3 ] {lavaman_charge();};
	self.state (58.0f, G->lavaman_fire3);
	qc::lavaman_charge (self);
}

// rogue_lavaman.qc:239
void lavaman_fire3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire3);
	// void() lavaman_fire3 =[ $attack3, lavaman_fire4 ] { ai_face();};
	self.state (59.0f, G->lavaman_fire4);
	qc::ai_face (self);
}

// rogue_lavaman.qc:240
void lavaman_fire4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire4);
	// void() lavaman_fire4 =[ $attack4, lavaman_fire5 ] {ai_face();};
	self.state (60.0f, G->lavaman_fire5);
	qc::ai_face (self);
}

// rogue_lavaman.qc:241
void lavaman_fire5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire5);
	// void() lavaman_fire5 =[ $attack5, lavaman_fire6 ] {lavaman_charge();};
	self.state (61.0f, G->lavaman_fire6);
	qc::lavaman_charge (self);
}

// rogue_lavaman.qc:242
void lavaman_fire6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire6);
	// void() lavaman_fire6 =[ $attack6, lavaman_fire7 ] {ai_face();};
	self.state (62.0f, G->lavaman_fire7);
	qc::ai_face (self);
}

// rogue_lavaman.qc:243
void lavaman_fire7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire7);
	// void() lavaman_fire7 =[ $attack7, lavaman_fire8 ] {lavaman_missile(1);};
	self.state (63.0f, G->lavaman_fire8);
	qc::lavaman_missile (self, 1.0f);
}

// rogue_lavaman.qc:244
void lavaman_fire8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire8);
	// void() lavaman_fire8 =[ $attack8, lavaman_fire9 ] {ai_face();};
	self.state (64.0f, G->lavaman_fire9);
	qc::ai_face (self);
}

// rogue_lavaman.qc:245
void lavaman_fire9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire9);
	// void() lavaman_fire9 =[ $attack9, lavaman_fire10 ] {ai_face();};
	self.state (65.0f, G->lavaman_fire10);
	qc::ai_face (self);
}

// rogue_lavaman.qc:246
void lavaman_fire10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire10);
	// void() lavaman_fire10 =[ $attack10, lavaman_fire11 ] {lavaman_charge();};
	self.state (66.0f, G->lavaman_fire11);
	qc::lavaman_charge (self);
}

// rogue_lavaman.qc:247
void lavaman_fire11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire11);
	// void() lavaman_fire11 =[ $attack11, lavaman_fire12 ] {ai_face();};
	self.state (67.0f, G->lavaman_fire12);
	qc::ai_face (self);
}

// rogue_lavaman.qc:248
void lavaman_fire12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire12);
	// void() lavaman_fire12 =[ $attack12, lavaman_fire13 ] {lavaman_charge();};
	self.state (68.0f, G->lavaman_fire13);
	qc::lavaman_charge (self);
}

// rogue_lavaman.qc:249
void lavaman_fire13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire13);
	// void() lavaman_fire13 =[ $attack13, lavaman_fire14 ] {ai_face();};
	self.state (69.0f, G->lavaman_fire14);
	qc::ai_face (self);
}

// rogue_lavaman.qc:250
void lavaman_fire14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire14);
	// void() lavaman_fire14 =[ $attack14, lavaman_fire15 ] {ai_face();};
	self.state (70.0f, G->lavaman_fire15);
	qc::ai_face (self);
}

// rogue_lavaman.qc:251
void lavaman_fire15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire15);
	// void() lavaman_fire15 =[ $attack15, lavaman_fire16 ] {lavaman_charge();};
	self.state (71.0f, G->lavaman_fire16);
	qc::lavaman_charge (self);
}

// rogue_lavaman.qc:252
void lavaman_fire16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire16);
	// void() lavaman_fire16 =[ $attack16, lavaman_fire17 ] {lavaman_charge();};
	self.state (72.0f, G->lavaman_fire17);
	qc::lavaman_charge (self);
}

// rogue_lavaman.qc:253
void lavaman_fire17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire17);
	// void() lavaman_fire17 =[ $attack17, lavaman_fire18 ] {ai_face();};
	self.state (73.0f, G->lavaman_fire18);
	qc::ai_face (self);
}

// rogue_lavaman.qc:254
void lavaman_fire18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire18);
	// void() lavaman_fire18 =[ $attack18, lavaman_fire19 ] {lavaman_missile(2);};
	self.state (74.0f, G->lavaman_fire19);
	qc::lavaman_missile (self, 2.0f);
}

// rogue_lavaman.qc:255
void lavaman_fire19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire19);
	// void() lavaman_fire19 =[ $attack19, lavaman_fire20 ] {ai_face();};
	self.state (75.0f, G->lavaman_fire20);
	qc::ai_face (self);
}

// rogue_lavaman.qc:256
void lavaman_fire20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire20);
	// void() lavaman_fire20 =[ $attack20, lavaman_fire21 ] {ai_face();};
	self.state (76.0f, G->lavaman_fire21);
	qc::ai_face (self);
}

// rogue_lavaman.qc:257
void lavaman_fire21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire21);
	// void() lavaman_fire21 =[ $attack21, lavaman_fire22 ] {ai_face();};
	self.state (77.0f, G->lavaman_fire22);
	qc::ai_face (self);
}

// rogue_lavaman.qc:258
void lavaman_fire22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire22);
	// void() lavaman_fire22 =[ $attack22, lavaman_fire23 ] {lavaman_charge();};
	self.state (78.0f, G->lavaman_fire23);
	qc::lavaman_charge (self);
}

// rogue_lavaman.qc:259
void lavaman_fire23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_fire23);
	// void() lavaman_fire23 =[ $attack23, lavaman_run1 ] {};
	game::self ().state (79.0f, G->lavaman_run1);
}

// rogue_lavaman.qc:261
void lavaman_shocka1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka1);
	// void() lavaman_shocka1 =[ $shocka1, lavaman_shocka2 ] {if(self.mg3_lavaman) sound(self, CHAN_VOICE, "boss1/pain.wav", 1, ATTN_NORM);};
	self.state (80.0f, G->lavaman_shocka2);
	if (self->mg3_lavaman != 0.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_pain_wav, 1.0f, G->TRUE_);
	}
}

// rogue_lavaman.qc:262
void lavaman_shocka2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka2);
	// void() lavaman_shocka2 =[ $shocka2, lavaman_shocka3 ] {};
	game::self ().state (81.0f, G->lavaman_shocka3);
}

// rogue_lavaman.qc:263
void lavaman_shocka3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka3);
	// void() lavaman_shocka3 =[ $shocka3, lavaman_shocka4 ] {};
	game::self ().state (82.0f, G->lavaman_shocka4);
}

// rogue_lavaman.qc:264
void lavaman_shocka4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka4);
	// void() lavaman_shocka4 =[ $shocka4, lavaman_shocka5 ] {};
	game::self ().state (83.0f, G->lavaman_shocka5);
}

// rogue_lavaman.qc:265
void lavaman_shocka5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka5);
	// void() lavaman_shocka5 =[ $shocka5, lavaman_shocka6 ] {};
	game::self ().state (84.0f, G->lavaman_shocka6);
}

// rogue_lavaman.qc:266
void lavaman_shocka6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka6);
	// void() lavaman_shocka6 =[ $shocka6, lavaman_shocka7 ] {};
	game::self ().state (85.0f, G->lavaman_shocka7);
}

// rogue_lavaman.qc:267
void lavaman_shocka7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka7);
	// void() lavaman_shocka7 =[ $shocka7, lavaman_shocka8 ] {};
	game::self ().state (86.0f, G->lavaman_shocka8);
}

// rogue_lavaman.qc:268
void lavaman_shocka8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka8);
	// void() lavaman_shocka8 =[ $shocka8, lavaman_shocka9 ] {};
	game::self ().state (87.0f, G->lavaman_shocka9);
}

// rogue_lavaman.qc:269
void lavaman_shocka9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka9);
	// void() lavaman_shocka9 =[ $shocka9, lavaman_shocka10 ] {};
	game::self ().state (88.0f, G->lavaman_shocka10);
}

// rogue_lavaman.qc:270
void lavaman_shocka10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_shocka10);
	// void() lavaman_shocka10 =[ $shocka10, lavaman_run1 ] {};
	game::self ().state (89.0f, G->lavaman_run1);
}

// rogue_lavaman.qc:273
void lavaman_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_pain);
	float t0, t1;
	// if(self.mg3_lavaman && self.count == 0)
	t0 = self->mg3_lavaman;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->count == 0.0f;
	}
	if (t0 && t1)
	{
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
		// self.pain_finished = time + 2;
		self.set (&qfields::pain_finished, G->time + 2.0f);
		// lavaman_shocka1();
		qc::lavaman_shocka1 (self);
		// return;
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(random() < 0.05)
	t0 = qbi::random () < 0.0500000007f;
	if (QI (t0))
	{
		// self.pain_finished = time + 2;
		self.set (&qfields::pain_finished, G->time + 2.0f);
		// lavaman_shocka1();
		qc::lavaman_shocka1 (self);
	}
	// };
}

// rogue_lavaman.qc:292
void lavaman_death1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death1);
	// void() lavaman_death1 = [$death1, lavaman_death2]
	self.state (48.0f, G->lavaman_death2);
	// sound(self, CHAN_VOICE, "boss1/death.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_death_wav, 1.0f, G->TRUE_);
	// };
}

// rogue_lavaman.qc:296
void lavaman_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death2);
	// void() lavaman_death2 = [$death2, lavaman_death3] {};
	game::self ().state (49.0f, G->lavaman_death3);
}

// rogue_lavaman.qc:297
void lavaman_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death3);
	// void() lavaman_death3 = [$death3, lavaman_death4] {};
	game::self ().state (50.0f, G->lavaman_death4);
}

// rogue_lavaman.qc:298
void lavaman_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death4);
	// void() lavaman_death4 = [$death4, lavaman_death5] {};
	game::self ().state (51.0f, G->lavaman_death5);
}

// rogue_lavaman.qc:299
void lavaman_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death5);
	// void() lavaman_death5 = [$death5, lavaman_death6] {};
	game::self ().state (52.0f, G->lavaman_death6);
}

// rogue_lavaman.qc:300
void lavaman_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death6);
	// void() lavaman_death6 = [$death6, lavaman_death7] {};
	game::self ().state (53.0f, G->lavaman_death7);
}

// rogue_lavaman.qc:301
void lavaman_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death7);
	// void() lavaman_death7 = [$death7, lavaman_death8] {};
	game::self ().state (54.0f, G->lavaman_death8);
}

// rogue_lavaman.qc:302
void lavaman_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death8);
	// void() lavaman_death8 = [$death8, lavaman_death9] {};
	game::self ().state (55.0f, G->lavaman_death9);
}

// rogue_lavaman.qc:303
void lavaman_death9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death9);
	glm::vec3 ternary;
	// void() lavaman_death9 = [$death9, lavaman_death10]
	self.state (56.0f, G->lavaman_death10);
	// sound(self, CHAN_BODY, "boss1/out1.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.mg3_lavaman ? self.origin - '0 0 50' : self.origin); // (MG3's in the lava below it)
	if (self->mg3_lavaman != 0.0f)
	{
		ternary = self->origin - glm::vec3 (0.0f, 0.0f, 50.0f);
	}
	else
	{
		ternary = self->origin;
	}
	qc::WriteVec3 (to::everyoneLossy (), ternary);
	// };
}

// rogue_lavaman.qc:311
void lavaman_death10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_death10);
	// void() lavaman_death10 = [$death9, lavaman_death10]
	self.state (56.0f, G->lavaman_death10);
	// if(self.mg3_lavaman)
	if (self->mg3_lavaman != 0.0f)
	{
		// remove(self); // (MG3's sinks without a blast)
		bi::remove (self);
		// return;
		return;
	}
	// remove(self);
	bi::remove (self);
	// };
}

// rogue_lavaman.qc:322
void lavaman_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_touch);
	float damg;
	glm::vec3 v0, v1;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;        // don't explode on owner
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == G->CONTENT_SKY_)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// damg = 40;
	damg = 40.0f;
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// if(other.classname == "monster_shambler")
		if (QCPP_SEQ (E (G->other)->classname, qstr::monster_shambler))
		{
			// damg = damg * 0.5;    // mostly immune
			damg = damg * 0.5f;
		}
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_Damage(other, self, self.owner, damg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg);
	}
	// T_RadiusDamage(self, self.owner, 40, other);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 40.0f, G->other);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E (G->self)->origin;
	v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion ();
	qc::BecomeExplosion (game::self ());
	// };
}

// rogue_lavaman.qc:359
void lavaman_missile (Ent self, float AttackNumber)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_missile);
	float t, ternary, t0;
	int fireball;
	glm::vec3 org, vec, d, v0, v1;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// if(self.mg3_lavaman)
	if (self->mg3_lavaman != 0.0f)
	{
		// org = self.origin + v_forward*40 + v_right*65 * (AttackNumber == 1 ? 1 : -1) + v_up*90; // (MG3's hands)
		v0 = self->origin + (G->v_forward * 40.0f);
		v1 = G->v_right * 65.0f;
		if (AttackNumber == 1.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = -1.0f;
		}
		v0 = v0 + (v1 * ternary);
		org = v0 + (G->v_up * 90.0f);
		// else if(AttackNumber == 1)
	}
	else if (AttackNumber == 1.0f)
	{
		// org = self.origin + v_forward*40 + v_right*65 + v_up*130;
		v0 = self->origin + (G->v_forward * 40.0f);
		v0 = v0 + (G->v_right * 65.0f);
		org = v0 + (G->v_up * 130.0f);
		// else
		// ASSERT(AttackNumber == 2);
	}
	else
	{
		if (!(AttackNumber == 2.0f))
		{
			bi::bprint (qstr::assertion_failure_nl_lavaman_missile_at);
		}
		// org = self.origin + v_forward*40 - v_right*75 + v_up*125;
		v0 = self->origin + (G->v_forward * 40.0f);
		v0 = v0 - (G->v_right * 75.0f);
		org = v0 + (G->v_up * 125.0f);
		// if(!VR_AI_ShotReady(org)) { return; }
	}
	t0 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t0))
	{
		return;
	}
	// d = VR_AI_Origin(self.enemy);
	d = qc::VR_AI_Origin (self, self->enemy);
	// t = vlen(d - org);
	t = qbi::vlen (d - org);
	// t = t / 380;
	t = t / 380.0f;
	// if(t > 1.75)
	if (t > 1.75f)
	{
		// t = 1.75;
		t = 1.75f;
	}
	// if(t < 1)
	if (t < 1.0f)
	{
		// t = 1;
		t = 1.0f;
	}
	// vec = normalize(d - org);
	vec = qbi::normalize (d - org);
	// fireball = spawn();
	fireball = bi::spawn ().ofs ();
	// fireball.owner = self;
	Ent (fireball).set (&qfields::owner, self);
	// VR_AI_Tag(fireball);
	qc::VR_AI_Tag (self, Ent (fireball));
	// fireball.movetype = MOVETYPE_BOUNCE;
	Ent (fireball).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// fireball.solid = SOLID_BBOX;
	Ent (fireball).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// fireball.angles = vectoangles(vec);
	Ent (fireball).set (&qfields::angles, bi::vectoangles (vec));
	// fireball.touch = lavaman_touch;
	Ent (fireball).set (&qfields::touch, G->lavaman_touch);
	// fireball.classname = "lavaman_ball";
	Ent (fireball).set (&qfields::classname, qstr::lavaman_ball);
	// setmodel(fireball, "progs/lavaball.mdl");
	bi::setmodel (Ent (fireball), qstr::progs_lavaball_mdl);
	// setsize(fireball, '0 0 0', '0 0 0');
	bi::setsize (Ent (fireball), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(fireball, org);
	bi::setorigin (Ent (fireball), org);
	// fireball.velocity = vec * 600 * t;
	Ent (fireball).set (&qfields::velocity, (vec * 600.0f) * t);
	// fireball.velocity_z = fireball.velocity_z + (200 * t);
	t0 = E (fireball)->velocity.z + (200.0f * t);
	QSETF (fireball, fld::velocity_z, 383582, t0);
	// fireball.avelocity = '200 100 300';
	Ent (fireball).set (&qfields::avelocity, glm::vec3 (200.0f, 100.0f, 300.0f));
	// fireball.think = SUB_Remove;
	Ent (fireball).set (&qfields::think, G->SUB_Remove);
	// fireball.nextthink = time + 6;
	Ent (fireball).set (&qfields::nextthink, G->time + 6.0f);
	// sound(self, CHAN_WEAPON, "boss1/throw.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::boss1_throw_wav, 1.0f, G->TRUE_);
	// if(self.enemy.health <= 0)
	if (E (self->enemy)->health <= 0.0f)
	{
		// lavaman_idle1();
		qc::lavaman_idle1 (self);
	}
	// };
}

// rogue_lavaman.qc:422
void lavaman_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lavaman_awake);
	float ternary;
	int ternary_77500, t0;
	glm::vec3 ternary_77501;
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = self.mg3_lavaman ? MOVETYPE_FLY : MOVETYPE_STEP; // (MG3's stays at the lava's surface)
	if (self->mg3_lavaman != 0.0f)
	{
		ternary = G->AID_LAVA_NAILS_;
	}
	else
	{
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	self.set (&qfields::movetype, ternary);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// self.ideal_yaw = self.angles * '0 1 0';
	self.set (&qfields::ideal_yaw, qdot (self->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// if(!self.yaw_speed)
	if (!QI (self->yaw_speed))
	{
		// self.yaw_speed = 20;
		self.set (&qfields::yaw_speed, 20.0f);
	}
	// setmodel(self, self.mg3_lavaman ? "owned/mg3/progs/lavaman.mdl" : "progs/lavaman.mdl");
	if (self->mg3_lavaman != 0.0f)
	{
		ternary_77500 = qstr::owned_mg3_progs_lavaman_mdl.id ();
	}
	else
	{
		ternary_77500 = qstr::progs_lavaman_mdl.id ();
	}
	bi::setmodel (self, Str (ternary_77500));
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	bi::setsize (self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// self.view_ofs = '0 0 48';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 48.0f));
	// self.health = 1250 + (250 * cvar_hget(cvarh_skill));
	t0 = QI (250.0f * qbi::cvar_hget (G->cvarh_skill));
	self.set (&qfields::health, 1250.0f + QF (t0));
	// self.th_stand = lavaman_idle1;
	self.set (&qfields::th_stand, G->lavaman_idle1);
	// self.th_walk = lavaman_walk1;
	self.set (&qfields::th_walk, G->lavaman_walk1);
	// self.th_run = lavaman_walk1;
	self.set (&qfields::th_run, G->lavaman_walk1);
	// self.th_missile = lavaman_fire1;
	self.set (&qfields::th_missile, G->lavaman_fire1);
	// self.th_pain = lavaman_pain;
	self.set (&qfields::th_pain, G->lavaman_pain);
	// self.th_die = lavaman_death1;
	self.set (&qfields::th_die, G->lavaman_death1);
	// self.th_melee = lavaman_fire1;
	self.set (&qfields::th_melee, G->lavaman_fire1);
	// if(self.mg3_lavaman)
	if (self->mg3_lavaman != 0.0f)
	{
		// self.use = lavaman_force_death; // (MG3's: used again, it dies, counted, its targets fired)
		self.set (&qfields::use, G->lavaman_force_death);
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.mg3_lavaman ? self.origin - '0 0 50' : self.origin);
	if (self->mg3_lavaman != 0.0f)
	{
		ternary_77501 = self->origin - glm::vec3 (0.0f, 0.0f, 50.0f);
	}
	else
	{
		ternary_77501 = self->origin;
	}
	qc::WriteVec3 (to::everyoneLossy (), ternary_77501);
	// if(!VR_ItemUtil_EntHasItem(activator, IID_INVISIBILITY))
	t0 = QI (qc::VR_ItemUtil_EntHasItem (G->activator, G->AID_PLASMA_));
	if (!t0)
	{
		// if(!(activator.flags & FL_NOTARGET))
		if (!QI ((float)((int)E (G->activator)->flags & (int)G->VR_HANDGUARD_MAIN_)))
		{
			// if(activator.classname == "player")
			if (QCPP_SEQ (E (G->activator)->classname, qstr::player))
			{
				// self.enemy = activator;
				self.set (&qfields::enemy, G->activator);
			}
			// if(!self.mg3_lavaman)
		}
	}
	if (!QI (self->mg3_lavaman))
	{
		// droptofloor();
		bi::droptofloor ();
	}
	// lavaman_rise1();
	qc::lavaman_rise1 (self);
	// };
}

/*QUAKED monster_lava_man (1 0 0) (-32 -32 -24) (32 32 64) Ambush Sleeping
*/
// rogue_lavaman.qc:473
void monster_lava_man (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_lava_man);
	float t0;
	// if(MG3_Campaign())
	t0 = qc::MG3_Campaign () != 0.0f;
	if (QI (t0))
	{
		// self.mg3_lavaman = TRUE; // (Dawn of the Machine's maps' lava men are MG3's: vr_mg3_lavaman.qc)
		self.set (&qfields::mg3_lavaman, G->TRUE_);
	}
	// if(self.mg3_lavaman)
	if (self->mg3_lavaman != 0.0f)
	{
		// MG3_LavaMan_Spawn();
		qc::MG3_LavaMan_Spawn (self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/lavaball.mdl", "progs/lavaman.mdl", "sound/boss1/death.wav", "sound/boss1/out1.wav") && VR_Has4("sound/boss1/pain.wav",
	t0 = qc::VR_Has4 (qstr::progs_lavaball_mdl, qstr::progs_lavaman_mdl, qstr::sound_boss1_death_wav, qstr::sound_boss1_out1_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_boss1_pain_wav,
		                              qstr::sound_boss1_sight1_wav,
		                              qstr::sound_boss1_throw_wav,
		                              qstr::sound_misc_power_wav);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_weapons_rocket1i_wav, qstr::empty, qstr::empty, qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/lavaman.mdl");
	bi::precache_model (qstr::progs_lavaman_mdl);
	// precache_model("progs/lavaball.mdl");
	bi::precache_model (qstr::progs_lavaball_mdl);
	// precache_sound("weapons/rocket1i.wav");
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound("boss1/out1.wav");
	bi::precache_sound (qstr::boss1_out1_wav);
	// precache_sound("boss1/sight1.wav");
	bi::precache_sound (qstr::boss1_sight1_wav);
	// precache_sound("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// precache_sound("boss1/throw.wav");
	bi::precache_sound (qstr::boss1_throw_wav);
	// precache_sound("boss1/pain.wav");
	bi::precache_sound (qstr::boss1_pain_wav);
	// precache_sound("boss1/death.wav");
	bi::precache_sound (qstr::boss1_death_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if(self.spawnflags & 2)
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.use = lavaman_awake;
		self.set (&qfields::use, G->lavaman_awake);
		// return;
		return;
	}
	// lavaman_awake();
	qc::lavaman_awake (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void LavaManCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::LavaManCheckAttack ();
}
void lavaman_hunt ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_hunt (game::self ());
	QCPP_DONEG ();
}
void lavaman_rise1 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise1 (game::self ());
	QCPP_DONEG ();
}
void lavaman_rise2 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise2 (game::self ());
	QCPP_DONEG ();
}
void lavaman_rise3 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise3 ();
	QCPP_DONEG ();
}
void lavaman_rise4 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise4 ();
	QCPP_DONEG ();
}
void lavaman_rise5 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise5 ();
	QCPP_DONEG ();
}
void lavaman_rise6 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise6 ();
	QCPP_DONEG ();
}
void lavaman_rise7 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise7 ();
	QCPP_DONEG ();
}
void lavaman_rise8 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise8 ();
	QCPP_DONEG ();
}
void lavaman_rise9 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise9 ();
	QCPP_DONEG ();
}
void lavaman_rise10 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise10 ();
	QCPP_DONEG ();
}
void lavaman_rise11 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise11 ();
	QCPP_DONEG ();
}
void lavaman_rise12 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise12 ();
	QCPP_DONEG ();
}
void lavaman_rise13 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise13 ();
	QCPP_DONEG ();
}
void lavaman_rise14 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise14 ();
	QCPP_DONEG ();
}
void lavaman_rise15 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise15 ();
	QCPP_DONEG ();
}
void lavaman_rise16 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise16 ();
	QCPP_DONEG ();
}
void lavaman_rise17 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_rise17 ();
	QCPP_DONEG ();
}
void lavaman_stand ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_stand ();
	QCPP_DONEG ();
}
void lavaman_idle1 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_idle1 (game::self ());
	QCPP_DONEG ();
}
void lavaman_idle2 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_idle2 ();
	QCPP_DONEG ();
}
void lavaman_idle3 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_idle3 ();
	QCPP_DONEG ();
}
void lavaman_idle4 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_idle4 ();
	QCPP_DONEG ();
}
void lavaman_idle5 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_idle5 ();
	QCPP_DONEG ();
}
void lavaman_idle6 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_idle6 ();
	QCPP_DONEG ();
}
void lavaman_idle7 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_idle7 ();
	QCPP_DONEG ();
}
void lavaman_idle8 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_idle8 ();
	QCPP_DONEG ();
}
void lavaman_idle9 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_idle9 ();
	QCPP_DONEG ();
}
void lavaman_walk ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk ();
	QCPP_DONEG ();
}
void lavaman_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk1 ();
	QCPP_DONEG ();
}
void lavaman_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk2 ();
	QCPP_DONEG ();
}
void lavaman_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk3 ();
	QCPP_DONEG ();
}
void lavaman_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk4 ();
	QCPP_DONEG ();
}
void lavaman_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk5 ();
	QCPP_DONEG ();
}
void lavaman_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk6 ();
	QCPP_DONEG ();
}
void lavaman_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk7 ();
	QCPP_DONEG ();
}
void lavaman_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk8 ();
	QCPP_DONEG ();
}
void lavaman_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk9 ();
	QCPP_DONEG ();
}
void lavaman_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk10 ();
	QCPP_DONEG ();
}
void lavaman_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk11 ();
	QCPP_DONEG ();
}
void lavaman_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk12 ();
	QCPP_DONEG ();
}
void lavaman_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk13 ();
	QCPP_DONEG ();
}
void lavaman_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk14 ();
	QCPP_DONEG ();
}
void lavaman_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk15 ();
	QCPP_DONEG ();
}
void lavaman_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk16 ();
	QCPP_DONEG ();
}
void lavaman_walk17 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk17 ();
	QCPP_DONEG ();
}
void lavaman_walk18 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk18 ();
	QCPP_DONEG ();
}
void lavaman_walk19 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk19 ();
	QCPP_DONEG ();
}
void lavaman_walk20 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk20 ();
	QCPP_DONEG ();
}
void lavaman_walk21 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk21 ();
	QCPP_DONEG ();
}
void lavaman_walk22 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk22 ();
	QCPP_DONEG ();
}
void lavaman_walk23 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk23 ();
	QCPP_DONEG ();
}
void lavaman_walk24 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk24 ();
	QCPP_DONEG ();
}
void lavaman_walk25 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk25 ();
	QCPP_DONEG ();
}
void lavaman_walk26 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk26 ();
	QCPP_DONEG ();
}
void lavaman_walk27 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk27 ();
	QCPP_DONEG ();
}
void lavaman_walk28 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk28 ();
	QCPP_DONEG ();
}
void lavaman_walk29 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk29 ();
	QCPP_DONEG ();
}
void lavaman_walk30 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk30 ();
	QCPP_DONEG ();
}
void lavaman_walk31 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk31 ();
	QCPP_DONEG ();
}
void lavaman_run ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run ();
	QCPP_DONEG ();
}
void lavaman_run1 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run1 ();
	QCPP_DONEG ();
}
void lavaman_run2 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run2 ();
	QCPP_DONEG ();
}
void lavaman_run3 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run3 ();
	QCPP_DONEG ();
}
void lavaman_run4 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run4 ();
	QCPP_DONEG ();
}
void lavaman_run5 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run5 ();
	QCPP_DONEG ();
}
void lavaman_run6 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run6 ();
	QCPP_DONEG ();
}
void lavaman_run7 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run7 ();
	QCPP_DONEG ();
}
void lavaman_run8 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run8 ();
	QCPP_DONEG ();
}
void lavaman_run9 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run9 ();
	QCPP_DONEG ();
}
void lavaman_run10 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run10 ();
	QCPP_DONEG ();
}
void lavaman_run11 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run11 ();
	QCPP_DONEG ();
}
void lavaman_run12 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run12 ();
	QCPP_DONEG ();
}
void lavaman_run13 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run13 ();
	QCPP_DONEG ();
}
void lavaman_run14 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run14 ();
	QCPP_DONEG ();
}
void lavaman_run15 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run15 ();
	QCPP_DONEG ();
}
void lavaman_run16 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run16 ();
	QCPP_DONEG ();
}
void lavaman_run17 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run17 ();
	QCPP_DONEG ();
}
void lavaman_run18 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run18 ();
	QCPP_DONEG ();
}
void lavaman_run19 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run19 ();
	QCPP_DONEG ();
}
void lavaman_run20 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run20 ();
	QCPP_DONEG ();
}
void lavaman_run21 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run21 ();
	QCPP_DONEG ();
}
void lavaman_run22 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run22 ();
	QCPP_DONEG ();
}
void lavaman_run23 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run23 ();
	QCPP_DONEG ();
}
void lavaman_run24 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run24 ();
	QCPP_DONEG ();
}
void lavaman_run25 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run25 ();
	QCPP_DONEG ();
}
void lavaman_run26 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run26 ();
	QCPP_DONEG ();
}
void lavaman_run27 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run27 ();
	QCPP_DONEG ();
}
void lavaman_run28 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run28 ();
	QCPP_DONEG ();
}
void lavaman_run29 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run29 ();
	QCPP_DONEG ();
}
void lavaman_run30 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run30 ();
	QCPP_DONEG ();
}
void lavaman_run31 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run31 ();
	QCPP_DONEG ();
}
void lavaman_charge ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_charge (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire1 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire1 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire2 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire2 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire3 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire3 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire4 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire4 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire5 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire5 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire6 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire6 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire7 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire7 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire8 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire8 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire9 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire9 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire10 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire10 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire11 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire11 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire12 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire12 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire13 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire13 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire14 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire14 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire15 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire15 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire16 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire16 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire17 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire17 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire18 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire18 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire19 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire19 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire20 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire20 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire21 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire21 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire22 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire22 (game::self ());
	QCPP_DONEG ();
}
void lavaman_fire23 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_fire23 ();
	QCPP_DONEG ();
}
void lavaman_shocka1 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka1 (game::self ());
	QCPP_DONEG ();
}
void lavaman_shocka2 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka2 ();
	QCPP_DONEG ();
}
void lavaman_shocka3 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka3 ();
	QCPP_DONEG ();
}
void lavaman_shocka4 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka4 ();
	QCPP_DONEG ();
}
void lavaman_shocka5 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka5 ();
	QCPP_DONEG ();
}
void lavaman_shocka6 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka6 ();
	QCPP_DONEG ();
}
void lavaman_shocka7 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka7 ();
	QCPP_DONEG ();
}
void lavaman_shocka8 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka8 ();
	QCPP_DONEG ();
}
void lavaman_shocka9 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka9 ();
	QCPP_DONEG ();
}
void lavaman_shocka10 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_shocka10 ();
	QCPP_DONEG ();
}
void lavaman_pain ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void lavaman_death1 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death1 (game::self ());
	QCPP_DONEG ();
}
void lavaman_death2 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death2 ();
	QCPP_DONEG ();
}
void lavaman_death3 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death3 ();
	QCPP_DONEG ();
}
void lavaman_death4 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death4 ();
	QCPP_DONEG ();
}
void lavaman_death5 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death5 ();
	QCPP_DONEG ();
}
void lavaman_death6 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death6 ();
	QCPP_DONEG ();
}
void lavaman_death7 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death7 ();
	QCPP_DONEG ();
}
void lavaman_death8 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death8 ();
	QCPP_DONEG ();
}
void lavaman_death9 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death9 (game::self ());
	QCPP_DONEG ();
}
void lavaman_death10 ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_death10 (game::self ());
	QCPP_DONEG ();
}
void lavaman_touch ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_touch ();
	QCPP_DONEG ();
}
void lavaman_missile ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_missile (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void lavaman_awake ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_awake (game::self ());
	QCPP_DONEG ();
}
void monster_lava_man ()
{
	float* const qg = qcvm->globals;
	qc::monster_lava_man (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
