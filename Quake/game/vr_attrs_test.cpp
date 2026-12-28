// vr_attrs_test.cpp -- the game code of QuakeC's vr_attrs_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_attrs_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_atl_ents = 40249;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ATT_Near = 21054;
constexpr int VR_ATT_Knob = 21055;
constexpr int VR_ATT_KnobName = 21056;
constexpr int VR_ATT_Tunable = 21057;
constexpr int VR_ATT_SwingLength = 21058;
constexpr int VR_ATT_Spawn = 21059;
constexpr int VR_ATT_Kind = 21060;
constexpr int VR_ATT_Frame = 21061;
constexpr int VR_ATL_Frame = 21062;
constexpr int VR_Attr_TestOne = 21063;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_attrs_test.qc:31
float VR_ATT_Near (float a, float b)
{
	const FnFrame frame (fnum::VR_ATT_Near);
	// float(float a, float b) VR_ATT_Near = { return fabs(a - b) <= 0.001 * max(1, fabs(b)); };
	return qbi::fabs (a - b) <= (0.00100000005f * qbi::max_ (1.0f, qbi::fabs (b)));
}

// vr_attrs_test.qc:35
float VR_ATT_Knob (Ent g_, float which)
{
	QCPP_FN (VR_ATT_Knob);
	const SelfScope selfScope (g_);
	float v = 0.0f;
	if (which == 0.0f)
	{
		v = qc::VR_AGAI_FireRate (game::self ());
	}
	if (which == 1.0f)
	{
		v = qc::VR_AGAI_Reaction (game::self ());
	}
	if (which == 2.0f)
	{
		v = qc::VR_AGAI_Accuracy (game::self ());
	}
	if (which == 3.0f)
	{
		v = qc::VR_AGAI_Aggression (game::self ());
	}
	if (which == 4.0f)
	{
		v = qc::VR_AG_Speed (game::self ());
	}
	return v;
}

// vr_attrs_test.qc:49
Str VR_ATT_KnobName (float which)
{
	QCPP_FN (VR_ATT_KnobName);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	if (which == 0.0f)
	{
		ternary = QS ("fire rate").id ();
		return Str (ternary);
	}
	if (which == 1.0f)
	{
		ternary_77501 = QS ("reaction").id ();
	}
	else
	{
		if (which == 2.0f)
		{
			ternary_77502 = QS ("accuracy").id ();
		}
		else
		{
			if (which == 3.0f)
			{
				ternary_77503 = QS ("aggressiveness").id ();
			}
			else
			{
				ternary_77503 = QS ("steps").id ();
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_attrs_test.qc:54
float VR_ATT_Tunable (float which)
{
	QCPP_FN (VR_ATT_Tunable);
	if (which == 0.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_elite_firerate);
	}
	if (which == 1.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_elite_reaction);
	}
	if (which == 2.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_elite_accuracy);
	}
	if (which == 3.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_elite_aggression);
	}
	return qbi::cvar_hget (G->cvarh_vr_elite_speed);
}

// vr_attrs_test.qc:64
float VR_ATT_SwingLength (Ent g_)
{
	QCPP_FN (VR_ATT_SwingLength);
	g_.set (&qfields::vr_ag_act, qk::VR_AGP_SWING);
	int t0 = QI (qbi::min_ (1.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_agrunt_melee_speed))));
	t0 = QI (QF (t0) * qc::VR_Attr_Mult (g_, qk::VR_ATTR_ST_MELEE));
	g_.set (&qfields::vr_ag_act_speed, QF (t0));
	float len = qc::VR_AGP_Length (g_);
	g_.set (&qfields::vr_ag_act, 0.0f);
	g_.set (&qfields::vr_ag_act_speed, 1.0f);
	return len;
}

