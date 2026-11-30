// cu_w_axe.cpp -- the game code of QuakeC's copper/cu_w_axe.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_m_zombie.h"
#include "decls/copper_cu_player.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int weaponframe = 52;
constexpr int cu_touch_time = 4332;
constexpr int lip = 528;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int cu_attack_finished = 4290;
constexpr int cu_think1 = 4329;
constexpr int cu_show_hostile = 4307;
constexpr int cu_customflags = 4335;
constexpr int origin_z = 12;
constexpr int velocity = 16;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_w_axe.qc:16
void cu_W_AxeWhiffSound ()
{
	QCPP_ENTERF(22085, 6);
	// sound (self, cu_CHAN_OTHER, "weapons/ax1.wav", 1, cu_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	I(OFS_PARM2) = QSTR(54512, "weapons/ax1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(792917, 5, qct::sound);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_axe.qc:21
void cu_W_AxeHitSound ()
{
	QCPP_ENTERF(22086, 1);
	bool t0;
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		// sound (self, cu_CHAN_WEAPON, "weapons/axhit1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(75793, "weapons/axhit1.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_WEAPON, "weapons/axhit2.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(75794, "weapons/axhit2.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_axe.qc:30
void cu_W_AxeCycle (float cu_foff)
{
	QCPP_ENTERF(22087, 5);
	float t0, t1;
	// self.weaponframe = cu_min(57, self.weaponframe + cu_foff);
	F(OFS_RETURN) = qc::cu_min(57.0f, E(G->self)->weaponframe + cu_foff);
	QSETF(G->self, fld::weaponframe, 792941, F(OFS_RETURN));
	// if (self.cu_attack_finished <= time)
	if (E(G->self)->cu_attack_finished <= G->time)
	{
		// cu_W_SetIdleWeaponFrame();
		qc::cu_W_SetIdleWeaponFrame();
		// cu_player_run();
		qc::cu_player_run();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.cu_touch_time && self.cu_touch_time <= time)
	t0 = E(G->self)->cu_touch_time;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->cu_touch_time <= G->time;
	}
	if (t0 && t1)
	{
		// self.cu_touch_time = 0;
		QSETF(G->self, fld::cu_touch_time, 792956, 0.0f);
		// cu_W_FireAxe();
		qc::cu_W_FireAxe();
		// else if (self.lip <= time)
	}
	else if (E(G->self)->lip <= G->time)
	{
		// self.cu_think1(); // advance the player anim on the standard 10fps clock
		QCALLD(E(G->self)->cu_think1);
		// self.lip = time + 0.1;
		QSETF(G->self, fld::lip, 792966, G->time + 0.100000001f);
	}
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 792969, G->time + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_axe.qc:59
void cu_W_AxeThink ()
{
	QCPP_ENTERF(22088, 4);
	// void() cu_W_AxeThink = { self.think = cu_W_AxeThink; cu_W_AxeCycle(1);  }
	QSETI(G->self, fld::think, 792972, G->cu_W_AxeThink);
	qc::cu_W_AxeCycle(1.0f);
	QCPP_LEAVE(); return;
}

// copper/cu_w_axe.qc:60
void cu_W_AxeThinkReverse ()
{
	QCPP_ENTERF(22089, 4);
	// void() cu_W_AxeThinkReverse = {  self.think = cu_W_AxeThinkReverse; cu_W_AxeCycle(-1); }
	QSETI(G->self, fld::think, 792977, G->cu_W_AxeThinkReverse);
	qc::cu_W_AxeCycle(-1.0f);
	QCPP_LEAVE(); return;
}

// copper/cu_w_axe.qc:63
void cu_W_AxeSwing ()
{
	QCPP_ENTERF(22090, 1);
	float t0;
	// cu_W_AxeWhiffSound();
	qc::cu_W_AxeWhiffSound();
	// self.weaponframe = 10 * (floor(4.99 * random()));
	t0 = 10.0f * qbi::floor(4.98999977f * qbi::random());
	QSETF(G->self, fld::weaponframe, 792987, t0);
	// self.cu_touch_time = time + 0.1;
	QSETF(G->self, fld::cu_touch_time, 792990, G->time + 0.100000001f);
	// self.cu_attack_finished = time + 0.49;
	QSETF(G->self, fld::cu_attack_finished, 792993, G->time + 0.49000001f);
	// self.cu_think1 = cu_player_axe;
	QSETI(G->self, fld::cu_think1, 792995, G->cu_player_axe);
	// cu_W_AxeThink();
	qc::cu_W_AxeThink();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_axe.qc:79
void cu_W_FireAxe ()
{
	QCPP_ENTERF(22091, 3);
	float t1;
	int t2;
	glm::vec3 cu_source, cu_org, cu_toss;
	// if (self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// makevectors (self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// cu_source = self.origin + self.view_ofs;//'0 0 16';
	cu_source = E(G->self)->origin + E(G->self)->view_ofs;
	// cu_traceline2(cu_source, cu_source + v_forward * (64), self, 0);
	qc::cu_traceline2(cu_source, cu_source + (G->v_forward * 64.0f), G->self, 0.0f);
	// if (trace_ent == self)
	if (G->trace_ent == G->self)
	{
		// return; // some notrace shit happened
		QCPP_LEAVE(); return;
	}
	// if (trace_fraction == 1.0)
	if (G->trace_fraction == 1.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_show_hostile = time + 1; // wake monsters up
	QSETF(G->self, fld::cu_show_hostile, 793022, G->time + 1.0f);
	// cu_org = trace_endpos - v_forward*4;
	cu_org = G->trace_endpos - (G->v_forward * 4.0f);
	// if (trace_ent.takedamage)
	if (E(G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.cu_customflags = trace_ent.cu_customflags | cu_CFL_AXEHITME;
		t2 = QCPP_ADDRESS(G->trace_ent, fld::cu_customflags, 793031);
		QCPP_STOREP(t2, QI((float)((int)E(G->trace_ent)->cu_customflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)));
		// cu_SpawnBlood (cu_org, '0 0 0', 20);
		qc::cu_SpawnBlood(cu_org, glm::vec3(0.0f, 0.0f, 0.0f), 20.0f);
		// cu_T_Damage (trace_ent, self, self, 24, cu_DMGTYPE_MELEE);
		qc::cu_T_Damage(G->trace_ent, G->self, G->self, 24.0f, G->FL_CLIENT_);
		// if (trace_ent.flags & cu_FL_MONSTER)
		if ((float)((int)E(G->trace_ent)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (trace_ent.cu_type == "zombie")
			if (QCPP_SEQ(E(G->trace_ent)->cu_type, QSTR(55627, "zombie")))
			{
				// cu_zombie_knockdown(trace_ent);
				qc::cu_zombie_knockdown(G->trace_ent);
			}
			// cu_W_AxeHitSound();
			qc::cu_W_AxeHitSound();
			// else
			// sound (self, cu_CHAN_WEAPON, "zombie/z_hit.wav", 1, cu_ATTN_IDLE);
		}
		else
		{
			qc::sound(G->self, G->TRUE_, QSTR(55623, "zombie/z_hit.wav"), 1.0f, G->VR_ATT_DAGGER_);
			// if (cu_has_quad(self))
		}
		t1 = qc::cu_has_quad(G->self) != 0.0f;
		if (!QI(t1)) goto s793109;
		// if ((trace_ent.movetype == cu_MOVETYPE_STEP || trace_ent.movetype == cu_MOVETYPE_WALK) &&
		t1 = E(G->trace_ent)->movetype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		if (!QI(t1))
		{
			t2 = QI(E(G->trace_ent)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		t1 = t1 || QF(t2);
		if (QI(t1))
		{
			// trace_ent.maxs_x <= 32 && trace_ent.health > 0 && trace_ent.cu_type != "boss")
			t2 = QI(E(G->trace_ent)->maxs.x <= 32.0f);
		}
		t1 = t1 && QF(t2);
		if (QI(t1))
		{
			t2 = QI(E(G->trace_ent)->health > 0.0f);
		}
		t1 = t1 && QF(t2);
		if (QI(t1))
		{
			t2 = QI(QCPP_SNE(E(G->trace_ent)->cu_type, QSTR(61606, "boss")));
		}
		if (!(t1 && QF(t2))) goto s793109;
		// cu_toss = v_forward;
		cu_toss = G->v_forward;
		// cu_toss_z = 0;
		cu_toss.z = 0.0f;
		// cu_toss = normalize(cu_toss) * 400;
		cu_toss = qbi::normalize(cu_toss) * 400.0f;
		// cu_toss_z = 100;
		cu_toss.z = 100.0f;
		// trace_ent.origin_z = trace_ent.origin_z + 1;
		QSETF(G->trace_ent, fld::origin_z, 793091, E(G->trace_ent)->origin.z + 1.0f);
		// trace_ent.velocity = cu_toss;
		QSETV3(G->trace_ent, fld::velocity, 793093, cu_toss);
		// trace_ent.flags = cu_not(trace_ent.flags, cu_FL_ONGROUND);
		F(OFS_RETURN) = qc::cu_not(E(G->trace_ent)->flags, G->FL_ONGROUND_);
		QSETF(G->trace_ent, fld::flags, 793098, F(OFS_RETURN));
		// }
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_WEAPON, "player/axhit2.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(53747, "player/axhit2.wav"), 1.0f, G->TRUE_);
	// cu_gunshot(cu_org);
	qc::cu_gunshot(cu_org);
	// }
s793109:
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_W_AxeWhiffSound ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_AxeWhiffSound ();
	QCPP_DONEG();
}
void cu_W_AxeHitSound ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_AxeHitSound ();
	QCPP_DONEG();
}
void cu_W_AxeCycle ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_AxeCycle (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_W_AxeThink ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_AxeThink ();
	QCPP_DONEG();
}
void cu_W_AxeThinkReverse ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_AxeThinkReverse ();
	QCPP_DONEG();
}
void cu_W_AxeSwing ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_AxeSwing ();
	QCPP_DONEG();
}
void cu_W_FireAxe ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_FireAxe ();
	QCPP_DONEG();
}
} // namespace qct
