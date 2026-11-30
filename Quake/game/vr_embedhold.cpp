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
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int embedprophold = 98;
constexpr int haptic = 71;
constexpr int clientpref = 243;
constexpr int embedsay = 294;
constexpr int monstergroupget = 165;
constexpr int canragdoll = 159;
constexpr int ragdollcanstagger = 163;
constexpr int strcat = 9630;
constexpr int embedproppull = 97;
constexpr int vectoyaw = 12;
constexpr int walkmove = 29;
constexpr int weaponvalue = 125;
constexpr int makevectors = 2;
constexpr int atan2 = 64;
constexpr int ragdolllimb = 183;
constexpr int weaponanygrip = 85;
constexpr int embedstick = 96;
constexpr int remove = 14;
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
using game::FnFrame;
using game::Ent;
constexpr int foregripCarried = 2; // QC QVR_WPNFLAG_FOREGRIP_CARRIED: the hand holds its gun anywhere but its grip
} // namespace

namespace qc
{

// vr_embedhold.qc:122
float VR_Embed_PropHost (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_PropHost, 2);
	float t0, t1;
	// return cvar_hget(cvarh_vr_embed_props) && VR_Crate_Is(m) && m.carry_player == world && m.solid == SOLID_BBOX;
	t0 = qbi::cvar_hget(G->cvarh_vr_embed_props);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_Crate_Is(m);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = E(m)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(m)->solid == G->VR_ATT_DAGGER_;
	}
	return t0 && t1;
}

// vr_embedhold.qc:128
float VR_Embed_InProp (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_InProp, 3);
	float t0;
	// return e.vr_stick_kind == AXESTICK_PROP && cvar_hget(cvarh_vr_embed_props) && VR_Crate_Is(e.vr_stick_ent);
	t0 = E(e)->vr_stick_kind == G->VR_ATT_DAGGER_ && qbi::cvar_hget(G->cvarh_vr_embed_props);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Crate_Is(QI(E(e)->vr_stick_ent.bits ()));
	}
	return t0 && F(OFS_RETURN);
}

// vr_embedhold.qc:148
float VR_Embed_Bit (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Bit, 2);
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
float VR_Embed_Held (int e)
{
	const FnFrame frame (fnum::VR_Embed_Held, 3);
	// return e.vr_hold_hands != 0;
	return E(e)->vr_hold_hands != 0.0f;
}

// vr_embedhold.qc:159
float VR_Embed_HeldBy (int e, int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HeldBy, 2);
	float t0;
	int t1 = I(77503); // (read before written on a path: the VM's slot)
	// return e != world && e.vr_hold_player == xPlayer && (e.vr_hold_hands & VR_Embed_Bit(xHand)) && VR_AxeStick_IsStuck(e);
	t0 = e != G->world.ofs ();
	if (QI(t0))
	{
		t1 = QI(E(e)->vr_hold_player.ofs () == xPlayer);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(e)->vr_hold_hands);
		t1 = QI((float)((int)QF(t1) & (int)qc::VR_Embed_Bit(xHand)));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AxeStick_IsStuck(e);
	}
	return t0 && F(OFS_RETURN);
}

// vr_embedhold.qc:165
float VR_Embed_HandMayStrike (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandMayStrike, 2);
	float ternary;
	// return time >= (xHand == cVR_MainHand ? p.vr_embed_quiet_main : p.vr_embed_quiet_off);
	if (xHand == G->TRUE_)
	{
		ternary = E(p)->vr_embed_quiet_main;
	}
	else
	{
		ternary = E(p)->vr_embed_quiet_off;
	}
	return G->time >= ternary;
}

// vr_embedhold.qc:172
glm::vec3 VR_Embed_HandPos (int e, int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandPos, 2);
	float t0;
	glm::vec3 ternary, v3;
	// if(!VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay(p);
	if (!QI(t0))
	{
		// return VRGetEntHandPos(p, xHand);
		return (E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand));
	}
	// return p.origin + (xHand == cVR_MainHand ? e.vr_hold_flatrel_main : e.vr_hold_flatrel_off) - e.vr_stick_dir * e.vr_hold_flatr;
	v3 = E(p)->origin;
	if (xHand == G->TRUE_)
	{
		ternary = E(e)->vr_hold_flatrel_main;
	}
	else
	{
		ternary = E(e)->vr_hold_flatrel_off;
	}
	return (v3 + ternary) - (E(e)->vr_stick_dir * E(e)->vr_hold_flatr);
}

// vr_embedhold.qc:182
float VR_Embed_FlatFire (int e, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatFire, 5);
	float t7 = F(83308); // (read before written on a path: the VM's slot)
	float bits, t0, t3;
	int t4 = I(83305); // (read before written on a path: the VM's slot)
	// float bits = 0;
	bits = 0.0f;
	// if((e.vr_hold_hands & 1) && VRGetEntFireButtonPressed(p, cVR_OffHand))
	t0 = (float)((int)E(e)->vr_hold_hands & (int)1.0f);
	if (t0 != 0.0f)
	{
		t3 = E(p)->button3;
		t4 = QI((E(p)->button0 * 0.0f) + t3);
	}
	if (t0 && QF(t4))
	{
		// bits = bits | 1;
		bits = (float)((int)bits | (int)1.0f);
	}
	// if((e.vr_hold_hands & 2) && VRGetEntFireButtonPressed(p, cVR_MainHand))
	t0 = (float)((int)E(e)->vr_hold_hands & (int)2.0f);
	if (t0 != 0.0f)
	{
		t4 = QI(E(p)->button0);
		t7 = QF(t4) + (E(p)->button3 * 0.0f);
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
void VR_Embed_FlatPull (int e, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatPull, 3);
	float fire, fresh, cycling, ternary, released, tapped, ternary_77507, dist, tp, th, t, back, t0, t1, t2;
	glm::vec3 out, v0;
	// float fire = VR_Embed_FlatFire(e, p);
	fire = qc::VR_Embed_FlatFire(e, p);
	// float fresh = fire & ~e.vr_hold_flatfire;
	fresh = (float)((int)fire & (int)(-1.0f - E(e)->vr_hold_flatfire));
	// if(VR_PropFire_Capable(e))
	t0 = qc::VR_PropFire_Capable(e) != 0.0f;
	if (QI(t0))
	{
		// if(fresh)
		if (fresh != 0.0f)
		{
			// float cycling = ((fresh & 2) && time < p.attack_finished) || ((fresh & 1) && time < p.offhand_attack_finished);
			t0 = (float)((int)fresh & (int)2.0f);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = G->time < E(p)->attack_finished;
			}
			t0 = t0 && t1;
			if (!QI(t0))
			{
				t1 = (float)((int)fresh & (int)1.0f);
				t2 = t1 != 0.0f;
				if (QI(t2))
				{
					t2 = G->time < E(p)->offhand_attack_finished;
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
			Ent (e).set (&qfields::vr_hold_flatpress, ternary);
		}
		// float released = e.vr_hold_flatfire & ~fire;
		t1 = -1.0f - fire;
		released = (float)((int)E(e)->vr_hold_flatfire & (int)t1);
		// float tapped = released && e.vr_hold_flatpress > 0 && time - e.vr_hold_flatpress <= max(0.01, cvar_hget(cvarh_vr_flat_embed_fire_tap)) &&
		t0 = released != 0.0f;
		if (QI(t0))
		{
			t0 = E(e)->vr_hold_flatpress > 0.0f;
		}
		t0 = released && t0;
		if (QI(t0))
		{
			t1 = G->time - E(e)->vr_hold_flatpress;
			t1 = t1 <= qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_flat_embed_fire_tap));
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			// e.vr_pfire_shot < e.vr_hold_flatpress - frametime * 1.5;
			t1 = E(e)->vr_pfire_shot < (E(e)->vr_hold_flatpress - (G->frametime * 1.5f));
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
	Ent (e).set (&qfields::vr_hold_flatfire, fire);
	// float dist = max(0, cvar_hget(cvarh_vr_flat_embed_pull));
	dist = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_embed_pull));
	// float tp = max(0.01, cvar_hget(cvarh_vr_flat_embed_pull_time));
	tp = qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_flat_embed_pull_time));
	// float th = max(0, cvar_hget(cvarh_vr_flat_embed_pull_hold));
	th = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_embed_pull_hold));
	// if(fresh && !e.vr_hold_flatt && dist > 0)
	t0 = fresh != 0.0f;
	if (QI(t0))
	{
		t0 = !E(e)->vr_hold_flatt;
	}
	if ((fresh && t0) && (dist > 0.0f))
	{
		// e.vr_hold_flatt = time;
		Ent (e).set (&qfields::vr_hold_flatt, G->time);
		// e.vr_hold_flatslide0 = e.vr_stick_slide;
		Ent (e).set (&qfields::vr_hold_flatslide0, E(e)->vr_stick_slide);
		// e.vr_hold_flatback = -1;
		Ent (e).set (&qfields::vr_hold_flatback, -1.0f);
		// e.vr_hold_flatpulls = e.vr_hold_flatpulls + 1;
		Ent (e).set (&qfields::vr_hold_flatpulls, E(e)->vr_hold_flatpulls + 1.0f);
		// if(cvar_hget(cvarh_vr_debug_axestick))
		t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("embedhold: flat pull %g on %s, %.1f units in\n", e.vr_hold_flatpulls, e.netname, e.vr_stick_depth + e.vr_stick_slide));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58324, "embedhold: flat pull %g on %s, %.1f units in\n"), E(e)->vr_hold_flatpulls, E(e)->netname.bits (), E(e)->vr_stick_depth + E(e)->vr_stick_slide));
		}
		// VR_Embed_Say(sprintf("flat pull %g: %.1f units in", e.vr_hold_flatpulls, e.vr_stick_depth + e.vr_stick_slide));
		qc::VR_Embed_Say(QI(QBUILTINF(qb::sprintf, QSTR(58325, "flat pull %g: %.1f units in"), E(e)->vr_hold_flatpulls, E(e)->vr_stick_depth + E(e)->vr_stick_slide)));
	}
	// if(!e.vr_hold_flatt)
	if (!QI(E(e)->vr_hold_flatt))
	{
		// e.vr_hold_flatr = 0;
		Ent (e).set (&qfields::vr_hold_flatr, 0.0f);
		// return;
		return;
	}
	// float t = time - e.vr_hold_flatt;
	t = G->time - E(e)->vr_hold_flatt;
	// if(t < tp)
	if (t < tp)
	{
		// e.vr_hold_flatr = dist * t / tp;
		Ent (e).set (&qfields::vr_hold_flatr, (dist * t) / tp);
		// return;
		return;
	}
	// if(t < tp + th)
	if (t < (tp + th))
	{
		// e.vr_hold_flatr = dist;
		Ent (e).set (&qfields::vr_hold_flatr, dist);
		// return;
		return;
	}
	// if(e.vr_hold_flatback < 0)
	if (E(e)->vr_hold_flatback < 0.0f)
	{
		// vector out = e.vr_stick_dir * min(0, e.vr_stick_slide - e.vr_hold_flatslide0);
		v0 = E(e)->vr_stick_dir;
		out = v0 * qbi::min_(0.0f, E(e)->vr_stick_slide - E(e)->vr_hold_flatslide0);
		// e.vr_hold_flatrel_off = e.vr_hold_flatrel_off + out;
		Ent (e).set (&qfields::vr_hold_flatrel_off, E(e)->vr_hold_flatrel_off + out);
		// e.vr_hold_flatrel_main = e.vr_hold_flatrel_main + out;
		Ent (e).set (&qfields::vr_hold_flatrel_main, E(e)->vr_hold_flatrel_main + out);
		// e.vr_hold_flatback = max(0, dist + min(0, e.vr_stick_slide - e.vr_hold_flatslide0));
		t0 = dist + qbi::min_(0.0f, E(e)->vr_stick_slide - E(e)->vr_hold_flatslide0);
		F(OFS_RETURN) = qbi::max_(0.0f, t0);
		Ent (e).set (&qfields::vr_hold_flatback, F(OFS_RETURN));
	}
	// float back = (t - tp - th) / tp;
	back = ((t - tp) - th) / tp;
	// if(back >= 1)
	if (back >= 1.0f)
	{
		// e.vr_hold_flatt = 0;
		Ent (e).set (&qfields::vr_hold_flatt, 0.0f);
		// e.vr_hold_flatr = 0;
		Ent (e).set (&qfields::vr_hold_flatr, 0.0f);
		// return;
		return;
	}
	// e.vr_hold_flatr = e.vr_hold_flatback * (1 - back);
	t0 = E(e)->vr_hold_flatback * (1.0f - back);
	Ent (e).set (&qfields::vr_hold_flatr, t0);
	// };
}

// vr_embedhold.qc:280
float VR_Embed_FlatGap (int e, int p, float xHand, float xIn, glm::vec3 xWent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatGap, 2);
	float gap, ternary, more, t0, t1;
	glm::vec3 seen, ternary_77511, step, eyeNext, next;
	// float gap = xHand == cVR_MainHand ? p.vr_embed_armpast_y : p.vr_embed_armpast_x;
	if (xHand == G->TRUE_)
	{
		ternary = E(p)->vr_embed_armpast.y;
	}
	else
	{
		ternary = E(p)->vr_embed_armpast.x;
	}
	gap = ternary;
	// vector seen = xHand == cVR_MainHand ? p.vr_embed_armseenmain : p.vr_embed_armseenoff;
	if (xHand == G->TRUE_)
	{
		ternary_77511 = E(p)->vr_embed_armseenmain;
	}
	else
	{
		ternary_77511 = E(p)->vr_embed_armseenoff;
	}
	seen = ternary_77511;
	// if(!vr_embed_fgarmed || seen == '0 0 0')
	if ((!G->vr_embed_fgarmed) || qveq(seen, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return gap;
		return gap;
	}
	// vector step = p.origin + p.view_ofs - vr_embed_fgroot;
	step = (E(p)->origin + E(p)->view_ofs) - G->vr_embed_fgroot;
	// vector eyeNext = p.vr_embed_armeye + step;
	eyeNext = E(p)->vr_embed_armeye + step;
	// vector next = e.origin + xWent + e.vr_stick_dir * xIn;
	next = (E(e)->origin + xWent) + (E(e)->vr_stick_dir * xIn);
	// float more = (vlen(next - eyeNext) - vlen(seen - p.vr_embed_armeye)) / (0.01 * VRMetersToUnits());
	t0 = qbi::vlen(next - eyeNext);
	t0 = t0 - qbi::vlen(seen - E(p)->vr_embed_armeye);
	t1 = 0.00999999978f * qc::VRMetersToUnits();
	more = t0 / t1;
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 4 && xIn == 0)
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) >= 4.0f;
	if (t0 && (xIn == 0.0f))
	{
		// vlen(next - seen), vlen(eyeNext - p.vr_embed_armeye)));
		t0 = qbi::vlen(next - seen);
		F(OFS_RETURN) = qbi::vlen(eyeNext - E(p)->vr_embed_armeye);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58326, "embedhold: flat gap hand %g: %.1f cm measured, %.1f more (th..."), xHand, gap, more, t0, F(OFS_RETURN)));
	}
	// return gap + more;
	return gap + more;
}

// vr_embedhold.qc:301
void VR_Embed_SetG0 (int e, int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_SetG0, 2);
	float from, t0, t1;
	glm::vec3 rel, at, gap, v0, v3, v4;
	// if(VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay(p) != 0.0f;
	if (QI(t0))
	{
		// vector rel = e.origin - p.origin;
		rel = E(e)->origin - E(p)->origin;
		// if(xHand == cVR_MainHand)
		if (xHand == G->TRUE_)
		{
			// e.vr_hold_flatrel_main = rel;
			Ent (e).set (&qfields::vr_hold_flatrel_main, rel);
			// else
			// e.vr_hold_flatrel_off = rel;
		}
		else
		{
			Ent (e).set (&qfields::vr_hold_flatrel_off, rel);
			// e.vr_hold_flatt = 0;
		}
		Ent (e).set (&qfields::vr_hold_flatt, 0.0f);
		// e.vr_hold_flatr = 0;
		Ent (e).set (&qfields::vr_hold_flatr, 0.0f);
	}
	// vector at = VR_Embed_HandPos(e, p, xHand);
	at = qc::VR_Embed_HandPos(e, p, xHand);
	// float from = max(vlen(at - e.vr_stick_at), vlen(e.origin - e.vr_stick_at)) + e.vr_stick_slide;
	t0 = qbi::vlen(at - E(e)->vr_stick_at);
	F(OFS_RETURN) = qbi::vlen(E(e)->origin - E(e)->vr_stick_at);
	from = qbi::max_(t0, F(OFS_RETURN)) + E(e)->vr_stick_slide;
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// e.vr_hold_distmain = from;
		Ent (e).set (&qfields::vr_hold_distmain, from);
		// e.vr_hold_lastmain = at;
		Ent (e).set (&qfields::vr_hold_lastmain, at);
		// else
		// e.vr_hold_distoff = from;
	}
	else
	{
		Ent (e).set (&qfields::vr_hold_distoff, from);
		// e.vr_hold_lastoff = at;
		Ent (e).set (&qfields::vr_hold_lastoff, at);
		// e.vr_hold_lastwound = e.vr_stick_at;
	}
	Ent (e).set (&qfields::vr_hold_lastwound, E(e)->vr_stick_at);
	// e.vr_hold_lastorg = p.origin;
	Ent (e).set (&qfields::vr_hold_lastorg, E(p)->origin);
	// e.vr_hold_lasthost = e.vr_stick_ent.origin;
	v0 = E(E(e)->vr_stick_ent)->origin;
	Ent (e).set (&qfields::vr_hold_lasthost, v0);
	// if(VR_Embed_Bit(xHand) == e.vr_hold_handle)
	F(OFS_RETURN) = qc::VR_Embed_Bit(xHand);
	if (F(OFS_RETURN) == E(e)->vr_hold_handle)
	{
		// e.vr_hold_rot0 = VRGetEntHandRot(p, xHand); // (the leeway turns it from here: vr_axestick.cpp place)
		v4 = (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand));
		Ent (e).set (&qfields::vr_hold_rot0, v4);
		// vector gap = at - e.origin;
		gap = at - E(e)->origin;
		// e.vr_hold_err = gap * e.vr_stick_dir;
		Ent (e).set (&qfields::vr_hold_err, qdot(gap, E(e)->vr_stick_dir));
		// e.vr_hold_off = gap - e.vr_stick_dir * e.vr_hold_err;
		v3 = gap - (E(e)->vr_stick_dir * E(e)->vr_hold_err);
		Ent (e).set (&qfields::vr_hold_off, v3);
		// e.vr_hold_slack = e.vr_hold_err;
		Ent (e).set (&qfields::vr_hold_slack, E(e)->vr_hold_err);
		// e.vr_hold_offslack = vlen(e.vr_hold_off);
		F(OFS_RETURN) = qbi::vlen(E(e)->vr_hold_off);
		Ent (e).set (&qfields::vr_hold_offslack, F(OFS_RETURN));
		// if(VR_Embed_InProp(e))
		t1 = qc::VR_Embed_InProp(e) != 0.0f;
		if (QI(t1))
		{
			// e.vr_hold_propon = FALSE; // (the crate's pull takes its hold again: VR_Embed_PropSpring)
			Ent (e).set (&qfields::vr_hold_propon, 0.0f);
			// e.vr_hold_axial = 0;
			Ent (e).set (&qfields::vr_hold_axial, 0.0f);
			// embedprophold(e.vr_stick_ent, p, xHand, '0 0 0', '0 0 0', '0 0 0', -1, 0);
			QBUILTIN(qb::embedprophold, E(e)->vr_stick_ent.bits (), p, xHand, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), -1.0f, 0.0f);
		}
		// };
	}
}

// vr_embedhold.qc:355
void VR_Embed_Haptic (int p, float xHand, float xFor, float xFreq, float xAmp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Haptic, 8);
	int was;
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// haptic(xHand, 0.0, xFor, xFreq, xAmp);
	QBUILTIN(qb::haptic, xHand, 0.0f, xFor, xFreq, xAmp);
	// self = was;
	G->self = Ent (was);
	// };
}

