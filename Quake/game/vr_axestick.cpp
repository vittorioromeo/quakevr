// vr_axestick.cpp -- the game code of QuakeC's vr_axestick.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_axestick.h"
#include "../vr/vr_axestick.hpp"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int vr_stick_owed = 2413;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Blade_Jumped = 3697;
constexpr int VR_AxeStick_IsStuck = 3698;
constexpr int VR_AxeStick_Tugging = 3699;
constexpr int VR_AxeStick_TuggedBy = 3700;
constexpr int VR_AxeStick_EndTug = 3701;
constexpr int VR_AxeStick_InMonster = 3702;
constexpr int VR_AxeStick_Kept = 3703;
constexpr int VR_AxeStick_On = 3704;
constexpr int VR_AxeStick_LooseIn = 3705;
constexpr int VR_Throw_PointFirst = 3706;
constexpr int VR_AxeStick_Stuck = 3707;
constexpr int VR_AxeStick_WoundRun = 3708;
constexpr int VR_AxeStick_Free = 3709;
constexpr int VR_AxeStick_PulledOut = 3710;
constexpr int VR_AxeStick_Fall = 3711;
constexpr int VR_AxeStick_Tug = 3712;
constexpr int VR_AxeStick_BoneCut = 3713;
constexpr int VR_AxeStick_Think = 3714;
constexpr int VR_AxeStick_Plate = 3715;
constexpr int VR_AxeStick_CutPrepare = 3716;
constexpr int VR_AxeStick_CutDone = 3717;
constexpr int VR_AxeStick_Turn = 3718;
constexpr int VR_AxeStick_Angles = 3719;
constexpr int VR_AxeStick_Nearest = 3720;
constexpr int SUB_NullPain = 880;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm axe_tug {58318}; // "axe tug"
constexpr game::StrImm axe_tug_over {58309}; // "axe tug over"
constexpr game::StrImm axestick_s_at_s_s_piece {58321}; // "axestick: %s at %s's piece %g\n"
constexpr game::StrImm axestick_s_bleeds_s_at_2f {58320}; // "axestick: %s bleeds %s at %.2f s: health %g -> %g (%g a s..."
constexpr game::StrImm axestick_s_falls_out_of_s {58317}; // "axestick: %s falls out of %s (its health %g)\n"
constexpr game::StrImm axestick_s_killed_s_1f_units {58310}; // "axestick: %s killed %s: %.1f units in (%.1f by its speed,..."
constexpr game::StrImm axestick_s_on_bone_g_the {58323}; // "axestick: %s on bone %g, the cut takes %g\n"
constexpr game::StrImm axestick_s_pulled_out_of_s {58315}; // "axestick: %s pulled out of %s\n"
constexpr game::StrImm axestick_s_rings_off_s_s {58322}; // "axestick: %s rings off %s's plate %g\n"
constexpr game::StrImm axestick_s_s_s_kind_g {58311}; // "axestick: %s %s %s (kind %g) at %.0f u/s, thrown by %s\n"
constexpr game::StrImm axestick_s_tugged_by_a_force {58319}; // "axestick: %s tugged by a force grab (%.2f s)\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm struck_and_fell_out_of {58312}; // "struck, and fell out of"
constexpr game::StrImm stuck_in {58313}; // "stuck in"
constexpr game::StrImm the_level {54288}; // "the level"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_blade_flesh_in_wav {55829}; // "vr/blade_flesh_in.wav"
constexpr game::StrImm vr_blade_flesh_out_wav {58314}; // "vr/blade_flesh_out.wav"
constexpr game::StrImm vr_crate_broken {55118}; // "vr_crate_broken"
constexpr game::StrImm what_it_is_in_let_go {58316}; // "what it is in let go of it"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::Str;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_axestick.qc:32
float VR_Blade_Jumped (glm::vec3 xWas, glm::vec3 xNow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blade_Jumped);
	return qbi::vlen (xNow - xWas) > qk::VR_BLADE_JUMP;
}

