// vr_embedhold.cpp -- the game code of QuakeC's vr_embedhold.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_shared_world.hpp"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/dwell.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_embedhold.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_physics.hpp"
#include "../vr/vr_axestick.hpp"
#include "../vr/vr_box3d.hpp"
#include "../vr/tunables/vr_tunables_embed.hpp"
#include "../vr/cvars/vr_cvars_embed.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int vr_hold_err = 2433;
constexpr int vr_hold_tugv = 2462;
constexpr int vr_hold_gapat_y = 2469;
constexpr int vr_hold_gapat_x = 2468;
constexpr int mh_hit_touch = 1344;
constexpr int vr_hold_farmost = 2444;
constexpr int vr_hold_stick = 2445;
constexpr int vr_hold_owed = 2446;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Embed_PropHost = 3721;
constexpr int VR_Embed_InProp = 3722;
constexpr int VR_Embed_Bit = 3723;
constexpr int VR_Embed_Held = 3724;
constexpr int VR_Embed_HeldBy = 3725;
constexpr int VR_Embed_HandMayStrike = 3726;
constexpr int VR_Embed_HandPos = 3727;
constexpr int VR_Embed_FlatFire = 3728;
constexpr int VR_Embed_FlatPull = 3729;
constexpr int VR_Embed_FlatGap = 3730;
constexpr int VR_Embed_SetG0 = 3731;
constexpr int VR_Embed_Haptic = 3732;
constexpr int VR_Embed_TakeHand = 3733;
constexpr int VR_Embed_FireMargin = 3734;
constexpr int VR_Embed_DropHand = 3735;
constexpr int VR_Embed_DropHands = 3736;
constexpr int VR_Embed_Free = 3737;
constexpr int VR_Embed_Grip = 3738;
constexpr int VR_Embed_HandOpen = 3739;
constexpr int VR_Embed_HandFrame = 3740;
constexpr int VR_Embed_Say = 3741;
constexpr int VR_Embed_Why = 3742;
constexpr int VR_Embed_Stick = 3743;
constexpr int VR_Embed_Rate = 3744;
constexpr int VR_Embed_InShare = 3745;
constexpr int VR_Embed_Skewer = 3746;
constexpr int VR_Embed_Light = 3747;
constexpr int VR_Embed_DepthShare = 3748;
constexpr int VR_Embed_Stagger = 3749;
constexpr int VR_Embed_Spring = 3750;
constexpr int VR_Embed_PropSpring = 3751;
constexpr int VR_Embed_Drag = 3752;
constexpr int VR_Embed_TetherShare = 3753;
constexpr int VR_Embed_SlideFlesh = 3754;
constexpr int VR_Embed_Brake = 3755;
constexpr int VR_Embed_FlatGoingAway = 3756;
constexpr int VR_Embed_HostYields = 3757;
constexpr int VR_Embed_FlatArmGaps = 3758;
constexpr int VR_Embed_CanTwoHand = 3759;
constexpr int VR_Embed_FlatOtherCanJoin = 3760;
constexpr int VR_Embed_FlatArm = 3761;
constexpr int VR_Embed_HoldThink = 3762;
constexpr int VR_Embed_Derive = 3763;
constexpr int VR_Embed_StabWhy = 3764;
constexpr int VR_Embed_Blow = 3765;
constexpr int VR_Embed_Try = 3766;
constexpr int VR_Embed_BlowsDone = 3767;
constexpr int VR_Embed_WaitFrame = 3768;
constexpr int VR_Embed_LevelEnd = 3769;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_heavy_body {58358}; // "a heavy body"
constexpr game::StrImm blow_at_s_may_stay_in {58390}; // "blow at %s may stay in: %.1f m/s (your body %.1f), along ..."
constexpr game::StrImm blow_at_s_not_stuck_s {58391}; // "blow at %s NOT STUCK: %s (your body %.1f m/s)"
constexpr game::StrImm blow_at_s_not_stuck_the {58399}; // "blow at %s NOT STUCK: the blade never touched its model: ..."
constexpr game::StrImm by_its_edge {58359}; // "by its edge"
constexpr game::StrImm came_out_s_1f_units_in {58331}; // "CAME OUT: %s (%.1f units in)"
constexpr game::StrImm can_t_stagger {58337}; // "can't stagger"
constexpr game::StrImm cm {58357}; // "cm"
constexpr game::StrImm embed {53473}; // "embed"
constexpr game::StrImm embedded_blade {58327}; // "embedded blade"
constexpr game::StrImm embedhold_blow_at_s_not_stuck {58400}; // "embedhold: blow at %s not stuck: the blade %.1f cm off it..."
constexpr game::StrImm embedhold_blow_of_hand_g_at {58388}; // "embedhold: blow of hand %g at %s, kind %g, %.1f m/s, alon..."
constexpr game::StrImm embedhold_flat_arm_draws_s_back {58354}; // "embedhold: flat arm draws %s back %.1f units (%.1f cm pas..."
constexpr game::StrImm embedhold_flat_arm_runs_out_on {58355}; // "embedhold: flat arm runs out on %s (%.1f cm past it): it ..."
constexpr game::StrImm embedhold_flat_arm_runs_out_on_2 {58360}; // "embedhold: flat arm runs out on %s (%.1f cm past it, %s):..."
constexpr game::StrImm embedhold_flat_gap_hand_g_1f {58326}; // "embedhold: flat gap hand %g: %.1f cm measured, %.1f more ..."
constexpr game::StrImm embedhold_flat_other_hand_g_on {58349}; // "embedhold: flat other hand %g on %s: %.1f u from shoulder..."
constexpr game::StrImm embedhold_flat_pull_g_on_s {58324}; // "embedhold: flat pull %g on %s, %.1f units in\n"
constexpr game::StrImm embedhold_flat_stab_into_s_stops {58367}; // "embedhold: flat stab into %s stops at the arm's reach, %...."
constexpr game::StrImm embedhold_hand_g_off_s_s {58329}; // "embedhold: hand %g off %s: %s\n"
constexpr game::StrImm embedhold_s_along_1f_off_1f {58369}; // "embedhold: %s along %.1f off %.1f units, %.1f further, %...."
constexpr game::StrImm embedhold_s_comes_free_s_hand {58330}; // "embedhold: %s comes free: %s, hand %g, %.1f units in\n"
constexpr game::StrImm embedhold_s_held_by_hand_g {58328}; // "embedhold: %s held by hand %g, %.1f units in, axis %v\n"
constexpr game::StrImm embedhold_s_nl {58340}; // "embedhold: %s\n"
constexpr game::StrImm embedhold_the_other_hand_helps_g {58398}; // "embedhold: the other hand helps %g (grabbing %g, free %g,..."
constexpr game::StrImm embedprop_s_holds_s_by_its {58342}; // "embedprop: %s holds %s by its handle, %.0f N of %.0f, the..."
constexpr game::StrImm embedspring_s_pull_0f_n_now {58341}; // "embedspring: %s pull %.0f N now, %.0f N at most (%.0f kg)..."
constexpr game::StrImm flat_pull_g_1f_units_in {58325}; // "flat pull %g: %.1f units in"
constexpr game::StrImm its_holder_is_dead_or_gone {58365}; // "its holder is dead or gone"
constexpr game::StrImm let_go {53514}; // "let go"
constexpr game::StrImm m_s {58375}; // "m/s"
constexpr game::StrImm may_stay_in {58389}; // "may stay in"
constexpr game::StrImm n2f_s_amount_2f_skewer_2f {58339}; // ": %.2f s, amount %.2f (skewer %.2f, %g hands)"
constexpr game::StrImm no_stagger_of_s_1f_m {58334}; // "no stagger of %s: %.1f m/s of %.1f, skewer %.2f, alive %g"
constexpr game::StrImm not_by_its_tip_0f_most {58384}; // "not by its tip: %.0f, most %.0f%% of the blade"
constexpr game::StrImm not_stuck_s {58392}; // "NOT STUCK: %s"
constexpr game::StrImm not_stuck_the_blow_broke_the {58395}; // "NOT STUCK: the blow broke the crate, or it was taken up"
constexpr game::StrImm not_stuck_the_blow_cut_a {58396}; // "NOT STUCK: the blow cut a part off, it went through"
constexpr game::StrImm not_stuck_the_part_it_went {58397}; // "NOT STUCK: the part it went into is cut off (bone %g)"
constexpr game::StrImm off_its_axis {58371}; // "off its axis"
constexpr game::StrImm off_its_line_0f_most_0f {58383}; // "off its line: %.0f, most %.0f deg"
constexpr game::StrImm out_of_reach {58351}; // "out of reach"
constexpr game::StrImm out_of_the_arm_s_reach {58362}; // "out of the arm's reach (%.1f cm past it, %s)"
constexpr game::StrImm out_of_the_arm_s_reach_2 {58363}; // "out of the arm's reach (%.1f cm past it)"
constexpr game::StrImm out_of_the_arm_s_reach_3 {58366}; // "out of the arm's reach (%.1f cm, from %.1f)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_dw_lance_mdl_vr {58385}; // "progs/dw_lance.mdl#vr"
constexpr game::StrImm pulled_out_as_the_arm_ran {58356}; // "pulled out as the arm ran out"
constexpr game::StrImm pulled_out_by_the_arm {58352}; // "pulled out by the arm"
constexpr game::StrImm pulled_out_slid {58380}; // "pulled out: slid"
constexpr game::StrImm pulled_too_slowly_the_body_won {58374}; // "pulled too slowly, the body won't come: the hand slips off"
constexpr game::StrImm s_1f_of_1f_s {58333}; // "%s: %.1f of %.1f %s"
constexpr game::StrImm s_s_s_1f_m_s {58335}; // "%s %s %s, %.1f m/s"
constexpr game::StrImm staggers {58336}; // "staggers"
constexpr game::StrImm stops {58338}; // "stops"
constexpr game::StrImm takes_it_too {58350}; // "takes it too"
constexpr game::StrImm the_arm_can_t_reach_the {58361}; // "the arm can't reach the hand on it: it lets go"
constexpr game::StrImm the_blow_gibbed_it_or_took {58394}; // "the blow gibbed it or took its model"
constexpr game::StrImm the_blow_read_as_no_stab {58381}; // "the blow read as no stab (kind %g, not %g)"
constexpr game::StrImm the_blow_read_as_no_swing {58387}; // "the blow read as no swing (kind %g, not %g)"
constexpr game::StrImm the_body_won_t_come_1f {58376}; // "the body won't come (%.1f cm ahead, %.2f of %.2f m/s)"
constexpr game::StrImm the_hand_has_something_else {58332}; // "the hand has something else"
constexpr game::StrImm the_hand_holds_nothing_now {58393}; // "the hand holds nothing now"
constexpr game::StrImm the_lance_not_by_its_very {58386}; // "the Lance not by its very tip: %.0f, most %.0f%% of the line"
constexpr game::StrImm the_level_ends {58401}; // "the level ends"
constexpr game::StrImm the_wound_jumped_0f_units_in {58368}; // "the wound jumped %.0f units in a frame (a teleporter)"
constexpr game::StrImm too_far_from_the_hand {58373}; // "too far from the hand"
constexpr game::StrImm too_far_from_the_hand_lets {58372}; // "too far from the hand: lets go"
constexpr game::StrImm too_slow_1f_least_1f_m {58382}; // "too slow: %.1f, least %.1f m/s"
constexpr game::StrImm tug_too_gentle_the_hand_comes {58377}; // "tug too gentle: the hand comes off"
constexpr game::StrImm tugged_out {58379}; // "tugged out"
constexpr game::StrImm tugged_too_gently_2f_of_2f {58378}; // "tugged too gently (%.2f of %.2f m/s)"
constexpr game::StrImm units {58353}; // "units"
constexpr game::StrImm vr_blade_flesh_in_wav {55829}; // "vr/blade_flesh_in.wav"
constexpr game::StrImm vr_blade_flesh_out_wav {58314}; // "vr/blade_flesh_out.wav"
constexpr game::StrImm vr_embed_off {58364}; // "vr_embed off"
constexpr game::StrImm vr_phys_wood_m1_wav {55105}; // "vr/phys/wood_m1.wav"
constexpr game::StrImm yanked_off_its_axis {58370}; // "yanked off its axis"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
constexpr int foregripCarried = 2; // QC QVR_WPNFLAG_FOREGRIP_CARRIED: the hand holds its gun anywhere but its grip
namespace bi = game::bi;
using game::Str;

// sysauditB (ROUND26 "mpwpnhands", "wpnany (2)": a held stab with a loose bayonet never stayed in): the thing carried in
// player `p`'s hand `xHand` (no weapon in it) if its model is a blade (axestick::bladeHow: a loose attachment by its kind's
// numbers; anything the engine gives a blade), else world. It stabs, stays in, is held there and comes out into the hand
// by the hand weapon's path (VR_Embed_Blow, _Try, _Free): the stuck thing is the prop itself, not a thrown_weapon made
// from a weapon id.
Ent bladeProp (Ent p, float xHand)
{
	QCPP_VM ();
	if ((xHand == qk::cVR_OffHand ? E (p)->weapon2 : E (p)->weapon) != 0.0f)
		return G->world;
	const Ent c = qc::VR_Carry_Held (p, xHand);
	if (c == G->world || E (c)->carry_player != p || E (c)->carry_2h != 0.0f ||
	    !ZA_STRCMP (E (c)->classname.c_str (), "thrown_weapon"))
		return G->world;
	return qvr::axestick::bladeHow (c.ed ()) > 0 ? c : G->world;
}

constexpr float flOnGround = 512.0f; // QC FL_ONGROUND
constexpr float solidNot = 0.0f, solidBsp = 4.0f; // QC SOLID_NOT, SOLID_BSP
constexpr float fallClearSpare = 1.0f; // units past his box's side you are put
constexpr float fallClearSpeed = 200.0f; // u/s down at least: a fall (a step off, a hop or a lifted grunt's push is not)

// fallstick: how much a live, knocked-down host (lying, or staggering on its feet: its ragdoll on the ground) holds by its
// weight against a pull back out along a sword's point `e` in it, 0..1: the blade's way out's upward share (a stab in
// steeply down, pulled back up: nearly all; in level: none, a pull along it drags him as before). VR_Embed_HoldThink's
// slide: that share of his drift out with the hand isn't taken off the blade's slide out. fallstick (6): only a host a
// fall's stab took down (felledByFall): the other embeds (vr_embed_test 23's case 45) as before.
bool felledByFall (const Ent h);
float weightHolds (const Ent e, const Ent h)
{
	QCPP_VM ();
	if (!felledByFall (h) || E (h)->health <= 0.0f || E (h)->vr_knockdown == 0.0f || E (e)->vr_stick_embed != 1.0f)
		return 0.0f;
	return qbi::max_ (0.0f, qbi::min_ (1.0f, -E (e)->vr_stick_dir.z));
}

// fallstick (ROUND26 "fallstick"): player `p` falling with a blade stuck in a live monster `h` (a fall's stab, point down
// onto him) lands beside him, never inside his box: his box is not one you stand on (a stab's stagger knocks him down:
// a corpse-like ragdoll's box; the holder of a blade in him isn't blocked by him). The frame your feet would go into his
// box, you are put out of it level, by the shorter way out from his middle (the other way if the world is there); with
// no room either way you stop on his top. Your velocity down is kept (you land on the floor beside him).
void fallClear (const Ent p, const Ent h)
{
	QCPP_VM ();
	if (((int)E (p)->flags & (int)flOnGround) != 0 || E (p)->velocity.z > -fallClearSpeed || E (h)->health <= 0.0f ||
	    E (h)->solid == solidNot || E (h)->solid == solidBsp || !((int)E (h)->flags & (int)qk::FL_MONSTER))
		return;
	const glm::vec3 pmin = E (p)->absmin, pmax = E (p)->absmax, hmin = E (h)->absmin, hmax = E (h)->absmax;
	if (pmin.z + E (p)->velocity.z * G->frametime >= hmax.z || pmax.z <= hmin.z || pmin.x >= hmax.x ||
	    pmax.x <= hmin.x || pmin.y >= hmax.y || pmax.y <= hmin.y)
		return;
	const glm::vec3 o = E (p)->origin, mid = (hmin + hmax) * 0.5f;
	// the pushes out of his box: either way along x and y, the side your middle is on first, the shorter axis first
	const float xUp = hmax.x - pmin.x + fallClearSpare, xDown = -(pmax.x - hmin.x + fallClearSpare);
	const float yUp = hmax.y - pmin.y + fallClearSpare, yDown = -(pmax.y - hmin.y + fallClearSpare);
	const float px = o.x >= mid.x ? xUp : xDown, qx = o.x >= mid.x ? xDown : xUp;
	const float py = o.y >= mid.y ? yUp : yDown, qy = o.y >= mid.y ? yDown : yUp;
	const bool xFirst = qbi::fabs (px) <= qbi::fabs (py);
	const glm::vec3 ways[4] = {
	    xFirst ? glm::vec3 (px, 0.0f, 0.0f) : glm::vec3 (0.0f, py, 0.0f),
	    xFirst ? glm::vec3 (0.0f, py, 0.0f) : glm::vec3 (px, 0.0f, 0.0f),
	    xFirst ? glm::vec3 (qx, 0.0f, 0.0f) : glm::vec3 (0.0f, qy, 0.0f),
	    xFirst ? glm::vec3 (0.0f, qy, 0.0f) : glm::vec3 (qx, 0.0f, 0.0f),
	};
	for (int i = 0; i < 4; i++)
	{
		bi::tracebox (o, E (p)->mins, E (p)->maxs, o + ways[i], 1.0f, p); // (the world's: you start in his box)
		if (G->trace_fraction >= 1.0f && G->trace_startsolid == 0.0f && G->trace_allsolid == 0.0f)
		{
			bi::setorigin (p, o + ways[i]);
			if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
				bi::dprint (bi::sprintf (Str::engine ("embedhold: falling onto %s with a blade in him: put out of his box "
				                                      "by %v\n"),
				                         E (h)->classname.bits (),
				                         ways[i]));
			return;
		}
	}
	// no room level: you stop on his top
	const glm::vec3 top (o.x, o.y, hmax.z - E (p)->mins.z + fallClearSpare);
	bi::tracebox (top, E (p)->mins, E (p)->maxs, top, 1.0f, p);
	if (G->trace_startsolid == 0.0f && G->trace_allsolid == 0.0f)
	{
		bi::setorigin (p, top);
		p.set (&qfields::velocity, glm::vec3 (E (p)->velocity.x, E (p)->velocity.y, 0.0f));
	}
}