// vr_embedhold.qc:364
void VR_Embed_TakeHand (int e, int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_TakeHand, 6);
	float ternary, bit, st, t0;
	int t1;
	// VR_Hand_Busy(xPlayer, xHand, VR_HOLD_EMBED, e, "embedded blade");
	qc::VR_Hand_Busy(xPlayer, xHand, G->IID_WETSUIT_, e, QSTR(58327, "embedded blade"));
	// if(VR_Hand_Kind(xPlayer, xHand) != VR_HOLD_EMBED)
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(xPlayer)->vr_hold_kind_main;
	}
	if (ternary != G->IID_WETSUIT_)
	{
		// return;
		return;
	}
	// float bit = VR_Embed_Bit(xHand);
	bit = qc::VR_Embed_Bit(xHand);
	// e.vr_hold_player = xPlayer;
	Ent (e).set (&qfields::vr_hold_player, Ent (xPlayer));
	// e.vr_hold_hands = e.vr_hold_hands | bit;
	Ent (e).set (&qfields::vr_hold_hands, (float)((int)E(e)->vr_hold_hands | (int)bit));
	// if(!e.vr_hold_handle)
	if (!QI(E(e)->vr_hold_handle))
	{
		// e.vr_hold_handle = bit;
		Ent (e).set (&qfields::vr_hold_handle, bit);
	}
	// (a hand taking a stuck gun takes its handle, VR_RevGrip_Embed; VR_Embed_Try marks a blow's hand that held it off its grip)
	Ent (e).set (&qfields::vr_hold_offgrip, (float)((int)E(e)->vr_hold_offgrip & ~(int)bit));
	// e.vr_hold_last = time;
	Ent (e).set (&qfields::vr_hold_last, G->time);
	// e.vr_hold_flatfire = VR_Embed_FlatFire(e, xPlayer); // (a fire button still held from the blow is no pull: a fresh press is)
	F(OFS_RETURN) = qc::VR_Embed_FlatFire(e, xPlayer);
	Ent (e).set (&qfields::vr_hold_flatfire, F(OFS_RETURN));
	// e.vr_hold_flatpress = 0; // (nor its let-go a tap: embedfire)
	Ent (e).set (&qfields::vr_hold_flatpress, 0.0f);
	// e.vr_hold_tugv = 0;
	Ent (e).set (&qfields::vr_hold_tugv, 0.0f);
	// e.vr_hold_carried = 0;
	Ent (e).set (&qfields::vr_hold_carried, 0.0f);
	// e.vr_hold_carrying = FALSE;
	Ent (e).set (&qfields::vr_hold_carrying, 0.0f);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// e.vr_hold_gapmain = 1000000;
		Ent (e).set (&qfields::vr_hold_gapmain, 1000000.0f);
		// e.vr_hold_gapat_y = time;
		QSETF(e, fld::vr_hold_gapat_y, 251120, G->time);
		// else
		// e.vr_hold_gapoff = 1000000;
	}
	else
	{
		Ent (e).set (&qfields::vr_hold_gapoff, 1000000.0f);
		// e.vr_hold_gapat_x = time;
		QSETF(e, fld::vr_hold_gapat_x, 251125, G->time);
		// VR_Embed_SetG0(e, xPlayer, xHand);
	}
	qc::VR_Embed_SetG0(e, xPlayer, xHand);
	// float st = VR_EMBED_ST_RELEASE;
	st = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// if(!VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand) || clientpref(xPlayer, cvarh_vr_weapon_grip_mode) == 1 || vr_grip_sticky_test)
	t1 = QI((float)((int)E(xPlayer)->vrbits0 & (int)G->FL_CLIENT_));
	t0 = !(((!(!QF(t1))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand)));
	if (!QI(t0))
	{
		t1 = QI(QBUILTINF(qb::clientpref, xPlayer, G->cvarh_vr_weapon_grip_mode) == 1.0f);
	}
	if ((t0 || QF(t1)) || G->vr_grip_sticky_test)
	{
		// st = 0;
		st = 0.0f;
	}
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// e.vr_hold_stmain = st;
		Ent (e).set (&qfields::vr_hold_stmain, st);
		// else
		// e.vr_hold_stoff = st;
	}
	else
	{
		Ent (e).set (&qfields::vr_hold_stoff, st);
		// VR_Embed_Haptic(xPlayer, xHand, 0.08, 50, 0.6);
	}
	qc::VR_Embed_Haptic(xPlayer, xHand, 0.0799999982f, 50.0f, 0.600000024f);
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("embedhold: %s held by hand %g, %.1f units in, axis %v\n", e.netname, xHand, e.vr_stick_depth + e.vr_stick_slide,
		// e.vr_stick_dir));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58328, "embedhold: %s held by hand %g, %.1f units in, axis %v\n"), E(e)->netname.bits (), xHand, E(e)->vr_stick_depth + E(e)->vr_stick_slide, E(e)->vr_stick_dir));
	}
	// };
}

// vr_embedhold.qc:421
float VR_Embed_FireMargin (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FireMargin, 3);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t0;
	// if(e.vr_pfire_shot <= 0 || time - e.vr_pfire_shot > max(0, cvar_hget(cvarh_vr_embed_fire_hold_time)))
	t0 = E(e)->vr_pfire_shot <= 0.0f;
	if (!QI(t0))
	{
		t1 = G->time - E(e)->vr_pfire_shot;
		t1 = t1 > qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_fire_hold_time));
	}
	if (t0 || t1)
	{
		// return 0;
		return 0.0f;
	}
	// return max(0, cvar_hget(cvarh_vr_embed_fire_letgo));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_fire_letgo);
	return qbi::max_(0.0f, F(OFS_RETURN));
}

// vr_embedhold.qc:431
void VR_Embed_DropHand (int e, float xHand, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_DropHand, 2);
	float bit, t0;
	int t1 = I(83308); // (read before written on a path: the VM's slot)
	int p;
	// float bit = VR_Embed_Bit(xHand);
	bit = qc::VR_Embed_Bit(xHand);
	// if(!(e.vr_hold_hands & bit))
	if (!QI((float)((int)E(e)->vr_hold_hands & (int)bit)))
	{
		// return;
		return;
	}
	// entity p = e.vr_hold_player;
	p = E(e)->vr_hold_player.ofs ();
	// if(p != world && e.vr_stick_ent != world)
	t0 = p != G->world.ofs ();
	if (QI(t0))
	{
		t1 = QI(E(e)->vr_stick_ent != G->world);
	}
	if (t0 && QF(t1))
	{
		// ragdolltug(e.vr_stick_ent, p, xHand, 4); // (its spring, if this hand's: VR_Embed_Spring)
		qc::ragdolltug(QI(E(e)->vr_stick_ent.bits ()), p, xHand, 4.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
		// embedprophold(e.vr_stick_ent, p, xHand, '0 0 0', '0 0 0', '0 0 0', -1, 0); // (and a crate's hold: VR_Embed_PropSpring)
		QBUILTIN(qb::embedprophold, E(e)->vr_stick_ent.bits (), p, xHand, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), -1.0f, 0.0f);
	}
	// e.vr_hold_hands = e.vr_hold_hands - bit;
	Ent (e).set (&qfields::vr_hold_hands, E(e)->vr_hold_hands - bit);
	Ent (e).set (&qfields::vr_hold_offgrip, (float)((int)E(e)->vr_hold_offgrip & ~(int)bit));
	// if(e.vr_hold_handle == bit)
	if (E(e)->vr_hold_handle == bit)
	{
		// e.vr_hold_handle = e.vr_hold_hands; // (the other's, if it is on it; it holds on where it is)
		Ent (e).set (&qfields::vr_hold_handle, E(e)->vr_hold_hands);
	}
	// if(!e.vr_hold_hands)
	if (!QI(E(e)->vr_hold_hands))
	{
		// e.vr_hold_player = world;
		Ent (e).set (&qfields::vr_hold_player, G->world);
		// e.vr_stick_goal = 0;
		Ent (e).set (&qfields::vr_stick_goal, 0.0f);
		// e.vr_hold_tether = FALSE;
		Ent (e).set (&qfields::vr_hold_tether, 0.0f);
		// e.vr_stick_shake = 0;
		Ent (e).set (&qfields::vr_stick_shake, 0.0f);
	}
	// if(p != world)
	if (p != G->world.ofs ())
	{
		// VR_Hand_Unbusy(p, xHand, VR_HOLD_EMBED, xWhy);
		qc::VR_Hand_Unbusy(p, xHand, G->IID_WETSUIT_, xWhy);
	}
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("embedhold: hand %g off %s: %s\n", xHand, e.netname, xWhy));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58329, "embedhold: hand %g off %s: %s\n"), xHand, E(e)->netname.bits (), xWhy));
	}
	// };
}

// vr_embedhold.qc:467
void VR_Embed_DropHands (int e, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_DropHands, 4);
	// VR_Embed_DropHand(e, cVR_OffHand, xWhy);
	qc::VR_Embed_DropHand(e, G->cVR_OffHand, xWhy);
	// VR_Embed_DropHand(e, cVR_MainHand, xWhy);
	qc::VR_Embed_DropHand(e, G->TRUE_, xWhy);
	// };
}

// vr_embedhold.qc:475
void VR_Embed_Free (int e, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Free, 4);
	float t1 = F(83308); // (read before written on a path: the VM's slot)
	float hand, ternary, ternary_77504, t0;
	int p, host, was, b, ternary_77511;
	glm::vec3 dir;
	// entity p = e.vr_hold_player;
	p = E(e)->vr_hold_player.ofs ();
	// float hand = (e.vr_hold_handle ? e.vr_hold_handle : e.vr_hold_hands) == 2 ? cVR_MainHand : cVR_OffHand;
	if (E(e)->vr_hold_handle != 0.0f)
	{
		ternary = E(e)->vr_hold_handle;
	}
	else
	{
		ternary = E(e)->vr_hold_hands;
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
	host = E(e)->vr_stick_ent.ofs ();
	// vector dir = e.vr_stick_dir;
	dir = E(e)->vr_stick_dir;
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("embedhold: %s comes free: %s, hand %g, %.1f units in\n", e.netname, xWhy, hand, e.vr_stick_depth + e.vr_stick_slide));
		t1 = E(e)->vr_stick_slide;
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58330, "embedhold: %s comes free: %s, hand %g, %.1f units in\n"), E(e)->netname.bits (), xWhy, hand, E(e)->vr_stick_depth + t1));
	}
	// if(cvar_hget(cvarh_vr_debug_embed))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_embed) != 0.0f;
	if (QI(t0))
	{
		// embedsay(sprintf("CAME OUT: %s (%.1f units in)", xWhy, e.vr_stick_depth + e.vr_stick_slide));
		t1 = E(e)->vr_stick_slide;
		QBUILTIN(qb::embedsay, QBUILTINF(qb::sprintf, QSTR(58331, "CAME OUT: %s (%.1f units in)"), xWhy, E(e)->vr_stick_depth + t1));
	}
	// VR_Embed_DropHands(e, xWhy);
	qc::VR_Embed_DropHands(e, xWhy);
	// if(p.classname != "player" || p.health <= 0 || !VR_Hand_Free(p, hand, VR_HANDFREE_LOCKED))
	t0 = QCPP_SNE(E(p)->classname, QSTR(53483, "player"));
	if (!QI(t0))
	{
		t1 = E(p)->health <= 0.0f;
	}
	if ((t0 || t1) || !qc::VR_Hand_Free(p, hand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// VR_AxeStick_PulledOut(e);
		qc::VR_AxeStick_PulledOut(e);
		// VR_AxeStick_Free(e, '0 0 0');
		qc::VR_AxeStick_Free(e, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// e.vr_grab_by_handle = TRUE;
	Ent (e).set (&qfields::vr_grab_by_handle, G->TRUE_);
	// entity was = self;
	was = G->self.ofs ();
	// revgripKeep = TRUE; // (the grip it was held by: upright or reversed, vr_revgrip.qc)
	G->revgripKeep = G->TRUE_;
	// wpnthrow_handtouch_impl(hand, e, p, VRGetEntWeaponPtr(p, hand), VRGetEntWeaponFlagsPtr(p, hand)); // (it leaves self the player)
	I(OFS_RETURN) = qc::VRGetEntWeaponPtr(p, hand);
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr(p, hand);
	qc::wpnthrow_handtouch_impl(hand, e, p, QI(t0), QI(F(OFS_RETURN)));
	// revgripKeep = FALSE;
	G->revgripKeep = G->cVR_OffHand;
	// self = p;
	G->self = Ent (p);
	// entity b = VR_Blow(hand);
	b = qc::VR_Blow(hand);
	// VRSetMeleeHitSoundPlayed(hand, TRUE);
	qc::VRSetMeleeHitSoundPlayed(hand, G->TRUE_);
	// b.mh_hit_time = VR_PlayerTime();
	F(OFS_RETURN) = qc::VR_PlayerTime();
	Ent (b).set (&qfields::mh_hit_time, F(OFS_RETURN));
	// b.mh_hit_touch = b.mh_hit_time;
	t1 = QF(QCPP_ADDRESS(b, fld::mh_hit_touch, 251375));
	QCPP_STOREP(QI(t1), QI(E(b)->mh_hit_time));
	// b.mh_hit_ent = host;
	Ent (b).set (&qfields::mh_hit_ent, Ent (host));
	// b.mh_hit_dir = dir * -1;
	Ent (b).set (&qfields::mh_hit_dir, dir * -1.0f);
	// if(host != world && !VR_Melee_HitHas(b, host))
	if (host != G->world.ofs () && !qc::VR_Melee_HitHas(b, host))
	{
		// VR_Melee_HitAdd(b, host, FALSE);
		qc::VR_Melee_HitAdd(b, host, G->cVR_OffHand);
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
	if (was == e)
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
float VR_Embed_Grip (int e, int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Grip, 2);
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float t2 = F(83309); // (read before written on a path: the VM's slot)
	float ternary, t0;
	// if(!VR_AxeStick_IsStuck(e) || !cvar_hget(cvarh_vr_embed) || !(VR_AxeStick_InMonster(e) || VR_Embed_InProp(e)) || VR_AxeStick_Tugging(e) ||
	t0 = !qc::VR_AxeStick_IsStuck(e);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_embed);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = qc::VR_AxeStick_InMonster(e);
		t2 = t1 != 0.0f;
		if (!QI(t2))
		{
			F(OFS_RETURN) = qc::VR_Embed_InProp(e);
		}
		t1 = !(t1 || F(OFS_RETURN));
	}
	t0 = (t0 || t1) || qc::VR_AxeStick_Tugging(e);
	if (!QI(t0))
	{
		// (e.vr_hold_player != world && e.vr_hold_player != xPlayer))
		t1 = E(e)->vr_hold_player != G->world && E(e)->vr_hold_player.ofs () != xPlayer;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_RevGrip_Embed(e, xPlayer, xHand); // (its handle taken upright or reversed, by its blade's way: vr_revgrip.qc)
	qc::VR_RevGrip_Embed(e, xPlayer, xHand);
	// VR_Embed_TakeHand(e, xPlayer, xHand);
	qc::VR_Embed_TakeHand(e, xPlayer, xHand);
	// return VR_Hand_Kind(xPlayer, xHand) == VR_HOLD_EMBED;
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(xPlayer)->vr_hold_kind_main;
	}
	return ternary == G->IID_WETSUIT_;
}

// vr_embedhold.qc:538
float VR_Embed_HandOpen (int e, int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandOpen, 15);
	float grabbing, st, ternary, next;
	// float grabbing = VR_HandGrabUtil_IsHandGrabbing(p, xHand);
	grabbing = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
	// float st = xHand == cVR_MainHand ? e.vr_hold_stmain : e.vr_hold_stoff;
	if (xHand == G->TRUE_)
	{
		ternary = E(e)->vr_hold_stmain;
	}
	else
	{
		ternary = E(e)->vr_hold_stoff;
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
		Ent (e).set (&qfields::vr_hold_stmain, next);
		// return FALSE;
		return 0.0f;
	}
	// e.vr_hold_stoff = next;
	Ent (e).set (&qfields::vr_hold_stoff, next);
	// return FALSE;
	return 0.0f;
}

// vr_embedhold.qc:571
void VR_Embed_HandFrame (int e, int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HandFrame, 3);
	float ternary, t0;
	// if(!(e.vr_hold_hands & VR_Embed_Bit(xHand)))
	t0 = E(e)->vr_hold_hands;
	t0 = (float)((int)t0 & (int)qc::VR_Embed_Bit(xHand));
	if (!QI(t0))
	{
		// return;
		return;
	}
	// if(VR_Hand_Kind(p, xHand) != VR_HOLD_EMBED || !VRIsHandWeaponless(p, xHand))
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(p)->vr_hold_kind_main;
	}
	if (ternary != G->IID_WETSUIT_ || !(((E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// VR_Embed_DropHand(e, xHand, "the hand has something else");
		qc::VR_Embed_DropHand(e, xHand, QSTR(58332, "the hand has something else"));
		// };
		return;
	}
	// else if(!VR_FlatPlay(p) && VR_Embed_HandOpen(e, p, xHand)) // (flat play: H lets go, VR_Forcegrab_FlatDropHand)
	if (!qc::VR_FlatPlay(p) && qc::VR_Embed_HandOpen(e, p, xHand))
	{
		// VR_Embed_DropHand(e, xHand, "let go");
		qc::VR_Embed_DropHand(e, xHand, QSTR(53514, "let go"));
	}
	// };
}

// vr_embedhold.qc:588
void VR_Embed_Say (int xText)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Say, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_debug_embed))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_embed) != 0.0f;
	if (t0)
	{
		// embedsay(xText);
		QBUILTIN(qb::embedsay, xText);
	}
	// };
}

// vr_embedhold.qc:596
int VR_Embed_Why (int xWhy, float xValue, float xLimit, int xUnit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Why, 2);
	float t0;
	int ternary;
	// return cvar_hget(cvarh_vr_debug_embed) ? sprintf("%s: %.1f of %.1f %s", xWhy, xValue, xLimit, xUnit) : xWhy;
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_embed) != 0.0f;
	if (QI(t0))
	{
		t0 = QBUILTINF(qb::sprintf, QSTR(58333, "%s: %.1f of %.1f %s"), xWhy, xValue, xLimit, xUnit);
		ternary = QI(t0);
		return ternary;
	}
	ternary = xWhy;
	return ternary;
}

// vr_embedhold.qc:602
float VR_Embed_Stick (int e, float xIn, float xCorpse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Stick, 3);
	float s, ternary, ternary_77504, t0, t1;
	// float s = e.vr_stick_embed == AXESTICK_POINT ?
	if (E(e)->vr_stick_embed == G->TRUE_)
	{
		// cvar_hget(cvarh_vr_embed_hold_sword_stick) + (cvar_hget(cvarh_vr_embed_hold_sword_stick_deep) - cvar_hget(cvarh_vr_embed_hold_sword_stick)) * xIn :
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_stick);
		t1 = qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_stick_deep);
		t1 = t1 - qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_stick);
		ternary = t0 + (t1 * xIn);
		// cvar_hget(cvarh_vr_embed_hold_axe_stick);
	}
	else
	{
		ternary = qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_stick);
	}
	s = ternary;
	// return max(0, s) * (xCorpse ? max(0.01, cvar_hget(cvarh_vr_embed_hold_corpse)) : 1);
	t1 = qbi::max_(0.0f, s);
	if (xCorpse != 0.0f)
	{
		t0 = qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_embed_hold_corpse));
		ternary_77504 = t0;
	}
	else
	{
		ternary_77504 = 1.0f;
	}
	return t1 * ternary_77504;
}

// vr_embedhold.qc:611
float VR_Embed_Rate (int e, float xIn, float xCorpse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Rate, 3);
	float r, ternary, ternary_77504, t0, t1;
	// float r = e.vr_stick_embed == AXESTICK_POINT ?
	if (E(e)->vr_stick_embed == G->TRUE_)
	{
		// cvar_hget(cvarh_vr_embed_hold_sword_rate) + (cvar_hget(cvarh_vr_embed_hold_sword_rate_deep) - cvar_hget(cvarh_vr_embed_hold_sword_rate)) * xIn :
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_rate);
		t1 = qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_rate_deep);
		t1 = t1 - qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_rate);
		ternary = t0 + (t1 * xIn);
		// cvar_hget(cvarh_vr_embed_hold_axe_rate);
	}
	else
	{
		ternary = qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_rate);
	}
	r = ternary;
	// return max(1, r) / (xCorpse ? max(0.01, cvar_hget(cvarh_vr_embed_hold_corpse)) : 1);
	t1 = qbi::max_(1.0f, r);
	if (xCorpse != 0.0f)
	{
		t0 = qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_embed_hold_corpse));
		ternary_77504 = t0;
	}
	else
	{
		ternary_77504 = 1.0f;
	}
	return t1 / ternary_77504;
}

// vr_embedhold.qc:620
float VR_Embed_InShare (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_InShare, 3);
	float most, t0;
	// if(e.vr_stick_embed != AXESTICK_POINT)
	if (E(e)->vr_stick_embed != G->TRUE_)
	{
		// return 0;
		return 0.0f;
	}
	// float most = max(1, e.vr_stick_bladelen) * max(0, cvar_hget(cvarh_vr_embed_hold_sword_most)) * 0.01;
	t0 = qbi::max_(1.0f, E(e)->vr_stick_bladelen);
	t0 = t0 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_most));
	most = t0 * 0.00999999978f;
	// return max(0, min(1, (e.vr_stick_depth + e.vr_stick_slide) / max(1, most)));
	t0 = E(e)->vr_stick_depth + E(e)->vr_stick_slide;
	t0 = t0 / qbi::max_(1.0f, most);
	F(OFS_RETURN) = qbi::min_(1.0f, t0);
	return qbi::max_(0.0f, F(OFS_RETURN));
}

// vr_embedhold.qc:635
float VR_Embed_Skewer (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Skewer, 2);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	bool t0;
	// if(m == world || (m.flags & (FL_FLY | FL_SWIM)) || (VR_IsDummy(m) && cvar_hget(cvarh_vr_dummy_anchored)))
	t0 = m == G->world.ofs ();
	if (!t0)
	{
		t1 = (float)((int)E(m)->flags & (int)3.0f);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = qc::VR_IsDummy(m);
		if (t1 != 0.0f)
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dummy_anchored);
		}
		t1 = t1 && F(OFS_RETURN);
	}
	if (t0 || t1)
	{
		// return 0;
		return 0.0f;
	}
	// return max(0, min(1, monstergroupget(m, MGP_SKEWER)));
	QBUILTIN(qb::monstergroupget, m, G->FL_MONSTER_);
	F(OFS_RETURN) = qbi::min_(1.0f, F(OFS_RETURN));
	return qbi::max_(0.0f, F(OFS_RETURN));
}

// vr_embedhold.qc:645
float VR_Embed_Light (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Light, 2);
	float t1 = F(83330); // (read before written on a path: the VM's slot)
	float s, t0;
	// float s = VR_Embed_Skewer(m);
	s = qc::VR_Embed_Skewer(m);
	// return s > 0 && s >= cvar_hget(cvarh_vr_embed_light_hold);
	t0 = s > 0.0f;
	if (QI(t0))
	{
		t1 = s >= qbi::cvar_hget(G->cvarh_vr_embed_light_hold);
	}
	return t0 && t1;
}

