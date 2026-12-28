// orig_mon_wizard.cpp -- the game code of QuakeC's orig_mon_wizard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/orig_mon.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_wizard.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int WizardCheckAttack = 6182;
constexpr int WizardAttackFinished = 6183;
constexpr int Wiz_FastFire = 6184;
constexpr int Wiz_StartFast = 6185;
constexpr int Wiz_idlesound = 6186;
constexpr int wiz_stand1 = 6187;
constexpr int wiz_stand2 = 6188;
constexpr int wiz_stand3 = 6189;
constexpr int wiz_stand4 = 6190;
constexpr int wiz_stand5 = 6191;
constexpr int wiz_stand6 = 6192;
constexpr int wiz_stand7 = 6193;
constexpr int wiz_stand8 = 6194;
constexpr int wiz_walk1 = 6195;
constexpr int wiz_walk2 = 6196;
constexpr int wiz_walk3 = 6197;
constexpr int wiz_walk4 = 6198;
constexpr int wiz_walk5 = 6199;
constexpr int wiz_walk6 = 6200;
constexpr int wiz_walk7 = 6201;
constexpr int wiz_walk8 = 6202;
constexpr int wiz_side1 = 6203;
constexpr int wiz_side2 = 6204;
constexpr int wiz_side3 = 6205;
constexpr int wiz_side4 = 6206;
constexpr int wiz_side5 = 6207;
constexpr int wiz_side6 = 6208;
constexpr int wiz_side7 = 6209;
constexpr int wiz_side8 = 6210;
constexpr int wiz_run1 = 6211;
constexpr int wiz_run2 = 6212;
constexpr int wiz_run3 = 6213;
constexpr int wiz_run4 = 6214;
constexpr int wiz_run5 = 6215;
constexpr int wiz_run6 = 6216;
constexpr int wiz_run7 = 6217;
constexpr int wiz_run8 = 6218;
constexpr int wiz_run9 = 6219;
constexpr int wiz_run10 = 6220;
constexpr int wiz_run11 = 6221;
constexpr int wiz_run12 = 6222;
constexpr int wiz_run13 = 6223;
constexpr int wiz_run14 = 6224;
constexpr int wiz_fast1 = 6225;
constexpr int wiz_fast2 = 6226;
constexpr int wiz_fast3 = 6227;
constexpr int wiz_fast4 = 6228;
constexpr int wiz_fast5 = 6229;
constexpr int wiz_fast6 = 6230;
constexpr int wiz_fast7 = 6231;
constexpr int wiz_fast8 = 6232;
constexpr int wiz_fast9 = 6233;
constexpr int wiz_fast10 = 6234;
constexpr int wiz_pain1 = 6235;
constexpr int wiz_pain2 = 6236;
constexpr int wiz_pain3 = 6237;
constexpr int wiz_pain4 = 6238;
constexpr int wiz_death1 = 6239;
constexpr int wiz_death2 = 6240;
constexpr int wiz_death3 = 6241;
constexpr int wiz_death4 = 6242;
constexpr int wiz_death5 = 6243;
constexpr int wiz_death6 = 6244;
constexpr int wiz_death7 = 6245;
constexpr int wiz_death8 = 6246;
constexpr int wiz_die = 6247;
constexpr int Wiz_Pain = 6248;
constexpr int Wiz_Missile = 6249;
constexpr int monster_wizard_precache = 6250;
constexpr int monster_wizard = 6251;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_h_wizard_mdl {53717}; // "progs/h_wizard.mdl"
constexpr game::StrImm progs_w_spike_mdl {53531}; // "progs/w_spike.mdl"
constexpr game::StrImm progs_wizard_mdl {55481}; // "progs/wizard.mdl"
constexpr game::StrImm wizard_hit_wav {55610}; // "wizard/hit.wav"
constexpr game::StrImm wizard_wattack_wav {53532}; // "wizard/wattack.wav"
constexpr game::StrImm wizard_wdeath_wav {55611}; // "wizard/wdeath.wav"
constexpr game::StrImm wizard_widle1_wav {55612}; // "wizard/widle1.wav"
constexpr game::StrImm wizard_widle2_wav {55613}; // "wizard/widle2.wav"
constexpr game::StrImm wizard_wpain_wav {55614}; // "wizard/wpain.wav"
constexpr game::StrImm wizard_wsight_wav {53634}; // "wizard/wsight.wav"
constexpr game::StrImm wizspike {55223}; // "wizspike"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_wizard.qc:88
float WizardCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WizardCheckAttack);
	float chance, ternary, t0;
	int targ;
	glm::vec3 spot1, spot2;
	// if(time < self.attack_finished)
	if (G->time < E (G->self)->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!enemy_vis)
	if (!QI (G->enemy_vis))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(enemy_range == RANGE_FAR)
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(self.attack_state != AS_STRAIGHT)
		if (E (G->self)->attack_state != qk::AS_STRAIGHT)
		{
			// self.attack_state = AS_STRAIGHT;
			game::self ().set (&qfields::attack_state, qk::AS_STRAIGHT);
			// wiz_run1();
			game::playFrame (G->wiz_run1);
		}
		// return FALSE;
		return 0.0f;
	}
	// targ = self.enemy;
	targ = E (G->self)->enemy.ofs ();
	// spot1 = self.origin + self.view_ofs;
	spot1 = E (G->self)->origin + E (G->self)->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (targ)));
	spot2 = QV (OFS_RETURN) + E (targ)->view_ofs;
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary = MOVE_PORTALS;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::traceline (spot1, spot2, ternary, G->self);
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent.ofs () != targ && !qc::VR_Lean_Clear (game::self (), Ent (targ)))
	{
		// if(self.attack_state != AS_STRAIGHT)
		if (E (G->self)->attack_state != qk::AS_STRAIGHT)
		{
			// self.attack_state = AS_STRAIGHT;
			game::self ().set (&qfields::attack_state, qk::AS_STRAIGHT);
			// wiz_run1();
			game::playFrame (G->wiz_run1);
		}
		// return FALSE;
		return 0.0f;
	}
	// if(enemy_range == RANGE_MELEE)
	if (G->enemy_range == qk::RANGE_MELEE)
	{
		// chance = 0.9;
		chance = 0.899999976f;
		// else if(enemy_range == RANGE_NEAR)
	}
	else if (G->enemy_range == qk::RANGE_NEAR)
	{
		// chance = 0.6;
		chance = 0.600000024f;
		// else if(enemy_range == RANGE_MID)
	}
	else if (G->enemy_range == qk::RANGE_MID)
	{
		// chance = 0.2;
		chance = 0.200000003f;
		// else
		// chance = 0;
	}
	else
	{
		chance = 0.0f;
		// if(random () < chance)
	}
	t0 = qbi::random () < chance;
	if (QI (t0))
	{
		// self.attack_state = AS_MISSILE;
		game::self ().set (&qfields::attack_state, qk::AS_MISSILE);
		// return TRUE;
		return 1.0f;
	}
	// if(enemy_range == RANGE_MID)
	if (G->enemy_range == qk::RANGE_MID)
	{
		// if(self.attack_state != AS_STRAIGHT)
		if (!(E (G->self)->attack_state != qk::AS_STRAIGHT))
		{
			return 0.0f;
		}
		// self.attack_state = AS_STRAIGHT;
		game::self ().set (&qfields::attack_state, qk::AS_STRAIGHT);
		// wiz_run1();
		game::playFrame (G->wiz_run1);
		// return FALSE;
		return 0.0f;
	}
	// if(self.attack_state != AS_SLIDING)
	if (E (G->self)->attack_state != qk::AS_SLIDING)
	{
		// self.attack_state = AS_SLIDING;
		game::self ().set (&qfields::attack_state, qk::AS_SLIDING);
		// wiz_side1();
		game::playFrame (G->wiz_side1);
	}
	// return FALSE;
	return 0.0f;
}

