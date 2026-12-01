// cu_m_wizard.cpp -- the game code of QuakeC's copper/cu_m_wizard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
		self.set (&qfields::cu_attack_state, G->TRUE_);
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
		qc::cu_traceline2 (cu_spot1, cu_spot2, self, G->VR_ATT_DAGGER_);
		// if (trace_ent != self.enemy)
		if (G->trace_ent != self->enemy)
		{
			// self.cu_attack_state = cu_AS_STRAIGHT;
			self.set (&qfields::cu_attack_state, G->TRUE_);
			// return cu_FALSE;
			return 0.0f;
		}
		// if (cu_enemy_range == cu_RANGE_MELEE)
	}
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// else if (cu_enemy_range == cu_RANGE_NEAR)
	}
	else if (G->cu_enemy_range == G->TRUE_)
	{
		// cu_chance = 0.6;
		cu_chance = 0.600000024f;
		// else if (cu_enemy_range == cu_RANGE_MID)
	}
	else if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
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
		self.set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_enemy_range == cu_RANGE_MID)
	if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
	{
		// self.cu_attack_state = cu_AS_STRAIGHT;
		self.set (&qfields::cu_attack_state, G->TRUE_);
		// return cu_FALSE;
		return 0.0f;
	}
	// self.cu_attack_state = cu_AS_SLIDING;
	self.set (&qfields::cu_attack_state, G->VR_ATT_DAGGER_);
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
	if (((G->cu_enemy_range != G->TRUE_) || t1) || qbi::random () < 0.5f)
	{
		// self.cu_attack_state = cu_AS_STRAIGHT;
		self.set (&qfields::cu_attack_state, G->TRUE_);
		// }
		return;
	}
	// self.cu_attack_state = cu_AS_SLIDING;
	self.set (&qfields::cu_attack_state, G->VR_ATT_DAGGER_);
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
		self->owner.set (&qfields::effects, (float)((int)E (self->owner)->effects | (int)G->VR_ATT_DAGGER_));
		// cu_dst = cu_enemy_vispos() - self.movedir;
		QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
		cu_dst = QV (OFS_RETURN) - self->movedir;
		// cu_vec = normalize(cu_dst - self.origin);
		cu_vec = qbi::normalize (cu_dst - self->origin);
		// sound (self, cu_CHAN_WEAPON, "wizard/wattack.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::wizard_wattack_wav, 1.0f, G->TRUE_);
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
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_widle1_wav, 1.0f, G->VR_ATT_DAGGER_);
		}
		// if (cu_wr < 1.5)
		if (cu_wr < 1.5f)
		{
			// sound (self, cu_CHAN_VOICE, "wizard/widle2.wav", 1, cu_ATTN_IDLE);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_widle2_wav, 1.0f, G->VR_ATT_DAGGER_);
		}
		// return;
	}
}

// copper/cu_m_wizard.qc:200
void cu_wiz_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand1);
	// void() cu_wiz_stand1 =[ $hover1, cu_wiz_stand2 ] {cu_ai_stand();}
	game::self ().state (0.0f, G->cu_wiz_stand2);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:201
void cu_wiz_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand2);
	// void() cu_wiz_stand2 =[ $hover2, cu_wiz_stand3 ] {cu_ai_stand();}
	game::self ().state (1.0f, G->cu_wiz_stand3);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:202
void cu_wiz_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand3);
	// void() cu_wiz_stand3 =[ $hover3, cu_wiz_stand4 ] {cu_ai_stand();}
	game::self ().state (2.0f, G->cu_wiz_stand4);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:203
void cu_wiz_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand4);
	// void() cu_wiz_stand4 =[ $hover4, cu_wiz_stand5 ] {cu_ai_stand();}
	game::self ().state (3.0f, G->cu_wiz_stand5);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:204
void cu_wiz_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand5);
	// void() cu_wiz_stand5 =[ $hover5, cu_wiz_stand6 ] {cu_ai_stand();}
	game::self ().state (4.0f, G->cu_wiz_stand6);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:205
