// vr_attrs_test.cpp -- the game code of QuakeC's vr_attrs_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_attrs_test.h"
#include "game_fields.h"
#include "game_ent.h"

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
namespace qb
{
} // namespace qb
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm accuracy {73185}; // "accuracy"
constexpr game::StrImm aggressiveness {73186}; // "aggressiveness"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm death_knight {59054}; // "death knight"
constexpr game::StrImm elite_a_map_s_vr_attrs {73196}; // "elite: a map's vr_attrs 2: attributes %g, health %g (ordi..."
constexpr game::StrImm elite_lineup_armoured_the_marker_on {73210}; // "elite lineup, armoured: the marker on every elite's body ..."
constexpr game::StrImm elite_lineup_dim_the_marker_still {73211}; // "elite lineup, dim: the marker still on every elite (%g fa..."
constexpr game::StrImm elite_lineup_every_elite_s_clothes {73207}; // "elite lineup: every elite's clothes drawn gold (vr_humloo..."
constexpr game::StrImm elite_lineup_g_of_g_as {73206}; // "elite lineup: %g of %g as they should be (every second on..."
constexpr game::StrImm elite_lineup_ordinary_and_elite_grunt {73203}; // "elite lineup: ordinary and elite grunt (rockets), enforce..."
constexpr game::StrImm elite_lineup_the_marker_on_every {73208}; // "elite lineup: the marker on every elite, none on the othe..."
constexpr game::StrImm elite_s_health_g_from_g {73190}; // "elite: %s: health %g from %g (x%g), turning %g from %g"
constexpr game::StrImm elite_s_infected_too_attributes_g {73194}; // "elite: %s: infected too: attributes %g, row %g, fire rate..."
constexpr game::StrImm elite_s_its_look_g_the {73191}; // "elite: %s: its look %g: the elite bit over the same weapo..."
constexpr game::StrImm elite_s_its_steps_exactly_1 {73189}; // "elite: %s: its steps exactly 1.25x (%.4f)"
constexpr game::StrImm elite_s_its_swing_3f_s {73192}; // "elite: %s: its swing %.3f s, ordinary %.3f s (x%g quicker)"
constexpr game::StrImm elite_s_no_longer_elite_health {73195}; // "elite: %s: no longer elite: health %g (was %g), fire rate..."
constexpr game::StrImm elite_s_pains_shrugged_2f_want {73193}; // "elite: %s: pains shrugged %.2f (want %.2f), the ordinary %g"
constexpr game::StrImm elite_s_s_3f_ordinary_3f {73188}; // "elite: %s: %s %.3f, ordinary %.3f: x%.3f (the tunable's %g)"
constexpr game::StrImm elite_test_s_attributes_g_row {73212}; // "elite test: %s: attributes %g, row %g, look %g, speed x%g\n"
constexpr game::StrImm elite_the_arena_s_rule_before {73199}; // "elite: the arena's rule: before its wave %g, from it at c..."
constexpr game::StrImm elite_the_ordinary_one_spawned_with {73197}; // "elite: the ordinary one spawned with vr_elite_spawn %g: a..."
constexpr game::StrImm elite_the_skill_s_roll_hard {73198}; // "elite: the skill's roll: hard %g nightmare %g normal %g, ..."
constexpr game::StrImm enforcer {55673}; // "enforcer"
constexpr game::StrImm fire_rate {73183}; // "fire rate"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm knight {55675}; // "knight"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n1_2 {54936}; // "-1"
constexpr game::StrImm reaction {73184}; // "reaction"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm steps {73187}; // "steps"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_elite_spawn {51986}; // "vr_elite_spawn"
constexpr game::StrImm vr_humlook_dyetest_g_nl {73204}; // "vr_humlook_dyetest %g\n"
constexpr game::StrImm vr_humlook_glowtest_g_0_nl {73205}; // "vr_humlook_glowtest %g 0\n"
constexpr game::StrImm vr_humlook_glowtest_g_g_nl {73209}; // "vr_humlook_glowtest %g %g\n"
constexpr game::StrImm vr_test_humlook_dye {53308}; // "vr_test_humlook_dye"
constexpr game::StrImm vr_test_humlook_glow {53309}; // "vr_test_humlook_glow"
constexpr game::StrImm vr_test_humlook_glow_share {53310}; // "vr_test_humlook_glow_share"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_attrs_test.qc:28
void ArraySet_vr_atl_ents (float indexs___, int value___)
{
	QCPP_ENTERF (25073);
	// entity vr_atl_ents[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_atl_ents[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_atl_ents[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_atl_ents[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_atl_ents[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_atl_ents[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_atl_ents[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_atl_ents[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_atl_ents[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_attrs_test.qc:28
void ArrayGet_vr_atl_ents (float __indexg)
{
	QCPP_ENTERF (25074);
	// entity vr_atl_ents[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_atl_ents);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_atl_ents + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_atl_ents + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_atl_ents + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_atl_ents + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_atl_ents + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_atl_ents + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_atl_ents + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_atl_ents + 7);
	return;
}


// vr_attrs_test.qc:31
float VR_ATT_Near (float a, float b)
{
	const FnFrame frame (fnum::VR_ATT_Near);
	float t0, t1;
	// float(float a, float b) VR_ATT_Near = { return fabs(a - b) <= 0.001 * max(1, fabs(b)); };
	t0 = qbi::fabs (a - b);
	t1 = 0.00100000005f * qbi::max_ (1.0f, qbi::fabs (b));
	return t0 <= t1;
}

// vr_attrs_test.qc:35
float VR_ATT_Knob (Ent g_, float which)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATT_Knob);
	float v;
	// entity oldself = self;
	// self = g;
	const SelfScope selfScope (g_);
	// float v = 0;
	v = 0.0f;
	// if(which == 0) { v = VR_AGAI_FireRate(); }
	if (which == 0.0f)
	{
		v = qc::VR_AGAI_FireRate (game::self ());
	}
	// if(which == 1) { v = VR_AGAI_Reaction(); }
	if (which == 1.0f)
	{
		v = qc::VR_AGAI_Reaction (game::self ());
	}
	// if(which == 2) { v = VR_AGAI_Accuracy(); }
	if (which == 2.0f)
	{
		v = qc::VR_AGAI_Accuracy (game::self ());
	}
	// if(which == 3) { v = VR_AGAI_Aggression(); }
	if (which == 3.0f)
	{
		v = qc::VR_AGAI_Aggression (game::self ());
	}
	// if(which == 4) { v = VR_AG_Speed(); }
	if (which == 4.0f)
	{
		v = qc::VR_AG_Speed (game::self ());
	}
	// self = oldself;
	// return v;
	return v;
}

