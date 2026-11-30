// cu_w_nails.cpp -- the game code of QuakeC's copper/cu_w_nails.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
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
constexpr int ammo_nails = 55;
constexpr int currentammo = 53;
constexpr int cu_attack_finished = 4290;
constexpr int movetype = 8;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int dmg = 518;
constexpr int cu_buddy = 4340;
constexpr int punchangle_x = 25;
constexpr int cu_cnt = 4334;
} // namespace fld
namespace qb
{
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int pointcontents = 36;
constexpr int remove = 14;
constexpr int particle = 42;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_w_nails.qc:13
void cu_spawn_touchblood (float cu_damage)
{
	QCPP_ENTERF(22109, 2);
	float t0;
	glm::vec3 cu_vel, v0;
	// cu_vel = normalize(self.velocity) * -1;
	cu_vel = qbi::normalize(E(G->self)->velocity) * -1.0f;
	// cu_vel = normalize(cu_vel + v_up*(random()- 0.5) + v_right*(random()- 0.5));
	t0 = qbi::random() - 0.5f;
	v0 = cu_vel + (G->v_up * t0);
	t0 = qbi::random() - 0.5f;
	cu_vel = qbi::normalize(v0 + (G->v_right * t0));
	// cu_SpawnBlood (self.origin + cu_vel, cu_vel * 40, cu_damage);
	qc::cu_SpawnBlood(E(G->self)->origin + cu_vel, cu_vel * 40.0f, cu_damage);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_nails.qc:31
glm::vec3 cu_W_SpikeOrigin (glm::vec3 cu_muzzle)
{
	QCPP_ENTERF(22110, 9);
	glm::vec3 v0;
	// return (self.origin + '0 0 16' +
	// 11 * v_forward +
	v0 = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f)) + (11.0f * G->v_forward);
	// cu_muzzle_x * v_right +
	v0 = v0 + (cu_muzzle.x * G->v_right);
	// cu_muzzle_z * v_up);
	return QRET(v0 + (cu_muzzle.z * G->v_up));
}

// copper/cu_w_nails.qc:39
glm::vec3 cu_W_SpikeDir (glm::vec3 cu_fwd, float cu_spread)
{
	QCPP_ENTERF(22111, 2);
	glm::vec3 v0;
	// return normalize(cu_fwd + (2 * v_right * cu_crandom() + v_up * cu_crandom()) * cu_spread / 100);
	v0 = 2.0f * G->v_right;
	v0 = v0 * qc::cu_crandom();
	F(OFS_RETURN) = qc::cu_crandom();
	return QRET(qbi::normalize(cu_fwd + (((v0 + (G->v_up * F(OFS_RETURN))) * cu_spread) * 0.00999999978f)));
}

