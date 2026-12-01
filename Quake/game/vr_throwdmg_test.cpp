// vr_throwdmg_test.cpp -- the game code of QuakeC's vr_throwdmg_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_throwdmg_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_TD_Kind = 4398;
constexpr int VR_TD_Dagger = 4399;
constexpr int VR_TD_Way = 4400;
constexpr int VR_TD_Name = 4401;
constexpr int VR_TD_Start = 4402;
constexpr int VR_TD_Gibbed = 4403;
constexpr int VR_TD_Off = 4404;
constexpr int VR_TD_Frame = 4405;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blade_v_kind_g_movetype_g {60388}; // " blade %v, kind %g, movetype %g\n"
constexpr game::StrImm dagger {59825}; // "dagger"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm every_point_first_throw_stayed_in {60382}; // "every point first throw stayed in the body (%g of %g)"
constexpr game::StrImm flat {57420}; // "flat"
constexpr game::StrImm flat_and_handle_first_throws_struck {60383}; // "flat and handle first throws struck as blunt blows (%g of..."
constexpr game::StrImm floating_g_frames_stuck_in_a {60394}; // ", FLOATING (%g frames stuck in a gibbed or gone body)"
constexpr game::StrImm g_floated_most_damage_0f_nl {60380}; // " %g floated; most damage %.0f\n"
constexpr game::StrImm gibbed {60391}; // ", GIBBED"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm handle_first {58427}; // "handle first"
constexpr game::StrImm hard_throws_kill_g_of_g {60384}; // "hard throws kill (%g of %g bodies)"
constexpr game::StrImm in_the_body {60393}; // "in the body"
constexpr game::StrImm killed {60390}; // ", killed"
constexpr game::StrImm knight {55675}; // "knight"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm no_blade_left_floating_off_the {60385}; // "no blade left floating off the body it killed (%g)"
constexpr game::StrImm no_thrown_sword_or_dagger_gibbed {60381}; // "no thrown sword or dagger gibbed its body (%g gibbed)"
constexpr game::StrImm not_stuck {59935}; // "not stuck"
constexpr game::StrImm ogre {55674}; // "ogre"
constexpr game::StrImm point_first {59937}; // "point first"
constexpr game::StrImm point_first_g_of_g_in {60379}; // " point first %g of %g in the body, flat or handle first %..."
constexpr game::StrImm s_s_health_g_g_0f {60389}; // "%s: %s: health %g -> %g (%.0f dealt)%s%s,"
constexpr game::StrImm s_s_s {60376}; // "%s, %s %s"
constexpr game::StrImm s_thrown_blades_at_g_m {60378}; // "%s: thrown blades at %g m/s: %g of %g bodies killed, %g g..."
constexpr game::StrImm s_tip_off_its_torso_1f {60392}; // " %s; tip off its torso %.1f, moved %.1f since%s\n"
constexpr game::StrImm stuck {57548}; // "stuck"
constexpr game::StrImm sword {59838}; // "sword"
constexpr game::StrImm throwdmg_2f_s_body_v_model {60387}; // "throwdmg: %.2f s: body %v (model at %v, torso %v), health..."
constexpr game::StrImm tune_vr_throw_point_align_0 {60377}; // "tune vr_throw_point_align 0\n"
constexpr game::StrImm tune_vr_throw_point_align_g {60386}; // "tune vr_throw_point_align %g\n"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_throwdmg_test.qc:33
float VR_TD_Kind (float c)
{
	const FnFrame frame (fnum::VR_TD_Kind);
	float m, ternary, ternary_77502;
	// float(float c) VR_TD_Kind = { float m = floor(c / 6); return (m == 0) ? 0 : ((m == 1) ? 5 : 1); }; // grunt, knight, ogre
	m = qbi::floor (c / 6.0f);
	if (m == 0.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	if (m == 1.0f)
	{
		ternary_77502 = 5.0f;
	}
	else
	{
		ternary_77502 = 1.0f;
	}
	ternary = ternary_77502;
	return ternary;
}

// vr_throwdmg_test.qc:34
float VR_TD_Dagger (float c)
{
	const FnFrame frame (fnum::VR_TD_Dagger);
	float t0;
	// float(float c) VR_TD_Dagger = { return floor(c / 3) & 1; };
	t0 = (float)((int)qbi::floor (c / 3.0f) & (int)1.0f);
	return t0;
}

// vr_throwdmg_test.qc:35
float VR_TD_Way (float c)
{
	const FnFrame frame (fnum::VR_TD_Way);
	float t0;
	// float(float c) VR_TD_Way = { return c - floor(c / 3) * 3; }; // 0 point first, 1 flat, 2 handle first
	t0 = qbi::floor (c / 3.0f) * 3.0f;
	return c - t0;
}

// vr_throwdmg_test.qc:38
game::Str VR_TD_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TD_Name);
	float k, w;
	int ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	bool t0;
	// float k = VR_TD_Kind(c);
	k = qc::VR_TD_Kind (c);
	// float w = VR_TD_Way(c);
	w = qc::VR_TD_Way (c);
	// return sprintf("%s, %s %s", (k == 0) ? "grunt" : ((k == 5) ? "knight" : "ogre"), VR_TD_Dagger(c) ? "dagger" : "sword",
	if (k == 0.0f)
	{
		ternary = qstr::grunt.id ();
	}
	else
	{
		if (k == 5.0f)
		{
			ternary_77503 = qstr::knight.id ();
		}
		else
		{
			ternary_77503 = qstr::ogre.id ();
		}
		ternary = ternary_77503;
	}
	t0 = qc::VR_TD_Dagger (c) != 0.0f;
	if (t0)
	{
		ternary_77504 = qstr::dagger.id ();
	}
	else
	{
		ternary_77504 = qstr::sword.id ();
		// (w == 0) ? "point first" : ((w == 1) ? "flat" : "handle first"));
	}
	if (w == 0.0f)
	{
		ternary_77505 = qstr::point_first.id ();
	}
	else
	{
		if (w == 1.0f)
		{
			ternary_77506 = qstr::flat.id ();
		}
		else
		{
			ternary_77506 = qstr::handle_first.id ();
		}
		ternary_77505 = ternary_77506;
	}
	return bi::sprintf (qstr::s_s_s, ternary, ternary_77504, ternary_77505);
}