// orig_mon_wizard.qc:167
void WizardAttackFinished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WizardAttackFinished);
	// if(enemy_range >= RANGE_MID || !enemy_vis)
	if ((G->enemy_range >= qk::RANGE_MID) || (!G->enemy_vis))
	{
		// self.attack_state = AS_STRAIGHT;
		self.set (&qfields::attack_state, qk::AS_STRAIGHT);
		// self.think = wiz_run1;
		self.set (&qfields::think, G->wiz_run1);
		// };
		return;
	}
	// self.attack_state = AS_SLIDING;
	self.set (&qfields::attack_state, qk::AS_SLIDING);
	// self.think = wiz_side1;
	self.set (&qfields::think, G->wiz_side1);
	// };
}

// orig_mon_wizard.qc:189
void Wiz_FastFire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Wiz_FastFire);
	const Ent self = game::self ();
	float t0;
	int newmis;
	glm::vec3 vec, dst, v0;
	// if(VR_AimCone_Wait(Wiz_FastFire, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->Wiz_FastFire, qk::VR_AIM_WIDE) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(!VR_AI_ShotReady(self.origin)) { remove(self); return; }
	t0 = qc::VR_AI_ShotReady (self, self->origin);
	if (!QI (t0))
	{
		bi::remove (G->self);
		return;
	}
	// if(self.owner.health > 0)
	if (E (self->owner)->health > 0.0f)
	{
		// self.owner.effects = self.owner.effects | EF_MUZZLEFLASH;
		self->owner.set (&qfields::effects, (float)((int)E (self->owner)->effects | (int)qk::EF_MUZZLEFLASH));
		// makevectors(self.enemy.angles);
		bi::makevectors (E (self->enemy)->angles);
		// dst = VR_AI_Origin(self.enemy) - 13*self.movedir;
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		dst = QV (OFS_RETURN) - (13.0f * self->movedir);
		// vec = VR_AimCone_Bend(normalize(dst - self.origin), VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
		vec = qc::VR_AimCone_Bend (self, qbi::normalize (dst - self->origin), qk::VR_AIM_WIDE);
		// sound(self, CHAN_WEAPON, "wizard/wattack.wav", 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::wizard_wattack_wav, 1.0f, qk::ATTN_NORM);
		// newmis = launch_spike (self.origin, vec);
		newmis = qc::launch_spike (self->origin, vec).ofs ();
		// newmis.velocity = vec*AD_MonsterSpeed(600, AD_PROJ_WIZARD); // AD support: AD's speed for the skill by the Projectile Rules (vr_ad_bridge.qc)
		v0 = vec * qc::AD_MonsterSpeed (600.0f, qk::AD_PROJ_WIZARD);
		Ent (newmis).set (&qfields::velocity, v0);
		// newmis.owner = self.owner;
		Ent (newmis).set (&qfields::owner, self->owner);
		// newmis.classname = "wizspike";
		Ent (newmis).set (&qfields::classname, qstr::wizspike);
		// setmodel(newmis, "progs/w_spike.mdl");
		bi::setmodel (Ent (newmis), qstr::progs_w_spike_mdl);
		// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
		bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// MG3_WizardExtraSpikes(vec); // QVR: Dawn of the Machine's Bloody Nightmare (vr_mg3_bn.qc)
		qc::MG3_WizardExtraSpikes (vec);
	}
	// remove(self);
	bi::remove (G->self);
	// };
}