// copper/cu_w_nails.qc:44
void cu_W_FireNailgun ()
{
	QCPP_ENTERF(22112, 3);
	float t2;
	glm::vec3 cu_offset, cu_v, cu_org, cu_dir;
	// cu_dir = aim( self, cu_AUTOAIM_DIST );
	cu_dir = qc::aim(G->self, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
	// cu_v = vectoangles( cu_dir );
	cu_v = QBUILTINV(qb::vectoangles, cu_dir);
	// cu_v_x *= -1; // pitch comes back inverted from vectoangles :|
	cu_v.x = cu_v.x * -1.0f;
	// makevectors( cu_v );
	QBUILTIN(qb::makevectors, cu_v);
	// sound (self, cu_CHAN_WEAPON, "weapons/rocket1i.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56741, "weapons/rocket1i.wav"), 1.0f, G->TRUE_);
	// self.currentammo = self.ammo_nails = self.ammo_nails - 1;
	t2 = E(G->self)->ammo_nails - 1.0f;
	QSETF(G->self, fld::ammo_nails, 793924, t2);
	QSETF(G->self, fld::currentammo, 793926, t2);
	// cu_offset = cu_VEC_ORIGIN;
	cu_offset = G->VEC_ORIGIN_;
	// if ( cu_mod( self.cu_cnt, 2 ) ) cu_offset_x = -2.5;
	t2 = qc::cu_mod(E(G->self)->cu_cnt, 2.0f) != 0.0f;
	if (QI(t2))
	{
		cu_offset.x = -2.5f;
		// else cu_offset_x = 2.5;
	}
	else
	{
		cu_offset.x = 2.5f;
		// cu_org = cu_W_SpikeOrigin(cu_offset);
	}
	cu_org = qc::cu_W_SpikeOrigin(cu_offset);
	// cu_launch_nail(cu_org, cu_dir * 1996);
	qc::cu_launch_nail(cu_org, cu_dir * 1996.0f);
	// self.cu_attack_finished += 0.09;
	QSETF(G->self, fld::cu_attack_finished, 793946, E(G->self)->cu_attack_finished + 0.0900000036f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_nails.qc:66
void cu_spike_unfatten ()
{
	QCPP_ENTERF(22113, 3);
	// void() cu_spike_unfatten = { self.movetype = cu_MOVETYPE_FLY; }
	QSETF(G->self, fld::movetype, 793949, G->AID_LAVA_NAILS_);
	QCPP_LEAVE(); return;
}

// copper/cu_w_nails.qc:69
void cu_W_FirePerforator ()
{
	QCPP_ENTERF(22114, 6);
	float t0;
	int cu_spike1, cu_spike2;
	glm::vec3 cu_offset = QV(77362); // (read before written on a path: the VM's slot)
	glm::vec3 v0, v1;
	// sound (self, cu_CHAN_WEAPON, "weapons/spike2.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
	// self.currentammo = self.ammo_nails = self.ammo_nails - 2;
	t0 = E(G->self)->ammo_nails - 2.0f;
	QSETF(G->self, fld::ammo_nails, 793960, t0);
	QSETF(G->self, fld::currentammo, 793962, t0);
	// if (cu_mod(self.cu_cnt, 4) == 0) cu_offset = '0 0 1.25';
	t0 = qc::cu_mod(E(G->self)->cu_cnt, 4.0f) == 0.0f;
	if (QI(t0))
	{
		cu_offset = glm::vec3(0.0f, 0.0f, 1.25f);
		// else if (cu_mod(self.cu_cnt, 4) == 1) cu_offset = '1 0 1';
	}
	else
	{
		t0 = qc::cu_mod(E(G->self)->cu_cnt, 4.0f) == 1.0f;
		if (QI(t0))
		{
			cu_offset = glm::vec3(1.0f, 0.0f, 1.0f);
			// else if (cu_mod(self.cu_cnt, 4) == 2) cu_offset = '1.25 0 0';
		}
		else
		{
			t0 = qc::cu_mod(E(G->self)->cu_cnt, 4.0f) == 2.0f;
			if (QI(t0))
			{
				cu_offset = glm::vec3(1.25f, 0.0f, 0.0f);
				// else if (cu_mod(self.cu_cnt, 4) == 3) cu_offset = '1 0 -1';
			}
			else
			{
				t0 = qc::cu_mod(E(G->self)->cu_cnt, 4.0f) == 3.0f;
				if (QI(t0))
				{
					cu_offset = glm::vec3(1.0f, 0.0f, -1.0f);
				}
				// cu_spike1 = cu_launch_nail(cu_W_SpikeOrigin(cu_offset), cu_W_SpikeDir(v_forward, 2) * (940 + random()*30));
			}
		}
	}
	QSETV(OFS_RETURN, qc::cu_W_SpikeOrigin(cu_offset));
	v0 = QV(OFS_RETURN);
	v1 = qc::cu_W_SpikeDir(G->v_forward, 2.0f);
	t0 = qbi::random() * 30.0f;
	cu_spike1 = qc::cu_launch_nail(v0, v1 * (940.0f + t0));
	// cu_spike2 = cu_launch_nail(cu_W_SpikeOrigin(-cu_offset), cu_W_SpikeDir(v_forward, 2) * (1020 + random()*30));
	QSETV(OFS_RETURN, qc::cu_W_SpikeOrigin(glm::vec3(0.0f, 0.0f, 0.0f) - cu_offset));
	v0 = QV(OFS_RETURN);
	v1 = qc::cu_W_SpikeDir(G->v_forward, 2.0f);
	t0 = qbi::random() * 30.0f;
	cu_spike2 = qc::cu_launch_nail(v0, v1 * (1020.0f + t0));
	// cu_spike1.think = cu_spike_unfatten;
	QSETI(cu_spike1, fld::think, 794021, G->cu_spike_unfatten);
	// cu_spike2.think = cu_spike_unfatten;
	QSETI(cu_spike2, fld::think, 794023, G->cu_spike_unfatten);
	// cu_spike1.nextthink = time + 0.25;
	QSETF(cu_spike1, fld::nextthink, 794026, G->time + 0.25f);
	// cu_spike2.nextthink = time + 0.3;
	QSETF(cu_spike2, fld::nextthink, 794029, G->time + 0.300000012f);
	// self.cu_attack_finished += 0.09;
	QSETF(G->self, fld::cu_attack_finished, 794033, E(G->self)->cu_attack_finished + 0.0900000036f);
	// if (cu_has_quad(self))
	t0 = qc::cu_has_quad(G->self) != 0.0f;
	if (QI(t0))
	{
		// cu_spike2.dmg = 18;
		QSETF(cu_spike2, fld::dmg, 794039, 18.0f);
		// cu_spike1.dmg = 18;
		QSETF(cu_spike1, fld::dmg, 794041, 18.0f);
		// cu_spike2.cu_buddy = cu_spike1;
		QSETI(cu_spike2, fld::cu_buddy, 794043, cu_spike1);
		// cu_spike1.cu_buddy = cu_spike2;
		QSETI(cu_spike1, fld::cu_buddy, 794045, cu_spike2);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_nails.qc:109
void cu_W_FireSpikes ()
{
	QCPP_ENTERF(22115, 3);
	// if (self.ammo_nails < 1 || (self.ammo_nails < 2 && !(self.items & cu_IT_NAILGUN)))
	if (E(G->self)->ammo_nails < 1.0f || (E(G->self)->ammo_nails < 2.0f && !(float)((int)E(G->self)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
	{
		// cu_W_SelectBestWeapon();
		qc::cu_W_SelectBestWeapon();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = time;
	QSETF(G->self, fld::cu_attack_finished, 794062, G->time);
	// if (self.ammo_nails >= 2 && self.weapon == cu_IT_SUPER_NAILGUN)
	if (E(G->self)->ammo_nails >= 2.0f && E(G->self)->weapon == G->FL_CLIENT_)
	{
		// cu_W_FirePerforator();
		qc::cu_W_FirePerforator();
		// else
		// cu_W_FireNailgun();
	}
	else
	{
		qc::cu_W_FireNailgun();
		// self.punchangle_x = -2;
	}
	QSETF(G->self, fld::punchangle_x, 794074, -2.0f);
	// self.cu_cnt = cu_cycle(self.cu_cnt,8);
	F(OFS_RETURN) = qc::cu_cycle(E(G->self)->cu_cnt, 8.0f);
	QSETF(G->self, fld::cu_cnt, 794079, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_w_nails.qc:130
float cu_CheckValidSpikeTouch ()
{
	QCPP_ENTERF(22116, 3);
	int t0;
	// if (other == self.owner) return cu_FALSE;
	if (G->other == E(G->self)->owner)
	{
		return QRET(0.0f);
	}
	// if (other.solid == cu_SOLID_TRIGGER) return cu_FALSE;
	if (E(G->other)->solid == G->TRUE_)
	{
		return QRET(0.0f);
	}
	// if (cu_CheckProjectilePassthru()) return cu_FALSE;
	t0 = QI(qc::cu_CheckProjectilePassthru() != 0.0f);
	if (t0)
	{
		return QRET(0.0f);
	}
	// if (pointcontents(self.origin) == cu_CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_w_nails.qc:146
void cu_spike_touch ()
{
	QCPP_ENTERF(22117, 1);
	float t0;
	// if (!cu_CheckValidSpikeTouch()) return;
	t0 = qc::cu_CheckValidSpikeTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.dmg)
	if (E(G->self)->dmg != 0.0f)
	{
		// if (other.takedamage)
		if (E(G->other)->takedamage != 0.0f)
		{
			// cu_spawn_touchblood (self.dmg);
			qc::cu_spawn_touchblood(E(G->self)->dmg);
			// cu_T_Damage (other, self, self.cu_trueowner, self.dmg);
			qc::cu_T_Damage(G->other, G->self, QI(QF(E(G->self)->cu_trueowner)), E(G->self)->dmg, 0.0f);
			// else
			// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
		}
		else
		{
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// switch(self.classname)
			t0 = QF(E(G->self)->classname);
			goto s794142;
			// WriteByte (cu_MSG_BROADCAST, cu_TE_WIZSPIKE); break;
s794126:
			QCPP_LOOP(3);
			qc::WriteByte(G->cVR_OffHand, G->AID_PLASMA_);
			goto s794149;
			// WriteByte (cu_MSG_BROADCAST, cu_TE_KNIGHTSPIKE); break;
s794130:
			QCPP_LOOP(3);
			qc::WriteByte(G->cVR_OffHand, G->FL_CLIENT_);
			goto s794149;
			// WriteByte(cu_MSG_BROADCAST, cu_TE_GUNSHOT); break;
s794134:
			QCPP_LOOP(3);
			qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
			goto s794149;
			// WriteByte (cu_MSG_BROADCAST, cu_TE_SPIKE);
			for (;;)
			{
				QCPP_LOOP(3);
				qc::WriteByte(G->cVR_OffHand, G->cVR_OffHand);
				// }
				break;
				// switch(self.classname)
s794142:
				if (QCPP_SEQ(QI(t0), QSTR(55223, "wizspike"))) goto s794126;
				if (QCPP_SEQ(QI(t0), QSTR(55222, "knightspike"))) goto s794130;
				if (QCPP_SEQ(QI(t0), QSTR(55220, "laser"))) goto s794134;
			}
			// WriteCoord (cu_MSG_BROADCAST, self.origin_x);
s794149:
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord (cu_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord (cu_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			// if (self.classname == "laser")
		}
		if (QCPP_SEQ(E(G->self)->classname, QSTR(55220, "laser")))
		{
			// sound (self, cu_CHAN_WEAPON, "enforcer/enfstop.wav", 1, cu_ATTN_STATIC);
			qc::sound(G->self, G->TRUE_, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// particle (self.origin, self.velocity*-0.01, 235, 15);
			QBUILTIN(qb::particle, E(G->self)->origin, E(G->self)->velocity * -0.00999999978f, 235.0f, 15.0f);
		}
		// if (self.cu_buddy)
	}
	if (E(G->self)->cu_buddy)
	{
		// self.cu_buddy.dmg = 0;
		QSETF(E(G->self)->cu_buddy, fld::dmg, 794177, 0.0f);
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_spawn_touchblood ()
{
	float *const qg = qcvm->globals;
	qc::cu_spawn_touchblood (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_W_SpikeOrigin ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_W_SpikeOrigin (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void cu_W_SpikeDir ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_W_SpikeDir (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void cu_W_FireNailgun ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_FireNailgun ();
	QCPP_DONEG();
}
void cu_spike_unfatten ()
{
	float *const qg = qcvm->globals;
	qc::cu_spike_unfatten ();
	QCPP_DONEG();
}
void cu_W_FirePerforator ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_FirePerforator ();
	QCPP_DONEG();
}
void cu_W_FireSpikes ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_FireSpikes ();
	QCPP_DONEG();
}
void cu_CheckValidSpikeTouch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckValidSpikeTouch ();
}
void cu_spike_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_spike_touch ();
	QCPP_DONEG();
}
} // namespace qct
