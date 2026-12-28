// vr_hotblade.cpp -- the game code of QuakeC's vr_hotblade.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_connection.hpp"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_melee.h"
#include "decls/vr_carry.h"
#include "gview/vr_hotblade.h"
#include "../vr/vr_axestick.hpp"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int mh_cp = 6534;
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_HotBlade_Heatable = 3987;
constexpr int VR_HotBlade_BuildUp = 3988;
constexpr int VR_HotBlade_IsHot = 3989;
constexpr int VR_HotBlade_Glow = 3990;
constexpr int VR_HotBlade_HotIn = 3991;
constexpr int VR_HotBlade_Extra = 3992;
constexpr int VR_HotBlade_Struck = 3993;
constexpr int VR_HotBlade_ThingHot = 3994;
constexpr int VR_HotBlade_ThrownExtra = 3995;
constexpr int VR_HotBlade_ThrownStruck = 3996;
constexpr int VR_HotBlade_FireAt = 3997;
constexpr int VR_HotBlade_Heat = 3998;
constexpr int VR_HotBlade_Lying = 3999;
constexpr int VR_HotBlade_Cool = 4000;
constexpr int VR_HotBlade_HandTick = 4001;
constexpr int VR_HotBlade_Level = 4002;
constexpr int VR_HotBlade_Hud = 4003;
constexpr int VR_HotBlade_Frame = 4004;
constexpr int VR_HotBlade_Desc = 4005;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_corpse {58543}; // "a corpse"
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hotblade_a_lying_weapon_g_quenched {58657}; // "hotblade: a lying weapon %g quenched\n"
constexpr game::StrImm hotblade_a_thrown_weapon_g_struck {58656}; // "hotblade: a thrown weapon %g struck %s (%s): set on fire\n"
constexpr game::StrImm hotblade_hand_g_struck_s_s {58655}; // "hotblade: hand %g struck %s (%s): set on fire\n"
constexpr game::StrImm hotblade_hand_g_weapon_g_full {58659}; // "hotblade: hand %g weapon %g full again (%s): reheating, a..."
constexpr game::StrImm hotblade_hand_g_weapon_g_heating {58662}; // "hotblade: hand %g weapon %g heating (%s)\n"
constexpr game::StrImm hotblade_hand_g_weapon_g_incandescent {58661}; // "hotblade: hand %g weapon %g incandescent (%s)\n"
constexpr game::StrImm hotblade_hand_g_weapon_g_quenched {58658}; // "hotblade: hand %g weapon %g quenched (glow %.2f)\n"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_blade_hot_wav {56985}; // "vr/blade_hot.wav"
constexpr game::StrImm vr_blade_quench_wav {56986}; // "vr/blade_quench.wav"
constexpr game::StrImm vr_blade_sizzle_wav {56984}; // "vr/blade_sizzle.wav"
constexpr game::StrImm vr_bayonet {55084}; // "vr_bayonet"
constexpr game::StrImm wid_g_g_heat_2f_glow {58663}; // "wid %g #%g heat %.2f glow %.2f hot %g left %.1f"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;

// sysbayonet (B Embed 12): what can be heated is a capability key, `heatable` (weapons.txt: the axe, the swords and AD's
// blades, the dagger, the spear, the crowbar, the Super Axe, the chainsaw; props.txt: the loose bayonet), and a gun with
// a bayonet on it. The heat is on a record (wi_heat, wi_heat_at, wi_hot_end): a weapon's own, a bayonet's (the loose
// bayonet's .weaponinst, kept on the gun as .wi_attach_inst while it is fitted: vr_attach.cpp), whatever holds it.
constexpr float attBayonet = 1.0f; // VR_ATT_BAYONET (vr_attach.qc)
constexpr float attDagger = 2.0f; // VR_ATT_DAGGER: the dagger put on a gun as its bayonet (daggerattach)

bool keyHeatable (game::Str model)
{
	return bi::weaponvalue (model, game::Str::engine ("heatable")) != 0.0f;
}

bool propHeatable (Ent e)
{
	return e && bi::propvalue (e, game::Str::engine ("heatable")) != 0.0f;
}

// blades: a blade on the gun whose record is `r` (the bayonet, or the dagger as its bayonet): it is what heats.
bool bladeOnGun (Ent r)
{
	QCPP_VM ();
	return r && r != G->world && (E (r)->wi_attach == attBayonet || E (r)->wi_attach == attDagger);
}

// Whether a weapon `wid` (`flags`, record `r`) can be heated: its key, or a bayonet (or a dagger) on it.
bool heatableRec (float wid, float flags, Ent r)
{
	QCPP_VM ();
	if (keyHeatable (qc::WeaponIdToModel (wid, flags)))
		return true;
	return bladeOnGun (r);
}

// The record that holds the heat of the weapon whose record is `r`: a fitted bayonet's (or dagger's) own record, else
// `r` (blades: the dagger keeps its heat on and off the gun, as the bayonet does).
Ent heatRecord (Ent r)
{
	QCPP_VM ();
	if (bladeOnGun (r) && E (r)->wi_attach_inst != G->world)
		return E (r)->wi_attach_inst;
	return r;
}

// blades (his VR note 2026-12-04: "any sort of bladed weapon [...] whether they are in prop form, [...] or I put them on a
// fire and leave them there, or I hold them in my hand and I put them on a torch, or I hold a torch in my hand and a weapon
// in the other"): the one heat model. A blade's metal is a few points (axestick::metalPoints: its tip, its blade's middle,
// its start; an axe's edge), wherever the blade is: in a hand, carried as a prop, lying, stuck, on a gun. Any of them in
// water quenches it; any of them in a fire (a map flame, a torch held or lying, lava, a lava ball, a flame prop, a burning
// thing's flames, a flamethrower's) heats it, on its record.
constexpr int metalMost = 6;
struct Metal
{
	glm::vec3 at[metalMost] {};
	int n = 0;
};

// The metal of entity `e`'s blade (a lying or thrown weapon, a carried or lying loose bayonet), else its middle.
Metal metalOf (Ent e)
{
	Metal m;
	m.n = qvr::axestick::metalPoints (e.ed (), m.at, metalMost);
	if (m.n == 0)
	{
		m.at[0] = (E (e)->absmin + E (e)->absmax) * 0.5f;
		m.n = 1;
	}
	return m;
}