// orig_mon_wizard.qc:219
void Wiz_StartFast (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Wiz_StartFast);
	int missile;
	glm::vec3 v0;
	// sound(self, CHAN_WEAPON, "wizard/wattack.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::wizard_wattack_wav, 1.0f, qk::ATTN_NORM);
	// self.v_angle = self.angles;
	self.set (&qfields::v_angle, self->angles);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// missile.nextthink = time + 0.6;
	Ent (missile).set (&qfields::nextthink, G->time + 0.600000024f);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin + '0 0 30' + v_forward*14 + v_right*14);
	v0 = (self->origin + glm::vec3 (0.0f, 0.0f, 30.0f)) + (G->v_forward * 14.0f);
	bi::setorigin (Ent (missile), v0 + (G->v_right * 14.0f));
	// missile.enemy = self.enemy;
	Ent (missile).set (&qfields::enemy, self->enemy);
	// missile.vr_ai_target = self.enemy;
	Ent (missile).set (&qfields::vr_ai_target, self->enemy);
	// missile.vr_ai_gate = self.vr_ai_gate;
	Ent (missile).set (&qfields::vr_ai_gate, self->vr_ai_gate);
	// missile.nextthink = time + 0.8;
	Ent (missile).set (&qfields::nextthink, G->time + 0.800000012f);
	// missile.think = Wiz_FastFire;
	Ent (missile).set (&qfields::think, G->Wiz_FastFire);
	// missile.movedir = v_right;
	Ent (missile).set (&qfields::movedir, G->v_right);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// missile.nextthink = time + 1;
	Ent (missile).set (&qfields::nextthink, G->time + 1.0f);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin + '0 0 30' + v_forward*14 + v_right* -14);
	v0 = (self->origin + glm::vec3 (0.0f, 0.0f, 30.0f)) + (G->v_forward * 14.0f);
	bi::setorigin (Ent (missile), v0 + (G->v_right * -14.0f));
	// missile.enemy = self.enemy;
	Ent (missile).set (&qfields::enemy, self->enemy);
	// missile.vr_ai_target = self.enemy;
	Ent (missile).set (&qfields::vr_ai_target, self->enemy);
	// missile.vr_ai_gate = self.vr_ai_gate;
	Ent (missile).set (&qfields::vr_ai_gate, self->vr_ai_gate);
	// missile.nextthink = time + 0.3;
	Ent (missile).set (&qfields::nextthink, G->time + 0.300000012f);
	// missile.think = Wiz_FastFire;
	Ent (missile).set (&qfields::think, G->Wiz_FastFire);
	// missile.movedir = VEC_ORIGIN - v_right;
	Ent (missile).set (&qfields::movedir, qk::VEC_ORIGIN - G->v_right);
	// };
}

