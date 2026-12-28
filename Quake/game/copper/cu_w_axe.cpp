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
namespace fld
{
constexpr int cu_customflags = 4335;
constexpr int origin_z = 12;
} // namespace fld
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
constexpr int cu_player_run = 22185;
constexpr int cu_player_axe = 22225;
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
	qc::sound (self, qk::CHAN_OTHER, qstr::weapons_ax1_wav, 1.0f, qk::ATTN_NORM);
}

// copper/cu_w_axe.qc:21
void cu_W_AxeHitSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeHitSound);
	if (qbi::random () < 0.5f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_axhit1_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_axhit2_wav, 1.0f, qk::ATTN_NORM);
}

// copper/cu_w_axe.qc:30
void cu_W_AxeCycle (float cu_foff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeCycle);
	float t90 = qc::cu_min (57.0f, E (G->self)->weaponframe + cu_foff);
	game::self ().set (&qfields::weaponframe, t90);
	if (E (G->self)->cu_attack_finished <= G->time)
	{
		qc::cu_W_SetIdleWeaponFrame (game::self ());
		game::playFrame (game::Fn (fnum::cu_player_run));
		return;
	}
	if (E (G->self)->cu_touch_time && (E (G->self)->cu_touch_time <= G->time))
	{
		game::self ().set (&qfields::cu_touch_time, 0.0f);
		qc::cu_W_FireAxe ();
	}
	else if (E (G->self)->lip <= G->time)
	{
		// advance the player anim on the standard 10fps clock
		QCALLD (E (G->self)->cu_think1);
		game::self ().set (&qfields::lip, G->time + 0.100000001f);
	}
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// copper/cu_w_axe.qc:59
void cu_W_AxeThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeThink);
	game::self ().set (&qfields::think, game::Fn (fnum::cu_W_AxeThink));
	qc::cu_W_AxeCycle (1.0f);
}

// copper/cu_w_axe.qc:60
void cu_W_AxeThinkReverse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeThinkReverse);
	game::self ().set (&qfields::think, game::Fn (fnum::cu_W_AxeThinkReverse));
	qc::cu_W_AxeCycle (-1.0f);
}

// copper/cu_w_axe.qc:63
void cu_W_AxeSwing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_AxeSwing);
	qc::cu_W_AxeWhiffSound (game::self ());
	game::self ().set (&qfields::weaponframe, 10.0f * qbi::floor (4.98999977f * qbi::random ()));
	game::self ().set (&qfields::cu_touch_time, G->time + 0.100000001f);
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.49000001f);
	game::self ().set (&qfields::cu_think1, game::Fn (fnum::cu_player_axe));
	qc::cu_W_AxeThink ();
}

// copper/cu_w_axe.qc:79
void cu_W_FireAxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireAxe);
	if (E (G->self)->health <= 0.0f)
	{
		return;
	}
	bi::makevectors (E (G->self)->v_angle);
	// '0 0 16';
	glm::vec3 cu_source = E (G->self)->origin + E (G->self)->view_ofs;
	qc::cu_traceline2 (cu_source, cu_source + (G->v_forward * 64.0f), G->self, 0.0f);
	if (G->trace_ent == G->self)
	{
		// some notrace shit happened
		return;
	}
	if (G->trace_fraction == 1.0f)
	{
		return;
	}
	// wake monsters up
	game::self ().set (&qfields::cu_show_hostile, G->time + 1.0f);
	glm::vec3 cu_org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		QSETF (G->trace_ent,
		       fld::cu_customflags,
		       793031,
		       (float)((int)E (G->trace_ent)->cu_customflags | (int)qk::cu_CFL_AXEHITME));
		qc::cu_SpawnBlood (cu_org, glm::vec3 (0.0f, 0.0f, 0.0f), 20.0f);
		qc::cu_T_Damage (G->trace_ent, G->self, G->self, 24.0f, qk::cu_DMGTYPE_MELEE);
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			if (QCPP_SEQ (E (G->trace_ent)->cu_type, qstr::zombie))
			{
				qc::cu_zombie_knockdown (G->trace_ent);
			}
			qc::cu_W_AxeHitSound (game::self ());
		}
		else
		{
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::zombie_z_hit_wav, 1.0f, qk::ATTN_IDLE);
		}
		if (!(qc::cu_has_quad (G->self) != 0.0f))
		{
			return;
		}
		if (!(((E (G->trace_ent)->movetype == qk::MOVETYPE_STEP) || (E (G->trace_ent)->movetype == qk::MOVETYPE_WALK)) &&
		      (E (G->trace_ent)->maxs.x <= 32.0f) && (E (G->trace_ent)->health > 0.0f) &&
		      QCPP_SNE (E (G->trace_ent)->cu_type, qstr::boss)))
		{
			return;
		}
		glm::vec3 cu_toss = G->v_forward;
		cu_toss.z = 0.0f;
		cu_toss = qbi::normalize (cu_toss) * 400.0f;
		cu_toss.z = 100.0f;
		QSETF (G->trace_ent, fld::origin_z, 793091, E (G->trace_ent)->origin.z + 1.0f);
		G->trace_ent.set (&qfields::velocity, cu_toss);
		float t90 = qc::cu_not (E (G->trace_ent)->flags, qk::FL_ONGROUND);
		G->trace_ent.set (&qfields::flags, t90);
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::player_axhit2_wav, 1.0f, qk::ATTN_NORM);
	qc::cu_gunshot (cu_org);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