// fallstick (4): the last blow VR_Embed_Blow took for a stick (VR_Embed_Try tries it then or within vr_embed_touch_wait):
// whose, which hand, into what, when, and the momentum it landed by (m/s; 0: a hand's own stab). Not saved: a frame's.
struct FallBlow
{
	int player = 0;
	float hand = 0.0f;
	int host = 0;
	float time = -1.0f;
	float momentum = 0.0f;
};
constexpr float fallBlowKeep = 0.5f; // s a blow's momentum is kept for a stick tried late (vr_embed_touch_wait is 0.12)
constexpr float collapseHiltLever = 16.0f; // units: the hilt back from where it went in, for "away from the hilt"
// The hosts going down under a fall's stab (collapseUnder) and until when: a hand's hold on the blade puts no force on
// him meanwhile (VR_Embed_Spring: collapsing). Not saved: a second's.
struct Collapse
{
	int host = 0;
	float until = -1.0f;
};
constexpr int collapseSlots = 8;
struct Falls
{
	FallBlow blow;
	float stagger = 0.0f;
	Collapse hosts[collapseSlots] {};
};
qvr::seat::SharedWorld<Falls, qvr::seat::Replication::Authoritative> falls {"embedhold"};

// `h` is going down under a fall's stab now (vr_embed_fall_collapse_time): a hand's hold on its blade puts no force on
// him meanwhile (VR_Embed_Spring), and his fall turning the blade is no yank.
bool collapsing (const Ent h)
{
	QCPP_VM ();
	for (const Collapse& c : falls.get ().hosts)
	{
		if (c.host == h.ofs () && G->time < c.until)
			return true;
	}
	return false;
}

// fallstick (6): `h` was taken down by a fall's stab (this map: its collapse began by now), its window over or not:
// his weight holds against the pull back out (weightHolds). Forgotten once 8 later collapses took its slot.
bool felledByFall (const Ent h)
{
	QCPP_VM ();
	const float window = qbi::max_ (0.0f, qvr::vr_embed_fall_collapse_time.value);
	for (const Collapse& c : falls.get ().hosts)
	{
		if (c.host == h.ofs () && c.until - window <= G->time)
			return true;
	}
	return false;
}

// The momentum (m/s) the blow player `p`'s hand `xHand` stabs `m` with now landed by (0: none, a hand's own).
float fallMomentum (const Ent p, const float xHand, const Ent m)
{
	QCPP_VM ();
	const FallBlow& f = falls.get ().blow;
	return f.player == p.ofs () && f.hand == xHand && f.host == m.ofs () && G->time >= f.time && G->time - f.time <= fallBlowKeep
	           ? f.momentum
	           : 0.0f;
}

// `m` going down under a fall's stab from now: for vr_embed_fall_collapse_time the hold puts no force on him, and the
// blade stuck in him meets the floor (its capsule: vr_embed_blade_collide 2, box3d::ragdollBladeWindow).
void noteCollapse (const Ent m)
{
	QCPP_VM ();
	Collapse* slot = &falls.get ().hosts[0];
	for (Collapse& c : falls.get ().hosts)
	{
		if (c.host == m.ofs () || c.until < slot->until)
			slot = &c; // (his own, else the oldest)
		if (c.host == m.ofs ())
			break;
	}
	const float window = qbi::max_ (0.0f, qvr::vr_embed_fall_collapse_time.value);
	*slot = Collapse {m.ofs (), G->time + window};
	qvr::box3d::ragdollBladeWindow (NUM_FOR_EDICT (m.ed ()), window);
}

// fallstick (4): the way a fall's stab into `m` by blade `e` (blow `xDir`) knocks him over: away from the hilt
// (vr_embed_fall_collapse_away; else along the blow), so he lands on his back or side with the hilt up.
glm::vec3 collapseWay (const Ent e, const Ent m, const glm::vec3 xDir)
{
	QCPP_VM ();
	glm::vec3 blow = xDir;
	blow.z = 0.0f;
	const glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	glm::vec3 lean = E (e)->vr_stick_dir;
	lean.z = 0.0f;
	glm::vec3 away = mid - E (e)->origin + lean * collapseHiltLever; // (from the hilt to his middle, and its lean's way)
	away.z = 0.0f;
	const float bias = qbi::max_ (0.0f, qbi::min_ (1.0f, qvr::vr_embed_fall_collapse_away.value));
	glm::vec3 way = (qbi::vlen (away) > 0.5f ? qbi::normalize (away) * bias : glm::vec3 (0.0f)) +
	                (qbi::vlen (blow) > 0.01f ? qbi::normalize (blow) * (1.0f - bias) : glm::vec3 (0.0f));
	if (qbi::vlen (way) < 0.01f)
	{
		const float yaw = E (m)->angles.y * (3.14159265f / 180.0f); // (straight down onto him, no lean: onto his back)
		way = glm::vec3 (-za::cos (yaw), -za::sin (yaw), 0.0f);
	}
	return qbi::normalize (way);
}

// The collapse's push on `m`, knocked down now, along `way` (vr_embed_fall_collapse_push, more with the momentum, at most
// twice), and its window (noteCollapse).
void collapsePush (const Ent m, const glm::vec3 way, const float momentum)
{
	QCPP_VM ();
	const float least = qbi::max_ (0.1f, qvr::vr_embed_fall_collapse_speed.value);
	const float push = qbi::max_ (0.0f, qvr::vr_embed_fall_collapse_push.value) * qbi::min_ (2.0f, momentum / least);
	bi::ragdollshovetopple (m, way, push, 0.0f, 0.0f); // (down where he stands: not carried)
	m.set (&qfields::vr_kd_dir, way);
	noteCollapse (m);
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
		bi::dprint (bi::sprintf (Str::engine ("embedhold: a fall's stab at %.1f m/s takes %s down at once, away from the "
		                                      "hilt along %v, push %.2f\n"),
		                         momentum,
		                         E (m)->classname.bits (),
		                         way,
		                         push));
}

// fallstick (5): a fall's stab (momentum at least vr_embed_fall_collapse_speed) sticking in `m` already down (the
// blow's own damage knocked him down a frame before the stick: sv_random_seed 3) goes down with him the same: the hold
// puts no force on him meanwhile, as collapseUnder's. fallstick (6): and the same push away from the hilt (his own
// knockdown's way could take him onto you and the blade).
bool collapseAlreadyDown (const Ent e, const Ent m, const glm::vec3 xDir, const float momentum)
{
	QCPP_VM ();
	if (qvr::vr_embed_fall_collapse.value == 0.0f || momentum < qbi::max_ (0.1f, qvr::vr_embed_fall_collapse_speed.value) ||
	    E (m)->health <= 0.0f || E (m)->vr_knockdown == 0.0f)
		return false;
	collapsePush (m, collapseWay (e, m, xDir), momentum);
	return true;
}

// fallstick (4) (his decision 2026-12-05, "Collapse at once"): a stab by a fall (momentum at least
// vr_embed_fall_collapse_speed) that sticks in `m` without killing him knocks him straight down under your weight: no
// stagger upright with the hilt overhead. He goes over at once (a shove's topple about his feet, not carried), away from
// the hilt (collapseWay) so he lands on his back or side with the hilt up, in reach of a crouching hand (collapsePush).
// False: not taken (off, too slow, no room, no ragdoll): the stagger as before.
bool collapseUnder (const Ent e, const Ent m, const glm::vec3 xDir, const float momentum)
{
	QCPP_VM ();
	if (qvr::vr_embed_fall_collapse.value == 0.0f || momentum < qbi::max_ (0.1f, qvr::vr_embed_fall_collapse_speed.value))
		return false;
	const glm::vec3 way = collapseWay (e, m, xDir);
	if (!qc::VR_Knockdown_MakeRoom (m) || !qc::VR_Knockdown_Start (m))
		return false;
	collapsePush (m, way, momentum);
	return true;
}

// meleedisarm (MELEE_AUDIT_1211.md part 2): the arm's-reach let-go of a hand that took the blade at `takenAt` (its stick)
// gives the blade back to the hand rather than leaving it in the body when it comes within vr_embed_followthrough_time
// of the stick (vr_embed_keepblade 1): that is the blow's follow-through carrying the hand on, or the struck body
// staggering off, not the player leaving it there. Later (walking away from it) it still lets go, as before.
bool followThrough (const float takenAt)
{
	QCPP_VM ();
	const float window = qvr::vr_embed_followthrough_time.value;
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick))
		bi::dprint (Str::engine (
		    va ("embedhold: the arm ran out %.2f s after the hand took it (a follow-through: within %.2f s)\n",
		        static_cast<double> (G->time - takenAt),
		        static_cast<double> (window))));
	return qvr::vr_embed_keepblade.value != 0.0f && window > 0.0f && G->time - takenAt <= window;
}
} // namespace

namespace qc
{

// vr_embedhold.qc:122
float VR_Embed_PropHost (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_PropHost);
	float t0 = qbi::cvar_hget (G->cvarh_vr_embed_props);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Crate_Is (m);
	}
	return t0 && F (OFS_RETURN) && (E (m)->carry_player == G->world) && (E (m)->solid == qk::SOLID_BBOX);
}

// vr_embedhold.qc:128
float VR_Embed_InProp (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_InProp);
	return E (e)->vr_stick_kind == qk::AXESTICK_PROP && qbi::cvar_hget (G->cvarh_vr_embed_props) &&
	       qc::VR_Crate_Is (E (e)->vr_stick_ent);
}

// vr_embedhold.qc:148
float VR_Embed_Bit (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Bit);
	float ternary;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_embedhold.qc:153
float VR_Embed_Held (Ent e)
{
	const FnFrame frame (fnum::VR_Embed_Held);
	return E (e)->vr_hold_hands != 0.0f;
}

// vr_embedhold.qc:159
float VR_Embed_HeldBy (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HeldBy);
	int t1 = I (77503); // (read before written on a path: the VM's slot)
	if (e.ed ()->free) // (player11: removed, its fields still read as they were: held by nobody)
		return 0.0f;
	float t0 = e != G->world;
	if (QI (t0))
	{
		t1 = QI (E (e)->vr_hold_player == xPlayer);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (e)->vr_hold_hands);
		t1 = QI ((float)((int)QF (t1) & (int)qc::VR_Embed_Bit (xHand)));
	}
	return t0 && QF (t1) && qc::VR_AxeStick_IsStuck (e);
}

// vr_embedhold.qc:165
float VR_Embed_HandMayStrike (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandMayStrike);
	float ternary;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = E (p)->vr_embed_quiet_main;
	}
	else
	{
		ternary = E (p)->vr_embed_quiet_off;
	}
	return G->time >= ternary;
}

// vr_embedhold.qc:172
glm::vec3 VR_Embed_HandPos (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandPos);
	glm::vec3 ternary;
	if (!QI (qc::VR_FlatPlay (p)))
	{
		return (E (p)->handpos * float (xHand != qk::cVR_OffHand)) + (E (p)->offhandpos * float (xHand == qk::cVR_OffHand));
	}
	glm::vec3 v3 = E (p)->origin;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = E (e)->vr_hold_flatrel_main;
	}
	else
	{
		ternary = E (e)->vr_hold_flatrel_off;
	}
	return (v3 + ternary) - (E (e)->vr_stick_dir * E (e)->vr_hold_flatr);
}

// vr_embedhold.qc:182
float VR_Embed_FlatFire (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatFire);
	float bits = 0.0f;
	// if((e.vr_hold_hands & 1) && VRGetEntFireButtonPressed(p, cVR_OffHand))
	if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) && (E (p)->button0 * 0.0f) + E (p)->button3)
	{
		bits = (float)((int)bits | (int)1.0f);
	}
	// if((e.vr_hold_hands & 2) && VRGetEntFireButtonPressed(p, cVR_MainHand))
	if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) && E (p)->button0 + (E (p)->button3 * 0.0f))
	{
		bits = (float)((int)bits | (int)2.0f);
	}
	return bits;
}

// vr_embedhold.qc:199
void VR_Embed_FlatPull (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatPull);
	float t0, t1;
	float fire = qc::VR_Embed_FlatFire (e, p);
	float fresh = (float)((int)fire & (int)(-1.0f - E (e)->vr_hold_flatfire));
	if (qc::VR_PropFire_Capable (e) != 0.0f)
	{
		if (fresh != 0.0f)
		{
			t0 = (float)((int)fresh & (int)2.0f);
			t1 = (t0 != 0.0f) && (G->time < E (p)->attack_finished);
			float cycling = (t0 && t1) || ((float)((int)fresh & (int)1.0f) && (G->time < E (p)->offhand_attack_finished));
			e.set (&qfields::vr_hold_flatpress, cycling != 0.0f ? 0.0f : G->time);
		}
		t1 = -1.0f - fire;
		float released = (float)((int)E (e)->vr_hold_flatfire & (int)t1);
		t0 = released && (E (e)->vr_hold_flatpress > 0.0f);
		if (QI (t0))
		{
			t1 = G->time - E (e)->vr_hold_flatpress;
			t1 = t1 <= qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_flat_embed_fire_tap));
		}
		float tapped = t0 && t1 && (E (e)->vr_pfire_shot < (E (e)->vr_hold_flatpress - (G->frametime * 1.5f)));
		fresh = tapped != 0.0f ? released : 0.0f;
	}
	e.set (&qfields::vr_hold_flatfire, fire);
	float dist = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_embed_pull));
	float tp = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_flat_embed_pull_time));
	float th = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_embed_pull_hold));
	if ((fresh && !E (e)->vr_hold_flatt) && (dist > 0.0f))
	{
		e.set (&qfields::vr_hold_flatt, G->time);
		e.set (&qfields::vr_hold_flatslide0, E (e)->vr_stick_slide);
		e.set (&qfields::vr_hold_flatback, -1.0f);
		e.set (&qfields::vr_hold_flatpulls, E (e)->vr_hold_flatpulls + 1.0f);
		if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::embedhold_flat_pull_g_on_s,
			                         E (e)->vr_hold_flatpulls,
			                         E (e)->netname.bits (),
			                         E (e)->vr_stick_depth + E (e)->vr_stick_slide));
		}
		qc::VR_Embed_Say (Str (QI (
		    bi::sprintf (qstr::flat_pull_g_1f_units_in, E (e)->vr_hold_flatpulls, E (e)->vr_stick_depth + E (e)->vr_stick_slide)
		        .bits ())));
	}
	if (!QI (E (e)->vr_hold_flatt))
	{
		e.set (&qfields::vr_hold_flatr, 0.0f);
		return;
	}
	float t = G->time - E (e)->vr_hold_flatt;
	if (t < tp)
	{
		e.set (&qfields::vr_hold_flatr, (dist * t) / tp);
		return;
	}
	if (t < (tp + th))
	{
		e.set (&qfields::vr_hold_flatr, dist);
		return;
	}
	if (E (e)->vr_hold_flatback < 0.0f)
	{
		glm::vec3 out = E (e)->vr_stick_dir * qbi::min_ (0.0f, E (e)->vr_stick_slide - E (e)->vr_hold_flatslide0);
		e.set (&qfields::vr_hold_flatrel_off, E (e)->vr_hold_flatrel_off + out);
		e.set (&qfields::vr_hold_flatrel_main, E (e)->vr_hold_flatrel_main + out);
		e.set (&qfields::vr_hold_flatback,
		       qbi::max_ (0.0f, dist + qbi::min_ (0.0f, E (e)->vr_stick_slide - E (e)->vr_hold_flatslide0)));
	}
	float back = ((t - tp) - th) / tp;
	if (back >= 1.0f)
	{
		e.set (&qfields::vr_hold_flatt, 0.0f);
		e.set (&qfields::vr_hold_flatr, 0.0f);
		return;
	}
	e.set (&qfields::vr_hold_flatr, E (e)->vr_hold_flatback * (1.0f - back));
}

