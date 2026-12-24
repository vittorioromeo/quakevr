// vr_adtankworn.cpp -- the game code of QuakeC's vr_adtankworn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_adtankworn.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	// if(!(m.flags & FL_MONSTER) || m.health <= 0 || !xBy || xBy == m || xBy == m.enemy || m.charmer == xBy)
	t0 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	if (!QI (t0))
	{
		t1 = E (m)->health <= 0.0f;
	}
	t0 = t0 || t1;
	t0 = t0 || QCPP_ENOT (xBy);
	t1 = xBy == m;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = xBy == E (m)->enemy;
	}
	if ((t0 || t1) || E (m)->charmer == xBy)
	{
		// return;
		return;
	}
	// VR_Provoke(m, xBy); // (combat.qc: as a hit on it would)
	qc::VR_Provoke (m, xBy);
	// vr_fueltank_worn_alerts++;
	G->vr_fueltank_worn_alerts = G->vr_fueltank_worn_alerts + 1.0f;
	// };
}

// vr_adtankworn.qc:39
void VR_FuelTank_WornPain (Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornPain);
	const Ent self = game::self ();
	// VR_FuelTank_Pain(attacker, damage);
	qc::VR_FuelTank_Pain (self, attacker, damage);
	// VR_FuelTank_WornAlert(self.owner, attacker);
	qc::VR_FuelTank_WornAlert (self->owner, attacker);
	// };
}

// vr_adtankworn.qc:45
void VR_FuelTank_WornThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornThink);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	int m;
	// entity m = self.owner;
	m = E (G->self)->owner.ofs ();
	// if(!VR_FuelTank_WornGun(self) || m.health <= 0 || !cvar_hget(cvarh_vr_adgun_tank_worn))
	t0 = QCPP_ENOT (qc::VR_FuelTank_WornGun (G->self));
	if (!QI (t0))
	{
		t1 = E (m)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_adgun_tank_worn);
	}
	if (t0 || t1)
	{
		// if(cvar_hget(cvarh_developer))
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("adgun: %s's worn tank goes (its gun gone or spent, or it died)\n", m.classname));
			bi::dprint (bi::sprintf (qstr::adgun_s_s_worn_tank_goes, E (m)->classname.bits ()));
		}
		// VR_FuelTank_Hush(self);
		qc::VR_FuelTank_Hush (G->self);
		// self.vr_fuellink = world;
		game::self ().set (&qfields::vr_fuellink, G->world);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(self.vr_fueltank_burstat && time >= self.vr_fueltank_burstat)
	t0 = E (G->self)->vr_fueltank_burstat;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (G->self)->vr_fueltank_burstat;
	}
	if (t0 && t1)
	{
		// VR_FuelTank_BurstNow(self, self.enemy); // (set off by a neighbour's burst, or its field's flames)
		qc::VR_FuelTank_BurstNow (G->self, Ent (QI (E (G->self)->enemy.bits ())));
		// return;
		return;
	}
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// A kind's own fit of its worn tank (the enforcer's, the ogre's): its cvars' handles.
struct TankFit
{
	float back, side, up, pitch, yaw, roll;
};

// The tank `t` by `fit`: `behind` a back's middle `mid` (`fw` its facing, `f`, `up`, `rt` its back's axes) and the fit's
// out, side and up from there, then its turn.
static void tankFitPlace (Ent t, const TankFit& fit, glm::vec3 mid, glm::vec3 fw, glm::vec3 f, glm::vec3 up, glm::vec3 rt, float behind)
{
	QCPP_VM ();
	const glm::vec3 at = mid - fw * (behind + qbi::cvar_hget (fit.back)) + rt * qbi::cvar_hget (fit.side) +
	                     up * qbi::cvar_hget (fit.up);
	bi::setorigin (t, at);
	glm::vec3 a = bi::vectoangles (f);
	a.x = a.x + qbi::cvar_hget (fit.pitch);
	a.y = a.y + qbi::cvar_hget (fit.yaw);
	a.z = a.z + qbi::cvar_hget (fit.roll);
	t.set (&qfields::angles, a);
}