// vr_axestick.qc:56
float VR_AxeStick_IsStuck (Ent e)
{
	const FnFrame frame (fnum::VR_AxeStick_IsStuck);
	return E (e)->vr_stick_kind > 0.0f;
}

// vr_axestick.qc:61
float VR_AxeStick_Tugging (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Tugging);
	return (E (e)->vr_stick_kind > 0.0f) && (E (e)->vr_stick_tug > 0.0f);
}

// vr_axestick.qc:67
float VR_AxeStick_TuggedBy (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TuggedBy);
	if (e.ed ()->free) // (removed: its fields still read as they were)
		return 0.0f;
	return qc::VR_AxeStick_Tugging (e) && (E (e)->vr_stick_tugger == xPlayer) && (E (e)->vr_stick_tughand == xHand);
}

// vr_axestick.qc:73
void VR_AxeStick_EndTug (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_EndTug);
	if ((E (e)->vr_stick_tug > 0.0f) && (E (e)->vr_stick_tugger != G->world))
	{
		qc::VR_Hand_Unbusy (E (e)->vr_stick_tugger, E (e)->vr_stick_tughand, qk::VR_HOLD_TUG, qstr::axe_tug_over);
	}
	e.set (&qfields::vr_stick_tug, 0.0f);
}

// vr_axestick.qc:82
float VR_AxeStick_InMonster (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_InMonster);
	return (E (e)->vr_stick_kind == qk::AXESTICK_MODEL) || (E (e)->vr_stick_kind == qk::AXESTICK_MONSTERBOX);
}

// vr_axestick.qc:88
float VR_AxeStick_Kept (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Kept);
	float t0 = qc::VR_AxeStick_IsStuck (e);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed);
	}
	return t0 && F (OFS_RETURN);
}

// vr_axestick.qc:94
float VR_AxeStick_On (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_On);
	if (E (e)->vr_stick_embed == qk::AXESTICK_POINT)
	{
		return qbi::cvar_hget (G->cvarh_vr_embed);
	}
	return qbi::cvar_hget (G->cvarh_vr_axestick) && (E (e)->weapon == WID_AXE || qbi::cvar_hget (G->cvarh_vr_embed));
}

// vr_axestick.qc:104
float VR_AxeStick_LooseIn (Ent m, float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_LooseIn);
	if (!qbi::cvar_hget (G->cvarh_vr_embed) || (xBone < 0.0f))
	{
		return 0.0f;
	}
	float t0 = bi::ragdolllimbs (m, 1.0f);
	return ((float)((int)t0 & (int)qc::VR_AgArmor_Bit (xBone))) == 0.0f;
}

// vr_axestick.qc:116
float VR_Throw_PointFirst (Ent w, Ent xHost)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_PointFirst);
	glm::vec3 rel, line;
	// sysauditB2: a thrown thing that isn't a weapon (the loose bayonet) by the engine's blade: point first along its line
	// from the hand's end to its tip (axestick::pointLine), as a weapon along its muzzle
	if (QI (QCPP_SNE (E (w)->classname, qstr::thrown_weapon)))
	{
		glm::vec3 handEnd, tip;
		if (qvr::axestick::bladeHow (w.ed ()) != 1 || !qvr::axestick::pointLine (w.ed (), handEnd, tip))
			return 0.0f;
		rel = E (w)->velocity - E (xHost)->velocity;
		line = tip - handEnd;
		if (qbi::vlen (rel) < 1.0f || qbi::vlen (line) < 1.0f)
			return 0.0f;
		const float cosMost = qbi::cos (qbi::cvar_hget (G->cvarh_vr_embed_sword_angle) * 0.0174532924f);
		return qdot (qbi::normalize (rel), qbi::normalize (line)) >= cosMost ? 1.0f : 0.0f;
	}
	float t1 = qc::VR_Attach_Embed (E (w)->model, E (w)->weaponinst) != qk::AXESTICK_POINT;
	int t0 = 0;
	if (QF (t0) || t1)
	{
		return 0.0f;
	}
	rel = E (w)->velocity - E (xHost)->velocity;
	QSETV (OFS_RETURN, qc::weaponmuzzle (w));
	line = QV (OFS_RETURN) - E (w)->origin;
	if ((qbi::vlen (rel) < 1.0f) || (qbi::vlen (line) < 1.0f))
	{
		return 0.0f;
	}
	t0 = QI (qdot (qbi::normalize (rel), qbi::normalize (line)));
	return float (QF (t0) >= qbi::cos (qbi::cvar_hget (G->cvarh_vr_embed_sword_angle) * 0.0174532924f));
}

