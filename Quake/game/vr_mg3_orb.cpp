// vr_mg3_orb.cpp -- the game code of QuakeC's vr_mg3_orb.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_orb.h"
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
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Orb_Available = 8678;
constexpr int MG3_PainLightning = 8679;
constexpr int OrbCheckAttack = 8680;
constexpr int OrbAttackFinished = 8681;
constexpr int Orb_idlesound = 8682;
constexpr int orb_stand1 = 8683;
constexpr int orb_walk1 = 8684;
constexpr int orb_side1 = 8685;
constexpr int orb_run1 = 8686;
constexpr int orb_fast1 = 8687;
constexpr int orb_fast2 = 8688;
constexpr int orb_fast3 = 8689;
constexpr int orb_fast4 = 8690;
constexpr int orb_fast5 = 8691;
constexpr int orb_pain1 = 8692;
constexpr int orb_pain2 = 8693;
constexpr int orb_pain3 = 8694;
constexpr int orb_pain4 = 8695;
constexpr int orb_death1 = 8696;
constexpr int orb_death2 = 8697;
constexpr int orb_death3 = 8698;
constexpr int orb_death4 = 8699;
constexpr int orb_death_touch = 8700;
constexpr int orb_die = 8701;
constexpr int Orb_Pain = 8702;
constexpr int Orb_Missile = 8703;
constexpr int orb_blast = 8704;
constexpr int T_OrbTouch = 8705;
constexpr int monster_orb_precache = 8706;
constexpr int monster_orb = 8707;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss2_sight_wav {53662}; // "boss2/sight.wav"
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_orb {53627}; // "monster_orb"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm orb_sphere {63072}; // "orb_sphere"
constexpr game::StrImm owned_mg3_orb_orb_death_wav {63067}; // "owned/mg3/orb/orb_death.wav"
constexpr game::StrImm owned_mg3_orb_orb_pain_wav {63068}; // "owned/mg3/orb/orb_pain.wav"
constexpr game::StrImm owned_mg3_progs_rogue_sphere_mdl {63066}; // "owned/mg3/progs/rogue/sphere.mdl"
constexpr game::StrImm owned_mg3_progs_teleporter_eye_blink {56461}; // "owned/mg3/progs/teleporter_eye_blink.mdl"
constexpr game::StrImm wizard_hit_wav {55610}; // "wizard/hit.wav"
constexpr game::StrImm wizard_wattack_wav {53532}; // "wizard/wattack.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_orb.qc:39
float MG3_Orb_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Orb_Available);
	float t0;
	// return fileexists("owned/mg3/progs/teleporter_eye_blink.mdl") && fileexists("owned/mg3/progs/rogue/sphere.mdl");
	t0 = bi::fileexists (qstr::owned_mg3_progs_teleporter_eye_blink);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_rogue_sphere_mdl);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_orb.qc:52
void MG3_PainLightning (Ent self, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_PainLightning);
	float t2;
	glm::vec3 tang, org;
	// vector tang = '0 0 0';
	tang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// tang_x = random() * 180 + 180; // (a positive pitch: above the horizon)
	t2 = qbi::random () * 180.0f;
	tang.x = t2 + 180.0f;
	// tang_y = random() * 360;
	tang.y = qbi::random () * 360.0f;
	// makevectors(tang);
	bi::makevectors (tang);
	// vector org = self.origin + p;
	org = self->origin + p;
	// traceline(org, org + v_forward * 1000, TRUE, self);
	bi::traceline (org, org + (G->v_forward * 1000.0f), G->TRUE_, self);
	// sound(self, CHAN_BODY, "misc/power.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_power_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LIGHTNING3);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity(MSG_BROADCAST, self);
	qc::WriteEntity (to::everyoneLossy (), self);
	// WriteByte(MSG_BROADCAST, 0); // (Quake VR's beam id: VR_ParseBeamEntity)
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteVec3(MSG_BROADCAST, org);
	qc::WriteVec3 (to::everyoneLossy (), org);
	// WriteVec3(MSG_BROADCAST, trace_endpos);
	qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
	// };
}