void cu_wiz_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand6);
	// void() cu_wiz_stand6 =[ $hover6, cu_wiz_stand7 ] {cu_ai_stand();}
	game::self ().state (5.0f, G->cu_wiz_stand7);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:206
void cu_wiz_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand7);
	// void() cu_wiz_stand7 =[ $hover7, cu_wiz_stand8 ] {cu_ai_stand();}
	game::self ().state (6.0f, G->cu_wiz_stand8);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:207
void cu_wiz_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand8);
	// void() cu_wiz_stand8 =[ $hover8, cu_wiz_stand9 ] {cu_ai_stand();}
	game::self ().state (7.0f, G->cu_wiz_stand9);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:208
void cu_wiz_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand9);
	// void() cu_wiz_stand9 =[ $hover9, cu_wiz_stand10 ] {cu_ai_stand();}
	game::self ().state (8.0f, G->cu_wiz_stand10);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:209
void cu_wiz_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand10);
	// void() cu_wiz_stand10 =[ $hover10, cu_wiz_stand11 ] {cu_ai_stand();}
	game::self ().state (9.0f, G->cu_wiz_stand11);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:210
void cu_wiz_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand11);
	// void() cu_wiz_stand11 =[ $hover11, cu_wiz_stand12 ] {cu_ai_stand();}
	game::self ().state (10.0f, G->cu_wiz_stand12);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:211
void cu_wiz_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand12);
	// void() cu_wiz_stand12 =[ $hover12, cu_wiz_stand13 ] {cu_ai_stand();}
	game::self ().state (11.0f, G->cu_wiz_stand13);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:212
void cu_wiz_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand13);
	// void() cu_wiz_stand13 =[ $hover13, cu_wiz_stand14 ] {cu_ai_stand();}
	game::self ().state (12.0f, G->cu_wiz_stand14);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:213
void cu_wiz_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand14);
	// void() cu_wiz_stand14 =[ $hover14, cu_wiz_stand15 ] {cu_ai_stand();}
	game::self ().state (13.0f, G->cu_wiz_stand15);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:214
void cu_wiz_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_stand15);
	// void() cu_wiz_stand15 =[ $hover15, cu_wiz_stand1 ] {cu_ai_stand();}
	game::self ().state (14.0f, G->cu_wiz_stand1);
	qc::cu_ai_stand ();
}

// copper/cu_m_wizard.qc:216
void cu_wiz_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk1);
	// void() cu_wiz_walk1 =[ $hover1, cu_wiz_walk2 ] {cu_ai_walk(8);cu_Wiz_idlesound();}
	game::self ().state (0.0f, G->cu_wiz_walk2);
	qc::cu_ai_walk (8.0f);
	qc::cu_Wiz_idlesound (game::self ());
}

// copper/cu_m_wizard.qc:217
void cu_wiz_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk2);
	// void() cu_wiz_walk2 =[ $hover2, cu_wiz_walk3 ] {cu_ai_walk(8);}
	game::self ().state (1.0f, G->cu_wiz_walk3);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:218
void cu_wiz_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk3);
	// void() cu_wiz_walk3 =[ $hover3, cu_wiz_walk4 ] {cu_ai_walk(8);}
	game::self ().state (2.0f, G->cu_wiz_walk4);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:219
void cu_wiz_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk4);
	// void() cu_wiz_walk4 =[ $hover4, cu_wiz_walk5 ] {cu_ai_walk(8);}
	game::self ().state (3.0f, G->cu_wiz_walk5);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:220
void cu_wiz_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk5);
	// void() cu_wiz_walk5 =[ $hover5, cu_wiz_walk6 ] {cu_ai_walk(8);}
	game::self ().state (4.0f, G->cu_wiz_walk6);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:221
void cu_wiz_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk6);
	// void() cu_wiz_walk6 =[ $hover6, cu_wiz_walk7 ] {cu_ai_walk(8);}
	game::self ().state (5.0f, G->cu_wiz_walk7);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:222