// vr_attrs_test.qc:49
Str VR_ATT_KnobName (float which)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATT_KnobName);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	// return which == 0 ? "fire rate" : which == 1 ? "reaction" : which == 2 ? "accuracy" : which == 3 ? "aggressiveness" : "steps";
	if (which == 0.0f)
	{
		ternary = qstr::fire_rate.id ();
		return Str (ternary);
	}
	if (which == 1.0f)
	{
		ternary_77501 = qstr::reaction.id ();
	}
	else
	{
		if (which == 2.0f)
		{
			ternary_77502 = qstr::accuracy.id ();
		}
		else
		{
			if (which == 3.0f)
			{
				ternary_77503 = qstr::aggressiveness.id ();
			}
			else
			{
				ternary_77503 = qstr::steps.id ();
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
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATT_Tunable);
	// if(which == 0) { return cvar_hget(cvarh_vr_elite_firerate); }
	if (which == 0.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_elite_firerate);
	}
	// if(which == 1) { return cvar_hget(cvarh_vr_elite_reaction); }
	if (which == 1.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_elite_reaction);
	}
	// if(which == 2) { return cvar_hget(cvarh_vr_elite_accuracy); }
	if (which == 2.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_elite_accuracy);
	}
	// if(which == 3) { return cvar_hget(cvarh_vr_elite_aggression); }
	if (which == 3.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_elite_aggression);
	}
	// return cvar_hget(cvarh_vr_elite_speed);
	return qbi::cvar_hget (G->cvarh_vr_elite_speed);
}

// vr_attrs_test.qc:64
float VR_ATT_SwingLength (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATT_SwingLength);
	float len;
	int t0;
	// g.vr_ag_act = VR_AGP_SWING;
	g_.set (&qfields::vr_ag_act, G->VR_ATT_DAGGER_);
	// g.vr_ag_act_speed = min(1, max(0.1, cvar_hget(cvarh_vr_agrunt_melee_speed))) * VR_Attr_Mult(g, VR_ATTR_ST_MELEE);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_speed);
	F (OFS_RETURN) = qbi::max_ (0.100000001f, F (OFS_RETURN));
	t0 = QI (qbi::min_ (1.0f, F (OFS_RETURN)));
	t0 = QI (QF (t0) * qc::VR_Attr_Mult (g_, G->AID_LAVA_NAILS_));
	g_.set (&qfields::vr_ag_act_speed, QF (t0));
	// float len = VR_AGP_Length(g);
	len = qc::VR_AGP_Length (g_);
	// g.vr_ag_act = 0;
	g_.set (&qfields::vr_ag_act, 0.0f);
	// g.vr_ag_act_speed = 1;
	g_.set (&qfields::vr_ag_act_speed, 1.0f);
	// return len;
	return len;
}

// vr_attrs_test.qc:75
Ent VR_ATT_Spawn (float kind, float wid, float side, float keyed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATT_Spawn);
	float ternary;
	int p, oldself, g_;
	glm::vec3 at, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// vector at = p.origin + v_forward * (vr_att_dist ? vr_att_dist : 160) + v_right * side;
	v0 = E (p)->origin;
	if (G->vr_att_dist != 0.0f)
	{
		ternary = G->vr_att_dist;
	}
	else
	{
		ternary = 160.0f;
	}
	v0 = v0 + (G->v_forward * ternary);
	at = v0 + (G->v_right * side);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 723501, F (OFS_RETURN));
	// self.weapon = wid;
	game::self ().set (&qfields::weapon, wid);
	// self.vr_attrs = keyed;
	game::self ().set (&qfields::vr_attrs, keyed);
	// VR_AM_Spawn(kind);
	qc::VR_AM_Spawn (kind);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_attrs_test.qc:92
