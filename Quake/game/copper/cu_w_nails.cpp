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
namespace fld
{
constexpr int punchangle_x = 25;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_spawn_touchblood = 22109;
constexpr int cu_W_SpikeOrigin = 22110;
constexpr int cu_W_SpikeDir = 22111;
constexpr int cu_W_FireNailgun = 22112;
constexpr int cu_spike_unfatten = 22113;
constexpr int cu_W_FirePerforator = 22114;
constexpr int cu_W_FireSpikes = 22115;
constexpr int cu_CheckValidSpikeTouch = 22116;
constexpr int cu_spike_touch = 22117;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm laser {55220}; // "laser"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
constexpr game::StrImm wizspike {55223}; // "wizspike"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_w_nails.qc:13
void cu_spawn_touchblood (Ent self, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spawn_touchblood);
	glm::vec3 cu_vel = qbi::normalize (self->velocity) * -1.0f;
	glm::vec3 v0 = cu_vel + (G->v_up * (qbi::random () - 0.5f));
	cu_vel = qbi::normalize (v0 + (G->v_right * (qbi::random () - 0.5f)));
	qc::cu_SpawnBlood (self->origin + cu_vel, cu_vel * 40.0f, cu_damage);
}

// copper/cu_w_nails.qc:31
glm::vec3 cu_W_SpikeOrigin (Ent self, glm::vec3 cu_muzzle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_SpikeOrigin);
	glm::vec3 v0 = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (11.0f * G->v_forward);
	v0 = v0 + (cu_muzzle.x * G->v_right);
	return v0 + (cu_muzzle.z * G->v_up);
}

// copper/cu_w_nails.qc:39
glm::vec3 cu_W_SpikeDir (glm::vec3 cu_fwd, float cu_spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_SpikeDir);
	glm::vec3 v0 = 2.0f * G->v_right;
	v0 = v0 * qc::cu_crandom ();
	float t90 = qc::cu_crandom ();
	return qbi::normalize (cu_fwd + (((v0 + (G->v_up * t90)) * cu_spread) * 0.00999999978f));
}

// copper/cu_w_nails.qc:44
void cu_W_FireNailgun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireNailgun);
	// cu_dir = aim( self, cu_AUTOAIM_DIST );
	constexpr float nailSpeed = 1996.0f * projectile::nailScale;
	glm::vec3 cu_dir = qc::aim (self, nailSpeed);
	glm::vec3 cu_v = bi::vectoangles (cu_dir);
	// pitch comes back inverted from vectoangles :|
	cu_v.x = cu_v.x * -1.0f;
	bi::makevectors (cu_v);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_rocket1i_wav, 1.0f, qk::ATTN_NORM);
	float t2 = self->ammo_nails - 1.0f;
	self.set (&qfields::ammo_nails, t2);
	self.set (&qfields::currentammo, t2);
	glm::vec3 cu_offset = qk::VEC_ORIGIN;
	if (qc::cu_mod (self->cu_cnt, 2.0f) != 0.0f)
	{
		cu_offset.x = -2.5f;
	}
	else
	{
		cu_offset.x = 2.5f;
	}
	glm::vec3 cu_org = qc::cu_W_SpikeOrigin (self, cu_offset);
	qc::cu_launch_nail (self, cu_org, cu_dir * nailSpeed);
	self.set (&qfields::cu_attack_finished, self->cu_attack_finished + 0.0900000036f);
}

// copper/cu_w_nails.qc:66
void cu_spike_unfatten (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spike_unfatten);
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
}

