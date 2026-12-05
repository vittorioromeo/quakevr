// vr_embedhold.cpp -- the game code of QuakeC's vr_embedhold.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "../vr/vr_mem.hpp"

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
constexpr game::StrImm embedprop_s_pulls_s_0f_n {58344}; // "embedprop: %s pulls %s %.0f N of %.0f, the wound %.1f uni..."
constexpr game::StrImm embedspring_s_pull_0f_n_now {58341}; // "embedspring: %s pull %.0f N now, %.0f N at most (%.0f kg)..."
constexpr game::StrImm flat_pull_g_1f_units_in {58325}; // "flat pull %g: %.1f units in"
constexpr game::StrImm its_holder_is_dead_or_gone {58365}; // "its holder is dead or gone"
constexpr game::StrImm let_go {53514}; // "let go"
constexpr game::StrImm m_s {58375}; // "m/s"
constexpr game::StrImm may_stay_in {58389}; // "may stay in"
constexpr game::StrImm n2f_s_amount_2f_skewer_2f {58339}; // ": %.2f s, amount %.2f (skewer %.2f, %g hands)"
constexpr game::StrImm n2h_mode {58345}; // "2h_mode"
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
	if ((xHand == G->cVR_OffHand ? E (p)->weapon2 : E (p)->weapon) != 0.0f)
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
	if (!felledByFall (h) || E (h)->health <= 0.0f || E (h)->vr_knockdown == 0.0f || E (e)->vr_stick_embed != G->TRUE_)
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
	    E (h)->solid == solidNot || E (h)->solid == solidBsp || !((int)E (h)->flags & (int)G->FL_MONSTER_))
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
FallBlow fallBlow;
float staggerMomentum = 0.0f; // (VR_Embed_Try's blow's momentum, for VR_Embed_Stagger it calls)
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
Collapse collapses[collapseSlots];

// (gemrev 2.10) The blow and the collapses name hosts by edict and times on the server's clock: a new map or a loaded
// game (vr_mem.hpp's ServerWorld) forgets them, or another monster in a slot (sooner on the clock) matched them.
void forgetFalls ()
{
	fallBlow = FallBlow {};
	staggerMomentum = 0.0f;
	for (Collapse& c : collapses)
		c = Collapse {};
}
qvr::mem::Reset fallsReset {"embedhold", qvr::mem::ResetEvent::ServerWorld, qvr::mem::ResetPhase::State, &forgetFalls};

// `h` is going down under a fall's stab now (vr_embed_fall_collapse_time): a hand's hold on its blade puts no force on
// him meanwhile (VR_Embed_Spring), and his fall turning the blade is no yank.
bool collapsing (const Ent h)
{
	QCPP_VM ();
	for (const Collapse& c : collapses)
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
	for (const Collapse& c : collapses)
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
	const FallBlow& f = fallBlow;
	return f.player == p.ofs () && f.hand == xHand && f.host == m.ofs () && G->time >= f.time && G->time - f.time <= fallBlowKeep
	           ? f.momentum
	           : 0.0f;
}

// `m` going down under a fall's stab from now: for vr_embed_fall_collapse_time the hold puts no force on him, and the
// blade stuck in him meets the floor (its capsule: vr_embed_blade_collide 2, box3d::ragdollBladeWindow).
void noteCollapse (const Ent m)
{
	QCPP_VM ();
	Collapse* slot = &collapses[0];
	for (Collapse& c : collapses)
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
} // namespace

namespace qc
{

// vr_embedhold.qc:122
float VR_Embed_PropHost (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_PropHost);
	float t0, t1;
	// return cvar_hget(cvarh_vr_embed_props) && VR_Crate_Is(m) && m.carry_player == world && m.solid == SOLID_BBOX;
	t0 = qbi::cvar_hget (G->cvarh_vr_embed_props);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Crate_Is (m);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = E (m)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (m)->solid == G->VR_ATT_DAGGER_;
	}
	return t0 && t1;
}

// vr_embedhold.qc:128
float VR_Embed_InProp (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_InProp);
	float t0;
	// return e.vr_stick_kind == AXESTICK_PROP && cvar_hget(cvarh_vr_embed_props) && VR_Crate_Is(e.vr_stick_ent);
	t0 = E (e)->vr_stick_kind == G->VR_ATT_DAGGER_ && qbi::cvar_hget (G->cvarh_vr_embed_props);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Crate_Is (E (e)->vr_stick_ent);
	}
	return t0 && F (OFS_RETURN);
}

// vr_embedhold.qc:148
float VR_Embed_Bit (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Bit);
	float ternary;
	// return xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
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
	// return e.vr_hold_hands != 0;
	return E (e)->vr_hold_hands != 0.0f;
}

// vr_embedhold.qc:159
float VR_Embed_HeldBy (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HeldBy);
	float t0;
	int t1 = I (77503); // (read before written on a path: the VM's slot)
	// return e != world && e.vr_hold_player == xPlayer && (e.vr_hold_hands & VR_Embed_Bit(xHand)) && VR_AxeStick_IsStuck(e);
	t0 = e != G->world;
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
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (e);
	}
	return t0 && F (OFS_RETURN);
}

// vr_embedhold.qc:165
float VR_Embed_HandMayStrike (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandMayStrike);
	float ternary;
	// return time >= (xHand == cVR_MainHand ? p.vr_embed_quiet_main : p.vr_embed_quiet_off);
	if (xHand == G->TRUE_)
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
	float t0;
	glm::vec3 ternary, v3;
	// if(!VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay (p);
	if (!QI (t0))
	{
		// return VRGetEntHandPos(p, xHand);
		return (E (p)->handpos * float (xHand != G->cVR_OffHand)) + (E (p)->offhandpos * float (xHand == G->cVR_OffHand));
	}
	// return p.origin + (xHand == cVR_MainHand ? e.vr_hold_flatrel_main : e.vr_hold_flatrel_off) - e.vr_stick_dir * e.vr_hold_flatr;
	v3 = E (p)->origin;
	if (xHand == G->TRUE_)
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
	float t7 = F (83308); // (read before written on a path: the VM's slot)
	float bits, t0, t3;
	int t4 = I (83305); // (read before written on a path: the VM's slot)
	// float bits = 0;
	bits = 0.0f;
	// if((e.vr_hold_hands & 1) && VRGetEntFireButtonPressed(p, cVR_OffHand))
	t0 = (float)((int)E (e)->vr_hold_hands & (int)1.0f);
	if (t0 != 0.0f)
	{
		t3 = E (p)->button3;
		t4 = QI ((E (p)->button0 * 0.0f) + t3);
	}
	if (t0 && QF (t4))
	{
		// bits = bits | 1;
		bits = (float)((int)bits | (int)1.0f);
	}
	// if((e.vr_hold_hands & 2) && VRGetEntFireButtonPressed(p, cVR_MainHand))
	t0 = (float)((int)E (e)->vr_hold_hands & (int)2.0f);
	if (t0 != 0.0f)
	{
		t4 = QI (E (p)->button0);
		t7 = QF (t4) + (E (p)->button3 * 0.0f);
	}
	if (t0 && t7)
	{
		// bits = bits | 2;
		bits = (float)((int)bits | (int)2.0f);
	}
	// return bits;
	return bits;
}

// vr_embedhold.qc:199
void VR_Embed_FlatPull (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatPull);
	float fire, fresh, cycling, ternary, released, tapped, ternary_77507, dist, tp, th, t, back, t0, t1, t2;
	glm::vec3 out, v0;
	// float fire = VR_Embed_FlatFire(e, p);
	fire = qc::VR_Embed_FlatFire (e, p);
	// float fresh = fire & ~e.vr_hold_flatfire;
	fresh = (float)((int)fire & (int)(-1.0f - E (e)->vr_hold_flatfire));
	// if(VR_PropFire_Capable(e))
	t0 = qc::VR_PropFire_Capable (e) != 0.0f;
	if (QI (t0))
	{
		// if(fresh)
		if (fresh != 0.0f)
		{
			// float cycling = ((fresh & 2) && time < p.attack_finished) || ((fresh & 1) && time < p.offhand_attack_finished);
			t0 = (float)((int)fresh & (int)2.0f);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = G->time < E (p)->attack_finished;
			}
			t0 = t0 && t1;
			if (!QI (t0))
			{
				t1 = (float)((int)fresh & (int)1.0f);
				t2 = t1 != 0.0f;
				if (QI (t2))
				{
					t2 = G->time < E (p)->offhand_attack_finished;
				}
				t1 = t1 && t2;
			}
			cycling = t0 || t1;
			// e.vr_hold_flatpress = cycling ? 0 : time;
			if (cycling != 0.0f)
			{
				ternary = 0.0f;
			}
			else
			{
				ternary = G->time;
			}
			e.set (&qfields::vr_hold_flatpress, ternary);
		}
		// float released = e.vr_hold_flatfire & ~fire;
		t1 = -1.0f - fire;
		released = (float)((int)E (e)->vr_hold_flatfire & (int)t1);
		// float tapped = released && e.vr_hold_flatpress > 0 && time - e.vr_hold_flatpress <= max(0.01, cvar_hget(cvarh_vr_flat_embed_fire_tap)) &&
		t0 = released != 0.0f;
		if (QI (t0))
		{
			t0 = E (e)->vr_hold_flatpress > 0.0f;
		}
		t0 = released && t0;
		if (QI (t0))
		{
			t1 = G->time - E (e)->vr_hold_flatpress;
			t1 = t1 <= qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_flat_embed_fire_tap));
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// e.vr_pfire_shot < e.vr_hold_flatpress - frametime * 1.5;
			t1 = E (e)->vr_pfire_shot < (E (e)->vr_hold_flatpress - (G->frametime * 1.5f));
		}
		tapped = t0 && t1;
		// fresh = tapped ? released : 0;
		if (tapped != 0.0f)
		{
			ternary_77507 = released;
		}
		else
		{
			ternary_77507 = 0.0f;
		}
		fresh = ternary_77507;
	}
	// e.vr_hold_flatfire = fire;
	e.set (&qfields::vr_hold_flatfire, fire);
	// float dist = max(0, cvar_hget(cvarh_vr_flat_embed_pull));
	dist = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_embed_pull));
	// float tp = max(0.01, cvar_hget(cvarh_vr_flat_embed_pull_time));
	tp = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_flat_embed_pull_time));
	// float th = max(0, cvar_hget(cvarh_vr_flat_embed_pull_hold));
	th = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_embed_pull_hold));
	// if(fresh && !e.vr_hold_flatt && dist > 0)
	t0 = fresh != 0.0f;
	if (QI (t0))
	{
		t0 = !E (e)->vr_hold_flatt;
	}
	if ((fresh && t0) && (dist > 0.0f))
	{
		// e.vr_hold_flatt = time;
		e.set (&qfields::vr_hold_flatt, G->time);
		// e.vr_hold_flatslide0 = e.vr_stick_slide;
		e.set (&qfields::vr_hold_flatslide0, E (e)->vr_stick_slide);
		// e.vr_hold_flatback = -1;
		e.set (&qfields::vr_hold_flatback, -1.0f);
		// e.vr_hold_flatpulls = e.vr_hold_flatpulls + 1;
		e.set (&qfields::vr_hold_flatpulls, E (e)->vr_hold_flatpulls + 1.0f);
		// if(cvar_hget(cvarh_vr_debug_axestick))
		t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("embedhold: flat pull %g on %s, %.1f units in\n", e.vr_hold_flatpulls, e.netname, e.vr_stick_depth + e.vr_stick_slide));
			bi::dprint (bi::sprintf (qstr::embedhold_flat_pull_g_on_s,
			                         E (e)->vr_hold_flatpulls,
			                         E (e)->netname.bits (),
			                         E (e)->vr_stick_depth + E (e)->vr_stick_slide));
		}
		// VR_Embed_Say(sprintf("flat pull %g: %.1f units in", e.vr_hold_flatpulls, e.vr_stick_depth + e.vr_stick_slide));
		qc::VR_Embed_Say (Str (QI (
		    bi::sprintf (qstr::flat_pull_g_1f_units_in, E (e)->vr_hold_flatpulls, E (e)->vr_stick_depth + E (e)->vr_stick_slide)
		        .bits ())));
	}
	// if(!e.vr_hold_flatt)
	if (!QI (E (e)->vr_hold_flatt))
	{
		// e.vr_hold_flatr = 0;
		e.set (&qfields::vr_hold_flatr, 0.0f);
		// return;
		return;
	}
	// float t = time - e.vr_hold_flatt;
	t = G->time - E (e)->vr_hold_flatt;
	// if(t < tp)
	if (t < tp)
	{
		// e.vr_hold_flatr = dist * t / tp;
		e.set (&qfields::vr_hold_flatr, (dist * t) / tp);
		// return;
		return;
	}
	// if(t < tp + th)
	if (t < (tp + th))
	{
		// e.vr_hold_flatr = dist;
		e.set (&qfields::vr_hold_flatr, dist);
		// return;
		return;
	}
	// if(e.vr_hold_flatback < 0)
	if (E (e)->vr_hold_flatback < 0.0f)
	{
		// vector out = e.vr_stick_dir * min(0, e.vr_stick_slide - e.vr_hold_flatslide0);
		v0 = E (e)->vr_stick_dir;
		out = v0 * qbi::min_ (0.0f, E (e)->vr_stick_slide - E (e)->vr_hold_flatslide0);
		// e.vr_hold_flatrel_off = e.vr_hold_flatrel_off + out;
		e.set (&qfields::vr_hold_flatrel_off, E (e)->vr_hold_flatrel_off + out);
		// e.vr_hold_flatrel_main = e.vr_hold_flatrel_main + out;
		e.set (&qfields::vr_hold_flatrel_main, E (e)->vr_hold_flatrel_main + out);
		// e.vr_hold_flatback = max(0, dist + min(0, e.vr_stick_slide - e.vr_hold_flatslide0));
		t0 = dist + qbi::min_ (0.0f, E (e)->vr_stick_slide - E (e)->vr_hold_flatslide0);
		e.set (&qfields::vr_hold_flatback, qbi::max_ (0.0f, t0));
	}
	// float back = (t - tp - th) / tp;
	back = ((t - tp) - th) / tp;
	// if(back >= 1)
	if (back >= 1.0f)
	{
		// e.vr_hold_flatt = 0;
		e.set (&qfields::vr_hold_flatt, 0.0f);
		// e.vr_hold_flatr = 0;
		e.set (&qfields::vr_hold_flatr, 0.0f);
		// return;
		return;
	}
	// e.vr_hold_flatr = e.vr_hold_flatback * (1 - back);
	t0 = E (e)->vr_hold_flatback * (1.0f - back);
	e.set (&qfields::vr_hold_flatr, t0);
	// };
}

// vr_embedhold.qc:280
float VR_Embed_FlatGap (Ent e, Ent p, float xHand, float xIn, glm::vec3 xWent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatGap);
	float gap, ternary, more, t0, t1;
	glm::vec3 seen, ternary_77511, step, eyeNext, next;
	// float gap = xHand == cVR_MainHand ? p.vr_embed_armpast_y : p.vr_embed_armpast_x;
	if (xHand == G->TRUE_)
	{
		ternary = E (p)->vr_embed_armpast.y;
	}
	else
	{
		ternary = E (p)->vr_embed_armpast.x;
	}
	gap = ternary;
	// vector seen = xHand == cVR_MainHand ? p.vr_embed_armseenmain : p.vr_embed_armseenoff;
	if (xHand == G->TRUE_)
	{
		ternary_77511 = E (p)->vr_embed_armseenmain;
	}
	else
	{
		ternary_77511 = E (p)->vr_embed_armseenoff;
	}
	seen = ternary_77511;
	// if(!vr_embed_fgarmed || seen == '0 0 0')
	if ((!G->vr_embed_fgarmed) || qveq (seen, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return gap;
		return gap;
	}
	// vector step = p.origin + p.view_ofs - vr_embed_fgroot;
	step = (E (p)->origin + E (p)->view_ofs) - G->vr_embed_fgroot;
	// vector eyeNext = p.vr_embed_armeye + step;
	eyeNext = E (p)->vr_embed_armeye + step;
	// vector next = e.origin + xWent + e.vr_stick_dir * xIn;
	next = (E (e)->origin + xWent) + (E (e)->vr_stick_dir * xIn);
	// float more = (vlen(next - eyeNext) - vlen(seen - p.vr_embed_armeye)) / (0.01 * VRMetersToUnits());
	t0 = qbi::vlen (next - eyeNext);
	t0 = t0 - qbi::vlen (seen - E (p)->vr_embed_armeye);
	t1 = 0.00999999978f * qc::VRMetersToUnits ();
	more = t0 / t1;
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 4 && xIn == 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 4.0f;
	if (t0 && (xIn == 0.0f))
	{
		// vlen(next - seen), vlen(eyeNext - p.vr_embed_armeye)));
		t0 = qbi::vlen (next - seen);
		F (OFS_RETURN) = qbi::vlen (eyeNext - E (p)->vr_embed_armeye);
		bi::dprint (bi::sprintf (qstr::embedhold_flat_gap_hand_g_1f, xHand, gap, more, t0, F (OFS_RETURN)));
	}
	// return gap + more;
	return gap + more;
}

// vr_embedhold.qc:301
void VR_Embed_SetG0 (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_SetG0);
	float from, t0, t1;
	glm::vec3 rel, at, gap, v0, v3, v4;
	// if(VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay (p) != 0.0f;
	if (QI (t0))
	{
		// vector rel = e.origin - p.origin;
		rel = E (e)->origin - E (p)->origin;
		// if(xHand == cVR_MainHand)
		if (xHand == G->TRUE_)
		{
			// e.vr_hold_flatrel_main = rel;
			e.set (&qfields::vr_hold_flatrel_main, rel);
			// else
			// e.vr_hold_flatrel_off = rel;
		}
		else
		{
			e.set (&qfields::vr_hold_flatrel_off, rel);
			// e.vr_hold_flatt = 0;
		}
		e.set (&qfields::vr_hold_flatt, 0.0f);
		// e.vr_hold_flatr = 0;
		e.set (&qfields::vr_hold_flatr, 0.0f);
	}
	// vector at = VR_Embed_HandPos(e, p, xHand);
	at = qc::VR_Embed_HandPos (e, p, xHand);
	// float from = max(vlen(at - e.vr_stick_at), vlen(e.origin - e.vr_stick_at)) + e.vr_stick_slide;
	t0 = qbi::vlen (at - E (e)->vr_stick_at);
	from = qbi::max_ (t0, qbi::vlen (E (e)->origin - E (e)->vr_stick_at)) + E (e)->vr_stick_slide;
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// e.vr_hold_distmain = from;
		e.set (&qfields::vr_hold_distmain, from);
		// e.vr_hold_lastmain = at;
		e.set (&qfields::vr_hold_lastmain, at);
		// else
		// e.vr_hold_distoff = from;
	}
	else
	{
		e.set (&qfields::vr_hold_distoff, from);
		// e.vr_hold_lastoff = at;
		e.set (&qfields::vr_hold_lastoff, at);
		// e.vr_hold_lastwound = e.vr_stick_at;
	}
	e.set (&qfields::vr_hold_lastwound, E (e)->vr_stick_at);
	// e.vr_hold_lastorg = p.origin;
	e.set (&qfields::vr_hold_lastorg, E (p)->origin);
	// e.vr_hold_lasthost = e.vr_stick_ent.origin;
	v0 = E (E (e)->vr_stick_ent)->origin;
	e.set (&qfields::vr_hold_lasthost, v0);
	// if(VR_Embed_Bit(xHand) == e.vr_hold_handle)
	F (OFS_RETURN) = qc::VR_Embed_Bit (xHand);
	if (F (OFS_RETURN) == E (e)->vr_hold_handle)
	{
		// e.vr_hold_rot0 = VRGetEntHandRot(p, xHand); // (the leeway turns it from here: vr_axestick.cpp place)
		v4 = (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand));
		e.set (&qfields::vr_hold_rot0, v4);
		// vector gap = at - e.origin;
		gap = at - E (e)->origin;
		// e.vr_hold_err = gap * e.vr_stick_dir;
		e.set (&qfields::vr_hold_err, qdot (gap, E (e)->vr_stick_dir));
		// e.vr_hold_off = gap - e.vr_stick_dir * e.vr_hold_err;
		v3 = gap - (E (e)->vr_stick_dir * E (e)->vr_hold_err);
		e.set (&qfields::vr_hold_off, v3);
		// e.vr_hold_slack = e.vr_hold_err;
		e.set (&qfields::vr_hold_slack, E (e)->vr_hold_err);
		// e.vr_hold_offslack = vlen(e.vr_hold_off);
		e.set (&qfields::vr_hold_offslack, qbi::vlen (E (e)->vr_hold_off));
		// if(VR_Embed_InProp(e))
		t1 = qc::VR_Embed_InProp (e) != 0.0f;
		if (QI (t1))
		{
			// e.vr_hold_propon = FALSE; // (the crate's pull takes its hold again: VR_Embed_PropSpring)
			e.set (&qfields::vr_hold_propon, 0.0f);
			// e.vr_hold_axial = 0;
			e.set (&qfields::vr_hold_axial, 0.0f);
			// embedprophold(e.vr_stick_ent, p, xHand, '0 0 0', '0 0 0', '0 0 0', -1, 0);
			bi::embedprophold (E (e)->vr_stick_ent,
			                   p,
			                   xHand,
			                   glm::vec3 (0.0f, 0.0f, 0.0f),
			                   glm::vec3 (0.0f, 0.0f, 0.0f),
			                   glm::vec3 (0.0f, 0.0f, 0.0f),
			                   -1.0f,
			                   0.0f);
		}
		// };
	}
}

// vr_embedhold.qc:355
void VR_Embed_Haptic (Ent p, float xHand, float xFor, float xFreq, float xAmp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Haptic);
	// entity was = self;
	// self = p;
	const SelfScope selfScope (p);
	// haptic(xHand, 0.0, xFor, xFreq, xAmp);
	bi::haptic (xHand, 0.0f, xFor, xFreq, xAmp);
	// self = was;
	// };
}

