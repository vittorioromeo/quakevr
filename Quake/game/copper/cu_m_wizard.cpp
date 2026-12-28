// cu_m_wizard.cpp -- the game code of QuakeC's copper/cu_m_wizard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu_m_wizard.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_m_wizard.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_WizardCheckAttack = 23338;
constexpr int cu_WizardAttackFinished = 23339;
constexpr int cu_launch_wizspike = 23340;
constexpr int cu_Wiz_FastFire = 23341;
constexpr int cu_Wiz_Shot = 23342;
constexpr int cu_Wiz_StartFast = 23343;
constexpr int cu_Wiz_idlesound = 23344;
constexpr int cu_wiz_stand1 = 23345;
constexpr int cu_wiz_stand2 = 23346;
constexpr int cu_wiz_stand3 = 23347;
constexpr int cu_wiz_stand4 = 23348;
constexpr int cu_wiz_stand5 = 23349;
constexpr int cu_wiz_stand6 = 23350;
constexpr int cu_wiz_stand7 = 23351;
constexpr int cu_wiz_stand8 = 23352;
constexpr int cu_wiz_stand9 = 23353;
constexpr int cu_wiz_stand10 = 23354;
constexpr int cu_wiz_stand11 = 23355;
constexpr int cu_wiz_stand12 = 23356;
constexpr int cu_wiz_stand13 = 23357;
constexpr int cu_wiz_stand14 = 23358;
constexpr int cu_wiz_stand15 = 23359;
constexpr int cu_wiz_walk1 = 23360;
constexpr int cu_wiz_walk2 = 23361;
constexpr int cu_wiz_walk3 = 23362;
constexpr int cu_wiz_walk4 = 23363;
constexpr int cu_wiz_walk5 = 23364;
constexpr int cu_wiz_walk6 = 23365;
constexpr int cu_wiz_walk7 = 23366;
constexpr int cu_wiz_walk8 = 23367;
constexpr int cu_wiz_walk9 = 23368;
constexpr int cu_wiz_walk10 = 23369;
constexpr int cu_wiz_walk11 = 23370;
constexpr int cu_wiz_walk12 = 23371;
constexpr int cu_wiz_walk13 = 23372;
constexpr int cu_wiz_walk14 = 23373;
constexpr int cu_wiz_walk15 = 23374;
constexpr int cu_wiz_side1 = 23375;
constexpr int cu_wiz_side2 = 23376;
constexpr int cu_wiz_side3 = 23377;
constexpr int cu_wiz_side4 = 23378;
constexpr int cu_wiz_side5 = 23379;
constexpr int cu_wiz_side6 = 23380;
constexpr int cu_wiz_side7 = 23381;
constexpr int cu_wiz_side8 = 23382;
constexpr int cu_wiz_side9 = 23383;
constexpr int cu_wiz_side10 = 23384;
constexpr int cu_wiz_side11 = 23385;
constexpr int cu_wiz_side12 = 23386;
constexpr int cu_wiz_side13 = 23387;
constexpr int cu_wiz_side14 = 23388;
constexpr int cu_wiz_side15 = 23389;
constexpr int cu_wiz_run1 = 23390;
constexpr int cu_wiz_run2 = 23391;
constexpr int cu_wiz_run3 = 23392;
constexpr int cu_wiz_run4 = 23393;
constexpr int cu_wiz_run5 = 23394;
constexpr int cu_wiz_run6 = 23395;
constexpr int cu_wiz_run7 = 23396;
constexpr int cu_wiz_run8 = 23397;
constexpr int cu_wiz_run9 = 23398;
constexpr int cu_wiz_run10 = 23399;
constexpr int cu_wiz_run11 = 23400;
constexpr int cu_wiz_run12 = 23401;
constexpr int cu_wiz_run13 = 23402;
constexpr int cu_wiz_run14 = 23403;
constexpr int cu_wiz_fast1 = 23404;
constexpr int cu_wiz_fast2 = 23405;
constexpr int cu_wiz_fast3 = 23406;
constexpr int cu_wiz_fast4 = 23407;
constexpr int cu_wiz_fast5 = 23408;
constexpr int cu_wiz_fast6 = 23409;
constexpr int cu_wiz_fast7 = 23410;
constexpr int cu_wiz_fast8 = 23411;
constexpr int cu_wiz_fast9 = 23412;
constexpr int cu_wiz_fast10 = 23413;
constexpr int cu_wiz_pain1 = 23414;
constexpr int cu_wiz_pain2 = 23415;
constexpr int cu_wiz_pain3 = 23416;
constexpr int cu_wiz_pain4 = 23417;
constexpr int cu_wiz_death1 = 23418;
constexpr int cu_wiz_death2 = 23419;
constexpr int cu_wiz_death3 = 23420;
constexpr int cu_wiz_death4 = 23421;
constexpr int cu_wiz_death5 = 23422;
constexpr int cu_wiz_death6 = 23423;
constexpr int cu_wiz_death7 = 23424;
constexpr int cu_wiz_death8 = 23425;
constexpr int cu_wiz_die = 23426;
constexpr int cu_Wiz_Pain = 23427;
constexpr int cu_monster_wizard_spawn = 23428;
constexpr int cu_monster_wizard_spawner = 23429;
constexpr int cu_monster_wizard = 23430;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm progs_h_wizard_mdl {53717}; // "progs/h_wizard.mdl"
constexpr game::StrImm progs_w_spike2_mdl {76057}; // "progs/w_spike2.mdl"
constexpr game::StrImm progs_w_spike_mdl {53531}; // "progs/w_spike.mdl"
constexpr game::StrImm progs_wizard_mdl {55481}; // "progs/wizard.mdl"
constexpr game::StrImm was_scragged_by_a_scrag {76059}; // "was scragged by a Scrag"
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
using game::Str;
} // namespace

