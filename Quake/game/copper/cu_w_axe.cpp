// cu_w_axe.cpp -- the game code of QuakeC's copper/cu_w_axe.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_m_zombie.h"
#include "decls/copper_cu_player.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_w_axe.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_customflags = 4335;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_W_AxeWhiffSound = 22085;
constexpr int cu_W_AxeHitSound = 22086;
constexpr int cu_W_AxeCycle = 22087;
constexpr int cu_W_AxeThink = 22088;
constexpr int cu_W_AxeThinkReverse = 22089;
constexpr int cu_W_AxeSwing = 22090;
constexpr int cu_W_FireAxe = 22091;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss {61606}; // "boss"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm weapons_ax1_wav {54512}; // "weapons/ax1.wav"
constexpr game::StrImm weapons_axhit1_wav {75793}; // "weapons/axhit1.wav"
constexpr game::StrImm weapons_axhit2_wav {75794}; // "weapons/axhit2.wav"
constexpr game::StrImm zombie {55627}; // "zombie"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_w_axe.qc:16
void cu_W_AxeWhiffSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeWhiffSound);
	// sound (self, cu_CHAN_OTHER, "weapons/ax1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_OTHER, qstr::weapons_ax1_wav, 1.0f, qk::ATTN_NORM);
	// }
}

// copper/cu_w_axe.qc:21
void cu_W_AxeHitSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeHitSound);
	bool t0;
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		// sound (self, cu_CHAN_WEAPON, "weapons/axhit1.wav", 1, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_axhit1_wav, 1.0f, qk::ATTN_NORM);
		// }
		return;
	}
	// sound (self, cu_CHAN_WEAPON, "weapons/axhit2.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_axhit2_wav, 1.0f, qk::ATTN_NORM);
	// }
}

// copper/cu_w_axe.qc:30
void cu_W_AxeCycle (float cu_foff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeCycle);
	float t0, t1;
	// self.weaponframe = cu_min(57, self.weaponframe + cu_foff);
	F (OFS_RETURN) = qc::cu_min (57.0f, E (G->self)->weaponframe + cu_foff);
	game::self ().set (&qfields::weaponframe, F (OFS_RETURN));
	// if (self.cu_attack_finished <= time)
	if (E (G->self)->cu_attack_finished <= G->time)
	{
		// cu_W_SetIdleWeaponFrame();
		qc::cu_W_SetIdleWeaponFrame (game::self ());
		// cu_player_run();
		game::playFrame (G->cu_player_run);
		// return;
		return;
	}
	// if (self.cu_touch_time && self.cu_touch_time <= time)
	t0 = E (G->self)->cu_touch_time;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->cu_touch_time <= G->time;
	}
	if (t0 && t1)
	{
		// self.cu_touch_time = 0;
		game::self ().set (&qfields::cu_touch_time, 0.0f);
		// cu_W_FireAxe();
		qc::cu_W_FireAxe ();
		// else if (self.lip <= time)
	}
	else if (E (G->self)->lip <= G->time)
	{
		// self.cu_think1(); // advance the player anim on the standard 10fps clock
		QCALLD (E (G->self)->cu_think1);
		// self.lip = time + 0.1;
		game::self ().set (&qfields::lip, G->time + 0.100000001f);
	}
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// copper/cu_w_axe.qc:59
void cu_W_AxeThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeThink);
	// void() cu_W_AxeThink = { self.think = cu_W_AxeThink; cu_W_AxeCycle(1);  }
	game::self ().set (&qfields::think, G->cu_W_AxeThink);
	qc::cu_W_AxeCycle (1.0f);
}

// copper/cu_w_axe.qc:60
void cu_W_AxeThinkReverse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeThinkReverse);
	// void() cu_W_AxeThinkReverse = {  self.think = cu_W_AxeThinkReverse; cu_W_AxeCycle(-1); }
	game::self ().set (&qfields::think, G->cu_W_AxeThinkReverse);
	qc::cu_W_AxeCycle (-1.0f);
}

// copper/cu_w_axe.qc:63
void cu_W_AxeSwing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeSwing);
	float t0;
	// cu_W_AxeWhiffSound();
	qc::cu_W_AxeWhiffSound (game::self ());
	// self.weaponframe = 10 * (floor(4.99 * random()));
	t0 = 10.0f * qbi::floor (4.98999977f * qbi::random ());
	game::self ().set (&qfields::weaponframe, t0);
	// self.cu_touch_time = time + 0.1;
	game::self ().set (&qfields::cu_touch_time, G->time + 0.100000001f);
	// self.cu_attack_finished = time + 0.49;
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.49000001f);
	// self.cu_think1 = cu_player_axe;
	game::self ().set (&qfields::cu_think1, G->cu_player_axe);
	// cu_W_AxeThink();
	qc::cu_W_AxeThink ();
	// }
}

