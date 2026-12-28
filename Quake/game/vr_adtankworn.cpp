// vr_adtankworn.cpp -- the game code of QuakeC's vr_adtankworn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_adtankworn.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_adtank_hosted.hpp"
#include "vr_armedkinds.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FuelTank_WornAlert = 20757;
constexpr int VR_FuelTank_WornPain = 20758;
constexpr int VR_FuelTank_WornThink = 20759;
constexpr int VR_FuelTank_WornPlace = 20760;
constexpr int VR_FuelTank_WornMake = 20761;
constexpr int VR_FuelTank_Wear = 20762;
constexpr int VR_FuelTank_TestWearer = 20763;
constexpr int VR_FuelTank_TestWorn = 20764;
constexpr int SUB_Null = 879;
constexpr int VR_FuelTank_Burst = 19645;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm adgun_s_s_worn_tank_goes {72403}; // "adgun: %s's worn tank goes (its gun gone or spent, or it ..."
constexpr game::StrImm adgun_s_wears_s_s_tank {72404}; // "adgun: %s wears %s's tank\n"
constexpr game::StrImm fuel_tank {70616}; // "fuel tank"
constexpr game::StrImm progs_vr_fueltank_mdl_6 {70617}; // "progs/vr_fueltank.mdl#6"
constexpr game::StrImm progs_vr_fueltank_mdl_7 {70618}; // "progs/vr_fueltank.mdl#7"
constexpr game::StrImm vr_fueltank_worn {55117}; // "vr_fueltank_worn"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_adtankworn.qc:28
void VR_FuelTank_WornAlert (Ent m, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornAlert);
	if ((!(float)((int)E (m)->flags & (int)qk::FL_MONSTER) || (E (m)->health <= 0.0f) || QCPP_ENOT (xBy) ||
	     (xBy == m) || (xBy == E (m)->enemy)) ||
	    E (m)->charmer == xBy)
	{
		return;
	}
	// (combat.qc: as a hit on it would)
	qc::VR_Provoke (m, xBy);
	G->vr_fueltank_worn_alerts = G->vr_fueltank_worn_alerts + 1.0f;
}

// vr_adtankworn.qc:39
void VR_FuelTank_WornPain (Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornPain);
	const Ent self = game::self ();
	qc::VR_FuelTank_Pain (self, attacker, damage);
	qc::VR_FuelTank_WornAlert (self->owner, attacker);
}

// vr_adtankworn.qc:45
void VR_FuelTank_WornThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornThink);
	int m = E (G->self)->owner.ofs ();
	if (QCPP_ENOT (qc::VR_FuelTank_WornGun (G->self)) || (E (m)->health <= 0.0f) ||
	    !qbi::cvar_hget (G->cvarh_vr_adgun_tank_worn))
	{
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::adgun_s_s_worn_tank_goes, E (m)->classname.bits ()));
		}
		qc::VR_FuelTank_Hush (G->self);
		game::self ().set (&qfields::vr_fuellink, G->world);
		bi::remove (G->self);
		return;
	}
	if (E (G->self)->vr_fueltank_burstat && (G->time >= E (G->self)->vr_fueltank_burstat))
	{
		// (set off by a neighbour's burst, or its field's flames)
		qc::VR_FuelTank_BurstNow (G->self, Ent (QI (E (G->self)->enemy.bits ())));
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// vr_adtankworn.qc:69 (agpose: the engine's place on its chest bone as its body is drawn: qvr::adtank::wornPlace)
void VR_FuelTank_WornPlace (Ent t, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornPlace);
	// (the pack its own entity since enfpack: the tank on it, not in it)
	const Ent pk = E (m)->vr_wp_pack;
	const bool packed = pk.bits () && E (pk)->vr_wp_state == 1.0f && !E (pk)->vr_wp_baked; // (VR_WP_WORN)
	glm::vec3 at (0.0f), turn (0.0f);
	if (!qvr::adtank::wornPlace (t.ed (), m.ed (), E (t)->vr_tw_lo, E (t)->vr_tw_hi, packed, at, turn))
	{
		// (no rig for it: about a grunt's back)
		bi::makevectors (glm::vec3 (0.0f, E (m)->angles.y, 0.0f));
		at = E (m)->origin - G->v_forward * 14.0f + glm::vec3 (0.0f, 0.0f, 10.0f);
		turn = glm::vec3 (0.0f, E (m)->angles.y, 0.0f);
	}
	bi::setorigin (t, at);
	t.set (&qfields::angles, turn);
}