namespace qc
{

// copper/cu_m_wizard.qc:37
float cu_WizardCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_WizardCheckAttack);
	float cu_chance, t0;
	glm::vec3 cu_spot1, cu_spot2, v0;
	// if (time < self.cu_attack_finished)
	if (G->time < self->cu_attack_finished)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!cu_enemy_vis)
	if (!QI (G->cu_enemy_vis))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_enemy_range >= cu_RANGE_FAR)
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.cu_attack_state = cu_AS_STRAIGHT;
		self.set (&qfields::cu_attack_state, qk::AS_STRAIGHT);
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!cu_has_invis(self.enemy)) // but not if we can't see him
	t0 = qc::cu_has_invis (self->enemy);
	if (!QI (t0))
	{
		// cu_spot1 = self.origin + self.view_ofs;
		cu_spot1 = self->origin + self->view_ofs;
		// cu_spot2 = self.enemy.origin + self.enemy.view_ofs;
		v0 = E (self->enemy)->origin;
		cu_spot2 = v0 + E (self->enemy)->view_ofs;
		// cu_traceline2(cu_spot1, cu_spot2, self, cu_TRACE_WATER);
		qc::cu_traceline2 (cu_spot1, cu_spot2, self, qk::cu_TRACE_WATER);
		// if (trace_ent != self.enemy)
		if (G->trace_ent != self->enemy)
		{
			// self.cu_attack_state = cu_AS_STRAIGHT;
			self.set (&qfields::cu_attack_state, qk::AS_STRAIGHT);
			// return cu_FALSE;
			return 0.0f;
		}
		// if (cu_enemy_range == cu_RANGE_MELEE)
	}
	if (G->cu_enemy_range == qk::RANGE_MELEE)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// else if (cu_enemy_range == cu_RANGE_NEAR)
	}
	else if (G->cu_enemy_range == qk::RANGE_NEAR)
	{
		// cu_chance = 0.6;
		cu_chance = 0.600000024f;
		// else if (cu_enemy_range == cu_RANGE_MID)
	}
	else if (G->cu_enemy_range == qk::RANGE_MID)
	{
		// cu_chance = 0.2;
		cu_chance = 0.200000003f;
		// else
		// cu_chance = 0;
	}
	else
	{
		cu_chance = 0.0f;
		// if (random () < cu_chance)
	}
	t0 = qbi::random () < cu_chance;
	if (QI (t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		self.set (&qfields::cu_attack_state, qk::AS_MISSILE);
		// return cu_TRUE;
		return 1.0f;
	}
	// if (cu_enemy_range == cu_RANGE_MID)
	if (G->cu_enemy_range == qk::RANGE_MID)
	{
		// self.cu_attack_state = cu_AS_STRAIGHT;
		self.set (&qfields::cu_attack_state, qk::AS_STRAIGHT);
		// return cu_FALSE;
		return 0.0f;
	}
	// self.cu_attack_state = cu_AS_SLIDING;
	self.set (&qfields::cu_attack_state, qk::AS_SLIDING);
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_wizard.qc:97
void cu_WizardAttackFinished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_WizardAttackFinished);
	bool t1;
	// cu_enemy_range = cu_range(self.enemy);
	G->cu_enemy_range = qc::cu_range (self, self->enemy);
	// cu_enemy_vis = cu_visible(self.enemy);
	G->cu_enemy_vis = qc::cu_visible (self, self->enemy);
	// if (cu_enemy_range != cu_RANGE_NEAR || !cu_enemy_vis || random() < 0.5)
	t1 = !G->cu_enemy_vis;
	if (((G->cu_enemy_range != qk::RANGE_NEAR) || t1) || qbi::random () < 0.5f)
	{
		// self.cu_attack_state = cu_AS_STRAIGHT;
		self.set (&qfields::cu_attack_state, qk::AS_STRAIGHT);
		// }
		return;
	}
	// self.cu_attack_state = cu_AS_SLIDING;
	self.set (&qfields::cu_attack_state, qk::AS_SLIDING);
	// }
}