// vr_embedhold.qc:364
void VR_Embed_TakeHand (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_TakeHand);
	float ternary, bit, st, t0;
	int t1;
	// VR_Hand_Busy(xPlayer, xHand, VR_HOLD_EMBED, e, "embedded blade");
	qc::VR_Hand_Busy (xPlayer, xHand, G->IID_WETSUIT_, e, qstr::embedded_blade);
	// if(VR_Hand_Kind(xPlayer, xHand) != VR_HOLD_EMBED)
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_kind_main;
	}
	if (ternary != G->IID_WETSUIT_)
	{
		// return;
		return;
	}
	// float bit = VR_Embed_Bit(xHand);
	bit = qc::VR_Embed_Bit (xHand);
	// e.vr_hold_player = xPlayer;
	e.set (&qfields::vr_hold_player, xPlayer);
	// e.vr_hold_hands = e.vr_hold_hands | bit;
	e.set (&qfields::vr_hold_hands, (float)((int)E (e)->vr_hold_hands | (int)bit));
	// if(!e.vr_hold_handle)
	if (!QI (E (e)->vr_hold_handle))
	{
		// e.vr_hold_handle = bit;
		e.set (&qfields::vr_hold_handle, bit);
	}
	// (a hand taking a stuck gun takes its handle, VR_RevGrip_Embed; VR_Embed_Try marks a blow's hand that held it off its grip)
	e.set (&qfields::vr_hold_offgrip, (float)((int)E (e)->vr_hold_offgrip & ~(int)bit));
	// e.vr_hold_last = time;
	e.set (&qfields::vr_hold_last, G->time);
	// e.vr_hold_flatfire = VR_Embed_FlatFire(e, xPlayer); // (a fire button still held from the blow is no pull: a fresh press is)
	e.set (&qfields::vr_hold_flatfire, qc::VR_Embed_FlatFire (e, xPlayer));
	// e.vr_hold_flatpress = 0; // (nor its let-go a tap: embedfire)
	e.set (&qfields::vr_hold_flatpress, 0.0f);
	// e.vr_hold_tugv = 0;
	e.set (&qfields::vr_hold_tugv, 0.0f);
	// e.vr_hold_carried = 0;
	e.set (&qfields::vr_hold_carried, 0.0f);
	// e.vr_hold_carrying = FALSE;
	e.set (&qfields::vr_hold_carrying, 0.0f);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// e.vr_hold_gapmain = 1000000;
		e.set (&qfields::vr_hold_gapmain, 1000000.0f);
		// e.vr_hold_gapat_y = time;
		QSETF (e, fld::vr_hold_gapat_y, 251120, G->time);
		// else
		// e.vr_hold_gapoff = 1000000;
	}
	else
	{
		e.set (&qfields::vr_hold_gapoff, 1000000.0f);
		// e.vr_hold_gapat_x = time;
		QSETF (e, fld::vr_hold_gapat_x, 251125, G->time);
		// VR_Embed_SetG0(e, xPlayer, xHand);
	}
	qc::VR_Embed_SetG0 (e, xPlayer, xHand);
	// float st = VR_EMBED_ST_RELEASE;
	st = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// if(!VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand) || clientpref(xPlayer, cvarh_vr_weapon_grip_mode) == 1 || vr_grip_sticky_test)
	t1 = QI ((float)((int)E (xPlayer)->vrbits0 & (int)G->FL_CLIENT_));
	t0 = !(((!(!QF (t1))) * (xHand != G->cVR_OffHand)) +
	       ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand)));
	if (!QI (t0))
	{
		t1 = QI (bi::clientpref (xPlayer, G->cvarh_vr_weapon_grip_mode) == 1.0f);
	}
	if ((t0 || QF (t1)) || G->vr_grip_sticky_test)
	{
		// st = 0;
		st = 0.0f;
	}
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// e.vr_hold_stmain = st;
		e.set (&qfields::vr_hold_stmain, st);
		// else
		// e.vr_hold_stoff = st;
	}
	else
	{
		e.set (&qfields::vr_hold_stoff, st);
		// VR_Embed_Haptic(xPlayer, xHand, 0.08, 50, 0.6);
	}
	qc::VR_Embed_Haptic (xPlayer, xHand, 0.0799999982f, 50.0f, 0.600000024f);
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("embedhold: %s held by hand %g, %.1f units in, axis %v\n", e.netname, xHand, e.vr_stick_depth + e.vr_stick_slide,
		// e.vr_stick_dir));
		bi::dprint (bi::sprintf (qstr::embedhold_s_held_by_hand_g,
		                         E (e)->netname.bits (),
		                         xHand,
		                         E (e)->vr_stick_depth + E (e)->vr_stick_slide,
		                         E (e)->vr_stick_dir));
	}
	// };
}

// vr_embedhold.qc:421
float VR_Embed_FireMargin (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FireMargin);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0;
	// if(e.vr_pfire_shot <= 0 || time - e.vr_pfire_shot > max(0, cvar_hget(cvarh_vr_embed_fire_hold_time)))
	t0 = E (e)->vr_pfire_shot <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->time - E (e)->vr_pfire_shot;
		t1 = t1 > qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_fire_hold_time));
	}
	if (t0 || t1)
	{
		// return 0;
		return 0.0f;
	}
	// return max(0, cvar_hget(cvarh_vr_embed_fire_letgo));
	return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_fire_letgo));
}

// vr_embedhold.qc:431
void VR_Embed_DropHand (Ent e, float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_DropHand);
	float bit, t0;
	int t1 = I (83308); // (read before written on a path: the VM's slot)
	int p;
	// float bit = VR_Embed_Bit(xHand);
	bit = qc::VR_Embed_Bit (xHand);
	// if(!(e.vr_hold_hands & bit))
	if (!QI ((float)((int)E (e)->vr_hold_hands & (int)bit)))
	{
		// return;
		return;
	}
	// entity p = e.vr_hold_player;
	p = E (e)->vr_hold_player.ofs ();
	// if(p != world && e.vr_stick_ent != world)
	t0 = p != G->world.ofs ();
	if (QI (t0))
	{
		t1 = QI (E (e)->vr_stick_ent != G->world);
	}
	if (t0 && QF (t1))
	{
		// ragdolltug(e.vr_stick_ent, p, xHand, 4); // (its spring, if this hand's: VR_Embed_Spring)
		qc::ragdolltug (E (e)->vr_stick_ent, Ent (p), xHand, 4.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		// embedprophold(e.vr_stick_ent, p, xHand, '0 0 0', '0 0 0', '0 0 0', -1, 0); // (and a crate's hold: VR_Embed_PropSpring)
		bi::embedprophold (E (e)->vr_stick_ent,
		                   Ent (p),
		                   xHand,
		                   glm::vec3 (0.0f, 0.0f, 0.0f),
		                   glm::vec3 (0.0f, 0.0f, 0.0f),
		                   glm::vec3 (0.0f, 0.0f, 0.0f),
		                   -1.0f,
		                   0.0f);
	}
	// e.vr_hold_hands = e.vr_hold_hands - bit;
	e.set (&qfields::vr_hold_hands, E (e)->vr_hold_hands - bit);
	e.set (&qfields::vr_hold_offgrip, (float)((int)E (e)->vr_hold_offgrip & ~(int)bit));
	// if(e.vr_hold_handle == bit)
	if (E (e)->vr_hold_handle == bit)
	{
		// e.vr_hold_handle = e.vr_hold_hands; // (the other's, if it is on it; it holds on where it is)
		e.set (&qfields::vr_hold_handle, E (e)->vr_hold_hands);
	}
	// if(!e.vr_hold_hands)
	if (!QI (E (e)->vr_hold_hands))
	{
		// e.vr_hold_player = world;
		e.set (&qfields::vr_hold_player, G->world);
		// e.vr_stick_goal = 0;
		e.set (&qfields::vr_stick_goal, 0.0f);
		// e.vr_hold_tether = FALSE;
		e.set (&qfields::vr_hold_tether, 0.0f);
		// e.vr_stick_shake = 0;
		e.set (&qfields::vr_stick_shake, 0.0f);
	}
	// if(p != world)
	if (p != G->world.ofs ())
	{
		// VR_Hand_Unbusy(p, xHand, VR_HOLD_EMBED, xWhy);
		qc::VR_Hand_Unbusy (Ent (p), xHand, G->IID_WETSUIT_, xWhy);
	}
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("embedhold: hand %g off %s: %s\n", xHand, e.netname, xWhy));
		bi::dprint (bi::sprintf (qstr::embedhold_hand_g_off_s_s, xHand, E (e)->netname.bits (), xWhy));
	}
	// };
}

// vr_embedhold.qc:467
void VR_Embed_DropHands (Ent e, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_DropHands);
	// VR_Embed_DropHand(e, cVR_OffHand, xWhy);
	qc::VR_Embed_DropHand (e, G->cVR_OffHand, xWhy);
	// VR_Embed_DropHand(e, cVR_MainHand, xWhy);
	qc::VR_Embed_DropHand (e, G->TRUE_, xWhy);
	// };
}

// vr_embedhold.qc:475
void VR_Embed_Free (Ent e, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Free);
	float t1 = F (83308); // (read before written on a path: the VM's slot)
	float hand, ternary, ternary_77504, t0;
	int p, host, was, b, ternary_77511;
	glm::vec3 dir;
	// entity p = e.vr_hold_player;
	p = E (e)->vr_hold_player.ofs ();
	// float hand = (e.vr_hold_handle ? e.vr_hold_handle : e.vr_hold_hands) == 2 ? cVR_MainHand : cVR_OffHand;
	if (E (e)->vr_hold_handle != 0.0f)
	{
		ternary = E (e)->vr_hold_handle;
	}
	else
	{
		ternary = E (e)->vr_hold_hands;
	}
	if (ternary == 2.0f)
	{
		ternary_77504 = G->TRUE_;
	}
	else
	{
		ternary_77504 = G->cVR_OffHand;
	}
	hand = ternary_77504;
	// entity host = e.vr_stick_ent;
	host = E (e)->vr_stick_ent.ofs ();
	// vector dir = e.vr_stick_dir;
	dir = E (e)->vr_stick_dir;
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("embedhold: %s comes free: %s, hand %g, %.1f units in\n", e.netname, xWhy, hand, e.vr_stick_depth + e.vr_stick_slide));
		t1 = E (e)->vr_stick_slide;
		bi::dprint (
		    bi::sprintf (qstr::embedhold_s_comes_free_s_hand, E (e)->netname.bits (), xWhy, hand, E (e)->vr_stick_depth + t1));
	}
	// if(cvar_hget(cvarh_vr_debug_embed))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f;
	if (QI (t0))
	{
		// embedsay(sprintf("CAME OUT: %s (%.1f units in)", xWhy, e.vr_stick_depth + e.vr_stick_slide));
		t1 = E (e)->vr_stick_slide;
		bi::embedsay (bi::sprintf (qstr::came_out_s_1f_units_in, xWhy, E (e)->vr_stick_depth + t1));
	}
	// wpnstate (his VR note vrtesthall_2026-12-02_17-36-33): a hand that held it off its grip when it went in takes it
	// back where it holds it (weapongrabspot: carried), not by its handle (propbayonet's open item).
	const bool offGrip = ((int)E (e)->vr_hold_offgrip & (int)qc::VR_Embed_Bit (hand)) != 0;
	// VR_Embed_DropHands(e, xWhy);
	qc::VR_Embed_DropHands (e, xWhy);
	// if(p.classname != "player" || p.health <= 0 || !VR_Hand_Free(p, hand, VR_HANDFREE_LOCKED))
	t0 = QCPP_SNE (E (p)->classname, qstr::player);
	if (!QI (t0))
	{
		t1 = E (p)->health <= 0.0f;
	}
	if ((t0 || t1) || !qc::VR_Hand_Free (Ent (p), hand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// VR_AxeStick_PulledOut(e);
		qc::VR_AxeStick_PulledOut (e);
		// VR_AxeStick_Free(e, '0 0 0');
		qc::VR_AxeStick_Free (e, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// entity was = self;
	was = G->self.ofs ();
	if (ZA_STRCMP (E (e)->classname.c_str (), "thrown_weapon"))
	{
		// sysauditB: a carried blade that went in (the loose bayonet: VR_Embed_Try's) comes out carried again, as it
		// went in; the blow's marks below as a weapon's
		qc::VR_AxeStick_PulledOut (e);
		qc::VR_AxeStick_Free (e, glm::vec3 (0.0f));
		const float quiet = G->vr_carry_quiet;
		G->vr_carry_quiet = G->TRUE_;
		qc::VR_Carry_Start (Ent (p), hand, e);
		G->vr_carry_quiet = quiet;
	}
	else
	{
		// e.vr_grab_by_handle = TRUE;
		e.set (&qfields::vr_grab_by_handle, offGrip ? 0.0f : G->TRUE_);
		// revgripKeep = TRUE; // (the grip it was held by: upright or reversed, vr_revgrip.qc)
		G->revgripKeep = G->TRUE_;
		// wpnthrow_handtouch_impl(hand, e, p, VRGetEntWeaponPtr(p, hand), VRGetEntWeaponFlagsPtr(p, hand)); // (it leaves self the player)
		t0 = QF (qc::VRGetEntWeaponPtr (p, hand));
		qc::wpnthrow_handtouch_impl (hand, e.ofs (), p, QI (t0), QI (QF (qc::VRGetEntWeaponFlagsPtr (p, hand))));
		// revgripKeep = FALSE;
		G->revgripKeep = G->cVR_OffHand;
	}
	// self = p;
	G->self = Ent (p);
	// entity b = VR_Blow(hand);
	b = qc::VR_Blow (game::self (), hand).ofs ();
	// VRSetMeleeHitSoundPlayed(hand, TRUE);
	qc::VRSetMeleeHitSoundPlayed (game::self (), hand, G->TRUE_);
	// b.mh_hit_time = VR_PlayerTime();
	Ent (b).set (&qfields::mh_hit_time, qc::VR_PlayerTime ());
	// b.mh_hit_touch = b.mh_hit_time;
	t1 = QF (QCPP_ADDRESS (b, fld::mh_hit_touch, 251375));
	QCPP_STOREP (QI (t1), QI (E (b)->mh_hit_time));
	// b.mh_hit_ent = host;
	Ent (b).set (&qfields::mh_hit_ent, Ent (host));
	// b.mh_hit_dir = dir * -1;
	Ent (b).set (&qfields::mh_hit_dir, dir * -1.0f);
	// if(host != world && !VR_Melee_HitHas(b, host))
	if (host != G->world.ofs () && !qc::VR_Melee_HitHas (Ent (b), Ent (host)))
	{
		// VR_Melee_HitAdd(b, host, FALSE);
		qc::VR_Melee_HitAdd (Ent (b), Ent (host), G->cVR_OffHand);
	}
	// if(hand == cVR_MainHand)
	if (hand == G->TRUE_)
	{
		// p.vr_embed_quiet_main = time + VR_EMBED_QUIET;
		Ent (p).set (&qfields::vr_embed_quiet_main, G->time + G->VR_COUNTER_PULSE_EVERY_);
		// else
		// p.vr_embed_quiet_off = time + VR_EMBED_QUIET;
	}
	else
	{
		Ent (p).set (&qfields::vr_embed_quiet_off, G->time + G->VR_COUNTER_PULSE_EVERY_);
		// self = was == e ? p : was; // (`e` is gone)
	}
	if (was == e.ofs ())
	{
		ternary_77511 = p;
	}
	else
	{
		ternary_77511 = was;
	}
	G->self = Ent (ternary_77511);
	// };
}

// vr_embedhold.qc:525
float VR_Embed_Grip (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Grip);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float t2 = F (83309); // (read before written on a path: the VM's slot)
	float ternary, t0;
	// if(!VR_AxeStick_IsStuck(e) || !cvar_hget(cvarh_vr_embed) || !(VR_AxeStick_InMonster(e) || VR_Embed_InProp(e)) || VR_AxeStick_Tugging(e) ||
	t0 = !qc::VR_AxeStick_IsStuck (e);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_embed);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qc::VR_AxeStick_InMonster (e);
		t2 = t1 != 0.0f;
		if (!QI (t2))
		{
			F (OFS_RETURN) = qc::VR_Embed_InProp (e);
		}
		t1 = !(t1 || F (OFS_RETURN));
	}
	t0 = (t0 || t1) || qc::VR_AxeStick_Tugging (e);
	if (!QI (t0))
	{
		// (e.vr_hold_player != world && e.vr_hold_player != xPlayer))
		t1 = E (e)->vr_hold_player != G->world && E (e)->vr_hold_player != xPlayer;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_RevGrip_Embed(e, xPlayer, xHand); // (its handle taken upright or reversed, by its blade's way: vr_revgrip.qc)
	qc::VR_RevGrip_Embed (e, xPlayer, xHand);
	// VR_Embed_TakeHand(e, xPlayer, xHand);
	qc::VR_Embed_TakeHand (e, xPlayer, xHand);
	// holdpoint (his VR notes vrtesthall_2026-12-03_01-17-21 to 01-19-11): a hand gripping it away from its handle (beyond
	// vr_weapon_grab_anywhere_min: the leniency a weapon lying about is taken by its handle with) holds it where it grips
	// it, as one that stabbed it in held off its grip (vr_hold_offgrip: the view's pin stays there, VR_Embed_Free carries
	// it there once out); it pulls by the same rules (the hold's geometry is the hand's own, VR_Embed_SetG0). VR only:
	// flat play's hands are put on its handle.
	if ((xHand == G->cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main) == G->IID_WETSUIT_ &&
	    !qc::VR_FlatPlay (xPlayer) &&
	    !qvr::physics::handAtWeaponHandle (e.ed (), xPlayer.ed (), xHand == G->cVR_OffHand ? 0 : 1))
	{
		e.set (&qfields::vr_hold_offgrip, (float)((int)E (e)->vr_hold_offgrip | (int)qc::VR_Embed_Bit (xHand)));
	}
	// return VR_Hand_Kind(xPlayer, xHand) == VR_HOLD_EMBED;
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_kind_main;
	}
	return ternary == G->IID_WETSUIT_;
}

// vr_embedhold.qc:538
float VR_Embed_HandOpen (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandOpen);
	float grabbing, st, ternary, next;
	// float grabbing = VR_HandGrabUtil_IsHandGrabbing(p, xHand);
	grabbing = ((!(!(float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) +
	           ((!(!(float)((int)E (p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
	// float st = xHand == cVR_MainHand ? e.vr_hold_stmain : e.vr_hold_stoff;
	if (xHand == G->TRUE_)
	{
		ternary = E (e)->vr_hold_stmain;
	}
	else
	{
		ternary = E (e)->vr_hold_stoff;
	}
	st = ternary;
	// float next = st;
	next = st;
	// if(st == VR_EMBED_ST_RELEASE)
	if (st == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return !grabbing;
		return !grabbing;
	}
	// if(st == 0 && !grabbing)
	if ((st == 0.0f) && (!grabbing))
	{
		// next = 1;
		next = 1.0f;
		// else if(st == 1 && grabbing)
	}
	else if ((st == 1.0f) && grabbing)
	{
		// next = 2;
		next = 2.0f;
		// else if(st == 2 && !grabbing)
	}
	else if ((st == 2.0f) && (!grabbing))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// e.vr_hold_stmain = next;
		e.set (&qfields::vr_hold_stmain, next);
		// return FALSE;
		return 0.0f;
	}
	// e.vr_hold_stoff = next;
	e.set (&qfields::vr_hold_stoff, next);
	// return FALSE;
	return 0.0f;
}

// vr_embedhold.qc:571
void VR_Embed_HandFrame (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandFrame);
	float ternary, t0;
	// if(!(e.vr_hold_hands & VR_Embed_Bit(xHand)))
	t0 = E (e)->vr_hold_hands;
	t0 = (float)((int)t0 & (int)qc::VR_Embed_Bit (xHand));
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(VR_Hand_Kind(p, xHand) != VR_HOLD_EMBED || !VRIsHandWeaponless(p, xHand))
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (p)->vr_hold_kind_main;
	}
	if (ternary != G->IID_WETSUIT_ ||
	    !(((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// VR_Embed_DropHand(e, xHand, "the hand has something else");
		qc::VR_Embed_DropHand (e, xHand, qstr::the_hand_has_something_else);
		// };
		return;
	}
	// else if(!VR_FlatPlay(p) && VR_Embed_HandOpen(e, p, xHand)) // (flat play: H lets go, VR_Forcegrab_FlatDropHand)
	if (!qc::VR_FlatPlay (p) && qc::VR_Embed_HandOpen (e, p, xHand))
	{
		// VR_Embed_DropHand(e, xHand, "let go");
		qc::VR_Embed_DropHand (e, xHand, qstr::let_go);
	}
	// };
}

// vr_embedhold.qc:588
void VR_Embed_Say (Str xText)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Say);
	bool t0;
	// if(cvar_hget(cvarh_vr_debug_embed))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f;
	if (t0)
	{
		// embedsay(xText);
		bi::embedsay (xText);
	}
	// };
}

// vr_embedhold.qc:596
Str VR_Embed_Why (Str xWhy, float xValue, float xLimit, Str xUnit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Why);
	float t0;
	int ternary;
	// return cvar_hget(cvarh_vr_debug_embed) ? sprintf("%s: %.1f of %.1f %s", xWhy, xValue, xLimit, xUnit) : xWhy;
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f;
	if (QI (t0))
	{
		t0 = bi::sprintf (qstr::s_1f_of_1f_s, xWhy, xValue, xLimit, xUnit).bits ();
		ternary = QI (t0);
		return Str (ternary);
	}
	ternary = xWhy.id ();
	return Str (ternary);
}

// vr_embedhold.qc:602
float VR_Embed_Stick (Ent e, float xIn, float xCorpse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Stick);
	float s, ternary, ternary_77504, t0, t1;
	// float s = e.vr_stick_embed == AXESTICK_POINT ?
	if (E (e)->vr_stick_embed == G->TRUE_)
	{
		// cvar_hget(cvarh_vr_embed_hold_sword_stick) + (cvar_hget(cvarh_vr_embed_hold_sword_stick_deep) - cvar_hget(cvarh_vr_embed_hold_sword_stick)) * xIn :
		t0 = qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_stick);
		t1 = qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_stick_deep);
		t1 = t1 - qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_stick);
		ternary = t0 + (t1 * xIn);
		// cvar_hget(cvarh_vr_embed_hold_axe_stick);
	}
	else
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_stick);
	}
	s = ternary;
	// return max(0, s) * (xCorpse ? max(0.01, cvar_hget(cvarh_vr_embed_hold_corpse)) : 1);
	t1 = qbi::max_ (0.0f, s);
	if (xCorpse != 0.0f)
	{
		t0 = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_hold_corpse));
		ternary_77504 = t0;
	}
	else
	{
		ternary_77504 = 1.0f;
	}
	return t1 * ternary_77504;
}

// vr_embedhold.qc:611
float VR_Embed_Rate (Ent e, float xIn, float xCorpse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Rate);
	float r, ternary, ternary_77504, t0, t1;
	// float r = e.vr_stick_embed == AXESTICK_POINT ?
	if (E (e)->vr_stick_embed == G->TRUE_)
	{
		// cvar_hget(cvarh_vr_embed_hold_sword_rate) + (cvar_hget(cvarh_vr_embed_hold_sword_rate_deep) - cvar_hget(cvarh_vr_embed_hold_sword_rate)) * xIn :
		t0 = qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_rate);
		t1 = qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_rate_deep);
		t1 = t1 - qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_rate);
		ternary = t0 + (t1 * xIn);
		// cvar_hget(cvarh_vr_embed_hold_axe_rate);
	}
	else
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_rate);
	}
	r = ternary;
	// return max(1, r) / (xCorpse ? max(0.01, cvar_hget(cvarh_vr_embed_hold_corpse)) : 1);
	t1 = qbi::max_ (1.0f, r);
	if (xCorpse != 0.0f)
	{
		t0 = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_hold_corpse));
		ternary_77504 = t0;
	}
	else
	{
		ternary_77504 = 1.0f;
	}
	return t1 / ternary_77504;
}

// vr_embedhold.qc:620
float VR_Embed_InShare (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_InShare);
	float most, t0;
	// if(e.vr_stick_embed != AXESTICK_POINT)
	if (E (e)->vr_stick_embed != G->TRUE_)
	{
		// return 0;
		return 0.0f;
	}
	// float most = max(1, e.vr_stick_bladelen) * max(0, cvar_hget(cvarh_vr_embed_hold_sword_most)) * 0.01;
	t0 = qbi::max_ (1.0f, E (e)->vr_stick_bladelen);
	t0 = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_most));
	most = t0 * 0.00999999978f;
	// return max(0, min(1, (e.vr_stick_depth + e.vr_stick_slide) / max(1, most)));
	t0 = E (e)->vr_stick_depth + E (e)->vr_stick_slide;
	t0 = t0 / qbi::max_ (1.0f, most);
	return qbi::max_ (0.0f, qbi::min_ (1.0f, t0));
}

// vr_embedhold.qc:635
float VR_Embed_Skewer (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Skewer);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	bool t0;
	// if(m == world || (m.flags & (FL_FLY | FL_SWIM)) || (VR_IsDummy(m) && cvar_hget(cvarh_vr_dummy_anchored)))
	t0 = m == G->world;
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
		// return 0;
		return 0.0f;
	}
	// return max(0, min(1, monstergroupget(m, MGP_SKEWER)));
	bi::monstergroupget (m, G->FL_MONSTER_);
	F (OFS_RETURN) = qbi::min_ (1.0f, F (OFS_RETURN));
	return qbi::max_ (0.0f, F (OFS_RETURN));
}

