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
#include "vr_attrs.h"

namespace
{
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;

} // namespace

// AD aliases share a class type. Other campaigns use the original monster names.
bool game::canBeElite (Ent e)
{
	if (e->vr_ag)
		return true;
	switch (static_cast<int> (e->ad_classtype))
	{
		case static_cast<int> (qk::ad_CT_MONJUSTICE):
		case static_cast<int> (qk::ad_CT_MONJUDGE):
		case static_cast<int> (qk::ad_CT_MONKNIGHT):
		case static_cast<int> (qk::ad_CT_MONHELLK):
		case static_cast<int> (qk::ad_CT_MONDCROSS):
		case static_cast<int> (qk::ad_CT_MONDGUARD):
		case static_cast<int> (qk::ad_CT_MONDGUARDQ):
		case static_cast<int> (qk::ad_CT_MONDKNIGHT):
		case static_cast<int> (qk::ad_CT_MONDPRINCE):
		case static_cast<int> (qk::ad_CT_MONDLORD):
		case static_cast<int> (qk::ad_CT_MONDSERG):
		case static_cast<int> (qk::ad_CT_MONSPIDER):
		case static_cast<int> (qk::ad_CT_MINIONSPIDER):
		case static_cast<int> (qk::ad_CT_MONSKULLW):
		case static_cast<int> (qk::ad_CT_MONLOSTSOUL):
		case static_cast<int> (qk::ad_CT_MINIONLOSTSOUL):
		case static_cast<int> (qk::ad_CT_MONGAUNT):
		case static_cast<int> (qk::ad_CT_MINIONGAUNT):
		case static_cast<int> (qk::ad_CT_MONGARGOYLE):
		case static_cast<int> (qk::ad_CT_MINIONGARGOYLE):
		case static_cast<int> (qk::ad_CT_MONMINOTAUR):
		case static_cast<int> (qk::ad_CT_MONVORELING):
		case static_cast<int> (qk::ad_CT_MINIONVORELING):
		case static_cast<int> (qk::ad_CT_MONDFURY):
		case static_cast<int> (qk::ad_CT_MONCENTURION):
		case static_cast<int> (qk::ad_CT_MONWRAITH):
		case static_cast<int> (qk::ad_CT_MONZOMBIEK):
		case static_cast<int> (qk::ad_CT_MONMUMMY):
		case static_cast<int> (qk::ad_CT_MONZOMBIE):
		case static_cast<int> (qk::ad_CT_MONWIZARD):
		case static_cast<int> (qk::ad_CT_MINIONWIZARD):
		case static_cast<int> (qk::ad_CT_MONDOG):
		case static_cast<int> (qk::ad_CT_MONDEMON):
		case static_cast<int> (qk::ad_CT_MONSHAL):
		case static_cast<int> (qk::ad_CT_MONSHAM):
			return true;
	}
	const int c = e->classname.id ();
	return QCPP_SEQ (c, QS ("monster_dog")) || QCPP_SEQ (c, QS ("monster_zombie")) ||
	       QCPP_SEQ (c, QS ("monster_wizard")) || QCPP_SEQ (c, QS ("monster_demon1")) ||
	       QCPP_SEQ (c, QS ("monster_shalrath")) || QCPP_SEQ (c, QS ("monster_shambler")) ||
	       QCPP_SEQ (c, QS ("monster_gremlin")) || QCPP_SEQ (c, QS ("monster_scourge")) ||
	       QCPP_SEQ (c, QS ("monster_mummy")) || QCPP_SEQ (c, QS ("monster_wrath")) ||
	       QCPP_SEQ (c, QS ("monster_super_wrath")) || QCPP_SEQ (c, QS ("monster_morph")) ||
	       QCPP_SEQ (c, QS ("monster_lava_man")) || QCPP_SEQ (c, QS ("monster_brute"));
}