// vr_embedhold.qc:280
float VR_Embed_FlatGap (Ent e, Ent p, float xHand, float xIn, glm::vec3 xWent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatGap);
	float gap = xHand == qk::cVR_MainHand ? E (p)->vr_embed_armpast.y : E (p)->vr_embed_armpast.x;
	glm::vec3 seen = xHand == qk::cVR_MainHand ? E (p)->vr_embed_armseenmain : E (p)->vr_embed_armseenoff;
	if ((!G->vr_embed_fgarmed) || qveq (seen, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return gap;
	}
	glm::vec3 step = (E (p)->origin + E (p)->view_ofs) - G->vr_embed_fgroot;
	glm::vec3 eyeNext = E (p)->vr_embed_armeye + step;
	glm::vec3 next = (E (e)->origin + xWent) + (E (e)->vr_stick_dir * xIn);
	float t0 = qbi::vlen (next - eyeNext);
	t0 = t0 - qbi::vlen (seen - E (p)->vr_embed_armeye);
	float more = t0 / (0.00999999978f * qc::VRMetersToUnits ());
	if ((qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 4.0f) && (xIn == 0.0f))
	{
		bi::dprint (bi::sprintf (qstr::embedhold_flat_gap_hand_g_1f,
		                         xHand,
		                         gap,
		                         more,
		                         qbi::vlen (next - seen),
		                         qbi::vlen (eyeNext - E (p)->vr_embed_armeye)));
	}
	return gap + more;
}

// vr_embedhold.qc:301
void VR_Embed_SetG0 (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_SetG0);
	if (qc::VR_FlatPlay (p) != 0.0f)
	{
		glm::vec3 rel = E (e)->origin - E (p)->origin;
		if (xHand == qk::cVR_MainHand)
		{
			e.set (&qfields::vr_hold_flatrel_main, rel);
		}
		else
		{
			e.set (&qfields::vr_hold_flatrel_off, rel);
		}
		e.set (&qfields::vr_hold_flatt, 0.0f);
		e.set (&qfields::vr_hold_flatr, 0.0f);
	}
	glm::vec3 at = qc::VR_Embed_HandPos (e, p, xHand);
	float from = qbi::max_ (qbi::vlen (at - E (e)->vr_stick_at), qbi::vlen (E (e)->origin - E (e)->vr_stick_at)) +
	             E (e)->vr_stick_slide;
	if (xHand == qk::cVR_MainHand)
	{
		e.set (&qfields::vr_hold_distmain, from);
		e.set (&qfields::vr_hold_lastmain, at);
	}
	else
	{
		e.set (&qfields::vr_hold_distoff, from);
		e.set (&qfields::vr_hold_lastoff, at);
	}
	e.set (&qfields::vr_hold_lastwound, E (e)->vr_stick_at);
	e.set (&qfields::vr_hold_lastorg, E (p)->origin);
	e.set (&qfields::vr_hold_lasthost, E (E (e)->vr_stick_ent)->origin);
	float t90 = qc::VR_Embed_Bit (xHand);
	if (t90 == E (e)->vr_hold_handle)
	{
		// (the leeway turns it from here: vr_axestick.cpp place)
		e.set (&qfields::vr_hold_rot0,
		       (E (p)->handrot * float (xHand != qk::cVR_OffHand)) + (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)));
		glm::vec3 gap = at - E (e)->origin;
		e.set (&qfields::vr_hold_err, qdot (gap, E (e)->vr_stick_dir));
		e.set (&qfields::vr_hold_off, gap - (E (e)->vr_stick_dir * E (e)->vr_hold_err));
		e.set (&qfields::vr_hold_slack, E (e)->vr_hold_err);
		e.set (&qfields::vr_hold_offslack, qbi::vlen (E (e)->vr_hold_off));
		if (qc::VR_Embed_InProp (e) != 0.0f)
		{
			// (the crate's pull takes its hold again: VR_Embed_PropSpring)
			e.set (&qfields::vr_hold_propon, 0.0f);
			e.set (&qfields::vr_hold_axial, 0.0f);
			bi::embedprophold (E (e)->vr_stick_ent,
			                   p,
			                   xHand,
			                   glm::vec3 (0.0f, 0.0f, 0.0f),
			                   glm::vec3 (0.0f, 0.0f, 0.0f),
			                   glm::vec3 (0.0f, 0.0f, 0.0f),
			                   -1.0f,
			                   0.0f);
		}
	}
}

// vr_embedhold.qc:355
void VR_Embed_Haptic (Ent p, float xHand, float xFor, float xFreq, float xAmp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Haptic);
	const SelfScope selfScope (p);
	bi::haptic (xHand, 0.0f, xFor, xFreq, xAmp);
}

// vr_embedhold.qc:364
void VR_Embed_TakeHand (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_TakeHand);
	float ternary;
	qc::VR_Hand_Busy (xPlayer, xHand, qk::VR_HOLD_EMBED, e, qstr::embedded_blade);
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_kind_main;
	}
	if (ternary != qk::VR_HOLD_EMBED)
	{
		return;
	}
	float bit = qc::VR_Embed_Bit (xHand);
	e.set (&qfields::vr_hold_player, xPlayer);
	e.set (&qfields::vr_hold_hands, (float)((int)E (e)->vr_hold_hands | (int)bit));
	if (!QI (E (e)->vr_hold_handle))
	{
		e.set (&qfields::vr_hold_handle, bit);
	}
	// (a hand taking a stuck gun takes its handle, VR_RevGrip_Embed; VR_Embed_Try marks a blow's hand that held it off its grip)
	e.set (&qfields::vr_hold_offgrip, (float)((int)E (e)->vr_hold_offgrip & ~(int)bit));
	e.set (&qfields::vr_hold_last, G->time);
	// (a fire button still held from the blow is no pull: a fresh press is)
	e.set (&qfields::vr_hold_flatfire, qc::VR_Embed_FlatFire (e, xPlayer));
	// (nor its let-go a tap: embedfire)
	e.set (&qfields::vr_hold_flatpress, 0.0f);
	e.set (&qfields::vr_hold_tugv, 0.0f);
	e.set (&qfields::vr_hold_carried, 0.0f);
	e.set (&qfields::vr_hold_carrying, 0.0f);
	if (xHand == qk::cVR_MainHand)
	{
		e.set (&qfields::vr_hold_gapmain, 1000000.0f);
		QSETF (e, fld::vr_hold_gapat_y, 251120, G->time);
	}
	else
	{
		e.set (&qfields::vr_hold_gapoff, 1000000.0f);
		QSETF (e, fld::vr_hold_gapat_x, 251125, G->time);
	}
	qc::VR_Embed_SetG0 (e, xPlayer, xHand);
	float st = qk::VR_EMBED_ST_RELEASE;
	if ((!(((!(!((float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING)))) * (xHand != qk::cVR_OffHand)) +
	       ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))) ||
	     (bi::clientpref (xPlayer, G->cvarh_vr_weapon_grip_mode) == 1.0f)) ||
	    G->vr_grip_sticky_test)
	{
		st = 0.0f;
	}
	if (xHand == qk::cVR_MainHand)
	{
		e.set (&qfields::vr_hold_stmain, st);
	}
	else
	{
		e.set (&qfields::vr_hold_stoff, st);
	}
	qc::VR_Embed_Haptic (xPlayer, xHand, 0.0799999982f, 50.0f, 0.600000024f);
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::embedhold_s_held_by_hand_g,
		                         E (e)->netname.bits (),
		                         xHand,
		                         E (e)->vr_stick_depth + E (e)->vr_stick_slide,
		                         E (e)->vr_stick_dir));
	}
}

// vr_embedhold.qc:421
float VR_Embed_FireMargin (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FireMargin);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0 = E (e)->vr_pfire_shot <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->time - E (e)->vr_pfire_shot;
		t1 = t1 > qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_fire_hold_time));
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_fire_letgo));
}

// vr_embedhold.qc:431
void VR_Embed_DropHand (Ent e, float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_DropHand);
	float bit = qc::VR_Embed_Bit (xHand);
	if (!QI ((float)((int)E (e)->vr_hold_hands & (int)bit)))
	{
		return;
	}
	int p = E (e)->vr_hold_player.ofs ();
	if ((p != G->world.ofs ()) && (E (e)->vr_stick_ent != G->world))
	{
		// (its spring, if this hand's: VR_Embed_Spring)
		qc::ragdolltug (E (e)->vr_stick_ent, Ent (p), xHand, 4.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		// (and a crate's hold: VR_Embed_PropSpring)
		bi::embedprophold (E (e)->vr_stick_ent,
		                   Ent (p),
		                   xHand,
		                   glm::vec3 (0.0f, 0.0f, 0.0f),
		                   glm::vec3 (0.0f, 0.0f, 0.0f),
		                   glm::vec3 (0.0f, 0.0f, 0.0f),
		                   -1.0f,
		                   0.0f);
	}
	e.set (&qfields::vr_hold_hands, E (e)->vr_hold_hands - bit);
	e.set (&qfields::vr_hold_offgrip, (float)((int)E (e)->vr_hold_offgrip & ~(int)bit));
	if (E (e)->vr_hold_handle == bit)
	{
		// (the other's, if it is on it; it holds on where it is)
		e.set (&qfields::vr_hold_handle, E (e)->vr_hold_hands);
	}
	if (!QI (E (e)->vr_hold_hands))
	{
		e.set (&qfields::vr_hold_player, G->world);
		e.set (&qfields::vr_stick_goal, 0.0f);
		e.set (&qfields::vr_hold_tether, 0.0f);
		e.set (&qfields::vr_stick_shake, 0.0f);
	}
	if (p != G->world.ofs ())
	{
		qc::VR_Hand_Unbusy (Ent (p), xHand, qk::VR_HOLD_EMBED, xWhy);
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::embedhold_hand_g_off_s_s, xHand, E (e)->netname.bits (), xWhy));
	}
}

// vr_embedhold.qc:467
void VR_Embed_DropHands (Ent e, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_DropHands);
	qc::VR_Embed_DropHand (e, qk::cVR_OffHand, xWhy);
	qc::VR_Embed_DropHand (e, qk::cVR_MainHand, xWhy);
}

// vr_embedhold.qc:475
void VR_Embed_Free (Ent e, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Free);
	int p = E (e)->vr_hold_player.ofs ();
	float hand = (E (e)->vr_hold_handle != 0.0f ? E (e)->vr_hold_handle : E (e)->vr_hold_hands) == 2.0f
	                 ? qk::cVR_MainHand
	                 : qk::cVR_OffHand;
	int host = E (e)->vr_stick_ent.ofs ();
	glm::vec3 dir = E (e)->vr_stick_dir;
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::embedhold_s_comes_free_s_hand,
		                         E (e)->netname.bits (),
		                         xWhy,
		                         hand,
		                         E (e)->vr_stick_depth + E (e)->vr_stick_slide));
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f)
	{
		bi::embedsay (bi::sprintf (qstr::came_out_s_1f_units_in, xWhy, E (e)->vr_stick_depth + E (e)->vr_stick_slide));
	}
	// wpnstate (his VR note vrtesthall_2026-12-02_17-36-33): a hand that held it off its grip when it went in takes it
	// back where it holds it (weapongrabspot: carried), not by its handle (propbayonet's open item).
	const bool offGrip = ((int)E (e)->vr_hold_offgrip & (int)qc::VR_Embed_Bit (hand)) != 0;
	qc::VR_Embed_DropHands (e, xWhy);
	if (e.ed ()->free) // (player11: removed meanwhile: nothing to put in the hand, else it was there twice)
		return;
	if ((QCPP_SNE (E (p)->classname, qstr::player) || (E (p)->health <= 0.0f)) ||
	    !qc::VR_Hand_Free (Ent (p), hand, qk::VR_HANDFREE_LOCKED))
	{
		qc::VR_AxeStick_TakeOut (e, xWhy);
		return;
	}
	int was = G->self.ofs ();
	if (ZA_STRCMP (E (e)->classname.c_str (), "thrown_weapon"))
	{
		// sysauditB: a carried blade that went in (the loose bayonet: VR_Embed_Try's) comes out carried again, as it
		// went in; the blow's marks below as a weapon's
		qc::VR_AxeStick_TakeOut (e, xWhy);
		const float quiet = G->vr_carry_quiet;
		G->vr_carry_quiet = 1.0f;
		qc::VR_Carry_Start (Ent (p), hand, e);
		G->vr_carry_quiet = quiet;
	}
	else
	{
		e.set (&qfields::vr_grab_by_handle, offGrip ? 0.0f : 1.0f);
		// (the grip it was held by: upright or reversed, vr_revgrip.qc)
		G->revgripKeep = 1.0f;
		// (it leaves self the player)
		float t0 = QF (qc::VRGetEntWeaponPtr (p, hand));
		qc::wpnthrow_handtouch_impl (hand, e.ofs (), p, QI (t0), QI (QF (qc::VRGetEntWeaponFlagsPtr (p, hand))));
		G->revgripKeep = 0.0f;
	}
	G->self = Ent (p);
	int b = qc::VR_Blow (game::self (), hand).ofs ();
	qc::VRSetMeleeHitSoundPlayed (game::self (), hand, 1.0f);
	Ent (b).set (&qfields::mh_hit_time, qc::VR_PlayerTime ());
	QSETF (b, fld::mh_hit_touch, 251375, E (b)->mh_hit_time);
	Ent (b).set (&qfields::mh_hit_ent, Ent (host));
	Ent (b).set (&qfields::mh_hit_dir, dir * -1.0f);
	if (host != G->world.ofs () && !qc::VR_Melee_HitHas (Ent (b), Ent (host)))
	{
		qc::VR_Melee_HitAdd (Ent (b), Ent (host), 0.0f);
	}
	if (hand == qk::cVR_MainHand)
	{
		Ent (p).set (&qfields::vr_embed_quiet_main, G->time + qk::VR_EMBED_QUIET);
	}
	else
	{
		Ent (p).set (&qfields::vr_embed_quiet_off, G->time + qk::VR_EMBED_QUIET);
		// (`e` is gone)
	}
	G->self = Ent (was == e.ofs () ? p : was);
}

// vr_embedhold.qc:525
float VR_Embed_Grip (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Grip);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float t0 = !qc::VR_AxeStick_IsStuck (e);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_embed);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qc::VR_AxeStick_InMonster (e);
		if (!(t1 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Embed_InProp (e);
		}
		t1 = !(t1 || F (OFS_RETURN));
	}
	if ((t0 || t1) || qc::VR_AxeStick_Tugging (e) || (E (e)->vr_hold_player != G->world && E (e)->vr_hold_player != xPlayer))
	{
		return 0.0f;
	}
	// (its handle taken upright or reversed, by its blade's way: vr_revgrip.qc)
	qc::VR_RevGrip_Embed (e, xPlayer, xHand);
	qc::VR_Embed_TakeHand (e, xPlayer, xHand);
	// holdpoint (his VR notes vrtesthall_2026-12-03_01-17-21 to 01-19-11): a hand gripping it away from its handle (beyond
	// vr_weapon_grab_anywhere_min: the leniency a weapon lying about is taken by its handle with) holds it where it grips
	// it, as one that stabbed it in held off its grip (vr_hold_offgrip: the view's pin stays there, VR_Embed_Free carries
	// it there once out); it pulls by the same rules (the hold's geometry is the hand's own, VR_Embed_SetG0). VR only:
	// flat play's hands are put on its handle.
	if ((xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main) == 11.0f &&
	    !qc::VR_FlatPlay (xPlayer) &&
	    !qvr::physics::handAtWeaponHandle (e.ed (), xPlayer.ed (), xHand == qk::cVR_OffHand ? 0 : 1))
	{
		e.set (&qfields::vr_hold_offgrip, (float)((int)E (e)->vr_hold_offgrip | (int)qc::VR_Embed_Bit (xHand)));
	}
	return (xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main) == qk::VR_HOLD_EMBED;
}

// vr_embedhold.qc:538
float VR_Embed_HandOpen (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandOpen);
	float ternary;
	float grabbing = ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) *
	                  (xHand != qk::cVR_OffHand)) +
	                 ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) *
	                  (xHand == qk::cVR_OffHand));
	if (xHand == qk::cVR_MainHand)
	{
		ternary = E (e)->vr_hold_stmain;
	}
	else
	{
		ternary = E (e)->vr_hold_stoff;
	}
	float st = ternary;
	float next = st;
	if (st == qk::VR_EMBED_ST_RELEASE)
	{
		return !grabbing;
	}
	if ((st == 0.0f) && (!grabbing))
	{
		next = 1.0f;
	}
	else if ((st == 1.0f) && grabbing)
	{
		next = 2.0f;
	}
	else if ((st == 2.0f) && (!grabbing))
	{
		return 1.0f;
	}
	if (xHand == qk::cVR_MainHand)
	{
		e.set (&qfields::vr_hold_stmain, next);
		return 0.0f;
	}
	e.set (&qfields::vr_hold_stoff, next);
	return 0.0f;
}

// vr_embedhold.qc:571
void VR_Embed_HandFrame (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandFrame);
	float t0 = E (e)->vr_hold_hands;
	if (!((float)((int)t0 & (int)qc::VR_Embed_Bit (xHand))))
	{
		return;
	}
	if ((xHand == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main) != qk::VR_HOLD_EMBED ||
	    !(((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		qc::VR_Embed_DropHand (e, xHand, qstr::the_hand_has_something_else);
		return;
	}
	// (flat play: H lets go, VR_Forcegrab_FlatDropHand)
	if (!qc::VR_FlatPlay (p) && qc::VR_Embed_HandOpen (e, p, xHand))
	{
		qc::VR_Embed_DropHand (e, xHand, qstr::let_go);
	}
}

// vr_embedhold.qc:588
void VR_Embed_Say (Str xText)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Say);
	if (qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f)
	{
		bi::embedsay (xText);
	}
}