void cu_wiz_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk7);
	// void() cu_wiz_walk7 =[ $hover7, cu_wiz_walk8 ] {cu_ai_walk(8);}
	game::self ().state (6.0f, G->cu_wiz_walk8);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:223
void cu_wiz_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk8);
	// void() cu_wiz_walk8 =[ $hover8, cu_wiz_walk9 ] {cu_ai_walk(8);}
	game::self ().state (7.0f, G->cu_wiz_walk9);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:224
void cu_wiz_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk9);
	// void() cu_wiz_walk9 =[ $hover9, cu_wiz_walk10 ] {cu_ai_walk(8);cu_Wiz_idlesound();}
	game::self ().state (8.0f, G->cu_wiz_walk10);
	qc::cu_ai_walk (8.0f);
	qc::cu_Wiz_idlesound (game::self ());
}

// copper/cu_m_wizard.qc:225
void cu_wiz_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk10);
	// void() cu_wiz_walk10 =[ $hover10, cu_wiz_walk11 ] {cu_ai_walk(8);}
	game::self ().state (9.0f, G->cu_wiz_walk11);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:226
void cu_wiz_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk11);
	// void() cu_wiz_walk11 =[ $hover11, cu_wiz_walk12 ] {cu_ai_walk(8);}
	game::self ().state (10.0f, G->cu_wiz_walk12);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:227
void cu_wiz_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk12);
	// void() cu_wiz_walk12 =[ $hover12, cu_wiz_walk13 ] {cu_ai_walk(8);}
	game::self ().state (11.0f, G->cu_wiz_walk13);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:228
void cu_wiz_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk13);
	// void() cu_wiz_walk13 =[ $hover13, cu_wiz_walk14 ] {cu_ai_walk(8);}
	game::self ().state (12.0f, G->cu_wiz_walk14);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:229
void cu_wiz_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk14);
	// void() cu_wiz_walk14 =[ $hover14, cu_wiz_walk15 ] {cu_ai_walk(8);}
	game::self ().state (13.0f, G->cu_wiz_walk15);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:230
void cu_wiz_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_walk15);
	// void() cu_wiz_walk15 =[ $hover15, cu_wiz_walk1 ] {cu_ai_walk(8);}
	game::self ().state (14.0f, G->cu_wiz_walk1);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_wizard.qc:232
void cu_wiz_side1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side1);
	// void() cu_wiz_side1 =[ $hover1, cu_wiz_side2 ] {
	game::self ().state (0.0f, G->cu_wiz_side2);
	// if (self.cu_attack_state == cu_AS_STRAIGHT)
	if (E (G->self)->cu_attack_state == G->TRUE_)
	{
		// cu_wiz_run1();
		qc::cu_wiz_run1 ();
		// return;
		return;
	}
	// cu_ai_run(8);
	qc::cu_ai_run (8.0f);
	// cu_Wiz_idlesound();
	qc::cu_Wiz_idlesound (game::self ());
	// }
}

// copper/cu_m_wizard.qc:241
void cu_wiz_side2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side2);
	// void() cu_wiz_side2 =[ $hover2, cu_wiz_side3 ] {cu_ai_run(8);}
	game::self ().state (1.0f, G->cu_wiz_side3);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:242
void cu_wiz_side3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side3);
	// void() cu_wiz_side3 =[ $hover3, cu_wiz_side4 ] {cu_ai_run(8);}
	game::self ().state (2.0f, G->cu_wiz_side4);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:243
void cu_wiz_side4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side4);
	// void() cu_wiz_side4 =[ $hover4, cu_wiz_side5 ] {cu_ai_run(8);}
	game::self ().state (3.0f, G->cu_wiz_side5);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:244
void cu_wiz_side5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side5);
	// void() cu_wiz_side5 =[ $hover5, cu_wiz_side6 ] {cu_ai_run(8);}
	game::self ().state (4.0f, G->cu_wiz_side6);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:245
