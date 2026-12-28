// vr_attrs.cpp -- the game code of QuakeC's vr_attrs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/vr_run.h"
#include "gview/vr_attrs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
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
constexpr int VR_Attr_Name = 19867;
constexpr int VR_Attr_StatOf = 19868;
constexpr int VR_Attrs = 19869;
constexpr int VR_Attr_Mult = 19870;
constexpr int VR_Attr_ShrugsPain = 19871;
constexpr int VR_Attr_Look = 19872;
constexpr int VR_Attr_Gain = 19873;
constexpr int VR_Attr_Set = 19874;
constexpr int VR_Elite_Rolls = 19875;
constexpr int VR_Attr_Spawned = 19876;
constexpr int VR_Attr_Toolgun = 19877;
constexpr int VR_Attr_UiCount = 19878;
constexpr int VR_Attr_UiName = 19879;
constexpr int VR_Attr_Cmd = 19880;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm elite {61605}; // "elite"
constexpr game::StrImm elite_s_rolled_elite_skill_g {71477}; // "elite: %s rolled elite (skill %g)\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm infected {71476}; // "infected"
constexpr game::StrImm no_longer {71481}; // "no longer"
constexpr game::StrImm now {71480}; // "now"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_attr_set_no_monster_there {71478}; // "vr_attr_set: no monster there\n"
constexpr game::StrImm vr_attr_set_s_s_s {71479}; // "vr_attr_set: %s %s %s: attributes %g, look %g, health %g\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_attrs.qc:19
game::Str VR_Attr_Name (float bit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_Name);
	// if(bit == VR_ATTR_INFECTED) { return "infected"; }
	if (bit == qk::VR_ATTR_INFECTED)
	{
		return qstr::infected;
	}
	// if(bit == VR_ATTR_ELITE) { return "elite"; }
	if (bit == qk::VR_ATTR_ELITE)
	{
		return qstr::elite;
	}
	// return "";
	return qstr::empty;
}

// vr_attrs.qc:27
float VR_Attr_StatOf (float bit, float stat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_StatOf);
	// if(bit != VR_ATTR_ELITE)
	if (bit != qk::VR_ATTR_ELITE)
	{
		// return 1; // (infected: as it was)
		return 1.0f;
	}
	// if(stat == VR_ATTR_ST_FIRERATE) { return max(0.05, cvar_hget(cvarh_vr_elite_firerate)); }
	if (stat == qk::VR_ATTR_ST_FIRERATE)
	{
		return qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_elite_firerate));
	}
	// if(stat == VR_ATTR_ST_REACTION) { return max(0, cvar_hget(cvarh_vr_elite_reaction)); }
	if (stat == qk::VR_ATTR_ST_REACTION)
	{
		return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_elite_reaction));
	}
	// if(stat == VR_ATTR_ST_ACCURACY) { return max(0.05, cvar_hget(cvarh_vr_elite_accuracy)); }
	if (stat == qk::VR_ATTR_ST_ACCURACY)
	{
		return qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_elite_accuracy));
	}
	// if(stat == VR_ATTR_ST_AGGRESSION) { return max(0, cvar_hget(cvarh_vr_elite_aggression)); }
	if (stat == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_elite_aggression));
	}
	// if(stat == VR_ATTR_ST_SPEED) { return max(0, cvar_hget(cvarh_vr_elite_speed)); }
	if (stat == qk::VR_ATTR_ST_SPEED)
	{
		return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_elite_speed));
	}
	// if(stat == VR_ATTR_ST_MELEE) { return min(3, max(0.1, cvar_hget(cvarh_vr_elite_melee))); }
	if (stat == qk::VR_ATTR_ST_MELEE)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_melee);
		F (OFS_RETURN) = qbi::max_ (0.100000001f, F (OFS_RETURN));
		return qbi::min_ (3.0f, F (OFS_RETURN));
	}
	// if(stat == VR_ATTR_ST_PAIN) { return min(1, max(0, cvar_hget(cvarh_vr_elite_pain))); }
	if (stat == qk::VR_ATTR_ST_PAIN)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_pain);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		return qbi::min_ (1.0f, F (OFS_RETURN));
	}
	// if(stat == VR_ATTR_ST_AIMLAG) { return max(0, cvar_hget(cvarh_vr_elite_aimlag)); }
	if (stat == qk::VR_ATTR_ST_AIMLAG)
	{
		return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_elite_aimlag));
	}
	// if(stat == VR_ATTR_ST_TURN) { return max(0.1, cvar_hget(cvarh_vr_elite_turn)); }
	if (stat == qk::VR_ATTR_ST_TURN)
	{
		return qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_elite_turn));
	}
	// if(stat == VR_ATTR_ST_HEALTH) { return max(0.1, cvar_hget(cvarh_vr_elite_health)); }
	if (stat == qk::VR_ATTR_ST_HEALTH)
	{
		return qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_elite_health));
	}
	// if(stat == VR_ATTR_ST_RECOVER) { return min(4, max(0.25, cvar_hget(cvarh_vr_elite_recover))); }
	if (stat == qk::VR_ATTR_ST_RECOVER)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_recover);
		F (OFS_RETURN) = qbi::max_ (0.25f, F (OFS_RETURN));
		return qbi::min_ (4.0f, F (OFS_RETURN));
	}
	// if(stat == VR_ATTR_ST_GETUP) { return min(4, max(0.25, cvar_hget(cvarh_vr_elite_getup))); }
	if (stat == qk::VR_ATTR_ST_GETUP)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_getup);
		F (OFS_RETURN) = qbi::max_ (0.25f, F (OFS_RETURN));
		return qbi::min_ (4.0f, F (OFS_RETURN));
	}
	// if(stat == VR_ATTR_ST_STEADY) { return min(10, max(0.1, cvar_hget(cvarh_vr_elite_steady))); }
	if (stat == qk::VR_ATTR_ST_STEADY)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_steady);
		F (OFS_RETURN) = qbi::max_ (0.100000001f, F (OFS_RETURN));
		return qbi::min_ (10.0f, F (OFS_RETURN));
	}
	// return 1;
	return 1.0f;
}