// vr_embedhold.qc:596
Str VR_Embed_Why (Str xWhy, float xValue, float xLimit, Str xUnit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Why);
	if (qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f)
	{
		float t0 = bi::sprintf (qstr::s_1f_of_1f_s, xWhy, xValue, xLimit, xUnit).bits ();
		return Str (QI (t0));
	}
	return xWhy;
}

// vr_embedhold.qc:602
float VR_Embed_Stick (Ent e, float xIn, float xCorpse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Stick);
	float ternary;
	if (E (e)->vr_stick_embed == qk::AXESTICK_POINT)
	{
		float t0 = qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_stick);
		ternary = t0 + ((qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_stick_deep) -
		                 qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_stick)) *
		                xIn);
	}
	else
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_stick);
	}
	float s = ternary;
	return qbi::max_ (0.0f, s) *
	       (xCorpse != 0.0f ? qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_hold_corpse)) : 1.0f);
}

// vr_embedhold.qc:611
float VR_Embed_Rate (Ent e, float xIn, float xCorpse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Rate);
	float ternary;
	if (E (e)->vr_stick_embed == qk::AXESTICK_POINT)
	{
		float t0 = qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_rate);
		ternary = t0 + ((qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_rate_deep) -
		                 qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_rate)) *
		                xIn);
	}
	else
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_rate);
	}
	float r = ternary;
	return qbi::max_ (1.0f, r) /
	       (xCorpse != 0.0f ? qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_hold_corpse)) : 1.0f);
}

// vr_embedhold.qc:620
float VR_Embed_InShare (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_InShare);
	if (E (e)->vr_stick_embed != qk::AXESTICK_POINT)
	{
		return 0.0f;
	}
	float most = (qbi::max_ (1.0f, E (e)->vr_stick_bladelen) *
	              qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_most))) *
	             0.00999999978f;
	return qbi::max_ (0.0f, qbi::min_ (1.0f, (E (e)->vr_stick_depth + E (e)->vr_stick_slide) / qbi::max_ (1.0f, most)));
}

// vr_embedhold.qc:635
float VR_Embed_Skewer (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Skewer);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	// if(m == world || (m.flags & (FL_FLY | FL_SWIM)) || (VR_IsDummy(m) && cvar_hget(cvarh_vr_dummy_anchored)))
	bool t0 = m == G->world;
	if (!t0)
	{
		t1 = (float)((int)E (m)->flags & (int)3.0f);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = qc::VR_IsDummy (m);
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_anchored);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	bi::monstergroupget (m, qk::MGP_SKEWER);
	return qbi::max_ (0.0f, qbi::min_ (1.0f, F (OFS_RETURN)));
}

// vr_embedhold.qc:645
float VR_Embed_Light (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Light);
	float s = qc::VR_Embed_Skewer (m);
	return (s > 0.0f) && (s >= qbi::cvar_hget (G->cvarh_vr_embed_light_hold));
}

// vr_embedhold.qc:653
float VR_Embed_DepthShare (Ent e, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_DepthShare);
	if (E (e)->vr_stick_embed == qk::AXESTICK_POINT)
	{
		float in = qbi::max_ (E (e)->vr_stick_goal, E (e)->vr_stick_depth + E (e)->vr_stick_slide);
		return qbi::max_ (0.0f,
		                  qbi::min_ (1.0f,
		                             in / ((qbi::max_ (1.0f, E (e)->vr_stick_bladelen) *
		                                    qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_sword_depth_max))) *
		                                   0.00999999978f)));
	}
	return qbi::max_ (0.5f,
	                  qbi::min_ (1.0f,
	                             xSpeed / qbi::max_ (0.100000001f, 2.0f * qbi::cvar_hget (G->cvarh_vr_embed_swing_speed))));
}

// vr_embedhold.qc:666
void VR_Embed_Stagger (Ent e, Ent m, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Stagger);
	float point = E (e)->vr_stick_embed == qk::AXESTICK_POINT;
	float least = point != 0.0f ? qbi::cvar_hget (G->cvarh_vr_embed_stagger_sword_speed)
	                            : qbi::cvar_hget (G->cvarh_vr_embed_stagger_axe_speed);
	float how = point != 0.0f ? qbi::cvar_hget (G->cvarh_vr_embed_stagger_sword)
	                          : qbi::cvar_hget (G->cvarh_vr_embed_stagger_axe);
	float skewer = qc::VR_Embed_Skewer (m);
	float alive = ((E (m)->health > 0.0f) && !E (m)->vr_knockdown && !E (m)->vr_corpse && !E (m)->vr_corpse_dying &&
	               (float)((int)E (m)->flags & (int)qk::FL_MONSTER)) &&
	              E (m)->solid != qk::SOLID_BSP;
	if ((!alive) || (skewer <= 0.0f) || (xSpeed < least) || (how <= 0.0f))
	{
		collapseAlreadyDown (e, m, xDir, falls.get ().stagger); // fallstick (5): down already, the hold still yields to his weight
		qc::VR_Embed_Say (Str (QI (
		    bi::sprintf (qstr::no_stagger_of_s_1f_m, E (m)->classname.bits (), xSpeed, least, skewer, alive).bits ())));
		return;
	}
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_stagger_shallow);
	float low = qbi::max_ (0.0f, qbi::min_ (1.0f, F (OFS_RETURN)));
	float t0 = 1.0f - low;
	float deep = low + (t0 * qc::VR_Embed_DepthShare (e, xSpeed));
	float hands = E (e)->vr_hold_hands == 3.0f ? qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_stagger_twohand)) : 1.0f;
	float hold = ((how * skewer) * deep) * hands;
	float amount = ((qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_stagger_amount)) * skewer) * deep) * hands;
	t0 = E (m)->vr_kd_chance_h;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::canragdoll (m);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::ragdollcanstagger (m);
	}
	float ragdoll = t0 && F (OFS_RETURN);
	float did = 0.0f;
	G->vr_embed_last_hold = hold;
	G->vr_embed_last_amount = amount;
	if (ragdoll != 0.0f && collapseUnder (e, m, xDir, falls.get ().stagger))
	{
		did = 1.0f; // fallstick (4): a fall's stab: down at once, no stagger
	}
	else if (ragdoll != 0.0f)
	{
		glm::vec3 flat = xDir;
		flat.z = 0.0f;
		float sure = amount < qbi::cvar_hget (G->cvarh_vr_embed_stagger_topple);
		G->vr_kd_stagger_recover = hold;
		G->vr_kd_stagger_sure = sure;
		QSETV (OFS_RETURN, qbi::normalize (flat));
		glm::vec3 v0 = QV (OFS_RETURN);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_stagger_push);
		did = qc::VR_Knockdown_Stagger (m,
		                                v0,
		                                qbi::max_ (0.0f, F (OFS_RETURN)) * qbi::min_ (2.0f, amount),
		                                sure != 0.0f ? 1.0f : qbi::max_ (0.0f, 1.0f - amount));
		G->vr_kd_stagger_recover = 0.0f;
		G->vr_kd_stagger_sure = 0.0f;
	}
	else
	{
		F (OFS_RETURN) = qbi::max_ (E (m)->nextthink, G->time + hold);
		m.set (&qfields::nextthink, F (OFS_RETURN));
	}
	bi::sprintf (qstr::s_s_s_1f_m_s,
	             E (e)->netname.bits (),
	             ragdoll != 0.0f ? (did != 0.0f ? qstr::staggers.id () : qstr::can_t_stagger.id ()) : qstr::stops.id (),
	             E (m)->classname.bits (),
	             xSpeed);
	float t1 = F (OFS_RETURN);
	bi::sprintf (qstr::n2f_s_amount_2f_skewer_2f, hold, amount, skewer, E (e)->vr_hold_hands == 3.0f ? 2.0f : 1.0f);
	int text = bi::strcat (Str (QI (t1)), Str (QI (F (OFS_RETURN)))).id ();
	qc::VR_Embed_Say (Str (text));
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::embedhold_s_nl, text));
	}
}

// vr_embedhold.qc:713
float VR_Embed_Spring (Ent e, Ent p, Ent h, float xIn, float xAxial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Spring);
	float t0;
	float skewer = qc::VR_Embed_Skewer (h);
	if (skewer <= 0.0f)
	{
		return 0.0f;
	}
	float hand = (E (e)->vr_hold_handle != 0.0f ? E (e)->vr_hold_handle : E (e)->vr_hold_hands) == 2.0f
	                 ? qk::cVR_MainHand
	                 : qk::cVR_OffHand;
	// fallstick (6): going down under a fall's stab, the hold puts no force on him: no spring at all (any taken off), so
	// the collapse's push alone decides where he goes (down, away from the hilt); the blade goes with him and the hand is
	// carried on it while the arm reaches (VR_Embed_HoldThink's reach rule). When the window ends the hold is taken
	// afresh where hand and body are then (ragdolltug 12 below: no snap back to where it was).
	if (collapsing (h))
	{
		qc::ragdolltug (h, p, hand, 4.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		e.set (&qfields::vr_hold_strain, 0.0f);
		e.set (&qfields::vr_hold_axial, 0.0f);
		return 1.0f;
	}
	float force = qbi::cvar_hget (G->cvarh_vr_embed_move_axe_force);
	if (E (e)->vr_stick_embed == qk::AXESTICK_POINT)
	{
		float a = qbi::cvar_hget (G->cvarh_vr_embed_move_sword_force);
		force = a + ((qbi::cvar_hget (G->cvarh_vr_embed_move_sword_force_deep) - a) * xIn);
	}
	float lift = qbi::cvar_hget (G->cvarh_vr_embed_move_axe_lift);
	if (E (e)->vr_stick_embed == qk::AXESTICK_POINT)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_embed_move_sword_lift);
		lift = t0 + ((qbi::cvar_hget (G->cvarh_vr_embed_move_sword_lift_deep) -
		              qbi::cvar_hget (G->cvarh_vr_embed_move_sword_lift)) *
		             xIn);
	}
	float kg = qc::ragdolltug (h, p, hand, 15.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	t0 = qbi::max_ (0.0f, force);
	float t1 = qbi::max_ (0.0f, lift) * kg;
	t1 = t1 * qbi::cvar_hget (G->cvarh_sv_gravity);
	force = t0 + (t1 / qc::VRMetersToUnits ());
	force = (force * skewer) *
	        (E (e)->vr_hold_hands == 3.0f ? qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_move_twohand)) : 1.0f);
	// (Blade Hold Strength: the player's own, all of it)
	force = force * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_strength));
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 3.0f)
	{
		// dprint(sprintf("embedspring: %s pull %.0f N now, %.0f N at most (%.0f kg), axial %.1f + %.1f\n", e.netname, ragdolltug(h, p, hand, 1), force, kg, e.vr_hold_axia
		float t90 = qc::ragdolltug (h, p, hand, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		bi::dprint (
		    bi::sprintf (qstr::embedspring_s_pull_0f_n_now, E (e)->netname.bits (), t90, force, kg, E (e)->vr_hold_axial, xAxial));
	}
	float now = qc::ragdolltug (h, p, hand, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	e.set (&qfields::vr_hold_strain, (now >= 0.0f) && (force > 0.0f) ? now / force : 0.0f);
	if (now >= 0.0f)
	{
		e.set (&qfields::vr_hold_axial, E (e)->vr_hold_axial + xAxial);
		if (E (e)->vr_hold_byhandle != 0.0f)
		{
			qc::ragdolltug (h,
			                p,
			                hand,
			                14.0f,
			                E (e)->vr_stick_dir *
			                    (0.0f - (E (e)->vr_hold_axial - (E (e)->vr_stick_slide - E (e)->vr_hold_slide0))),
			                F (OFS_PARM5),
			                F (OFS_PARM6));
			qc::ragdolltug (h, p, hand, 17.0f, E (e)->origin, F (OFS_PARM5), F (OFS_PARM6));
		}
		else
		{
			qc::ragdolltug (h, p, hand, 14.0f, E (e)->vr_stick_dir * (0.0f - E (e)->vr_hold_axial), F (OFS_PARM5), F (OFS_PARM6));
		}
		return float (qc::ragdolltug (h, p, hand, 13.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, force) > 0.0f);
	}
	e.set (&qfields::vr_hold_axial, 0.0f);
	e.set (&qfields::vr_hold_byhandle, 0.0f);
	if (qc::ragdolltug (h, p, hand, 12.0f, E (e)->vr_stick_at, 0.0f, force) <= 0.0f)
	{
		return 0.0f;
	}
	// (vr_embed_move_handle retired 2026-12-08: the handle hold is always on)
	qc::ragdolltug (h, p, hand, 14.0f, glm::vec3 (0.0f, 0.0f, 0.0f), F (OFS_PARM5), F (OFS_PARM6));
	e.set (&qfields::vr_hold_byhandle,
	       float (qc::ragdolltug (h, p, hand, 17.0f, E (e)->origin, F (OFS_PARM5), F (OFS_PARM6)) > 0.0f));
	if (E (e)->vr_hold_byhandle != 0.0f)
	{
		e.set (&qfields::vr_hold_slide0, E (e)->vr_stick_slide);
		e.set (&qfields::vr_hold_err, 0.0f);
		e.set (&qfields::vr_hold_slack, 0.0f);
		e.set (&qfields::vr_hold_off, glm::vec3 (0.0f, 0.0f, 0.0f));
		e.set (&qfields::vr_hold_offslack, 0.0f);
	}
	return 1.0f;
}

// vr_embedhold.qc:790
float VR_Embed_PropSpring (Ent e, Ent p, Ent h, float xAxial, float xDt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_PropSpring);
	float hand = (E (e)->vr_hold_handle != 0.0f ? E (e)->vr_hold_handle : E (e)->vr_hold_hands) == 2.0f
	                 ? qk::cVR_MainHand
	                 : qk::cVR_OffHand;
	glm::vec3 at = (E (p)->handpos * float (hand != qk::cVR_OffHand)) +
	               (E (p)->offhandpos * float (hand == qk::cVR_OffHand));
	float byH = (E (e)->vr_hold_hands == 3.0f ? qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_move_twohand)) : 1.0f) *
	            qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_strength));
	float forceH = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_prop_force)) * byH;
	e.set (&qfields::vr_hold_byhandle, 0.0f);
	// (vr_embed_move_handle retired 2026-12-08: the handle hold is always on)
	if (!QI (E (e)->vr_hold_propon))
	{
		e.set (&qfields::vr_hold_propon, 1.0f);
		e.set (&qfields::vr_hold_axial, 0.0f);
		e.set (&qfields::vr_hold_slide0, E (e)->vr_stick_slide);
		e.set (&qfields::vr_hold_gap0, qdot (E (e)->origin - at, E (e)->vr_stick_dir));
		e.set (&qfields::vr_hold_off, glm::vec3 (0.0f, 0.0f, 0.0f));
		e.set (&qfields::vr_hold_offslack, 0.0f);
	}
	e.set (&qfields::vr_hold_axial, E (e)->vr_hold_axial + xAxial);
	glm::vec3 shift = E (e)->vr_stick_dir *
	                  (E (e)->vr_hold_gap0 - (E (e)->vr_hold_axial - (E (e)->vr_stick_slide - E (e)->vr_hold_slide0)));
	e.set (&qfields::vr_hold_proptgt, at + shift);
	float t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_prop_lift)) * byH;
	float pullH = bi::embedprophold (h, p, hand, E (e)->origin, E (e)->vr_stick_at, shift, forceH, t1);
	e.set (&qfields::vr_hold_proppull, qbi::max_ (0.0f, pullH));
	e.set (&qfields::vr_hold_strain, (pullH >= 0.0f) && (forceH > 0.0f) ? pullH / forceH : 0.0f);
	e.set (&qfields::vr_hold_byhandle, pullH >= 0.0f);
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 3.0f)
	{
		// dprint(sprintf("embedprop: %s holds %s by its handle, %.0f N of %.0f, the handle %.1f units off its place\n", e.netname, h.classname, pullH, forceH, vlen(e.vr_h
		bi::dprint (bi::sprintf (qstr::embedprop_s_holds_s_by_its,
		                         E (e)->netname.bits (),
		                         E (h)->classname.bits (),
		                         pullH,
		                         forceH,
		                         qbi::vlen (E (e)->vr_hold_proptgt - E (e)->origin)));
	}
	return pullH >= 0.0f;
}

// vr_embedhold.qc:853
void VR_Embed_Drag (Ent e, Ent h, glm::vec3 xHand, float xFar, glm::vec3 xWalk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Drag);
	float t1 = E (h)->vr_knockdown;
	float t0 = (E (h)->health <= 0.0f) || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (h)->flags & (int)qk::FL_MONSTER);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (h)->flags & (int)qk::FL_ONGROUND);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_drag_slack)) * 0.00999999978f;
		t1 = t1 * qc::VRMetersToUnits ();
		t1 = xFar <= t1;
	}
	if ((t0 || t1) || !qc::VR_Embed_Light (h))
	{
		return;
	}
	glm::vec3 way = xHand - E (e)->vr_stick_at;
	way.z = 0.0f;
	way = qbi::normalize (way);
	xWalk.z = 0.0f;
	float pull = qdot (xWalk, way);
	if (pull <= 0.0f)
	{
		return;
	}
	const SelfScope selfScope (h);
	float yaw = bi::vectoyaw (way);
	if (!QI (bi::walkmove (yaw, pull)))
	{
		bi::walkmove (yaw, pull * 0.5f);
	}
}

