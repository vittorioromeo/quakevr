// vr_melee_params.cpp -- the game code of QuakeC's vr_melee_params.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_melee.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_melee_params.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_axestick.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Melee_HoldsWeapon = 1130;
constexpr int VR_Melee_PommelWait = 1131;
constexpr int VR_Melee_Strikes = 1132;
constexpr int VR_Blow = 1133;
constexpr int VR_Melee_MinSpeed = 1134;
constexpr int VR_Weight_HeldMass = 1135;
constexpr int VR_Melee_RagdollPush = 1136;
constexpr int VR_Weight_MeleeMult = 1137;
constexpr int VR_Weight_Leniency = 1138;
constexpr int VR_Heavy_TwoHanded = 1139;
constexpr int VR_Heavy_SpeedFactor = 1140;
constexpr int VR_Weight_MeleeCurve = 1141;
constexpr int VR_Melee_MinSpeedOf = 1142;
constexpr int VR_Melee_Thing = 1143;
constexpr int VR_Melee_ClubOf = 1144;
constexpr int VR_Melee_HelpGrip = 1145;
constexpr int VR_Melee_NearBack = 1146;
constexpr int VR_Melee_ShapeOf = 1147;
constexpr int VR_Melee_NearBackOf = 1148;
constexpr int VR_Melee_HeadOf = 1149;
constexpr int VR_Melee_FreeLine = 1150;
constexpr int VR_Melee_BendLine = 1151;
constexpr int VR_Melee_ModelY = 1152;
constexpr int VR_Melee_Line = 1153;
constexpr int VR_Melee_Layout = 1154;
constexpr int VR_Blade_KindFrom = 1155;
constexpr int VR_Blade_From = 1156;
constexpr int VR_Blade_Along = 1157;
constexpr int VR_Blade_OnEdge = 1158;
constexpr int VR_Blade_EdgePoint = 1159;
constexpr int VR_Melee_PartAt = 1160;
constexpr int VR_Corpse_StrikeAlong = 1161;
constexpr int VR_Corpse_StrikeLine = 1162;
constexpr int VR_Melee_FreeLayout = 1163;
constexpr int VR_Melee_LayoutFrom = 1164;
constexpr int VR_Melee_PoleLayout = 1165;
constexpr int VR_Melee_LayoutOf = 1166;
constexpr int VR_Melee_At = 1167;
constexpr int VR_Blow_ToPlaySpace = 1168;
constexpr int VR_Blow_ToWorld = 1169;
constexpr int VR_Blow_Facing = 1170;
constexpr int VR_Melee_Palm = 1171;
constexpr int VR_Melee_HoldsTorch = 1172;
constexpr int VR_Melee_ClosedFist = 1173;
constexpr int VR_Melee_BodyCarries = 1174;
constexpr int VR_Melee_OpenHand = 1175;
constexpr int VR_Melee_ArmOut = 1176;
constexpr int VR_Melee_HandUnderwater = 1177;
constexpr int VR_Melee_Slaps = 1178;
constexpr int VR_Melee_Event = 1179;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blunt {54405}; // ", blunt"
constexpr game::StrImm butt_x {54362}; // "butt_x"
constexpr game::StrImm butt_y {54363}; // "butt_y"
constexpr game::StrImm butt_z {54364}; // "butt_z"
constexpr game::StrImm corpse_strike_s_with_s_2f {54404}; // "corpse strike: %s with %s (%.2f of the way from the handl..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm mass {54238}; // "mass"
constexpr game::StrImm melee_debug_hand_g_open_1f {54418}; // "melee debug: hand %g open, %.1f m/s, across %.2f out %.2f\n"
constexpr game::StrImm melee_dmg {54355}; // "melee_dmg"
constexpr game::StrImm melee_event {54419}; // "melee event: "
constexpr game::StrImm melee_push_s_s_body_0f {54354}; // "melee push: %s's body (%.0f kg) struck at %.1f m/s by %.1..."
constexpr game::StrImm melee_push_s_s_ragdoll_struck {54353}; // "melee push: %s's ragdoll struck at %.1f m/s by %.1f kg (b..."
constexpr game::StrImm mid_blade {54375}; // "mid-blade"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm the_bar {54389}; // "the bar"
constexpr game::StrImm the_bar_s_root {54388}; // "the bar's root"
constexpr game::StrImm the_bar_s_tip {54390}; // "the bar's tip"
constexpr game::StrImm the_barrel {54397}; // "the barrel"
constexpr game::StrImm the_blade {54378}; // "the blade"
constexpr game::StrImm the_blade_s_root {54373}; // "the blade's root"
constexpr game::StrImm the_butt {54396}; // "the butt"
constexpr game::StrImm the_chisel_end {54391}; // "the chisel end"
constexpr game::StrImm the_club_s_end {54384}; // "the club's end"
constexpr game::StrImm the_engine {54207}; // "the engine"
constexpr game::StrImm the_fist {54368}; // "the fist"
constexpr game::StrImm the_grip {54387}; // "the grip"
constexpr game::StrImm the_guard {54372}; // "the guard"
constexpr game::StrImm the_handle {54382}; // "the handle"
constexpr game::StrImm the_handle_s_end {54381}; // "the handle's end"
constexpr game::StrImm the_head {54383}; // "the head"
constexpr game::StrImm the_head_s_top {54385}; // "the head's top"
constexpr game::StrImm the_hilt {54371}; // "the hilt"
constexpr game::StrImm the_hook {54395}; // "the hook"
constexpr game::StrImm the_knuckles {54369}; // "the knuckles"
constexpr game::StrImm the_muzzle {54398}; // "the muzzle"
constexpr game::StrImm the_pommel {54370}; // "the pommel"
constexpr game::StrImm the_rear_handle {54386}; // "the rear handle"
constexpr game::StrImm the_shaft {54413}; // "the shaft"
constexpr game::StrImm the_tip {54380}; // "the tip"
constexpr game::StrImm tip_x {54359}; // "tip_x"
constexpr game::StrImm tip_y {54360}; // "tip_y"
constexpr game::StrImm tip_z {54361}; // "tip_z"
constexpr game::StrImm vr_blow {54352}; // "vr_blow"
constexpr game::StrImm w_mass {54222}; // "w_mass"
constexpr game::StrImm w_meleecurve {54358}; // "w_meleecurve"
constexpr game::StrImm w_meleedmg {54356}; // "w_meleedmg"
constexpr game::StrImm w_meleemin {54357}; // "w_meleemin"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;

// bayonet7b: thing `xThing` of player `p`'s hand `xHand` a blade carried in it (VR_Melee_Thing's sword with no weapon in
// the hand: the loose bayonet), whose line is the carried thing's, as a club's.
bool carriedBlade (Ent p, float xHand, float xThing)
{
	QCPP_VM ();
	return xThing == 1.0f && (xHand == qk::cVR_OffHand ? E (p)->weapon2 : E (p)->weapon) == 0.0f;
}
} // namespace

namespace qc
{


// vr_melee_params.qc:162
float VR_Melee_HoldsWeapon (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HoldsWeapon);
	return (xThing == qk::VR_MTHING_SWORD) || (xThing == qk::VR_MTHING_AXE) || (xThing == qk::VR_MTHING_GUN) ||
	       (xThing == qk::VR_MTHING_CLUB) || (xThing == qk::VR_MTHING_SAW) || (xThing == qk::VR_MTHING_CROWBAR);
}

// vr_melee_params.qc:181
float VR_Melee_PommelWait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_PommelWait);
	F (OFS_PARM0) = G->cvarh_vr_melee_pommel_wait;
	QCPP_BUILTIN (112149, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (112152, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_melee_params.qc:191
float VR_Melee_Strikes (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Strikes);
	return (xKind == qk::VR_MPT_EDGE) || (xKind == qk::VR_MPT_FIST) || (xKind == qk::VR_MPT_BLUNT);
}

// vr_melee_params.qc:381
Ent VR_Blow (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blow);
	int b, ternary;
	if (xHand == qc::VR_HAND_FOOT)
	{
		// kickmelee2: the kick's foot, its own blow (VR_FlatKick_Melee sets it as an unarmed blunt blow before its hit).
		b = self->vr_blow_foot.ofs ();
		if (b == G->world.ofs () || QCPP_SNE (E (b)->classname, qstr::vr_blow) || E (b)->owner != self)
		{
			b = bi::spawn ().ofs ();
			Ent (b).set (&qfields::classname, qstr::vr_blow);
			Ent (b).set (&qfields::owner, self);
			self.set (&qfields::vr_blow_foot, Ent (b));
		}
		return Ent (b);
	}
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->vr_blow_off.ofs ();
	}
	else
	{
		ternary = self->vr_blow_main.ofs ();
	}
	b = ternary;
	if ((b == G->world.ofs ()) || QCPP_SNE (E (b)->classname, qstr::vr_blow) || (E (b)->owner != self))
	{
		b = bi::spawn ().ofs ();
		Ent (b).set (&qfields::classname, qstr::vr_blow);
		Ent (b).set (&qfields::owner, self);
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::vr_blow_off, Ent (b));
			return Ent (b);
		}
		self.set (&qfields::vr_blow_main, Ent (b));
	}
	return Ent (b);
}

// kickmelee2: VRGetHandVel(xHand) for a blow's hand (m/s): the hand's, or the kick's foot's (its blow's way times its speed).
glm::vec3 VR_BlowHandVel (Ent self, float xHand)
{
	QCPP_VM ();
	if (xHand == qc::VR_HAND_FOOT)
	{
		const int b = qc::VR_Blow (self, xHand).ofs ();
		return E (b)->mh_c_dir * E (b)->mh_speed;
	}
	return (self->handvel * float (xHand != qk::cVR_OffHand)) + (self->offhandvel * float (xHand == qk::cVR_OffHand));
}