void cu_wiz_side6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side6);
	// void() cu_wiz_side6 =[ $hover6, cu_wiz_side7 ] {cu_ai_run(8);}
	game::self ().state (5.0f, G->cu_wiz_side7);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:246
void cu_wiz_side7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side7);
	// void() cu_wiz_side7 =[ $hover7, cu_wiz_side8 ] {cu_ai_run(8);}
	game::self ().state (6.0f, G->cu_wiz_side8);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:247
void cu_wiz_side8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side8);
	// void() cu_wiz_side8 =[ $hover8, cu_wiz_side9 ] {cu_ai_run(8);}
	game::self ().state (7.0f, G->cu_wiz_side9);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:248
void cu_wiz_side9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side9);
	// void() cu_wiz_side9 =[ $hover9, cu_wiz_side10 ] {cu_ai_run(8);cu_Wiz_idlesound();}
	game::self ().state (8.0f, G->cu_wiz_side10);
	qc::cu_ai_run (8.0f);
	qc::cu_Wiz_idlesound (game::self ());
}

// copper/cu_m_wizard.qc:249
void cu_wiz_side10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side10);
	// void() cu_wiz_side10 =[ $hover10, cu_wiz_side11 ] {cu_ai_run(8);}
	game::self ().state (9.0f, G->cu_wiz_side11);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:250
void cu_wiz_side11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side11);
	// void() cu_wiz_side11 =[ $hover11, cu_wiz_side12 ] {cu_ai_run(8);}
	game::self ().state (10.0f, G->cu_wiz_side12);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:251
void cu_wiz_side12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side12);
	// void() cu_wiz_side12 =[ $hover12, cu_wiz_side13 ] {cu_ai_run(8);}
	game::self ().state (11.0f, G->cu_wiz_side13);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:252
void cu_wiz_side13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side13);
	// void() cu_wiz_side13 =[ $hover13, cu_wiz_side14 ] {cu_ai_run(8);}
	game::self ().state (12.0f, G->cu_wiz_side14);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:253
void cu_wiz_side14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side14);
	// void() cu_wiz_side14 =[ $hover14, cu_wiz_side15 ] {cu_ai_run(8);}
	game::self ().state (13.0f, G->cu_wiz_side15);
	qc::cu_ai_run (8.0f);
}

// copper/cu_m_wizard.qc:254
void cu_wiz_side15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_side15);
	// void() cu_wiz_side15 =[ $hover15, cu_wiz_side1 ] {cu_ai_run(8);
	game::self ().state (14.0f, G->cu_wiz_side1);
	qc::cu_ai_run (8.0f);
	// if (!cu_enemy_vis)
	if (!QI (G->cu_enemy_vis))
	{
		// self.cu_attack_state = cu_AS_STRAIGHT; // we've casually strafed out of view like an idiot
		game::self ().set (&qfields::cu_attack_state, G->TRUE_);
		// self.think = cu_wiz_run1;
		game::self ().set (&qfields::think, G->cu_wiz_run1);
	}
	// }
}

// copper/cu_m_wizard.qc:262
void cu_wiz_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run1);
	// void() cu_wiz_run1 =[ $fly1,  cu_wiz_run2 ] {
	game::self ().state (15.0f, G->cu_wiz_run2);
	// if (self.cu_attack_state == cu_AS_SLIDING)
	if (E (G->self)->cu_attack_state == G->VR_ATT_DAGGER_)
	{
		// cu_wiz_side1();
		qc::cu_wiz_side1 ();
		// return;
		return;
	}
	// cu_ai_run(16);
	qc::cu_ai_run (16.0f);
	// cu_Wiz_idlesound();
	qc::cu_Wiz_idlesound (game::self ());
	// }
}

// copper/cu_m_wizard.qc:271
void cu_wiz_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run2);
	// void() cu_wiz_run2 =[ $fly2,  cu_wiz_run3 ] {cu_ai_run(16);}
	game::self ().state (16.0f, G->cu_wiz_run3);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:272