// vr_embedhold.qc:653
float VR_Embed_DepthShare (int e, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_DepthShare, 3);
	float in, t0;
	// if(e.vr_stick_embed == AXESTICK_POINT)
	if (E(e)->vr_stick_embed == G->TRUE_)
	{
		// float in = max(e.vr_stick_goal, e.vr_stick_depth + e.vr_stick_slide);
		in = qbi::max_(E(e)->vr_stick_goal, E(e)->vr_stick_depth + E(e)->vr_stick_slide);
		// return max(0, min(1, in / (max(1, e.vr_stick_bladelen) * max(1, cvar_hget(cvarh_vr_embed_sword_depth_max)) * 0.01)));
		t0 = qbi::max_(1.0f, E(e)->vr_stick_bladelen);
		t0 = t0 * qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_embed_sword_depth_max));
		F(OFS_RETURN) = qbi::min_(1.0f, in / (t0 * 0.00999999978f));
		return qbi::max_(0.0f, F(OFS_RETURN));
	}
	// return max(0.5, min(1, xSpeed / max(0.1, 2 * cvar_hget(cvarh_vr_embed_swing_speed))));
	t0 = 2.0f * qbi::cvar_hget(G->cvarh_vr_embed_swing_speed);
	t0 = xSpeed / qbi::max_(0.100000001f, t0);
	F(OFS_RETURN) = qbi::min_(1.0f, t0);
	return qbi::max_(0.5f, F(OFS_RETURN));
}

// vr_embedhold.qc:666
void VR_Embed_Stagger (int e, int m, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Stagger, 4);
	float t1 = F(77533); // (read before written on a path: the VM's slot)
	float point, least, ternary, how, ternary_77509, skewer, alive, low, deep, hands, ternary_77515, hold, amount, ragdoll, did, sure, ternary_77524, ternary_77528, t0;
	int text, ternary_77526, ternary_77527;
	glm::vec3 flat, v0;
	// float point = e.vr_stick_embed == AXESTICK_POINT;
	point = E(e)->vr_stick_embed == G->TRUE_;
	// float least = point ? cvar_hget(cvarh_vr_embed_stagger_sword_speed) : cvar_hget(cvarh_vr_embed_stagger_axe_speed);
	if (point != 0.0f)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_stagger_sword_speed);
		ternary = t0;
	}
	else
	{
		ternary = qbi::cvar_hget(G->cvarh_vr_embed_stagger_axe_speed);
	}
	least = ternary;
	// float how = point ? cvar_hget(cvarh_vr_embed_stagger_sword) : cvar_hget(cvarh_vr_embed_stagger_axe);
	if (point != 0.0f)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_stagger_sword);
		ternary_77509 = t0;
	}
	else
	{
		ternary_77509 = qbi::cvar_hget(G->cvarh_vr_embed_stagger_axe);
	}
	how = ternary_77509;
	// float skewer = VR_Embed_Skewer(m);
	skewer = qc::VR_Embed_Skewer(m);
	// float alive = m.health > 0 && !m.vr_knockdown && !m.vr_corpse && !m.vr_corpse_dying && (m.flags & FL_MONSTER) && m.solid != SOLID_BSP;
	t0 = E(m)->health > 0.0f;
	if (QI(t0))
	{
		t1 = !E(m)->vr_knockdown;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(m)->vr_corpse;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(m)->vr_corpse_dying;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = (float)((int)E(m)->flags & (int)G->FL_MONSTER_);
	}
	alive = (t0 && t1) && E(m)->solid != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// if(!alive || skewer <= 0 || xSpeed < least || how <= 0)
	t0 = (!alive) || (skewer <= 0.0f);
	t0 = t0 || (xSpeed < least);
	if (t0 || (how <= 0.0f))
	{
		// VR_Embed_Say(sprintf("no stagger of %s: %.1f m/s of %.1f, skewer %.2f, alive %g", m.classname, xSpeed, least, skewer, alive));
		qc::VR_Embed_Say(QI(QBUILTINF(qb::sprintf, QSTR(58334, "no stagger of %s: %.1f m/s of %.1f, skewer %.2f, alive %g"), E(m)->classname.bits (), xSpeed, least, skewer, alive)));
		// return;
		return;
	}
	// float low = max(0, min(1, cvar_hget(cvarh_vr_embed_stagger_shallow)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stagger_shallow);
	low = qbi::max_(0.0f, qbi::min_(1.0f, F(OFS_RETURN)));
	// float deep = low + (1 - low) * VR_Embed_DepthShare(e, xSpeed);
	t0 = 1.0f - low;
	t0 = t0 * qc::VR_Embed_DepthShare(e, xSpeed);
	deep = low + t0;
	// float hands = e.vr_hold_hands == 3 ? max(1, cvar_hget(cvarh_vr_embed_stagger_twohand)) : 1;
	if (E(e)->vr_hold_hands == 3.0f)
	{
		t0 = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_embed_stagger_twohand));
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
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_stagger_amount)) * skewer;
	amount = (t0 * deep) * hands;
	// float ragdoll = m.vr_kd_chance_h && cvar_hget(cvarh_vr_knockdown) && canragdoll(m) && ragdollcanstagger(m);
	t0 = E(m)->vr_kd_chance_h;
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		QBUILTIN(qb::canragdoll, m);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		QBUILTIN(qb::ragdollcanstagger, m);
	}
	ragdoll = t0 && F(OFS_RETURN);
	// float did = FALSE;
	did = 0.0f;
	// vr_embed_last_hold = hold;
	G->vr_embed_last_hold = hold;
	// vr_embed_last_amount = amount;
	G->vr_embed_last_amount = amount;
	// if(ragdoll)
	if (ragdoll != 0.0f)
	{
		// vector flat = xDir;
		flat = xDir;
		// flat_z = 0;
		flat.z = 0.0f;
		// float sure = amount < cvar_hget(cvarh_vr_embed_stagger_topple);
		sure = amount < qbi::cvar_hget(G->cvarh_vr_embed_stagger_topple);
		// vr_kd_stagger_recover = hold;
		G->vr_kd_stagger_recover = hold;
		// vr_kd_stagger_sure = sure;
		G->vr_kd_stagger_sure = sure;
		// did = VR_Knockdown_Stagger(m, normalize(flat), max(0, cvar_hget(cvarh_vr_embed_stagger_push)) * min(2, amount), sure ? 1 : max(0, 1 - amount));
		QSETV(OFS_RETURN, qbi::normalize(flat));
		v0 = QV(OFS_RETURN);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stagger_push);
		t0 = qbi::max_(0.0f, F(OFS_RETURN));
		t0 = t0 * qbi::min_(2.0f, amount);
		if (sure != 0.0f)
		{
			ternary_77524 = 1.0f;
		}
		else
		{
			ternary_77524 = qbi::max_(0.0f, 1.0f - amount);
		}
		did = qc::VR_Knockdown_Stagger(m, v0, t0, ternary_77524);
		// vr_kd_stagger_recover = 0;
		G->vr_kd_stagger_recover = 0.0f;
		// vr_kd_stagger_sure = FALSE;
		G->vr_kd_stagger_sure = G->cVR_OffHand;
		// else
		// m.nextthink = max(m.nextthink, time + hold);
	}
	else
	{
		F(OFS_RETURN) = qbi::max_(E(m)->nextthink, G->time + hold);
		Ent (m).set (&qfields::nextthink, F(OFS_RETURN));
		// string text = strcat(sprintf("%s %s %s, %.1f m/s", e.netname, ragdoll ? (did ? "staggers" : "can't stagger") : "stops", m.classname, xSpeed),
	}
	if (ragdoll != 0.0f)
	{
		if (did != 0.0f)
		{
			ternary_77526 = QSTR(58336, "staggers");
		}
		else
		{
			ternary_77526 = QSTR(58337, "can't stagger");
		}
		ternary_77527 = ternary_77526;
	}
	else
	{
		ternary_77527 = QSTR(58338, "stops");
	}
	QBUILTIN(qb::sprintf, QSTR(58335, "%s %s %s, %.1f m/s"), E(e)->netname.bits (), ternary_77527, E(m)->classname.bits (), xSpeed);
	// sprintf(": %.2f s, amount %.2f (skewer %.2f, %g hands)", hold, amount, skewer, e.vr_hold_hands == 3 ? 2 : 1));
	t1 = F(OFS_RETURN);
	if (E(e)->vr_hold_hands == 3.0f)
	{
		ternary_77528 = 2.0f;
	}
	else
	{
		ternary_77528 = 1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(58339, ": %.2f s, amount %.2f (skewer %.2f, %g hands)"), hold, amount, skewer, ternary_77528);
	text = QBUILTINI(qb::strcat, t1, F(OFS_RETURN));
	// VR_Embed_Say(text);
	qc::VR_Embed_Say(text);
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("embedhold: %s\n", text));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58340, "embedhold: %s\n"), text));
	}
	// };
}

// vr_embedhold.qc:713
float VR_Embed_Spring (int e, int p, int h, float xIn, float xAxial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Spring, 2);
	float skewer, hand, ternary, ternary_77507, force, a, lift, kg, ternary_77512, now, ternary_77514, t0, t1;
	// float skewer = VR_Embed_Skewer(h);
	skewer = qc::VR_Embed_Skewer(h);
	// if(skewer <= 0)
	if (skewer <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float hand = (e.vr_hold_handle ? e.vr_hold_handle : e.vr_hold_hands) == 2 ? cVR_MainHand : cVR_OffHand;
	if (E(e)->vr_hold_handle != 0.0f)
	{
		ternary = E(e)->vr_hold_handle;
	}
	else
	{
		ternary = E(e)->vr_hold_hands;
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
	// float force = cvar_hget(cvarh_vr_embed_move_axe_force);
	force = qbi::cvar_hget(G->cvarh_vr_embed_move_axe_force);
	// if(e.vr_stick_embed == AXESTICK_POINT)
	if (E(e)->vr_stick_embed == G->TRUE_)
	{
		// float a = cvar_hget(cvarh_vr_embed_move_sword_force);
		a = qbi::cvar_hget(G->cvarh_vr_embed_move_sword_force);
		// force = a + (cvar_hget(cvarh_vr_embed_move_sword_force_deep) - a) * xIn;
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_move_sword_force_deep) - a;
		force = a + (t0 * xIn);
	}
	// float lift = cvar_hget(cvarh_vr_embed_move_axe_lift);
	lift = qbi::cvar_hget(G->cvarh_vr_embed_move_axe_lift);
	// if(e.vr_stick_embed == AXESTICK_POINT)
	if (E(e)->vr_stick_embed == G->TRUE_)
	{
		// lift = cvar_hget(cvarh_vr_embed_move_sword_lift) + (cvar_hget(cvarh_vr_embed_move_sword_lift_deep) - cvar_hget(cvarh_vr_embed_move_sword_lift)) * xIn;
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_move_sword_lift);
		t1 = qbi::cvar_hget(G->cvarh_vr_embed_move_sword_lift_deep);
		t1 = t1 - qbi::cvar_hget(G->cvarh_vr_embed_move_sword_lift);
		lift = t0 + (t1 * xIn);
	}
	// float kg = ragdolltug(h, p, hand, 15);
	kg = qc::ragdolltug(h, p, hand, 15.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
	// force = max(0, force) + max(0, lift) * kg * cvar_hget(cvarh_sv_gravity) / VRMetersToUnits();
	t0 = qbi::max_(0.0f, force);
	t1 = qbi::max_(0.0f, lift) * kg;
	t1 = t1 * qbi::cvar_hget(G->cvarh_sv_gravity);
	t1 = t1 / qc::VRMetersToUnits();
	force = t0 + t1;
	// force = force * skewer * (e.vr_hold_hands == 3 ? max(1, cvar_hget(cvarh_vr_embed_move_twohand)) : 1);
	t0 = force * skewer;
	if (E(e)->vr_hold_hands == 3.0f)
	{
		t1 = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_embed_move_twohand));
		ternary_77512 = t1;
	}
	else
	{
		ternary_77512 = 1.0f;
	}
	force = t0 * ternary_77512;
	// force = force * max(0, cvar_hget(cvarh_vr_embed_hold_strength)); // (Blade Hold Strength: the player's own, all of it)
	force = force * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_strength));
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 3)
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) >= 3.0f;
	if (QI(t0))
	{
		// dprint(sprintf("embedspring: %s pull %.0f N now, %.0f N at most (%.0f kg), axial %.1f + %.1f\n", e.netname, ragdolltug(h, p, hand, 1), force, kg, e.vr_hold_axia
		F(OFS_RETURN) = qc::ragdolltug(h, p, hand, 1.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58341, "embedspring: %s pull %.0f N now, %.0f N at most (%.0f kg), a..."), E(e)->netname.bits (), F(OFS_RETURN), force, kg, E(e)->vr_hold_axial, xAxial));
	}
	// float now = ragdolltug(h, p, hand, 1);
	now = qc::ragdolltug(h, p, hand, 1.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
	// e.vr_hold_strain = (now >= 0 && force > 0) ? now / force : 0;
	if ((now >= 0.0f) && (force > 0.0f))
	{
		ternary_77514 = now / force;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	Ent (e).set (&qfields::vr_hold_strain, ternary_77514);
	// if(now >= 0)
	if (now >= 0.0f)
	{
		// e.vr_hold_axial = e.vr_hold_axial + xAxial;
		Ent (e).set (&qfields::vr_hold_axial, E(e)->vr_hold_axial + xAxial);
		// if(e.vr_hold_byhandle)
		if (E(e)->vr_hold_byhandle != 0.0f)
		{
			// ragdolltug(h, p, hand, 14, e.vr_stick_dir * -(e.vr_hold_axial - (e.vr_stick_slide - e.vr_hold_slide0)));
			qc::ragdolltug(h, p, hand, 14.0f, E(e)->vr_stick_dir * (0.0f - (E(e)->vr_hold_axial - (E(e)->vr_stick_slide - E(e)->vr_hold_slide0))), F(OFS_PARM5), F(OFS_PARM6));
			// ragdolltug(h, p, hand, 17, e.origin);
			qc::ragdolltug(h, p, hand, 17.0f, E(e)->origin, F(OFS_PARM5), F(OFS_PARM6));
			// else
			// ragdolltug(h, p, hand, 14, e.vr_stick_dir * -e.vr_hold_axial);
		}
		else
		{
			qc::ragdolltug(h, p, hand, 14.0f, E(e)->vr_stick_dir * (0.0f - E(e)->vr_hold_axial), F(OFS_PARM5), F(OFS_PARM6));
			// return ragdolltug(h, p, hand, 13, '0 0 0', 0, force) > 0;
		}
		t0 = qc::ragdolltug(h, p, hand, 13.0f, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, force) > 0.0f;
		return t0;
	}
	// e.vr_hold_axial = 0;
	Ent (e).set (&qfields::vr_hold_axial, 0.0f);
	// e.vr_hold_byhandle = FALSE;
	Ent (e).set (&qfields::vr_hold_byhandle, 0.0f);
	// if(ragdolltug(h, p, hand, 12, e.vr_stick_at, 0, force) <= 0)
	t0 = qc::ragdolltug(h, p, hand, 12.0f, E(e)->vr_stick_at, 0.0f, force) <= 0.0f;
	if (QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_vr_embed_move_handle))
	t0 = qbi::cvar_hget(G->cvarh_vr_embed_move_handle) != 0.0f;
	if (QI(t0))
	{
		// ragdolltug(h, p, hand, 14, '0 0 0');
		qc::ragdolltug(h, p, hand, 14.0f, glm::vec3(0.0f, 0.0f, 0.0f), F(OFS_PARM5), F(OFS_PARM6));
		// e.vr_hold_byhandle = ragdolltug(h, p, hand, 17, e.origin) > 0;
		t0 = qc::ragdolltug(h, p, hand, 17.0f, E(e)->origin, F(OFS_PARM5), F(OFS_PARM6)) > 0.0f;
		Ent (e).set (&qfields::vr_hold_byhandle, t0);
	}
	// if(e.vr_hold_byhandle)
	if (E(e)->vr_hold_byhandle != 0.0f)
	{
		// e.vr_hold_slide0 = e.vr_stick_slide;
		Ent (e).set (&qfields::vr_hold_slide0, E(e)->vr_stick_slide);
		// e.vr_hold_err = 0;
		Ent (e).set (&qfields::vr_hold_err, 0.0f);
		// e.vr_hold_slack = 0;
		Ent (e).set (&qfields::vr_hold_slack, 0.0f);
		// e.vr_hold_off = '0 0 0';
		Ent (e).set (&qfields::vr_hold_off, glm::vec3(0.0f, 0.0f, 0.0f));
		// e.vr_hold_offslack = 0;
		Ent (e).set (&qfields::vr_hold_offslack, 0.0f);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_embedhold.qc:790
float VR_Embed_PropSpring (int e, int p, int h, float xAxial, float xDt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_PropSpring, 3);
	float hand, ternary, ternary_77506, byH, ternary_77511, forceH, pullH, ternary_77517, by, ternary_77528, force, pull, ternary_77531, t1;
	int t2;
	glm::vec3 at, shift, target, going, ternary_77524;
	// float hand = (e.vr_hold_handle ? e.vr_hold_handle : e.vr_hold_hands) == 2 ? cVR_MainHand : cVR_OffHand;
	if (E(e)->vr_hold_handle != 0.0f)
	{
		ternary = E(e)->vr_hold_handle;
	}
	else
	{
		ternary = E(e)->vr_hold_hands;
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
	at = (E(p)->handpos * float(hand != G->cVR_OffHand)) + (E(p)->offhandpos * float(hand == G->cVR_OffHand));
	// float byH = (e.vr_hold_hands == 3 ? max(1, cvar_hget(cvarh_vr_embed_move_twohand)) : 1) * max(0, cvar_hget(cvarh_vr_embed_hold_strength));
	if (E(e)->vr_hold_hands == 3.0f)
	{
		t1 = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_embed_move_twohand));
		ternary_77511 = t1;
	}
	else
	{
		ternary_77511 = 1.0f;
	}
	byH = ternary_77511 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_strength));
	// float forceH = max(0, cvar_hget(cvarh_vr_embed_prop_force)) * byH;
	forceH = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_prop_force)) * byH;
	// e.vr_hold_byhandle = FALSE;
	Ent (e).set (&qfields::vr_hold_byhandle, 0.0f);
	// if(cvar_hget(cvarh_vr_embed_move_handle))
	t1 = qbi::cvar_hget(G->cvarh_vr_embed_move_handle) != 0.0f;
	if (QI(t1))
	{
		// if(!e.vr_hold_propon)
		if (!QI(E(e)->vr_hold_propon))
		{
			// e.vr_hold_propon = TRUE;
			Ent (e).set (&qfields::vr_hold_propon, G->TRUE_);
			// e.vr_hold_axial = 0;
			Ent (e).set (&qfields::vr_hold_axial, 0.0f);
			// e.vr_hold_slide0 = e.vr_stick_slide;
			Ent (e).set (&qfields::vr_hold_slide0, E(e)->vr_stick_slide);
			// e.vr_hold_gap0 = (e.origin - at) * e.vr_stick_dir;
			Ent (e).set (&qfields::vr_hold_gap0, qdot(E(e)->origin - at, E(e)->vr_stick_dir));
			// e.vr_hold_off = '0 0 0';
			Ent (e).set (&qfields::vr_hold_off, glm::vec3(0.0f, 0.0f, 0.0f));
			// e.vr_hold_offslack = 0;
			Ent (e).set (&qfields::vr_hold_offslack, 0.0f);
		}
		// e.vr_hold_axial = e.vr_hold_axial + xAxial;
		Ent (e).set (&qfields::vr_hold_axial, E(e)->vr_hold_axial + xAxial);
		// vector shift = e.vr_stick_dir * (e.vr_hold_gap0 - (e.vr_hold_axial - (e.vr_stick_slide - e.vr_hold_slide0)));
		shift = E(e)->vr_stick_dir * (E(e)->vr_hold_gap0 - (E(e)->vr_hold_axial - (E(e)->vr_stick_slide - E(e)->vr_hold_slide0)));
		// e.vr_hold_proptgt = at + shift;
		Ent (e).set (&qfields::vr_hold_proptgt, at + shift);
		// float pullH = embedprophold(h, p, hand, e.origin, e.vr_stick_at, shift, forceH, max(0, cvar_hget(cvarh_vr_embed_prop_lift)) * byH);
		t1 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_prop_lift)) * byH;
		pullH = QBUILTINF(qb::embedprophold, h, p, hand, E(e)->origin, E(e)->vr_stick_at, shift, forceH, t1);
		// e.vr_hold_proppull = max(0, pullH);
		F(OFS_RETURN) = qbi::max_(0.0f, pullH);
		Ent (e).set (&qfields::vr_hold_proppull, F(OFS_RETURN));
		// e.vr_hold_strain = (pullH >= 0 && forceH > 0) ? pullH / forceH : 0;
		if ((pullH >= 0.0f) && (forceH > 0.0f))
		{
			ternary_77517 = pullH / forceH;
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		Ent (e).set (&qfields::vr_hold_strain, ternary_77517);
		// e.vr_hold_byhandle = pullH >= 0;
		Ent (e).set (&qfields::vr_hold_byhandle, pullH >= 0.0f);
		// if(cvar_hget(cvarh_vr_debug_axestick) >= 3)
		t1 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) >= 3.0f;
		if (QI(t1))
		{
			// dprint(sprintf("embedprop: %s holds %s by its handle, %.0f N of %.0f, the handle %.1f units off its place\n", e.netname, h.classname, pullH, forceH, vlen(e.vr_h
			F(OFS_RETURN) = qbi::vlen(E(e)->vr_hold_proptgt - E(e)->origin);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58342, "embedprop: %s holds %s by its handle, %.0f N of %.0f, the ha..."), E(e)->netname.bits (), E(h)->classname.bits (), pullH, forceH, F(OFS_RETURN)));
		}
		// return pullH >= 0;
		return pullH >= 0.0f;
	}
	// if(!e.vr_hold_propon)
	if (!QI(E(e)->vr_hold_propon))
	{
		// e.vr_hold_propon = TRUE;
		Ent (e).set (&qfields::vr_hold_propon, G->TRUE_);
		// e.vr_hold_propoff = e.vr_stick_at - at;
		Ent (e).set (&qfields::vr_hold_propoff, E(e)->vr_stick_at - at);
		// e.vr_hold_axial = 0;
		Ent (e).set (&qfields::vr_hold_axial, 0.0f);
		// e.vr_hold_proptgt = e.vr_stick_at;
		Ent (e).set (&qfields::vr_hold_proptgt, E(e)->vr_stick_at);
	}
	// e.vr_hold_axial = e.vr_hold_axial + xAxial;
	Ent (e).set (&qfields::vr_hold_axial, E(e)->vr_hold_axial + xAxial);
	// vector target = at + e.vr_hold_propoff - e.vr_stick_dir * e.vr_hold_axial;
	target = (at + E(e)->vr_hold_propoff) - (E(e)->vr_stick_dir * E(e)->vr_hold_axial);
	// vector going = xDt > 0.0005 ? (target - e.vr_hold_proptgt) * (1 / xDt) : '0 0 0';
	if (xDt > 0.000500000024f)
	{
		ternary_77524 = (target - E(e)->vr_hold_proptgt) * (1.0f / xDt);
	}
	else
	{
		ternary_77524 = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	going = ternary_77524;
	// if(vlen(going) > VR_EMBED_JUMP * VRMetersToUnits())
	t1 = qbi::vlen(going);
	F(OFS_RETURN) = qc::VRMetersToUnits();
	if (t1 > (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * F(OFS_RETURN)))
	{
		// going = '0 0 0'; // (a jump of the hand: no throw)
		going = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	// e.vr_hold_proptgt = target;
	Ent (e).set (&qfields::vr_hold_proptgt, target);
	// float by = (e.vr_hold_hands == 3 ? max(1, cvar_hget(cvarh_vr_embed_move_twohand)) : 1) * max(0, cvar_hget(cvarh_vr_embed_hold_strength));
	if (E(e)->vr_hold_hands == 3.0f)
	{
		t1 = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_embed_move_twohand));
		ternary_77528 = t1;
	}
	else
	{
		ternary_77528 = 1.0f;
	}
	by = ternary_77528 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_strength));
	// float force = max(0, cvar_hget(cvarh_vr_embed_prop_force)) * by;
	force = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_prop_force)) * by;
	// float pull = embedproppull(h, e.vr_stick_at, target, going, force, cvar_hget(cvarh_vr_embed_prop_hertz), max(0, cvar_hget(cvarh_vr_embed_prop_lift)) * by);
	t1 = qbi::cvar_hget(G->cvarh_vr_embed_prop_hertz);
	t2 = QI(qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_prop_lift)) * by);
	pull = QBUILTINF(qb::embedproppull, h, E(e)->vr_stick_at, target, going, force, t1, t2);
	// e.vr_hold_proppull = max(0, pull);
	F(OFS_RETURN) = qbi::max_(0.0f, pull);
	Ent (e).set (&qfields::vr_hold_proppull, F(OFS_RETURN));
	// e.vr_hold_strain = (pull >= 0 && force > 0) ? pull / force : 0;
	if ((pull >= 0.0f) && (force > 0.0f))
	{
		ternary_77531 = pull / force;
	}
	else
	{
		ternary_77531 = 0.0f;
	}
	Ent (e).set (&qfields::vr_hold_strain, ternary_77531);
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 3)
	t1 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) >= 3.0f;
	if (QI(t1))
	{
		// dprint(sprintf("embedprop: %s pulls %s %.0f N of %.0f, the wound %.1f units off its place\n", e.netname, h.classname, pull, force, vlen(target - e.vr_stick_at))
		F(OFS_RETURN) = qbi::vlen(target - E(e)->vr_stick_at);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58344, "embedprop: %s pulls %s %.0f N of %.0f, the wound %.1f units ..."), E(e)->netname.bits (), E(h)->classname.bits (), pull, force, F(OFS_RETURN)));
	}
	// return pull >= 0;
	return pull >= 0.0f;
}