// vr_axestick.qc:136
void VR_AxeStick_Stuck (float xKind, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Stuck);
	float t0;
	game::self ().set (&qfields::vr_stick_model, E (G->other)->modelindex);
	game::self ().set (&qfields::vr_stick_lost, 0.0f);
	float ternary = (xKind == qk::AXESTICK_MODEL) || (xKind == qk::AXESTICK_MONSTERBOX)
	                    ? bi::ragdolllimb (G->other, E (G->self)->vr_stick_at)
	                    : -1.0f;
	game::self ().set (&qfields::vr_stick_bone, ternary);
	float t90 = qc::VR_AxeStick_LooseIn (G->other, E (G->self)->vr_stick_bone);
	game::self ().set (&qfields::vr_stick_loose, t90);
	int decapped = G->world.ofs ();
	// if((xKind == AXESTICK_MODEL || xKind == AXESTICK_MONSTERBOX) && self.vr_stick_embed != AXESTICK_POINT && !vr_embed_stabbing &&
	int t1 = QI (xKind == qk::AXESTICK_MONSTERBOX);
	if (((xKind == qk::AXESTICK_MODEL) || QF (t1)) && (E (G->self)->vr_stick_embed != qk::AXESTICK_POINT) &&
	    (!G->vr_embed_stabbing) && qc::VR_Dismember_Thrown (G->other, G->self))
	{
		decapped = G->other.ofs ();
	}
	// if(other != world && other.takedamage && self.throwhit == QVR_THROWHIT_NEVER_HIT &&
	t1 = QI (E (G->other)->takedamage);
	if ((G->other != G->world) && QF (t1) && (E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT) &&
	    !qc::GetThrownWeaponDisappearOnHit (G->self))
	{
		// (blade first: it kills whole unless Quad, combat.qc VR_Gib_Overkill)
		G->vr_throw_bladestuck = 1.0f;
		qc::forcegrabbable_touch ();
		G->vr_throw_bladestuck = 0.0f;
	}
	if (((xKind == qk::AXESTICK_MODEL) || (xKind == qk::AXESTICK_MONSTERBOX)) &&
	    (E (G->self)->vr_stick_embed == qk::AXESTICK_POINT) && !G->vr_embed_stabbing &&
	    (E (G->self)->vr_throw_kill > 0.0f) && ((G->time - E (G->self)->vr_throw_kill) < 0.5f))
	{
		t0 = qbi::max_ (1.0f, E (G->self)->vr_stick_bladelen);
		float deep = (t0 * qbi::max_ (0.0f, qbi::min_ (100.0f, qbi::cvar_hget (G->cvarh_vr_embed_throw_kill_depth)))) *
		             0.00999999978f;
		game::self ().set (&qfields::vr_stick_slide,
		                   qbi::max_ (E (G->self)->vr_stick_slide, deep - E (G->self)->vr_stick_depth));
		bi::dprint (bi::sprintf (qstr::axestick_s_killed_s_1f_units,
		                         E (G->self)->netname.bits (),
		                         E (G->other)->classname.bits (),
		                         E (G->self)->vr_stick_depth + E (G->self)->vr_stick_slide,
		                         E (G->self)->vr_stick_depth,
		                         E (G->self)->vr_stick_bladelen));
	}
	if (decapped != G->world.ofs ())
	{
		qc::VR_Decap_After (Ent (decapped));
	}
	t0 = (xKind == qk::AXESTICK_LEVEL) && (G->other != G->world);
	t1 = E (G->other)->touch.num ();
	if (t0 && QF (t1) && (E (G->other)->solid == qk::SOLID_BSP))
	{
		int blade = G->self.ofs ();
		int host = G->other.ofs ();
		G->self = Ent (host);
		G->other = Ent (blade);
		QCALLD (E (G->self)->touch);
		G->self = Ent (blade);
		G->other = Ent (host);
	}
	game::self ().set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	// (its owner; past vr_throw_self_grace who threw it)
	int t92 = qc::VR_Throw_Thrower (G->self).ofs ();
	game::self ().set (&qfields::vr_stick_by, Ent (t92));
	game::self ().set (&qfields::vr_stick_next, G->time + qk::AXESTICK_BLEED_TICK);
	game::self ().set (&qfields::vr_stick_owed, 0.0f);
	game::self ().set (&qfields::vr_stick_tug, 0.0f);
	float fell = E (G->self)->vr_stick_kind == qk::AXESTICK_OUT;
	if (!QI (fell))
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
		// (a hand's grip, a force grab)
		game::self ().set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
	}
	if (!QI (G->vr_embed_stabbing))
	{
		qc::VR_Highlight_AxeStick (game::self (), xSpeed);
	}
	if (qc::VR_AxeStick_InMonster (G->self) != 0.0f)
	{
		qc::VR_SoundVaried (G->self, qk::CHAN_AUTO, qstr::vr_blade_flesh_in_wav, 1.0f, qk::ATTN_NORM);
		qc::SpawnBlood (E (G->self)->vr_stick_at, E (G->self)->vr_stick_dir * -60.0f, 12.0f);
	}
	else
	{
		qc::VR_SoundVaried (G->self, qk::CHAN_AUTO, qstr::player_axhit2_wav, 1.0f, qk::ATTN_NORM);
		// particle2(self.vr_stick_at, '0 0 0', QVR_PARTICLE_PRESET_BULLETPUFF, 12);
		bi::particle2 (E (G->self)->vr_stick_at, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 12.0f);
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		int ternary_77507 = fell != 0.0f ? qstr::struck_and_fell_out_of.id () : qstr::stuck_in.id ();
		int ternary_77508 = G->other == G->world ? qstr::the_level.id () : E (G->other)->classname.id ();
		bi::dprint (bi::sprintf (qstr::axestick_s_s_s_kind_g,
		                         E (G->self)->netname.bits (),
		                         ternary_77507,
		                         ternary_77508,
		                         xKind,
		                         xSpeed,
		                         E (E (G->self)->vr_stick_by)->classname.bits ()));
	}
}