constexpr float flameNear = 10.0f; // units from a burning thing's flame, a flamethrower's, the metal heats
constexpr const char* flameClasses[] {"vr_burn_flame", "vr_adflame", "vr_tankflame", "proj_flame"};
constexpr const char* flameNames[] {"a burning thing's flame", "a flamethrower's flame", "a flamethrower's flame", "a flame"};

// The fire any of `m`'s points is in (VR_HotBlade_FireAt's, then the flames of things burning and of flamethrowers),
// "" none; `at` where. `wet`: one is in water or slime (quenched: no fire then).
game::Str fireAtMetal (const Metal& m, bool& wet, glm::vec3& at)
{
	QCPP_VM ();
	wet = false;
	for (int i = 0; i < m.n; i++)
	{
		const float c = bi::pointcontents (m.at[i]);
		if (c == qk::CONTENT_WATER || c == qk::CONTENT_SLIME)
		{
			wet = true;
			at = m.at[i];
			return qstr::empty;
		}
	}
	for (int i = 0; i < m.n; i++)
	{
		const game::Str f = qc::VR_HotBlade_FireAt (m.at[i]);
		if (!QCPP_SEQ (f, qstr::empty))
		{
			at = m.at[i];
			return f;
		}
	}
	for (int k = 0; k < static_cast<int> (sizeof flameClasses / sizeof flameClasses[0]); k++)
	{
		for (Ent f = bi::find (G->world, fld::classname, game::Str::engine (flameClasses[k])); f;
		     f = bi::find (f, fld::classname, game::Str::engine (flameClasses[k])))
		{
			for (int i = 0; i < m.n; i++)
			{
				if (qbi::vlen (E (f)->origin - m.at[i]) < flameNear)
				{
					at = m.at[i];
					return game::Str::engine (flameNames[k]);
				}
			}
		}
	}
	return qstr::empty;
}

// blades: when each player's hand last had its blade in a fire (VR_HotBlade_HandTick): the burns of map flames and of a
// torch in the other hand leave that hand alone a moment while it isn't in the fire itself (VR_HotBlade_HandGuarded).
// Server state, not saved (a moment's).
constexpr float guardFor = 0.3f; // s after the blade was last found in a fire
struct HandHeat
{
	float at[2] {};
};
qvr::seat::PerMapConnection<HandHeat, qvr::seat::Replication::Authoritative> bladeInFireAt {"hand heat"};

void noteInFire (Ent p, float xHand)
{
	QCPP_VM ();
	const int num = p.ofs () != 0 ? NUM_FOR_EDICT (p.ed ()) : 0;
	if (num > 0 && num <= MAX_SCOREBOARD)
		bladeInFireAt.get (num - 1).at[xHand == qk::cVR_OffHand ? 0 : 1] = G->time;
}

// blades: a blade no hand holds (`t`: a lying, thrown or stuck weapon, a loose bayonet), its heat on record `r`, heated a
// tick (VR_HOT_TICK) when its metal is in a fire, as one held there is (VR_HotBlade_HandTick's build-up); water quenches it
// in VR_HotBlade_Lying's glow pass.
void lyingHeat (Ent t, Ent r, float vol)
{
	QCPP_VM ();
	bool wet = false;
	glm::vec3 at (0.0f);
	const game::Str fire = fireAtMetal (metalOf (t), wet, at);
	if (wet || QCPP_SEQ (fire, qstr::empty))
		return;
	if (G->time < E (r)->wi_hot_end)
	{
		qc::VR_HotBlade_Heat (r); // (kept full while it is in the fire)
		return;
	}
	const float heatTime = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_hotblade_heat_time));
	const float h = qc::VR_HotBlade_BuildUp (r) + qk::VR_HOT_TICK / heatTime;
	if (h >= 1.0f)
	{
		qc::VR_HotBlade_Heat (r);
		bi::dprint (bi::sprintf (game::Str::engine ("hotblade: a blade lying in %s incandescent\n"), fire.bits ()));
		if (vol > 0.0f)
			qc::sound (t, 0.0f, qstr::vr_blade_hot_wav, vol, 1.0f);
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 30.0f), 5.0f, 10.0f);
		return;
	}
	if (E (r)->wi_heat <= 0.0f)
		bi::dprint (bi::sprintf (game::Str::engine ("hotblade: a blade lying in %s heating\n"), fire.bits ()));
	r.set (&qfields::wi_heat, h);
	r.set (&qfields::wi_heat_at, G->time);
	G->vr_hot_any_until = qbi::max_ (G->vr_hot_any_until, G->time + heatTime + 0.300000012f);
}

// A carried heatable prop's record in `p`'s hand (the loose bayonet's .weaponinst), else world.
Ent carriedHeatRecord (Ent p, float xHand)
{
	QCPP_VM ();
	const Ent c = qc::VR_Carry_Held (p, xHand);
	return c != G->world && propHeatable (c) ? E (c)->weaponinst : G->world;
}
} // namespace

namespace qc
{

// vr_hotblade.qc:33 (sysbayonet: the weapon's weapons.txt `heatable` key, its plain model's; before, a list: the axe,
// the sword, the crowbar, the Super Axe, the chainsaw)
float VR_HotBlade_Heatable (float xWid)
{
	const FnFrame frame (fnum::VR_HotBlade_Heatable);
	return keyHeatable (qc::WeaponIdToModel (xWid, 0.0f)) ? 1.0f : 0.0f;
}

// vr_hotblade.qc:39
float VR_HotBlade_BuildUp (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_BuildUp);
	float t1 = F (83969); // (read before written on a path: the VM's slot)
	float out, t0;
	// if(r == world || r.wi_heat <= 0)
	if (r == G->world || E (r)->wi_heat <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float out = max(0, time - r.wi_heat_at - VR_HOT_GRACE);
	out = qbi::max_ (0.0f, (G->time - E (r)->wi_heat_at) - qk::VR_HOT_GRACE);
	// return max(0, r.wi_heat - out / max(0.1, cvar_hget(cvarh_vr_hotblade_heat_time)));
	t0 = E (r)->wi_heat;
	t1 = out / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_hotblade_heat_time));
	return qbi::max_ (0.0f, t0 - t1);
}