void cu_wiz_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run3);
	// void() cu_wiz_run3 =[ $fly3,  cu_wiz_run4 ] {cu_ai_run(16);}
	game::self ().state (17.0f, G->cu_wiz_run4);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:273
void cu_wiz_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run4);
	// void() cu_wiz_run4 =[ $fly4,  cu_wiz_run5 ] {cu_ai_run(16);}
	game::self ().state (18.0f, G->cu_wiz_run5);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:274
void cu_wiz_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run5);
	// void() cu_wiz_run5 =[ $fly5,  cu_wiz_run6 ] {cu_ai_run(16);}
	game::self ().state (19.0f, G->cu_wiz_run6);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:275
void cu_wiz_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run6);
	// void() cu_wiz_run6 =[ $fly6,  cu_wiz_run7 ] {cu_ai_run(16);}
	game::self ().state (20.0f, G->cu_wiz_run7);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:276
void cu_wiz_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run7);
	// void() cu_wiz_run7 =[ $fly7,  cu_wiz_run8 ] {cu_ai_run(16);}
	game::self ().state (21.0f, G->cu_wiz_run8);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:277
void cu_wiz_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run8);
	// void() cu_wiz_run8 =[ $fly8,  cu_wiz_run9 ] {cu_ai_run(16);}
	game::self ().state (22.0f, G->cu_wiz_run9);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:278
void cu_wiz_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run9);
	// void() cu_wiz_run9 =[ $fly9,  cu_wiz_run10 ] {cu_ai_run(16);}
	game::self ().state (23.0f, G->cu_wiz_run10);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:279
void cu_wiz_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run10);
	// void() cu_wiz_run10 =[ $fly10,  cu_wiz_run11 ] {cu_ai_run(16);}
	game::self ().state (24.0f, G->cu_wiz_run11);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:280
void cu_wiz_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run11);
	// void() cu_wiz_run11 =[ $fly11,  cu_wiz_run12 ] {cu_ai_run(16);}
	game::self ().state (25.0f, G->cu_wiz_run12);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:281
void cu_wiz_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run12);
	// void() cu_wiz_run12 =[ $fly12,  cu_wiz_run13 ] {cu_ai_run(16);}
	game::self ().state (26.0f, G->cu_wiz_run13);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:282
void cu_wiz_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run13);
	// void() cu_wiz_run13 =[ $fly13,  cu_wiz_run14 ] {cu_ai_run(16);}
	game::self ().state (27.0f, G->cu_wiz_run14);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:283
void cu_wiz_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_run14);
	// void() cu_wiz_run14 =[ $fly14,  cu_wiz_run1 ] {cu_ai_run(16);}
	game::self ().state (28.0f, G->cu_wiz_run1);
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_wizard.qc:285
void cu_wiz_fast1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast1);
	// void() cu_wiz_fast1 =[ $magatt1,  cu_wiz_fast2 ] {cu_ai_face();cu_Wiz_StartFast();}
	self.state (29.0f, G->cu_wiz_fast2);
	qc::cu_ai_face (self);
	qc::cu_Wiz_StartFast (self);
}

// copper/cu_m_wizard.qc:286
void cu_wiz_fast2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast2);
	// void() cu_wiz_fast2 =[ $magatt2,  cu_wiz_fast3 ] {cu_ai_face();}
	self.state (30.0f, G->cu_wiz_fast3);
	qc::cu_ai_face (self);
}

// copper/cu_m_wizard.qc:287
void cu_wiz_fast3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast3);
	// void() cu_wiz_fast3 =[ $magatt3,  cu_wiz_fast4 ] {cu_ai_face();}
	self.state (31.0f, G->cu_wiz_fast4);
	qc::cu_ai_face (self);
}

// copper/cu_m_wizard.qc:288
void cu_wiz_fast4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast4);
	// void() cu_wiz_fast4 =[ $magatt4,  cu_wiz_fast5 ] {cu_ai_face();}
	self.state (32.0f, G->cu_wiz_fast5);
	qc::cu_ai_face (self);
}

