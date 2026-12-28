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
	if ((n <= 0.0f) || !qc::VR_Wound_Takes (t))
	{
		return;
	}
	glm::vec3 mid = (E (t)->absmin + E (t)->absmax) * 0.5f;
	glm::vec3 size = E (t)->absmax - E (t)->absmin;
	float reach = (qbi::max_ (size.x, size.y) * 0.5f) + 16.0f;
	float lying = E (t)->vr_corpse == 2.0f;
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		glm::vec3 at = mid;
		glm::vec3 dir = glm::vec3 (0.0f, 0.0f, -1.0f);
		if (lying || (qbi::random () < 0.25f))
		{
			at.x = mid.x + (((qbi::random () - 0.5f) * size.x) * 0.800000012f);
			at.y = mid.y + (((qbi::random () - 0.5f) * size.y) * 0.800000012f);
			at.z = E (t)->absmax.z + 16.0f;
		}
		else
		{
			float a = qbi::random () * 6.28318548f;
			dir.x = qbi::cos (a);
			dir.y = qbi::sin (a);
			dir.z = 0.0f;
			at = mid - (dir * reach);
			at.z = E (t)->absmin.z + (size.z * (0.150000006f + (0.75f * qbi::random ())));
		}
		bi::woundevent (t, at, dir, qk::QVR_WOUND_ZAP, 30.0f + (30.0f * qbi::random ()), 0.0f);
		G->vr_shock_burnt = G->vr_shock_burnt + 1.0f;
		i = i + 1.0f;
	}
}

// vr_shock.qc:62
void VR_Shock_Crackle (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shock_Crackle);
	float vol = qbi::cvar_hget (G->cvarh_vr_shock_sound);
	if (vol <= 0.0f || (G->time - E (t)->vr_shock_crackle) < 1.79999995f)
	{
		return;
	}
	t.set (&qfields::vr_shock_crackle, G->time);
	qc::sound (t, qk::CHAN_AUTO, qstr::misc_power_wav, qbi::min_ (1.0f, vol), qk::ATTN_NORM);
	game::dprint (qstr::shock, E (t)->classname, qstr::crackles_volume, qbi::min_ (1.0f, vol), qstr::nl);
}

// vr_shock.qc:74
void VR_Shock_Hit (Ent t, float xAlive, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shock_Hit);
	if (((!(float)((int)E (t)->flags & (int)qk::FL_MONSTER)) || E (t)->vr_gib || !qbi::cvar_hget (G->cvarh_vr_shock_death)) ||
	    (E (t)->health > 0.0f && !qbi::cvar_hget (G->cvarh_vr_shock_living)))
	{
		return;
	}
	float len = qbi::cvar_hget (G->cvarh_vr_shock_death_time);
	if (len <= 0.0f)
	{
		return;
	}
	if (xAlive && (E (t)->health <= 0.0f))
	{
		qc::VR_Shock_Burns (t, qbi::floor (qbi::cvar_hget (G->cvarh_vr_shock_burns)));
	}
	else
	{
		if ((!xAlive && qc::VR_Wound_Takes (t)) && qvne (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			xDir = qbi::normalize (xDir);
			bi::woundevent (t, xAt - (xDir * 8.0f), xDir, qk::QVR_WOUND_ZAP, 30.0f, 0.0f);
			G->vr_shock_burnt = G->vr_shock_burnt + 1.0f;
		}
	}
	t.set (&qfields::vr_shock_bolt, G->time);
	if (E (t)->health > 0.0f)
	{
		len = len * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_shock_living_time));
		if (len <= 0.0f)
		{
			return;
		}
	}
	bi::bodyshockdeath (t, len);
	G->vr_shock_sent = G->vr_shock_sent + 1.0f;
	t.set (&qfields::vr_shock_until, G->time + len);
	t.set (&qfields::vr_shock_len, len);
	if (E (t)->health <= 0.0f)
	{
		qc::VR_Shock_Crackle (t);
	}
}

// vr_shock.qc:120
void VR_Shock_Killed (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shock_Killed);
	if (((E (t)->vr_shock_until <= G->time) || !(float)((int)E (t)->flags & (int)qk::FL_MONSTER)) ||
	    !qbi::cvar_hget (G->cvarh_vr_shock_death))
	{
		return;
	}
	float left = (E (t)->vr_shock_bolt + qbi::cvar_hget (G->cvarh_vr_shock_death_time)) - G->time;
	if (left <= (E (t)->vr_shock_until - G->time))
	{
		return;
	}
	bi::bodyshockdeath (t, left);
	G->vr_shock_carried = G->vr_shock_carried + 1.0f;
	t.set (&qfields::vr_shock_until, G->time + left);
	// (= time + left - bolt)
	t.set (&qfields::vr_shock_len, qbi::cvar_hget (G->cvarh_vr_shock_death_time));
	qc::VR_Shock_Crackle (t);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
