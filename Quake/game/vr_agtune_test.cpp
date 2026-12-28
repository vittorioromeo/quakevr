// vr_agtune_test.cpp -- the game code of QuakeC's vr_agtune_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/orig_mon_hknight.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_agtune_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agtt_ref = 42102;
constexpr int vr_agtt_refu = 43638;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int flags = 76;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGTT_Spawn = 21295;
constexpr int VR_AGTT_Remove = 21296;
constexpr int VR_AGTT_Hold = 21297;
constexpr int VR_AGTT_Hunt = 21298;
constexpr int VR_AGTT_Next = 21299;
constexpr int VR_AGTT_End = 21300;
constexpr int VR_AGTT_Fire = 21301;
constexpr int VR_AGTT_Reload = 21302;
constexpr int VR_AGTT_Step = 21303;
constexpr int VR_AGTT_SpeedSet = 21304;
constexpr int VR_AGTT_SwingBegin = 21305;
constexpr int VR_AGTT_Off = 21306;
constexpr int VR_AGTune_TestFrame = 21307;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad_plasma_gun {74022}; // "AD Plasma Gun"
constexpr game::StrImm agtune {74020}; // "agtune"
constexpr game::StrImm agtune_dkcool_0f_s_0f_from {74030}; // "agtune: dkcool: %.0f s: %.0f from you, enemy %s, attack_f..."
constexpr game::StrImm agtune_dkcool_cooldown_g_s_over {74031}; // "agtune: dkcool: cooldown %g s, over the %.0f s to his las..."
constexpr game::StrImm agtune_dkcool_g_gun_attacks_0f {74032}; // "agtune: dkcool: %g gun attacks (%.0f%% of his ranged atta..."
constexpr game::StrImm armour_s_on_skill_g_g {74021}; // "armour: %s on skill %g: %g of its %g armed humanoids wear..."
constexpr game::StrImm cast_a_death_knight_s_gun {74028}; // "cast: a death knight's gun thrust: %g fireballs over %.2f..."
constexpr game::StrImm cast_no_armed_death_knight_with {74027}; // "cast: no armed death knight with a gun"
constexpr game::StrImm dkcool_he_attacks_until_his_gun {74033}; // "dkcool: he attacks until his gun is spent, a cast at leas..."
constexpr game::StrImm dkcool_his_spawn_finished_timed_out {74029}; // "dkcool: his spawn finished (timed out)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fire_s_g_shots_the_least {74012}; // "fire: %s: %g shots, the least gap %.3f s (want %.3f)%s"
constexpr game::StrImm fire_s_not_here_no_ad {74011}; // "fire: %s: not here (no AD data): skipped"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_3 {73060}; // "0.3"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nailgun {58998}; // "nailgun"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm reload_the_shotgun_s_3f_s {74023}; // "reload: the shotgun's %.3f s, the double-barrelled shotgu..."
constexpr game::StrImm speed_sliders_g_g_g_forward {74013}; // "speed: sliders %g/%g/%g: forward %.2f, back %.2f, sideway..."
constexpr game::StrImm swing_at_enemy_melee_speed_0 {74026}; // "swing: at Enemy Melee Speed 0.3, its parry raised as its ..."
constexpr game::StrImm timed_out {61011}; // " (timed out)"
constexpr game::StrImm vr_ag_caster {71540}; // "vr_ag_caster"
constexpr game::StrImm vr_agdknight {51213}; // "vr_agdknight"
constexpr game::StrImm vr_agrunt_melee_speed {51296}; // "vr_agrunt_melee_speed"
constexpr game::StrImm vr_agrunt_speed {51425}; // "vr_agrunt_speed"
constexpr game::StrImm vr_agrunt_speed_back {51426}; // "vr_agrunt_speed_back"
constexpr game::StrImm vr_agrunt_speed_strafe {51427}; // "vr_agrunt_speed_strafe"
constexpr game::StrImm vr_agtune_test {51539}; // "vr_agtune_test"
constexpr game::StrImm want_2f_2f_2f {74014}; // " (want %.2f, %.2f, %.2f)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_agtune_test.qc:57
Ent VR_AGTT_Spawn (float kind, float code, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Spawn);
	int p, oldself, g_;
	glm::vec3 at;
	// entity p = vr_agtt_pl;
	p = G->vr_agtt_pl.ofs ();
	// makevectors([0, p.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// traceline(p.origin, p.origin + v_forward * dist, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * dist), G->TRUE_, Ent (p));
	// vector at = trace_endpos - v_forward * 24;
	at = G->trace_endpos - (G->v_forward * 24.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 746690, F (OFS_RETURN));
	// self.weapon = code;
	game::self ().set (&qfields::weapon, code);
	// VR_AM_Spawn(kind);
	qc::VR_AM_Spawn (kind);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_agtune_test.qc:74
void VR_AGTT_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Remove);
	// if(!g)
	if (!g_)
	{
		// return;
		return;
	}
	// if(g.vr_ag_prop)
	if (E (g_)->vr_ag_prop)
	{
		// g.vr_ag_prop.weaponinst = world;
		E (g_)->vr_ag_prop.set (&qfields::weaponinst, G->world);
		// remove(g.vr_ag_prop);
		bi::remove (E (g_)->vr_ag_prop);
	}
	// g.vr_ag_prop = world;
	g_.set (&qfields::vr_ag_prop, G->world);
	// remove(g);
	bi::remove (g_);
	// };
}

// vr_agtune_test.qc:90
void VR_AGTT_Hold (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Hold);
	// g.think = SUB_Null;
	g_.set (&qfields::think, G->SUB_Null);
	// g.nextthink = -1;
	g_.set (&qfields::nextthink, -1.0f);
	// g.enemy = vr_agtt_pl;
	g_.set (&qfields::enemy, G->vr_agtt_pl);
	// g.health = 1000;
	g_.set (&qfields::health, 1000.0f);
	// g.attack_finished = time + 100;
	g_.set (&qfields::attack_finished, G->time + 100.0f);
	// };
}

// vr_agtune_test.qc:99
void VR_AGTT_Hunt (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Hunt);
	// entity oldself = self;
	// self = g;
	const SelfScope selfScope (g_);
	// self.enemy = vr_agtt_pl;
	game::self ().set (&qfields::enemy, G->vr_agtt_pl);
	// FoundTarget();
	qc::FoundTarget (game::self ());
	// self = oldself;
	// };
}