void VR_ATT_Kind (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATT_Kind);
	float wid, ternary_77505, h0, y0, ternary_77510, k, elite0, a, b, ternary_77515, hk, body, ternary_77518, ls, ln, i,
	    shrugs, nshrugs, want, t0, t1, t2;
	int kn, ternary, ternary_77502, ternary_77503, n, e;
	// string kn = kind == 0 ? "grunt" : kind == 1 ? "enforcer" : kind == 2 ? "knight" : "death knight";
	if (kind == 0.0f)
	{
		ternary = qstr::grunt.id ();
	}
	else
	{
		if (kind == 1.0f)
		{
			ternary_77502 = qstr::enforcer.id ();
		}
		else
		{
			if (kind == 2.0f)
			{
				ternary_77503 = qstr::knight.id ();
			}
			else
			{
				ternary_77503 = qstr::death_knight.id ();
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	kn = ternary;
	// float wid = kind < 2 ? WID_ROCKET_LAUNCHER : WID_SWORD;
	if (kind < 2.0f)
	{
		ternary_77505 = 10.0f;
	}
	else
	{
		ternary_77505 = 13.0f;
	}
	wid = ternary_77505;
	// entity n = VR_ATT_Spawn(kind, wid, -50, 0);
	n = qc::VR_ATT_Spawn (kind, wid, -50.0f, 0.0f).ofs ();
	// entity e = VR_ATT_Spawn(kind, wid, 50, 0);
	e = qc::VR_ATT_Spawn (kind, wid, 50.0f, 0.0f).ofs ();
	// float h0 = e.health;
	h0 = E (e)->health;
	// float y0 = e.yaw_speed ? e.yaw_speed : 20;
	if (E (e)->yaw_speed != 0.0f)
	{
		ternary_77510 = E (e)->yaw_speed;
	}
	else
	{
		ternary_77510 = 20.0f;
	}
	y0 = ternary_77510;
	// VR_Attr_Set(e, VR_ATTR_ELITE, TRUE);
	qc::VR_Attr_Set (Ent (e), G->VR_ATT_DAGGER_, G->TRUE_);
	// float elite0 = VR_ATT_Knob(e, 0);
	elite0 = qc::VR_ATT_Knob (Ent (e), 0.0f);
	// for(k = 0; k < 5; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 5.0f))
			break;
		// float a = VR_ATT_Knob(n, k);
		a = qc::VR_ATT_Knob (Ent (n), k);
		// float b = VR_ATT_Knob(e, k);
		b = qc::VR_ATT_Knob (Ent (e), k);
		// VR_AGT_Check(sprintf("elite: %s: %s %.3f, ordinary %.3f: x%.3f (the tunable's %g)", kn, VR_ATT_KnobName(k), b, a,
		// a ? b / a : 0, VR_ATT_Tunable(k)), a > 0 && VR_ATT_Near(b, a * VR_ATT_Tunable(k)));
		t1 = qc::VR_ATT_KnobName (k).bits ();
		if (a != 0.0f)
		{
			ternary_77515 = b / a;
		}
		else
		{
			ternary_77515 = 0.0f;
		}
		F (OFS_RETURN) = qc::VR_ATT_Tunable (k);
		bi::sprintf (qstr::elite_s_s_3f_ordinary_3f, kn, t1, b, a, ternary_77515, F (OFS_RETURN));
		t0 = a > 0.0f;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = a * qc::VR_ATT_Tunable (k);
			F (OFS_RETURN) = qc::VR_ATT_Near (b, t2);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
		// }
		k = k + 1.0f;
	}
	// VR_AGT_Check(sprintf("elite: %s: its steps exactly 1.25x (%.4f)", kn, VR_ATT_Knob(e, 4) / VR_ATT_Knob(n, 4)),
	F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (e), 4.0f);
	t0 = F (OFS_RETURN);
	t0 = t0 / qc::VR_ATT_Knob (Ent (n), 4.0f);
	bi::sprintf (qstr::elite_s_its_steps_exactly_1, kn, t0);
	// VR_ATT_Near(VR_ATT_Knob(e, 4), VR_ATT_Knob(n, 4) * 1.25));
	t0 = F (OFS_RETURN);
	t1 = qc::VR_ATT_Knob (Ent (e), 4.0f);
	t2 = qc::VR_ATT_Knob (Ent (n), 4.0f) * 1.25f;
	F (OFS_RETURN) = qc::VR_ATT_Near (t1, t2);
	qc::VR_AGT_Check (Str (QI (t0)), F (OFS_RETURN));
	// float hk = cvar_hget(cvarh_vr_elite_health);
	hk = qbi::cvar_hget (G->cvarh_vr_elite_health);
	// VR_AGT_Check(sprintf("elite: %s: health %g from %g (x%g), turning %g from %g", kn, e.health, h0, hk, e.yaw_speed, y0),
	bi::sprintf (qstr::elite_s_health_g_from_g, kn, E (e)->health, h0, hk, E (e)->yaw_speed, y0);
	// e.health == ceil(h0 * hk) && VR_ATT_Near(e.yaw_speed, y0 * cvar_hget(cvarh_vr_elite_turn)));
	t0 = E (e)->health;
	t1 = F (OFS_RETURN);
	t0 = t0 == qbi::ceil (h0 * hk);
	if (QI (t0))
	{
		t2 = y0 * qbi::cvar_hget (G->cvarh_vr_elite_turn);
		F (OFS_RETURN) = qc::VR_ATT_Near (E (e)->yaw_speed, t2);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	// float body = n.vr_hum_look ? n.vr_hum_look : kind * 16;
	if (E (n)->vr_hum_look != 0.0f)
	{
		ternary_77518 = E (n)->vr_hum_look;
	}
	else
	{
		ternary_77518 = kind * 16.0f;
	}
	body = ternary_77518;
	// e.vr_hum_look, n.vr_hum_look), (e.vr_hum_look & VR_HUM_LOOK_ELITE) && (e.vr_hum_look & 4095) == body &&
	bi::sprintf (qstr::elite_s_its_look_g_the, kn, E (e)->vr_hum_look, E (n)->vr_hum_look);
	t0 = (float)((int)E (e)->vr_hum_look & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	t1 = F (OFS_RETURN);
	t2 = t0 != 0.0f;
	if (QI (t2))
	{
		t2 = (float)((int)E (e)->vr_hum_look & (int)4095.0f) == body;
	}
	t0 = t0 && t2;
	if (QI (t0))
	{
		// !(n.vr_hum_look & VR_HUM_LOOK_ELITE));
		t2 = !(float)((int)E (n)->vr_hum_look & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	// float ls = VR_ATT_SwingLength(e);
	ls = qc::VR_ATT_SwingLength (Ent (e));
	// float ln = VR_ATT_SwingLength(n);
	ln = qc::VR_ATT_SwingLength (Ent (n));
	// VR_AGT_Check(sprintf("elite: %s: its swing %.3f s, ordinary %.3f s (x%g quicker)", kn, ls, ln, cvar_hget(cvarh_vr_elite_melee)),
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_melee);
	bi::sprintf (qstr::elite_s_its_swing_3f_s, kn, ls, ln, F (OFS_RETURN));
	// ln > 0 && VR_ATT_Near(ls * cvar_hget(cvarh_vr_elite_melee), ln));
	t0 = ln > 0.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ATT_Near (ls * qbi::cvar_hget (G->cvarh_vr_elite_melee), ln);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	// float shrugs = 0;
	shrugs = 0.0f;
	// float nshrugs = 0;
	nshrugs = 0.0f;
	// for(i = 0; i < 400; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 400.0f))
			break;
		// shrugs = shrugs + VR_Attr_ShrugsPain(e);
		shrugs = shrugs + qc::VR_Attr_ShrugsPain (Ent (e));
		// nshrugs = nshrugs + VR_Attr_ShrugsPain(n);
		nshrugs = nshrugs + qc::VR_Attr_ShrugsPain (Ent (n));
		// }
		i = i + 1.0f;
	}
	// float want = 1 - cvar_hget(cvarh_vr_elite_pain);
	want = 1.0f - qbi::cvar_hget (G->cvarh_vr_elite_pain);
	// VR_AGT_Check(sprintf("elite: %s: pains shrugged %.2f (want %.2f), the ordinary %g", kn, shrugs / 400, want, nshrugs),
	bi::sprintf (qstr::elite_s_pains_shrugged_2f_want, kn, shrugs / 400.0f, want, nshrugs);
	// fabs(shrugs / 400 - want) < 0.08 && nshrugs == 0);
	F (OFS_PARM0) = (shrugs / 400.0f) - want;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (723741, 1, 37); // fabs
	t2 = nshrugs == 0.0f;
	qc::VR_AGT_Check (Str (QI (t0)), float ((F (OFS_RETURN) < 0.0799999982f) && t2));
	// VR_Attr_Set(e, VR_ATTR_INFECTED, TRUE);
	qc::VR_Attr_Set (Ent (e), G->TRUE_, G->TRUE_);
	// VR_AGT_Check(sprintf("elite: %s: infected too: attributes %g, row %g, fire rate %.3f, look %g", kn, VR_Attrs(e),
	// e.vr_mg3_infected, VR_ATT_Knob(e, 0), e.vr_hum_look), VR_Attrs(e) == (VR_ATTR_INFECTED | VR_ATTR_ELITE) &&
	t0 = qc::VR_Attrs (Ent (e));
	F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (e), 0.0f);
	bi::sprintf (qstr::elite_s_infected_too_attributes_g, kn, t0, E (e)->vr_mg3_infected, F (OFS_RETURN), E (e)->vr_hum_look);
	t0 = F (OFS_RETURN);
	t1 = qc::VR_Attrs (Ent (e)) == 3.0f;
	if (QI (t1))
	{
		// e.vr_mg3_infected == MG3_INFECTED_ZOMBIE && VR_ATT_Near(VR_ATT_Knob(e, 0), elite0) &&
		t2 = E (e)->vr_mg3_infected == G->TRUE_;
	}
	t1 = (t1 && t2) && qc::VR_ATT_Near (qc::VR_ATT_Knob (Ent (e), 0.0f), elite0);
	if (QI (t1))
	{
		// (e.vr_hum_look & VR_HUM_LOOK_ELITE));
		t2 = (float)((int)E (e)->vr_hum_look & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
	// VR_Attr_Set(e, VR_ATTR_ELITE, FALSE);
	qc::VR_Attr_Set (Ent (e), G->VR_ATT_DAGGER_, G->cVR_OffHand);
	// e.health, h0, VR_ATT_Knob(e, 0), VR_ATT_Knob(e, 4), e.vr_hum_look, e.vr_mg3_infected),
	t0 = qc::VR_ATT_Knob (Ent (e), 0.0f);
	F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (e), 4.0f);
	bi::sprintf (qstr::elite_s_no_longer_elite_health,
	             kn,
	             E (e)->health,
	             h0,
	             t0,
	             F (OFS_RETURN),
	             E (e)->vr_hum_look,
	             E (e)->vr_mg3_infected);
	// fabs(e.health - h0) <= 1 && VR_ATT_Near(VR_ATT_Knob(e, 0), VR_ATT_Knob(n, 0)) &&
	F (OFS_PARM0) = E (e)->health - h0;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (723811, 1, 37); // fabs
	t1 = F (OFS_RETURN) <= 1.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (e), 0.0f);
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (n), 0.0f);
		F (OFS_RETURN) = qc::VR_ATT_Near (t2, F (OFS_RETURN));
	}
	t1 = t1 && F (OFS_RETURN);
	if (QI (t1))
	{
		// VR_ATT_Near(VR_ATT_Knob(e, 4), VR_ATT_Knob(n, 4)) && e.vr_hum_look == n.vr_hum_look &&
		F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (e), 4.0f);
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (n), 4.0f);
		F (OFS_RETURN) = qc::VR_ATT_Near (t2, F (OFS_RETURN));
	}
	t1 = t1 && F (OFS_RETURN);
	if (QI (t1))
	{
		t2 = E (e)->vr_hum_look == E (n)->vr_hum_look;
	}
	t1 = t1 && t2;
	if (QI (t1))
	{
		// e.vr_mg3_infected == MG3_INFECTED_ZOMBIE && VR_Attrs(e) == VR_ATTR_INFECTED);
		t2 = E (e)->vr_mg3_infected == G->TRUE_;
	}
	t1 = t1 && t2;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Attrs (Ent (e));
		t2 = F (OFS_RETURN) == G->TRUE_;
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
	// VR_AGT_Remove(n);
	qc::VR_AGT_Remove (Ent (n));
	// VR_AGT_Remove(e);
	qc::VR_AGT_Remove (Ent (e));
	// };
}