// vr_mg3_orb.qc:72
float OrbCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OrbCheckAttack);
	float ternary, chance, t0;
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
			// orb_run1(); // (upstream: wiz_run1)
			qc::orb_run1 ();
		}
		// return FALSE;
		return 0.0f;
	}
	// entity targ = self.enemy;
	targ = E (G->self)->enemy.ofs ();
	// vector spot1 = self.origin + self.view_ofs;
	spot1 = E (G->self)->origin + E (G->self)->view_ofs;
	// vector spot2 = VR_AI_Origin(targ) + targ.view_ofs;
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
			// orb_run1();
			qc::orb_run1 ();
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
		// if(random() < chance)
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
		// orb_run1();
		qc::orb_run1 ();
		// return FALSE;
		return 0.0f;
	}
	// if(self.attack_state != AS_SLIDING)
	if (E (G->self)->attack_state != G->VR_ATT_DAGGER_)
	{
		// self.attack_state = AS_SLIDING;
		game::self ().set (&qfields::attack_state, G->VR_ATT_DAGGER_);
		// orb_side1();
		qc::orb_side1 ();
	}
	// return FALSE;
	return 0.0f;
}

// vr_mg3_orb.qc:141
void OrbAttackFinished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::OrbAttackFinished);
	// if(enemy_range >= RANGE_MID || !enemy_vis)
	if ((G->enemy_range >= G->VR_ATT_DAGGER_) || (!G->enemy_vis))
	{
		// self.attack_state = AS_STRAIGHT;
		self.set (&qfields::attack_state, G->TRUE_);
		// self.think = orb_run1;
		self.set (&qfields::think, G->orb_run1);
		// };
		return;
	}
	// self.attack_state = AS_SLIDING;
	self.set (&qfields::attack_state, G->VR_ATT_DAGGER_);
	// self.think = orb_side1;
	self.set (&qfields::think, G->orb_side1);
	// };
}

// vr_mg3_orb.qc:155
void Orb_idlesound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Orb_idlesound);
	float t0, t1;
	// if(self.waitmin < time)
	if (self->waitmin < G->time)
	{
		// self.waitmin = time + 15 + random() * 10;
		t0 = G->time + 15.0f;
		t1 = qbi::random () * 10.0f;
		t0 = t0 + t1;
		self.set (&qfields::waitmin, t0);
		// sound(self, CHAN_VOICE, "boss2/sight.wav", 1, ATTN_IDLE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss2_sight_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// vr_mg3_orb.qc:163
void orb_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_stand1);
	// void() orb_stand1 = [$hover1, orb_stand1] {ai_stand();};
	game::self ().state (0.0f, G->orb_stand1);
	qc::ai_stand ();
}

// vr_mg3_orb.qc:164
void orb_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_walk1);
	// void() orb_walk1 = [$hover1, orb_walk1] {ai_walk(8); Orb_idlesound();};
	game::self ().state (0.0f, G->orb_walk1);
	qc::ai_walk (8.0f);
	qc::Orb_idlesound (game::self ());
}

// vr_mg3_orb.qc:165
void orb_side1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_side1);
	// void() orb_side1 = [$hover1, orb_side1] {ai_face(); ai_run(16); Orb_idlesound();};
	game::self ().state (0.0f, G->orb_side1);
	qc::ai_face (game::self ());
	qc::ai_run (16.0f);
	qc::Orb_idlesound (game::self ());
}

// vr_mg3_orb.qc:166
void orb_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_run1);
	// void() orb_run1 = [$hover1, orb_run1] {ai_run(16); Orb_idlesound();};
	game::self ().state (0.0f, G->orb_run1);
	qc::ai_run (16.0f);
	qc::Orb_idlesound (game::self ());
}

// vr_mg3_orb.qc:169
void orb_fast1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_fast1);
	float t0;
	// void() orb_fast1 = [$hover1, orb_fast2] {self.ammo_nails = 1 + floor(random() * 3 + 0.5); ai_face();};
	self.state (0.0f, G->orb_fast2);
	t0 = qbi::random () * 3.0f;
	t0 = 1.0f + qbi::floor (t0 + 0.5f);
	self.set (&qfields::ammo_nails, t0);
	qc::ai_face (self);
}

