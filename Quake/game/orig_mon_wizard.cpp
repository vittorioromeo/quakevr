// orig_mon_wizard.cpp -- the game code of QuakeC's orig_mon_wizard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
		if (E (G->self)->attack_state != G->TRUE_)
		{
			// self.attack_state = AS_STRAIGHT;
			game::self ().set (&qfields::attack_state, G->TRUE_);
			// wiz_run1();
			qc::wiz_run1 ();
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
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	bi::traceline (spot1, spot2, ternary, G->self);
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent.ofs () != targ && !qc::VR_Lean_Clear (game::self (), Ent (targ)))
	{
		// if(self.attack_state != AS_STRAIGHT)
		if (E (G->self)->attack_state != G->TRUE_)
		{
			// self.attack_state = AS_STRAIGHT;
			game::self ().set (&qfields::attack_state, G->TRUE_);
			// wiz_run1();
			qc::wiz_run1 ();
		}
		// return FALSE;
		return 0.0f;
	}
	// if(enemy_range == RANGE_MELEE)
	if (G->enemy_range == G->cVR_OffHand)
	{
		// chance = 0.9;
		chance = 0.899999976f;
		// else if(enemy_range == RANGE_NEAR)
	}
	else if (G->enemy_range == G->TRUE_)
	{
		// chance = 0.6;
		chance = 0.600000024f;
		// else if(enemy_range == RANGE_MID)
	}
	else if (G->enemy_range == G->VR_ATT_DAGGER_)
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
		game::self ().set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// if(enemy_range == RANGE_MID)
	if (G->enemy_range == G->VR_ATT_DAGGER_)
	{
		// if(self.attack_state != AS_STRAIGHT)
		if (!(E (G->self)->attack_state != G->TRUE_))
		{
			return 0.0f;
		}
		// self.attack_state = AS_STRAIGHT;
		game::self ().set (&qfields::attack_state, G->TRUE_);
		// wiz_run1();
		qc::wiz_run1 ();
		// return FALSE;
		return 0.0f;
	}
	// if(self.attack_state != AS_SLIDING)
	if (E (G->self)->attack_state != G->VR_ATT_DAGGER_)
	{
		// self.attack_state = AS_SLIDING;
		game::self ().set (&qfields::attack_state, G->VR_ATT_DAGGER_);
		// wiz_side1();
		qc::wiz_side1 ();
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
	if ((G->enemy_range >= G->VR_ATT_DAGGER_) || (!G->enemy_vis))
	{
		// self.attack_state = AS_STRAIGHT;
		self.set (&qfields::attack_state, G->TRUE_);
		// self.think = wiz_run1;
		self.set (&qfields::think, G->wiz_run1);
		// };
		return;
	}
	// self.attack_state = AS_SLIDING;
	self.set (&qfields::attack_state, G->VR_ATT_DAGGER_);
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
	t0 = qc::VR_AimCone_Wait (self, G->Wiz_FastFire, G->VR_ATT_DAGGER_) != 0.0f;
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
		self->owner.set (&qfields::effects, (float)((int)E (self->owner)->effects | (int)G->VR_ATT_DAGGER_));
		// makevectors(self.enemy.angles);
		bi::makevectors (E (self->enemy)->angles);
		// dst = VR_AI_Origin(self.enemy) - 13*self.movedir;
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		dst = QV (OFS_RETURN) - (13.0f * self->movedir);
		// vec = VR_AimCone_Bend(normalize(dst - self.origin), VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
		vec = qc::VR_AimCone_Bend (self, qbi::normalize (dst - self->origin), G->VR_ATT_DAGGER_);
		// sound(self, CHAN_WEAPON, "wizard/wattack.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::wizard_wattack_wav, 1.0f, G->TRUE_);
		// newmis = launch_spike (self.origin, vec);
		newmis = qc::launch_spike (self->origin, vec).ofs ();
		// newmis.velocity = vec*AD_MonsterSpeed(600, AD_PROJ_WIZARD); // AD support: AD's speed for the skill by the Projectile Rules (vr_ad_bridge.qc)
		v0 = vec * qc::AD_MonsterSpeed (600.0f, G->VR_ATT_DAGGER_);
		Ent (newmis).set (&qfields::velocity, v0);
		// newmis.owner = self.owner;
		Ent (newmis).set (&qfields::owner, self->owner);
		// newmis.classname = "wizspike";
		Ent (newmis).set (&qfields::classname, qstr::wizspike);
		// setmodel(newmis, "progs/w_spike.mdl");
		bi::setmodel (Ent (newmis), qstr::progs_w_spike_mdl);
		// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
		bi::setsize (Ent (newmis), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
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
	qc::sound (self, G->TRUE_, qstr::wizard_wattack_wav, 1.0f, G->TRUE_);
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
	Ent (missile).set (&qfields::movedir, G->VEC_ORIGIN_ - G->v_right);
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
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_widle1_wav, 1.0f, G->VR_ATT_DAGGER_);
		}
		// if(wr < 1.5)
		if (wr < 1.5f)
		{
			// sound(self, CHAN_VOICE, "wizard/widle2.wav", 1, ATTN_IDLE);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_widle2_wav, 1.0f, G->VR_ATT_DAGGER_);
		}
		// return;
	}
}