// vr_throwdmg_test.qc:46
void VR_TD_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TD_Start);
	// vr_td_case = 0;
	G->vr_td_case = 0.0f;
	// vr_td_speed = cvar_hget(cvarh_vr_throw_max_speed);
	F (OFS_PARM0) = G->cvarh_vr_throw_max_speed;
	QCPP_BUILTIN (319945, 1, 241); // cvar_hget
	G->vr_td_speed = F (OFS_RETURN);
	// vr_td_gibs = 0;
	G->vr_td_gibs = 0.0f;
	// vr_td_killed = 0;
	G->vr_td_killed = 0.0f;
	// vr_td_ptstuck = 0;
	G->vr_td_ptstuck = 0.0f;
	// vr_td_ptn = 0;
	G->vr_td_ptn = 0.0f;
	// vr_td_otherstuck = 0;
	G->vr_td_otherstuck = 0.0f;
	// vr_td_blunt = 0;
	G->vr_td_blunt = 0.0f;
	// vr_td_floated = 0;
	G->vr_td_floated = 0.0f;
	// vr_td_maxdmg = 0;
	G->vr_td_maxdmg = 0.0f;
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// localcmd("tune vr_throw_point_align 0\n"); // (each blade arrives as thrown: point first, flat, handle first)
	bi::localcmd (qstr::tune_vr_throw_point_align_0);
	// VR_ET_To(10);
	qc::VR_ET_To (10.0f);
	// };
}

// vr_throwdmg_test.qc:63
float VR_TD_Gibbed (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TD_Gibbed);
	// return (m.model != vr_td_model) || m.vr_gib;
	return QCPP_SNE (E (m)->model, G->vr_td_model) || E (m)->vr_gib;
}

// vr_throwdmg_test.qc:69
float VR_TD_Off (Ent w, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TD_Off);
	float ternary;
	glm::vec3 an;
	// vector an = modelanchor(m, weaponmuzzle(w));
	an = bi::modelanchor (m, qc::weaponmuzzle (w));
	// return (an_x < 0) ? -1 : fabs(trace_plane_dist);
	if (an.x < 0.0f)
	{
		ternary = -1.0f;
		return ternary;
	}
	ternary = qbi::fabs (G->trace_plane_dist);
	return ternary;
}