// vr_mg3_orb.qc:170
void orb_fast2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_fast2);
	// void() orb_fast2 = [$blink1, orb_fast3] {};
	game::self ().state (1.0f, G->orb_fast3);
}

// vr_mg3_orb.qc:171
void orb_fast3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_fast3);
	// void() orb_fast3 = [$blink2, orb_fast4] {self.nextthink = time + 0.3; ai_face();};
	self.state (2.0f, G->orb_fast4);
	self.set (&qfields::nextthink, G->time + 0.300000012f);
	qc::ai_face (self);
}

// vr_mg3_orb.qc:172
void orb_fast4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_fast4);
	const Ent self = game::self ();
	float t0;
	// void() orb_fast4 = [$hover1, orb_fast5]
	self.state (0.0f, G->orb_fast5);
	// if(VR_AimCone_Wait(orb_fast4, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->orb_fast4, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ai_face();
	qc::ai_face (self);
	// orb_blast();
	qc::orb_blast ();
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// self.ammo_nails = self.ammo_nails - 1;
	self.set (&qfields::ammo_nails, self->ammo_nails - 1.0f);
	// if(self.ammo_nails > 0)
	if (self->ammo_nails > 0.0f)
	{
		// self.think = orb_fast2;
		self.set (&qfields::think, G->orb_fast2);
	}
	// };
}

// vr_mg3_orb.qc:183
void orb_fast5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_fast5);
	// void() orb_fast5 = [$blink2, orb_run1] {ai_face(); SUB_AttackFinished(2); OrbAttackFinished();};
	self.state (2.0f, G->orb_run1);
	qc::ai_face (self);
	qc::SUB_AttackFinished (self, 2.0f);
	qc::OrbAttackFinished (self);
}

// vr_mg3_orb.qc:186
void orb_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_pain1);
	// void() orb_pain1 = [$blink2, orb_pain2] {self.ammo_shells = 3; self.nextthink = time + 0.2;};
	self.state (2.0f, G->orb_pain2);
	self.set (&qfields::ammo_shells, 3.0f);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// vr_mg3_orb.qc:187
void orb_pain2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_pain2);
	// void() orb_pain2 = [$blink2, orb_pain3]
	self.state (2.0f, G->orb_pain3);
	// MG3_PainLightning('0 0 0');
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.nextthink = time + 0.3;
	self.set (&qfields::nextthink, G->time + 0.300000012f);
	// self.ammo_shells = self.ammo_shells - 1;
	self.set (&qfields::ammo_shells, self->ammo_shells - 1.0f);
	// if(self.ammo_shells > 0)
	if (self->ammo_shells > 0.0f)
	{
		// self.think = orb_pain2;
		self.set (&qfields::think, G->orb_pain2);
	}
	// };
}

// vr_mg3_orb.qc:195
void orb_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_pain3);
	// void() orb_pain3 = [$blink2, orb_pain4] {};
	game::self ().state (2.0f, G->orb_pain4);
}

// vr_mg3_orb.qc:196
void orb_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_pain4);
	// void() orb_pain4 = [$hover1, orb_run1] {};
	game::self ().state (0.0f, G->orb_run1);
}

// vr_mg3_orb.qc:200
void orb_death1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_death1);
	float t0;
	// void() orb_death1 = [$blink1, orb_death2]
	self.state (1.0f, G->orb_death2);
	// self.velocity_x = -200 + 400 * random();
	t0 = 400.0f * qbi::random ();
	QSETF (self, fld::velocity_x, 404287, -200.0f + t0);
	// self.velocity_y = -200 + 400 * random();
	t0 = 400.0f * qbi::random ();
	QSETF (self, fld::velocity_y, 404292, -200.0f + t0);
	// self.velocity_z = 150 + 150 * random();
	t0 = 150.0f * qbi::random ();
	QSETF (self, fld::velocity_z, 404297, 150.0f + t0);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setsize(self, '0 0 0', '0 0 0');
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// sound(self, CHAN_VOICE, "owned/mg3/orb/orb_death.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::owned_mg3_orb_orb_death_wav, 1.0f, G->TRUE_);
	// };
}