// vr_agtune_test.qc:108
void VR_AGTT_Next (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Next);
	// VR_AGTT_Remove(vr_agtt_g);
	qc::VR_AGTT_Remove (G->vr_agtt_g);
	// vr_agtt_g = world;
	G->vr_agtt_g = G->world;
	// vr_agtt_case = c;
	G->vr_agtt_case = c;
	// vr_agtt_phase = 0;
	G->vr_agtt_phase = 0.0f;
	// vr_agtt_t0 = time;
	G->vr_agtt_t0 = G->time;
	// vr_agtt_until = time + 20;
	G->vr_agtt_until = G->time + 20.0f;
	// };
}

// vr_agtune_test.qc:118
void VR_AGTT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_End);
	float t0;
	// VR_AGTT_Remove(vr_agtt_g);
	qc::VR_AGTT_Remove (G->vr_agtt_g);
	// vr_agtt_g = world;
	G->vr_agtt_g = G->world;
	// cvar_set("vr_agrunt_melee_speed", ftos(vr_agtt_keep[0]));
	bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_agtt_keep[0]).bits ())));
	// cvar_set("vr_agdknight", ftos(vr_agtt_keep[1]));
	bi::cvar_set (qstr::vr_agdknight, Str (QI (bi::ftos (G->vr_agtt_keep[1]).bits ())));
	// cvar_set("vr_agrunt_speed", "1");
	bi::cvar_set (qstr::vr_agrunt_speed, qstr::n1);
	// cvar_set("vr_agrunt_speed_back", "1");
	bi::cvar_set (qstr::vr_agrunt_speed_back, qstr::n1);
	// cvar_set("vr_agrunt_speed_strafe", "1");
	bi::cvar_set (qstr::vr_agrunt_speed_strafe, qstr::n1);
	// vr_agtt_pl.flags = vr_agtt_pl.flags - (vr_agtt_pl.flags & FL_NOTARGET);
	t0 = E (G->vr_agtt_pl)->flags - (float)((int)E (G->vr_agtt_pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
	G->vr_agtt_pl.set (&qfields::flags, t0);
	// vr_agtt_case = 0;
	G->vr_agtt_case = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// cvar_set("vr_agtune_test", "0");
	bi::cvar_set (qstr::vr_agtune_test, qstr::n0);
	// };
}

// vr_agtune_test.qc:134
void VR_AGTT_Fire (float code, float want, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Fire);
	float t0;
	int p, ternary, t1;
	// if(vr_agtt_phase == 0)
	t0 = G->vr_agtt_phase == 0.0f;
	if (QI (t0))
	{
		// if(!VR_AG_Decode(code))
		t0 = qc::VR_AG_Decode (code);
		if (!QI (t0))
		{
			// VR_Test_Check(TRUE, sprintf("fire: %s: not here (no AD data): skipped", name));
			bi::sprintf (qstr::fire_s_not_here_no_ad, name);
			qc::VR_Test_Check (G->TRUE_, Str (QI (F (OFS_RETURN))));
			// vr_agtt_phase = 9;
			G->vr_agtt_phase = 9.0f;
			// return;
			return;
		}
		// vr_agtt_g = VR_AGTT_Spawn(VR_AM_GRUNT, code, 300);
		G->vr_agtt_g = qc::VR_AGTT_Spawn (G->cVR_OffHand, code, 300.0f);
		// vr_agtt_g.health = 1000;
		G->vr_agtt_g.set (&qfields::health, 1000.0f);
		// VR_AGTT_Hunt(vr_agtt_g);
		qc::VR_AGTT_Hunt (G->vr_agtt_g);
		// vr_agtt_shots = 0;
		G->vr_agtt_shots = 0.0f;
		// vr_agtt_last = -1;
		G->vr_agtt_last = -1.0f;
		// vr_agtt_gap = 100;
		G->vr_agtt_gap = 100.0f;
		// vr_agtt_phase = 1;
		G->vr_agtt_phase = 1.0f;
		// return;
		return;
	}
	// entity p = vr_agtt_g.vr_ag_prop;
	p = E (G->vr_agtt_g)->vr_ag_prop.ofs ();
	// if(p && p.vr_ag_total_shots > vr_agtt_shots)
	if (p)
	{
		t0 = E (p)->vr_ag_total_shots > G->vr_agtt_shots;
	}
	if (QF (p) && t0)
	{
		// if(vr_agtt_last >= 0)
		if (G->vr_agtt_last >= 0.0f)
		{
			// vr_agtt_gap = min(vr_agtt_gap, time - vr_agtt_last);
			G->vr_agtt_gap = qbi::min_ (G->vr_agtt_gap, G->time - G->vr_agtt_last);
		}
		// vr_agtt_shots = p.vr_ag_total_shots;
		G->vr_agtt_shots = E (p)->vr_ag_total_shots;
		// vr_agtt_last = time;
		G->vr_agtt_last = G->time;
		// p.weaponinst.wi_clip = max(p.weaponinst.wi_clip, 10); // (never a reload between)
		t0 = E (p)->weaponinst.bits ();
		F (OFS_RETURN) = qbi::max_ (E (E (p)->weaponinst)->wi_clip, 10.0f);
		Ent (QI (t0)).set (&qfields::wi_clip, F (OFS_RETURN));
	}
	// if(vr_agtt_shots >= 8 || time > vr_agtt_until)
	t1 = QI (G->time > G->vr_agtt_until);
	if ((G->vr_agtt_shots >= 8.0f) || QF (t1))
	{
		// VR_Test_Check(vr_agtt_shots >= 8 && fabs(vr_agtt_gap - want) < 0.02,
		t0 = G->vr_agtt_shots >= 8.0f;
		if (QI (t0))
		{
			t1 = QI (qbi::fabs (G->vr_agtt_gap - want) < 0.0199999996f);
		}
		t0 = t0 && QF (t1);
		// time > vr_agtt_until ? " (timed out)" : ""));
		if (G->time > G->vr_agtt_until)
		{
			ternary = qstr::timed_out.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		bi::sprintf (qstr::fire_s_g_shots_the_least, name, G->vr_agtt_shots, G->vr_agtt_gap, want, ternary);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_agtt_phase = 9;
		G->vr_agtt_phase = 9.0f;
	}
	// };
}

// vr_agtune_test.qc:174
float VR_AGTT_Reload (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Reload);
	float t, ternary;
	// if(vr_agtt_phase == 0)
	if (G->vr_agtt_phase == 0.0f)
	{
		// vr_agtt_g = VR_AGTT_Spawn(VR_AM_GRUNT, wid, 200);
		G->vr_agtt_g = qc::VR_AGTT_Spawn (G->cVR_OffHand, wid, 200.0f);
		// VR_AGTT_Hold(vr_agtt_g);
		qc::VR_AGTT_Hold (G->vr_agtt_g);
		// vr_agtt_g.vr_ag_prop.weaponinst.wi_clip = 0;
		Ent (E (E (G->vr_agtt_g)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 0.0f);
		// vr_agtt_g.vr_ag_reserve = 50;
		G->vr_agtt_g.set (&qfields::vr_ag_reserve, 50.0f);
		// vr_agtt_shots = vr_agtt_g.vr_ag_reloads;
		G->vr_agtt_shots = E (G->vr_agtt_g)->vr_ag_reloads;
		// entity oldself = self;
		// self = vr_agtt_g;
		{
			const SelfScope selfScope (G->vr_agtt_g);
			// vr_ag_reload1();
			qc::vr_ag_reload1 (game::self ());
			// self = oldself;
		}
		// vr_agtt_t0 = time;
		G->vr_agtt_t0 = G->time;
		// vr_agtt_phase = 1;
		G->vr_agtt_phase = 1.0f;
		// return -1;
		return -1.0f;
	}
	// if(vr_agtt_g.vr_ag_reloads > vr_agtt_shots)
	if (E (G->vr_agtt_g)->vr_ag_reloads > G->vr_agtt_shots)
	{
		// float t = time - vr_agtt_t0;
		t = G->time - G->vr_agtt_t0;
		// VR_AGTT_Remove(vr_agtt_g);
		qc::VR_AGTT_Remove (G->vr_agtt_g);
		// vr_agtt_g = world;
		G->vr_agtt_g = G->world;
		// vr_agtt_phase = 0;
		G->vr_agtt_phase = 0.0f;
		// return t;
		return t;
	}
	// return time > vr_agtt_until ? 0 : -1;
	if (G->time > G->vr_agtt_until)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = -1.0f;
	return ternary;
}

// vr_agtune_test.qc:203
float VR_AGTT_Step (Ent g_, float rel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Step);
	float d;
	glm::vec3 o;
	// vector o = g.origin;
	o = E (g_)->origin;
	// entity oldself = self;
	// self = g;
	{
		const SelfScope selfScope (g_);
		// VR_AG_Walk(g.angles_y + rel, 10);
		qc::VR_AG_Walk (game::self (), E (g_)->angles.y + rel, 10.0f);
		// self = oldself;
	}
	// float d = vlen(g.origin - o);
	d = qbi::vlen (E (g_)->origin - o);
	// setorigin(g, o);
	bi::setorigin (g_, o);
	// return d;
	return d;
}