// vr_attrs.qc:49
float VR_Attrs (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attrs);
	float a, ternary;
	// float a = e.vr_attrs - (e.vr_attrs & VR_ATTR_INFECTED);
	a = E (e)->vr_attrs - (float)((int)E (e)->vr_attrs & (int)qk::VR_ATTR_INFECTED);
	// return a | (e.vr_mg3_infected ? VR_ATTR_INFECTED : 0);
	if (E (e)->vr_mg3_infected != 0.0f)
	{
		ternary = qk::VR_ATTR_INFECTED;
	}
	else
	{
		ternary = 0.0f;
	}
	return (float)((int)a | (int)ternary);
}

// vr_attrs.qc:55
float VR_Attr_Mult (Ent e, float stat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_Mult);
	float a, m, bit;
	// float a = VR_Attrs(e);
	a = qc::VR_Attrs (e);
	// if(!a)
	if (!QI (a))
	{
		// return 1; // (none: exactly as before)
		return 1.0f;
	}
	// float m = 1;
	m = 1.0f;
	// for(bit = 1; bit <= VR_ATTR_LAST; bit = bit * 2)
	bit = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(bit <= 2.0f))
			break;
		// if(a & bit)
		if ((float)((int)a & (int)bit) != 0.0f)
		{
			// m = m * VR_Attr_StatOf(bit, stat);
			m = m * qc::VR_Attr_StatOf (bit, stat);
		}
		// }
		bit = bit * 2.0f;
	}
	// return m;
	return m;
}

// vr_attrs.qc:74
float VR_Attr_ShrugsPain (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_ShrugsPain);
	float t1 = F (86981); // (read before written on a path: the VM's slot)
	float m, t0;
	// float m = VR_Attr_Mult(e, VR_ATTR_ST_PAIN);
	m = qc::VR_Attr_Mult (e, qk::VR_ATTR_ST_PAIN);
	// return m < 1 && random() >= m; // (no random number drawn without an attribute)
	t0 = m < 1.0f;
	if (QI (t0))
	{
		t1 = qbi::random () >= m;
	}
	return t0 && t1;
}