// orig_mon_wizard.qc:269
void wiz_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_stand1);
	// void()    wiz_stand1    =[    $hover1,        wiz_stand2    ] {ai_stand();};
	game::self ().state (0.0f, G->wiz_stand2);
	qc::ai_stand ();
}

// orig_mon_wizard.qc:270
void wiz_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_stand2);
	// void()    wiz_stand2    =[    $hover2,        wiz_stand3    ] {ai_stand();};
	game::self ().state (1.0f, G->wiz_stand3);
	qc::ai_stand ();
}

// orig_mon_wizard.qc:271
void wiz_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_stand3);
	// void()    wiz_stand3    =[    $hover3,        wiz_stand4    ] {ai_stand();};
	game::self ().state (2.0f, G->wiz_stand4);
	qc::ai_stand ();
}

// orig_mon_wizard.qc:272
void wiz_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_stand4);
	// void()    wiz_stand4    =[    $hover4,        wiz_stand5    ] {ai_stand();};
	game::self ().state (3.0f, G->wiz_stand5);
	qc::ai_stand ();
}

// orig_mon_wizard.qc:273
void wiz_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_stand5);
	// void()    wiz_stand5    =[    $hover5,        wiz_stand6    ] {ai_stand();};
	game::self ().state (4.0f, G->wiz_stand6);
	qc::ai_stand ();
}

// orig_mon_wizard.qc:274
void wiz_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_stand6);
	// void()    wiz_stand6    =[    $hover6,        wiz_stand7    ] {ai_stand();};
	game::self ().state (5.0f, G->wiz_stand7);
	qc::ai_stand ();
}

// orig_mon_wizard.qc:275
void wiz_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_stand7);
	// void()    wiz_stand7    =[    $hover7,        wiz_stand8    ] {ai_stand();};
	game::self ().state (6.0f, G->wiz_stand8);
	qc::ai_stand ();
}

// orig_mon_wizard.qc:276
void wiz_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_stand8);
	// void()    wiz_stand8    =[    $hover8,        wiz_stand1    ] {ai_stand();};
	game::self ().state (7.0f, G->wiz_stand1);
	qc::ai_stand ();
}

// orig_mon_wizard.qc:278
void wiz_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_walk1);
	// void()    wiz_walk1    =[    $hover1,        wiz_walk2    ] {ai_walk(8);
	game::self ().state (0.0f, G->wiz_walk2);
	qc::ai_walk (8.0f);
	// Wiz_idlesound();};
	qc::Wiz_idlesound (game::self ());
}

// orig_mon_wizard.qc:280
void wiz_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_walk2);
	// void()    wiz_walk2    =[    $hover2,        wiz_walk3    ] {ai_walk(8);};
	game::self ().state (1.0f, G->wiz_walk3);
	qc::ai_walk (8.0f);
}

// orig_mon_wizard.qc:281
void wiz_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_walk3);
	// void()    wiz_walk3    =[    $hover3,        wiz_walk4    ] {ai_walk(8);};
	game::self ().state (2.0f, G->wiz_walk4);
	qc::ai_walk (8.0f);
}

// orig_mon_wizard.qc:282
void wiz_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_walk4);
	// void()    wiz_walk4    =[    $hover4,        wiz_walk5    ] {ai_walk(8);};
	game::self ().state (3.0f, G->wiz_walk5);
	qc::ai_walk (8.0f);
}

// orig_mon_wizard.qc:283
void wiz_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_walk5);
	// void()    wiz_walk5    =[    $hover5,        wiz_walk6    ] {ai_walk(8);};
	game::self ().state (4.0f, G->wiz_walk6);
	qc::ai_walk (8.0f);
}

