// hip_mon_scrge.cpp -- the game code of QuakeC's hip_mon_scrge.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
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
constexpr int attack_finished = 475;
constexpr int angles = 19;
constexpr int solid = 9;
constexpr int takedamage = 59;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int lastvictim = 2748;
constexpr int think = 44;
constexpr int touch = 42;
constexpr int nextthink = 46;
constexpr int state = 529;
constexpr int spawnmulti = 2762;
constexpr int spawnsilent = 2761;
constexpr int effects = 32;
constexpr int pain_finished = 476;
constexpr int duration = 2769;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int th_melee = 466;
constexpr int th_missile = 465;
constexpr int yaw_speed = 86;
} // namespace fld
namespace qb
{
constexpr int traceline = 15;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int walkmove = 29;
constexpr int remove = 14;
constexpr int precache_model2 = 51;
constexpr int precache_sound = 18;
constexpr int precache_sound2 = 52;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// hip_mon_scrge.qc:38
float ScourgeCheckAttack ()
{
	QCPP_ENTERF(6953, 6);
	float t3 = F(86279); // (read before written on a path: the VM's slot)
	float chance, ternary, t0;
	int targ;
	glm::vec3 spot1, spot2;
	// entity targ = self.enemy;
	targ = E(G->self)->enemy;
	// vector spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// vector spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	spot2 = QV(OFS_RETURN) + E(targ)->view_ofs;
	// if(self.vr_ai_gate <= 0 && vlen(spot1 - spot2) <= 100)
	t0 = E(G->self)->vr_ai_gate <= 0.0f;
	if (QI(t0))
	{
		t3 = qbi::vlen(spot1 - spot2) <= 100.0f;
	}
	if (t0 && t3)
	{
		// if(CanDamage(self.enemy, self))
		t0 = qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self) != 0.0f;
		if (QI(t0))
		{
			// self.attack_state = AS_MELEE;
			QSETF(G->self, fld::attack_state, 373926, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return TRUE;
			return QRET(G->TRUE_);
		}
		// if(time < self.attack_finished)
	}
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
	// float chance = spot2_z - spot1_z;
	chance = spot2.z - spot1.z;
	// if(chance > 64)
	if (chance > 64.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(chance < -200)
	if (chance < -200.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(vlen(spot1 - spot2) > 1000)
	t0 = qbi::vlen(spot1 - spot2) > 1000.0f;
	if (QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(vlen(spot1 - spot2) < 150)
	t0 = qbi::vlen(spot1 - spot2) < 150.0f;
	if (QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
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
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return QRET(0.0f);
	}
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent != targ && !qc::VR_Lean_Clear(targ))
	{
		// return FALSE;    // don't have a clear shot
		return QRET(0.0f);
	}
	// self.attack_state = AS_MISSILE;
	QSETF(G->self, fld::attack_state, 373975, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::SUB_AttackFinished(2.0f + t0);
	// return TRUE;
	return QRET(G->TRUE_);
}

// hip_mon_scrge.qc:91
void SCOURGE_FireSpikes (float ox)
{
	QCPP_ENTERF(6954, 1);
	float t0;
	glm::vec3 src, vec, v0;
	// ai_face();
	qc::ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// vector src = self.origin - '0 0 19' + v_right*ox + v_forward*14;
	v0 = (E(G->self)->origin - glm::vec3(0.0f, 0.0f, 19.0f)) + (G->v_right * ox);
	src = v0 + (G->v_forward * 14.0f);
	// if(!VR_AI_ShotReady(src)) { return; }
	t0 = qc::VR_AI_ShotReady(src);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// vector vec = (VR_AI_Origin(self.enemy) + (200*v_forward)) - src;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	vec = (QV(OFS_RETURN) + (200.0f * G->v_forward)) - src;
	// vec = VR_AimCone_Bend(normalize(vec), VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	QSETV(OFS_PARM0, qbi::normalize(vec));
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(374005, 2, qct::VR_AimCone_Bend);
	vec = QV(OFS_RETURN);
	// sound(self, CHAN_WEAPON, "weapons/rocket1i.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56741, "weapons/rocket1i.wav"), 1.0f, G->TRUE_);
	// launch_spike(src, vec);
	qc::launch_spike(src, vec);
	// self.attack_finished = time + 0.2;
	QSETF(G->self, fld::attack_finished, 374017, G->time + 0.200000003f);
	// }
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:107
void Attack_With_Tail ()
{
	QCPP_ENTERF(6955, 1);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// VR_MeleeArc_Face(); // QVR: (melee arc: fight.qc)
	qc::VR_MeleeArc_Face();
	// vector delta = self.enemy.origin - self.origin;
	delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, TRUE))
	t0 = QI(qc::VR_MeleeBlow_Near(100.0f, G->cVR_OffHand, G->TRUE_));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		QCPP_LEAVE(); return;
	}
	// float ldmg = (random() + random() + random()) * 40;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ldmg = QF(t0) * 40.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ldmg);
	// sound(self, CHAN_WEAPON, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55603, "shambler/smack.wav"), 1.0f, G->TRUE_);
	// SpawnMeatSpray(self.origin + v_forward*16, crandom() * 50 * v_right);
	v0 = E(G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI(qc::crandom() * 50.0f);
	qc::SpawnMeatSpray(v0, QF(t0) * G->v_right);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:124
void scourge_think ()
{
	QCPP_ENTERF(6956, 2);
	float t0;
	int t1 = I(86279); // (read before written on a path: the VM's slot)
	int trig;
	// if(!self.state)
	if (!QI(E(G->self)->state))
	{
		// entity trig = spawn();
		trig = QBUILTINI(qb::spawn);
		// trig.angles = '0 0 0';
		QSETV3(trig, fld::angles, 374064, glm::vec3(0.0f, 0.0f, 0.0f));
		// trig.solid = SOLID_TRIGGER;
		QSETF(trig, fld::solid, 374066, G->TRUE_);
		// setsize(trig, '-64 -64 -24', '64 64 64');
		QBUILTIN(qb::setsize, trig, glm::vec3(-64.0f, -64.0f, -24.0f), glm::vec3(64.0f, 64.0f, 64.0f));
		// trig.takedamage = DAMAGE_NO;
		QSETF(trig, fld::takedamage, 374072, 0.0f);
		// trig.movetype = MOVETYPE_NONE;
		QSETF(trig, fld::movetype, 374074, 0.0f);
		// trig.modelindex = 0;
		QSETF(trig, fld::modelindex, 374076, 0.0f);
		// trig.model = "";
		QSETI(trig, fld::model, 374078, QSTR(53425, ""));
		// trig.lastvictim = self;
		QSETI(trig, fld::lastvictim, 374080, G->self);
		// trig.think = ScourgeTriggerThink;
		QSETI(trig, fld::think, 374082, G->ScourgeTriggerThink);
		// trig.touch = ScourgeTriggerTouch;
		QSETI(trig, fld::touch, 374084, G->ScourgeTriggerTouch);
		// trig.nextthink = time + 0.1 + random();
		t0 = G->time + 0.100000001f;
		t0 = t0 + qbi::random();
		t1 = QCPP_ADDRESS(trig, fld::nextthink, 374089);
		QCPP_STOREP(t1, QI(t0));
		// setorigin(trig, self.origin);
		QBUILTIN(qb::setorigin, trig, E(G->self)->origin);
		// self.lastvictim = trig;
		QSETI(G->self, fld::lastvictim, 374094, trig);
		// self.state = 1;
		QSETF(G->self, fld::state, 374096, 1.0f);
	}
	// if((self.spawnsilent == 0) && (self.spawnmulti == 1))
	t0 = E(G->self)->spawnsilent == 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->spawnmulti == 1.0f);
	}
	if (t0 && QF(t1))
	{
		// sound(self, CHAN_BODY, "misc/null.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(54326, "misc/null.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// else if((self.spawnsilent == 1) && (self.spawnmulti == 0))
	}
	else
	{
		t0 = E(G->self)->spawnsilent == 1.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->spawnmulti == 0.0f);
		}
		if (t0 && QF(t1))
		{
			// sound(self, CHAN_BODY, "scourge/walk.wav", 1, ATTN_IDLE);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(62230, "scourge/walk.wav"), 1.0f, G->VR_ATT_DAGGER_);
		}
		// self.spawnmulti = self.spawnsilent;
	}
	QSETF(G->self, fld::spawnmulti, 374126, E(G->self)->spawnsilent);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:157
void ai_right (float dist)
{
	QCPP_ENTERF(6957, 4);
	// walkmove((self.angles_y+90), dist);
	QBUILTIN(qb::walkmove, E(G->self)->angles.y + 90.0f, dist);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:162
void ai_left (float dist)
{
	QCPP_ENTERF(6958, 4);
	// walkmove((self.angles_y+270), dist);
	QBUILTIN(qb::walkmove, E(G->self)->angles.y + 270.0f, dist);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:168
void scourge_stand1 ()
{
	QCPP_ENTERF(6959, 4);
	// void()   scourge_stand1  =[ $stand1.asc, scourge_stand2  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(0.0f, G->scourge_stand2);
	QSETF(G->self, fld::spawnsilent, 374140, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:169
void scourge_stand2 ()
{
	QCPP_ENTERF(6960, 4);
	// void()   scourge_stand2  =[ $stand2.asc, scourge_stand3  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(1.0f, G->scourge_stand3);
	QSETF(G->self, fld::spawnsilent, 374146, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:170
void scourge_stand3 ()
{
	QCPP_ENTERF(6961, 4);
	// void()   scourge_stand3  =[ $stand3.asc, scourge_stand4  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(2.0f, G->scourge_stand4);
	QSETF(G->self, fld::spawnsilent, 374152, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:171
void scourge_stand4 ()
{
	QCPP_ENTERF(6962, 4);
	// void()   scourge_stand4  =[ $stand4.asc, scourge_stand5  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(3.0f, G->scourge_stand5);
	QSETF(G->self, fld::spawnsilent, 374158, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:172
void scourge_stand5 ()
{
	QCPP_ENTERF(6963, 4);
	// void()   scourge_stand5  =[ $stand5.asc, scourge_stand6  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(4.0f, G->scourge_stand6);
	QSETF(G->self, fld::spawnsilent, 374164, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:173
void scourge_stand6 ()
{
	QCPP_ENTERF(6964, 4);
	// void()   scourge_stand6  =[ $stand6.asc, scourge_stand7  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(5.0f, G->scourge_stand7);
	QSETF(G->self, fld::spawnsilent, 374170, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:174
void scourge_stand7 ()
{
	QCPP_ENTERF(6965, 4);
	// void()   scourge_stand7  =[ $stand7.asc, scourge_stand8  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(6.0f, G->scourge_stand8);
	QSETF(G->self, fld::spawnsilent, 374176, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:175
void scourge_stand8 ()
{
	QCPP_ENTERF(6966, 4);
	// void()   scourge_stand8  =[ $stand8.asc, scourge_stand9  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(7.0f, G->scourge_stand9);
	QSETF(G->self, fld::spawnsilent, 374182, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:176
void scourge_stand9 ()
{
	QCPP_ENTERF(6967, 4);
	// void()   scourge_stand9  =[ $stand9.asc, scourge_stand10  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(8.0f, G->scourge_stand10);
	QSETF(G->self, fld::spawnsilent, 374188, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:177
void scourge_stand10 ()
{
	QCPP_ENTERF(6968, 4);
	// void()   scourge_stand10  =[ $stand10.asc, scourge_stand11  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(9.0f, G->scourge_stand11);
	QSETF(G->self, fld::spawnsilent, 374194, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:178
void scourge_stand11 ()
{
	QCPP_ENTERF(6969, 4);
	// void()   scourge_stand11  =[ $stand11.asc, scourge_stand12  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(10.0f, G->scourge_stand12);
	QSETF(G->self, fld::spawnsilent, 374200, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:179
void scourge_stand12 ()
{
	QCPP_ENTERF(6970, 4);
	// void()   scourge_stand12  =[ $stand12.asc, scourge_stand1  ] {self.spawnsilent = 0;ai_stand();scourge_think();};
	QCPP_STATE(11.0f, G->scourge_stand1);
	QSETF(G->self, fld::spawnsilent, 374206, 0.0f);
	qc::ai_stand();
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:181
void scourge_walk1 ()
{
	QCPP_ENTERF(6971, 2);
	float t0;
	// void()   scourge_walk1   =[ $walk1.asc , scourge_walk2   ] {
	QCPP_STATE(12.0f, G->scourge_walk2);
	// if(random() < 0.1)
	t0 = qbi::random() < 0.100000001f;
	if (QI(t0))
	{
		// sound(self, CHAN_VOICE, "scourge/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55945, "scourge/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// self.spawnsilent = 1;
	QSETF(G->self, fld::spawnsilent, 374221, 1.0f);
	// scourge_think();
	qc::scourge_think();
	// ai_walk(8);};
	qc::ai_walk(8.0f);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:187
void scourge_walk2 ()
{
	QCPP_ENTERF(6972, 3);
	// void()   scourge_walk2   =[ $walk2.asc , scourge_walk3   ] {ai_walk(8);};
	QCPP_STATE(13.0f, G->scourge_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(374229, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:188
void scourge_walk3 ()
{
	QCPP_ENTERF(6973, 3);
	// void()   scourge_walk3   =[ $walk3.asc , scourge_walk4   ] {ai_walk(8);};
	QCPP_STATE(14.0f, G->scourge_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(374233, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:189
void scourge_walk4 ()
{
	QCPP_ENTERF(6974, 3);
	// void()   scourge_walk4   =[ $walk4.asc , scourge_walk5   ] {ai_walk(8);};
	QCPP_STATE(15.0f, G->scourge_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(374237, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:190
void scourge_walk5 ()
{
	QCPP_ENTERF(6975, 3);
	// void()   scourge_walk5   =[ $walk5.asc , scourge_walk6   ] {ai_walk(8);};
	QCPP_STATE(16.0f, G->scourge_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(374241, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:191
void scourge_walk6 ()
{
	QCPP_ENTERF(6976, 3);
	// void()   scourge_walk6   =[ $walk6.asc , scourge_walk1   ] {ai_walk(8);};
	QCPP_STATE(17.0f, G->scourge_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(374245, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:193
void scourge_run1 ()
{
	QCPP_ENTERF(6977, 2);
	float t0;
	// void()   scourge_run1 =[ $walk1.asc  , scourge_run2 ] {
	QCPP_STATE(12.0f, G->scourge_run2);
	// if(random() < 0.1)
	t0 = qbi::random() < 0.100000001f;
	if (QI(t0))
	{
		// sound(self, CHAN_VOICE, "scourge/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55945, "scourge/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// self.spawnsilent = 1;
	QSETF(G->self, fld::spawnsilent, 374257, 1.0f);
	// scourge_think();
	qc::scourge_think();
	// ai_run(18);};
	qc::ai_run(18.0f);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:199
void scourge_run2 ()
{
	QCPP_ENTERF(6978, 2);
	// void()   scourge_run2 =[ $walk2.asc  , scourge_run3 ] {scourge_think();ai_run(14);};
	QCPP_STATE(13.0f, G->scourge_run3);
	QCPP_CALL(374264, 0, qct::scourge_think);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374266, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:200
void scourge_run3 ()
{
	QCPP_ENTERF(6979, 3);
	// void()   scourge_run3 =[ $walk3.asc  , scourge_run4 ] {ai_run(14);};
	QCPP_STATE(14.0f, G->scourge_run4);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374270, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:201
void scourge_run4 ()
{
	QCPP_ENTERF(6980, 3);
	// void()   scourge_run4 =[ $walk4.asc  , scourge_run5 ] {ai_run(14);};
	QCPP_STATE(15.0f, G->scourge_run5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374274, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:202
void scourge_run5 ()
{
	QCPP_ENTERF(6981, 3);
	// void()   scourge_run5 =[ $walk5.asc  , scourge_run6 ] {ai_run(14);};
	QCPP_STATE(16.0f, G->scourge_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374278, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:203
void scourge_run6 ()
{
	QCPP_ENTERF(6982, 3);
	// void()   scourge_run6 =[ $walk6.asc  , scourge_run1 ] {ai_run(14);};
	QCPP_STATE(17.0f, G->scourge_run1);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374282, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:205
void scourge_strafeleft1 ()
{
	QCPP_ENTERF(6983, 4);
	// void()   scourge_strafeleft1   =[ $walk1.asc , scourge_strafeleft2   ] {self.spawnsilent = 1;scourge_think();ai_left(20);};
	QCPP_STATE(12.0f, G->scourge_strafeleft2);
	QSETF(G->self, fld::spawnsilent, 374285, 1.0f);
	qc::scourge_think();
	qc::ai_left(20.0f);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:206
void scourge_strafeleft2 ()
{
	QCPP_ENTERF(6984, 3);
	// void()   scourge_strafeleft2   =[ $walk2.asc , scourge_strafeleft3   ] {ai_left(20);};
	QCPP_STATE(13.0f, G->scourge_strafeleft3);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(374293, 1, qct::ai_left);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:207
void scourge_strafeleft3 ()
{
	QCPP_ENTERF(6985, 3);
	// void()   scourge_strafeleft3   =[ $walk3.asc , scourge_strafeleft4   ] {ai_left(20);};
	QCPP_STATE(14.0f, G->scourge_strafeleft4);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(374297, 1, qct::ai_left);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:208
void scourge_strafeleft4 ()
{
	QCPP_ENTERF(6986, 3);
	// void()   scourge_strafeleft4   =[ $walk4.asc , scourge_strafeleft5   ] {ai_left(14);};
	QCPP_STATE(15.0f, G->scourge_strafeleft5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374301, 1, qct::ai_left);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:209
void scourge_strafeleft5 ()
{
	QCPP_ENTERF(6987, 3);
	// void()   scourge_strafeleft5   =[ $walk5.asc , scourge_strafeleft6   ] {ai_left(14);};
	QCPP_STATE(16.0f, G->scourge_strafeleft6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374305, 1, qct::ai_left);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:210
void scourge_strafeleft6 ()
{
	QCPP_ENTERF(6988, 3);
	// void()   scourge_strafeleft6   =[ $walk6.asc , scourge_run1   ] {ai_left(14);};
	QCPP_STATE(17.0f, G->scourge_run1);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374309, 1, qct::ai_left);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:212
void scourge_straferight1 ()
{
	QCPP_ENTERF(6989, 4);
	// void()   scourge_straferight1   =[ $walk1.asc , scourge_straferight2   ] {self.spawnsilent = 1;scourge_think();ai_right(20);};
	QCPP_STATE(12.0f, G->scourge_straferight2);
	QSETF(G->self, fld::spawnsilent, 374312, 1.0f);
	qc::scourge_think();
	qc::ai_right(20.0f);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:213
void scourge_straferight2 ()
{
	QCPP_ENTERF(6990, 3);
	// void()   scourge_straferight2   =[ $walk2.asc , scourge_straferight3   ] {ai_right(20);};
	QCPP_STATE(13.0f, G->scourge_straferight3);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(374320, 1, qct::ai_right);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:214
void scourge_straferight3 ()
{
	QCPP_ENTERF(6991, 3);
	// void()   scourge_straferight3   =[ $walk3.asc , scourge_straferight4   ] {ai_right(20);};
	QCPP_STATE(14.0f, G->scourge_straferight4);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(374324, 1, qct::ai_right);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:215
void scourge_straferight4 ()
{
	QCPP_ENTERF(6992, 3);
	// void()   scourge_straferight4   =[ $walk4.asc , scourge_straferight5   ] {ai_right(14);};
	QCPP_STATE(15.0f, G->scourge_straferight5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374328, 1, qct::ai_right);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:216
void scourge_straferight5 ()
{
	QCPP_ENTERF(6993, 3);
	// void()   scourge_straferight5   =[ $walk5.asc , scourge_straferight6   ] {ai_right(14);};
	QCPP_STATE(16.0f, G->scourge_straferight6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374332, 1, qct::ai_right);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:217
void scourge_straferight6 ()
{
	QCPP_ENTERF(6994, 3);
	// void()   scourge_straferight6   =[ $walk6.asc , scourge_run1   ] {ai_right(14);};
	QCPP_STATE(17.0f, G->scourge_run1);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(374336, 1, qct::ai_right);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:219
void scourge_turn1 ()
{
	QCPP_ENTERF(6995, 4);
	// void()   scourge_turn1  =[ $walk1.asc, scourge_turn2  ] {self.spawnsilent = 1;scourge_think();ai_turn_in_place();};
	QCPP_STATE(12.0f, G->scourge_turn2);
	QSETF(G->self, fld::spawnsilent, 374339, 1.0f);
	qc::scourge_think();
	qc::ai_turn_in_place();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:220
void scourge_turn2 ()
{
	QCPP_ENTERF(6996, 2);
	// void()   scourge_turn2  =[ $walk2.asc, scourge_turn3  ] {ai_turn_in_place();};
	QCPP_STATE(13.0f, G->scourge_turn3);
	QCPP_CALL(374345, 0, qct::ai_turn_in_place);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:221
void scourge_turn3 ()
{
	QCPP_ENTERF(6997, 2);
	// void()   scourge_turn3  =[ $walk3.asc, scourge_turn4  ] {ai_turn_in_place();};
	QCPP_STATE(14.0f, G->scourge_turn4);
	QCPP_CALL(374348, 0, qct::ai_turn_in_place);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:222
void scourge_turn4 ()
{
	QCPP_ENTERF(6998, 2);
	// void()   scourge_turn4  =[ $walk4.asc, scourge_turn5  ] {ai_turn_in_place();};
	QCPP_STATE(15.0f, G->scourge_turn5);
	QCPP_CALL(374351, 0, qct::ai_turn_in_place);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:223
void scourge_turn5 ()
{
	QCPP_ENTERF(6999, 2);
	// void()   scourge_turn5  =[ $walk5.asc, scourge_turn6  ] {ai_turn_in_place();};
	QCPP_STATE(16.0f, G->scourge_turn6);
	QCPP_CALL(374354, 0, qct::ai_turn_in_place);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:224
void scourge_turn6 ()
{
	QCPP_ENTERF(7000, 2);
	// void()   scourge_turn6  =[ $walk6.asc, scourge_turn1  ] {ai_turn_in_place();};
	QCPP_STATE(17.0f, G->scourge_turn1);
	QCPP_CALL(374357, 0, qct::ai_turn_in_place);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:226
void scourge_atk1 ()
{
	QCPP_ENTERF(7001, 4);
	// void()   scourge_atk1 =[ $shoot1.asc,   scourge_atk2 ]
	QCPP_STATE(18.0f, G->scourge_atk2);
	// self.spawnsilent = 0;
	QSETF(G->self, fld::spawnsilent, 374360, 0.0f);
	// scourge_think();
	qc::scourge_think();
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 374365, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(40);
	qc::SCOURGE_FireSpikes(40.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:233
void scourge_atk2 ()
{
	QCPP_ENTERF(7002, 7);
	// void()   scourge_atk2 =[ $shoot2.asc,   scourge_atk3 ]
	QCPP_STATE(19.0f, G->scourge_atk3);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 374373, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-56);
	qc::SCOURGE_FireSpikes(-56.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:238
void scourge_atk3 ()
{
	QCPP_ENTERF(7003, 7);
	// void()   scourge_atk3 =[ $shoot1.asc,   scourge_atk4 ]
	QCPP_STATE(18.0f, G->scourge_atk4);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 374381, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-40);
	qc::SCOURGE_FireSpikes(-40.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:243
void scourge_atk4 ()
{
	QCPP_ENTERF(7004, 7);
	// void()   scourge_atk4 =[ $shoot2.asc,   scourge_atk5 ]
	QCPP_STATE(19.0f, G->scourge_atk5);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 374389, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(56);
	qc::SCOURGE_FireSpikes(56.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:248
void scourge_atk5 ()
{
	QCPP_ENTERF(7005, 7);
	// void()   scourge_atk5 =[ $shoot1.asc,   scourge_atk6 ]
	QCPP_STATE(18.0f, G->scourge_atk6);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 374397, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(40);
	qc::SCOURGE_FireSpikes(40.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:253
void scourge_atk6 ()
{
	QCPP_ENTERF(7006, 7);
	// void()   scourge_atk6 =[ $shoot2.asc,   scourge_atk7 ]
	QCPP_STATE(19.0f, G->scourge_atk7);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 374405, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-56);
	qc::SCOURGE_FireSpikes(-56.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:258
void scourge_atk7 ()
{
	QCPP_ENTERF(7007, 7);
	// void()   scourge_atk7 =[ $shoot1.asc,   scourge_atk8 ]
	QCPP_STATE(18.0f, G->scourge_atk8);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 374413, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(-40);
	qc::SCOURGE_FireSpikes(-40.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:263
void scourge_atk8 ()
{
	QCPP_ENTERF(7008, 7);
	// void()   scourge_atk8 =[ $shoot2.asc,   scourge_run1 ]
	QCPP_STATE(19.0f, G->scourge_run1);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 374421, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// SCOURGE_FireSpikes(56);
	qc::SCOURGE_FireSpikes(56.0f);
	// SUB_AttackFinished (4*random());
	qc::SUB_AttackFinished(4.0f * qbi::random());
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:270
void scourge_melee1 ()
{
	QCPP_ENTERF(7009, 4);
	// void()   scourge_melee1 =[ $sting1.asc,   scourge_melee2 ] {self.spawnsilent = 0;scourge_think();ai_charge(3);};
	QCPP_STATE(20.0f, G->scourge_melee2);
	QSETF(G->self, fld::spawnsilent, 374430, 0.0f);
	qc::scourge_think();
	qc::ai_charge(3.0f);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:271
void scourge_melee2 ()
{
	QCPP_ENTERF(7010, 3);
	// void()   scourge_melee2 =[ $sting2.asc,   scourge_melee3 ] {ai_charge(3);};
	QCPP_STATE(21.0f, G->scourge_melee3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(374438, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:272
void scourge_melee3 ()
{
	QCPP_ENTERF(7011, 3);
	// void()   scourge_melee3 =[ $sting3.asc,   scourge_melee4 ] {ai_charge(2);};
	QCPP_STATE(22.0f, G->scourge_melee4);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(374442, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:273
void scourge_melee4 ()
{
	QCPP_ENTERF(7012, 3);
	// void()   scourge_melee4 =[ $sting4.asc,   scourge_melee5 ] {ai_charge(2);};
	QCPP_STATE(23.0f, G->scourge_melee5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(374446, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:274
void scourge_melee5 ()
{
	QCPP_ENTERF(7013, 7);
	// void()   scourge_melee5 =[ $sting5.asc,   scourge_melee6 ]
	QCPP_STATE(24.0f, G->scourge_melee6);
	// sound(self, CHAN_WEAPON, "scourge/tailswng.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(62232, "scourge/tailswng.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(374454, 5, qct::sound);
	// ai_charge(3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(374456, 1, qct::ai_charge);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:279
void scourge_melee6 ()
{
	QCPP_ENTERF(7014, 3);
	// void()   scourge_melee6 =[ $sting6.asc,   scourge_melee7 ] {ai_charge(1);};
	QCPP_STATE(25.0f, G->scourge_melee7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(374460, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:280
void scourge_melee7 ()
{
	QCPP_ENTERF(7015, 2);
	// void()   scourge_melee7   =[ $sting7.asc,   scourge_melee8   ]
	QCPP_STATE(26.0f, G->scourge_melee8);
	// Attack_With_Tail();
	QCPP_CALL(374463, 0, qct::Attack_With_Tail);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:284
void scourge_melee8 ()
{
	QCPP_ENTERF(7016, 2);
	// void()   scourge_melee8   =[ $sting8.asc,   scourge_melee9   ] {ai_face();};
	QCPP_STATE(27.0f, G->scourge_melee9);
	QCPP_CALL(374466, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:285
void scourge_melee9 ()
{
	QCPP_ENTERF(7017, 2);
	// void()   scourge_melee9   =[ $sting9.asc,   scourge_melee10   ] {ai_face();};
	QCPP_STATE(28.0f, G->scourge_melee10);
	QCPP_CALL(374469, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:286
void scourge_melee10 ()
{
	QCPP_ENTERF(7018, 2);
	// void()   scourge_melee10   =[ $sting10.asc,   scourge_melee11   ] {ai_face();};
	QCPP_STATE(29.0f, G->scourge_melee11);
	QCPP_CALL(374472, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:287
void scourge_melee11 ()
{
	QCPP_ENTERF(7019, 2);
	// void()   scourge_melee11   =[ $sting11.asc,  scourge_run1 ] {ai_face();
	QCPP_STATE(30.0f, G->scourge_run1);
	QCPP_CALL(374475, 0, qct::ai_face);
	// SUB_CheckRefire (scourge_melee1);
	I(OFS_PARM0) = G->scourge_melee1;
	QCPP_CALL(374477, 1, qct::SUB_CheckRefire);
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:291
void scourge_pain1 ()
{
	QCPP_ENTERF(7020, 4);
	// void()   scourge_pain1  =[ $pain1.asc, scourge_pain2  ] {self.spawnsilent = 0;scourge_think();};
	QCPP_STATE(31.0f, G->scourge_pain2);
	QSETF(G->self, fld::spawnsilent, 374480, 0.0f);
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:292
void scourge_pain2 ()
{
	QCPP_ENTERF(7021, 2);
	// void()   scourge_pain2  =[ $pain2.asc, scourge_pain3  ] {};
	QCPP_STATE(32.0f, G->scourge_pain3);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:293
void scourge_pain3 ()
{
	QCPP_ENTERF(7022, 2);
	// void()   scourge_pain3  =[ $pain3.asc, scourge_pain4  ] {};
	QCPP_STATE(33.0f, G->scourge_pain4);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:294
void scourge_pain4 ()
{
	QCPP_ENTERF(7023, 2);
	// void()   scourge_pain4  =[ $pain4.asc, scourge_pain5  ] {};
	QCPP_STATE(34.0f, G->scourge_pain5);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:295
void scourge_pain5 ()
{
	QCPP_ENTERF(7024, 2);
	// void()   scourge_pain5  =[ $pain5.asc, scourge_run1 ] {};
	QCPP_STATE(35.0f, G->scourge_run1);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:298
void scourge_pain (int, float damage)
{
	QCPP_ENTERF(7025, 1);
	[[maybe_unused]] float r;
	float t0;
	// if(random()*50 > damage)
	t0 = qbi::random() * 50.0f;
	if (t0 > damage)
	{
		// return; // didn't flinch
		QCPP_LEAVE(); return;
	}
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float r = random();
	r = qbi::random();
	// sound(self, CHAN_VOICE, "scourge/pain.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62233, "scourge/pain.wav"), 1.0f, G->TRUE_);
	// self.pain_finished = time + 2.0;
	QSETF(G->self, fld::pain_finished, 374510, G->time + 2.0f);
	// scourge_pain1();
	qc::scourge_pain1();
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:315
void ScourgeDrop ()
{
	QCPP_ENTERF(7026, 1);
	int entPlayer, t0;
	// entity entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop();
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 374516, 0.0f);
	// if(entPlayer != world && ShouldDropEnemyWpn(0.45))
	t0 = QI(entPlayer != G->world);
	if (t0)
	{
		F(OFS_RETURN) = qc::ShouldDropEnemyWpn(0.449999988f);
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_NAILGUN, 0.4))
		t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 7.0f, 0.400000006f));
		if (!t0)
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_NAILGUN, 0.5))
			t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 6.0f, 0.5f));
			if (!t0)
			{
			}
			// }
		}
	}
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:328
void scourge_die1 ()
{
	QCPP_ENTERF(7027, 4);
	// void()   scourge_die1 =[ $death1.asc, scourge_die2 ] {self.spawnsilent = 0;scourge_think();};
	QCPP_STATE(36.0f, G->scourge_die2);
	QSETF(G->self, fld::spawnsilent, 374540, 0.0f);
	qc::scourge_think();
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:329
void scourge_die2 ()
{
	QCPP_ENTERF(7028, 2);
	// void()   scourge_die2 =[ $death2.asc, scourge_die3 ] {};
	QCPP_STATE(37.0f, G->scourge_die3);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:330
void scourge_die3 ()
{
	QCPP_ENTERF(7029, 2);
	// void()   scourge_die3 =[ $death3.asc, scourge_die4 ] {ScourgeDrop();};
	QCPP_STATE(38.0f, G->scourge_die4);
	QCPP_CALL(374547, 0, qct::ScourgeDrop);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:331
void scourge_die4 ()
{
	QCPP_ENTERF(7030, 2);
	// void()   scourge_die4 =[ $death4.asc, scourge_die5 ] {};
	QCPP_STATE(39.0f, G->scourge_die5);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:332
void scourge_die5 ()
{
	QCPP_ENTERF(7031, 2);
	// void()   scourge_die5 =[ $death5.asc, scourge_die5 ] {};
	QCPP_STATE(40.0f, G->scourge_die5);
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:335
void scourge_die ()
{
	QCPP_ENTERF(7032, 3);
	// if(self.lastvictim != world)
	if (E(G->self)->lastvictim != G->world)
	{
		// remove(self.lastvictim);
		QBUILTIN(qb::remove, QF(E(G->self)->lastvictim));
	}
	// self.spawnsilent = 0;
	QSETF(G->self, fld::spawnsilent, 374558, 0.0f);
	// scourge_think();
	qc::scourge_think();
	// if(self.health < -35)
	if (E(G->self)->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_scourg.mdl", self.health);
		qc::ThrowHead(QSTR(53719, "progs/h_scourg.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// ScourgeDrop();
		qc::ScourgeDrop();
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, "scourge/pain2.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62234, "scourge/pain2.wav"), 1.0f, G->TRUE_);
	// scourge_die1();
	qc::scourge_die1();
	// };
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:364
void scourge_melee ()
{
	QCPP_ENTERF(7033, 1);
	// scourge_melee1();
	QCPP_CALL(374592, 0, qct::scourge_melee1);
	// SUB_AttackFinished (2*random());
	QCPP_BUILTIN(374593, 0, 7); // random
	F(OFS_PARM0) = 2.0f * F(OFS_RETURN);
	QCPP_CALL(374595, 1, qct::SUB_AttackFinished);
	// }
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:370
void ScourgeTriggerThink ()
{
	QCPP_ENTERF(7034, 4);
	int targ;
	// if(self.lastvictim.health<=0)
	if (E(E(G->self)->lastvictim)->health <= 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// entity targ = self.lastvictim;
	targ = E(G->self)->lastvictim;
	// makevectors(targ.angles);
	QBUILTIN(qb::makevectors, E(targ)->angles);
	// setorigin(self, targ.origin + (v_forward*300));
	QBUILTIN(qb::setorigin, G->self, E(targ)->origin + (G->v_forward * 300.0f));
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 374614, G->time + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// hip_mon_scrge.qc:384
void ScourgeTriggerTouch ()
{
	QCPP_ENTERF(7035, 4);
	float t1;
	int targ, t0;
	glm::vec3 dir;
	// if(other.flags & (FL_MONSTER | FL_CLIENT))
	if ((float)((int)E(G->other)->flags & (int)40.0f) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.movetype != MOVETYPE_FLYMISSILE)
	if (E(G->other)->movetype != G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity targ = self.lastvictim;
	targ = E(G->self)->lastvictim;
	// if(targ.health <= 0)
	if (E(targ)->health <= 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// vector dir = targ.origin - other.origin;
	dir = E(targ)->origin - E(G->other)->origin;
	// dir = normalize(dir);
	dir = qbi::normalize(dir);
	// if((dir * normalize(other.velocity))<0.8)
	t1 = qdot(dir, qbi::normalize(E(G->other)->velocity));
	if (t1 < 0.800000012f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time > self.lastvictim.duration)
	if (G->time > E(E(G->self)->lastvictim)->duration)
	{
		// tempent = self;
		t0 = G->self;
		// self = targ;
		G->self = targ;
		// if(random()<0.5)
		t1 = qbi::random() < 0.5f;
		if (QI(t1))
		{
			// scourge_strafeleft1();
			qc::scourge_strafeleft1();
			// else
			// scourge_straferight1();
		}
		else
		{
			qc::scourge_straferight1();
			// self = tempent;
		}
		G->self = t0;
		// self.lastvictim.duration = time + 1.25;
		QSETF(E(G->self)->lastvictim, fld::duration, 374660, G->time + 1.25f);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_scourge (1 0 0) (-16 -16 -24) (16 16 40) Ambush

*/
// hip_mon_scrge.qc:425
void monster_scourge ()
{
	QCPP_ENTERF(7036, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/h_scourg.mdl", "progs/laser.mdl", "progs/s_light.mdl", "progs/scor.mdl") && VR_Has4("sound/misc/null.wav", "sound/scourg
	t0 = qc::VR_Has4(QSTR(53719, "progs/h_scourg.mdl"), QSTR(55587, "progs/laser.mdl"), QSTR(55594, "progs/s_light.mdl"), QSTR(56452, "progs/scor.mdl"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62123, "sound/misc/null.wav"), QSTR(62235, "sound/scourge/idle.wav"), QSTR(62236, "sound/scourge/pain.wav"), QSTR(62237, "sound/scourge/pain2.wav"));
	}
	t0 = (t0 && F(OFS_RETURN)) && qc::VR_Has4(QSTR(62238, "sound/scourge/sight.wav"), QSTR(62239, "sound/scourge/tailswng.wav"), QSTR(62240, "sound/scourge/walk.wav"), QSTR(62241, "sound/shambler/smack.wav"));
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62242, "sound/weapons/rocket1i.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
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
	// precache_model2("progs/scor.mdl");
	QBUILTIN(qb::precache_model2, QSTR(56452, "progs/scor.mdl"));
	// precache_model2("progs/h_scourg.mdl");
	QBUILTIN(qb::precache_model2, QSTR(53719, "progs/h_scourg.mdl"));
	// precache_model2("progs/laser.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55587, "progs/laser.mdl"));
	// precache_model2("progs/s_light.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55594, "progs/s_light.mdl"));
	// precache_model2("progs/spike.mdl");
	QBUILTIN(qb::precache_model2, QSTR(57017, "progs/spike.mdl"));
	// precache_sound("misc/null.wav");
	QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
	// precache_sound("scourge/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55945, "scourge/idle.wav"));
	// precache_sound("scourge/pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(62233, "scourge/pain.wav"));
	// precache_sound("scourge/pain2.wav");
	QBUILTIN(qb::precache_sound, QSTR(62234, "scourge/pain2.wav"));
	// precache_sound("scourge/sight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53657, "scourge/sight.wav"));
	// precache_sound("scourge/tailswng.wav");
	QBUILTIN(qb::precache_sound, QSTR(62232, "scourge/tailswng.wav"));
	// precache_sound("scourge/walk.wav");
	QBUILTIN(qb::precache_sound, QSTR(62230, "scourge/walk.wav"));
	// precache_sound2("shambler/smack.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55603, "shambler/smack.wav"));
	// precache_sound2("weapons/rocket1i.wav");
	QBUILTIN(qb::precache_sound2, QSTR(56741, "weapons/rocket1i.wav"));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 374730, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 374732, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/scor.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56452, "progs/scor.mdl"));
	// setsize(self, '-32 -32 -24', '32 32 24');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-32.0f, -32.0f, -24.0f), glm::vec3(32.0f, 32.0f, 24.0f));
	// self.health = 300;
	QSETF(G->self, fld::health, 374741, 300.0f);
	// self.th_stand = scourge_stand1;
	QSETI(G->self, fld::th_stand, 374743, G->scourge_stand1);
	// self.th_walk = scourge_walk1;
	QSETI(G->self, fld::th_walk, 374745, G->scourge_walk1);
	// self.th_run = scourge_run1;
	QSETI(G->self, fld::th_run, 374747, G->scourge_run1);
	// self.th_pain = scourge_pain;
	QSETI(G->self, fld::th_pain, 374749, G->scourge_pain);
	// self.th_die = scourge_die;
	QSETI(G->self, fld::th_die, 374751, G->scourge_die);
	// self.th_melee = scourge_melee;
	QSETI(G->self, fld::th_melee, 374753, G->scourge_melee);
	// self.th_missile = scourge_atk1;
	QSETI(G->self, fld::th_missile, 374755, G->scourge_atk1);
	// self.yaw_speed = 60;
	QSETF(G->self, fld::yaw_speed, 374757, 60.0f);
	// self.attack_state = AS_DODGING;
	QSETF(G->self, fld::attack_state, 374759, G->AID_LAVA_NAILS_);
	// self.state = 0;
	QSETF(G->self, fld::state, 374761, 0.0f);
	// self.duration = time;
	QSETF(G->self, fld::duration, 374763, G->time);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ScourgeCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ScourgeCheckAttack ();
}
void SCOURGE_FireSpikes ()
{
	float *const qg = qcvm->globals;
	qc::SCOURGE_FireSpikes (F(OFS_PARM0));
	QCPP_DONEG();
}
void Attack_With_Tail ()
{
	float *const qg = qcvm->globals;
	qc::Attack_With_Tail ();
	QCPP_DONEG();
}
void scourge_think ()
{
	float *const qg = qcvm->globals;
	qc::scourge_think ();
	QCPP_DONEG();
}
void ai_right ()
{
	float *const qg = qcvm->globals;
	qc::ai_right (F(OFS_PARM0));
	QCPP_DONEG();
}
void ai_left ()
{
	float *const qg = qcvm->globals;
	qc::ai_left (F(OFS_PARM0));
	QCPP_DONEG();
}
void scourge_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand1 ();
	QCPP_DONEG();
}
void scourge_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand2 ();
	QCPP_DONEG();
}
void scourge_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand3 ();
	QCPP_DONEG();
}
void scourge_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand4 ();
	QCPP_DONEG();
}
void scourge_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand5 ();
	QCPP_DONEG();
}
void scourge_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand6 ();
	QCPP_DONEG();
}
void scourge_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand7 ();
	QCPP_DONEG();
}
void scourge_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand8 ();
	QCPP_DONEG();
}
void scourge_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand9 ();
	QCPP_DONEG();
}
void scourge_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand10 ();
	QCPP_DONEG();
}
void scourge_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand11 ();
	QCPP_DONEG();
}
void scourge_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_stand12 ();
	QCPP_DONEG();
}
void scourge_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_walk1 ();
	QCPP_DONEG();
}
void scourge_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_walk2 ();
	QCPP_DONEG();
}
void scourge_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_walk3 ();
	QCPP_DONEG();
}
void scourge_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_walk4 ();
	QCPP_DONEG();
}
void scourge_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_walk5 ();
	QCPP_DONEG();
}
void scourge_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_walk6 ();
	QCPP_DONEG();
}
void scourge_run1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_run1 ();
	QCPP_DONEG();
}
void scourge_run2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_run2 ();
	QCPP_DONEG();
}
void scourge_run3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_run3 ();
	QCPP_DONEG();
}
void scourge_run4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_run4 ();
	QCPP_DONEG();
}
void scourge_run5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_run5 ();
	QCPP_DONEG();
}
void scourge_run6 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_run6 ();
	QCPP_DONEG();
}
void scourge_strafeleft1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_strafeleft1 ();
	QCPP_DONEG();
}
void scourge_strafeleft2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_strafeleft2 ();
	QCPP_DONEG();
}
void scourge_strafeleft3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_strafeleft3 ();
	QCPP_DONEG();
}
void scourge_strafeleft4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_strafeleft4 ();
	QCPP_DONEG();
}
void scourge_strafeleft5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_strafeleft5 ();
	QCPP_DONEG();
}
void scourge_strafeleft6 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_strafeleft6 ();
	QCPP_DONEG();
}
void scourge_straferight1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_straferight1 ();
	QCPP_DONEG();
}
void scourge_straferight2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_straferight2 ();
	QCPP_DONEG();
}
void scourge_straferight3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_straferight3 ();
	QCPP_DONEG();
}
void scourge_straferight4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_straferight4 ();
	QCPP_DONEG();
}
void scourge_straferight5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_straferight5 ();
	QCPP_DONEG();
}
void scourge_straferight6 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_straferight6 ();
	QCPP_DONEG();
}
void scourge_turn1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_turn1 ();
	QCPP_DONEG();
}
void scourge_turn2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_turn2 ();
	QCPP_DONEG();
}
void scourge_turn3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_turn3 ();
	QCPP_DONEG();
}
void scourge_turn4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_turn4 ();
	QCPP_DONEG();
}
void scourge_turn5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_turn5 ();
	QCPP_DONEG();
}
void scourge_turn6 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_turn6 ();
	QCPP_DONEG();
}
void scourge_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_atk1 ();
	QCPP_DONEG();
}
void scourge_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_atk2 ();
	QCPP_DONEG();
}
void scourge_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_atk3 ();
	QCPP_DONEG();
}
void scourge_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_atk4 ();
	QCPP_DONEG();
}
void scourge_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_atk5 ();
	QCPP_DONEG();
}
void scourge_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_atk6 ();
	QCPP_DONEG();
}
void scourge_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_atk7 ();
	QCPP_DONEG();
}
void scourge_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_atk8 ();
	QCPP_DONEG();
}
void scourge_melee1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee1 ();
	QCPP_DONEG();
}
void scourge_melee2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee2 ();
	QCPP_DONEG();
}
void scourge_melee3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee3 ();
	QCPP_DONEG();
}
void scourge_melee4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee4 ();
	QCPP_DONEG();
}
void scourge_melee5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee5 ();
	QCPP_DONEG();
}
void scourge_melee6 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee6 ();
	QCPP_DONEG();
}
void scourge_melee7 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee7 ();
	QCPP_DONEG();
}
void scourge_melee8 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee8 ();
	QCPP_DONEG();
}
void scourge_melee9 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee9 ();
	QCPP_DONEG();
}
void scourge_melee10 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee10 ();
	QCPP_DONEG();
}
void scourge_melee11 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee11 ();
	QCPP_DONEG();
}
void scourge_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_pain1 ();
	QCPP_DONEG();
}
void scourge_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_pain2 ();
	QCPP_DONEG();
}
void scourge_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_pain3 ();
	QCPP_DONEG();
}
void scourge_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_pain4 ();
	QCPP_DONEG();
}
void scourge_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_pain5 ();
	QCPP_DONEG();
}
void scourge_pain ()
{
	float *const qg = qcvm->globals;
	qc::scourge_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ScourgeDrop ()
{
	float *const qg = qcvm->globals;
	qc::ScourgeDrop ();
	QCPP_DONEG();
}
void scourge_die1 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_die1 ();
	QCPP_DONEG();
}
void scourge_die2 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_die2 ();
	QCPP_DONEG();
}
void scourge_die3 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_die3 ();
	QCPP_DONEG();
}
void scourge_die4 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_die4 ();
	QCPP_DONEG();
}
void scourge_die5 ()
{
	float *const qg = qcvm->globals;
	qc::scourge_die5 ();
	QCPP_DONEG();
}
void scourge_die ()
{
	float *const qg = qcvm->globals;
	qc::scourge_die ();
	QCPP_DONEG();
}
void scourge_melee ()
{
	float *const qg = qcvm->globals;
	qc::scourge_melee ();
	QCPP_DONEG();
}
void ScourgeTriggerThink ()
{
	float *const qg = qcvm->globals;
	qc::ScourgeTriggerThink ();
	QCPP_DONEG();
}
void ScourgeTriggerTouch ()
{
	float *const qg = qcvm->globals;
	qc::ScourgeTriggerTouch ();
	QCPP_DONEG();
}
void monster_scourge ()
{
	float *const qg = qcvm->globals;
	qc::monster_scourge ();
	QCPP_DONEG();
}
} // namespace qct