// vr_embedhold.qc:853
void VR_Embed_Drag (int e, int h, glm::vec3 xHand, float xFar, glm::vec3 xWalk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Drag, 5);
	float pull, yaw, t0, t1;
	int was;
	glm::vec3 way;
	// if(h.health <= 0 || h.vr_knockdown || !(h.flags & FL_MONSTER) || !(h.flags & FL_ONGROUND) ||
	t1 = E(h)->vr_knockdown;
	t0 = (E(h)->health <= 0.0f) || t1;
	if (!QI(t0))
	{
		t1 = !(float)((int)E(h)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !(float)((int)E(h)->flags & (int)G->FL_ONGROUND_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// xFar <= max(0, cvar_hget(cvarh_vr_embed_drag_slack)) * 0.01 * VRMetersToUnits() || !VR_Embed_Light(h))
		t1 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_drag_slack)) * 0.00999999978f;
		t1 = t1 * qc::VRMetersToUnits();
		t1 = xFar <= t1;
	}
	if ((t0 || t1) || !qc::VR_Embed_Light(h))
	{
		// return;
		return;
	}
	// vector way = xHand - e.vr_stick_at;
	way = xHand - E(e)->vr_stick_at;
	// way_z = 0;
	way.z = 0.0f;
	// way = normalize(way);
	way = qbi::normalize(way);
	// xWalk_z = 0;
	xWalk.z = 0.0f;
	// float pull = xWalk * way;
	pull = qdot(xWalk, way);
	// if(pull <= 0)
	if (pull <= 0.0f)
	{
		// return;
		return;
	}
	// entity was = self;
	was = G->self.ofs ();
	// self = h;
	G->self = Ent (h);
	// float yaw = vectoyaw(way);
	yaw = QBUILTINF(qb::vectoyaw, way);
	// if(!walkmove(yaw, pull))
	t0 = QBUILTINF(qb::walkmove, yaw, pull);
	if (!QI(t0))
	{
		// walkmove(yaw, pull * 0.5);
		QBUILTIN(qb::walkmove, yaw, pull * 0.5f);
	}
	// self = was;
	G->self = Ent (was);
	// };
}

// vr_embedhold.qc:881
float VR_Embed_TetherShare (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_TetherShare, 4);
	float t2 = F(83333); // (read before written on a path: the VM's slot)
	int t1 = I(83331); // (read before written on a path: the VM's slot)
	int o, n;
	bool t0;
	// entity o = p.vr_embed_off;
	o = E(p)->vr_embed_off.ofs ();
	// entity n = p.vr_embed_main;
	n = E(p)->vr_embed_main.ofs ();
	// if((o != world && (o.vr_stick_ent.health > 0 || o.vr_hold_tether)) || (n != world && (n.vr_stick_ent.health > 0 || n.vr_hold_tether)))
	t0 = o != G->world.ofs ();
	if (t0)
	{
		t2 = E(o)->vr_hold_tether;
		t1 = QI((E(E(o)->vr_stick_ent)->health > 0.0f) || t2);
	}
	t0 = t0 && QF(t1);
	if (!t0)
	{
		t1 = QI(n != G->world.ofs ());
		if (t1)
		{
			t2 = (E(E(n)->vr_stick_ent)->health > 0.0f) || E(n)->vr_hold_tether;
		}
		t1 = QI(QF(t1) && t2);
	}
	if (t0 || QF(t1))
	{
		// return max(0.05, min(1, cvar_hget(cvarh_vr_embed_tether_speed)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_tether_speed);
		F(OFS_RETURN) = qbi::min_(1.0f, F(OFS_RETURN));
		return qbi::max_(0.0500000007f, F(OFS_RETURN));
	}
	// return 1;
	return 1.0f;
}

// vr_embedhold.qc:897
void VR_Embed_SlideFlesh (int e, float xMoved, float xCm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_SlideFlesh, 2);
	float every, ternary, blood, t0;
	int snd, ternary_77505;
	// float every = cvar_hget(cvarh_vr_embed_slide_sound_cm) * xCm;
	every = qbi::cvar_hget(G->cvarh_vr_embed_slide_sound_cm) * xCm;
	// if(every <= 0 || xMoved == 0)
	if ((every <= 0.0f) || (xMoved == 0.0f))
	{
		// return;
		return;
	}
	// e.vr_hold_sndgo = (e.vr_hold_sndgo * xMoved < 0 ? 0 : e.vr_hold_sndgo) + xMoved; // (a new way: its own distance)
	if ((E(e)->vr_hold_sndgo * xMoved) < 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = E(e)->vr_hold_sndgo;
	}
	Ent (e).set (&qfields::vr_hold_sndgo, ternary + xMoved);
	// if(fabs(e.vr_hold_sndgo) >= every)
	t0 = qbi::fabs(E(e)->vr_hold_sndgo) >= every;
	if (QI(t0))
	{
		// string snd = xMoved > 0 ? "vr/blade_flesh_in.wav" : "vr/blade_flesh_out.wav";
		if (xMoved > 0.0f)
		{
			ternary_77505 = QSTR(55829, "vr/blade_flesh_in.wav");
		}
		else
		{
			ternary_77505 = QSTR(58314, "vr/blade_flesh_out.wav");
		}
		snd = ternary_77505;
		// if(VR_Embed_InProp(e))
		t0 = qc::VR_Embed_InProp(e) != 0.0f;
		if (QI(t0))
		{
			// snd = "vr/phys/wood_m1.wav";
			snd = QSTR(55105, "vr/phys/wood_m1.wav");
		}
		// VR_SoundVaried(e, CHAN_AUTO, snd, max(0, min(1, cvar_hget(cvarh_vr_embed_slide_sound_vol))), ATTN_NORM);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_slide_sound_vol);
		F(OFS_RETURN) = qbi::min_(1.0f, F(OFS_RETURN));
		F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
		qc::VR_SoundVaried(e, G->cVR_OffHand, snd, F(OFS_RETURN), G->TRUE_);
		// e.vr_hold_sndgo = 0;
		Ent (e).set (&qfields::vr_hold_sndgo, 0.0f);
		// vr_embed_slidesounds = vr_embed_slidesounds + 1;
		G->vr_embed_slidesounds = G->vr_embed_slidesounds + 1.0f;
		// float blood = cvar_hget(cvarh_vr_embed_slide_blood);
		blood = qbi::cvar_hget(G->cvarh_vr_embed_slide_blood);
		// if(blood > 0 && VR_AxeStick_InMonster(e))
		if (blood > 0.0f && qc::VR_AxeStick_InMonster(e))
		{
			// SpawnBlood(e.vr_stick_at, e.vr_stick_dir * -120, blood);
			qc::SpawnBlood(E(e)->vr_stick_at, E(e)->vr_stick_dir * -120.0f, blood);
			// vr_embed_slidebloods = vr_embed_slidebloods + 1;
			G->vr_embed_slidebloods = G->vr_embed_slidebloods + 1.0f;
		}
		// };
	}
}

// vr_embedhold.qc:929
void VR_Embed_Brake (int e, int p, int h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Brake, 2);
	float t2 = F(83331); // (read before written on a path: the VM's slot)
	float rate, along, most, now, t0;
	glm::vec3 way, v0;
	// float rate = cvar_hget(cvarh_vr_embed_brake);
	rate = qbi::cvar_hget(G->cvarh_vr_embed_brake);
	// vector way = e.vr_stick_dir;
	way = E(e)->vr_stick_dir;
	// way_z = 0;
	way.z = 0.0f;
	// if(rate <= 0 || !(h.flags & FL_MONSTER) || vlen(way) < 0.1)
	t0 = rate <= 0.0f;
	if (!QI(t0))
	{
		t2 = !(float)((int)E(h)->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 || t2) || qbi::vlen(way) < 0.100000001f)
	{
		// return;
		return;
	}
	// way = normalize(way);
	way = qbi::normalize(way);
	// float along = p.velocity * way;
	along = qdot(E(p)->velocity, way);
	// float most = max(0, cvar_hget(cvarh_vr_embed_brake_speed)) * VRMetersToUnits();
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_brake_speed));
	most = t0 * qc::VRMetersToUnits();
	// if(along <= most)
	if (along <= most)
	{
		// return;
		return;
	}
	// float now = most + (along - most) * max(0, 1 - rate * frametime);
	t0 = along - most;
	t0 = t0 * qbi::max_(0.0f, 1.0f - (rate * G->frametime));
	now = most + t0;
	// p.velocity = p.velocity - way * (along - now);
	v0 = E(p)->velocity - (way * (along - now));
	Ent (p).set (&qfields::velocity, v0);
	// vr_embed_braked = (along - now) / VRMetersToUnits();
	t0 = along - now;
	G->vr_embed_braked = t0 / qc::VRMetersToUnits();
	// };
}

// vr_embedhold.qc:965
float VR_Embed_FlatGoingAway (int e, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatGoingAway, 11);
	float t1 = F(83331); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 stepAway, toBlade;
	// vector stepAway = p.origin + p.view_ofs - vr_embed_fgroot;
	stepAway = (E(p)->origin + E(p)->view_ofs) - G->vr_embed_fgroot;
	// vector toBlade = e.origin - (p.origin + p.view_ofs);
	toBlade = E(e)->origin - (E(p)->origin + E(p)->view_ofs);
	// return vr_embed_fgarmed && vlen(toBlade) > 0.01 && (stepAway * normalize(toBlade)) < -VR_FLATARM_STEP;
	t0 = G->vr_embed_fgarmed != 0.0f;
	if (QI(t0))
	{
		t0 = qbi::vlen(toBlade) > 0.00999999978f;
	}
	t0 = G->vr_embed_fgarmed && t0;
	if (QI(t0))
	{
		t1 = qdot(stepAway, qbi::normalize(toBlade));
		t1 = t1 < -0.5f;
	}
	return t0 && t1;
}

// vr_embedhold.qc:974
float VR_Embed_HostYields (int e, int h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HostYields, 2);
	float ternary, t0;
	// if(VR_Embed_InProp(e))
	t0 = qc::VR_Embed_InProp(e) != 0.0f;
	if (QI(t0))
	{
		// return e.vr_hold_strain < 0.95;
		return E(e)->vr_hold_strain < 0.949999988f;
	}
	// return h.health > 0 ? VR_Embed_Light(h) : (VR_Embed_Skewer(h) > 0);
	if (E(h)->health > 0.0f)
	{
		t0 = qc::VR_Embed_Light(h);
		ternary = t0;
		return ternary;
	}
	ternary = qc::VR_Embed_Skewer(h) > 0.0f;
	return ternary;
}

// vr_embedhold.qc:984
void VR_Embed_FlatArmGaps (int e, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatArmGaps, 15);
	float ternary, ternary_77502, hand, ternary_77504, t0;
	glm::vec3 v0;
	// vr_embed_fgarmed = e.vr_hold_flatarmed;
	G->vr_embed_fgarmed = E(e)->vr_hold_flatarmed;
	// vr_embed_fgroot = e.vr_hold_flatroot;
	G->vr_embed_fgroot = E(e)->vr_hold_flatroot;
	// vr_embed_fgwent = e.origin - e.vr_hold_flathandle - e.vr_stick_dir * (e.vr_stick_slide - e.vr_hold_flatslid);
	v0 = E(e)->origin - E(e)->vr_hold_flathandle;
	G->vr_embed_fgwent = v0 - (E(e)->vr_stick_dir * (E(e)->vr_stick_slide - E(e)->vr_hold_flatslid));
	// vr_embed_fgoff = (e.vr_hold_hands & 1) ? VR_Embed_FlatGap(e, p, cVR_OffHand, 0, vr_embed_fgwent) : 0;
	if ((float)((int)E(e)->vr_hold_hands & (int)1.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap(e, p, G->cVR_OffHand, 0.0f, G->vr_embed_fgwent);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_embed_fgoff = ternary;
	// vr_embed_fgmain = (e.vr_hold_hands & 2) ? VR_Embed_FlatGap(e, p, cVR_MainHand, 0, vr_embed_fgwent) : 0;
	if ((float)((int)E(e)->vr_hold_hands & (int)2.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap(e, p, G->TRUE_, 0.0f, G->vr_embed_fgwent);
		ternary_77502 = t0;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	G->vr_embed_fgmain = ternary_77502;
	// float hand = e.vr_hold_handle == 1 ? cVR_OffHand : cVR_MainHand;
	if (E(e)->vr_hold_handle == 1.0f)
	{
		ternary_77504 = G->cVR_OffHand;
	}
	else
	{
		ternary_77504 = G->TRUE_;
	}
	hand = ternary_77504;
	// vr_embed_fgper = VR_Embed_FlatGap(e, p, hand, 1, vr_embed_fgwent) - VR_Embed_FlatGap(e, p, hand, 0, vr_embed_fgwent);
	F(OFS_RETURN) = qc::VR_Embed_FlatGap(e, p, hand, 1.0f, G->vr_embed_fgwent);
	t0 = F(OFS_RETURN);
	G->vr_embed_fgper = t0 - qc::VR_Embed_FlatGap(e, p, hand, 0.0f, G->vr_embed_fgwent);
	// e.vr_hold_flathandle = e.origin;
	Ent (e).set (&qfields::vr_hold_flathandle, E(e)->origin);
	// e.vr_hold_flatroot = p.origin + p.view_ofs;
	Ent (e).set (&qfields::vr_hold_flatroot, E(p)->origin + E(p)->view_ofs);
	// e.vr_hold_flatslid = e.vr_stick_slide;
	Ent (e).set (&qfields::vr_hold_flatslid, E(e)->vr_stick_slide);
	// e.vr_hold_flatarmed = TRUE;
	Ent (e).set (&qfields::vr_hold_flatarmed, G->TRUE_);
	// };
}

// vr_embedhold.qc:1002
float VR_Embed_CanTwoHand (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_CanTwoHand, 3);
	float t1 = F(83331); // (read before written on a path: the VM's slot)
	float t0;
	// if(e.weapon == WID_SWORD && VR_ADMelee_Kind(e.weaponflags) == VR_SWORDKIND_DAGGER && cvar_hget(cvarh_vr_flat_1h_dagger) != 0)
	t0 = E(e)->weapon == 13.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_ADMelee_Kind(E(e)->weaponflags);
		t1 = F(OFS_RETURN) == G->IID_EMPATHY_SHIELDS_;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_flat_1h_dagger) != 0.0f;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if((e.weapon == WID_AXE || e.weapon == WID_SUPERAXE) && cvar_hget(cvarh_vr_flat_1h_axe) != 0)
	t0 = E(e)->weapon == 2.0f;
	if (!QI(t0))
	{
		t1 = E(e)->weapon == 18.0f;
	}
	if ((t0 || t1) && qbi::cvar_hget(G->cvarh_vr_flat_1h_axe) != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// return weaponvalue(e.model, "2h_mode") != 2;
	t0 = QBUILTINF(qb::weaponvalue, E(e)->model.bits (), QSTR(58345, "2h_mode")) != 2.0f;
	return t0;
}

// vr_embedhold.qc:1019
float VR_Embed_FlatOtherCanJoin (int e, int p, float xOther)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatOtherCanJoin, 2);
	float t1 = F(77531); // (read before written on a path: the VM's slot)
	float t6 = F(83336); // (read before written on a path: the VM's slot)
	float flatOther, dropped, ternary, side, ternary_77506, ab2, t, ternary_77521, dist, reach, ok, ternary_77528, t0;
	int ternary_77529;
	glm::vec3 shoulder, a, b, ab, grip, v0;
	// float flatOther = max(0, cvar_hget(cvarh_vr_flat_embed_other_hand));
	flatOther = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_embed_other_hand));
	// if(!VR_FlatPlay(p) || cvar_hget(cvarh_vr_flat_embed_arm) == 0 || flatOther <= 0 || !VR_Embed_CanTwoHand(e))
	t0 = !qc::VR_FlatPlay(p) || qbi::cvar_hget(G->cvarh_vr_flat_embed_arm) == 0.0f;
	t1 = flatOther <= 0.0f;
	if ((t0 || t1) || !qc::VR_Embed_CanTwoHand(e))
	{
		// return FALSE;
		return 0.0f;
	}
	// if((e.vr_hold_hands & VR_Embed_Bit(xOther)) ||
	t0 = E(e)->vr_hold_hands;
	t0 = (float)((int)t0 & (int)qc::VR_Embed_Bit(xOther));
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		// !VR_Hand_Free(p, xOther, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED) || !VRIsHandWeaponless(p, xOther))
		t1 = !qc::VR_Hand_Free(p, xOther, 12.0f);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t6 = !(((E(p)->weapon * (xOther != G->cVR_OffHand)) + (E(p)->weapon2 * (xOther == G->cVR_OffHand))) == 0.0f);
	}
	if (t0 || t6)
	{
		// return FALSE;
		return 0.0f;
	}
	// float dropped = (xOther == cVR_OffHand) ? e.vr_hold_flatdrop_off : e.vr_hold_flatdrop_main;
	if (xOther == G->cVR_OffHand)
	{
		ternary = E(e)->vr_hold_flatdrop_off;
	}
	else
	{
		ternary = E(e)->vr_hold_flatdrop_main;
	}
	dropped = ternary;
	// if(dropped > 0 && time < dropped + 0.4)
	t0 = dropped > 0.0f;
	if (QI(t0))
	{
		t6 = G->time < (dropped + 0.400000006f);
	}
	if (t0 && t6)
	{
		// return FALSE;
		return 0.0f;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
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
	v0 = (E(p)->origin + E(p)->view_ofs) - glm::vec3(0.0f, 0.0f, 5.0f);
	shoulder = v0 + (G->v_right * (side * 6.0f));
	// vector a = e.origin;
	a = E(e)->origin;
	// vector b = e.vr_stick_at;
	b = E(e)->vr_stick_at;
	// vector ab = b - a;
	ab = b - a;
	// float ab2 = ab * ab;
	ab2 = qdot(ab, ab);
	// float t = ab2 > 0.01 ? max(0, min(1, ((shoulder - a) * ab) / ab2)) : 0;
	if (ab2 > 0.00999999978f)
	{
		t0 = qbi::max_(0.0f, qbi::min_(1.0f, qdot(shoulder - a, ab) / ab2));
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
	t0 = qbi::vlen(grip - shoulder);
	dist = qbi::min_(t0, qbi::vlen(a - shoulder));
	// float reach = (VR_EMBED_FLATARM_REACH + 0.01 * flatOther) * VRMetersToUnits();
	t0 = G->VR_MELEE_POMMEL_SWORD_ + (0.00999999978f * flatOther);
	reach = t0 * qc::VRMetersToUnits();
	// if(dropped > 0)
	if (dropped > 0.0f)
	{
		// reach = reach * 0.85;
		reach = reach * 0.850000024f;
	}
	// float ok = (dist <= reach);
	ok = dist <= reach;
	// if(cvar_hget(cvarh_vr_debug_axestick) >= (ok ? 1 : 4))
	t6 = qbi::cvar_hget(G->cvarh_vr_debug_axestick);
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
			ternary_77529 = QSTR(58350, "takes it too");
		}
		else
		{
			ternary_77529 = QSTR(58351, "out of reach");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58349, "embedhold: flat other hand %g on %s: %.1f u from shoulder (l..."), xOther, E(e)->netname.bits (), dist, reach, ternary_77529));
	}
	// return ok;
	return ok;
}