// vr_hotblade.qc:50
float VR_HotBlade_IsHot (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_IsHot);
	float t1 = F (83969); // (read before written on a path: the VM's slot)
	float t0;
	// return r != world && time < r.wi_hot_end && cvar_hget(cvarh_vr_hotblade) != 0;
	t0 = r != G->world;
	if (QI (t0))
	{
		t1 = G->time < E (r)->wi_hot_end;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_hotblade) != 0.0f;
	}
	return t0 && t1;
}

// vr_hotblade.qc:57
float VR_HotBlade_Glow (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_Glow);
	float left, fade, ternary;
	// if(r == world || !cvar_hget(cvarh_vr_hotblade))
	if (r == G->world || !qbi::cvar_hget (G->cvarh_vr_hotblade))
	{
		// return 0;
		return 0.0f;
	}
	// if(time < r.wi_hot_end)
	if (G->time < E (r)->wi_hot_end)
	{
		// float left = r.wi_hot_end - time;
		left = E (r)->wi_hot_end - G->time;
		// float fade = max(0, cvar_hget(cvarh_vr_hotblade_fade));
		fade = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hotblade_fade));
		// return (fade > 0 && left < fade) ? left / fade : 1;
		if ((fade > 0.0f) && (left < fade))
		{
			ternary = left / fade;
			return ternary;
		}
		ternary = 1.0f;
		return ternary;
	}
	// return VR_HOT_BUILD_GLOW * VR_HotBlade_BuildUp(r);
	F (OFS_RETURN) = qc::VR_HotBlade_BuildUp (r);
	return qk::VR_HOT_BUILD_GLOW * F (OFS_RETURN);
}

// vr_hotblade.qc:73
Ent VR_HotBlade_HotIn (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_HotIn);
	// sysbayonet: the hand's weapon if it can be heated (its key, or a bayonet on it: the bayonet's record), else a
	// heatable prop carried in it (the loose bayonet's record); hot or world
	const bool off = xHand == qk::cVR_OffHand;
	const Ent r = qc::VRGetEntWeaponInst (p, xHand);
	const float wid = off ? E (p)->weapon2 : E (p)->weapon, flags = off ? E (p)->weaponflags2 : E (p)->weaponflags;
	if (r != G->world && heatableRec (wid, flags, r))
	{
		const Ent h = heatRecord (r);
		return qc::VR_HotBlade_IsHot (h) ? h : G->world;
	}
	const Ent c = carriedHeatRecord (p, xHand);
	return qc::VR_HotBlade_IsHot (c) ? c : G->world;
}

// vr_hotblade.qc:84
float VR_HotBlade_Extra (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_Extra);
	// if(VR_HotBlade_HotIn(p, xHand) == world)
	I (OFS_RETURN) = qc::VR_HotBlade_HotIn (p, xHand).ofs ();
	if (I (OFS_RETURN) == G->world.ofs ())
	{
		// return 0;
		return 0.0f;
	}
	// return max(0, cvar_hget(cvarh_vr_hotblade_damage));
	return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hotblade_damage));
}

// vr_hotblade.qc:95
void VR_HotBlade_Struck (Ent p, float xHand, Ent xTarg, float xAlive, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_Struck);
	float ternary, t0, t1;
	int ternary_77510;
	// if(xTarg == world || xTarg == p || !(p.flags & FL_CLIENT) || VR_HotBlade_HotIn(p, xHand) == world)
	t1 = xTarg == p;
	t0 = (xTarg == G->world) || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (p)->flags & (int)qk::FL_CLIENT);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		I (OFS_RETURN) = qc::VR_HotBlade_HotIn (p, xHand).ofs ();
		t1 = I (OFS_RETURN) == G->world.ofs ();
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(!cvar_hget(xAlive ? cvarh_vr_hotblade_ignite : cvarh_vr_hotblade_ignite_corpses))
	if (xAlive != 0.0f)
	{
		ternary = G->cvarh_vr_hotblade_ignite;
	}
	else
	{
		ternary = G->cvarh_vr_hotblade_ignite_corpses;
	}
	t0 = qbi::cvar_hget (ternary);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(xAt == '0 0 0')
	if (qveq (xAt, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// xAt = (xTarg.absmin + xTarg.absmax) * 0.5;
		xAt = (E (xTarg)->absmin + E (xTarg)->absmax) * 0.5f;
	}
	// dprint(sprintf("hotblade: hand %g struck %s (%s): set on fire\n", xHand, xTarg.classname, xAlive ? "alive" : "a corpse"));
	if (xAlive != 0.0f)
	{
		ternary_77510 = qstr::alive.id ();
	}
	else
	{
		ternary_77510 = qstr::a_corpse.id ();
	}
	bi::dprint (bi::sprintf (qstr::hotblade_hand_g_struck_s_s, xHand, E (xTarg)->classname.bits (), ternary_77510));
	// VR_Burn_Ignite(xTarg, p, xAt, xDir, VR_BURN_BLOW);
	qc::VR_Burn_Ignite (xTarg, p, xAt, xDir, qk::VR_BURN_BLOW);
	// };
}

// vr_hotblade.qc:114
float VR_HotBlade_ThingHot (Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_ThingHot);
	// return xThing.classname == "thrown_weapon" && VR_HotBlade_Heatable(xThing.weapon) && VR_HotBlade_IsHot(xThing.weaponinst);
	// (sysbayonet: a thrown weapon that can be heated, a bayonet gun by its bayonet's record; a heatable prop by its own)
	if (QCPP_SEQ (E (xThing)->classname, qstr::thrown_weapon))
	{
		const Ent r = E (xThing)->weaponinst;
		return heatableRec (E (xThing)->weapon, E (xThing)->weaponflags, r) && qc::VR_HotBlade_IsHot (heatRecord (r))
		           ? 1.0f
		           : 0.0f;
	}
	return propHeatable (xThing) && qc::VR_HotBlade_IsHot (E (xThing)->weaponinst) ? 1.0f : 0.0f;
}

// vr_hotblade.qc:121
float VR_HotBlade_ThrownExtra (Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_ThrownExtra);
	float ternary, t0;
	// return VR_HotBlade_ThingHot(xThing) ? max(0, cvar_hget(cvarh_vr_hotblade_damage)) : 0;
	t0 = qc::VR_HotBlade_ThingHot (xThing) != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hotblade_damage));
		ternary = t0;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_hotblade.qc:128