// vr_attrs.qc:80
void VR_Attr_Look (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_Look);
	float look, ternary, t0, t1;
	// float look = e.vr_hum_look - (e.vr_hum_look & VR_HUM_LOOK_ELITE);
	look = E (e)->vr_hum_look - (float)((int)E (e)->vr_hum_look & (int)qk::VR_HUM_LOOK_ELITE);
	// if((e.vr_attrs & VR_ATTR_ELITE) && e.vr_ag && !(look & 4096))
	t0 = (float)((int)E (e)->vr_attrs & (int)qk::VR_ATTR_ELITE);
	t1 = E (e)->vr_ag;
	if ((t0 && t1) && !(float)((int)look & (int)4096.0f))
	{
		// e.vr_hum_look = (look ? look : e.vr_ag_kind * 16) + VR_HUM_LOOK_ELITE;
		if (look != 0.0f)
		{
			ternary = look;
		}
		else
		{
			ternary = E (e)->vr_ag_kind * 16.0f;
		}
		e.set (&qfields::vr_hum_look, ternary + qk::VR_HUM_LOOK_ELITE);
		// return;
		return;
	}
	// if(e.vr_ag && !(look & 15))
	t0 = E (e)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)look & (int)15.0f);
	}
	if (t0 && t1)
	{
		// look = 0; // (the kind's row alone was for the dye)
		look = 0.0f;
	}
	// e.vr_hum_look = look;
	e.set (&qfields::vr_hum_look, look);
	// };
}

// vr_attrs.qc:98
void VR_Attr_Gain (Ent e, float bit, float on)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_Gain);
	float h, t, ternary;
	// if(bit != VR_ATTR_ELITE)
	if (bit != qk::VR_ATTR_ELITE)
	{
		// return;
		return;
	}
	// float h = VR_Attr_StatOf(bit, VR_ATTR_ST_HEALTH);
	h = qc::VR_Attr_StatOf (bit, qk::VR_ATTR_ST_HEALTH);
	// float t = VR_Attr_StatOf(bit, VR_ATTR_ST_TURN);
	t = qc::VR_Attr_StatOf (bit, qk::VR_ATTR_ST_TURN);
	// if(!on)
	if (!QI (on))
	{
		// h = 1 / h;
		h = 1.0f / h;
		// t = 1 / t;
		t = 1.0f / t;
	}
	// if(e.health > 0)
	if (E (e)->health > 0.0f)
	{
		// e.health = max(1, ceil(e.health * h));
		F (OFS_RETURN) = qbi::ceil (E (e)->health * h);
		F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
		e.set (&qfields::health, F (OFS_RETURN));
	}
	// if(e.max_health > 0)
	if (E (e)->max_health > 0.0f)
	{
		// e.max_health = max(1, ceil(e.max_health * h));
		F (OFS_RETURN) = qbi::ceil (E (e)->max_health * h);
		F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
		e.set (&qfields::max_health, F (OFS_RETURN));
	}
	// e.yaw_speed = (e.yaw_speed ? e.yaw_speed : 20) * t; // (20: walkmonster_start_go's own when none was set)
	if (E (e)->yaw_speed != 0.0f)
	{
		ternary = E (e)->yaw_speed;
	}
	else
	{
		ternary = 20.0f;
	}
	e.set (&qfields::yaw_speed, ternary * t);
	// };
}