// vr_melee_params.qc:402
float VR_Melee_MinSpeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_MinSpeed);
	F (OFS_PARM0) = G->cvarh_vr_melee_speed;
	QCPP_BUILTIN (112191, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.5f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (112194, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_melee_params.qc:410
float VR_Weight_HeldMass (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weight_HeldMass);
	int c = qc::VR_Carry_Held (p, xHand).ofs ();
	if (c != G->world.ofs ())
	{
		return bi::propvalue (Ent (c), qstr::mass);
	}
	float t8 = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	return bi::weaponvalue (Str (QI (qc::WeaponIdToModel (t8,
	                                                      (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                                          (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)))
	                                     .bits ())),
	                        qstr::w_mass);
}

// vr_melee_params.qc:429
float VR_Melee_RagdollPush (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_RagdollPush);
	float speed, held;
	if ((!(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT)) || (G->hit_kind != qk::QVR_HITKIND_MELEE) ||
	    (G->hit_hand < 0.0f) || qveq (G->hit_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return 0.0f;
	}
	float rag = bi::isragdoll (targ);
	if (!rag && (E (targ)->health > 0.0f) && !E (targ)->vr_corpse)
	{
		return 0.0f;
	}
	{
		const SelfScope selfScope (attacker);
		int b = qc::VR_Blow (game::self (), G->hit_hand).ofs ();
		// m/s
		speed = E (b)->mh_dmgspeed > 0.0f ? E (b)->mh_dmgspeed : E (b)->mh_speed;
		held = qbi::max_ (0.0f, qc::VR_Weight_HeldMass (attacker, G->hit_hand));
	}
	float mass = held > 0.0f ? held + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_box3d_weapon_arm_mass))
	                         : qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_box3d_hand_mass));
	float bounce = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_ragdoll_bounce)));
	float most = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_ragdoll_most));
	glm::vec3 dir = qbi::normalize (G->hit_dir);
	float m2u = qc::VRMetersToUnits ();
	if (rag != 0.0f)
	{
		glm::vec3 at = qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f)) ? G->hit_pos : E (targ)->origin;
		bi::physicspush (targ, at, (dir * speed) * m2u, mass, bounce, most);
		if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::melee_push_s_s_ragdoll_struck, E (targ)->classname.bits (), speed, mass, bounce, most));
		}
		return 1.0f;
	}
	float body = qbi::max_ (1.0f, qc::VR_Grapple_MonsterMass (targ));
	float dv = (((1.0f + bounce) * speed) * mass) / (mass + body);
	if (most > 0.0f)
	{
		dv = qbi::min_ (dv, most);
	}
	targ.set (&qfields::velocity, E (targ)->velocity + ((dir * dv) * m2u));
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::melee_push_s_s_body_0f, E (targ)->classname.bits (), body, speed, mass, dv));
	}
	return 1.0f;
}

// vr_melee_params.qc:478
float VR_Weight_MeleeMult (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weight_MeleeMult);
	int c = qc::VR_Carry_Held (p, xHand).ofs ();
	if (c != G->world.ofs ())
	{
		float t0 = bi::propvalue (Ent (c), qstr::melee_dmg);
		return t0 * bi::weightdamage (bi::propvalue (Ent (c), qstr::mass));
	}
	float t6 = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	int model = qc::WeaponIdToModel (t6,
	                                 (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                     (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)))
	                .id ();
	t6 = bi::weaponvalue (Str (model), qstr::w_meleedmg);
	return t6 * bi::weightdamage (bi::weaponvalue (Str (model), qstr::w_mass));
}

// vr_melee_params.qc:491
float VR_Weight_Leniency (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weight_Leniency);
	float own = 1.0f;
	int t90 = qc::VR_Carry_Held (p, xHand).ofs ();
	if (t90 == G->world.ofs ())
	{
		float t8 = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
		own = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (t8,
		                                                     (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
		                                                         (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)))
		                                    .bits ())),
		                       qstr::w_meleemin);
		if (own <= 0.0f)
		{
			// (no such weapon: the empty hand's)
			own = 1.0f;
		}
	}
	return bi::weightleniency (qc::VR_Weight_HeldMass (p, xHand)) * own;
}

// vr_melee_params.qc:507
float VR_Heavy_TwoHanded (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Heavy_TwoHanded);
	float t4 = F (77505); // (read before written on a path: the VM's slot)
	float t3 = !(!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)));
	if (!QI (t3))
	{
		int t90 = qc::VR_Carry_Held (p, xHand).ofs ();
		t4 = t90 != G->world.ofs ();
	}
	if (t3 || t4)
	{
		return 0.0f;
	}
	float t11 = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	return bi::weaponheft (Str (QI (qc::WeaponIdToModel (t11,
	                                                     (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                                         (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)))
	                                    .bits ())));
}

// vr_melee_params.qc:518
float VR_Heavy_SpeedFactor (float xHeavy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Heavy_SpeedFactor);
	return 1.0f +
	       ((qbi::min_ (1.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_heavy_melee_2h))) - 1.0f) * xHeavy);
}

// vr_melee_params.qc:525
float VR_Weight_MeleeCurve (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weight_MeleeCurve);
	int t90 = qc::VR_Carry_Held (p, xHand).ofs ();
	if (t90 != G->world.ofs ())
	{
		return 1.0f;
	}
	float t8 = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	float own = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (t8,
	                                                           (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                                               (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)))
	                                          .bits ())),
	                             qstr::w_meleecurve);
	if (own > 0.0f)
	{
		return own;
	}
	return 1.0f;
}

// vr_melee_params.qc:536
float VR_Melee_MinSpeedOf (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_MinSpeedOf);
	float t1 = qc::VR_Melee_MinSpeed ();
	return t1 * (E (b)->mh_lenient > 0.0f ? E (b)->mh_lenient : 1.0f);
}

// vr_melee_params.qc:542
float VR_Melee_Thing (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Thing);
	float t11 = F (77514); // (read before written on a path: the VM's slot)
	if (qc::VR_Hand_HeldOff (p, xHand) != 0.0f)
	{
		return qk::VR_MTHING_NONE;
	}
	float wid = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	if (wid == WID_FIST)
	{
		I (OFS_RETURN) = qc::VR_Melee_ClubOf (p, xHand).ofs ();
		if (I (OFS_RETURN) != G->world.ofs ())
		{
			// bayonet7b (his flat note vrtesthall_2026-12-04_10-38-30: a stab "registered as a punch"): a carried thing with
			// a blade (the loose bayonet: axestick::bladeHow, as VR_Embed_Blow's bladeProp) is a blade: its point stabs,
			// its edge slashes, as the dagger's (the parts, the kind, the cuts); its line stays the carried thing's
			// (VR_Melee_Line: a sword with no weapon in the hand), its damage the carried thing's (W_FistMelee).
			// vrblade (his "Yes, do VR too", 2026-12-04): VR too. Its pommel's touch never reads as a stab there
			// (VR_Melee_Decide: carriedBladeVR), its VR stab's damage W_FistMelee's vr_melee_carried_blade_stab (test 56, 92).
			if (qvr::axestick::bladeHow (Ent (I (OFS_RETURN)).ed ()) > 0)
				return 1.0f; // VR_MTHING_SWORD
			return qk::VR_MTHING_CLUB;
		}
		float t7 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		if (t7 != 0.0f)
		{
			t11 = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
			t11 = !(((E (p)->weapon * (t11 != 0.0f)) + (E (p)->weapon2 * (t11 == 0.0f))) == 0.0f);
		}
		if (t7 && t11)
		{
			return qk::VR_MTHING_NONE;
		}
		return qk::VR_MTHING_FIST;
	}
	if (wid == WID_SWORD)
	{
		float t18 = qc::VR_ADMelee_Flail (qc::VR_ADMelee_Kind (
		    (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand))));
		if (t18 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
		}
		if (t18 && F (OFS_RETURN))
		{
			return qk::VR_MTHING_NONE;
		}
		if (qc::VR_ADMelee_Blunt (qc::VR_ADMelee_Kind ((E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
		                                               (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)))) != 0.0f)
		{
			return qk::VR_MTHING_AXE;
		}
		return qk::VR_MTHING_SWORD;
	}
	if (wid == WID_CROWBAR)
	{
		return qk::VR_MTHING_CROWBAR;
	}
	// if(wid == WID_AXE || wid == WID_MJOLNIR || wid == WID_SUPERAXE)
	if ((wid == WID_AXE) || (wid == WID_MJOLNIR) || (wid == 18.0f))
	{
		return qk::VR_MTHING_AXE;
	}
	if (wid == WID_CHAINSAW)
	{
		return qk::VR_MTHING_SAW;
	}
	// (the bayonet, a dagger put on as one: daggerattach)
	if (qc::VR_Attach_Strikes (qc::VR_Attach_Hand (p, xHand)) != 0.0f)
	{
		return qk::VR_MTHING_SWORD;
	}
	return qk::VR_MTHING_GUN;
}

// vr_melee_params.qc:605
Ent VR_Melee_ClubOf (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ClubOf);
	int c = qc::VR_Carry_Held (p, xHand).ofs ();
	if ((c == G->world.ofs ()) || (E (c)->carry_player != p) || E (c)->carry_2h)
	{
		return G->world;
	}
	G->vr_mclub_tip.x = bi::propvalue (Ent (c), qstr::tip_x);
	G->vr_mclub_tip.y = bi::propvalue (Ent (c), qstr::tip_y);
	G->vr_mclub_tip.z = bi::propvalue (Ent (c), qstr::tip_z);
	if (qveq (G->vr_mclub_tip, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return G->world;
	}
	G->vr_mclub_butt.x = bi::propvalue (Ent (c), qstr::butt_x);
	G->vr_mclub_butt.y = bi::propvalue (Ent (c), qstr::butt_y);
	G->vr_mclub_butt.z = bi::propvalue (Ent (c), qstr::butt_z);
	return Ent (c);
}

