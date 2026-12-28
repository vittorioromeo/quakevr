// vr_agtune_test.cpp -- the game code of QuakeC's vr_agtune_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/orig_mon_hknight.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_agtune_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int flags = 76;
constexpr int classname = 28;
} // namespace fld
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
constexpr int SUB_Null = 879;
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
	int p = G->vr_agtt_pl.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * dist), 1.0f, Ent (p));
	glm::vec3 at = G->trace_endpos - (G->v_forward * 24.0f);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 746690, F (OFS_RETURN));
	game::self ().set (&qfields::weapon, code);
	qc::VR_AM_Spawn (kind);
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_agtune_test.qc:74
void VR_AGTT_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Remove);
	if (!g_)
	{
		return;
	}
	if (E (g_)->vr_ag_prop)
	{
		E (g_)->vr_ag_prop.set (&qfields::weaponinst, G->world);
		bi::remove (E (g_)->vr_ag_prop);
	}
	g_.set (&qfields::vr_ag_prop, G->world);
	bi::remove (g_);
}

// vr_agtune_test.qc:90
void VR_AGTT_Hold (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Hold);
	g_.set (&qfields::think, game::Fn (fnum::SUB_Null));
	g_.set (&qfields::nextthink, -1.0f);
	g_.set (&qfields::enemy, G->vr_agtt_pl);
	g_.set (&qfields::health, 1000.0f);
	g_.set (&qfields::attack_finished, G->time + 100.0f);
}

// vr_agtune_test.qc:99
void VR_AGTT_Hunt (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Hunt);
	const SelfScope selfScope (g_);
	game::self ().set (&qfields::enemy, G->vr_agtt_pl);
	qc::FoundTarget (game::self ());
}

// vr_agtune_test.qc:108
void VR_AGTT_Next (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Next);
	qc::VR_AGTT_Remove (G->vr_agtt_g);
	G->vr_agtt_g = G->world;
	G->vr_agtt_case = c;
	G->vr_agtt_phase = 0.0f;
	G->vr_agtt_t0 = G->time;
	G->vr_agtt_until = G->time + 20.0f;
}

// vr_agtune_test.qc:118
void VR_AGTT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_End);
	qc::VR_AGTT_Remove (G->vr_agtt_g);
	G->vr_agtt_g = G->world;
	bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_agtt_keep[0]).bits ())));
	bi::cvar_set (qstr::vr_agdknight, Str (QI (bi::ftos (G->vr_agtt_keep[1]).bits ())));
	bi::cvar_set (qstr::vr_agrunt_speed, qstr::n1);
	bi::cvar_set (qstr::vr_agrunt_speed_back, qstr::n1);
	bi::cvar_set (qstr::vr_agrunt_speed_strafe, qstr::n1);
	G->vr_agtt_pl.set (&qfields::flags,
	                   E (G->vr_agtt_pl)->flags - (float)((int)E (G->vr_agtt_pl)->flags & (int)qk::FL_NOTARGET));
	G->vr_agtt_case = 0.0f;
	qc::VR_Test_Verdict ();
	bi::cvar_set (qstr::vr_agtune_test, qstr::n0);
}