// vr_adtankworn.qc:69
void VR_FuelTank_WornPlace (Ent t, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornPlace);
	float ok, side, out, t6, t7;
	glm::vec3 fw, lo, hi, up, f, rt, v0;
	// makevectors('0 1 0' * m.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (m)->angles.y);
	// vector fw = v_forward;
	fw = G->v_forward;
	// vector lo = (modelvertex(m, t.vr_tw_lo_x) + modelvertex(m, t.vr_tw_lo_y)) * 0.5;
	v0 = qc::modelvertex (m, E (t)->vr_tw_lo.x);
	v0 = v0 + qc::modelvertex (m, E (t)->vr_tw_lo.y);
	lo = v0 * 0.5f;
	// float ok = (trace_fraction > 0);
	ok = G->trace_fraction > 0.0f;
	// vector hi = (modelvertex(m, t.vr_tw_hi_x) + modelvertex(m, t.vr_tw_hi_y)) * 0.5;
	v0 = qc::modelvertex (m, E (t)->vr_tw_hi.x);
	v0 = v0 + qc::modelvertex (m, E (t)->vr_tw_hi.y);
	hi = v0 * 0.5f;
	// ok = (ok && trace_fraction > 0);
	ok = ok && (G->trace_fraction > 0.0f);
	// if(!ok)
	if (!QI (ok))
	{
		// lo = m.origin - fw * 10 + '0 0 5'; // (no such vertices: about a grunt's back)
		lo = (E (m)->origin - (fw * 10.0f)) + glm::vec3 (0.0f, 0.0f, 5.0f);
		// hi = lo + '0 0 10';
		hi = lo + glm::vec3 (0.0f, 0.0f, 10.0f);
	}
	// vector up = normalize(hi - lo);
	up = qbi::normalize (hi - lo);
	// if(up_z < 0.3)
	if (up.z < 0.300000012f)
	{
		// up = '0 0 1';
		up = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	// vector f = normalize(fw - up * (fw * up));
	f = qbi::normalize (fw - (up * qdot (fw, up)));
	// vector rt = [f_y * up_z - f_z * up_y, f_z * up_x - f_x * up_z, f_x * up_y - f_y * up_x]; // (f x up: its right)
	t6 = (f.y * up.z) - (f.z * up.y);
	t7 = (f.z * up.x) - (f.x * up.z);
	v0.x = t6;
	v0.y = t7;
	v0.z = (f.x * up.y) - (f.y * up.x);
	rt = v0;
	// float side = cvar_hget(cvarh_vr_adgun_tank_worn_side);
	side = qbi::cvar_hget (G->cvarh_vr_adgun_tank_worn_side);
	// float out = cvar_hget(cvarh_vr_adgun_tank_worn_back);
	out = qbi::cvar_hget (G->cvarh_vr_adgun_tank_worn_back);
	// setorigin(t, (lo + hi) * 0.5 - fw * (0.06 * VRMetersToUnits() + 1 + out) + rt * side);
	v0 = (lo + hi) * 0.5f;
	t6 = 0.0599999987f * qc::VRMetersToUnits ();
	if (E (m)->vr_ag_kind == G->TRUE_) // (VR_AM_ENFORCER: enftank)
	{
		qc::VR_FuelTank_EnforcerPlace (t, m, v0, fw, f, up, rt, t6 + 1.0f);
		return;
	}
	if (E (m)->vr_ag_kind == armed::ogre) // (its own set, Worn Backpacks > Ogres: Fuel Tank: on its back, beside its pack)
	{
		const TankFit fit {G->cvarh_vr_adgun_tank_worn_ogre_back,
		                   G->cvarh_vr_adgun_tank_worn_ogre_side,
		                   G->cvarh_vr_adgun_tank_worn_ogre_up,
		                   G->cvarh_vr_adgun_tank_worn_ogre_pitch,
		                   G->cvarh_vr_adgun_tank_worn_ogre_yaw,
		                   G->cvarh_vr_adgun_tank_worn_ogre_roll};
		tankFitPlace (t, fit, v0, fw, f, up, rt, t6 + 1.0f);
		return;
	}
	v0 = v0 - (fw * ((t6 + 1.0f) + out));
	bi::setorigin (t, v0 + (rt * side));
	// t.angles = vectoangles(f); // (an alias model: its pitch as vectoangles gives it; its up then along the back)
	t.set (&qfields::angles, bi::vectoangles (f));
	// };
}