// orig_mon_wizard.qc:254
void Wiz_idlesound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Wiz_idlesound);
	float wr;
	// wr = random() * 5;
	wr = qbi::random () * 5.0f;
	// if(self.waitmin < time)
	if (self->waitmin < G->time)
	{
		// self.waitmin = time + 2;
		self.set (&qfields::waitmin, G->time + 2.0f);
		// if(wr > 4.5)
		if (wr > 4.5f)
		{
			// sound(self, CHAN_VOICE, "wizard/widle1.wav", 1,  ATTN_IDLE);
			qc::sound (self, qk::CHAN_VOICE, qstr::wizard_widle1_wav, 1.0f, qk::ATTN_IDLE);
		}
		// if(wr < 1.5)
		if (wr < 1.5f)
		{
			// sound(self, CHAN_VOICE, "wizard/widle2.wav", 1, ATTN_IDLE);
			qc::sound (self, qk::CHAN_VOICE, qstr::wizard_widle2_wav, 1.0f, qk::ATTN_IDLE);
		}
		// return;
	}
}

// orig_mon_wizard.qc:331
static void wiz_death1_act (Ent self)
{
	QCPP_VM ();
	// void()    wiz_death1    =[    $death1,        wiz_death2    ] {
	float t0;
	// self.velocity_x = -200 + 400*random();
	t0 = 400.0f * qbi::random ();
	QSETF (self, fld::velocity, 364540, -200.0f + t0);
	// self.velocity_y = -200 + 400*random();
	t0 = 400.0f * qbi::random ();
	QSETF (self, fld::velocity_y, 364545, -200.0f + t0);
	// self.velocity_z = 100 + 100*random();
	t0 = 100.0f * qbi::random ();
	QSETF (self, fld::velocity_z, 364550, 100.0f + t0);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND);
	self.set (&qfields::flags, t0);
	// sound(self, CHAN_VOICE, "wizard/wdeath.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::wizard_wdeath_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// orig_mon_wizard.qc:348
void wiz_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_die);
	// if(self.health < -40)
	if (self->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		// ThrowHead ("progs/h_wizard.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_wizard_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// return;
		return;
	}
	// wiz_death1();
	game::playFrame (G->wiz_death1, self);
	// };
}

// orig_mon_wizard.qc:365
void Wiz_Pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Wiz_Pain);
	float t0;
	// sound(self, CHAN_VOICE, "wizard/wpain.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::wizard_wpain_wav, 1.0f, qk::ATTN_NORM);
	// if(random()*70 > damage)
	t0 = qbi::random () * 70.0f;
	if (t0 > damage)
	{
		// return;        // didn't flinch
		return;
	}
	// wiz_pain1();
	game::playFrame (G->wiz_pain1);
	// };
}

// orig_mon_wizard.qc:375
void Wiz_Missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Wiz_Missile);
	// wiz_fast1();
	game::playFrame (G->wiz_fast1);
	// };
}