// vr_agtune_test.qc:134
void VR_AGTT_Fire (float code, float want, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Fire);
	float t0 = G->vr_agtt_phase == 0.0f;
	if (QI (t0))
	{
		if (!QI (qc::VR_AG_Decode (code)))
		{
			bi::sprintf (qstr::fire_s_not_here_no_ad, name);
			qc::VR_Test_Check (1.0f, Str (QI (F (OFS_RETURN))));
			G->vr_agtt_phase = 9.0f;
			return;
		}
		G->vr_agtt_g = qc::VR_AGTT_Spawn (qk::VR_AM_GRUNT, code, 300.0f);
		G->vr_agtt_g.set (&qfields::health, 1000.0f);
		qc::VR_AGTT_Hunt (G->vr_agtt_g);
		G->vr_agtt_shots = 0.0f;
		G->vr_agtt_last = -1.0f;
		G->vr_agtt_gap = 100.0f;
		G->vr_agtt_phase = 1.0f;
		return;
	}
	int p = E (G->vr_agtt_g)->vr_ag_prop.ofs ();
	if (p)
	{
		t0 = E (p)->vr_ag_total_shots > G->vr_agtt_shots;
	}
	if (QF (p) && t0)
	{
		if (G->vr_agtt_last >= 0.0f)
		{
			G->vr_agtt_gap = qbi::min_ (G->vr_agtt_gap, G->time - G->vr_agtt_last);
		}
		G->vr_agtt_shots = E (p)->vr_ag_total_shots;
		G->vr_agtt_last = G->time;
		// (never a reload between)
		t0 = E (p)->weaponinst.bits ();
		F (OFS_RETURN) = qbi::max_ (E (E (p)->weaponinst)->wi_clip, 10.0f);
		Ent (QI (t0)).set (&qfields::wi_clip, F (OFS_RETURN));
	}
	if ((G->vr_agtt_shots >= 8.0f) || (G->time > G->vr_agtt_until))
	{
		t0 = (G->vr_agtt_shots >= 8.0f) && (qbi::fabs (G->vr_agtt_gap - want) < 0.0199999996f);
		bi::sprintf (qstr::fire_s_g_shots_the_least,
		             name,
		             G->vr_agtt_shots,
		             G->vr_agtt_gap,
		             want,
		             G->time > G->vr_agtt_until ? qstr::timed_out.id () : qstr::empty.id ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_agtt_phase = 9.0f;
	}
}

// vr_agtune_test.qc:174
float VR_AGTT_Reload (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Reload);
	float ternary;
	if (G->vr_agtt_phase == 0.0f)
	{
		G->vr_agtt_g = qc::VR_AGTT_Spawn (qk::VR_AM_GRUNT, wid, 200.0f);
		qc::VR_AGTT_Hold (G->vr_agtt_g);
		Ent (E (E (G->vr_agtt_g)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 0.0f);
		G->vr_agtt_g.set (&qfields::vr_ag_reserve, 50.0f);
		G->vr_agtt_shots = E (G->vr_agtt_g)->vr_ag_reloads;
		{
			const SelfScope selfScope (G->vr_agtt_g);
			qc::vr_ag_reload1 (game::self ());
		}
		G->vr_agtt_t0 = G->time;
		G->vr_agtt_phase = 1.0f;
		return -1.0f;
	}
	if (E (G->vr_agtt_g)->vr_ag_reloads > G->vr_agtt_shots)
	{
		float t = G->time - G->vr_agtt_t0;
		qc::VR_AGTT_Remove (G->vr_agtt_g);
		G->vr_agtt_g = G->world;
		G->vr_agtt_phase = 0.0f;
		return t;
	}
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
	glm::vec3 o = E (g_)->origin;
	{
		const SelfScope selfScope (g_);
		qc::VR_AG_Walk (game::self (), E (g_)->angles.y + rel, 10.0f);
	}
	float d = qbi::vlen (E (g_)->origin - o);
	bi::setorigin (g_, o);
	return d;
}

// vr_agtune_test.qc:215
void VR_AGTT_SpeedSet (float s, float b, float st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_SpeedSet);
	bi::cvar_set (qstr::vr_agrunt_speed, Str (QI (bi::ftos (s).bits ())));
	bi::cvar_set (qstr::vr_agrunt_speed_back, Str (QI (bi::ftos (b).bits ())));
	bi::cvar_set (qstr::vr_agrunt_speed_strafe, Str (QI (bi::ftos (st).bits ())));
	int g_ = G->vr_agtt_g.ofs ();
	float f = qc::VR_AGTT_Step (Ent (g_), 0.0f);
	float bk = qc::VR_AGTT_Step (Ent (g_), 180.0f);
	float sd = qc::VR_AGTT_Step (Ent (g_), 90.0f);
	float t0 = ((qbi::fabs (f - (10.0f * s)) < 0.0500000007f) && (qbi::fabs (bk - ((10.0f * s) * b)) < 0.0500000007f)) &&
	           qbi::fabs (sd - ((10.0f * s) * st)) < 0.0500000007f;
	bi::sprintf (qstr::speed_sliders_g_g_g_forward, s, b, st, f, bk, sd);
	I (OFS_PARM0) = qstr::want_2f_2f_2f.id ();
	F (OFS_PARM1) = 10.0f * s;
	F (OFS_PARM2) = (10.0f * s) * b;
	F (OFS_PARM3) = (10.0f * s) * st;
	float t1 = F (OFS_RETURN);
	QCPP_BUILTIN (746969, 4, 65); // sprintf
	qc::VR_Test_Check (t0, Str (QI (bi::strcat (Str (QI (t1)), Str (QI (F (OFS_RETURN)))).bits ())));
}