// vr_adtankworn.qc:98
Ent VR_FuelTank_WornMake (Ent p, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornMake);
	int ternary;
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::vr_fueltank_worn);
	Ent (t).set (&qfields::netname, qstr::fuel_tank);
	// (placed each frame; not NONE: Killed then skips .enemy, who burst it)
	Ent (t).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	Ent (t).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	if (E (p)->weapon == WID_ADPYRO)
	{
		ternary = qstr::progs_vr_fueltank_mdl_6.id ();
	}
	else
	{
		ternary = qstr::progs_vr_fueltank_mdl_7.id ();
	}
	bi::setmodel (Ent (t), Str (ternary));
	glm::vec3 v0 = bi::modelbounds (Ent (t), 0.0f);
	bi::setsize (Ent (t), v0, bi::modelbounds (Ent (t), 1.0f));
	// (its wearer's shots and moves pass it)
	Ent (t).set (&qfields::owner, m);
	Ent (t).set (&qfields::vr_fuellink, p);
	p.set (&qfields::vr_fuellink, Ent (t));
	qc::VR_AM_Row (E (m)->vr_ag_kind);
	Ent (t).set (&qfields::vr_tw_lo, G->vr_am_back_lo);
	Ent (t).set (&qfields::vr_tw_hi, G->vr_am_back_hi);
	Ent (t).set (&qfields::touch, game::Fn (fnum::SUB_Null));
	Ent (t).set (&qfields::think, game::Fn (fnum::VR_FuelTank_WornThink));
	Ent (t).set (&qfields::nextthink, G->time + 0.0500000007f);
	float hp = qbi::cvar_hget (G->cvarh_vr_adgun_tank_health);
	if (hp > 0.0f)
	{
		Ent (t).set (&qfields::takedamage, qk::DAMAGE_YES);
		Ent (t).set (&qfields::health, hp);
		Ent (t).set (&qfields::max_health, hp);
		Ent (t).set (&qfields::th_die, game::Fn (fnum::VR_FuelTank_Burst));
		Ent (t).set (&qfields::th_pain, game::Fn (fnum::VR_FuelTank_WornPain));
	}
	G->vr_fueltank_worn_made = G->vr_fueltank_worn_made + 1.0f;
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::adgun_s_wears_s_s_tank, E (m)->classname.bits (), E (p)->netname.bits ()));
	}
	return Ent (t);
}

// vr_adtankworn.qc:134
void VR_FuelTank_Wear (Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Wear);
	int m = E (xProp)->owner.ofs ();
	if (!qbi::cvar_hget (G->cvarh_vr_adgun_tank_worn) || !qc::VR_FuelTank_Fuelled (E (xProp)->weapon) ||
	    (float)((int)E (xProp)->weaponflags & (int)qk::QVR_WPNFLAG_TANK_BURST) || (E (m)->vr_ag_prop != xProp) ||
	    (E (m)->health <= 0.0f))
	{
		// (a tank it had goes by its own think)
		return;
	}
	int t = E (xProp)->vr_fuellink.ofs ();
	if ((QCPP_ENOT (t) || QCPP_SNE (E (t)->classname, qstr::vr_fueltank_worn) || (E (t)->vr_fuellink != xProp)) ||
	    !E (t)->modelindex)
	{
		t = qc::VR_FuelTank_WornMake (xProp, Ent (m)).ofs ();
	}
	qc::VR_FuelTank_WornPlace (Ent (t), Ent (m));
}

// vr_adtankworn.qc:152
Ent VR_FuelTank_TestWearer (Ent p, float xWid, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_TestWearer);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	glm::vec3 fw = G->v_forward;
	bi::traceline (E (p)->origin, E (p)->origin + (fw * xDist), 1.0f, p);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, G->trace_endpos - (fw * 24.0f));
	// (its back to you)
	QSETF (G->self, fld::angles_y, 697642, E (p)->angles.y);
	game::self ().set (&qfields::weapon, xWid);
	qc::VR_AM_Spawn (qk::VR_AM_GRUNT);
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_adtankworn.qc:169
Ent VR_FuelTank_TestWorn (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_TestWorn);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	int best = G->world.ofs ();
	int t = bi::find (G->world, fld::classname, qstr::vr_fueltank_worn).ofs ();
	while (frame.turn () && t)
	{
		bool t0 = QCPP_ENOT (best);
		if (!t0)
		{
			t1 = qbi::vlen (E (t)->origin - E (p)->origin);
			t1 = t1 < qbi::vlen (E (best)->origin - E (p)->origin);
		}
		if (t0 || t1)
		{
			best = t;
		}
		t = bi::find (Ent (t), fld::classname, qstr::vr_fueltank_worn).ofs ();
	}
	return Ent (best);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
