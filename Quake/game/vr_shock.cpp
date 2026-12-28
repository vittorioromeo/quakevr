// vr_shock.cpp -- the game code of QuakeC's vr_shock.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "gview/vr_shock.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Shock_Burns = 4011;
constexpr int VR_Shock_Crackle = 4012;
constexpr int VR_Shock_Hit = 4013;
constexpr int VR_Shock_Killed = 4014;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm crackles_volume {58687}; // " crackles, volume "
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm shock {58686}; // "shock: "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_shock.qc:20
void VR_Shock_Burns (Ent t, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shock_Burns);
	float t12 = F (83985); // (read before written on a path: the VM's slot)
	float reach, lying, i, a, t0;
	glm::vec3 mid, size, at, dir;
	// if(n <= 0 || !VR_Wound_Takes(t))
	t0 = n <= 0.0f;
	if (!QI (t0))
	{
		t12 = !qc::VR_Wound_Takes (t);
	}
	if (t0 || t12)
	{
		// return;
		return;
	}
	// vector mid = (t.absmin + t.absmax) * 0.5;
	mid = (E (t)->absmin + E (t)->absmax) * 0.5f;
	// vector size = t.absmax - t.absmin;
	size = E (t)->absmax - E (t)->absmin;
	// float reach = max(size_x, size_y) * 0.5 + 16;
	t0 = qbi::max_ (size.x, size.y) * 0.5f;
	reach = t0 + 16.0f;
	// float lying = t.vr_corpse == 2;
	lying = E (t)->vr_corpse == 2.0f;
	// float i = 0;
	i = 0.0f;
	// while(i < n)
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// vector at = mid;
		at = mid;
		// vector dir = '0 0 -1';
		dir = glm::vec3 (0.0f, 0.0f, -1.0f);
		// if(lying || random() < 0.25)
		t0 = lying != 0.0f;
		if (!QI (t0))
		{
			t0 = qbi::random () < 0.25f;
		}
		if (lying || t0)
		{
			// at_x = mid_x + (random() - 0.5) * size_x * 0.8;
			t0 = qbi::random () - 0.5f;
			at.x = mid.x + ((t0 * size.x) * 0.800000012f);
			// at_y = mid_y + (random() - 0.5) * size_y * 0.8;
			t0 = qbi::random () - 0.5f;
			at.y = mid.y + ((t0 * size.y) * 0.800000012f);
			// at_z = t.absmax_z + 16;
			at.z = E (t)->absmax.z + 16.0f;
			// else
			// float a = random() * 6.2831853;
		}
		else
		{
			a = qbi::random () * 6.28318548f;
			// dir_x = cos(a);
			dir.x = qbi::cos (a);
			// dir_y = sin(a);
			dir.y = qbi::sin (a);
			// dir_z = 0;
			dir.z = 0.0f;
			// at = mid - dir * reach;
			at = mid - (dir * reach);
			// at_z = t.absmin_z + size_z * (0.15 + 0.75 * random());
			t0 = E (t)->absmin.z;
			t12 = 0.75f * qbi::random ();
			at.z = t0 + (size.z * (0.150000006f + t12));
			// woundevent(t, at, dir, QVR_WOUND_ZAP, 30 + 30 * random(), 0);
		}
		t0 = 30.0f * qbi::random ();
		bi::woundevent (t, at, dir, qk::QVR_WOUND_ZAP, 30.0f + t0, 0.0f);
		// vr_shock_burnt++;
		G->vr_shock_burnt = G->vr_shock_burnt + 1.0f;
		// i++;
		i = i + 1.0f;
	}
	// }
	// };
}

// vr_shock.qc:62
void VR_Shock_Crackle (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shock_Crackle);
	float vol;
	// float vol = cvar_hget(cvarh_vr_shock_sound);
	vol = qbi::cvar_hget (G->cvarh_vr_shock_sound);
	// if(vol <= 0 || time - t.vr_shock_crackle < 1.8)
	if (vol <= 0.0f || (G->time - E (t)->vr_shock_crackle) < 1.79999995f)
	{
		// return;
		return;
	}
	// t.vr_shock_crackle = time;
	t.set (&qfields::vr_shock_crackle, G->time);
	// sound(t, CHAN_AUTO, "misc/power.wav", min(1, vol), ATTN_NORM);
	qc::sound (t, qk::CHAN_AUTO, qstr::misc_power_wav, qbi::min_ (1.0f, vol), qk::ATTN_NORM);
	// dprint("shock: "); dprint(t.classname); dprint(" crackles, volume "); dprint(ftos(min(1, vol))); dprint("\n");
	game::dprint (qstr::shock, E (t)->classname, qstr::crackles_volume, qbi::min_ (1.0f, vol), qstr::nl);
	// };
}