// vr_axestick.qc:228
void VR_AxeStick_WoundRun (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_WoundRun);
	int h = E (e)->vr_stick_ent.ofs ();
	float strength = qbi::cvar_hget (G->cvarh_vr_embed_wound_stream);
	if ((strength > 0.0f && qbi::cvar_hget (G->cvarh_vr_embed)) && qc::VR_AxeStick_InMonster (e) &&
	    (E (h)->health > 0.0f) && (!qc::VR_Dummy_Clean (Ent (h)) || qbi::cvar_hget (G->cvarh_vr_dummy_streams)))
	{
		if (!(G->time >= E (e)->vr_stick_runs))
		{
			return;
		}
		e.set (&qfields::vr_stick_runs, G->time + 0.25f);
		bi::bladewound (e, Ent (h), E (e)->vr_stick_at, E (e)->vr_stick_dir, strength);
		G->vr_embed_woundruns = G->vr_embed_woundruns + 1.0f;
		return;
	}
	if (E (e)->vr_stick_runs != 0.0f)
	{
		e.set (&qfields::vr_stick_runs, 0.0f);
		bi::bladewound (e, G->world, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	}
}

// vr_axestick.qc:249
void VR_AxeStick_Free (Ent e, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Free);
	if (E (e)->vr_stick_runs != 0.0f)
	{
		e.set (&qfields::vr_stick_runs, 0.0f);
		bi::bladewound (e, G->world, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	}
	e.set (&qfields::vr_stick_kind, qk::AXESTICK_OUT);
	e.set (&qfields::vr_stick_ent, G->world);
	// (the engine's; named here so that the compiler keeps them)
	e.set (&qfields::vr_stick_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	e.set (&qfields::vr_stick_ang, glm::vec3 (0.0f, 0.0f, 0.0f));
	e.set (&qfields::vr_stick_anchor, glm::vec3 (0.0f, 0.0f, 0.0f));
	e.set (&qfields::vr_stick_edge, 0.0f);
	e.set (&qfields::vr_stick_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
	e.set (&qfields::vr_stick_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	e.set (&qfields::vr_stick_wiggle, 0.0f);
	e.set (&qfields::vr_stick_embed, 0.0f);
	e.set (&qfields::vr_stick_depth, 0.0f);
	e.set (&qfields::vr_stick_sag, 0.0f);
	e.set (&qfields::vr_stick_sagv, 0.0f);
	qc::VR_AxeStick_EndTug (e);
	e.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	e.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// (no blow when it lands)
	e.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	e.set (&qfields::flags, E (e)->flags - (float)((int)E (e)->flags & (int)qk::FL_ONGROUND));
	e.set (&qfields::velocity, xVel);
	e.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (e, E (e)->origin);
}

// vr_axestick.qc:280
void VR_AxeStick_PulledOut (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_PulledOut);
	int ternary;
	if (qc::VR_AxeStick_InMonster (e) != 0.0f)
	{
		qc::SpawnBlood (E (e)->vr_stick_at, E (e)->vr_stick_dir * -120.0f, 20.0f);
		qc::VR_SoundVaried (e, qk::CHAN_AUTO, qstr::vr_blade_flesh_out_wav, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		bi::particle2 (E (e)->vr_stick_at, E (e)->vr_stick_dir * -20.0f, qk::QVR_PARTICLE_PRESET_BULLETPUFF, 8.0f);
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		if (E (e)->vr_stick_ent == G->world)
		{
			ternary = qstr::the_level.id ();
		}
		else
		{
			ternary = E (E (e)->vr_stick_ent)->classname.id ();
		}
		bi::dprint (bi::sprintf (qstr::axestick_s_pulled_out_of_s, E (e)->netname.bits (), ternary));
	}
}

// (player11) The one way a stuck thing comes out of what it is stuck in, whoever takes it (a hand, its magnetic holster,
// an axe's tug): the hands that hold it in there let go first (their springs on the body, their busy slots), then its
// blood and sound, then it is no longer stuck. (The holster called a held bayonet home with none of the first: the hand
// stayed busy with a weapon that was gone, the body on its spring.)
void VR_AxeStick_TakeOut (Ent e, Str xWhy)
{
	qc::VR_Embed_DropHands (e, xWhy);
	if (qc::VR_AxeStick_IsStuck (e) == 0.0f)
		return;
	qc::VR_AxeStick_PulledOut (e);
	qc::VR_AxeStick_Free (e, glm::vec3 (0.0f));
}

// vr_axestick.qc:299
void VR_AxeStick_Fall (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Fall);
	int ternary;
	if (qc::VR_Embed_Held (e) != 0.0f)
	{
		// (the hand has it back)
		qc::VR_Embed_Free (e, qstr::what_it_is_in_let_go);
		return;
	}
	int h = E (e)->vr_stick_ent.ofs ();
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		if (h == G->world.ofs ())
		{
			ternary = qstr::the_level.id ();
		}
		else
		{
			ternary = E (h)->classname.id ();
		}
		bi::dprint (bi::sprintf (qstr::axestick_s_falls_out_of_s, E (e)->netname.bits (), ternary, E (h)->health));
	}
	glm::vec3 v = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (h != G->world.ofs () && E (h)->modelindex == E (e)->vr_stick_model)
	{
		v = E (h)->velocity;
	}
	// (its edge out of the surface)
	bi::setorigin (e, E (e)->origin - (E (e)->vr_stick_dir * 2.0f));
	qc::VR_AxeStick_Free (e, v - (E (e)->vr_stick_dir * 40.0f));
}

// vr_axestick.qc:322
void VR_AxeStick_Tug (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Tug);
	e.set (&qfields::vr_stick_tugstart, G->time);
	e.set (&qfields::vr_stick_tug, G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_axestick_tug)));
	e.set (&qfields::vr_stick_tugger, xPlayer);
	e.set (&qfields::vr_stick_tughand, xHand);
	qc::VR_Hand_Busy (xPlayer, xHand, qk::VR_HOLD_TUG, e, qstr::axe_tug);
	bi::haptic (xHand, 0.0f, qbi::max_ (0.0500000007f, E (e)->vr_stick_tug - G->time), 40.0f, 0.800000012f);
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::axestick_s_tugged_by_a_force, E (e)->netname.bits (), E (e)->vr_stick_tug - G->time));
	}
}