// vr_mg3_orb.qc:210
void orb_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_death2);
	// void() orb_death2 = [$blink2, orb_death3] {};
	game::self ().state (2.0f, G->orb_death3);
}

// vr_mg3_orb.qc:211
void orb_death3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_death3);
	// void() orb_death3 = [$blink2, orb_death4] {self.touch = orb_death_touch;};
	self.state (2.0f, G->orb_death4);
	self.set (&qfields::touch, G->orb_death_touch);
}

// vr_mg3_orb.qc:214
void orb_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_death4);
	float t0, t1;
	// void() orb_death4 = [$blink2, orb_death4]
	game::self ().state (2.0f, G->orb_death4);
	// traceline(self.origin, self.origin - '0 0 2', TRUE, self);
	bi::traceline (E (G->self)->origin, E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 2.0f), G->TRUE_, G->self);
	// if((self.flags & FL_ONGROUND) || trace_fraction < 1 || vlen(self.velocity) < 1)
	t0 = (float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_);
	t1 = G->trace_fraction < 1.0f;
	if ((t0 || t1) || qbi::vlen (E (G->self)->velocity) < 1.0f)
	{
		// other = world;
		G->other = G->world;
		// orb_death_touch();
		qc::orb_death_touch ();
		// return;
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_mg3_orb.qc:227
void orb_death_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_death_touch);
	// if(other.solid == SOLID_TRIGGER)
	if (E (G->other)->solid == G->TRUE_)
	{
		// return; // trigger field, do nothing
		return;
	}
	// if((other.solid == SOLID_BBOX) && !(other.health))
	if (E (G->other)->solid == G->VR_ATT_DAGGER_ && !E (G->other)->health)
	{
		// return; // don't explode on projectiles
		return;
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteCoord(MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	// WriteCoord(MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	// WriteCoord(MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	// WriteByte(MSG_BROADCAST, 244);
	qc::WriteByte (to::everyoneLossy (), 244.0f);
	// WriteByte(MSG_BROADCAST, 3);
	qc::WriteByte (to::everyoneLossy (), 3.0f);
	// mg3_orb_blowups = mg3_orb_blowups + 1; // (the tests' count)
	G->mg3_orb_blowups = G->mg3_orb_blowups + 1.0f;
	// T_RadiusDamage(self, self, 100, world);
	qc::T_RadiusDamage (G->self, G->self, 100.0f, G->world);
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_mg3_orb.qc:248
void orb_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_die);
	// orb_death1();
	qc::orb_death1 (self);
	// };
}

// vr_mg3_orb.qc:254
void Orb_Pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Orb_Pain);
	float t0;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(random() * 200 > damage)
	t0 = qbi::random () * 200.0f;
	if (t0 > damage)
	{
		// return; // didn't flinch
		return;
	}
	// sound(self, CHAN_VOICE, "owned/mg3/orb/orb_pain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::owned_mg3_orb_orb_pain_wav, 1.0f, G->TRUE_);
	// self.pain_finished = time + 8;
	self.set (&qfields::pain_finished, G->time + 8.0f);
	// orb_pain1();
	qc::orb_pain1 (self);
	// };
}

// vr_mg3_orb.qc:266
void Orb_Missile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Orb_Missile);
	// orb_fast1();
	qc::orb_fast1 (self);
	// };
}

