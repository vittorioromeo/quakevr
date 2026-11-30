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
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int angles_y = 20;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int attack_state = 473;
constexpr int effects = 32;
constexpr int owner = 95;
constexpr int classname = 28;
constexpr int v_angle = 70;
constexpr int enemy = 75;
constexpr int vr_ai_target = 730;
constexpr int vr_ai_gate = 731;
constexpr int movedir = 96;
constexpr int waitmin = 537;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int cnt = 519;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int use = 43;
constexpr int movetype = 8;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int vectoyaw = 12;
constexpr int traceline = 15;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int spawn = 13;
constexpr int setorigin = 3;
} // namespace qb
} // namespace

namespace qc
{

// orig_mon_wizard.qc:48
void LaunchMissile (int missile, float mspeed, float accuracy)
{
	QCPP_ENTERF(6181, 2);
	float fly, t1;
	glm::vec3 vec, move, v0, v1;
	// if(!VR_AI_ShotReady(missile.origin)) { remove(missile); return; }
	t1 = qc::VR_AI_ShotReady(E(missile)->origin);
	if (!QI(t1))
	{
		QBUILTIN(qb::remove, missile);
		QCPP_LEAVE(); return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// vec = VR_AI_Origin(self.enemy) - missile.origin; // QVR: lying down (.vr_prone), his lying box's middle
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	vec = QV(OFS_RETURN) - E(missile)->origin;
	// if(!self.enemy.vr_prone) { vec = vec + self.enemy.mins + self.enemy.size * 0.7; }
	if (!QI(E(E(G->self)->enemy)->vr_prone))
	{
		v0 = vec + E(E(G->self)->enemy)->mins;
		vec = v0 + (E(E(G->self)->enemy)->size * 0.699999988f);
	}
	// fly = vlen(vec) / mspeed;
	fly = qbi::vlen(vec) / mspeed;
	// move = VR_AI_Vector(self.enemy.velocity);
	move = qc::VR_AI_Vector(E(E(G->self)->enemy)->velocity);
	// move_z = 0;
	move.z = 0.0f;
	// vec = vec + move * fly;
	vec = vec + (move * fly);
	// vec = normalize(vec);
	vec = qbi::normalize(vec);
	// vec = vec + accuracy*v_up*(random()- 0.5) + accuracy*v_right*(random()- 0.5);
	v0 = accuracy * G->v_up;
	t1 = qbi::random() - 0.5f;
	v0 = vec + (v0 * t1);
	v1 = accuracy * G->v_right;
	t1 = qbi::random() - 0.5f;
	vec = v0 + (v1 * t1);
	// missile.velocity = vec * mspeed;
	QSETV3(missile, fld::velocity, 364055, vec * mspeed);
	// missile.angles = '0 0 0';
	QSETV3(missile, fld::angles, 364057, glm::vec3(0.0f, 0.0f, 0.0f));
	// missile.angles_y = vectoyaw(missile.velocity);
	QBUILTIN(qb::vectoyaw, E(missile)->velocity);
	QSETF(missile, fld::angles_y, 364061, F(OFS_RETURN));
	// missile.nextthink = time + 5;
	QSETF(missile, fld::nextthink, 364064, G->time + 5.0f);
	// missile.think = SUB_Remove;
	QSETI(missile, fld::think, 364066, G->SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:88
float WizardCheckAttack ()
{
	QCPP_ENTERF(6182, 3);
	float chance, ternary, t0;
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
			QSETF(G->self, fld::attack_state, 364080, G->TRUE_);
			// wiz_run1();
			qc::wiz_run1();
		}
		// return FALSE;
		return QRET(0.0f);
	}
	// targ = self.enemy;
	targ = E(G->self)->enemy;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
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
			QSETF(G->self, fld::attack_state, 364113, G->TRUE_);
			// wiz_run1();
			qc::wiz_run1();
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
		// if(random () < chance)
	}
	t0 = qbi::random() < chance;
	if (QI(t0))
	{
		// self.attack_state = AS_MISSILE;
		QSETF(G->self, fld::attack_state, 364133, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(enemy_range == RANGE_MID)
	if (G->enemy_range == G->VR_ATT_DAGGER_)
	{
		// if(self.attack_state != AS_STRAIGHT)
		if (!(E(G->self)->attack_state != G->TRUE_)) goto s364151;
		// self.attack_state = AS_STRAIGHT;
		QSETF(G->self, fld::attack_state, 364141, G->TRUE_);
		// wiz_run1();
		qc::wiz_run1();
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.attack_state != AS_SLIDING)
	if (E(G->self)->attack_state != G->VR_ATT_DAGGER_)
	{
		// self.attack_state = AS_SLIDING;
		QSETF(G->self, fld::attack_state, 364148, G->VR_ATT_DAGGER_);
		// wiz_side1();
		qc::wiz_side1();
	}
	// return FALSE;
s364151:
	return QRET(0.0f);
}

// orig_mon_wizard.qc:167
void WizardAttackFinished ()
{
	QCPP_ENTERF(6183, 4);
	// if(enemy_range >= RANGE_MID || !enemy_vis)
	if ((G->enemy_range >= G->VR_ATT_DAGGER_) || (!G->enemy_vis))
	{
		// self.attack_state = AS_STRAIGHT;
		QSETF(G->self, fld::attack_state, 364156, G->TRUE_);
		// self.think = wiz_run1;
		QSETI(G->self, fld::think, 364158, G->wiz_run1);
		// };
		QCPP_LEAVE(); return;
	}
	// self.attack_state = AS_SLIDING;
	QSETF(G->self, fld::attack_state, 364161, G->VR_ATT_DAGGER_);
	// self.think = wiz_side1;
	QSETI(G->self, fld::think, 364163, G->wiz_side1);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:189
void Wiz_FastFire ()
{
	QCPP_ENTERF(6184, 3);
	float t0;
	int newmis;
	glm::vec3 vec, dst, v0;
	// if(VR_AimCone_Wait(Wiz_FastFire, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->Wiz_FastFire, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!VR_AI_ShotReady(self.origin)) { remove(self); return; }
	t0 = qc::VR_AI_ShotReady(E(G->self)->origin);
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if(self.owner.health > 0)
	if (E(E(G->self)->owner)->health > 0.0f)
	{
		// self.owner.effects = self.owner.effects | EF_MUZZLEFLASH;
		QSETF(E(G->self)->owner, fld::effects, 364187, (float)((int)E(E(G->self)->owner)->effects | (int)G->VR_ATT_DAGGER_));
		// makevectors(self.enemy.angles);
		QBUILTIN(qb::makevectors, E(E(G->self)->enemy)->angles);
		// dst = VR_AI_Origin(self.enemy) - 13*self.movedir;
		QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
		dst = QV(OFS_RETURN) - (13.0f * E(G->self)->movedir);
		// vec = VR_AimCone_Bend(normalize(dst - self.origin), VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
		QSETV(OFS_PARM0, qbi::normalize(dst - E(G->self)->origin));
		F(OFS_PARM1) = G->VR_ATT_DAGGER_;
		QCPP_CALL(364202, 2, qct::VR_AimCone_Bend);
		vec = QV(OFS_RETURN);
		// sound(self, CHAN_WEAPON, "wizard/wattack.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(53532, "wizard/wattack.wav"), 1.0f, G->TRUE_);
		// newmis = launch_spike (self.origin, vec);
		newmis = qc::launch_spike(E(G->self)->origin, vec);
		// newmis.velocity = vec*AD_MonsterSpeed(600, AD_PROJ_WIZARD); // AD support: AD's speed for the skill by the Projectile Rules (vr_ad_bridge.qc)
		v0 = vec * qc::AD_MonsterSpeed(600.0f, G->VR_ATT_DAGGER_);
		QSETV3(newmis, fld::velocity, 364218, v0);
		// newmis.owner = self.owner;
		QSETI(newmis, fld::owner, 364221, E(G->self)->owner);
		// newmis.classname = "wizspike";
		QSETI(newmis, fld::classname, 364223, QSTR(55223, "wizspike"));
		// setmodel(newmis, "progs/w_spike.mdl");
		QBUILTIN(qb::setmodel, newmis, QSTR(53531, "progs/w_spike.mdl"));
		// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
		QBUILTIN(qb::setsize, newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// MG3_WizardExtraSpikes(vec); // QVR: Dawn of the Machine's Bloody Nightmare (vr_mg3_bn.qc)
		qc::MG3_WizardExtraSpikes(vec);
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:219
void Wiz_StartFast ()
{
	QCPP_ENTERF(6185, 6);
	int missile;
	glm::vec3 v0;
	// sound(self, CHAN_WEAPON, "wizard/wattack.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(53532, "wizard/wattack.wav"), 1.0f, G->TRUE_);
	// self.v_angle = self.angles;
	QSETV3(G->self, fld::v_angle, 364244, E(G->self)->angles);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	QSETI(missile, fld::owner, 364250, G->self);
	// missile.nextthink = time + 0.6;
	QSETF(missile, fld::nextthink, 364253, G->time + 0.600000024f);
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin + '0 0 30' + v_forward*14 + v_right*14);
	v0 = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 30.0f)) + (G->v_forward * 14.0f);
	QBUILTIN(qb::setorigin, missile, v0 + (G->v_right * 14.0f));
	// missile.enemy = self.enemy;
	QSETI(missile, fld::enemy, 364269, E(G->self)->enemy);
	// missile.vr_ai_target = self.enemy;
	QSETI(missile, fld::vr_ai_target, 364272, E(G->self)->enemy);
	// missile.vr_ai_gate = self.vr_ai_gate;
	QSETF(missile, fld::vr_ai_gate, 364275, E(G->self)->vr_ai_gate);
	// missile.nextthink = time + 0.8;
	QSETF(missile, fld::nextthink, 364278, G->time + 0.800000012f);
	// missile.think = Wiz_FastFire;
	QSETI(missile, fld::think, 364280, G->Wiz_FastFire);
	// missile.movedir = v_right;
	QSETV3(missile, fld::movedir, 364282, G->v_right);
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	QSETI(missile, fld::owner, 364286, G->self);
	// missile.nextthink = time + 1;
	QSETF(missile, fld::nextthink, 364289, G->time + 1.0f);
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin + '0 0 30' + v_forward*14 + v_right* -14);
	v0 = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 30.0f)) + (G->v_forward * 14.0f);
	QBUILTIN(qb::setorigin, missile, v0 + (G->v_right * -14.0f));
	// missile.enemy = self.enemy;
	QSETI(missile, fld::enemy, 364305, E(G->self)->enemy);
	// missile.vr_ai_target = self.enemy;
	QSETI(missile, fld::vr_ai_target, 364308, E(G->self)->enemy);
	// missile.vr_ai_gate = self.vr_ai_gate;
	QSETF(missile, fld::vr_ai_gate, 364311, E(G->self)->vr_ai_gate);
	// missile.nextthink = time + 0.3;
	QSETF(missile, fld::nextthink, 364314, G->time + 0.300000012f);
	// missile.think = Wiz_FastFire;
	QSETI(missile, fld::think, 364316, G->Wiz_FastFire);
	// missile.movedir = VEC_ORIGIN - v_right;
	QSETV3(missile, fld::movedir, 364319, G->VEC_ORIGIN_ - G->v_right);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:254
void Wiz_idlesound ()
{
	QCPP_ENTERF(6186, 1);
	float wr;
	// wr = random() * 5;
	wr = qbi::random() * 5.0f;
	// if(self.waitmin < time)
	if (E(G->self)->waitmin < G->time)
	{
		// self.waitmin = time + 2;
		QSETF(G->self, fld::waitmin, 364328, G->time + 2.0f);
		// if(wr > 4.5)
		if (wr > 4.5f)
		{
			// sound(self, CHAN_VOICE, "wizard/widle1.wav", 1,  ATTN_IDLE);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55612, "wizard/widle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
		}
		// if(wr < 1.5)
		if (wr < 1.5f)
		{
			// sound(self, CHAN_VOICE, "wizard/widle2.wav", 1, ATTN_IDLE);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55613, "wizard/widle2.wav"), 1.0f, G->VR_ATT_DAGGER_);
		}
		// return;
	}
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:269
void wiz_stand1 ()
{
	QCPP_ENTERF(6187, 2);
	// void()    wiz_stand1    =[    $hover1,        wiz_stand2    ] {ai_stand();};
	QCPP_STATE(0.0f, G->wiz_stand2);
	QCPP_CALL(364348, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:270
void wiz_stand2 ()
{
	QCPP_ENTERF(6188, 2);
	// void()    wiz_stand2    =[    $hover2,        wiz_stand3    ] {ai_stand();};
	QCPP_STATE(1.0f, G->wiz_stand3);
	QCPP_CALL(364351, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:271
void wiz_stand3 ()
{
	QCPP_ENTERF(6189, 2);
	// void()    wiz_stand3    =[    $hover3,        wiz_stand4    ] {ai_stand();};
	QCPP_STATE(2.0f, G->wiz_stand4);
	QCPP_CALL(364354, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:272
void wiz_stand4 ()
{
	QCPP_ENTERF(6190, 2);
	// void()    wiz_stand4    =[    $hover4,        wiz_stand5    ] {ai_stand();};
	QCPP_STATE(3.0f, G->wiz_stand5);
	QCPP_CALL(364357, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:273
void wiz_stand5 ()
{
	QCPP_ENTERF(6191, 2);
	// void()    wiz_stand5    =[    $hover5,        wiz_stand6    ] {ai_stand();};
	QCPP_STATE(4.0f, G->wiz_stand6);
	QCPP_CALL(364360, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:274
void wiz_stand6 ()
{
	QCPP_ENTERF(6192, 2);
	// void()    wiz_stand6    =[    $hover6,        wiz_stand7    ] {ai_stand();};
	QCPP_STATE(5.0f, G->wiz_stand7);
	QCPP_CALL(364363, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:275
void wiz_stand7 ()
{
	QCPP_ENTERF(6193, 2);
	// void()    wiz_stand7    =[    $hover7,        wiz_stand8    ] {ai_stand();};
	QCPP_STATE(6.0f, G->wiz_stand8);
	QCPP_CALL(364366, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:276
void wiz_stand8 ()
{
	QCPP_ENTERF(6194, 2);
	// void()    wiz_stand8    =[    $hover8,        wiz_stand1    ] {ai_stand();};
	QCPP_STATE(7.0f, G->wiz_stand1);
	QCPP_CALL(364369, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:278
void wiz_walk1 ()
{
	QCPP_ENTERF(6195, 3);
	// void()    wiz_walk1    =[    $hover1,        wiz_walk2    ] {ai_walk(8);
	QCPP_STATE(0.0f, G->wiz_walk2);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364373, 1, qct::ai_walk);
	// Wiz_idlesound();};
	QCPP_CALL(364374, 0, qct::Wiz_idlesound);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:280
void wiz_walk2 ()
{
	QCPP_ENTERF(6196, 3);
	// void()    wiz_walk2    =[    $hover2,        wiz_walk3    ] {ai_walk(8);};
	QCPP_STATE(1.0f, G->wiz_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364378, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:281
void wiz_walk3 ()
{
	QCPP_ENTERF(6197, 3);
	// void()    wiz_walk3    =[    $hover3,        wiz_walk4    ] {ai_walk(8);};
	QCPP_STATE(2.0f, G->wiz_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364382, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:282
void wiz_walk4 ()
{
	QCPP_ENTERF(6198, 3);
	// void()    wiz_walk4    =[    $hover4,        wiz_walk5    ] {ai_walk(8);};
	QCPP_STATE(3.0f, G->wiz_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364386, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:283
void wiz_walk5 ()
{
	QCPP_ENTERF(6199, 3);
	// void()    wiz_walk5    =[    $hover5,        wiz_walk6    ] {ai_walk(8);};
	QCPP_STATE(4.0f, G->wiz_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364390, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:284
void wiz_walk6 ()
{
	QCPP_ENTERF(6200, 3);
	// void()    wiz_walk6    =[    $hover6,        wiz_walk7    ] {ai_walk(8);};
	QCPP_STATE(5.0f, G->wiz_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364394, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:285
void wiz_walk7 ()
{
	QCPP_ENTERF(6201, 3);
	// void()    wiz_walk7    =[    $hover7,        wiz_walk8    ] {ai_walk(8);};
	QCPP_STATE(6.0f, G->wiz_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364398, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:286
void wiz_walk8 ()
{
	QCPP_ENTERF(6202, 3);
	// void()    wiz_walk8    =[    $hover8,        wiz_walk1    ] {ai_walk(8);};
	QCPP_STATE(7.0f, G->wiz_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364402, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:288
void wiz_side1 ()
{
	QCPP_ENTERF(6203, 3);
	// void()    wiz_side1    =[    $hover1,        wiz_side2    ] {ai_run(8);
	QCPP_STATE(0.0f, G->wiz_side2);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364406, 1, qct::ai_run);
	// Wiz_idlesound();};
	QCPP_CALL(364407, 0, qct::Wiz_idlesound);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:290
void wiz_side2 ()
{
	QCPP_ENTERF(6204, 3);
	// void()    wiz_side2    =[    $hover2,        wiz_side3    ] {ai_run(8);};
	QCPP_STATE(1.0f, G->wiz_side3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364411, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:291
void wiz_side3 ()
{
	QCPP_ENTERF(6205, 3);
	// void()    wiz_side3    =[    $hover3,        wiz_side4    ] {ai_run(8);};
	QCPP_STATE(2.0f, G->wiz_side4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364415, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:292
void wiz_side4 ()
{
	QCPP_ENTERF(6206, 3);
	// void()    wiz_side4    =[    $hover4,        wiz_side5    ] {ai_run(8);};
	QCPP_STATE(3.0f, G->wiz_side5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364419, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:293
void wiz_side5 ()
{
	QCPP_ENTERF(6207, 3);
	// void()    wiz_side5    =[    $hover5,        wiz_side6    ] {ai_run(8);};
	QCPP_STATE(4.0f, G->wiz_side6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364423, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:294
void wiz_side6 ()
{
	QCPP_ENTERF(6208, 3);
	// void()    wiz_side6    =[    $hover6,        wiz_side7    ] {ai_run(8);};
	QCPP_STATE(5.0f, G->wiz_side7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364427, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:295
void wiz_side7 ()
{
	QCPP_ENTERF(6209, 3);
	// void()    wiz_side7    =[    $hover7,        wiz_side8    ] {ai_run(8);};
	QCPP_STATE(6.0f, G->wiz_side8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364431, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:296
void wiz_side8 ()
{
	QCPP_ENTERF(6210, 3);
	// void()    wiz_side8    =[    $hover8,        wiz_side1    ] {ai_run(8);};
	QCPP_STATE(7.0f, G->wiz_side1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(364435, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:298
void wiz_run1 ()
{
	QCPP_ENTERF(6211, 3);
	// void()    wiz_run1    =[    $fly1,        wiz_run2    ] {ai_run(16);
	QCPP_STATE(15.0f, G->wiz_run2);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364439, 1, qct::ai_run);
	// Wiz_idlesound();
	QCPP_CALL(364440, 0, qct::Wiz_idlesound);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:301
void wiz_run2 ()
{
	QCPP_ENTERF(6212, 3);
	// void()    wiz_run2    =[    $fly2,        wiz_run3    ] {ai_run(16);};
	QCPP_STATE(16.0f, G->wiz_run3);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364444, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:302
void wiz_run3 ()
{
	QCPP_ENTERF(6213, 3);
	// void()    wiz_run3    =[    $fly3,        wiz_run4    ] {ai_run(16);};
	QCPP_STATE(17.0f, G->wiz_run4);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364448, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:303
void wiz_run4 ()
{
	QCPP_ENTERF(6214, 3);
	// void()    wiz_run4    =[    $fly4,        wiz_run5    ] {ai_run(16);};
	QCPP_STATE(18.0f, G->wiz_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364452, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:304
void wiz_run5 ()
{
	QCPP_ENTERF(6215, 3);
	// void()    wiz_run5    =[    $fly5,        wiz_run6    ] {ai_run(16);};
	QCPP_STATE(19.0f, G->wiz_run6);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364456, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:305
void wiz_run6 ()
{
	QCPP_ENTERF(6216, 3);
	// void()    wiz_run6    =[    $fly6,        wiz_run7    ] {ai_run(16);};
	QCPP_STATE(20.0f, G->wiz_run7);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364460, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:306
void wiz_run7 ()
{
	QCPP_ENTERF(6217, 3);
	// void()    wiz_run7    =[    $fly7,        wiz_run8    ] {ai_run(16);};
	QCPP_STATE(21.0f, G->wiz_run8);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364464, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:307
void wiz_run8 ()
{
	QCPP_ENTERF(6218, 3);
	// void()    wiz_run8    =[    $fly8,        wiz_run9    ] {ai_run(16);};
	QCPP_STATE(22.0f, G->wiz_run9);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364468, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:308
void wiz_run9 ()
{
	QCPP_ENTERF(6219, 3);
	// void()    wiz_run9    =[    $fly9,        wiz_run10    ] {ai_run(16);};
	QCPP_STATE(23.0f, G->wiz_run10);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364472, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:309
void wiz_run10 ()
{
	QCPP_ENTERF(6220, 3);
	// void()    wiz_run10    =[    $fly10,        wiz_run11    ] {ai_run(16);};
	QCPP_STATE(24.0f, G->wiz_run11);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364476, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:310
void wiz_run11 ()
{
	QCPP_ENTERF(6221, 3);
	// void()    wiz_run11    =[    $fly11,        wiz_run12    ] {ai_run(16);};
	QCPP_STATE(25.0f, G->wiz_run12);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364480, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:311
void wiz_run12 ()
{
	QCPP_ENTERF(6222, 3);
	// void()    wiz_run12    =[    $fly12,        wiz_run13    ] {ai_run(16);};
	QCPP_STATE(26.0f, G->wiz_run13);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364484, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:312
void wiz_run13 ()
{
	QCPP_ENTERF(6223, 3);
	// void()    wiz_run13    =[    $fly13,        wiz_run14    ] {ai_run(16);};
	QCPP_STATE(27.0f, G->wiz_run14);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364488, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:313
void wiz_run14 ()
{
	QCPP_ENTERF(6224, 3);
	// void()    wiz_run14    =[    $fly14,        wiz_run1    ] {ai_run(16);};
	QCPP_STATE(28.0f, G->wiz_run1);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(364492, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:315
void wiz_fast1 ()
{
	QCPP_ENTERF(6225, 2);
	// void()    wiz_fast1    =[    $magatt1,        wiz_fast2    ] {ai_face();Wiz_StartFast();};
	QCPP_STATE(29.0f, G->wiz_fast2);
	QCPP_CALL(364495, 0, qct::ai_face);
	QCPP_CALL(364496, 0, qct::Wiz_StartFast);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:316
void wiz_fast2 ()
{
	QCPP_ENTERF(6226, 2);
	// void()    wiz_fast2    =[    $magatt2,        wiz_fast3    ] {ai_face();};
	QCPP_STATE(30.0f, G->wiz_fast3);
	QCPP_CALL(364499, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:317
void wiz_fast3 ()
{
	QCPP_ENTERF(6227, 2);
	// void()    wiz_fast3    =[    $magatt3,        wiz_fast4    ] {ai_face();};
	QCPP_STATE(31.0f, G->wiz_fast4);
	QCPP_CALL(364502, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:318
void wiz_fast4 ()
{
	QCPP_ENTERF(6228, 2);
	// void()    wiz_fast4    =[    $magatt4,        wiz_fast5    ] {ai_face();};
	QCPP_STATE(32.0f, G->wiz_fast5);
	QCPP_CALL(364505, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:319
void wiz_fast5 ()
{
	QCPP_ENTERF(6229, 2);
	// void()    wiz_fast5    =[    $magatt5,        wiz_fast6    ] {ai_face();};
	QCPP_STATE(33.0f, G->wiz_fast6);
	QCPP_CALL(364508, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:320
void wiz_fast6 ()
{
	QCPP_ENTERF(6230, 2);
	// void()    wiz_fast6    =[    $magatt6,        wiz_fast7    ] {ai_face();};
	QCPP_STATE(34.0f, G->wiz_fast7);
	QCPP_CALL(364511, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:321
void wiz_fast7 ()
{
	QCPP_ENTERF(6231, 2);
	// void()    wiz_fast7    =[    $magatt5,        wiz_fast8    ] {ai_face();};
	QCPP_STATE(33.0f, G->wiz_fast8);
	QCPP_CALL(364514, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:322
void wiz_fast8 ()
{
	QCPP_ENTERF(6232, 2);
	// void()    wiz_fast8    =[    $magatt4,        wiz_fast9    ] {ai_face();};
	QCPP_STATE(32.0f, G->wiz_fast9);
	QCPP_CALL(364517, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:323
void wiz_fast9 ()
{
	QCPP_ENTERF(6233, 2);
	// void()    wiz_fast9    =[    $magatt3,        wiz_fast10    ] {ai_face();};
	QCPP_STATE(31.0f, G->wiz_fast10);
	QCPP_CALL(364520, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:324
void wiz_fast10 ()
{
	QCPP_ENTERF(6234, 2);
	// void()    wiz_fast10    =[    $magatt2,        wiz_run1    ] {ai_face();SUB_AttackFinished(2);WizardAttackFinished();};
	QCPP_STATE(30.0f, G->wiz_run1);
	QCPP_CALL(364523, 0, qct::ai_face);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(364525, 1, qct::SUB_AttackFinished);
	QCPP_CALL(364526, 0, qct::WizardAttackFinished);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:326
void wiz_pain1 ()
{
	QCPP_ENTERF(6235, 2);
	// void()    wiz_pain1    =[    $pain1,        wiz_pain2    ] {};
	QCPP_STATE(42.0f, G->wiz_pain2);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:327
void wiz_pain2 ()
{
	QCPP_ENTERF(6236, 2);
	// void()    wiz_pain2    =[    $pain2,        wiz_pain3    ] {};
	QCPP_STATE(43.0f, G->wiz_pain3);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:328
void wiz_pain3 ()
{
	QCPP_ENTERF(6237, 2);
	// void()    wiz_pain3    =[    $pain3,        wiz_pain4    ] {};
	QCPP_STATE(44.0f, G->wiz_pain4);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:329
void wiz_pain4 ()
{
	QCPP_ENTERF(6238, 2);
	// void()    wiz_pain4    =[    $pain4,        wiz_run1    ] {};
	QCPP_STATE(45.0f, G->wiz_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:331
void wiz_death1 ()
{
	QCPP_ENTERF(6239, 2);
	float t0;
	// void()    wiz_death1    =[    $death1,        wiz_death2    ] {
	QCPP_STATE(46.0f, G->wiz_death2);
	// self.velocity_x = -200 + 400*random();
	t0 = 400.0f * qbi::random();
	QSETF(G->self, fld::velocity, 364540, -200.0f + t0);
	// self.velocity_y = -200 + 400*random();
	t0 = 400.0f * qbi::random();
	QSETF(G->self, fld::velocity_y, 364545, -200.0f + t0);
	// self.velocity_z = 100 + 100*random();
	t0 = 100.0f * qbi::random();
	QSETF(G->self, fld::velocity_z, 364550, 100.0f + t0);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 364556, t0);
	// sound(self, CHAN_VOICE, "wizard/wdeath.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55611, "wizard/wdeath.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:339
void wiz_death2 ()
{
	QCPP_ENTERF(6240, 2);
	// void()    wiz_death2    =[    $death2,        wiz_death3    ] {};
	QCPP_STATE(47.0f, G->wiz_death3);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:340
void wiz_death3 ()
{
	QCPP_ENTERF(6241, 4);
	// void()    wiz_death3    =[    $death3,        wiz_death4    ]{self.solid = SOLID_NOT;};
	QCPP_STATE(48.0f, G->wiz_death4);
	QSETF(G->self, fld::solid, 364568, 0.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:341
void wiz_death4 ()
{
	QCPP_ENTERF(6242, 2);
	// void()    wiz_death4    =[    $death4,        wiz_death5    ] {};
	QCPP_STATE(49.0f, G->wiz_death5);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:342
void wiz_death5 ()
{
	QCPP_ENTERF(6243, 2);
	// void()    wiz_death5    =[    $death5,        wiz_death6    ] {};
	QCPP_STATE(50.0f, G->wiz_death6);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:343
void wiz_death6 ()
{
	QCPP_ENTERF(6244, 2);
	// void()    wiz_death6    =[    $death6,        wiz_death7    ] {};
	QCPP_STATE(51.0f, G->wiz_death7);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:344
void wiz_death7 ()
{
	QCPP_ENTERF(6245, 2);
	// void()    wiz_death7    =[    $death7,        wiz_death8    ] {};
	QCPP_STATE(52.0f, G->wiz_death8);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:345
void wiz_death8 ()
{
	QCPP_ENTERF(6246, 4);
	// void()    wiz_death8    =[    $death8,        wiz_death8    ] {SUB_DoLaterSelf(monster_check_remove_corpse, 5);};
	QCPP_STATE(53.0f, G->wiz_death8);
	I(OFS_PARM0) = G->monster_check_remove_corpse;
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(364582, 2, qct::SUB_DoLaterSelf);
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:348
void wiz_die ()
{
	QCPP_ENTERF(6247, 3);
	// if(self.health < -40)
	if (E(G->self)->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_wizard.mdl", self.health);
		qc::ThrowHead(QSTR(53717, "progs/h_wizard.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// return;
		QCPP_LEAVE(); return;
	}
	// wiz_death1();
	qc::wiz_death1();
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:365
void Wiz_Pain (int, float damage)
{
	QCPP_ENTERF(6248, 6);
	float t0;
	// sound(self, CHAN_VOICE, "wizard/wpain.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55614, "wizard/wpain.wav"), 1.0f, G->TRUE_);
	// if(random()*70 > damage)
	t0 = qbi::random() * 70.0f;
	if (t0 > damage)
	{
		// return;        // didn't flinch
		QCPP_LEAVE(); return;
	}
	// wiz_pain1();
	qc::wiz_pain1();
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:375
void Wiz_Missile ()
{
	QCPP_ENTERF(6249, 1);
	// wiz_fast1();
	QCPP_CALL(364621, 0, qct::wiz_fast1);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_wizard.qc:380
void monster_wizard_precache ()
{
	QCPP_ENTERF(6250, 2);
	// precache_model("progs/wizard.mdl");
	I(OFS_PARM0) = QSTR(55481, "progs/wizard.mdl");
	QCPP_BUILTIN(364624, 1, 19); // precache_model
	// precache_model("progs/h_wizard.mdl");
	I(OFS_PARM0) = QSTR(53717, "progs/h_wizard.mdl");
	QCPP_BUILTIN(364626, 1, 19); // precache_model
	// precache_model("progs/w_spike.mdl");
	I(OFS_PARM0) = QSTR(53531, "progs/w_spike.mdl");
	QCPP_BUILTIN(364628, 1, 19); // precache_model
	// precache_sound("wizard/hit.wav");        // used by c code
	I(OFS_PARM0) = QSTR(55610, "wizard/hit.wav");
	QCPP_BUILTIN(364630, 1, 18); // precache_sound
	// precache_sound("wizard/wattack.wav");
	I(OFS_PARM0) = QSTR(53532, "wizard/wattack.wav");
	QCPP_BUILTIN(364632, 1, 18); // precache_sound
	// precache_sound("wizard/wdeath.wav");
	I(OFS_PARM0) = QSTR(55611, "wizard/wdeath.wav");
	QCPP_BUILTIN(364634, 1, 18); // precache_sound
	// precache_sound("wizard/widle1.wav");
	I(OFS_PARM0) = QSTR(55612, "wizard/widle1.wav");
	QCPP_BUILTIN(364636, 1, 18); // precache_sound
	// precache_sound("wizard/widle2.wav");
	I(OFS_PARM0) = QSTR(55613, "wizard/widle2.wav");
	QCPP_BUILTIN(364638, 1, 18); // precache_sound
	// precache_sound("wizard/wpain.wav");
	I(OFS_PARM0) = QSTR(55614, "wizard/wpain.wav");
	QCPP_BUILTIN(364640, 1, 18); // precache_sound
	// precache_sound("wizard/wsight.wav");
	I(OFS_PARM0) = QSTR(53634, "wizard/wsight.wav");
	QCPP_BUILTIN(364642, 1, 18); // precache_sound
	// MG3_WizardPrecache();
	QCPP_CALL(364643, 0, qct::MG3_WizardPrecache);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED monster_wizard (1 0 0) (-16 -16 -24) (16 16 40) Ambush
*/
// orig_mon_wizard.qc:398
void monster_wizard ()
{
	QCPP_ENTERF(6251, 1);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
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
	// monster_wizard_precache();
	qc::monster_wizard_precache();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E(G->self)->cnt)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 364666, -1.0f);
	}
	// self.health = 80;
	QSETF(G->self, fld::health, 364668, 80.0f);
	// self.th_stand = wiz_stand1;
	QSETI(G->self, fld::th_stand, 364670, G->wiz_stand1);
	// self.th_walk = wiz_walk1;
	QSETI(G->self, fld::th_walk, 364672, G->wiz_walk1);
	// self.th_run = wiz_run1;
	QSETI(G->self, fld::th_run, 364674, G->wiz_run1);
	// self.th_missile = Wiz_Missile;
	QSETI(G->self, fld::th_missile, 364676, G->Wiz_Missile);
	// self.th_pain = Wiz_Pain;
	QSETI(G->self, fld::th_pain, 364678, G->Wiz_Pain);
	// self.th_die = wiz_die;
	QSETI(G->self, fld::th_die, 364680, G->wiz_die);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = scrag_start;
		QSETI(G->self, fld::use, 364690, G->scrag_start);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 364693, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 364695, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/wizard.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55481, "progs/wizard.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 42');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 42.0f));
	// flymonster_start();
	qc::flymonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void LaunchMissile ()
{
	float *const qg = qcvm->globals;
	qc::LaunchMissile (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void WizardCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::WizardCheckAttack ();
}
void WizardAttackFinished ()
{
	float *const qg = qcvm->globals;
	qc::WizardAttackFinished ();
	QCPP_DONEG();
}
void Wiz_FastFire ()
{
	float *const qg = qcvm->globals;
	qc::Wiz_FastFire ();
	QCPP_DONEG();
}
void Wiz_StartFast ()
{
	float *const qg = qcvm->globals;
	qc::Wiz_StartFast ();
	QCPP_DONEG();
}
void Wiz_idlesound ()
{
	float *const qg = qcvm->globals;
	qc::Wiz_idlesound ();
	QCPP_DONEG();
}
void wiz_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_stand1 ();
	QCPP_DONEG();
}
void wiz_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_stand2 ();
	QCPP_DONEG();
}
void wiz_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_stand3 ();
	QCPP_DONEG();
}
void wiz_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_stand4 ();
	QCPP_DONEG();
}
void wiz_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_stand5 ();
	QCPP_DONEG();
}
void wiz_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_stand6 ();
	QCPP_DONEG();
}
void wiz_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_stand7 ();
	QCPP_DONEG();
}
void wiz_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_stand8 ();
	QCPP_DONEG();
}
void wiz_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_walk1 ();
	QCPP_DONEG();
}
void wiz_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_walk2 ();
	QCPP_DONEG();
}
void wiz_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_walk3 ();
	QCPP_DONEG();
}
void wiz_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_walk4 ();
	QCPP_DONEG();
}
void wiz_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_walk5 ();
	QCPP_DONEG();
}
void wiz_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_walk6 ();
	QCPP_DONEG();
}
void wiz_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_walk7 ();
	QCPP_DONEG();
}
void wiz_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_walk8 ();
	QCPP_DONEG();
}
void wiz_side1 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_side1 ();
	QCPP_DONEG();
}
void wiz_side2 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_side2 ();
	QCPP_DONEG();
}
void wiz_side3 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_side3 ();
	QCPP_DONEG();
}
void wiz_side4 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_side4 ();
	QCPP_DONEG();
}
void wiz_side5 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_side5 ();
	QCPP_DONEG();
}
void wiz_side6 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_side6 ();
	QCPP_DONEG();
}
void wiz_side7 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_side7 ();
	QCPP_DONEG();
}
void wiz_side8 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_side8 ();
	QCPP_DONEG();
}
void wiz_run1 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run1 ();
	QCPP_DONEG();
}
void wiz_run2 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run2 ();
	QCPP_DONEG();
}
void wiz_run3 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run3 ();
	QCPP_DONEG();
}
void wiz_run4 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run4 ();
	QCPP_DONEG();
}
void wiz_run5 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run5 ();
	QCPP_DONEG();
}
void wiz_run6 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run6 ();
	QCPP_DONEG();
}
void wiz_run7 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run7 ();
	QCPP_DONEG();
}
void wiz_run8 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run8 ();
	QCPP_DONEG();
}
void wiz_run9 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run9 ();
	QCPP_DONEG();
}
void wiz_run10 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run10 ();
	QCPP_DONEG();
}
void wiz_run11 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run11 ();
	QCPP_DONEG();
}
void wiz_run12 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run12 ();
	QCPP_DONEG();
}
void wiz_run13 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run13 ();
	QCPP_DONEG();
}
void wiz_run14 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_run14 ();
	QCPP_DONEG();
}
void wiz_fast1 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast1 ();
	QCPP_DONEG();
}
void wiz_fast2 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast2 ();
	QCPP_DONEG();
}
void wiz_fast3 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast3 ();
	QCPP_DONEG();
}
void wiz_fast4 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast4 ();
	QCPP_DONEG();
}
void wiz_fast5 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast5 ();
	QCPP_DONEG();
}
void wiz_fast6 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast6 ();
	QCPP_DONEG();
}
void wiz_fast7 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast7 ();
	QCPP_DONEG();
}
void wiz_fast8 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast8 ();
	QCPP_DONEG();
}
void wiz_fast9 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast9 ();
	QCPP_DONEG();
}
void wiz_fast10 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_fast10 ();
	QCPP_DONEG();
}
void wiz_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_pain1 ();
	QCPP_DONEG();
}
void wiz_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_pain2 ();
	QCPP_DONEG();
}
void wiz_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_pain3 ();
	QCPP_DONEG();
}
void wiz_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_pain4 ();
	QCPP_DONEG();
}
void wiz_death1 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_death1 ();
	QCPP_DONEG();
}
void wiz_death2 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_death2 ();
	QCPP_DONEG();
}
void wiz_death3 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_death3 ();
	QCPP_DONEG();
}
void wiz_death4 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_death4 ();
	QCPP_DONEG();
}
void wiz_death5 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_death5 ();
	QCPP_DONEG();
}
void wiz_death6 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_death6 ();
	QCPP_DONEG();
}
void wiz_death7 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_death7 ();
	QCPP_DONEG();
}
void wiz_death8 ()
{
	float *const qg = qcvm->globals;
	qc::wiz_death8 ();
	QCPP_DONEG();
}
void wiz_die ()
{
	float *const qg = qcvm->globals;
	qc::wiz_die ();
	QCPP_DONEG();
}
void Wiz_Pain ()
{
	float *const qg = qcvm->globals;
	qc::Wiz_Pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void Wiz_Missile ()
{
	float *const qg = qcvm->globals;
	qc::Wiz_Missile ();
	QCPP_DONEG();
}
void monster_wizard_precache ()
{
	float *const qg = qcvm->globals;
	qc::monster_wizard_precache ();
	QCPP_DONEG();
}
void monster_wizard ()
{
	float *const qg = qcvm->globals;
	qc::monster_wizard ();
	QCPP_DONEG();
}
} // namespace qct