// vr_axestick.qc:339
float VR_AxeStick_BoneCut (Ent m, float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_BoneCut);
	if ((m == G->world) || (xBone < 0.0f))
	{
		return 0.0f;
	}
	float t0 = bi::ragdolllimbs (m, 2.0f);
	if ((float)((int)t0 & (int)qc::VR_AgArmor_Bit (xBone)))
	{
		return 1.0f;
	}
	t0 = E (m)->vr_headless;
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = bi::ragdolllimbs (m, 1.0f);
		t1 = (float)((int)t1 & (int)qc::VR_AgArmor_Bit (xBone));
	}
	return t0 && t1;
}

// vr_axestick.qc:352
void VR_AxeStick_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Think);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	int h = E (G->self)->vr_stick_ent.ofs ();
	float t0 = !qc::VR_AxeStick_On (G->self);
	if (!QI (t0))
	{
		t1 = (h != G->world.ofs ()) &&
		     (E (h)->modelindex != E (G->self)->vr_stick_model || QCPP_SEQ (E (h)->model, G->string_null));
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// ((self.vr_stick_lost > 0) && (time - self.vr_stick_lost >= VR_STICK_LOST_GRACE)) ||
		t1 = (E (G->self)->vr_stick_lost > 0.0f) && ((G->time - E (G->self)->vr_stick_lost) >= 0.0399999991f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (E (G->self)->vr_stick_kind == qk::AXESTICK_PROP) && QCPP_SEQ (E (h)->classname, qstr::vr_crate_broken);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_embed);
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AxeStick_InMonster (G->self);
		}
		t1 = (t1 && F (OFS_RETURN)) && qc::VR_AxeStick_BoneCut (Ent (h), E (G->self)->vr_stick_bone);
	}
	if (t0 || t1 ||
	    ((!qbi::cvar_hget (G->cvarh_vr_embed) && qc::VR_AxeStick_InMonster (G->self)) &&
	     (E (h)->health <= 0.0f || E (h)->solid == qk::SOLID_NOT)))
	{
		qc::VR_AxeStick_Fall (G->self);
		return;
	}
	t0 = qc::VR_Embed_Held (G->self);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Embed_HoldThink ();
	}
	if (t0 && F (OFS_RETURN))
	{
		// (out, in the hand)
		return;
	}
	qc::VR_AxeStick_WoundRun (G->self);
	if (E (G->self)->vr_stick_tug != 0.0f)
	{
		if (G->time < E (G->self)->vr_stick_tug)
		{
			float k = (G->time - E (G->self)->vr_stick_tugstart) /
			          qbi::max_ (0.00999999978f, E (G->self)->vr_stick_tug - E (G->self)->vr_stick_tugstart);
			game::self ().set (&qfields::vr_stick_wiggle,
			                   qbi::sin ((G->time - E (G->self)->vr_stick_tugstart) * 75.0f) * (3.0f + (7.0f * k)));
			return;
		}
		int axe = G->self.ofs ();
		int p = E (G->self)->vr_stick_tugger.ofs ();
		float hand = E (G->self)->vr_stick_tughand;
		qc::VR_AxeStick_TakeOut (Ent (axe), Str::engine ("tugged out"));
		if ((QCPP_SEQ (E (p)->classname, qstr::player) && E (p)->health > 0.0f) &&
		    qc::VR_Hand_Free (Ent (p), hand, qk::VR_HANDFREE_LOCKED))
		{
			G->self = Ent (p);
			qc::VR_Forcegrab_Launch (game::self (), Ent (axe), hand);
			qc::VR_Forcegrab_SetPulled (game::self (), hand, Ent (axe));
			G->self = Ent (axe);
		}
		return;
	}
	float rate = qbi::cvar_hget (G->cvarh_vr_axestick_bleed);
	t0 = qc::VR_AxeStick_InMonster (G->self);
	if (t0 && (t0 != 0.0f) && (E (h)->health > 0.0f) && (G->time >= E (G->self)->vr_stick_next))
	{
		// (its cadence kept: the rate exact)
		game::self ().set (&qfields::vr_stick_next,
		                   qbi::max_ (E (G->self)->vr_stick_next + qk::AXESTICK_BLEED_TICK, G->time));
		game::self ().set (&qfields::vr_stick_owed,
		                   E (G->self)->vr_stick_owed + (qbi::max_ (0.0f, rate) * qk::AXESTICK_BLEED_TICK));
		float dmg = qbi::floor (E (G->self)->vr_stick_owed);
		if ((dmg >= 1.0f) && E (h)->takedamage)
		{
			QSETF (G->self, fld::vr_stick_owed, 250311, E (G->self)->vr_stick_owed - dmg);
			glm::vec3 v0 = E (G->self)->vr_stick_at - (E (G->self)->vr_stick_dir * 2.0f);
			qc::SpawnBlood (v0, (E (G->self)->vr_stick_dir * -40.0f) - glm::vec3 (0.0f, 0.0f, 20.0f), rate * 2.0f);
			int by = E (G->self)->vr_stick_by.ofs ();
			if (by == G->world.ofs () || QCPP_SNE (E (by)->classname, qstr::player))
			{
				// (the thrower gone)
				by = G->self.ofs ();
			}
			float before = E (h)->health;
			int pain = E (h)->th_pain.num ();
			Ent (h).set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
			qc::VR_Hit_Begin (qk::QVR_HITKIND_BLEED, -1.0f, E (G->self)->vr_stick_at, E (G->self)->vr_stick_dir);
			qc::T_Damage (Ent (h), G->self, Ent (by), dmg);
			qc::VR_Hit_End ();
			if (E (h)->th_pain == game::Fn (fnum::SUB_NullPain))
			{
				Ent (h).set (&qfields::th_pain, game::Fn (pain));
			}
			if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
			{
				bi::dprint (bi::sprintf (qstr::axestick_s_bleeds_s_at_2f,
				                         E (G->self)->netname.bits (),
				                         E (h)->classname.bits (),
				                         G->time,
				                         before,
				                         E (h)->health,
				                         rate,
				                         E (by)->classname.bits ()));
			}
		}
	}
}