// vr_attrs_test.qc:75
Ent VR_ATT_Spawn (float kind, float wid, float side, float keyed)
{
	QCPP_FN (VR_ATT_Spawn);
	float ternary;
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	glm::vec3 v0 = E (p)->origin;
	if (G->vr_att_dist != 0.0f)
	{
		ternary = G->vr_att_dist;
	}
	else
	{
		ternary = 160.0f;
	}
	v0 = v0 + (G->v_forward * ternary);
	glm::vec3 at = v0 + (G->v_right * side);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 723501, F (OFS_RETURN));
	game::self ().set (&qfields::weapon, wid);
	game::self ().set (&qfields::vr_attrs, keyed);
	qc::VR_AM_Spawn (kind);
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_attrs_test.qc:92
void VR_ATT_Kind (float kind)
{
	QCPP_FN (VR_ATT_Kind);
	float t92, t95;
	float t0, t1, t2;
	int kn = kind == 0.0f ? QS ("grunt").id ()
	                      : (kind == 1.0f ? QS ("enforcer").id ()
	                                      : (kind == 2.0f ? QS ("knight").id () : QS ("death knight").id ()));
	float wid = kind < 2.0f ? WID_ROCKET_LAUNCHER : WID_SWORD;
	int n = qc::VR_ATT_Spawn (kind, wid, -50.0f, 0.0f).ofs ();
	int e = qc::VR_ATT_Spawn (kind, wid, 50.0f, 0.0f).ofs ();
	float h0 = E (e)->health;
	float y0 = E (e)->yaw_speed != 0.0f ? E (e)->yaw_speed : 20.0f;
	qc::VR_Attr_Set (Ent (e), qk::VR_ATTR_ELITE, 1.0f);
	float elite0 = qc::VR_ATT_Knob (Ent (e), 0.0f);
	float k = 0.0f;
	while (frame.turn () && (k < 5.0f))
	{
		float a = qc::VR_ATT_Knob (Ent (n), k);
		float b = qc::VR_ATT_Knob (Ent (e), k);
		t1 = qc::VR_ATT_KnobName (k).bits ();
		float ternary_77515 = a != 0.0f ? b / a : 0.0f;
		F (OFS_RETURN) = qc::VR_ATT_Tunable (k);
		bi::sprintf (QS ("elite: %s: %s %.3f, ordinary %.3f: x%.3f (the tunable's %g)"), kn, t1, b, a, ternary_77515, F (OFS_RETURN));
		t0 = a > 0.0f;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = a * qc::VR_ATT_Tunable (k);
			F (OFS_RETURN) = qc::VR_ATT_Near (b, t2);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
		k = k + 1.0f;
	}
	F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (e), 4.0f);
	t0 = F (OFS_RETURN);
	bi::sprintf (QS ("elite: %s: its steps exactly 1.25x (%.4f)"), kn, t0 / qc::VR_ATT_Knob (Ent (n), 4.0f));
	t0 = F (OFS_RETURN);
	t1 = qc::VR_ATT_Knob (Ent (e), 4.0f);
	t2 = qc::VR_ATT_Knob (Ent (n), 4.0f) * 1.25f;
	F (OFS_RETURN) = qc::VR_ATT_Near (t1, t2);
	qc::VR_AGT_Check (Str (QI (t0)), F (OFS_RETURN));
	float hk = qbi::cvar_hget (G->cvarh_vr_elite_health);
	bi::sprintf (QS ("elite: %s: health %g from %g (x%g), turning %g from %g"), kn, E (e)->health, h0, hk, E (e)->yaw_speed, y0);
	t0 = E (e)->health;
	t1 = F (OFS_RETURN);
	t0 = t0 == qbi::ceil (h0 * hk);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ATT_Near (E (e)->yaw_speed, y0 * qbi::cvar_hget (G->cvarh_vr_elite_turn));
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	float body = E (n)->vr_hum_look != 0.0f ? E (n)->vr_hum_look : kind * 16.0f;
	bi::sprintf (QS ("elite: %s: its look %g: the elite bit over the same weapon's colour (ordinary %g)"),
	             kn,
	             E (e)->vr_hum_look,
	             E (n)->vr_hum_look);
	t0 = (float)((int)E (e)->vr_hum_look & (int)qk::VR_HUM_LOOK_ELITE);
	t1 = F (OFS_RETURN);
	t0 = t0 && ((float)((int)E (e)->vr_hum_look & (int)4095.0f) == body);
	if (QI (t0))
	{
		t2 = !(float)((int)E (n)->vr_hum_look & (int)qk::VR_HUM_LOOK_ELITE);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	float ls = qc::VR_ATT_SwingLength (Ent (e));
	float ln = qc::VR_ATT_SwingLength (Ent (n));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_melee);
	bi::sprintf (QS ("elite: %s: its swing %.3f s, ordinary %.3f s (x%g quicker)"), kn, ls, ln, F (OFS_RETURN));
	t0 = ln > 0.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ATT_Near (ls * qbi::cvar_hget (G->cvarh_vr_elite_melee), ln);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	float shrugs = 0.0f;
	float nshrugs = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 400.0f))
	{
		shrugs = shrugs + qc::VR_Attr_ShrugsPain (Ent (e));
		nshrugs = nshrugs + qc::VR_Attr_ShrugsPain (Ent (n));
		i = i + 1.0f;
	}
	float want = 1.0f - qbi::cvar_hget (G->cvarh_vr_elite_pain);
	bi::sprintf (QS ("elite: %s: pains shrugged %.2f (want %.2f), the ordinary %g"), kn, shrugs / 400.0f, want, nshrugs);
	F (OFS_PARM0) = (shrugs / 400.0f) - want;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (723741, 1, 37); // fabs
	qc::VR_AGT_Check (Str (QI (t0)), float ((F (OFS_RETURN) < 0.0799999982f) && (nshrugs == 0.0f)));
	qc::VR_Attr_Set (Ent (e), qk::VR_ATTR_INFECTED, 1.0f);
	// e.vr_mg3_infected, VR_ATT_Knob(e, 0), e.vr_hum_look), VR_Attrs(e) == (VR_ATTR_INFECTED | VR_ATTR_ELITE) &&
	t0 = qc::VR_Attrs (Ent (e));
	F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (e), 0.0f);
	bi::sprintf (QS ("elite: %s: infected too: attributes %g, row %g, fire rate %.3f, look %g"),
	             kn,
	             t0,
	             E (e)->vr_mg3_infected,
	             F (OFS_RETURN),
	             E (e)->vr_hum_look);
	t0 = F (OFS_RETURN);
	t1 = ((qc::VR_Attrs (Ent (e)) == 3.0f) && (E (e)->vr_mg3_infected == qk::MG3_INFECTED_ZOMBIE)) &&
	     qc::VR_ATT_Near (qc::VR_ATT_Knob (Ent (e), 0.0f), elite0);
	if (QI (t1))
	{
		t2 = (float)((int)E (e)->vr_hum_look & (int)qk::VR_HUM_LOOK_ELITE);
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
	qc::VR_Attr_Set (Ent (e), qk::VR_ATTR_ELITE, 0.0f);
	t0 = qc::VR_ATT_Knob (Ent (e), 0.0f);
	F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (e), 4.0f);
	bi::sprintf (QS ("elite: %s: no longer elite: health %g (was %g), fire rate %.3f, steps %.3f, look %g, row %g"),
	             kn,
	             E (e)->health,
	             h0,
	             t0,
	             F (OFS_RETURN),
	             E (e)->vr_hum_look,
	             E (e)->vr_mg3_infected);
	F (OFS_PARM0) = E (e)->health - h0;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (723811, 1, 37); // fabs
	t1 = F (OFS_RETURN) <= 1.0f;
	if (QI (t1))
	{
		t2 = qc::VR_ATT_Knob (Ent (e), 0.0f);
		t92 = qc::VR_ATT_Near (t2, qc::VR_ATT_Knob (Ent (n), 0.0f));
	}
	t1 = t1 && t92;
	if (QI (t1))
	{
		t2 = qc::VR_ATT_Knob (Ent (e), 4.0f);
		t95 = qc::VR_ATT_Near (t2, qc::VR_ATT_Knob (Ent (n), 4.0f));
	}
	t1 = t1 && t95 && (E (e)->vr_hum_look == E (n)->vr_hum_look) && (E (e)->vr_mg3_infected == qk::MG3_INFECTED_ZOMBIE);
	if (QI (t1))
	{
		t2 = qc::VR_Attrs (Ent (e)) == qk::VR_ATTR_INFECTED;
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
	qc::VR_AGT_Remove (Ent (n));
	qc::VR_AGT_Remove (Ent (e));
}