// copper/cu_m_wizard.qc:289
void cu_wiz_fast5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast5);
	// void() cu_wiz_fast5 =[ $magatt5,  cu_wiz_fast6 ] {cu_ai_face();}
	self.state (33.0f, G->cu_wiz_fast6);
	qc::cu_ai_face (self);
}

// copper/cu_m_wizard.qc:290
void cu_wiz_fast6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast6);
	// void() cu_wiz_fast6 =[ $magatt6,  cu_wiz_fast7 ] {cu_ai_face();}
	self.state (34.0f, G->cu_wiz_fast7);
	qc::cu_ai_face (self);
}

// copper/cu_m_wizard.qc:291
void cu_wiz_fast7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast7);
	// void() cu_wiz_fast7 =[ $magatt7,  cu_wiz_fast8 ] {cu_ai_face();}
	self.state (35.0f, G->cu_wiz_fast8);
	qc::cu_ai_face (self);
}

// copper/cu_m_wizard.qc:292
void cu_wiz_fast8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast8);
	// void() cu_wiz_fast8 =[ $magatt8,  cu_wiz_fast9 ] {cu_ai_face();}
	self.state (36.0f, G->cu_wiz_fast9);
	qc::cu_ai_face (self);
}

// copper/cu_m_wizard.qc:293
void cu_wiz_fast9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast9);
	// void() cu_wiz_fast9 =[ $magatt10,  cu_wiz_fast10 ] {cu_ai_face();}
	self.state (38.0f, G->cu_wiz_fast10);
	qc::cu_ai_face (self);
}

// copper/cu_m_wizard.qc:294
void cu_wiz_fast10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_fast10);
	// void() cu_wiz_fast10 =[ $magatt12,  cu_wiz_run1 ] {cu_ai_face();
	self.state (40.0f, G->cu_wiz_run1);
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

// copper/cu_m_wizard.qc:302
void cu_wiz_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_pain1);
	// void() cu_wiz_pain1 =[ $pain1,  cu_wiz_pain2 ] {cu_ai_nop();cu_PainFinished(0.2);}
	self.state (42.0f, G->cu_wiz_pain2);
	qc::cu_ai_nop (self);
	qc::cu_PainFinished (self, 0.200000003f);
}

// copper/cu_m_wizard.qc:303
void cu_wiz_pain2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_pain2);
	// void() cu_wiz_pain2 =[ $pain2,  cu_wiz_pain3 ] {cu_ai_nop();}
	self.state (43.0f, G->cu_wiz_pain3);
	qc::cu_ai_nop (self);
}

// copper/cu_m_wizard.qc:304
void cu_wiz_pain3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_pain3);
	// void() cu_wiz_pain3 =[ $pain3,  cu_wiz_pain4 ] {cu_ai_nop();}
	self.state (44.0f, G->cu_wiz_pain4);
	qc::cu_ai_nop (self);
}

// copper/cu_m_wizard.qc:305
void cu_wiz_pain4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_pain4);
	// void() cu_wiz_pain4 =[ $pain4,  cu_wiz_run1 ] {cu_ai_nop();}
	self.state (45.0f, G->cu_wiz_run1);
	qc::cu_ai_nop (self);
}

// copper/cu_m_wizard.qc:307
void cu_wiz_death1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_death1);
	float t0;
	// void() cu_wiz_death1 =[ $death1,  cu_wiz_death2 ] {
	self.state (46.0f, G->cu_wiz_death2);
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
	self.set (&qfields::flags, qc::cu_not (self->flags, G->FL_ONGROUND_));
	// sound (self, cu_CHAN_VOICE, "wizard/wdeath.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_wdeath_wav, 1.0f, G->TRUE_);
	// }
}

// copper/cu_m_wizard.qc:314
void cu_wiz_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_death2);
	// void() cu_wiz_death2 =[ $death2,  cu_wiz_death3 ] {}
	game::self ().state (47.0f, G->cu_wiz_death3);
}