// vr_axestick.qc:442
float VR_AxeStick_Plate (Ent self, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Plate);
	if (E (G->other)->vr_ar_type <= 0.0f || !E (G->other)->vr_ar_mask)
	{
		return 0.0f;
	}
	// (QVR_ARMOR_PIECE_AT: a blade has no shot's line)
	float piece = qc::VR_AgArmor_PieceAt (G->other, xAt);
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::axestick_s_at_s_s_piece, self->netname.bits (), E (G->other)->classname.bits (), piece));
	}
	float t1 = piece >= qk::VR_AR_SLOTS;
	if (((piece < 0.0f) || t1) || !qc::VR_AgArmor_On (G->other, piece))
	{
		return 0.0f;
	}
	qc::VR_AgArmor_HitFx (G->other, xAt, xDir * -1.0f, 10.0f);
	qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::player_axhit2_wav, 1.0f, qk::ATTN_NORM);
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::axestick_s_rings_off_s_s, self->netname.bits (), E (G->other)->classname.bits (), piece));
	}
	return 1.0f;
}

// vr_axestick.qc:468
void VR_AxeStick_CutPrepare (Ent e, float xTakes)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_CutPrepare);
	float t90;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_embed)))
	{
		return;
	}
	int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && w)
	{
		float t0 = E (w)->vr_stick_ent == e;
		if (QI (t0))
		{
			t90 = qc::VR_AxeStick_InMonster (Ent (w));
		}
		if (t0 && t90)
		{
			if (E (w)->vr_stick_bone >= 0.0f && (float)((int)xTakes & (int)qc::VR_AgArmor_Bit (E (w)->vr_stick_bone)))
			{
				Ent (w).set (&qfields::vr_stick_cutmark, G->time);
			}
			if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
			{
				bi::dprint (
				    bi::sprintf (qstr::axestick_s_on_bone_g_the, E (w)->netname.bits (), E (w)->vr_stick_bone, xTakes));
			}
		}
		w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
	}
}