// vr_embedhold.qc:881
float VR_Embed_TetherShare (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_TetherShare);
	int o = E (p)->vr_embed_off.ofs ();
	int n = E (p)->vr_embed_main.ofs ();
	if (((o != G->world.ofs ()) && ((E (E (o)->vr_stick_ent)->health > 0.0f) || E (o)->vr_hold_tether)) ||
	    ((n != G->world.ofs ()) && ((E (E (n)->vr_stick_ent)->health > 0.0f) || E (n)->vr_hold_tether)))
	{
		return qbi::max_ (0.0500000007f, qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_tether_speed)));
	}
	return 1.0f;
}

// vr_embedhold.qc:897
void VR_Embed_SlideFlesh (Ent e, float xMoved, float xCm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_SlideFlesh);
	float every = qbi::cvar_hget (G->cvarh_vr_embed_slide_sound_cm) * xCm;
	if ((every <= 0.0f) || (xMoved == 0.0f))
	{
		return;
	}
	// (a new way: its own distance)
	e.set (&qfields::vr_hold_sndgo, ((E (e)->vr_hold_sndgo * xMoved) < 0.0f ? 0.0f : E (e)->vr_hold_sndgo) + xMoved);
	if (qbi::fabs (E (e)->vr_hold_sndgo) >= every)
	{
		int snd = xMoved > 0.0f ? qstr::vr_blade_flesh_in_wav.id () : qstr::vr_blade_flesh_out_wav.id ();
		if (qc::VR_Embed_InProp (e) != 0.0f)
		{
			snd = qstr::vr_phys_wood_m1_wav.id ();
		}
		// VR_SoundVaried(e, CHAN_AUTO, snd, max(0, min(1, cvar_hget(cvarh_vr_embed_slide_sound_vol))), ATTN_NORM);
		qc::VR_SoundVaried (e,
		                    0.0f,
		                    Str (snd),
		                    qbi::max_ (0.0f, qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_slide_sound_vol))),
		                    qk::ATTN_NORM);
		e.set (&qfields::vr_hold_sndgo, 0.0f);
		G->vr_embed_slidesounds = G->vr_embed_slidesounds + 1.0f;
		float blood = qbi::cvar_hget (G->cvarh_vr_embed_slide_blood);
		if (blood > 0.0f && qc::VR_AxeStick_InMonster (e))
		{
			qc::SpawnBlood (E (e)->vr_stick_at, E (e)->vr_stick_dir * -120.0f, blood);
			G->vr_embed_slidebloods = G->vr_embed_slidebloods + 1.0f;
		}
	}
}

// vr_embedhold.qc:929
void VR_Embed_Brake (Ent e, Ent p, Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Brake);
	float rate = qbi::cvar_hget (G->cvarh_vr_embed_brake);
	glm::vec3 way = E (e)->vr_stick_dir;
	way.z = 0.0f;
	if (((rate <= 0.0f) || !(float)((int)E (h)->flags & (int)qk::FL_MONSTER)) || qbi::vlen (way) < 0.100000001f)
	{
		return;
	}
	way = qbi::normalize (way);
	float along = qdot (E (p)->velocity, way);
	float t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_brake_speed));
	float most = t0 * qc::VRMetersToUnits ();
	if (along <= most)
	{
		return;
	}
	float now = most + ((along - most) * qbi::max_ (0.0f, 1.0f - (rate * G->frametime)));
	p.set (&qfields::velocity, E (p)->velocity - (way * (along - now)));
	t0 = along - now;
	G->vr_embed_braked = t0 / qc::VRMetersToUnits ();
}

// vr_embedhold.qc:965
float VR_Embed_FlatGoingAway (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatGoingAway);
	float t1 = F (83331); // (read before written on a path: the VM's slot)
	glm::vec3 stepAway = (E (p)->origin + E (p)->view_ofs) - G->vr_embed_fgroot;
	glm::vec3 toBlade = E (e)->origin - (E (p)->origin + E (p)->view_ofs);
	// return vr_embed_fgarmed && vlen(toBlade) > 0.01 && (stepAway * normalize(toBlade)) < -VR_FLATARM_STEP;
	float t0 = (G->vr_embed_fgarmed != 0.0f) && (qbi::vlen (toBlade) > 0.00999999978f);
	t0 = G->vr_embed_fgarmed && t0;
	if (QI (t0))
	{
		t1 = qdot (stepAway, qbi::normalize (toBlade));
		t1 = t1 < -0.5f;
	}
	return t0 && t1;
}

// vr_embedhold.qc:974
float VR_Embed_HostYields (Ent e, Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HostYields);
	if (qc::VR_Embed_InProp (e) != 0.0f)
	{
		return E (e)->vr_hold_strain < 0.949999988f;
	}
	if (E (h)->health > 0.0f)
	{
		return qc::VR_Embed_Light (h);
	}
	return float (qc::VR_Embed_Skewer (h) > 0.0f);
}

// vr_embedhold.qc:984
void VR_Embed_FlatArmGaps (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatArmGaps);
	G->vr_embed_fgarmed = E (e)->vr_hold_flatarmed;
	G->vr_embed_fgroot = E (e)->vr_hold_flatroot;
	G->vr_embed_fgwent = (E (e)->origin - E (e)->vr_hold_flathandle) -
	                     (E (e)->vr_stick_dir * (E (e)->vr_stick_slide - E (e)->vr_hold_flatslid));
	G->vr_embed_fgoff = (float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f
	                        ? qc::VR_Embed_FlatGap (e, p, qk::cVR_OffHand, 0.0f, G->vr_embed_fgwent)
	                        : 0.0f;
	G->vr_embed_fgmain = (float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f
	                         ? qc::VR_Embed_FlatGap (e, p, qk::cVR_MainHand, 0.0f, G->vr_embed_fgwent)
	                         : 0.0f;
	float hand = E (e)->vr_hold_handle == 1.0f ? qk::cVR_OffHand : qk::cVR_MainHand;
	float t0 = qc::VR_Embed_FlatGap (e, p, hand, 1.0f, G->vr_embed_fgwent);
	G->vr_embed_fgper = t0 - qc::VR_Embed_FlatGap (e, p, hand, 0.0f, G->vr_embed_fgwent);
	e.set (&qfields::vr_hold_flathandle, E (e)->origin);
	e.set (&qfields::vr_hold_flatroot, E (p)->origin + E (p)->view_ofs);
	e.set (&qfields::vr_hold_flatslid, E (e)->vr_stick_slide);
	e.set (&qfields::vr_hold_flatarmed, 1.0f);
}

// vr_embedhold.qc:1002
float VR_Embed_CanTwoHand (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_CanTwoHand);
	float t1 = F (83331); // (read before written on a path: the VM's slot)
	float t0 = E (e)->weapon == WID_SWORD;
	if (QI (t0))
	{
		t1 = qc::VR_ADMelee_Kind (E (e)->weaponflags) == qk::VR_SWORDKIND_DAGGER;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = bi::clientpref (p, G->cvarh_vr_flat_1h_dagger) != 0.0f; // (sysprefs: the player's own, rvweap M7)
	}
	if (t0 && t1)
	{
		return 0.0f;
	}
	// if((e.weapon == WID_AXE || e.weapon == WID_SUPERAXE) && cvar_hget(cvarh_vr_flat_1h_axe) != 0)
	if (((E (e)->weapon == WID_AXE) || (E (e)->weapon == 18.0f)) && bi::clientpref (p, G->cvarh_vr_flat_1h_axe) != 0.0f)
	{
		return 0.0f;
	}
	// return VR_WeaponHands(e.model) != 1; // (syshands: weapons.txt hands, one hand only; Not Allowed counts as it)
	return float (qc::VR_WeaponHands (E (e)->model) != 1.0f);
}

// vr_embedhold.qc:1019
float VR_Embed_FlatOtherCanJoin (Ent e, Ent p, float xOther)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatOtherCanJoin);
	float flatOther = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_embed_other_hand));
	// if(!VR_FlatPlay(p) || cvar_hget(cvarh_vr_flat_embed_arm) == 0 || flatOther <= 0 || !VR_Embed_CanTwoHand(e, p))
	float t0 = !qc::VR_FlatPlay (p) || qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) == 0.0f;
	float t1 = flatOther <= 0.0f;
	if ((t0 || t1) || !qc::VR_Embed_CanTwoHand (e, p))
	{
		return 0.0f;
	}
	t0 = E (e)->vr_hold_hands;
	// !VR_Hand_Free(p, xOther, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED) || !VRIsHandWeaponless(p, xOther))
	if ((float)((int)t0 & (int)qc::VR_Embed_Bit (xOther)) || !qc::VR_Hand_Free (p, xOther, 12.0f) ||
	    !(((E (p)->weapon * (xOther != 0.0f)) + (E (p)->weapon2 * (xOther == 0.0f))) == 0.0f))
	{
		return 0.0f;
	}
	float dropped = xOther == qk::cVR_OffHand ? E (e)->vr_hold_flatdrop_off : E (e)->vr_hold_flatdrop_main;
	if ((dropped > 0.0f) && (G->time < (dropped + 0.400000006f)))
	{
		return 0.0f;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	float side = xOther == qk::cVR_OffHand ? -1.0f : 1.0f;
	glm::vec3 shoulder = ((E (p)->origin + E (p)->view_ofs) - glm::vec3 (0.0f, 0.0f, 5.0f)) + (G->v_right * (side * 6.0f));
	glm::vec3 a = E (e)->origin;
	glm::vec3 b = E (e)->vr_stick_at;
	glm::vec3 ab = b - a;
	float ab2 = qdot (ab, ab);
	float t = ab2 > 0.00999999978f ? qbi::max_ (0.0f, qbi::min_ (1.0f, qdot (shoulder - a, ab) / ab2)) : 0.0f;
	glm::vec3 grip = a + (ab * t);
	float dist = qbi::min_ (qbi::vlen (grip - shoulder), qbi::vlen (a - shoulder));
	t0 = qk::VR_EMBED_FLATARM_REACH + (0.00999999978f * flatOther);
	float reach = t0 * qc::VRMetersToUnits ();
	if (dropped > 0.0f)
	{
		reach = reach * 0.850000024f;
	}
	float ok = dist <= reach;
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= (ok != 0.0f ? 1.0f : 4.0f))
	{
		bi::dprint (bi::sprintf (qstr::embedhold_flat_other_hand_g_on,
		                         xOther,
		                         E (e)->netname.bits (),
		                         dist,
		                         reach,
		                         ok != 0.0f ? qstr::takes_it_too.id () : qstr::out_of_reach.id ()));
	}
	return ok;
}

// vr_embedhold.qc:1064
float VR_Embed_FlatArm (Ent e, Ent p, Ent h, glm::vec3 xHostWas)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatArm);
	float t1 = F (83336); // (read before written on a path: the VM's slot)
	float ternary_77514, ternary_77515, letgo, slip, limit, gapOff, gapMain, handleGap, ternary_77522, per, away, point,
	    yields, u, t0;
	int why, ternary_77532;
	glm::vec3 hostGo, ternary, went, back;
	t0 = qbi::cvar_hget (G->cvarh_vr_flat_embed_arm);
	if (!QI (t0))
	{
		return 0.0f;
	}
	t0 = E (h)->health > 0.0f;
	if (QI (t0))
	{
		t1 = !E (h)->vr_knockdown;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_Embed_InProp (e);
	}
	if (t0 && t1)
	{
		ternary = E (h)->origin - xHostWas;
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	hostGo = ternary;
	// (not the pose's way extrapolated: a body staggering under the stab read as going off. The engine keeps the drawn hand on its arm meanwh
	went = hostGo;
	if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap (e, p, qk::cVR_OffHand, 0.0f, went);
		ternary_77514 = t0;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	G->vr_embed_fgoff = ternary_77514;
	if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap (e, p, qk::cVR_MainHand, 0.0f, went);
		ternary_77515 = t0;
	}
	else
	{
		ternary_77515 = 0.0f;
	}
	G->vr_embed_fgmain = ternary_77515;
	letgo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_arm_letgo));
	slip = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_embed_arm_slip));
	limit = letgo + slip;
	gapOff = G->vr_embed_fgoff;
	gapMain = G->vr_embed_fgmain;
	if (E (e)->vr_hold_handle == 2.0f)
	{
		ternary_77522 = gapMain;
	}
	else
	{
		ternary_77522 = gapOff;
	}
	handleGap = ternary_77522;
	per = G->vr_embed_fgper;
	away = qc::VR_Embed_FlatGoingAway (e, p);
	if (away && (handleGap > limit))
	{
		point = E (e)->vr_stick_embed == qk::AXESTICK_POINT;
		yields = qc::VR_Embed_HostYields (e, h);
		if (point && yields)
		{
			if (per > 1.0f)
			{
				u = (handleGap - limit) / per;
				if (u >= (E (e)->vr_stick_depth + E (e)->vr_stick_slide))
				{
					I (OFS_RETURN) = qc::VR_Embed_Why (qstr::pulled_out_by_the_arm,
					                                   u,
					                                   E (e)->vr_stick_depth + E (e)->vr_stick_slide,
					                                   qstr::units)
					                     .id ();
					qc::VR_Embed_Free (e, Str (QI (F (OFS_RETURN))));
					return 1.0f;
				}
				back = E (e)->vr_stick_dir * (0.0f - u);
				e.set (&qfields::vr_stick_slide, E (e)->vr_stick_slide - u);
				e.set (&qfields::vr_hold_flatrel_main, E (e)->vr_hold_flatrel_main + back);
				e.set (&qfields::vr_hold_flatrel_off, E (e)->vr_hold_flatrel_off + back);
				e.set (&qfields::vr_hold_lastmain, E (e)->vr_hold_lastmain + back);
				e.set (&qfields::vr_hold_lastoff, E (e)->vr_hold_lastoff + back);
				t0 = 0.0f - u;
				t1 = 0.00999999978f * qc::VRMetersToUnits ();
				qc::VR_Embed_SlideFlesh (e, t0, t1);
				t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
				if (QI (t0))
				{
					t1 = E (e)->vr_stick_slide;
					bi::dprint (bi::sprintf (qstr::embedhold_flat_arm_draws_s_back,
					                         E (e)->netname.bits (),
					                         u,
					                         handleGap,
					                         E (e)->vr_stick_depth + t1));
				}
				gapOff = gapOff - (u * per);
				gapMain = gapMain - (u * per);
				goto s253156;
			}
			t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
			if (QI (t0))
			{
				bi::dprint (bi::sprintf (qstr::embedhold_flat_arm_runs_out_on, E (e)->netname.bits (), handleGap));
			}
			I (OFS_RETURN) = qc::VR_Embed_Why (qstr::pulled_out_as_the_arm_ran, handleGap, limit, qstr::cm).id ();
			qc::VR_Embed_Free (e, Str (QI (F (OFS_RETURN))));
			return 1.0f;
		}
		if (point != 0.0f)
		{
			ternary_77532 = qstr::a_heavy_body.id ();
		}
		else
		{
			ternary_77532 = qstr::by_its_edge.id ();
		}
		why = ternary_77532;
		t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
		if (QI (t0))
		{
			bi::dprint (bi::sprintf (qstr::embedhold_flat_arm_runs_out_on_2, E (e)->netname.bits (), handleGap, why));
		}
		qc::VR_Embed_Say (Str (QI (qc::VR_Embed_Why (qstr::the_arm_can_t_reach_the, handleGap, limit, qstr::cm).bits ())));
		bi::sprintf (qstr::out_of_the_arm_s_reach, handleGap, why);
		qc::VR_Embed_DropHands (e, Str (QI (F (OFS_RETURN))));
		return 0.0f;
	}
s253156:
	t0 = away != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (e)->vr_hold_hands & (int)1.0f);
	}
	t0 = (away && t0) && E (e)->vr_hold_handle != 1.0f;
	t1 = gapOff > limit;
	if (t0 && t1)
	{
		e.set (&qfields::vr_hold_flatdrop_off, G->time);
		bi::sprintf (qstr::out_of_the_arm_s_reach_2, gapOff);
		qc::VR_Embed_DropHand (e, qk::cVR_OffHand, Str (QI (F (OFS_RETURN))));
	}
	t0 = away != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (e)->vr_hold_hands & (int)2.0f);
	}
	t0 = (away && t0) && E (e)->vr_hold_handle != 2.0f;
	if (t0 && (gapMain > limit))
	{
		e.set (&qfields::vr_hold_flatdrop_main, G->time);
		bi::sprintf (qstr::out_of_the_arm_s_reach_2, gapMain);
		qc::VR_Embed_DropHand (e, qk::cVR_MainHand, Str (QI (F (OFS_RETURN))));
	}
	return 0.0f;
}