void VR_HotBlade_ThrownStruck (Ent xThing, Ent xTarg, Ent xBy, float xAlive, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_ThrownStruck);
	float ternary, t0;
	int ternary_77510, ternary_77511;
	bool t1;
	// if(xTarg == world || xTarg == xBy || !VR_HotBlade_ThingHot(xThing))
	t1 = xTarg == xBy;
	if (((xTarg == G->world) || t1) || !qc::VR_HotBlade_ThingHot (xThing))
	{
		// return;
		return;
	}
	// if(!cvar_hget(xAlive ? cvarh_vr_hotblade_ignite : cvarh_vr_hotblade_ignite_corpses))
	if (xAlive != 0.0f)
	{
		ternary = G->cvarh_vr_hotblade_ignite;
	}
	else
	{
		ternary = G->cvarh_vr_hotblade_ignite_corpses;
	}
	t0 = qbi::cvar_hget (ternary);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// xAlive ? "alive" : "a corpse"));
	if (xAlive != 0.0f)
	{
		ternary_77510 = qstr::alive.id ();
	}
	else
	{
		ternary_77510 = qstr::a_corpse.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::hotblade_a_thrown_weapon_g_struck, E (xThing)->weapon, E (xTarg)->classname.bits (), ternary_77510));
	// VR_Burn_FromThing(xTarg, xThing, xBy != world ? xBy : xThing, xAt, xDir);
	if (xBy != G->world)
	{
		ternary_77511 = xBy.ofs ();
	}
	else
	{
		ternary_77511 = xThing.ofs ();
	}
	qc::VR_Burn_FromThing (xTarg, xThing, Ent (ternary_77511), xAt, xDir);
	// };
}

// vr_hotblade.qc:144
game::Str VR_HotBlade_FireAt (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_FireAt);
	// return VR_WallTorch_FireAt(world, p);
	return qc::VR_WallTorch_FireAt (G->world, p);
}

// vr_hotblade.qc:154
void VR_HotBlade_Heat (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_Heat);
	// r.wi_hot_end = time + max(0.1, cvar_hget(cvarh_vr_hotblade_time));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_hotblade_time);
	F (OFS_RETURN) = qbi::max_ (0.100000001f, F (OFS_RETURN));
	r.set (&qfields::wi_hot_end, G->time + F (OFS_RETURN));
	// r.wi_heat = 0;
	r.set (&qfields::wi_heat, 0.0f);
	// vr_hot_any_until = max(vr_hot_any_until, r.wi_hot_end);
	G->vr_hot_any_until = qbi::max_ (G->vr_hot_any_until, E (r)->wi_hot_end);
	// };
}

// vr_hotblade.qc:165
void VR_HotBlade_Lying ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_Lying);
	float t1 = F (83973); // (read before written on a path: the VM's slot)
	float vol, g_, ternary, c, t0;
	int t, r;
	glm::vec3 mid;
	// if(time < vr_hot_lying_next || (time > vr_hot_any_until + 2 * VR_HOT_TICK && vr_hot_any_until > 0))
	// (blades: every tick, hot or not: a cold blade lying in a fire heats; the find loops are over blades alone)
	t0 = G->time < G->vr_hot_lying_next;
	t1 = 0.0f;
	if (t0 || t1)
	{
		// return;
		return;
	}
	// vr_hot_lying_next = time + VR_HOT_TICK;
	G->vr_hot_lying_next = G->time + qk::VR_HOT_TICK;
	// if(vr_hot_any_until <= 0)
	if (G->vr_hot_any_until <= 0.0f)
	{
		// vr_hot_any_until = time + max(0.1, cvar_hget(cvarh_vr_hotblade_time)); // (after a load: look a while)
		G->vr_hot_any_until = G->time + qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_hotblade_time));
	}
	// float vol = min(1, max(0, cvar_hget(cvarh_vr_hotblade_sound)));
	vol = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hotblade_sound)));
	// for(t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// entity r = t.weaponinst;
		// (sysbayonet: a thrown weapon's heat record: a bayonet gun's bayonet's; a loose bayonet, a prop, by its own)
		r = heatRecord (E (t)->weaponinst).ofs ();
		// float g = VR_HotBlade_Heatable(t.weapon) ? VR_HotBlade_Glow(r) : 0;
		t0 = heatableRec (E (t)->weapon, E (t)->weaponflags, E (t)->weaponinst) ? 1.0f : 0.0f;
		if (QI (t0) && r != G->world.ofs ())
		{
			lyingHeat (Ent (t), Ent (r), vol); // (blades: lying, thrown, stuck in a fire: it heats)
		}
		if (QI (t0))
		{
			t0 = qc::VR_HotBlade_Glow (Ent (r));
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		g_ = ternary;
		// t.vr_hot_glow = g;
		Ent (t).set (&qfields::vr_hot_glow, g_);
		// if(g <= 0)
		if (g_ <= 0.0f)
		{
			// continue;
			// vector mid = (t.absmin + t.absmax) * 0.5;
		}
		else
		{
			mid = (E (t)->absmin + E (t)->absmax) * 0.5f;
			// float c = pointcontents(mid);
			c = bi::pointcontents (mid);
			// if((c == CONTENT_WATER || c == CONTENT_SLIME) && cvar_hget(cvarh_vr_hotblade_quench))
			t0 = (c == qk::CONTENT_WATER) || (c == qk::CONTENT_SLIME);
			if (QI (t0))
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_hotblade_quench);
			}
			if (t0 && F (OFS_RETURN))
			{
				// t.vr_hot_glow = 0;
				Ent (t).set (&qfields::vr_hot_glow, 0.0f);
				// dprint(sprintf("hotblade: a lying weapon %g quenched\n", t.weapon));
				bi::dprint (bi::sprintf (qstr::hotblade_a_lying_weapon_g_quenched, E (t)->weapon));
				// VR_HotBlade_Cool(r);
				qc::VR_HotBlade_Cool (Ent (r));
				// if(vol > 0)
				if (vol > 0.0f)
				{
					// sound(t, CHAN_AUTO, "vr/blade_quench.wav", vol, ATTN_NORM);
					qc::sound (Ent (t), qk::CHAN_AUTO, qstr::vr_blade_quench_wav, vol, qk::ATTN_NORM);
				}
				// particle2(mid + '0 0 4', '0 0 40', QVR_PARTICLE_PRESET_BIGSMOKE, 6);
				bi::particle2 (mid + glm::vec3 (0.0f, 0.0f, 4.0f),
				               glm::vec3 (0.0f, 0.0f, 40.0f),
				               qk::QVR_PARTICLE_PRESET_BIGSMOKE,
				               6.0f);
			}
			// }
		}
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// sysbayonet: loose bayonets (carried, lying, flying) glow by their records as thrown weapons do, quenched in water
	for (Ent b = bi::find (G->world, fld::classname, qstr::vr_bayonet); b;
	     b = bi::find (b, fld::classname, qstr::vr_bayonet))
	{
		frame.loop ();
		const Ent br = E (b)->weaponinst;
		if (br != G->world && E (b)->carry_player == G->world)
			lyingHeat (b, br, vol); // (blades: one carried heats in its hand's tick, VR_HotBlade_HandTick)
		const float bg = br != G->world ? qc::VR_HotBlade_Glow (br) : 0.0f;
		b.set (&qfields::vr_hot_glow, bg);
		if (bg <= 0.0f || !qbi::cvar_hget (G->cvarh_vr_hotblade_quench))
			continue;
		const glm::vec3 bm = (E (b)->absmin + E (b)->absmax) * 0.5f;
		const float bc = bi::pointcontents (bm);
		if (bc != qk::CONTENT_WATER && bc != qk::CONTENT_SLIME)
			continue;
		b.set (&qfields::vr_hot_glow, 0.0f);
		qc::VR_HotBlade_Cool (br);
		if (vol > 0.0f)
			qc::sound (b, 0.0f, qstr::vr_blade_quench_wav, vol, 1.0f);
		bi::particle2 (bm + glm::vec3 (0.0f, 0.0f, 4.0f), glm::vec3 (0.0f, 0.0f, 40.0f), 11.0f, 6.0f);
	}
	// };
}

