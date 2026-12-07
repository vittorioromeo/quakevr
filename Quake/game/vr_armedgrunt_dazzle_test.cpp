// vr_armedgrunt_dazzle_test.cpp -- the game code of QuakeC's vr_armedgrunt_dazzle_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_dazzle_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_dazzledata.hpp"

#ifdef QVR_TESTS

namespace
{
namespace g
{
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
constexpr int VR_AGDZ_Dist = 21043;
constexpr int VR_AGDZ_Forearm = 21044;
constexpr int VR_AGDZ_CheckForearm = 21045;
constexpr int VR_AGDZ_Acc = 21046;
constexpr int VR_AGDZ_Hold = 21047;
constexpr int VR_AGDZ_LampOn = 21048;
constexpr int VR_AGDZ_Ready = 21049;
constexpr int VR_AGDZ_HandUp = 21050;
constexpr int VR_AGDZ_Step = 21051;
constexpr int VR_AGDZ_KindWid = 21052;
constexpr int VR_AGDZ_Frame = 21053;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm behind_a_solid_box {73172}; // "behind a solid box"
constexpr game::StrImm dazzle_dual_timed_out_weapons_g {73178}; // "dazzle: dual: timed out (weapons %g %g)"
constexpr game::StrImm dazzle_dual_vr_agrunt_dazzle_dual {73179}; // "dazzle: dual, vr_agrunt_dazzle_dual 0: no shield (dazzle ..."
constexpr game::StrImm dazzle_dual_vr_agrunt_dazzle_dual_2 {73180}; // "dazzle: dual, vr_agrunt_dazzle_dual 1: its left hand %.2f..."
constexpr game::StrImm dazzle_its_aim_as_before_accuracy {73168}; // "dazzle: its aim as before (accuracy %g, was %g)"
constexpr game::StrImm dazzle_its_aim_error_and_spread {73165}; // "dazzle: its aim error and spread x%.2f (at least x%.2f)"
constexpr game::StrImm dazzle_its_hand_before_its_eyes {73164}; // "dazzle: its hand before its eyes (%.1f from them)"
constexpr game::StrImm dazzle_kind_g_timed_out_weapon {73175}; // "dazzle: kind %g: timed out (weapon drawn %g)"
constexpr game::StrImm dazzle_lamp_off_fading_2f_0 {73167}; // "dazzle: lamp off: fading (%.2f 0.4 s on), then gone (dazz..."
constexpr game::StrImm dazzle_lit_on_its_face_dazzle {73163}; // "dazzle: lit on its face: dazzle %.2f (lamp %.2f), hand %.2f"
constexpr game::StrImm dazzle_s_its_forearm_before_its {73158}; // "dazzle: %s: its forearm before its eyes: %.1f off their l..."
constexpr game::StrImm dazzle_s_lit_dazzle_2f_hand {73176}; // "dazzle: %s lit: dazzle %.2f, hand %.2f, %.1f from its eyes"
constexpr game::StrImm dazzle_s_nothing_dazzle_g_lamp {73174}; // "dazzle: %s: nothing (dazzle %g, lamp %g, hand %g)"
constexpr game::StrImm dazzle_timed_out_the_lamp_stayed {73166}; // "dazzle: timed out (the lamp stayed on)"
constexpr game::StrImm dazzle_timed_out_the_lamp_stayed_2 {73169}; // "dazzle: timed out (the lamp stayed off)"
constexpr game::StrImm dazzle_timed_out_weapon_drawn_g {73161}; // "dazzle: timed out (weapon drawn %g, lamp %g, dazzle %g)"
constexpr game::StrImm dazzle_undazzled_off_the_beam_two {73162}; // "dazzle: undazzled off the beam (two-handed gun %g, accura..."
constexpr game::StrImm dual_wielder {73181}; // "dual wielder"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm its_back_to_the_lens {73173}; // "its back to the lens"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n25_degrees_off_the_beam {73171}; // "25 degrees off the beam"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm tune_vr_agrunt_dazzle_dual_0 {73159}; // "tune vr_agrunt_dazzle_dual 0\n"
constexpr game::StrImm tune_vr_agrunt_dazzle_dual_1 {73177}; // "tune vr_agrunt_dazzle_dual 1\n"
constexpr game::StrImm tune_vr_agrunt_dazzle_dual_g {73182}; // "tune vr_agrunt_dazzle_dual %g\n"
constexpr game::StrImm vr_agdz_box {73170}; // "vr_agdz_box"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
constexpr game::StrImm vr_flashlight_1_wait20_vr_flashlight {73160}; // "vr_flashlight 1;wait20;vr_flashlight_clip_head right;wait..."
constexpr game::StrImm vr_flashlight_toggle_nl {56039}; // "vr_flashlight_toggle\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;

// dazzleup (his words 2026-12-01, item 18: the dazzle pose raised the arm far over the head crouching, recovering; archive/ROUND26.md
// "dazzleup"): each kind lit and shielding (step 7) is shown in its pose classes, step 11, one a phase: a crouch (its
// frame whose head is lowest between 0.4 and 0.8 of standing), its run, lying (its lowest head, under 0.4), knocked down
// getting up (vr_knockdown 2), its stand again. Each: its shield's share as the gate says (VR_AG_DazzleUpright), its drawn
// shielding hand never far over its drawn head; and the shield eased in and out, never a jump. The test's own state
// (never saved).
enum DzUpPhase
{
	dzCrouch,
	dzRun,
	dzLying,
	dzKnocked,
	dzStand,
	dzPhases
};
struct DzUp
{
	int phase = 0;
	float back = 7.0f; // the step it goes back to after them (2: the grunt's, 7: the other kinds')
	bool done = false; // this kind's classes all shown: that step moves on
	float lastW = -1.0f; // the shield's share last frame
	float maxStep = 0.0f; // its largest change in one frame
	float frames[dzPhases] = {};
};
DzUp dzUp;

const char* dzUpName (int phase)
{
	return phase == dzCrouch    ? "crouching"
	       : phase == dzRun     ? "running"
	       : phase == dzLying   ? "lying"
	       : phase == dzKnocked ? "getting up (knocked down)"
	                            : "standing";
}

// The frame `phase` shows (-1: its model has none such: the class skipped).
float dzUpFrame (Ent g, int phase)
{
	QCPP_VM ();
	qc::VR_AM_Row (E (g)->vr_ag_kind);
	if (phase == dzRun)
	{
		return G->vr_am_f_run;
	}
	if (phase == dzKnocked || phase == dzStand)
	{
		return G->vr_am_f_stand;
	}
	const int n = qvr::dazzledata::frameCount ((int)E (g)->modelindex);
	float best = -1.0f, bestShare = 2.0f;
	for (int f = 0; f < n; f++)
	{
		const float s = qc::VR_AG_DazzleHeadShare (g, (float)f);
		const bool in = phase == dzCrouch ? (s >= 0.4f && s <= 0.8f) : s < 0.4f;
		if (in && s < bestShare)
		{
			best = (float)f;
			bestShare = s;
		}
	}
	return best;
}

// Shows the first class from `from` its model has (its frame; knocked down getting up for that class); past the last:
// back to its stand, this kind done (step 7 again).
void dzUpShow (Ent g, int from)
{
	QCPP_VM ();
	int ph = from;
	while (ph < dzPhases && dzUp.frames[ph] < 0.0f)
	{
		bi::dprint (bi::sprintf (Str::engine ("dazzle: %s: no %s frame in its model (skipped)\n"),
		                         G->vr_am_spawnname,
		                         Str::engine (dzUpName (ph))));
		ph++;
	}
	g.set (&qfields::vr_knockdown, ph == dzKnocked ? 2.0f : 0.0f);
	dzUp.phase = ph;
	if (ph >= dzPhases)
	{
		dzUp.done = true;
		qc::VR_AGDZ_Step (dzUp.back);
		return;
	}
	g.set (&qfields::frame, dzUp.frames[ph]);
	qc::VR_AGDZ_Step (11.0f);
}

void dzUpStart (Ent g, float back)
{
	dzUp = DzUp {};
	dzUp.back = back;
	for (int ph = 0; ph < dzPhases; ph++)
	{
		dzUp.frames[ph] = dzUpFrame (g, ph);
	}
	dzUpShow (g, 0);
}

// Step 11, each frame: held lit; 0.6 s a class (its share eased in 0.25 s, its drawn arm settled), then its checks.
void dzUpStep (Ent g, float t)
{
	QCPP_VM ();
	qc::VR_AGDZ_Hold (g, 0.0f, qc::VR_AGDZ_Dist (), 0.0f);
	g.set (&qfields::frame, dzUp.frames[dzUp.phase]); // (held there: nothing it runs moves it on)
	const float w = E (g)->vr_ag_shieldw;
	if (dzUp.lastW >= 0.0f)
	{
		dzUp.maxStep = qbi::max_ (dzUp.maxStep, qbi::fabs (w - dzUp.lastW));
	}
	dzUp.lastW = w;
	if (t < 0.6f)
	{
		return;
	}
	const int ph = dzUp.phase;
	qc::VR_AM_Row (E (g)->vr_ag_kind);
	const float s = G->vr_am_arm / 15.1999998f;
	const float head = qc::VR_AG_DazzleHeadShare (g, E (g)->frame);
	const float want = qc::VR_AG_DazzleShare (g) * qc::VR_AG_DazzleUpright (g);
	const glm::vec3 hand = bi::weapondrawnpose (g, 1.0f, 59.0f);
	const glm::vec3 drawnHead = bi::weapondrawnpose (g, 0.0f, 61.0f);
	const bool drawn = qvne (hand, glm::vec3 (0.0f)) && qvne (drawnHead, glm::vec3 (0.0f));
	const float over = hand.z - drawnHead.z;
	const float most = 8.0f * s;
	const bool upright = ph == dzRun || ph == dzStand;
	const bool shareOk = qbi::fabs (w - want) < 0.05f && (upright ? w > 0.95f : w < 0.5f);
	qc::VR_AGT_Check (bi::sprintf (Str::engine ("dazzle: %s %s (frame %g, head %.2f of standing): shield %.2f (want %.2f), its hand %.1f over its head (at most %.1f)"),
	                               G->vr_am_spawnname,
	                               Str::engine (dzUpName (ph)),
	                               E (g)->frame,
	                               head,
	                               w,
	                               want,
	                               over,
	                               most),
	                  float (shareOk && drawn && over <= most));
	if (ph == dzStand)
	{
		qc::VR_AGT_Check (bi::sprintf (Str::engine ("dazzle: %s: its shield eased in and out (at most %.3f a frame)"),
		                               G->vr_am_spawnname,
		                               dzUp.maxStep),
		                  float (dzUp.maxStep <= 0.07f));
	}
	dzUpShow (g, ph + 1);
}
} // namespace

namespace qc
{

// vr_armedgrunt_dazzle_test.qc:32
float VR_AGDZ_Dist ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_Dist);
	float ternary;
	bool t0;
	// float() VR_AGDZ_Dist = { return cvar_hget(cvarh_scratch1) == 232 ? 64 : 120; };
	t0 = qbi::cvar_hget (G->cvarh_scratch1) == 232.0f;
	if (t0)
	{
		ternary = 64.0f;
		return ternary;
	}
	ternary = 120.0f;
	return ternary;
}