// vr_agtune_test.qc:215
void VR_AGTT_SpeedSet (float s, float b, float st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_SpeedSet);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float f, bk, sd, t0;
	int g_;
	// cvar_set("vr_agrunt_speed", ftos(s));
	bi::cvar_set (qstr::vr_agrunt_speed, Str (QI (bi::ftos (s).bits ())));
	// cvar_set("vr_agrunt_speed_back", ftos(b));
	bi::cvar_set (qstr::vr_agrunt_speed_back, Str (QI (bi::ftos (b).bits ())));
	// cvar_set("vr_agrunt_speed_strafe", ftos(st));
	bi::cvar_set (qstr::vr_agrunt_speed_strafe, Str (QI (bi::ftos (st).bits ())));
	// entity g = vr_agtt_g;
	g_ = G->vr_agtt_g.ofs ();
	// float f = VR_AGTT_Step(g, 0);
	f = qc::VR_AGTT_Step (Ent (g_), 0.0f);
	// float bk = VR_AGTT_Step(g, 180);
	bk = qc::VR_AGTT_Step (Ent (g_), 180.0f);
	// float sd = VR_AGTT_Step(g, 90);
	sd = qc::VR_AGTT_Step (Ent (g_), 90.0f);
	// VR_Test_Check(fabs(f - 10 * s) < 0.05 && fabs(bk - 10 * s * b) < 0.05 && fabs(sd - 10 * s * st) < 0.05,
	t0 = qbi::fabs (f - (10.0f * s)) < 0.0500000007f;
	if (QI (t0))
	{
		t1 = qbi::fabs (bk - ((10.0f * s) * b)) < 0.0500000007f;
	}
	t0 = (t0 && t1) && qbi::fabs (sd - ((10.0f * s) * st)) < 0.0500000007f;
	// strcat(sprintf("speed: sliders %g/%g/%g: forward %.2f, back %.2f, sideways %.2f", s, b, st, f, bk, sd),
	bi::sprintf (qstr::speed_sliders_g_g_g_forward, s, b, st, f, bk, sd);
	// sprintf(" (want %.2f, %.2f, %.2f)", 10 * s, 10 * s * b, 10 * s * st)));
	I (OFS_PARM0) = qstr::want_2f_2f_2f.id ();
	F (OFS_PARM1) = 10.0f * s;
	F (OFS_PARM2) = (10.0f * s) * b;
	F (OFS_PARM3) = (10.0f * s) * st;
	t1 = F (OFS_RETURN);
	QCPP_BUILTIN (746969, 4, 65); // sprintf
	qc::VR_Test_Check (t0, Str (QI (bi::strcat (Str (QI (t1)), Str (QI (F (OFS_RETURN)))).bits ())));
	// };
}

// vr_agtune_test.qc:230
void VR_AGTT_SwingBegin (Ent g_, float raised)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_SwingBegin);
	glm::vec3 v0;
	// entity oldself = self;
	// self = g;
	{
		const SelfScope selfScope (g_);
		// VR_AGP_Begin(VR_AGP_SWING);
		qc::VR_AGP_Begin (G->VR_ATT_DAGGER_);
		// self = oldself;
	}
	// g.vr_ag_act_kind = 0;
	g_.set (&qfields::vr_ag_act_kind, 0.0f);
	// g.vr_ag_act_var = 0.5;
	g_.set (&qfields::vr_ag_act_var, 0.5f);
	// if(raised)
	if (raised != 0.0f)
	{
		// g.vr_agpar_w = 1;
		g_.set (&qfields::vr_agpar_w, 1.0f);
		// g.vr_agpar_t = VR_AGPar_Chest(g) + '17 10 4'; // (a blow coming at its chest from its left)
		v0 = qc::VR_AGPar_Chest (g_) + glm::vec3 (17.0f, 10.0f, 4.0f);
		g_.set (&qfields::vr_agpar_t, v0);
		// g.vr_agpar_seen = time;
		g_.set (&qfields::vr_agpar_seen, G->time);
		// g.vr_agpar_ready = -1; // (no new parry: the one raised going out)
		g_.set (&qfields::vr_agpar_ready, -1.0f);
	}
	// vr_agtt_k = 0;
	G->vr_agtt_k = 0.0f;
	// };
}