// vr_attrs.qc:122
void VR_Attr_Set (Ent e, float bit, float on)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_Set);
	float had, t0;
	// if(bit == VR_ATTR_INFECTED)
	if (bit == qk::VR_ATTR_INFECTED)
	{
		// if(on && !e.vr_mg3_infected)
		t0 = on != 0.0f;
		if (QI (t0))
		{
			t0 = !E (e)->vr_mg3_infected;
		}
		if (on && t0)
		{
			// e.vr_mg3_infected = MG3_INFECTED_ZOMBIE;
			e.set (&qfields::vr_mg3_infected, qk::MG3_INFECTED_ZOMBIE);
			// VR_Infect_Precache(MG3_INFECTED_ZOMBIE);
			qc::VR_Infect_Precache (qk::MG3_INFECTED_ZOMBIE);
			// return;
			return;
		}
		// else if(!on)
		if (!QI (on))
		{
			// e.vr_mg3_infected = 0;
			e.set (&qfields::vr_mg3_infected, 0.0f);
		}
		// return;
		return;
	}
	// float had = (e.vr_attrs & bit) != 0;
	had = (float)((int)E (e)->vr_attrs & (int)bit) != 0.0f;
	// if(on && !had)
	if (on && (!had))
	{
		// e.vr_attrs = e.vr_attrs | bit;
		e.set (&qfields::vr_attrs, (float)((int)E (e)->vr_attrs | (int)bit));
		// VR_Attr_Gain(e, bit, TRUE);
		qc::VR_Attr_Gain (e, bit, 1.0f);
		// else if(!on && had)
	}
	else if ((!on) && had)
	{
		// e.vr_attrs = e.vr_attrs - bit;
		e.set (&qfields::vr_attrs, E (e)->vr_attrs - bit);
		// VR_Attr_Gain(e, bit, FALSE);
		qc::VR_Attr_Gain (e, bit, 0.0f);
	}
	// VR_Attr_Look(e);
	qc::VR_Attr_Look (e);
	// };
}

// vr_attrs.qc:155
float VR_Elite_Rolls (Ent e, float chance)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Elite_Rolls);
	float t0, t1;
	// if(!cvar_hget(cvarh_vr_elite_spawn) || skill < 2 || vr_agr_hold > 0 || vr_ar_hold_roll || !e.vr_ag || deathmatch ||
	// (skill: set at worldspawn too since elitereload, before the map's entities spawn: world.cpp)
	t0 = !qbi::cvar_hget (G->cvarh_vr_elite_spawn);
	t0 = t0 || (G->skill < 2.0f);
	t1 = G->vr_agr_hold > 0.0f;
	t0 = (t0 || t1) || G->vr_ar_hold_roll;
	if (!QI (t0))
	{
		t1 = !E (e)->vr_ag;
	}
	t0 = (t0 || t1) || G->deathmatch;
	if (!QI (t0))
	{
		// (e.vr_attrs & VR_ATTR_ELITE))
		t1 = (float)((int)E (e)->vr_attrs & (int)qk::VR_ATTR_ELITE);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return random() < chance;
	t0 = qbi::random () < chance;
	return t0;
}

// vr_attrs.qc:165
void VR_Attr_Spawned (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_Spawned);
	float keyed, bit;
	int t0;
	// float keyed = e.vr_attrs; // (a map's "vr_attrs" key: taken up as given now, with its gains)
	keyed = E (e)->vr_attrs;
	// e.vr_attrs = 0;
	e.set (&qfields::vr_attrs, 0.0f);
	// for(bit = 1; bit <= VR_ATTR_LAST; bit = bit * 2)
	bit = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(bit <= 2.0f))
			break;
		// if(keyed & bit)
		if ((float)((int)keyed & (int)bit) != 0.0f)
		{
			// VR_Attr_Set(e, bit, TRUE);
			qc::VR_Attr_Set (e, bit, 1.0f);
		}
		// }
		bit = bit * 2.0f;
	}
	// if(!(e.vr_attrs & VR_ATTR_ELITE) && VR_Run_ForcesElite(e))
	t0 = QI (!(float)((int)E (e)->vr_attrs & (int)qk::VR_ATTR_ELITE));
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_Run_ForcesElite (e);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// VR_Attr_Set(e, VR_ATTR_ELITE, TRUE); // (the run's All Elites: no roll)
		qc::VR_Attr_Set (e, qk::VR_ATTR_ELITE, 1.0f);
		// };
		return;
	}
	// else if(VR_Elite_Rolls(e, cvar_hget(cvarh_vr_elite_spawn_chance)))
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_spawn_chance);
	t0 = QI (qc::VR_Elite_Rolls (e, F (OFS_RETURN)) != 0.0f);
	if (t0)
	{
		// VR_Attr_Set(e, VR_ATTR_ELITE, TRUE);
		qc::VR_Attr_Set (e, qk::VR_ATTR_ELITE, 1.0f);
		// dprint(sprintf("elite: %s rolled elite (skill %g)\n", e.classname, skill));
		bi::dprint (bi::sprintf (qstr::elite_s_rolled_elite_skill_g, E (e)->classname.bits (), G->skill));
	}
	// };
}