// vr_agtune_test.qc:230
void VR_AGTT_SwingBegin (Ent g_, float raised)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_SwingBegin);
	{
		const SelfScope selfScope (g_);
		qc::VR_AGP_Begin (qk::VR_AGP_SWING);
	}
	g_.set (&qfields::vr_ag_act_kind, 0.0f);
	g_.set (&qfields::vr_ag_act_var, 0.5f);
	if (raised != 0.0f)
	{
		g_.set (&qfields::vr_agpar_w, 1.0f);
		// (a blow coming at its chest from its left)
		glm::vec3 v0 = qc::VR_AGPar_Chest (g_) + glm::vec3 (17.0f, 10.0f, 4.0f);
		g_.set (&qfields::vr_agpar_t, v0);
		g_.set (&qfields::vr_agpar_seen, G->time);
		// (no new parry: the one raised going out)
		g_.set (&qfields::vr_agpar_ready, -1.0f);
	}
	G->vr_agtt_k = 0.0f;
}

// vr_agtune_test.qc:249
float VR_AGTT_Off (glm::vec3 f, glm::vec3 u, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Off);
	float t90 = qbi::vlen (f - game::at (G->vr_agtt_ref, (k * 3.0f) / 3.0f));
	F (OFS_PARM0) = (k * 3.0f) / 3.0f;
	float t0 = t90;
	QSETV (OFS_RETURN, game::at (G->vr_agtt_refu, F (OFS_PARM0)));
	return qbi::max_ (t0, qbi::vlen (u - QV (OFS_RETURN))) * 57.2957802f;
}