// vr_throwdmg_test.qc:75
void VR_TD_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TD_Frame);
	float t1 = F (77527); // (read before written on a path: the VM's slot)
	float t, way, ternary, ternary_77514, gibbed, off, dealt, way_77519, floated, t0;
	int p, m, w, name, ternary_77521, ternary_77522, ternary_77523, ternary_77524, ternary_77525;
	glm::vec3 at, go, line, v0;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_s == 10)
	if (G->vr_et_s == 10.0f)
	{
		// if(vr_td_case >= VR_TD_CASES)
		if (G->vr_td_case >= G->QVR_PARTICLE_PRESET_BATTERYSMOKE_)
		{
			// VR_TD_CASES, vr_td_gibs));
			qc::VR_Test_Print (game::Str (QI (
			    bi::sprintf (qstr::s_thrown_blades_at_g_m,
			                 G->vr_test_tag,
			                 G->vr_td_speed,
			                 G->vr_td_killed,
			                 G->QVR_PARTICLE_PRESET_BATTERYSMOKE_,
			                 G->vr_td_gibs)
			        .bits ())));
			// vr_td_otherstuck, vr_td_blunt));
			qc::VR_Test_Print (game::Str (QI (
			    bi::sprintf (qstr::point_first_g_of_g_in, G->vr_td_ptstuck, G->vr_td_ptn, G->vr_td_otherstuck, G->vr_td_blunt)
			        .bits ())));
			// VR_Test_Print(sprintf(" %g floated; most damage %.0f\n", vr_td_floated, vr_td_maxdmg));
			qc::VR_Test_Print (game::Str (
			    QI (bi::sprintf (qstr::g_floated_most_damage_0f_nl, G->vr_td_floated, G->vr_td_maxdmg).bits ())));
			// VR_Test_Check(vr_td_gibs == 0, sprintf("no thrown sword or dagger gibbed its body (%g gibbed)", vr_td_gibs));
			t0 = G->vr_td_gibs == 0.0f;
			bi::sprintf (qstr::no_thrown_sword_or_dagger_gibbed, G->vr_td_gibs);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_td_ptstuck == vr_td_ptn, sprintf("every point first throw stayed in the body (%g of %g)", vr_td_ptstuck, vr_td_ptn));
			t0 = G->vr_td_ptstuck == G->vr_td_ptn;
			bi::sprintf (qstr::every_point_first_throw_stayed_in, G->vr_td_ptstuck, G->vr_td_ptn);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check((vr_td_otherstuck == 0) && (vr_td_blunt == VR_TD_CASES - vr_td_ptn),
			t0 = G->vr_td_otherstuck == 0.0f;
			if (QI (t0))
			{
				t1 = G->vr_td_blunt == (G->QVR_PARTICLE_PRESET_BATTERYSMOKE_ - G->vr_td_ptn);
			}
			t0 = t0 && t1;
			// sprintf("flat and handle first throws struck as blunt blows (%g of %g; %g stuck)", vr_td_blunt, VR_TD_CASES - vr_td_ptn, vr_td_otherstuck));
			bi::sprintf (qstr::flat_and_handle_first_throws_struck,
			             G->vr_td_blunt,
			             G->QVR_PARTICLE_PRESET_BATTERYSMOKE_ - G->vr_td_ptn,
			             G->vr_td_otherstuck);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_td_killed >= 8, sprintf("hard throws kill (%g of %g bodies)", vr_td_killed, VR_TD_CASES));
			t0 = G->vr_td_killed >= 8.0f;
			bi::sprintf (qstr::hard_throws_kill_g_of_g, G->vr_td_killed, G->QVR_PARTICLE_PRESET_BATTERYSMOKE_);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_td_floated == 0, sprintf("no blade left floating off the body it killed (%g)", vr_td_floated));
			t0 = G->vr_td_floated == 0.0f;
			bi::sprintf (qstr::no_blade_left_floating_off_the, G->vr_td_floated);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// cvar_set("vr_knockdown", "1");
			bi::cvar_set (qstr::vr_knockdown, qstr::n1);
			// localcmd(sprintf("tune vr_throw_point_align %g\n", vr_tp_keep));
			bi::localcmd (bi::sprintf (qstr::tune_vr_throw_point_align_g, G->vr_tp_keep));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// return;
			return;
		}
		// VR_ET_Clean();
		qc::VR_ET_Clean ();
		// VR_EH_ClearGibs();
		qc::VR_EH_ClearGibs ();
		// setorigin(p, vr_eh_home);
		bi::setorigin (Ent (p), G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// makevectors([0, vr_tp_yaw, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_tp_yaw);
		// vr_et_m = VR_Test_Spawn(p, VR_TD_Kind(vr_td_case), p.origin + v_forward * 160, vr_tp_yaw + 180);
		F (OFS_RETURN) = qc::VR_TD_Kind (G->vr_td_case);
		G->vr_et_m = qc::VR_Test_Spawn (Ent (p), F (OFS_RETURN), E (p)->origin + (G->v_forward * 160.0f), G->vr_tp_yaw + 180.0f);
		// VR_ET_To(11);
		qc::VR_ET_To (11.0f);
		// return;
		return;
	}
	// entity m = vr_et_m;
	m = G->vr_et_m.ofs ();
	// if((vr_et_s == 11) && (t > 0.3)) // (on the floor, its pose taken)
	if ((G->vr_et_s == 11.0f) && (t > 0.300000012f))
	{
		// vr_td_model = m.model;
		G->vr_td_model = E (m)->model;
		// vr_td_hp = m.health;
		G->vr_td_hp = E (m)->health;
		// vector at = limbplace(m, 0, 3) + '0 0 6';
		at = bi::limbplace (Ent (m), 0.0f, 3.0f) + glm::vec3 (0.0f, 0.0f, 6.0f);
		// vector go = at - (p.origin + '0 0 22');
		go = at - (E (p)->origin + glm::vec3 (0.0f, 0.0f, 22.0f));
		// go_z = 0;
		go.z = 0.0f;
		// go = normalize(go);
		go = qbi::normalize (go);
		// vector line = go;
		line = go;
		// float way = VR_TD_Way(vr_td_case);
		way = qc::VR_TD_Way (G->vr_td_case);
		// if(way == 1)
		if (way == 1.0f)
		{
			// makevectors([0, vectoyaw(go), 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (go));
			// line = v_right;
			line = G->v_right;
			// else if(way == 2)
		}
		else if (way == 2.0f)
		{
			// line = go * -1;
			line = go * -1.0f;
		}
		// vr_et_flags = VR_TD_Dagger(vr_td_case) ? VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) : 0;
		t0 = qc::VR_TD_Dagger (G->vr_td_case) != 0.0f;
		if (QI (t0))
		{
			t0 = qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_);
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_et_flags = ternary;
		// vr_et_w = VR_ET_ThrowSword(WID_SWORD, at - go * VR_TD_FROM, go, line, TRUE);
		G->vr_et_w = qc::VR_ET_ThrowSword (game::self (), 13.0f, at - (go * G->VR_TD_FROM_), go, line, G->TRUE_);
		// vr_et_flags = 0;
		G->vr_et_flags = 0.0f;
		// vr_et_w.velocity = go * (vr_td_speed * VRMetersToUnits());
		F (OFS_RETURN) = qc::VRMetersToUnits ();
		v0 = go * (G->vr_td_speed * F (OFS_RETURN));
		G->vr_et_w.set (&qfields::velocity, v0);
		// VR_ET_To(12);
		qc::VR_ET_To (12.0f);
		// return;
		return;
	}
	// entity w = vr_et_w;
	w = G->vr_et_w.ofs ();
	// if(vr_et_s == 12)
	if (G->vr_et_s == 12.0f)
	{
		// if(VR_ET_Resolved(w) || ((w.throwhit == QVR_THROWHIT_HIT) && (t > 0.2)))
		t0 = qc::VR_ET_Resolved (Ent (w));
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = (E (w)->throwhit == G->TRUE_) && (t > 0.200000003f);
		}
		if (t0 || t1)
		{
			// vr_td_stuck = (VR_AxeStick_InMonster(w) && (w.vr_stick_embed == AXESTICK_POINT));
			t0 = qc::VR_AxeStick_InMonster (Ent (w));
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (w)->vr_stick_embed == G->TRUE_;
			}
			G->vr_td_stuck = t0 && t1;
			// vr_td_d0 = vr_td_stuck ? VR_TD_Off(w, m) : 0;
			if (G->vr_td_stuck != 0.0f)
			{
				t0 = qc::VR_TD_Off (Ent (w), Ent (m));
				ternary_77514 = t0;
			}
			else
			{
				ternary_77514 = 0.0f;
			}
			G->vr_td_d0 = ternary_77514;
			// vr_td_drift = 0;
			G->vr_td_drift = 0.0f;
			// vr_td_floatcount = 0;
			G->vr_td_floatcount = 0.0f;
			// VR_ET_To(13);
			qc::VR_ET_To (13.0f);
		}
		// return;
		return;
	}
	// if(vr_et_s == 13)
	if (G->vr_et_s == 13.0f)
	{
		// float gibbed = VR_TD_Gibbed(m);
		gibbed = qc::VR_TD_Gibbed (Ent (m));
		// if(VR_AxeStick_InMonster(w) && (w.movetype == MOVETYPE_NONE))
		t0 = qc::VR_AxeStick_InMonster (Ent (w));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (w)->movetype == G->cVR_OffHand;
		}
		if (t0 && t1)
		{
			// if(gibbed || (m.model == ""))
			t0 = gibbed != 0.0f;
			if (!QI (t0))
			{
				t0 = QCPP_SEQ (E (m)->model, qstr::empty);
			}
			if (gibbed || t0)
			{
				// vr_td_floatcount = vr_td_floatcount + 1;
				G->vr_td_floatcount = G->vr_td_floatcount + 1.0f;
				// else
				// float off = VR_TD_Off(w, m);
			}
			else
			{
				off = qc::VR_TD_Off (Ent (w), Ent (m));
				// vr_td_drift = max(vr_td_drift, off);
				G->vr_td_drift = qbi::max_ (G->vr_td_drift, off);
				// vr_td_floatcount = vr_td_floatcount + (off > VR_TD_DRIFT);
				G->vr_td_floatcount = G->vr_td_floatcount + (off > G->IID_NAILS_);
				// if(cvar_hget(cvarh_developer) && (floor(t * 4) != floor((t - frametime) * 4)))
			}
		}
		t0 = qbi::cvar_hget (G->cvarh_developer);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			F (OFS_RETURN) = qbi::floor (t * 4.0f);
			F (OFS_PARM0) = (t - G->frametime) * 4.0f;
			t1 = F (OFS_RETURN);
			QCPP_BUILTIN (320232, 1, 33); // floor
			t1 = t1 != F (OFS_RETURN);
		}
		if (t0 && t1)
		{
			// dprint(sprintf("throwdmg: %.2f s: body %v (model at %v, torso %v), health %g, flags %g;", t, m.origin, limbplace(m, 0, 0),
			// limbplace(m, 0, 3), m.health, m.flags & FL_MONSTER));
			v0 = bi::limbplace (Ent (m), 0.0f, 0.0f);
			bi::limbplace (Ent (m), 0.0f, 3.0f);
			bi::dprint (bi::sprintf (qstr::throwdmg_2f_s_body_v_model,
			                         t,
			                         E (m)->origin,
			                         v0,
			                         QV (OFS_RETURN),
			                         E (m)->health,
			                         (float)((int)E (m)->flags & (int)G->FL_MONSTER_)));
			// dprint(sprintf(" blade %v, kind %g, movetype %g\n", w.origin, w.vr_stick_kind, w.movetype));
			bi::dprint (bi::sprintf (qstr::blade_v_kind_g_movetype_g, E (w)->origin, E (w)->vr_stick_kind, E (w)->movetype));
		}
		// if(t < VR_TD_WATCH)
		if (t < G->VR_ATT_DAGGER_)
		{
			// return;
			return;
		}
		// string name = VR_TD_Name(vr_td_case);
		name = qc::VR_TD_Name (G->vr_td_case).id ();
		// float dealt = vr_td_hp - max(m.health, -100);
		dealt = G->vr_td_hp - qbi::max_ (E (m)->health, -100.0f);
		// float way = VR_TD_Way(vr_td_case);
		way_77519 = qc::VR_TD_Way (G->vr_td_case);
		// float floated = (vr_td_floatcount > 3);
		floated = G->vr_td_floatcount > 3.0f;
		// vr_td_dead = (m.health <= 0);
		G->vr_td_dead = E (m)->health <= 0.0f;
		// vr_td_maxdmg = max(vr_td_maxdmg, vr_td_hp - m.health);
		G->vr_td_maxdmg = qbi::max_ (G->vr_td_maxdmg, G->vr_td_hp - E (m)->health);
		// vr_td_gibs = vr_td_gibs + gibbed;
		G->vr_td_gibs = G->vr_td_gibs + gibbed;
		// vr_td_killed = vr_td_killed + vr_td_dead;
		G->vr_td_killed = G->vr_td_killed + G->vr_td_dead;
		// vr_td_floated = vr_td_floated + floated;
		G->vr_td_floated = G->vr_td_floated + floated;
		// if(way == 0)
		if (way_77519 == 0.0f)
		{
			// vr_td_ptn = vr_td_ptn + 1;
			G->vr_td_ptn = G->vr_td_ptn + 1.0f;
			// vr_td_ptstuck = vr_td_ptstuck + vr_td_stuck;
			G->vr_td_ptstuck = G->vr_td_ptstuck + G->vr_td_stuck;
			// else
			// vr_td_otherstuck = vr_td_otherstuck + VR_AxeStick_IsStuck(w);
		}
		else
		{
			F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (Ent (w));
			G->vr_td_otherstuck = G->vr_td_otherstuck + F (OFS_RETURN);
			// vr_td_blunt = vr_td_blunt + ((m.health < vr_td_hp) && !VR_AxeStick_IsStuck(w));
			t0 = E (m)->health < G->vr_td_hp;
			if (QI (t0))
			{
				t1 = !qc::VR_AxeStick_IsStuck (Ent (w));
			}
			G->vr_td_blunt = G->vr_td_blunt + (t0 && t1);
			// vr_td_dead ? ", killed" : "", gibbed ? ", GIBBED" : ""));
		}
		if (G->vr_td_dead != 0.0f)
		{
			ternary_77521 = qstr::killed.id ();
		}
		else
		{
			ternary_77521 = qstr::empty.id ();
		}
		if (gibbed != 0.0f)
		{
			ternary_77522 = qstr::gibbed.id ();
		}
		else
		{
			ternary_77522 = qstr::empty.id ();
		}
		qc::VR_Test_Print (game::Str (QI (
		    bi::sprintf (qstr::s_s_health_g_g_0f, G->vr_test_tag, name, G->vr_td_hp, E (m)->health, dealt, ternary_77521, ternary_77522)
		        .bits ())));
		// vr_td_stuck ? "in the body" : (VR_AxeStick_IsStuck(w) ? "stuck" : "not stuck"), vr_td_d0, vr_td_drift,
		if (G->vr_td_stuck != 0.0f)
		{
			ternary_77523 = qstr::in_the_body.id ();
		}
		else
		{
			t0 = qc::VR_AxeStick_IsStuck (Ent (w)) != 0.0f;
			if (QI (t0))
			{
				ternary_77524 = qstr::stuck.id ();
			}
			else
			{
				ternary_77524 = qstr::not_stuck.id ();
			}
			ternary_77523 = ternary_77524;
			// floated ? sprintf(", FLOATING (%g frames stuck in a gibbed or gone body)", vr_td_floatcount) : ""));
		}
		if (floated != 0.0f)
		{
			t0 = bi::sprintf (qstr::floating_g_frames_stuck_in_a, G->vr_td_floatcount).bits ();
			ternary_77525 = QI (t0);
		}
		else
		{
			ternary_77525 = qstr::empty.id ();
		}
		qc::VR_Test_Print (game::Str (QI (
		    bi::sprintf (qstr::s_tip_off_its_torso_1f, ternary_77523, G->vr_td_d0, G->vr_td_drift, ternary_77525).bits ())));
		// vr_td_case = vr_td_case + 1;
		G->vr_td_case = G->vr_td_case + 1.0f;
		// VR_ET_To(10);
		qc::VR_ET_To (10.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_TD_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TD_Kind (F (OFS_PARM0));
}
void VR_TD_Dagger ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TD_Dagger (F (OFS_PARM0));
}
void VR_TD_Way ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TD_Way (F (OFS_PARM0));
}
void VR_TD_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_TD_Name (F (OFS_PARM0)).id ();
}
void VR_TD_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_TD_Start ();
	QCPP_DONEG ();
}
void VR_TD_Gibbed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TD_Gibbed (Ent (I (OFS_PARM0)));
}
void VR_TD_Off ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TD_Off (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_TD_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_TD_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