// vr_armedgrunt_dazzle_test.qc:37
float VR_AGDZ_Forearm (Ent g_, float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_Forearm);
	float best, i, a, along, t0;
	glm::vec3 el, hd, eye, d, q, f;
	// vector el = weapondrawnpose(g, side, 58);
	el = bi::weapondrawnpose (g_, side, 58.0f);
	// vector hd = weapondrawnpose(g, side, 59);
	hd = bi::weapondrawnpose (g_, side, 59.0f);
	// vr_agdz_fa_off = -1;
	G->vr_agdz_fa_off = -1.0f;
	// vr_agdz_fa_ang = 90;
	G->vr_agdz_fa_ang = 90.0f;
	// vr_agdz_fa_tilt = 90;
	G->vr_agdz_fa_tilt = 90.0f;
	// if(el == '0 0 0' || hd == el)
	if (qveq (el, glm::vec3 (0.0f, 0.0f, 0.0f)) || qveq (hd, el))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector eye = VR_AG_DazzleEye(g);
	eye = qc::VR_AG_DazzleEye (g_);
	// vector d = normalize(flashlightbeam(vr_agt_player, 0) - eye);
	d = qbi::normalize (bi::flashlightbeam (G->vr_agt_player, 0.0f) - eye);
	// float best = 999;
	best = 999.0f;
	// for(i = 0; i <= 10; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= 10.0f))
			break;
		// vector q = el + (hd - el) * (i / 10);
		q = el + ((hd - el) * (i / 10.0f));
		// float a = (q - eye) * d;
		a = qdot (q - eye, d);
		// if(a > 1)
		if (a > 1.0f)
		{
			// best = min(best, vlen(q - eye - d * a));
			best = qbi::min_ (best, qbi::vlen ((q - eye) - (d * a)));
		}
		// }
		i = i + 1.0f;
	}
	// vector f = normalize(hd - el);
	f = qbi::normalize (hd - el);
	// float along = fabs(f * d);
	along = qbi::fabs (qdot (f, d));
	// vr_agdz_fa_off = best;
	G->vr_agdz_fa_off = best;
	// vr_agdz_fa_ang = atan2(along, sqrt(max(0, 1 - along * along))) * (180 / 3.14159265);
	F (OFS_RETURN) = qbi::sqrt (qbi::max_ (0.0f, 1.0f - (along * along)));
	G->vr_agdz_fa_ang = bi::atan2 (along, F (OFS_RETURN)) * 57.2957764f;
	// vr_agdz_fa_tilt = atan2(fabs(f_z), sqrt(max(0, 1 - f_z * f_z))) * (180 / 3.14159265);
	F (OFS_RETURN) = qbi::fabs (f.z);
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = 1.0f - (f.z * f.z);
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (722584, 2, 58); // max
	F (OFS_RETURN) = qbi::sqrt (F (OFS_RETURN));
	G->vr_agdz_fa_tilt = bi::atan2 (t0, F (OFS_RETURN)) * 57.2957764f;
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_dazzle_test.qc:71
void VR_AGDZ_CheckForearm (Ent g_, Str who, float most)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_CheckForearm);
	float drawn, t0, t1;
	// float drawn = VR_AGDZ_Forearm(g, 1);
	drawn = qc::VR_AGDZ_Forearm (g_, 1.0f);
	// who, vr_agdz_fa_off, vr_agdz_fa_ang, vr_agdz_fa_tilt),
	// drawn && vr_agdz_fa_off >= 0 && vr_agdz_fa_off < most && vr_agdz_fa_ang < 50 && vr_agdz_fa_tilt < 50);
	t0 = bi::sprintf (qstr::dazzle_s_its_forearm_before_its, who, G->vr_agdz_fa_off, G->vr_agdz_fa_ang, G->vr_agdz_fa_tilt)
	         .bits ();
	t1 = (drawn && (G->vr_agdz_fa_off >= 0.0f)) && (G->vr_agdz_fa_off < most);
	t1 = t1 && (G->vr_agdz_fa_ang < 50.0f);
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && (G->vr_agdz_fa_tilt < 50.0f)));
	// };
}