// orig_mon_wizard.qc:284
void wiz_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_walk6);
	// void()    wiz_walk6    =[    $hover6,        wiz_walk7    ] {ai_walk(8);};
	game::self ().state (5.0f, G->wiz_walk7);
	qc::ai_walk (8.0f);
}

// orig_mon_wizard.qc:285
void wiz_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_walk7);
	// void()    wiz_walk7    =[    $hover7,        wiz_walk8    ] {ai_walk(8);};
	game::self ().state (6.0f, G->wiz_walk8);
	qc::ai_walk (8.0f);
}

// orig_mon_wizard.qc:286
void wiz_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_walk8);
	// void()    wiz_walk8    =[    $hover8,        wiz_walk1    ] {ai_walk(8);};
	game::self ().state (7.0f, G->wiz_walk1);
	qc::ai_walk (8.0f);
}

// orig_mon_wizard.qc:288
void wiz_side1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_side1);
	// void()    wiz_side1    =[    $hover1,        wiz_side2    ] {ai_run(8);
	game::self ().state (0.0f, G->wiz_side2);
	qc::ai_run (8.0f);
	// Wiz_idlesound();};
	qc::Wiz_idlesound (game::self ());
}

// orig_mon_wizard.qc:290
void wiz_side2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_side2);
	// void()    wiz_side2    =[    $hover2,        wiz_side3    ] {ai_run(8);};
	game::self ().state (1.0f, G->wiz_side3);
	qc::ai_run (8.0f);
}

// orig_mon_wizard.qc:291
void wiz_side3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_side3);
	// void()    wiz_side3    =[    $hover3,        wiz_side4    ] {ai_run(8);};
	game::self ().state (2.0f, G->wiz_side4);
	qc::ai_run (8.0f);
}

// orig_mon_wizard.qc:292
void wiz_side4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_side4);
	// void()    wiz_side4    =[    $hover4,        wiz_side5    ] {ai_run(8);};
	game::self ().state (3.0f, G->wiz_side5);
	qc::ai_run (8.0f);
}

// orig_mon_wizard.qc:293
void wiz_side5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_side5);
	// void()    wiz_side5    =[    $hover5,        wiz_side6    ] {ai_run(8);};
	game::self ().state (4.0f, G->wiz_side6);
	qc::ai_run (8.0f);
}

// orig_mon_wizard.qc:294
void wiz_side6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_side6);
	// void()    wiz_side6    =[    $hover6,        wiz_side7    ] {ai_run(8);};
	game::self ().state (5.0f, G->wiz_side7);
	qc::ai_run (8.0f);
}

// orig_mon_wizard.qc:295
void wiz_side7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_side7);
	// void()    wiz_side7    =[    $hover7,        wiz_side8    ] {ai_run(8);};
	game::self ().state (6.0f, G->wiz_side8);
	qc::ai_run (8.0f);
}

// orig_mon_wizard.qc:296
void wiz_side8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_side8);
	// void()    wiz_side8    =[    $hover8,        wiz_side1    ] {ai_run(8);};
	game::self ().state (7.0f, G->wiz_side1);
	qc::ai_run (8.0f);
}

// orig_mon_wizard.qc:298
void wiz_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run1);
	// void()    wiz_run1    =[    $fly1,        wiz_run2    ] {ai_run(16);
	game::self ().state (15.0f, G->wiz_run2);
	qc::ai_run (16.0f);
	// Wiz_idlesound();
	qc::Wiz_idlesound (game::self ());
	// };
}

// orig_mon_wizard.qc:301
void wiz_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run2);
	// void()    wiz_run2    =[    $fly2,        wiz_run3    ] {ai_run(16);};
	game::self ().state (16.0f, G->wiz_run3);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:302
void wiz_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run3);
	// void()    wiz_run3    =[    $fly3,        wiz_run4    ] {ai_run(16);};
	game::self ().state (17.0f, G->wiz_run4);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:303
void wiz_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run4);
	// void()    wiz_run4    =[    $fly4,        wiz_run5    ] {ai_run(16);};
	game::self ().state (18.0f, G->wiz_run5);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:304
void wiz_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run5);
	// void()    wiz_run5    =[    $fly5,        wiz_run6    ] {ai_run(16);};
	game::self ().state (19.0f, G->wiz_run6);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:305
void wiz_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run6);
	// void()    wiz_run6    =[    $fly6,        wiz_run7    ] {ai_run(16);};
	game::self ().state (20.0f, G->wiz_run7);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:306