// vr_attrs_test.qc:152
void VR_ATT_Frame ()
{
	QCPP_FN (VR_ATT_Frame);
	float t2 = F (77519); // (read before written on a path: the VM's slot)
	float skill0 = G->skill;
	float spawn0 = qbi::cvar_hget (G->cvarh_vr_elite_spawn);
	G->skill = 1.0f;
	float kind = 0.0f;
	while (frame.turn () && (kind < 4.0f))
	{
		qc::VR_ATT_Kind (kind);
		kind = kind + 1.0f;
	}
	int n = qc::VR_ATT_Spawn (0.0f, WID_SHOTGUN, -50.0f, 0.0f).ofs ();
	int e = qc::VR_ATT_Spawn (0.0f, WID_SHOTGUN, 50.0f, qk::VR_ATTR_ELITE).ofs ();
	F (OFS_RETURN) = qc::VR_Attrs (Ent (e));
	bi::sprintf (QS ("elite: a map's vr_attrs 2: attributes %g, health %g (ordinary %g), look %g"),
	             F (OFS_RETURN),
	             E (e)->health,
	             E (n)->health,
	             E (e)->vr_hum_look);
	float t0 = F (OFS_RETURN);
	float t1 = qc::VR_Attrs (Ent (e)) == qk::VR_ATTR_ELITE;
	if (QI (t1))
	{
		t2 = E (e)->health;
		t2 = t2 == qbi::ceil (E (n)->health * qbi::cvar_hget (G->cvarh_vr_elite_health));
	}
	t1 = t1 && t2;
	if (QI (t1))
	{
		t2 = (float)((int)E (e)->vr_hum_look & (int)qk::VR_HUM_LOOK_ELITE);
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
	F (OFS_RETURN) = qc::VR_Attrs (Ent (n));
	bi::sprintf (QS ("elite: the ordinary one spawned with vr_elite_spawn %g: attributes %g"), spawn0, F (OFS_RETURN));
	t0 = F (OFS_RETURN);
	t1 = qc::VR_Attrs (Ent (n)) == 0.0f;
	qc::VR_AGT_Check (Str (QI (t0)), t1);
	bi::cvar_set (QS ("vr_elite_spawn"), QS ("1"));
	G->skill = 2.0f;
	float hard = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	G->skill = 3.0f;
	float nm = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	G->skill = 1.0f;
	float normal = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	G->skill = 2.0f;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	float held = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	float none = qc::VR_Elite_Rolls (Ent (n), 0.0f);
	bi::cvar_set (QS ("vr_elite_spawn"), QS ("0"));
	float off = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	t0 = bi::sprintf (QS ("elite: the skill's roll: hard %g nightmare %g normal %g, a tool's %g, chance 0 %g, option off %g"),
	                  hard,
	                  nm,
	                  normal,
	                  held,
	                  none,
	                  off)
	         .bits ();
	qc::VR_AGT_Check (Str (QI (t0)), float ((hard && nm) && (!normal) && (!held) && (!none) && (!off)));
	bi::cvar_set (QS ("vr_elite_spawn"), Str (QI (bi::ftos (spawn0).bits ())));
	G->skill = skill0;
	qc::VR_AGT_Remove (Ent (n));
	qc::VR_AGT_Remove (Ent (e));
	float early = 0.0f;
	float sure = 0.0f;
	float never = 0.0f;
	float share = 0.0f;
	float same = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 500.0f))
	{
		early = early + qc::VR_ARENA_EliteAt (3.0f, i, 1.0f, 4.0f);
		sure = sure + qc::VR_ARENA_EliteAt (4.0f, i, 1.0f, 4.0f);
		t0 = never + qc::VR_ARENA_EliteAt (9.0f, i, 0.200000003f, 0.0f);
		never = t0 + qc::VR_ARENA_EliteAt (9.0f, i, 0.0f, 4.0f);
		float a = qc::VR_ARENA_EliteAt (6.0f, i, 0.200000003f, 4.0f);
		share = share + a;
		if (a != qc::VR_ARENA_EliteAt (6.0f, i, 0.200000003f, 4.0f))
		{
			same = 0.0f;
		}
		i = i + 1.0f;
	}
	bi::sprintf (QS ("elite: the arena's rule: before its wave %g, from it at chance 1 %g/500, off %g, at 0.2 %.3f, the same each time %g"),
	             early,
	             sure,
	             never,
	             share / 500.0f,
	             same);
	t1 = F (OFS_RETURN);
	t0 = (early == 0.0f) && (sure == 500.0f) && float (never == 0.0f);
	if (QI (t0))
	{
		t2 = qbi::fabs ((share / 500.0f) - 0.200000003f) < 0.0599999987f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float ((t0 && t2) && same));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_attrs_test.qc:212