// vr_axestick.qc:490
void VR_AxeStick_CutDone (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_CutDone);
	float t1 = F (83301); // (read before written on a path: the VM's slot)
	// (a hand's blow that cut it went through: VR_Embed_Try)
	e.set (&qfields::vr_stick_cutat, G->time);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_embed)))
	{
		return;
	}
	int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && w)
	{
		int t0 = QI ((E (w)->vr_stick_ent == e) && qc::VR_AxeStick_InMonster (Ent (w)));
		if (t0)
		{
			t1 = E (w)->vr_stick_cutmark == G->time;
		}
		if (QF (t0) && t1)
		{
			qc::VR_AxeStick_Fall (Ent (w));
		}
		w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
	}
}

// vr_axestick.qc:507
glm::vec3 VR_AxeStick_Turn (glm::vec3 v, glm::vec3 k, float deg)
{
	const FnFrame frame (fnum::VR_AxeStick_Turn);
	glm::vec3 kv;
	float c = qbi::cos (deg * 0.0174532924f);
	float s = qbi::sin (deg * 0.0174532924f);
	kv.x = (k.y * v.z) - (k.z * v.y);
	kv.y = (k.z * v.x) - (k.x * v.z);
	kv.z = (k.x * v.y) - (k.y * v.x);
	glm::vec3 v0 = (v * c) + (kv * s);
	return v0 + (k * (qdot (k, v) * (1.0f - c)));
}