// The enforcer's worn tank (enftank; C++ only): its own set (Worn Backpacks > Enforcers: Fuel Tank) in place of the
// shared side and out. From its closed back's middle `mid` (`fw` its facing, `f`, `up`, `rt` its back's axes): while it
// wears its pack, out past the pack's back (the pack its own entity since enfpack: the tank on it, not in it), else
// `standoff` off its back as the other kinds' tanks; then its tunables' turn.
void VR_FuelTank_EnforcerPlace (Ent t, Ent m, glm::vec3 mid, glm::vec3 fw, glm::vec3 f, glm::vec3 up, glm::vec3 rt, float standoff)
{
	QCPP_VM ();
	float behind = standoff;
	const Ent pk = E (m)->vr_wp_pack;
	if (pk.bits () && E (pk)->vr_wp_state == G->TRUE_ && !E (pk)->vr_wp_baked) // (VR_WP_WORN)
	{
		// The pack's back face behind the back's middle (its origin's depth, then its model's back half at its size),
		// the tank's own front half beyond it, and half a unit between.
		const float packBack = qdot (mid - E (pk)->origin, fw) - bi::modelbounds (pk, 0.0f).x * qc::VR_WP_Scale (pk);
		behind = qbi::max_ (standoff, packBack + E (t)->maxs.x + 0.5f);
	}
	const TankFit fit {G->cvarh_vr_adgun_tank_worn_enforcer_back,
	                   G->cvarh_vr_adgun_tank_worn_enforcer_side,
	                   G->cvarh_vr_adgun_tank_worn_enforcer_up,
	                   G->cvarh_vr_adgun_tank_worn_enforcer_pitch,
	                   G->cvarh_vr_adgun_tank_worn_enforcer_yaw,
	                   G->cvarh_vr_adgun_tank_worn_enforcer_roll};
	tankFitPlace (t, fit, mid, fw, f, up, rt, behind);
}

// vr_adtankworn.qc:98
Ent VR_FuelTank_WornMake (Ent p, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornMake);
	float hp;
	int t, ternary, t0;
	glm::vec3 v0;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "vr_fueltank_worn";
	Ent (t).set (&qfields::classname, qstr::vr_fueltank_worn);
	// t.netname = "fuel tank";
	Ent (t).set (&qfields::netname, qstr::fuel_tank);
	// t.movetype = MOVETYPE_NOCLIP; // (placed each frame; not NONE: Killed then skips .enemy, who burst it)
	Ent (t).set (&qfields::movetype, G->FL_CLIENT_);
	// t.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (t).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// setmodel(t, p.weapon == WID_ADPYRO ? "progs/vr_fueltank.mdl#6" : "progs/vr_fueltank.mdl#7");
	if (E (p)->weapon == 26.0f)
	{
		ternary = qstr::progs_vr_fueltank_mdl_6.id ();
	}
	else
	{
		ternary = qstr::progs_vr_fueltank_mdl_7.id ();
	}
	bi::setmodel (Ent (t), Str (ternary));
	// setsize(t, modelbounds(t, 0), modelbounds(t, 1));
	v0 = bi::modelbounds (Ent (t), 0.0f);
	bi::setsize (Ent (t), v0, bi::modelbounds (Ent (t), 1.0f));
	// t.owner = m; // (its wearer's shots and moves pass it)
	Ent (t).set (&qfields::owner, m);
	// t.vr_fuellink = p;
	Ent (t).set (&qfields::vr_fuellink, p);
	// p.vr_fuellink = t;
	p.set (&qfields::vr_fuellink, Ent (t));
	// VR_AM_Row(m.vr_ag_kind);
	qc::VR_AM_Row (E (m)->vr_ag_kind);
	// t.vr_tw_lo = vr_am_back_lo;
	Ent (t).set (&qfields::vr_tw_lo, G->vr_am_back_lo);
	// t.vr_tw_hi = vr_am_back_hi;
	Ent (t).set (&qfields::vr_tw_hi, G->vr_am_back_hi);
	// t.touch = SUB_Null;
	Ent (t).set (&qfields::touch, G->SUB_Null);
	// t.think = VR_FuelTank_WornThink;
	Ent (t).set (&qfields::think, G->VR_FuelTank_WornThink);
	// t.nextthink = time + 0.05;
	Ent (t).set (&qfields::nextthink, G->time + 0.0500000007f);
	// float hp = cvar_hget(cvarh_vr_adgun_tank_health);
	hp = qbi::cvar_hget (G->cvarh_vr_adgun_tank_health);
	// if(hp > 0)
	if (hp > 0.0f)
	{
		// t.takedamage = DAMAGE_YES;
		Ent (t).set (&qfields::takedamage, G->TRUE_);
		// t.health = hp;
		Ent (t).set (&qfields::health, hp);
		// t.max_health = hp;
		Ent (t).set (&qfields::max_health, hp);
		// t.th_die = VR_FuelTank_Burst;
		Ent (t).set (&qfields::th_die, G->VR_FuelTank_Burst);
		// t.th_pain = VR_FuelTank_WornPain;
		Ent (t).set (&qfields::th_pain, G->VR_FuelTank_WornPain);
	}
	// vr_fueltank_worn_made++;
	G->vr_fueltank_worn_made = G->vr_fueltank_worn_made + 1.0f;
	// if(cvar_hget(cvarh_developer))
	t0 = QI (qbi::cvar_hget (G->cvarh_developer) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("adgun: %s wears %s's tank\n", m.classname, p.netname));
		bi::dprint (bi::sprintf (qstr::adgun_s_wears_s_s_tank, E (m)->classname.bits (), E (p)->netname.bits ()));
	}
	// return t;
	return Ent (t);
}