// copper/cu_m_wizard.qc:315
void cu_wiz_death3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_death3);
	// void() cu_wiz_death3 =[ $death3,  cu_wiz_death4 ] {self.solid = cu_SOLID_NOT; self.flags = cu_not(self.flags, cu_FL_ONGROUND);}
	self.state (48.0f, G->cu_wiz_death4);
	self.set (&qfields::solid, 0.0f);
	self.set (&qfields::flags, qc::cu_not (self->flags, G->FL_ONGROUND_));
}

// copper/cu_m_wizard.qc:316
void cu_wiz_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_death4);
	// void() cu_wiz_death4 =[ $death4,  cu_wiz_death5 ] {}
	game::self ().state (49.0f, G->cu_wiz_death5);
}

// copper/cu_m_wizard.qc:317
void cu_wiz_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_death5);
	// void() cu_wiz_death5 =[ $death5,  cu_wiz_death6 ] {}
	game::self ().state (50.0f, G->cu_wiz_death6);
}

// copper/cu_m_wizard.qc:320
void cu_wiz_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_death6);
	// void() cu_wiz_death6 =[ $death6,  cu_wiz_death7 ] {}
	game::self ().state (51.0f, G->cu_wiz_death7);
}

// copper/cu_m_wizard.qc:321
void cu_wiz_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_death7);
	// void() cu_wiz_death7 =[ $death7,  cu_wiz_death8 ] {}
	game::self ().state (52.0f, G->cu_wiz_death8);
}

// copper/cu_m_wizard.qc:322
void cu_wiz_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_wiz_death8);
	// void() cu_wiz_death8 =[ $death8,  cu_SUB_Null ] {}// deathvoidcheck(); }
	game::self ().state (53.0f, G->cu_SUB_Null);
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
	qc::cu_wiz_death1 (self);
	// }
}