// vr_embedhold.qc:645
float VR_Embed_Light (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Light);
	float t1 = F (83330); // (read before written on a path: the VM's slot)
	float s, t0;
	// float s = VR_Embed_Skewer(m);
	s = qc::VR_Embed_Skewer (m);
	// return s > 0 && s >= cvar_hget(cvarh_vr_embed_light_hold);
	t0 = s > 0.0f;
	if (QI (t0))
	{
		t1 = s >= qbi::cvar_hget (G->cvarh_vr_embed_light_hold);
	}
	return t0 && t1;
}

// vr_embedhold.qc:653
float VR_Embed_DepthShare (Ent e, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_DepthShare);
	float in, t0;
	// if(e.vr_stick_embed == AXESTICK_POINT)
	if (E (e)->vr_stick_embed == G->TRUE_)
	{
		// float in = max(e.vr_stick_goal, e.vr_stick_depth + e.vr_stick_slide);
		in = qbi::max_ (E (e)->vr_stick_goal, E (e)->vr_stick_depth + E (e)->vr_stick_slide);
		// return max(0, min(1, in / (max(1, e.vr_stick_bladelen) * max(1, cvar_hget(cvarh_vr_embed_sword_depth_max)) * 0.01)));
		t0 = qbi::max_ (1.0f, E (e)->vr_stick_bladelen);
		t0 = t0 * qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_sword_depth_max));
		return qbi::max_ (0.0f, qbi::min_ (1.0f, in / (t0 * 0.00999999978f)));
	}
	// return max(0.5, min(1, xSpeed / max(0.1, 2 * cvar_hget(cvarh_vr_embed_swing_speed))));
	t0 = 2.0f * qbi::cvar_hget (G->cvarh_vr_embed_swing_speed);
	t0 = xSpeed / qbi::max_ (0.100000001f, t0);
	return qbi::max_ (0.5f, qbi::min_ (1.0f, t0));
}

// vr_embedhold.qc:666
void VR_Embed_Stagger (Ent e, Ent m, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Stagger);
	float t1 = F (77533); // (read before written on a path: the VM's slot)
	float point, least, ternary, how, ternary_77509, skewer, alive, low, deep, hands, ternary_77515, hold, amount,
	    ragdoll, did, sure, ternary_77524, ternary_77528, t0;
	int text, ternary_77526, ternary_77527;
	glm::vec3 flat, v0;
	// float point = e.vr_stick_embed == AXESTICK_POINT;
	point = E (e)->vr_stick_embed == G->TRUE_;
	// float least = point ? cvar_hget(cvarh_vr_embed_stagger_sword_speed) : cvar_hget(cvarh_vr_embed_stagger_axe_speed);
	if (point != 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_embed_stagger_sword_speed);
		ternary = t0;
	}
	else
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_embed_stagger_axe_speed);
	}
	least = ternary;
	// float how = point ? cvar_hget(cvarh_vr_embed_stagger_sword) : cvar_hget(cvarh_vr_embed_stagger_axe);
	if (point != 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_embed_stagger_sword);
		ternary_77509 = t0;
	}
	else
	{
		ternary_77509 = qbi::cvar_hget (G->cvarh_vr_embed_stagger_axe);
	}
	how = ternary_77509;
	// float skewer = VR_Embed_Skewer(m);
	skewer = qc::VR_Embed_Skewer (m);
	// float alive = m.health > 0 && !m.vr_knockdown && !m.vr_corpse && !m.vr_corpse_dying && (m.flags & FL_MONSTER) && m.solid != SOLID_BSP;
	t0 = E (m)->health > 0.0f;
	if (QI (t0))
	{
		t1 = !E (m)->vr_knockdown;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (m)->vr_corpse;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (m)->vr_corpse_dying;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	}
	alive = (t0 && t1) && E (m)->solid != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// if(!alive || skewer <= 0 || xSpeed < least || how <= 0)
	t0 = (!alive) || (skewer <= 0.0f);
	t0 = t0 || (xSpeed < least);
	if (t0 || (how <= 0.0f))
	{
		collapseAlreadyDown (e, m, xDir, staggerMomentum); // fallstick (5): down already, the hold still yields to his weight
		// VR_Embed_Say(sprintf("no stagger of %s: %.1f m/s of %.1f, skewer %.2f, alive %g", m.classname, xSpeed, least, skewer, alive));
		qc::VR_Embed_Say (Str (QI (
		    bi::sprintf (qstr::no_stagger_of_s_1f_m, E (m)->classname.bits (), xSpeed, least, skewer, alive).bits ())));
		// return;
		return;
	}
	// float low = max(0, min(1, cvar_hget(cvarh_vr_embed_stagger_shallow)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_stagger_shallow);
	low = qbi::max_ (0.0f, qbi::min_ (1.0f, F (OFS_RETURN)));
	// float deep = low + (1 - low) * VR_Embed_DepthShare(e, xSpeed);
	t0 = 1.0f - low;
	t0 = t0 * qc::VR_Embed_DepthShare (e, xSpeed);
	deep = low + t0;
	// float hands = e.vr_hold_hands == 3 ? max(1, cvar_hget(cvarh_vr_embed_stagger_twohand)) : 1;
	if (E (e)->vr_hold_hands == 3.0f)
	{
		t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_stagger_twohand));
		ternary_77515 = t0;
	}
	else
	{
		ternary_77515 = 1.0f;
	}
	hands = ternary_77515;
	// float hold = how * skewer * deep * hands;
	hold = ((how * skewer) * deep) * hands;
	// float amount = max(0, cvar_hget(cvarh_vr_embed_stagger_amount)) * skewer * deep * hands;
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_stagger_amount)) * skewer;
	amount = (t0 * deep) * hands;
	// float ragdoll = m.vr_kd_chance_h && cvar_hget(cvarh_vr_knockdown) && canragdoll(m) && ragdollcanstagger(m);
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
	ragdoll = t0 && F (OFS_RETURN);
	// float did = FALSE;
	did = 0.0f;
	// vr_embed_last_hold = hold;
	G->vr_embed_last_hold = hold;
	// vr_embed_last_amount = amount;
	G->vr_embed_last_amount = amount;
	// if(ragdoll)
	if (ragdoll != 0.0f && collapseUnder (e, m, xDir, staggerMomentum))
	{
		did = G->TRUE_; // fallstick (4): a fall's stab: down at once, no stagger
	}
	else if (ragdoll != 0.0f)
	{
		// vector flat = xDir;
		flat = xDir;
		// flat_z = 0;
		flat.z = 0.0f;
		// float sure = amount < cvar_hget(cvarh_vr_embed_stagger_topple);
		sure = amount < qbi::cvar_hget (G->cvarh_vr_embed_stagger_topple);
		// vr_kd_stagger_recover = hold;
		G->vr_kd_stagger_recover = hold;
		// vr_kd_stagger_sure = sure;
		G->vr_kd_stagger_sure = sure;
		// did = VR_Knockdown_Stagger(m, normalize(flat), max(0, cvar_hget(cvarh_vr_embed_stagger_push)) * min(2, amount), sure ? 1 : max(0, 1 - amount));
		QSETV (OFS_RETURN, qbi::normalize (flat));
		v0 = QV (OFS_RETURN);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_stagger_push);
		t0 = qbi::max_ (0.0f, F (OFS_RETURN));
		t0 = t0 * qbi::min_ (2.0f, amount);
		if (sure != 0.0f)
		{
			ternary_77524 = 1.0f;
		}
		else
		{
			ternary_77524 = qbi::max_ (0.0f, 1.0f - amount);
		}
		did = qc::VR_Knockdown_Stagger (m, v0, t0, ternary_77524);
		// vr_kd_stagger_recover = 0;
		G->vr_kd_stagger_recover = 0.0f;
		// vr_kd_stagger_sure = FALSE;
		G->vr_kd_stagger_sure = G->cVR_OffHand;
		// else
		// m.nextthink = max(m.nextthink, time + hold);
	}
	else
	{
		F (OFS_RETURN) = qbi::max_ (E (m)->nextthink, G->time + hold);
		m.set (&qfields::nextthink, F (OFS_RETURN));
		// string text = strcat(sprintf("%s %s %s, %.1f m/s", e.netname, ragdoll ? (did ? "staggers" : "can't stagger") : "stops", m.classname, xSpeed),
	}
	if (ragdoll != 0.0f)
	{
		if (did != 0.0f)
		{
			ternary_77526 = qstr::staggers.id ();
		}
		else
		{
			ternary_77526 = qstr::can_t_stagger.id ();
		}
		ternary_77527 = ternary_77526;
	}
	else
	{
		ternary_77527 = qstr::stops.id ();
	}
	bi::sprintf (qstr::s_s_s_1f_m_s, E (e)->netname.bits (), ternary_77527, E (m)->classname.bits (), xSpeed);
	// sprintf(": %.2f s, amount %.2f (skewer %.2f, %g hands)", hold, amount, skewer, e.vr_hold_hands == 3 ? 2 : 1));
	t1 = F (OFS_RETURN);
	if (E (e)->vr_hold_hands == 3.0f)
	{
		ternary_77528 = 2.0f;
	}
	else
	{
		ternary_77528 = 1.0f;
	}
	bi::sprintf (qstr::n2f_s_amount_2f_skewer_2f, hold, amount, skewer, ternary_77528);
	text = bi::strcat (Str (QI (t1)), Str (QI (F (OFS_RETURN)))).id ();
	// VR_Embed_Say(text);
	qc::VR_Embed_Say (Str (text));
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("embedhold: %s\n", text));
		bi::dprint (bi::sprintf (qstr::embedhold_s_nl, text));
	}
	// };
}

// vr_embedhold.qc:713
float VR_Embed_Spring (Ent e, Ent p, Ent h, float xIn, float xAxial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Spring);
	float skewer, hand, ternary, ternary_77507, force, a, lift, kg, ternary_77512, now, ternary_77514, t0, t1;
	// float skewer = VR_Embed_Skewer(h);
	skewer = qc::VR_Embed_Skewer (h);
	// if(skewer <= 0)
	if (skewer <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float hand = (e.vr_hold_handle ? e.vr_hold_handle : e.vr_hold_hands) == 2 ? cVR_MainHand : cVR_OffHand;
	if (E (e)->vr_hold_handle != 0.0f)
	{
		ternary = E (e)->vr_hold_handle;
	}
	else
	{
		ternary = E (e)->vr_hold_hands;
	}
	if (ternary == 2.0f)
	{
		ternary_77507 = G->TRUE_;
	}
	else
	{
		ternary_77507 = G->cVR_OffHand;
	}
	hand = ternary_77507;
	// fallstick (6): going down under a fall's stab, the hold puts no force on him: no spring at all (any taken off), so
	// the collapse's push alone decides where he goes (down, away from the hilt); the blade goes with him and the hand is
	// carried on it while the arm reaches (VR_Embed_HoldThink's reach rule). When the window ends the hold is taken
	// afresh where hand and body are then (ragdolltug 12 below: no snap back to where it was).
	if (collapsing (h))
	{
		qc::ragdolltug (h, p, hand, 4.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		e.set (&qfields::vr_hold_strain, 0.0f);
		e.set (&qfields::vr_hold_axial, 0.0f);
		return G->TRUE_;
	}
	// float force = cvar_hget(cvarh_vr_embed_move_axe_force);
	force = qbi::cvar_hget (G->cvarh_vr_embed_move_axe_force);
	// if(e.vr_stick_embed == AXESTICK_POINT)
	if (E (e)->vr_stick_embed == G->TRUE_)
	{
		// float a = cvar_hget(cvarh_vr_embed_move_sword_force);
		a = qbi::cvar_hget (G->cvarh_vr_embed_move_sword_force);
		// force = a + (cvar_hget(cvarh_vr_embed_move_sword_force_deep) - a) * xIn;
		t0 = qbi::cvar_hget (G->cvarh_vr_embed_move_sword_force_deep) - a;
		force = a + (t0 * xIn);
	}
	// float lift = cvar_hget(cvarh_vr_embed_move_axe_lift);
	lift = qbi::cvar_hget (G->cvarh_vr_embed_move_axe_lift);
	// if(e.vr_stick_embed == AXESTICK_POINT)
	if (E (e)->vr_stick_embed == G->TRUE_)
	{
		// lift = cvar_hget(cvarh_vr_embed_move_sword_lift) + (cvar_hget(cvarh_vr_embed_move_sword_lift_deep) - cvar_hget(cvarh_vr_embed_move_sword_lift)) * xIn;
		t0 = qbi::cvar_hget (G->cvarh_vr_embed_move_sword_lift);
		t1 = qbi::cvar_hget (G->cvarh_vr_embed_move_sword_lift_deep);
		t1 = t1 - qbi::cvar_hget (G->cvarh_vr_embed_move_sword_lift);
		lift = t0 + (t1 * xIn);
	}
	// float kg = ragdolltug(h, p, hand, 15);
	kg = qc::ragdolltug (h, p, hand, 15.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	// force = max(0, force) + max(0, lift) * kg * cvar_hget(cvarh_sv_gravity) / VRMetersToUnits();
	t0 = qbi::max_ (0.0f, force);
	t1 = qbi::max_ (0.0f, lift) * kg;
	t1 = t1 * qbi::cvar_hget (G->cvarh_sv_gravity);
	t1 = t1 / qc::VRMetersToUnits ();
	force = t0 + t1;
	// force = force * skewer * (e.vr_hold_hands == 3 ? max(1, cvar_hget(cvarh_vr_embed_move_twohand)) : 1);
	t0 = force * skewer;
	if (E (e)->vr_hold_hands == 3.0f)
	{
		t1 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_move_twohand));
		ternary_77512 = t1;
	}
	else
	{
		ternary_77512 = 1.0f;
	}
	force = t0 * ternary_77512;
	// force = force * max(0, cvar_hget(cvarh_vr_embed_hold_strength)); // (Blade Hold Strength: the player's own, all of it)
	force = force * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_strength));
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 3)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 3.0f;
	if (QI (t0))
	{
		// dprint(sprintf("embedspring: %s pull %.0f N now, %.0f N at most (%.0f kg), axial %.1f + %.1f\n", e.netname, ragdolltug(h, p, hand, 1), force, kg, e.vr_hold_axia
		F (OFS_RETURN) = qc::ragdolltug (h, p, hand, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		bi::dprint (bi::sprintf (qstr::embedspring_s_pull_0f_n_now,
		                         E (e)->netname.bits (),
		                         F (OFS_RETURN),
		                         force,
		                         kg,
		                         E (e)->vr_hold_axial,
		                         xAxial));
	}
	// float now = ragdolltug(h, p, hand, 1);
	now = qc::ragdolltug (h, p, hand, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	// e.vr_hold_strain = (now >= 0 && force > 0) ? now / force : 0;
	if ((now >= 0.0f) && (force > 0.0f))
	{
		ternary_77514 = now / force;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	e.set (&qfields::vr_hold_strain, ternary_77514);
	// if(now >= 0)
	if (now >= 0.0f)
	{
		// e.vr_hold_axial = e.vr_hold_axial + xAxial;
		e.set (&qfields::vr_hold_axial, E (e)->vr_hold_axial + xAxial);
		// if(e.vr_hold_byhandle)
		if (E (e)->vr_hold_byhandle != 0.0f)
		{
			// ragdolltug(h, p, hand, 14, e.vr_stick_dir * -(e.vr_hold_axial - (e.vr_stick_slide - e.vr_hold_slide0)));
			qc::ragdolltug (h,
			                p,
			                hand,
			                14.0f,
			                E (e)->vr_stick_dir *
			                    (0.0f - (E (e)->vr_hold_axial - (E (e)->vr_stick_slide - E (e)->vr_hold_slide0))),
			                F (OFS_PARM5),
			                F (OFS_PARM6));
			// ragdolltug(h, p, hand, 17, e.origin);
			qc::ragdolltug (h, p, hand, 17.0f, E (e)->origin, F (OFS_PARM5), F (OFS_PARM6));
			// else
			// ragdolltug(h, p, hand, 14, e.vr_stick_dir * -e.vr_hold_axial);
		}
		else
		{
			qc::ragdolltug (h, p, hand, 14.0f, E (e)->vr_stick_dir * (0.0f - E (e)->vr_hold_axial), F (OFS_PARM5), F (OFS_PARM6));
			// return ragdolltug(h, p, hand, 13, '0 0 0', 0, force) > 0;
		}
		t0 = qc::ragdolltug (h, p, hand, 13.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, force) > 0.0f;
		return t0;
	}
	// e.vr_hold_axial = 0;
	e.set (&qfields::vr_hold_axial, 0.0f);
	// e.vr_hold_byhandle = FALSE;
	e.set (&qfields::vr_hold_byhandle, 0.0f);
	// if(ragdolltug(h, p, hand, 12, e.vr_stick_at, 0, force) <= 0)
	t0 = qc::ragdolltug (h, p, hand, 12.0f, E (e)->vr_stick_at, 0.0f, force) <= 0.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_vr_embed_move_handle))
	t0 = qbi::cvar_hget (G->cvarh_vr_embed_move_handle) != 0.0f;
	if (QI (t0))
	{
		// ragdolltug(h, p, hand, 14, '0 0 0');
		qc::ragdolltug (h, p, hand, 14.0f, glm::vec3 (0.0f, 0.0f, 0.0f), F (OFS_PARM5), F (OFS_PARM6));
		// e.vr_hold_byhandle = ragdolltug(h, p, hand, 17, e.origin) > 0;
		t0 = qc::ragdolltug (h, p, hand, 17.0f, E (e)->origin, F (OFS_PARM5), F (OFS_PARM6)) > 0.0f;
		e.set (&qfields::vr_hold_byhandle, t0);
	}
	// if(e.vr_hold_byhandle)
	if (E (e)->vr_hold_byhandle != 0.0f)
	{
		// e.vr_hold_slide0 = e.vr_stick_slide;
		e.set (&qfields::vr_hold_slide0, E (e)->vr_stick_slide);
		// e.vr_hold_err = 0;
		e.set (&qfields::vr_hold_err, 0.0f);
		// e.vr_hold_slack = 0;
		e.set (&qfields::vr_hold_slack, 0.0f);
		// e.vr_hold_off = '0 0 0';
		e.set (&qfields::vr_hold_off, glm::vec3 (0.0f, 0.0f, 0.0f));
		// e.vr_hold_offslack = 0;
		e.set (&qfields::vr_hold_offslack, 0.0f);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_embedhold.qc:790
float VR_Embed_PropSpring (Ent e, Ent p, Ent h, float xAxial, float xDt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_PropSpring);
	float hand, ternary, ternary_77506, byH, ternary_77511, forceH, pullH, ternary_77517, by, ternary_77528, force,
	    pull, ternary_77531, t1;
	int t2;
	glm::vec3 at, shift, target, going, ternary_77524;
	// float hand = (e.vr_hold_handle ? e.vr_hold_handle : e.vr_hold_hands) == 2 ? cVR_MainHand : cVR_OffHand;
	if (E (e)->vr_hold_handle != 0.0f)
	{
		ternary = E (e)->vr_hold_handle;
	}
	else
	{
		ternary = E (e)->vr_hold_hands;
	}
	if (ternary == 2.0f)
	{
		ternary_77506 = G->TRUE_;
	}
	else
	{
		ternary_77506 = G->cVR_OffHand;
	}
	hand = ternary_77506;
	// vector at = VRGetEntHandPos(p, hand);
	at = (E (p)->handpos * float (hand != G->cVR_OffHand)) + (E (p)->offhandpos * float (hand == G->cVR_OffHand));
	// float byH = (e.vr_hold_hands == 3 ? max(1, cvar_hget(cvarh_vr_embed_move_twohand)) : 1) * max(0, cvar_hget(cvarh_vr_embed_hold_strength));
	if (E (e)->vr_hold_hands == 3.0f)
	{
		t1 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_move_twohand));
		ternary_77511 = t1;
	}
	else
	{
		ternary_77511 = 1.0f;
	}
	byH = ternary_77511 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_strength));
	// float forceH = max(0, cvar_hget(cvarh_vr_embed_prop_force)) * byH;
	forceH = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_prop_force)) * byH;
	// e.vr_hold_byhandle = FALSE;
	e.set (&qfields::vr_hold_byhandle, 0.0f);
	// if(cvar_hget(cvarh_vr_embed_move_handle))
	t1 = qbi::cvar_hget (G->cvarh_vr_embed_move_handle) != 0.0f;
	if (QI (t1))
	{
		// if(!e.vr_hold_propon)
		if (!QI (E (e)->vr_hold_propon))
		{
			// e.vr_hold_propon = TRUE;
			e.set (&qfields::vr_hold_propon, G->TRUE_);
			// e.vr_hold_axial = 0;
			e.set (&qfields::vr_hold_axial, 0.0f);
			// e.vr_hold_slide0 = e.vr_stick_slide;
			e.set (&qfields::vr_hold_slide0, E (e)->vr_stick_slide);
			// e.vr_hold_gap0 = (e.origin - at) * e.vr_stick_dir;
			e.set (&qfields::vr_hold_gap0, qdot (E (e)->origin - at, E (e)->vr_stick_dir));
			// e.vr_hold_off = '0 0 0';
			e.set (&qfields::vr_hold_off, glm::vec3 (0.0f, 0.0f, 0.0f));
			// e.vr_hold_offslack = 0;
			e.set (&qfields::vr_hold_offslack, 0.0f);
		}
		// e.vr_hold_axial = e.vr_hold_axial + xAxial;
		e.set (&qfields::vr_hold_axial, E (e)->vr_hold_axial + xAxial);
		// vector shift = e.vr_stick_dir * (e.vr_hold_gap0 - (e.vr_hold_axial - (e.vr_stick_slide - e.vr_hold_slide0)));
		shift = E (e)->vr_stick_dir *
		        (E (e)->vr_hold_gap0 - (E (e)->vr_hold_axial - (E (e)->vr_stick_slide - E (e)->vr_hold_slide0)));
		// e.vr_hold_proptgt = at + shift;
		e.set (&qfields::vr_hold_proptgt, at + shift);
		// float pullH = embedprophold(h, p, hand, e.origin, e.vr_stick_at, shift, forceH, max(0, cvar_hget(cvarh_vr_embed_prop_lift)) * byH);
		t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_prop_lift)) * byH;
		pullH = bi::embedprophold (h, p, hand, E (e)->origin, E (e)->vr_stick_at, shift, forceH, t1);
		// e.vr_hold_proppull = max(0, pullH);
		e.set (&qfields::vr_hold_proppull, qbi::max_ (0.0f, pullH));
		// e.vr_hold_strain = (pullH >= 0 && forceH > 0) ? pullH / forceH : 0;
		if ((pullH >= 0.0f) && (forceH > 0.0f))
		{
			ternary_77517 = pullH / forceH;
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		e.set (&qfields::vr_hold_strain, ternary_77517);
		// e.vr_hold_byhandle = pullH >= 0;
		e.set (&qfields::vr_hold_byhandle, pullH >= 0.0f);
		// if(cvar_hget(cvarh_vr_debug_axestick) >= 3)
		t1 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 3.0f;
		if (QI (t1))
		{
			// dprint(sprintf("embedprop: %s holds %s by its handle, %.0f N of %.0f, the handle %.1f units off its place\n", e.netname, h.classname, pullH, forceH, vlen(e.vr_h
			bi::dprint (bi::sprintf (qstr::embedprop_s_holds_s_by_its,
			                         E (e)->netname.bits (),
			                         E (h)->classname.bits (),
			                         pullH,
			                         forceH,
			                         qbi::vlen (E (e)->vr_hold_proptgt - E (e)->origin)));
		}
		// return pullH >= 0;
		return pullH >= 0.0f;
	}
	// if(!e.vr_hold_propon)
	if (!QI (E (e)->vr_hold_propon))
	{
		// e.vr_hold_propon = TRUE;
		e.set (&qfields::vr_hold_propon, G->TRUE_);
		// e.vr_hold_propoff = e.vr_stick_at - at;
		e.set (&qfields::vr_hold_propoff, E (e)->vr_stick_at - at);
		// e.vr_hold_axial = 0;
		e.set (&qfields::vr_hold_axial, 0.0f);
		// e.vr_hold_proptgt = e.vr_stick_at;
		e.set (&qfields::vr_hold_proptgt, E (e)->vr_stick_at);
	}
	// e.vr_hold_axial = e.vr_hold_axial + xAxial;
	e.set (&qfields::vr_hold_axial, E (e)->vr_hold_axial + xAxial);
	// vector target = at + e.vr_hold_propoff - e.vr_stick_dir * e.vr_hold_axial;
	target = (at + E (e)->vr_hold_propoff) - (E (e)->vr_stick_dir * E (e)->vr_hold_axial);
	// vector going = xDt > 0.0005 ? (target - e.vr_hold_proptgt) * (1 / xDt) : '0 0 0';
	if (xDt > 0.000500000024f)
	{
		ternary_77524 = (target - E (e)->vr_hold_proptgt) * (1.0f / xDt);
	}
	else
	{
		ternary_77524 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	going = ternary_77524;
	// if(vlen(going) > VR_EMBED_JUMP * VRMetersToUnits())
	t1 = qbi::vlen (going);
	F (OFS_RETURN) = qc::VRMetersToUnits ();
	if (t1 > (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * F (OFS_RETURN)))
	{
		// going = '0 0 0'; // (a jump of the hand: no throw)
		going = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// e.vr_hold_proptgt = target;
	e.set (&qfields::vr_hold_proptgt, target);
	// float by = (e.vr_hold_hands == 3 ? max(1, cvar_hget(cvarh_vr_embed_move_twohand)) : 1) * max(0, cvar_hget(cvarh_vr_embed_hold_strength));
	if (E (e)->vr_hold_hands == 3.0f)
	{
		t1 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_move_twohand));
		ternary_77528 = t1;
	}
	else
	{
		ternary_77528 = 1.0f;
	}
	by = ternary_77528 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_strength));
	// float force = max(0, cvar_hget(cvarh_vr_embed_prop_force)) * by;
	force = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_prop_force)) * by;
	// float pull = embedproppull(h, e.vr_stick_at, target, going, force, cvar_hget(cvarh_vr_embed_prop_hertz), max(0, cvar_hget(cvarh_vr_embed_prop_lift)) * by);
	t1 = qbi::cvar_hget (G->cvarh_vr_embed_prop_hertz);
	t2 = QI (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_prop_lift)) * by);
	pull = bi::embedproppull (h, E (e)->vr_stick_at, target, going, force, t1, QF (t2));
	// e.vr_hold_proppull = max(0, pull);
	e.set (&qfields::vr_hold_proppull, qbi::max_ (0.0f, pull));
	// e.vr_hold_strain = (pull >= 0 && force > 0) ? pull / force : 0;
	if ((pull >= 0.0f) && (force > 0.0f))
	{
		ternary_77531 = pull / force;
	}
	else
	{
		ternary_77531 = 0.0f;
	}
	e.set (&qfields::vr_hold_strain, ternary_77531);
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 3)
	t1 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 3.0f;
	if (QI (t1))
	{
		// dprint(sprintf("embedprop: %s pulls %s %.0f N of %.0f, the wound %.1f units off its place\n", e.netname, h.classname, pull, force, vlen(target - e.vr_stick_at))
		bi::dprint (bi::sprintf (qstr::embedprop_s_pulls_s_0f_n,
		                         E (e)->netname.bits (),
		                         E (h)->classname.bits (),
		                         pull,
		                         force,
		                         qbi::vlen (target - E (e)->vr_stick_at)));
	}
	// return pull >= 0;
	return pull >= 0.0f;
}