// copper/cu_w_axe.qc:79
void cu_W_FireAxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireAxe);
	float t1;
	int t2;
	glm::vec3 cu_source, cu_org, cu_toss;
	// if (self.health <= 0)
	if (E (G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// makevectors (self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// cu_source = self.origin + self.view_ofs;//'0 0 16';
	cu_source = E (G->self)->origin + E (G->self)->view_ofs;
	// cu_traceline2(cu_source, cu_source + v_forward * (64), self, 0);
	qc::cu_traceline2 (cu_source, cu_source + (G->v_forward * 64.0f), G->self, 0.0f);
	// if (trace_ent == self)
	if (G->trace_ent == G->self)
	{
		// return; // some notrace shit happened
		return;
	}
	// if (trace_fraction == 1.0)
	if (G->trace_fraction == 1.0f)
	{
		// return;
		return;
	}
	// self.cu_show_hostile = time + 1; // wake monsters up
	game::self ().set (&qfields::cu_show_hostile, G->time + 1.0f);
	// cu_org = trace_endpos - v_forward*4;
	cu_org = G->trace_endpos - (G->v_forward * 4.0f);
	// if (trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.cu_customflags = trace_ent.cu_customflags | cu_CFL_AXEHITME;
		t2 = QCPP_ADDRESS (G->trace_ent, fld::cu_customflags, 793031);
		QCPP_STOREP (t2, QI ((float)((int)E (G->trace_ent)->cu_customflags | (int)qk::cu_CFL_AXEHITME)));
		// cu_SpawnBlood (cu_org, '0 0 0', 20);
		qc::cu_SpawnBlood (cu_org, glm::vec3 (0.0f, 0.0f, 0.0f), 20.0f);
		// cu_T_Damage (trace_ent, self, self, 24, cu_DMGTYPE_MELEE);
		qc::cu_T_Damage (G->trace_ent, G->self, G->self, 24.0f, qk::cu_DMGTYPE_MELEE);
		// if (trace_ent.flags & cu_FL_MONSTER)
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			// if (trace_ent.cu_type == "zombie")
			if (QCPP_SEQ (E (G->trace_ent)->cu_type, qstr::zombie))
			{
				// cu_zombie_knockdown(trace_ent);
				qc::cu_zombie_knockdown (G->trace_ent);
			}
			// cu_W_AxeHitSound();
			qc::cu_W_AxeHitSound (game::self ());
			// else
			// sound (self, cu_CHAN_WEAPON, "zombie/z_hit.wav", 1, cu_ATTN_IDLE);
		}
		else
		{
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::zombie_z_hit_wav, 1.0f, qk::ATTN_IDLE);
			// if (cu_has_quad(self))
		}
		t1 = qc::cu_has_quad (G->self) != 0.0f;
		if (!QI (t1))
		{
			return;
		}
		// if ((trace_ent.movetype == cu_MOVETYPE_STEP || trace_ent.movetype == cu_MOVETYPE_WALK) &&
		t1 = E (G->trace_ent)->movetype == qk::MOVETYPE_STEP;
		if (!QI (t1))
		{
			t2 = QI (E (G->trace_ent)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		t1 = t1 || QF (t2);
		if (QI (t1))
		{
			// trace_ent.maxs_x <= 32 && trace_ent.health > 0 && trace_ent.cu_type != "boss")
			t2 = QI (E (G->trace_ent)->maxs.x <= 32.0f);
		}
		t1 = t1 && QF (t2);
		if (QI (t1))
		{
			t2 = QI (E (G->trace_ent)->health > 0.0f);
		}
		t1 = t1 && QF (t2);
		if (QI (t1))
		{
			t2 = QI (QCPP_SNE (E (G->trace_ent)->cu_type, qstr::boss));
		}
		if (!(t1 && QF (t2)))
		{
			return;
		}
		// cu_toss = v_forward;
		cu_toss = G->v_forward;
		// cu_toss_z = 0;
		cu_toss.z = 0.0f;
		// cu_toss = normalize(cu_toss) * 400;
		cu_toss = qbi::normalize (cu_toss) * 400.0f;
		// cu_toss_z = 100;
		cu_toss.z = 100.0f;
		// trace_ent.origin_z = trace_ent.origin_z + 1;
		QSETF (G->trace_ent, fld::origin_z, 793091, E (G->trace_ent)->origin.z + 1.0f);
		// trace_ent.velocity = cu_toss;
		G->trace_ent.set (&qfields::velocity, cu_toss);
		// trace_ent.flags = cu_not(trace_ent.flags, cu_FL_ONGROUND);
		F (OFS_RETURN) = qc::cu_not (E (G->trace_ent)->flags, qk::FL_ONGROUND);
		G->trace_ent.set (&qfields::flags, F (OFS_RETURN));
		// }
		return;
	}
	// sound (self, cu_CHAN_WEAPON, "player/axhit2.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::player_axhit2_wav, 1.0f, qk::ATTN_NORM);
	// cu_gunshot(cu_org);
	qc::cu_gunshot (cu_org);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_W_AxeWhiffSound ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_AxeWhiffSound (game::self ());
	QCPP_DONEG ();
}
void cu_W_AxeHitSound ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_AxeHitSound (game::self ());
	QCPP_DONEG ();
}
void cu_W_AxeCycle ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_AxeCycle (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_W_AxeThink ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_AxeThink ();
	QCPP_DONEG ();
}
void cu_W_AxeThinkReverse ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_AxeThinkReverse ();
	QCPP_DONEG ();
}
void cu_W_AxeSwing ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_AxeSwing ();
	QCPP_DONEG ();
}
void cu_W_FireAxe ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_FireAxe ();
	QCPP_DONEG ();
}
} // namespace qct