// orig_mon_wizard.qc:380
void monster_wizard_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_wizard_precache);
	// precache_model("progs/wizard.mdl");
	bi::precache_model (qstr::progs_wizard_mdl);
	// precache_model("progs/h_wizard.mdl");
	bi::precache_model (qstr::progs_h_wizard_mdl);
	// precache_model("progs/w_spike.mdl");
	bi::precache_model (qstr::progs_w_spike_mdl);
	// precache_sound("wizard/hit.wav");        // used by c code
	bi::precache_sound (qstr::wizard_hit_wav);
	// precache_sound("wizard/wattack.wav");
	bi::precache_sound (qstr::wizard_wattack_wav);
	// precache_sound("wizard/wdeath.wav");
	bi::precache_sound (qstr::wizard_wdeath_wav);
	// precache_sound("wizard/widle1.wav");
	bi::precache_sound (qstr::wizard_widle1_wav);
	// precache_sound("wizard/widle2.wav");
	bi::precache_sound (qstr::wizard_widle2_wav);
	// precache_sound("wizard/wpain.wav");
	bi::precache_sound (qstr::wizard_wpain_wav);
	// precache_sound("wizard/wsight.wav");
	bi::precache_sound (qstr::wizard_wsight_wav);
	// MG3_WizardPrecache();
	qc::MG3_WizardPrecache ();
	// }
}

