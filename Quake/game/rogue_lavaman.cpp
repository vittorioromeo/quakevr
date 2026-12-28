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
static void lavaman_idle1_act (Ent self)
{
	QCPP_VM ();
	// void() lavaman_idle1    =[    $walk1, lavaman_idle2 ]
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "boss1/sight1.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_sight1_wav, 1.0f, G->TRUE_);
	}
	// };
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

// rogue_lavaman.qc:261
static void lavaman_shocka1_act (Ent self)
{
	QCPP_VM ();
	// void() lavaman_shocka1 =[ $shocka1, lavaman_shocka2 ] {if(self.mg3_lavaman) sound(self, CHAN_VOICE, "boss1/pain.wav", 1, ATTN_NORM);};
	if (self->mg3_lavaman != 0.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_pain_wav, 1.0f, G->TRUE_);
	}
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
		game::playFrame (G->lavaman_shocka1, self);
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
		game::playFrame (G->lavaman_shocka1, self);
	}
	// };
}

// rogue_lavaman.qc:303
static void lavaman_death9_act (Ent self)
{
	QCPP_VM ();
	// void() lavaman_death9 = [$death9, lavaman_death10]
	glm::vec3 ternary;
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
static void lavaman_death10_act (Ent self)
{
	// void() lavaman_death10 = [$death9, lavaman_death10]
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
		game::playFrame (G->lavaman_idle1, self);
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
	game::playFrame (G->lavaman_rise1, self);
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

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_lavaman[] = {
	// rogue_lavaman.qc:102
	{fnum::lavaman_rise1, 0, fnum::lavaman_rise2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, qstr::boss1_out1_wav, 1.0f, G->TRUE_); }}, // $rise1
	{fnum::lavaman_rise2, 1, fnum::lavaman_rise3, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_sight1_wav, 1.0f, G->TRUE_); }}, // $rise2
	{fnum::lavaman_rise3, 2, fnum::lavaman_rise4}, // $rise3
	{fnum::lavaman_rise4, 3, fnum::lavaman_rise5}, // $rise4
	{fnum::lavaman_rise5, 4, fnum::lavaman_rise6}, // $rise5
	{fnum::lavaman_rise6, 5, fnum::lavaman_rise7}, // $rise6
	{fnum::lavaman_rise7, 6, fnum::lavaman_rise8}, // $rise7
	{fnum::lavaman_rise8, 7, fnum::lavaman_rise9}, // $rise8
	{fnum::lavaman_rise9, 8, fnum::lavaman_rise10}, // $rise9
	{fnum::lavaman_rise10, 9, fnum::lavaman_rise11}, // $rise10
	{fnum::lavaman_rise11, 10, fnum::lavaman_rise12}, // $rise11
	{fnum::lavaman_rise12, 11, fnum::lavaman_rise13}, // $rise12
	{fnum::lavaman_rise13, 12, fnum::lavaman_rise14}, // $rise13
	{fnum::lavaman_rise14, 13, fnum::lavaman_rise15}, // $rise14
	{fnum::lavaman_rise15, 14, fnum::lavaman_rise16}, // $rise15
	{fnum::lavaman_rise16, 15, fnum::lavaman_rise17}, // $rise16
	{fnum::lavaman_rise17, 16, fnum::lavaman_fire1}, // $rise17

	// rogue_lavaman.qc:136
	{fnum::lavaman_idle1, 17, fnum::lavaman_idle2, lavaman_idle1_act}, // $walk1
	{fnum::lavaman_idle2, 18, fnum::lavaman_idle3, [] (Ent) { qc::lavaman_stand (); }}, // $walk2
	{fnum::lavaman_idle3, 19, fnum::lavaman_idle4, [] (Ent) { qc::lavaman_stand (); }}, // $walk3
	{fnum::lavaman_idle4, 20, fnum::lavaman_idle5, [] (Ent) { qc::lavaman_stand (); }}, // $walk4
	{fnum::lavaman_idle5, 21, fnum::lavaman_idle6, [] (Ent) { qc::lavaman_stand (); }}, // $walk5
	{fnum::lavaman_idle6, 20, fnum::lavaman_idle7, [] (Ent) { qc::lavaman_stand (); }}, // $walk4
	{fnum::lavaman_idle7, 19, fnum::lavaman_idle8, [] (Ent) { qc::lavaman_stand (); }}, // $walk3
	{fnum::lavaman_idle8, 18, fnum::lavaman_idle9, [] (Ent) { qc::lavaman_stand (); }}, // $walk2
	{fnum::lavaman_idle9, 17, fnum::lavaman_idle1, [] (Ent) { qc::lavaman_stand (); }}, // $walk1

	// rogue_lavaman.qc:162
	{fnum::lavaman_walk1, 17, fnum::lavaman_walk2, [] (Ent) { qc::lavaman_walk (); }}, // $walk1
	{fnum::lavaman_walk2, 18, fnum::lavaman_walk3, [] (Ent) { qc::lavaman_walk (); }}, // $walk2
	{fnum::lavaman_walk3, 19, fnum::lavaman_walk4, [] (Ent) { qc::lavaman_walk (); }}, // $walk3
	{fnum::lavaman_walk4, 20, fnum::lavaman_walk5, [] (Ent) { qc::lavaman_walk (); }}, // $walk4
	{fnum::lavaman_walk5, 21, fnum::lavaman_walk6, [] (Ent) { qc::lavaman_walk (); }}, // $walk5
	{fnum::lavaman_walk6, 22, fnum::lavaman_walk7, [] (Ent) { qc::lavaman_walk (); }}, // $walk6
	{fnum::lavaman_walk7, 23, fnum::lavaman_walk8, [] (Ent) { qc::lavaman_walk (); }}, // $walk7
	{fnum::lavaman_walk8, 24, fnum::lavaman_walk9, [] (Ent) { qc::lavaman_walk (); }}, // $walk8
	{fnum::lavaman_walk9, 25, fnum::lavaman_walk10, [] (Ent) { qc::lavaman_walk (); }}, // $walk9
	{fnum::lavaman_walk10, 26, fnum::lavaman_walk11, [] (Ent) { qc::lavaman_walk (); }}, // $walk10
	{fnum::lavaman_walk11, 27, fnum::lavaman_walk12, [] (Ent) { qc::lavaman_walk (); }}, // $walk11
	{fnum::lavaman_walk12, 28, fnum::lavaman_walk13, [] (Ent) { qc::lavaman_walk (); }}, // $walk12
	{fnum::lavaman_walk13, 29, fnum::lavaman_walk14, [] (Ent) { qc::lavaman_walk (); }}, // $walk13
	{fnum::lavaman_walk14, 30, fnum::lavaman_walk15, [] (Ent) { qc::lavaman_walk (); }}, // $walk14
	{fnum::lavaman_walk15, 31, fnum::lavaman_walk16, [] (Ent) { qc::lavaman_walk (); }}, // $walk15
	{fnum::lavaman_walk16, 32, fnum::lavaman_walk17, [] (Ent) { qc::lavaman_walk (); }}, // $walk16
	{fnum::lavaman_walk17, 33, fnum::lavaman_walk18, [] (Ent) { qc::lavaman_walk (); }}, // $walk17
	{fnum::lavaman_walk18, 34, fnum::lavaman_walk19, [] (Ent) { qc::lavaman_walk (); }}, // $walk18
	{fnum::lavaman_walk19, 35, fnum::lavaman_walk20, [] (Ent) { qc::lavaman_walk (); }}, // $walk19
	{fnum::lavaman_walk20, 36, fnum::lavaman_walk21, [] (Ent) { qc::lavaman_walk (); }}, // $walk20
	{fnum::lavaman_walk21, 37, fnum::lavaman_walk22, [] (Ent) { qc::lavaman_walk (); }}, // $walk21
	{fnum::lavaman_walk22, 38, fnum::lavaman_walk23, [] (Ent) { qc::lavaman_walk (); }}, // $walk22
	{fnum::lavaman_walk23, 39, fnum::lavaman_walk24, [] (Ent) { qc::lavaman_walk (); }}, // $walk23
	{fnum::lavaman_walk24, 40, fnum::lavaman_walk25, [] (Ent) { qc::lavaman_walk (); }}, // $walk24
	{fnum::lavaman_walk25, 41, fnum::lavaman_walk26, [] (Ent) { qc::lavaman_walk (); }}, // $walk25
	{fnum::lavaman_walk26, 42, fnum::lavaman_walk27, [] (Ent) { qc::lavaman_walk (); }}, // $walk26
	{fnum::lavaman_walk27, 43, fnum::lavaman_walk28, [] (Ent) { qc::lavaman_walk (); }}, // $walk27
	{fnum::lavaman_walk28, 44, fnum::lavaman_walk29, [] (Ent) { qc::lavaman_walk (); }}, // $walk28
	{fnum::lavaman_walk29, 45, fnum::lavaman_walk30, [] (Ent) { qc::lavaman_walk (); }}, // $walk29
	{fnum::lavaman_walk30, 46, fnum::lavaman_walk31, [] (Ent) { qc::lavaman_walk (); }}, // $walk30
	{fnum::lavaman_walk31, 47, fnum::lavaman_walk1}, // $walk31

	// rogue_lavaman.qc:203
	{fnum::lavaman_run1, 17, fnum::lavaman_run2, [] (Ent) { qc::lavaman_run (); }}, // $walk1
	{fnum::lavaman_run2, 18, fnum::lavaman_run3, [] (Ent) { qc::lavaman_run (); }}, // $walk2
	{fnum::lavaman_run3, 19, fnum::lavaman_run4, [] (Ent) { qc::lavaman_run (); }}, // $walk3
	{fnum::lavaman_run4, 20, fnum::lavaman_run5, [] (Ent) { qc::lavaman_run (); }}, // $walk4
	{fnum::lavaman_run5, 21, fnum::lavaman_run6, [] (Ent) { qc::lavaman_run (); }}, // $walk5
	{fnum::lavaman_run6, 22, fnum::lavaman_run7, [] (Ent) { qc::lavaman_run (); }}, // $walk6
	{fnum::lavaman_run7, 23, fnum::lavaman_run8, [] (Ent) { qc::lavaman_run (); }}, // $walk7
	{fnum::lavaman_run8, 24, fnum::lavaman_run9, [] (Ent) { qc::lavaman_run (); }}, // $walk8
	{fnum::lavaman_run9, 25, fnum::lavaman_run10, [] (Ent) { qc::lavaman_run (); }}, // $walk9
	{fnum::lavaman_run10, 26, fnum::lavaman_run11, [] (Ent) { qc::lavaman_run (); }}, // $walk10
	{fnum::lavaman_run11, 27, fnum::lavaman_run12, [] (Ent) { qc::lavaman_run (); }}, // $walk11
	{fnum::lavaman_run12, 28, fnum::lavaman_run13, [] (Ent) { qc::lavaman_run (); }}, // $walk12
	{fnum::lavaman_run13, 29, fnum::lavaman_run14, [] (Ent) { qc::lavaman_run (); }}, // $walk13
	{fnum::lavaman_run14, 30, fnum::lavaman_run15, [] (Ent) { qc::lavaman_run (); }}, // $walk14
	{fnum::lavaman_run15, 31, fnum::lavaman_run16, [] (Ent) { qc::lavaman_run (); }}, // $walk15
	{fnum::lavaman_run16, 32, fnum::lavaman_run17, [] (Ent) { qc::lavaman_run (); }}, // $walk16
	{fnum::lavaman_run17, 33, fnum::lavaman_run18, [] (Ent) { qc::lavaman_run (); }}, // $walk17
	{fnum::lavaman_run18, 34, fnum::lavaman_run19, [] (Ent) { qc::lavaman_run (); }}, // $walk18
	{fnum::lavaman_run19, 35, fnum::lavaman_run20, [] (Ent) { qc::lavaman_run (); }}, // $walk19
	{fnum::lavaman_run20, 36, fnum::lavaman_run21, [] (Ent) { qc::lavaman_run (); }}, // $walk20
	{fnum::lavaman_run21, 37, fnum::lavaman_run22, [] (Ent) { qc::lavaman_run (); }}, // $walk21
	{fnum::lavaman_run22, 38, fnum::lavaman_run23, [] (Ent) { qc::lavaman_run (); }}, // $walk22
	{fnum::lavaman_run23, 39, fnum::lavaman_run24, [] (Ent) { qc::lavaman_run (); }}, // $walk23
	{fnum::lavaman_run24, 40, fnum::lavaman_run25, [] (Ent) { qc::lavaman_run (); }}, // $walk24
	{fnum::lavaman_run25, 41, fnum::lavaman_run26, [] (Ent) { qc::lavaman_run (); }}, // $walk25
	{fnum::lavaman_run26, 42, fnum::lavaman_run27, [] (Ent) { qc::lavaman_run (); }}, // $walk26
	{fnum::lavaman_run27, 43, fnum::lavaman_run28, [] (Ent) { qc::lavaman_run (); }}, // $walk27
	{fnum::lavaman_run28, 44, fnum::lavaman_run29, [] (Ent) { qc::lavaman_run (); }}, // $walk28
	{fnum::lavaman_run29, 45, fnum::lavaman_run30, [] (Ent) { qc::lavaman_run (); }}, // $walk29
	{fnum::lavaman_run30, 46, fnum::lavaman_run31, [] (Ent) { qc::lavaman_run (); }}, // $walk30
	{fnum::lavaman_run31, 47, fnum::lavaman_run1}, // $walk31

	// rogue_lavaman.qc:237
	{fnum::lavaman_fire1, 57, fnum::lavaman_fire2, [] (Ent self) { qc::ai_face (self); }}, // $attack1
	{fnum::lavaman_fire2, 58, fnum::lavaman_fire3, [] (Ent self) { qc::lavaman_charge (self); }}, // $attack2
	{fnum::lavaman_fire3, 59, fnum::lavaman_fire4, [] (Ent self) { qc::ai_face (self); }}, // $attack3
	{fnum::lavaman_fire4, 60, fnum::lavaman_fire5, [] (Ent self) { qc::ai_face (self); }}, // $attack4
	{fnum::lavaman_fire5, 61, fnum::lavaman_fire6, [] (Ent self) { qc::lavaman_charge (self); }}, // $attack5
	{fnum::lavaman_fire6, 62, fnum::lavaman_fire7, [] (Ent self) { qc::ai_face (self); }}, // $attack6
	{fnum::lavaman_fire7, 63, fnum::lavaman_fire8, [] (Ent self) { qc::lavaman_missile (self, 1.0f); }}, // $attack7
	{fnum::lavaman_fire8, 64, fnum::lavaman_fire9, [] (Ent self) { qc::ai_face (self); }}, // $attack8
	{fnum::lavaman_fire9, 65, fnum::lavaman_fire10, [] (Ent self) { qc::ai_face (self); }}, // $attack9
	{fnum::lavaman_fire10, 66, fnum::lavaman_fire11, [] (Ent self) { qc::lavaman_charge (self); }}, // $attack10
	{fnum::lavaman_fire11, 67, fnum::lavaman_fire12, [] (Ent self) { qc::ai_face (self); }}, // $attack11
	{fnum::lavaman_fire12, 68, fnum::lavaman_fire13, [] (Ent self) { qc::lavaman_charge (self); }}, // $attack12
	{fnum::lavaman_fire13, 69, fnum::lavaman_fire14, [] (Ent self) { qc::ai_face (self); }}, // $attack13
	{fnum::lavaman_fire14, 70, fnum::lavaman_fire15, [] (Ent self) { qc::ai_face (self); }}, // $attack14
	{fnum::lavaman_fire15, 71, fnum::lavaman_fire16, [] (Ent self) { qc::lavaman_charge (self); }}, // $attack15
	{fnum::lavaman_fire16, 72, fnum::lavaman_fire17, [] (Ent self) { qc::lavaman_charge (self); }}, // $attack16
	{fnum::lavaman_fire17, 73, fnum::lavaman_fire18, [] (Ent self) { qc::ai_face (self); }}, // $attack17
	{fnum::lavaman_fire18, 74, fnum::lavaman_fire19, [] (Ent self) { qc::lavaman_missile (self, 2.0f); }}, // $attack18
	{fnum::lavaman_fire19, 75, fnum::lavaman_fire20, [] (Ent self) { qc::ai_face (self); }}, // $attack19
	{fnum::lavaman_fire20, 76, fnum::lavaman_fire21, [] (Ent self) { qc::ai_face (self); }}, // $attack20
	{fnum::lavaman_fire21, 77, fnum::lavaman_fire22, [] (Ent self) { qc::ai_face (self); }}, // $attack21
	{fnum::lavaman_fire22, 78, fnum::lavaman_fire23, [] (Ent self) { qc::lavaman_charge (self); }}, // $attack22
	{fnum::lavaman_fire23, 79, fnum::lavaman_run1}, // $attack23

	// rogue_lavaman.qc:261
	{fnum::lavaman_shocka1, 80, fnum::lavaman_shocka2, lavaman_shocka1_act}, // $shocka1
	{fnum::lavaman_shocka2, 81, fnum::lavaman_shocka3}, // $shocka2
	{fnum::lavaman_shocka3, 82, fnum::lavaman_shocka4}, // $shocka3
	{fnum::lavaman_shocka4, 83, fnum::lavaman_shocka5}, // $shocka4
	{fnum::lavaman_shocka5, 84, fnum::lavaman_shocka6}, // $shocka5
	{fnum::lavaman_shocka6, 85, fnum::lavaman_shocka7}, // $shocka6
	{fnum::lavaman_shocka7, 86, fnum::lavaman_shocka8}, // $shocka7
	{fnum::lavaman_shocka8, 87, fnum::lavaman_shocka9}, // $shocka8
	{fnum::lavaman_shocka9, 88, fnum::lavaman_shocka10}, // $shocka9
	{fnum::lavaman_shocka10, 89, fnum::lavaman_run1}, // $shocka10

	// rogue_lavaman.qc:292
	{fnum::lavaman_death1, 48, fnum::lavaman_death2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_death_wav, 1.0f, G->TRUE_); }}, // $death1
	{fnum::lavaman_death2, 49, fnum::lavaman_death3}, // $death2
	{fnum::lavaman_death3, 50, fnum::lavaman_death4}, // $death3
	{fnum::lavaman_death4, 51, fnum::lavaman_death5}, // $death4
	{fnum::lavaman_death5, 52, fnum::lavaman_death6}, // $death5
	{fnum::lavaman_death6, 53, fnum::lavaman_death7}, // $death6
	{fnum::lavaman_death7, 54, fnum::lavaman_death8}, // $death7
	{fnum::lavaman_death8, 55, fnum::lavaman_death9}, // $death8
	{fnum::lavaman_death9, 56, fnum::lavaman_death10, lavaman_death9_act}, // $death9
	{fnum::lavaman_death10, 56, fnum::lavaman_death10, lavaman_death10_act}, // $death9
};
// clang-format on
extern const game::FrameTable rogue_lavaman_frames {frames_rogue_lavaman, (int)Q_COUNTOF (frames_rogue_lavaman)};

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
void lavaman_stand ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_stand ();
	QCPP_DONEG ();
}
void lavaman_walk ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_walk ();
	QCPP_DONEG ();
}
void lavaman_run ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_run ();
	QCPP_DONEG ();
}
void lavaman_charge ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_charge (game::self ());
	QCPP_DONEG ();
}
void lavaman_pain ()
{
	float* const qg = qcvm->globals;
	qc::lavaman_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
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