// vr_mg3_orb.qc:273
void orb_blast ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_blast);
	const Ent self = game::self ();
	float baseSpeed, orbs, t, t0;
	int mis;
	glm::vec3 spreadVec, target, org, vel, vec, newVec, v0;
	// if(!VR_AI_ShotReady(self.origin)) { return; }
	t0 = qc::VR_AI_ShotReady (self, self->origin);
	if (!QI (t0))
	{
		return;
	}
	// float baseSpeed = 400;
	baseSpeed = 400.0f;
	// if(skill > 2)
	if (G->skill > 2.0f)
	{
		// baseSpeed = 500;
		baseSpeed = 500.0f;
		// else if(skill > 0)
	}
	else if (G->skill > 0.0f)
	{
		// baseSpeed = 450;
		baseSpeed = 450.0f;
	}
	// vector spreadVec = '0.1 0.1 0.01';
	spreadVec = glm::vec3 (0.100000001f, 0.100000001f, 0.00999999978f);
	// float orbs = 4 + floor(random() * 2 + 0.5);
	t0 = qbi::random () * 2.0f;
	orbs = 4.0f + qbi::floor (t0 + 0.5f);
	// vector target = VR_AI_Origin(self.enemy);
	target = qc::VR_AI_Origin (self, self->enemy);
	// makevectors(vectoangles(target - self.origin));
	bi::makevectors (bi::vectoangles (target - self->origin));
	// vector org = self.origin + 15 * v_forward;
	org = self->origin + (15.0f * G->v_forward);
	// float t = vlen(target - org) / baseSpeed;
	t = qbi::vlen (target - org) / baseSpeed;
	// vector vel = VR_AI_Vector(self.enemy.velocity);
	vel = qc::VR_AI_Vector (self, E (self->enemy)->velocity);
	// vel_z = 0;
	vel.z = 0.0f;
	// vector vec = normalize(target + t / 4 * vel - org);
	vec = qbi::normalize ((target + ((t / 4.0f) * vel)) - org);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord(MSG_BROADCAST, org_x);
	qc::WriteCoord (to::everyoneLossy (), org.x);
	// WriteCoord(MSG_BROADCAST, org_y);
	qc::WriteCoord (to::everyoneLossy (), org.y);
	// WriteCoord(MSG_BROADCAST, org_z);
	qc::WriteCoord (to::everyoneLossy (), org.z);
	// while(orbs > 0)
	for (;;)
	{
		frame.loop ();
		if (!(orbs > 0.0f))
			break;
		// vector newVec = normalize(vec + crandom() * spreadVec_x * v_right + crandom() * spreadVec_y * v_up);
		t0 = qc::crandom () * spreadVec.x;
		v0 = vec + (t0 * G->v_right);
		t0 = qc::crandom () * spreadVec.y;
		newVec = qbi::normalize (v0 + (t0 * G->v_up));
		// entity mis = launch_spike(org + newVec * 8, newVec);
		mis = qc::launch_spike (org + (newVec * 8.0f), newVec).ofs ();
		// mis.classname = "orb_sphere";
		Ent (mis).set (&qfields::classname, qstr::orb_sphere);
		// mis.owner = self;
		Ent (mis).set (&qfields::owner, G->self);
		// setmodel(mis, "owned/mg3/progs/rogue/sphere.mdl");
		bi::setmodel (Ent (mis), qstr::owned_mg3_progs_rogue_sphere_mdl);
		// setsize(mis, '0 0 0', '0 0 0');
		bi::setsize (Ent (mis), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// mis.velocity = newVec * (baseSpeed + crandom() * 100);
		t0 = qc::crandom () * 100.0f;
		v0 = newVec * (baseSpeed + t0);
		QSETV3 (mis, fld::velocity_x, 404507, v0);
		// mis.velocity = VR_AimCone_Bend(mis.velocity, VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
		QSETV (OFS_RETURN, qc::VR_AimCone_Bend (self, E (mis)->velocity, G->TRUE_));
		QSETV3 (mis, fld::velocity_x, 404512, QV (OFS_RETURN));
		// mis.avelocity = '300 300 300';
		Ent (mis).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
		// mis.avelocity_x = mis.avelocity_x * crandom();
		t0 = E (mis)->avelocity.x;
		t0 = t0 * qc::crandom ();
		QSETF (mis, fld::avelocity, 404519, t0);
		// mis.avelocity_y = mis.avelocity_y * crandom();
		t0 = E (mis)->avelocity.y;
		t0 = t0 * qc::crandom ();
		QSETF (mis, fld::avelocity_y, 404524, t0);
		// mis.avelocity_z = mis.avelocity_z * crandom();
		t0 = E (mis)->avelocity.z;
		t0 = t0 * qc::crandom ();
		QSETF (mis, fld::avelocity_z, 404529, t0);
		// if(orbs % 2 == 0)
		t0 = qc::mod (orbs, 2.0f) == 0.0f;
		if (QI (t0))
		{
			// mis.frags = 1; // (every other one sparks on a wall)
			Ent (mis).set (&qfields::frags, 1.0f);
		}
		// mis.touch = T_OrbTouch;
		Ent (mis).set (&qfields::touch, G->T_OrbTouch);
		// mg3_orb_spheres = mg3_orb_spheres + 1;
		G->mg3_orb_spheres = G->mg3_orb_spheres + 1.0f;
		// orbs = orbs - 1;
		orbs = orbs - 1.0f;
	}
	// }
	// };
}

