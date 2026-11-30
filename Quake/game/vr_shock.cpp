// vr_shock.cpp -- the game code of QuakeC's vr_shock.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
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
constexpr int vr_shock_crackle = 2667;
constexpr int vr_shock_bolt = 2669;
constexpr int vr_shock_until = 2666;
constexpr int vr_shock_len = 2668;
} // namespace fld
namespace qb
{
constexpr int woundevent = 68;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int bodyshockdeath = 320;
} // namespace qb
} // namespace

namespace qc
{

// vr_shock.qc:20
void VR_Shock_Burns (int t, float n)
{
	QCPP_ENTERF(4011, 2);
	float t12 = F(83985); // (read before written on a path: the VM's slot)
	float reach, lying, i, a, t0;
	glm::vec3 mid, size, at, dir;
	// if(n <= 0 || !VR_Wound_Takes(t))
	t0 = n <= 0.0f;
	if (!QI(t0))
	{
		t12 = !qc::VR_Wound_Takes(t);
	}
	if (t0 || t12)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vector mid = (t.absmin + t.absmax) * 0.5;
	mid = (E(t)->absmin + E(t)->absmax) * 0.5f;
	// vector size = t.absmax - t.absmin;
	size = E(t)->absmax - E(t)->absmin;
	// float reach = max(size_x, size_y) * 0.5 + 16;
	t0 = qbi::max_(size.x, size.y) * 0.5f;
	reach = t0 + 16.0f;
	// float lying = t.vr_corpse == 2;
	lying = E(t)->vr_corpse == 2.0f;
	// float i = 0;
	i = 0.0f;
	// while(i < n)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// vector at = mid;
		at = mid;
		// vector dir = '0 0 -1';
		dir = glm::vec3(0.0f, 0.0f, -1.0f);
		// if(lying || random() < 0.25)
		t0 = lying != 0.0f;
		if (!QI(t0))
		{
			t0 = qbi::random() < 0.25f;
		}
		if (lying || t0)
		{
			// at_x = mid_x + (random() - 0.5) * size_x * 0.8;
			t0 = qbi::random() - 0.5f;
			at.x = mid.x + ((t0 * size.x) * 0.800000012f);
			// at_y = mid_y + (random() - 0.5) * size_y * 0.8;
			t0 = qbi::random() - 0.5f;
			at.y = mid.y + ((t0 * size.y) * 0.800000012f);
			// at_z = t.absmax_z + 16;
			at.z = E(t)->absmax.z + 16.0f;
			// else
			// float a = random() * 6.2831853;
		}
		else
		{
			a = qbi::random() * 6.28318548f;
			// dir_x = cos(a);
			dir.x = qbi::cos(a);
			// dir_y = sin(a);
			dir.y = qbi::sin(a);
			// dir_z = 0;
			dir.z = 0.0f;
			// at = mid - dir * reach;
			at = mid - (dir * reach);
			// at_z = t.absmin_z + size_z * (0.15 + 0.75 * random());
			t0 = E(t)->absmin.z;
			t12 = 0.75f * qbi::random();
			at.z = t0 + (size.z * (0.150000006f + t12));
			// woundevent(t, at, dir, QVR_WOUND_ZAP, 30 + 30 * random(), 0);
		}
		t0 = 30.0f * qbi::random();
		QBUILTIN(qb::woundevent, t, at, dir, G->QVR_HS_RIGHT_HIP_HOLSTER_, 30.0f + t0, 0.0f);
		// vr_shock_burnt++;
		G->vr_shock_burnt = G->vr_shock_burnt + 1.0f;
		// i++;
		i = i + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_shock.qc:62
void VR_Shock_Crackle (int t)
{
	QCPP_ENTERF(4012, 2);
	float vol;
	// float vol = cvar_hget(cvarh_vr_shock_sound);
	vol = qbi::cvar_hget(G->cvarh_vr_shock_sound);
	// if(vol <= 0 || time - t.vr_shock_crackle < 1.8)
	if (vol <= 0.0f || (G->time - E(t)->vr_shock_crackle) < 1.79999995f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// t.vr_shock_crackle = time;
	QSETF(t, fld::vr_shock_crackle, 271847, G->time);
	// sound(t, CHAN_AUTO, "misc/power.wav", min(1, vol), ATTN_NORM);
	F(OFS_RETURN) = qbi::min_(1.0f, vol);
	qc::sound(t, G->cVR_OffHand, QSTR(55499, "misc/power.wav"), F(OFS_RETURN), G->TRUE_);
	// dprint("shock: "); dprint(t.classname); dprint(" crackles, volume "); dprint(ftos(min(1, vol))); dprint("\n");
	QBUILTIN(qb::dprint, QSTR(58686, "shock: "));
	QBUILTIN(qb::dprint, QF(E(t)->classname));
	QBUILTIN(qb::dprint, QSTR(58687, " crackles, volume "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::min_(1.0f, vol)));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// };
	QCPP_LEAVE(); return;
}

// vr_shock.qc:74
void VR_Shock_Hit (int t, float xAlive, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_ENTERF(4013, 6);
	float len, t0, t1;
	// if(!(t.flags & FL_MONSTER) || t.vr_gib || !cvar_hget(cvarh_vr_shock_death) || (t.health > 0 && !cvar_hget(cvarh_vr_shock_living)))
	t1 = E(t)->vr_gib;
	t0 = (!(float)((int)E(t)->flags & (int)G->FL_MONSTER_)) || t1;
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_shock_death);
	}
	if ((t0 || t1) || (E(t)->health > 0.0f && !qbi::cvar_hget(G->cvarh_vr_shock_living)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float len = cvar_hget(cvarh_vr_shock_death_time);
	len = qbi::cvar_hget(G->cvarh_vr_shock_death_time);
	// if(len <= 0)
	if (len <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xAlive && t.health <= 0)
	t0 = xAlive != 0.0f;
	if (QI(t0))
	{
		t0 = E(t)->health <= 0.0f;
	}
	if (xAlive && t0)
	{
		// VR_Shock_Burns(t, floor(cvar_hget(cvarh_vr_shock_burns)));
		F(OFS_RETURN) = qbi::floor(qbi::cvar_hget(G->cvarh_vr_shock_burns));
		qc::VR_Shock_Burns(t, F(OFS_RETURN));
		// else if(!xAlive && VR_Wound_Takes(t) && xDir != '0 0 0')
	}
	else
	{
		t0 = !xAlive;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Wound_Takes(t);
		}
		if ((t0 && F(OFS_RETURN)) && qvne(xDir, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// xDir = normalize(xDir);
			xDir = qbi::normalize(xDir);
			// woundevent(t, xAt - xDir * 8, xDir, QVR_WOUND_ZAP, 30, 0);
			QBUILTIN(qb::woundevent, t, xAt - (xDir * 8.0f), xDir, G->QVR_HS_RIGHT_HIP_HOLSTER_, 30.0f, 0.0f);
			// vr_shock_burnt++;
			G->vr_shock_burnt = G->vr_shock_burnt + 1.0f;
		}
		// t.vr_shock_bolt = time;
	}
	QSETF(t, fld::vr_shock_bolt, 271936, G->time);
	// if(t.health > 0)
	if (E(t)->health > 0.0f)
	{
		// len = len * max(0, cvar_hget(cvarh_vr_shock_living_time));
		len = len * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_shock_living_time));
		// if(len <= 0)
		if (len <= 0.0f)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// bodyshockdeath(t, len);
	}
	QBUILTIN(qb::bodyshockdeath, t, len);
	// vr_shock_sent++;
	G->vr_shock_sent = G->vr_shock_sent + 1.0f;
	// t.vr_shock_until = time + len;
	QSETF(t, fld::vr_shock_until, 271955, G->time + len);
	// t.vr_shock_len = len;
	QSETF(t, fld::vr_shock_len, 271957, len);
	// if(t.health <= 0)
	if (E(t)->health <= 0.0f)
	{
		// VR_Shock_Crackle(t);
		qc::VR_Shock_Crackle(t);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_shock.qc:120
void VR_Shock_Killed (int t)
{
	QCPP_ENTERF(4014, 3);
	float t1 = F(83985); // (read before written on a path: the VM's slot)
	float left, t0;
	// if(t.vr_shock_until <= time || !(t.flags & FL_MONSTER) || !cvar_hget(cvarh_vr_shock_death))
	t0 = E(t)->vr_shock_until <= G->time;
	if (!QI(t0))
	{
		t1 = !(float)((int)E(t)->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 || t1) || !qbi::cvar_hget(G->cvarh_vr_shock_death))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float left = t.vr_shock_bolt + cvar_hget(cvarh_vr_shock_death_time) - time;
	t0 = E(t)->vr_shock_bolt;
	t0 = t0 + qbi::cvar_hget(G->cvarh_vr_shock_death_time);
	left = t0 - G->time;
	// if(left <= t.vr_shock_until - time)
	if (left <= (E(t)->vr_shock_until - G->time))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// bodyshockdeath(t, left);
	QBUILTIN(qb::bodyshockdeath, t, left);
	// vr_shock_carried++;
	G->vr_shock_carried = G->vr_shock_carried + 1.0f;
	// t.vr_shock_until = time + left;
	QSETF(t, fld::vr_shock_until, 271994, G->time + left);
	// t.vr_shock_len = cvar_hget(cvarh_vr_shock_death_time); // (= time + left - bolt)
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_shock_death_time);
	QSETF(t, fld::vr_shock_len, 271998, F(OFS_RETURN));
	// VR_Shock_Crackle(t);
	qc::VR_Shock_Crackle(t);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Shock_Burns ()
{
	float *const qg = qcvm->globals;
	qc::VR_Shock_Burns (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Shock_Crackle ()
{
	float *const qg = qcvm->globals;
	qc::VR_Shock_Crackle (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Shock_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_Shock_Hit (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Shock_Killed ()
{
	float *const qg = qcvm->globals;
	qc::VR_Shock_Killed (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