void wiz_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run7);
	// void()    wiz_run7    =[    $fly7,        wiz_run8    ] {ai_run(16);};
	game::self ().state (21.0f, G->wiz_run8);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:307
void wiz_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run8);
	// void()    wiz_run8    =[    $fly8,        wiz_run9    ] {ai_run(16);};
	game::self ().state (22.0f, G->wiz_run9);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:308
void wiz_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run9);
	// void()    wiz_run9    =[    $fly9,        wiz_run10    ] {ai_run(16);};
	game::self ().state (23.0f, G->wiz_run10);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:309
void wiz_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run10);
	// void()    wiz_run10    =[    $fly10,        wiz_run11    ] {ai_run(16);};
	game::self ().state (24.0f, G->wiz_run11);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:310
void wiz_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run11);
	// void()    wiz_run11    =[    $fly11,        wiz_run12    ] {ai_run(16);};
	game::self ().state (25.0f, G->wiz_run12);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:311
void wiz_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run12);
	// void()    wiz_run12    =[    $fly12,        wiz_run13    ] {ai_run(16);};
	game::self ().state (26.0f, G->wiz_run13);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:312
void wiz_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run13);
	// void()    wiz_run13    =[    $fly13,        wiz_run14    ] {ai_run(16);};
	game::self ().state (27.0f, G->wiz_run14);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:313
void wiz_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_run14);
	// void()    wiz_run14    =[    $fly14,        wiz_run1    ] {ai_run(16);};
	game::self ().state (28.0f, G->wiz_run1);
	qc::ai_run (16.0f);
}

// orig_mon_wizard.qc:315
void wiz_fast1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast1);
	// void()    wiz_fast1    =[    $magatt1,        wiz_fast2    ] {ai_face();Wiz_StartFast();};
	self.state (29.0f, G->wiz_fast2);
	qc::ai_face (self);
	qc::Wiz_StartFast (self);
}

// orig_mon_wizard.qc:316
void wiz_fast2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast2);
	// void()    wiz_fast2    =[    $magatt2,        wiz_fast3    ] {ai_face();};
	self.state (30.0f, G->wiz_fast3);
	qc::ai_face (self);
}

// orig_mon_wizard.qc:317
void wiz_fast3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast3);
	// void()    wiz_fast3    =[    $magatt3,        wiz_fast4    ] {ai_face();};
	self.state (31.0f, G->wiz_fast4);
	qc::ai_face (self);
}

// orig_mon_wizard.qc:318
void wiz_fast4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast4);
	// void()    wiz_fast4    =[    $magatt4,        wiz_fast5    ] {ai_face();};
	self.state (32.0f, G->wiz_fast5);
	qc::ai_face (self);
}

// orig_mon_wizard.qc:319
void wiz_fast5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast5);
	// void()    wiz_fast5    =[    $magatt5,        wiz_fast6    ] {ai_face();};
	self.state (33.0f, G->wiz_fast6);
	qc::ai_face (self);
}

// orig_mon_wizard.qc:320
void wiz_fast6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast6);
	// void()    wiz_fast6    =[    $magatt6,        wiz_fast7    ] {ai_face();};
	self.state (34.0f, G->wiz_fast7);
	qc::ai_face (self);
}

// orig_mon_wizard.qc:321
void wiz_fast7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast7);
	// void()    wiz_fast7    =[    $magatt5,        wiz_fast8    ] {ai_face();};
	self.state (33.0f, G->wiz_fast8);
	qc::ai_face (self);
}

// orig_mon_wizard.qc:322
void wiz_fast8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast8);
	// void()    wiz_fast8    =[    $magatt4,        wiz_fast9    ] {ai_face();};
	self.state (32.0f, G->wiz_fast9);
	qc::ai_face (self);
}

// orig_mon_wizard.qc:323
void wiz_fast9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast9);
	// void()    wiz_fast9    =[    $magatt3,        wiz_fast10    ] {ai_face();};
	self.state (31.0f, G->wiz_fast10);
	qc::ai_face (self);
}

// orig_mon_wizard.qc:324
void wiz_fast10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_fast10);
	// void()    wiz_fast10    =[    $magatt2,        wiz_run1    ] {ai_face();SUB_AttackFinished(2);WizardAttackFinished();};
	self.state (30.0f, G->wiz_run1);
	qc::ai_face (self);
	qc::SUB_AttackFinished (self, 2.0f);
	qc::WizardAttackFinished (self);
}