// copper/cu_w_nails.qc:69
void cu_W_FirePerforator (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FirePerforator);
	glm::vec3 cu_offset = QV (77362); // (read before written on a path: the VM's slot)
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
	float t0 = self->ammo_nails - 2.0f;
	self.set (&qfields::ammo_nails, t0);
	self.set (&qfields::currentammo, t0);
	if (qc::cu_mod (self->cu_cnt, 4.0f) == 0.0f)
	{
		cu_offset = glm::vec3 (0.0f, 0.0f, 1.25f);
	}
	else
	{
		if (qc::cu_mod (self->cu_cnt, 4.0f) == 1.0f)
		{
			cu_offset = glm::vec3 (1.0f, 0.0f, 1.0f);
		}
		else
		{
			if (qc::cu_mod (self->cu_cnt, 4.0f) == 2.0f)
			{
				cu_offset = glm::vec3 (1.25f, 0.0f, 0.0f);
			}
			else
			{
				if (qc::cu_mod (self->cu_cnt, 4.0f) == 3.0f)
				{
					cu_offset = glm::vec3 (1.0f, 0.0f, -1.0f);
				}
			}
		}
	}
	glm::vec3 v0 = qc::cu_W_SpikeOrigin (self, cu_offset);
	glm::vec3 v1 = qc::cu_W_SpikeDir (G->v_forward, 2.0f);
	int cu_spike1 = qc::cu_launch_nail (self, v0, v1 * ((940.0f + (qbi::random () * 30.0f)) * projectile::nailScale)).ofs ();
	v0 = qc::cu_W_SpikeOrigin (self, glm::vec3 (0.0f, 0.0f, 0.0f) - cu_offset);
	v1 = qc::cu_W_SpikeDir (G->v_forward, 2.0f);
	int cu_spike2 = qc::cu_launch_nail (self, v0, v1 * ((1020.0f + (qbi::random () * 30.0f)) * projectile::nailScale)).ofs ();
	Ent (cu_spike1).set (&qfields::think, game::Fn (fnum::cu_spike_unfatten));
	Ent (cu_spike2).set (&qfields::think, game::Fn (fnum::cu_spike_unfatten));
	Ent (cu_spike1).set (&qfields::nextthink, G->time + 0.25f);
	Ent (cu_spike2).set (&qfields::nextthink, G->time + 0.300000012f);
	self.set (&qfields::cu_attack_finished, self->cu_attack_finished + 0.0900000036f);
	if (qc::cu_has_quad (self) != 0.0f)
	{
		Ent (cu_spike2).set (&qfields::dmg, 18.0f);
		Ent (cu_spike1).set (&qfields::dmg, 18.0f);
		Ent (cu_spike2).set (&qfields::cu_buddy, Ent (cu_spike1));
		Ent (cu_spike1).set (&qfields::cu_buddy, Ent (cu_spike2));
	}
}

// copper/cu_w_nails.qc:109
void cu_W_FireSpikes (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireSpikes);
	if (self->ammo_nails < 1.0f || (self->ammo_nails < 2.0f && !(float)((int)self->items & (int)qk::IT_NAILGUN)))
	{
		qc::cu_W_SelectBestWeapon (self);
		return;
	}
	self.set (&qfields::cu_attack_finished, G->time);
	if (self->ammo_nails >= 2.0f && self->weapon == qk::IT_SUPER_NAILGUN)
	{
		qc::cu_W_FirePerforator (self);
	}
	else
	{
		qc::cu_W_FireNailgun (self);
	}
	QSETF (self, fld::punchangle_x, 794074, -2.0f);
	self.set (&qfields::cu_cnt, qc::cu_cycle (self->cu_cnt, 8.0f));
}

// copper/cu_w_nails.qc:130
float cu_CheckValidSpikeTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckValidSpikeTouch);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spike_touch);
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
				if (QCPP_SEQ (QI (t0), qstr::wizspike))
					goto s794126;
				if (QCPP_SEQ (QI (t0), qstr::knightspike))
					goto s794130;
				if (QCPP_SEQ (QI (t0), qstr::laser))
					goto s794134;
			}
		s794149:
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		}
		if (QCPP_SEQ (E (G->self)->classname, qstr::laser))
		{
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::enforcer_enfstop_wav, 1.0f, qk::ATTN_STATIC);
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