// vr_attrs.qc:189
void VR_Attr_Toolgun (Ent e, float xElite)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_Toolgun);
	// VR_Attr_Set(e, VR_ATTR_ELITE, xElite != 0);
	qc::VR_Attr_Set (e, qk::VR_ATTR_ELITE, float (xElite != 0.0f));
	// };
}

// vr_attrs.qc:195
float VR_Attr_UiCount ()
{
	const FnFrame frame (fnum::VR_Attr_UiCount);
	// float() VR_Attr_UiCount = { return 2; };
	return 2.0f;
}

// vr_attrs.qc:196
game::Str VR_Attr_UiName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_UiName);
	// string(float i) VR_Attr_UiName = { return VR_Attr_Name(pow(2, max(0, floor(i)))); };
	F (OFS_RETURN) = qbi::floor (i);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	return qc::VR_Attr_Name (bi::pow (2.0f, F (OFS_RETURN)));
}

// vr_attrs.qc:198
void VR_Attr_Cmd (float bit, float on, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_Cmd);
	float t1 = F (86981); // (read before written on a path: the VM's slot)
	float best, t0;
	int p, e, ternary;
	// if(!m)
	if (!m)
	{
		// entity p = VR_Player();
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// float best = 999999;
		best = 999999.0f;
		// for(e = nextent(world); e; e = nextent(e))
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if((e.flags & FL_MONSTER) && e.health > 0 && p && vlen(e.origin - p.origin) < best)
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e)->health > 0.0f;
			}
			t0 = (t0 && t1) && QF (p);
			if (QI (t0))
			{
				t1 = qbi::vlen (E (e)->origin - E (p)->origin) < best;
			}
			if (t0 && t1)
			{
				// best = vlen(e.origin - p.origin);
				best = qbi::vlen (E (e)->origin - E (p)->origin);
				// m = e;
				m = Ent (e);
			}
			// }
			e = bi::nextent (Ent (e)).ofs ();
		}
	}
	// if(!m || !(m.flags & FL_MONSTER))
	if (QCPP_ENOT (m) || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER))
	{
		// bprint("vr_attr_set: no monster there\n");
		bi::bprint (qstr::vr_attr_set_no_monster_there);
		// return;
		return;
	}
	// VR_Attr_Set(m, bit, on);
	qc::VR_Attr_Set (m, bit, on);
	// bprint(sprintf("vr_attr_set: %s %s %s: attributes %g, look %g, health %g\n", m.classname, on ? "now" : "no longer",
	if (on != 0.0f)
	{
		ternary = qstr::now.id ();
	}
	else
	{
		ternary = qstr::no_longer.id ();
		// VR_Attr_Name(bit), VR_Attrs(m), m.vr_hum_look, m.health));
	}
	t0 = qc::VR_Attr_Name (bit).bits ();
	F (OFS_RETURN) = qc::VR_Attrs (m);
	bi::bprint (bi::sprintf (qstr::vr_attr_set_s_s_s,
	                         E (m)->classname.bits (),
	                         ternary,
	                         t0,
	                         F (OFS_RETURN),
	                         E (m)->vr_hum_look,
	                         E (m)->health));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Attr_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Attr_Name (F (OFS_PARM0)).id ();
}
void VR_Attr_StatOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attr_StatOf (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Attrs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attrs (Ent (I (OFS_PARM0)));
}
void VR_Attr_Mult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attr_Mult (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Attr_ShrugsPain ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attr_ShrugsPain (Ent (I (OFS_PARM0)));
}
void VR_Attr_Look ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attr_Look (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Attr_Gain ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attr_Gain (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Attr_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attr_Set (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Elite_Rolls ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Elite_Rolls (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Attr_Spawned ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attr_Spawned (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Attr_Toolgun ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attr_Toolgun (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Attr_UiCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attr_UiCount ();
}
void VR_Attr_UiName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Attr_UiName (F (OFS_PARM0)).id ();
}
void VR_Attr_Cmd ()
{
	float* const qg = qcvm->globals;
	qc::VR_Attr_Cmd (F (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
} // namespace qct