// vr_hotblade.qc:204
void VR_HotBlade_Cool (Ent r)
{
	const FnFrame frame (fnum::VR_HotBlade_Cool);
	// r.wi_hot_end = 0;
	r.set (&qfields::wi_hot_end, 0.0f);
	// r.wi_heat = 0;
	r.set (&qfields::wi_heat, 0.0f);
	// };
}

// vr_hotblade.qc:212
void VR_HotBlade_HandTick (Ent self, float xHand, float dt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_HandTick);
	[[maybe_unused]] float t1;
	[[maybe_unused]] float t2;
	float wid, n, wet, i, c, vol, h, due, ternary, t0, t7, t8;
	int r, b, fire;
	glm::vec3 at, p;
	// float wid = VRGetEntWeapon(self, xHand);
	t8 = self->weapon2 * (xHand == qk::cVR_OffHand);
	wid = (self->weapon * (xHand != qk::cVR_OffHand)) + t8;
	const float flags = xHand == qk::cVR_OffHand ? self->weaponflags2 : self->weaponflags;
	// entity r = VRGetEntWeaponInst(self, xHand);
	r = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	// sysbayonet (B Embed 12): a weapon heated by its key keeps the edge test below; a bayonet on a gun is heated at
	// the muzzle (where it is fitted), a heatable prop carried (the loose bayonet) at its middle; each on its record
	if (r != G->world.ofs () && !keyHeatable (qc::WeaponIdToModel (wid, flags)) && heatableRec (wid, flags, Ent (r)))
	{
		if (heatRecord (Ent (r)) == Ent (r))
		{
			// (a bayonet on the gun without its own record: an older save's, a level's carry-over: one made now)
			Ent (r).set (&qfields::wi_attach_inst, qc::WeaponInst_New (0.0f));
		}
		// blades: the attachment's metal (its tip, its blade's start and middle, where the gun holds it), not only the
		// muzzle: a bayonet's tip in the torch heats it as a held dagger's does
		Metal m;
		const float kind = E (Ent (r))->wi_attach;
		m.at[0] = qc::VR_Attach_HandPoint (self, xHand, kind, 2.0f);
		m.at[1] = qc::VR_Attach_HandPoint (self, xHand, kind, 3.0f);
		m.at[2] = (m.at[0] + m.at[1]) * 0.5f;
		m.n = 3;
		if (qveq (m.at[0], glm::vec3 (0.0f)))
		{
			m.at[0] = qc::VR_Attach_MuzzleOf (self, xHand);
			m.n = 1;
		}
		bool w = false;
		fire = fireAtMetal (m, w, at).id ();
		wet = w ? 1.0f : 0.0f;
		r = heatRecord (Ent (r)).ofs ();
	}
	else if (r == G->world.ofs () || !keyHeatable (qc::WeaponIdToModel (wid, flags)))
	{
		const Ent cr = carriedHeatRecord (self, xHand);
		if (cr == G->world)
		{
			return;
		}
		// blades: a carried blade's metal (the loose bayonet's tip, its blade), not its middle: in the palm its middle is
		// by the fist, and the hand burned before the blade heated (his VR note 2026-12-04)
		bool w = false;
		fire = fireAtMetal (metalOf (qc::VR_Carry_Held (self, xHand)), w, at).id ();
		wet = w ? 1.0f : 0.0f;
		r = cr.ofs ();
	}
	else
	{
		goto edges;
	}
	goto heat;