// copper/cu_m_wizard.qc:116
Ent cu_launch_wizspike (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_wizspike);
	int cu_spike;
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// cu_spike = cu_launch_projectile(cu_org, cu_vel*720, "wizspike"); // FLYMISSILE
		cu_spike = qc::cu_launch_projectile (self, cu_org, cu_vel * 720.0f, qstr::wizspike).ofs ();
		// cu_spike.dmg = 20;
		Ent (cu_spike).set (&qfields::dmg, 20.0f);
		// cu_SUB_ChangeModel (cu_spike, VR_ModelOr("progs/w_spike2.mdl", "progs/w_spike.mdl"));
		qc::cu_SUB_ChangeModel (Ent (cu_spike),
		                        Str (QI (qc::VR_ModelOr (qstr::progs_w_spike2_mdl, qstr::progs_w_spike_mdl).bits ())));
		// else
		// cu_spike = cu_launch_projectile(cu_org, cu_vel*600, "wizspike"); // FLYMISSILE
	}
	else
	{
		cu_spike = qc::cu_launch_projectile (self, cu_org, cu_vel * 600.0f, qstr::wizspike).ofs ();
		// cu_spike.dmg = 9;
		Ent (cu_spike).set (&qfields::dmg, 9.0f);
		// cu_SUB_ChangeModel (cu_spike, "progs/w_spike.mdl");
		qc::cu_SUB_ChangeModel (Ent (cu_spike), qstr::progs_w_spike_mdl);
		// cu_spike.touch = cu_spike_touch;
	}
	Ent (cu_spike).set (&qfields::touch, G->cu_spike_touch);
	// return cu_spike;
	return Ent (cu_spike);
}

// copper/cu_m_wizard.qc:137
void cu_Wiz_FastFire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Wiz_FastFire);
	int cu_wsp, t0;
	glm::vec3 cu_vec, cu_dst;
	// if (self.owner.health > 0)
	if (E (self->owner)->health > 0.0f)
	{
		// self.owner.effects = self.owner.effects | cu_EF_MUZZLEFLASH;
		self->owner.set (&qfields::effects, (float)((int)E (self->owner)->effects | (int)qk::EF_MUZZLEFLASH));
		// cu_dst = cu_enemy_vispos() - self.movedir;
		QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
		cu_dst = QV (OFS_RETURN) - self->movedir;
		// cu_vec = normalize(cu_dst - self.origin);
		cu_vec = qbi::normalize (cu_dst - self->origin);
		// sound (self, cu_CHAN_WEAPON, "wizard/wattack.wav", 1, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_WEAPON, qstr::wizard_wattack_wav, 1.0f, qk::ATTN_NORM);
		// cu_wsp = cu_launch_wizspike (self.origin, cu_vec);
		cu_wsp = qc::cu_launch_wizspike (self, self->origin, cu_vec).ofs ();
		// cu_wsp.owner = cu_wsp.cu_trueowner = self.owner;
		t0 = self->owner.ofs ();
		Ent (cu_wsp).set (&qfields::cu_trueowner, Ent (t0));
		Ent (cu_wsp).set (&qfields::owner, Ent (t0));
	}
	// remove (self);
	bi::remove (self);
	// }
}

// copper/cu_m_wizard.qc:158
void cu_Wiz_Shot (Ent self, float cu_when, float cu_where)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Wiz_Shot);
	int cu_missile;
	glm::vec3 v0;
	// cu_missile = spawn ();
	cu_missile = bi::spawn ().ofs ();
	// cu_missile.owner = self;
	Ent (cu_missile).set (&qfields::owner, self);
	// setsize (cu_missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (cu_missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin (cu_missile, self.origin + '0 0 24' + v_forward * 14 + v_right * cu_where);
	v0 = (self->origin + glm::vec3 (0.0f, 0.0f, 24.0f)) + (G->v_forward * 14.0f);
	bi::setorigin (Ent (cu_missile), v0 + (G->v_right * cu_where));
	// cu_missile.enemy = self.enemy;
	Ent (cu_missile).set (&qfields::enemy, self->enemy);
	// cu_missile.nextthink = time + cu_when;
	Ent (cu_missile).set (&qfields::nextthink, G->time + cu_when);
	// cu_missile.think = cu_Wiz_FastFire;
	Ent (cu_missile).set (&qfields::think, G->cu_Wiz_FastFire);
	// cu_missile.movedir = v_right * cu_where;
	Ent (cu_missile).set (&qfields::movedir, G->v_right * cu_where);
	// }
}