// vr_embedhold.qc:1064
float VR_Embed_FlatArm (int e, int p, int h, glm::vec3 xHostWas)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_FlatArm, 2);
	float t1 = F(83336); // (read before written on a path: the VM's slot)
	float ternary_77514, ternary_77515, letgo, slip, limit, gapOff, gapMain, handleGap, ternary_77522, per, away, point, yields, u, t0;
	int why, ternary_77532;
	glm::vec3 hostGo, ternary, went, back;
	// if(!cvar_hget(cvarh_vr_flat_embed_arm))
	t0 = qbi::cvar_hget(G->cvarh_vr_flat_embed_arm);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector hostGo = (h.health > 0 && !h.vr_knockdown && !VR_Embed_InProp(e)) ? h.origin - xHostWas : '0 0 0';
	t0 = E(h)->health > 0.0f;
	if (QI(t0))
	{
		t1 = !E(h)->vr_knockdown;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !qc::VR_Embed_InProp(e);
	}
	if (t0 && t1)
	{
		ternary = E(h)->origin - xHostWas;
	}
	else
	{
		ternary = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	hostGo = ternary;
	// vector went = hostGo; // (not the pose's way extrapolated: a body staggering under the stab read as going off. The engine keeps the drawn hand on its arm meanwh
	went = hostGo;
	// vr_embed_fgoff = (e.vr_hold_hands & 1) ? VR_Embed_FlatGap(e, p, cVR_OffHand, 0, went) : 0;
	if ((float)((int)E(e)->vr_hold_hands & (int)1.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap(e, p, G->cVR_OffHand, 0.0f, went);
		ternary_77514 = t0;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	G->vr_embed_fgoff = ternary_77514;
	// vr_embed_fgmain = (e.vr_hold_hands & 2) ? VR_Embed_FlatGap(e, p, cVR_MainHand, 0, went) : 0;
	if ((float)((int)E(e)->vr_hold_hands & (int)2.0f) != 0.0f)
	{
		t0 = qc::VR_Embed_FlatGap(e, p, G->TRUE_, 0.0f, went);
		ternary_77515 = t0;
	}
	else
	{
		ternary_77515 = 0.0f;
	}
	G->vr_embed_fgmain = ternary_77515;
	// float letgo = max(0, cvar_hget(cvarh_vr_embed_arm_letgo));
	letgo = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_arm_letgo));
	// float slip = max(0, cvar_hget(cvarh_vr_flat_embed_arm_slip));
	slip = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_embed_arm_slip));
	// float limit = letgo + slip;
	limit = letgo + slip;
	// float gapOff = vr_embed_fgoff;
	gapOff = G->vr_embed_fgoff;
	// float gapMain = vr_embed_fgmain;
	gapMain = G->vr_embed_fgmain;
	// float handleGap = e.vr_hold_handle == 2 ? gapMain : gapOff;
	if (E(e)->vr_hold_handle == 2.0f)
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
	away = qc::VR_Embed_FlatGoingAway(e, p);
	// if(away && handleGap > limit)
	if (away && (handleGap > limit))
	{
		// float point = (e.vr_stick_embed == AXESTICK_POINT);
		point = E(e)->vr_stick_embed == G->TRUE_;
		// float yields = VR_Embed_HostYields(e, h);
		yields = qc::VR_Embed_HostYields(e, h);
		// if(point && yields)
		if (point && yields)
		{
			// if(per > 1)
			if (per > 1.0f)
			{
				// float u = (handleGap - limit) / per;
				u = (handleGap - limit) / per;
				// if(u >= e.vr_stick_depth + e.vr_stick_slide)
				if (u >= (E(e)->vr_stick_depth + E(e)->vr_stick_slide))
				{
					// VR_Embed_Free(e, VR_Embed_Why("pulled out by the arm", u, e.vr_stick_depth + e.vr_stick_slide, "units"));
					I(OFS_RETURN) = qc::VR_Embed_Why(QSTR(58352, "pulled out by the arm"), u, E(e)->vr_stick_depth + E(e)->vr_stick_slide, QSTR(58353, "units"));
					qc::VR_Embed_Free(e, QI(F(OFS_RETURN)));
					// return TRUE;
					return G->TRUE_;
				}
				// vector back = e.vr_stick_dir * -u;
				back = E(e)->vr_stick_dir * (0.0f - u);
				// e.vr_stick_slide = e.vr_stick_slide - u;
				Ent (e).set (&qfields::vr_stick_slide, E(e)->vr_stick_slide - u);
				// e.vr_hold_flatrel_main = e.vr_hold_flatrel_main + back;
				Ent (e).set (&qfields::vr_hold_flatrel_main, E(e)->vr_hold_flatrel_main + back);
				// e.vr_hold_flatrel_off = e.vr_hold_flatrel_off + back;
				Ent (e).set (&qfields::vr_hold_flatrel_off, E(e)->vr_hold_flatrel_off + back);
				// e.vr_hold_lastmain = e.vr_hold_lastmain + back;
				Ent (e).set (&qfields::vr_hold_lastmain, E(e)->vr_hold_lastmain + back);
				// e.vr_hold_lastoff = e.vr_hold_lastoff + back;
				Ent (e).set (&qfields::vr_hold_lastoff, E(e)->vr_hold_lastoff + back);
				// VR_Embed_SlideFlesh(e, -u, 0.01 * VRMetersToUnits());
				t0 = 0.0f - u;
				t1 = 0.00999999978f * qc::VRMetersToUnits();
				qc::VR_Embed_SlideFlesh(e, t0, t1);
				// if(cvar_hget(cvarh_vr_debug_axestick))
				t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
				if (QI(t0))
				{
					// dprint(sprintf("embedhold: flat arm draws %s back %.1f units (%.1f cm past it), %.1f in\n", e.netname, u, handleGap, e.vr_stick_depth + e.vr_stick_slide));
					t1 = E(e)->vr_stick_slide;
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58354, "embedhold: flat arm draws %s back %.1f units (%.1f cm past i..."), E(e)->netname.bits (), u, handleGap, E(e)->vr_stick_depth + t1));
				}
				// gapOff = gapOff - u * per;
				gapOff = gapOff - (u * per);
				// gapMain = gapMain - u * per;
				gapMain = gapMain - (u * per);
				// else
				goto s253156;
			}
			// if(cvar_hget(cvarh_vr_debug_axestick))
			t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
			if (QI(t0))
			{
				// dprint(sprintf("embedhold: flat arm runs out on %s (%.1f cm past it): it comes out\n", e.netname, handleGap));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58355, "embedhold: flat arm runs out on %s (%.1f cm past it): it com..."), E(e)->netname.bits (), handleGap));
			}
			// VR_Embed_Free(e, VR_Embed_Why("pulled out as the arm ran out", handleGap, limit, "cm"));
			I(OFS_RETURN) = qc::VR_Embed_Why(QSTR(58356, "pulled out as the arm ran out"), handleGap, limit, QSTR(58357, "cm"));
			qc::VR_Embed_Free(e, QI(F(OFS_RETURN)));
			// return TRUE;
			return G->TRUE_;
		}
		// string why = point ? "a heavy body" : "by its edge";
		if (point != 0.0f)
		{
			ternary_77532 = QSTR(58358, "a heavy body");
		}
		else
		{
			ternary_77532 = QSTR(58359, "by its edge");
		}
		why = ternary_77532;
		// if(cvar_hget(cvarh_vr_debug_axestick))
		t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("embedhold: flat arm runs out on %s (%.1f cm past it, %s): the hand lets go\n", e.netname, handleGap, why));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58360, "embedhold: flat arm runs out on %s (%.1f cm past it, %s): th..."), E(e)->netname.bits (), handleGap, why));
		}
		// VR_Embed_Say(VR_Embed_Why("the arm can't reach the hand on it: it lets go", handleGap, limit, "cm"));
		qc::VR_Embed_Say(QI(QF(qc::VR_Embed_Why(QSTR(58361, "the arm can't reach the hand on it: it lets go"), handleGap, limit, QSTR(58357, "cm")))));
		// VR_Embed_DropHands(e, sprintf("out of the arm's reach (%.1f cm past it, %s)", handleGap, why));
		QBUILTIN(qb::sprintf, QSTR(58362, "out of the arm's reach (%.1f cm past it, %s)"), handleGap, why);
		qc::VR_Embed_DropHands(e, QI(F(OFS_RETURN)));
		// return FALSE;
		return 0.0f;
	}
	// if(away && (e.vr_hold_hands & 1) && e.vr_hold_handle != 1 && gapOff > limit)
s253156:
	t0 = away != 0.0f;
	if (QI(t0))
	{
		t0 = (float)((int)E(e)->vr_hold_hands & (int)1.0f);
	}
	t0 = (away && t0) && E(e)->vr_hold_handle != 1.0f;
	t1 = gapOff > limit;
	if (t0 && t1)
	{
		// e.vr_hold_flatdrop_off = time;
		Ent (e).set (&qfields::vr_hold_flatdrop_off, G->time);
		// VR_Embed_DropHand(e, cVR_OffHand, sprintf("out of the arm's reach (%.1f cm past it)", gapOff));
		QBUILTIN(qb::sprintf, QSTR(58363, "out of the arm's reach (%.1f cm past it)"), gapOff);
		qc::VR_Embed_DropHand(e, G->cVR_OffHand, QI(F(OFS_RETURN)));
	}
	// if(away && (e.vr_hold_hands & 2) && e.vr_hold_handle != 2 && gapMain > limit)
	t0 = away != 0.0f;
	if (QI(t0))
	{
		t0 = (float)((int)E(e)->vr_hold_hands & (int)2.0f);
	}
	t0 = (away && t0) && E(e)->vr_hold_handle != 2.0f;
	if (t0 && (gapMain > limit))
	{
		// e.vr_hold_flatdrop_main = time;
		Ent (e).set (&qfields::vr_hold_flatdrop_main, G->time);
		// VR_Embed_DropHand(e, cVR_MainHand, sprintf("out of the arm's reach (%.1f cm past it)", gapMain));
		QBUILTIN(qb::sprintf, QSTR(58363, "out of the arm's reach (%.1f cm past it)"), gapMain);
		qc::VR_Embed_DropHand(e, G->TRUE_, QI(F(OFS_RETURN)));
	}
	// return FALSE;
	return 0.0f;
}