// vr_melee_params.qc:628
glm::vec3 VR_Melee_HelpGrip (Ent p, float xHelper)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HelpGrip);
	glm::vec3 h = (E (p)->handpos * float (xHelper != 0.0f)) + (E (p)->offhandpos * float (xHelper == 0.0f));
	float holder = (0.0f * (xHelper != 0.0f)) + (xHelper == 0.0f);
	glm::vec3 best = h;
	float bestD = 24.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		glm::vec3 at = bi::weaponhotspot (p, holder, i);
		if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)) && qbi::vlen (at - h) < bestD)
		{
			bestD = qbi::vlen (at - h);
			best = at;
		}
		i = i + 1.0f;
	}
	return best;
}

// vr_melee_params.qc:649
float VR_Melee_NearBack (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_NearBack);
	if (xThing == qk::VR_MTHING_SWORD)
	{
		// the hand closes just under the guard; the grip and the pommel below it
		return 0.300000012f;
	}
	if (xThing == qk::VR_MTHING_AXE)
	{
		// the handle's end, below the hand
		return 0.25f;
	}
	if (xThing == qk::VR_MTHING_SAW)
	{
		// the rear handle's back (the model's origin is the handle's bar)
		return 0.100000001f;
	}
	if (xThing == qk::VR_MTHING_CROWBAR)
	{
		// the chisel's tip, below the tape (both hands' room)
		return qk::VR_CROWBAR_NEAR;
	}
	// a gun: the butt behind the grip
	return 0.300000012f;
}

// vr_melee_params.qc:684
void VR_Melee_ShapeOf (Ent p, float xHand, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ShapeOf);
	G->vr_mline_slot = -1.0f;
	G->vr_mline_shape = glm::vec3 (-1.0f, 1.0f, 0.0f);
	G->vr_mline_from = glm::vec3 (-1.0f, 0.0f, 0.0f);
	G->vr_mline_tipofs = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_mline_org = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (xThing == qk::VR_MTHING_FIST)
	{
		// (its blow line's width: vr_melee_fist_width)
		G->vr_mline_shape.y = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_fist_width));
		return;
	}
	if ((xThing == qk::VR_MTHING_NONE) || (xThing == qk::VR_MTHING_CLUB) || carriedBlade (p, xHand, xThing))
	{
		return;
	}
	glm::vec3 s = bi::weapondrawnpose (p, xHand, 7.0f);
	G->vr_mline_slot = s.x;
	if (G->vr_mline_slot >= 0.0f)
	{
		G->vr_mline_shape = bi::admeleehead (-1.0f - G->vr_mline_slot, 2.0f);
		if ((float)((int)G->vr_mline_shape.z & (int)4.0f) != 0.0f)
		{
			G->vr_mline_from = bi::admeleehead (-1.0f - G->vr_mline_slot, 3.0f);
		}
		if ((float)((int)G->vr_mline_shape.z & (int)8.0f) != 0.0f)
		{
			G->vr_mline_org = bi::admeleehead (-1.0f - G->vr_mline_slot, 4.0f);
			G->vr_mline_tipofs = bi::admeleehead (-1.0f - G->vr_mline_slot, 5.0f);
		}
	}
}

// vr_melee_params.qc:718
float VR_Melee_NearBackOf (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_NearBackOf);
	float ternary;
	if (G->vr_mline_shape.x >= 0.0f)
	{
		ternary = G->vr_mline_shape.x;
		return ternary;
	}
	ternary = qc::VR_Melee_NearBack (xThing);
	return ternary;
}

// vr_melee_params.qc:728
void VR_Melee_HeadOf (Ent p, float xHand, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HeadOf);
	G->vr_mhead_hi = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_mhead_lo = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (G->vr_mline_free != 0.0f)
	{
		return;
	}
	if ((G->vr_mline_slot >= 0.0f) && (float)((int)G->vr_mline_shape.z & (int)2.0f))
	{
		G->vr_mhead_lo = bi::admeleehead (-1.0f - G->vr_mline_slot, 0.0f);
		G->vr_mhead_hi = bi::admeleehead (-1.0f - G->vr_mline_slot, 1.0f);
		return;
	}
	if (xThing == qk::VR_MTHING_AXE)
	{
		float hk = qc::VR_ADMelee_Kind (
		    (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)));
		if (hk > 0.0f && qc::VR_ADMelee_Blunt (hk))
		{
			G->vr_mhead_lo = bi::admeleehead (hk, 0.0f);
			G->vr_mhead_hi = bi::admeleehead (hk, 1.0f);
		}
	}
}

// wpnstate2: whether the hand drives its weapon along `xAlong` (from its pommel to its point), point first: its velocity
// mostly along it at a blow's speed; once so (its blow's last line struck with the point), until it turns from it or
// slows. Its pommel leads any other blow.
float VR_Melee_ThrustsPointFirst (Ent p, float xHand, glm::vec3 xAlong)
{
	QCPP_VM ();
	constexpr float thrustSpeed = 1.5f; // m/s: a thrust's (the melee's slowest blows are about this)
	constexpr float keepSpeed = 0.75f; // m/s: and kept under it until it slows to this
	constexpr float thrustCos = 0.7f; // its way within ~45 degrees of the blade
	constexpr float keepCos = 0.3f; // and kept within ~70
	const glm::vec3 v = qc::VR_BlowHandVel (p, xHand);
	const float speed = qbi::vlen (v);
	const float len = qbi::vlen (xAlong);
	if (speed <= 0.0f || len <= 0.0f)
		return 0.0f;
	const float along = qdot (v, xAlong) / (speed * len);
	const Ent b (qc::VR_Blow (p, xHand));
	const bool was = b && E (b)->mh_free && E (b)->mh_free_tip != 0.0f && E (b)->mh_free_hs > 0.5f;
	if (speed >= thrustSpeed && along >= thrustCos)
		return 1.0f;
	return was && speed >= keepSpeed && along >= keepCos ? 1.0f : 0.0f;
}

// vr_melee_params.qc:781
float VR_Melee_FreeLine (Ent p, float xHand, float xThing, glm::vec3 xHandPos)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_FreeLine);
	if (QI (qveq (bi::weapondrawnpose (p, xHand, 2.0f), glm::vec3 (0.0f, 0.0f, 0.0f))))
	{
		return 0.0f;
	}
	glm::vec3 lg = bi::weapondrawnpose (p, xHand, 4.0f);
	glm::vec3 lt = bi::weapondrawnpose (p, xHand, 5.0f);
	bi::makevectors (
	    (E (p)->handrot * float (xHand != qk::cVR_OffHand)) + (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)));
	glm::vec3 g_ = ((xHandPos + (G->v_forward * lg.x)) + (G->v_right * lg.y)) + (G->v_up * lg.z);
	glm::vec3 t = ((xHandPos + (G->v_forward * lt.x)) + (G->v_right * lt.y)) + (G->v_up * lt.z);
	// holdpoint (his VR notes vrtesthall_2026-12-03_01-12-04 and 01-14-05: a bayonet gun carried by its pump, a two-hand
	// hotspot, struck as a plain melee hit): a striking attachment's line runs to its own tip, past the muzzle (the in-hand
	// line's VR_Attach_TipOf: its tip's offset ahead of the muzzle), not to the muzzle. Held near the muzzle (the pump) the
	// muzzle is at the hand and the blow had no blade ahead of it; held anywhere else it struck short of the bayonet.
	{
		const float attk = qc::VR_Attach_Hand (p, xHand);
		if (qc::VR_Attach_Strikes (attk) != 0.0f && qbi::vlen (t - g_) > 0.0f)
		{
			const glm::vec3 d = bi::attachinfo (qc::VR_Attach_HandModel (p, xHand), attk, 2.0f);
			if (d.x > 0.0f)
				t = t + qbi::normalize (t - g_) * d.x;
		}
	}
	float len = qbi::vlen (t - g_);
	if ((len < 2.0f) || (len > 120.0f))
	{
		return 0.0f;
	}
	G->vr_mline_back = qc::VR_Melee_NearBackOf (xThing);
	glm::vec3 e1 = g_ - ((t - g_) * G->vr_mline_back);
	glm::vec3 ax = t - e1;
	float l2 = qdot (ax, ax);
	G->vr_mline_hs = qbi::min_ (1.0f, qbi::max_ (0.0f, qdot (xHandPos - e1, ax) / l2));
	G->vr_mline_grip = e1 + (ax * G->vr_mline_hs);
	G->vr_mline_tip = G->vr_mline_hs <= 0.5f;
	// propbayonet (his VR note vrtutorial_2026-11-30_16-54-49): a gun with a bayonet or dagger on it, held anywhere, strikes
	// with its blade's end (its far end: a thrust there a stab that stays in, VR_Embed_Blow), however near that end the hand
	// holds it; its butt is its near end (a pommel's blow). Other weapons: the end further from the hand, as before.
	if (G->vr_mline_tip == 0.0f && qc::VR_Attach_Strikes (qc::VR_Attach_Hand (p, xHand)) != 0.0f)
		G->vr_mline_tip = 1.0f;
	// wpnstate2 (his VR note vrtesthall_2026-12-02_17-36-33, a sword held by its blade): a pointed blade held nearer its
	// point strikes with the end that leads the blow, by the weapon's geometry: thrust along it point first, its point
	// (a stab that stays in, VR_Embed_Blow); swung any other way, its pommel (a hilt blow), as before.
	if (G->vr_mline_tip == 0.0f && xThing == 1.0f && qc::VR_Melee_ThrustsPointFirst (p, xHand, t - e1) != 0.0f)
		G->vr_mline_tip = 1.0f;
	// (Held at its very point or past it, that end is the hand itself: the parts' places, measured from the hand to the
	// striking end (VR_Melee_FreeLayout), were divided by 0 and the weapon struck nothing.)
	constexpr float hsMost = 0.999f;
	if (G->vr_mline_tip != 0.0f && G->vr_mline_hs > hsMost)
	{
		G->vr_mline_hs = hsMost;
		G->vr_mline_grip = e1 + (ax * hsMost);
	}
	if (G->vr_mline_tip != 0.0f)
	{
		G->vr_mline_far = t;
		G->vr_mline_near = e1;
	}
	else
	{
		G->vr_mline_far = e1;
		G->vr_mline_near = t;
	}
	float t90 = qc::VRMetersToUnits ();
	G->vr_mline_gw = (qk::VR_MELEE_FREE_GRIP * t90) / qbi::sqrt (l2);
	G->vr_mline_free = 1.0f;
	return 1.0f;
}