// copper/cu_m_wizard.qc:172
void cu_Wiz_StartFast (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Wiz_StartFast);
	// self.v_angle = self.angles;
	self.set (&qfields::v_angle, self->angles);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// cu_Wiz_Shot(0.3, -13);
	qc::cu_Wiz_Shot (self, 0.300000012f, -13.0f);
	// cu_Wiz_Shot(0.8, 13);
	qc::cu_Wiz_Shot (self, 0.800000012f, 13.0f);
	// }
}

// copper/cu_m_wizard.qc:184
void cu_Wiz_idlesound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Wiz_idlesound);
	float cu_wr;
	// if (self.cu_show_hostile > time) return;
	if (self->cu_show_hostile > G->time)
	{
		return;
	}
	// cu_wr = random() * 5;
	cu_wr = qbi::random () * 5.0f;
	// if (self.wait < time)
	if (self->wait < G->time)
	{
		// self.wait = time + 2;
		self.set (&qfields::wait, G->time + 2.0f);
		// if (cu_wr > 4.5)
		if (cu_wr > 4.5f)
		{
			// sound (self, cu_CHAN_VOICE, "wizard/widle1.wav", 1,  cu_ATTN_IDLE);
			qc::sound (self, qk::CHAN_VOICE, qstr::wizard_widle1_wav, 1.0f, qk::ATTN_IDLE);
		}
		// if (cu_wr < 1.5)
		if (cu_wr < 1.5f)
		{
			// sound (self, cu_CHAN_VOICE, "wizard/widle2.wav", 1, cu_ATTN_IDLE);
			qc::sound (self, qk::CHAN_VOICE, qstr::wizard_widle2_wav, 1.0f, qk::ATTN_IDLE);
		}
		// return;
	}
}

// copper/cu_m_wizard.qc:232
static void cu_wiz_side1_act (Ent)
{
	QCPP_VM ();
	// void() cu_wiz_side1 =[ $hover1, cu_wiz_side2 ] {
	// if (self.cu_attack_state == cu_AS_STRAIGHT)
	if (E (G->self)->cu_attack_state == qk::AS_STRAIGHT)
	{
		// cu_wiz_run1();
		game::playFrame (G->cu_wiz_run1);
		// return;
		return;
	}
	// cu_ai_run(8);
	qc::cu_ai_run (8.0f);
	// cu_Wiz_idlesound();
	qc::cu_Wiz_idlesound (game::self ());
	// }
}

// copper/cu_m_wizard.qc:254
static void cu_wiz_side15_act (Ent)
{
	QCPP_VM ();
	// void() cu_wiz_side15 =[ $hover15, cu_wiz_side1 ] {cu_ai_run(8);
	qc::cu_ai_run (8.0f);
	// if (!cu_enemy_vis)
	if (!QI (G->cu_enemy_vis))
	{
		// self.cu_attack_state = cu_AS_STRAIGHT; // we've casually strafed out of view like an idiot
		game::self ().set (&qfields::cu_attack_state, qk::AS_STRAIGHT);
		// self.think = cu_wiz_run1;
		game::self ().set (&qfields::think, G->cu_wiz_run1);
	}
	// }
}

// copper/cu_m_wizard.qc:262
static void cu_wiz_run1_act (Ent)
{
	QCPP_VM ();
	// void() cu_wiz_run1 =[ $fly1,  cu_wiz_run2 ] {
	// if (self.cu_attack_state == cu_AS_SLIDING)
	if (E (G->self)->cu_attack_state == qk::AS_SLIDING)
	{
		// cu_wiz_side1();
		game::playFrame (G->cu_wiz_side1);
		// return;
		return;
	}
	// cu_ai_run(16);
	qc::cu_ai_run (16.0f);
	// cu_Wiz_idlesound();
	qc::cu_Wiz_idlesound (game::self ());
	// }
}

