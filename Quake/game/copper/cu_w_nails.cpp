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
namespace g
{
} // namespace g
namespace fld
{
constexpr int punchangle_x = 25;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0;
	glm::vec3 cu_vel, v0;
	// cu_vel = normalize(self.velocity) * -1;
	cu_vel = qbi::normalize (self->velocity) * -1.0f;
	// cu_vel = normalize(cu_vel + v_up*(random()- 0.5) + v_right*(random()- 0.5));
	t0 = qbi::random () - 0.5f;
	v0 = cu_vel + (G->v_up * t0);
	t0 = qbi::random () - 0.5f;
	cu_vel = qbi::normalize (v0 + (G->v_right * t0));
	// cu_SpawnBlood (self.origin + cu_vel, cu_vel * 40, cu_damage);
	qc::cu_SpawnBlood (self->origin + cu_vel, cu_vel * 40.0f, cu_damage);
	// }
}

// copper/cu_w_nails.qc:31
glm::vec3 cu_W_SpikeOrigin (Ent self, glm::vec3 cu_muzzle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_SpikeOrigin);
	glm::vec3 v0;
	// return (self.origin + '0 0 16' +
	// 11 * v_forward +
	v0 = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (11.0f * G->v_forward);
	// cu_muzzle_x * v_right +
	v0 = v0 + (cu_muzzle.x * G->v_right);
	// cu_muzzle_z * v_up);
	return v0 + (cu_muzzle.z * G->v_up);
}

// copper/cu_w_nails.qc:39
glm::vec3 cu_W_SpikeDir (glm::vec3 cu_fwd, float cu_spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_SpikeDir);
	glm::vec3 v0;
	// return normalize(cu_fwd + (2 * v_right * cu_crandom() + v_up * cu_crandom()) * cu_spread / 100);
	v0 = 2.0f * G->v_right;
	v0 = v0 * qc::cu_crandom ();
	F (OFS_RETURN) = qc::cu_crandom ();
	return qbi::normalize (cu_fwd + (((v0 + (G->v_up * F (OFS_RETURN))) * cu_spread) * 0.00999999978f));
}

// copper/cu_w_nails.qc:44
void cu_W_FireNailgun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireNailgun);
	float t2;
	glm::vec3 cu_offset, cu_v, cu_org, cu_dir;
	// cu_dir = aim( self, cu_AUTOAIM_DIST );
	constexpr float nailSpeed = 1996.0f * projectile::nailScale;
	cu_dir = qc::aim (self, nailSpeed);
	// cu_v = vectoangles( cu_dir );
	cu_v = bi::vectoangles (cu_dir);
	// cu_v_x *= -1; // pitch comes back inverted from vectoangles :|
	cu_v.x = cu_v.x * -1.0f;
	// makevectors( cu_v );
	bi::makevectors (cu_v);
	// sound (self, cu_CHAN_WEAPON, "weapons/rocket1i.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_rocket1i_wav, 1.0f, qk::ATTN_NORM);
	// self.currentammo = self.ammo_nails = self.ammo_nails - 1;
	t2 = self->ammo_nails - 1.0f;
	self.set (&qfields::ammo_nails, t2);
	self.set (&qfields::currentammo, t2);
	// cu_offset = cu_VEC_ORIGIN;
	cu_offset = qk::VEC_ORIGIN;
	// if ( cu_mod( self.cu_cnt, 2 ) ) cu_offset_x = -2.5;
	t2 = qc::cu_mod (self->cu_cnt, 2.0f) != 0.0f;
	if (QI (t2))
	{
		cu_offset.x = -2.5f;
		// else cu_offset_x = 2.5;
	}
	else
	{
		cu_offset.x = 2.5f;
		// cu_org = cu_W_SpikeOrigin(cu_offset);
	}
	cu_org = qc::cu_W_SpikeOrigin (self, cu_offset);
	// cu_launch_nail(cu_org, cu_dir * 1996);
	qc::cu_launch_nail (self, cu_org, cu_dir * nailSpeed);
	// self.cu_attack_finished += 0.09;
	self.set (&qfields::cu_attack_finished, self->cu_attack_finished + 0.0900000036f);
	// }
}

// copper/cu_w_nails.qc:66
void cu_spike_unfatten (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spike_unfatten);
	// void() cu_spike_unfatten = { self.movetype = cu_MOVETYPE_FLY; }
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
}