namespace qc
{

// vr_attrs.qc:19
game::Str VR_Attr_Name (float bit)
{
	QCPP_FN (VR_Attr_Name);
	if (bit == qk::VR_ATTR_INFECTED)
	{
		return QS ("infected");
	}
	if (bit == qk::VR_ATTR_ELITE)
	{
		return QS ("elite");
	}
	return QS ("");
}

// vr_attrs.qc:27
float VR_Attr_StatOf (float bit, float stat)
{
	QCPP_FN (VR_Attr_StatOf);
	if (bit != qk::VR_ATTR_ELITE)
	{
		// (infected: as it was)
		return 1.0f;
	}
	if (stat == qk::VR_ATTR_ST_FIRERATE)
	{
		return qbi::max_ (0.0500000007f, qvr::vr_elite_firerate.value);
	}
	if (stat == qk::VR_ATTR_ST_REACTION)
	{
		return qbi::max_ (0.0f, qvr::vr_elite_reaction.value);
	}
	if (stat == qk::VR_ATTR_ST_ACCURACY)
	{
		return qbi::max_ (0.0500000007f, qvr::vr_elite_accuracy.value);
	}
	if (stat == qk::VR_ATTR_ST_AGGRESSION)
	{
		return qbi::max_ (0.0f, qvr::vr_elite_aggression.value);
	}
	if (stat == qk::VR_ATTR_ST_SPEED)
	{
		return qbi::max_ (0.0f, qvr::vr_elite_speed.value);
	}
	if (stat == qk::VR_ATTR_ST_MELEE)
	{
		return qbi::min_ (3.0f, qbi::max_ (0.100000001f, qvr::vr_elite_melee.value));
	}
	if (stat == qk::VR_ATTR_ST_PAIN)
	{
		return qbi::min_ (1.0f, qbi::max_ (0.0f, qvr::vr_elite_pain.value));
	}
	if (stat == qk::VR_ATTR_ST_AIMLAG)
	{
		return qbi::max_ (0.0f, qvr::vr_elite_aimlag.value);
	}
	if (stat == qk::VR_ATTR_ST_TURN)
	{
		return qbi::max_ (0.100000001f, qvr::vr_elite_turn.value);
	}
	if (stat == qk::VR_ATTR_ST_HEALTH)
	{
		return qbi::max_ (0.100000001f, qvr::vr_elite_health.value);
	}
	if (stat == qk::VR_ATTR_ST_RECOVER)
	{
		return qbi::min_ (4.0f, qbi::max_ (0.25f, qvr::vr_elite_recover.value));
	}
	if (stat == qk::VR_ATTR_ST_GETUP)
	{
		return qbi::min_ (4.0f, qbi::max_ (0.25f, qvr::vr_elite_getup.value));
	}
	if (stat == qk::VR_ATTR_ST_STEADY)
	{
		return qbi::min_ (10.0f, qbi::max_ (0.100000001f, qvr::vr_elite_steady.value));
	}
	return 1.0f;
}

// vr_attrs.qc:49
float VR_Attrs (Ent e)
{
	QCPP_FN (VR_Attrs);
	float ternary;
	float a = E (e)->vr_attrs - (float)((int)E (e)->vr_attrs & (int)qk::VR_ATTR_INFECTED);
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
	QCPP_FN (VR_Attr_Mult);
	float a = qc::VR_Attrs (e);
	if (!QI (a))
	{
		// (none: exactly as before)
		return 1.0f;
	}
	float m = 1.0f;
	// for(bit = 1; bit <= VR_ATTR_LAST; bit = bit * 2)
	float bit = 1.0f;
	while (frame.turn () && (bit <= 2.0f))
	{
		if ((float)((int)a & (int)bit) != 0.0f)
		{
			m = m * qc::VR_Attr_StatOf (bit, stat);
		}
		bit = bit * 2.0f;
	}
	return m;
}

// vr_attrs.qc:74
float VR_Attr_ShrugsPain (Ent e)
{
	QCPP_FN (VR_Attr_ShrugsPain);
	float m = qc::VR_Attr_Mult (e, qk::VR_ATTR_ST_PAIN);
	// (no random number drawn without an attribute)
	return (m < 1.0f) && (qbi::random () >= m);
}

// vr_attrs.qc:80
void VR_Attr_Look (Ent e)
{
	QCPP_FN (VR_Attr_Look);
	float look = E (e)->vr_hum_look - (float)((int)E (e)->vr_hum_look & (int)qk::VR_HUM_LOOK_ELITE);
	if (!e->vr_ag && game::canBeElite (e))
	{
		// Kind 15 is outside the clothing table. Reuse the networked elite and death bits.
		e.set (&qfields::vr_hum_look, ((int)e->vr_attrs & (int)qk::VR_ATTR_ELITE) ? 15 * 16 + qk::VR_HUM_LOOK_ELITE : 0);
		return;
	}
	if ((((float)((int)E (e)->vr_attrs & (int)qk::VR_ATTR_ELITE)) && E (e)->vr_ag) && !(float)((int)look & (int)4096.0f))
	{
		e.set (&qfields::vr_hum_look, (look != 0.0f ? look : E (e)->vr_ag_kind * 16.0f) + qk::VR_HUM_LOOK_ELITE);
		return;
	}
	if (E (e)->vr_ag && !(float)((int)look & (int)15.0f))
	{
		// (the kind's row alone was for the dye)
		look = 0.0f;
	}
	e.set (&qfields::vr_hum_look, look);
}

// vr_attrs.qc:98
void VR_Attr_Gain (Ent e, float bit, float on)
{
	QCPP_FN (VR_Attr_Gain);
	if (bit != qk::VR_ATTR_ELITE)
	{
		return;
	}
	float h = qc::VR_Attr_StatOf (bit, qk::VR_ATTR_ST_HEALTH);
	float t = qc::VR_Attr_StatOf (bit, qk::VR_ATTR_ST_TURN);
	if (!QI (on))
	{
		h = 1.0f / h;
		t = 1.0f / t;
	}
	if (e->vr_ag && E (e)->health > 0.0f)
	{
		e.set (&qfields::health, qbi::max_ (1.0f, qbi::ceil (E (e)->health * h)));
	}
	if (e->vr_ag && E (e)->max_health > 0.0f)
	{
		e.set (&qfields::max_health, qbi::max_ (1.0f, qbi::ceil (E (e)->max_health * h)));
	}
	// (20: walkmonster_start_go's own when none was set)
	e.set (&qfields::yaw_speed, (E (e)->yaw_speed != 0.0f ? E (e)->yaw_speed : 20.0f) * t);
}

// vr_attrs.qc:122
void VR_Attr_Set (Ent e, float bit, float on)
{
	QCPP_FN (VR_Attr_Set);
	if (bit == qk::VR_ATTR_INFECTED)
	{
		if (on && !E (e)->vr_mg3_infected)
		{
			e.set (&qfields::vr_mg3_infected, qk::MG3_INFECTED_ZOMBIE);
			qc::VR_Infect_Precache (qk::MG3_INFECTED_ZOMBIE);
			return;
		}
		if (!QI (on))
		{
			e.set (&qfields::vr_mg3_infected, 0.0f);
		}
		return;
	}
	float had = (float)((int)E (e)->vr_attrs & (int)bit) != 0.0f;
	if (on && (!had))
	{
		e.set (&qfields::vr_attrs, (float)((int)E (e)->vr_attrs | (int)bit));
		qc::VR_Attr_Gain (e, bit, 1.0f);
	}
	else if ((!on) && had)
	{
		e.set (&qfields::vr_attrs, E (e)->vr_attrs - bit);
		qc::VR_Attr_Gain (e, bit, 0.0f);
	}
	qc::VR_Attr_Look (e);
}

// vr_attrs.qc:155
float VR_Elite_Rolls (Ent e, float chance)
{
	QCPP_FN (VR_Elite_Rolls);
	// (skill: set at worldspawn too since elitereload, before the map's entities spawn: world.cpp)
	if (!game::canBeElite (e) ||
	    ((!qvr::vr_elite_spawn.value || (G->skill < 2.0f) || (G->vr_agr_hold > 0.0f)) || G->vr_ar_hold_roll) ||
	    G->deathmatch || (float)((int)E (e)->vr_attrs & (int)qk::VR_ATTR_ELITE))
	{
		return 0.0f;
	}
	return float (qbi::random () < chance);
}

// vr_attrs.qc:165
void VR_Attr_Spawned (Ent e)
{
	QCPP_FN (VR_Attr_Spawned);
	if (!game::canBeElite (e))
		return;
	// (a map's "vr_attrs" key: taken up as given now, with its gains)
	float keyed = E (e)->vr_attrs;
	e.set (&qfields::vr_attrs, 0.0f);
	// for(bit = 1; bit <= VR_ATTR_LAST; bit = bit * 2)
	float bit = 1.0f;
	while (frame.turn () && (bit <= 2.0f))
	{
		if ((float)((int)keyed & (int)bit) != 0.0f)
		{
			qc::VR_Attr_Set (e, bit, 1.0f);
		}
		bit = bit * 2.0f;
	}
	if (!(float)((int)E (e)->vr_attrs & (int)qk::VR_ATTR_ELITE) && qc::VR_Run_ForcesElite (e))
	{
		// (the run's All Elites: no roll)
		qc::VR_Attr_Set (e, qk::VR_ATTR_ELITE, 1.0f);
		return;
	}
	if (qc::VR_Elite_Rolls (e, qvr::vr_elite_spawn_chance.value) != 0.0f)
	{
		qc::VR_Attr_Set (e, qk::VR_ATTR_ELITE, 1.0f);
		bi::dprint (bi::sprintf (QS ("elite: %s rolled elite (skill %g)\n"), E (e)->classname.bits (), G->skill));
	}
}

// vr_attrs.qc:189
void VR_Attr_Toolgun (Ent e, float xElite)
{
	QCPP_FN (VR_Attr_Toolgun);
	if (!game::canBeElite (e))
		return;
	qc::VR_Attr_Set (e, qk::VR_ATTR_ELITE, float (xElite != 0.0f));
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
	QCPP_FN (VR_Attr_UiName);
	// string(float i) VR_Attr_UiName = { return VR_Attr_Name(pow(2, max(0, floor(i)))); };
	return qc::VR_Attr_Name (bi::pow (2.0f, qbi::max_ (0.0f, qbi::floor (i))));
}

// vr_attrs.qc:198
void VR_Attr_Cmd (float bit, float on, Ent m)
{
	QCPP_FN (VR_Attr_Cmd);
	float t0;
	if (!m)
	{
		int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
		float best = 999999.0f;
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			if ((t0 && (t0 != 0.0f) && (E (e)->health > 0.0f)) && QF (p) &&
			    (qbi::vlen (E (e)->origin - E (p)->origin) < best))
			{
				best = qbi::vlen (E (e)->origin - E (p)->origin);
				m = Ent (e);
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
	}
	if (QCPP_ENOT (m) || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER))
	{
		bi::bprint (QS ("vr_attr_set: no monster there\n"));
		return;
	}
	qc::VR_Attr_Set (m, bit, on);
	int ternary = on != 0.0f ? QS ("now").id () : QS ("no longer").id ();
	t0 = qc::VR_Attr_Name (bit).bits ();
	float t90 = qc::VR_Attrs (m);
	bi::bprint (bi::sprintf (QS ("vr_attr_set: %s %s %s: attributes %g, look %g, health %g\n"),
	                         E (m)->classname.bits (),
	                         ternary,
	                         t0,
	                         t90,
	                         E (m)->vr_hum_look,
	                         E (m)->health));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