edges:
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// if(b.mh_n <= 0 || b.mh_wid != wid)
	t7 = E (b)->mh_n <= 0.0f;
	if (!QI (t7))
	{
		t8 = E (b)->mh_wid != wid;
	}
	if (t7 || t8)
	{
		// return;
		return;
	}
	// VR_Melee_LayoutOf(b);
	qc::VR_Melee_LayoutOf (Ent (b));
	// float n = min(b.mh_n, vr_mpt_n);
	n = qbi::min_ (E (b)->mh_n, G->vr_mpt_n);
	// string fire = "";
	fire = qstr::empty.id ();
	// float wet = FALSE;
	wet = 0.0f;
	// vector at = '0 0 0';
	at = glm::vec3 (0.0f, 0.0f, 0.0f);
	// for(i = 0; i < n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// if(vr_mpt_kind[i] != VR_MPT_EDGE)
		F (OFS_RETURN) = game::at (G->vr_mpt_kind, i);
		if (F (OFS_RETURN) != qk::VR_MPT_EDGE)
		{
			// continue;
			// vector p = b.mh_cp[i];
		}
		else
		{
			t7 = i * 3.0f;
			t0 = (F (OFS_RETURN) = F (g::mh_cp + game::arrayIndex (t7, 27)));
			t1 = (F (OFS_RETURN) = F (g::mh_cp + game::arrayIndex (t7 + 1.0f, 27)));
			t2 = (F (OFS_RETURN) = F (g::mh_cp + game::arrayIndex (t7 + 2.0f, 27)));
			p = QCPP_LOADV3 (b, QI (t0));
			// float c = pointcontents(p);
			c = bi::pointcontents (p);
			// if(c == CONTENT_WATER || c == CONTENT_SLIME)
			if ((c == qk::CONTENT_WATER) || (c == qk::CONTENT_SLIME))
			{
				// wet = TRUE;
				wet = 1.0f;
				// at = p;
				at = p;
				// else if(fire == "")
			}
			else if (QCPP_SEQ (fire, qstr::empty))
			{
				// fire = VR_HotBlade_FireAt(p);
				fire = qc::VR_HotBlade_FireAt (p).id ();
				// if(fire != "")
				if (QI (QCPP_SNE (fire, qstr::empty)))
				{
					// at = p;
					at = p;
				}
				// }
			}
		}
		i = i + 1.0f;
	}
heat:
	// float vol = min(1, max(0, cvar_hget(cvarh_vr_hotblade_sound)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_hotblade_sound);
	vol = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
	// if(wet)
	if (wet != 0.0f)
	{
		// if(cvar_hget(cvarh_vr_hotblade_quench) && (time < r.wi_hot_end || VR_HotBlade_BuildUp(r) > 0))
		t7 = qbi::cvar_hget (G->cvarh_vr_hotblade_quench);
		t8 = t7 != 0.0f;
		if (QI (t8))
		{
			t8 = G->time < E (r)->wi_hot_end || qc::VR_HotBlade_BuildUp (Ent (r)) > 0.0f;
		}
		if (t7 && t8)
		{
			// dprint(sprintf("hotblade: hand %g weapon %g quenched (glow %.2f)\n", xHand, wid, VR_HotBlade_Glow(r)));
			F (OFS_RETURN) = qc::VR_HotBlade_Glow (Ent (r));
			bi::dprint (bi::sprintf (qstr::hotblade_hand_g_weapon_g_quenched, xHand, wid, F (OFS_RETURN)));
			// VR_HotBlade_Cool(r);
			qc::VR_HotBlade_Cool (Ent (r));
			// if(vol > 0)
			if (vol > 0.0f)
			{
				// sound(self, CHAN_AUTO, "vr/blade_quench.wav", vol, ATTN_NORM);
				qc::sound (self, qk::CHAN_AUTO, qstr::vr_blade_quench_wav, vol, qk::ATTN_NORM);
			}
			// particle2(at + '0 0 4', '0 0 40', QVR_PARTICLE_PRESET_BIGSMOKE, 6); // steam
			bi::particle2 (at + glm::vec3 (0.0f, 0.0f, 4.0f),
			               glm::vec3 (0.0f, 0.0f, 40.0f),
			               qk::QVR_PARTICLE_PRESET_BIGSMOKE,
			               6.0f);
			// particle2(at + '0 0 2', '0 0 20', QVR_PARTICLE_PRESET_SMOKE, 4);
			bi::particle2 (at + glm::vec3 (0.0f, 0.0f, 2.0f), glm::vec3 (0.0f, 0.0f, 20.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 4.0f);
			// haptic(xHand, 0, 0.25, 90, 0.35);
			bi::haptic (xHand, 0.0f, 0.25f, 90.0f, 0.349999994f);
		}
		// return;
		return;
	}
	// if(fire == "")
	if (QCPP_SEQ (fire, qstr::empty))
	{
		// return;
		return;
	}
	noteInFire (self, xHand); // (blades: the hand spared a moment while its blade is in the fire and it isn't)
	// if(time < r.wi_hot_end)
	if (G->time < E (r)->wi_hot_end)
	{
		// if(r.wi_hot_end - time < max(0.1, cvar_hget(cvarh_vr_hotblade_time)) - 1)
		t7 = E (r)->wi_hot_end - G->time;
		t8 = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_hotblade_time)) - 1.0f;
		if (t7 < t8)
		{
			// dprint(sprintf("hotblade: hand %g weapon %g full again (%s): reheating, a buzz\n", xHand, wid, fire));
			bi::dprint (bi::sprintf (qstr::hotblade_hand_g_weapon_g_full, xHand, wid, fire));
		}
		// VR_HotBlade_Heat(r);
		qc::VR_HotBlade_Heat (Ent (r));
		// haptic(xHand, 0, VR_HOT_TICK + 0.02, 120, 0.4);
		bi::haptic (xHand, 0.0f, 0.120000005f, 120.0f, 0.400000006f);
		// else
		// float h = VR_HotBlade_BuildUp(r) + dt / max(0.1, cvar_hget(cvarh_vr_hotblade_heat_time));
	}
	else
	{
		F (OFS_RETURN) = qc::VR_HotBlade_BuildUp (Ent (r));
		t7 = F (OFS_RETURN);
		t8 = dt / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_hotblade_heat_time));
		h = t7 + t8;
		// if(h >= 1)
		if (h >= 1.0f)
		{
			// VR_HotBlade_Heat(r);
			qc::VR_HotBlade_Heat (Ent (r));
			// dprint(sprintf("hotblade: hand %g weapon %g incandescent (%s)\n", xHand, wid, fire));
			bi::dprint (bi::sprintf (qstr::hotblade_hand_g_weapon_g_incandescent, xHand, wid, fire));
			// if(vol > 0)
			if (vol > 0.0f)
			{
				// sound(self, CHAN_AUTO, "vr/blade_hot.wav", vol, ATTN_NORM);
				qc::sound (self, qk::CHAN_AUTO, qstr::vr_blade_hot_wav, vol, qk::ATTN_NORM);
			}
			// particle2(at, '0 0 30', QVR_PARTICLE_PRESET_SPARKS, 10);
			bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 30.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 10.0f);
			// haptic(xHand, 0, 0.2, 70, 0.6);
			bi::haptic (xHand, 0.0f, 0.200000003f, 70.0f, 0.600000024f);
			// else
			// if(r.wi_heat <= 0 || h < 0.15)
		}
		else
		{
			if ((E (r)->wi_heat <= 0.0f) || (h < 0.150000006f))
			{
				// dprint(sprintf("hotblade: hand %g weapon %g heating (%s)\n", xHand, wid, fire));
				bi::dprint (bi::sprintf (qstr::hotblade_hand_g_weapon_g_heating, xHand, wid, fire));
			}
			// r.wi_heat = h;
			Ent (r).set (&qfields::wi_heat, h);
			// r.wi_heat_at = time;
			Ent (r).set (&qfields::wi_heat_at, G->time);
			// vr_hot_any_until = max(vr_hot_any_until, time + max(0.1, cvar_hget(cvarh_vr_hotblade_heat_time)) + VR_HOT_GRACE);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_hotblade_heat_time);
			G->vr_hot_any_until = qbi::max_ (G->vr_hot_any_until,
			                                 (G->time + qbi::max_ (0.100000001f, F (OFS_RETURN))) + qk::VR_HOT_GRACE);
			// haptic(xHand, 0, VR_HOT_TICK + 0.02, 120, 0.2 + 0.3 * h);
			bi::haptic (xHand, 0.0f, 0.120000005f, 120.0f, 0.200000003f + (0.300000012f * h));
			// float due = xHand == cVR_OffHand ? self.vr_hot_sizzle0 : self.vr_hot_sizzle1;
		}
	}
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->vr_hot_sizzle0;
	}
	else
	{
		ternary = self->vr_hot_sizzle1;
	}
	due = ternary;
	// if(time >= due)
	if (G->time >= due)
	{
		// if(vol > 0)
		if (vol > 0.0f)
		{
			// sound(self, CHAN_AUTO, "vr/blade_sizzle.wav", 0.7 * vol, ATTN_IDLE);
			qc::sound (self, qk::CHAN_AUTO, qstr::vr_blade_sizzle_wav, 0.699999988f * vol, qk::ATTN_IDLE);
		}
		// if(xHand == cVR_OffHand)
		if (xHand == qk::cVR_OffHand)
		{
			// self.vr_hot_sizzle0 = time + 0.45;
			self.set (&qfields::vr_hot_sizzle0, G->time + 0.449999988f);
			// };
			return;
		}
		// self.vr_hot_sizzle1 = time + 0.45;
		self.set (&qfields::vr_hot_sizzle1, G->time + 0.449999988f);
	}
	// };
}