// copper/cu_m_wizard.qc:294
static void cu_wiz_fast10_act (Ent self)
{
	QCPP_VM ();
	// void() cu_wiz_fast10 =[ $magatt12,  cu_wiz_run1 ] {cu_ai_face();
	qc::cu_ai_face (self);
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// cu_ai_attack_finished(3 * random());
		qc::cu_ai_attack_finished (self, 3.0f * qbi::random ());
		// else
		// cu_ai_attack_finished(1.5 + random());
	}
	else
	{
		qc::cu_ai_attack_finished (self, 1.5f + qbi::random ());
		// cu_WizardAttackFinished();
	}
	qc::cu_WizardAttackFinished (self);
	// }
}

// copper/cu_m_wizard.qc:307
static void cu_wiz_death1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_wiz_death1 =[ $death1,  cu_wiz_death2 ] {
	float t0;
	// self.velocity_x = -200 + 400*random();
	t0 = 400.0f * qbi::random ();
	QSETF (self, fld::velocity_x, 819619, -200.0f + t0);
	// self.velocity_y = -200 + 400*random();
	t0 = 400.0f * qbi::random ();
	QSETF (self, fld::velocity_y, 819624, -200.0f + t0);
	// self.velocity_z = 100 + 100*random();
	t0 = 100.0f * qbi::random ();
	QSETF (self, fld::velocity_z, 819629, 100.0f + t0);
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	self.set (&qfields::flags, qc::cu_not (self->flags, qk::FL_ONGROUND));
	// sound (self, cu_CHAN_VOICE, "wizard/wdeath.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::wizard_wdeath_wav, 1.0f, qk::ATTN_NORM);
	// }
}

// copper/cu_m_wizard.qc:315
static void cu_wiz_death3_act (Ent self)
{
	QCPP_VM ();
	// void() cu_wiz_death3 =[ $death3,  cu_wiz_death4 ] {self.solid = cu_SOLID_NOT; self.flags = cu_not(self.flags, cu_FL_ONGROUND);}
	self.set (&qfields::solid, 0.0f);
	self.set (&qfields::flags, qc::cu_not (self->flags, qk::FL_ONGROUND));
}

// copper/cu_m_wizard.qc:325
void cu_wiz_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_die);
	// if (self.health < -40)
	if (self->health < -40.0f)
	{
		// cu_Gib ("progs/h_wizard.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_wizard_mdl, self->health);
		// return;
		return;
	}
	// cu_wiz_death1 ();
	game::playFrame (G->cu_wiz_death1, self);
	// }
}

// copper/cu_m_wizard.qc:338
void cu_Wiz_Pain (Ent self, Ent, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Wiz_Pain);
	float t0;
	// sound (self, cu_CHAN_VOICE, "wizard/wpain.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::wizard_wpain_wav, 1.0f, qk::ATTN_NORM);
	// if (random()*70 > cu_damage)
	t0 = qbi::random () * 70.0f;
	if (t0 > cu_damage)
	{
		// return;  // didn't flinch
		return;
	}
	// cu_wiz_pain1 ();
	game::playFrame (G->cu_wiz_pain1, self);
	// }
}

// copper/cu_m_wizard.qc:348
void cu_monster_wizard_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_wizard_spawn);
	// self.classname = "monster_wizard";
	game::self ().set (&qfields::classname, qstr::monster_wizard);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/wizard.mdl");
	bi::setmodel (G->self, qstr::progs_wizard_mdl);
	// setsize (self, cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
	bi::setsize (G->self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	// self.health = 80;
	game::self ().set (&qfields::health, 80.0f);
	// self.cu_th_stand = cu_wiz_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_wiz_stand1);
	// self.cu_th_walk = cu_wiz_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_wiz_walk1);
	// self.cu_th_run = cu_wiz_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_wiz_run1);
	// self.cu_th_missile = cu_wiz_fast1;
	game::self ().set (&qfields::cu_th_missile, G->cu_wiz_fast1);
	// self.cu_th_pain = cu_Wiz_Pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_Wiz_Pain);
	// self.cu_th_die = cu_wiz_die;
	game::self ().set (&qfields::cu_th_die, G->cu_wiz_die);
	// self.cu_th_checkattack = cu_WizardCheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_WizardCheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was scragged by a Scrag";
		game::self ().set (&qfields::deathtype, qstr::was_scragged_by_a_scrag);
	}
	// self.height = cu_zeroconvertdefault(self.height, 35);
	F (OFS_RETURN) = qc::cu_zeroconvertdefault (E (G->self)->height, 35.0f);
	game::self ().set (&qfields::height, F (OFS_RETURN));
	// self.cu_jump_flag = self.height; // remember original value for short term nav tweaking
	game::self ().set (&qfields::cu_jump_flag, E (G->self)->height);
	// cu_flymonster_start();
	qc::cu_flymonster_start ();
	// }
}