// vr_melee_params.qc:826
void VR_Melee_BendLine (Ent p, float xHand, float xThing, glm::vec3 xLine)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_BendLine);
	glm::vec3 pn;
	float kind = xThing == qk::VR_MTHING_SWORD
	                 ? qc::VR_ADMelee_Kind ((E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                        (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)))
	                 : 0.0f;
	// (a curve or a blade start of its own: admeleebend adds them)
	if ((G->vr_mline_slot >= 0.0f) && (float)((int)G->vr_mline_shape.z & (int)5.0f))
	{
		kind = -1.0f - G->vr_mline_slot;
	}
	else
	{
		if (kind <= 0.0f)
		{
			return;
		}
		glm::vec3 curved = bi::admeleebend (kind, 0.5f);
		if (curved.z == 0.0f)
		{
			return;
		}
	}
	glm::vec3 oldF = G->v_forward;
	glm::vec3 oldR = G->v_right;
	glm::vec3 oldU = G->v_up;
	bi::makevectors (
	    (E (p)->handrot * float (xHand != qk::cVR_OffHand)) + (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)));
	float len = qbi::vlen (xLine);
	glm::vec3 a = xLine * (1.0f / qbi::max_ (0.00100000005f, len));
	glm::vec3 y = G->v_right * -1.0f;
	y = qbi::normalize (y - (a * qdot (y, a)));
	G->vr_mline_bend = kind;
	G->vr_mline_bend_y = y * len;
	// (y x a: the model's +y crossed with the line, admelee::bend's normal)
	pn.x = (y.y * a.z) - (y.z * a.y);
	pn.y = (y.z * a.x) - (y.x * a.z);
	pn.z = (y.x * a.y) - (y.y * a.x);
	G->vr_mline_bend_p = qbi::normalize (pn) * len;
	G->v_forward = oldF;
	G->v_right = oldR;
	G->v_up = oldU;
}

// vr_melee_params.qc:865
glm::vec3 VR_Melee_ModelY (Ent p, float xHand, glm::vec3 xLine)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ModelY);
	glm::vec3 oldF = G->v_forward;
	glm::vec3 oldR = G->v_right;
	glm::vec3 oldU = G->v_up;
	bi::makevectors (
	    (E (p)->handrot * float (xHand != qk::cVR_OffHand)) + (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)));
	glm::vec3 a = qbi::normalize (xLine);
	glm::vec3 y = G->v_right * -1.0f;
	y = qbi::normalize (y - (a * qdot (y, a)));
	G->v_forward = oldF;
	G->v_right = oldR;
	G->v_up = oldU;
	return y;
}