// vr_adtankworn.qc:134
void VR_FuelTank_Wear (Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Wear);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	int m, t;
	bool t0;
	// entity m = xProp.owner;
	m = E (xProp)->owner.ofs ();
	// if(!cvar_hget(cvarh_vr_adgun_tank_worn) || !VR_FuelTank_Fuelled(xProp.weapon) || (xProp.weaponflags & QVR_WPNFLAG_TANK_BURST) ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_adgun_tank_worn);
	if (!t0)
	{
		t1 = !qc::VR_FuelTank_Fuelled (E (xProp)->weapon);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = (float)((int)E (xProp)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		// m.vr_ag_prop != xProp || m.health <= 0)
		t1 = E (m)->vr_ag_prop != xProp;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = E (m)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// return; // (a tank it had goes by its own think)
		return;
	}
	// entity t = xProp.vr_fuellink;
	t = E (xProp)->vr_fuellink.ofs ();
	// if(!t || t.classname != "vr_fueltank_worn" || t.vr_fuellink != xProp || !t.modelindex)
	t0 = QCPP_ENOT (t);
	if (!t0)
	{
		t1 = QCPP_SNE (E (t)->classname, qstr::vr_fueltank_worn);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = E (t)->vr_fuellink != xProp;
	}
	if ((t0 || t1) || !E (t)->modelindex)
	{
		// t = VR_FuelTank_WornMake(xProp, m);
		t = qc::VR_FuelTank_WornMake (xProp, Ent (m)).ofs ();
	}
	// VR_FuelTank_WornPlace(t, m);
	qc::VR_FuelTank_WornPlace (Ent (t), Ent (m));
	// };
}

// vr_adtankworn.qc:152
Ent VR_FuelTank_TestWearer (Ent p, float xWid, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_TestWearer);
	int oldself, g_;
	glm::vec3 fw;
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// vector fw = v_forward;
	fw = G->v_forward;
	// traceline(p.origin, p.origin + fw * xDist, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * xDist), G->TRUE_, p);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, trace_endpos - fw * 24);
	bi::setorigin (G->self, G->trace_endpos - (fw * 24.0f));
	// self.angles_y = p.angles_y; // (its back to you)
	QSETF (G->self, fld::angles_y, 697642, E (p)->angles.y);
	// self.weapon = xWid;
	game::self ().set (&qfields::weapon, xWid);
	// VR_AM_Spawn(VR_AM_GRUNT);
	qc::VR_AM_Spawn (G->cVR_OffHand);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_adtankworn.qc:169
Ent VR_FuelTank_TestWorn (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_TestWorn);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	int best, t;
	bool t0;
	// entity best = world;
	best = G->world.ofs ();
	// for(entity t = find(world, classname, "vr_fueltank_worn"); t; t = find(t, classname, "vr_fueltank_worn"))
	t = bi::find (G->world, fld::classname, qstr::vr_fueltank_worn).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(!best || vlen(t.origin - p.origin) < vlen(best.origin - p.origin))
		t0 = QCPP_ENOT (best);
		if (!t0)
		{
			t1 = qbi::vlen (E (t)->origin - E (p)->origin);
			t1 = t1 < qbi::vlen (E (best)->origin - E (p)->origin);
		}
		if (t0 || t1)
		{
			// best = t;
			best = t;
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::vr_fueltank_worn).ofs ();
	}
	// return best;
	return Ent (best);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FuelTank_WornAlert ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_WornAlert (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FuelTank_WornPain ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_WornPain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FuelTank_WornThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_WornThink ();
	QCPP_DONEG ();
}
void VR_FuelTank_WornPlace ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_WornPlace (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FuelTank_WornMake ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FuelTank_WornMake (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1))).ofs ();
}
void VR_FuelTank_Wear ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_Wear (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FuelTank_TestWearer ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FuelTank_TestWearer (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_FuelTank_TestWorn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FuelTank_TestWorn (Ent (I (OFS_PARM0))).ofs ();
}
} // namespace qct