// vr_armedgrunt_dazzle_test.qc:80
float VR_AGDZ_Acc (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_Acc);
	float a;
	// entity oldself = self;
	// self = g;
	const SelfScope selfScope (g_);
	// float a = VR_AGAI_Accuracy();
	a = qc::VR_AGAI_Accuracy (game::self ());
	// self = oldself;
	// return a;
	return a;
}

// vr_armedgrunt_dazzle_test.qc:91
void VR_AGDZ_Hold (Ent g_, float ang, float dist, float away)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_Hold);
	float ternary, t2, t3;
	glm::vec3 lens, dir, a, eye, v0;
	// vector lens = flashlightbeam(vr_agt_player, 0);
	lens = bi::flashlightbeam (G->vr_agt_player, 0.0f);
	// vector dir = flashlightbeam(vr_agt_player, 1);
	dir = bi::flashlightbeam (G->vr_agt_player, 1.0f);
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// vector a = vectoangles(dir);
	a = bi::vectoangles (dir);
	// a_x = -a_x;
	a.x = 0.0f - a.x;
	// a_y = a_y + ang;
	a.y = a.y + ang;
	// makevectors(a);
	bi::makevectors (a);
	// vector eye = lens + v_forward * dist;
	eye = lens + (G->v_forward * dist);
	// setorigin(g, eye - VR_AG_DazzleEye(g) + g.origin);
	v0 = eye - qc::VR_AG_DazzleEye (g_);
	bi::setorigin (g_, v0 + E (g_)->origin);
	// g.angles_y = vectoyaw(lens - eye) + (away ? 180 : 0);
	t3 = bi::vectoyaw (lens - eye);
	if (away != 0.0f)
	{
		ternary = 180.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	t2 = t3 + ternary;
	QSETF (g_, fld::angles_y, 722659, t2);
	// g.velocity = '0 0 0';
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.enemy = world;
	g_.set (&qfields::enemy, G->world);
	// g.nextthink = time + 0.5;
	g_.set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// vr_armedgrunt_dazzle_test.qc:111
float VR_AGDZ_LampOn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_LampOn);
	glm::vec3 b;
	// float() VR_AGDZ_LampOn = { vector b = flashlightbeam(vr_agt_player, 2); return b_x >= 1; };
	b = bi::flashlightbeam (G->vr_agt_player, 2.0f);
	return b.x >= 1.0f;
}

// vr_armedgrunt_dazzle_test.qc:115
float VR_AGDZ_Ready (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_Ready);
	float t0, t1;
	// return g.takedamage && g.vr_ag_prop && g.vr_ag_prop.vr_ag_was_n >= 1 && weapondrawnpose(g.vr_ag_prop, 0, 31) != '0 0 0' &&
	t0 = E (g_)->takedamage;
	t1 = E (g_)->vr_ag_prop.bits ();
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f;
	}
	t0 = (t0 && t1) && qvne (bi::weapondrawnpose (E (g_)->vr_ag_prop, 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	if (QI (t0))
	{
		// VR_AGDZ_LampOn();
		F (OFS_RETURN) = qc::VR_AGDZ_LampOn ();
	}
	return t0 && F (OFS_RETURN);
}

// vr_armedgrunt_dazzle_test.qc:122
float VR_AGDZ_HandUp (Ent g_, float most)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_HandUp);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 eye, toLens;
	// vector eye = VR_AG_DazzleEye(g);
	eye = qc::VR_AG_DazzleEye (g_);
	// vector toLens = normalize(flashlightbeam(vr_agt_player, 0) - eye);
	toLens = qbi::normalize (bi::flashlightbeam (G->vr_agt_player, 0.0f) - eye);
	// return vlen(g.vr_ag_shield_at - eye) < most && (g.vr_ag_shield_at - eye) * toLens > 1;
	t0 = qbi::vlen (E (g_)->vr_ag_shield_at - eye) < most;
	if (QI (t0))
	{
		t1 = qdot (E (g_)->vr_ag_shield_at - eye, toLens) > 1.0f;
	}
	return t0 && t1;
}