// vr_embedhold.qc:853
void VR_Embed_Drag (Ent e, Ent h, glm::vec3 xHand, float xFar, glm::vec3 xWalk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Drag);
	float pull, yaw, t0, t1;
	glm::vec3 way;
	// if(h.health <= 0 || h.vr_knockdown || !(h.flags & FL_MONSTER) || !(h.flags & FL_ONGROUND) ||
	t1 = E (h)->vr_knockdown;
	t0 = (E (h)->health <= 0.0f) || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (h)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (h)->flags & (int)G->FL_ONGROUND_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// xFar <= max(0, cvar_hget(cvarh_vr_embed_drag_slack)) * 0.01 * VRMetersToUnits() || !VR_Embed_Light(h))
		t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_drag_slack)) * 0.00999999978f;
		t1 = t1 * qc::VRMetersToUnits ();
		t1 = xFar <= t1;
	}
	if ((t0 || t1) || !qc::VR_Embed_Light (h))
	{
		// return;
		return;
	}
	// vector way = xHand - e.vr_stick_at;
	way = xHand - E (e)->vr_stick_at;
	// way_z = 0;
	way.z = 0.0f;
	// way = normalize(way);
	way = qbi::normalize (way);
	// xWalk_z = 0;
	xWalk.z = 0.0f;
	// float pull = xWalk * way;
	pull = qdot (xWalk, way);
	// if(pull <= 0)
	if (pull <= 0.0f)
	{
		// return;
		return;
	}
	// entity was = self;
	// self = h;
	const SelfScope selfScope (h);
	// float yaw = vectoyaw(way);
	yaw = bi::vectoyaw (way);
	// if(!walkmove(yaw, pull))
	t0 = bi::walkmove (yaw, pull);
	if (!QI (t0))
	{
		// walkmove(yaw, pull * 0.5);
		bi::walkmove (yaw, pull * 0.5f);
	}
	// self = was;
	// };
}

// vr_embedhold.qc:881
float VR_Embed_TetherShare (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_TetherShare);
	float t2 = F (83333); // (read before written on a path: the VM's slot)
	int t1 = I (83331); // (read before written on a path: the VM's slot)
	int o, n;
	bool t0;
	// entity o = p.vr_embed_off;
	o = E (p)->vr_embed_off.ofs ();
	// entity n = p.vr_embed_main;
	n = E (p)->vr_embed_main.ofs ();
	// if((o != world && (o.vr_stick_ent.health > 0 || o.vr_hold_tether)) || (n != world && (n.vr_stick_ent.health > 0 || n.vr_hold_tether)))
	t0 = o != G->world.ofs ();
	if (t0)
	{
		t2 = E (o)->vr_hold_tether;
		t1 = QI ((E (E (o)->vr_stick_ent)->health > 0.0f) || t2);
	}
	t0 = t0 && QF (t1);
	if (!t0)
	{
		t1 = QI (n != G->world.ofs ());
		if (t1)
		{
			t2 = (E (E (n)->vr_stick_ent)->health > 0.0f) || E (n)->vr_hold_tether;
		}
		t1 = QI (QF (t1) && t2);
	}
	if (t0 || QF (t1))
	{
		// return max(0.05, min(1, cvar_hget(cvarh_vr_embed_tether_speed)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_tether_speed);
		F (OFS_RETURN) = qbi::min_ (1.0f, F (OFS_RETURN));
		return qbi::max_ (0.0500000007f, F (OFS_RETURN));
	}
	// return 1;
	return 1.0f;
}

// vr_embedhold.qc:897
void VR_Embed_SlideFlesh (Ent e, float xMoved, float xCm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_SlideFlesh);
	float every, ternary, blood, t0;
	int snd, ternary_77505;
	// float every = cvar_hget(cvarh_vr_embed_slide_sound_cm) * xCm;
	every = qbi::cvar_hget (G->cvarh_vr_embed_slide_sound_cm) * xCm;
	// if(every <= 0 || xMoved == 0)
	if ((every <= 0.0f) || (xMoved == 0.0f))
	{
		// return;
		return;
	}
	// e.vr_hold_sndgo = (e.vr_hold_sndgo * xMoved < 0 ? 0 : e.vr_hold_sndgo) + xMoved; // (a new way: its own distance)
	if ((E (e)->vr_hold_sndgo * xMoved) < 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = E (e)->vr_hold_sndgo;
	}
	e.set (&qfields::vr_hold_sndgo, ternary + xMoved);
	// if(fabs(e.vr_hold_sndgo) >= every)
	t0 = qbi::fabs (E (e)->vr_hold_sndgo) >= every;
	if (QI (t0))
	{
		// string snd = xMoved > 0 ? "vr/blade_flesh_in.wav" : "vr/blade_flesh_out.wav";
		if (xMoved > 0.0f)
		{
			ternary_77505 = qstr::vr_blade_flesh_in_wav.id ();
		}
		else
		{
			ternary_77505 = qstr::vr_blade_flesh_out_wav.id ();
		}
		snd = ternary_77505;
		// if(VR_Embed_InProp(e))
		t0 = qc::VR_Embed_InProp (e) != 0.0f;
		if (QI (t0))
		{
			// snd = "vr/phys/wood_m1.wav";
			snd = qstr::vr_phys_wood_m1_wav.id ();
		}
		// VR_SoundVaried(e, CHAN_AUTO, snd, max(0, min(1, cvar_hget(cvarh_vr_embed_slide_sound_vol))), ATTN_NORM);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_slide_sound_vol);
		F (OFS_RETURN) = qbi::min_ (1.0f, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		qc::VR_SoundVaried (e, G->cVR_OffHand, Str (snd), F (OFS_RETURN), G->TRUE_);
		// e.vr_hold_sndgo = 0;
		e.set (&qfields::vr_hold_sndgo, 0.0f);
		// vr_embed_slidesounds = vr_embed_slidesounds + 1;
		G->vr_embed_slidesounds = G->vr_embed_slidesounds + 1.0f;
		// float blood = cvar_hget(cvarh_vr_embed_slide_blood);
		blood = qbi::cvar_hget (G->cvarh_vr_embed_slide_blood);
		// if(blood > 0 && VR_AxeStick_InMonster(e))
		if (blood > 0.0f && qc::VR_AxeStick_InMonster (e))
		{
			// SpawnBlood(e.vr_stick_at, e.vr_stick_dir * -120, blood);
			qc::SpawnBlood (E (e)->vr_stick_at, E (e)->vr_stick_dir * -120.0f, blood);
			// vr_embed_slidebloods = vr_embed_slidebloods + 1;
			G->vr_embed_slidebloods = G->vr_embed_slidebloods + 1.0f;
		}
		// };
	}
}

// vr_embedhold.qc:929
void VR_Embed_Brake (Ent e, Ent p, Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Brake);
	float t2 = F (83331); // (read before written on a path: the VM's slot)
	float rate, along, most, now, t0;
	glm::vec3 way, v0;
	// float rate = cvar_hget(cvarh_vr_embed_brake);
	rate = qbi::cvar_hget (G->cvarh_vr_embed_brake);
	// vector way = e.vr_stick_dir;
	way = E (e)->vr_stick_dir;
	// way_z = 0;
	way.z = 0.0f;
	// if(rate <= 0 || !(h.flags & FL_MONSTER) || vlen(way) < 0.1)
	t0 = rate <= 0.0f;
	if (!QI (t0))
	{
		t2 = !(float)((int)E (h)->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 || t2) || qbi::vlen (way) < 0.100000001f)
	{
		// return;
		return;
	}
	// way = normalize(way);
	way = qbi::normalize (way);
	// float along = p.velocity * way;
	along = qdot (E (p)->velocity, way);
	// float most = max(0, cvar_hget(cvarh_vr_embed_brake_speed)) * VRMetersToUnits();
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_brake_speed));
	most = t0 * qc::VRMetersToUnits ();
	// if(along <= most)
	if (along <= most)
	{
		// return;
		return;
	}
	// float now = most + (along - most) * max(0, 1 - rate * frametime);
	t0 = along - most;
	t0 = t0 * qbi::max_ (0.0f, 1.0f - (rate * G->frametime));
	now = most + t0;
	// p.velocity = p.velocity - way * (along - now);
	v0 = E (p)->velocity - (way * (along - now));
	p.set (&qfields::velocity, v0);
	// vr_embed_braked = (along - now) / VRMetersToUnits();
	t0 = along - now;
	G->vr_embed_braked = t0 / qc::VRMetersToUnits ();
	// };
}

// vr_embedhold.qc:965
float VR_Embed_FlatGoingAway (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatGoingAway);
	float t1 = F (83331); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 stepAway, toBlade;
	// vector stepAway = p.origin + p.view_ofs - vr_embed_fgroot;
	stepAway = (E (p)->origin + E (p)->view_ofs) - G->vr_embed_fgroot;
	// vector toBlade = e.origin - (p.origin + p.view_ofs);
	toBlade = E (e)->origin - (E (p)->origin + E (p)->view_ofs);
	// return vr_embed_fgarmed && vlen(toBlade) > 0.01 && (stepAway * normalize(toBlade)) < -VR_FLATARM_STEP;
	t0 = G->vr_embed_fgarmed != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::vlen (toBlade) > 0.00999999978f;
	}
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
	float ternary, t0;
	// if(VR_Embed_InProp(e))
	t0 = qc::VR_Embed_InProp (e) != 0.0f;
	if (QI (t0))
	{
		// return e.vr_hold_strain < 0.95;
		return E (e)->vr_hold_strain < 0.949999988f;
	}
	// return h.health > 0 ? VR_Embed_Light(h) : (VR_Embed_Skewer(h) > 0);
	if (E (h)->health > 0.0f)
	{
		t0 = qc::VR_Embed_Light (h);
		ternary = t0;
		return ternary;
	}
	ternary = qc::VR_Embed_Skewer (h) > 0.0f;
	return ternary;
}

// vr_embedhold.qc:984
void VR_Embed_FlatArmGaps (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatArmGaps);
	float ternary, ternary_77502, hand, ternary_77504, t0;
	glm::vec3 v0;
	// vr_embed_fgarmed = e.vr_hold_flatarmed;
	G->vr_embed_fgarmed = E (e)->vr_hold_flatarmed;
	// vr_embed_fgroot = e.vr_hold_flatroot;
	G->vr_embed_fgroot = E (e)->vr_hold_flatroot;
	// vr_embed_fgwent = e.origin - e.vr_hold_flathandle - e.vr_stick_dir * (e.vr_stick_slide - e.vr_hold_flatslid);
	v0 = E (e)->origin - E (e)->vr_hold_flathandle;
	G->vr_embed_fgwent = v0 - (E (e)->vr_stick_dir * (E (e)->vr_stick_slide - E (e)->vr_hold_flatslid));
	// vr_embed_fgoff = (e.vr_hold_hands & 1) ? VR_Embed_FlatGap(e, p, cVR_OffHand, 0, vr_embed_fgwent) : 0;
	if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap (e, p, G->cVR_OffHand, 0.0f, G->vr_embed_fgwent);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_embed_fgoff = ternary;
	// vr_embed_fgmain = (e.vr_hold_hands & 2) ? VR_Embed_FlatGap(e, p, cVR_MainHand, 0, vr_embed_fgwent) : 0;
	if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap (e, p, G->TRUE_, 0.0f, G->vr_embed_fgwent);
		ternary_77502 = t0;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	G->vr_embed_fgmain = ternary_77502;
	// float hand = e.vr_hold_handle == 1 ? cVR_OffHand : cVR_MainHand;
	if (E (e)->vr_hold_handle == 1.0f)
	{
		ternary_77504 = G->cVR_OffHand;
	}
	else
	{
		ternary_77504 = G->TRUE_;
	}
	hand = ternary_77504;
	// vr_embed_fgper = VR_Embed_FlatGap(e, p, hand, 1, vr_embed_fgwent) - VR_Embed_FlatGap(e, p, hand, 0, vr_embed_fgwent);
	t0 = qc::VR_Embed_FlatGap (e, p, hand, 1.0f, G->vr_embed_fgwent);
	G->vr_embed_fgper = t0 - qc::VR_Embed_FlatGap (e, p, hand, 0.0f, G->vr_embed_fgwent);
	// e.vr_hold_flathandle = e.origin;
	e.set (&qfields::vr_hold_flathandle, E (e)->origin);
	// e.vr_hold_flatroot = p.origin + p.view_ofs;
	e.set (&qfields::vr_hold_flatroot, E (p)->origin + E (p)->view_ofs);
	// e.vr_hold_flatslid = e.vr_stick_slide;
	e.set (&qfields::vr_hold_flatslid, E (e)->vr_stick_slide);
	// e.vr_hold_flatarmed = TRUE;
	e.set (&qfields::vr_hold_flatarmed, G->TRUE_);
	// };
}

// vr_embedhold.qc:1002
float VR_Embed_CanTwoHand (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_CanTwoHand);
	float t1 = F (83331); // (read before written on a path: the VM's slot)
	float t0;
	// if(e.weapon == WID_SWORD && VR_ADMelee_Kind(e.weaponflags) == VR_SWORDKIND_DAGGER && cvar_hget(cvarh_vr_flat_1h_dagger) != 0)
	t0 = E (e)->weapon == 13.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (e)->weaponflags);
		t1 = F (OFS_RETURN) == G->IID_EMPATHY_SHIELDS_;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = bi::clientpref (p, G->cvarh_vr_flat_1h_dagger) != 0.0f; // (sysprefs: the player's own, rvweap M7)
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if((e.weapon == WID_AXE || e.weapon == WID_SUPERAXE) && cvar_hget(cvarh_vr_flat_1h_axe) != 0)
	t0 = E (e)->weapon == 2.0f;
	if (!QI (t0))
	{
		t1 = E (e)->weapon == 18.0f;
	}
	if ((t0 || t1) && bi::clientpref (p, G->cvarh_vr_flat_1h_axe) != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_WeaponHands(e.model) != 1; // (syshands: weapons.txt hands, one hand only; Not Allowed counts as it)
	t0 = qc::VR_WeaponHands (E (e)->model) != 1.0f;
	return t0;
}