// vr_embedhold.qc:1151
float VR_Embed_HoldThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_HoldThink, 6);
	float t1 = F(77627); // (read before written on a path: the VM's slot)
	float letgo, settle, flat, joinHand, ternary, dt, ternary_77511, cm, toGo, step, reached, handGap, ternary_77520, room, far_, hands, jump, inProp, flatArm, flatNoWalkSlide, pullv, ternary_77556, tw, corpseTug, ternary_77559, gripBy, ternary_77561, carry, tugged, ternary_77564, stepAlong, woundAlong, ternary_77567, armLen, along, offLen, off, point, inShare, deepest, ternary_77584, armAlong, carriedNow, axialNow, ternary_77588, ternary_77589, sprung, ternary_77591, ternary_77592, across, reachBy, ternary_77596, ternary_77597, corpse, tetherAt, stick, rate, woodBy, over, tug, ternary_77611, least, ternary_77613, slip, move, ternary_77616, was, moved, dmg, amp, tugged2, from, needs, near_, ternary_77625, t0, t2;
	int e, p, h, ternary_77594;
	glm::vec3 hostWas, dir, moved3, atHandNow, atOff, atMain, walk, wound, ternary_77544, slideMove, ternary_77552, arm, offNow, ternary_77578, ternary_77599, awayFrom, v4;
	// entity e = self;
	e = G->self.ofs ();
	// entity p = e.vr_hold_player;
	p = E(e)->vr_hold_player.ofs ();
	// entity h = e.vr_stick_ent;
	h = E(e)->vr_stick_ent.ofs ();
	// vector hostWas = h.origin; // (flat play's VR_Embed_FlatArm: the drag's way this think)
	hostWas = E(h)->origin;
	// if(!cvar_hget(cvarh_vr_embed))
	t0 = qbi::cvar_hget(G->cvarh_vr_embed);
	if (!QI(t0))
	{
		// VR_Embed_Free(e, "vr_embed off");
		qc::VR_Embed_Free(e, QSTR(58364, "vr_embed off"));
		// return TRUE;
		return G->TRUE_;
	}
	// if(p.classname != "player" || p.health <= 0)
	t0 = QCPP_SNE(E(p)->classname, QSTR(53483, "player"));
	if (!QI(t0))
	{
		t1 = E(p)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// VR_Embed_DropHands(e, "its holder is dead or gone"); // (it stays in the body)
		qc::VR_Embed_DropHands(e, QSTR(58365, "its holder is dead or gone"));
		// return FALSE;
		return 0.0f;
	}
	// VR_Embed_HandFrame(e, p, cVR_OffHand);
	qc::VR_Embed_HandFrame(e, p, G->cVR_OffHand);
	// VR_Embed_HandFrame(e, p, cVR_MainHand);
	qc::VR_Embed_HandFrame(e, p, G->TRUE_);
	// float letgo = max(0, cvar_hget(cvarh_vr_embed_arm_letgo)) + VR_Embed_FireMargin(e);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_arm_letgo);
	t0 = qbi::max_(0.0f, F(OFS_RETURN));
	letgo = t0 + qc::VR_Embed_FireMargin(e);
	// float settle = max(cvar_hget(cvarh_vr_embed_arm_stretch_ease), cvar_hget(cvarh_vr_embed_free_ease)) + 0.1;
	t0 = qbi::cvar_hget(G->cvarh_vr_embed_arm_stretch_ease);
	settle = qbi::max_(t0, qbi::cvar_hget(G->cvarh_vr_embed_free_ease)) + 0.100000001f;
	// if(time >= e.vr_hold_gapat_x + settle)
	if (G->time >= (E(e)->vr_hold_gapat.x + settle))
	{
		// e.vr_hold_gapoff = min(e.vr_hold_gapoff, p.vr_embed_armgap_x);
		F(OFS_RETURN) = qbi::min_(E(e)->vr_hold_gapoff, E(p)->vr_embed_armgap.x);
		Ent (e).set (&qfields::vr_hold_gapoff, F(OFS_RETURN));
	}
	// if(time >= e.vr_hold_gapat_y + settle)
	if (G->time >= (E(e)->vr_hold_gapat.y + settle))
	{
		// e.vr_hold_gapmain = min(e.vr_hold_gapmain, p.vr_embed_armgap_y);
		F(OFS_RETURN) = qbi::min_(E(e)->vr_hold_gapmain, E(p)->vr_embed_armgap.y);
		Ent (e).set (&qfields::vr_hold_gapmain, F(OFS_RETURN));
	}
	// float flat = VR_FlatPlay(p);
	flat = qc::VR_FlatPlay(p);
	// if(flat)
	if (flat != 0.0f)
	{
		// letgo = 1000000;
		letgo = 1000000.0f;
		// if(e.vr_hold_hands == 1 || e.vr_hold_hands == 2)
		if (E(e)->vr_hold_hands == 1.0f || E(e)->vr_hold_hands == 2.0f)
		{
			// float joinHand = e.vr_hold_hands == 2 ? cVR_OffHand : cVR_MainHand;
			if (E(e)->vr_hold_hands == 2.0f)
			{
				ternary = G->cVR_OffHand;
			}
			else
			{
				ternary = G->TRUE_;
			}
			joinHand = ternary;
			// if(!e.vr_hold_flatt && VR_Embed_FlatOtherCanJoin(e, p, joinHand))
			if (!E(e)->vr_hold_flatt && qc::VR_Embed_FlatOtherCanJoin(e, p, joinHand))
			{
				// VR_Embed_TakeHand(e, p, joinHand);
				qc::VR_Embed_TakeHand(e, p, joinHand);
			}
			// VR_Embed_FlatArmGaps(e, p);
		}
		qc::VR_Embed_FlatArmGaps(e, p);
	}
	// if((e.vr_hold_hands & 1) && e.vr_hold_gapoff <= letgo && p.vr_embed_armgap_x > e.vr_hold_gapoff + letgo)
	t0 = (float)((int)E(e)->vr_hold_hands & (int)1.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(e)->vr_hold_gapoff <= letgo;
	}
	if ((t0 && t1) && E(p)->vr_embed_armgap.x > (E(e)->vr_hold_gapoff + letgo))
	{
		// VR_Embed_Say(VR_Embed_Why("the arm can't reach the hand on it: it lets go", p.vr_embed_armgap_x - e.vr_hold_gapoff, letgo, "cm"));
		qc::VR_Embed_Say(QI(QF(qc::VR_Embed_Why(QSTR(58361, "the arm can't reach the hand on it: it lets go"), E(p)->vr_embed_armgap.x - E(e)->vr_hold_gapoff, letgo, QSTR(58357, "cm")))));
		// VR_Embed_DropHand(e, cVR_OffHand, sprintf("out of the arm's reach (%.1f cm, from %.1f)", p.vr_embed_armgap_x, e.vr_hold_gapoff));
		QBUILTIN(qb::sprintf, QSTR(58366, "out of the arm's reach (%.1f cm, from %.1f)"), E(p)->vr_embed_armgap.x, E(e)->vr_hold_gapoff);
		qc::VR_Embed_DropHand(e, G->cVR_OffHand, QI(F(OFS_RETURN)));
	}
	// if((e.vr_hold_hands & 2) && e.vr_hold_gapmain <= letgo && p.vr_embed_armgap_y > e.vr_hold_gapmain + letgo)
	t0 = (float)((int)E(e)->vr_hold_hands & (int)2.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(e)->vr_hold_gapmain <= letgo;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(p)->vr_embed_armgap.y > (E(e)->vr_hold_gapmain + letgo);
	}
	if (t0 && t1)
	{
		// VR_Embed_Say(VR_Embed_Why("the arm can't reach the hand on it: it lets go", p.vr_embed_armgap_y - e.vr_hold_gapmain, letgo, "cm"));
		qc::VR_Embed_Say(QI(QF(qc::VR_Embed_Why(QSTR(58361, "the arm can't reach the hand on it: it lets go"), E(p)->vr_embed_armgap.y - E(e)->vr_hold_gapmain, letgo, QSTR(58357, "cm")))));
		// VR_Embed_DropHand(e, cVR_MainHand, sprintf("out of the arm's reach (%.1f cm, from %.1f)", p.vr_embed_armgap_y, e.vr_hold_gapmain));
		QBUILTIN(qb::sprintf, QSTR(58366, "out of the arm's reach (%.1f cm, from %.1f)"), E(p)->vr_embed_armgap.y, E(e)->vr_hold_gapmain);
		qc::VR_Embed_DropHand(e, G->TRUE_, QI(F(OFS_RETURN)));
	}
	// if(!e.vr_hold_hands)
	if (!QI(E(e)->vr_hold_hands))
	{
		// e.vr_stick_shake = 0;
		Ent (e).set (&qfields::vr_stick_shake, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(p.vr_flatrl & (e.vr_hold_hands * 4))
	if ((float)((int)E(p)->vr_flatrl & (int)(E(e)->vr_hold_hands * 4.0f)) != 0.0f)
	{
		// e.vr_stick_shake = 0;
		Ent (e).set (&qfields::vr_stick_shake, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// float dt = max(0, time - e.vr_hold_last) * (vr_hand_time_scale > 0 ? 1 / vr_hand_time_scale : 1);
	t1 = qbi::max_(0.0f, G->time - E(e)->vr_hold_last);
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
	cm = 0.00999999978f * qc::VRMetersToUnits();
	// vector dir = e.vr_stick_dir;
	dir = E(e)->vr_stick_dir;
	// VR_Embed_Brake(e, p, h);
	qc::VR_Embed_Brake(e, p, h);
	// if(e.vr_stick_goal > 0)
	if (E(e)->vr_stick_goal > 0.0f)
	{
		// float toGo = e.vr_stick_goal - (e.vr_stick_depth + e.vr_stick_slide);
		t1 = E(e)->vr_stick_depth + E(e)->vr_stick_slide;
		toGo = E(e)->vr_stick_goal - t1;
		// float step = e.vr_stick_goal / max(0.01, cvar_hget(cvarh_vr_embed_enter_time)) * dt;
		t0 = E(e)->vr_stick_goal;
		t0 = t0 / qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_embed_enter_time));
		step = t0 * dt;
		// float reached = FALSE;
		reached = 0.0f;
		// if(flat && cvar_hget(cvarh_vr_flat_embed_arm) != 0 && e.vr_stick_embed == AXESTICK_POINT)
		t0 = flat != 0.0f;
		if (QI(t0))
		{
			t0 = qbi::cvar_hget(G->cvarh_vr_flat_embed_arm) != 0.0f;
		}
		t0 = flat && t0;
		if (QI(t0))
		{
			t1 = E(e)->vr_stick_embed == G->TRUE_;
		}
		if (t0 && t1)
		{
			// float handGap = e.vr_hold_handle == 1 ? vr_embed_fgoff : vr_embed_fgmain;
			if (E(e)->vr_hold_handle == 1.0f)
			{
				ternary_77520 = G->vr_embed_fgoff;
			}
			else
			{
				ternary_77520 = G->vr_embed_fgmain;
			}
			handGap = ternary_77520;
			// float room = max(0, cvar_hget(cvarh_vr_embed_arm_letgo)) * 0.5 - handGap; // (half: the hold's own check after has room)
			t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_arm_letgo)) * 0.5f;
			room = t0 - handGap;
			// if(vr_embed_fgper > 0.001 && step * vr_embed_fgper > room)
			t0 = G->vr_embed_fgper > 0.00100000005f;
			if (QI(t0))
			{
				t1 = (step * G->vr_embed_fgper) > room;
			}
			if (t0 && t1)
			{
				// step = max(0, room / vr_embed_fgper);
				step = qbi::max_(0.0f, room / G->vr_embed_fgper);
				// reached = TRUE;
				reached = G->TRUE_;
				// if(cvar_hget(cvarh_vr_debug_axestick))
				t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
				if (QI(t0))
				{
					// e.vr_stick_depth + e.vr_stick_slide + step, e.vr_stick_goal));
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58367, "embedhold: flat stab into %s stops at the arm's reach, %.1f ..."), E(h)->classname.bits (), (E(e)->vr_stick_depth + E(e)->vr_stick_slide) + step, E(e)->vr_stick_goal));
				}
				// e.vr_stick_slide = e.vr_stick_slide + min(max(0, toGo), step);
			}
		}
		t0 = E(e)->vr_stick_slide;
		t0 = t0 + qbi::min_(qbi::max_(0.0f, toGo), step);
		Ent (e).set (&qfields::vr_stick_slide, t0);
		// if(toGo <= step || reached)
		if ((toGo <= step) || reached)
		{
			// e.vr_stick_goal = 0;
			Ent (e).set (&qfields::vr_stick_goal, 0.0f);
			// if(e.vr_hold_hands & 1)
			if ((float)((int)E(e)->vr_hold_hands & (int)1.0f) != 0.0f)
			{
				// VR_Embed_SetG0(e, p, cVR_OffHand);
				qc::VR_Embed_SetG0(e, p, G->cVR_OffHand);
			}
			// if(e.vr_hold_hands & 2)
			if ((float)((int)E(e)->vr_hold_hands & (int)2.0f) != 0.0f)
			{
				// VR_Embed_SetG0(e, p, cVR_MainHand);
				qc::VR_Embed_SetG0(e, p, G->TRUE_);
			}
			// return FALSE;
		}
		return 0.0f;
	}
	// if(VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay(p) != 0.0f;
	if (QI(t0))
	{
		// VR_Embed_FlatPull(e, p);
		qc::VR_Embed_FlatPull(e, p);
	}
	// vector moved3 = '0 0 0';
	moved3 = glm::vec3(0.0f, 0.0f, 0.0f);
	// float far = 0; // how much further the hand is from where it went in than it held it from
	far_ = 0.0f;
	// float hands = 0;
	hands = 0.0f;
	// vector atHandNow = '0 0 0';
	atHandNow = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(e.vr_hold_hands & 1)
	if ((float)((int)E(e)->vr_hold_hands & (int)1.0f) != 0.0f)
	{
		// vector atOff = VR_Embed_HandPos(e, p, cVR_OffHand);
		atOff = qc::VR_Embed_HandPos(e, p, G->cVR_OffHand);
		// atHandNow = atOff;
		atHandNow = atOff;
		// moved3 = moved3 + atOff - e.vr_hold_lastoff;
		moved3 = (moved3 + atOff) - E(e)->vr_hold_lastoff;
		// far = far + vlen(atOff - e.vr_stick_at) - (e.vr_hold_distoff - e.vr_stick_slide);
		t0 = far_ + qbi::vlen(atOff - E(e)->vr_stick_at);
		t1 = E(e)->vr_hold_distoff - E(e)->vr_stick_slide;
		far_ = t0 - t1;
		// e.vr_hold_lastoff = atOff;
		Ent (e).set (&qfields::vr_hold_lastoff, atOff);
		// hands = hands + 1;
		hands = hands + 1.0f;
	}
	// if(e.vr_hold_hands & 2)
	if ((float)((int)E(e)->vr_hold_hands & (int)2.0f) != 0.0f)
	{
		// vector atMain = VR_Embed_HandPos(e, p, cVR_MainHand);
		atMain = qc::VR_Embed_HandPos(e, p, G->TRUE_);
		// atHandNow = atMain;
		atHandNow = atMain;
		// moved3 = moved3 + atMain - e.vr_hold_lastmain;
		moved3 = (moved3 + atMain) - E(e)->vr_hold_lastmain;
		// far = far + vlen(atMain - e.vr_stick_at) - (e.vr_hold_distmain - e.vr_stick_slide);
		t0 = far_ + qbi::vlen(atMain - E(e)->vr_stick_at);
		t1 = E(e)->vr_hold_distmain - E(e)->vr_stick_slide;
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
	F(OFS_RETURN) = qc::VRMetersToUnits();
	t0 = G->QVR_HS_RIGHT_UPPER_HOLSTER_ * F(OFS_RETURN);
	jump = t0 * qbi::max_(dt, 0.00100000005f);
	// vector walk = p.origin - e.vr_hold_lastorg;
	walk = E(p)->origin - E(e)->vr_hold_lastorg;
	// float inProp = VR_Embed_InProp(e);
	inProp = qc::VR_Embed_InProp(e);
	// if(VR_Blade_Jumped(e.vr_hold_lastwound, e.vr_stick_at))
	t0 = qc::VR_Blade_Jumped(E(e)->vr_hold_lastwound, E(e)->vr_stick_at) != 0.0f;
	if (QI(t0))
	{
		// VR_Embed_Free(e, sprintf("the wound jumped %.0f units in a frame (a teleporter)", vlen(e.vr_stick_at - e.vr_hold_lastwound)));
		F(OFS_RETURN) = qbi::vlen(E(e)->vr_stick_at - E(e)->vr_hold_lastwound);
		QBUILTIN(qb::sprintf, QSTR(58368, "the wound jumped %.0f units in a frame (a teleporter)"), F(OFS_RETURN));
		qc::VR_Embed_Free(e, QI(F(OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// vector wound =(h.health > 0 && !h.vr_knockdown && !inProp) ? h.origin - e.vr_hold_lasthost : e.vr_stick_at - e.vr_hold_lastwound;
	t0 = E(h)->health > 0.0f && !E(h)->vr_knockdown;
	t1 = !inProp;
	if (t0 && t1)
	{
		ternary_77544 = E(h)->origin - E(e)->vr_hold_lasthost;
	}
	else
	{
		ternary_77544 = E(e)->vr_stick_at - E(e)->vr_hold_lastwound;
	}
	wound = ternary_77544;
	// e.vr_hold_lastorg = p.origin;
	Ent (e).set (&qfields::vr_hold_lastorg, E(p)->origin);
	// e.vr_hold_lastwound = e.vr_stick_at;
	Ent (e).set (&qfields::vr_hold_lastwound, E(e)->vr_stick_at);
	// e.vr_hold_lasthost = h.origin;
	Ent (e).set (&qfields::vr_hold_lasthost, E(h)->origin);
	// if(vlen(moved3) > jump)
	t0 = qbi::vlen(moved3) > jump;
	if (QI(t0))
	{
		// moved3 = '0 0 0';
		moved3 = glm::vec3(0.0f, 0.0f, 0.0f);
		// walk = '0 0 0';
		walk = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	// if(vlen(walk) > jump)
	t0 = qbi::vlen(walk) > jump;
	if (QI(t0))
	{
		// walk = '0 0 0';
		walk = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	// if(vlen(wound) > jump)
	t0 = qbi::vlen(wound) > jump;
	if (QI(t0))
	{
		// wound = '0 0 0';
		wound = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	// float flatArm = (flat && cvar_hget(cvarh_vr_flat_embed_arm) != 0);
	t0 = flat != 0.0f;
	if (QI(t0))
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_flat_embed_arm) != 0.0f;
	}
	flatArm = flat && t0;
	// float flatNoWalkSlide = (flat && (e.vr_stick_embed != AXESTICK_POINT || (flatArm && !VR_Embed_HostYields(e, h))));
	t0 = flat != 0.0f;
	if (QI(t0))
	{
		t0 = E(e)->vr_stick_embed != G->TRUE_;
		if (!QI(t0))
		{
			t1 = flatArm != 0.0f;
			if (QI(t1))
			{
				t1 = !qc::VR_Embed_HostYields(e, h);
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
		t0 = (0.0f - qdot(slideMove, dir)) / dt;
		ternary_77556 = t0 / qc::VRMetersToUnits();
	}
	else
	{
		ternary_77556 = 0.0f;
	}
	pullv = ternary_77556;
	// float tw = max(0.01, cvar_hget(cvarh_vr_embed_hold_axe_tug_time));
	tw = qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_tug_time));
	// e.vr_hold_tugv = e.vr_hold_tugv + (pullv - e.vr_hold_tugv) * min(1, dt / tw);
	t0 = E(e)->vr_hold_tugv;
	t1 = pullv - E(e)->vr_hold_tugv;
	t2 = dt / tw;
	t1 = t1 * qbi::min_(1.0f, t2);
	t0 = t0 + t1;
	t1 = QF(QCPP_ADDRESS(e, fld::vr_hold_tugv, 253685));
	QCPP_STOREP(QI(t1), QI(t0));
	// float corpseTug = cvar_hget(e.vr_stick_embed == AXESTICK_POINT ? cvarh_vr_embed_hold_corpse_tug_sword : cvarh_vr_embed_hold_corpse_tug_axe);
	if (E(e)->vr_stick_embed == G->TRUE_)
	{
		ternary_77559 = G->cvarh_vr_embed_hold_corpse_tug_sword;
	}
	else
	{
		ternary_77559 = G->cvarh_vr_embed_hold_corpse_tug_axe;
	}
	corpseTug = qbi::cvar_hget(ternary_77559);
	// float gripBy = max(0, cvar_hget(cvarh_vr_embed_hold_strength));
	gripBy = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_strength));
	// if(h.health > 0)
	if (E(h)->health > 0.0f)
	{
		// corpseTug = (h.vr_knockdown && VR_Embed_Skewer(h) > 0) ? corpseTug * max(0, gripBy - 1) : 0;
		t0 = E(h)->vr_knockdown;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = qc::VR_Embed_Skewer(h) > 0.0f;
		}
		if (t0 && t1)
		{
			ternary_77561 = corpseTug * qbi::max_(0.0f, gripBy - 1.0f);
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
		corpseTug = corpseTug * qbi::max_(1.0f, gripBy);
		// float carry = corpseTug > 0 && e.vr_hold_tugv < corpseTug;
	}
	t0 = corpseTug > 0.0f;
	if (QI(t0))
	{
		t1 = E(e)->vr_hold_tugv < corpseTug;
	}
	carry = t0 && t1;
	// float tugged = (h.health <= 0 && !carry) ? (moved3 - walk) * dir : 0;
	if ((E(h)->health <= 0.0f) && (!carry))
	{
		ternary_77564 = qdot(moved3 - walk, dir);
	}
	else
	{
		ternary_77564 = 0.0f;
	}
	tugged = ternary_77564;
	// float stepAlong = slideMove * dir - tugged;
	stepAlong = qdot(slideMove, dir) - tugged;
	// float woundAlong = wound * dir;
	woundAlong = qdot(wound, dir);
	// stepAlong = tugged + stepAlong - (stepAlong > 0 ? max(0, min(stepAlong, woundAlong)) : min(0, max(stepAlong, woundAlong)));
	t0 = tugged + stepAlong;
	if (stepAlong > 0.0f)
	{
		t1 = qbi::max_(0.0f, qbi::min_(stepAlong, woundAlong));
		ternary_77567 = t1;
	}
	else
	{
		ternary_77567 = qbi::min_(0.0f, qbi::max_(stepAlong, woundAlong));
	}
	stepAlong = t0 - ternary_77567;
	// vector arm = moved3 - walk;
	arm = moved3 - walk;
	// arm = arm - dir * (arm * dir);
	arm = arm - (dir * qdot(arm, dir));
	// float armLen = vlen(arm);
	armLen = qbi::vlen(arm);
	// if(armLen > 0.001)
	if (armLen > 0.00100000005f)
	{
		// arm = arm * ((armLen - max(0, min(armLen, wound * arm * (1 / armLen)))) / armLen);
		t0 = armLen - qbi::max_(0.0f, qbi::min_(armLen, qdot(wound, arm) * (1.0f / armLen)));
		arm = arm * (t0 / armLen);
	}
	// e.vr_hold_err = e.vr_hold_err + stepAlong;
	Ent (e).set (&qfields::vr_hold_err, E(e)->vr_hold_err + stepAlong);
	// if(e.vr_hold_err * e.vr_hold_slack <= 0)
	if ((E(e)->vr_hold_err * E(e)->vr_hold_slack) <= 0.0f)
	{
		// e.vr_hold_slack = 0;
		Ent (e).set (&qfields::vr_hold_slack, 0.0f);
		// else if(fabs(e.vr_hold_err) < fabs(e.vr_hold_slack))
	}
	else
	{
		t0 = qbi::fabs(E(e)->vr_hold_err);
		t0 = t0 < qbi::fabs(E(e)->vr_hold_slack);
		if (QI(t0))
		{
			// e.vr_hold_slack = e.vr_hold_err;
			Ent (e).set (&qfields::vr_hold_slack, E(e)->vr_hold_err);
		}
		// float along = e.vr_hold_err - e.vr_hold_slack;
	}
	along = E(e)->vr_hold_err - E(e)->vr_hold_slack;
	// vector offNow = e.vr_hold_off + arm;
	offNow = E(e)->vr_hold_off + arm;
	// float offLen = vlen(offNow);
	offLen = qbi::vlen(offNow);
	// e.vr_hold_offslack = min(e.vr_hold_offslack, offLen);
	F(OFS_RETURN) = qbi::min_(E(e)->vr_hold_offslack, offLen);
	Ent (e).set (&qfields::vr_hold_offslack, F(OFS_RETURN));
	// float off = (offLen - e.vr_hold_offslack) * max(0, 1 - VR_EMBED_OFF_RELAX * dt); // (the slow drift forgiven: past the gap only)
	t0 = offLen - E(e)->vr_hold_offslack;
	off = t0 * qbi::max_(0.0f, 1.0f - (G->VR_MELEE_GUN_LAND_ * dt));
	// e.vr_hold_off = offLen > 0.001 ? offNow * ((e.vr_hold_offslack + off) / offLen) : '0 0 0';
	if (offLen > 0.00100000005f)
	{
		ternary_77578 = offNow * ((E(e)->vr_hold_offslack + off) / offLen);
	}
	else
	{
		ternary_77578 = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	Ent (e).set (&qfields::vr_hold_off, ternary_77578);
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 3)
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) >= 3.0f;
	if (QI(t0))
	{
		// dprint(sprintf("embedhold: %s along %.1f off %.1f units, %.1f further, %.1f in; this frame the hand %.1f, it %.1f along it\n", e.netname, along, off, far, e.vr_
		t0 = E(e)->vr_stick_depth + E(e)->vr_stick_slide;
		t2 = qdot(wound, dir);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58369, "embedhold: %s along %.1f off %.1f units, %.1f further, %.1f ..."), E(e)->netname.bits (), along, off, far_, t0, qdot(moved3, dir), t2));
	}
	// float point = e.vr_stick_embed == AXESTICK_POINT;
	point = E(e)->vr_stick_embed == G->TRUE_;
	// float inShare = VR_Embed_InShare(e);
	inShare = qc::VR_Embed_InShare(e);
	// float deepest = point ? max(1, e.vr_stick_bladelen) * max(0, cvar_hget(cvarh_vr_embed_hold_sword_most)) * 0.01 - e.vr_stick_depth : 0;
	if (point != 0.0f)
	{
		t0 = qbi::max_(1.0f, E(e)->vr_stick_bladelen);
		t0 = t0 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_sword_most));
		ternary_77584 = (t0 * 0.00999999978f) - E(e)->vr_stick_depth;
	}
	else
	{
		ternary_77584 = 0.0f;
	}
	deepest = ternary_77584;
	// float armAlong = (moved3 - walk) * dir;
	armAlong = qdot(moved3 - walk, dir);
	// float carriedNow = 0;
	carriedNow = 0.0f;
	// e.vr_hold_carried = e.vr_hold_carried * max(0, 1 - dt / tw);
	t0 = E(e)->vr_hold_carried;
	t0 = t0 * qbi::max_(0.0f, 1.0f - (dt / tw));
	Ent (e).set (&qfields::vr_hold_carried, t0);
	// if(carry && armAlong < 0)
	if (carry && (armAlong < 0.0f))
	{
		// e.vr_hold_carried = e.vr_hold_carried + armAlong;
		Ent (e).set (&qfields::vr_hold_carried, E(e)->vr_hold_carried + armAlong);
	}
	// if(!carry && e.vr_hold_carrying)
	t1 = E(e)->vr_hold_carrying;
	if ((!carry) && t1)
	{
		// carriedNow = e.vr_hold_carried;
		carriedNow = E(e)->vr_hold_carried;
		// e.vr_hold_err = e.vr_hold_err + carriedNow;
		Ent (e).set (&qfields::vr_hold_err, E(e)->vr_hold_err + carriedNow);
		// along = e.vr_hold_err - e.vr_hold_slack;
		t1 = E(e)->vr_hold_slack;
		along = E(e)->vr_hold_err - t1;
	}
	// if(!carry)
	if (!QI(carry))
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
		if (!QI(t0))
		{
			t2 = deepest - 0.00999999978f;
			t1 = E(e)->vr_stick_slide < t2;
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
		t0 = qc::VR_Embed_PropSpring(e, p, h, axialNow, dt);
		ternary_77591 = t0;
	}
	else
	{
		ternary_77591 = qc::VR_Embed_Spring(e, p, h, inShare, axialNow);
	}
	sprung = ternary_77591;
	// if(sprung && e.vr_hold_byhandle && e.vr_hold_handle)
	if ((sprung && E(e)->vr_hold_byhandle) && E(e)->vr_hold_handle)
	{
		// e.vr_hold_rot0 = VRGetEntHandRot(p, e.vr_hold_handle == 2 ? cVR_MainHand : cVR_OffHand);
		if (E(e)->vr_hold_handle == 2.0f)
		{
			ternary_77592 = G->TRUE_;
		}
		else
		{
			ternary_77592 = G->cVR_OffHand;
		}
		v4 = (E(p)->handrot * float(ternary_77592 != G->cVR_OffHand)) + (E(p)->offhandrot * float(ternary_77592 == G->cVR_OffHand));
		Ent (e).set (&qfields::vr_hold_rot0, v4);
	}
	// float across = armLen / max(0.001, dt) / VRMetersToUnits();
	t1 = armLen / qbi::max_(0.00100000005f, dt);
	across = t1 / qc::VRMetersToUnits();
	// if(off > max(0, cvar_hget(cvarh_vr_embed_hold_break)) * cm && (!sprung || across >= cvar_hget(cvarh_vr_embed_hold_yank)))
	t1 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_break)) * cm;
	t1 = off > t1;
	if (QI(t1))
	{
		t2 = !sprung || across >= qbi::cvar_hget(G->cvarh_vr_embed_hold_yank);
	}
	if (t1 && t2)
	{
		// VR_Embed_Free(e, VR_Embed_Why(sprung ? "yanked off its axis" : "off its axis", off / cm, cvar_hget(cvarh_vr_embed_hold_break), "cm"));
		if (sprung != 0.0f)
		{
			ternary_77594 = QSTR(58370, "yanked off its axis");
		}
		else
		{
			ternary_77594 = QSTR(58371, "off its axis");
		}
		t1 = off / cm;
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_hold_break);
		I(OFS_RETURN) = qc::VR_Embed_Why(ternary_77594, t1, F(OFS_RETURN), QSTR(58357, "cm"));
		qc::VR_Embed_Free(e, QI(F(OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// e.vr_hold_far = far / cm;
	Ent (e).set (&qfields::vr_hold_far, far_ / cm);
	// float reachBy = h.health <= 0 ? max(1, cvar_hget(cvarh_vr_embed_hold_reach_corpse)) :
	if (E(h)->health <= 0.0f)
	{
		t1 = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_reach_corpse));
		ternary_77596 = t1;
		// ((h.vr_knockdown && !h.vr_kd_stagger) ? max(1, cvar_hget(cvarh_vr_embed_hold_reach_down)) : 1);
	}
	else
	{
		t1 = E(h)->vr_knockdown;
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = !E(h)->vr_kd_stagger;
		}
		if (t1 && t2)
		{
			t1 = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_reach_down));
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
	t1 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_reach)) * reachBy;
	t1 = t1 + qc::VR_Embed_FireMargin(e);
	t2 = QF(QCPP_ADDRESS(e, fld::vr_hold_farmost, 254056));
	QCPP_STOREP(QI(t2), QI(t1));
	// if(far > e.vr_hold_farmost * cm)
	if (far_ > (E(e)->vr_hold_farmost * cm))
	{
		// if(flat && (e.vr_stick_embed != AXESTICK_POINT || (!VR_Embed_HostYields(e, h) && VR_Embed_FlatGoingAway(e, p))))
		t1 = flat != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->vr_stick_embed != G->TRUE_;
			if (!QI(t1))
			{
				t2 = !qc::VR_Embed_HostYields(e, h) && qc::VR_Embed_FlatGoingAway(e, p);
			}
			t1 = t1 || t2;
		}
		if (flat && t1)
		{
			// VR_Embed_DropHands(e, VR_Embed_Why("too far from the hand: lets go", far / cm, cvar_hget(cvarh_vr_embed_hold_reach) * reachBy, "cm"));
			t1 = far_ / cm;
			t2 = qbi::cvar_hget(G->cvarh_vr_embed_hold_reach) * reachBy;
			I(OFS_RETURN) = qc::VR_Embed_Why(QSTR(58372, "too far from the hand: lets go"), t1, t2, QSTR(58357, "cm"));
			qc::VR_Embed_DropHands(e, QI(F(OFS_RETURN)));
			// return FALSE;
			return 0.0f;
		}
		// VR_Embed_Free(e, VR_Embed_Why("too far from the hand", far / cm, cvar_hget(cvarh_vr_embed_hold_reach) * reachBy, "cm"));
		t1 = far_ / cm;
		t2 = qbi::cvar_hget(G->cvarh_vr_embed_hold_reach) * reachBy;
		I(OFS_RETURN) = qc::VR_Embed_Why(QSTR(58373, "too far from the hand"), t1, t2, QSTR(58357, "cm"));
		qc::VR_Embed_Free(e, QI(F(OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// float corpse = h.health <= 0;
	corpse = E(h)->health <= 0.0f;
	// if(!sprung)
	if (!QI(sprung))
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
		qc::VR_Embed_Drag(e, h, atHandNow, far_, ternary_77599);
	}
	// if(flat)
	if (flat != 0.0f)
	{
		// if(VR_Embed_FlatArm(e, p, h, hostWas))
		t1 = qc::VR_Embed_FlatArm(e, p, h, hostWas) != 0.0f;
		if (QI(t1))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// if(!e.vr_hold_hands)
		if (!QI(E(e)->vr_hold_hands))
		{
			// return FALSE;
			return 0.0f;
		}
		// float tetherAt = max(0, cvar_hget(cvarh_vr_embed_tether_far)) * cm;
	}
	tetherAt = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_tether_far)) * cm;
	// vector awayFrom = atHandNow - e.vr_stick_at;
	awayFrom = atHandNow - E(e)->vr_stick_at;
	// awayFrom_z = 0;
	awayFrom.z = 0.0f;
	// if(!corpse || far <= tetherAt * 0.5 || walk * normalize(awayFrom) <= 0)
	t1 = !corpse;
	if (!QI(t1))
	{
		t2 = far_ <= (tetherAt * 0.5f);
	}
	t1 = t1 || t2;
	if (!QI(t1))
	{
		t2 = qdot(walk, qbi::normalize(awayFrom));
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
	stick = qc::VR_Embed_Stick(e, inShare, corpse) * cm;
	// float rate = VR_Embed_Rate(e, inShare, corpse) * cm;
	rate = qc::VR_Embed_Rate(e, inShare, corpse) * cm;
	// if(inProp)
	if (inProp != 0.0f)
	{
		// float woodBy = max(0.01, cvar_hget(cvarh_vr_embed_prop_stick));
		woodBy = qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_embed_prop_stick));
		// stick = stick * woodBy;
		stick = stick * woodBy;
		// rate = rate / woodBy;
		rate = rate / woodBy;
	}
	// e.vr_hold_stick = stick / cm;
	t2 = QF(QCPP_ADDRESS(e, fld::vr_hold_stick, 254181));
	QCPP_STOREP(QI(t2), QI(stick / cm));
	// float over = fabs(along) - stick;
	over = qbi::fabs(along) - stick;
	// float tug = point ? 0 : max(0, cvar_hget(cvarh_vr_embed_hold_axe_tug)) * cm;
	if (point != 0.0f)
	{
		ternary_77611 = 0.0f;
	}
	else
	{
		ternary_77611 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_tug)) * cm;
	}
	tug = ternary_77611;
	// float least = tug > 0 ? min(0, 1 - e.vr_stick_depth) : -1000000;
	if (tug > 0.0f)
	{
		t1 = qbi::min_(0.0f, 1.0f - E(e)->vr_stick_depth);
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
		if (QI(t1))
		{
			t1 = E(e)->vr_hold_strain < 0.949999988f;
		}
		if (sprung && t1)
		{
			// e.vr_hold_err = max(e.vr_hold_err, e.vr_hold_slack - stick);
			F(OFS_RETURN) = qbi::max_(E(e)->vr_hold_err, E(e)->vr_hold_slack - stick);
			Ent (e).set (&qfields::vr_hold_err, F(OFS_RETURN));
			// along = e.vr_hold_err - e.vr_hold_slack;
			t2 = E(e)->vr_hold_slack;
			along = E(e)->vr_hold_err - t2;
			// over = fabs(along) - stick;
			over = qbi::fabs(along) - stick;
		}
		// float slip = max(0, cvar_hget(cvarh_vr_embed_hold_corpse_slip)) * cm;
		slip = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_corpse_slip)) * cm;
		// if(over > slip && !VR_FlatPlay(p)) // (flat play: the hand stays on it, for another press)
		t1 = over > slip;
		if (QI(t1))
		{
			t2 = !qc::VR_FlatPlay(p);
		}
		if (t1 && t2)
		{
			// VR_Embed_Say(VR_Embed_Why("pulled too slowly, the body won't come: the hand slips off", e.vr_hold_tugv, corpseTug, "m/s"));
			qc::VR_Embed_Say(QI(QF(qc::VR_Embed_Why(QSTR(58374, "pulled too slowly, the body won't come: the hand slips off"), E(e)->vr_hold_tugv, corpseTug, QSTR(58375, "m/s")))));
			// VR_Embed_DropHands(e, sprintf("the body won't come (%.1f cm ahead, %.2f of %.2f m/s)", over / cm, e.vr_hold_tugv, corpseTug));
			QBUILTIN(qb::sprintf, QSTR(58376, "the body won't come (%.1f cm ahead, %.2f of %.2f m/s)"), over / cm, E(e)->vr_hold_tugv, corpseTug);
			qc::VR_Embed_DropHands(e, QI(F(OFS_RETURN)));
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
		t1 = qbi::min_(over * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_hold_follow)), rate) * dt;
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
		was = E(e)->vr_stick_slide;
		// e.vr_stick_slide = max(least, min(deepest, e.vr_stick_slide + move));
		F(OFS_RETURN) = qbi::min_(deepest, E(e)->vr_stick_slide + move);
		F(OFS_RETURN) = qbi::max_(least, F(OFS_RETURN));
		Ent (e).set (&qfields::vr_stick_slide, F(OFS_RETURN));
		// float moved = e.vr_stick_slide - was;
		moved = E(e)->vr_stick_slide - was;
		// e.vr_hold_err = e.vr_hold_err - moved;
		t2 = QF(QCPP_ADDRESS(e, fld::vr_hold_err, 254295));
		QCPP_STOREP(QI(t2), QI(E(e)->vr_hold_err - moved));
		// VR_Embed_SlideFlesh(e, moved, cm);
		qc::VR_Embed_SlideFlesh(e, moved, cm);
		// if(moved > 0 && cvar_hget(cvarh_vr_embed_hold_slide_damage) > 0 && h.takedamage && h.health > 0)
		t1 = moved > 0.0f && qbi::cvar_hget(G->cvarh_vr_embed_hold_slide_damage) > 0.0f;
		t2 = E(h)->takedamage;
		t1 = t1 && t2;
		if (QI(t1))
		{
			t2 = E(h)->health > 0.0f;
		}
		if (t1 && t2)
		{
			// e.vr_hold_owed = e.vr_hold_owed + moved / (10 * cm) * cvar_hget(cvarh_vr_embed_hold_slide_damage);
			t1 = E(e)->vr_hold_owed;
			t2 = moved / (10.0f * cm);
			t2 = t2 * qbi::cvar_hget(G->cvarh_vr_embed_hold_slide_damage);
			t1 = t1 + t2;
			t2 = QF(QCPP_ADDRESS(e, fld::vr_hold_owed, 254321));
			QCPP_STOREP(QI(t2), QI(t1));
			// if(e.vr_hold_owed >= 1)
			if (E(e)->vr_hold_owed >= 1.0f)
			{
				// float dmg = floor(e.vr_hold_owed);
				dmg = qbi::floor(E(e)->vr_hold_owed);
				// e.vr_hold_owed = e.vr_hold_owed - dmg;
				t2 = QF(QCPP_ADDRESS(e, fld::vr_hold_owed, 254331));
				QCPP_STOREP(QI(t2), QI(E(e)->vr_hold_owed - dmg));
				// T_Damage(h, e, p, dmg);
				qc::T_Damage(h, e, p, dmg);
			}
			// if(fabs(moved) > 0.001 && time >= e.vr_hold_buzz)
		}
		t1 = qbi::fabs(moved) > 0.00100000005f;
		if (QI(t1))
		{
			t2 = G->time >= E(e)->vr_hold_buzz;
		}
		if (t1 && t2)
		{
			// e.vr_hold_buzz = time + 0.06;
			Ent (e).set (&qfields::vr_hold_buzz, G->time + 0.0599999987f);
			// float amp = 0.25 + 0.35 * inShare;
			amp = 0.25f + (0.349999994f * inShare);
			// if(e.vr_hold_hands & 1)
			if ((float)((int)E(e)->vr_hold_hands & (int)1.0f) != 0.0f)
			{
				// VR_Embed_Haptic(p, cVR_OffHand, 0.05, 45, amp);
				qc::VR_Embed_Haptic(p, G->cVR_OffHand, 0.0500000007f, 45.0f, amp);
			}
			// if(e.vr_hold_hands & 2)
			if ((float)((int)E(e)->vr_hold_hands & (int)2.0f) != 0.0f)
			{
				// VR_Embed_Haptic(p, cVR_MainHand, 0.05, 45, amp);
				qc::VR_Embed_Haptic(p, G->TRUE_, 0.0500000007f, 45.0f, amp);
			}
			// e.vr_stick_shake = 0;
		}
	}
	Ent (e).set (&qfields::vr_stick_shake, 0.0f);
	// if(tug > 0)
	if (tug > 0.0f)
	{
		// float tugged2 = -(e.vr_hold_err - e.vr_hold_slack) - stick;
		tugged2 = (0.0f - (E(e)->vr_hold_err - E(e)->vr_hold_slack)) - stick;
		// if(e.vr_stick_slide <= least + 0.01 && tugged2 > 0)
		t1 = E(e)->vr_stick_slide <= (least + 0.00999999978f);
		if (!(t1 && (tugged2 > 0.0f))) goto s254498;
		// float from = max(0, min(0.99, cvar_hget(cvarh_vr_embed_tug_shake_from)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_tug_shake_from);
		from = qbi::max_(0.0f, qbi::min_(0.99000001f, F(OFS_RETURN)));
		// e.vr_stick_shake = max(0, min(1, (tugged2 / tug - from) / (1 - from)));
		t2 = 1.0f - from;
		F(OFS_RETURN) = qbi::min_(1.0f, ((tugged2 / tug) - from) / t2);
		F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
		Ent (e).set (&qfields::vr_stick_shake, F(OFS_RETURN));
		// if(tugged2 >= tug)
		if (tugged2 >= tug)
		{
			// float needs = cvar_hget(cvarh_vr_embed_hold_axe_tug_speed);
			needs = qbi::cvar_hget(G->cvarh_vr_embed_hold_axe_tug_speed);
			// if(needs > 0 && e.vr_hold_tugv < needs)
			t1 = needs > 0.0f;
			if (QI(t1))
			{
				t2 = E(e)->vr_hold_tugv < needs;
			}
			if (t1 && t2)
			{
				// e.vr_stick_shake = 0;
				Ent (e).set (&qfields::vr_stick_shake, 0.0f);
				// if(VR_FlatPlay(p))
				t1 = qc::VR_FlatPlay(p) != 0.0f;
				if (QI(t1))
				{
					// return FALSE; // (flat play: the hand stays on it, for another press)
					return 0.0f;
				}
				// VR_Embed_Say(VR_Embed_Why("tug too gentle: the hand comes off", e.vr_hold_tugv, needs, "m/s"));
				qc::VR_Embed_Say(QI(QF(qc::VR_Embed_Why(QSTR(58377, "tug too gentle: the hand comes off"), E(e)->vr_hold_tugv, needs, QSTR(58375, "m/s")))));
				// VR_Embed_DropHands(e, sprintf("tugged too gently (%.2f of %.2f m/s)", e.vr_hold_tugv, needs));
				QBUILTIN(qb::sprintf, QSTR(58378, "tugged too gently (%.2f of %.2f m/s)"), E(e)->vr_hold_tugv, needs);
				qc::VR_Embed_DropHands(e, QI(F(OFS_RETURN)));
				// return FALSE;
				return 0.0f;
			}
			// e.vr_stick_shake = 0;
			Ent (e).set (&qfields::vr_stick_shake, 0.0f);
			// VR_Embed_Free(e, VR_Embed_Why("tugged out", tugged2 / cm, tug / cm, "cm"));
			I(OFS_RETURN) = qc::VR_Embed_Why(QSTR(58379, "tugged out"), tugged2 / cm, tug / cm, QSTR(58357, "cm"));
			qc::VR_Embed_Free(e, QI(F(OFS_RETURN)));
			// return TRUE;
			return G->TRUE_;
		}
		// if(time >= e.vr_hold_buzz)
		if (!(G->time >= E(e)->vr_hold_buzz)) goto s254498;
		// e.vr_hold_buzz = time + 0.05;
		Ent (e).set (&qfields::vr_hold_buzz, G->time + 0.0500000007f);
		// float near = tugged2 / tug;
		near_ = tugged2 / tug;
		// VR_Embed_Haptic(p, (e.vr_hold_hands & 2) ? cVR_MainHand : cVR_OffHand, 0.05, 60 + 120 * near, 0.25 + 0.65 * near * near);
		if ((float)((int)E(e)->vr_hold_hands & (int)2.0f) != 0.0f)
		{
			ternary_77625 = G->TRUE_;
		}
		else
		{
			ternary_77625 = G->cVR_OffHand;
		}
		qc::VR_Embed_Haptic(p, ternary_77625, 0.0500000007f, 60.0f + (120.0f * near_), 0.25f + ((0.649999976f * near_) * near_));
		// return FALSE;
		return 0.0f;
	}
	// else if(e.vr_stick_depth + e.vr_stick_slide <= 0)
	if ((E(e)->vr_stick_depth + E(e)->vr_stick_slide) <= 0.0f)
	{
		// VR_Embed_Free(e, VR_Embed_Why("pulled out: slid", -e.vr_stick_slide / cm, e.vr_stick_depth / cm, "cm"));
		I(OFS_RETURN) = qc::VR_Embed_Why(QSTR(58380, "pulled out: slid"), (0.0f - E(e)->vr_stick_slide) / cm, E(e)->vr_stick_depth / cm, QSTR(58357, "cm"));
		qc::VR_Embed_Free(e, QI(F(OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
s254498:
	return 0.0f;
}

// vr_embedhold.qc:1597
void VR_Embed_Derive (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Derive, 1);
	float ternary, ternary_77503, t0;
	int ternary_77501, ternary_77502, ternary_77504, ternary_77505;
	// p.vr_embed_off = VR_Hand_Kind(p, cVR_OffHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_OffHand) : world;
	if (I(617))
	{
		ternary = E(p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(p)->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		if (I(617))
		{
			ternary_77501 = E(p)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77501 = E(p)->vr_hold_ent_main.ofs ();
		}
		ternary_77502 = ternary_77501;
	}
	else
	{
		ternary_77502 = G->world.ofs ();
	}
	Ent (p).set (&qfields::vr_embed_off, Ent (ternary_77502));
	// p.vr_embed_main = VR_Hand_Kind(p, cVR_MainHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_MainHand) : world;
	if (I(616))
	{
		ternary_77503 = E(p)->vr_hold_kind_off;
	}
	else
	{
		ternary_77503 = E(p)->vr_hold_kind_main;
	}
	if (ternary_77503 == G->IID_WETSUIT_)
	{
		if (I(616))
		{
			ternary_77504 = E(p)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77504 = E(p)->vr_hold_ent_main.ofs ();
		}
		ternary_77505 = ternary_77504;
	}
	else
	{
		ternary_77505 = G->world.ofs ();
	}
	Ent (p).set (&qfields::vr_embed_main, Ent (ternary_77505));
	// p.vr_embed_handle = (p.vr_embed_off.vr_hold_handle & 1) + (p.vr_embed_main.vr_hold_handle & 2);
	t0 = (float)((int)E(E(p)->vr_embed_off)->vr_hold_handle & (int)1.0f) + (float)((int)E(E(p)->vr_embed_main)->vr_hold_handle & (int)2.0f);
	Ent (p).set (&qfields::vr_embed_handle, t0);
	// };
}

// vr_embedhold.qc:1606
int VR_Embed_StabWhy (int b, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xLeast, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_StabWhy, 5);
	float len, along, tip, ternary_77521, ternary_77522, deg, t0;
	glm::vec3 line, axis, ternary;
	// vector line = b.mh_far - b.mh_grip;
	line = E(b)->mh_far - E(b)->mh_grip;
	// float len = vlen(line);
	len = qbi::vlen(line);
	// vector axis = len > 0.01 ? line * (1 / len) : '0 0 0';
	if (len > 0.00999999978f)
	{
		ternary = line * (1.0f / len);
	}
	else
	{
		ternary = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	axis = ternary;
	// float along = normalize(xDir) * axis;
	along = qdot(qbi::normalize(xDir), axis);
	// float tip = xKind >= 0 ? 1 - b.mh_c_f : (len > 0.01 ? vlen(b.mh_far - xAt) / len : 1);
	if (xKind >= 0.0f)
	{
		ternary_77521 = 1.0f - E(b)->mh_c_f;
	}
	else
	{
		if (len > 0.00999999978f)
		{
			ternary_77522 = qbi::vlen(E(b)->mh_far - xAt) / len;
		}
		else
		{
			ternary_77522 = 1.0f;
		}
		ternary_77521 = ternary_77522;
	}
	tip = ternary_77521;
	// float deg = atan2(sqrt(max(0, 1 - along * along)), along) * (180 / 3.14159265);
	deg = QBUILTINF(qb::atan2, qbi::sqrt(qbi::max_(0.0f, 1.0f - (along * along))), along) * 57.2957764f;
	// if(xKind >= 0 && xKind != VR_MKIND_STAB)
	if ((xKind >= 0.0f) && (xKind != G->TRUE_))
	{
		// return sprintf("the blow read as no stab (kind %g, not %g)", xKind, VR_MKIND_STAB);
		return QBUILTINI(qb::sprintf, QSTR(58381, "the blow read as no stab (kind %g, not %g)"), xKind, G->TRUE_);
	}
	// if(xSpeed < xLeast)
	if (xSpeed < xLeast)
	{
		// return sprintf("too slow: %.1f, least %.1f m/s", xSpeed, xLeast);
		return QBUILTINI(qb::sprintf, QSTR(58382, "too slow: %.1f, least %.1f m/s"), xSpeed, xLeast);
	}
	// if(along < cos(cvar_hget(cvarh_vr_embed_stab_angle) * (3.14159265 / 180)))
	t0 = along < qbi::cos(qbi::cvar_hget(G->cvarh_vr_embed_stab_angle) * 0.0174532924f);
	if (QI(t0))
	{
		// return sprintf("off its line: %.0f, most %.0f deg", deg, cvar_hget(cvarh_vr_embed_stab_angle));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stab_angle);
		return QBUILTINI(qb::sprintf, QSTR(58383, "off its line: %.0f, most %.0f deg"), deg, F(OFS_RETURN));
	}
	// if(tip > cvar_hget(cvarh_vr_embed_stab_tip) * 0.01)
	t0 = qbi::cvar_hget(G->cvarh_vr_embed_stab_tip) * 0.00999999978f;
	if (tip > t0)
	{
		// return sprintf("not by its tip: %.0f, most %.0f%% of the blade", tip * 100, cvar_hget(cvarh_vr_embed_stab_tip));
		t0 = tip * 100.0f;
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stab_tip);
		return QBUILTINI(qb::sprintf, QSTR(58384, "not by its tip: %.0f, most %.0f%% of the blade"), t0, F(OFS_RETURN));
	}
	// return string_null;
	return G->string_null.id ();
}

// vr_embedhold.qc:1638
void VR_Embed_Blow (float xHand, int b, int m, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Blow, 2);
	const Ent self = game::self ();
	float wid, flags, how, ternary, len, along, lanceSpeed, ternary_77527, lanceTip, ternary_77529, t0, t1, t12, t14, t15;
	int why, ternary_77530, ternary_77531;
	glm::vec3 line, axis, ternary_77521, v0;
	// if(!cvar_hget(cvarh_vr_embed) || vr_embed_host != world || m == world || m.vr_gib || !self.ishuman ||
	t0 = !qbi::cvar_hget(G->cvarh_vr_embed);
	t0 = t0 || (G->vr_embed_host != G->world);
	t0 = t0 || (m == G->world.ofs ());
	t1 = E(m)->vr_gib;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !self->ishuman;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// !((m.flags & FL_MONSTER) || VR_Melee_CorpseTarget(m) || VR_Embed_PropHost(m)))
		t1 = (float)((int)E(m)->flags & (int)G->FL_MONSTER_);
		if (!(t1 != 0.0f))
		{
			F(OFS_RETURN) = qc::VR_Melee_CorpseTarget(m);
		}
		t1 = t1 || F(OFS_RETURN);
		if (!QI(t1))
		{
			F(OFS_RETURN) = qc::VR_Embed_PropHost(m);
		}
		t1 = !(t1 || F(OFS_RETURN));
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
	if (t15)
	{
		// return;
		return;
	}
	// float how = DW_LanceHeld(xHand) ? weaponvalue("progs/dw_lance.mdl#vr", "embed") :
	t12 = qc::DW_LanceHeld(xHand) != 0.0f;
	if (QI(t12))
	{
		t12 = QBUILTINF(qb::weaponvalue, QSTR(58385, "progs/dw_lance.mdl#vr"), QSTR(53473, "embed"));
		ternary = t12;
		// VR_Attach_Embed(WeaponIdToModel(wid, flags), VRGetEntWeaponInst(self, xHand));
	}
	else
	{
		I(OFS_RETURN) = qc::WeaponIdToModel(wid, flags);
		t12 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
		ternary = qc::VR_Attach_Embed(QI(t12), QI(F(OFS_RETURN)));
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
	line = E(b)->mh_far - E(b)->mh_grip;
	// float len = vlen(line);
	len = qbi::vlen(line);
	// vector axis = len > 0.01 ? line * (1 / len) : '0 0 0';
	if (len > 0.00999999978f)
	{
		ternary_77521 = line * (1.0f / len);
	}
	else
	{
		ternary_77521 = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	axis = ternary_77521;
	// float along = normalize(xDir) * axis;
	along = qdot(qbi::normalize(xDir), axis);
	// string why = string_null;
	why = G->string_null.id ();
	// if(how == AXESTICK_POINT && DW_LanceHeld(xHand))
	t12 = how == G->TRUE_;
	if (QI(t12))
	{
		F(OFS_RETURN) = qc::DW_LanceHeld(xHand);
	}
	if (t12 && F(OFS_RETURN))
	{
		// float lanceSpeed = cvar_hget(cvarh_vr_dw_lance_embed_speed);
		lanceSpeed = qbi::cvar_hget(G->cvarh_vr_dw_lance_embed_speed);
		// why = VR_Embed_StabWhy(b, xAt, xDir, xSpeed, lanceSpeed > 0 ? lanceSpeed : cvar_hget(cvarh_vr_embed_stab_speed), xKind);
		if (lanceSpeed > 0.0f)
		{
			ternary_77527 = lanceSpeed;
		}
		else
		{
			ternary_77527 = qbi::cvar_hget(G->cvarh_vr_embed_stab_speed);
		}
		why = qc::VR_Embed_StabWhy(b, xAt, xDir, xSpeed, ternary_77527, xKind);
		// float lanceTip = xKind >= 0 ? 1 - b.mh_c_f : 1;
		if (xKind >= 0.0f)
		{
			ternary_77529 = 1.0f - E(b)->mh_c_f;
		}
		else
		{
			ternary_77529 = 1.0f;
		}
		lanceTip = ternary_77529;
		// if(why == string_null && lanceTip > cvar_hget(cvarh_vr_dw_lance_embed_tip) * 0.01)
		t12 = QCPP_SEQ(why, G->string_null);
		if (QI(t12))
		{
			t14 = qbi::cvar_hget(G->cvarh_vr_dw_lance_embed_tip) * 0.00999999978f;
			t14 = lanceTip > t14;
		}
		if (t12 && t14)
		{
			// why = sprintf("the Lance not by its very tip: %.0f, most %.0f%% of the line", lanceTip * 100, cvar_hget(cvarh_vr_dw_lance_embed_tip));
			t12 = lanceTip * 100.0f;
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dw_lance_embed_tip);
			why = QBUILTINI(qb::sprintf, QSTR(58386, "the Lance not by its very tip: %.0f, most %.0f%% of the line"), t12, F(OFS_RETURN));
		}
		// else if(how == AXESTICK_POINT)
	}
	else if (how == G->TRUE_)
	{
		// why = VR_Embed_StabWhy(b, xAt, xDir, xSpeed, cvar_hget(cvarh_vr_embed_stab_speed), xKind);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_stab_speed);
		why = qc::VR_Embed_StabWhy(b, xAt, xDir, xSpeed, F(OFS_RETURN), xKind);
		// else
		// if(xKind >= 0 && xKind != VR_MKIND_SLASH)
	}
	else if ((xKind >= 0.0f) && (xKind != G->cVR_OffHand))
	{
		// why = sprintf("the blow read as no swing (kind %g, not %g)", xKind, VR_MKIND_SLASH);
		why = QBUILTINI(qb::sprintf, QSTR(58387, "the blow read as no swing (kind %g, not %g)"), xKind, G->cVR_OffHand);
		// else if(xSpeed < cvar_hget(cvarh_vr_embed_swing_speed))
	}
	else
	{
		t12 = xSpeed < qbi::cvar_hget(G->cvarh_vr_embed_swing_speed);
		if (QI(t12))
		{
			// why = sprintf("too slow: %.1f, least %.1f m/s", xSpeed, cvar_hget(cvarh_vr_embed_swing_speed));
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_swing_speed);
			why = QBUILTINI(qb::sprintf, QSTR(58382, "too slow: %.1f, least %.1f m/s"), xSpeed, F(OFS_RETURN));
		}
		// if(cvar_hget(cvarh_vr_debug_axestick))
	}
	t12 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t12))
	{
		// why == string_null ? "may stay in" : why));
		if (QCPP_SEQ(why, G->string_null))
		{
			ternary_77530 = QSTR(58389, "may stay in");
		}
		else
		{
			ternary_77530 = why;
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58388, "embedhold: blow of hand %g at %s, kind %g, %.1f m/s, along %..."), xHand, E(m)->classname.bits (), xKind, xSpeed, along, E(b)->mh_c_f, ternary_77530));
	}
	// if(cvar_hget(cvarh_vr_debug_embed))
	t12 = qbi::cvar_hget(G->cvarh_vr_debug_embed) != 0.0f;
	if (QI(t12))
	{
		// embedsay(why == string_null ? sprintf("blow at %s may stay in: %.1f m/s (your body %.1f), along %.2f, point %.2f", m.classname, xSpeed, b.mh_bodyspeed, along, b
		if (QCPP_SEQ(why, G->string_null))
		{
			t12 = QBUILTINF(qb::sprintf, QSTR(58390, "blow at %s may stay in: %.1f m/s (your body %.1f), along %.2..."), E(m)->classname.bits (), xSpeed, E(b)->mh_bodyspeed, along, E(b)->mh_c_f);
			ternary_77531 = QI(t12);
		}
		else
		{
			ternary_77531 = QBUILTINI(qb::sprintf, QSTR(58391, "blow at %s NOT STUCK: %s (your body %.1f m/s)"), E(m)->classname.bits (), why, E(b)->mh_bodyspeed);
		}
		QBUILTIN(qb::embedsay, ternary_77531);
	}
	// if(why != string_null)
	if (QI(QCPP_SNE(why, G->string_null)))
	{
		// return;
		return;
	}
	// vr_embed_host = m;
	G->vr_embed_host = Ent (m);
	// vr_embed_hostmodel = m.modelindex;
	G->vr_embed_hostmodel = E(m)->modelindex;
	// vr_embed_at = xAt;
	G->vr_embed_at = xAt;
	// vr_embed_vel = normalize(xDir) * xSpeed * VRMetersToUnits();
	v0 = qbi::normalize(xDir) * xSpeed;
	G->vr_embed_vel = v0 * qc::VRMetersToUnits();
	// };
}