// vr_shock.qc:74
void VR_Shock_Hit (Ent t, float xAlive, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shock_Hit);
	float len, t0, t1;
	// if(!(t.flags & FL_MONSTER) || t.vr_gib || !cvar_hget(cvarh_vr_shock_death) || (t.health > 0 && !cvar_hget(cvarh_vr_shock_living)))
	t1 = E (t)->vr_gib;
	t0 = (!(float)((int)E (t)->flags & (int)qk::FL_MONSTER)) || t1;
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_shock_death);
	}
	if ((t0 || t1) || (E (t)->health > 0.0f && !qbi::cvar_hget (G->cvarh_vr_shock_living)))
	{
		// return;
		return;
	}
	// float len = cvar_hget(cvarh_vr_shock_death_time);
	len = qbi::cvar_hget (G->cvarh_vr_shock_death_time);
	// if(len <= 0)
	if (len <= 0.0f)
	{
		// return;
		return;
	}
	// if(xAlive && t.health <= 0)
	t0 = xAlive != 0.0f;
	if (QI (t0))
	{
		t0 = E (t)->health <= 0.0f;
	}
	if (xAlive && t0)
	{
		// VR_Shock_Burns(t, floor(cvar_hget(cvarh_vr_shock_burns)));
		F (OFS_RETURN) = qbi::floor (qbi::cvar_hget (G->cvarh_vr_shock_burns));
		qc::VR_Shock_Burns (t, F (OFS_RETURN));
		// else if(!xAlive && VR_Wound_Takes(t) && xDir != '0 0 0')
	}
	else
	{
		t0 = !xAlive;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Wound_Takes (t);
		}
		if ((t0 && F (OFS_RETURN)) && qvne (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// xDir = normalize(xDir);
			xDir = qbi::normalize (xDir);
			// woundevent(t, xAt - xDir * 8, xDir, QVR_WOUND_ZAP, 30, 0);
			bi::woundevent (t, xAt - (xDir * 8.0f), xDir, qk::QVR_WOUND_ZAP, 30.0f, 0.0f);
			// vr_shock_burnt++;
			G->vr_shock_burnt = G->vr_shock_burnt + 1.0f;
		}
		// t.vr_shock_bolt = time;
	}
	t.set (&qfields::vr_shock_bolt, G->time);
	// if(t.health > 0)
	if (E (t)->health > 0.0f)
	{
		// len = len * max(0, cvar_hget(cvarh_vr_shock_living_time));
		len = len * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_shock_living_time));
		// if(len <= 0)
		if (len <= 0.0f)
		{
			// return;
			return;
		}
		// bodyshockdeath(t, len);
	}
	bi::bodyshockdeath (t, len);
	// vr_shock_sent++;
	G->vr_shock_sent = G->vr_shock_sent + 1.0f;
	// t.vr_shock_until = time + len;
	t.set (&qfields::vr_shock_until, G->time + len);
	// t.vr_shock_len = len;
	t.set (&qfields::vr_shock_len, len);
	// if(t.health <= 0)
	if (E (t)->health <= 0.0f)
	{
		// VR_Shock_Crackle(t);
		qc::VR_Shock_Crackle (t);
	}
	// };
}

// vr_shock.qc:120
void VR_Shock_Killed (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shock_Killed);
	float t1 = F (83985); // (read before written on a path: the VM's slot)
	float left, t0;
	// if(t.vr_shock_until <= time || !(t.flags & FL_MONSTER) || !cvar_hget(cvarh_vr_shock_death))
	t0 = E (t)->vr_shock_until <= G->time;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (t)->flags & (int)qk::FL_MONSTER);
	}
	if ((t0 || t1) || !qbi::cvar_hget (G->cvarh_vr_shock_death))
	{
		// return;
		return;
	}
	// float left = t.vr_shock_bolt + cvar_hget(cvarh_vr_shock_death_time) - time;
	t0 = E (t)->vr_shock_bolt;
	t0 = t0 + qbi::cvar_hget (G->cvarh_vr_shock_death_time);
	left = t0 - G->time;
	// if(left <= t.vr_shock_until - time)
	if (left <= (E (t)->vr_shock_until - G->time))
	{
		// return;
		return;
	}
	// bodyshockdeath(t, left);
	bi::bodyshockdeath (t, left);
	// vr_shock_carried++;
	G->vr_shock_carried = G->vr_shock_carried + 1.0f;
	// t.vr_shock_until = time + left;
	t.set (&qfields::vr_shock_until, G->time + left);
	// t.vr_shock_len = cvar_hget(cvarh_vr_shock_death_time); // (= time + left - bolt)
	t.set (&qfields::vr_shock_len, qbi::cvar_hget (G->cvarh_vr_shock_death_time));
	// VR_Shock_Crackle(t);
	qc::VR_Shock_Crackle (t);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Shock_Burns ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shock_Burns (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Shock_Crackle ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shock_Crackle (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Shock_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shock_Hit (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Shock_Killed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shock_Killed (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