// vr_embedhold.qc:1019
float VR_Embed_FlatOtherCanJoin (Ent e, Ent p, float xOther)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatOtherCanJoin);
	float t1 = F (77531); // (read before written on a path: the VM's slot)
	float t6 = F (83336); // (read before written on a path: the VM's slot)
	float flatOther, dropped, ternary, side, ternary_77506, ab2, t, ternary_77521, dist, reach, ok, ternary_77528, t0;
	int ternary_77529;
	glm::vec3 shoulder, a, b, ab, grip, v0;
	// float flatOther = max(0, cvar_hget(cvarh_vr_flat_embed_other_hand));
	flatOther = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_embed_other_hand));
	// if(!VR_FlatPlay(p) || cvar_hget(cvarh_vr_flat_embed_arm) == 0 || flatOther <= 0 || !VR_Embed_CanTwoHand(e, p))
	t0 = !qc::VR_FlatPlay (p) || qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) == 0.0f;
	t1 = flatOther <= 0.0f;
	if ((t0 || t1) || !qc::VR_Embed_CanTwoHand (e, p))
	{
		// return FALSE;
		return 0.0f;
	}
	// if((e.vr_hold_hands & VR_Embed_Bit(xOther)) ||
	t0 = E (e)->vr_hold_hands;
	t0 = (float)((int)t0 & (int)qc::VR_Embed_Bit (xOther));
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		// !VR_Hand_Free(p, xOther, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED) || !VRIsHandWeaponless(p, xOther))
		t1 = !qc::VR_Hand_Free (p, xOther, 12.0f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t6 = !(((E (p)->weapon * (xOther != G->cVR_OffHand)) + (E (p)->weapon2 * (xOther == G->cVR_OffHand))) == 0.0f);
	}
	if (t0 || t6)
	{
		// return FALSE;
		return 0.0f;
	}
	// float dropped = (xOther == cVR_OffHand) ? e.vr_hold_flatdrop_off : e.vr_hold_flatdrop_main;
	if (xOther == G->cVR_OffHand)
	{
		ternary = E (e)->vr_hold_flatdrop_off;
	}
	else
	{
		ternary = E (e)->vr_hold_flatdrop_main;
	}
	dropped = ternary;
	// if(dropped > 0 && time < dropped + 0.4)
	t0 = dropped > 0.0f;
	if (QI (t0))
	{
		t6 = G->time < (dropped + 0.400000006f);
	}
	if (t0 && t6)
	{
		// return FALSE;
		return 0.0f;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	// float side = xOther == cVR_OffHand ? -1 : 1;
	if (xOther == G->cVR_OffHand)
	{
		ternary_77506 = -1.0f;
	}
	else
	{
		ternary_77506 = 1.0f;
	}
	side = ternary_77506;
	// vector shoulder = p.origin + p.view_ofs - '0 0 5' + v_right * (side * 6);
	v0 = (E (p)->origin + E (p)->view_ofs) - glm::vec3 (0.0f, 0.0f, 5.0f);
	shoulder = v0 + (G->v_right * (side * 6.0f));
	// vector a = e.origin;
	a = E (e)->origin;
	// vector b = e.vr_stick_at;
	b = E (e)->vr_stick_at;
	// vector ab = b - a;
	ab = b - a;
	// float ab2 = ab * ab;
	ab2 = qdot (ab, ab);
	// float t = ab2 > 0.01 ? max(0, min(1, ((shoulder - a) * ab) / ab2)) : 0;
	if (ab2 > 0.00999999978f)
	{
		t0 = qbi::max_ (0.0f, qbi::min_ (1.0f, qdot (shoulder - a, ab) / ab2));
		ternary_77521 = t0;
	}
	else
	{
		ternary_77521 = 0.0f;
	}
	t = ternary_77521;
	// vector grip = a + ab * t;
	grip = a + (ab * t);
	// float dist = min(vlen(grip - shoulder), vlen(a - shoulder));
	t0 = qbi::vlen (grip - shoulder);
	dist = qbi::min_ (t0, qbi::vlen (a - shoulder));
	// float reach = (VR_EMBED_FLATARM_REACH + 0.01 * flatOther) * VRMetersToUnits();
	t0 = G->VR_MELEE_POMMEL_SWORD_ + (0.00999999978f * flatOther);
	reach = t0 * qc::VRMetersToUnits ();
	// if(dropped > 0)
	if (dropped > 0.0f)
	{
		// reach = reach * 0.85;
		reach = reach * 0.850000024f;
	}
	// float ok = (dist <= reach);
	ok = dist <= reach;
	// if(cvar_hget(cvarh_vr_debug_axestick) >= (ok ? 1 : 4))
	t6 = qbi::cvar_hget (G->cvarh_vr_debug_axestick);
	if (ok != 0.0f)
	{
		ternary_77528 = 1.0f;
	}
	else
	{
		ternary_77528 = 4.0f;
	}
	if (t6 >= ternary_77528)
	{
		// xOther, e.netname, dist, reach, ok ? "takes it too" : "out of reach"));
		if (ok != 0.0f)
		{
			ternary_77529 = qstr::takes_it_too.id ();
		}
		else
		{
			ternary_77529 = qstr::out_of_reach.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::embedhold_flat_other_hand_g_on, xOther, E (e)->netname.bits (), dist, reach, ternary_77529));
	}
	// return ok;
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
	// if(!cvar_hget(cvarh_vr_flat_embed_arm))
	t0 = qbi::cvar_hget (G->cvarh_vr_flat_embed_arm);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector hostGo = (h.health > 0 && !h.vr_knockdown && !VR_Embed_InProp(e)) ? h.origin - xHostWas : '0 0 0';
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
	// vector went = hostGo; // (not the pose's way extrapolated: a body staggering under the stab read as going off. The engine keeps the drawn hand on its arm meanwh
	went = hostGo;
	// vr_embed_fgoff = (e.vr_hold_hands & 1) ? VR_Embed_FlatGap(e, p, cVR_OffHand, 0, went) : 0;
	if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap (e, p, G->cVR_OffHand, 0.0f, went);
		ternary_77514 = t0;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	G->vr_embed_fgoff = ternary_77514;
	// vr_embed_fgmain = (e.vr_hold_hands & 2) ? VR_Embed_FlatGap(e, p, cVR_MainHand, 0, went) : 0;
	if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap (e, p, G->TRUE_, 0.0f, went);
		ternary_77515 = t0;
	}
	else
	{
		ternary_77515 = 0.0f;
	}
	G->vr_embed_fgmain = ternary_77515;
	// float letgo = max(0, cvar_hget(cvarh_vr_embed_arm_letgo));
	letgo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_arm_letgo));
	// float slip = max(0, cvar_hget(cvarh_vr_flat_embed_arm_slip));
	slip = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_embed_arm_slip));
	// float limit = letgo + slip;
	limit = letgo + slip;
	// float gapOff = vr_embed_fgoff;
	gapOff = G->vr_embed_fgoff;
	// float gapMain = vr_embed_fgmain;
	gapMain = G->vr_embed_fgmain;
	// float handleGap = e.vr_hold_handle == 2 ? gapMain : gapOff;
	if (E (e)->vr_hold_handle == 2.0f)
	{
		ternary_77522 = gapMain;
	}
	else
	{
		ternary_77522 = gapOff;
	}
	handleGap = ternary_77522;
	// float per = vr_embed_fgper;
	per = G->vr_embed_fgper;
	// float away = VR_Embed_FlatGoingAway(e, p);
	away = qc::VR_Embed_FlatGoingAway (e, p);
	// if(away && handleGap > limit)
	if (away && (handleGap > limit))
	{
		// float point = (e.vr_stick_embed == AXESTICK_POINT);
		point = E (e)->vr_stick_embed == G->TRUE_;
		// float yields = VR_Embed_HostYields(e, h);
		yields = qc::VR_Embed_HostYields (e, h);
		// if(point && yields)
		if (point && yields)
		{
			// if(per > 1)
			if (per > 1.0f)
			{
				// float u = (handleGap - limit) / per;
				u = (handleGap - limit) / per;
				// if(u >= e.vr_stick_depth + e.vr_stick_slide)
				if (u >= (E (e)->vr_stick_depth + E (e)->vr_stick_slide))
				{
					// VR_Embed_Free(e, VR_Embed_Why("pulled out by the arm", u, e.vr_stick_depth + e.vr_stick_slide, "units"));
					I (OFS_RETURN) = qc::VR_Embed_Why (qstr::pulled_out_by_the_arm,
					                                   u,
					                                   E (e)->vr_stick_depth + E (e)->vr_stick_slide,
					                                   qstr::units)
					                     .id ();
					qc::VR_Embed_Free (e, Str (QI (F (OFS_RETURN))));
					// return TRUE;
					return G->TRUE_;
				}
				// vector back = e.vr_stick_dir * -u;
				back = E (e)->vr_stick_dir * (0.0f - u);
				// e.vr_stick_slide = e.vr_stick_slide - u;
				e.set (&qfields::vr_stick_slide, E (e)->vr_stick_slide - u);
				// e.vr_hold_flatrel_main = e.vr_hold_flatrel_main + back;
				e.set (&qfields::vr_hold_flatrel_main, E (e)->vr_hold_flatrel_main + back);
				// e.vr_hold_flatrel_off = e.vr_hold_flatrel_off + back;
				e.set (&qfields::vr_hold_flatrel_off, E (e)->vr_hold_flatrel_off + back);
				// e.vr_hold_lastmain = e.vr_hold_lastmain + back;
				e.set (&qfields::vr_hold_lastmain, E (e)->vr_hold_lastmain + back);
				// e.vr_hold_lastoff = e.vr_hold_lastoff + back;
				e.set (&qfields::vr_hold_lastoff, E (e)->vr_hold_lastoff + back);
				// VR_Embed_SlideFlesh(e, -u, 0.01 * VRMetersToUnits());
				t0 = 0.0f - u;
				t1 = 0.00999999978f * qc::VRMetersToUnits ();
				qc::VR_Embed_SlideFlesh (e, t0, t1);
				// if(cvar_hget(cvarh_vr_debug_axestick))
				t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
				if (QI (t0))
				{
					// dprint(sprintf("embedhold: flat arm draws %s back %.1f units (%.1f cm past it), %.1f in\n", e.netname, u, handleGap, e.vr_stick_depth + e.vr_stick_slide));
					t1 = E (e)->vr_stick_slide;
					bi::dprint (bi::sprintf (qstr::embedhold_flat_arm_draws_s_back,
					                         E (e)->netname.bits (),
					                         u,
					                         handleGap,
					                         E (e)->vr_stick_depth + t1));
				}
				// gapOff = gapOff - u * per;
				gapOff = gapOff - (u * per);
				// gapMain = gapMain - u * per;
				gapMain = gapMain - (u * per);
				// else
				goto s253156;
			}
			// if(cvar_hget(cvarh_vr_debug_axestick))
			t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
			if (QI (t0))
			{
				// dprint(sprintf("embedhold: flat arm runs out on %s (%.1f cm past it): it comes out\n", e.netname, handleGap));
				bi::dprint (bi::sprintf (qstr::embedhold_flat_arm_runs_out_on, E (e)->netname.bits (), handleGap));
			}
			// VR_Embed_Free(e, VR_Embed_Why("pulled out as the arm ran out", handleGap, limit, "cm"));
			I (OFS_RETURN) = qc::VR_Embed_Why (qstr::pulled_out_as_the_arm_ran, handleGap, limit, qstr::cm).id ();
			qc::VR_Embed_Free (e, Str (QI (F (OFS_RETURN))));
			// return TRUE;
			return G->TRUE_;
		}
		// string why = point ? "a heavy body" : "by its edge";
		if (point != 0.0f)
		{
			ternary_77532 = qstr::a_heavy_body.id ();
		}
		else
		{
			ternary_77532 = qstr::by_its_edge.id ();
		}
		why = ternary_77532;
		// if(cvar_hget(cvarh_vr_debug_axestick))
		t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("embedhold: flat arm runs out on %s (%.1f cm past it, %s): the hand lets go\n", e.netname, handleGap, why));
			bi::dprint (bi::sprintf (qstr::embedhold_flat_arm_runs_out_on_2, E (e)->netname.bits (), handleGap, why));
		}
		// VR_Embed_Say(VR_Embed_Why("the arm can't reach the hand on it: it lets go", handleGap, limit, "cm"));
		qc::VR_Embed_Say (Str (QI (qc::VR_Embed_Why (qstr::the_arm_can_t_reach_the, handleGap, limit, qstr::cm).bits ())));
		// VR_Embed_DropHands(e, sprintf("out of the arm's reach (%.1f cm past it, %s)", handleGap, why));
		bi::sprintf (qstr::out_of_the_arm_s_reach, handleGap, why);
		qc::VR_Embed_DropHands (e, Str (QI (F (OFS_RETURN))));
		// return FALSE;
		return 0.0f;
	}
	// if(away && (e.vr_hold_hands & 1) && e.vr_hold_handle != 1 && gapOff > limit)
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
		// e.vr_hold_flatdrop_off = time;
		e.set (&qfields::vr_hold_flatdrop_off, G->time);
		// VR_Embed_DropHand(e, cVR_OffHand, sprintf("out of the arm's reach (%.1f cm past it)", gapOff));
		bi::sprintf (qstr::out_of_the_arm_s_reach_2, gapOff);
		qc::VR_Embed_DropHand (e, G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
	}
	// if(away && (e.vr_hold_hands & 2) && e.vr_hold_handle != 2 && gapMain > limit)
	t0 = away != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (e)->vr_hold_hands & (int)2.0f);
	}
	t0 = (away && t0) && E (e)->vr_hold_handle != 2.0f;
	if (t0 && (gapMain > limit))
	{
		// e.vr_hold_flatdrop_main = time;
		e.set (&qfields::vr_hold_flatdrop_main, G->time);
		// VR_Embed_DropHand(e, cVR_MainHand, sprintf("out of the arm's reach (%.1f cm past it)", gapMain));
		bi::sprintf (qstr::out_of_the_arm_s_reach_2, gapMain);
		qc::VR_Embed_DropHand (e, G->TRUE_, Str (QI (F (OFS_RETURN))));
	}
	// return FALSE;
	return 0.0f;
}