// vr_embedhold.qc:1714
float VR_Embed_Try (float xHand, int m, float xModel, glm::vec3 xAt, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_Try, 3);
	const Ent self = game::self ();
	float t10 = F(77536); // (read before written on a path: the VM's slot)
	float wid, flags, other, helping, ternary_77514, stuck, t0, t1, t9, t12, t20, t29, t30, t32, t36, t38, t39, t41;
	int ternary, inst, w;
	glm::vec3 v6;
	bool t28;
	// if(m.vr_gib || m.modelindex != xModel || m.model == string_null || VRIsHandWeaponless(self, xHand))
	t0 = E(m)->vr_gib;
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(m)->modelindex != xModel;
	}
	if (((t0 || t1) || QCPP_SEQ(E(m)->model, G->string_null)) || ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f)
	{
		// VR_Embed_Say(sprintf("NOT STUCK: %s", VRIsHandWeaponless(self, xHand) ? "the hand holds nothing now" : "the blow gibbed it or took its model"));
		if ((((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f) != 0.0f)
		{
			ternary = QSTR(58393, "the hand holds nothing now");
		}
		else
		{
			ternary = QSTR(58394, "the blow gibbed it or took its model");
		}
		qc::VR_Embed_Say(QI(QBUILTINF(qb::sprintf, QSTR(58392, "NOT STUCK: %s"), ternary)));
		// return 0;
		return 0.0f;
	}
	// if(VR_MaterialOf(m) == VR_MAT_WOOD && !VR_Embed_PropHost(m))
	t9 = qc::VR_MaterialOf(m) == 4.0f;
	if (QI(t9))
	{
		t10 = !qc::VR_Embed_PropHost(m);
	}
	if (t9 && t10)
	{
		// VR_Embed_Say("NOT STUCK: the blow broke the crate, or it was taken up"); // (a crate's blow is dealt before: VR_Crate_Break)
		qc::VR_Embed_Say(QSTR(58395, "NOT STUCK: the blow broke the crate, or it was taken up"));
		// return 0;
		return 0.0f;
	}
	// if(m.vr_stick_cutat > 0 && time - m.vr_stick_cutat <= max(0, cvar_hget(cvarh_vr_embed_touch_wait)) + 0.05)
	t9 = E(m)->vr_stick_cutat > 0.0f;
	if (QI(t9))
	{
		t10 = G->time - E(m)->vr_stick_cutat;
		t12 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_touch_wait)) + 0.0500000007f;
		t10 = t10 <= t12;
	}
	if (t9 && t10)
	{
		// VR_Embed_Say("NOT STUCK: the blow cut a part off, it went through");
		qc::VR_Embed_Say(QSTR(58396, "NOT STUCK: the blow cut a part off, it went through"));
		// return 0;
		return 0.0f;
	}
	// if(VR_AxeStick_BoneCut(m, ragdolllimb(m, xAt)))
	QBUILTIN(qb::ragdolllimb, m, xAt);
	t9 = qc::VR_AxeStick_BoneCut(m, F(OFS_RETURN)) != 0.0f;
	if (QI(t9))
	{
		// VR_Embed_Say(sprintf("NOT STUCK: the part it went into is cut off (bone %g)", ragdolllimb(m, xAt)));
		QBUILTIN(qb::ragdolllimb, m, xAt);
		qc::VR_Embed_Say(QI(QBUILTINF(qb::sprintf, QSTR(58397, "NOT STUCK: the part it went into is cut off (bone %g)"), F(OFS_RETURN))));
		// return 0;
		return 0.0f;
	}
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float flags = VRGetEntWeaponFlags(self, xHand);
	flags = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// entity inst = VRGetEntWeaponInst(self, xHand);
	inst = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float helping = VR_HandGrabUtil_IsHandGrabbing(self, other) && VR_Hand_Free(self, other, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED) &&
	t28 = !(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_);
	t29 = !t28;
	t32 = ((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (other != G->cVR_OffHand)) + (t29 * (other == G->cVR_OffHand));
	if (t32 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Hand_Free(G->self.ofs (), other, 12.0f);
	}
	t20 = t32 && F(OFS_RETURN);
	if (QI(t20))
	{
		// VRIsHandWeaponless(self, other) && (VRGet2HAiming(self) || weaponanygrip(self, other) != 0);
		t28 = ((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) == 0.0f;
	}
	t20 = t20 && t28;
	if (QI(t20))
	{
		t29 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
		t30 = t29 != 0.0f;
		if (!QI(t30))
		{
			t30 = QBUILTINF(qb::weaponanygrip, G->self, other) != 0.0f;
		}
		t29 = t29 || t30;
	}
	helping = t20 && t29;
	// if(VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_embed_arm) == 0)
	t20 = qc::VR_FlatPlay(G->self.ofs ());
	t29 = t20 != 0.0f;
	if (QI(t29))
	{
		t29 = qbi::cvar_hget(G->cvarh_vr_flat_embed_arm) == 0.0f;
	}
	if (t20 && t29)
	{
		// helping = FALSE;
		helping = G->cVR_OffHand;
	}
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t20 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t20))
	{
		// VR_HandGrabUtil_IsHandGrabbing(self, other), VR_Hand_Free(self, other, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED), VRIsHandWeaponless(self, other),
		t39 = ((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (other != G->cVR_OffHand)) + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (other == G->cVR_OffHand));
		t20 = qc::VR_Hand_Free(G->self.ofs (), other, 12.0f);
		t36 = ((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) == 0.0f;
		// VRGet2HAiming(self), weaponanygrip(self, other), VR_Hand_Kind(self, other)));
		t38 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
		QBUILTIN(qb::weaponanygrip, G->self, other);
		t41 = F(OFS_RETURN);
		if (other == G->cVR_OffHand)
		{
			ternary_77514 = self->vr_hold_kind_off;
		}
		else
		{
			ternary_77514 = self->vr_hold_kind_main;
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58398, "embedhold: the other hand helps %g (grabbing %g, free %g, we..."), helping, t39, t20, t36, t38, t41, ternary_77514));
	}
	// entity w = CreateThrownWeapon(self, wid, flags - (flags & QVR_WPNFLAG_SAW_STATE), inst, VRGetHandPos(xHand), VRGetHandRot(xHand),
	v6 = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
	// '0 0 0', '0 0 0', FALSE, FALSE, 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	// (QVR_WPNFLAG_SAW_STATE and QVR_WPNFLAG_FOREGRIP_CARRIED are the hand's, not the gun's: the latter is vr_hold_offgrip below)
	w = QCALLI(qc::CreateThrownWeapon, G->self, wid, flags - (float)((int)flags & ((int)G->IID_EMPATHY_SHIELDS_ | foregripCarried)), inst, v6, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand)), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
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
	F(OFS_RETURN) = qc::VR_Throw_DmgSpeed();
	Ent (w).set (&qfields::throwdmgspeed, F(OFS_RETURN));
	// vr_embed_stabbing = TRUE;
	G->vr_embed_stabbing = G->TRUE_;
	// float stuck = embedstick(w, m, xAt, xVel, xHand);
	stuck = QBUILTINF(qb::embedstick, w, m, xAt, xVel, xHand);
	// vr_embed_stabbing = FALSE;
	G->vr_embed_stabbing = G->cVR_OffHand;
	// if(stuck <= 0)
	if (stuck <= 0.0f)
	{
		// vr_embed_gap = w.vr_stick_depth;
		G->vr_embed_gap = E(w)->vr_stick_depth;
		// remove(w); // (the weapon's record is the hand's still)
		QBUILTIN(qb::remove, w);
		// return stuck;
		return stuck;
	}
	// if(VR_AxeStick_BoneCut(m, w.vr_stick_bone))
	t20 = qc::VR_AxeStick_BoneCut(m, E(w)->vr_stick_bone) != 0.0f;
	if (QI(t20))
	{
		// VR_Embed_Say(sprintf("NOT STUCK: the part it went into is cut off (bone %g)", w.vr_stick_bone));
		qc::VR_Embed_Say(QI(QBUILTINF(qb::sprintf, QSTR(58397, "NOT STUCK: the part it went into is cut off (bone %g)"), E(w)->vr_stick_bone)));
		// remove(w);
		QBUILTIN(qb::remove, w);
		// return 0;
		return 0.0f;
	}
	// if(!helping && VR_Embed_FlatOtherCanJoin(w, self, other))
	if (!helping && qc::VR_Embed_FlatOtherCanJoin(w, G->self.ofs (), other))
	{
		// helping = TRUE;
		helping = G->TRUE_;
	}
	// VRSetHandEmpty(self, xHand);
	qc::VRSetHandEmpty(G->self.ofs (), xHand);
	// VRHandStopFiring(self, xHand);
	qc::VRHandStopFiring(G->self.ofs (), xHand);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor(xHand);
	// VR_Embed_TakeHand(w, self, xHand);
	qc::VR_Embed_TakeHand(w, G->self.ofs (), xHand);
	if ((int)flags & foregripCarried)
		Ent (w).set (&qfields::vr_hold_offgrip, (float)((int)E(w)->vr_hold_offgrip | (int)qc::VR_Embed_Bit(xHand)));
	// if(helping)
	if (helping != 0.0f)
	{
		// VR_Embed_TakeHand(w, self, other);
		qc::VR_Embed_TakeHand(w, G->self.ofs (), other);
	}
	// VR_Embed_Stagger(w, m, xVel, vlen(xVel) / VRMetersToUnits());
	t20 = qbi::vlen(xVel);
	t20 = t20 / qc::VRMetersToUnits();
	qc::VR_Embed_Stagger(w, m, xVel, t20);
	// return 1;
	return 1.0f;
}