// vr_embedhold.qc:1151
float VR_Embed_HoldThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HoldThink);
	float ternary_77556, ternary_77564, ternary_77588, ternary_77596;
	int e = G->self.ofs ();
	int p = E (e)->vr_hold_player.ofs ();
	int h = E (e)->vr_stick_ent.ofs ();
	// (flat play's VR_Embed_FlatArm: the drag's way this think)
	glm::vec3 hostWas = E (h)->origin;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_embed)))
	{
		qc::VR_Embed_Free (Ent (e), qstr::vr_embed_off);
		return 1.0f;
	}
	if (QCPP_SNE (E (p)->classname, qstr::player) || (E (p)->health <= 0.0f))
	{
		// (it stays in the body)
		qc::VR_Embed_DropHands (Ent (e), qstr::its_holder_is_dead_or_gone);
		return 0.0f;
	}
	fallClear (Ent (p), Ent (h)); // fallstick: falling onto him with it, you land beside him
	qc::VR_Embed_HandFrame (Ent (e), Ent (p), qk::cVR_OffHand);
	qc::VR_Embed_HandFrame (Ent (e), Ent (p), qk::cVR_MainHand);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_arm_letgo);
	float t0 = qbi::max_ (0.0f, F (OFS_RETURN));
	float letgo = t0 + qc::VR_Embed_FireMargin (Ent (e));
	float settle = qbi::max_ (qbi::cvar_hget (G->cvarh_vr_embed_arm_stretch_ease),
	                          qbi::cvar_hget (G->cvarh_vr_embed_free_ease)) +
	               0.100000001f;
	if (G->time >= (E (e)->vr_hold_gapat.x + settle))
	{
		F (OFS_RETURN) = qbi::min_ (E (e)->vr_hold_gapoff, E (p)->vr_embed_armgap.x);
		Ent (e).set (&qfields::vr_hold_gapoff, F (OFS_RETURN));
	}
	if (G->time >= (E (e)->vr_hold_gapat.y + settle))
	{
		F (OFS_RETURN) = qbi::min_ (E (e)->vr_hold_gapmain, E (p)->vr_embed_armgap.y);
		Ent (e).set (&qfields::vr_hold_gapmain, F (OFS_RETURN));
	}
	float flat = qc::VR_FlatPlay (Ent (p));
	if (flat != 0.0f)
	{
		letgo = 1000000.0f;
		if (E (e)->vr_hold_hands == 1.0f || E (e)->vr_hold_hands == 2.0f)
		{
			float joinHand = E (e)->vr_hold_hands == 2.0f ? qk::cVR_OffHand : qk::cVR_MainHand;
			if (!E (e)->vr_hold_flatt && qc::VR_Embed_FlatOtherCanJoin (Ent (e), Ent (p), joinHand))
			{
				qc::VR_Embed_TakeHand (Ent (e), Ent (p), joinHand);
			}
		}
		qc::VR_Embed_FlatArmGaps (Ent (e), Ent (p));
	}
	if (((float)((int)E (e)->vr_hold_hands & (int)1.0f) && (E (e)->vr_hold_gapoff <= letgo)) &&
	    E (p)->vr_embed_armgap.x > (E (e)->vr_hold_gapoff + letgo))
	{
		if (followThrough (E (e)->vr_hold_gapat.x)) // meleedisarm: the follow-through brings it out into the hand
		{
			qc::VR_Embed_Free (Ent (e), Str::engine ("the follow-through pulled the arm past its reach"));
			return 1.0f;
		}
		qc::VR_Embed_Say (Str (QI (
		    qc::VR_Embed_Why (qstr::the_arm_can_t_reach_the, E (p)->vr_embed_armgap.x - E (e)->vr_hold_gapoff, letgo, qstr::cm)
		        .bits ())));
		bi::sprintf (qstr::out_of_the_arm_s_reach_3, E (p)->vr_embed_armgap.x, E (e)->vr_hold_gapoff);
		qc::VR_Embed_DropHand (Ent (e), qk::cVR_OffHand, Str (QI (F (OFS_RETURN))));
	}
	if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) && (E (e)->vr_hold_gapmain <= letgo) &&
	    (E (p)->vr_embed_armgap.y > (E (e)->vr_hold_gapmain + letgo)))
	{
		if (followThrough (E (e)->vr_hold_gapat.y)) // meleedisarm: as the off hand's above
		{
			qc::VR_Embed_Free (Ent (e), Str::engine ("the follow-through pulled the arm past its reach"));
			return 1.0f;
		}
		qc::VR_Embed_Say (Str (QI (
		    qc::VR_Embed_Why (qstr::the_arm_can_t_reach_the, E (p)->vr_embed_armgap.y - E (e)->vr_hold_gapmain, letgo, qstr::cm)
		        .bits ())));
		bi::sprintf (qstr::out_of_the_arm_s_reach_3, E (p)->vr_embed_armgap.y, E (e)->vr_hold_gapmain);
		qc::VR_Embed_DropHand (Ent (e), qk::cVR_MainHand, Str (QI (F (OFS_RETURN))));
	}
	if (!QI (E (e)->vr_hold_hands))
	{
		Ent (e).set (&qfields::vr_stick_shake, 0.0f);
		return 0.0f;
	}
	if ((float)((int)E (p)->vr_flatrl & (int)(E (e)->vr_hold_hands * 4.0f)) != 0.0f)
	{
		Ent (e).set (&qfields::vr_stick_shake, 0.0f);
		return 0.0f;
	}
	float dt = qbi::max_ (0.0f, G->time - E (e)->vr_hold_last) *
	           (G->vr_hand_time_scale > 0.0f ? 1.0f / G->vr_hand_time_scale : 1.0f);
	Ent (e).set (&qfields::vr_hold_last, G->time);
	// units a cm
	float cm = 0.00999999978f * qc::VRMetersToUnits ();
	glm::vec3 dir = E (e)->vr_stick_dir;
	qc::VR_Embed_Brake (Ent (e), Ent (p), Ent (h));
	if (E (e)->vr_stick_goal > 0.0f)
	{
		float toGo = E (e)->vr_stick_goal - (E (e)->vr_stick_depth + E (e)->vr_stick_slide);
		float step = (E (e)->vr_stick_goal / qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_enter_time))) * dt;
		float reached = 0.0f;
		if (flat && (qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) != 0.0f) && (E (e)->vr_stick_embed == qk::AXESTICK_POINT))
		{
			float handGap = E (e)->vr_hold_handle == 1.0f ? G->vr_embed_fgoff : G->vr_embed_fgmain;
			// (half: the hold's own check after has room)
			float room = (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_arm_letgo)) * 0.5f) - handGap;
			if ((G->vr_embed_fgper > 0.00100000005f) && ((step * G->vr_embed_fgper) > room))
			{
				step = qbi::max_ (0.0f, room / G->vr_embed_fgper);
				reached = 1.0f;
				if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
				{
					bi::dprint (bi::sprintf (qstr::embedhold_flat_stab_into_s_stops,
					                         E (h)->classname.bits (),
					                         (E (e)->vr_stick_depth + E (e)->vr_stick_slide) + step,
					                         E (e)->vr_stick_goal));
				}
			}
		}
		Ent (e).set (&qfields::vr_stick_slide, E (e)->vr_stick_slide + qbi::min_ (qbi::max_ (0.0f, toGo), step));
		if ((toGo <= step) || reached)
		{
			Ent (e).set (&qfields::vr_stick_goal, 0.0f);
			if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f)
			{
				qc::VR_Embed_SetG0 (Ent (e), Ent (p), qk::cVR_OffHand);
			}
			if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
			{
				qc::VR_Embed_SetG0 (Ent (e), Ent (p), qk::cVR_MainHand);
			}
		}
		return 0.0f;
	}
	if (qc::VR_FlatPlay (Ent (p)) != 0.0f)
	{
		qc::VR_Embed_FlatPull (Ent (e), Ent (p));
	}
	glm::vec3 moved3 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// how much further the hand is from where it went in than it held it from
	float far_ = 0.0f;
	float hands = 0.0f;
	glm::vec3 atHandNow = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f)
	{
		glm::vec3 atOff = qc::VR_Embed_HandPos (Ent (e), Ent (p), qk::cVR_OffHand);
		atHandNow = atOff;
		moved3 = (moved3 + atOff) - E (e)->vr_hold_lastoff;
		far_ = (far_ + qbi::vlen (atOff - E (e)->vr_stick_at)) - (E (e)->vr_hold_distoff - E (e)->vr_stick_slide);
		Ent (e).set (&qfields::vr_hold_lastoff, atOff);
		hands = hands + 1.0f;
	}
	if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
	{
		glm::vec3 atMain = qc::VR_Embed_HandPos (Ent (e), Ent (p), qk::cVR_MainHand);
		atHandNow = atMain;
		moved3 = (moved3 + atMain) - E (e)->vr_hold_lastmain;
		far_ = (far_ + qbi::vlen (atMain - E (e)->vr_stick_at)) - (E (e)->vr_hold_distmain - E (e)->vr_stick_slide);
		Ent (e).set (&qfields::vr_hold_lastmain, atMain);
		hands = hands + 1.0f;
	}
	moved3 = moved3 * (1.0f / hands);
	far_ = far_ / hands;
	float t90 = qc::VRMetersToUnits ();
	float jump = (qk::VR_EMBED_JUMP * t90) * qbi::max_ (dt, 0.00100000005f);
	glm::vec3 walk = E (p)->origin - E (e)->vr_hold_lastorg;
	float inProp = qc::VR_Embed_InProp (Ent (e));
	if (qc::VR_Blade_Jumped (E (e)->vr_hold_lastwound, E (e)->vr_stick_at) != 0.0f)
	{
		F (OFS_RETURN) = qbi::vlen (E (e)->vr_stick_at - E (e)->vr_hold_lastwound);
		bi::sprintf (qstr::the_wound_jumped_0f_units_in, F (OFS_RETURN));
		qc::VR_Embed_Free (Ent (e), Str (QI (F (OFS_RETURN))));
		return 1.0f;
	}
	glm::vec3 wound = float (E (h)->health > 0.0f && !E (h)->vr_knockdown) && float (!inProp)
	                      ? E (h)->origin - E (e)->vr_hold_lasthost
	                      : E (e)->vr_stick_at - E (e)->vr_hold_lastwound;
	Ent (e).set (&qfields::vr_hold_lastorg, E (p)->origin);
	Ent (e).set (&qfields::vr_hold_lastwound, E (e)->vr_stick_at);
	Ent (e).set (&qfields::vr_hold_lasthost, E (h)->origin);
	if (qbi::vlen (moved3) > jump)
	{
		moved3 = glm::vec3 (0.0f, 0.0f, 0.0f);
		walk = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	if (qbi::vlen (walk) > jump)
	{
		walk = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	if (qbi::vlen (wound) > jump)
	{
		wound = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	float flatArm = flat && (qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) != 0.0f);
	float flatNoWalkSlide = flat && ((E (e)->vr_stick_embed != qk::AXESTICK_POINT) ||
	                                 (flatArm && !qc::VR_Embed_HostYields (Ent (e), Ent (h))));
	glm::vec3 slideMove = flatNoWalkSlide != 0.0f ? moved3 - walk : moved3;
	if (dt > 0.0f)
	{
		t0 = (0.0f - qdot (slideMove, dir)) / dt;
		ternary_77556 = t0 / qc::VRMetersToUnits ();
	}
	else
	{
		ternary_77556 = 0.0f;
	}
	float pullv = ternary_77556;
	float tw = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_tug_time));
	t0 = E (e)->vr_hold_tugv;
	float t1 = pullv - E (e)->vr_hold_tugv;
	float t2 = dt / tw;
	QSETF (e, fld::vr_hold_tugv, 253685, t0 + (t1 * qbi::min_ (1.0f, t2)));
	float corpseTug = qbi::cvar_hget (E (e)->vr_stick_embed == qk::AXESTICK_POINT
	                                      ? G->cvarh_vr_embed_hold_corpse_tug_sword
	                                      : G->cvarh_vr_embed_hold_corpse_tug_axe);
	float gripBy = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_strength));
	if (E (h)->health > 0.0f)
	{
		corpseTug = E (h)->vr_knockdown && (qc::VR_Embed_Skewer (Ent (h)) > 0.0f)
		                ? corpseTug * qbi::max_ (0.0f, gripBy - 1.0f)
		                : 0.0f;
	}
	else
	{
		corpseTug = corpseTug * qbi::max_ (1.0f, gripBy);
	}
	float carry = (corpseTug > 0.0f) && (E (e)->vr_hold_tugv < corpseTug);
	if ((E (h)->health <= 0.0f) && (!carry))
	{
		ternary_77564 = qdot (moved3 - walk, dir);
	}
	else
	{
		ternary_77564 = 0.0f;
	}
	float tugged = ternary_77564;
	float stepAlong = qdot (slideMove, dir) - tugged;
	float woundAlong = qdot (wound, dir);
	// fallstick (ROUND26): a live, knocked-down host on the ground holds against a pull back up along a sword stabbed down
	// into him by his weight: that share of the hand's draw out along it is the blade's (his drift out with it, the hold's
	// spring lifting him, not counted against the slide), as a blade in the floor slides out. A pull across the blade
	// still lifts or drags him (the spring; vr_embed_test 23 cases 35, 36), a level one along it as before.
	if (stepAlong < 0.0f)
		woundAlong = woundAlong * (1.0f - weightHolds (Ent (e), Ent (h)));
	stepAlong = (tugged + stepAlong) - (stepAlong > 0.0f ? qbi::max_ (0.0f, qbi::min_ (stepAlong, woundAlong))
	                                                     : qbi::min_ (0.0f, qbi::max_ (stepAlong, woundAlong)));
	glm::vec3 arm = moved3 - walk;
	arm = arm - (dir * qdot (arm, dir));
	float armLen = qbi::vlen (arm);
	if (armLen > 0.00100000005f)
	{
		arm = arm * ((armLen - qbi::max_ (0.0f, qbi::min_ (armLen, qdot (wound, arm) * (1.0f / armLen)))) / armLen);
	}
	Ent (e).set (&qfields::vr_hold_err, E (e)->vr_hold_err + stepAlong);
	if ((E (e)->vr_hold_err * E (e)->vr_hold_slack) <= 0.0f)
	{
		Ent (e).set (&qfields::vr_hold_slack, 0.0f);
	}
	else
	{
		if (qbi::fabs (E (e)->vr_hold_err) < qbi::fabs (E (e)->vr_hold_slack))
		{
			Ent (e).set (&qfields::vr_hold_slack, E (e)->vr_hold_err);
		}
	}
	float along = E (e)->vr_hold_err - E (e)->vr_hold_slack;
	glm::vec3 offNow = E (e)->vr_hold_off + arm;
	float offLen = qbi::vlen (offNow);
	F (OFS_RETURN) = qbi::min_ (E (e)->vr_hold_offslack, offLen);
	Ent (e).set (&qfields::vr_hold_offslack, F (OFS_RETURN));
	// (the slow drift forgiven: past the gap only)
	float off = (offLen - E (e)->vr_hold_offslack) * qbi::max_ (0.0f, 1.0f - (qk::VR_EMBED_OFF_RELAX * dt));
	Ent (e).set (&qfields::vr_hold_off,
	             offLen > 0.00100000005f ? offNow * ((E (e)->vr_hold_offslack + off) / offLen)
	                                     : glm::vec3 (0.0f, 0.0f, 0.0f));
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 3.0f)
	{
		// dprint(sprintf("embedhold: %s along %.1f off %.1f units, %.1f further, %.1f in; this frame the hand %.1f, it %.1f along it\n", e.netname, along, off, far, e.vr_
		t0 = E (e)->vr_stick_depth + E (e)->vr_stick_slide;
		t2 = qdot (wound, dir);
		bi::dprint (
		    bi::sprintf (qstr::embedhold_s_along_1f_off_1f, E (e)->netname.bits (), along, off, far_, t0, qdot (moved3, dir), t2));
	}
	float point = E (e)->vr_stick_embed == qk::AXESTICK_POINT;
	float inShare = qc::VR_Embed_InShare (Ent (e));
	float deepest = point != 0.0f ? ((qbi::max_ (1.0f, E (e)->vr_stick_bladelen) *
	                                  qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_most))) *
	                                 0.00999999978f) -
	                                    E (e)->vr_stick_depth
	                              : 0.0f;
	float armAlong = qdot (moved3 - walk, dir);
	float carriedNow = 0.0f;
	Ent (e).set (&qfields::vr_hold_carried, E (e)->vr_hold_carried * qbi::max_ (0.0f, 1.0f - (dt / tw)));
	if (carry && (armAlong < 0.0f))
	{
		Ent (e).set (&qfields::vr_hold_carried, E (e)->vr_hold_carried + armAlong);
	}
	t1 = E (e)->vr_hold_carrying;
	if ((!carry) && t1)
	{
		carriedNow = E (e)->vr_hold_carried;
		Ent (e).set (&qfields::vr_hold_err, E (e)->vr_hold_err + carriedNow);
		t1 = E (e)->vr_hold_slack;
		along = E (e)->vr_hold_err - t1;
	}
	if (!QI (carry))
	{
		Ent (e).set (&qfields::vr_hold_carried, 0.0f);
	}
	Ent (e).set (&qfields::vr_hold_carrying, carry);
	if (carry && (armAlong < 0.0f))
	{
		ternary_77588 = 0.0f;
	}
	else
	{
		t0 = armAlong < 0.0f;
		if (!QI (t0))
		{
			t2 = deepest - 0.00999999978f;
			t1 = E (e)->vr_stick_slide < t2;
		}
		ternary_77588 = (t0 || t1 ? armAlong : 0.0f) + carriedNow;
	}
	float axialNow = ternary_77588;
	float sprung = inProp != 0.0f ? qc::VR_Embed_PropSpring (Ent (e), Ent (p), Ent (h), axialNow, dt)
	                              : qc::VR_Embed_Spring (Ent (e), Ent (p), Ent (h), inShare, axialNow);
	if ((sprung && E (e)->vr_hold_byhandle) && E (e)->vr_hold_handle)
	{
		float ternary_77592 = E (e)->vr_hold_handle == 2.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		Ent (e).set (&qfields::vr_hold_rot0,
		             (E (p)->handrot * float (ternary_77592 != 0.0f)) + (E (p)->offhandrot * float (ternary_77592 == 0.0f)));
	}
	t1 = armLen / qbi::max_ (0.00100000005f, dt);
	float across = t1 / qc::VRMetersToUnits ();
	t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_break)) * cm;
	t1 = off > t1;
	if (QI (t1))
	{
		t2 = !sprung || across >= qbi::cvar_hget (G->cvarh_vr_embed_hold_yank);
	}
	// fallstick (4): going down under a fall's stab, his fall turns it off the hand's axis: not a yank (the hold gives)
	if (t1 && t2 && collapsing (E (e)->vr_stick_ent))
		t2 = 0.0f;
	if (t1 && t2)
	{
		int t92 = qc::VR_Embed_Why (Str (sprung != 0.0f ? qstr::yanked_off_its_axis.id () : qstr::off_its_axis.id ()),
		                            off / cm,
		                            qbi::cvar_hget (G->cvarh_vr_embed_hold_break),
		                            qstr::cm)
		              .id ();
		qc::VR_Embed_Free (Ent (e), Str (t92));
		return 1.0f;
	}
	Ent (e).set (&qfields::vr_hold_far, far_ / cm);
	if (E (h)->health <= 0.0f)
	{
		ternary_77596 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_reach_corpse));
	}
	else
	{
		ternary_77596 = E (h)->vr_knockdown && !E (h)->vr_kd_stagger
		                    ? qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_reach_down))
		                    : 1.0f;
	}
	float reachBy = ternary_77596;
	t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_reach)) * reachBy;
	t1 = t1 + qc::VR_Embed_FireMargin (Ent (e));
	t2 = QF (QCPP_ADDRESS (e, fld::vr_hold_farmost, 254056));
	QCPP_STOREP (QI (t2), QI (t1));
	if (far_ > (E (e)->vr_hold_farmost * cm))
	{
		if (flat && ((E (e)->vr_stick_embed != qk::AXESTICK_POINT) ||
		             (!qc::VR_Embed_HostYields (Ent (e), Ent (h)) && qc::VR_Embed_FlatGoingAway (Ent (e), Ent (p)))))
		{
			int t93 = qc::VR_Embed_Why (qstr::too_far_from_the_hand_lets,
			                            far_ / cm,
			                            qbi::cvar_hget (G->cvarh_vr_embed_hold_reach) * reachBy,
			                            qstr::cm)
			              .id ();
			qc::VR_Embed_DropHands (Ent (e), Str (t93));
			return 0.0f;
		}
		int t94 = qc::VR_Embed_Why (qstr::too_far_from_the_hand,
		                            far_ / cm,
		                            qbi::cvar_hget (G->cvarh_vr_embed_hold_reach) * reachBy,
		                            qstr::cm)
		              .id ();
		qc::VR_Embed_Free (Ent (e), Str (t94));
		return 1.0f;
	}
	float corpse = E (h)->health <= 0.0f;
	if (!QI (sprung))
	{
		qc::VR_Embed_Drag (Ent (e), Ent (h), atHandNow, far_, flatArm != 0.0f ? walk * 0.400000006f : walk);
	}
	if (flat != 0.0f)
	{
		if (qc::VR_Embed_FlatArm (Ent (e), Ent (p), Ent (h), hostWas) != 0.0f)
		{
			return 1.0f;
		}
		if (!QI (E (e)->vr_hold_hands))
		{
			return 0.0f;
		}
	}
	float tetherAt = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_tether_far)) * cm;
	glm::vec3 awayFrom = atHandNow - E (e)->vr_stick_at;
	awayFrom.z = 0.0f;
	t1 = !corpse;
	if (!QI (t1))
	{
		t2 = far_ <= (tetherAt * 0.5f);
	}
	t1 = t1 || t2;
	if (!QI (t1))
	{
		t2 = qdot (walk, qbi::normalize (awayFrom));
		t2 = t2 <= 0.0f;
	}
	if (t1 || t2)
	{
		Ent (e).set (&qfields::vr_hold_tether, 0.0f);
	}
	else if (far_ > tetherAt)
	{
		Ent (e).set (&qfields::vr_hold_tether, 1.0f);
	}
	float stick = qc::VR_Embed_Stick (Ent (e), inShare, corpse) * cm;
	float rate = qc::VR_Embed_Rate (Ent (e), inShare, corpse) * cm;
	if (inProp != 0.0f)
	{
		float woodBy = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_prop_stick));
		stick = stick * woodBy;
		rate = rate / woodBy;
	}
	QSETF (e, fld::vr_hold_stick, 254181, stick / cm);
	float over = qbi::fabs (along) - stick;
	float tug = point != 0.0f ? 0.0f : qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_tug)) * cm;
	float least = tug > 0.0f ? qbi::min_ (0.0f, 1.0f - E (e)->vr_stick_depth) : -1000000.0f;
	if (carry && (along < 0.0f))
	{
		if (sprung && (E (e)->vr_hold_strain < 0.949999988f))
		{
			F (OFS_RETURN) = qbi::max_ (E (e)->vr_hold_err, E (e)->vr_hold_slack - stick);
			Ent (e).set (&qfields::vr_hold_err, F (OFS_RETURN));
			along = E (e)->vr_hold_err - E (e)->vr_hold_slack;
			over = qbi::fabs (along) - stick;
		}
		float slip = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_corpse_slip)) * cm;
		// (flat play: the hand stays on it, for another press)
		if ((over > slip) && !qc::VR_FlatPlay (Ent (p)))
		{
			qc::VR_Embed_Say (Str (QI (
			    qc::VR_Embed_Why (qstr::pulled_too_slowly_the_body_won, E (e)->vr_hold_tugv, corpseTug, qstr::m_s).bits ())));
			bi::sprintf (qstr::the_body_won_t_come_1f, over / cm, E (e)->vr_hold_tugv, corpseTug);
			qc::VR_Embed_DropHands (Ent (e), Str (QI (F (OFS_RETURN))));
			return 0.0f;
		}
		over = 0.0f;
	}
	if (over > 0.0f)
	{
		float move = (qbi::min_ (over * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_follow)), rate) * dt) *
		             (along > 0.0f ? 1.0f : -1.0f);
		float was = E (e)->vr_stick_slide;
		Ent (e).set (&qfields::vr_stick_slide, qbi::max_ (least, qbi::min_ (deepest, E (e)->vr_stick_slide + move)));
		float moved = E (e)->vr_stick_slide - was;
		QSETF (e, fld::vr_hold_err, 254295, E (e)->vr_hold_err - moved);
		qc::VR_Embed_SlideFlesh (Ent (e), moved, cm);
		if (moved > 0.0f && qbi::cvar_hget (G->cvarh_vr_embed_hold_slide_damage) > 0.0f && E (h)->takedamage &&
		    (E (h)->health > 0.0f))
		{
			QSETF (e,
			       fld::vr_hold_owed,
			       254321,
			       E (e)->vr_hold_owed + ((moved / (10.0f * cm)) * qbi::cvar_hget (G->cvarh_vr_embed_hold_slide_damage)));
			if (E (e)->vr_hold_owed >= 1.0f)
			{
				float dmg = qbi::floor (E (e)->vr_hold_owed);
				QSETF (e, fld::vr_hold_owed, 254331, E (e)->vr_hold_owed - dmg);
				qc::T_Damage (Ent (h), Ent (e), Ent (p), dmg);
			}
		}
		if ((qbi::fabs (moved) > 0.00100000005f) && (G->time >= E (e)->vr_hold_buzz))
		{
			Ent (e).set (&qfields::vr_hold_buzz, G->time + 0.0599999987f);
			float amp = 0.25f + (0.349999994f * inShare);
			if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f)
			{
				qc::VR_Embed_Haptic (Ent (p), qk::cVR_OffHand, 0.0500000007f, 45.0f, amp);
			}
			if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
			{
				qc::VR_Embed_Haptic (Ent (p), qk::cVR_MainHand, 0.0500000007f, 45.0f, amp);
			}
		}
	}
	Ent (e).set (&qfields::vr_stick_shake, 0.0f);
	if (tug > 0.0f)
	{
		float tugged2 = (0.0f - (E (e)->vr_hold_err - E (e)->vr_hold_slack)) - stick;
		if (!((E (e)->vr_stick_slide <= (least + 0.00999999978f)) && (tugged2 > 0.0f)))
		{
			return 0.0f;
		}
		float from = qbi::max_ (0.0f, qbi::min_ (0.99000001f, qbi::cvar_hget (G->cvarh_vr_embed_tug_shake_from)));
		F (OFS_RETURN) = qbi::max_ (0.0f, qbi::min_ (1.0f, ((tugged2 / tug) - from) / (1.0f - from)));
		Ent (e).set (&qfields::vr_stick_shake, F (OFS_RETURN));
		if (tugged2 >= tug)
		{
			float needs = qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_tug_speed);
			if ((needs > 0.0f) && (E (e)->vr_hold_tugv < needs))
			{
				Ent (e).set (&qfields::vr_stick_shake, 0.0f);
				if (qc::VR_FlatPlay (Ent (p)) != 0.0f)
				{
					// (flat play: the hand stays on it, for another press)
					return 0.0f;
				}
				qc::VR_Embed_Say (Str (QI (
				    qc::VR_Embed_Why (qstr::tug_too_gentle_the_hand_comes, E (e)->vr_hold_tugv, needs, qstr::m_s).bits ())));
				bi::sprintf (qstr::tugged_too_gently_2f_of_2f, E (e)->vr_hold_tugv, needs);
				qc::VR_Embed_DropHands (Ent (e), Str (QI (F (OFS_RETURN))));
				return 0.0f;
			}
			Ent (e).set (&qfields::vr_stick_shake, 0.0f);
			qc::VR_Embed_Free (Ent (e),
			                   Str (QI (qc::VR_Embed_Why (qstr::tugged_out, tugged2 / cm, tug / cm, qstr::cm).bits ())));
			return 1.0f;
		}
		if (!(G->time >= E (e)->vr_hold_buzz))
		{
			return 0.0f;
		}
		Ent (e).set (&qfields::vr_hold_buzz, G->time + 0.0500000007f);
		float near_ = tugged2 / tug;
		qc::VR_Embed_Haptic (Ent (p),
		                     (float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand,
		                     0.0500000007f,
		                     60.0f + (120.0f * near_),
		                     0.25f + ((0.649999976f * near_) * near_));
		return 0.0f;
	}
	if ((E (e)->vr_stick_depth + E (e)->vr_stick_slide) <= 0.0f)
	{
		qc::VR_Embed_Free (Ent (e),
		                   Str (QI (qc::VR_Embed_Why (qstr::pulled_out_slid,
		                                              (0.0f - E (e)->vr_stick_slide) / cm,
		                                              E (e)->vr_stick_depth / cm,
		                                              qstr::cm)
		                                .bits ())));
		return 1.0f;
	}
	return 0.0f;
}