// copper/cu_m_wizard.qc:338
void cu_Wiz_Pain (Ent self, Ent, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Wiz_Pain);
	float t0;
	// sound (self, cu_CHAN_VOICE, "wizard/wpain.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_wpain_wav, 1.0f, G->TRUE_);
	// if (random()*70 > cu_damage)
	t0 = qbi::random () * 70.0f;
	if (t0 > cu_damage)
	{
		// return;  // didn't flinch
		return;
	}
	// cu_wiz_pain1 ();
	qc::cu_wiz_pain1 (self);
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
	bi::setsize (G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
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
	bi::setsize (G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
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
void cu_wiz_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand1 ();
	QCPP_DONEG ();
}
void cu_wiz_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand2 ();
	QCPP_DONEG ();
}
void cu_wiz_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand3 ();
	QCPP_DONEG ();
}
void cu_wiz_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand4 ();
	QCPP_DONEG ();
}
void cu_wiz_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand5 ();
	QCPP_DONEG ();
}
void cu_wiz_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand6 ();
	QCPP_DONEG ();
}
void cu_wiz_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand7 ();
	QCPP_DONEG ();
}
void cu_wiz_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand8 ();
	QCPP_DONEG ();
}
void cu_wiz_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand9 ();
	QCPP_DONEG ();
}
void cu_wiz_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand10 ();
	QCPP_DONEG ();
}
void cu_wiz_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand11 ();
	QCPP_DONEG ();
}
void cu_wiz_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand12 ();
	QCPP_DONEG ();
}
void cu_wiz_stand13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand13 ();
	QCPP_DONEG ();
}
void cu_wiz_stand14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand14 ();
	QCPP_DONEG ();
}
void cu_wiz_stand15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_stand15 ();
	QCPP_DONEG ();
}
void cu_wiz_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk1 ();
	QCPP_DONEG ();
}
void cu_wiz_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk2 ();
	QCPP_DONEG ();
}
void cu_wiz_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk3 ();
	QCPP_DONEG ();
}
void cu_wiz_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk4 ();
	QCPP_DONEG ();
}
void cu_wiz_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk5 ();
	QCPP_DONEG ();
}
void cu_wiz_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk6 ();
	QCPP_DONEG ();
}
void cu_wiz_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk7 ();
	QCPP_DONEG ();
}
void cu_wiz_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk8 ();
	QCPP_DONEG ();
}
void cu_wiz_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk9 ();
	QCPP_DONEG ();
}
void cu_wiz_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk10 ();
	QCPP_DONEG ();
}
void cu_wiz_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk11 ();
	QCPP_DONEG ();
}
void cu_wiz_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk12 ();
	QCPP_DONEG ();
}
void cu_wiz_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk13 ();
	QCPP_DONEG ();
}
void cu_wiz_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk14 ();
	QCPP_DONEG ();
}
void cu_wiz_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_walk15 ();
	QCPP_DONEG ();
}
void cu_wiz_side1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side1 ();
	QCPP_DONEG ();
}
void cu_wiz_side2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side2 ();
	QCPP_DONEG ();
}
void cu_wiz_side3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side3 ();
	QCPP_DONEG ();
}
void cu_wiz_side4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side4 ();
	QCPP_DONEG ();
}
void cu_wiz_side5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side5 ();
	QCPP_DONEG ();
}
void cu_wiz_side6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side6 ();
	QCPP_DONEG ();
}
void cu_wiz_side7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side7 ();
	QCPP_DONEG ();
}
void cu_wiz_side8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side8 ();
	QCPP_DONEG ();
}
void cu_wiz_side9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side9 ();
	QCPP_DONEG ();
}
void cu_wiz_side10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side10 ();
	QCPP_DONEG ();
}
void cu_wiz_side11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side11 ();
	QCPP_DONEG ();
}
void cu_wiz_side12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side12 ();
	QCPP_DONEG ();
}
void cu_wiz_side13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side13 ();
	QCPP_DONEG ();
}
void cu_wiz_side14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side14 ();
	QCPP_DONEG ();
}
void cu_wiz_side15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_side15 ();
	QCPP_DONEG ();
}
void cu_wiz_run1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run1 ();
	QCPP_DONEG ();
}
void cu_wiz_run2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run2 ();
	QCPP_DONEG ();
}
void cu_wiz_run3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run3 ();
	QCPP_DONEG ();
}
void cu_wiz_run4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run4 ();
	QCPP_DONEG ();
}
void cu_wiz_run5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run5 ();
	QCPP_DONEG ();
}
void cu_wiz_run6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run6 ();
	QCPP_DONEG ();
}
void cu_wiz_run7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run7 ();
	QCPP_DONEG ();
}
void cu_wiz_run8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run8 ();
	QCPP_DONEG ();
}
void cu_wiz_run9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run9 ();
	QCPP_DONEG ();
}
void cu_wiz_run10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run10 ();
	QCPP_DONEG ();
}
void cu_wiz_run11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run11 ();
	QCPP_DONEG ();
}
void cu_wiz_run12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run12 ();
	QCPP_DONEG ();
}
void cu_wiz_run13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run13 ();
	QCPP_DONEG ();
}
void cu_wiz_run14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_run14 ();
	QCPP_DONEG ();
}
void cu_wiz_fast1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast1 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_fast2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast2 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_fast3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast3 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_fast4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast4 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_fast5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast5 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_fast6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast6 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_fast7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast7 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_fast8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast8 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_fast9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast9 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_fast10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_fast10 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_pain1 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_pain2 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_pain3 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_pain4 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_death1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_death1 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_death2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_death2 ();
	QCPP_DONEG ();
}
void cu_wiz_death3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_death3 (game::self ());
	QCPP_DONEG ();
}
void cu_wiz_death4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_death4 ();
	QCPP_DONEG ();
}
void cu_wiz_death5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_death5 ();
	QCPP_DONEG ();
}
void cu_wiz_death6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_death6 ();
	QCPP_DONEG ();
}
void cu_wiz_death7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_death7 ();
	QCPP_DONEG ();
}
void cu_wiz_death8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_wiz_death8 ();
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