// vr_hotblade.qc:332
float VR_HotBlade_Level (Ent r, float xLevels)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_Level);
	// return rint(xLevels * min(1, max(0, VR_HotBlade_Glow(r))));
	F (OFS_RETURN) = qc::VR_HotBlade_Glow (r);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	return qbi::rint (xLevels * qbi::min_ (1.0f, F (OFS_RETURN)));
}

// vr_hotblade.qc:338
void VR_HotBlade_Hud (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_Hud);
	float hud, t0, t1;
	// float hud = 0;
	hud = 0.0f;
	// if(VR_HotBlade_Heatable(self.weapon2))
	// (blades: every hand's and holster's weapon by its heat record: a gun's fitted bayonet or dagger glows too, the
	// client drawing it on the attachment, vr/vr_hotblade.cpp glowOf; a record never heated is cold)
	if (heatableRec (self->weapon2, self->weaponflags2, self->weaponinst2))
	{
		// hud = VR_HotBlade_Level(self.weaponinst2, 255);
		hud = qc::VR_HotBlade_Level (heatRecord (self->weaponinst2), 255.0f);
	}
	// if(VR_HotBlade_Heatable(self.weapon))
	if (heatableRec (self->weapon, self->weaponflags, self->weaponinst))
	{
		// hud = hud + 256 * VR_HotBlade_Level(self.weaponinst, 255);
		t0 = 256.0f * qc::VR_HotBlade_Level (heatRecord (self->weaponinst), 255.0f);
		hud = hud + t0;
	}
	// self.vr_hot_hud = hud;
	self.set (&qfields::vr_hot_hud, hud);
	// self.vr_hot_hud2 = VR_HotBlade_Level(self.holsterweaponinst0, 15) + 16 * VR_HotBlade_Level(self.holsterweaponinst1, 15) +
	t0 = qc::VR_HotBlade_Level (heatRecord (self->holsterweaponinst0), 15.0f);
	t1 = 16.0f * qc::VR_HotBlade_Level (heatRecord (self->holsterweaponinst1), 15.0f);
	t0 = t0 + t1;
	// 256 * VR_HotBlade_Level(self.holsterweaponinst2, 15) + 4096 * VR_HotBlade_Level(self.holsterweaponinst3, 15) +
	t1 = 256.0f * qc::VR_HotBlade_Level (heatRecord (self->holsterweaponinst2), 15.0f);
	t0 = t0 + t1;
	t1 = 4096.0f * qc::VR_HotBlade_Level (heatRecord (self->holsterweaponinst3), 15.0f);
	t0 = t0 + t1;
	// 65536 * VR_HotBlade_Level(self.holsterweaponinst4, 15) + 1048576 * VR_HotBlade_Level(self.holsterweaponinst5, 15);
	t1 = 65536.0f * qc::VR_HotBlade_Level (heatRecord (self->holsterweaponinst4), 15.0f);
	t0 = t0 + t1;
	t1 = 1048576.0f * qc::VR_HotBlade_Level (heatRecord (self->holsterweaponinst5), 15.0f);
	t0 = t0 + t1;
	self.set (&qfields::vr_hot_hud2, t0);
	// };
}