/*QUAKED monster_wizard (1 0 0) (-16 -16 -24) (16 16 40) Ambush
*/
// orig_mon_wizard.qc:398
void monster_wizard (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_wizard);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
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
	// monster_wizard_precache();
	qc::monster_wizard_precache ();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	}
	if ((t0 && t1) && !self->cnt)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 80;
	self.set (&qfields::health, 80.0f);
	// self.th_stand = wiz_stand1;
	self.set (&qfields::th_stand, G->wiz_stand1);
	// self.th_walk = wiz_walk1;
	self.set (&qfields::th_walk, G->wiz_walk1);
	// self.th_run = wiz_run1;
	self.set (&qfields::th_run, G->wiz_run1);
	// self.th_missile = Wiz_Missile;
	self.set (&qfields::th_missile, G->Wiz_Missile);
	// self.th_pain = Wiz_Pain;
	self.set (&qfields::th_pain, G->Wiz_Pain);
	// self.th_die = wiz_die;
	self.set (&qfields::th_die, G->wiz_die);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		// self.use = scrag_start;
		self.set (&qfields::use, G->scrag_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, "progs/wizard.mdl");
	bi::setmodel (self, qstr::progs_wizard_mdl);
	// setsize(self, '-12 -12 -24', '12 12 42');
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 42.0f));
	// flymonster_start();
	qc::flymonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_wizard[] = {
	// orig_mon_wizard.qc:269
	{fnum::wiz_stand1, 0, fnum::wiz_stand2, [] (Ent) { qc::ai_stand (); }}, // $hover1
	{fnum::wiz_stand2, 1, fnum::wiz_stand3, [] (Ent) { qc::ai_stand (); }}, // $hover2
	{fnum::wiz_stand3, 2, fnum::wiz_stand4, [] (Ent) { qc::ai_stand (); }}, // $hover3
	{fnum::wiz_stand4, 3, fnum::wiz_stand5, [] (Ent) { qc::ai_stand (); }}, // $hover4
	{fnum::wiz_stand5, 4, fnum::wiz_stand6, [] (Ent) { qc::ai_stand (); }}, // $hover5
	{fnum::wiz_stand6, 5, fnum::wiz_stand7, [] (Ent) { qc::ai_stand (); }}, // $hover6
	{fnum::wiz_stand7, 6, fnum::wiz_stand8, [] (Ent) { qc::ai_stand (); }}, // $hover7
	{fnum::wiz_stand8, 7, fnum::wiz_stand1, [] (Ent) { qc::ai_stand (); }}, // $hover8

	// orig_mon_wizard.qc:278
	{fnum::wiz_walk1, 0, fnum::wiz_walk2, [] (Ent) { qc::ai_walk (8.0f); qc::Wiz_idlesound (game::self ()); }}, // $hover1
	{fnum::wiz_walk2, 1, fnum::wiz_walk3, [] (Ent) { qc::ai_walk (8.0f); }}, // $hover2
	{fnum::wiz_walk3, 2, fnum::wiz_walk4, [] (Ent) { qc::ai_walk (8.0f); }}, // $hover3
	{fnum::wiz_walk4, 3, fnum::wiz_walk5, [] (Ent) { qc::ai_walk (8.0f); }}, // $hover4
	{fnum::wiz_walk5, 4, fnum::wiz_walk6, [] (Ent) { qc::ai_walk (8.0f); }}, // $hover5
	{fnum::wiz_walk6, 5, fnum::wiz_walk7, [] (Ent) { qc::ai_walk (8.0f); }}, // $hover6
	{fnum::wiz_walk7, 6, fnum::wiz_walk8, [] (Ent) { qc::ai_walk (8.0f); }}, // $hover7
	{fnum::wiz_walk8, 7, fnum::wiz_walk1, [] (Ent) { qc::ai_walk (8.0f); }}, // $hover8

	// orig_mon_wizard.qc:288
	{fnum::wiz_side1, 0, fnum::wiz_side2, [] (Ent) { qc::ai_run (8.0f); qc::Wiz_idlesound (game::self ()); }}, // $hover1
	{fnum::wiz_side2, 1, fnum::wiz_side3, [] (Ent) { qc::ai_run (8.0f); }}, // $hover2
	{fnum::wiz_side3, 2, fnum::wiz_side4, [] (Ent) { qc::ai_run (8.0f); }}, // $hover3
	{fnum::wiz_side4, 3, fnum::wiz_side5, [] (Ent) { qc::ai_run (8.0f); }}, // $hover4
	{fnum::wiz_side5, 4, fnum::wiz_side6, [] (Ent) { qc::ai_run (8.0f); }}, // $hover5
	{fnum::wiz_side6, 5, fnum::wiz_side7, [] (Ent) { qc::ai_run (8.0f); }}, // $hover6
	{fnum::wiz_side7, 6, fnum::wiz_side8, [] (Ent) { qc::ai_run (8.0f); }}, // $hover7
	{fnum::wiz_side8, 7, fnum::wiz_side1, [] (Ent) { qc::ai_run (8.0f); }}, // $hover8

	// orig_mon_wizard.qc:298
	{fnum::wiz_run1, 15, fnum::wiz_run2, [] (Ent) { qc::ai_run (16.0f); qc::Wiz_idlesound (game::self ()); }}, // $fly1
	{fnum::wiz_run2, 16, fnum::wiz_run3, [] (Ent) { qc::ai_run (16.0f); }}, // $fly2
	{fnum::wiz_run3, 17, fnum::wiz_run4, [] (Ent) { qc::ai_run (16.0f); }}, // $fly3
	{fnum::wiz_run4, 18, fnum::wiz_run5, [] (Ent) { qc::ai_run (16.0f); }}, // $fly4
	{fnum::wiz_run5, 19, fnum::wiz_run6, [] (Ent) { qc::ai_run (16.0f); }}, // $fly5
	{fnum::wiz_run6, 20, fnum::wiz_run7, [] (Ent) { qc::ai_run (16.0f); }}, // $fly6
	{fnum::wiz_run7, 21, fnum::wiz_run8, [] (Ent) { qc::ai_run (16.0f); }}, // $fly7
	{fnum::wiz_run8, 22, fnum::wiz_run9, [] (Ent) { qc::ai_run (16.0f); }}, // $fly8
	{fnum::wiz_run9, 23, fnum::wiz_run10, [] (Ent) { qc::ai_run (16.0f); }}, // $fly9
	{fnum::wiz_run10, 24, fnum::wiz_run11, [] (Ent) { qc::ai_run (16.0f); }}, // $fly10
	{fnum::wiz_run11, 25, fnum::wiz_run12, [] (Ent) { qc::ai_run (16.0f); }}, // $fly11
	{fnum::wiz_run12, 26, fnum::wiz_run13, [] (Ent) { qc::ai_run (16.0f); }}, // $fly12
	{fnum::wiz_run13, 27, fnum::wiz_run14, [] (Ent) { qc::ai_run (16.0f); }}, // $fly13
	{fnum::wiz_run14, 28, fnum::wiz_run1, [] (Ent) { qc::ai_run (16.0f); }}, // $fly14

	// orig_mon_wizard.qc:315
	{fnum::wiz_fast1, 29, fnum::wiz_fast2, [] (Ent self) { qc::ai_face (self); qc::Wiz_StartFast (self); }}, // $magatt1
	{fnum::wiz_fast2, 30, fnum::wiz_fast3, [] (Ent self) { qc::ai_face (self); }}, // $magatt2
	{fnum::wiz_fast3, 31, fnum::wiz_fast4, [] (Ent self) { qc::ai_face (self); }}, // $magatt3
	{fnum::wiz_fast4, 32, fnum::wiz_fast5, [] (Ent self) { qc::ai_face (self); }}, // $magatt4
	{fnum::wiz_fast5, 33, fnum::wiz_fast6, [] (Ent self) { qc::ai_face (self); }}, // $magatt5
	{fnum::wiz_fast6, 34, fnum::wiz_fast7, [] (Ent self) { qc::ai_face (self); }}, // $magatt6
	{fnum::wiz_fast7, 33, fnum::wiz_fast8, [] (Ent self) { qc::ai_face (self); }}, // $magatt5
	{fnum::wiz_fast8, 32, fnum::wiz_fast9, [] (Ent self) { qc::ai_face (self); }}, // $magatt4
	{fnum::wiz_fast9, 31, fnum::wiz_fast10, [] (Ent self) { qc::ai_face (self); }}, // $magatt3
	{fnum::wiz_fast10, 30, fnum::wiz_run1, [] (Ent self) { qc::ai_face (self); qc::SUB_AttackFinished (self, 2.0f); qc::WizardAttackFinished (self); }}, // $magatt2

	// orig_mon_wizard.qc:326
	{fnum::wiz_pain1, 42, fnum::wiz_pain2}, // $pain1
	{fnum::wiz_pain2, 43, fnum::wiz_pain3}, // $pain2
	{fnum::wiz_pain3, 44, fnum::wiz_pain4}, // $pain3
	{fnum::wiz_pain4, 45, fnum::wiz_run1}, // $pain4

	// orig_mon_wizard.qc:331
	{fnum::wiz_death1, 46, fnum::wiz_death2, wiz_death1_act}, // $death1
	{fnum::wiz_death2, 47, fnum::wiz_death3}, // $death2
	{fnum::wiz_death3, 48, fnum::wiz_death4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::wiz_death4, 49, fnum::wiz_death5}, // $death4
	{fnum::wiz_death5, 50, fnum::wiz_death6}, // $death5
	{fnum::wiz_death6, 51, fnum::wiz_death7}, // $death6
	{fnum::wiz_death7, 52, fnum::wiz_death8}, // $death7
	{fnum::wiz_death8, 53, fnum::wiz_death8, [] (Ent) { QCPP_VM (); qc::SUB_DoLaterSelf (G->monster_check_remove_corpse, 5.0f); }}, // $death8
};
// clang-format on
extern const game::FrameTable orig_mon_wizard_frames {frames_orig_mon_wizard, (int)Q_COUNTOF (frames_orig_mon_wizard)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void WizardCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WizardCheckAttack ();
}
void WizardAttackFinished ()
{
	float* const qg = qcvm->globals;
	qc::WizardAttackFinished (game::self ());
	QCPP_DONEG ();
}
void Wiz_FastFire ()
{
	float* const qg = qcvm->globals;
	qc::Wiz_FastFire ();
	QCPP_DONEG ();
}
void Wiz_StartFast ()
{
	float* const qg = qcvm->globals;
	qc::Wiz_StartFast (game::self ());
	QCPP_DONEG ();
}
void Wiz_idlesound ()
{
	float* const qg = qcvm->globals;
	qc::Wiz_idlesound (game::self ());
	QCPP_DONEG ();
}
void wiz_die ()
{
	float* const qg = qcvm->globals;
	qc::wiz_die (game::self ());
	QCPP_DONEG ();
}
void Wiz_Pain ()
{
	float* const qg = qcvm->globals;
	qc::Wiz_Pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void Wiz_Missile ()
{
	float* const qg = qcvm->globals;
	qc::Wiz_Missile ();
	QCPP_DONEG ();
}
void monster_wizard_precache ()
{
	float* const qg = qcvm->globals;
	qc::monster_wizard_precache ();
	QCPP_DONEG ();
}
void monster_wizard ()
{
	float* const qg = qcvm->globals;
	qc::monster_wizard (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