// orig_mon_wizard.qc:326
void wiz_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_pain1);
	// void()    wiz_pain1    =[    $pain1,        wiz_pain2    ] {};
	game::self ().state (42.0f, G->wiz_pain2);
}

// orig_mon_wizard.qc:327
void wiz_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_pain2);
	// void()    wiz_pain2    =[    $pain2,        wiz_pain3    ] {};
	game::self ().state (43.0f, G->wiz_pain3);
}

// orig_mon_wizard.qc:328
void wiz_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_pain3);
	// void()    wiz_pain3    =[    $pain3,        wiz_pain4    ] {};
	game::self ().state (44.0f, G->wiz_pain4);
}

// orig_mon_wizard.qc:329
void wiz_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_pain4);
	// void()    wiz_pain4    =[    $pain4,        wiz_run1    ] {};
	game::self ().state (45.0f, G->wiz_run1);
}

// orig_mon_wizard.qc:331
void wiz_death1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_death1);
	float t0;
	// void()    wiz_death1    =[    $death1,        wiz_death2    ] {
	self.state (46.0f, G->wiz_death2);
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
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// sound(self, CHAN_VOICE, "wizard/wdeath.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_wdeath_wav, 1.0f, G->TRUE_);
	// };
}

// orig_mon_wizard.qc:339
void wiz_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_death2);
	// void()    wiz_death2    =[    $death2,        wiz_death3    ] {};
	game::self ().state (47.0f, G->wiz_death3);
}

// orig_mon_wizard.qc:340
void wiz_death3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_death3);
	// void()    wiz_death3    =[    $death3,        wiz_death4    ]{self.solid = SOLID_NOT;};
	self.state (48.0f, G->wiz_death4);
	self.set (&qfields::solid, 0.0f);
}

// orig_mon_wizard.qc:341
void wiz_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_death4);
	// void()    wiz_death4    =[    $death4,        wiz_death5    ] {};
	game::self ().state (49.0f, G->wiz_death5);
}

// orig_mon_wizard.qc:342
void wiz_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_death5);
	// void()    wiz_death5    =[    $death5,        wiz_death6    ] {};
	game::self ().state (50.0f, G->wiz_death6);
}

// orig_mon_wizard.qc:343
void wiz_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_death6);
	// void()    wiz_death6    =[    $death6,        wiz_death7    ] {};
	game::self ().state (51.0f, G->wiz_death7);
}

// orig_mon_wizard.qc:344
void wiz_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_death7);
	// void()    wiz_death7    =[    $death7,        wiz_death8    ] {};
	game::self ().state (52.0f, G->wiz_death8);
}

// orig_mon_wizard.qc:345
void wiz_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wiz_death8);
	// void()    wiz_death8    =[    $death8,        wiz_death8    ] {SUB_DoLaterSelf(monster_check_remove_corpse, 5);};
	game::self ().state (53.0f, G->wiz_death8);
	qc::SUB_DoLaterSelf (G->monster_check_remove_corpse, 5.0f);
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
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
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
	qc::wiz_death1 (self);
	// };
}

// orig_mon_wizard.qc:365
void Wiz_Pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Wiz_Pain);
	float t0;
	// sound(self, CHAN_VOICE, "wizard/wpain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_wpain_wav, 1.0f, G->TRUE_);
	// if(random()*70 > damage)
	t0 = qbi::random () * 70.0f;
	if (t0 > damage)
	{
		// return;        // didn't flinch
		return;
	}
	// wiz_pain1();
	qc::wiz_pain1 ();
	// };
}