// copper/cu_w_nails.qc:69
void cu_W_FirePerforator (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FirePerforator);
	float t0;
	int cu_spike1, cu_spike2;
	glm::vec3 cu_offset = QV (77362); // (read before written on a path: the VM's slot)
	glm::vec3 v0, v1;
	// sound (self, cu_CHAN_WEAPON, "weapons/spike2.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
	// self.currentammo = self.ammo_nails = self.ammo_nails - 2;
	t0 = self->ammo_nails - 2.0f;
	self.set (&qfields::ammo_nails, t0);
	self.set (&qfields::currentammo, t0);
	// if (cu_mod(self.cu_cnt, 4) == 0) cu_offset = '0 0 1.25';
	t0 = qc::cu_mod (self->cu_cnt, 4.0f) == 0.0f;
	if (QI (t0))
	{
		cu_offset = glm::vec3 (0.0f, 0.0f, 1.25f);
		// else if (cu_mod(self.cu_cnt, 4) == 1) cu_offset = '1 0 1';
	}
	else
	{
		t0 = qc::cu_mod (self->cu_cnt, 4.0f) == 1.0f;
		if (QI (t0))
		{
			cu_offset = glm::vec3 (1.0f, 0.0f, 1.0f);
			// else if (cu_mod(self.cu_cnt, 4) == 2) cu_offset = '1.25 0 0';
		}
		else
		{
			t0 = qc::cu_mod (self->cu_cnt, 4.0f) == 2.0f;
			if (QI (t0))
			{
				cu_offset = glm::vec3 (1.25f, 0.0f, 0.0f);
				// else if (cu_mod(self.cu_cnt, 4) == 3) cu_offset = '1 0 -1';
			}
			else
			{
				t0 = qc::cu_mod (self->cu_cnt, 4.0f) == 3.0f;
				if (QI (t0))
				{
					cu_offset = glm::vec3 (1.0f, 0.0f, -1.0f);
				}
				// cu_spike1 = cu_launch_nail(cu_W_SpikeOrigin(cu_offset), cu_W_SpikeDir(v_forward, 2) * (940 + random()*30));
			}
		}
	}
	v0 = qc::cu_W_SpikeOrigin (self, cu_offset);
	v1 = qc::cu_W_SpikeDir (G->v_forward, 2.0f);
	t0 = qbi::random () * 30.0f;
	cu_spike1 = qc::cu_launch_nail (self, v0, v1 * ((940.0f + t0) * projectile::nailScale)).ofs ();
	// cu_spike2 = cu_launch_nail(cu_W_SpikeOrigin(-cu_offset), cu_W_SpikeDir(v_forward, 2) * (1020 + random()*30));
	v0 = qc::cu_W_SpikeOrigin (self, glm::vec3 (0.0f, 0.0f, 0.0f) - cu_offset);
	v1 = qc::cu_W_SpikeDir (G->v_forward, 2.0f);
	t0 = qbi::random () * 30.0f;
	cu_spike2 = qc::cu_launch_nail (self, v0, v1 * ((1020.0f + t0) * projectile::nailScale)).ofs ();
	// cu_spike1.think = cu_spike_unfatten;
	Ent (cu_spike1).set (&qfields::think, G->cu_spike_unfatten);
	// cu_spike2.think = cu_spike_unfatten;
	Ent (cu_spike2).set (&qfields::think, G->cu_spike_unfatten);
	// cu_spike1.nextthink = time + 0.25;
	Ent (cu_spike1).set (&qfields::nextthink, G->time + 0.25f);
	// cu_spike2.nextthink = time + 0.3;
	Ent (cu_spike2).set (&qfields::nextthink, G->time + 0.300000012f);
	// self.cu_attack_finished += 0.09;
	self.set (&qfields::cu_attack_finished, self->cu_attack_finished + 0.0900000036f);
	// if (cu_has_quad(self))
	t0 = qc::cu_has_quad (self) != 0.0f;
	if (QI (t0))
	{
		// cu_spike2.dmg = 18;
		Ent (cu_spike2).set (&qfields::dmg, 18.0f);
		// cu_spike1.dmg = 18;
		Ent (cu_spike1).set (&qfields::dmg, 18.0f);
		// cu_spike2.cu_buddy = cu_spike1;
		Ent (cu_spike2).set (&qfields::cu_buddy, Ent (cu_spike1));
		// cu_spike1.cu_buddy = cu_spike2;
		Ent (cu_spike1).set (&qfields::cu_buddy, Ent (cu_spike2));
	}
	// }
}

// copper/cu_w_nails.qc:109
void cu_W_FireSpikes (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireSpikes);
	// if (self.ammo_nails < 1 || (self.ammo_nails < 2 && !(self.items & cu_IT_NAILGUN)))
	if (self->ammo_nails < 1.0f || (self->ammo_nails < 2.0f && !(float)((int)self->items & (int)qk::IT_NAILGUN)))
	{
		// cu_W_SelectBestWeapon();
		qc::cu_W_SelectBestWeapon (self);
		// return;
		return;
	}
	// self.cu_attack_finished = time;
	self.set (&qfields::cu_attack_finished, G->time);
	// if (self.ammo_nails >= 2 && self.weapon == cu_IT_SUPER_NAILGUN)
	if (self->ammo_nails >= 2.0f && self->weapon == qk::IT_SUPER_NAILGUN)
	{
		// cu_W_FirePerforator();
		qc::cu_W_FirePerforator (self);
		// else
		// cu_W_FireNailgun();
	}
	else
	{
		qc::cu_W_FireNailgun (self);
		// self.punchangle_x = -2;
	}
	QSETF (self, fld::punchangle_x, 794074, -2.0f);
	// self.cu_cnt = cu_cycle(self.cu_cnt,8);
	self.set (&qfields::cu_cnt, qc::cu_cycle (self->cu_cnt, 8.0f));
	// }
}