// vr_armedgrunt_dazzle_test.qc:128
void VR_AGDZ_Step (float step)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_Step);
	// void(float step) VR_AGDZ_Step = { vr_agt_step = step; vr_agdz_t0 = time; vr_agdz_until = time + 6; };
	G->vr_agt_step = step;
	G->vr_agdz_t0 = G->time;
	G->vr_agdz_until = G->time + 6.0f;
}

// vr_armedgrunt_dazzle_test.qc:132
float VR_AGDZ_KindWid (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_KindWid);
	// if(k == VR_AM_ENFORCER) { return WID_NAILGUN; }
	if (k == G->TRUE_)
	{
		return 6.0f;
	}
	// if(k == VR_AM_DCROSSBOW) { return WID_ADCROSSBOW; }
	if (k == G->AID_LAVA_NAILS_)
	{
		return 28.0f;
	}
	// if(k == VR_AM_GRUNT) { return WID_SHOTGUN; }
	if (k == G->cVR_OffHand)
	{
		return 4.0f;
	}
	// return WID_SWORD;
	return 13.0f;
}

// vr_armedgrunt_dazzle_test.qc:140
void VR_AGDZ_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDZ_Frame);
	float t3 = F (87718); // (read before written on a path: the VM's slot)
	float t, acc, spread, want, ternary, off, ternary_77507, last, ternary_77512, t0;
	int t1 = I (77520); // (read before written on a path: the VM's slot)
	int p, g_, what, ternary_77509, ternary_77510;
	glm::vec3 up, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float t = time - vr_agdz_t0;
	t = G->time - G->vr_agdz_t0;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agdz_keepkind = cvar_hget(cvarh_vr_agrunt_test_kind);
		G->vr_agdz_keepkind = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
		// vr_agdz_keepdual = cvar_hget(cvarh_vr_agrunt_dazzle_dual);
		G->vr_agdz_keepdual = qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_dual);
		// vr_agdz_shot = 0;
		G->vr_agdz_shot = 0.0f;
		// cvar_set("vr_agrunt_test_kind", "0");
		bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
		// localcmd("tune vr_agrunt_dazzle_dual 0\n"); // (a tunable: set by `tune`)
		bi::localcmd (qstr::tune_vr_agrunt_dazzle_dual_0);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 120);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 120.0f);
		// if(!VR_AGDZ_LampOn())
		t0 = qc::VR_AGDZ_LampOn ();
		if (!QI (t0))
		{
			// localcmd("vr_flashlight 1;wait20;vr_flashlight_clip_head right;wait10;vr_flashlight_toggle\n");
			bi::localcmd (qstr::vr_flashlight_1_wait20_vr_flashlight);
		}
		// VR_AGDZ_Step(1);
		qc::VR_AGDZ_Step (1.0f);
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(g.takedamage)
		if (E (g_)->takedamage != 0.0f)
		{
			// VR_AGDZ_Hold(g, 60, 120, FALSE);
			qc::VR_AGDZ_Hold (Ent (g_), 60.0f, 120.0f, G->cVR_OffHand);
		}
		// if(!VR_AGDZ_Ready(g) || g.vr_ag_dazzle > 0 || g.vr_ag_shieldw > 0)
		t0 = !qc::VR_AGDZ_Ready (Ent (g_));
		if (!QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_dazzle > 0.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_shieldw > 0.0f);
		}
		if (t0 || QF (t1))
		{
			// if(time > vr_agdz_until)
			if (G->time > G->vr_agdz_until)
			{
				// VR_AGT_Check(sprintf("dazzle: timed out (weapon drawn %g, lamp %g, dazzle %g)", g.vr_ag_prop != world,
				t0 = E (g_)->vr_ag_prop != G->world;
				// VR_AGDZ_LampOn(), g.vr_ag_dazzle), FALSE);
				F (OFS_RETURN) = qc::VR_AGDZ_LampOn ();
				F (OFS_PARM0) = bi::sprintf (qstr::dazzle_timed_out_weapon_drawn_g, t0, F (OFS_RETURN), E (g_)->vr_ag_dazzle)
				                    .bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL (722797, 2, qct::VR_AGT_Check);
				// VR_AGDZ_Step(9);
				qc::VR_AGDZ_Step (9.0f);
			}
			// return;
			return;
		}
		// vr_agdz_base = VR_AGDZ_Acc(g);
		G->vr_agdz_base = qc::VR_AGDZ_Acc (Ent (g_));
		// VR_AG_GunTwoHands(g, g.vr_ag_prop), vr_agdz_base), vr_agdz_base > 0);
		F (OFS_RETURN) = qc::VR_AG_GunTwoHands (Ent (g_), E (g_)->vr_ag_prop);
		bi::sprintf (qstr::dazzle_undazzled_off_the_beam_two, F (OFS_RETURN), G->vr_agdz_base);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agdz_base > 0.0f));
		// VR_AGDZ_Step(2);
		qc::VR_AGDZ_Step (2.0f);
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// VR_AGDZ_Hold(g, 0, VR_AGDZ_Dist(), FALSE);
		F (OFS_RETURN) = qc::VR_AGDZ_Dist ();
		qc::VR_AGDZ_Hold (Ent (g_), 0.0f, F (OFS_RETURN), G->cVR_OffHand);
		// if(t < 1.2)
		if (t < 1.20000005f)
		{
			// return;
			return;
		}
		// float acc = VR_AGDZ_Acc(g);
		acc = qc::VR_AGDZ_Acc (Ent (g_));
		// float spread = cvar_hget(cvarh_vr_agrunt_dazzle_spread);
		spread = qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_spread);
		// float want = 1 + spread * 0.95 + (VR_AG_GunTwoHands(g, g.vr_ag_prop) ? 0.9 : 0);
		t0 = 1.0f + (spread * 0.949999988f);
		t1 = QI (qc::VR_AG_GunTwoHands (Ent (g_), E (g_)->vr_ag_prop) != 0.0f);
		if (t1)
		{
			ternary = 0.899999976f;
		}
		else
		{
			ternary = 0.0f;
		}
		want = t0 + ternary;
		// g.vr_ag_shieldw), g.vr_ag_dazzle > 0.95 && g.vr_ag_shieldw > 0.95);
		bi::sprintf (qstr::dazzle_lit_on_its_face_dazzle, E (g_)->vr_ag_dazzle, E (g_)->vr_ag_dazzle_lit, E (g_)->vr_ag_shieldw);
		t0 = E (g_)->vr_ag_dazzle > 0.949999988f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t3 = E (g_)->vr_ag_shieldw > 0.949999988f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t3));
		// VR_AGT_Check(sprintf("dazzle: its hand before its eyes (%.1f from them)", vlen(g.vr_ag_shield_at - VR_AG_DazzleEye(g))),
		v0 = E (g_)->vr_ag_shield_at;
		F (OFS_RETURN) = qbi::vlen (v0 - qc::VR_AG_DazzleEye (Ent (g_)));
		bi::sprintf (qstr::dazzle_its_hand_before_its_eyes, F (OFS_RETURN));
		// VR_AGDZ_HandUp(g, 10));
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AGDZ_HandUp (Ent (g_), 10.0f);
		qc::VR_AGT_Check (Str (QI (t0)), F (OFS_RETURN));
		// VR_AGT_Check(sprintf("dazzle: its aim error and spread x%.2f (at least x%.2f)", vr_agdz_base / acc, want),
		bi::sprintf (qstr::dazzle_its_aim_error_and_spread, G->vr_agdz_base / acc, want);
		// vr_agdz_base / acc >= want);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_agdz_base / acc) >= want));
		// VR_AGDZ_CheckForearm(g, "grunt", 4);
		qc::VR_AGDZ_CheckForearm (Ent (g_), qstr::grunt, 4.0f);
		// (dazzleup: then the grunt's pose classes, step 11, and these checks once more)
		if (!dzUp.done)
		{
			dzUpStart (Ent (g_), 2.0f);
			return;
		}
		dzUp.done = false;
		// if(cvar_hget(cvarh_scratch1) == 232)
		t0 = qbi::cvar_hget (G->cvarh_scratch1) == 232.0f;
		if (QI (t0))
		{
			// vr_agdz_kind = VR_AM_GRUNT;
			G->vr_agdz_kind = G->cVR_OffHand;
			// VR_AGDZ_Step(7);
			qc::VR_AGDZ_Step (7.0f);
			// return;
			return;
		}
		// localcmd("vr_flashlight_toggle\n");
		bi::localcmd (qstr::vr_flashlight_toggle_nl);
		// VR_AGDZ_Step(3);
		qc::VR_AGDZ_Step (3.0f);
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// VR_AGDZ_Hold(g, 0, 120, FALSE);
		qc::VR_AGDZ_Hold (Ent (g_), 0.0f, 120.0f, G->cVR_OffHand);
		// if(VR_AGDZ_LampOn())
		t0 = qc::VR_AGDZ_LampOn () != 0.0f;
		if (QI (t0))
		{
			// vr_agdz_t0 = time;
			G->vr_agdz_t0 = G->time;
			// if(time > vr_agdz_until)
			if (G->time > G->vr_agdz_until)
			{
				// VR_AGT_Check("dazzle: timed out (the lamp stayed on)", FALSE);
				qc::VR_AGT_Check (qstr::dazzle_timed_out_the_lamp_stayed, G->cVR_OffHand);
				// VR_AGDZ_Step(9);
				qc::VR_AGDZ_Step (9.0f);
			}
			// return;
			return;
		}
		// if(t >= 0.4 && !vr_agdz_mid)
		if ((t >= 0.400000006f) && (!G->vr_agdz_mid))
		{
			// vr_agdz_mid = g.vr_ag_dazzle + 0.001;
			G->vr_agdz_mid = E (g_)->vr_ag_dazzle + 0.00100000005f;
		}
		// if(t < cvar_hget(cvarh_vr_agrunt_dazzle_fade) + 0.5)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_dazzle_fade) + 0.5f;
		if (t < t0)
		{
			// return;
			return;
		}
		// VR_AGT_Check(sprintf("dazzle: lamp off: fading (%.2f 0.4 s on), then gone (dazzle %g, hand %g)", vr_agdz_mid - 0.001,
		// g.vr_ag_dazzle, g.vr_ag_shieldw), vr_agdz_mid > 0.3 && vr_agdz_mid < 0.9 && g.vr_ag_dazzle == 0 && g.vr_ag_shieldw == 0);
		bi::sprintf (qstr::dazzle_lamp_off_fading_2f_0,
		             G->vr_agdz_mid - 0.00100000005f,
		             E (g_)->vr_ag_dazzle,
		             E (g_)->vr_ag_shieldw);
		t1 = QI (F (OFS_RETURN));
		t3 = G->vr_agdz_mid < 0.899999976f;
		t0 = (G->vr_agdz_mid > 0.300000012f) && t3;
		if (QI (t0))
		{
			t3 = E (g_)->vr_ag_dazzle == 0.0f;
		}
		t0 = t0 && t3;
		if (QI (t0))
		{
			t3 = E (g_)->vr_ag_shieldw == 0.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t3));
		// VR_AGT_Check(sprintf("dazzle: its aim as before (accuracy %g, was %g)", VR_AGDZ_Acc(g), vr_agdz_base),
		F (OFS_RETURN) = qc::VR_AGDZ_Acc (Ent (g_));
		bi::sprintf (qstr::dazzle_its_aim_as_before_accuracy, F (OFS_RETURN), G->vr_agdz_base);
		// VR_AGDZ_Acc(g) == vr_agdz_base);
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AGDZ_Acc (Ent (g_));
		qc::VR_AGT_Check (Str (QI (t0)), float (F (OFS_RETURN) == G->vr_agdz_base));
		// localcmd("vr_flashlight_toggle\n");
		bi::localcmd (qstr::vr_flashlight_toggle_nl);
		// VR_AGDZ_Step(4);
		qc::VR_AGDZ_Step (4.0f);
		// return;
		return;
	}
	// if(vr_agt_step == 4 || vr_agt_step == 5 || vr_agt_step == 6)
	t0 = (G->vr_agt_step == 4.0f) || (G->vr_agt_step == 5.0f);
	if (t0 || (G->vr_agt_step == 6.0f))
	{
		// float off = vr_agt_step == 4 ? 25 : 0;
		if (G->vr_agt_step == 4.0f)
		{
			ternary_77507 = 25.0f;
		}
		else
		{
			ternary_77507 = 0.0f;
		}
		off = ternary_77507;
		// VR_AGDZ_Hold(g, off, 120, vr_agt_step == 6);
		qc::VR_AGDZ_Hold (Ent (g_), off, 120.0f, float (G->vr_agt_step == 6.0f));
		// if(!VR_AGDZ_LampOn())
		t0 = qc::VR_AGDZ_LampOn ();
		if (!QI (t0))
		{
			// vr_agdz_t0 = time;
			G->vr_agdz_t0 = G->time;
			// if(time > vr_agdz_until)
			if (G->time > G->vr_agdz_until)
			{
				// VR_AGT_Check("dazzle: timed out (the lamp stayed off)", FALSE);
				qc::VR_AGT_Check (qstr::dazzle_timed_out_the_lamp_stayed_2, G->cVR_OffHand);
				// VR_AGDZ_Step(9);
				qc::VR_AGDZ_Step (9.0f);
			}
			// return;
			return;
		}
		// if(vr_agt_step == 5 && !vr_agdz_box)
		if ((G->vr_agt_step == 5.0f) && QCPP_ENOT (G->vr_agdz_box))
		{
			// vr_agdz_box = spawn();
			G->vr_agdz_box = Ent (bi::spawn ().ofs ());
			// vr_agdz_box.classname = "vr_agdz_box";
			G->vr_agdz_box.set (&qfields::classname, qstr::vr_agdz_box);
			// vr_agdz_box.solid = SOLID_BBOX;
			G->vr_agdz_box.set (&qfields::solid, G->VR_ATT_DAGGER_);
			// vr_agdz_box.movetype = MOVETYPE_NONE;
			G->vr_agdz_box.set (&qfields::movetype, 0.0f);
			// setorigin(vr_agdz_box, flashlightbeam(p, 0) + flashlightbeam(p, 1) * 60);
			v0 = bi::flashlightbeam (Ent (p), 0.0f);
			v1 = bi::flashlightbeam (Ent (p), 1.0f) * 60.0f;
			bi::setorigin (G->vr_agdz_box, v0 + v1);
			// setsize(vr_agdz_box, '-12 -12 -12', '12 12 12');
			bi::setsize (G->vr_agdz_box, glm::vec3 (-12.0f, -12.0f, -12.0f), glm::vec3 (12.0f, 12.0f, 12.0f));
		}
		// if(t < 1)
		if (t < 1.0f)
		{
			// return;
			return;
		}
		// string what = vr_agt_step == 4 ? "25 degrees off the beam" : vr_agt_step == 5 ? "behind a solid box" : "its back to the lens";
		if (G->vr_agt_step == 4.0f)
		{
			ternary_77509 = qstr::n25_degrees_off_the_beam.id ();
		}
		else
		{
			if (G->vr_agt_step == 5.0f)
			{
				ternary_77510 = qstr::behind_a_solid_box.id ();
			}
			else
			{
				ternary_77510 = qstr::its_back_to_the_lens.id ();
			}
			ternary_77509 = ternary_77510;
		}
		what = ternary_77509;
		// g.vr_ag_shieldw), g.vr_ag_dazzle == 0 && g.vr_ag_dazzle_lit == 0 && g.vr_ag_shieldw == 0);
		bi::sprintf (qstr::dazzle_s_nothing_dazzle_g_lamp, what, E (g_)->vr_ag_dazzle, E (g_)->vr_ag_dazzle_lit, E (g_)->vr_ag_shieldw);
		t0 = E (g_)->vr_ag_dazzle == 0.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t3 = E (g_)->vr_ag_dazzle_lit == 0.0f;
		}
		t0 = t0 && t3;
		if (QI (t0))
		{
			t3 = E (g_)->vr_ag_shieldw == 0.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t3));
		// if(vr_agdz_box)
		if (G->vr_agdz_box)
		{
			// remove(vr_agdz_box);
			bi::remove (G->vr_agdz_box);
			// vr_agdz_box = world;
			G->vr_agdz_box = G->world;
		}
		// VR_AGDZ_Step(vr_agt_step + 1);
		qc::VR_AGDZ_Step (G->vr_agt_step + 1.0f);
		// if(vr_agt_step == 7)
		if (G->vr_agt_step == 7.0f)
		{
			// vr_agdz_kind = VR_AM_ENFORCER;
			G->vr_agdz_kind = G->TRUE_;
			// VR_AGT_Remove(g);
			qc::VR_AGT_Remove (Ent (g_));
			// cvar_set("vr_agrunt_test_kind", ftos(vr_agdz_kind));
			bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agdz_kind).bits ())));
			// vr_agt_grunt = VR_AGT_Spawn(VR_AGDZ_KindWid(vr_agdz_kind), 120);
			G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGDZ_KindWid (G->vr_agdz_kind), 120.0f);
		}
		// return;
		return;
	}
	// (dazzleup: each kind lit, in its pose classes)
	if (G->vr_agt_step == 11.0f)
	{
		dzUpStep (Ent (g_), t);
		return;
	}
	// if(vr_agt_step == 7)
	if (G->vr_agt_step == 7.0f)
	{
		// if(!VR_AGDZ_Ready(g))
		t0 = qc::VR_AGDZ_Ready (Ent (g_));
		if (!QI (t0))
		{
			// vr_agdz_t0 = time;
			G->vr_agdz_t0 = G->time;
			// if(time > vr_agdz_until)
			if (G->time > G->vr_agdz_until)
			{
				// VR_AGT_Check(sprintf("dazzle: kind %g: timed out (weapon drawn %g)", vr_agdz_kind, g.vr_ag_prop != world), FALSE);
				F (OFS_PARM0) = bi::sprintf (qstr::dazzle_kind_g_timed_out_weapon,
				                             G->vr_agdz_kind,
				                             float (E (g_)->vr_ag_prop != G->world))
				                    .bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL (723105, 2, qct::VR_AGT_Check);
				// VR_AGDZ_Step(9);
				qc::VR_AGDZ_Step (9.0f);
			}
			// return;
			return;
		}
		// VR_AGDZ_Hold(g, 0, VR_AGDZ_Dist(), FALSE);
		F (OFS_RETURN) = qc::VR_AGDZ_Dist ();
		qc::VR_AGDZ_Hold (Ent (g_), 0.0f, F (OFS_RETURN), G->cVR_OffHand);
		// if(t < 1.2)
		if (t < 1.20000005f)
		{
			// return;
			return;
		}
		// if(!vr_agdz_shot)
		if (!QI (G->vr_agdz_shot))
		{
			// VR_AM_Row(vr_agdz_kind);
			qc::VR_AM_Row (G->vr_agdz_kind);
			// g.vr_ag_shieldw, vlen(g.vr_ag_shield_at - VR_AG_DazzleEye(g))), g.vr_ag_shieldw > 0.95 && VR_AGDZ_HandUp(g, 16)); // (16: the enforcer's shipped Dazzle Shield key 14.6, testfix2)
			v0 = E (g_)->vr_ag_shield_at;
			F (OFS_RETURN) = qbi::vlen (v0 - qc::VR_AG_DazzleEye (Ent (g_)));
			bi::sprintf (qstr::dazzle_s_lit_dazzle_2f_hand,
			             G->vr_am_spawnname,
			             E (g_)->vr_ag_dazzle,
			             E (g_)->vr_ag_shieldw,
			             F (OFS_RETURN));
			t0 = E (g_)->vr_ag_shieldw > 0.949999988f;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_AGDZ_HandUp (Ent (g_), 16.0f);
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && F (OFS_RETURN)));
			// if(vr_agdz_kind != VR_AM_GRUNT)
			if (G->vr_agdz_kind != G->cVR_OffHand)
			{
				// VR_AGDZ_CheckForearm(g, vr_am_spawnname, 4);
				qc::VR_AGDZ_CheckForearm (Ent (g_), G->vr_am_spawnname, 4.0f);
			}
			// if(cvar_hget(cvarh_scratch1) == 232)
			t0 = qbi::cvar_hget (G->cvarh_scratch1) == 232.0f;
			if (!QI (t0))
				goto s723162;
			// localcmd("screenshot\n");
			bi::localcmd (qstr::screenshot_nl);
			// vr_agdz_shot = time;
			G->vr_agdz_shot = G->time;
			// return;
			return;
		}
		// else if(time < vr_agdz_shot + 0.25)
		if (G->time < (G->vr_agdz_shot + 0.25f))
		{
			// return; // (its picture taken before it goes)
			return;
		}
		// vr_agdz_shot = 0;
	s723162:
		// (dazzleup: then its pose classes, step 11, before the next kind)
		if (!dzUp.done)
		{
			dzUpStart (Ent (g_), 7.0f);
			return;
		}
		dzUp.done = false;
		G->vr_agdz_shot = 0.0f;
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// vr_agdz_kind = vr_agdz_kind + 1;
		G->vr_agdz_kind = G->vr_agdz_kind + 1.0f;
		// float last = cvar_hget(cvarh_vr_ad_mounted) ? VR_AM_ROWS : VR_AM_COUNT;
		t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f;
		if (QI (t0))
		{
			ternary_77512 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		else
		{
			ternary_77512 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		last = ternary_77512;
		// if(vr_agdz_kind >= last)
		if (G->vr_agdz_kind >= last)
		{
			// localcmd("tune vr_agrunt_dazzle_dual 1\n");
			bi::localcmd (qstr::tune_vr_agrunt_dazzle_dual_1);
			// cvar_set("vr_agrunt_test_kind", "0");
			bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
			// vr_agt_weapon2 = WID_REVOLVER;
			G->vr_agt_weapon2 = 31.0f;
			// vr_agt_grunt = VR_AGT_Spawn(WID_REVOLVER, 120);
			G->vr_agt_grunt = qc::VR_AGT_Spawn (31.0f, 120.0f);
			// vr_agt_weapon2 = 0;
			G->vr_agt_weapon2 = 0.0f;
			// VR_AGDZ_Step(8);
			qc::VR_AGDZ_Step (8.0f);
			// return;
			return;
		}
		// cvar_set("vr_agrunt_test_kind", ftos(vr_agdz_kind));
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agdz_kind).bits ())));
		// vr_agt_grunt = VR_AGT_Spawn(VR_AGDZ_KindWid(vr_agdz_kind), 120);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGDZ_KindWid (G->vr_agdz_kind), 120.0f);
		// VR_AGDZ_Step(7);
		qc::VR_AGDZ_Step (7.0f);
		// return;
		return;
	}
	// if(vr_agt_step == 8 || vr_agt_step == 10)
	t1 = QI (G->vr_agt_step == 10.0f);
	if ((G->vr_agt_step == 8.0f) || QF (t1))
	{
		// if(!VR_AGDZ_Ready(g) || !g.vr_ag_prop2 || weapondrawnpose(g.vr_ag_prop2, 0, 31) == '0 0 0')
		t0 = !qc::VR_AGDZ_Ready (Ent (g_));
		if (!QI (t0))
		{
			t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop2));
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (qveq (bi::weapondrawnpose (E (g_)->vr_ag_prop2, 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f)));
		}
		if (t0 || QF (t1))
		{
			// vr_agdz_t0 = time;
			G->vr_agdz_t0 = G->time;
			// if(time > vr_agdz_until)
			if (G->time > G->vr_agdz_until)
			{
				// VR_AGT_Check(sprintf("dazzle: dual: timed out (weapons %g %g)", g.vr_ag_prop != world, g.vr_ag_prop2 != world), FALSE);
				F (OFS_PARM0) = bi::sprintf (qstr::dazzle_dual_timed_out_weapons_g,
				                             float (E (g_)->vr_ag_prop != G->world),
				                             float (E (g_)->vr_ag_prop2 != G->world))
				                    .bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL (723237, 2, qct::VR_AGT_Check);
				// VR_AGDZ_Step(9);
				qc::VR_AGDZ_Step (9.0f);
			}
			// return;
			return;
		}
		// VR_AGDZ_Hold(g, 0, VR_AGDZ_Dist(), FALSE);
		F (OFS_RETURN) = qc::VR_AGDZ_Dist ();
		qc::VR_AGDZ_Hold (Ent (g_), 0.0f, F (OFS_RETURN), G->cVR_OffHand);
		// if(t < 1.2)
		if (t < 1.20000005f)
		{
			// return;
			return;
		}
		// if(vr_agt_step == 10)
		if (G->vr_agt_step == 10.0f)
		{
			// g.vr_ag_dazzle, g.vr_ag_shieldw, !VR_AG_ShieldingLeft(g)), g.vr_ag_dazzle > 0.95 && g.vr_ag_shieldw == 0 &&
			t0 = !qc::VR_AG_ShieldingLeft (Ent (g_));
			bi::sprintf (qstr::dazzle_dual_vr_agrunt_dazzle_dual, E (g_)->vr_ag_dazzle, E (g_)->vr_ag_shieldw, t0);
			t0 = E (g_)->vr_ag_dazzle > 0.949999988f;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				t3 = E (g_)->vr_ag_shieldw == 0.0f;
			}
			t0 = t0 && t3;
			if (QI (t0))
			{
				// !VR_AG_ShieldingLeft(g));
				t3 = !qc::VR_AG_ShieldingLeft (Ent (g_));
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && t3));
			// VR_AGDZ_Step(9);
			qc::VR_AGDZ_Step (9.0f);
			// return;
			return;
		}
		// if(!vr_agdz_shot)
		if (!QI (G->vr_agdz_shot))
		{
			// vector up = weapondrawnpose(g.vr_ag_prop2, 0, 31);
			up = bi::weapondrawnpose (E (g_)->vr_ag_prop2, 0.0f, 31.0f);
			// "held (%g), drawn pointing up (%.2f), not fired (%g)", g.vr_ag_shieldw, vlen(g.vr_ag_shield_at - VR_AG_DazzleEye(g)),
			v0 = E (g_)->vr_ag_shield_at;
			F (OFS_RETURN) = qbi::vlen (v0 - qc::VR_AG_DazzleEye (Ent (g_)));
			// g.vr_ag_prop2 != world, up_z, VR_AG_ShieldingLeft(g)), g.vr_ag_shieldw > 0.95 && VR_AGDZ_HandUp(g, 14) &&
			t0 = E (g_)->vr_ag_prop2 != G->world;
			t1 = QI (F (OFS_RETURN));
			F (OFS_RETURN) = qc::VR_AG_ShieldingLeft (Ent (g_));
			bi::sprintf (qstr::dazzle_dual_vr_agrunt_dazzle_dual_2, E (g_)->vr_ag_shieldw, t1, t0, up.z, F (OFS_RETURN));
			t0 = E (g_)->vr_ag_shieldw > 0.949999988f;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_AGDZ_HandUp (Ent (g_), 14.0f);
			}
			t0 = t0 && F (OFS_RETURN);
			if (QI (t0))
			{
				// g.vr_ag_prop2 != world && up_z > -0.3 && VR_AG_ShieldingLeft(g)); // (not hanging down: his shipped Two Guns Dazzle Shield key holds it level, up -0.06; was > 0.5, testfix2)
				t3 = E (g_)->vr_ag_prop2 != G->world;
			}
			t0 = t0 && t3;
			t0 = t0 && (up.z > -0.300000012f);
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_AG_ShieldingLeft (Ent (g_));
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && F (OFS_RETURN)));
			// VR_AGDZ_CheckForearm(g, "dual wielder", 6.5); // (its hand round the gun's grip, its forearm below it: a little lower)
			qc::VR_AGDZ_CheckForearm (Ent (g_), qstr::dual_wielder, 6.5f);
			// if(cvar_hget(cvarh_scratch1) == 232)
			t0 = qbi::cvar_hget (G->cvarh_scratch1) == 232.0f;
			if (!QI (t0))
				goto s723339;
			// localcmd("screenshot\n");
			bi::localcmd (qstr::screenshot_nl);
			// vr_agdz_shot = time;
			G->vr_agdz_shot = G->time;
			// return;
			return;
		}
		// else if(time < vr_agdz_shot + 0.25)
		if (G->time < (G->vr_agdz_shot + 0.25f))
		{
			// return;
			return;
		}
		// vr_agdz_shot = 0;
	s723339:
		G->vr_agdz_shot = 0.0f;
		// localcmd("tune vr_agrunt_dazzle_dual 0\n");
		bi::localcmd (qstr::tune_vr_agrunt_dazzle_dual_0);
		// VR_AGDZ_Step(10);
		qc::VR_AGDZ_Step (10.0f);
		// return;
		return;
	}
	// localcmd(sprintf("tune vr_agrunt_dazzle_dual %g\n", vr_agdz_keepdual));
	bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_dazzle_dual_g, G->vr_agdz_keepdual));
	// if(vr_agdz_box)
	if (G->vr_agdz_box)
	{
		// remove(vr_agdz_box);
		bi::remove (G->vr_agdz_box);
		// vr_agdz_box = world;
		G->vr_agdz_box = G->world;
	}
	// if(g)
	if (g_)
	{
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
	}
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// cvar_set("vr_agrunt_test_kind", ftos(vr_agdz_keepkind));
	bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agdz_keepkind).bits ())));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGDZ_Dist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDZ_Dist ();
}
void VR_AGDZ_Forearm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDZ_Forearm (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGDZ_CheckForearm ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDZ_CheckForearm (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGDZ_Acc ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDZ_Acc (Ent (I (OFS_PARM0)));
}
void VR_AGDZ_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDZ_Hold (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AGDZ_LampOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDZ_LampOn ();
}
void VR_AGDZ_Ready ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDZ_Ready (Ent (I (OFS_PARM0)));
}
void VR_AGDZ_HandUp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDZ_HandUp (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGDZ_Step ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDZ_Step (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGDZ_KindWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDZ_KindWid (F (OFS_PARM0));
}
void VR_AGDZ_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDZ_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