// vr_attrs_test.qc:152
void VR_ATT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATT_Frame);
	float t2 = F (77519); // (read before written on a path: the VM's slot)
	float skill0, spawn0, kind, hard, nm, normal, held, none, off, i, early, sure, never, share, same, a, t0, t1, t3;
	int n, e;
	// float skill0 = skill;
	skill0 = G->skill;
	// float spawn0 = cvar_hget(cvarh_vr_elite_spawn);
	spawn0 = qbi::cvar_hget (G->cvarh_vr_elite_spawn);
	// skill = 1;
	G->skill = 1.0f;
	// for(kind = 0; kind < 4; kind++)
	kind = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(kind < 4.0f))
			break;
		// VR_ATT_Kind(kind);
		qc::VR_ATT_Kind (kind);
		// }
		kind = kind + 1.0f;
	}
	// entity n = VR_ATT_Spawn(0, WID_SHOTGUN, -50, 0);
	n = qc::VR_ATT_Spawn (0.0f, 4.0f, -50.0f, 0.0f).ofs ();
	// entity e = VR_ATT_Spawn(0, WID_SHOTGUN, 50, VR_ATTR_ELITE);
	e = qc::VR_ATT_Spawn (0.0f, 4.0f, 50.0f, G->VR_ATT_DAGGER_).ofs ();
	// VR_AGT_Check(sprintf("elite: a map's vr_attrs 2: attributes %g, health %g (ordinary %g), look %g", VR_Attrs(e), e.health,
	F (OFS_RETURN) = qc::VR_Attrs (Ent (e));
	// n.health, e.vr_hum_look), VR_Attrs(e) == VR_ATTR_ELITE && e.health == ceil(n.health * cvar_hget(cvarh_vr_elite_health)) &&
	bi::sprintf (qstr::elite_a_map_s_vr_attrs, F (OFS_RETURN), E (e)->health, E (n)->health, E (e)->vr_hum_look);
	t0 = F (OFS_RETURN);
	F (OFS_RETURN) = qc::VR_Attrs (Ent (e));
	t1 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
	if (QI (t1))
	{
		t2 = E (e)->health;
		t3 = E (n)->health;
		t2 = t2 == qbi::ceil (t3 * qbi::cvar_hget (G->cvarh_vr_elite_health));
	}
	t1 = t1 && t2;
	if (QI (t1))
	{
		// (e.vr_hum_look & VR_HUM_LOOK_ELITE));
		t2 = (float)((int)E (e)->vr_hum_look & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
	// VR_AGT_Check(sprintf("elite: the ordinary one spawned with vr_elite_spawn %g: attributes %g", spawn0, VR_Attrs(n)),
	F (OFS_RETURN) = qc::VR_Attrs (Ent (n));
	bi::sprintf (qstr::elite_the_ordinary_one_spawned_with, spawn0, F (OFS_RETURN));
	// VR_Attrs(n) == 0);
	t0 = F (OFS_RETURN);
	t1 = qc::VR_Attrs (Ent (n)) == 0.0f;
	qc::VR_AGT_Check (Str (QI (t0)), t1);
	// cvar_set("vr_elite_spawn", "1");
	bi::cvar_set (qstr::vr_elite_spawn, qstr::n1);
	// skill = 2;
	G->skill = 2.0f;
	// float hard = VR_Elite_Rolls(n, 1);
	hard = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	// skill = 3;
	G->skill = 3.0f;
	// float nm = VR_Elite_Rolls(n, 1);
	nm = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	// skill = 1;
	G->skill = 1.0f;
	// float normal = VR_Elite_Rolls(n, 1);
	normal = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	// skill = 2;
	G->skill = 2.0f;
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// float held = VR_Elite_Rolls(n, 1);
	held = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// float none = VR_Elite_Rolls(n, 0);
	none = qc::VR_Elite_Rolls (Ent (n), 0.0f);
	// cvar_set("vr_elite_spawn", "0");
	bi::cvar_set (qstr::vr_elite_spawn, qstr::n0);
	// float off = VR_Elite_Rolls(n, 1);
	off = qc::VR_Elite_Rolls (Ent (n), 1.0f);
	// hard, nm, normal, held, none, off), hard && nm && !normal && !held && !none && !off);
	t0 = bi::sprintf (qstr::elite_the_skill_s_roll_hard, hard, nm, normal, held, none, off).bits ();
	t1 = (hard && nm) && (!normal);
	t1 = t1 && (!held);
	t1 = t1 && (!none);
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && (!off)));
	// cvar_set("vr_elite_spawn", ftos(spawn0));
	bi::cvar_set (qstr::vr_elite_spawn, Str (QI (bi::ftos (spawn0).bits ())));
	// skill = skill0;
	G->skill = skill0;
	// VR_AGT_Remove(n);
	qc::VR_AGT_Remove (Ent (n));
	// VR_AGT_Remove(e);
	qc::VR_AGT_Remove (Ent (e));
	// float early = 0, sure = 0, never = 0, share = 0, same = 1;
	early = 0.0f;
	sure = 0.0f;
	never = 0.0f;
	share = 0.0f;
	same = 1.0f;
	// for(i = 0; i < 500; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 500.0f))
			break;
		// early = early + VR_ARENA_EliteAt(3, i, 1, 4);
		early = early + qc::VR_ARENA_EliteAt (3.0f, i, 1.0f, 4.0f);
		// sure = sure + VR_ARENA_EliteAt(4, i, 1, 4);
		sure = sure + qc::VR_ARENA_EliteAt (4.0f, i, 1.0f, 4.0f);
		// never = never + VR_ARENA_EliteAt(9, i, 0.2, 0) + VR_ARENA_EliteAt(9, i, 0, 4);
		t0 = never + qc::VR_ARENA_EliteAt (9.0f, i, 0.200000003f, 0.0f);
		never = t0 + qc::VR_ARENA_EliteAt (9.0f, i, 0.0f, 4.0f);
		// float a = VR_ARENA_EliteAt(6, i, 0.2, 4);
		a = qc::VR_ARENA_EliteAt (6.0f, i, 0.200000003f, 4.0f);
		// share = share + a;
		share = share + a;
		// if(a != VR_ARENA_EliteAt(6, i, 0.2, 4)) { same = 0; }
		t0 = a != qc::VR_ARENA_EliteAt (6.0f, i, 0.200000003f, 4.0f);
		if (QI (t0))
		{
			same = 0.0f;
		}
		// }
		i = i + 1.0f;
	}
	// early, sure, never, share / 500, same), early == 0 && sure == 500 && never == 0 && fabs(share / 500 - 0.2) < 0.06 && same);
	bi::sprintf (qstr::elite_the_arena_s_rule_before, early, sure, never, share / 500.0f, same);
	t1 = F (OFS_RETURN);
	t0 = (early == 0.0f) && (sure == 500.0f);
	t2 = never == 0.0f;
	t0 = t0 && t2;
	if (QI (t0))
	{
		t2 = qbi::fabs ((share / 500.0f) - 0.200000003f) < 0.0599999987f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float ((t0 && t2) && same));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_attrs_test.qc:212