void VR_ATL_Frame ()
{
	QCPP_FN (VR_ATL_Frame);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	float i, glowFails, t0;
	int ternary_77512;
	if (G->vr_atl_frames == 0.0f)
	{
		G->vr_att_dist = 260.0f;
		i = 0.0f;
		while (frame.turn () && (i < qk::VR_ATL_COUNT))
		{
			float kind = qbi::floor (i / 2.0f);
			float wid = kind == 0.0f ? WID_ROCKET_LAUNCHER : (kind == 1.0f ? WID_LIGHTNING : WID_SWORD);
			t0 = -55.0f + (i * 36.0f);
			t1 = (float)((int)i & (int)1.0f) != 0.0f;
			I (OFS_RETURN) = qc::VR_ATT_Spawn (kind, wid, t0, QI (t1) ? qk::VR_ATTR_ELITE : 0.0f).ofs ();
			game::ref (G->vr_atl_ents, i) = QI (F (OFS_RETURN));
			qc::VR_AgArmor_Give (Ent (QI (F (g::vr_atl_ents + game::arrayIndex (i, 8)))), 0.0f, 0.0f);
			i = i + 1.0f;
		}
		G->vr_att_dist = 0.0f;
		qc::VR_AGT_Print (QS (
		    "elite lineup: ordinary and elite grunt (rockets), enforcer (lightning), knight and death knight (sword), left to right"));
	}
	G->vr_atl_frames = G->vr_atl_frames + 1.0f;
	if (G->vr_atl_frames == qk::VR_ATL_SHOT)
	{
		bi::localcmd (QS ("screenshot\n"));
		bi::cvar_set (QS ("vr_test_humlook_dye"), QS ("-1"));
		bi::cvar_set (QS ("vr_test_humlook_glow"), QS ("-1"));
		// localcmd(sprintf("vr_humlook_dyetest %g\n", VR_ATL_COUNT / 2)); // (each elite's clothes as drawn: its failures into vr_test_humlook_dye)
		bi::localcmd (bi::sprintf (QS ("vr_humlook_dyetest %g\n"), 4.0f));
		// localcmd(sprintf("vr_humlook_glowtest %g 0\n", VR_ATL_COUNT / 2)); // (the elite marker: each elite lit, the rest dark)
		bi::localcmd (bi::sprintf (QS ("vr_humlook_glowtest %g 0\n"), 4.0f));
	}
	// if(vr_atl_frames == VR_ATL_SHOT + 4)
	if (G->vr_atl_frames == 44.0f)
	{
		float made = 0.0f;
		float bare = 0.0f;
		i = 0.0f;
		while (frame.turn () && (i < qk::VR_ATL_COUNT))
		{
			t0 = game::at (G->vr_atl_ents, i) != G->world.ofs ();
			if (QI (t0))
			{
				t1 = E (game::at (G->vr_atl_ents, i))->vr_hum_look;
				t1 = ((float)((int)t1 & (int)qk::VR_HUM_LOOK_ELITE) != 0.0f) == (float)((int)i & (int)1.0f);
			}
			made = made + (t0 && t1);
			t0 = game::at (G->vr_atl_ents, i) != G->world.ofs ();
			if (QI (t0))
			{
				t1 = E (game::at (G->vr_atl_ents, i))->vr_ar_mask;
				t1 = t1 == 0.0f;
			}
			bare = bare + (t0 && t1);
			i = i + 1.0f;
		}
		bi::sprintf (QS ("elite lineup: %g of %g as they should be (every second one an elite), %g unarmoured, the screenshot taken"),
		             made,
		             qk::VR_ATL_COUNT,
		             bare);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((made == qk::VR_ATL_COUNT) && (bare == qk::VR_ATL_COUNT)));
		float dyeFails = qbi::cvar_hget (G->cvarh_vr_test_humlook_dye);
		bi::sprintf (QS ("elite lineup: every elite's clothes drawn gold (vr_humlook_dyetest: %g failed; -1 not run)"),
		             dyeFails);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (dyeFails == 0.0f));
		glowFails = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow);
		bi::sprintf (QS ("elite lineup: the marker on every elite, none on the others (vr_humlook_glowtest: %g failed; -1 not run)"),
		             glowFails);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (glowFails == 0.0f));
		// (elite3: its strength by the hall's light, lit)
		G->vr_atl_lit_share = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow_share);
		i = 0.0f;
		while (frame.turn () && (i < qk::VR_ATL_COUNT))
		{
			I (OFS_RETURN) = game::at (G->vr_atl_ents, i);
			qc::VR_AgArmor_Give (Ent (QI (F (OFS_RETURN))),
			                     1.0f + (qbi::floor (i / 2.0f) - (3.0f * qbi::floor (qbi::floor (i / 2.0f) / 3.0f))),
			                     1023.0f);
			i = i + 1.0f;
		}
	}
	// if(vr_atl_frames == VR_ATL_SHOT + VR_ATL_ARMOUR)
	if (G->vr_atl_frames == 70.0f)
	{
		bi::localcmd (QS ("screenshot\n"));
		bi::cvar_set (QS ("vr_test_humlook_glow"), QS ("-1"));
		// localcmd(sprintf("vr_humlook_glowtest %g %g\n", VR_ATL_COUNT / 2, VR_ATL_COUNT / 2)); // (each elite's plates lit too)
		bi::localcmd (bi::sprintf (QS ("vr_humlook_glowtest %g %g\n"), 4.0f, 4.0f));
	}
	// if(vr_atl_frames == VR_ATL_SHOT + VR_ATL_ARMOUR + 4)
	if (G->vr_atl_frames == 74.0f)
	{
		glowFails = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow);
		bi::sprintf (QS ("elite lineup, armoured: the marker on every elite's body and plates, none on the others' (%g failed)"),
		             glowFails);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (glowFails == 0.0f));
		// (dim light: the hall's lights nearly out)
		bi::lightstyle (0.0f, QS ("b"));
	}
	// if(vr_atl_frames == VR_ATL_SHOT + VR_ATL_ARMOUR * 2)
	if (G->vr_atl_frames == 100.0f)
	{
		bi::localcmd (QS ("screenshot\n"));
		bi::cvar_set (QS ("vr_test_humlook_glow"), QS ("-1"));
		bi::cvar_set (QS ("vr_test_humlook_glow_share"), QS ("-1"));
		// localcmd(sprintf("vr_humlook_glowtest %g %g\n", VR_ATL_COUNT / 2, VR_ATL_COUNT / 2));
		bi::localcmd (bi::sprintf (QS ("vr_humlook_glowtest %g %g\n"), 4.0f, 4.0f));
	}
	// if(vr_atl_frames == VR_ATL_SHOT + VR_ATL_ARMOUR * 2 + 4)
	if (G->vr_atl_frames == 104.0f)
	{
		glowFails = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow);
		float dim = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow_share);
		float adapt = qbi::cvar_hget (G->cvarh_vr_elite_glow_light_adapt);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_glow_light_floor);
		float least = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
		bi::sprintf (QS ("elite lineup, dim: the marker still on every elite (%g failed), x%.2f of its strength against x%.2f lit (adapt %g, floor %g)"),
		             glowFails,
		             dim,
		             G->vr_atl_lit_share,
		             adapt,
		             least);
		t1 = F (OFS_RETURN);
		t0 = (glowFails == 0.0f) && (dim > 0.0f) && (G->vr_atl_lit_share > 0.0f);
		if (QI (t0))
		{
			ternary_77512 = adapt > 0.0f
			                    ? QI ((dim < (G->vr_atl_lit_share - 0.0500000007f)) && (dim >= (least - 0.00999999978f)))
			                    : QI ((dim == 1.0f) && (G->vr_atl_lit_share == 1.0f));
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (ternary_77512)));
	}
	// if(vr_atl_frames >= VR_ATL_SHOT + VR_ATL_ARMOUR * 2 + 6)
	if (G->vr_atl_frames >= 106.0f)
	{
		bi::lightstyle (0.0f, QS ("m"));
		i = 0.0f;
		while (frame.turn () && (i < qk::VR_ATL_COUNT))
		{
			qc::VR_AGT_Remove (Ent (QI (F (g::vr_atl_ents + game::arrayIndex (i, 8)))));
			game::ref (G->vr_atl_ents, i) = G->world.ofs ();
			i = i + 1.0f;
		}
		G->vr_atl_frames = 0.0f;
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_attrs_test.qc:311
float VR_Attr_TestOne (Ent e, float xElite, float xRow)
{
	QCPP_FN (VR_Attr_TestOne);
	float speed = qc::VR_Attr_Mult (e, qk::VR_ATTR_ST_SPEED);
	float dyed = (float)((int)E (e)->vr_hum_look & (int)qk::VR_HUM_LOOK_ELITE) != 0.0f;
	// float ok = ((VR_Attrs(e) & VR_ATTR_ELITE) != 0) == (xElite != 0) && e.vr_mg3_infected == xRow &&
	float t90 = qc::VR_Attrs (e);
	float t1 = xElite != 0.0f;
	// (e.vr_ag_kind >= VR_AM_DGUARD || dyed == xElite) &&
	// (testdebt2: AD's Death Guard and Crossbow Knight: their dye not checked. Without AD's bodies (a base with no
	// AD data) they are dyed knights' looks (kind * 16), with them AD's own: it depends on the base, not the choice)
	float ok = (((float)((int)t90 & (int)qk::VR_ATTR_ELITE) != 0.0f) == t1) && (E (e)->vr_mg3_infected == xRow) &&
	           (E (e)->vr_ag_kind >= qk::VR_AM_DGUARD || dyed == (xElite != 0.0f)) &&
	           qc::VR_ATT_Near (speed, xElite != 0.0f ? qbi::cvar_hget (G->cvarh_vr_elite_speed) : 1.0f);
	if (!QI (ok))
	{
		float t92 = qc::VR_Attrs (e);
		bi::dprint (bi::sprintf (QS ("elite test: %s: attributes %g, row %g, look %g, speed x%g\n"),
		                         E (e)->classname.bits (),
		                         t92,
		                         E (e)->vr_mg3_infected,
		                         E (e)->vr_hum_look,
		                         speed));
	}
	qc::VR_AGT_Remove (e);
	return ok;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