// vr_hotblade.qc:360
void VR_HotBlade_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_Frame);
	float dt, t0;
	int t;
	// if(!cvar_hget(cvarh_vr_hotblade))
	t0 = qbi::cvar_hget (G->cvarh_vr_hotblade);
	if (!QI (t0))
	{
		// self.vr_hot_hud = 0;
		self.set (&qfields::vr_hot_hud, 0.0f);
		// self.vr_hot_hud2 = 0;
		self.set (&qfields::vr_hot_hud2, 0.0f);
		// if(!vr_hot_off_cleared)
		if (!QI (G->vr_hot_off_cleared))
		{
			// vr_hot_off_cleared = TRUE;
			G->vr_hot_off_cleared = 1.0f;
			// for(t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
			t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!t)
					break;
				// t.vr_hot_glow = 0;
				Ent (t).set (&qfields::vr_hot_glow, 0.0f);
				// }
				t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
			}
		}
		// return;
		return;
	}
	// vr_hot_off_cleared = FALSE;
	G->vr_hot_off_cleared = 0.0f;
	// if(time >= self.vr_hot_next || self.vr_hot_next > time + 1)
	if (G->time >= self->vr_hot_next || self->vr_hot_next > (G->time + 1.0f))
	{
		// float dt = min(0.2, max(0, time - self.vr_hot_last));
		dt = qbi::min_ (0.200000003f, qbi::max_ (0.0f, G->time - self->vr_hot_last));
		// self.vr_hot_last = time;
		self.set (&qfields::vr_hot_last, G->time);
		// self.vr_hot_next = time + VR_HOT_TICK;
		self.set (&qfields::vr_hot_next, G->time + qk::VR_HOT_TICK);
		// VR_HotBlade_HandTick(cVR_OffHand, dt);
		qc::VR_HotBlade_HandTick (self, qk::cVR_OffHand, dt);
		// VR_HotBlade_HandTick(cVR_MainHand, dt);
		qc::VR_HotBlade_HandTick (self, qk::cVR_MainHand, dt);
	}
	// VR_HotBlade_Lying();
	qc::VR_HotBlade_Lying ();
	// VR_HotBlade_Hud();
	qc::VR_HotBlade_Hud (self);
	// };
}

// blades (his VR note 2026-12-04: "My hand always gets burned first and the bayonet doesn't seem to react to the fire"):
// whether a flame touching `p`'s hand `xHand` leaves it alone now: its blade was in a fire within guardFor (its hand
// tick found it there) and the hand itself is not in one (VR_HotBlade_FireAt at the hand: the same fire the blade's
// metal is tested by). vr_burning.cpp's map flames and a torch in the other hand ask.
float VR_HotBlade_HandGuarded (Ent p, float xHand)
{
	QCPP_VM ();
	const int num = p.ofs () != 0 ? NUM_FOR_EDICT (p.ed ()) : 0;
	if (num <= 0 || num > MAX_SCOREBOARD || !qbi::cvar_hget (G->cvarh_vr_hotblade))
		return 0.0f;
	const float at = bladeInFireAt.get (num - 1).at[xHand == qk::cVR_OffHand ? 0 : 1];
	if (at <= 0.0f || G->time < at || G->time > at + guardFor)
		return 0.0f;
	// (in the fire itself: the hand's point and every point handDeep units round it level are; FireAt's flames are
	// generous, a short blade's fist by its edge counted in)
	const glm::vec3 hand = xHand == qk::cVR_OffHand ? E (p)->offhandpos : E (p)->handpos;
	constexpr float handDeep = 3.0f;
	const glm::vec3 round[] {glm::vec3 (0.0f),
	                         glm::vec3 (handDeep, 0.0f, 0.0f),
	                         glm::vec3 (-handDeep, 0.0f, 0.0f),
	                         glm::vec3 (0.0f, handDeep, 0.0f),
	                         glm::vec3 (0.0f, -handDeep, 0.0f)};
	for (const glm::vec3& d : round)
	{
		if (QCPP_SEQ (qc::VR_HotBlade_FireAt (hand + d), qstr::empty))
			return 1.0f; // (not deep in it: spared)
	}
	return 0.0f;
}

// vr_hotblade.qc:394
game::Str VR_HotBlade_Desc (Ent r, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_Desc);
	float left, t0, t1;
	// if(r == world)
	if (r == G->world)
	{
		// return "none";
		return qstr::none;
	}
	// float left = max(0, r.wi_hot_end - time);
	left = qbi::max_ (0.0f, E (r)->wi_hot_end - G->time);
	// return sprintf("wid %g #%g heat %.2f glow %.2f hot %g left %.1f", xWid, r.wi_uid, VR_HotBlade_BuildUp(r),
	// VR_HotBlade_Glow(r), VR_HotBlade_IsHot(r), left);
	t0 = qc::VR_HotBlade_BuildUp (r);
	t1 = qc::VR_HotBlade_Glow (r);
	F (OFS_RETURN) = qc::VR_HotBlade_IsHot (r);
	return bi::sprintf (qstr::wid_g_g_heat_2f_glow, xWid, E (r)->wi_uid, t0, t1, F (OFS_RETURN), left);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HotBlade_Heatable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HotBlade_Heatable (F (OFS_PARM0));
}
void VR_HotBlade_BuildUp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HotBlade_BuildUp (Ent (I (OFS_PARM0)));
}
void VR_HotBlade_IsHot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HotBlade_IsHot (Ent (I (OFS_PARM0)));
}
void VR_HotBlade_Glow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HotBlade_Glow (Ent (I (OFS_PARM0)));
}
void VR_HotBlade_HotIn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_HotBlade_HotIn (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_HotBlade_Extra ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HotBlade_Extra (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_HotBlade_Struck ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_Struck (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3), QV (OFS_PARM4), QV (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_HotBlade_ThingHot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HotBlade_ThingHot (Ent (I (OFS_PARM0)));
}
void VR_HotBlade_ThrownExtra ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HotBlade_ThrownExtra (Ent (I (OFS_PARM0)));
}
void VR_HotBlade_ThrownStruck ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_ThrownStruck (Ent (I (OFS_PARM0)),
	                              Ent (I (OFS_PARM1)),
	                              Ent (I (OFS_PARM2)),
	                              F (OFS_PARM3),
	                              QV (OFS_PARM4),
	                              QV (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_HotBlade_FireAt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_HotBlade_FireAt (QV (OFS_PARM0)).id ();
}
void VR_HotBlade_Heat ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_Heat (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_HotBlade_Lying ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_Lying ();
	QCPP_DONEG ();
}
void VR_HotBlade_Cool ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_Cool (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_HotBlade_HandTick ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_HandTick (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_HotBlade_Level ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HotBlade_Level (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_HotBlade_Hud ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_Hud (game::self ());
	QCPP_DONEG ();
}
void VR_HotBlade_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_HotBlade_Desc ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_HotBlade_Desc (Ent (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
} // namespace qct