// vr_mg3_orb.qc:323
void T_OrbTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_OrbTouch);
	int t1 = I (86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;
		return;
	}
	// if(other.classname == "monster_orb" || other.classname == "monster_lava_man" ||
	t0 = QI (QCPP_SEQ (E (G->other)->classname, qstr::monster_orb));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (G->other)->classname, qstr::monster_lava_man));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// other.classname == "monster_super_shambler")
		t1 = QI (QCPP_SEQ (E (G->other)->classname, qstr::monster_super_shambler));
	}
	if (QF (t0) || QF (t1))
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(other.classname == self.classname)
	if (QCPP_SEQ (E (G->other)->classname, E (G->self)->classname))
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E (G->other)->solid == G->TRUE_)
	{
		// return; // trigger field, do nothing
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
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// spawn_touchblood(18);
		qc::spawn_touchblood (game::self (), 18.0f);
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_Damage(other, self, self.owner, 18);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 18.0f);
		// else if(self.frags)
	}
	else if (E (G->self)->frags != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_KNIGHTSPIKE);
		qc::WriteByte (to::everyoneLossy (), G->FL_CLIENT_);
		// WriteCoord(MSG_BROADCAST, self.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord(MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord(MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	}
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_mg3_orb.qc:361
void monster_orb_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_orb_precache);
	// precache_model("owned/mg3/progs/teleporter_eye_blink.mdl");
	bi::precache_model (qstr::owned_mg3_progs_teleporter_eye_blink);
	// precache_model("owned/mg3/progs/rogue/sphere.mdl");
	bi::precache_model (qstr::owned_mg3_progs_rogue_sphere_mdl);
	// precache_sound("wizard/hit.wav"); // (the engine's)
	bi::precache_sound (qstr::wizard_hit_wav);
	// precache_sound("wizard/wattack.wav");
	bi::precache_sound (qstr::wizard_wattack_wav);
	// precache_sound("owned/mg3/orb/orb_death.wav");
	bi::precache_sound (qstr::owned_mg3_orb_orb_death_wav);
	// precache_sound("owned/mg3/orb/orb_pain.wav");
	bi::precache_sound (qstr::owned_mg3_orb_orb_pain_wav);
	// precache_sound("boss2/sight.wav");
	bi::precache_sound (qstr::boss2_sight_wav);
	// precache_sound("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// };
}