// vr_melee_params.qc:878
float VR_Melee_Line (Ent p, float xHand, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Line);
	glm::vec3 fa, fb;
	glm::vec3 h = (E (p)->handpos * float (xHand != qk::cVR_OffHand)) +
	              (E (p)->offhandpos * float (xHand == qk::cVR_OffHand));
	G->vr_mline_grip = h;
	G->vr_mline_free = 0.0f;
	G->vr_mline_bend = 0.0f;
	qc::VR_Melee_ShapeOf (p, xHand, xThing);
	if (xThing == qk::VR_MTHING_NONE)
	{
		return 0.0f;
	}
	if (xThing == qk::VR_MTHING_FIST)
	{
		glm::vec3 hr = (E (p)->handrot * float (xHand != qk::cVR_OffHand)) +
		               (E (p)->offhandrot * float (xHand == qk::cVR_OffHand));
		glm::vec3 fwd = qc::VRForwardOf (hr);
		fa.x = qbi::cvar_hget (G->cvarh_vr_melee_fist_from_x);
		fa.y = qbi::cvar_hget (G->cvarh_vr_melee_fist_from_y);
		fa.z = qbi::cvar_hget (G->cvarh_vr_melee_fist_from_z);
		fb.x = qbi::cvar_hget (G->cvarh_vr_melee_fist_to_x);
		fb.y = qbi::cvar_hget (G->cvarh_vr_melee_fist_to_y);
		fb.z = qbi::cvar_hget (G->cvarh_vr_melee_fist_to_z);
		if (xHand == qk::cVR_OffHand && qbi::cvar_hget (G->cvarh_vr_melee_fist_mirror))
		{
			fa.y = 0.0f - fa.y;
			fb.y = 0.0f - fb.y;
		}
		glm::vec3 fn = fa - ((fb - fa) * 0.25f);
		G->vr_mline_grip = h + (fwd * fa.x);
		G->vr_mline_far = h + (fwd * fb.x);
		G->vr_mline_near = h + (fwd * fn.x);
		if (((fa.y || fa.z) || fb.y) || fb.z)
		{
			glm::vec3 oldF = G->v_forward;
			glm::vec3 oldR = G->v_right;
			glm::vec3 oldU = G->v_up;
			bi::makevectors (hr);
			G->vr_mline_grip = (G->vr_mline_grip + (G->v_right * fa.y)) + (G->v_up * fa.z);
			G->vr_mline_far = (G->vr_mline_far + (G->v_right * fb.y)) + (G->v_up * fb.z);
			G->vr_mline_near = (G->vr_mline_near + (G->v_right * fn.y)) + (G->v_up * fn.z);
			G->v_forward = oldF;
			G->v_right = oldR;
			G->v_up = oldU;
		}
		return 1.0f;
	}
	if (xThing == qk::VR_MTHING_CLUB || carriedBlade (p, xHand, xThing))
	{
		int c = qc::VR_Melee_ClubOf (p, xHand).ofs ();
		if (c == G->world.ofs ())
		{
			return 0.0f;
		}
		glm::vec3 handRot = (E (p)->handrot * float (xHand != qk::cVR_OffHand)) +
		                    (E (p)->offhandrot * float (xHand == qk::cVR_OffHand));
		glm::vec3 ang = bi::carryangles (Ent (c), handRot, 0.0f);
		bi::makevectors (handRot);
		glm::vec3 org = ((h + (G->v_forward * E (c)->carry_offset.x)) + (G->v_right * E (c)->carry_offset.y)) +
		                (G->v_up * E (c)->carry_offset.z);
		G->vr_mline_far = org + bi::modelpoint (Ent (c), ang, G->vr_mclub_tip);
		G->vr_mline_near = qvne (G->vr_mclub_butt, glm::vec3 (0.0f, 0.0f, 0.0f))
		                       ? org + bi::modelpoint (Ent (c), ang, G->vr_mclub_butt)
		                       : h - ((G->vr_mline_far - h) * 0.25f);
		return 1.0f;
	}
	float t16 = E (p)->weaponflags2 * (xHand == qk::cVR_OffHand);
	float t21 = (((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) != 0.0f) *
	            (!(!(float)((int)((E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + t16) & (int)qk::VR_ATT_DAGGER)));
	if (t21 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Melee_FreeLine (p, xHand, xThing, h);
	}
	if (t21 && F (OFS_RETURN))
	{
		return 1.0f;
	}
	glm::vec3 m = xHand == qk::cVR_OffHand ? E (p)->offmuzzlepos : E (p)->muzzlepos;
	if ((qveq (m, glm::vec3 (0.0f, 0.0f, 0.0f)) || (qbi::vlen (m - h) > 80.0f)) || qbi::vlen (m - h) < 2.0f)
	{
		m = h + (qc::VRForwardOf ((E (p)->handrot * float (xHand != qk::cVR_OffHand)) +
		                          (E (p)->offhandrot * float (xHand == qk::cVR_OffHand))) *
		         8.0f);
	}
	if (qvne (G->vr_mline_org, glm::vec3 (0.0f, 0.0f, 0.0f)) || qvne (G->vr_mline_tipofs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		glm::vec3 oldF_77548 = G->v_forward;
		glm::vec3 oldR_77551 = G->v_right;
		glm::vec3 oldU_77554 = G->v_up;
		bi::makevectors ((E (p)->handrot * float (xHand != qk::cVR_OffHand)) +
		                 (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)));
		float side = xHand == qk::cVR_OffHand ? -1.0f : 1.0f;
		G->vr_mline_grip = ((h + (G->v_forward * G->vr_mline_org.x)) + (G->v_right * (G->vr_mline_org.y * side))) +
		                   (G->v_up * G->vr_mline_org.z);
		m = ((m + (G->v_forward * G->vr_mline_tipofs.x)) + (G->v_right * (G->vr_mline_tipofs.y * side))) +
		    (G->v_up * G->vr_mline_tipofs.z);
		G->v_forward = oldF_77548;
		G->v_right = oldR_77551;
		G->v_up = oldU_77554;
		if (qbi::vlen (m - G->vr_mline_grip) < 2.0f)
		{
			glm::vec3 v18 = qc::VRForwardOf ((E (p)->handrot * float (xHand != qk::cVR_OffHand)) +
			                                 (E (p)->offhandrot * float (xHand == qk::cVR_OffHand))) *
			                8.0f;
			m = G->vr_mline_grip + v18;
		}
	}
	float attk = qc::VR_Attach_Hand (p, xHand);
	if (qc::VR_Attach_Strikes (attk) != 0.0f)
	{
		G->vr_mline_grip = h;
		m = qc::VR_Attach_TipOf (p, xHand);
		glm::vec3 bb = qc::VR_Attach_HandPoint (p, xHand, attk, attk == qk::VR_ATT_DAGGER ? 3.0f : 1.0f);
		float ll = qbi::vlen (m - h);
		G->vr_mline_from.x = ll > 1.0f
		                         ? qbi::min_ (0.949999988f, qbi::max_ (0.0500000007f, qdot (bb - h, m - h) / (ll * ll)))
		                         : -1.0f;
		G->vr_mline_bend = 0.0f;
	}
	glm::vec3 a = m - G->vr_mline_grip;
	G->vr_mline_far = m;
	qc::VR_Melee_BendLine (p, xHand, xThing, a);
	float back = qc::VR_Melee_NearBackOf (xThing);
	if (xThing == qk::VR_MTHING_GUN &&
	    (((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) != 0.0f) *
	        (!(!(float)((int)((E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                          (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand))) &
	                    (int)qk::VR_ATT_DAGGER))))
	{
		// held by its pump: the stock is well behind the hand
		back = 0.800000012f;
	}
	G->vr_mline_near = G->vr_mline_grip - (a * back);
	return 1.0f;
}

// vr_melee_params.qc:1002
void VR_Melee_Layout (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Layout);
	G->vr_mpt_n = 0.0f;
	if (xThing == qk::VR_MTHING_FIST)
	{
		G->vr_mpt_f[0] = 0.0f;
		G->vr_mpt_fh[0] = 0.0f;
		G->vr_mpt_kind[0] = qk::VR_MPT_FIST;
		G->vr_mpt_name[0] = qstr::the_fist.id ();
		G->vr_mpt_n = 1.0f;
		G->vr_mpt_f[1] = 1.0f;
		G->vr_mpt_fh[1] = 1.0f;
		G->vr_mpt_kind[1] = qk::VR_MPT_FIST;
		G->vr_mpt_name[1] = qstr::the_knuckles.id ();
		G->vr_mpt_n = 2.0f;
		return;
	}
	if (xThing == qk::VR_MTHING_SWORD)
	{
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = qk::VR_MPT_NEAR;
		G->vr_mpt_name[0] = qstr::the_pommel.id ();
		G->vr_mpt_n = 1.0f;
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = qk::VR_MPT_GRIP;
		G->vr_mpt_name[1] = qstr::the_hilt.id ();
		G->vr_mpt_n = 2.0f;
		G->vr_mpt_f[2] = 0.119999997f;
		G->vr_mpt_fh[2] = 0.119999997f;
		G->vr_mpt_kind[2] = qk::VR_MPT_GRIP;
		G->vr_mpt_name[2] = qstr::the_guard.id ();
		G->vr_mpt_n = 3.0f;
		G->vr_mpt_f[3] = qk::VR_BLADE_FROM_SWORD;
		G->vr_mpt_fh[3] = qk::VR_BLADE_FROM_SWORD;
		G->vr_mpt_kind[3] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[3] = qstr::the_blade_s_root.id ();
		G->vr_mpt_n = 4.0f;
		G->vr_mpt_f[4] = 0.419999987f;
		G->vr_mpt_fh[4] = 0.419999987f;
		G->vr_mpt_kind[4] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[4] = qstr::mid_blade.id ();
		G->vr_mpt_n = 5.0f;
		G->vr_mpt_f[5] = 0.569999993f;
		G->vr_mpt_fh[5] = 0.569999993f;
		G->vr_mpt_kind[5] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[5] = qstr::mid_blade.id ();
		G->vr_mpt_n = 6.0f;
		G->vr_mpt_f[6] = 0.720000029f;
		G->vr_mpt_fh[6] = 0.720000029f;
		G->vr_mpt_kind[6] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[6] = qstr::the_blade.id ();
		G->vr_mpt_n = 7.0f;
		G->vr_mpt_f[7] = 0.860000014f;
		G->vr_mpt_fh[7] = 0.860000014f;
		G->vr_mpt_kind[7] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[7] = qstr::the_blade.id ();
		G->vr_mpt_n = 8.0f;
		G->vr_mpt_f[8] = 1.0f;
		G->vr_mpt_fh[8] = 1.0f;
		G->vr_mpt_kind[8] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[8] = qstr::the_tip.id ();
		G->vr_mpt_n = 9.0f;
		return;
	}
	if (xThing == qk::VR_MTHING_AXE)
	{
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = qk::VR_MPT_NEAR;
		G->vr_mpt_name[0] = qstr::the_handle_s_end.id ();
		G->vr_mpt_n = 1.0f;
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = qk::VR_MPT_GRIP;
		G->vr_mpt_name[1] = qstr::the_handle.id ();
		G->vr_mpt_n = 2.0f;
		G->vr_mpt_f[2] = 0.449999988f;
		G->vr_mpt_fh[2] = 0.449999988f;
		G->vr_mpt_kind[2] = qk::VR_MPT_GRIP;
		G->vr_mpt_name[2] = qstr::the_handle.id ();
		G->vr_mpt_n = 3.0f;
		G->vr_mpt_f[3] = qk::VR_BLADE_FROM_AXE;
		G->vr_mpt_fh[3] = qk::VR_BLADE_FROM_AXE;
		G->vr_mpt_kind[3] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[3] = qstr::the_head.id ();
		G->vr_mpt_n = 4.0f;
		G->vr_mpt_f[4] = 1.0f;
		G->vr_mpt_fh[4] = 1.0f;
		G->vr_mpt_kind[4] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[4] = qstr::the_head.id ();
		G->vr_mpt_n = 5.0f;
		return;
	}
	if (xThing == qk::VR_MTHING_CLUB)
	{
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = qk::VR_MPT_NEAR;
		G->vr_mpt_name[0] = qstr::the_club_s_end.id ();
		G->vr_mpt_n = 1.0f;
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = qk::VR_MPT_GRIP;
		G->vr_mpt_name[1] = qstr::the_handle.id ();
		G->vr_mpt_n = 2.0f;
		G->vr_mpt_f[2] = qk::VR_BLADE_FROM_CLUB;
		G->vr_mpt_fh[2] = qk::VR_BLADE_FROM_CLUB;
		G->vr_mpt_kind[2] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[2] = qstr::the_head.id ();
		G->vr_mpt_n = 3.0f;
		G->vr_mpt_f[3] = 0.550000012f;
		G->vr_mpt_fh[3] = 0.550000012f;
		G->vr_mpt_kind[3] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[3] = qstr::the_head.id ();
		G->vr_mpt_n = 4.0f;
		G->vr_mpt_f[4] = 0.800000012f;
		G->vr_mpt_fh[4] = 0.800000012f;
		G->vr_mpt_kind[4] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[4] = qstr::the_head.id ();
		G->vr_mpt_n = 5.0f;
		G->vr_mpt_f[5] = 1.0f;
		G->vr_mpt_fh[5] = 1.0f;
		G->vr_mpt_kind[5] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[5] = qstr::the_head_s_top.id ();
		G->vr_mpt_n = 6.0f;
		return;
	}
	if (xThing == qk::VR_MTHING_SAW)
	{
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = qk::VR_MPT_NEAR;
		G->vr_mpt_name[0] = qstr::the_rear_handle.id ();
		G->vr_mpt_n = 1.0f;
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = qk::VR_MPT_GRIP;
		G->vr_mpt_name[1] = qstr::the_grip.id ();
		G->vr_mpt_n = 2.0f;
		G->vr_mpt_f[2] = 0.300000012f;
		G->vr_mpt_fh[2] = 0.300000012f;
		G->vr_mpt_kind[2] = qk::VR_MPT_GRIP;
		G->vr_mpt_name[2] = qstr::the_engine.id ();
		G->vr_mpt_n = 3.0f;
		G->vr_mpt_f[3] = qk::VR_BLADE_FROM_SAW;
		G->vr_mpt_fh[3] = qk::VR_BLADE_FROM_SAW;
		G->vr_mpt_kind[3] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[3] = qstr::the_bar_s_root.id ();
		G->vr_mpt_n = 4.0f;
		G->vr_mpt_f[4] = 0.779999971f;
		G->vr_mpt_fh[4] = 0.779999971f;
		G->vr_mpt_kind[4] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[4] = qstr::the_bar.id ();
		G->vr_mpt_n = 5.0f;
		G->vr_mpt_f[5] = 1.0f;
		G->vr_mpt_fh[5] = 1.0f;
		G->vr_mpt_kind[5] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[5] = qstr::the_bar_s_tip.id ();
		G->vr_mpt_n = 6.0f;
		return;
	}
	if (xThing == qk::VR_MTHING_CROWBAR)
	{
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = qk::VR_MPT_NEAR;
		G->vr_mpt_name[0] = qstr::the_chisel_end.id ();
		G->vr_mpt_n = 1.0f;
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = qk::VR_MPT_GRIP;
		G->vr_mpt_name[1] = qstr::the_grip.id ();
		G->vr_mpt_n = 2.0f;
		G->vr_mpt_f[2] = qk::VR_BLADE_FROM_CROWBAR;
		G->vr_mpt_fh[2] = qk::VR_BLADE_FROM_CROWBAR;
		G->vr_mpt_kind[2] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[2] = qstr::the_bar.id ();
		G->vr_mpt_n = 3.0f;
		G->vr_mpt_f[3] = 0.379999995f;
		G->vr_mpt_fh[3] = 0.379999995f;
		G->vr_mpt_kind[3] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[3] = qstr::the_bar.id ();
		G->vr_mpt_n = 4.0f;
		G->vr_mpt_f[4] = 0.560000002f;
		G->vr_mpt_fh[4] = 0.560000002f;
		G->vr_mpt_kind[4] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[4] = qstr::the_bar.id ();
		G->vr_mpt_n = 5.0f;
		G->vr_mpt_f[5] = 0.730000019f;
		G->vr_mpt_fh[5] = 0.730000019f;
		G->vr_mpt_kind[5] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[5] = qstr::the_bar.id ();
		G->vr_mpt_n = 6.0f;
		G->vr_mpt_f[6] = qk::VR_CROWBAR_HOOK_F;
		G->vr_mpt_fh[6] = qk::VR_CROWBAR_HOOK_F;
		G->vr_mpt_kind[6] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[6] = qstr::the_hook.id ();
		G->vr_mpt_n = 7.0f;
		G->vr_mpt_f[7] = 1.0f;
		G->vr_mpt_fh[7] = 1.0f;
		G->vr_mpt_kind[7] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[7] = qstr::the_hook.id ();
		G->vr_mpt_n = 8.0f;
		return;
	}
	if (xThing == qk::VR_MTHING_GUN)
	{
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = qk::VR_MPT_NEAR;
		G->vr_mpt_name[0] = qstr::the_butt.id ();
		G->vr_mpt_n = 1.0f;
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = qk::VR_MPT_GRIP;
		G->vr_mpt_name[1] = qstr::the_grip.id ();
		G->vr_mpt_n = 2.0f;
		G->vr_mpt_f[2] = qk::VR_BLADE_FROM_GUN;
		G->vr_mpt_fh[2] = qk::VR_BLADE_FROM_GUN;
		G->vr_mpt_kind[2] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[2] = qstr::the_barrel.id ();
		G->vr_mpt_n = 3.0f;
		G->vr_mpt_f[3] = 1.0f;
		G->vr_mpt_fh[3] = 1.0f;
		G->vr_mpt_kind[3] = qk::VR_MPT_EDGE;
		G->vr_mpt_name[3] = qstr::the_muzzle.id ();
		G->vr_mpt_n = 4.0f;
	}
}

// vr_melee_params.qc:1080
float VR_Blade_KindFrom (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blade_KindFrom);
	if (xThing == qk::VR_MTHING_SWORD)
	{
		return qk::VR_BLADE_FROM_SWORD;
	}
	if (xThing == qk::VR_MTHING_AXE)
	{
		return qk::VR_BLADE_FROM_AXE;
	}
	if (xThing == qk::VR_MTHING_CLUB)
	{
		return qk::VR_BLADE_FROM_CLUB;
	}
	if (xThing == qk::VR_MTHING_SAW)
	{
		return qk::VR_BLADE_FROM_SAW;
	}
	if (xThing == qk::VR_MTHING_CROWBAR)
	{
		return qk::VR_BLADE_FROM_CROWBAR;
	}
	if (xThing == qk::VR_MTHING_GUN)
	{
		return qk::VR_BLADE_FROM_GUN;
	}
	// a fist: its knuckles
	return 1.0f;
}