// vr_embedhold.qc:1151
float VR_Embed_HoldThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HoldThink);
	float t1 = F (77627); // (read before written on a path: the VM's slot)
	float letgo, settle, flat, joinHand, ternary, dt, ternary_77511, cm, toGo, step, reached, handGap, ternary_77520,
	    room, far_, hands, jump, inProp, flatArm, flatNoWalkSlide, pullv, ternary_77556, tw, corpseTug, ternary_77559,
	    gripBy, ternary_77561, carry, tugged, ternary_77564, stepAlong, woundAlong, ternary_77567, armLen, along,
	    offLen, off, point, inShare, deepest, ternary_77584, armAlong, carriedNow, axialNow, ternary_77588,
	    ternary_77589, sprung, ternary_77591, ternary_77592, across, reachBy, ternary_77596, ternary_77597, corpse,
	    tetherAt, stick, rate, woodBy, over, tug, ternary_77611, least, ternary_77613, slip, move, ternary_77616, was,
	    moved, dmg, amp, tugged2, from, needs, near_, ternary_77625, t0, t2;
	int e, p, h, ternary_77594;
	glm::vec3 hostWas, dir, moved3, atHandNow, atOff, atMain, walk, wound, ternary_77544, slideMove, ternary_77552, arm,
	    offNow, ternary_77578, ternary_77599, awayFrom, v4;
	// entity e = self;
	e = G->self.ofs ();
	// entity p = e.vr_hold_player;
	p = E (e)->vr_hold_player.ofs ();
	// entity h = e.vr_stick_ent;
	h = E (e)->vr_stick_ent.ofs ();
	// vector hostWas = h.origin; // (flat play's VR_Embed_FlatArm: the drag's way this think)
	hostWas = E (h)->origin;
	// if(!cvar_hget(cvarh_vr_embed))
	t0 = qbi::cvar_hget (G->cvarh_vr_embed);
	if (!QI (t0))
	{
		// VR_Embed_Free(e, "vr_embed off");
		qc::VR_Embed_Free (Ent (e), qstr::vr_embed_off);
		// return TRUE;
		return G->TRUE_;
	}
	// if(p.classname != "player" || p.health <= 0)
	t0 = QCPP_SNE (E (p)->classname, qstr::player);
	if (!QI (t0))
	{
		t1 = E (p)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// VR_Embed_DropHands(e, "its holder is dead or gone"); // (it stays in the body)
		qc::VR_Embed_DropHands (Ent (e), qstr::its_holder_is_dead_or_gone);
		// return FALSE;
		return 0.0f;
	}
	fallClear (Ent (p), Ent (h)); // fallstick: falling onto him with it, you land beside him
	// VR_Embed_HandFrame(e, p, cVR_OffHand);
	qc::VR_Embed_HandFrame (Ent (e), Ent (p), G->cVR_OffHand);
	// VR_Embed_HandFrame(e, p, cVR_MainHand);
	qc::VR_Embed_HandFrame (Ent (e), Ent (p), G->TRUE_);
	// float letgo = max(0, cvar_hget(cvarh_vr_embed_arm_letgo)) + VR_Embed_FireMargin(e);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_arm_letgo);
	t0 = qbi::max_ (0.0f, F (OFS_RETURN));
	letgo = t0 + qc::VR_Embed_FireMargin (Ent (e));
	// float settle = max(cvar_hget(cvarh_vr_embed_arm_stretch_ease), cvar_hget(cvarh_vr_embed_free_ease)) + 0.1;
	t0 = qbi::cvar_hget (G->cvarh_vr_embed_arm_stretch_ease);
	settle = qbi::max_ (t0, qbi::cvar_hget (G->cvarh_vr_embed_free_ease)) + 0.100000001f;
	// if(time >= e.vr_hold_gapat_x + settle)
	if (G->time >= (E (e)->vr_hold_gapat.x + settle))
	{
		// e.vr_hold_gapoff = min(e.vr_hold_gapoff, p.vr_embed_armgap_x);
		F (OFS_RETURN) = qbi::min_ (E (e)->vr_hold_gapoff, E (p)->vr_embed_armgap.x);
		Ent (e).set (&qfields::vr_hold_gapoff, F (OFS_RETURN));
	}
	// if(time >= e.vr_hold_gapat_y + settle)
	if (G->time >= (E (e)->vr_hold_gapat.y + settle))
	{
		// e.vr_hold_gapmain = min(e.vr_hold_gapmain, p.vr_embed_armgap_y);
		F (OFS_RETURN) = qbi::min_ (E (e)->vr_hold_gapmain, E (p)->vr_embed_armgap.y);
		Ent (e).set (&qfields::vr_hold_gapmain, F (OFS_RETURN));
	}
	// float flat = VR_FlatPlay(p);
	flat = qc::VR_FlatPlay (Ent (p));
	// if(flat)
	if (flat != 0.0f)
	{
		// letgo = 1000000;
		letgo = 1000000.0f;
		// if(e.vr_hold_hands == 1 || e.vr_hold_hands == 2)
		if (E (e)->vr_hold_hands == 1.0f || E (e)->vr_hold_hands == 2.0f)
		{
			// float joinHand = e.vr_hold_hands == 2 ? cVR_OffHand : cVR_MainHand;
			if (E (e)->vr_hold_hands == 2.0f)
			{
				ternary = G->cVR_OffHand;
			}
			else
			{
				ternary = G->TRUE_;
			}
			joinHand = ternary;
			// if(!e.vr_hold_flatt && VR_Embed_FlatOtherCanJoin(e, p, joinHand))
			if (!E (e)->vr_hold_flatt && qc::VR_Embed_FlatOtherCanJoin (Ent (e), Ent (p), joinHand))
			{
				// VR_Embed_TakeHand(e, p, joinHand);
				qc::VR_Embed_TakeHand (Ent (e), Ent (p), joinHand);
			}
			// VR_Embed_FlatArmGaps(e, p);
		}
		qc::VR_Embed_FlatArmGaps (Ent (e), Ent (p));
	}
	// if((e.vr_hold_hands & 1) && e.vr_hold_gapoff <= letgo && p.vr_embed_armgap_x > e.vr_hold_gapoff + letgo)
	t0 = (float)((int)E (e)->vr_hold_hands & (int)1.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (e)->vr_hold_gapoff <= letgo;
	}
	if ((t0 && t1) && E (p)->vr_embed_armgap.x > (E (e)->vr_hold_gapoff + letgo))
	{
		// VR_Embed_Say(VR_Embed_Why("the arm can't reach the hand on it: it lets go", p.vr_embed_armgap_x - e.vr_hold_gapoff, letgo, "cm"));
		qc::VR_Embed_Say (Str (QI (
		    qc::VR_Embed_Why (qstr::the_arm_can_t_reach_the, E (p)->vr_embed_armgap.x - E (e)->vr_hold_gapoff, letgo, qstr::cm)
		        .bits ())));
		// VR_Embed_DropHand(e, cVR_OffHand, sprintf("out of the arm's reach (%.1f cm, from %.1f)", p.vr_embed_armgap_x, e.vr_hold_gapoff));
		bi::sprintf (qstr::out_of_the_arm_s_reach_3, E (p)->vr_embed_armgap.x, E (e)->vr_hold_gapoff);
		qc::VR_Embed_DropHand (Ent (e), G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
	}
	// if((e.vr_hold_hands & 2) && e.vr_hold_gapmain <= letgo && p.vr_embed_armgap_y > e.vr_hold_gapmain + letgo)
	t0 = (float)((int)E (e)->vr_hold_hands & (int)2.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (e)->vr_hold_gapmain <= letgo;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->vr_embed_armgap.y > (E (e)->vr_hold_gapmain + letgo);
	}
	if (t0 && t1)
	{
		// VR_Embed_Say(VR_Embed_Why("the arm can't reach the hand on it: it lets go", p.vr_embed_armgap_y - e.vr_hold_gapmain, letgo, "cm"));
		qc::VR_Embed_Say (Str (QI (
		    qc::VR_Embed_Why (qstr::the_arm_can_t_reach_the, E (p)->vr_embed_armgap.y - E (e)->vr_hold_gapmain, letgo, qstr::cm)
		        .bits ())));
		// VR_Embed_DropHand(e, cVR_MainHand, sprintf("out of the arm's reach (%.1f cm, from %.1f)", p.vr_embed_armgap_y, e.vr_hold_gapmain));
		bi::sprintf (qstr::out_of_the_arm_s_reach_3, E (p)->vr_embed_armgap.y, E (e)->vr_hold_gapmain);
		qc::VR_Embed_DropHand (Ent (e), G->TRUE_, Str (QI (F (OFS_RETURN))));
	}
	// if(!e.vr_hold_hands)
	if (!QI (E (e)->vr_hold_hands))
	{
		// e.vr_stick_shake = 0;
		Ent (e).set (&qfields::vr_stick_shake, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(p.vr_flatrl & (e.vr_hold_hands * 4))
	if ((float)((int)E (p)->vr_flatrl & (int)(E (e)->vr_hold_hands * 4.0f)) != 0.0f)
	{
		// e.vr_stick_shake = 0;
		Ent (e).set (&qfields::vr_stick_shake, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// float dt = max(0, time - e.vr_hold_last) * (vr_hand_time_scale > 0 ? 1 / vr_hand_time_scale : 1);
	t1 = qbi::max_ (0.0f, G->time - E (e)->vr_hold_last);
	if (G->vr_hand_time_scale > 0.0f)
	{
		ternary_77511 = 1.0f / G->vr_hand_time_scale;
	}
	else
	{
		ternary_77511 = 1.0f;
	}
	dt = t1 * ternary_77511;
	// e.vr_hold_last = time;
	Ent (e).set (&qfields::vr_hold_last, G->time);
	// float cm = 0.01 * VRMetersToUnits(); // units a cm
	cm = 0.00999999978f * qc::VRMetersToUnits ();
	// vector dir = e.vr_stick_dir;
	dir = E (e)->vr_stick_dir;
	// VR_Embed_Brake(e, p, h);
	qc::VR_Embed_Brake (Ent (e), Ent (p), Ent (h));
	// if(e.vr_stick_goal > 0)
	if (E (e)->vr_stick_goal > 0.0f)
	{
		// float toGo = e.vr_stick_goal - (e.vr_stick_depth + e.vr_stick_slide);
		t1 = E (e)->vr_stick_depth + E (e)->vr_stick_slide;
		toGo = E (e)->vr_stick_goal - t1;
		// float step = e.vr_stick_goal / max(0.01, cvar_hget(cvarh_vr_embed_enter_time)) * dt;
		t0 = E (e)->vr_stick_goal;
		t0 = t0 / qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_enter_time));
		step = t0 * dt;
		// float reached = FALSE;
		reached = 0.0f;
		// if(flat && cvar_hget(cvarh_vr_flat_embed_arm) != 0 && e.vr_stick_embed == AXESTICK_POINT)
		t0 = flat != 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) != 0.0f;
		}
		t0 = flat && t0;
		if (QI (t0))
		{
			t1 = E (e)->vr_stick_embed == G->TRUE_;
		}
		if (t0 && t1)
		{
			// float handGap = e.vr_hold_handle == 1 ? vr_embed_fgoff : vr_embed_fgmain;
			if (E (e)->vr_hold_handle == 1.0f)
			{
				ternary_77520 = G->vr_embed_fgoff;
			}
			else
			{
				ternary_77520 = G->vr_embed_fgmain;
			}
			handGap = ternary_77520;
			// float room = max(0, cvar_hget(cvarh_vr_embed_arm_letgo)) * 0.5 - handGap; // (half: the hold's own check after has room)
			t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_arm_letgo)) * 0.5f;
			room = t0 - handGap;
			// if(vr_embed_fgper > 0.001 && step * vr_embed_fgper > room)
			t0 = G->vr_embed_fgper > 0.00100000005f;
			if (QI (t0))
			{
				t1 = (step * G->vr_embed_fgper) > room;
			}
			if (t0 && t1)
			{
				// step = max(0, room / vr_embed_fgper);
				step = qbi::max_ (0.0f, room / G->vr_embed_fgper);
				// reached = TRUE;
				reached = G->TRUE_;
				// if(cvar_hget(cvarh_vr_debug_axestick))
				t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
				if (QI (t0))
				{
					// e.vr_stick_depth + e.vr_stick_slide + step, e.vr_stick_goal));
					bi::dprint (bi::sprintf (qstr::embedhold_flat_stab_into_s_stops,
					                         E (h)->classname.bits (),
					                         (E (e)->vr_stick_depth + E (e)->vr_stick_slide) + step,
					                         E (e)->vr_stick_goal));
				}
				// e.vr_stick_slide = e.vr_stick_slide + min(max(0, toGo), step);
			}
		}
		t0 = E (e)->vr_stick_slide;
		t0 = t0 + qbi::min_ (qbi::max_ (0.0f, toGo), step);
		Ent (e).set (&qfields::vr_stick_slide, t0);
		// if(toGo <= step || reached)
		if ((toGo <= step) || reached)
		{
			// e.vr_stick_goal = 0;
			Ent (e).set (&qfields::vr_stick_goal, 0.0f);
			// if(e.vr_hold_hands & 1)
			if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f)
			{
				// VR_Embed_SetG0(e, p, cVR_OffHand);
				qc::VR_Embed_SetG0 (Ent (e), Ent (p), G->cVR_OffHand);
			}
			// if(e.vr_hold_hands & 2)
			if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
			{
				// VR_Embed_SetG0(e, p, cVR_MainHand);
				qc::VR_Embed_SetG0 (Ent (e), Ent (p), G->TRUE_);
			}
			// return FALSE;
		}
		return 0.0f;
	}
	// if(VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay (Ent (p)) != 0.0f;
	if (QI (t0))
	{
		// VR_Embed_FlatPull(e, p);
		qc::VR_Embed_FlatPull (Ent (e), Ent (p));
	}
	// vector moved3 = '0 0 0';
	moved3 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float far = 0; // how much further the hand is from where it went in than it held it from
	far_ = 0.0f;
	// float hands = 0;
	hands = 0.0f;
	// vector atHandNow = '0 0 0';
	atHandNow = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(e.vr_hold_hands & 1)
	if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f)
	{
		// vector atOff = VR_Embed_HandPos(e, p, cVR_OffHand);
		atOff = qc::VR_Embed_HandPos (Ent (e), Ent (p), G->cVR_OffHand);
		// atHandNow = atOff;
		atHandNow = atOff;
		// moved3 = moved3 + atOff - e.vr_hold_lastoff;
		moved3 = (moved3 + atOff) - E (e)->vr_hold_lastoff;
		// far = far + vlen(atOff - e.vr_stick_at) - (e.vr_hold_distoff - e.vr_stick_slide);
		t0 = far_ + qbi::vlen (atOff - E (e)->vr_stick_at);
		t1 = E (e)->vr_hold_distoff - E (e)->vr_stick_slide;
		far_ = t0 - t1;
		// e.vr_hold_lastoff = atOff;
		Ent (e).set (&qfields::vr_hold_lastoff, atOff);
		// hands = hands + 1;
		hands = hands + 1.0f;
	}
	// if(e.vr_hold_hands & 2)
	if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
	{
		// vector atMain = VR_Embed_HandPos(e, p, cVR_MainHand);
		atMain = qc::VR_Embed_HandPos (Ent (e), Ent (p), G->TRUE_);
		// atHandNow = atMain;
		atHandNow = atMain;
		// moved3 = moved3 + atMain - e.vr_hold_lastmain;
		moved3 = (moved3 + atMain) - E (e)->vr_hold_lastmain;
		// far = far + vlen(atMain - e.vr_stick_at) - (e.vr_hold_distmain - e.vr_stick_slide);
		t0 = far_ + qbi::vlen (atMain - E (e)->vr_stick_at);
		t1 = E (e)->vr_hold_distmain - E (e)->vr_stick_slide;
		far_ = t0 - t1;
		// e.vr_hold_lastmain = atMain;
		Ent (e).set (&qfields::vr_hold_lastmain, atMain);
		// hands = hands + 1;
		hands = hands + 1.0f;
	}
	// moved3 = moved3 * (1 / hands);
	moved3 = moved3 * (1.0f / hands);
	// far = far / hands;
	far_ = far_ / hands;
	// float jump = VR_EMBED_JUMP * VRMetersToUnits() * max(dt, 0.001);
	F (OFS_RETURN) = qc::VRMetersToUnits ();
	t0 = G->QVR_HS_RIGHT_UPPER_HOLSTER_ * F (OFS_RETURN);
	jump = t0 * qbi::max_ (dt, 0.00100000005f);
	// vector walk = p.origin - e.vr_hold_lastorg;
	walk = E (p)->origin - E (e)->vr_hold_lastorg;
	// float inProp = VR_Embed_InProp(e);
	inProp = qc::VR_Embed_InProp (Ent (e));
	// if(VR_Blade_Jumped(e.vr_hold_lastwound, e.vr_stick_at))
	t0 = qc::VR_Blade_Jumped (E (e)->vr_hold_lastwound, E (e)->vr_stick_at) != 0.0f;
	if (QI (t0))
	{
		// VR_Embed_Free(e, sprintf("the wound jumped %.0f units in a frame (a teleporter)", vlen(e.vr_stick_at - e.vr_hold_lastwound)));
		F (OFS_RETURN) = qbi::vlen (E (e)->vr_stick_at - E (e)->vr_hold_lastwound);
		bi::sprintf (qstr::the_wound_jumped_0f_units_in, F (OFS_RETURN));
		qc::VR_Embed_Free (Ent (e), Str (QI (F (OFS_RETURN))));
		// return TRUE;
		return G->TRUE_;
	}
	// vector wound =(h.health > 0 && !h.vr_knockdown && !inProp) ? h.origin - e.vr_hold_lasthost : e.vr_stick_at - e.vr_hold_lastwound;
	t0 = E (h)->health > 0.0f && !E (h)->vr_knockdown;
	t1 = !inProp;
	if (t0 && t1)
	{
		ternary_77544 = E (h)->origin - E (e)->vr_hold_lasthost;
	}
	else
	{
		ternary_77544 = E (e)->vr_stick_at - E (e)->vr_hold_lastwound;
	}
	wound = ternary_77544;
	// e.vr_hold_lastorg = p.origin;
	Ent (e).set (&qfields::vr_hold_lastorg, E (p)->origin);
	// e.vr_hold_lastwound = e.vr_stick_at;
	Ent (e).set (&qfields::vr_hold_lastwound, E (e)->vr_stick_at);
	// e.vr_hold_lasthost = h.origin;
	Ent (e).set (&qfields::vr_hold_lasthost, E (h)->origin);
	// if(vlen(moved3) > jump)
	t0 = qbi::vlen (moved3) > jump;
	if (QI (t0))
	{
		// moved3 = '0 0 0';
		moved3 = glm::vec3 (0.0f, 0.0f, 0.0f);
		// walk = '0 0 0';
		walk = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// if(vlen(walk) > jump)
	t0 = qbi::vlen (walk) > jump;
	if (QI (t0))
	{
		// walk = '0 0 0';
		walk = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// if(vlen(wound) > jump)
	t0 = qbi::vlen (wound) > jump;
	if (QI (t0))
	{
		// wound = '0 0 0';
		wound = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// float flatArm = (flat && cvar_hget(cvarh_vr_flat_embed_arm) != 0);
	t0 = flat != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) != 0.0f;
	}
	flatArm = flat && t0;
	// float flatNoWalkSlide = (flat && (e.vr_stick_embed != AXESTICK_POINT || (flatArm && !VR_Embed_HostYields(e, h))));
	t0 = flat != 0.0f;
	if (QI (t0))
	{
		t0 = E (e)->vr_stick_embed != G->TRUE_;
		if (!QI (t0))
		{
			t1 = flatArm != 0.0f;
			if (QI (t1))
			{
				t1 = !qc::VR_Embed_HostYields (Ent (e), Ent (h));
			}
			t1 = flatArm && t1;
		}
		t0 = t0 || t1;
	}
	flatNoWalkSlide = flat && t0;
	// vector slideMove = flatNoWalkSlide ? (moved3 - walk) : moved3;
	if (flatNoWalkSlide != 0.0f)
	{
		ternary_77552 = moved3 - walk;
	}
	else
	{
		ternary_77552 = moved3;
	}
	slideMove = ternary_77552;
	// float pullv = dt > 0 ? -(slideMove * dir) / dt / VRMetersToUnits() : 0;
	if (dt > 0.0f)
	{
		t0 = (0.0f - qdot (slideMove, dir)) / dt;
		ternary_77556 = t0 / qc::VRMetersToUnits ();
	}
	else
	{
		ternary_77556 = 0.0f;
	}
	pullv = ternary_77556;
	// float tw = max(0.01, cvar_hget(cvarh_vr_embed_hold_axe_tug_time));
	tw = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_tug_time));
	// e.vr_hold_tugv = e.vr_hold_tugv + (pullv - e.vr_hold_tugv) * min(1, dt / tw);
	t0 = E (e)->vr_hold_tugv;
	t1 = pullv - E (e)->vr_hold_tugv;
	t2 = dt / tw;
	t1 = t1 * qbi::min_ (1.0f, t2);
	t0 = t0 + t1;
	t1 = QF (QCPP_ADDRESS (e, fld::vr_hold_tugv, 253685));
	QCPP_STOREP (QI (t1), QI (t0));
	// float corpseTug = cvar_hget(e.vr_stick_embed == AXESTICK_POINT ? cvarh_vr_embed_hold_corpse_tug_sword : cvarh_vr_embed_hold_corpse_tug_axe);
	if (E (e)->vr_stick_embed == G->TRUE_)
	{
		ternary_77559 = G->cvarh_vr_embed_hold_corpse_tug_sword;
	}
	else
	{
		ternary_77559 = G->cvarh_vr_embed_hold_corpse_tug_axe;
	}
	corpseTug = qbi::cvar_hget (ternary_77559);
	// float gripBy = max(0, cvar_hget(cvarh_vr_embed_hold_strength));
	gripBy = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_strength));
	// if(h.health > 0)
	if (E (h)->health > 0.0f)
	{
		// corpseTug = (h.vr_knockdown && VR_Embed_Skewer(h) > 0) ? corpseTug * max(0, gripBy - 1) : 0;
		t0 = E (h)->vr_knockdown;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = qc::VR_Embed_Skewer (Ent (h)) > 0.0f;
		}
		if (t0 && t1)
		{
			ternary_77561 = corpseTug * qbi::max_ (0.0f, gripBy - 1.0f);
		}
		else
		{
			ternary_77561 = 0.0f;
		}
		corpseTug = ternary_77561;
		// else
		// corpseTug = corpseTug * max(1, gripBy);
	}
	else
	{
		corpseTug = corpseTug * qbi::max_ (1.0f, gripBy);
		// float carry = corpseTug > 0 && e.vr_hold_tugv < corpseTug;
	}
	t0 = corpseTug > 0.0f;
	if (QI (t0))
	{
		t1 = E (e)->vr_hold_tugv < corpseTug;
	}
	carry = t0 && t1;
	// float tugged = (h.health <= 0 && !carry) ? (moved3 - walk) * dir : 0;
	if ((E (h)->health <= 0.0f) && (!carry))
	{
		ternary_77564 = qdot (moved3 - walk, dir);
	}
	else
	{
		ternary_77564 = 0.0f;
	}
	tugged = ternary_77564;
	// float stepAlong = slideMove * dir - tugged;
	stepAlong = qdot (slideMove, dir) - tugged;
	// float woundAlong = wound * dir;
	woundAlong = qdot (wound, dir);
	// fallstick (ROUND26): a live, knocked-down host on the ground holds against a pull back up along a sword stabbed down
	// into him by his weight: that share of the hand's draw out along it is the blade's (his drift out with it, the hold's
	// spring lifting him, not counted against the slide), as a blade in the floor slides out. A pull across the blade
	// still lifts or drags him (the spring; vr_embed_test 23 cases 35, 36), a level one along it as before.
	if (stepAlong < 0.0f)
		woundAlong = woundAlong * (1.0f - weightHolds (Ent (e), Ent (h)));
	// stepAlong = tugged + stepAlong - (stepAlong > 0 ? max(0, min(stepAlong, woundAlong)) : min(0, max(stepAlong, woundAlong)));
	t0 = tugged + stepAlong;
	if (stepAlong > 0.0f)
	{
		t1 = qbi::max_ (0.0f, qbi::min_ (stepAlong, woundAlong));
		ternary_77567 = t1;
	}
	else
	{
		ternary_77567 = qbi::min_ (0.0f, qbi::max_ (stepAlong, woundAlong));
	}
	stepAlong = t0 - ternary_77567;
	// vector arm = moved3 - walk;
	arm = moved3 - walk;
	// arm = arm - dir * (arm * dir);
	arm = arm - (dir * qdot (arm, dir));
	// float armLen = vlen(arm);
	armLen = qbi::vlen (arm);
	// if(armLen > 0.001)
	if (armLen > 0.00100000005f)
	{
		// arm = arm * ((armLen - max(0, min(armLen, wound * arm * (1 / armLen)))) / armLen);
		t0 = armLen - qbi::max_ (0.0f, qbi::min_ (armLen, qdot (wound, arm) * (1.0f / armLen)));
		arm = arm * (t0 / armLen);
	}
	// e.vr_hold_err = e.vr_hold_err + stepAlong;
	Ent (e).set (&qfields::vr_hold_err, E (e)->vr_hold_err + stepAlong);
	// if(e.vr_hold_err * e.vr_hold_slack <= 0)
	if ((E (e)->vr_hold_err * E (e)->vr_hold_slack) <= 0.0f)
	{
		// e.vr_hold_slack = 0;
		Ent (e).set (&qfields::vr_hold_slack, 0.0f);
		// else if(fabs(e.vr_hold_err) < fabs(e.vr_hold_slack))
	}
	else
	{
		t0 = qbi::fabs (E (e)->vr_hold_err);
		t0 = t0 < qbi::fabs (E (e)->vr_hold_slack);
		if (QI (t0))
		{
			// e.vr_hold_slack = e.vr_hold_err;
			Ent (e).set (&qfields::vr_hold_slack, E (e)->vr_hold_err);
		}
		// float along = e.vr_hold_err - e.vr_hold_slack;
	}
	along = E (e)->vr_hold_err - E (e)->vr_hold_slack;
	// vector offNow = e.vr_hold_off + arm;
	offNow = E (e)->vr_hold_off + arm;
	// float offLen = vlen(offNow);
	offLen = qbi::vlen (offNow);
	// e.vr_hold_offslack = min(e.vr_hold_offslack, offLen);
	F (OFS_RETURN) = qbi::min_ (E (e)->vr_hold_offslack, offLen);
	Ent (e).set (&qfields::vr_hold_offslack, F (OFS_RETURN));
	// float off = (offLen - e.vr_hold_offslack) * max(0, 1 - VR_EMBED_OFF_RELAX * dt); // (the slow drift forgiven: past the gap only)
	t0 = offLen - E (e)->vr_hold_offslack;
	off = t0 * qbi::max_ (0.0f, 1.0f - (G->VR_MELEE_GUN_LAND_ * dt));
	// e.vr_hold_off = offLen > 0.001 ? offNow * ((e.vr_hold_offslack + off) / offLen) : '0 0 0';
	if (offLen > 0.00100000005f)
	{
		ternary_77578 = offNow * ((E (e)->vr_hold_offslack + off) / offLen);
	}
	else
	{
		ternary_77578 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	Ent (e).set (&qfields::vr_hold_off, ternary_77578);
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 3)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) >= 3.0f;
	if (QI (t0))
	{
		// dprint(sprintf("embedhold: %s along %.1f off %.1f units, %.1f further, %.1f in; this frame the hand %.1f, it %.1f along it\n", e.netname, along, off, far, e.vr_
		t0 = E (e)->vr_stick_depth + E (e)->vr_stick_slide;
		t2 = qdot (wound, dir);
		bi::dprint (
		    bi::sprintf (qstr::embedhold_s_along_1f_off_1f, E (e)->netname.bits (), along, off, far_, t0, qdot (moved3, dir), t2));
	}
	// float point = e.vr_stick_embed == AXESTICK_POINT;
	point = E (e)->vr_stick_embed == G->TRUE_;
	// float inShare = VR_Embed_InShare(e);
	inShare = qc::VR_Embed_InShare (Ent (e));
	// float deepest = point ? max(1, e.vr_stick_bladelen) * max(0, cvar_hget(cvarh_vr_embed_hold_sword_most)) * 0.01 - e.vr_stick_depth : 0;
	if (point != 0.0f)
	{
		t0 = qbi::max_ (1.0f, E (e)->vr_stick_bladelen);
		t0 = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_sword_most));
		ternary_77584 = (t0 * 0.00999999978f) - E (e)->vr_stick_depth;
	}
	else
	{
		ternary_77584 = 0.0f;
	}
	deepest = ternary_77584;
	// float armAlong = (moved3 - walk) * dir;
	armAlong = qdot (moved3 - walk, dir);
	// float carriedNow = 0;
	carriedNow = 0.0f;
	// e.vr_hold_carried = e.vr_hold_carried * max(0, 1 - dt / tw);
	t0 = E (e)->vr_hold_carried;
	t0 = t0 * qbi::max_ (0.0f, 1.0f - (dt / tw));
	Ent (e).set (&qfields::vr_hold_carried, t0);
	// if(carry && armAlong < 0)
	if (carry && (armAlong < 0.0f))
	{
		// e.vr_hold_carried = e.vr_hold_carried + armAlong;
		Ent (e).set (&qfields::vr_hold_carried, E (e)->vr_hold_carried + armAlong);
	}
	// if(!carry && e.vr_hold_carrying)
	t1 = E (e)->vr_hold_carrying;
	if ((!carry) && t1)
	{
		// carriedNow = e.vr_hold_carried;
		carriedNow = E (e)->vr_hold_carried;
		// e.vr_hold_err = e.vr_hold_err + carriedNow;
		Ent (e).set (&qfields::vr_hold_err, E (e)->vr_hold_err + carriedNow);
		// along = e.vr_hold_err - e.vr_hold_slack;
		t1 = E (e)->vr_hold_slack;
		along = E (e)->vr_hold_err - t1;
	}
	// if(!carry)
	if (!QI (carry))
	{
		// e.vr_hold_carried = 0;
		Ent (e).set (&qfields::vr_hold_carried, 0.0f);
	}
	// e.vr_hold_carrying = carry;
	Ent (e).set (&qfields::vr_hold_carrying, carry);
	// float axialNow = (carry && armAlong < 0) ? 0 : (((armAlong < 0 || e.vr_stick_slide < deepest - 0.01) ? armAlong : 0) + carriedNow);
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
		if (t0 || t1)
		{
			ternary_77589 = armAlong;
		}
		else
		{
			ternary_77589 = 0.0f;
		}
		ternary_77588 = ternary_77589 + carriedNow;
	}
	axialNow = ternary_77588;
	// float sprung = inProp ? VR_Embed_PropSpring(e, p, h, axialNow, dt) : VR_Embed_Spring(e, p, h, inShare, axialNow);
	if (inProp != 0.0f)
	{
		t0 = qc::VR_Embed_PropSpring (Ent (e), Ent (p), Ent (h), axialNow, dt);
		ternary_77591 = t0;
	}
	else
	{
		ternary_77591 = qc::VR_Embed_Spring (Ent (e), Ent (p), Ent (h), inShare, axialNow);
	}
	sprung = ternary_77591;
	// if(sprung && e.vr_hold_byhandle && e.vr_hold_handle)
	if ((sprung && E (e)->vr_hold_byhandle) && E (e)->vr_hold_handle)
	{
		// e.vr_hold_rot0 = VRGetEntHandRot(p, e.vr_hold_handle == 2 ? cVR_MainHand : cVR_OffHand);
		if (E (e)->vr_hold_handle == 2.0f)
		{
			ternary_77592 = G->TRUE_;
		}
		else
		{
			ternary_77592 = G->cVR_OffHand;
		}
		v4 = (E (p)->handrot * float (ternary_77592 != G->cVR_OffHand)) +
		     (E (p)->offhandrot * float (ternary_77592 == G->cVR_OffHand));
		Ent (e).set (&qfields::vr_hold_rot0, v4);
	}
	// float across = armLen / max(0.001, dt) / VRMetersToUnits();
	t1 = armLen / qbi::max_ (0.00100000005f, dt);
	across = t1 / qc::VRMetersToUnits ();
	// if(off > max(0, cvar_hget(cvarh_vr_embed_hold_break)) * cm && (!sprung || across >= cvar_hget(cvarh_vr_embed_hold_yank)))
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
		// VR_Embed_Free(e, VR_Embed_Why(sprung ? "yanked off its axis" : "off its axis", off / cm, cvar_hget(cvarh_vr_embed_hold_break), "cm"));
		if (sprung != 0.0f)
		{
			ternary_77594 = qstr::yanked_off_its_axis.id ();
		}
		else
		{
			ternary_77594 = qstr::off_its_axis.id ();
		}
		t1 = off / cm;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_hold_break);
		I (OFS_RETURN) = qc::VR_Embed_Why (Str (ternary_77594), t1, F (OFS_RETURN), qstr::cm).id ();
		qc::VR_Embed_Free (Ent (e), Str (QI (F (OFS_RETURN))));
		// return TRUE;
		return G->TRUE_;
	}
	// e.vr_hold_far = far / cm;
	Ent (e).set (&qfields::vr_hold_far, far_ / cm);
	// float reachBy = h.health <= 0 ? max(1, cvar_hget(cvarh_vr_embed_hold_reach_corpse)) :
	if (E (h)->health <= 0.0f)
	{
		t1 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_reach_corpse));
		ternary_77596 = t1;
		// ((h.vr_knockdown && !h.vr_kd_stagger) ? max(1, cvar_hget(cvarh_vr_embed_hold_reach_down)) : 1);
	}
	else
	{
		t1 = E (h)->vr_knockdown;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = !E (h)->vr_kd_stagger;
		}
		if (t1 && t2)
		{
			t1 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_reach_down));
			ternary_77597 = t1;
		}
		else
		{
			ternary_77597 = 1.0f;
		}
		ternary_77596 = ternary_77597;
	}
	reachBy = ternary_77596;
	// e.vr_hold_farmost = max(0, cvar_hget(cvarh_vr_embed_hold_reach)) * reachBy + VR_Embed_FireMargin(e);
	t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_reach)) * reachBy;
	t1 = t1 + qc::VR_Embed_FireMargin (Ent (e));
	t2 = QF (QCPP_ADDRESS (e, fld::vr_hold_farmost, 254056));
	QCPP_STOREP (QI (t2), QI (t1));
	// if(far > e.vr_hold_farmost * cm)
	if (far_ > (E (e)->vr_hold_farmost * cm))
	{
		// if(flat && (e.vr_stick_embed != AXESTICK_POINT || (!VR_Embed_HostYields(e, h) && VR_Embed_FlatGoingAway(e, p))))
		t1 = flat != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->vr_stick_embed != G->TRUE_;
			if (!QI (t1))
			{
				t2 = !qc::VR_Embed_HostYields (Ent (e), Ent (h)) && qc::VR_Embed_FlatGoingAway (Ent (e), Ent (p));
			}
			t1 = t1 || t2;
		}
		if (flat && t1)
		{
			// VR_Embed_DropHands(e, VR_Embed_Why("too far from the hand: lets go", far / cm, cvar_hget(cvarh_vr_embed_hold_reach) * reachBy, "cm"));
			t1 = far_ / cm;
			t2 = qbi::cvar_hget (G->cvarh_vr_embed_hold_reach) * reachBy;
			I (OFS_RETURN) = qc::VR_Embed_Why (qstr::too_far_from_the_hand_lets, t1, t2, qstr::cm).id ();
			qc::VR_Embed_DropHands (Ent (e), Str (QI (F (OFS_RETURN))));
			// return FALSE;
			return 0.0f;
		}
		// VR_Embed_Free(e, VR_Embed_Why("too far from the hand", far / cm, cvar_hget(cvarh_vr_embed_hold_reach) * reachBy, "cm"));
		t1 = far_ / cm;
		t2 = qbi::cvar_hget (G->cvarh_vr_embed_hold_reach) * reachBy;
		I (OFS_RETURN) = qc::VR_Embed_Why (qstr::too_far_from_the_hand, t1, t2, qstr::cm).id ();
		qc::VR_Embed_Free (Ent (e), Str (QI (F (OFS_RETURN))));
		// return TRUE;
		return G->TRUE_;
	}
	// float corpse = h.health <= 0;
	corpse = E (h)->health <= 0.0f;
	// if(!sprung)
	if (!QI (sprung))
	{
		// VR_Embed_Drag(e, h, atHandNow, far, flatArm ? walk * 0.4 : walk);
		if (flatArm != 0.0f)
		{
			ternary_77599 = walk * 0.400000006f;
		}
		else
		{
			ternary_77599 = walk;
		}
		qc::VR_Embed_Drag (Ent (e), Ent (h), atHandNow, far_, ternary_77599);
	}
	// if(flat)
	if (flat != 0.0f)
	{
		// if(VR_Embed_FlatArm(e, p, h, hostWas))
		t1 = qc::VR_Embed_FlatArm (Ent (e), Ent (p), Ent (h), hostWas) != 0.0f;
		if (QI (t1))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// if(!e.vr_hold_hands)
		if (!QI (E (e)->vr_hold_hands))
		{
			// return FALSE;
			return 0.0f;
		}
		// float tetherAt = max(0, cvar_hget(cvarh_vr_embed_tether_far)) * cm;
	}
	tetherAt = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_tether_far)) * cm;
	// vector awayFrom = atHandNow - e.vr_stick_at;
	awayFrom = atHandNow - E (e)->vr_stick_at;
	// awayFrom_z = 0;
	awayFrom.z = 0.0f;
	// if(!corpse || far <= tetherAt * 0.5 || walk * normalize(awayFrom) <= 0)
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
		// e.vr_hold_tether = FALSE;
		Ent (e).set (&qfields::vr_hold_tether, 0.0f);
		// else if(far > tetherAt)
	}
	else if (far_ > tetherAt)
	{
		// e.vr_hold_tether = TRUE;
		Ent (e).set (&qfields::vr_hold_tether, G->TRUE_);
	}
	// float stick = VR_Embed_Stick(e, inShare, corpse) * cm;
	stick = qc::VR_Embed_Stick (Ent (e), inShare, corpse) * cm;
	// float rate = VR_Embed_Rate(e, inShare, corpse) * cm;
	rate = qc::VR_Embed_Rate (Ent (e), inShare, corpse) * cm;
	// if(inProp)
	if (inProp != 0.0f)
	{
		// float woodBy = max(0.01, cvar_hget(cvarh_vr_embed_prop_stick));
		woodBy = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_embed_prop_stick));
		// stick = stick * woodBy;
		stick = stick * woodBy;
		// rate = rate / woodBy;
		rate = rate / woodBy;
	}
	// e.vr_hold_stick = stick / cm;
	t2 = QF (QCPP_ADDRESS (e, fld::vr_hold_stick, 254181));
	QCPP_STOREP (QI (t2), QI (stick / cm));
	// float over = fabs(along) - stick;
	over = qbi::fabs (along) - stick;
	// float tug = point ? 0 : max(0, cvar_hget(cvarh_vr_embed_hold_axe_tug)) * cm;
	if (point != 0.0f)
	{
		ternary_77611 = 0.0f;
	}
	else
	{
		ternary_77611 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_tug)) * cm;
	}
	tug = ternary_77611;
	// float least = tug > 0 ? min(0, 1 - e.vr_stick_depth) : -1000000;
	if (tug > 0.0f)
	{
		t1 = qbi::min_ (0.0f, 1.0f - E (e)->vr_stick_depth);
		ternary_77613 = t1;
	}
	else
	{
		ternary_77613 = -1000000.0f;
	}
	least = ternary_77613;
	// if(carry && along < 0)
	if (carry && (along < 0.0f))
	{
		// if(sprung && e.vr_hold_strain < 0.95)
		t1 = sprung != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->vr_hold_strain < 0.949999988f;
		}
		if (sprung && t1)
		{
			// e.vr_hold_err = max(e.vr_hold_err, e.vr_hold_slack - stick);
			F (OFS_RETURN) = qbi::max_ (E (e)->vr_hold_err, E (e)->vr_hold_slack - stick);
			Ent (e).set (&qfields::vr_hold_err, F (OFS_RETURN));
			// along = e.vr_hold_err - e.vr_hold_slack;
			t2 = E (e)->vr_hold_slack;
			along = E (e)->vr_hold_err - t2;
			// over = fabs(along) - stick;
			over = qbi::fabs (along) - stick;
		}
		// float slip = max(0, cvar_hget(cvarh_vr_embed_hold_corpse_slip)) * cm;
		slip = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_corpse_slip)) * cm;
		// if(over > slip && !VR_FlatPlay(p)) // (flat play: the hand stays on it, for another press)
		t1 = over > slip;
		if (QI (t1))
		{
			t2 = !qc::VR_FlatPlay (Ent (p));
		}
		if (t1 && t2)
		{
			// VR_Embed_Say(VR_Embed_Why("pulled too slowly, the body won't come: the hand slips off", e.vr_hold_tugv, corpseTug, "m/s"));
			qc::VR_Embed_Say (Str (QI (
			    qc::VR_Embed_Why (qstr::pulled_too_slowly_the_body_won, E (e)->vr_hold_tugv, corpseTug, qstr::m_s).bits ())));
			// VR_Embed_DropHands(e, sprintf("the body won't come (%.1f cm ahead, %.2f of %.2f m/s)", over / cm, e.vr_hold_tugv, corpseTug));
			bi::sprintf (qstr::the_body_won_t_come_1f, over / cm, E (e)->vr_hold_tugv, corpseTug);
			qc::VR_Embed_DropHands (Ent (e), Str (QI (F (OFS_RETURN))));
			// return FALSE;
			return 0.0f;
		}
		// over = 0;
		over = 0.0f;
	}
	// if(over > 0)
	if (over > 0.0f)
	{
		// float move = min(over * max(0, cvar_hget(cvarh_vr_embed_hold_follow)), rate) * dt * (along > 0 ? 1 : -1);
		t1 = qbi::min_ (over * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_hold_follow)), rate) * dt;
		if (along > 0.0f)
		{
			ternary_77616 = 1.0f;
		}
		else
		{
			ternary_77616 = -1.0f;
		}
		move = t1 * ternary_77616;
		// float was = e.vr_stick_slide;
		was = E (e)->vr_stick_slide;
		// e.vr_stick_slide = max(least, min(deepest, e.vr_stick_slide + move));
		F (OFS_RETURN) = qbi::min_ (deepest, E (e)->vr_stick_slide + move);
		F (OFS_RETURN) = qbi::max_ (least, F (OFS_RETURN));
		Ent (e).set (&qfields::vr_stick_slide, F (OFS_RETURN));
		// float moved = e.vr_stick_slide - was;
		moved = E (e)->vr_stick_slide - was;
		// e.vr_hold_err = e.vr_hold_err - moved;
		t2 = QF (QCPP_ADDRESS (e, fld::vr_hold_err, 254295));
		QCPP_STOREP (QI (t2), QI (E (e)->vr_hold_err - moved));
		// VR_Embed_SlideFlesh(e, moved, cm);
		qc::VR_Embed_SlideFlesh (Ent (e), moved, cm);
		// if(moved > 0 && cvar_hget(cvarh_vr_embed_hold_slide_damage) > 0 && h.takedamage && h.health > 0)
		t1 = moved > 0.0f && qbi::cvar_hget (G->cvarh_vr_embed_hold_slide_damage) > 0.0f;
		t2 = E (h)->takedamage;
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (h)->health > 0.0f;
		}
		if (t1 && t2)
		{
			// e.vr_hold_owed = e.vr_hold_owed + moved / (10 * cm) * cvar_hget(cvarh_vr_embed_hold_slide_damage);
			t1 = E (e)->vr_hold_owed;
			t2 = moved / (10.0f * cm);
			t2 = t2 * qbi::cvar_hget (G->cvarh_vr_embed_hold_slide_damage);
			t1 = t1 + t2;
			t2 = QF (QCPP_ADDRESS (e, fld::vr_hold_owed, 254321));
			QCPP_STOREP (QI (t2), QI (t1));
			// if(e.vr_hold_owed >= 1)
			if (E (e)->vr_hold_owed >= 1.0f)
			{
				// float dmg = floor(e.vr_hold_owed);
				dmg = qbi::floor (E (e)->vr_hold_owed);
				// e.vr_hold_owed = e.vr_hold_owed - dmg;
				t2 = QF (QCPP_ADDRESS (e, fld::vr_hold_owed, 254331));
				QCPP_STOREP (QI (t2), QI (E (e)->vr_hold_owed - dmg));
				// T_Damage(h, e, p, dmg);
				qc::T_Damage (Ent (h), Ent (e), Ent (p), dmg);
			}
			// if(fabs(moved) > 0.001 && time >= e.vr_hold_buzz)
		}
		t1 = qbi::fabs (moved) > 0.00100000005f;
		if (QI (t1))
		{
			t2 = G->time >= E (e)->vr_hold_buzz;
		}
		if (t1 && t2)
		{
			// e.vr_hold_buzz = time + 0.06;
			Ent (e).set (&qfields::vr_hold_buzz, G->time + 0.0599999987f);
			// float amp = 0.25 + 0.35 * inShare;
			amp = 0.25f + (0.349999994f * inShare);
			// if(e.vr_hold_hands & 1)
			if ((float)((int)E (e)->vr_hold_hands & (int)1.0f) != 0.0f)
			{
				// VR_Embed_Haptic(p, cVR_OffHand, 0.05, 45, amp);
				qc::VR_Embed_Haptic (Ent (p), G->cVR_OffHand, 0.0500000007f, 45.0f, amp);
			}
			// if(e.vr_hold_hands & 2)
			if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
			{
				// VR_Embed_Haptic(p, cVR_MainHand, 0.05, 45, amp);
				qc::VR_Embed_Haptic (Ent (p), G->TRUE_, 0.0500000007f, 45.0f, amp);
			}
			// e.vr_stick_shake = 0;
		}
	}
	Ent (e).set (&qfields::vr_stick_shake, 0.0f);
	// if(tug > 0)
	if (tug > 0.0f)
	{
		// float tugged2 = -(e.vr_hold_err - e.vr_hold_slack) - stick;
		tugged2 = (0.0f - (E (e)->vr_hold_err - E (e)->vr_hold_slack)) - stick;
		// if(e.vr_stick_slide <= least + 0.01 && tugged2 > 0)
		t1 = E (e)->vr_stick_slide <= (least + 0.00999999978f);
		if (!(t1 && (tugged2 > 0.0f)))
		{
			return 0.0f;
		}
		// float from = max(0, min(0.99, cvar_hget(cvarh_vr_embed_tug_shake_from)));
		from = qbi::max_ (0.0f, qbi::min_ (0.99000001f, qbi::cvar_hget (G->cvarh_vr_embed_tug_shake_from)));
		// e.vr_stick_shake = max(0, min(1, (tugged2 / tug - from) / (1 - from)));
		t2 = 1.0f - from;
		F (OFS_RETURN) = qbi::min_ (1.0f, ((tugged2 / tug) - from) / t2);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		Ent (e).set (&qfields::vr_stick_shake, F (OFS_RETURN));
		// if(tugged2 >= tug)
		if (tugged2 >= tug)
		{
			// float needs = cvar_hget(cvarh_vr_embed_hold_axe_tug_speed);
			needs = qbi::cvar_hget (G->cvarh_vr_embed_hold_axe_tug_speed);
			// if(needs > 0 && e.vr_hold_tugv < needs)
			t1 = needs > 0.0f;
			if (QI (t1))
			{
				t2 = E (e)->vr_hold_tugv < needs;
			}
			if (t1 && t2)
			{
				// e.vr_stick_shake = 0;
				Ent (e).set (&qfields::vr_stick_shake, 0.0f);
				// if(VR_FlatPlay(p))
				t1 = qc::VR_FlatPlay (Ent (p)) != 0.0f;
				if (QI (t1))
				{
					// return FALSE; // (flat play: the hand stays on it, for another press)
					return 0.0f;
				}
				// VR_Embed_Say(VR_Embed_Why("tug too gentle: the hand comes off", e.vr_hold_tugv, needs, "m/s"));
				qc::VR_Embed_Say (Str (QI (
				    qc::VR_Embed_Why (qstr::tug_too_gentle_the_hand_comes, E (e)->vr_hold_tugv, needs, qstr::m_s).bits ())));
				// VR_Embed_DropHands(e, sprintf("tugged too gently (%.2f of %.2f m/s)", e.vr_hold_tugv, needs));
				bi::sprintf (qstr::tugged_too_gently_2f_of_2f, E (e)->vr_hold_tugv, needs);
				qc::VR_Embed_DropHands (Ent (e), Str (QI (F (OFS_RETURN))));
				// return FALSE;
				return 0.0f;
			}
			// e.vr_stick_shake = 0;
			Ent (e).set (&qfields::vr_stick_shake, 0.0f);
			// VR_Embed_Free(e, VR_Embed_Why("tugged out", tugged2 / cm, tug / cm, "cm"));
			qc::VR_Embed_Free (Ent (e),
			                   Str (QI (qc::VR_Embed_Why (qstr::tugged_out, tugged2 / cm, tug / cm, qstr::cm).bits ())));
			// return TRUE;
			return G->TRUE_;
		}
		// if(time >= e.vr_hold_buzz)
		if (!(G->time >= E (e)->vr_hold_buzz))
		{
			return 0.0f;
		}
		// e.vr_hold_buzz = time + 0.05;
		Ent (e).set (&qfields::vr_hold_buzz, G->time + 0.0500000007f);
		// float near = tugged2 / tug;
		near_ = tugged2 / tug;
		// VR_Embed_Haptic(p, (e.vr_hold_hands & 2) ? cVR_MainHand : cVR_OffHand, 0.05, 60 + 120 * near, 0.25 + 0.65 * near * near);
		if ((float)((int)E (e)->vr_hold_hands & (int)2.0f) != 0.0f)
		{
			ternary_77625 = G->TRUE_;
		}
		else
		{
			ternary_77625 = G->cVR_OffHand;
		}
		qc::VR_Embed_Haptic (Ent (p),
		                     ternary_77625,
		                     0.0500000007f,
		                     60.0f + (120.0f * near_),
		                     0.25f + ((0.649999976f * near_) * near_));
		// return FALSE;
		return 0.0f;
	}
	// else if(e.vr_stick_depth + e.vr_stick_slide <= 0)
	if ((E (e)->vr_stick_depth + E (e)->vr_stick_slide) <= 0.0f)
	{
		// VR_Embed_Free(e, VR_Embed_Why("pulled out: slid", -e.vr_stick_slide / cm, e.vr_stick_depth / cm, "cm"));
		qc::VR_Embed_Free (Ent (e),
		                   Str (QI (qc::VR_Embed_Why (qstr::pulled_out_slid,
		                                              (0.0f - E (e)->vr_stick_slide) / cm,
		                                              E (e)->vr_stick_depth / cm,
		                                              qstr::cm)
		                                .bits ())));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_embedhold.qc:1597
void VR_Embed_Derive (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Derive);
	float ternary, ternary_77503, t0;
	int ternary_77501, ternary_77502, ternary_77504, ternary_77505;
	// p.vr_embed_off = VR_Hand_Kind(p, cVR_OffHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_OffHand) : world;
	if (I (617))
	{
		ternary = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (p)->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		if (I (617))
		{
			ternary_77501 = E (p)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77501 = E (p)->vr_hold_ent_main.ofs ();
		}
		ternary_77502 = ternary_77501;
	}
	else
	{
		ternary_77502 = G->world.ofs ();
	}
	p.set (&qfields::vr_embed_off, Ent (ternary_77502));
	// p.vr_embed_main = VR_Hand_Kind(p, cVR_MainHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_MainHand) : world;
	if (I (616))
	{
		ternary_77503 = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary_77503 = E (p)->vr_hold_kind_main;
	}
	if (ternary_77503 == G->IID_WETSUIT_)
	{
		if (I (616))
		{
			ternary_77504 = E (p)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77504 = E (p)->vr_hold_ent_main.ofs ();
		}
		ternary_77505 = ternary_77504;
	}
	else
	{
		ternary_77505 = G->world.ofs ();
	}
	p.set (&qfields::vr_embed_main, Ent (ternary_77505));
	// p.vr_embed_handle = (p.vr_embed_off.vr_hold_handle & 1) + (p.vr_embed_main.vr_hold_handle & 2);
	// wpnstate (his VR note vrtesthall_2026-12-02_17-36-33: "if I was holding ... the shotgun from its pump, and I use it
	// to stab the enemy while holding it only from the pump, then I should still be holding onto the pump"): a hand that
	// stabbed it in holding it off its grip (vr_hold_offgrip) is drawn where it held it, not on its handle (the view's
	// embedPinStep keeps the hand's place on the model).
	t0 = (float)((int)E (E (p)->vr_embed_off)->vr_hold_handle & ~(int)E (E (p)->vr_embed_off)->vr_hold_offgrip & 1) +
	     (float)((int)E (E (p)->vr_embed_main)->vr_hold_handle & ~(int)E (E (p)->vr_embed_main)->vr_hold_offgrip & 2);
	p.set (&qfields::vr_embed_handle, t0);
	// };
}