/*QUAKED monster_orb (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine's orb (needs the owned Dawn of the Machine data, else nothing spawns): a flying eye of 300 health that sees behind it too, bursts spheres at you (18 each) and throws lightning when hurt; killed, it is flung and blows up (100) where it lands.
*/
// vr_mg3_orb.qc:376
void monster_orb (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_orb);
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
	// if(!VR_Pack_RequireSpawn(MG3_Orb_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn (self, qc::MG3_Orb_Available (), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		return;
	}
	// monster_orb_precache();
	qc::monster_orb_precache ();
	// self.health = 300;
	self.set (&qfields::health, 300.0f);
	// self.th_stand = orb_stand1;
	self.set (&qfields::th_stand, G->orb_stand1);
	// self.th_walk = orb_walk1;
	self.set (&qfields::th_walk, G->orb_walk1);
	// self.th_run = orb_run1;
	self.set (&qfields::th_run, G->orb_run1);
	// self.th_missile = Orb_Missile;
	self.set (&qfields::th_missile, G->Orb_Missile);
	// self.th_pain = Orb_Pain;
	self.set (&qfields::th_pain, G->Orb_Pain);
	// self.th_die = orb_die;
	self.set (&qfields::th_die, G->orb_die);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "owned/mg3/progs/teleporter_eye_blink.mdl");
	bi::setmodel (self, qstr::owned_mg3_progs_teleporter_eye_blink);
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX); // (upstream: MONSTER_SIZE_LARGE)
	bi::setsize (self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// flymonster_start();
	qc::flymonster_start (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_Orb_Available ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_Orb_Available ();
}
void MG3_PainLightning ()
{
	float* const qg = qcvm->globals;
	qc::MG3_PainLightning (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void OrbCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::OrbCheckAttack ();
}
void OrbAttackFinished ()
{
	float* const qg = qcvm->globals;
	qc::OrbAttackFinished (game::self ());
	QCPP_DONEG ();
}
void Orb_idlesound ()
{
	float* const qg = qcvm->globals;
	qc::Orb_idlesound (game::self ());
	QCPP_DONEG ();
}
void orb_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::orb_stand1 ();
	QCPP_DONEG ();
}
void orb_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::orb_walk1 ();
	QCPP_DONEG ();
}
void orb_side1 ()
{
	float* const qg = qcvm->globals;
	qc::orb_side1 ();
	QCPP_DONEG ();
}
void orb_run1 ()
{
	float* const qg = qcvm->globals;
	qc::orb_run1 ();
	QCPP_DONEG ();
}
void orb_fast1 ()
{
	float* const qg = qcvm->globals;
	qc::orb_fast1 (game::self ());
	QCPP_DONEG ();
}
void orb_fast2 ()
{
	float* const qg = qcvm->globals;
	qc::orb_fast2 ();
	QCPP_DONEG ();
}
void orb_fast3 ()
{
	float* const qg = qcvm->globals;
	qc::orb_fast3 (game::self ());
	QCPP_DONEG ();
}
void orb_fast4 ()
{
	float* const qg = qcvm->globals;
	qc::orb_fast4 ();
	QCPP_DONEG ();
}
void orb_fast5 ()
{
	float* const qg = qcvm->globals;
	qc::orb_fast5 (game::self ());
	QCPP_DONEG ();
}
void orb_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::orb_pain1 (game::self ());
	QCPP_DONEG ();
}
void orb_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::orb_pain2 (game::self ());
	QCPP_DONEG ();
}
void orb_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::orb_pain3 ();
	QCPP_DONEG ();
}
void orb_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::orb_pain4 ();
	QCPP_DONEG ();
}
void orb_death1 ()
{
	float* const qg = qcvm->globals;
	qc::orb_death1 (game::self ());
	QCPP_DONEG ();
}
void orb_death2 ()
{
	float* const qg = qcvm->globals;
	qc::orb_death2 ();
	QCPP_DONEG ();
}
void orb_death3 ()
{
	float* const qg = qcvm->globals;
	qc::orb_death3 (game::self ());
	QCPP_DONEG ();
}
void orb_death4 ()
{
	float* const qg = qcvm->globals;
	qc::orb_death4 ();
	QCPP_DONEG ();
}
void orb_death_touch ()
{
	float* const qg = qcvm->globals;
	qc::orb_death_touch ();
	QCPP_DONEG ();
}
void orb_die ()
{
	float* const qg = qcvm->globals;
	qc::orb_die (game::self ());
	QCPP_DONEG ();
}
void Orb_Pain ()
{
	float* const qg = qcvm->globals;
	qc::Orb_Pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void Orb_Missile ()
{
	float* const qg = qcvm->globals;
	qc::Orb_Missile (game::self ());
	QCPP_DONEG ();
}
void orb_blast ()
{
	float* const qg = qcvm->globals;
	qc::orb_blast ();
	QCPP_DONEG ();
}
void T_OrbTouch ()
{
	float* const qg = qcvm->globals;
	qc::T_OrbTouch ();
	QCPP_DONEG ();
}
void monster_orb_precache ()
{
	float* const qg = qcvm->globals;
	qc::monster_orb_precache ();
	QCPP_DONEG ();
}
void monster_orb ()
{
	float* const qg = qcvm->globals;
	qc::monster_orb (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