// vr_melee_params.qc:1113
float VR_Blade_From (float xThing, float xOwnFrom)
{
	const FnFrame frame (fnum::VR_Blade_From);
	if ((xOwnFrom > 0.0f) && (xOwnFrom < 1.0f))
	{
		return xOwnFrom;
	}
	return qc::VR_Blade_KindFrom (xThing);
}

// vr_melee_params.qc:1123
float VR_Blade_Along (glm::vec3 xGrip, glm::vec3 xFar, glm::vec3 xAt)
{
	const FnFrame frame (fnum::VR_Blade_Along);
	float ternary;
	glm::vec3 line = xFar - xGrip;
	float l2 = qdot (line, line);
	if (l2 > 9.99999975e-05f)
	{
		ternary = qdot (xAt - xGrip, line) / l2;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_melee_params.qc:1131
float VR_Blade_OnEdge (float xThing, float xOwnFrom, float xF, float xSlack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blade_OnEdge);
	return (xF >= qc::VR_Blade_From (xThing, xOwnFrom)) && (xF <= (1.0f + xSlack));
}

// vr_melee_params.qc:1140
glm::vec3 VR_Blade_EdgePoint (float xThing, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blade_EdgePoint);
	float ternary;
	if (G->vr_mline_free != 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = G->vr_mline_from.x;
	}
	float from = qc::VR_Blade_From (xThing, ternary);
	G->vr_blade_f = qbi::min_ (1.0f, qbi::max_ (from, qc::VR_Blade_Along (G->vr_mline_grip, G->vr_mline_far, xAt)));
	return qc::VR_Melee_At (G->vr_blade_f);
}

// vr_melee_params.qc:1150
Str VR_Melee_PartAt (float xThing, float xFh, float xOwnFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_PartAt);
	int ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509,
	    ternary_77510, ternary_77511, ternary_77512, ternary_77513, ternary_77514, ternary_77515, ternary_77516;
	G->vr_mpart_blunt = 0.0f;
	float from = qc::VR_Blade_From (xThing, xOwnFrom);
	if (xThing == qk::VR_MTHING_SWORD)
	{
		G->vr_mpart_blunt = xFh < from;
		if (xFh < -0.150000006f)
		{
			ternary = qstr::the_pommel.id ();
			return Str (ternary);
		}
		if (xFh < qbi::min_ (0.0599999987f, from))
		{
			ternary_77504 = qstr::the_hilt.id ();
		}
		else
		{
			if (xFh < from)
			{
				ternary_77505 = qstr::the_guard.id ();
			}
			else
			{
				if (xFh > 0.930000007f)
				{
					ternary_77506 = qstr::the_tip.id ();
				}
				else
				{
					ternary_77506 = qstr::the_blade.id ();
				}
				ternary_77505 = ternary_77506;
			}
			ternary_77504 = ternary_77505;
		}
		ternary = ternary_77504;
		return Str (ternary);
	}
	if (xThing == qk::VR_MTHING_AXE)
	{
		G->vr_mpart_blunt = xFh < from;
		if (xFh < -0.119999997f)
		{
			ternary_77507 = qstr::the_handle_s_end.id ();
			return Str (ternary_77507);
		}
		if (xFh < from)
		{
			ternary_77508 = qstr::the_handle.id ();
		}
		else
		{
			ternary_77508 = qstr::the_head.id ();
		}
		ternary_77507 = ternary_77508;
		return Str (ternary_77507);
	}
	if (xThing == qk::VR_MTHING_SAW)
	{
		G->vr_mpart_blunt = xFh < from;
		if (xFh < -0.0500000007f)
		{
			ternary_77509 = qstr::the_rear_handle.id ();
			return Str (ternary_77509);
		}
		if (xFh < from)
		{
			ternary_77510 = qstr::the_engine.id ();
		}
		else
		{
			if (xFh > 0.930000007f)
			{
				ternary_77511 = qstr::the_bar_s_tip.id ();
			}
			else
			{
				ternary_77511 = qstr::the_bar.id ();
			}
			ternary_77510 = ternary_77511;
		}
		ternary_77509 = ternary_77510;
		return Str (ternary_77509);
	}
	if (xThing == qk::VR_MTHING_CROWBAR)
	{
		G->vr_mpart_blunt = xFh < -0.600000024f;
		if (xFh < -0.600000024f)
		{
			ternary_77512 = qstr::the_chisel_end.id ();
			return Str (ternary_77512);
		}
		if (xFh < qk::VR_CROWBAR_HOOK_F)
		{
			ternary_77513 = qstr::the_bar.id ();
		}
		else
		{
			ternary_77513 = qstr::the_hook.id ();
		}
		ternary_77512 = ternary_77513;
		return Str (ternary_77512);
	}
	G->vr_mpart_blunt = xFh < -0.100000001f;
	if (xFh < -0.100000001f)
	{
		ternary_77514 = qstr::the_butt.id ();
		return Str (ternary_77514);
	}
	if (xFh < 0.100000001f)
	{
		ternary_77515 = qstr::the_grip.id ();
	}
	else
	{
		if (xFh < 0.899999976f)
		{
			ternary_77516 = qstr::the_barrel.id ();
		}
		else
		{
			ternary_77516 = qstr::the_muzzle.id ();
		}
		ternary_77515 = ternary_77516;
	}
	ternary_77514 = ternary_77515;
	return Str (ternary_77514);
}

