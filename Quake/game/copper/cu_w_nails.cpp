// cu_w_nails.cpp -- the game code of QuakeC's copper/cu_w_nails.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "projectile_speeds.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_w_nails.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_w_nails.qc:13
void cu_spawn_touchblood (Ent self, float cu_damage)
{
	QCPP_FN (cu_spawn_touchblood);
	glm::vec3 cu_vel = qbi::normalize (self->velocity) * -1.0f;
	glm::vec3 v0 = cu_vel + (G->v_up * (qbi::random () - 0.5f));
	cu_vel = qbi::normalize (v0 + (G->v_right * (qbi::random () - 0.5f)));
	qc::cu_SpawnBlood (self->origin + cu_vel, cu_vel * 40.0f, cu_damage);
}

// copper/cu_w_nails.qc:130
float cu_CheckValidSpikeTouch (Ent self)
{
	QCPP_FN (cu_CheckValidSpikeTouch);
	if (G->other == self->owner)
	{
		return 0.0f;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return 0.0f;
	}
	if (qc::cu_CheckProjectilePassthru (self) != 0.0f)
	{
		return 0.0f;
	}
	if (bi::pointcontents (self->origin) == qk::CONTENT_SKY)
	{
		bi::remove (self);
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_w_nails.qc:146
void cu_spike_touch ()
{
	QCPP_FN (cu_spike_touch);
	float t0;
	t0 = qc::cu_CheckValidSpikeTouch (game::self ());
	if (!QI (t0))
	{
		return;
	}
	if (E (G->self)->dmg != 0.0f)
	{
		if (E (G->other)->takedamage != 0.0f)
		{
			qc::cu_spawn_touchblood (game::self (), E (G->self)->dmg);
			qc::cu_T_Damage (G->other, G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), E (G->self)->dmg, 0.0f);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			t0 = E (G->self)->classname.bits ();
			goto s794142;
		s794126:
			frame.loop ();
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
			goto s794149;
		s794130:
			frame.loop ();
			qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
			goto s794149;
		s794134:
			frame.loop ();
			qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
			goto s794149;
			for (;;)
			{
				frame.loop ();
				qc::WriteByte (to::everyoneLossy (), TE_SPIKE);
				break;
			s794142:
				if (QCPP_SEQ (QI (t0), QS ("wizspike")))
					goto s794126;
				if (QCPP_SEQ (QI (t0), QS ("knightspike")))
					goto s794130;
				if (QCPP_SEQ (QI (t0), QS ("laser")))
					goto s794134;
			}
		s794149:
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		}
		if (QCPP_SEQ (E (G->self)->classname, QS ("laser")))
		{
			qc::sound (G->self, qk::CHAN_WEAPON, QS ("enforcer/enfstop.wav"), 1.0f, qk::ATTN_STATIC);
			bi::particle (E (G->self)->origin, E (G->self)->velocity * -0.00999999978f, 235.0f, 15.0f);
		}
	}
	if (E (G->self)->cu_buddy)
	{
		Ent (E (G->self)->cu_buddy).set (&qfields::dmg, 0.0f);
	}
	bi::remove (G->self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