// vr_embedhold.qc:1802
void VR_Embed_BlowsDone (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_BlowsDone, 4);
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
	t0 = qc::VR_Embed_Try(xHand, m, G->vr_embed_hostmodel, G->vr_embed_at, G->vr_embed_vel) < 0.0f;
	if (QI(t0))
	{
		// float until = time + max(0, cvar_hget(cvarh_vr_embed_touch_wait));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_touch_wait);
		until = G->time + qbi::max_(0.0f, F(OFS_RETURN));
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
	const FnFrame frame (fnum::VR_Embed_WaitFrame, 3);
	const Ent self = game::self ();
	float t1 = F(83407); // (read before written on a path: the VM's slot)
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
	t0 = qbi::cvar_hget(G->cvarh_vr_embed) != 0.0f;
	if (QI(t0))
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
		t0 = qc::VR_Embed_Try(xHand, m, ternary_77504, ternary_77505, ternary_77508);
		ternary_77511 = t0;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	r = ternary_77511;
	// if(r < 0 && time < (main ? self.vr_embed_waitto_main : self.vr_embed_waitto_off))
	t0 = r < 0.0f;
	if (QI(t0))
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
		t0 = 0.00999999978f * qc::VRMetersToUnits();
		cmOff = G->vr_embed_gap / t0;
		// VR_Embed_Say(sprintf("blow at %s NOT STUCK: the blade never touched its model: %.1f cm off, most %.1f", m.classname, cmOff, cvar_hget(cvarh_vr_embed_touch)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_touch);
		qc::VR_Embed_Say(QI(QBUILTINF(qb::sprintf, QSTR(58399, "blow at %s NOT STUCK: the blade never touched its model: %.1..."), E(m)->classname.bits (), cmOff, F(OFS_RETURN))));
		// if(cvar_hget(cvarh_vr_debug_axestick))
		t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("embedhold: blow at %s not stuck: the blade %.1f cm off its model\n", m.classname, cmOff));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58400, "embedhold: blow at %s not stuck: the blade %.1f cm off its m..."), E(m)->classname.bits (), cmOff));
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
void VR_Embed_LevelEnd (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Embed_LevelEnd, 1);
	float ternary, ternary_77505;
	int o, ternary_77502, ternary_77503, n, ternary_77506, ternary_77507, was;
	// entity o = VR_Hand_Kind(p, cVR_OffHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_OffHand) : world;
	if (I(617))
	{
		ternary = E(p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(p)->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		if (I(617))
		{
			ternary_77502 = E(p)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77502 = E(p)->vr_hold_ent_main.ofs ();
		}
		ternary_77503 = ternary_77502;
	}
	else
	{
		ternary_77503 = G->world.ofs ();
	}
	o = ternary_77503;
	// entity n = VR_Hand_Kind(p, cVR_MainHand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(p, cVR_MainHand) : world;
	if (I(616))
	{
		ternary_77505 = E(p)->vr_hold_kind_off;
	}
	else
	{
		ternary_77505 = E(p)->vr_hold_kind_main;
	}
	if (ternary_77505 == G->IID_WETSUIT_)
	{
		if (I(616))
		{
			ternary_77506 = E(p)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77506 = E(p)->vr_hold_ent_main.ofs ();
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
		qc::VR_Embed_Free(n, QSTR(58401, "the level ends"));
	}
	// if(o != world && o != n)
	if ((o != G->world.ofs ()) && (o != n))
	{
		// VR_Embed_Free(o, "the level ends");
		qc::VR_Embed_Free(o, QSTR(58401, "the level ends"));
	}
	// self = was;
	G->self = Ent (was);
	// VR_Skewer_AllOff(p);
	qc::VR_Skewer_AllOff(p);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Embed_PropHost ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_PropHost (I(OFS_PARM0));
}
void VR_Embed_InProp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_InProp (I(OFS_PARM0));
}
void VR_Embed_Bit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_Bit (F(OFS_PARM0));
}
void VR_Embed_Held ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_Held (I(OFS_PARM0));
}
void VR_Embed_HeldBy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_HeldBy (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Embed_HandMayStrike ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_HandMayStrike (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Embed_HandPos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Embed_HandPos (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_Embed_FlatFire ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_FlatFire (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Embed_FlatPull ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_FlatPull (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Embed_FlatGap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_FlatGap (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), QV(OFS_PARM4));
}
void VR_Embed_SetG0 ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_SetG0 (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Embed_Haptic ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_Haptic (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Embed_TakeHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_TakeHand (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Embed_FireMargin ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_FireMargin (I(OFS_PARM0));
}
void VR_Embed_DropHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_DropHand (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Embed_DropHands ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_DropHands (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Embed_Free ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_Free (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Embed_Grip ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_Grip (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Embed_HandOpen ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_HandOpen (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Embed_HandFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_HandFrame (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Embed_Say ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_Say (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Embed_Why ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Embed_Why (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
}
void VR_Embed_Stick ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_Stick (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Embed_Rate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_Rate (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Embed_InShare ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_InShare (I(OFS_PARM0));
}
void VR_Embed_Skewer ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_Skewer (I(OFS_PARM0));
}
void VR_Embed_Light ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_Light (I(OFS_PARM0));
}
void VR_Embed_DepthShare ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_DepthShare (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Embed_Stagger ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_Stagger (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Embed_Spring ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_Spring (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_Embed_PropSpring ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_PropSpring (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_Embed_Drag ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_Drag (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), QV(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Embed_TetherShare ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_TetherShare (I(OFS_PARM0));
}
void VR_Embed_SlideFlesh ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_SlideFlesh (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Embed_Brake ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_Brake (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Embed_FlatGoingAway ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_FlatGoingAway (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Embed_HostYields ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_HostYields (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Embed_FlatArmGaps ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_FlatArmGaps (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Embed_CanTwoHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_CanTwoHand (I(OFS_PARM0));
}
void VR_Embed_FlatOtherCanJoin ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_FlatOtherCanJoin (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Embed_FlatArm ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_FlatArm (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), QV(OFS_PARM3));
}
void VR_Embed_HoldThink ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_HoldThink ();
}
void VR_Embed_Derive ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_Derive (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Embed_StabWhy ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Embed_StabWhy (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
}
void VR_Embed_Blow ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_Blow (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
	QCPP_DONEG();
}
void VR_Embed_Try ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Embed_Try (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4));
}
void VR_Embed_BlowsDone ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_BlowsDone (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Embed_WaitFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_WaitFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Embed_LevelEnd ()
{
	float *const qg = qcvm->globals;
	qc::VR_Embed_LevelEnd (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