// orig_mon_wizard.qc:375
void Wiz_Missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Wiz_Missile);
	// wiz_fast1();
	qc::wiz_fast1 (game::self ());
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
		t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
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
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = scrag_start;
		self.set (&qfields::use, G->scrag_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/wizard.mdl");
	bi::setmodel (self, qstr::progs_wizard_mdl);
	// setsize(self, '-12 -12 -24', '12 12 42');
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 42.0f));
	// flymonster_start();
	qc::flymonster_start (self);
	// };
}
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
void wiz_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_stand1 ();
	QCPP_DONEG ();
}
void wiz_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_stand2 ();
	QCPP_DONEG ();
}
void wiz_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_stand3 ();
	QCPP_DONEG ();
}
void wiz_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_stand4 ();
	QCPP_DONEG ();
}
void wiz_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_stand5 ();
	QCPP_DONEG ();
}
void wiz_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_stand6 ();
	QCPP_DONEG ();
}
void wiz_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_stand7 ();
	QCPP_DONEG ();
}
void wiz_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_stand8 ();
	QCPP_DONEG ();
}
void wiz_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_walk1 ();
	QCPP_DONEG ();
}
void wiz_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_walk2 ();
	QCPP_DONEG ();
}
void wiz_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_walk3 ();
	QCPP_DONEG ();
}
void wiz_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_walk4 ();
	QCPP_DONEG ();
}
void wiz_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_walk5 ();
	QCPP_DONEG ();
}
void wiz_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_walk6 ();
	QCPP_DONEG ();
}
void wiz_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_walk7 ();
	QCPP_DONEG ();
}
void wiz_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_walk8 ();
	QCPP_DONEG ();
}
void wiz_side1 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_side1 ();
	QCPP_DONEG ();
}
void wiz_side2 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_side2 ();
	QCPP_DONEG ();
}
void wiz_side3 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_side3 ();
	QCPP_DONEG ();
}
void wiz_side4 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_side4 ();
	QCPP_DONEG ();
}
void wiz_side5 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_side5 ();
	QCPP_DONEG ();
}
void wiz_side6 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_side6 ();
	QCPP_DONEG ();
}
void wiz_side7 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_side7 ();
	QCPP_DONEG ();
}
void wiz_side8 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_side8 ();
	QCPP_DONEG ();
}
void wiz_run1 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run1 ();
	QCPP_DONEG ();
}
void wiz_run2 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run2 ();
	QCPP_DONEG ();
}
void wiz_run3 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run3 ();
	QCPP_DONEG ();
}
void wiz_run4 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run4 ();
	QCPP_DONEG ();
}
void wiz_run5 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run5 ();
	QCPP_DONEG ();
}
void wiz_run6 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run6 ();
	QCPP_DONEG ();
}
void wiz_run7 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run7 ();
	QCPP_DONEG ();
}
void wiz_run8 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run8 ();
	QCPP_DONEG ();
}
void wiz_run9 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run9 ();
	QCPP_DONEG ();
}
void wiz_run10 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run10 ();
	QCPP_DONEG ();
}
void wiz_run11 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run11 ();
	QCPP_DONEG ();
}
void wiz_run12 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run12 ();
	QCPP_DONEG ();
}
void wiz_run13 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run13 ();
	QCPP_DONEG ();
}
void wiz_run14 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_run14 ();
	QCPP_DONEG ();
}
void wiz_fast1 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast1 (game::self ());
	QCPP_DONEG ();
}
void wiz_fast2 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast2 (game::self ());
	QCPP_DONEG ();
}
void wiz_fast3 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast3 (game::self ());
	QCPP_DONEG ();
}
void wiz_fast4 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast4 (game::self ());
	QCPP_DONEG ();
}
void wiz_fast5 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast5 (game::self ());
	QCPP_DONEG ();
}
void wiz_fast6 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast6 (game::self ());
	QCPP_DONEG ();
}
void wiz_fast7 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast7 (game::self ());
	QCPP_DONEG ();
}
void wiz_fast8 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast8 (game::self ());
	QCPP_DONEG ();
}
void wiz_fast9 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast9 (game::self ());
	QCPP_DONEG ();
}
void wiz_fast10 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_fast10 (game::self ());
	QCPP_DONEG ();
}
void wiz_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_pain1 ();
	QCPP_DONEG ();
}
void wiz_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_pain2 ();
	QCPP_DONEG ();
}
void wiz_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_pain3 ();
	QCPP_DONEG ();
}
void wiz_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_pain4 ();
	QCPP_DONEG ();
}
void wiz_death1 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_death1 (game::self ());
	QCPP_DONEG ();
}
void wiz_death2 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_death2 ();
	QCPP_DONEG ();
}
void wiz_death3 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_death3 (game::self ());
	QCPP_DONEG ();
}
void wiz_death4 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_death4 ();
	QCPP_DONEG ();
}
void wiz_death5 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_death5 ();
	QCPP_DONEG ();
}
void wiz_death6 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_death6 ();
	QCPP_DONEG ();
}
void wiz_death7 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_death7 ();
	QCPP_DONEG ();
}
void wiz_death8 ()
{
	float* const qg = qcvm->globals;
	qc::wiz_death8 ();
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