// vr_melee_params.qc:1184
Ent VR_Corpse_StrikeAlong (Ent p, float xThing, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_StrikeAlong);
	G->vr_cstrike_blunt = 0.0f;
	glm::vec3 lead = xDir * 4.0f;
	glm::vec3 grip = G->vr_mline_grip;
	int c = G->world.ofs ();
	// traceline(grip, vr_mline_far + lead, MOVE_HITGIBS | MOVE_HITMODEL_MELEE, p);
	bi::traceline (grip, G->vr_mline_far + lead, 2816.0f, p);
	if ((E (G->trace_ent)->vr_corpse == 2.0f) || E (G->trace_ent)->vr_corpse_dying)
	{
		c = G->trace_ent.ofs ();
		// traceline(grip, vr_mline_near + lead, MOVE_HITGIBS | MOVE_HITMODEL_MELEE, p);
	}
	else
	{
		bi::traceline (grip, G->vr_mline_near + lead, 2816.0f, p);
		if ((E (G->trace_ent)->vr_corpse == 2.0f) || E (G->trace_ent)->vr_corpse_dying)
		{
			c = G->trace_ent.ofs ();
		}
	}
	if (c == G->world.ofs ())
	{
		return G->world;
	}
	G->vr_cstrike_at = G->trace_endpos;
	if ((xThing == qk::VR_MTHING_SWORD) || (xThing == qk::VR_MTHING_AXE))
	{
		glm::vec3 h = grip;
		glm::vec3 t = G->vr_mline_far;
		if (G->vr_mline_free != 0.0f)
		{
			// its near end (the pommel)
			glm::vec3 e1 = G->vr_mline_tip != 0.0f ? G->vr_mline_near : G->vr_mline_far;
			t = G->vr_mline_tip != 0.0f ? G->vr_mline_far : G->vr_mline_near;
			// (e1 = h - (t - h) * back)
			h = (e1 + (t * G->vr_mline_back)) * (1.0f / (1.0f + G->vr_mline_back));
		}
		glm::vec3 ax = t - h;
		float t0 = qdot (G->vr_cstrike_at - h, ax);
		float fh = t0 / qbi::max_ (0.00100000005f, qdot (ax, ax));
		G->vr_cstrike_fh = fh;
		int part = qc::VR_Melee_PartAt (xThing, fh, G->vr_mline_from.x).id ();
		G->vr_cstrike_blunt = G->vr_mpart_blunt;
		if (qbi::cvar_hget (G->cvarh_developer) >= 2.0f)
		{
			bi::dprint (bi::sprintf (qstr::corpse_strike_s_with_s_2f,
			                         E (c)->classname.bits (),
			                         part,
			                         fh,
			                         G->vr_cstrike_blunt != 0.0f ? qstr::blunt.id () : qstr::empty.id ()));
		}
	}
	return Ent (c);
}

// vr_melee_params.qc:1233
Ent VR_Corpse_StrikeLine (Ent p, float xHand, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_StrikeLine);
	float thing = qc::VR_Melee_Thing (p, xHand);
	if (!QI (qc::VR_Melee_Line (p, xHand, thing)))
	{
		G->vr_cstrike_blunt = 0.0f;
		return G->world;
	}
	return qc::VR_Corpse_StrikeAlong (p, thing, xDir);
}

// vr_melee_params.qc:1248
void VR_Melee_FreeLayout (float xThing, float xHs, float xTip, float xGw, float xBack, float xOwnFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_FreeLayout);
	float i = 0.0f;
	while (frame.turn () && (i < 9.0f))
	{
		float sh = i / 8.0f;
		float fh = (sh * (1.0f + xBack)) - xBack;
		float t0 = sh - xHs;
		float ternary = xTip != 0.0f ? 1.0f : 0.0f;
		game::ref (G->vr_mpt_f, i) = t0 / (ternary - xHs);
		game::ref (G->vr_mpt_fh, i) = fh;
		game::ref (G->vr_mpt_name, i) = QI (qc::VR_Melee_PartAt (xThing, fh, xOwnFrom).bits ());
		if (qbi::fabs (sh - xHs) <= xGw)
		{
			game::ref (G->vr_mpt_kind, i) = qk::VR_MPT_GRIP;
		}
		else
		{
			float ternary_77509 = G->vr_mpart_blunt != 0.0f ? qk::VR_MPT_BLUNT : qk::VR_MPT_EDGE;
			game::ref (G->vr_mpt_kind, i) = ternary_77509;
		}
		i = i + 1.0f;
	}
	G->vr_mpt_n = 9.0f;
}

// vr_melee_params.qc:1273
void VR_Melee_LayoutFrom (float xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_LayoutFrom);
	float t0;
	if ((xFrom <= 0.0f) || (xFrom >= 1.0f))
	{
		return;
	}
	float f0 = -1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->vr_mpt_n) && (f0 < 0.0f))
	{
		t0 = qc::VR_Melee_Strikes (game::at (G->vr_mpt_kind, i));
		if (t0 && (t0 != 0.0f) && (game::at (G->vr_mpt_f, i) > 0.0f) && (game::at (G->vr_mpt_f, i) < 1.0f))
		{
			f0 = game::at (G->vr_mpt_f, i);
		}
		i = i + 1.0f;
	}
	if (f0 <= 0.0f)
	{
		return;
	}
	i = 0.0f;
	while (frame.turn () && (i < G->vr_mpt_n))
	{
		float f = game::at (G->vr_mpt_f, i);
		if ((f > 0.0f) && (f < 1.0f))
		{
			float ternary = f >= f0 ? xFrom + (((f - f0) * (1.0f - xFrom)) / (1.0f - f0)) : (f * xFrom) / f0;
			game::ref (G->vr_mpt_f, i) = ternary;
		}
		i = i + 1.0f;
	}
	float i0 = -1.0f;
	i = 0.0f;
	while (frame.turn ())
	{
		float t1 = i0 < 0.0f;
		if (!((i < G->vr_mpt_n) && t1))
			break;
		t0 = qc::VR_Melee_Strikes (game::at (G->vr_mpt_kind, i));
		if (t0 && (t0 != 0.0f) && (game::at (G->vr_mpt_f, i) > 0.0f))
		{
			i0 = i;
		}
		i = i + 1.0f;
	}
	// (vr_mpt_f[9])
	float m = 9.0f - i0;
	if ((i0 < 0.0f) || (m <= (G->vr_mpt_n - i0)))
	{
		return;
	}
	float kind = game::at (G->vr_mpt_kind, i0);
	int nm = game::at (G->vr_mpt_name, i0);
	int tipNm = game::at (G->vr_mpt_name, G->vr_mpt_n - 1.0f);
	i = 0.0f;
	while (frame.turn () && (i < m))
	{
		float k = i0 + i;
		float s = i / (m - 1.0f);
		game::ref (G->vr_mpt_f, k) = xFrom + ((1.0f - xFrom) * s);
		// (its part's name and bluntness as the kind's own points there)
		game::ref (G->vr_mpt_fh, k) = f0 + ((1.0f - f0) * s);
		game::ref (G->vr_mpt_kind, k) = kind;
		int ternary_77511 = i == (m - 1.0f) ? tipNm : nm;
		game::ref (G->vr_mpt_name, k) = ternary_77511;
		i = i + 1.0f;
	}
	G->vr_mpt_n = 9.0f;
}

// vr_melee_params.qc:1339
void VR_Melee_PoleLayout (float xHead, float xFree)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_PoleLayout);
	float t1 = F (79107); // (read before written on a path: the VM's slot)
	if (xFree != 0.0f)
	{
		float i = 0.0f;
		while (frame.turn () && (i < G->vr_mpt_n))
		{
			float t0 = game::at (G->vr_mpt_kind, i) != qk::VR_MPT_GRIP;
			if (QI (t0))
			{
				t1 = game::at (G->vr_mpt_f, i) < xHead;
			}
			if (t0 && t1)
			{
				game::ref (G->vr_mpt_kind, i) = qk::VR_MPT_BLUNT;
				int ternary = game::at (G->vr_mpt_f, i) < 0.0f ? qstr::the_butt.id () : qstr::the_shaft.id ();
				game::ref (G->vr_mpt_name, i) = ternary;
			}
			i = i + 1.0f;
		}
		return;
	}
	G->vr_mpt_f[0] = -1.0f;
	G->vr_mpt_fh[0] = -1.0f;
	G->vr_mpt_kind[0] = qk::VR_MPT_NEAR;
	G->vr_mpt_name[0] = qstr::the_butt.id ();
	G->vr_mpt_n = 1.0f;
	G->vr_mpt_f[1] = 0.0f;
	G->vr_mpt_fh[1] = 0.0f;
	G->vr_mpt_kind[1] = qk::VR_MPT_GRIP;
	G->vr_mpt_name[1] = qstr::the_grip.id ();
	G->vr_mpt_n = 2.0f;
	G->vr_mpt_f[2] = xHead * 0.300000012f;
	G->vr_mpt_fh[2] = xHead * 0.300000012f;
	G->vr_mpt_kind[2] = qk::VR_MPT_BLUNT;
	G->vr_mpt_name[2] = qstr::the_shaft.id ();
	G->vr_mpt_n = 3.0f;
	G->vr_mpt_f[3] = xHead * 0.600000024f;
	G->vr_mpt_fh[3] = xHead * 0.600000024f;
	G->vr_mpt_kind[3] = qk::VR_MPT_BLUNT;
	G->vr_mpt_name[3] = qstr::the_shaft.id ();
	G->vr_mpt_n = 4.0f;
	G->vr_mpt_f[4] = xHead * 0.850000024f;
	G->vr_mpt_fh[4] = xHead * 0.850000024f;
	G->vr_mpt_kind[4] = qk::VR_MPT_BLUNT;
	G->vr_mpt_name[4] = qstr::the_shaft.id ();
	G->vr_mpt_n = 5.0f;
	G->vr_mpt_f[5] = xHead;
	G->vr_mpt_fh[5] = xHead;
	G->vr_mpt_kind[5] = qk::VR_MPT_EDGE;
	G->vr_mpt_name[5] = qstr::the_head.id ();
	G->vr_mpt_n = 6.0f;
	G->vr_mpt_f[6] = xHead + ((1.0f - xHead) * 0.400000006f);
	G->vr_mpt_fh[6] = xHead + ((1.0f - xHead) * 0.400000006f);
	G->vr_mpt_kind[6] = qk::VR_MPT_EDGE;
	G->vr_mpt_name[6] = qstr::the_head.id ();
	G->vr_mpt_n = 7.0f;
	G->vr_mpt_f[7] = xHead + ((1.0f - xHead) * 0.75f);
	G->vr_mpt_fh[7] = xHead + ((1.0f - xHead) * 0.75f);
	G->vr_mpt_kind[7] = qk::VR_MPT_EDGE;
	G->vr_mpt_name[7] = qstr::the_head.id ();
	G->vr_mpt_n = 8.0f;
	G->vr_mpt_f[8] = 1.0f;
	G->vr_mpt_fh[8] = 1.0f;
	G->vr_mpt_kind[8] = qk::VR_MPT_EDGE;
	G->vr_mpt_name[8] = qstr::the_tip.id ();
	G->vr_mpt_n = 9.0f;
}