// copper/cu_m_wizard.qc:375
void cu_monster_wizard_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_wizard_spawner);
	// void() cu_monster_wizard_spawner = {cu_mon_spawner_use(cu_monster_wizard_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_wizard_spawn);
}

/*cu:QUAKED monster_wizard (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Scrag (the WIZARD), 80 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry

"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
*/
// copper/cu_m_wizard.qc:396
void cu_monster_wizard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_wizard);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (game::self ());
	if (!QI (t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model ("progs/wizard.mdl");
	bi::precache_model (qstr::progs_wizard_mdl);
	// precache_model ("progs/h_wizard.mdl");
	bi::precache_model (qstr::progs_h_wizard_mdl);
	// precache_model ("progs/w_spike.mdl");
	bi::precache_model (qstr::progs_w_spike_mdl);
	// precache_model (VR_ModelOr("progs/w_spike2.mdl", "progs/w_spike.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_w_spike2_mdl, qstr::progs_w_spike_mdl).bits ())));
	// precache_sound ("wizard/hit.wav");  // used by c code
	bi::precache_sound (qstr::wizard_hit_wav);
	// precache_sound ("wizard/wattack.wav");
	bi::precache_sound (qstr::wizard_wattack_wav);
	// precache_sound ("wizard/wdeath.wav");
	bi::precache_sound (qstr::wizard_wdeath_wav);
	// precache_sound ("wizard/widle1.wav");
	bi::precache_sound (qstr::wizard_widle1_wav);
	// precache_sound ("wizard/widle2.wav");
	bi::precache_sound (qstr::wizard_widle2_wav);
	// precache_sound ("wizard/wpain.wav");
	bi::precache_sound (qstr::wizard_wpain_wav);
	// precache_sound ("wizard/wsight.wav");
	bi::precache_sound (qstr::wizard_wsight_wav);
	// self.health = 80;
	game::self ().set (&qfields::health, 80.0f);
	// setsize (self, cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
	bi::setsize (G->self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	// if ( cu_monster_spawnsetup( cu_monster_wizard_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_wizard_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_wizard_spawn();
	qc::cu_monster_wizard_spawn ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_wizard[] = {
	// copper/cu_m_wizard.qc:200
	{fnum::cu_wiz_stand1, 0, fnum::cu_wiz_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $hover1
	{fnum::cu_wiz_stand2, 1, fnum::cu_wiz_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $hover2
	{fnum::cu_wiz_stand3, 2, fnum::cu_wiz_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $hover3
	{fnum::cu_wiz_stand4, 3, fnum::cu_wiz_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $hover4
	{fnum::cu_wiz_stand5, 4, fnum::cu_wiz_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $hover5
	{fnum::cu_wiz_stand6, 5, fnum::cu_wiz_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $hover6
	{fnum::cu_wiz_stand7, 6, fnum::cu_wiz_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $hover7
	{fnum::cu_wiz_stand8, 7, fnum::cu_wiz_stand9, [] (Ent) { qc::cu_ai_stand (); }}, // $hover8
	{fnum::cu_wiz_stand9, 8, fnum::cu_wiz_stand10, [] (Ent) { qc::cu_ai_stand (); }}, // $hover9
	{fnum::cu_wiz_stand10, 9, fnum::cu_wiz_stand11, [] (Ent) { qc::cu_ai_stand (); }}, // $hover10
	{fnum::cu_wiz_stand11, 10, fnum::cu_wiz_stand12, [] (Ent) { qc::cu_ai_stand (); }}, // $hover11
	{fnum::cu_wiz_stand12, 11, fnum::cu_wiz_stand13, [] (Ent) { qc::cu_ai_stand (); }}, // $hover12
	{fnum::cu_wiz_stand13, 12, fnum::cu_wiz_stand14, [] (Ent) { qc::cu_ai_stand (); }}, // $hover13
	{fnum::cu_wiz_stand14, 13, fnum::cu_wiz_stand15, [] (Ent) { qc::cu_ai_stand (); }}, // $hover14
	{fnum::cu_wiz_stand15, 14, fnum::cu_wiz_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $hover15

	// copper/cu_m_wizard.qc:216
	{fnum::cu_wiz_walk1, 0, fnum::cu_wiz_walk2, [] (Ent) { qc::cu_ai_walk (8.0f); qc::cu_Wiz_idlesound (game::self ()); }}, // $hover1
	{fnum::cu_wiz_walk2, 1, fnum::cu_wiz_walk3, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover2
	{fnum::cu_wiz_walk3, 2, fnum::cu_wiz_walk4, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover3
	{fnum::cu_wiz_walk4, 3, fnum::cu_wiz_walk5, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover4
	{fnum::cu_wiz_walk5, 4, fnum::cu_wiz_walk6, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover5
	{fnum::cu_wiz_walk6, 5, fnum::cu_wiz_walk7, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover6
	{fnum::cu_wiz_walk7, 6, fnum::cu_wiz_walk8, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover7
	{fnum::cu_wiz_walk8, 7, fnum::cu_wiz_walk9, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover8
	{fnum::cu_wiz_walk9, 8, fnum::cu_wiz_walk10, [] (Ent) { qc::cu_ai_walk (8.0f); qc::cu_Wiz_idlesound (game::self ()); }}, // $hover9
	{fnum::cu_wiz_walk10, 9, fnum::cu_wiz_walk11, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover10
	{fnum::cu_wiz_walk11, 10, fnum::cu_wiz_walk12, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover11
	{fnum::cu_wiz_walk12, 11, fnum::cu_wiz_walk13, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover12
	{fnum::cu_wiz_walk13, 12, fnum::cu_wiz_walk14, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover13
	{fnum::cu_wiz_walk14, 13, fnum::cu_wiz_walk15, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover14
	{fnum::cu_wiz_walk15, 14, fnum::cu_wiz_walk1, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $hover15

	// copper/cu_m_wizard.qc:232
	{fnum::cu_wiz_side1, 0, fnum::cu_wiz_side2, cu_wiz_side1_act}, // $hover1
	{fnum::cu_wiz_side2, 1, fnum::cu_wiz_side3, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover2
	{fnum::cu_wiz_side3, 2, fnum::cu_wiz_side4, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover3
	{fnum::cu_wiz_side4, 3, fnum::cu_wiz_side5, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover4
	{fnum::cu_wiz_side5, 4, fnum::cu_wiz_side6, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover5
	{fnum::cu_wiz_side6, 5, fnum::cu_wiz_side7, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover6
	{fnum::cu_wiz_side7, 6, fnum::cu_wiz_side8, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover7
	{fnum::cu_wiz_side8, 7, fnum::cu_wiz_side9, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover8
	{fnum::cu_wiz_side9, 8, fnum::cu_wiz_side10, [] (Ent) { qc::cu_ai_run (8.0f); qc::cu_Wiz_idlesound (game::self ()); }}, // $hover9
	{fnum::cu_wiz_side10, 9, fnum::cu_wiz_side11, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover10
	{fnum::cu_wiz_side11, 10, fnum::cu_wiz_side12, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover11
	{fnum::cu_wiz_side12, 11, fnum::cu_wiz_side13, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover12
	{fnum::cu_wiz_side13, 12, fnum::cu_wiz_side14, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover13
	{fnum::cu_wiz_side14, 13, fnum::cu_wiz_side15, [] (Ent) { qc::cu_ai_run (8.0f); }}, // $hover14
	{fnum::cu_wiz_side15, 14, fnum::cu_wiz_side1, cu_wiz_side15_act}, // $hover15

	// copper/cu_m_wizard.qc:262
	{fnum::cu_wiz_run1, 15, fnum::cu_wiz_run2, cu_wiz_run1_act}, // $fly1
	{fnum::cu_wiz_run2, 16, fnum::cu_wiz_run3, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly2
	{fnum::cu_wiz_run3, 17, fnum::cu_wiz_run4, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly3
	{fnum::cu_wiz_run4, 18, fnum::cu_wiz_run5, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly4
	{fnum::cu_wiz_run5, 19, fnum::cu_wiz_run6, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly5
	{fnum::cu_wiz_run6, 20, fnum::cu_wiz_run7, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly6
	{fnum::cu_wiz_run7, 21, fnum::cu_wiz_run8, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly7
	{fnum::cu_wiz_run8, 22, fnum::cu_wiz_run9, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly8
	{fnum::cu_wiz_run9, 23, fnum::cu_wiz_run10, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly9
	{fnum::cu_wiz_run10, 24, fnum::cu_wiz_run11, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly10
	{fnum::cu_wiz_run11, 25, fnum::cu_wiz_run12, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly11
	{fnum::cu_wiz_run12, 26, fnum::cu_wiz_run13, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly12
	{fnum::cu_wiz_run13, 27, fnum::cu_wiz_run14, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly13
	{fnum::cu_wiz_run14, 28, fnum::cu_wiz_run1, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $fly14

	// copper/cu_m_wizard.qc:285
	{fnum::cu_wiz_fast1, 29, fnum::cu_wiz_fast2, [] (Ent self) { qc::cu_ai_face (self); qc::cu_Wiz_StartFast (self); }}, // $magatt1
	{fnum::cu_wiz_fast2, 30, fnum::cu_wiz_fast3, [] (Ent self) { qc::cu_ai_face (self); }}, // $magatt2
	{fnum::cu_wiz_fast3, 31, fnum::cu_wiz_fast4, [] (Ent self) { qc::cu_ai_face (self); }}, // $magatt3
	{fnum::cu_wiz_fast4, 32, fnum::cu_wiz_fast5, [] (Ent self) { qc::cu_ai_face (self); }}, // $magatt4
	{fnum::cu_wiz_fast5, 33, fnum::cu_wiz_fast6, [] (Ent self) { qc::cu_ai_face (self); }}, // $magatt5
	{fnum::cu_wiz_fast6, 34, fnum::cu_wiz_fast7, [] (Ent self) { qc::cu_ai_face (self); }}, // $magatt6
	{fnum::cu_wiz_fast7, 35, fnum::cu_wiz_fast8, [] (Ent self) { qc::cu_ai_face (self); }}, // $magatt7
	{fnum::cu_wiz_fast8, 36, fnum::cu_wiz_fast9, [] (Ent self) { qc::cu_ai_face (self); }}, // $magatt8
	{fnum::cu_wiz_fast9, 38, fnum::cu_wiz_fast10, [] (Ent self) { qc::cu_ai_face (self); }}, // $magatt10
	{fnum::cu_wiz_fast10, 40, fnum::cu_wiz_run1, cu_wiz_fast10_act}, // $magatt12

	// copper/cu_m_wizard.qc:302
	{fnum::cu_wiz_pain1, 42, fnum::cu_wiz_pain2, [] (Ent self) { qc::cu_ai_nop (self); qc::cu_PainFinished (self, 0.200000003f); }}, // $pain1
	{fnum::cu_wiz_pain2, 43, fnum::cu_wiz_pain3, [] (Ent self) { qc::cu_ai_nop (self); }}, // $pain2
	{fnum::cu_wiz_pain3, 44, fnum::cu_wiz_pain4, [] (Ent self) { qc::cu_ai_nop (self); }}, // $pain3
	{fnum::cu_wiz_pain4, 45, fnum::cu_wiz_run1, [] (Ent self) { qc::cu_ai_nop (self); }}, // $pain4

	// copper/cu_m_wizard.qc:307
	{fnum::cu_wiz_death1, 46, fnum::cu_wiz_death2, cu_wiz_death1_act}, // $death1
	{fnum::cu_wiz_death2, 47, fnum::cu_wiz_death3}, // $death2
	{fnum::cu_wiz_death3, 48, fnum::cu_wiz_death4, cu_wiz_death3_act}, // $death3
	{fnum::cu_wiz_death4, 49, fnum::cu_wiz_death5}, // $death4
	{fnum::cu_wiz_death5, 50, fnum::cu_wiz_death6}, // $death5
	{fnum::cu_wiz_death6, 51, fnum::cu_wiz_death7}, // $death6
	{fnum::cu_wiz_death7, 52, fnum::cu_wiz_death8}, // $death7
	{fnum::cu_wiz_death8, 53, fnum::cu_SUB_Null}, // $death8; deathvoidcheck(); }
};
// clang-format on
extern const game::FrameTable cu_m_wizard_frames {frames_cu_m_wizard, (int)Q_COUNTOF (frames_cu_m_wizard)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_WizardCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_WizardCheckAttack (game::self ());
}
void cu_WizardAttackFinished ()
{
	float* const qg = qcvm->globals;
	qc::cu_WizardAttackFinished (game::self ());
	QCPP_DONEG ();
}
void cu_launch_wizspike ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_launch_wizspike (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void cu_Wiz_FastFire ()
{
	float* const qg = qcvm->globals;
	qc::cu_Wiz_FastFire (game::self ());
	QCPP_DONEG ();
}
void cu_Wiz_Shot ()
{
	float* const qg = qcvm->globals;
	qc::cu_Wiz_Shot (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_Wiz_StartFast ()
{
	float* const qg = qcvm->globals;
	qc::cu_Wiz_StartFast (game::self ());
	QCPP_DONEG ();
}
void cu_Wiz_idlesound ()
{
	float* const qg = qcvm->globals;
	qc::cu_Wiz_idlesound (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_die (game::self ());
	QCPP_DONEG ();
}
void cu_Wiz_Pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_Wiz_Pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_monster_wizard_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_wizard_spawn ();
	QCPP_DONEG ();
}
void cu_monster_wizard_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_wizard_spawner ();
	QCPP_DONEG ();
}
void cu_monster_wizard ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_wizard ();
	QCPP_DONEG ();
}
} // namespace qct