// vr_embedhold.qc:1597
void VR_Embed_Derive (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Derive);
	// p.vr_embed_off = VR_Hand_Kind(p, cVR_OffHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_OffHand) : world;
	p.set (&qfields::vr_embed_off,
	       Ent ((I (617) ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main) == qk::VR_HOLD_EMBED
	                ? (I (617) ? E (p)->vr_hold_ent_off.ofs () : E (p)->vr_hold_ent_main.ofs ())
	                : G->world.ofs ()));
	// p.vr_embed_main = VR_Hand_Kind(p, cVR_MainHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_MainHand) : world;
	p.set (&qfields::vr_embed_main,
	       Ent ((I (616) ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main) == qk::VR_HOLD_EMBED
	                ? (I (616) ? E (p)->vr_hold_ent_off.ofs () : E (p)->vr_hold_ent_main.ofs ())
	                : G->world.ofs ()));
	// wpnstate (his VR note vrtesthall_2026-12-02_17-36-33: "if I was holding ... the shotgun from its pump, and I use it
	// to stab the enemy while holding it only from the pump, then I should still be holding onto the pump"): a hand that
	// stabbed it in holding it off its grip (vr_hold_offgrip) is drawn where it held it, not on its handle (the view's
	// embedPinStep keeps the hand's place on the model).
	float t0 = (float)((int)E (E (p)->vr_embed_off)->vr_hold_handle & ~(int)E (E (p)->vr_embed_off)->vr_hold_offgrip & 1) +
	           (float)((int)E (E (p)->vr_embed_main)->vr_hold_handle & ~(int)E (E (p)->vr_embed_main)->vr_hold_offgrip & 2);
	p.set (&qfields::vr_embed_handle, t0);
}

// vr_embedhold.qc:1606
Str VR_Embed_StabWhy (Ent b, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xLeast, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_StabWhy);
	glm::vec3 line = E (b)->mh_far - E (b)->mh_grip;
	float len = qbi::vlen (line);
	glm::vec3 axis = len > 0.00999999978f ? line * (1.0f / len) : glm::vec3 (0.0f, 0.0f, 0.0f);
	float along = qdot (qbi::normalize (xDir), axis);
	float tip = xKind >= 0.0f ? 1.0f - E (b)->mh_c_f : (len > 0.00999999978f ? qbi::vlen (E (b)->mh_far - xAt) / len : 1.0f);
	float deg = bi::atan2 (qbi::sqrt (qbi::max_ (0.0f, 1.0f - (along * along))), along) * 57.2957764f;
	if ((xKind >= 0.0f) && (xKind != qk::VR_MKIND_STAB))
	{
		return bi::sprintf (qstr::the_blow_read_as_no_stab, xKind, qk::VR_MKIND_STAB);
	}
	if (xSpeed < xLeast)
	{
		return bi::sprintf (qstr::too_slow_1f_least_1f_m, xSpeed, xLeast);
	}
	if (along < qbi::cos (qbi::cvar_hget (G->cvarh_vr_embed_stab_angle) * 0.0174532924f))
	{
		return bi::sprintf (qstr::off_its_line_0f_most_0f, deg, qbi::cvar_hget (G->cvarh_vr_embed_stab_angle));
	}
	if (tip > (qbi::cvar_hget (G->cvarh_vr_embed_stab_tip) * 0.00999999978f))
	{
		return bi::sprintf (qstr::not_by_its_tip_0f_most, tip * 100.0f, qbi::cvar_hget (G->cvarh_vr_embed_stab_tip));
	}
	return G->string_null;
}

// vr_embedhold.qc:1638
void VR_Embed_Blow (Ent self, float xHand, Ent b, Ent m, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Blow);
	float ternary;
	int ternary_77531;
	float t0 = !qbi::cvar_hget (G->cvarh_vr_embed) || (G->vr_embed_host != G->world) || (m == G->world);
	float t1 = E (m)->vr_gib;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		if (!(t1 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Melee_CorpseTarget (m);
		}
		t1 = !(t1 || F (OFS_RETURN) || qc::VR_Embed_PropHost (m));
	}
	if (t0 || t1)
	{
		return;
	}
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float flags = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
	// propbayonet (his VR note vrtutorial_2026-11-30_16-54-49): a gun held anywhere but its grip (QVR_WPNFLAG_FOREGRIP_CARRIED:
	// taken by its barrel or stock, or left carried by its foregrip) stabs and stays in with its blade too; VR_Embed_Try
	// marks that hand off the grip (vr_hold_offgrip), so the stuck gun never fires from it (VR_PropFire_Held).
	float t15 = ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f;
	// sysauditB: no weapon, but a blade carried (the loose bayonet): its blade says how (bladeProp)
	const Ent carried = t15 ? bladeProp (self, xHand) : G->world;
	if (t15 && carried == G->world)
	{
		return;
	}
	float t12 = carried == G->world && qc::DW_LanceHeld (self, xHand) != 0.0f;
	if (carried != G->world)
	{
		ternary = (float)qvr::axestick::bladeHow (carried.ed ());
	}
	else if (QI (t12))
	{
		ternary = bi::weaponvalue (qstr::progs_dw_lance_mdl_vr, qstr::embed);
	}
	else
	{
		int t91 = qc::WeaponIdToModel (wid, flags).id ();
		t12 = QF (t91);
		int t92 = qc::VRGetEntWeaponInst (self, xHand).ofs ();
		ternary = qc::VR_Attach_Embed (Str (QI (t12)), Ent (t92));
	}
	float how = ternary;
	float t14 = how != qk::AXESTICK_EDGE;
	if ((how != qk::AXESTICK_POINT) && t14)
	{
		return;
	}
	glm::vec3 line = E (b)->mh_far - E (b)->mh_grip;
	float len = qbi::vlen (line);
	glm::vec3 axis = len > 0.00999999978f ? line * (1.0f / len) : glm::vec3 (0.0f, 0.0f, 0.0f);
	float along = qdot (qbi::normalize (xDir), axis);
	int why = G->string_null.id ();
	if ((how == qk::AXESTICK_POINT) && qc::DW_LanceHeld (self, xHand))
	{
		float lanceSpeed = qbi::cvar_hget (G->cvarh_vr_dw_lance_embed_speed);
		why = qc::VR_Embed_StabWhy (b,
		                            xAt,
		                            xDir,
		                            xSpeed,
		                            lanceSpeed > 0.0f ? lanceSpeed : qbi::cvar_hget (G->cvarh_vr_embed_stab_speed),
		                            xKind)
		          .id ();
		float lanceTip = xKind >= 0.0f ? 1.0f - E (b)->mh_c_f : 1.0f;
		t12 = QCPP_SEQ (why, G->string_null);
		if (QI (t12))
		{
			t14 = qbi::cvar_hget (G->cvarh_vr_dw_lance_embed_tip) * 0.00999999978f;
			t14 = lanceTip > t14;
		}
		if (t12 && t14)
		{
			why = bi::sprintf (qstr::the_lance_not_by_its_very,
			                   lanceTip * 100.0f,
			                   qbi::cvar_hget (G->cvarh_vr_dw_lance_embed_tip))
			          .id ();
		}
	}
	else if (how == qk::AXESTICK_POINT)
	{
		why = qc::VR_Embed_StabWhy (b, xAt, xDir, xSpeed, qbi::cvar_hget (G->cvarh_vr_embed_stab_speed), xKind).id ();
	}
	else if ((xKind >= 0.0f) && (xKind != qk::VR_MKIND_SLASH))
	{
		why = bi::sprintf (qstr::the_blow_read_as_no_swing, xKind, qk::VR_MKIND_SLASH).id ();
	}
	else
	{
		if (xSpeed < qbi::cvar_hget (G->cvarh_vr_embed_swing_speed))
		{
			why = bi::sprintf (qstr::too_slow_1f_least_1f_m, xSpeed, qbi::cvar_hget (G->cvarh_vr_embed_swing_speed)).id ();
		}
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::embedhold_blow_of_hand_g_at,
		                         xHand,
		                         E (m)->classname.bits (),
		                         xKind,
		                         xSpeed,
		                         along,
		                         E (b)->mh_c_f,
		                         QCPP_SEQ (why, G->string_null) ? qstr::may_stay_in.id () : why));
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f)
	{
		// embedsay(why == string_null ? sprintf("blow at %s may stay in: %.1f m/s (your body %.1f), along %.2f, point %.2f", m.classname, xSpeed, b.mh_bodyspeed, along, b
		if (QCPP_SEQ (why, G->string_null))
		{
			t12 = bi::sprintf (qstr::blow_at_s_may_stay_in,
			                   E (m)->classname.bits (),
			                   xSpeed,
			                   E (b)->mh_bodyspeed,
			                   along,
			                   E (b)->mh_c_f)
			          .bits ();
			ternary_77531 = QI (t12);
		}
		else
		{
			ternary_77531 = bi::sprintf (qstr::blow_at_s_not_stuck_s, E (m)->classname.bits (), why, E (b)->mh_bodyspeed)
			                    .id ();
		}
		bi::embedsay (Str (ternary_77531));
	}
	if (QI (QCPP_SNE (why, G->string_null)))
	{
		return;
	}
	G->vr_embed_host = m;
	falls.get ().blow = FallBlow {self.ofs (), xHand, m.ofs (), G->time, qbi::vlen (qc::VR_Melee_MomentumOf (b))}; // fallstick (4)
	G->vr_embed_hostmodel = E (m)->modelindex;
	G->vr_embed_at = xAt;
	glm::vec3 v0 = qbi::normalize (xDir) * xSpeed;
	G->vr_embed_vel = v0 * qc::VRMetersToUnits ();
}