// vr_embedhold.qc:1606
Str VR_Embed_StabWhy (Ent b, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xLeast, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_StabWhy);
	float len, along, tip, ternary_77521, ternary_77522, deg, t0;
	glm::vec3 line, axis, ternary;
	// vector line = b.mh_far - b.mh_grip;
	line = E (b)->mh_far - E (b)->mh_grip;
	// float len = vlen(line);
	len = qbi::vlen (line);
	// vector axis = len > 0.01 ? line * (1 / len) : '0 0 0';
	if (len > 0.00999999978f)
	{
		ternary = line * (1.0f / len);
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	axis = ternary;
	// float along = normalize(xDir) * axis;
	along = qdot (qbi::normalize (xDir), axis);
	// float tip = xKind >= 0 ? 1 - b.mh_c_f : (len > 0.01 ? vlen(b.mh_far - xAt) / len : 1);
	if (xKind >= 0.0f)
	{
		ternary_77521 = 1.0f - E (b)->mh_c_f;
	}
	else
	{
		if (len > 0.00999999978f)
		{
			ternary_77522 = qbi::vlen (E (b)->mh_far - xAt) / len;
		}
		else
		{
			ternary_77522 = 1.0f;
		}
		ternary_77521 = ternary_77522;
	}
	tip = ternary_77521;
	// float deg = atan2(sqrt(max(0, 1 - along * along)), along) * (180 / 3.14159265);
	deg = bi::atan2 (qbi::sqrt (qbi::max_ (0.0f, 1.0f - (along * along))), along) * 57.2957764f;
	// if(xKind >= 0 && xKind != VR_MKIND_STAB)
	if ((xKind >= 0.0f) && (xKind != G->TRUE_))
	{
		// return sprintf("the blow read as no stab (kind %g, not %g)", xKind, VR_MKIND_STAB);
		return bi::sprintf (qstr::the_blow_read_as_no_stab, xKind, G->TRUE_);
	}
	// if(xSpeed < xLeast)
	if (xSpeed < xLeast)
	{
		// return sprintf("too slow: %.1f, least %.1f m/s", xSpeed, xLeast);
		return bi::sprintf (qstr::too_slow_1f_least_1f_m, xSpeed, xLeast);
	}
	// if(along < cos(cvar_hget(cvarh_vr_embed_stab_angle) * (3.14159265 / 180)))
	t0 = along < qbi::cos (qbi::cvar_hget (G->cvarh_vr_embed_stab_angle) * 0.0174532924f);
	if (QI (t0))
	{
		// return sprintf("off its line: %.0f, most %.0f deg", deg, cvar_hget(cvarh_vr_embed_stab_angle));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_stab_angle);
		return bi::sprintf (qstr::off_its_line_0f_most_0f, deg, F (OFS_RETURN));
	}
	// if(tip > cvar_hget(cvarh_vr_embed_stab_tip) * 0.01)
	t0 = qbi::cvar_hget (G->cvarh_vr_embed_stab_tip) * 0.00999999978f;
	if (tip > t0)
	{
		// return sprintf("not by its tip: %.0f, most %.0f%% of the blade", tip * 100, cvar_hget(cvarh_vr_embed_stab_tip));
		t0 = tip * 100.0f;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_stab_tip);
		return bi::sprintf (qstr::not_by_its_tip_0f_most, t0, F (OFS_RETURN));
	}
	// return string_null;
	return G->string_null;
}

// vr_embedhold.qc:1638
void VR_Embed_Blow (Ent self, float xHand, Ent b, Ent m, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Blow);
	float wid, flags, how, ternary, len, along, lanceSpeed, ternary_77527, lanceTip, ternary_77529, t0, t1, t12, t14, t15;
	int why, ternary_77530, ternary_77531;
	glm::vec3 line, axis, ternary_77521, v0;
	// if(!cvar_hget(cvarh_vr_embed) || vr_embed_host != world || m == world || m.vr_gib || !self.ishuman ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_embed);
	t0 = t0 || (G->vr_embed_host != G->world);
	t0 = t0 || (m == G->world);
	t1 = E (m)->vr_gib;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// !((m.flags & FL_MONSTER) || VR_Melee_CorpseTarget(m) || VR_Embed_PropHost(m)))
		t1 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
		if (!(t1 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Melee_CorpseTarget (m);
		}
		t1 = t1 || F (OFS_RETURN);
		if (!QI (t1))
		{
			F (OFS_RETURN) = qc::VR_Embed_PropHost (m);
		}
		t1 = !(t1 || F (OFS_RETURN));
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float flags = VRGetEntWeaponFlags(self, xHand);
	flags = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// propbayonet (his VR note vrtutorial_2026-11-30_16-54-49): a gun held anywhere but its grip (QVR_WPNFLAG_FOREGRIP_CARRIED:
	// taken by its barrel or stock, or left carried by its foregrip) stabs and stays in with its blade too; VR_Embed_Try
	// marks that hand off the grip (vr_hold_offgrip), so the stuck gun never fires from it (VR_PropFire_Held).
	t15 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	// sysauditB: no weapon, but a blade carried (the loose bayonet): its blade says how (bladeProp)
	const Ent carried = t15 ? bladeProp (self, xHand) : G->world;
	if (t15 && carried == G->world)
	{
		// return;
		return;
	}
	// float how = DW_LanceHeld(xHand) ? weaponvalue("progs/dw_lance.mdl#vr", "embed") :
	t12 = carried == G->world && qc::DW_LanceHeld (self, xHand) != 0.0f;
	if (carried != G->world)
	{
		ternary = (float)qvr::axestick::bladeHow (carried.ed ());
	}
	else if (QI (t12))
	{
		t12 = bi::weaponvalue (qstr::progs_dw_lance_mdl_vr, qstr::embed);
		ternary = t12;
		// VR_Attach_Embed(WeaponIdToModel(wid, flags), VRGetEntWeaponInst(self, xHand));
	}
	else
	{
		I (OFS_RETURN) = qc::WeaponIdToModel (wid, flags).id ();
		t12 = F (OFS_RETURN);
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (self, xHand).ofs ();
		ternary = qc::VR_Attach_Embed (Str (QI (t12)), Ent (QI (F (OFS_RETURN))));
	}
	how = ternary;
	// if(how != AXESTICK_POINT && how != AXESTICK_EDGE)
	t14 = how != G->VR_ATT_DAGGER_;
	if ((how != G->TRUE_) && t14)
	{
		// return;
		return;
	}
	// vector line = b.mh_far - b.mh_grip;
	line = E (b)->mh_far - E (b)->mh_grip;
	// float len = vlen(line);
	len = qbi::vlen (line);
	// vector axis = len > 0.01 ? line * (1 / len) : '0 0 0';
	if (len > 0.00999999978f)
	{
		ternary_77521 = line * (1.0f / len);
	}
	else
	{
		ternary_77521 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	axis = ternary_77521;
	// float along = normalize(xDir) * axis;
	along = qdot (qbi::normalize (xDir), axis);
	// string why = string_null;
	why = G->string_null.id ();
	// if(how == AXESTICK_POINT && DW_LanceHeld(xHand))
	t12 = how == G->TRUE_;
	if (QI (t12))
	{
		F (OFS_RETURN) = qc::DW_LanceHeld (self, xHand);
	}
	if (t12 && F (OFS_RETURN))
	{
		// float lanceSpeed = cvar_hget(cvarh_vr_dw_lance_embed_speed);
		lanceSpeed = qbi::cvar_hget (G->cvarh_vr_dw_lance_embed_speed);
		// why = VR_Embed_StabWhy(b, xAt, xDir, xSpeed, lanceSpeed > 0 ? lanceSpeed : cvar_hget(cvarh_vr_embed_stab_speed), xKind);
		if (lanceSpeed > 0.0f)
		{
			ternary_77527 = lanceSpeed;
		}
		else
		{
			ternary_77527 = qbi::cvar_hget (G->cvarh_vr_embed_stab_speed);
		}
		why = qc::VR_Embed_StabWhy (b, xAt, xDir, xSpeed, ternary_77527, xKind).id ();
		// float lanceTip = xKind >= 0 ? 1 - b.mh_c_f : 1;
		if (xKind >= 0.0f)
		{
			ternary_77529 = 1.0f - E (b)->mh_c_f;
		}
		else
		{
			ternary_77529 = 1.0f;
		}
		lanceTip = ternary_77529;
		// if(why == string_null && lanceTip > cvar_hget(cvarh_vr_dw_lance_embed_tip) * 0.01)
		t12 = QCPP_SEQ (why, G->string_null);
		if (QI (t12))
		{
			t14 = qbi::cvar_hget (G->cvarh_vr_dw_lance_embed_tip) * 0.00999999978f;
			t14 = lanceTip > t14;
		}
		if (t12 && t14)
		{
			// why = sprintf("the Lance not by its very tip: %.0f, most %.0f%% of the line", lanceTip * 100, cvar_hget(cvarh_vr_dw_lance_embed_tip));
			t12 = lanceTip * 100.0f;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dw_lance_embed_tip);
			why = bi::sprintf (qstr::the_lance_not_by_its_very, t12, F (OFS_RETURN)).id ();
		}
		// else if(how == AXESTICK_POINT)
	}
	else if (how == G->TRUE_)
	{
		// why = VR_Embed_StabWhy(b, xAt, xDir, xSpeed, cvar_hget(cvarh_vr_embed_stab_speed), xKind);
		why = qc::VR_Embed_StabWhy (b, xAt, xDir, xSpeed, qbi::cvar_hget (G->cvarh_vr_embed_stab_speed), xKind).id ();
		// else
		// if(xKind >= 0 && xKind != VR_MKIND_SLASH)
	}
	else if ((xKind >= 0.0f) && (xKind != G->cVR_OffHand))
	{
		// why = sprintf("the blow read as no swing (kind %g, not %g)", xKind, VR_MKIND_SLASH);
		why = bi::sprintf (qstr::the_blow_read_as_no_swing, xKind, G->cVR_OffHand).id ();
		// else if(xSpeed < cvar_hget(cvarh_vr_embed_swing_speed))
	}
	else
	{
		t12 = xSpeed < qbi::cvar_hget (G->cvarh_vr_embed_swing_speed);
		if (QI (t12))
		{
			// why = sprintf("too slow: %.1f, least %.1f m/s", xSpeed, cvar_hget(cvarh_vr_embed_swing_speed));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_swing_speed);
			why = bi::sprintf (qstr::too_slow_1f_least_1f_m, xSpeed, F (OFS_RETURN)).id ();
		}
		// if(cvar_hget(cvarh_vr_debug_axestick))
	}
	t12 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI (t12))
	{
		// why == string_null ? "may stay in" : why));
		if (QCPP_SEQ (why, G->string_null))
		{
			ternary_77530 = qstr::may_stay_in.id ();
		}
		else
		{
			ternary_77530 = why;
		}
		bi::dprint (bi::sprintf (qstr::embedhold_blow_of_hand_g_at,
		                         xHand,
		                         E (m)->classname.bits (),
		                         xKind,
		                         xSpeed,
		                         along,
		                         E (b)->mh_c_f,
		                         ternary_77530));
	}
	// if(cvar_hget(cvarh_vr_debug_embed))
	t12 = qbi::cvar_hget (G->cvarh_vr_debug_embed) != 0.0f;
	if (QI (t12))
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
	// if(why != string_null)
	if (QI (QCPP_SNE (why, G->string_null)))
	{
		// return;
		return;
	}
	// vr_embed_host = m;
	G->vr_embed_host = m;
	fallBlow = FallBlow {self.ofs (), xHand, m.ofs (), G->time, qbi::vlen (qc::VR_Melee_MomentumOf (b))}; // fallstick (4)
	// vr_embed_hostmodel = m.modelindex;
	G->vr_embed_hostmodel = E (m)->modelindex;
	// vr_embed_at = xAt;
	G->vr_embed_at = xAt;
	// vr_embed_vel = normalize(xDir) * xSpeed * VRMetersToUnits();
	v0 = qbi::normalize (xDir) * xSpeed;
	G->vr_embed_vel = v0 * qc::VRMetersToUnits ();
	// };
}