// vr_axestick.qc:519
glm::vec3 VR_AxeStick_Angles (glm::vec3 fw, glm::vec3 up)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Angles);
	glm::vec3 c;
	glm::vec3 a = bi::vectoangles (fw);
	a.x = a.x * -1.0f;
	a.z = 0.0f;
	bi::makevectors (a);
	c.x = (G->v_up.y * up.z) - (G->v_up.z * up.y);
	c.y = (G->v_up.z * up.x) - (G->v_up.x * up.z);
	c.z = (G->v_up.x * up.y) - (G->v_up.y * up.x);
	float roll = bi::atan2 (qdot (c, fw), qdot (G->v_up, up)) * 57.2957764f;
	a.z = roll;
	bi::makevectors (a);
	if (qdot (G->v_up, up) < 0.999000013f)
	{
		// (the other way round)
		a.z = 0.0f - roll;
	}
	return a;
}

// vr_axestick.qc:540
Ent VR_AxeStick_Nearest (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Nearest);
	int best = G->world.ofs ();
	float bestDist = 100000.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		if (qc::VR_AxeStick_IsStuck (Ent (e)) && (qbi::vlen (E (e)->origin - xAt) < bestDist))
		{
			best = e;
			bestDist = qbi::vlen (E (e)->origin - xAt);
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return Ent (best);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