void VR_ATL_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATL_Frame);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	float t3 = F (87719); // (read before written on a path: the VM's slot)
	float i, kind, wid, ternary, ternary_77503, ternary_77504, glowFails, made, bare, dyeFails, dim, adapt, least, t0, t2;
	int ternary_77512 = I (77512); // (read before written on a path: the VM's slot)
	// if(vr_atl_frames == 0)
	if (G->vr_atl_frames == 0.0f)
	{
		// vr_att_dist = 260;
		G->vr_att_dist = 260.0f;
		// for(i = 0; i < VR_ATL_COUNT; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->FL_CLIENT_))
				break;
			// float kind = floor(i / 2);
			kind = qbi::floor (i / 2.0f);
			// float wid = kind == 0 ? WID_ROCKET_LAUNCHER : kind == 1 ? WID_LIGHTNING : WID_SWORD;
			if (kind == 0.0f)
			{
				ternary = 10.0f;
			}
			else
			{
				if (kind == 1.0f)
				{
					ternary_77503 = 11.0f;
				}
				else
				{
					ternary_77503 = 13.0f;
				}
				ternary = ternary_77503;
			}
			wid = ternary;
			// vr_atl_ents[i] = VR_ATT_Spawn(kind, wid, -55 + i * 36, (i & 1) ? VR_ATTR_ELITE : 0);
			t0 = -55.0f + (i * 36.0f);
			t1 = (float)((int)i & (int)1.0f) != 0.0f;
			if (QI (t1))
			{
				ternary_77504 = G->VR_ATT_DAGGER_;
			}
			else
			{
				ternary_77504 = 0.0f;
			}
			I (OFS_RETURN) = qc::VR_ATT_Spawn (kind, wid, t0, ternary_77504).ofs ();
			qc::ArraySet_vr_atl_ents (i, QI (F (OFS_RETURN)));
			// VR_AgArmor_Give(vr_atl_ents[i], 0, 0);
			qc::VR_AgArmor_Give (Ent (QI ((qc::ArrayGet_vr_atl_ents (i), F (OFS_RETURN)))), 0.0f, 0.0f);
			// }
			i = i + 1.0f;
		}
		// vr_att_dist = 0;
		G->vr_att_dist = 0.0f;
		// VR_AGT_Print("elite lineup: ordinary and elite grunt (rockets), enforcer (lightning), knight and death knight (sword), left to right");
		qc::VR_AGT_Print (qstr::elite_lineup_ordinary_and_elite_grunt);
	}
	// vr_atl_frames = vr_atl_frames + 1;
	G->vr_atl_frames = G->vr_atl_frames + 1.0f;
	// if(vr_atl_frames == VR_ATL_SHOT)
	if (G->vr_atl_frames == G->IID_ANTIGRAV_)
	{
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// cvar_set("vr_test_humlook_dye", "-1");
		bi::cvar_set (qstr::vr_test_humlook_dye, qstr::n1_2);
		// cvar_set("vr_test_humlook_glow", "-1");
		bi::cvar_set (qstr::vr_test_humlook_glow, qstr::n1_2);
		// localcmd(sprintf("vr_humlook_dyetest %g\n", VR_ATL_COUNT / 2)); // (each elite's clothes as drawn: its failures into vr_test_humlook_dye)
		bi::localcmd (bi::sprintf (qstr::vr_humlook_dyetest_g_nl, 4.0f));
		// localcmd(sprintf("vr_humlook_glowtest %g 0\n", VR_ATL_COUNT / 2)); // (the elite marker: each elite lit, the rest dark)
		bi::localcmd (bi::sprintf (qstr::vr_humlook_glowtest_g_0_nl, 4.0f));
	}
	// if(vr_atl_frames == VR_ATL_SHOT + 4)
	if (G->vr_atl_frames == 44.0f)
	{
		// float made = 0;
		made = 0.0f;
		// float bare = 0;
		bare = 0.0f;
		// for(i = 0; i < VR_ATL_COUNT; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->FL_CLIENT_))
				break;
			// made = made + (vr_atl_ents[i] != world && ((vr_atl_ents[i].vr_hum_look & VR_HUM_LOOK_ELITE) != 0) == (i & 1));
			qc::ArrayGet_vr_atl_ents (i);
			t0 = I (OFS_RETURN) != G->world.ofs ();
			if (QI (t0))
			{
				t1 = E ((qc::ArrayGet_vr_atl_ents (i), I (OFS_RETURN)))->vr_hum_look;
				t1 = ((float)((int)t1 & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f) ==
				     (float)((int)i & (int)1.0f);
			}
			made = made + (t0 && t1);
			// bare = bare + (vr_atl_ents[i] != world && vr_atl_ents[i].vr_ar_mask == 0);
			qc::ArrayGet_vr_atl_ents (i);
			t0 = I (OFS_RETURN) != G->world.ofs ();
			if (QI (t0))
			{
				t1 = E ((qc::ArrayGet_vr_atl_ents (i), I (OFS_RETURN)))->vr_ar_mask;
				t1 = t1 == 0.0f;
			}
			bare = bare + (t0 && t1);
			// }
			i = i + 1.0f;
		}
		// made, VR_ATL_COUNT, bare), made == VR_ATL_COUNT && bare == VR_ATL_COUNT);
		bi::sprintf (qstr::elite_lineup_g_of_g_as, made, G->FL_CLIENT_, bare);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((made == G->FL_CLIENT_) && (bare == G->FL_CLIENT_)));
		// float dyeFails = cvar_hget(cvarh_vr_test_humlook_dye);
		dyeFails = qbi::cvar_hget (G->cvarh_vr_test_humlook_dye);
		// VR_AGT_Check(sprintf("elite lineup: every elite's clothes drawn gold (vr_humlook_dyetest: %g failed; -1 not run)", dyeFails),
		bi::sprintf (qstr::elite_lineup_every_elite_s_clothes, dyeFails);
		// dyeFails == 0);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (dyeFails == 0.0f));
		// glowFails = cvar_hget(cvarh_vr_test_humlook_glow);
		glowFails = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow);
		// glowFails), glowFails == 0);
		bi::sprintf (qstr::elite_lineup_the_marker_on_every, glowFails);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (glowFails == 0.0f));
		// vr_atl_lit_share = cvar_hget(cvarh_vr_test_humlook_glow_share); // (elite3: its strength by the hall's light, lit)
		G->vr_atl_lit_share = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow_share);
		// for(i = 0; i < VR_ATL_COUNT; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->FL_CLIENT_))
				break;
			// VR_AgArmor_Give(vr_atl_ents[i], 1 + (floor(i / 2) - 3 * floor(floor(i / 2) / 3)), 1023);
			qc::ArrayGet_vr_atl_ents (i);
			t0 = F (OFS_RETURN);
			t1 = qbi::floor (i / 2.0f);
			t2 = 3.0f * qbi::floor (qbi::floor (i / 2.0f) / 3.0f);
			qc::VR_AgArmor_Give (Ent (QI (t0)), 1.0f + (t1 - t2), 1023.0f);
			// }
			i = i + 1.0f;
		}
	}
	// if(vr_atl_frames == VR_ATL_SHOT + VR_ATL_ARMOUR)
	if (G->vr_atl_frames == 70.0f)
	{
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// cvar_set("vr_test_humlook_glow", "-1");
		bi::cvar_set (qstr::vr_test_humlook_glow, qstr::n1_2);
		// localcmd(sprintf("vr_humlook_glowtest %g %g\n", VR_ATL_COUNT / 2, VR_ATL_COUNT / 2)); // (each elite's plates lit too)
		bi::localcmd (bi::sprintf (qstr::vr_humlook_glowtest_g_g_nl, 4.0f, 4.0f));
	}
	// if(vr_atl_frames == VR_ATL_SHOT + VR_ATL_ARMOUR + 4)
	if (G->vr_atl_frames == 74.0f)
	{
		// glowFails = cvar_hget(cvarh_vr_test_humlook_glow);
		glowFails = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow);
		// glowFails), glowFails == 0);
		bi::sprintf (qstr::elite_lineup_armoured_the_marker_on, glowFails);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (glowFails == 0.0f));
		// lightstyle(0, "b"); // (dim light: the hall's lights nearly out)
		bi::lightstyle (0.0f, qstr::b);
	}
	// if(vr_atl_frames == VR_ATL_SHOT + VR_ATL_ARMOUR * 2)
	if (G->vr_atl_frames == 100.0f)
	{
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// cvar_set("vr_test_humlook_glow", "-1");
		bi::cvar_set (qstr::vr_test_humlook_glow, qstr::n1_2);
		// cvar_set("vr_test_humlook_glow_share", "-1");
		bi::cvar_set (qstr::vr_test_humlook_glow_share, qstr::n1_2);
		// localcmd(sprintf("vr_humlook_glowtest %g %g\n", VR_ATL_COUNT / 2, VR_ATL_COUNT / 2));
		bi::localcmd (bi::sprintf (qstr::vr_humlook_glowtest_g_g_nl, 4.0f, 4.0f));
	}
	// if(vr_atl_frames == VR_ATL_SHOT + VR_ATL_ARMOUR * 2 + 4)
	if (G->vr_atl_frames == 104.0f)
	{
		// glowFails = cvar_hget(cvarh_vr_test_humlook_glow);
		glowFails = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow);
		// float dim = cvar_hget(cvarh_vr_test_humlook_glow_share);
		dim = qbi::cvar_hget (G->cvarh_vr_test_humlook_glow_share);
		// float adapt = cvar_hget(cvarh_vr_elite_glow_light_adapt);
		adapt = qbi::cvar_hget (G->cvarh_vr_elite_glow_light_adapt);
		// float least = min(1, max(0, cvar_hget(cvarh_vr_elite_glow_light_floor)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_glow_light_floor);
		least = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
		// "lit (adapt %g, floor %g)", glowFails, dim, vr_atl_lit_share, adapt, least), glowFails == 0 && dim > 0 &&
		bi::sprintf (qstr::elite_lineup_dim_the_marker_still, glowFails, dim, G->vr_atl_lit_share, adapt, least);
		t1 = F (OFS_RETURN);
		t0 = (glowFails == 0.0f) && (dim > 0.0f);
		// vr_atl_lit_share > 0 && (adapt > 0 ? dim < vr_atl_lit_share - 0.05 && dim >= least - 0.01 :
		t0 = t0 && (G->vr_atl_lit_share > 0.0f);
		if (QI (t0))
		{
			if (adapt > 0.0f)
			{
				t2 = dim < (G->vr_atl_lit_share - 0.0500000007f);
				if (QI (t2))
				{
					t3 = dim >= (least - 0.00999999978f);
				}
				ternary_77512 = QI (t2 && t3);
				// dim == 1 && vr_atl_lit_share == 1));
			}
			else
			{
				ternary_77512 = QI ((dim == 1.0f) && (G->vr_atl_lit_share == 1.0f));
			}
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (ternary_77512)));
	}
	// if(vr_atl_frames >= VR_ATL_SHOT + VR_ATL_ARMOUR * 2 + 6)
	if (G->vr_atl_frames >= 106.0f)
	{
		// lightstyle(0, "m");
		bi::lightstyle (0.0f, qstr::m);
		// for(i = 0; i < VR_ATL_COUNT; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->FL_CLIENT_))
				break;
			// VR_AGT_Remove(vr_atl_ents[i]);
			qc::VR_AGT_Remove (Ent (QI ((qc::ArrayGet_vr_atl_ents (i), F (OFS_RETURN)))));
			// vr_atl_ents[i] = world;
			qc::ArraySet_vr_atl_ents (i, G->world.ofs ());
			// }
			i = i + 1.0f;
		}
		// vr_atl_frames = 0;
		G->vr_atl_frames = 0.0f;
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_attrs_test.qc:311
float VR_Attr_TestOne (Ent e, float xElite, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attr_TestOne);
	float speed, dyed, ok, ternary, t0, t1;
	// float speed = VR_Attr_Mult(e, VR_ATTR_ST_SPEED);
	speed = qc::VR_Attr_Mult (e, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// float dyed = (e.vr_hum_look & VR_HUM_LOOK_ELITE) != 0;
	dyed = (float)((int)E (e)->vr_hum_look & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
	// float ok = ((VR_Attrs(e) & VR_ATTR_ELITE) != 0) == (xElite != 0) && e.vr_mg3_infected == xRow &&
	F (OFS_RETURN) = qc::VR_Attrs (e);
	t1 = xElite != 0.0f;
	t0 = ((float)((int)F (OFS_RETURN) & (int)G->VR_ATT_DAGGER_) != 0.0f) == t1;
	if (QI (t0))
	{
		t1 = E (e)->vr_mg3_infected == xRow;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (e.vr_ag_kind >= VR_AM_DGUARD || dyed == xElite) &&
		// (testdebt2: AD's Death Guard and Crossbow Knight: their dye not checked. Without AD's bodies (a base with no
		// AD data) they are dyed knights' looks (kind * 16), with them AD's own: it depends on the base, not the choice)
		t1 = E (e)->vr_ag_kind >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || dyed == (xElite != 0.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_ATT_Near(speed, xElite ? cvar_hget(cvarh_vr_elite_speed) : 1);
		if (xElite != 0.0f)
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_elite_speed);
			ternary = t1;
		}
		else
		{
			ternary = 1.0f;
		}
		F (OFS_RETURN) = qc::VR_ATT_Near (speed, ternary);
	}
	ok = t0 && F (OFS_RETURN);
	// if(!ok)
	if (!QI (ok))
	{
		// dprint(sprintf("elite test: %s: attributes %g, row %g, look %g, speed x%g\n", e.classname, VR_Attrs(e), e.vr_mg3_infected,
		F (OFS_RETURN) = qc::VR_Attrs (e);
		// e.vr_hum_look, speed));
		bi::dprint (bi::sprintf (qstr::elite_test_s_attributes_g_row,
		                         E (e)->classname.bits (),
		                         F (OFS_RETURN),
		                         E (e)->vr_mg3_infected,
		                         E (e)->vr_hum_look,
		                         speed));
	}
	// VR_AGT_Remove(e);
	qc::VR_AGT_Remove (e);
	// return ok;
	return ok;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_atl_ents ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_atl_ents (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_atl_ents ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_atl_ents (F (OFS_PARM0));
}
void VR_ATT_Near ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ATT_Near (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ATT_Knob ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ATT_Knob (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ATT_KnobName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ATT_KnobName (F (OFS_PARM0)).id ();
}
void VR_ATT_Tunable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ATT_Tunable (F (OFS_PARM0));
}
void VR_ATT_SwingLength ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ATT_SwingLength (Ent (I (OFS_PARM0)));
}
void VR_ATT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ATT_Spawn (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void VR_ATT_Kind ()
{
	float* const qg = qcvm->globals;
	qc::VR_ATT_Kind (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ATT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ATT_Frame ();
	QCPP_DONEG ();
}
void VR_ATL_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ATL_Frame ();
	QCPP_DONEG ();
}
void VR_Attr_TestOne ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Attr_TestOne (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
} // namespace qct

#endif // QVR_TESTS