// vr_melee_params.qc:1366
void VR_Melee_LayoutOf (Ent b)
{
	const FnFrame frame (fnum::VR_Melee_LayoutOf);
	if (E (b)->mh_free != 0.0f)
	{
		qc::VR_Melee_FreeLayout (E (b)->mh_thing,
		                         E (b)->mh_free_hs,
		                         E (b)->mh_free_tip,
		                         E (b)->mh_free_gw,
		                         E (b)->mh_free_back,
		                         E (b)->mh_bfrom);
	}
	else
	{
		qc::VR_Melee_Layout (E (b)->mh_thing);
		qc::VR_Melee_LayoutFrom (E (b)->mh_bfrom);
	}
	if (E (b)->mh_pole > 0.0f && E (b)->mh_pole < 1.0f)
	{
		qc::VR_Melee_PoleLayout (E (b)->mh_pole, E (b)->mh_free);
	}
}

// vr_melee_params.qc:1385
glm::vec3 VR_Melee_At (float xF)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_At);
	if ((xF < 0.0f) && (!G->vr_mline_free))
	{
		return G->vr_mline_near;
	}
	glm::vec3 at = G->vr_mline_grip + ((G->vr_mline_far - G->vr_mline_grip) * xF);
	if (G->vr_mline_bend && (xF > 0.0f))
	{
		// (a curved blade: on its spine; below 0 its weapon's own curve)
		glm::vec3 k = bi::admeleebend (G->vr_mline_bend, xF);
		at = (at + (G->vr_mline_bend_p * k.x)) + (G->vr_mline_bend_y * k.y);
	}
	return at;
}

// vr_melee_params.qc:1406
glm::vec3 VR_Blow_ToPlaySpace (Ent self, glm::vec3 xVec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blow_ToPlaySpace);
	glm::vec3 r;
	if ((self->vryaw != G->vr_ps_yaw) || (!G->vr_ps_set))
	{
		float a = (0.0f - self->vryaw) * 0.0174532924f;
		G->vr_ps_cos = qbi::cos (a);
		G->vr_ps_sin = qbi::sin (a);
		G->vr_ps_yaw = self->vryaw;
		G->vr_ps_set = 1.0f;
	}
	r.x = (xVec.x * G->vr_ps_cos) - (xVec.y * G->vr_ps_sin);
	r.y = (xVec.x * G->vr_ps_sin) + (xVec.y * G->vr_ps_cos);
	r.z = xVec.z;
	return r;
}

// vr_melee_params.qc:1424
glm::vec3 VR_Blow_ToWorld (Ent self, glm::vec3 xVec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blow_ToWorld);
	glm::vec3 r;
	// (the turn's cosine and sine for this yaw)
	qc::VR_Blow_ToPlaySpace (self, glm::vec3 (0.0f, 0.0f, 0.0f));
	r.x = (xVec.x * G->vr_ps_cos) + (xVec.y * G->vr_ps_sin);
	r.y = ((0.0f - xVec.x) * G->vr_ps_sin) + (xVec.y * G->vr_ps_cos);
	r.z = xVec.z;
	return r;
}

// vr_melee_params.qc:1435
glm::vec3 VR_Blow_Facing (Ent self)
{
	const FnFrame frame (fnum::VR_Blow_Facing);
	return qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * (self->v_viewangle.y - self->vryaw));
}

// vr_melee_params.qc:1441
glm::vec3 VR_Melee_Palm (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Palm);
	glm::vec3 ternary;
	glm::vec3 oldForward = G->v_forward;
	glm::vec3 oldRight = G->v_right;
	glm::vec3 oldUp = G->v_up;
	bi::makevectors (
	    (self->handrot * float (xHand != qk::cVR_OffHand)) + (self->offhandrot * float (xHand == qk::cVR_OffHand)));
	if (xHand == qk::cVR_OffHand)
	{
		ternary = G->v_right;
	}
	else
	{
		ternary = G->v_right * -1.0f;
	}
	glm::vec3 palm = ternary;
	G->v_forward = oldForward;
	G->v_right = oldRight;
	G->v_up = oldUp;
	return palm;
}

// vr_melee_params.qc:1457
float VR_Melee_HoldsTorch (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HoldsTorch);
	float ternary;
	// (the hand slot: VR_Hand_Derive, from .vrbits0's *_BUSY)
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (p)->vr_hold_kind_main;
	}
	return ternary == qk::VR_HOLD_FLASHLIGHT;
}

// vr_melee_params.qc:1463
float VR_Melee_ClosedFist (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ClosedFist);
	float t10 = ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	            ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand));
	if (!(t10 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Melee_HoldsTorch (self, xHand);
	}
	return t10 || F (OFS_RETURN);
}

// vr_melee_params.qc:1471
float VR_Melee_BodyCarries (Ent self, float xHand, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_BodyCarries);
	if (xThing == qk::VR_MTHING_FIST)
	{
		return qc::VR_Melee_ClosedFist (self, xHand);
	}
	return (xThing != qk::VR_MTHING_GUN) && (xThing != qk::VR_MTHING_NONE);
}

// vr_melee_params.qc:1482
float VR_Melee_OpenHand (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_OpenHand);
	float t7 = F (77508); // (read before written on a path: the VM's slot)
	if (!qc::VRIsHandEmpty (self, xHand) || qc::VR_Melee_ClosedFist (self, xHand))
	{
		return 0.0f;
	}
	float t3 = !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
	if (t3 != 0.0f)
	{
		t7 = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
		t7 = !(((self->weapon * (t7 != 0.0f)) + (self->weapon2 * (t7 == 0.0f))) == 0.0f);
	}
	if (t3 && t7)
	{
		// steadying the other's weapon
		return 0.0f;
	}
	float ternary = xHand == qk::cVR_MainHand ? qk::QVR_VRBITS0_MAINHAND_CLIMBING : qk::QVR_VRBITS0_OFFHAND_CLIMBING;
	return !(float)((int)self->vrbits0 & (int)ternary) && !qc::VR_FoeGrab_HandHolds (self, xHand);
}

// vr_melee_params.qc:1498
glm::vec3 VR_Melee_ArmOut (float xHand, Ent b, glm::vec3 xFwd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ArmOut);
	glm::vec3 right = glm::vec3 (0.0f, 0.0f, 0.0f);
	right.x = xFwd.y;
	right.y = 0.0f - xFwd.x;
	float side = qk::VR_SHOULDER_SIDE;
	// (the left controller, left-handed too)
	if (xHand == qk::cVR_OffHand)
	{
		side = 0.0f - side;
	}
	// return normalize(b.mh_rgrip - (right * side - '0 0 1' * VR_SHOULDER_DOWN));
	return qbi::normalize (E (b)->mh_rgrip - ((right * side) - glm::vec3 (0.0f, 0.0f, 0.280000001f)));
}

// vr_melee_params.qc:1515
float VR_Melee_HandUnderwater (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HandUnderwater);
	float c = bi::pointcontents (E (b)->mh_grip);
	return (c == qk::CONTENT_WATER) || (c == qk::CONTENT_SLIME) || (c == qk::CONTENT_LAVA);
}

// vr_melee_params.qc:1525
float VR_Melee_Slaps (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Slaps);
	float t0 = !qbi::cvar_hget (G->cvarh_vr_melee_slap);
	float t5 = E (b)->mh_pushing;
	if (((t0 || t5) || !qc::VR_Melee_OpenHand (self, xHand)) || qc::VR_Melee_HandUnderwater (b))
	{
		return 0.0f;
	}
	glm::vec3 v = E (b)->mh_vgrip;
	float sp = qbi::vlen (v);
	if (sp <= 0.0f)
	{
		return 0.0f;
	}
	glm::vec3 fwd = qc::VR_Blow_Facing (self);
	glm::vec3 right = glm::vec3 (0.0f, 0.0f, 0.0f);
	right.x = fwd.y;
	right.y = 0.0f - fwd.x;
	float across = qbi::fabs (qdot (v, right)) / sp;
	t0 = qdot (v, qc::VR_Melee_ArmOut (xHand, b, fwd));
	float outward = t0 / sp;
	if (qbi::cvar_hget (G->cvarh_developer) >= 2.0f)
	{
		bi::dprint (bi::sprintf (qstr::melee_debug_hand_g_open_1f, xHand, sp, across, outward));
	}
	return (across >= qk::VR_SLAP_ACROSS) && (outward < qk::VR_SLAP_RADIAL);
}

// vr_melee_params.qc:1551
void VR_Melee_Event (Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Event);
	game::dprint (qstr::melee_event, xWhat, qstr::nl);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