// vr_embedhold.qc:1714
float VR_Embed_Try (float xHand, Ent m, float xModel, glm::vec3 xAt, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Try);
	const Ent self = game::self ();
	float t10 = F (77536); // (read before written on a path: the VM's slot)
	float wid, flags, other, helping, ternary_77514, stuck, t0, t1, t9, t12, t20, t29, t30, t32, t36, t38, t39, t41;
	int ternary, inst, w;
	glm::vec3 v6;
	bool t28;
	// if(m.vr_gib || m.modelindex != xModel || m.model == string_null || VRIsHandWeaponless(self, xHand))
	t0 = E (m)->vr_gib;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (m)->modelindex != xModel;
	}
	// sysauditB: a blade carried in the hand (the loose bayonet) goes in itself (bladeProp)
	const Ent carried = bladeProp (self, xHand);
	if (((t0 || t1) || QCPP_SEQ (E (m)->model, G->string_null)) ||
	    (((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f &&
	     carried == G->world))
	{
		// VR_Embed_Say(sprintf("NOT STUCK: %s", VRIsHandWeaponless(self, xHand) ? "the hand holds nothing now" : "the blow gibbed it or took its model"));
		if (!(t0 || t1 || QCPP_SEQ (E (m)->model, G->string_null)))
		{
			ternary = qstr::the_hand_holds_nothing_now.id ();
		}
		else
		{
			ternary = qstr::the_blow_gibbed_it_or_took.id ();
		}
		qc::VR_Embed_Say (Str (QI (bi::sprintf (qstr::not_stuck_s, ternary).bits ())));
		// return 0;
		return 0.0f;
	}
	// if(VR_MaterialOf(m) == VR_MAT_WOOD && !VR_Embed_PropHost(m))
	t9 = qc::VR_MaterialOf (m) == 4.0f;
	if (QI (t9))
	{
		t10 = !qc::VR_Embed_PropHost (m);
	}
	if (t9 && t10)
	{
		// VR_Embed_Say("NOT STUCK: the blow broke the crate, or it was taken up"); // (a crate's blow is dealt before: VR_Crate_Break)
		qc::VR_Embed_Say (qstr::not_stuck_the_blow_broke_the);
		// return 0;
		return 0.0f;
	}
	// if(m.vr_stick_cutat > 0 && time - m.vr_stick_cutat <= max(0, cvar_hget(cvarh_vr_embed_touch_wait)) + 0.05)
	t9 = E (m)->vr_stick_cutat > 0.0f;
	if (QI (t9))
	{
		t10 = G->time - E (m)->vr_stick_cutat;
		t12 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_touch_wait)) + 0.0500000007f;
		t10 = t10 <= t12;
	}
	if (t9 && t10)
	{
		// VR_Embed_Say("NOT STUCK: the blow cut a part off, it went through");
		qc::VR_Embed_Say (qstr::not_stuck_the_blow_cut_a);
		// return 0;
		return 0.0f;
	}
	// if(VR_AxeStick_BoneCut(m, ragdolllimb(m, xAt)))
	bi::ragdolllimb (m, xAt);
	t9 = qc::VR_AxeStick_BoneCut (m, F (OFS_RETURN)) != 0.0f;
	if (QI (t9))
	{
		// VR_Embed_Say(sprintf("NOT STUCK: the part it went into is cut off (bone %g)", ragdolllimb(m, xAt)));
		bi::ragdolllimb (m, xAt);
		qc::VR_Embed_Say (Str (QI (bi::sprintf (qstr::not_stuck_the_part_it_went, F (OFS_RETURN)).bits ())));
		// return 0;
		return 0.0f;
	}
	// sysauditB: the carried blade itself goes in (the engine's blade from its model: axestick looseBlade), as it sticks
	// when thrown; the hand keeps hold of it stuck (VR_Embed_TakeHand), it comes out into the hand as carried
	// (VR_Embed_Free). One hand: a carried prop is in one hand only (bladeProp: not carry_2h).
	if (carried != G->world)
	{
		carried.set (&qfields::owner, G->self);
		carried.set (&qfields::throwhit, G->TRUE_); // (its blow is dealt)
		carried.set (&qfields::throwdmgspeed, qc::VR_Throw_DmgSpeed ());
		G->vr_embed_stabbing = G->TRUE_;
		stuck = bi::embedstick (carried, m, xAt, xVel, xHand);
		G->vr_embed_stabbing = G->cVR_OffHand;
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
			G->vr_carry_quiet = G->TRUE_;
			qc::VR_Carry_Start (G->self, xHand, carried); // (back in the hand, as a weapon's record stays the hand's)
			G->vr_carry_quiet = quiet;
			return 0.0f;
		}
		qc::VR_Embed_TakeHand (carried, G->self, xHand);
		staggerMomentum = fallMomentum (self, xHand, m);
		qc::VR_Embed_Stagger (carried, m, xVel, qbi::vlen (xVel) / qc::VRMetersToUnits ());
		staggerMomentum = 0.0f;
		return 1.0f;
	}
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float flags = VRGetEntWeaponFlags(self, xHand);
	flags = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// entity inst = VRGetEntWeaponInst(self, xHand);
	inst = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float helping = VR_HandGrabUtil_IsHandGrabbing(self, other) && VR_Hand_Free(self, other, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED) &&
	t28 = !(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_);
	t29 = !t28;
	t32 = ((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (other != G->cVR_OffHand)) +
	      (t29 * (other == G->cVR_OffHand));
	if (t32 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Hand_Free (G->self, other, 12.0f);
	}
	t20 = t32 && F (OFS_RETURN);
	if (QI (t20))
	{
		// VRIsHandWeaponless(self, other) && (VRGet2HAiming(self) || weaponanygrip(self, other) != 0);
		t28 = ((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) == 0.0f;
	}
	t20 = t20 && t28;
	if (QI (t20))
	{
		t29 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
		t30 = t29 != 0.0f;
		if (!QI (t30))
		{
			t30 = bi::weaponanygrip (G->self, other) != 0.0f;
		}
		t29 = t29 || t30;
	}
	helping = t20 && t29;
	// if(VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_embed_arm) == 0)
	t20 = qc::VR_FlatPlay (G->self);
	t29 = t20 != 0.0f;
	if (QI (t29))
	{
		t29 = qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) == 0.0f;
	}
	if (t20 && t29)
	{
		// helping = FALSE;
		helping = G->cVR_OffHand;
	}
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t20 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI (t20))
	{
		// VR_HandGrabUtil_IsHandGrabbing(self, other), VR_Hand_Free(self, other, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED), VRIsHandWeaponless(self, other),
		t39 = ((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (other != G->cVR_OffHand)) +
		      ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (other == G->cVR_OffHand));
		t20 = qc::VR_Hand_Free (G->self, other, 12.0f);
		t36 = ((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) == 0.0f;
		// VRGet2HAiming(self), weaponanygrip(self, other), VR_Hand_Kind(self, other)));
		t38 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
		t41 = bi::weaponanygrip (G->self, other);
		if (other == G->cVR_OffHand)
		{
			ternary_77514 = self->vr_hold_kind_off;
		}
		else
		{
			ternary_77514 = self->vr_hold_kind_main;
		}
		bi::dprint (bi::sprintf (qstr::embedhold_the_other_hand_helps_g, helping, t39, t20, t36, t38, t41, ternary_77514));
	}
	// entity w = CreateThrownWeapon(self, wid, flags - (flags & QVR_WPNFLAG_SAW_STATE), inst, VRGetHandPos(xHand), VRGetHandRot(xHand),
	v6 = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	// '0 0 0', '0 0 0', FALSE, FALSE, 0);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = 0.0f;
	// (QVR_WPNFLAG_SAW_STATE and QVR_WPNFLAG_FOREGRIP_CARRIED are the hand's, not the gun's: the latter is vr_hold_offgrip below)
	w = QCALLI (qc::CreateThrownWeapon,
	            G->self,
	            wid,
	            flags - (float)((int)flags & ((int)G->IID_EMPATHY_SHIELDS_ | foregripCarried)),
	            inst,
	            v6,
	            (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand)),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(w == world)
	if (w == G->world.ofs ())
	{
		// return 0;
		return 0.0f;
	}
	// w.vr_wpn_from = self; // (taken back: a regrip, not a pickup)
	Ent (w).set (&qfields::vr_wpn_from, G->self);
	// w.throwhit = QVR_THROWHIT_HIT; // (its blow is dealt)
	Ent (w).set (&qfields::throwhit, G->TRUE_);
	// w.throwdmgspeed = VR_Throw_DmgSpeed();
	Ent (w).set (&qfields::throwdmgspeed, qc::VR_Throw_DmgSpeed ());
	// vr_embed_stabbing = TRUE;
	G->vr_embed_stabbing = G->TRUE_;
	// float stuck = embedstick(w, m, xAt, xVel, xHand);
	stuck = bi::embedstick (Ent (w), m, xAt, xVel, xHand);
	// vr_embed_stabbing = FALSE;
	G->vr_embed_stabbing = G->cVR_OffHand;
	// if(stuck <= 0)
	if (stuck <= 0.0f)
	{
		// vr_embed_gap = w.vr_stick_depth;
		G->vr_embed_gap = E (w)->vr_stick_depth;
		// remove(w); // (the weapon's record is the hand's still)
		bi::remove (Ent (w));
		// return stuck;
		return stuck;
	}
	// if(VR_AxeStick_BoneCut(m, w.vr_stick_bone))
	t20 = qc::VR_AxeStick_BoneCut (m, E (w)->vr_stick_bone) != 0.0f;
	if (QI (t20))
	{
		// VR_Embed_Say(sprintf("NOT STUCK: the part it went into is cut off (bone %g)", w.vr_stick_bone));
		qc::VR_Embed_Say (Str (QI (bi::sprintf (qstr::not_stuck_the_part_it_went, E (w)->vr_stick_bone).bits ())));
		// remove(w);
		bi::remove (Ent (w));
		// return 0;
		return 0.0f;
	}
	// if(!helping && VR_Embed_FlatOtherCanJoin(w, self, other))
	if (!helping && qc::VR_Embed_FlatOtherCanJoin (Ent (w), G->self, other))
	{
		// helping = TRUE;
		helping = G->TRUE_;
	}
	// VRSetHandEmpty(self, xHand);
	qc::VRSetHandEmpty (G->self, xHand);
	// VRHandStopFiring(self, xHand);
	qc::VRHandStopFiring (G->self, xHand);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	// VR_Embed_TakeHand(w, self, xHand);
	qc::VR_Embed_TakeHand (Ent (w), G->self, xHand);
	if ((int)flags & foregripCarried)
		Ent (w).set (&qfields::vr_hold_offgrip, (float)((int)E (w)->vr_hold_offgrip | (int)qc::VR_Embed_Bit (xHand)));
	// if(helping)
	if (helping != 0.0f)
	{
		// VR_Embed_TakeHand(w, self, other);
		qc::VR_Embed_TakeHand (Ent (w), G->self, other);
	}
	// VR_Embed_Stagger(w, m, xVel, vlen(xVel) / VRMetersToUnits());
	t20 = qbi::vlen (xVel);
	t20 = t20 / qc::VRMetersToUnits ();
	staggerMomentum = fallMomentum (self, xHand, m); // fallstick (4): a fall's stab knocks him down (collapseUnder)
	qc::VR_Embed_Stagger (Ent (w), m, xVel, t20);
	staggerMomentum = 0.0f;
	// return 1;
	return 1.0f;
}

// vr_embedhold.qc:1802
void VR_Embed_BlowsDone (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_BlowsDone);
	const Ent self = game::self ();
	float until, t0;
	int m;
	// entity m = vr_embed_host;
	m = G->vr_embed_host.ofs ();
	// vr_embed_host = world;
	G->vr_embed_host = G->world;
	// if(m == world)
	if (m == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(VR_Embed_Try(xHand, m, vr_embed_hostmodel, vr_embed_at, vr_embed_vel) < 0)
	t0 = qc::VR_Embed_Try (xHand, Ent (m), G->vr_embed_hostmodel, G->vr_embed_at, G->vr_embed_vel) < 0.0f;
	if (QI (t0))
	{
		// float until = time + max(0, cvar_hget(cvarh_vr_embed_touch_wait));
		until = G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_touch_wait));
		// if(xHand == cVR_MainHand)
		if (xHand == G->TRUE_)
		{
			// self.vr_embed_wait_main = m;
			self.set (&qfields::vr_embed_wait_main, Ent (m));
			// self.vr_embed_waitto_main = until;
			self.set (&qfields::vr_embed_waitto_main, until);
			// self.vr_embed_waitat_main = vr_embed_at;
			self.set (&qfields::vr_embed_waitat_main, G->vr_embed_at);
			// self.vr_embed_waitvel_main = vr_embed_vel;
			self.set (&qfields::vr_embed_waitvel_main, G->vr_embed_vel);
			// self.vr_embed_waitmdl_main = vr_embed_hostmodel;
			self.set (&qfields::vr_embed_waitmdl_main, G->vr_embed_hostmodel);
			// };
			return;
		}
		// self.vr_embed_wait_off = m;
		self.set (&qfields::vr_embed_wait_off, Ent (m));
		// self.vr_embed_waitto_off = until;
		self.set (&qfields::vr_embed_waitto_off, until);
		// self.vr_embed_waitat_off = vr_embed_at;
		self.set (&qfields::vr_embed_waitat_off, G->vr_embed_at);
		// self.vr_embed_waitvel_off = vr_embed_vel;
		self.set (&qfields::vr_embed_waitvel_off, G->vr_embed_vel);
		// self.vr_embed_waitmdl_off = vr_embed_hostmodel;
		self.set (&qfields::vr_embed_waitmdl_off, G->vr_embed_hostmodel);
	}
	// };
}

// vr_embedhold.qc:1833
void VR_Embed_WaitFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_WaitFrame);
	const Ent self = game::self ();
	float t1 = F (83407); // (read before written on a path: the VM's slot)
	float main_, r, ternary_77504, ternary_77511, ternary_77512, cmOff, t0;
	int m, ternary;
	glm::vec3 ternary_77505, ternary_77508;
	// float main = xHand == cVR_MainHand;
	main_ = xHand == G->TRUE_;
	// entity m = main ? self.vr_embed_wait_main : self.vr_embed_wait_off;
	if (main_ != 0.0f)
	{
		ternary = self->vr_embed_wait_main.ofs ();
	}
	else
	{
		ternary = self->vr_embed_wait_off.ofs ();
	}
	m = ternary;
	// if(m == world)
	if (m == G->world.ofs ())
	{
		// return;
		return;
	}
	// float r = cvar_hget(cvarh_vr_embed) ? VR_Embed_Try(xHand, m, main ? self.vr_embed_waitmdl_main : self.vr_embed_waitmdl_off, main ? self.vr_embed_waitat_main : s
	t0 = qbi::cvar_hget (G->cvarh_vr_embed) != 0.0f;
	if (QI (t0))
	{
		if (main_ != 0.0f)
		{
			ternary_77504 = self->vr_embed_waitmdl_main;
		}
		else
		{
			ternary_77504 = self->vr_embed_waitmdl_off;
		}
		if (main_ != 0.0f)
		{
			ternary_77505 = self->vr_embed_waitat_main;
		}
		else
		{
			ternary_77505 = self->vr_embed_waitat_off;
			// main ? self.vr_embed_waitvel_main : self.vr_embed_waitvel_off) : 0;
		}
		if (main_ != 0.0f)
		{
			ternary_77508 = self->vr_embed_waitvel_main;
		}
		else
		{
			ternary_77508 = self->vr_embed_waitvel_off;
		}
		t0 = qc::VR_Embed_Try (xHand, Ent (m), ternary_77504, ternary_77505, ternary_77508);
		ternary_77511 = t0;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	r = ternary_77511;
	// if(r < 0 && time < (main ? self.vr_embed_waitto_main : self.vr_embed_waitto_off))
	t0 = r < 0.0f;
	if (QI (t0))
	{
		if (main_ != 0.0f)
		{
			ternary_77512 = self->vr_embed_waitto_main;
		}
		else
		{
			ternary_77512 = self->vr_embed_waitto_off;
		}
		t1 = G->time < ternary_77512;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// if(r < 0)
	if (r < 0.0f)
	{
		// float cmOff = vr_embed_gap / (0.01 * VRMetersToUnits());
		t0 = 0.00999999978f * qc::VRMetersToUnits ();
		cmOff = G->vr_embed_gap / t0;
		// VR_Embed_Say(sprintf("blow at %s NOT STUCK: the blade never touched its model: %.1f cm off, most %.1f", m.classname, cmOff, cvar_hget(cvarh_vr_embed_touch)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_touch);
		qc::VR_Embed_Say (Str (
		    QI (bi::sprintf (qstr::blow_at_s_not_stuck_the, E (m)->classname.bits (), cmOff, F (OFS_RETURN)).bits ())));
		// if(cvar_hget(cvarh_vr_debug_axestick))
		t0 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("embedhold: blow at %s not stuck: the blade %.1f cm off its model\n", m.classname, cmOff));
			bi::dprint (bi::sprintf (qstr::embedhold_blow_at_s_not_stuck, E (m)->classname.bits (), cmOff));
		}
		// if(main)
	}
	if (main_ != 0.0f)
	{
		// self.vr_embed_wait_main = world;
		self.set (&qfields::vr_embed_wait_main, G->world);
		// };
		return;
	}
	// self.vr_embed_wait_off = world;
	self.set (&qfields::vr_embed_wait_off, G->world);
	// };
}

// vr_embedhold.qc:1867
void VR_Embed_LevelEnd (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_LevelEnd);
	float ternary, ternary_77505;
	int o, ternary_77502, ternary_77503, n, ternary_77506, ternary_77507, was;
	// entity o = VR_Hand_Kind(p, cVR_OffHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_OffHand) : world;
	if (I (617))
	{
		ternary = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (p)->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		if (I (617))
		{
			ternary_77502 = E (p)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77502 = E (p)->vr_hold_ent_main.ofs ();
		}
		ternary_77503 = ternary_77502;
	}
	else
	{
		ternary_77503 = G->world.ofs ();
	}
	o = ternary_77503;
	// entity n = VR_Hand_Kind(p, cVR_MainHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_MainHand) : world;
	if (I (616))
	{
		ternary_77505 = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary_77505 = E (p)->vr_hold_kind_main;
	}
	if (ternary_77505 == G->IID_WETSUIT_)
	{
		if (I (616))
		{
			ternary_77506 = E (p)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77506 = E (p)->vr_hold_ent_main.ofs ();
		}
		ternary_77507 = ternary_77506;
	}
	else
	{
		ternary_77507 = G->world.ofs ();
	}
	n = ternary_77507;
	// entity was = self;
	was = G->self.ofs ();
	// if(n != world)
	if (n != G->world.ofs ())
	{
		// VR_Embed_Free(n, "the level ends");
		qc::VR_Embed_Free (Ent (n), qstr::the_level_ends);
	}
	// if(o != world && o != n)
	if ((o != G->world.ofs ()) && (o != n))
	{
		// VR_Embed_Free(o, "the level ends");
		qc::VR_Embed_Free (Ent (o), qstr::the_level_ends);
	}
	// self = was;
	G->self = Ent (was);
	// VR_Skewer_AllOff(p);
	qc::VR_Skewer_AllOff (p);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Embed_PropHost ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_PropHost (Ent (I (OFS_PARM0)));
}
void VR_Embed_InProp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_InProp (Ent (I (OFS_PARM0)));
}
void VR_Embed_Bit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_Bit (F (OFS_PARM0));
}
void VR_Embed_Held ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_Held (Ent (I (OFS_PARM0)));
}
void VR_Embed_HeldBy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_HeldBy (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Embed_HandMayStrike ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_HandMayStrike (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Embed_HandPos ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Embed_HandPos (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Embed_FlatFire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_FlatFire (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Embed_FlatPull ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_FlatPull (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Embed_FlatGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_FlatGap (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3), QV (OFS_PARM4));
}
void VR_Embed_SetG0 ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_SetG0 (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Embed_Haptic ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_Haptic (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Embed_TakeHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_TakeHand (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Embed_FireMargin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_FireMargin (Ent (I (OFS_PARM0)));
}
void VR_Embed_DropHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_DropHand (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Embed_DropHands ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_DropHands (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Embed_Free ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_Free (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Embed_Grip ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_Grip (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Embed_HandOpen ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_HandOpen (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Embed_HandFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_HandFrame (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Embed_Say ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_Say (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Embed_Why ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Embed_Why (Str (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3))).id ();
}
void VR_Embed_Stick ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_Stick (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Embed_Rate ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_Rate (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Embed_InShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_InShare (Ent (I (OFS_PARM0)));
}
void VR_Embed_Skewer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_Skewer (Ent (I (OFS_PARM0)));
}
void VR_Embed_Light ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_Light (Ent (I (OFS_PARM0)));
}
void VR_Embed_DepthShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_DepthShare (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Embed_Stagger ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_Stagger (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Embed_Spring ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_Spring (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_Embed_PropSpring ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_PropSpring (Ent (I (OFS_PARM0)),
	                                          Ent (I (OFS_PARM1)),
	                                          Ent (I (OFS_PARM2)),
	                                          F (OFS_PARM3),
	                                          F (OFS_PARM4));
}
void VR_Embed_Drag ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_Drag (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Embed_TetherShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_TetherShare (Ent (I (OFS_PARM0)));
}
void VR_Embed_SlideFlesh ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_SlideFlesh (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Embed_Brake ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_Brake (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Embed_FlatGoingAway ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_FlatGoingAway (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Embed_HostYields ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_HostYields (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Embed_FlatArmGaps ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_FlatArmGaps (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Embed_CanTwoHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_CanTwoHand (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Embed_FlatOtherCanJoin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_FlatOtherCanJoin (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Embed_FlatArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_FlatArm (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), QV (OFS_PARM3));
}
void VR_Embed_HoldThink ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_HoldThink ();
}
void VR_Embed_Derive ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_Derive (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Embed_StabWhy ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Embed_StabWhy (Ent (I (OFS_PARM0)),
	                                       QV (OFS_PARM1),
	                                       QV (OFS_PARM2),
	                                       F (OFS_PARM3),
	                                       F (OFS_PARM4),
	                                       F (OFS_PARM5))
	                     .id ();
}
void VR_Embed_Blow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_Blow (game::self (),
	                   F (OFS_PARM0),
	                   Ent (I (OFS_PARM1)),
	                   Ent (I (OFS_PARM2)),
	                   QV (OFS_PARM3),
	                   QV (OFS_PARM4),
	                   F (OFS_PARM5),
	                   F (OFS_PARM6));
	QCPP_DONEG ();
}
void VR_Embed_Try ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Embed_Try (F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4));
}
void VR_Embed_BlowsDone ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_BlowsDone (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Embed_WaitFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_WaitFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Embed_LevelEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_Embed_LevelEnd (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