// vr_agtune_test.qc:249
float VR_AGTT_Off (glm::vec3 f, glm::vec3 u, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Off);
	float t0;
	// return max(vlen(f - vr_agtt_ref[k]), vlen(u - vr_agtt_refu[k])) * 57.29578;
	F (OFS_RETURN) = qbi::vlen (f - game::at (G->vr_agtt_ref, (k * 3.0f) / 3.0f));
	F (OFS_PARM0) = (k * 3.0f) / 3.0f;
	t0 = F (OFS_RETURN);
	QSETV (OFS_RETURN, game::at (G->vr_agtt_refu, F (OFS_PARM0)));
	t0 = qbi::max_ (t0, qbi::vlen (u - QV (OFS_RETURN))) * 57.2957802f;
	return t0;
}

// vr_agtune_test.qc:255
void VR_AGTune_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTune_TestFrame);
	float req, sk, want, n, worn, c, t, ternary, ssg, k, shots, flying, seen, armed, cd, gun, span, t0, t1;
	int e, pl, g_, oldself, p, e2, ternary_77517;
	// float req = cvar_hget(cvarh_vr_agtune_test);
	req = qbi::cvar_hget (G->cvarh_vr_agtune_test);
	// if(!req)
	if (!QI (req))
	{
		// return;
		return;
	}
	// if(!vr_agtt_case && vr_agtt_phase != -1)
	t1 = G->vr_agtt_phase != -1.0f;
	if ((!G->vr_agtt_case) && t1)
	{
		// vr_agtt_pl = VR_Player();
		G->vr_agtt_pl = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(!vr_agtt_pl)
		if (!G->vr_agtt_pl)
		{
			// return;
			return;
		}
		// VR_Test_BeginFlags("agtune", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::agtune, G->TRUE_);
		// vr_agtt_keep[0] = cvar_hget(cvarh_vr_agrunt_melee_speed);
		G->vr_agtt_keep[0] = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_speed);
		// vr_agtt_keep[1] = cvar_hget(cvarh_vr_agdknight);
		G->vr_agtt_keep[1] = qbi::cvar_hget (G->cvarh_vr_agdknight);
		// if(req == 2)
		if (req == 2.0f)
		{
			// float sk = cvar_hget(cvarh_skill);
			sk = qbi::cvar_hget (G->cvarh_skill);
			// float want = VR_AgArmor_SkillValue(min(3, max(0, rint(sk))), 0);
			F (OFS_RETURN) = qbi::rint (sk);
			F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
			want = qc::VR_AgArmor_SkillValue (qbi::min_ (3.0f, F (OFS_RETURN)), 0.0f);
			// float n = 0;
			n = 0.0f;
			// float worn = 0;
			worn = 0.0f;
			// entity e = nextent(world);
			e = bi::nextent (G->world).ofs ();
			// while(e)
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				// if(e.vr_ag && e.vr_ag_kind <= 3)
				t0 = E (e)->vr_ag;
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = E (e)->vr_ag_kind <= 3.0f;
				}
				if (t0 && t1)
				{
					// n = n + 1;
					n = n + 1.0f;
					// worn = worn + (e.vr_ar_type > 0);
					worn = worn + (E (e)->vr_ar_type > 0.0f);
				}
				// e = nextent(e);
				e = bi::nextent (Ent (e)).ofs ();
			}
			// }
			// VR_Test_Check(n >= 5 && fabs(worn / max(1, n) - want) <= 0.2,
			t0 = n >= 5.0f;
			if (QI (t0))
			{
				t1 = worn / qbi::max_ (1.0f, n);
				t1 = qbi::fabs (t1 - want) <= 0.200000003f;
			}
			t0 = t0 && t1;
			// mapname, sk, worn, n, worn / max(1, n), rint(sk), want));
			t1 = worn / qbi::max_ (1.0f, n);
			F (OFS_RETURN) = qbi::rint (sk);
			bi::sprintf (qstr::armour_s_on_skill_g_g, G->mapname, sk, worn, n, t1, F (OFS_RETURN), want);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// cvar_set("vr_agtune_test", "0");
			bi::cvar_set (qstr::vr_agtune_test, qstr::n0);
			// return;
			return;
		}
		// vr_agtt_pl.flags = vr_agtt_pl.flags | FL_NOTARGET;
		t1 = QF (QCPP_ADDRESS (G->vr_agtt_pl, fld::flags, 747115));
		QCPP_STOREP (QI (t1), QI ((float)((int)E (G->vr_agtt_pl)->flags | (int)G->VR_HANDGUARD_MAIN_)));
		// vr_agtt_k = 0;
		G->vr_agtt_k = 0.0f;
		// vr_agtt_rl0 = 0;
		G->vr_agtt_rl0 = 0.0f;
		// if(req == 3)
		if (req == 3.0f)
		{
			// VR_AGTT_Next(6); // (dkcool, on its own)
			qc::VR_AGTT_Next (6.0f);
			// return;
			return;
		}
		// VR_AGTT_Next(1);
		qc::VR_AGTT_Next (1.0f);
	}
	// entity pl = vr_agtt_pl;
	pl = G->vr_agtt_pl.ofs ();
	// pl.health = max(pl.health, 1000);
	F (OFS_RETURN) = qbi::max_ (E (pl)->health, 1000.0f);
	Ent (pl).set (&qfields::health, F (OFS_RETURN));
	// float c = vr_agtt_case;
	c = G->vr_agtt_case;
	// entity g = vr_agtt_g;
	g_ = G->vr_agtt_g.ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// if(c == 1)
	if (c == 1.0f)
	{
		// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
		t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (pl).set (&qfields::flags, t0);
		// if(vr_agtt_k == 0)
		if (G->vr_agtt_k == 0.0f)
		{
			// VR_AGTT_Fire(VR_AG_CODE_PLASMAGUN, AD_PLASMAGUN_REFIRE, "AD Plasma Gun");
			qc::VR_AGTT_Fire (G->VR_AG_CODE_PLASMAGUN_, G->VR_CARRY_GRIP_WINDOW_, qstr::ad_plasma_gun);
			// if(vr_agtt_phase == 9)
			if (G->vr_agtt_phase == 9.0f)
			{
				// VR_AGTT_Next(1);
				qc::VR_AGTT_Next (1.0f);
				// vr_agtt_k = 1;
				G->vr_agtt_k = 1.0f;
			}
			// return;
			return;
		}
		// VR_AGTT_Fire(WID_NAILGUN, 0.1, "nailgun");
		qc::VR_AGTT_Fire (6.0f, 0.100000001f, qstr::nailgun);
		// if(vr_agtt_phase == 9)
		if (G->vr_agtt_phase == 9.0f)
		{
			// vr_agtt_k = 0;
			G->vr_agtt_k = 0.0f;
			// pl.flags = pl.flags | FL_NOTARGET;
			Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// VR_AGTT_Next(2);
			qc::VR_AGTT_Next (2.0f);
		}
		// return;
		return;
	}
	// if(c == 2)
	if (c == 2.0f)
	{
		// float t = VR_AGTT_Reload(vr_agtt_rl0 > 0 ? WID_SUPER_SHOTGUN : WID_SHOTGUN);
		if (G->vr_agtt_rl0 > 0.0f)
		{
			ternary = 5.0f;
		}
		else
		{
			ternary = 4.0f;
		}
		t = qc::VR_AGTT_Reload (ternary);
		// if(t < 0)
		if (t < 0.0f)
		{
			// return;
			return;
		}
		// if(vr_agtt_rl0 <= 0)
		if (G->vr_agtt_rl0 <= 0.0f)
		{
			// vr_agtt_rl0 = max(0.001, t);
			G->vr_agtt_rl0 = qbi::max_ (0.00100000005f, t);
			// vr_agtt_until = time + 20;
			G->vr_agtt_until = G->time + 20.0f;
			// return;
			return;
		}
		// float ssg = cvar_hget(cvarh_vr_agrunt_reload_ssg);
		ssg = qbi::cvar_hget (G->cvarh_vr_agrunt_reload_ssg);
		// VR_Test_Check(t > 0 && fabs(t / vr_agtt_rl0 - ssg) < 0.03,
		t0 = t > 0.0f;
		if (QI (t0))
		{
			t1 = qbi::fabs ((t / G->vr_agtt_rl0) - ssg) < 0.0299999993f;
		}
		t0 = t0 && t1;
		// vr_agtt_rl0, t, t / vr_agtt_rl0, ssg));
		bi::sprintf (qstr::reload_the_shotgun_s_3f_s, G->vr_agtt_rl0, t, t / G->vr_agtt_rl0, ssg);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_agtt_rl0 = 0;
		G->vr_agtt_rl0 = 0.0f;
		// VR_AGTT_Next(3);
		qc::VR_AGTT_Next (3.0f);
		// return;
		return;
	}
	// if(c == 3)
	if (c == 3.0f)
	{
		// if(vr_agtt_phase == 0)
		if (G->vr_agtt_phase == 0.0f)
		{
			// vr_agtt_g = VR_AGTT_Spawn(VR_AM_GRUNT, WID_SHOTGUN, 200);
			G->vr_agtt_g = qc::VR_AGTT_Spawn (G->cVR_OffHand, 4.0f, 200.0f);
			// VR_AGTT_Hold(vr_agtt_g);
			qc::VR_AGTT_Hold (G->vr_agtt_g);
			// vr_agtt_phase = 1;
			G->vr_agtt_phase = 1.0f;
			// return;
			return;
		}
		// if(!(vr_agtt_g.flags & FL_ONGROUND) && time < vr_agtt_until)
		if ((!(float)((int)E (G->vr_agtt_g)->flags & (int)G->FL_ONGROUND_)) && (G->time < G->vr_agtt_until))
		{
			// return; // (on its feet first: walkmove's)
			return;
		}
		// VR_AGTT_SpeedSet(1, 1, 1);
		qc::VR_AGTT_SpeedSet (1.0f, 1.0f, 1.0f);
		// VR_AGTT_SpeedSet(0.5, 1, 1);
		qc::VR_AGTT_SpeedSet (0.5f, 1.0f, 1.0f);
		// VR_AGTT_SpeedSet(1, 0.5, 1);
		qc::VR_AGTT_SpeedSet (1.0f, 0.5f, 1.0f);
		// VR_AGTT_SpeedSet(1, 1, 0.5);
		qc::VR_AGTT_SpeedSet (1.0f, 1.0f, 0.5f);
		// cvar_set("vr_agrunt_speed", "1");
		bi::cvar_set (qstr::vr_agrunt_speed, qstr::n1);
		// cvar_set("vr_agrunt_speed_back", "1");
		bi::cvar_set (qstr::vr_agrunt_speed_back, qstr::n1);
		// cvar_set("vr_agrunt_speed_strafe", "1");
		bi::cvar_set (qstr::vr_agrunt_speed_strafe, qstr::n1);
		// VR_AGTT_Next(4);
		qc::VR_AGTT_Next (4.0f);
		// return;
		return;
	}
	// if(c == 4)
	if (c == 4.0f)
	{
		// if(vr_agtt_phase == 0)
		if (G->vr_agtt_phase == 0.0f)
		{
			// cvar_set("vr_agrunt_melee_speed", "0.3");
			bi::cvar_set (qstr::vr_agrunt_melee_speed, qstr::n0_3);
			// vr_agtt_g = VR_AGTT_Spawn(VR_AM_GRUNT, WID_SWORD, 60);
			G->vr_agtt_g = qc::VR_AGTT_Spawn (G->cVR_OffHand, 13.0f, 60.0f);
			// VR_AGTT_Hold(vr_agtt_g);
			qc::VR_AGTT_Hold (G->vr_agtt_g);
			// vr_agtt_phase = 0.5;
			G->vr_agtt_phase = 0.5f;
			// vr_agtt_dev = 0;
			G->vr_agtt_dev = 0.0f;
			// vr_agtt_wmax = 0;
			G->vr_agtt_wmax = 0.0f;
			// vr_agtt_dev0 = 0;
			G->vr_agtt_dev0 = 0.0f;
			// return;
			return;
		}
		// if(vr_agtt_phase == 0.5)
		if (G->vr_agtt_phase == 0.5f)
		{
			// if(time - vr_agtt_t0 > 0.3) // (settled, its weapon posed a while)
			if ((G->time - G->vr_agtt_t0) > 0.300000012f)
			{
				// vr_agtt_home = g.origin;
				G->vr_agtt_home = E (g_)->origin;
				// vr_agtt_yaw = g.angles_y;
				G->vr_agtt_yaw = E (g_)->angles.y;
				// VR_AGTT_SwingBegin(g, FALSE);
				qc::VR_AGTT_SwingBegin (Ent (g_), G->cVR_OffHand);
				// vr_agtt_phase = 1;
				G->vr_agtt_phase = 1.0f;
			}
			// return;
			return;
		}
		// g.health = 1000;
		Ent (g_).set (&qfields::health, 1000.0f);
		// g.attack_finished = time + 100; // (its act's think its own: VR_AGP_Begin set it)
		Ent (g_).set (&qfields::attack_finished, G->time + 100.0f);
		// entity p = g.vr_ag_prop;
		p = E (g_)->vr_ag_prop.ofs ();
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// float k = vr_agtt_k;
		k = G->vr_agtt_k;
		// vr_agtt_k = vr_agtt_k + 1;
		G->vr_agtt_k = G->vr_agtt_k + 1.0f;
		// if(g.vr_ag_act && k < 512)
		t0 = E (g_)->vr_ag_act;
		if (t0 && (k < 512.0f))
		{
			// if(vr_agtt_phase == 1)
			if (G->vr_agtt_phase == 1.0f)
			{
				// vr_agtt_ref[k] = v_forward;
				game::ref (G->vr_agtt_ref, (k * 3.0f) / 3.0f) = G->v_forward;
				// vr_agtt_refu[k] = v_up;
				game::ref (G->vr_agtt_refu, (k * 3.0f) / 3.0f) = G->v_up;
				// return;
				return;
			}
			// else if(time - vr_agtt_t0 >= 0.2)
			if ((G->time - G->vr_agtt_t0) >= 0.200000003f)
			{
				// vr_agtt_dev = max(vr_agtt_dev, VR_AGTT_Off(v_forward, v_up, k));
				F (OFS_RETURN) = qc::VR_AGTT_Off (G->v_forward, G->v_up, k);
				G->vr_agtt_dev = qbi::max_ (G->vr_agtt_dev, F (OFS_RETURN));
				// vr_agtt_wmax = max(vr_agtt_wmax, g.vr_agpar_w);
				G->vr_agtt_wmax = qbi::max_ (G->vr_agtt_wmax, E (g_)->vr_agpar_w);
				// return;
				return;
			}
			// vr_agtt_dev0 = max(vr_agtt_dev0, VR_AGTT_Off(v_forward, v_up, k)); // (the parry going out: it was in)
			F (OFS_RETURN) = qc::VR_AGTT_Off (G->v_forward, G->v_up, k);
			G->vr_agtt_dev0 = qbi::max_ (G->vr_agtt_dev0, F (OFS_RETURN));
			// return;
			return;
		}
		// if(vr_agtt_phase == 1)
		if (G->vr_agtt_phase == 1.0f)
		{
			// vr_agtt_phase = 2;
			G->vr_agtt_phase = 2.0f;
			// vr_agtt_t0 = time;
			G->vr_agtt_t0 = G->time;
			// setorigin(g, vr_agtt_home); // (as the reference began: its step in undone)
			bi::setorigin (Ent (g_), G->vr_agtt_home);
			// g.angles_y = vr_agtt_yaw;
			QSETF (g_, fld::angles_y, 747351, G->vr_agtt_yaw);
			// VR_AGTT_SwingBegin(g, TRUE);
			qc::VR_AGTT_SwingBegin (Ent (g_), G->TRUE_);
			// return;
			return;
		}
		// VR_Test_Check(vr_agtt_dev < 1 && vr_agtt_wmax < 0.01 && vr_agtt_dev0 > 5 && k > 30,
		t0 = (G->vr_agtt_dev < 1.0f) && (G->vr_agtt_wmax < 0.00999999978f);
		t0 = t0 && (G->vr_agtt_dev0 > 5.0f);
		t0 = t0 && (k > 30.0f);
		// vr_agtt_dev0, vr_agtt_dev, vr_agtt_wmax, k));
		bi::sprintf (qstr::swing_at_enemy_melee_speed_0, G->vr_agtt_dev0, G->vr_agtt_dev, G->vr_agtt_wmax, k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// cvar_set("vr_agrunt_melee_speed", ftos(vr_agtt_keep[0]));
		bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_agtt_keep[0]).bits ())));
		// VR_AGTT_Next(5);
		qc::VR_AGTT_Next (5.0f);
		// return;
		return;
	}
	// if(c == 5)
	if (c == 5.0f)
	{
		// if(vr_agtt_phase == 0)
		if (G->vr_agtt_phase == 0.0f)
		{
			// cvar_set("vr_agdknight", "1");
			bi::cvar_set (qstr::vr_agdknight, qstr::n1);
			// makevectors([0, pl.angles_y, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (pl)->angles.y);
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// self.classname = "monster_hell_knight";
			game::self ().set (&qfields::classname, qstr::monster_hell_knight);
			// setorigin(self, pl.origin + v_forward * 380);
			bi::setorigin (G->self, E (pl)->origin + (G->v_forward * 380.0f));
			// self.angles_y = pl.angles_y + 180;
			QSETF (G->self, fld::angles_y, 747403, E (pl)->angles.y + 180.0f);
			// self.weapon = WID_SHOTGUN;
			game::self ().set (&qfields::weapon, 4.0f);
			// monster_hell_knight();
			qc::monster_hell_knight ();
			// vr_agtt_g = self;
			G->vr_agtt_g = G->self;
			// self = oldself;
			G->self = Ent (oldself);
			// vr_agtt_phase = 1;
			G->vr_agtt_phase = 1.0f;
			// return;
			return;
		}
		// if(vr_agtt_phase == 1)
		if (G->vr_agtt_phase == 1.0f)
		{
			// if(!g.vr_ag || !g.vr_ag_prop)
			t0 = !E (g_)->vr_ag;
			if (!QI (t0))
			{
				t1 = QCPP_ENOT (E (g_)->vr_ag_prop);
			}
			if (t0 || t1)
			{
				// VR_Test_Check(FALSE, "cast: no armed death knight with a gun");
				qc::VR_Test_Check (G->cVR_OffHand, qstr::cast_no_armed_death_knight_with);
				// VR_AGTT_End();
				qc::VR_AGTT_End ();
				// return;
				return;
			}
			// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
			t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (pl).set (&qfields::flags, t0);
			// g.enemy = pl;
			Ent (g_).set (&qfields::enemy, Ent (pl));
			// g.health = 1000;
			Ent (g_).set (&qfields::health, 1000.0f);
			// vr_agtt_shots0 = vr_am_cast_shots;
			G->vr_agtt_shots0 = G->vr_am_cast_shots;
			// vr_agtt_casts0 = vr_am_casts;
			G->vr_agtt_casts0 = G->vr_am_casts;
			// oldself = self;
			oldself = G->self.ofs ();
			// self = g;
			G->self = Ent (g_);
			// VR_AGP_Cast();
			qc::VR_AGP_Cast ();
			// self = oldself;
			G->self = Ent (oldself);
			// g.attack_finished = time + 100;
			Ent (g_).set (&qfields::attack_finished, G->time + 100.0f);
			// vr_agtt_phase = 2;
			G->vr_agtt_phase = 2.0f;
			// vr_agtt_gap = -1;
			G->vr_agtt_gap = -1.0f;
			// return;
			return;
		}
		// g.attack_finished = time + 100;
		Ent (g_).set (&qfields::attack_finished, G->time + 100.0f);
		// float shots = vr_am_cast_shots - vr_agtt_shots0;
		shots = G->vr_am_cast_shots - G->vr_agtt_shots0;
		// float flying = 0;
		flying = 0.0f;
		// entity e2 = find(world, classname, "knightspike");
		e2 = bi::find (G->world, fld::classname, qstr::knightspike).ofs ();
		// while(e2)
		for (;;)
		{
			frame.loop ();
			if (!e2)
				break;
			// flying = flying + (e2.owner == g);
			flying = flying + (E (e2)->owner.ofs () == g_);
			// e2 = find(e2, classname, "knightspike");
			e2 = bi::find (Ent (e2), fld::classname, qstr::knightspike).ofs ();
		}
		// }
		// if(vr_agtt_phase == 2 && shots >= 1)
		if ((G->vr_agtt_phase == 2.0f) && (shots >= 1.0f))
		{
			// vr_agtt_phase = 3;
			G->vr_agtt_phase = 3.0f;
			// vr_agtt_last = time;
			G->vr_agtt_last = G->time;
		}
		// if(vr_agtt_phase == 3 && shots >= 6 && vr_agtt_gap < 0)
		t0 = (G->vr_agtt_phase == 3.0f) && (shots >= 6.0f);
		t1 = G->vr_agtt_gap < 0.0f;
		if (t0 && t1)
		{
			// vr_agtt_gap = time - vr_agtt_last; // (the sweep's span, first to last)
			G->vr_agtt_gap = G->time - G->vr_agtt_last;
			// vr_agtt_dev = flying;              // (in flight as the last leaves)
			G->vr_agtt_dev = flying;
		}
		// if((vr_agtt_gap >= 0 && !find(world, classname, "vr_ag_caster")) || time > vr_agtt_until)
		t0 = G->vr_agtt_gap >= 0.0f;
		if (QI (t0))
		{
			t1 = QCPP_ENOT (bi::find (G->world, fld::classname, qstr::vr_ag_caster).ofs ());
		}
		t0 = t0 && t1;
		if (t0 || (G->time > G->vr_agtt_until))
		{
			// VR_Test_Check(shots == 6 && vr_agtt_dev == 6 && vr_am_casts - vr_agtt_casts0 == 1 && fabs(vr_agtt_gap - 0.5) < 0.03,
			t1 = G->vr_agtt_dev == 6.0f;
			t0 = (shots == 6.0f) && t1;
			if (QI (t0))
			{
				t1 = (G->vr_am_casts - G->vr_agtt_casts0) == 1.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::fabs (G->vr_agtt_gap - 0.5f) < 0.0299999993f;
			}
			t0 = t0 && t1;
			// shots, vr_agtt_gap, vr_agtt_dev, time > vr_agtt_until ? " (timed out)" : ""));
			if (G->time > G->vr_agtt_until)
			{
				ternary_77517 = qstr::timed_out.id ();
			}
			else
			{
				ternary_77517 = qstr::empty.id ();
			}
			bi::sprintf (qstr::cast_a_death_knight_s_gun, shots, G->vr_agtt_gap, G->vr_agtt_dev, ternary_77517);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_AGTT_End();
			qc::VR_AGTT_End ();
		}
		// return;
		return;
	}
	// if(c == 6)
	if (c == 6.0f)
	{
		// if(vr_agtt_phase == 0)
		if (G->vr_agtt_phase == 0.0f)
		{
			// cvar_set("vr_agdknight", "1");
			bi::cvar_set (qstr::vr_agdknight, qstr::n1);
			// makevectors([0, pl.angles_y, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (pl)->angles.y);
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// self.classname = "monster_hell_knight";
			game::self ().set (&qfields::classname, qstr::monster_hell_knight);
			// setorigin(self, pl.origin + v_forward * 380);
			bi::setorigin (G->self, E (pl)->origin + (G->v_forward * 380.0f));
			// self.angles_y = pl.angles_y + 180;
			QSETF (G->self, fld::angles_y, 747543, E (pl)->angles.y + 180.0f);
			// self.weapon = WID_SHOTGUN;
			game::self ().set (&qfields::weapon, 4.0f);
			// monster_hell_knight();
			qc::monster_hell_knight ();
			// vr_agtt_g = self;
			G->vr_agtt_g = G->self;
			// self = oldself;
			G->self = Ent (oldself);
			// vr_agtt_t0 = time;
			G->vr_agtt_t0 = G->time;
			// vr_agtt_phase = 1;
			G->vr_agtt_phase = 1.0f;
			// return;
			return;
		}
		// if(vr_agtt_phase == 1)
		if (G->vr_agtt_phase == 1.0f)
		{
			// if(g.view_ofs_z <= 0)
			if (E (g_)->view_ofs.z <= 0.0f)
			{
				// if(time - vr_agtt_t0 > 2)
				if ((G->time - G->vr_agtt_t0) > 2.0f)
				{
					// VR_Test_Check(FALSE, "dkcool: his spawn finished (timed out)");
					qc::VR_Test_Check (G->cVR_OffHand, qstr::dkcool_his_spawn_finished_timed_out);
					// VR_AGTT_End();
					qc::VR_AGTT_End ();
				}
				// return;
				return;
			}
			// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
			t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (pl).set (&qfields::flags, t0);
			// VR_AGTT_Hunt(vr_agtt_g);
			qc::VR_AGTT_Hunt (G->vr_agtt_g);
			// vr_agtt_rolls0 = vr_am_gun_rolls;
			G->vr_agtt_rolls0 = G->vr_am_gun_rolls;
			// vr_agtt_casts0 = vr_am_gun_casts;
			G->vr_agtt_casts0 = G->vr_am_gun_casts;
			// vr_agtt_t0 = time;
			G->vr_agtt_t0 = G->time;
			// vr_agtt_last = -1;
			G->vr_agtt_last = -1.0f;
			// vr_agtt_gap = 999999;
			G->vr_agtt_gap = 999999.0f;
			// vr_agtt_dev = 0;
			G->vr_agtt_dev = 0.0f;
			// vr_agtt_seen = 0;
			G->vr_agtt_seen = 0.0f;
			// vr_agtt_rolls = 0;
			G->vr_agtt_rolls = 0.0f;
			// vr_agtt_lastatk = time;
			G->vr_agtt_lastatk = G->time;
			// vr_agtt_phase = 2;
			G->vr_agtt_phase = 2.0f;
			// return;
			return;
		}
		// g.health = 1000;
		Ent (g_).set (&qfields::health, 1000.0f);
		// if(time >= vr_agtt_until)
		if (G->time >= G->vr_agtt_until)
		{
			// vr_agtt_until = time + 15; // (its log, for a reader: where he has got to)
			G->vr_agtt_until = G->time + 15.0f;
			// time - vr_agtt_t0, vlen(g.origin - pl.origin), g.enemy.classname, g.attack_finished - time, g.vr_ag_act));
			t0 = G->time - G->vr_agtt_t0;
			F (OFS_RETURN) = qbi::vlen (E (g_)->origin - E (pl)->origin);
			t1 = E (g_)->enemy.bits ();
			bi::dprint (bi::sprintf (qstr::agtune_dkcool_0f_s_0f_from,
			                         t0,
			                         F (OFS_RETURN),
			                         E (QI (t1))->classname.bits (),
			                         E (g_)->attack_finished - G->time,
			                         E (g_)->vr_ag_act));
		}
		// float seen = vr_am_gun_casts - vr_agtt_casts0;
		seen = G->vr_am_gun_casts - G->vr_agtt_casts0;
		// if(vr_am_gun_rolls - vr_agtt_rolls0 > vr_agtt_rolls)
		if ((G->vr_am_gun_rolls - G->vr_agtt_rolls0) > G->vr_agtt_rolls)
		{
			// vr_agtt_rolls = vr_am_gun_rolls - vr_agtt_rolls0;
			G->vr_agtt_rolls = G->vr_am_gun_rolls - G->vr_agtt_rolls0;
			// vr_agtt_lastatk = time;
			G->vr_agtt_lastatk = G->time;
		}
		// if(seen > vr_agtt_seen)
		if (seen > G->vr_agtt_seen)
		{
			// if(vr_agtt_last >= 0)
			if (G->vr_agtt_last >= 0.0f)
			{
				// vr_agtt_gap = min(vr_agtt_gap, time - vr_agtt_last);
				G->vr_agtt_gap = qbi::min_ (G->vr_agtt_gap, G->time - G->vr_agtt_last);
				// else
				// vr_agtt_dev = time - vr_agtt_t0; // (his first)
			}
			else
			{
				G->vr_agtt_dev = G->time - G->vr_agtt_t0;
				// vr_agtt_last = time;
			}
			G->vr_agtt_last = G->time;
			// vr_agtt_seen = seen;
			G->vr_agtt_seen = seen;
		}
		// float armed = g.vr_ag_prop && VR_AG_Class(g.vr_ag_wid) != VR_AG_CLASS_MELEE;
		t0 = E (g_)->vr_ag_prop.bits ();
		if (QI (t0))
		{
			t1 = qc::VR_AG_Class (E (g_)->vr_ag_wid) != 1.0f;
		}
		armed = t0 && t1;
		// if(!armed || time - vr_agtt_t0 >= VR_AGTT_DKCOOL_S)
		t0 = !armed;
		if (!QI (t0))
		{
			t1 = (G->time - G->vr_agtt_t0) >= G->TOOCLOSE_CHARMER_DISTANCE_;
		}
		if (t0 || t1)
		{
			// float cd = cvar_hget(cvarh_vr_agdknight_cast_cooldown);
			cd = qbi::cvar_hget (G->cvarh_vr_agdknight_cast_cooldown);
			// float gun = vr_am_gun_rolls - vr_agtt_rolls0 - seen;
			gun = (G->vr_am_gun_rolls - G->vr_agtt_rolls0) - seen;
			// float span = max(1, vr_agtt_lastatk - vr_agtt_t0); // (to his last attack)
			span = qbi::max_ (1.0f, G->vr_agtt_lastatk - G->vr_agtt_t0);
			// cd, span, seen, span / max(1, seen), vr_agtt_gap, vr_agtt_dev));
			t0 = span / qbi::max_ (1.0f, seen);
			bi::dprint (
			    bi::sprintf (qstr::agtune_dkcool_cooldown_g_s_over, cd, span, seen, t0, G->vr_agtt_gap, G->vr_agtt_dev));
			// gun, 100 * seen / max(1, seen + gun), g.vr_ag_wid, VR_AG_Class(g.vr_ag_wid), g.health));
			t0 = 100.0f * seen;
			t1 = seen + gun;
			t0 = t0 / qbi::max_ (1.0f, t1);
			F (OFS_RETURN) = qc::VR_AG_Class (E (g_)->vr_ag_wid);
			bi::dprint (
			    bi::sprintf (qstr::agtune_dkcool_g_gun_attacks_0f, gun, t0, E (g_)->vr_ag_wid, F (OFS_RETURN), E (g_)->health));
			// VR_Test_Check(span >= 30 && seen >= span / (2 * cd) && gun >= seen * 0.5 && vr_agtt_gap >= cd - 0.02,
			t0 = span >= 30.0f;
			if (QI (t0))
			{
				t1 = seen >= (span / (2.0f * cd));
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = gun >= (seen * 0.5f);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = G->vr_agtt_gap >= (cd - 0.0199999996f);
			}
			// "dkcool: he attacks until his gun is spent, a cast at least every two cooldowns, none closer than one, firing between");
			qc::VR_Test_Check (float (t0 && t1), qstr::dkcool_he_attacks_until_his_gun);
			// VR_AGTT_End();
			qc::VR_AGTT_End ();
		}
		// return;
		return;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGTT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGTT_Spawn (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_AGTT_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGTT_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Hold (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGTT_Hunt ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Hunt (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGTT_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Next (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGTT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_End ();
	QCPP_DONEG ();
}
void VR_AGTT_Fire ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Fire (F (OFS_PARM0), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_AGTT_Reload ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGTT_Reload (F (OFS_PARM0));
}
void VR_AGTT_Step ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGTT_Step (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGTT_SpeedSet ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_SpeedSet (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGTT_SwingBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_SwingBegin (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGTT_Off ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGTT_Off (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
}
void VR_AGTune_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTune_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
