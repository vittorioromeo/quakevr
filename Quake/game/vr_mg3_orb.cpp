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
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int attack_state = 473;
constexpr int think = 44;
constexpr int waitmin = 537;
constexpr int ammo_nails = 55;
constexpr int nextthink = 46;
constexpr int ammo_shells = 54;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int touch = 42;
constexpr int pain_finished = 476;
constexpr int classname = 28;
constexpr int owner = 95;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int frags = 49;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int movetype = 8;
} // namespace fld
namespace qb
{
constexpr int fileexists = 301;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int WriteVec3 = 273;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int pointcontents = 36;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg3_orb.qc:39
float MG3_Orb_Available ()
{
	QCPP_ENTERF(8678, 2);
	float t0;
	// return fileexists("owned/mg3/progs/teleporter_eye_blink.mdl") && fileexists("owned/mg3/progs/rogue/sphere.mdl");
	t0 = QBUILTINF(qb::fileexists, QSTR(56461, "owned/mg3/progs/teleporter_eye_blink.mdl"));
	if (t0 != 0.0f)
	{
		QBUILTIN(qb::fileexists, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
	}
	return QRET(t0 && F(OFS_RETURN));
}

// vr_mg3_orb.qc:52
void MG3_PainLightning (glm::vec3 p)
{
	QCPP_ENTERF(8679, 2);
	float t2;
	glm::vec3 tang, org;
	// vector tang = '0 0 0';
	tang = glm::vec3(0.0f, 0.0f, 0.0f);
	// tang_x = random() * 180 + 180; // (a positive pitch: above the horizon)
	t2 = qbi::random() * 180.0f;
	tang.x = t2 + 180.0f;
	// tang_y = random() * 360;
	tang.y = qbi::random() * 360.0f;
	// makevectors(tang);
	QBUILTIN(qb::makevectors, tang);
	// vector org = self.origin + p;
	org = E(G->self)->origin + p;
	// traceline(org, org + v_forward * 1000, TRUE, self);
	QBUILTIN(qb::traceline, org, org + (G->v_forward * 1000.0f), G->TRUE_, G->self);
	// sound(self, CHAN_BODY, "misc/power.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55499, "misc/power.wav"), 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LIGHTNING3);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity(MSG_BROADCAST, self);
	qc::WriteEntity(G->cVR_OffHand, G->self);
	// WriteByte(MSG_BROADCAST, 0); // (Quake VR's beam id: VR_ParseBeamEntity)
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteVec3(MSG_BROADCAST, org);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, org);
	// WriteVec3(MSG_BROADCAST, trace_endpos);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, G->trace_endpos);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:72
float OrbCheckAttack ()
{
	QCPP_ENTERF(8680, 3);
	float ternary, chance, t0;
	int targ;
	glm::vec3 spot1, spot2;
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(!enemy_vis)
	if (!QI(G->enemy_vis))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(enemy_range == RANGE_FAR)
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(self.attack_state != AS_STRAIGHT)
		if (E(G->self)->attack_state != G->TRUE_)
		{
			// self.attack_state = AS_STRAIGHT;
			QSETF(G->self, fld::attack_state, 404089, G->TRUE_);
			// orb_run1(); // (upstream: wiz_run1)
			qc::orb_run1();
		}
		// return FALSE;
		return QRET(0.0f);
	}
	// entity targ = self.enemy;
	targ = E(G->self)->enemy;
	// vector spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// vector spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	spot2 = QV(OFS_RETURN) + E(targ)->view_ofs;
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	QBUILTIN(qb::traceline, spot1, spot2, ternary, G->self);
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent != targ && !qc::VR_Lean_Clear(targ))
	{
		// if(self.attack_state != AS_STRAIGHT)
		if (E(G->self)->attack_state != G->TRUE_)
		{
			// self.attack_state = AS_STRAIGHT;
			QSETF(G->self, fld::attack_state, 404122, G->TRUE_);
			// orb_run1();
			qc::orb_run1();
		}
		// return FALSE;
		return QRET(0.0f);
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
	t0 = qbi::random() < chance;
	if (QI(t0))
	{
		// self.attack_state = AS_MISSILE;
		QSETF(G->self, fld::attack_state, 404142, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(enemy_range == RANGE_MID)
	if (G->enemy_range == G->VR_ATT_DAGGER_)
	{
		// if(self.attack_state != AS_STRAIGHT)
		if (!(E(G->self)->attack_state != G->TRUE_)) goto s404160;
		// self.attack_state = AS_STRAIGHT;
		QSETF(G->self, fld::attack_state, 404150, G->TRUE_);
		// orb_run1();
		qc::orb_run1();
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.attack_state != AS_SLIDING)
	if (E(G->self)->attack_state != G->VR_ATT_DAGGER_)
	{
		// self.attack_state = AS_SLIDING;
		QSETF(G->self, fld::attack_state, 404157, G->VR_ATT_DAGGER_);
		// orb_side1();
		qc::orb_side1();
	}
	// return FALSE;
s404160:
	return QRET(0.0f);
}

// vr_mg3_orb.qc:141
void OrbAttackFinished ()
{
	QCPP_ENTERF(8681, 4);
	// if(enemy_range >= RANGE_MID || !enemy_vis)
	if ((G->enemy_range >= G->VR_ATT_DAGGER_) || (!G->enemy_vis))
	{
		// self.attack_state = AS_STRAIGHT;
		QSETF(G->self, fld::attack_state, 404165, G->TRUE_);
		// self.think = orb_run1;
		QSETI(G->self, fld::think, 404167, G->orb_run1);
		// };
		QCPP_LEAVE(); return;
	}
	// self.attack_state = AS_SLIDING;
	QSETF(G->self, fld::attack_state, 404170, G->VR_ATT_DAGGER_);
	// self.think = orb_side1;
	QSETI(G->self, fld::think, 404172, G->orb_side1);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:155
void Orb_idlesound ()
{
	QCPP_ENTERF(8682, 3);
	float t0, t1;
	// if(self.waitmin < time)
	if (E(G->self)->waitmin < G->time)
	{
		// self.waitmin = time + 15 + random() * 10;
		t0 = G->time + 15.0f;
		t1 = qbi::random() * 10.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::waitmin, 404182, t0);
		// sound(self, CHAN_VOICE, "boss2/sight.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53662, "boss2/sight.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:163
void orb_stand1 ()
{
	QCPP_ENTERF(8683, 2);
	// void() orb_stand1 = [$hover1, orb_stand1] {ai_stand();};
	QCPP_STATE(0.0f, G->orb_stand1);
	QCPP_CALL(404192, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:164
void orb_walk1 ()
{
	QCPP_ENTERF(8684, 3);
	// void() orb_walk1 = [$hover1, orb_walk1] {ai_walk(8); Orb_idlesound();};
	QCPP_STATE(0.0f, G->orb_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(404196, 1, qct::ai_walk);
	QCPP_CALL(404197, 0, qct::Orb_idlesound);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:165
void orb_side1 ()
{
	QCPP_ENTERF(8685, 2);
	// void() orb_side1 = [$hover1, orb_side1] {ai_face(); ai_run(16); Orb_idlesound();};
	QCPP_STATE(0.0f, G->orb_side1);
	QCPP_CALL(404200, 0, qct::ai_face);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(404202, 1, qct::ai_run);
	QCPP_CALL(404203, 0, qct::Orb_idlesound);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:166
void orb_run1 ()
{
	QCPP_ENTERF(8686, 3);
	// void() orb_run1 = [$hover1, orb_run1] {ai_run(16); Orb_idlesound();};
	QCPP_STATE(0.0f, G->orb_run1);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(404207, 1, qct::ai_run);
	QCPP_CALL(404208, 0, qct::Orb_idlesound);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:169
void orb_fast1 ()
{
	QCPP_ENTERF(8687, 2);
	float t0;
	// void() orb_fast1 = [$hover1, orb_fast2] {self.ammo_nails = 1 + floor(random() * 3 + 0.5); ai_face();};
	QCPP_STATE(0.0f, G->orb_fast2);
	t0 = qbi::random() * 3.0f;
	t0 = 1.0f + qbi::floor(t0 + 0.5f);
	QSETF(G->self, fld::ammo_nails, 404216, t0);
	qc::ai_face();
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:170
void orb_fast2 ()
{
	QCPP_ENTERF(8688, 2);
	// void() orb_fast2 = [$blink1, orb_fast3] {};
	QCPP_STATE(1.0f, G->orb_fast3);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:171
void orb_fast3 ()
{
	QCPP_ENTERF(8689, 5);
	// void() orb_fast3 = [$blink2, orb_fast4] {self.nextthink = time + 0.3; ai_face();};
	QCPP_STATE(2.0f, G->orb_fast4);
	QSETF(G->self, fld::nextthink, 404224, G->time + 0.300000012f);
	qc::ai_face();
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:172
void orb_fast4 ()
{
	QCPP_ENTERF(8690, 4);
	float t0;
	// void() orb_fast4 = [$hover1, orb_fast5]
	QCPP_STATE(0.0f, G->orb_fast5);
	// if(VR_AimCone_Wait(orb_fast4, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->orb_fast4, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ai_face();
	qc::ai_face();
	// orb_blast();
	qc::orb_blast();
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 404238, G->time + 0.200000003f);
	// self.ammo_nails = self.ammo_nails - 1;
	QSETF(G->self, fld::ammo_nails, 404242, E(G->self)->ammo_nails - 1.0f);
	// if(self.ammo_nails > 0)
	if (E(G->self)->ammo_nails > 0.0f)
	{
		// self.think = orb_fast2;
		QSETI(G->self, fld::think, 404247, G->orb_fast2);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:183
void orb_fast5 ()
{
	QCPP_ENTERF(8691, 2);
	// void() orb_fast5 = [$blink2, orb_run1] {ai_face(); SUB_AttackFinished(2); OrbAttackFinished();};
	QCPP_STATE(2.0f, G->orb_run1);
	QCPP_CALL(404251, 0, qct::ai_face);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(404253, 1, qct::SUB_AttackFinished);
	QCPP_CALL(404254, 0, qct::OrbAttackFinished);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:186
void orb_pain1 ()
{
	QCPP_ENTERF(8692, 7);
	// void() orb_pain1 = [$blink2, orb_pain2] {self.ammo_shells = 3; self.nextthink = time + 0.2;};
	QCPP_STATE(2.0f, G->orb_pain2);
	QSETF(G->self, fld::ammo_shells, 404257, 3.0f);
	QSETF(G->self, fld::nextthink, 404260, G->time + 0.200000003f);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:187
void orb_pain2 ()
{
	QCPP_ENTERF(8693, 3);
	// void() orb_pain2 = [$blink2, orb_pain3]
	QCPP_STATE(2.0f, G->orb_pain3);
	// MG3_PainLightning('0 0 0');
	qc::MG3_PainLightning(glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = time + 0.3;
	QSETF(G->self, fld::nextthink, 404267, G->time + 0.300000012f);
	// self.ammo_shells = self.ammo_shells - 1;
	QSETF(G->self, fld::ammo_shells, 404271, E(G->self)->ammo_shells - 1.0f);
	// if(self.ammo_shells > 0)
	if (E(G->self)->ammo_shells > 0.0f)
	{
		// self.think = orb_pain2;
		QSETI(G->self, fld::think, 404276, G->orb_pain2);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:195
void orb_pain3 ()
{
	QCPP_ENTERF(8694, 2);
	// void() orb_pain3 = [$blink2, orb_pain4] {};
	QCPP_STATE(2.0f, G->orb_pain4);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:196
void orb_pain4 ()
{
	QCPP_ENTERF(8695, 2);
	// void() orb_pain4 = [$hover1, orb_run1] {};
	QCPP_STATE(0.0f, G->orb_run1);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:200
void orb_death1 ()
{
	QCPP_ENTERF(8696, 2);
	float t0;
	// void() orb_death1 = [$blink1, orb_death2]
	QCPP_STATE(1.0f, G->orb_death2);
	// self.velocity_x = -200 + 400 * random();
	t0 = 400.0f * qbi::random();
	QSETF(G->self, fld::velocity_x, 404287, -200.0f + t0);
	// self.velocity_y = -200 + 400 * random();
	t0 = 400.0f * qbi::random();
	QSETF(G->self, fld::velocity_y, 404292, -200.0f + t0);
	// self.velocity_z = 150 + 150 * random();
	t0 = 150.0f * qbi::random();
	QSETF(G->self, fld::velocity_z, 404297, 150.0f + t0);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 404303, t0);
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 404305, G->VR_ATT_DAGGER_);
	// setsize(self, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// sound(self, CHAN_VOICE, "owned/mg3/orb/orb_death.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(63067, "owned/mg3/orb/orb_death.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:210
void orb_death2 ()
{
	QCPP_ENTERF(8697, 2);
	// void() orb_death2 = [$blink2, orb_death3] {};
	QCPP_STATE(2.0f, G->orb_death3);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:211
void orb_death3 ()
{
	QCPP_ENTERF(8698, 4);
	// void() orb_death3 = [$blink2, orb_death4] {self.touch = orb_death_touch;};
	QCPP_STATE(2.0f, G->orb_death4);
	QSETI(G->self, fld::touch, 404321, G->orb_death_touch);
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:214
void orb_death4 ()
{
	QCPP_ENTERF(8699, 8);
	float t0, t1;
	// void() orb_death4 = [$blink2, orb_death4]
	QCPP_STATE(2.0f, G->orb_death4);
	// traceline(self.origin, self.origin - '0 0 2', TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 2.0f), G->TRUE_, G->self);
	// if((self.flags & FL_ONGROUND) || trace_fraction < 1 || vlen(self.velocity) < 1)
	t0 = (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	t1 = G->trace_fraction < 1.0f;
	if ((t0 || t1) || qbi::vlen(E(G->self)->velocity) < 1.0f)
	{
		// other = world;
		G->other = G->world;
		// orb_death_touch();
		qc::orb_death_touch();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 404347, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:227
void orb_death_touch ()
{
	QCPP_ENTERF(8700, 3);
	// if(other.solid == SOLID_TRIGGER)
	if (E(G->other)->solid == G->TRUE_)
	{
		// return; // trigger field, do nothing
		QCPP_LEAVE(); return;
	}
	// if((other.solid == SOLID_BBOX) && !(other.health))
	if (E(G->other)->solid == G->VR_ATT_DAGGER_ && !E(G->other)->health)
	{
		// return; // don't explode on projectiles
		QCPP_LEAVE(); return;
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteCoord(MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord(MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord(MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// WriteByte(MSG_BROADCAST, 244);
	qc::WriteByte(G->cVR_OffHand, 244.0f);
	// WriteByte(MSG_BROADCAST, 3);
	qc::WriteByte(G->cVR_OffHand, 3.0f);
	// mg3_orb_blowups = mg3_orb_blowups + 1; // (the tests' count)
	G->mg3_orb_blowups = G->mg3_orb_blowups + 1.0f;
	// T_RadiusDamage(self, self, 100, world);
	qc::T_RadiusDamage(G->self, G->self, 100.0f, G->world);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:248
void orb_die ()
{
	QCPP_ENTERF(8701, 1);
	// orb_death1();
	QCPP_CALL(404392, 0, qct::orb_death1);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:254
void Orb_Pain (int, float damage)
{
	QCPP_ENTERF(8702, 3);
	float t0;
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(random() * 200 > damage)
	t0 = qbi::random() * 200.0f;
	if (t0 > damage)
	{
		// return; // didn't flinch
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, "owned/mg3/orb/orb_pain.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(63068, "owned/mg3/orb/orb_pain.wav"), 1.0f, G->TRUE_);
	// self.pain_finished = time + 8;
	QSETF(G->self, fld::pain_finished, 404410, G->time + 8.0f);
	// orb_pain1();
	qc::orb_pain1();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:266
void Orb_Missile ()
{
	QCPP_ENTERF(8703, 1);
	// orb_fast1();
	QCPP_CALL(404414, 0, qct::orb_fast1);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:273
void orb_blast ()
{
	QCPP_ENTERF(8704, 2);
	float baseSpeed, orbs, t, t0;
	int mis;
	glm::vec3 spreadVec, target, org, vel, vec, newVec, v0;
	// if(!VR_AI_ShotReady(self.origin)) { return; }
	t0 = qc::VR_AI_ShotReady(E(G->self)->origin);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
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
	spreadVec = glm::vec3(0.100000001f, 0.100000001f, 0.00999999978f);
	// float orbs = 4 + floor(random() * 2 + 0.5);
	t0 = qbi::random() * 2.0f;
	orbs = 4.0f + qbi::floor(t0 + 0.5f);
	// vector target = VR_AI_Origin(self.enemy);
	target = qc::VR_AI_Origin(QI(QF(E(G->self)->enemy)));
	// makevectors(vectoangles(target - self.origin));
	QBUILTIN(qb::makevectors, QBUILTINV(qb::vectoangles, target - E(G->self)->origin));
	// vector org = self.origin + 15 * v_forward;
	org = E(G->self)->origin + (15.0f * G->v_forward);
	// float t = vlen(target - org) / baseSpeed;
	t = qbi::vlen(target - org) / baseSpeed;
	// vector vel = VR_AI_Vector(self.enemy.velocity);
	vel = qc::VR_AI_Vector(E(E(G->self)->enemy)->velocity);
	// vel_z = 0;
	vel.z = 0.0f;
	// vector vec = normalize(target + t / 4 * vel - org);
	vec = qbi::normalize((target + ((t / 4.0f) * vel)) - org);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord(MSG_BROADCAST, org_x);
	qc::WriteCoord(G->cVR_OffHand, org.x);
	// WriteCoord(MSG_BROADCAST, org_y);
	qc::WriteCoord(G->cVR_OffHand, org.y);
	// WriteCoord(MSG_BROADCAST, org_z);
	qc::WriteCoord(G->cVR_OffHand, org.z);
	// while(orbs > 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(orbs > 0.0f)) break;
		// vector newVec = normalize(vec + crandom() * spreadVec_x * v_right + crandom() * spreadVec_y * v_up);
		t0 = qc::crandom() * spreadVec.x;
		v0 = vec + (t0 * G->v_right);
		t0 = qc::crandom() * spreadVec.y;
		newVec = qbi::normalize(v0 + (t0 * G->v_up));
		// entity mis = launch_spike(org + newVec * 8, newVec);
		mis = qc::launch_spike(org + (newVec * 8.0f), newVec);
		// mis.classname = "orb_sphere";
		QSETI(mis, fld::classname, 404492, QSTR(63072, "orb_sphere"));
		// mis.owner = self;
		QSETI(mis, fld::owner, 404494, G->self);
		// setmodel(mis, "owned/mg3/progs/rogue/sphere.mdl");
		QBUILTIN(qb::setmodel, mis, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
		// setsize(mis, '0 0 0', '0 0 0');
		QBUILTIN(qb::setsize, mis, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
		// mis.velocity = newVec * (baseSpeed + crandom() * 100);
		t0 = qc::crandom() * 100.0f;
		v0 = newVec * (baseSpeed + t0);
		QSETV3(mis, fld::velocity_x, 404507, v0);
		// mis.velocity = VR_AimCone_Bend(mis.velocity, VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
		QSETV(OFS_RETURN, qc::VR_AimCone_Bend(E(mis)->velocity, G->TRUE_));
		QSETV3(mis, fld::velocity_x, 404512, QV(OFS_RETURN));
		// mis.avelocity = '300 300 300';
		QSETV3(mis, fld::avelocity, 404514, glm::vec3(300.0f, 300.0f, 300.0f));
		// mis.avelocity_x = mis.avelocity_x * crandom();
		t0 = E(mis)->avelocity.x;
		t0 = t0 * qc::crandom();
		QSETF(mis, fld::avelocity, 404519, t0);
		// mis.avelocity_y = mis.avelocity_y * crandom();
		t0 = E(mis)->avelocity.y;
		t0 = t0 * qc::crandom();
		QSETF(mis, fld::avelocity_y, 404524, t0);
		// mis.avelocity_z = mis.avelocity_z * crandom();
		t0 = E(mis)->avelocity.z;
		t0 = t0 * qc::crandom();
		QSETF(mis, fld::avelocity_z, 404529, t0);
		// if(orbs % 2 == 0)
		t0 = qc::mod(orbs, 2.0f) == 0.0f;
		if (QI(t0))
		{
			// mis.frags = 1; // (every other one sparks on a wall)
			QSETF(mis, fld::frags, 404536, 1.0f);
		}
		// mis.touch = T_OrbTouch;
		QSETI(mis, fld::touch, 404538, G->T_OrbTouch);
		// mg3_orb_spheres = mg3_orb_spheres + 1;
		G->mg3_orb_spheres = G->mg3_orb_spheres + 1.0f;
		// orbs = orbs - 1;
		orbs = orbs - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:323
void T_OrbTouch ()
{
	QCPP_ENTERF(8705, 3);
	int t1 = I(86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.classname == "monster_orb" || other.classname == "monster_lava_man" ||
	t0 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53627, "monster_orb")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53859, "monster_lava_man")));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// other.classname == "monster_super_shambler")
		t1 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53773, "monster_super_shambler")));
	}
	if (QF(t0) || QF(t1))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.classname == self.classname)
	if (QCPP_SEQ(E(G->other)->classname, E(G->self)->classname))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E(G->other)->solid == G->TRUE_)
	{
		// return; // trigger field, do nothing
		QCPP_LEAVE(); return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// spawn_touchblood(18);
		qc::spawn_touchblood(18.0f);
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_Damage(other, self, self.owner, 18);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), 18.0f);
		// else if(self.frags)
	}
	else if (E(G->self)->frags != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_KNIGHTSPIKE);
		qc::WriteByte(G->cVR_OffHand, G->FL_CLIENT_);
		// WriteCoord(MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord(MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord(MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_orb.qc:361
void monster_orb_precache ()
{
	QCPP_ENTERF(8706, 2);
	// precache_model("owned/mg3/progs/teleporter_eye_blink.mdl");
	I(OFS_PARM0) = QSTR(56461, "owned/mg3/progs/teleporter_eye_blink.mdl");
	QCPP_BUILTIN(404614, 1, 19); // precache_model
	// precache_model("owned/mg3/progs/rogue/sphere.mdl");
	I(OFS_PARM0) = QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl");
	QCPP_BUILTIN(404616, 1, 19); // precache_model
	// precache_sound("wizard/hit.wav"); // (the engine's)
	I(OFS_PARM0) = QSTR(55610, "wizard/hit.wav");
	QCPP_BUILTIN(404618, 1, 18); // precache_sound
	// precache_sound("wizard/wattack.wav");
	I(OFS_PARM0) = QSTR(53532, "wizard/wattack.wav");
	QCPP_BUILTIN(404620, 1, 18); // precache_sound
	// precache_sound("owned/mg3/orb/orb_death.wav");
	I(OFS_PARM0) = QSTR(63067, "owned/mg3/orb/orb_death.wav");
	QCPP_BUILTIN(404622, 1, 18); // precache_sound
	// precache_sound("owned/mg3/orb/orb_pain.wav");
	I(OFS_PARM0) = QSTR(63068, "owned/mg3/orb/orb_pain.wav");
	QCPP_BUILTIN(404624, 1, 18); // precache_sound
	// precache_sound("boss2/sight.wav");
	I(OFS_PARM0) = QSTR(53662, "boss2/sight.wav");
	QCPP_BUILTIN(404626, 1, 18); // precache_sound
	// precache_sound("misc/power.wav");
	I(OFS_PARM0) = QSTR(55499, "misc/power.wav");
	QCPP_BUILTIN(404628, 1, 18); // precache_sound
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_orb (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine's orb (needs the owned Dawn of the Machine data, else nothing spawns): a flying eye of 300 health that sees behind it too, bursts spheres at you (18 each) and throws lightning when hurt; killed, it is flung and blows up (100) where it lands.
*/
// vr_mg3_orb.qc:376
void monster_orb ()
{
	QCPP_ENTERF(8707, 1);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_Orb_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_Orb_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// monster_orb_precache();
	qc::monster_orb_precache();
	// self.health = 300;
	QSETF(G->self, fld::health, 404647, 300.0f);
	// self.th_stand = orb_stand1;
	QSETI(G->self, fld::th_stand, 404649, G->orb_stand1);
	// self.th_walk = orb_walk1;
	QSETI(G->self, fld::th_walk, 404651, G->orb_walk1);
	// self.th_run = orb_run1;
	QSETI(G->self, fld::th_run, 404653, G->orb_run1);
	// self.th_missile = Orb_Missile;
	QSETI(G->self, fld::th_missile, 404655, G->Orb_Missile);
	// self.th_pain = Orb_Pain;
	QSETI(G->self, fld::th_pain, 404657, G->Orb_Pain);
	// self.th_die = orb_die;
	QSETI(G->self, fld::th_die, 404659, G->orb_die);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 404662, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 404664, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "owned/mg3/progs/teleporter_eye_blink.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56461, "owned/mg3/progs/teleporter_eye_blink.mdl"));
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX); // (upstream: MONSTER_SIZE_LARGE)
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// flymonster_start();
	qc::flymonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_Orb_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_Orb_Available ();
}
void MG3_PainLightning ()
{
	float *const qg = qcvm->globals;
	qc::MG3_PainLightning (QV(OFS_PARM0));
	QCPP_DONEG();
}
void OrbCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::OrbCheckAttack ();
}
void OrbAttackFinished ()
{
	float *const qg = qcvm->globals;
	qc::OrbAttackFinished ();
	QCPP_DONEG();
}
void Orb_idlesound ()
{
	float *const qg = qcvm->globals;
	qc::Orb_idlesound ();
	QCPP_DONEG();
}
void orb_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::orb_stand1 ();
	QCPP_DONEG();
}
void orb_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::orb_walk1 ();
	QCPP_DONEG();
}
void orb_side1 ()
{
	float *const qg = qcvm->globals;
	qc::orb_side1 ();
	QCPP_DONEG();
}
void orb_run1 ()
{
	float *const qg = qcvm->globals;
	qc::orb_run1 ();
	QCPP_DONEG();
}
void orb_fast1 ()
{
	float *const qg = qcvm->globals;
	qc::orb_fast1 ();
	QCPP_DONEG();
}
void orb_fast2 ()
{
	float *const qg = qcvm->globals;
	qc::orb_fast2 ();
	QCPP_DONEG();
}
void orb_fast3 ()
{
	float *const qg = qcvm->globals;
	qc::orb_fast3 ();
	QCPP_DONEG();
}
void orb_fast4 ()
{
	float *const qg = qcvm->globals;
	qc::orb_fast4 ();
	QCPP_DONEG();
}
void orb_fast5 ()
{
	float *const qg = qcvm->globals;
	qc::orb_fast5 ();
	QCPP_DONEG();
}
void orb_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::orb_pain1 ();
	QCPP_DONEG();
}
void orb_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::orb_pain2 ();
	QCPP_DONEG();
}
void orb_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::orb_pain3 ();
	QCPP_DONEG();
}
void orb_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::orb_pain4 ();
	QCPP_DONEG();
}
void orb_death1 ()
{
	float *const qg = qcvm->globals;
	qc::orb_death1 ();
	QCPP_DONEG();
}
void orb_death2 ()
{
	float *const qg = qcvm->globals;
	qc::orb_death2 ();
	QCPP_DONEG();
}
void orb_death3 ()
{
	float *const qg = qcvm->globals;
	qc::orb_death3 ();
	QCPP_DONEG();
}
void orb_death4 ()
{
	float *const qg = qcvm->globals;
	qc::orb_death4 ();
	QCPP_DONEG();
}
void orb_death_touch ()
{
	float *const qg = qcvm->globals;
	qc::orb_death_touch ();
	QCPP_DONEG();
}
void orb_die ()
{
	float *const qg = qcvm->globals;
	qc::orb_die ();
	QCPP_DONEG();
}
void Orb_Pain ()
{
	float *const qg = qcvm->globals;
	qc::Orb_Pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void Orb_Missile ()
{
	float *const qg = qcvm->globals;
	qc::Orb_Missile ();
	QCPP_DONEG();
}
void orb_blast ()
{
	float *const qg = qcvm->globals;
	qc::orb_blast ();
	QCPP_DONEG();
}
void T_OrbTouch ()
{
	float *const qg = qcvm->globals;
	qc::T_OrbTouch ();
	QCPP_DONEG();
}
void monster_orb_precache ()
{
	float *const qg = qcvm->globals;
	qc::monster_orb_precache ();
	QCPP_DONEG();
}
void monster_orb ()
{
	float *const qg = qcvm->globals;
	qc::monster_orb ();
	QCPP_DONEG();
}
} // namespace qct