// vr_embedhold.qc:1714
float VR_Embed_Try (float xHand, Ent m, float xModel, glm::vec3 xAt, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Try);
	const Ent self = game::self ();
	float t10 = F (77536); // (read before written on a path: the VM's slot)
	float stuck, t20;
	float t0 = E (m)->vr_gib;
	float t1 = (t0 != 0.0f) || (E (m)->modelindex != xModel);
	// sysauditB: a blade carried in the hand (the loose bayonet) goes in itself (bladeProp)
	const Ent carried = bladeProp (self, xHand);
	if (((t0 || t1) || QCPP_SEQ (E (m)->model, G->string_null)) ||
	    (((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f &&
	     carried == G->world))
	{
		qc::VR_Embed_Say (Str (QI (
		    bi::sprintf (qstr::not_stuck_s,
		                 !(t0 || t1 || QCPP_SEQ (E (m)->model, G->string_null)) ? qstr::the_hand_holds_nothing_now.id ()
		                                                                        : qstr::the_blow_gibbed_it_or_took.id ())
		        .bits ())));
		return 0.0f;
	}
	// if(VR_MaterialOf(m) == VR_MAT_WOOD && !VR_Embed_PropHost(m))
	float t9 = qc::VR_MaterialOf (m) == 4.0f;
	if (QI (t9))
	{
		t10 = !qc::VR_Embed_PropHost (m);
	}
	if (t9 && t10)
	{
		// (a crate's blow is dealt before: VR_Crate_Break)
		qc::VR_Embed_Say (qstr::not_stuck_the_blow_broke_the);
		return 0.0f;
	}
	t9 = E (m)->vr_stick_cutat > 0.0f;
	if (QI (t9))
	{
		t10 = G->time - E (m)->vr_stick_cutat;
		t10 = t10 <= (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_touch_wait)) + 0.0500000007f);
	}
	if (t9 && t10)
	{
		qc::VR_Embed_Say (qstr::not_stuck_the_blow_cut_a);
		return 0.0f;
	}
	bi::ragdolllimb (m, xAt);
	if (qc::VR_AxeStick_BoneCut (m, F (OFS_RETURN)) != 0.0f)
	{
		bi::ragdolllimb (m, xAt);
		qc::VR_Embed_Say (Str (QI (bi::sprintf (qstr::not_stuck_the_part_it_went, F (OFS_RETURN)).bits ())));
		return 0.0f;
	}
	// sysauditB: the carried blade itself goes in (the engine's blade from its model: axestick looseBlade), as it sticks
	// when thrown; the hand keeps hold of it stuck (VR_Embed_TakeHand), it comes out into the hand as carried
	// (VR_Embed_Free). One hand: a carried prop is in one hand only (bladeProp: not carry_2h).
	if (carried != G->world)
	{
		carried.set (&qfields::owner, G->self);
		carried.set (&qfields::throwhit, 1.0f); // (its blow is dealt)
		carried.set (&qfields::throwdmgspeed, qc::VR_Throw_DmgSpeed ());
		G->vr_embed_stabbing = 1.0f;
		stuck = bi::embedstick (carried, m, xAt, xVel, xHand);
		G->vr_embed_stabbing = 0.0f;
		if (stuck <= 0.0f)
		{
			G->vr_embed_gap = E (carried)->vr_stick_depth;
			return stuck; // (still carried: embedstick checks before it sticks anything)
		}
		qc::VR_Carry_Forget (carried); // (the hand lets go of it as a carried thing: it holds it stuck below)
		if (qc::VR_AxeStick_BoneCut (m, E (carried)->vr_stick_bone) != 0.0f)
		{
			qc::VR_Embed_Say (Str (QI (bi::sprintf (qstr::not_stuck_the_part_it_went, E (carried)->vr_stick_bone).bits ())));
			qc::VR_AxeStick_Free (carried, glm::vec3 (0.0f));
			const float quiet = G->vr_carry_quiet;
			G->vr_carry_quiet = 1.0f;
			qc::VR_Carry_Start (G->self, xHand, carried); // (back in the hand, as a weapon's record stays the hand's)
			G->vr_carry_quiet = quiet;
			return 0.0f;
		}
		qc::VR_Embed_TakeHand (carried, G->self, xHand);
		falls.get ().stagger = fallMomentum (self, xHand, m);
		qc::VR_Embed_Stagger (carried, m, xVel, qbi::vlen (xVel) / qc::VRMetersToUnits ());
		falls.get ().stagger = 0.0f;
		return 1.0f;
	}
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float flags = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
	int inst = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	float other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	// float helping = VR_HandGrabUtil_IsHandGrabbing(self, other) && VR_Hand_Free(self, other, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED) &&
	float t29 = !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING));
	float t32 = ((!(!(float)((int)self->vrbits0 & (int)qk::VR_HANDFREE_GUNGRIP))) * (other != 0.0f)) +
	            (t29 * (other == 0.0f));
	if (t32 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Hand_Free (G->self, other, 12.0f);
	}
	float helping = t32 && F (OFS_RETURN) &&
	                (((self->weapon * (other != 0.0f)) + (self->weapon2 * (other == 0.0f))) == 0.0f) &&
	                (!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) ||
	                 (bi::weaponanygrip (G->self, other) != 0.0f));
	if (qc::VR_FlatPlay (G->self) && (qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) == 0.0f))
	{
		helping = 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
	{
		// VR_HandGrabUtil_IsHandGrabbing(self, other), VR_Hand_Free(self, other, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED), VRIsHandWeaponless(self, other),
		float t39 = ((!(!(float)((int)self->vrbits0 & (int)qk::VR_HANDFREE_GUNGRIP))) * (other != 0.0f)) +
		            ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (other == 0.0f));
		t20 = qc::VR_Hand_Free (G->self, other, 12.0f);
		float t36 = ((self->weapon * (other != 0.0f)) + (self->weapon2 * (other == 0.0f))) == 0.0f;
		float t38 = !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		float t41 = bi::weaponanygrip (G->self, other);
		bi::dprint (bi::sprintf (qstr::embedhold_the_other_hand_helps_g,
		                         helping,
		                         t39,
		                         t20,
		                         t36,
		                         t38,
		                         t41,
		                         other == 0.0f ? self->vr_hold_kind_off : self->vr_hold_kind_main));
	}
	// entity w = CreateThrownWeapon(self, wid, flags - (flags & QVR_WPNFLAG_SAW_STATE), inst, VRGetHandPos(xHand), VRGetHandRot(xHand),
	glm::vec3 v6 = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	               (self->offhandpos * float (xHand == qk::cVR_OffHand));
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	// (QVR_WPNFLAG_SAW_STATE and QVR_WPNFLAG_FOREGRIP_CARRIED are the hand's, not the gun's: the latter is vr_hold_offgrip below)
	int w = QCALLI (qc::CreateThrownWeapon,
	                G->self,
	                wid,
	                flags - (float)((int)flags & ((int)qk::QVR_WPNFLAG_SAW_STATE | foregripCarried)),
	                inst,
	                v6,
	                (self->handrot * float (xHand != qk::cVR_OffHand)) +
	                    (self->offhandrot * float (xHand == qk::cVR_OffHand)),
	                glm::vec3 (0.0f, 0.0f, 0.0f),
	                glm::vec3 (0.0f, 0.0f, 0.0f));
	if (w == G->world.ofs ())
	{
		return 0.0f;
	}
	// (taken back: a regrip, not a pickup)
	Ent (w).set (&qfields::vr_wpn_from, G->self);
	// (its blow is dealt)
	Ent (w).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	Ent (w).set (&qfields::throwdmgspeed, qc::VR_Throw_DmgSpeed ());
	G->vr_embed_stabbing = 1.0f;
	stuck = bi::embedstick (Ent (w), m, xAt, xVel, xHand);
	G->vr_embed_stabbing = 0.0f;
	if (stuck <= 0.0f)
	{
		G->vr_embed_gap = E (w)->vr_stick_depth;
		// (the weapon's record is the hand's still)
		bi::remove (Ent (w));
		return stuck;
	}
	if (qc::VR_AxeStick_BoneCut (m, E (w)->vr_stick_bone) != 0.0f)
	{
		qc::VR_Embed_Say (Str (QI (bi::sprintf (qstr::not_stuck_the_part_it_went, E (w)->vr_stick_bone).bits ())));
		bi::remove (Ent (w));
		return 0.0f;
	}
	if (!helping && qc::VR_Embed_FlatOtherCanJoin (Ent (w), G->self, other))
	{
		helping = 1.0f;
	}
	qc::VRSetHandEmpty (G->self, xHand);
	qc::VRHandStopFiring (G->self, xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	qc::VR_Embed_TakeHand (Ent (w), G->self, xHand);
	if ((int)flags & foregripCarried)
		Ent (w).set (&qfields::vr_hold_offgrip, (float)((int)E (w)->vr_hold_offgrip | (int)qc::VR_Embed_Bit (xHand)));
	if (helping != 0.0f)
	{
		qc::VR_Embed_TakeHand (Ent (w), G->self, other);
	}
	t20 = qbi::vlen (xVel);
	t20 = t20 / qc::VRMetersToUnits ();
	falls.get ().stagger = fallMomentum (self, xHand, m); // fallstick (4): a fall's stab knocks him down (collapseUnder)
	qc::VR_Embed_Stagger (Ent (w), m, xVel, t20);
	falls.get ().stagger = 0.0f;
	return 1.0f;
}

// vr_embedhold.qc:1802
void VR_Embed_BlowsDone (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_BlowsDone);
	const Ent self = game::self ();
	int m = G->vr_embed_host.ofs ();
	G->vr_embed_host = G->world;
	if (m == G->world.ofs ())
	{
		return;
	}
	if (qc::VR_Embed_Try (xHand, Ent (m), G->vr_embed_hostmodel, G->vr_embed_at, G->vr_embed_vel) < 0.0f)
	{
		float until = G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_touch_wait));
		if (xHand == qk::cVR_MainHand)
		{
			self.set (&qfields::vr_embed_wait_main, Ent (m));
			self.set (&qfields::vr_embed_waitto_main, until);
			self.set (&qfields::vr_embed_waitat_main, G->vr_embed_at);
			self.set (&qfields::vr_embed_waitvel_main, G->vr_embed_vel);
			self.set (&qfields::vr_embed_waitmdl_main, G->vr_embed_hostmodel);
			return;
		}
		self.set (&qfields::vr_embed_wait_off, Ent (m));
		self.set (&qfields::vr_embed_waitto_off, until);
		self.set (&qfields::vr_embed_waitat_off, G->vr_embed_at);
		self.set (&qfields::vr_embed_waitvel_off, G->vr_embed_vel);
		self.set (&qfields::vr_embed_waitmdl_off, G->vr_embed_hostmodel);
	}
}

// vr_embedhold.qc:1833
void VR_Embed_WaitFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_WaitFrame);
	const Ent self = game::self ();
	float ternary_77511, t0;
	float main_ = xHand == qk::cVR_MainHand;
	int m = main_ != 0.0f ? self->vr_embed_wait_main.ofs () : self->vr_embed_wait_off.ofs ();
	if (m == G->world.ofs ())
	{
		return;
	}
	// float r = cvar_hget(cvarh_vr_embed) ? VR_Embed_Try(xHand, m, main ? self.vr_embed_waitmdl_main : self.vr_embed_waitmdl_off, main ? self.vr_embed_waitat_main : s
	if (qbi::cvar_hget (G->cvarh_vr_embed) != 0.0f)
	{
		float ternary_77504 = main_ != 0.0f ? self->vr_embed_waitmdl_main : self->vr_embed_waitmdl_off;
		t0 = qc::VR_Embed_Try (xHand,
		                       Ent (m),
		                       ternary_77504,
		                       main_ != 0.0f ? self->vr_embed_waitat_main : self->vr_embed_waitat_off,
		                       main_ != 0.0f ? self->vr_embed_waitvel_main : self->vr_embed_waitvel_off);
		ternary_77511 = t0;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	float r = ternary_77511;
	if ((r < 0.0f) && (G->time < (main_ != 0.0f ? self->vr_embed_waitto_main : self->vr_embed_waitto_off)))
	{
		return;
	}
	if (r < 0.0f)
	{
		t0 = 0.00999999978f * qc::VRMetersToUnits ();
		float cmOff = G->vr_embed_gap / t0;
		qc::VR_Embed_Say (Str (QI (
		    bi::sprintf (qstr::blow_at_s_not_stuck_the, E (m)->classname.bits (), cmOff, qbi::cvar_hget (G->cvarh_vr_embed_touch))
		        .bits ())));
		if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::embedhold_blow_at_s_not_stuck, E (m)->classname.bits (), cmOff));
		}
	}
	if (main_ != 0.0f)
	{
		self.set (&qfields::vr_embed_wait_main, G->world);
		return;
	}
	self.set (&qfields::vr_embed_wait_off, G->world);
}

// p's hand holds something stuck in a body (VR_HOLD_EMBED, IID_WETSUIT_'s number)
bool VR_Embed_HandHolds (Ent p, float xHand)
{
	QCPP_VM ();
	return (xHand == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main) == qk::VR_HOLD_EMBED;
}

// (player11) What p's hands hold stuck in a body comes out of it, back into the hand that holds it: the level's end, a
// teleporter, a see-through portal. The view's vectors stay as they were: a teleporter throws you out along v_forward
// after it calls this, and taking the weapon turns them.
void VR_Embed_TakeBack (Ent p, Str xWhy)
{
	QCPP_VM ();
	const Ent was = G->self;
	const glm::vec3 forwardWas = G->v_forward;
	const glm::vec3 rightWas = G->v_right;
	const glm::vec3 upWas = G->v_up;
	for (const float hand : {1.0f, 0.0f})
	{
		const Ent held (hand == qk::cVR_OffHand ? E (p)->vr_hold_ent_off.ofs () : E (p)->vr_hold_ent_main.ofs ());
		if (qc::VR_Embed_HandHolds (p, hand) && qc::VR_Embed_HeldBy (held, p, hand) != 0.0f)
			qc::VR_Embed_Free (held, xWhy);
	}
	G->self = was;
	G->v_forward = forwardWas;
	G->v_right = rightWas;
	G->v_up = upWas;
}

// vr_embedhold.qc:1867
void VR_Embed_LevelEnd (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_LevelEnd);
	qc::VR_Embed_TakeBack (p, qstr::the_level_ends);
	qc::VR_Skewer_AllOff (p);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