// copper/cu_w_nails.qc:130
float cu_CheckValidSpikeTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckValidSpikeTouch);
	int t0;
	// if (other == self.owner) return cu_FALSE;
	if (G->other == self->owner)
	{
		return 0.0f;
	}
	// if (other.solid == cu_SOLID_TRIGGER) return cu_FALSE;
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return 0.0f;
	}
	// if (cu_CheckProjectilePassthru()) return cu_FALSE;
	t0 = QI (qc::cu_CheckProjectilePassthru (self) != 0.0f);
	if (t0)
	{
		return 0.0f;
	}
	// if (pointcontents(self.origin) == cu_CONTENT_SKY)
	if (bi::pointcontents (self->origin) == qk::CONTENT_SKY)
	{
		// remove(self);
		bi::remove (self);
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_w_nails.qc:146
void cu_spike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spike_touch);
	float t0;
	// if (!cu_CheckValidSpikeTouch()) return;
	t0 = qc::cu_CheckValidSpikeTouch (game::self ());
	if (!QI (t0))
	{
		return;
	}
	// if (self.dmg)
	if (E (G->self)->dmg != 0.0f)
	{
		// if (other.takedamage)
		if (E (G->other)->takedamage != 0.0f)
		{
			// cu_spawn_touchblood (self.dmg);
			qc::cu_spawn_touchblood (game::self (), E (G->self)->dmg);
			// cu_T_Damage (other, self, self.cu_trueowner, self.dmg);
			qc::cu_T_Damage (G->other, G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), E (G->self)->dmg, 0.0f);
			// else
			// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			// switch(self.classname)
			t0 = E (G->self)->classname.bits ();
			goto s794142;
			// WriteByte (cu_MSG_BROADCAST, cu_TE_WIZSPIKE); break;
		s794126:
			frame.loop ();
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
			goto s794149;
			// WriteByte (cu_MSG_BROADCAST, cu_TE_KNIGHTSPIKE); break;
		s794130:
			frame.loop ();
			qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
			goto s794149;
			// WriteByte(cu_MSG_BROADCAST, cu_TE_GUNSHOT); break;
		s794134:
			frame.loop ();
			qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
			goto s794149;
			// WriteByte (cu_MSG_BROADCAST, cu_TE_SPIKE);
			for (;;)
			{
				frame.loop ();
				qc::WriteByte (to::everyoneLossy (), 0.0f);
				// }
				break;
				// switch(self.classname)
			s794142:
				if (QCPP_SEQ (QI (t0), qstr::wizspike))
					goto s794126;
				if (QCPP_SEQ (QI (t0), qstr::knightspike))
					goto s794130;
				if (QCPP_SEQ (QI (t0), qstr::laser))
					goto s794134;
			}
			// WriteCoord (cu_MSG_BROADCAST, self.origin_x);
		s794149:
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			// WriteCoord (cu_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			// WriteCoord (cu_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			// if (self.classname == "laser")
		}
		if (QCPP_SEQ (E (G->self)->classname, qstr::laser))
		{
			// sound (self, cu_CHAN_WEAPON, "enforcer/enfstop.wav", 1, cu_ATTN_STATIC);
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::enforcer_enfstop_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// particle (self.origin, self.velocity*-0.01, 235, 15);
			bi::particle (E (G->self)->origin, E (G->self)->velocity * -0.00999999978f, 235.0f, 15.0f);
		}
		// if (self.cu_buddy)
	}
	if (E (G->self)->cu_buddy)
	{
		// self.cu_buddy.dmg = 0;
		Ent (E (G->self)->cu_buddy).set (&qfields::dmg, 0.0f);
	}
	// remove(self);
	bi::remove (G->self);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_spawn_touchblood ()
{
	float* const qg = qcvm->globals;
	qc::cu_spawn_touchblood (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_W_SpikeOrigin ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_W_SpikeOrigin (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void cu_W_SpikeDir ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_W_SpikeDir (QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void cu_W_FireNailgun ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_FireNailgun (game::self ());
	QCPP_DONEG ();
}
void cu_spike_unfatten ()
{
	float* const qg = qcvm->globals;
	qc::cu_spike_unfatten (game::self ());
	QCPP_DONEG ();
}
void cu_W_FirePerforator ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_FirePerforator (game::self ());
	QCPP_DONEG ();
}
void cu_W_FireSpikes ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_FireSpikes (game::self ());
	QCPP_DONEG ();
}
void cu_CheckValidSpikeTouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckValidSpikeTouch (game::self ());
}
void cu_spike_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_spike_touch ();
	QCPP_DONEG ();
}
} // namespace qct