// vr_agtune_test.qc:255
void VR_AGTune_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTune_TestFrame);
	float t0;
	float req = qbi::cvar_hget (G->cvarh_vr_agtune_test);
	if (!QI (req))
	{
		return;
	}
	float t1 = G->vr_agtt_phase != -1.0f;
	if ((!G->vr_agtt_case) && t1)
	{
		G->vr_agtt_pl = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		if (!G->vr_agtt_pl)
		{
			return;
		}
		qc::VR_Test_BeginFlags (qstr::agtune, qk::VR_TEST_LOUD);
		G->vr_agtt_keep[0] = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_speed);
		G->vr_agtt_keep[1] = qbi::cvar_hget (G->cvarh_vr_agdknight);
		if (req == 2.0f)
		{
			float sk = qbi::cvar_hget (G->cvarh_skill);
			float want = qc::VR_AgArmor_SkillValue (qbi::min_ (3.0f, qbi::max_ (0.0f, qbi::rint (sk))), 0.0f);
			float n = 0.0f;
			float worn = 0.0f;
			int e = bi::nextent (G->world).ofs ();
			while (frame.turn () && e)
			{
				t0 = E (e)->vr_ag;
				t1 = (t0 != 0.0f) && (E (e)->vr_ag_kind <= 3.0f);
				if (t0 && t1)
				{
					n = n + 1.0f;
					worn = worn + (E (e)->vr_ar_type > 0.0f);
				}
				e = bi::nextent (Ent (e)).ofs ();
			}
			t0 = n >= 5.0f;
			if (QI (t0))
			{
				t1 = worn / qbi::max_ (1.0f, n);
				t1 = qbi::fabs (t1 - want) <= 0.200000003f;
			}
			t0 = t0 && t1;
			t1 = worn / qbi::max_ (1.0f, n);
			F (OFS_RETURN) = qbi::rint (sk);
			bi::sprintf (qstr::armour_s_on_skill_g_g, G->mapname, sk, worn, n, t1, F (OFS_RETURN), want);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Verdict ();
			bi::cvar_set (qstr::vr_agtune_test, qstr::n0);
			return;
		}
		t1 = QF (QCPP_ADDRESS (G->vr_agtt_pl, fld::flags, 747115));
		QCPP_STOREP (QI (t1), QI ((float)((int)E (G->vr_agtt_pl)->flags | (int)qk::FL_NOTARGET)));
		G->vr_agtt_k = 0.0f;
		G->vr_agtt_rl0 = 0.0f;
		if (req == 3.0f)
		{
			// (dkcool, on its own)
			qc::VR_AGTT_Next (6.0f);
			return;
		}
		qc::VR_AGTT_Next (1.0f);
	}
	int pl = G->vr_agtt_pl.ofs ();
	F (OFS_RETURN) = qbi::max_ (E (pl)->health, 1000.0f);
	Ent (pl).set (&qfields::health, F (OFS_RETURN));
	float c = G->vr_agtt_case;
	int g_ = G->vr_agtt_g.ofs ();
	int oldself = G->self.ofs ();
	if (c == 1.0f)
	{
		Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_NOTARGET));
		if (G->vr_agtt_k == 0.0f)
		{
			qc::VR_AGTT_Fire (qk::VR_AG_CODE_PLASMAGUN, qk::AD_PLASMAGUN_REFIRE, qstr::ad_plasma_gun);
			if (G->vr_agtt_phase == 9.0f)
			{
				qc::VR_AGTT_Next (1.0f);
				G->vr_agtt_k = 1.0f;
			}
			return;
		}
		qc::VR_AGTT_Fire (WID_NAILGUN, 0.100000001f, qstr::nailgun);
		if (G->vr_agtt_phase == 9.0f)
		{
			G->vr_agtt_k = 0.0f;
			Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)qk::FL_NOTARGET));
			qc::VR_AGTT_Next (2.0f);
		}
		return;
	}
	if (c == 2.0f)
	{
		float t = qc::VR_AGTT_Reload (G->vr_agtt_rl0 > 0.0f ? WID_SUPER_SHOTGUN : WID_SHOTGUN);
		if (t < 0.0f)
		{
			return;
		}
		if (G->vr_agtt_rl0 <= 0.0f)
		{
			G->vr_agtt_rl0 = qbi::max_ (0.00100000005f, t);
			G->vr_agtt_until = G->time + 20.0f;
			return;
		}
		float ssg = qbi::cvar_hget (G->cvarh_vr_agrunt_reload_ssg);
		t0 = (t > 0.0f) && (qbi::fabs ((t / G->vr_agtt_rl0) - ssg) < 0.0299999993f);
		bi::sprintf (qstr::reload_the_shotgun_s_3f_s, G->vr_agtt_rl0, t, t / G->vr_agtt_rl0, ssg);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_agtt_rl0 = 0.0f;
		qc::VR_AGTT_Next (3.0f);
		return;
	}
	if (c == 3.0f)
	{
		if (G->vr_agtt_phase == 0.0f)
		{
			G->vr_agtt_g = qc::VR_AGTT_Spawn (qk::VR_AM_GRUNT, WID_SHOTGUN, 200.0f);
			qc::VR_AGTT_Hold (G->vr_agtt_g);
			G->vr_agtt_phase = 1.0f;
			return;
		}
		if ((!(float)((int)E (G->vr_agtt_g)->flags & (int)qk::FL_ONGROUND)) && (G->time < G->vr_agtt_until))
		{
			// (on its feet first: walkmove's)
			return;
		}
		qc::VR_AGTT_SpeedSet (1.0f, 1.0f, 1.0f);
		qc::VR_AGTT_SpeedSet (0.5f, 1.0f, 1.0f);
		qc::VR_AGTT_SpeedSet (1.0f, 0.5f, 1.0f);
		qc::VR_AGTT_SpeedSet (1.0f, 1.0f, 0.5f);
		bi::cvar_set (qstr::vr_agrunt_speed, qstr::n1);
		bi::cvar_set (qstr::vr_agrunt_speed_back, qstr::n1);
		bi::cvar_set (qstr::vr_agrunt_speed_strafe, qstr::n1);
		qc::VR_AGTT_Next (4.0f);
		return;
	}
	if (c == 4.0f)
	{
		if (G->vr_agtt_phase == 0.0f)
		{
			bi::cvar_set (qstr::vr_agrunt_melee_speed, qstr::n0_3);
			G->vr_agtt_g = qc::VR_AGTT_Spawn (qk::VR_AM_GRUNT, WID_SWORD, 60.0f);
			qc::VR_AGTT_Hold (G->vr_agtt_g);
			G->vr_agtt_phase = 0.5f;
			G->vr_agtt_dev = 0.0f;
			G->vr_agtt_wmax = 0.0f;
			G->vr_agtt_dev0 = 0.0f;
			return;
		}
		if (G->vr_agtt_phase == 0.5f)
		{
			// (settled, its weapon posed a while)
			if ((G->time - G->vr_agtt_t0) > 0.300000012f)
			{
				G->vr_agtt_home = E (g_)->origin;
				G->vr_agtt_yaw = E (g_)->angles.y;
				qc::VR_AGTT_SwingBegin (Ent (g_), 0.0f);
				G->vr_agtt_phase = 1.0f;
			}
			return;
		}
		Ent (g_).set (&qfields::health, 1000.0f);
		// (its act's think its own: VR_AGP_Begin set it)
		Ent (g_).set (&qfields::attack_finished, G->time + 100.0f);
		int p = E (g_)->vr_ag_prop.ofs ();
		bi::makevectors (E (p)->angles);
		float k = G->vr_agtt_k;
		G->vr_agtt_k = G->vr_agtt_k + 1.0f;
		if (E (g_)->vr_ag_act && (k < 512.0f))
		{
			if (G->vr_agtt_phase == 1.0f)
			{
				game::ref (G->vr_agtt_ref, (k * 3.0f) / 3.0f) = G->v_forward;
				game::ref (G->vr_agtt_refu, (k * 3.0f) / 3.0f) = G->v_up;
				return;
			}
			if ((G->time - G->vr_agtt_t0) >= 0.200000003f)
			{
				float t92 = qc::VR_AGTT_Off (G->v_forward, G->v_up, k);
				G->vr_agtt_dev = qbi::max_ (G->vr_agtt_dev, t92);
				G->vr_agtt_wmax = qbi::max_ (G->vr_agtt_wmax, E (g_)->vr_agpar_w);
				return;
			}
			// (the parry going out: it was in)
			float t93 = qc::VR_AGTT_Off (G->v_forward, G->v_up, k);
			G->vr_agtt_dev0 = qbi::max_ (G->vr_agtt_dev0, t93);
			return;
		}
		if (G->vr_agtt_phase == 1.0f)
		{
			G->vr_agtt_phase = 2.0f;
			G->vr_agtt_t0 = G->time;
			// (as the reference began: its step in undone)
			bi::setorigin (Ent (g_), G->vr_agtt_home);
			QSETF (g_, fld::angles_y, 747351, G->vr_agtt_yaw);
			qc::VR_AGTT_SwingBegin (Ent (g_), 1.0f);
			return;
		}
		t0 = (G->vr_agtt_dev < 1.0f) && (G->vr_agtt_wmax < 0.00999999978f) && (G->vr_agtt_dev0 > 5.0f) && (k > 30.0f);
		bi::sprintf (qstr::swing_at_enemy_melee_speed_0, G->vr_agtt_dev0, G->vr_agtt_dev, G->vr_agtt_wmax, k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_agtt_keep[0]).bits ())));
		qc::VR_AGTT_Next (5.0f);
		return;
	}
	if (c == 5.0f)
	{
		if (G->vr_agtt_phase == 0.0f)
		{
			bi::cvar_set (qstr::vr_agdknight, qstr::n1);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (pl)->angles.y);
			G->self = Ent (bi::spawn ().ofs ());
			game::self ().set (&qfields::classname, qstr::monster_hell_knight);
			bi::setorigin (G->self, E (pl)->origin + (G->v_forward * 380.0f));
			QSETF (G->self, fld::angles_y, 747403, E (pl)->angles.y + 180.0f);
			game::self ().set (&qfields::weapon, WID_SHOTGUN);
			qc::monster_hell_knight ();
			G->vr_agtt_g = G->self;
			G->self = Ent (oldself);
			G->vr_agtt_phase = 1.0f;
			return;
		}
		if (G->vr_agtt_phase == 1.0f)
		{
			if (!E (g_)->vr_ag || QCPP_ENOT (E (g_)->vr_ag_prop))
			{
				qc::VR_Test_Check (0.0f, qstr::cast_no_armed_death_knight_with);
				qc::VR_AGTT_End ();
				return;
			}
			Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_NOTARGET));
			Ent (g_).set (&qfields::enemy, Ent (pl));
			Ent (g_).set (&qfields::health, 1000.0f);
			G->vr_agtt_shots0 = G->vr_am_cast_shots;
			G->vr_agtt_casts0 = G->vr_am_casts;
			oldself = G->self.ofs ();
			G->self = Ent (g_);
			qc::VR_AGP_Cast ();
			G->self = Ent (oldself);
			Ent (g_).set (&qfields::attack_finished, G->time + 100.0f);
			G->vr_agtt_phase = 2.0f;
			G->vr_agtt_gap = -1.0f;
			return;
		}
		Ent (g_).set (&qfields::attack_finished, G->time + 100.0f);
		float shots = G->vr_am_cast_shots - G->vr_agtt_shots0;
		float flying = 0.0f;
		int e2 = bi::find (G->world, fld::classname, qstr::knightspike).ofs ();
		while (frame.turn () && e2)
		{
			flying = flying + (E (e2)->owner.ofs () == g_);
			e2 = bi::find (Ent (e2), fld::classname, qstr::knightspike).ofs ();
		}
		if ((G->vr_agtt_phase == 2.0f) && (shots >= 1.0f))
		{
			G->vr_agtt_phase = 3.0f;
			G->vr_agtt_last = G->time;
		}
		if ((G->vr_agtt_phase == 3.0f) && (shots >= 6.0f) && (G->vr_agtt_gap < 0.0f))
		{
			// (the sweep's span, first to last)
			G->vr_agtt_gap = G->time - G->vr_agtt_last;
			// (in flight as the last leaves)
			G->vr_agtt_dev = flying;
		}
		if (((G->vr_agtt_gap >= 0.0f) && QCPP_ENOT (bi::find (G->world, fld::classname, qstr::vr_ag_caster).ofs ())) ||
		    (G->time > G->vr_agtt_until))
		{
			t0 = (shots == 6.0f) && (G->vr_agtt_dev == 6.0f) && ((G->vr_am_casts - G->vr_agtt_casts0) == 1.0f) &&
			     (qbi::fabs (G->vr_agtt_gap - 0.5f) < 0.0299999993f);
			bi::sprintf (qstr::cast_a_death_knight_s_gun,
			             shots,
			             G->vr_agtt_gap,
			             G->vr_agtt_dev,
			             G->time > G->vr_agtt_until ? qstr::timed_out.id () : qstr::empty.id ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_AGTT_End ();
		}
		return;
	}
	if (c == 6.0f)
	{
		if (G->vr_agtt_phase == 0.0f)
		{
			bi::cvar_set (qstr::vr_agdknight, qstr::n1);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (pl)->angles.y);
			G->self = Ent (bi::spawn ().ofs ());
			game::self ().set (&qfields::classname, qstr::monster_hell_knight);
			bi::setorigin (G->self, E (pl)->origin + (G->v_forward * 380.0f));
			QSETF (G->self, fld::angles_y, 747543, E (pl)->angles.y + 180.0f);
			game::self ().set (&qfields::weapon, WID_SHOTGUN);
			qc::monster_hell_knight ();
			G->vr_agtt_g = G->self;
			G->self = Ent (oldself);
			G->vr_agtt_t0 = G->time;
			G->vr_agtt_phase = 1.0f;
			return;
		}
		if (G->vr_agtt_phase == 1.0f)
		{
			if (E (g_)->view_ofs.z <= 0.0f)
			{
				if ((G->time - G->vr_agtt_t0) > 2.0f)
				{
					qc::VR_Test_Check (0.0f, qstr::dkcool_his_spawn_finished_timed_out);
					qc::VR_AGTT_End ();
				}
				return;
			}
			Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_NOTARGET));
			qc::VR_AGTT_Hunt (G->vr_agtt_g);
			G->vr_agtt_rolls0 = G->vr_am_gun_rolls;
			G->vr_agtt_casts0 = G->vr_am_gun_casts;
			G->vr_agtt_t0 = G->time;
			G->vr_agtt_last = -1.0f;
			G->vr_agtt_gap = 999999.0f;
			G->vr_agtt_dev = 0.0f;
			G->vr_agtt_seen = 0.0f;
			G->vr_agtt_rolls = 0.0f;
			G->vr_agtt_lastatk = G->time;
			G->vr_agtt_phase = 2.0f;
			return;
		}
		Ent (g_).set (&qfields::health, 1000.0f);
		if (G->time >= G->vr_agtt_until)
		{
			// (its log, for a reader: where he has got to)
			G->vr_agtt_until = G->time + 15.0f;
			t0 = G->time - G->vr_agtt_t0;
			float t94 = qbi::vlen (E (g_)->origin - E (pl)->origin);
			t1 = E (g_)->enemy.bits ();
			bi::dprint (bi::sprintf (qstr::agtune_dkcool_0f_s_0f_from,
			                         t0,
			                         t94,
			                         E (QI (t1))->classname.bits (),
			                         E (g_)->attack_finished - G->time,
			                         E (g_)->vr_ag_act));
		}
		float seen = G->vr_am_gun_casts - G->vr_agtt_casts0;
		if ((G->vr_am_gun_rolls - G->vr_agtt_rolls0) > G->vr_agtt_rolls)
		{
			G->vr_agtt_rolls = G->vr_am_gun_rolls - G->vr_agtt_rolls0;
			G->vr_agtt_lastatk = G->time;
		}
		if (seen > G->vr_agtt_seen)
		{
			if (G->vr_agtt_last >= 0.0f)
			{
				G->vr_agtt_gap = qbi::min_ (G->vr_agtt_gap, G->time - G->vr_agtt_last);
				// (his first)
			}
			else
			{
				G->vr_agtt_dev = G->time - G->vr_agtt_t0;
			}
			G->vr_agtt_last = G->time;
			G->vr_agtt_seen = seen;
		}
		// float armed = g.vr_ag_prop && VR_AG_Class(g.vr_ag_wid) != VR_AG_CLASS_MELEE;
		t0 = E (g_)->vr_ag_prop.bits ();
		if (QI (t0))
		{
			t1 = qc::VR_AG_Class (E (g_)->vr_ag_wid) != 1.0f;
		}
		float armed = t0 && t1;
		if (!armed || ((G->time - G->vr_agtt_t0) >= qk::VR_AGTT_DKCOOL_S))
		{
			float cd = qbi::cvar_hget (G->cvarh_vr_agdknight_cast_cooldown);
			float gun = (G->vr_am_gun_rolls - G->vr_agtt_rolls0) - seen;
			// (to his last attack)
			float span = qbi::max_ (1.0f, G->vr_agtt_lastatk - G->vr_agtt_t0);
			bi::dprint (bi::sprintf (qstr::agtune_dkcool_cooldown_g_s_over,
			                         cd,
			                         span,
			                         seen,
			                         span / qbi::max_ (1.0f, seen),
			                         G->vr_agtt_gap,
			                         G->vr_agtt_dev));
			t0 = 100.0f * seen;
			t0 = t0 / qbi::max_ (1.0f, seen + gun);
			float t95 = qc::VR_AG_Class (E (g_)->vr_ag_wid);
			bi::dprint (bi::sprintf (qstr::agtune_dkcool_g_gun_attacks_0f, gun, t0, E (g_)->vr_ag_wid, t95, E (g_)->health));
			qc::VR_Test_Check (float ((span >= 30.0f) && (seen >= (span / (2.0f * cd))) && (gun >= (seen * 0.5f)) &&
			                          (G->vr_agtt_gap >= (cd - 0.0199999996f))),
			                   qstr::dkcool_he_attacks_until_his_gun);
			qc::VR_AGTT_End ();
		}
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
