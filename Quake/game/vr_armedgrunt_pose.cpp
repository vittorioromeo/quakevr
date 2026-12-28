// vr_armedgrunt_pose.cpp -- the game code of QuakeC's vr_armedgrunt_pose.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr_armedkinds.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "vr/tunables/vr_tunables_misc_e.hpp"
#include "vr/vr_agkick.hpp"
#include "vr/vr_agonesaw.hpp" // (the ogre's saw in one hand, shared with the engine's pose)
#include "vr/vr_meleetell.hpp" // (meleetell: the readable swing, shared with the engine's pose)
#include "game_consts.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_hknight.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_melee.h"
#include "decls/vr_mg3.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_pose.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/tunables/vr_tunables_agrunt.hpp"
#include "../vr/tunables/vr_tunables_drill.hpp"
#include "vr/vr_agpose_shared.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int classname = 28;
constexpr int muzzlepos = 271;
constexpr int vr_ag_strikes = 876;
constexpr int weaponflags = 124;
constexpr int vr_ag_act_speed = 4040;
constexpr int angles_y = 20;
constexpr int vr_agk_live_hits = 4091;
constexpr int vr_agp_twist_x = 4075;
constexpr int vr_agp_twist_y = 4076;
constexpr int angles = 19;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGK_TugStretch = 20068;
constexpr int VR_AGP_Body = 20069;
constexpr int VR_AGP_ToWorld = 20070;
constexpr int VR_AGP_ToLocal = 20071;
constexpr int VR_AGP_Nlerp = 20072;
constexpr int VR_AGP_Bezier = 20073;
constexpr int VR_AGP_Ease = 20074;
constexpr int VR_AGP_Heavy = 20075;
constexpr int VR_AGH_Code = 20076;
constexpr int VR_AGP_Pole = 20078;
constexpr int VR_AGP_TwoHanded = 20079;
constexpr int VR_AGP_Speed = 20080;
constexpr int VR_AGP_Times = 20081;
constexpr int VR_AGP_Length = 20082;
constexpr int VR_AGP_TargetLocal = 20083;
constexpr int VR_AGP_CastShot = 20084;
constexpr int VR_AGP_CastSide = 20085;
constexpr int VR_AGP_Palm = 20086;
constexpr int VR_AGP_CastTick = 20087;
constexpr int VR_AGP_CastVolley = 20088;
constexpr int VR_AGP_Bayonet = 20089;
constexpr int VR_AGP_Thrusts = 20090;
constexpr int VR_AGP_BayonetStab = 20091;
constexpr int VR_AGP_Strike = 20092;
constexpr int VR_AGP_Fists = 20093;
constexpr int VR_AGP_Mirror = 20095;
constexpr int VR_AGP_RightSwings = 20096;
constexpr int VR_AGP_SwingOneHand = 20097;
constexpr int VR_AGP_PoleAim = 20098;
constexpr int VR_AGP_Melee = 20099;
constexpr int VR_AGP_MeleeLeft = 20100;
constexpr int VR_AGP_Saw = 20101;
constexpr int VR_AGP_Geo = 20102;
constexpr int VR_AGP_Long = 20103;
constexpr int VR_AM_Anchor = 20104;
constexpr int VR_AGP_Arc = 20105;
constexpr int VR_AGP_TurnFrame = 20106;
constexpr int VR_AGP_SawHold = 20107;
constexpr int VR_AGP_SawReach = 20108;
constexpr int VR_AGP_Orient = 20109;
constexpr int VR_AGP_InFrame = 20110;
constexpr int VR_AGP_RunBob = 20111;
constexpr int VR_AGP_BladeHand = 20112;
constexpr int VR_AGP_Hang = 20113;
constexpr int VR_AGP_ArmsOne = 20114;
constexpr int VR_AGP_SecondReach = 20115;
constexpr int VR_AGP_ArmsGun = 20116;
constexpr int VR_AGP_Phase = 20120;
constexpr int VR_AGP_TorsoNow = 20121;
constexpr int VR_AGP_TurnDir = 20122;
constexpr int VR_AGP_TurnPose = 20123;
constexpr int VR_AGK_Class = 20124;
constexpr int VR_AGK_IsGun = 20125;
constexpr int VR_AGK_Add = 20126;
constexpr int VR_AGK_Mode = 20127;
constexpr int VR_AGK_Blend = 20128;
constexpr int VR_AGK_AddBlend = 20129;
constexpr int VR_AGK_Keys = 20130;
constexpr int VR_AGK_Query = 20131;
constexpr int VR_AGK_KeyTime = 20132;
constexpr int VR_AGK_TellTimes = 20133;
constexpr int VR_AGK_Hold = 20134;
constexpr int VR_AGK_Release = 20135;
constexpr int VR_AGK_TargetPain = 20136;
constexpr int VR_AGK_TargetDie = 20137;
constexpr int VR_AGK_LiveTarget = 20138;
constexpr int VR_AGK_LiveEnd = 20139;
constexpr int VR_AGK_Live = 20140;
constexpr int VR_AGP_LeftBlade = 20141;
constexpr int VR_AGP_LodIdle = 20142;
constexpr int VR_AGP_Lod = 20143;
constexpr int VR_AGP_LodCarry = 20144;
constexpr int VR_AGP_CastLands = 20145;
constexpr int VR_AGP_ShoveLands = 20146;
constexpr int VR_AGP_ThrustPose = 20147;
constexpr int VR_AGP_Pose = 20148;
constexpr int VR_AGP_PoseQC = 20149;
constexpr int VR_AGP_PoserThink = 20150;
constexpr int VR_AGP_Spawn = 20151;
constexpr int vr_agp_act = 20152;
constexpr int VR_AGP_Begin = 20153;
constexpr int VR_AGP_ShoveAim = 20154;
constexpr int VR_AGP_Shove = 20155;
constexpr int VR_AGP_Cast = 20156;
constexpr int VR_AGP_Thrust = 20157;
constexpr int VR_AGP_Attack = 20158;
constexpr int VR_AGP_Frame = 20159;
constexpr int VR_AGP_Demo = 20160;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_fist_s {71543}; // "a fist's"
constexpr game::StrImm agarms_s_muzzle_v_butt_v {71636}; // "agarms: %s muzzle %v butt %v second %v"
constexpr game::StrImm agk_the_studio_plays_its_strike {71776}; // "agk: the studio plays its strike (pose %g) at %.2fx: %.3f..."
constexpr game::StrImm agk_the_studio_s_hold_let {71777}; // "agk: the studio's hold let go (its Swing stopped, its pos..."
constexpr game::StrImm agp_bayonet_thrust_starts_s {71789}; // "agp: bayonet thrust starts (%s)"
constexpr game::StrImm agp_cast_its_fireballs_from_its {71541}; // "agp: cast its fireballs from its palm at %v, %.0f from it..."
constexpr game::StrImm agp_casting_s {71788}; // "agp: casting (%s)"
constexpr game::StrImm agp_s_blow_at_s_outside {71542}; // "agp: %s blow at %s: outside its arc or reach, missed"
constexpr game::StrImm agp_s_blow_s_at_s {71544}; // "agp: %s blow (%s) at %s"
constexpr game::StrImm agp_shove_lands_3f_s_in {71783}; // "agp: shove lands %.3f s in (wind-up %.2f, push %.2f)"
constexpr game::StrImm agp_shove_starts_s {71787}; // "agp: shove starts (%s)"
constexpr game::StrImm agpose_s_act_g_kind_g {71784}; // "agpose %s act %g kind %g s %.3f wr %.2f grip %v"
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm fw_v_up_v_torso_v {71785}; // " fw %v up %v torso %v wind %.2f follow %.2f\n"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm the_pose_studio {71782}; // "the Pose Studio"
constexpr game::StrImm the_pose_studio_s_target {71779}; // "the Pose Studio's target"
constexpr game::StrImm vr_ag_caster {71540}; // "vr_ag_caster"
constexpr game::StrImm vr_ag_poser {71786}; // "vr_ag_poser"
constexpr game::StrImm vr_agk_live_target {71778}; // "vr_agk_live_target"
constexpr game::StrImm vr_agk_target {71772}; // "vr_agk_target"
constexpr game::StrImm weapons_ax1_wav {54512}; // "weapons/ax1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// meleetell: its held melee weapon's class (the engine's agTellClass)
[[nodiscard]] static int VR_AGP_TellClass (Ent g_)
{
	const Ent p = E (g_)->vr_ag_prop;
	if (!p)
	{
		return qvr::meleetell::classSword;
	}
	return qvr::meleetell::weaponClass (qc::VR_AGP_Heavy (p) != 0.0f, E (p)->weapon, qc::VR_ADMelee_Kind (E (p)->weaponflags));
}

// A punch's blow dealt (VR_AGP_Fists; the engine's agPunchBlow): its fist at `fist`, moving along `way` (both local)
static void VR_AGP_PunchBlow (Ent g_, glm::vec3 fist, glm::vec3 way)
{
	QCPP_VM ();
	g_.set (&qfields::vr_ag_act_hit, 1.0f);
	qc::VR_AGP_Body (g_);
	const glm::vec3 fw = qc::VR_AGP_ToWorld (way);
	glm::vec3 from = E (g_)->origin;
	from = from + qc::VR_AGP_ToWorld (fist);
	from = from - qbi::normalize (fw) * 6.0f;
	qc::VR_AGP_Strike (g_, G->world, from, qbi::normalize (fw));
	qc::VR_AGP_Body (g_);
}

// VR_AGP_SwingKeys for humanoid g_ (swingstudio): its class's keys (meleetell::keys; the engine's agSwingKeys)
static void VR_AGP_SwingKeysOf (Ent g_, float kind)
{
	QCPP_VM ();
	const qvr::meleetell::Keys& k = qvr::meleetell::keys (VR_AGP_TellClass (g_), kind);
	G->vr_agp_kw = k.w;
	G->vr_agp_kwfw = k.wfw;
	G->vr_agp_kc = k.c;
	G->vr_agp_ke = k.e;
	G->vr_agp_kefw = k.efw;
}

// vr_armedgrunt_pose.qc:127
float VR_AGK_TugStretch (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_TugStretch);
	float dt = qbi::min_ (0.100000001f, qbi::max_ (0.0f, G->time - E (g_)->vr_agk_tugt));
	g_.set (&qfields::vr_agk_tugt, G->time);
	float want = E (g_)->vr_ag_tug_pl ? 1.0f : 0.0f;
	float step = dt / qk::VR_AGK_TUG_EASE;
	g_.set (&qfields::vr_agk_tugw,
	        want > E (g_)->vr_agk_tugw ? qbi::min_ (want, E (g_)->vr_agk_tugw + step)
	                                   : qbi::max_ (want, E (g_)->vr_agk_tugw - step));
	// (smooth)
	float w = (E (g_)->vr_agk_tugw * E (g_)->vr_agk_tugw) * (3.0f - (2.0f * E (g_)->vr_agk_tugw));
	G->vr_agk_tugs = 1.0f + ((qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_ik_stretch)) - 1.0f) * w);
	return G->vr_agk_tugs;
}

// vr_armedgrunt_pose.qc:138
void VR_AGP_Body (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Body);
	// void(entity g) VR_AGP_Body = { makevectors([0, g.angles_y, 0]); vr_agp_f = v_forward; vr_agp_r = v_right; };
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	G->vr_agp_f = G->v_forward;
	G->vr_agp_r = G->v_right;
}

// vr_armedgrunt_pose.qc:139
glm::vec3 VR_AGP_ToWorld (glm::vec3 l)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ToWorld);
	// vector(vector l) VR_AGP_ToWorld = { return vr_agp_f * l_x - vr_agp_r * l_y + '0 0 1' * l_z; };
	glm::vec3 v0 = (G->vr_agp_f * l.x) - (G->vr_agp_r * l.y);
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * l.z);
}

// vr_armedgrunt_pose.qc:141
glm::vec3 VR_AGP_ToLocal (glm::vec3 w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ToLocal);
	glm::vec3 o;
	o.x = qdot (w, G->vr_agp_f);
	o.y = 0.0f - qdot (w, G->vr_agp_r);
	o.z = w.z;
	return o;
}

// vr_armedgrunt_pose.qc:149
glm::vec3 VR_AGP_Nlerp (glm::vec3 a, glm::vec3 b, float t)
{
	const FnFrame frame (fnum::VR_AGP_Nlerp);
	glm::vec3 ternary;
	glm::vec3 m = a + ((b - a) * t);
	if (qbi::vlen (m) > 9.99999975e-05f)
	{
		glm::vec3 v0 = qbi::normalize (m);
		ternary = v0;
		return ternary;
	}
	ternary = b;
	return ternary;
}

// vr_armedgrunt_pose.qc:153
glm::vec3 VR_AGP_Bezier (glm::vec3 a, glm::vec3 c, glm::vec3 b, float t)
{
	const FnFrame frame (fnum::VR_AGP_Bezier);
	// vector(vector a, vector c, vector b, float t) VR_AGP_Bezier = { return a * ((1 - t) * (1 - t)) + c * (2 * t * (1 - t)) + b * (t * t); };
	glm::vec3 v0 = a * ((1.0f - t) * (1.0f - t));
	v0 = v0 + (c * ((2.0f * t) * (1.0f - t)));
	return v0 + (b * (t * t));
}

// vr_armedgrunt_pose.qc:154
float VR_AGP_Ease (float x, float to, float rate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Ease);
	// float(float x, float to, float rate) VR_AGP_Ease = { return x < to ? min(to, x + rate * frametime) : max(to, x - rate * frametime); };
	if (x < to)
	{
		return qbi::min_ (to, x + (rate * G->frametime));
	}
	return qbi::max_ (to, x - (rate * G->frametime));
}

// vr_armedgrunt_pose.qc:159
float VR_AGP_Heavy (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Heavy);
	if (E (E (p)->owner)->vr_ag_prop2)
	{
		// (two held: one in each hand)
		return 0.0f;
	}
	float wid = E (p)->weapon;
	if (wid == WID_SWORD)
	{
		// (AD's hammer and mace; swords one-handed)
		return qc::VR_ADMelee_Heavy (qc::VR_ADMelee_Kind (E (p)->weaponflags));
	}
	// return wid == WID_AXE || wid == WID_MJOLNIR || wid == WID_CHAINSAW || wid == WID_SUPERAXE;
	return (wid == WID_AXE) || (wid == WID_MJOLNIR) || (wid == WID_CHAINSAW) || (wid == 18.0f);
}

// vr_armedgrunt_pose.qc:176
float VR_AGH_Code (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGH_Code);
	float ternary;
	float wid = E (p)->weapon;
	if (G->vr_ad_data && E (p)->weaponinst.bits () && E (E (p)->weaponinst)->wi_adup)
	{
		if (wid == WID_AXE)
		{
			return qk::VR_AG_CODE_SHADOWAXE;
		}
		if (wid == WID_SUPER_SHOTGUN)
		{
			return qk::VR_AG_CODE_WIDOWMAKER;
		}
		if (wid == WID_LIGHTNING)
		{
			return qk::VR_AG_CODE_PLASMAGUN;
		}
	}
	if (wid == WID_SWORD)
	{
		float k = qc::VR_ADMelee_Kind (E (p)->weaponflags);
		// return VR_ADMelee_Heavy(k) ? VR_AG_CODE_ADMELEE + k : WID_SWORD;
		if (qc::VR_ADMelee_Heavy (k) != 0.0f)
		{
			ternary = qk::VR_AG_CODE_ADMELEE + k;
			return ternary;
		}
		ternary = 13.0f;
		return ternary;
	}
	return wid;
}

// vr_armedgrunt_pose.qc:196
float VR_AGH_Hands (Ent g_, Ent p)
{
	QCPP_ENTERF (20077);
	G->vr_agh_set = 0.0f;
	if (QCPP_ENOT (p) || QCPP_ENOT (g_) || E (g_)->vr_ag_prop2.bits ())
	{
		return QRET (0.0f);
	}
	float t0 = qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 1000.0f;
	t0 = t0 + qc::VR_AGH_Code (p);
	glm::vec3 h = bi::weapondrawnpose (G->world, t0, 24.0f);
	G->vr_agh_set = h.y;
	QSETV (OFS_RETURN, h);
	QCPP_LEAVE ();
	return F (OFS_RETURN);
}

// vr_armedgrunt_pose.qc:210
float VR_AGP_Pole (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Pole);
	// float(entity p) VR_AGP_Pole = { return p && VR_PoleWeapon(p.weapon, p.weaponflags); };
	if (p)
	{
		F (OFS_RETURN) = qc::VR_PoleWeapon (E (p)->weapon, E (p)->weaponflags);
	}
	return p.bits () && F (OFS_RETURN);
}

// vr_armedgrunt_pose.qc:215
float VR_AGP_TwoHanded (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TwoHanded);
	int ternary;
	if (E (E (p)->owner)->vr_ag_prop2)
	{
		// (two held: one in each hand)
		return 0.0f;
	}
	float h = qc::VR_AGH_Hands (E (p)->owner, p);
	if (qc::VR_AGP_Pole (p) != 0.0f)
	{
		// (a pole weapon in both hands unless its Weapon Holds row says One-Handed)
		return G->vr_agh_set != 1.0f;
	}
	// return h ? (h == 2) : VR_AG_Hands(p.weapon, p.weaponflags) == 2; // (syshands: weapons.txt hands, was VR_AGP_Heavy's list)
	if (h != 0.0f)
	{
		ternary = QI (h == 2.0f);
		return QF (ternary);
	}
	ternary = QI (qc::VR_AG_Hands (E (p)->weapon, E (p)->weaponflags) == 2.0f);
	return QF (ternary);
}

// vr_armedgrunt_pose.qc:246
float VR_AGP_Speed (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Speed);
	float sp = E (g_)->vr_ag_act_speed;
	if ((sp > 0.0f) && (sp != 1.0f) &&
	    (((E (g_)->vr_ag_act == qk::VR_AGP_SWING) || (E (g_)->vr_ag_act == qk::VR_AGP_PUNCH)) ||
	     E (g_)->vr_ag_act == qk::VR_AGP_THRUST))
	{
		return qbi::min_ (3.0f, qbi::max_ (0.100000001f, sp));
	}
	return 1.0f;
}

// vr_armedgrunt_pose.qc:253
void VR_AGP_Times (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Times);
	G->vr_agp_th = 0.0f;
	if (E (g_)->vr_ag_act == qk::VR_AGP_PUNCH)
	{
		float k = E (g_)->vr_ag_act_kind;
		G->vr_agp_tw = k == 0.0f ? 0.0799999982f : (k == 1.0f ? 0.119999997f : 0.140000001f);
		G->vr_agp_ts = k == 0.0f ? 0.100000001f : (k == 1.0f ? 0.109999999f : 0.129999995f);
		G->vr_agp_tr = k == 0.0f ? 0.180000007f : 0.239999995f;
		// (meleeunarmed: each phase by its multiplier, vr_unarmed_tell_mul_*; the engine's agTimes too)
		qvr::meleetell::punchTimes (G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_tr);
	}
	else if (E (g_)->vr_ag_act == qk::VR_AGP_SAW)
	{
		const qvr::onesaw::Times t = qc::VR_AM_OneSaw (E (g_)->vr_ag_kind)
		                                 ? qvr::onesaw::times (static_cast<int> (E (g_)->vr_ag_act_kind))
		                                 : qvr::onesaw::twoHandedTimes;
		G->vr_agp_tw = t.wind;
		G->vr_agp_ts = t.blow;
		G->vr_agp_th = t.hold;
		G->vr_agp_tr = t.back;
		// (meleeskill: its revving up and its way back by the difficulty; the engine's agTimes too)
		qvr::meleetell::skillTimes (G->vr_agp_tw, G->vr_agp_tr);
	}
	else if (E (g_)->vr_ag_act == qk::VR_AGP_THRUST)
	{
		G->vr_agp_tw = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_draw_t));
		G->vr_agp_ts = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_drive_t));
		G->vr_agp_th = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_hold_t));
		G->vr_agp_tr = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_back_t));
		// (meleeskill: its draw back and its way back to its aim by the difficulty)
		qvr::meleetell::skillTimes (G->vr_agp_tw, G->vr_agp_tr);
	}
	else if (E (g_)->vr_ag_act == qk::VR_AGP_CAST)
	{
		G->vr_agp_tw = qk::VR_AGP_CAST_RAISE;
		G->vr_agp_ts = qk::VR_AGP_CAST_HOLD;
		G->vr_agp_tr = qk::VR_AGP_CAST_LOWER;
	}
	else if (E (g_)->vr_ag_act == qk::VR_AGP_SHOVE)
	{
		G->vr_agp_tw = qk::VR_AGP_SHOVE_WIND;
		G->vr_agp_ts = qk::VR_AGP_SHOVE_PUSH;
		G->vr_agp_th = qk::VR_AGP_SHOVE_RECOVER;
		G->vr_agp_tr = qk::VR_AGP_SHOVE_BACK;
		// (meleeunarmed: each phase by its multiplier, as a punch's)
		qvr::meleetell::shoveTimes (G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_th, G->vr_agp_tr);
		// (its weight: as before, in one hand or two)
	}
	else
	{
		float t0 = E (g_)->vr_ag_prop.bits ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGP_Heavy (E (g_)->vr_ag_prop);
		}
		float heavy = t0 && F (OFS_RETURN);
		G->vr_agp_tw = heavy != 0.0f ? 0.360000014f : 0.280000001f;
		G->vr_agp_ts = heavy != 0.0f ? 0.180000007f : 0.150000006f;
		G->vr_agp_tr = heavy != 0.0f ? 0.360000014f : 0.300000012f;
		if (E (g_)->vr_ag_act == qk::VR_AGP_SWING) // (meleetell: the swing's times; its recovery from above)
		{
			qvr::meleetell::swingTimes (VR_AGP_TellClass (g_), E (g_)->vr_ag_act_kind, G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_tr);
		}
	}
	float sp = qc::VR_AGP_Speed (g_);
	// (slowed, or an elite's quicker: every phase as much)
	if (sp != 1.0f)
	{
		G->vr_agp_tw = G->vr_agp_tw / sp;
		G->vr_agp_ts = G->vr_agp_ts / sp;
		G->vr_agp_th = G->vr_agp_th / sp;
		G->vr_agp_tr = G->vr_agp_tr / sp;
	}
}

// vr_armedgrunt_pose.qc:309
float VR_AGP_Length (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Length);
	// float(entity g) VR_AGP_Length = { VR_AGP_Times(g); return vr_agp_tw + vr_agp_ts + vr_agp_th + vr_agp_tr; };
	qc::VR_AGP_Times (g_);
	return ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th) + G->vr_agp_tr;
}

// vr_armedgrunt_pose.qc:313
glm::vec3 VR_AGP_TargetLocal (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TargetLocal);
	float ternary;
	int t = E (g_)->enemy.ofs ();
	if (!t)
	{
		return glm::vec3 (40.0f, 0.0f, 10.0f);
	}
	glm::vec3 v0 = qc::VR_AI_Origin (self, Ent (t));
	if ((float)((int)E (t)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		ternary = 8.0f;
	}
	else
	{
		ternary = (E (t)->mins.z + E (t)->maxs.z) * 0.5f;
	}
	glm::vec3 at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ternary);
	return qc::VR_AGP_ToLocal (at - E (g_)->origin);
}

// vr_armedgrunt_pose.qc:338
void VR_AGP_CastShot (Ent g_, glm::vec3 org, float offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_CastShot);
	{
		const SelfScope selfScope (g_);
		G->vr_hk_shot_from = 1.0f;
		G->vr_hk_shot_org = org;
		qc::hknight_shot (offset);
		G->vr_hk_shot_from = 0.0f;
	}
	G->vr_am_cast_shots = G->vr_am_cast_shots + 1.0f;
}

// vr_armedgrunt_pose.qc:352
float VR_AGP_CastSide (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_CastSide);
	int t1 = I (87042); // (read before written on a path: the VM's slot)
	int t0 = E (g_)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = QI (E (E (g_)->vr_ag_prop)->vr_ag_left);
	}
	if (QF (t0) && QF (t1))
	{
		return 0.0f;
	}
	return 1.0f;
}

// vr_armedgrunt_pose.qc:356
glm::vec3 VR_AGP_Palm (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Palm);
	float ternary;
	float side = qc::VR_AGP_CastSide (g_);
	glm::vec3 at = bi::weapondrawnpose (g_, side, 41.0f);
	if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return at;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	glm::vec3 v0 = E (g_)->origin + (G->v_forward * 20.0f);
	if (side != 0.0f)
	{
		ternary = -8.0f;
	}
	else
	{
		ternary = 8.0f;
	}
	v0 = v0 + (G->v_right * ternary);
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (g_)->maxs.z * 0.600000024f));
}

// vr_armedgrunt_pose.qc:372
void VR_AGP_CastTick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_CastTick);
	const Ent self = game::self ();
	int g_ = self->owner.ofs ();
	if ((QCPP_ENOT (g_) || (E (g_)->health <= 0.0f) || QCPP_ENOT (E (g_)->enemy) || (E (E (g_)->enemy)->health <= 0.0f)) ||
	    self->cnt > 3.0f)
	{
		bi::remove (G->self);
		return;
	}
	// (his palm as drawn now: it follows his hand)
	QSETV (OFS_RETURN, qc::VR_AGP_Palm (Ent (g_)));
	qc::VR_AGP_CastShot (Ent (g_), QV (OFS_RETURN), self->cnt);
	self.set (&qfields::cnt, self->cnt + 1.0f);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_armedgrunt_pose.qc:385
void VR_AGP_CastVolley (Ent g_, glm::vec3 org, glm::vec3 grip, float by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_CastVolley);
	glm::vec3 ternary;
	g_.set (&qfields::vr_ag_act_cast, 2.0f);
	if (!E (g_)->enemy)
	{
		return;
	}
	// (the first at the blow)
	qc::VR_AGP_CastShot (g_, org, -2.0f);
	int c = bi::spawn ().ofs ();
	Ent (c).set (&qfields::classname, qstr::vr_ag_caster);
	Ent (c).set (&qfields::owner, g_);
	Ent (c).set (&qfields::cnt, -1.0f);
	Ent (c).set (&qfields::weapon, by);
	Ent (c).set (&qfields::view_ofs, org - E (g_)->origin);
	Ent (c).set (&qfields::think, game::Fn (fnum::VR_AGP_CastTick));
	Ent (c).set (&qfields::nextthink, G->time + 0.100000001f);
	G->vr_am_casts = G->vr_am_casts + 1.0f;
	G->vr_am_cast_org = org;
	G->vr_am_cast_grip = grip;
	if (E (g_)->vr_ag_prop)
	{
		glm::vec3 v0 = qc::weaponmuzzle (E (g_)->vr_ag_prop);
		ternary = v0;
	}
	else
	{
		ternary = E (g_)->origin;
	}
	G->vr_am_cast_tip = ternary;
	G->vr_am_cast_by = by;
	qc::VR_AG_Log (
	    game::Str (QI (bi::sprintf (qstr::agp_cast_its_fireballs_from_its, org, qbi::vlen (org - grip)).bits ())));
}

// vr_armedgrunt_pose.qc:414
float VR_AGP_Bayonet (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Bayonet);
	float t0 = F (77500); // (read before written on a path: the VM's slot)
	if (p)
	{
		t0 = qc::VR_AG_Class (E (p)->weapon) != VR_AG_CLASS_MELEE;
	}
	return p.bits () && t0 && qc::VR_Attach_Strikes (qc::VR_Attach_Of (E (p)->weaponinst));
}

// vr_armedgrunt_pose.qc:418
float VR_AGP_Thrusts (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Thrusts);
	// float(entity g) VR_AGP_Thrusts = { return VR_AGP_Bayonet(g.vr_ag_prop) && !g.vr_ag_prop2; };
	return qc::VR_AGP_Bayonet (E (g_)->vr_ag_prop) && QCPP_ENOT (E (g_)->vr_ag_prop2);
}

// vr_armedgrunt_pose.qc:429
void VR_AGP_BayonetStab (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_BayonetStab);
	float t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_dmg_bayonet);
	float xdmg = t0 + qc::VR_HotBlade_Extra (G->self, xHand);
	glm::vec3 way = qbi::normalize (E (G->self)->handvel);
	// (the blade's tip, past the muzzle: ATTACHMENTS.md, "The bayonet")
	game::self ().set (&qfields::muzzlepos, E (G->self)->muzzlepos + (way * 6.5f));
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 14.0f)))
	{
		return;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		G->vr_agp_stabs = G->vr_agp_stabs + 1.0f;
		G->vr_agp_stab_dmg = xdmg;
		G->vr_agp_stab_on = Ent (victim);
		if (qc::T_Damage_VRMelee (Ent (victim), G->self, G->self, xdmg) != 0.0f)
		{
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		float t4 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
		int t90 = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::knight_sword2_wav, 1.0f).id ();
		qc::VR_SoundVaried (G->self, t4, game::Str (t90), 1.0f, qk::ATTN_NORM);
		return;
	}
	// (a wall: a stab's mark, as a sword's point leaves)
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 0.0f);
	qc::VR_SoundVaried (G->self,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::player_axhit2_wav,
	                    1.0f,
	                    qk::ATTN_NORM);
}

// vr_armedgrunt_pose.qc:458
void VR_AGP_Strike (Ent g_, Ent p, glm::vec3 from, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Strike);
	glm::vec3 v0;
	if (!QI (qc::VR_AG_BlowLands (g_, p)))
	{
		g_.set (&qfields::vr_ag_strikes, E (g_)->vr_ag_strikes + 1.0f);
		G->vr_agp_events = G->vr_agp_events + 1.0f;
		qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::agp_s_blow_at_s_outside,
		                                           p ? E (p)->netname.id () : qstr::a_fist_s.id (),
		                                           E (E (g_)->enemy)->classname.bits ())
		                                  .bits ())));
		return;
	}
	if (p)
	{
		F (OFS_RETURN) = qc::VR_MeleeArc_Shown ();
	}
	if (p.bits () && F (OFS_RETURN))
	{
		// QVR: Show Melee Arcs: its swing red, a dot at its tip (vr_meleerules.qc)
		qc::VR_MeleeArc_ShowLanded (p);
	}
	if (G->vr_agk_on != 0.0f)
	{
		float kl = p ? E (p)->vr_ag_left : ((E (g_)->vr_ag_act_kind == 0.0f) || (E (g_)->vr_ag_act_kind == 2.0f));
		glm::vec3 kr = kl != 0.0f ? G->vr_agk_lr : G->vr_agk_rr;
		qc::VR_AGP_Body (g_);
		from = from + qc::VR_AGP_ToWorld (kl != 0.0f ? G->vr_agk_lp : G->vr_agk_rp);
		if (qbi::vlen (kr) > 0.00999999978f)
		{
			v0 = qbi::normalize (qc::VR_AGP_ToWorld (kr));
			dir = qc::VR_AG_Rotate (dir, v0, qbi::vlen (kr));
		}
	}
	if (E (g_)->enemy)
	{
		int t = E (g_)->enemy.ofs ();
		v0 = qc::VR_AI_Origin (game::self (), Ent (t));
		dir = qbi::normalize (
		    (v0 +
		     (glm::vec3 (0.0f, 0.0f, 1.0f) *
		      ((float)((int)E (t)->flags & (int)qk::FL_CLIENT) != 0.0f ? 8.0f : (E (t)->mins.z + E (t)->maxs.z) * 0.5f))) -
		    from);
	}
	int oldself = G->self.ofs ();
	G->self = g_;
	// (the directional parry reads which weapon swings: vr_dirparry.qc)
	G->vr_drp_w = p;
	float h = qk::cVR_MainHand;
	game::self ().set (&qfields::handpos, from);
	glm::vec3 a = bi::vectoangles (dir);
	a.x = 0.0f - a.x;
	game::self ().set (&qfields::handrot, a);
	game::self ().set (&qfields::shotrot, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::handvel, dir * 300.0f);
	glm::vec3 ternary_77526 = p ? qc::weaponmuzzle (p) : from + (dir * 4.0f);
	float t0 = QF (QCPP_ADDRESS (G->self, fld::muzzlepos, 658485));
	QCPP_STOREPV3 (QI (t0), ternary_77526);
	if (p)
	{
		t0 = qbi::vlen (E (G->self)->muzzlepos - from) < 4.0f;
	}
	if (p.bits () && t0)
	{
		game::self ().set (&qfields::muzzlepos, from + (dir * 24.0f));
	}
	game::self ().set (&qfields::weapon, p ? E (p)->weapon : WID_FIST);
	game::self ().set (&qfields::weaponflags, p ? E (p)->weaponflags : 0.0f);
	game::self ().set (&qfields::weaponinst, Ent (p ? E (p)->weaponinst.ofs () : G->world.ofs ()));
	bi::makevectors (a);
	qc::VRSetMeleeHitSoundPlayed (game::self (), h, 0.0f);
	float wid = E (G->self)->weapon;
	float cells = E (G->self)->ammo_cells;
	// (Mjolnir as the hammer: no lightning)
	game::self ().set (&qfields::ammo_cells, 0.0f);
	// if(wid == WID_MJOLNIR)             { HIP_FireMjolnir(h); }
	switch (qcpp_case (wid))
	{
		case 3:
			qc::HIP_FireMjolnir (h);
			// else if(wid == WID_FIST)           { W_FistMelee(h); }
			break;
		case 0:
			qc::W_FistMelee (h);
			// else if(wid == WID_AXE)            { W_FireAxe(h); }
			break;
		case 2:
			qc::W_FireAxe (h);
			// else if(wid == WID_SWORD)          { W_SwordMelee(h); }
			break;
		case 13:
			qc::W_SwordMelee (h);
			// else if(wid == WID_CROWBAR)        { W_CrowbarMelee(h); }
			break;
		case 17:
			qc::W_CrowbarMelee (h);
			// else if(wid == WID_SUPERAXE)       { W_SuperAxeMelee(h); }
			break;
		case 18:
			qc::W_SuperAxeMelee (h);
			// else if(wid == WID_CHAINSAW)       { W_ChainsawMelee(h); }
			break;
		case 14:
			qc::W_ChainsawMelee (h);
			break;
		default:
			if (E (g_)->vr_ag_act == qk::VR_AGP_THRUST && qc::VR_AGP_Bayonet (p))
			{
				qc::VR_AGP_BayonetStab (h);
			}
			else
			{
				qc::W_GunMelee (h);
			}
			break;
	}
	game::self ().set (&qfields::ammo_cells, cells);
	game::self ().set (&qfields::weaponinst, G->world);
	game::self ().set (&qfields::vr_ag_strikes, E (G->self)->vr_ag_strikes + 1.0f);
	G->vr_agp_events = G->vr_agp_events + 1.0f;
	int ternary_77534 = p ? E (p)->netname.id () : qstr::a_fist_s.id ();
	bi::vtos (from);
	qc::VR_AG_Log (game::Str (QI (
	    bi::sprintf (qstr::agp_s_blow_s_at_s, ternary_77534, F (OFS_RETURN), E (E (G->self)->enemy)->classname.bits ())
	        .bits ())));
	G->vr_drp_w = G->world;
	G->self = Ent (oldself);
}

// vr_armedgrunt_pose.qc:536
void VR_AGP_Fists (Ent g_, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Fists);
	int t0;
	glm::vec3 fist;
	g_.set (&qfields::vr_ag_readyw, qc::VR_AGP_Ease (E (g_)->vr_ag_readyw, E (g_)->enemy ? 0.75f : 0.0f, 3.0f));
	float k = E (g_)->vr_ag_readyw;
	glm::vec3 r = qk::VR_AGP_GUARD_R;
	glm::vec3 l = qk::VR_AGP_GUARD_L;
	float s = G->time - E (g_)->vr_ag_act_at;
	if (E (g_)->vr_ag_act == qk::VR_AGP_PUNCH)
	{
		qc::VR_AGP_Times (g_);
		// 0 a jab (left), 1 a cross (right), 2 a hook (left), 3 a hook (right), 4 an uppercut (right)
		float kind = E (g_)->vr_ag_act_kind;
		float left = (kind == 0.0f) || (kind == 2.0f);
		glm::vec3 sh = left != 0.0f ? qk::VR_AGP_SHOULDER_L : qk::VR_AGP_SHOULDER_R;
		glm::vec3 guard = left != 0.0f ? l : r;
		glm::vec3 tl = qc::VR_AGP_TargetLocal (game::self (), g_);
		if (kind == 4.0f)
		{
			tl.z = tl.z + 4.0f;
		}
		glm::vec3 d = tl - sh;
		glm::vec3 v0 = qbi::normalize (d);
		F (OFS_PARM0) = qbi::vlen (d) - 2.0f;
		F (OFS_PARM1) = qk::VR_AGP_ARM_REACH;
		QCPP_BUILTIN (658649, 2, 57); // min
		glm::vec3 hit = sh + (v0 * F (OFS_RETURN));
		glm::vec3 wind = guard - glm::vec3 (3.0f, 0.0f, 0.0f);
		glm::vec3 ctl = (guard + hit) * 0.5f;
		if ((kind == 2.0f) || (kind == 3.0f))
		{
			wind = guard + (left != 0.0f ? glm::vec3 (-4.0f, 8.0f, 0.0f) : glm::vec3 (-4.0f, -8.0f, 0.0f));
			ctl = sh + (left != 0.0f ? glm::vec3 (12.0f, 12.0f, 3.0f) : glm::vec3 (12.0f, -12.0f, 3.0f));
		}
		else if (kind == 4.0f)
		{
			wind = glm::vec3 (6.0f, -6.0f, 2.0f);
			ctl = glm::vec3 (13.0f, -5.0f, 3.0f);
		}
		// (the stance's share: all of it in a punch)
		float m = 1.0f;
		if (s < G->vr_agp_tw)
		{
			t0 = QI (qc::VR_Smooth (s / G->vr_agp_tw));
			fist = guard + ((wind - guard) * QF (t0));
			t0 = QI (1.0f - k);
			float t2 = s * qc::VR_AGP_Speed (g_);
			t0 = QI (QF (t0) * qc::VR_Smooth (t2 / 0.0599999987f));
			m = k + QF (t0);
		}
		else if (s < (G->vr_agp_tw + G->vr_agp_ts))
		{
			// (meleeunarmed: its strike to the blow and its follow-through each by its multiplier)
			float u = qvr::meleetell::punchFrac ((s - G->vr_agp_tw) / G->vr_agp_ts);
			float pe = qc::VR_Smooth (u);
			fist = qc::VR_AGP_Bezier (wind, ctl, hit, pe);
			if ((!E (g_)->vr_ag_act_hit) && (u >= qvr::meleetell::punchBlow))
			{
				VR_AGP_PunchBlow (g_, fist, fist - wind);
			}
		}
		else
		{
			// (meleeunarmed: a blow the strike's last frames stepped over -- its follow-through shorter than a frame --
			// lands now from its full reach, never lost)
			if (!E (g_)->vr_ag_act_hit)
			{
				VR_AGP_PunchBlow (g_, hit, hit - wind);
			}
			float u2 = ((s - G->vr_agp_tw) - G->vr_agp_ts) / G->vr_agp_tr;
			t0 = QI (qc::VR_Smooth (u2));
			fist = hit + ((guard - hit) * QF (t0));
			t0 = QI (1.0f - k);
			t0 = QI (QF (t0) * qc::VR_Smooth ((u2 - 0.600000024f) / 0.400000006f));
			m = 1.0f - QF (t0);
		}
		k = m;
		if (left != 0.0f)
		{
			l = fist;
		}
		else
		{
			r = fist;
		}
	}
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	float kg = qbi::min_ (1.0f, k / 0.75f);
	G->vr_agp_wr = 1.0f;
	glm::vec3 v4 = qc::VR_AGP_Hang (0.0f);
	glm::vec3 v7 = qc::VR_AM_Fit (g_, r);
	G->vr_agp_v = (v4 + ((v7 - v4) * kg)) - G->vr_am_anchor_at;
	G->vr_agp_flags = qk::VR_AGP_LEFT;
	G->vr_agp_wl = 1.0f;
	v4 = qc::VR_AGP_Hang (1.0f);
	v7 = qc::VR_AM_Fit (g_, l);
	G->vr_agp_vl = (v4 + ((v7 - v4) * kg)) - G->vr_am_anchor_at;
}

// vr_armedgrunt_pose.qc:623
glm::vec3 VR_AGP_Mirror (glm::vec3 v)
{
	const FnFrame frame (fnum::VR_AGP_Mirror);
	// vector(vector v) VR_AGP_Mirror = { v_y = -v_y; return v; };
	v.y = 0.0f - v.y;
	return v;
}

// vr_armedgrunt_pose.qc:626
float VR_AGP_RightSwings (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_RightSwings);
	// float(entity g) VR_AGP_RightSwings = { return !g.vr_ag_prop2 || g.vr_ag_act_hand != 1; };
	return QCPP_ENOT (E (g_)->vr_ag_prop2) || (E (g_)->vr_ag_act_hand != 1.0f);
}

// vr_armedgrunt_pose.qc:632
float VR_AGP_SwingOneHand (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_SwingOneHand);
	// (a pole weapon's thrust: both hands stay on the shaft)
	return (E (g_)->vr_ag_act == qk::VR_AGP_SWING) && p.bits () && (E (p)->weapon != WID_CHAINSAW) &&
	       QCPP_ENOT (E (g_)->vr_ag_prop2) && !qc::VR_AGP_Pole (p);
}

// vr_armedgrunt_pose.qc:646
glm::vec3 VR_AGP_PoleAim (glm::vec3 tl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_PoleAim);
	glm::vec3 d = tl - qk::VR_AGP_POLE_READY;
	d.x = qbi::max_ (d.x, 8.0f);
	return qbi::normalize (d);
}

// vr_armedgrunt_pose.qc:660
void VR_AGP_Melee (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Melee);
	float dz = 0.0f; // (read by the studio's probe below when no swing set it)
	glm::vec3 w, wfw, c, e, efw;
	float saw = E (p)->weapon == WID_CHAINSAW;
	float pole = !saw && qc::VR_AGP_Pole (p);
	g_.set (&qfields::vr_ag_readyw, qc::VR_AGP_Ease (E (g_)->vr_ag_readyw, 0.699999988f, 3.0f));
	glm::vec3 ready = saw != 0.0f ? qk::VR_AGP_SAW_READY : qk::VR_AGP_READY;
	glm::vec3 readyFw = qbi::normalize (saw != 0.0f ? qk::VR_AGP_SAW_FW : qk::VR_AGP_READY_FW);
	g_.set (&qfields::vr_agp_rdy, qc::VR_AGP_Ease (E (g_)->vr_agp_rdy, E (g_)->enemy ? 1.0f : 0.0f, 2.5f));
	float rk = qc::VR_Smooth (E (g_)->vr_agp_rdy);
	float two = qc::VR_AGP_TwoHanded (p);
	if (saw != 0.0f)
	{
		qc::VR_AGP_SawHold (g_, 0.0f);
		glm::vec3 sawCarry = G->vr_agp_sawat;
		glm::vec3 sawCarryFw = G->vr_agp_sawfw;
		qc::VR_AGP_SawHold (g_, 1.0f);
		ready = sawCarry + ((G->vr_agp_sawat - sawCarry) * rk);
		readyFw = qc::VR_AGP_Nlerp (sawCarryFw, G->vr_agp_sawfw, rk);
	}
	else if (pole != 0.0f)
	{
		qc::VR_AGP_Body (g_);
		// ready = VR_Lerp(VR_AGP_PORT, VR_AGP_POLE_READY, rk);
		ready = glm::vec3 (9.0f, -5.0f, 3.0f) + (glm::vec3 (-6.0f, 0.0f, 2.0f) * rk);
		QSETV (OFS_RETURN, qbi::normalize (qk::VR_AGP_PORT_FW));
		glm::vec3 v3 = QV (OFS_RETURN);
		QSETV (OFS_RETURN, qc::VR_AGP_PoleAim (qc::VR_AGP_TargetLocal (game::self (), g_)));
		readyFw = qc::VR_AGP_Nlerp (v3, QV (OFS_RETURN), rk);
	}
	else
	{
		qvr::meleetell::guard (VR_AGP_TellClass (g_), ready, readyFw); // (meleetell: its class's natural guard)
		glm::vec3 ternary_77524 = two != 0.0f ? qk::VR_AGP_PORT : qk::VR_AGP_CARRY_R;
		ready = ternary_77524 + ((ready - ternary_77524) * rk);
		readyFw = qc::VR_AGP_Nlerp (qbi::normalize (two != 0.0f ? qk::VR_AGP_PORT_FW : qk::VR_AGP_CARRY_R_FW), readyFw, rk);
	}
	glm::vec3 pos = ready;
	glm::vec3 fw = readyFw;
	glm::vec3 edge = glm::vec3 (1.0f, 0.0f, 0.0f);
	float s = G->time - E (g_)->vr_ag_act_at;
	if (pole && (E (g_)->vr_ag_act == qk::VR_AGP_SWING) && qc::VR_AGP_RightSwings (g_))
	{
		qc::VR_AGP_Times (g_);
		qc::VR_AGP_Body (g_);
		glm::vec3 pfw = qc::VR_AGP_PoleAim (qc::VR_AGP_TargetLocal (game::self (), g_));
		glm::vec3 pback = qk::VR_AGP_POLE_READY - (pfw * qk::VR_AGP_POLE_DRAW);
		glm::vec3 pout = qk::VR_AGP_POLE_READY + (pfw * qk::VR_AGP_POLE_REACH);
		float pts = G->vr_agp_tw + G->vr_agp_ts;
		if (s < G->vr_agp_tw)
		{
			float pu = qc::VR_Smooth (s / G->vr_agp_tw);
			pos = ready + ((pback - ready) * pu);
			fw = qc::VR_AGP_Nlerp (readyFw, pfw, pu);
		}
		else if (s < pts)
		{
			float pu1 = qc::VR_Smooth (qvr::meleetell::strikeFrac ((s - G->vr_agp_tw) / G->vr_agp_ts));
			pos = pback + ((pout - pback) * pu1);
			fw = pfw;
			if ((!E (g_)->vr_ag_act_hit) && (pu1 >= qvr::meleetell::blowEased))
			{
				g_.set (&qfields::vr_ag_act_hit, 1.0f);
				qc::VR_AGP_Body (g_);
				glm::vec3 v9 = E (g_)->origin;
				v9 = v9 + qc::VR_AGP_ToWorld (pos);
				QSETV (OFS_RETURN, qbi::normalize (qc::VR_AGP_ToWorld (pfw)));
				qc::VR_AGP_Strike (g_, p, v9, QV (OFS_RETURN));
				qc::VR_AGP_Body (g_);
			}
		}
		else
		{
			float pu2 = qc::VR_Smooth (qbi::min_ (1.0f, (s - pts) / qbi::max_ (G->vr_agp_tr, 0.00999999978f)));
			pos = pout + ((ready - pout) * pu2);
			fw = qc::VR_AGP_Nlerp (pfw, readyFw, pu2);
		}
		edge = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	else
	{
		if ((E (g_)->vr_ag_act == qk::VR_AGP_SWING || E (g_)->vr_ag_act == qk::VR_AGP_SAW) && qc::VR_AGP_RightSwings (g_))
		{
			qc::VR_AGP_Times (g_);
			glm::vec3 tl = qc::VR_AGP_TargetLocal (game::self (), g_);
			dz = qbi::min_ (12.0f, qbi::max_ (-12.0f, tl.z - 8.0f));
			float kind = E (g_)->vr_ag_act_kind;
			if (saw != 0.0f)
			{
				w = glm::vec3 (5.0f, -8.0f, 4.0f);
				wfw = glm::vec3 (0.949999988f, 0.0f, 0.300000012f);
				// (its front handle kept in reach)
				e = glm::vec3 (14.0f, -2.0f, 0.0f);
				e.z = e.z + dz;
				efw = qbi::normalize (tl - e);
				c = (w + e) * 0.5f;
			}
			else
			{
				VR_AGP_SwingKeysOf (g_, kind);
				w = G->vr_agp_kw;
				wfw = G->vr_agp_kwfw;
				c = G->vr_agp_kc;
				e = G->vr_agp_ke;
				efw = G->vr_agp_kefw;
			}
			const int tellCls = VR_AGP_TellClass (g_);
			const bool tell = E (g_)->vr_ag_act == qk::VR_AGP_SWING && !QI (saw);
			if (tell)
			{
				w = qvr::meleetell::chamberOf (tellCls, w, c); // (meleetell: drawn further back)
			}
			if (!QI (saw))
			{
				c.z = c.z + (dz * 0.5f);
				e.z = e.z + dz;
			}
			wfw = qbi::normalize (wfw);
			efw = qbi::normalize (efw);
			glm::vec3 cfw = qbi::normalize (c - qk::VR_AGP_SHOULDER_R) * 2.0f;
			edge = qbi::normalize (efw - wfw);
			float tStrike = G->vr_agp_tw + G->vr_agp_ts;
			if (s < G->vr_agp_tw)
			{
				float u = qc::VR_Smooth (tell ? qvr::meleetell::windFrac (s, G->vr_agp_tw, tellCls) : s / G->vr_agp_tw);
				pos = ready + ((w - ready) * u);
				fw = qc::VR_AGP_Nlerp (readyFw, wfw, u);
			}
			else if (s < tStrike)
			{
				// (meleetell: a swing's strike and follow-through each by its multiplier; the blow at the strike's end)
				float u1 = (s - G->vr_agp_tw) / G->vr_agp_ts;
				u1 = qc::VR_Smooth (tell ? qvr::meleetell::strikeFrac (u1) : u1);
				pos = qc::VR_AGP_Bezier (w, c, e, u1);
				fw = qbi::normalize (qc::VR_AGP_Bezier (wfw, cfw, efw, u1));
				if ((!E (g_)->vr_ag_act_hit) && (u1 >= qvr::meleetell::blowEased) && (!saw))
				{
					g_.set (&qfields::vr_ag_act_hit, 1.0f);
					qc::VR_AGP_Body (g_);
					glm::vec3 v13 = E (g_)->origin;
					glm::vec3 from = v13 + qc::VR_AGP_ToWorld (pos);
					qc::VR_AGP_Strike (g_, p, from, qbi::normalize (qc::VR_AGP_ToWorld (tl - pos)));
					qc::VR_AGP_Body (g_);
				}
			}
			else if (s < (tStrike + G->vr_agp_th))
			{
				float u3 = (s - tStrike) / qbi::max_ (G->vr_agp_th, 0.00999999978f);
				pos = e + (efw * (1.5f * qbi::sin ((u3 * 6.28319979f) * 3.0f)));
				fw = efw;
			}
			else
			{
				float u2 = qc::VR_Smooth (((s - tStrike) - G->vr_agp_th) / G->vr_agp_tr);
				pos = e + ((ready - e) * u2);
				fw = qc::VR_AGP_Nlerp (efw, readyFw, u2);
			}
		}
	}
	edge = qbi::normalize (edge - (fw * qdot (edge, fw)));
	if (qveq (edge, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		edge = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	qc::VR_AGP_Body (g_);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	G->vr_agp_wr = 1.0f;
	QSETV (OFS_RETURN, qc::VR_AM_Fit (g_, pos));
	G->vr_agp_v = QV (OFS_RETURN) - G->vr_am_anchor_at;
	if (saw == 0.0f) // (the Rig Studio's probe: meleetell::note)
	{
		qvr::meleetell::note (PROG_TO_EDICT (g_.ofs ()), VR_AGP_TellClass (g_), G->vr_am_fit_scale, G->vr_am_fit_shift, dz, pos);
	}
	if (saw != 0.0f)
	{
		QSETV (OFS_RETURN, qc::VR_AGP_SawReach (p, G->vr_agp_v + G->vr_am_anchor_at, fw));
		G->vr_agp_v = QV (OFS_RETURN) - G->vr_am_anchor_at;
	}
	G->vr_agp_fw = qc::VR_AGP_ToWorld (fw);
	G->vr_agp_up = qc::VR_AGP_ToWorld (edge);
	G->vr_agp_wo = 0.0f;
	if (pole && two)
	{
		float span = qk::VR_AGP_POLE_SPAN;
		if (E (g_)->vr_ag_act == qk::VR_AGP_SWING)
		{
			// span = max(5, min(VR_AGP_POLE_SPAN + VR_AGP_POLE_DRAW, (VR_AGP_POLE_READY + fw * VR_AGP_POLE_SPAN - pos) * fw));
			span = qbi::max_ (5.0f,
			                  qbi::min_ (15.0f, qdot ((qk::VR_AGP_POLE_READY + (fw * qk::VR_AGP_POLE_SPAN)) - pos, fw)));
		}
		G->vr_agp_flags = qk::VR_AGP_LEFT;
		G->vr_agp_wl = 1.0f;
		QSETV (OFS_RETURN, qc::VR_AM_Fit (g_, pos + (fw * span)));
		G->vr_agp_vl = QV (OFS_RETURN) - G->vr_am_anchor_at;
		G->vr_agp_polel = 1.0f;
		return;
	}
	if (!two || qc::VR_AGP_SwingOneHand (g_, p))
	{
		G->vr_agp_flags = qk::VR_AGP_LEFT;
		G->vr_agp_wl = 1.0f;
		glm::vec3 v15 = qc::VR_AGP_Hang (1.0f);
		glm::vec3 v18 = qc::VR_AM_Fit (g_, qk::VR_AGP_FREE_L);
		G->vr_agp_vl = (v15 + ((v18 - v15) * rk)) - G->vr_am_anchor_at;
		return;
	}
	if ((qc::VR_AGH_Hands (g_, p) == 2.0f) && (G->vr_agh_set == 2.0f))
	{
		// (the Weapon Holds' Two-Handed: a blade with no second grip held round the hand)
		G->vr_agp_flags = qk::VR_AGP_TWO;
	}
}

// vr_armedgrunt_pose.qc:848
void VR_AGP_MeleeLeft (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_MeleeLeft);
	float r = qc::VR_Smooth (E (g_)->vr_agp_rdy);
	glm::vec3 carry = qc::VR_AGP_Mirror (qk::VR_AGP_CARRY_R);
	glm::vec3 carryFw = qc::VR_AGP_Mirror (qk::VR_AGP_CARRY_R_FW);
	// vector pos = VR_Lerp(carry, VR_AGP_READY_L, r);
	glm::vec3 pos = carry + ((glm::vec3 (10.0f, 7.0f, 4.0f) - carry) * r);
	glm::vec3 v2 = qbi::normalize (carryFw);
	glm::vec3 readyFw = qc::VR_AGP_Nlerp (v2, qbi::normalize (qk::VR_AGP_READY_L_FW), r);
	glm::vec3 fw = readyFw;
	glm::vec3 ready = pos;
	glm::vec3 edge = glm::vec3 (1.0f, 0.0f, 0.0f);
	float s = G->time - E (g_)->vr_ag_act_at;
	if ((E (g_)->vr_ag_act == qk::VR_AGP_SWING) && (E (g_)->vr_ag_act_hand != 0.0f))
	{
		qc::VR_AGP_Times (g_);
		glm::vec3 tl = qc::VR_AGP_TargetLocal (game::self (), g_);
		float dz = qbi::min_ (12.0f, qbi::max_ (-12.0f, tl.z - 8.0f));
		VR_AGP_SwingKeysOf (g_, E (g_)->vr_ag_act_kind);
		glm::vec3 w = qc::VR_AGP_Mirror (G->vr_agp_kw);
		glm::vec3 wfw = qbi::normalize (qc::VR_AGP_Mirror (G->vr_agp_kwfw));
		glm::vec3 c = qc::VR_AGP_Mirror (G->vr_agp_kc);
		const int tellCls = VR_AGP_TellClass (g_);
		w = qvr::meleetell::chamberOf (tellCls, w, c); // (meleetell: drawn further back)
		glm::vec3 e = qc::VR_AGP_Mirror (G->vr_agp_ke);
		glm::vec3 efw = qbi::normalize (qc::VR_AGP_Mirror (G->vr_agp_kefw));
		c.z = c.z + (dz * 0.5f);
		e.z = e.z + dz;
		glm::vec3 cfw = qbi::normalize (c - qk::VR_AGP_SHOULDER_L) * 2.0f;
		edge = qbi::normalize (efw - wfw);
		float tStrike = G->vr_agp_tw + G->vr_agp_ts;
		if (s < G->vr_agp_tw)
		{
			float u = qc::VR_Smooth (qvr::meleetell::windFrac (s, G->vr_agp_tw, tellCls)); // (then its hold)
			pos = ready + ((w - ready) * u);
			fw = qc::VR_AGP_Nlerp (readyFw, wfw, u);
		}
		else if (s < tStrike)
		{
			float u1 = qc::VR_Smooth (qvr::meleetell::strikeFrac ((s - G->vr_agp_tw) / G->vr_agp_ts));
			pos = qc::VR_AGP_Bezier (w, c, e, u1);
			fw = qbi::normalize (qc::VR_AGP_Bezier (wfw, cfw, efw, u1));
			if (!E (g_)->vr_ag_act_hitl && E (g_)->vr_ag_act_hit != 2.0f && (u1 >= qvr::meleetell::blowEased))
			{
				g_.set (&qfields::vr_ag_act_hitl, 1.0f);
				qc::VR_AGP_Body (g_);
				glm::vec3 v4 = E (g_)->origin;
				v4 = v4 + qc::VR_AGP_ToWorld (pos);
				qc::VR_AGP_Strike (g_, p, v4, qbi::normalize (qc::VR_AGP_ToWorld (tl - pos)));
				g_.set (&qfields::vr_ag_strikes_l, E (g_)->vr_ag_strikes_l + 1.0f);
			}
		}
		else
		{
			float u2 = qc::VR_Smooth ((s - tStrike) / G->vr_agp_tr);
			pos = e + ((ready - e) * u2);
			fw = qc::VR_AGP_Nlerp (efw, readyFw, u2);
		}
	}
	edge = qbi::normalize (edge - (fw * qdot (edge, fw)));
	if (qveq (edge, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		edge = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	qc::VR_AGP_Body (g_);
	G->vr_agp_vl = qc::VR_AM_Fit (g_, pos);
	G->vr_agp_fwl = qc::VR_AGP_ToWorld (fw);
	G->vr_agp_upl = qc::VR_AGP_ToWorld (edge);
}

// The saw humanoid self holds in one hand, its bar from `hand` to `tip` now: what it met on its way there since last frame (a
// quick stroke goes through a player between two frames), whether anything. A player is bitten onesaw::bites times a stroke
// at most, a tenth of a second apart (VR_SAW_TICK), each an even share of vr_agrunt_saw_dmg_ogre: the same whatever the
// frame rate, and less for one who parries it (it stops) or gets out of it.
static bool oneSawBites (glm::vec3 hand, glm::vec3 tip)
{
	QCPP_VM ();
	constexpr float stepMost = 6.0f; // units its tip goes between two looks
	const Ent g_ = game::self ();
	const int most = qvr::onesaw::bites (static_cast<int> (g_->vr_ag_act_kind));
	const float share = g_->vr_ag_saw_bites < (float)most ? qvr::vr_agrunt_saw_dmg_ogre.value / (float)most : 0.0f;
	const bool swept = g_->vr_ag_saw_swept > 0.0f && G->time - g_->vr_ag_saw_swept < 0.2f;
	const glm::vec3 hand0 = swept ? g_->vr_ag_saw_hand : hand, tip0 = swept ? g_->vr_ag_saw_tip : tip;
	const int looks = (int)qbi::min_ (16.0f, 1.0f + qbi::floor (qbi::vlen (tip - tip0) / stepMost));
	for (int i = 1; i <= looks; i++)
	{
		const float u = (float)i / (float)looks;
		g_.set (&qfields::handpos, hand0 + (hand - hand0) * u);
		g_.set (&qfields::muzzlepos, tip0 + (tip - tip0) * u);
		bool landed = false;
		if (qc::VR_Chainsaw_Bite (1.0f, share, landed))
		{
			g_.set (&qfields::vr_ag_saw_bites, g_->vr_ag_saw_bites + (landed ? 1.0f : 0.0f));
			return true;
		}
	}
	return false;
}

// vr_armedgrunt_pose.qc:912
void VR_AGP_Saw (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Saw);
	float t0;
	int inst = E (p)->weaponinst.ofs ();
	float act = E (g_)->vr_ag_act == qk::VR_AGP_SAW;
	qc::VR_AGP_Times (g_);
	float s = G->time - E (g_)->vr_ag_act_at;
	float revving = (act && (s >= (G->vr_agp_tw * 0.5f))) && s < ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th);
	float cutting = (act && (s >= (G->vr_agp_tw + (G->vr_agp_ts * 0.600000024f)))) &&
	                s < ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th);
	const bool one = qc::VR_AM_OneSaw (E (g_)->vr_ag_kind);
	if (one && act != 0.0f)
	{
		cutting = s >= qvr::onesaw::cutsFrom (static_cast<int> (E (g_)->vr_ag_act_kind),
		                                      {G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_th, G->vr_agp_tr}) &&
		          s < ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th);
	}
	const float kept = one && E (g_)->health > 0.0f ? 10.0f : 0.0f; // (an ogre always has fuel left for its saw)
	if ((E (g_)->health > 0.0f) && E (g_)->enemy.bits () && (float)((int)E (E (g_)->enemy)->flags & (int)qk::FL_CLIENT))
	{
		// (alerted to you, its engine running: dropped later, running: VR_AG_DropHeld)
		g_.set (&qfields::vr_ag_saw_fought, 1.0f);
	}
	if (E (inst)->wi_clip > 0.0f || kept > 0.0f)
	{
		t0 = E (inst)->wi_clip;
		float t2 = G->frametime * (qbi::cvar_hget (G->cvarh_vr_chainsaw_idle_fuel_use) +
		                           (revving != 0.0f ? qbi::cvar_hget (G->cvarh_vr_chainsaw_fuel_use) : 0.0f));
		Ent (inst).set (&qfields::wi_clip, qbi::max_ (kept, t0 - t2));
	}
	float want = E (inst)->wi_clip <= 0.0f ? qk::VR_SAW_LOOP_NONE
	                                       : (revving != 0.0f ? qk::VR_SAW_LOOP_RUN : qk::VR_SAW_LOOP_IDLE);
	// (2: a test holding the pose)
	if (cutting && (E (inst)->wi_clip > 0.0f) && (G->time >= E (g_)->vr_ag_saw_next) && (E (g_)->vr_ag_act_hit != 2.0f))
	{
		g_.set (&qfields::vr_ag_saw_next, G->time + qk::VR_SAW_TICK);
		const SelfScope selfScope (g_);
		game::self ().set (&qfields::handpos, E (p)->origin);
		QSETV (OFS_RETURN, qc::weaponmuzzle (p));
		QSETV3 (G->self, fld::muzzlepos, 659573, QV (OFS_RETURN));
		if (!one && E (g_)->enemy && qc::VR_AG_BodiesMet (g_, 3.0f))
		{
			// (ogrereach: its lean into the cut, no nearer to be had. Two hands on a saw hold it aslant: a short-armed one's
			// (the enforcer's, the death knight's) passed beside you, its box and yours met at a corner. The bar goes over to
			// you till its tip is `near` from your middle, no further than a blow's own lean)
			constexpr float near = 8.0f;
			glm::vec3 to = qc::VR_AI_Origin (g_, E (g_)->enemy) - E (G->self)->muzzlepos;
			to.z = 0.0f;
			const float by = qbi::min_ (qbi::vlen (to) - near, qvr::vr_enemy_melee_ag_reach.value);
			if (by > 0.0f)
			{
				to = qbi::normalize (to) * by;
				game::self ().set (&qfields::handpos, E (G->self)->handpos + to);
				game::self ().set (&qfields::muzzlepos, E (G->self)->muzzlepos + to);
			}
		}
		game::self ().set (&qfields::weapon, WID_CHAINSAW);
		QSETF (G->self, fld::weaponflags, 659579, (float)((int)E (p)->weaponflags | (int)qk::QVR_WPNFLAG_SAW_RUNNING));
		game::self ().set (&qfields::weaponinst, Ent (inst));
		bi::makevectors (E (p)->v_angle);
		t0 = one ? oneSawBites (E (p)->origin, game::self ()->muzzlepos) : qc::VR_Chainsaw_Cut (qk::cVR_MainHand) != 0.0f;
		if (one && !QI (t0))
		{
			game::self ().set (&qfields::vr_ag_saw_next, 0.0f); // (looked for again next frame, not a tick later)
		}
		if (QI (t0))
		{
			want = qk::VR_SAW_LOOP_CUT;
			// (the cut's loop, at once)
			g_.set (&qfields::vr_ag_saw_snd, E (g_)->vr_ag_saw_snd == qk::VR_SAW_LOOP_CUT ? qk::VR_SAW_LOOP_CUT : -1.0f);
			G->vr_agp_events = G->vr_agp_events + 1.0f;
			QSETF (G->self, fld::vr_ag_strikes, 659601, E (G->self)->vr_ag_strikes + 1.0f);
		}
		game::self ().set (&qfields::weaponinst, G->world);
	}
	else if ((E (g_)->vr_ag_saw_snd == qk::VR_SAW_LOOP_CUT) && cutting)
	{
		// (between ticks)
		want = qk::VR_SAW_LOOP_CUT;
	}
	if (one)
	{
		g_.set (&qfields::vr_ag_saw_swept, cutting != 0.0f ? G->time : 0.0f);
		g_.set (&qfields::vr_ag_saw_hand, E (p)->origin);
		g_.set (&qfields::vr_ag_saw_tip, qc::weaponmuzzle (p));
	}
	if (want != E (g_)->vr_ag_saw_snd)
	{
		if (want == qk::VR_SAW_LOOP_NONE && E (g_)->vr_ag_saw_snd > 0.0f)
		{
			qc::sound (p, qk::CHAN_WEAPON, qc::VR_Saw_MonsterSound (E (p)->weaponflags, 0.0f), 1.0f, qk::ATTN_NORM);
		}
		else if (want != qk::VR_SAW_LOOP_NONE)
		{
			// sound(p, CHAN_WEAPON, want == VR_SAW_LOOP_CUT ? "vr/saw_cut.wav" : want == VR_SAW_LOOP_RUN ? "vr/saw_run.wav" :
			qc::sound (p, 1.0f, qc::VR_Saw_MonsterSound (E (p)->weaponflags, want), 1.0f, 1.0f);
		}
		g_.set (&qfields::vr_ag_saw_snd, want);
	}
	// The drill (its flag on the chainsaw's id): its bit turned a frame of its model's 24 spin frames at a time (11 on:
	// vr_drillspin.cpp, which turns yours) while it revs.
	const bool drill = ((int)E (p)->weaponflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0;
	if (drill)
	{
		const float turned = G->time * qbi::max_ (0.0f, qvr::vr_drill_spin_rate.value) / 15.0f;
		const bool spinning = revving != 0.0f && E (inst)->wi_clip > 0.0f;
		p.set (&qfields::frame, spinning ? 11.0f + (float)((int)turned % 24) : 0.0f);
	}

	if (want != qk::VR_SAW_LOOP_NONE && G->time >= E (g_)->vr_ag_saw_puff)
	{
		g_.set (&qfields::vr_ag_saw_puff, G->time + (revving != 0.0f ? 0.119999997f : 0.349999994f));
		glm::vec3 at = bi::modelpoint (p, E (p)->angles, drill ? glm::vec3 (8.3f, -2.6f, 14.2f) : qk::VR_SAW_EXHAUST); // (vr_chainsaw.cpp drillExhaustPoint)
		bi::particle2 (E (p)->origin + at, glm::vec3 (0.0f, 0.0f, 20.0f), qk::QVR_PARTICLE_PRESET_SAWSMOKE, 1.0f);
	}
}

// vr_armedgrunt_pose.qc:983
void VR_AGP_Geo (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Geo);
	if (E (p)->vr_agp_geo != 0.0f)
	{
		return;
	}
	p.set (&qfields::vr_agp_geo, 1.0f);
	p.set (&qfields::vr_agp_muz, bi::weapondrawnpose (p, 0.0f, 8.0f));
	p.set (&qfields::vr_agp_butt, bi::weapondrawnpose (p, 0.0f, 9.0f));
	p.set (&qfields::vr_agp_sec, bi::weapondrawnpose (p, 0.0f, 10.0f));
	qc::VR_AG_Log (game::Str (
	    QI (bi::sprintf (qstr::agarms_s_muzzle_v_butt_v,
	                     E (p)->netname.bits (),
	                     E (p)->vr_agp_muz,
	                     E (p)->vr_agp_butt,
	                     E (p)->vr_agp_sec)
	            .bits ())));
}

// vr_armedgrunt_pose.qc:997
float VR_AGP_Long (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Long);
	qc::VR_AGP_Geo (p);
	return (qvne (E (p)->vr_agp_sec, glm::vec3 (0.0f, 0.0f, 0.0f)) && (E (p)->vr_agp_sec.z < 999.0f)) ||
	       (E (p)->vr_agp_butt.x < -7.0f);
}

// vr_armedgrunt_pose.qc:1003
glm::vec3 VR_AM_Anchor (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Anchor);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	return qc::modelvertex (g_, G->vr_am_anchor);
}

// vr_armedgrunt_pose.qc:1010
glm::vec3 VR_AGP_Arc (glm::vec3 v, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Arc);
	glm::vec3 k = qc::VR_Cross (a, b);
	float s = qbi::vlen (k);
	float c = qdot (a, b);
	if (s < 9.99999975e-06f)
	{
		if (c > 0.0f)
		{
			return v;
		}
		k = qc::VR_Cross (a, qbi::fabs (a.z) < 0.899999976f ? glm::vec3 (0.0f, 0.0f, 1.0f) : glm::vec3 (1.0f, 0.0f, 0.0f));
		return qc::VR_AG_Rotate (v, qbi::normalize (k), 180.0f);
	}
	glm::vec3 v0 = k * (1.0f / s);
	return qc::VR_AG_Rotate (v, v0, bi::atan2 (s, c) * 57.2957764f);
}

// vr_armedgrunt_pose.qc:1032
void VR_AGP_TurnFrame (glm::vec3 fw0, glm::vec3 up0, glm::vec3 fw1, glm::vec3 up1, float u)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TurnFrame);
	fw0 = qbi::normalize (fw0);
	fw1 = qbi::normalize (fw1);
	glm::vec3 k = qc::VR_Cross (fw0, fw1);
	float s = qbi::vlen (k);
	float th = bi::atan2 (s, qdot (fw0, fw1)) * 57.2957764f;
	if (s < 9.99999975e-06f)
	{
		k = qc::VR_Cross (fw0,
		                  qbi::fabs (fw0.z) < 0.899999976f ? glm::vec3 (0.0f, 0.0f, 1.0f) : glm::vec3 (1.0f, 0.0f, 0.0f));
		s = qbi::vlen (k);
	}
	k = k * (1.0f / s);
	glm::vec3 upArc = qc::VR_AG_Rotate (up0, k, th);
	upArc = qbi::normalize (upArc - (fw1 * qdot (upArc, fw1)));
	glm::vec3 u1 = qbi::normalize (up1 - (fw1 * qdot (up1, fw1)));
	float t0 = qdot (qc::VR_Cross (upArc, u1), fw1);
	float r = bi::atan2 (t0, qdot (upArc, u1)) * 57.2957764f;
	G->vr_agp_sfw = qbi::normalize (qc::VR_AG_Rotate (fw0, k, th * u));
	QSETV (OFS_RETURN, qc::VR_AG_Rotate (up0, k, th * u));
	glm::vec3 up = qc::VR_AG_Rotate (QV (OFS_RETURN), G->vr_agp_sfw, r * u);
	G->vr_agp_sup = qbi::normalize (up - (G->vr_agp_sfw * qdot (up, G->vr_agp_sfw)));
}

// vr_armedgrunt_pose.qc:1058
void VR_AGP_SawHold (Ent g_, float rdy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_SawHold);
	glm::vec3 ternary;
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 g0 = qbi::normalize (G->vr_am_gun_fw);
	if (rdy != 0.0f)
	{
		glm::vec3 v0 = qbi::normalize (qk::VR_AGP_SAW_RDY_FW);
		ternary = v0;
	}
	else
	{
		ternary = qbi::normalize (g0 + glm::vec3 (0.5f, 0.0f, -0.25f));
	}
	glm::vec3 d = ternary;
	QSETV (OFS_RETURN, qc::VR_AGP_Arc (G->vr_am_grip_r - G->vr_am_sh_r, g0, d));
	glm::vec3 at = G->vr_am_sh_r + QV (OFS_RETURN);
	G->vr_agp_sawat.x = (at.x - G->vr_am_fit_shift.x) / G->vr_am_fit_scale.x;
	G->vr_agp_sawat.y = (at.y - G->vr_am_fit_shift.y) / G->vr_am_fit_scale.y;
	G->vr_agp_sawat.z = (at.z - G->vr_am_fit_shift.z) / G->vr_am_fit_scale.z;
	G->vr_agp_sawfw = d;
}

// vr_armedgrunt_pose.qc:1076
glm::vec3 VR_AGP_SawReach (Ent p, glm::vec3 at, glm::vec3 fw)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_SawReach);
	qc::VR_AGP_Geo (p);
	glm::vec3 sec = E (p)->vr_agp_sec;
	if (qveq (sec, glm::vec3 (0.0f, 0.0f, 0.0f)) || (sec.z >= 999.0f))
	{
		return at;
	}
	fw = qbi::normalize (fw);
	glm::vec3 up = qbi::normalize (glm::vec3 (0.0f, 0.0f, 1.0f) - (fw * fw.z));
	glm::vec3 side = qc::VR_Cross (up, fw);
	glm::vec3 v0 = (fw * sec.x) + (side * sec.y);
	glm::vec3 off = v0 + (up * sec.z);
	float most = qk::VR_AGP_SAW_REACH * G->vr_am_arm;
	float i = 0.0f;
	while (frame.turn () && (i < 3.0f))
	{
		glm::vec3 h = at + off;
		float d = qbi::vlen (h - G->vr_am_sh_l);
		if (d > most)
		{
			at = at - (qbi::normalize (h - G->vr_am_sh_l) * (d - most));
		}
		float mr = qk::VR_AGP_SAW_REACH_R * G->vr_am_arm;
		float dr = qbi::vlen (at - G->vr_am_sh_r);
		if (dr > mr)
		{
			at = G->vr_am_sh_r + ((at - G->vr_am_sh_r) * (mr / dr));
		}
		i = i + 1.0f;
	}
	return at;
}

// vr_armedgrunt_pose.qc:1112
void VR_AGP_Orient (glm::vec3 t, glm::vec3 b, glm::vec3 r, glm::vec3 hint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Orient);
	b = qbi::normalize (b);
	glm::vec3 x0 = qc::VR_AGP_Arc (glm::vec3 (1.0f, 0.0f, 0.0f), t, b);
	glm::vec3 z0 = qc::VR_AGP_Arc (glm::vec3 (0.0f, 0.0f, 1.0f), t, b);
	glm::vec3 r0 = qc::VR_AGP_Arc (r, t, b);
	glm::vec3 rp = r0 - (b * qdot (r0, b));
	glm::vec3 hp = hint - (b * qdot (hint, b));
	if ((qbi::vlen (rp) > 0.00100000005f) && (qbi::vlen (hp) > 0.00100000005f))
	{
		rp = qbi::normalize (rp);
		hp = qbi::normalize (hp);
		float t0 = qdot (qc::VR_Cross (rp, hp), b);
		float ang = bi::atan2 (t0, qdot (rp, hp)) * 57.2957764f;
		x0 = qc::VR_AG_Rotate (x0, b, ang);
		z0 = qc::VR_AG_Rotate (z0, b, ang);
	}
	G->vr_agp_fw = qbi::normalize (x0);
	G->vr_agp_up = qbi::normalize (z0 - (G->vr_agp_fw * qdot (z0, G->vr_agp_fw)));
}

// vr_armedgrunt_pose.qc:1132
glm::vec3 VR_AGP_InFrame (glm::vec3 l)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_InFrame);
	// vector(vector l) VR_AGP_InFrame = { return vr_agp_fw * l_x + VR_Cross(vr_agp_up, vr_agp_fw) * l_y + vr_agp_up * l_z; };
	glm::vec3 v0 = G->vr_agp_fw * l.x;
	glm::vec3 v1 = qc::VR_Cross (G->vr_agp_up, G->vr_agp_fw) * l.y;
	v0 = v0 + v1;
	return v0 + (G->vr_agp_up * l.z);
}

// vr_armedgrunt_pose.qc:1136
glm::vec3 VR_AGP_RunBob (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_RunBob);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	float running = E (g_)->frame >= G->vr_am_f_run && E (g_)->frame < (G->vr_am_f_run + 8.0f);
	g_.set (&qfields::vr_agp_runw, qc::VR_AGP_Ease (E (g_)->vr_agp_runw, running != 0.0f ? 1.0f : 0.0f, 4.0f));
	float ph = (G->time * 1.25f) * 6.28319979f;
	glm::vec3 v0 = glm::vec3 (0.0f, 0.0f, 1.0f) * ((0.800000012f * E (g_)->vr_agp_runw) * qbi::sin (ph * 2.0f));
	return v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * ((0.600000024f * E (g_)->vr_agp_runw) * qbi::sin (ph)));
}

// vr_armedgrunt_pose.qc:1147
void VR_AGP_BladeHand (Ent p, glm::vec3 fw, glm::vec3 edge)
{
	const FnFrame frame (fnum::VR_AGP_BladeHand);
	glm::vec3 ternary;
	qc::VR_AGP_Geo (p);
	if (qbi::vlen (E (p)->vr_agp_muz) > 1.0f)
	{
		glm::vec3 v0 = qbi::normalize (E (p)->vr_agp_muz);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	glm::vec3 t = ternary;
	qc::VR_AGP_Orient (t, fw, glm::vec3 (1.0f, 0.0f, 0.0f), edge);
}

// vr_armedgrunt_pose.qc:1155
glm::vec3 VR_AGP_Hang (float left)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Hang);
	glm::vec3 ternary, ternary_77509;
	if (left != 0.0f)
	{
		ternary = G->vr_am_sh_l;
	}
	else
	{
		ternary = G->vr_am_sh_r;
	}
	glm::vec3 sh = ternary;
	if (left != 0.0f)
	{
		ternary_77509 = glm::vec3 (0.300000012f, 0.150000006f, -1.0f);
	}
	else
	{
		ternary_77509 = glm::vec3 (0.300000012f, -0.150000006f, -1.0f);
	}
	glm::vec3 d = qbi::normalize (ternary_77509);
	// (its elbow bent as at rest)
	return sh + (d * ((0.800000012f * G->vr_am_arm) + 2.5f));
}

// vr_armedgrunt_pose.qc:1169
void VR_AGP_ArmsOne (Ent, Ent p, float left, float a, glm::vec3 tl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ArmsOne);
	glm::vec3 ternary, ternary_77516;
	qc::VR_AGP_Geo (p);
	if (left != 0.0f)
	{
		ternary = G->vr_am_sh_l;
	}
	else
	{
		ternary = G->vr_am_sh_r;
	}
	glm::vec3 sh = ternary;
	float reach = G->vr_am_arm + 2.0f;
	if (left != 0.0f)
	{
		ternary_77516 = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	else
	{
		ternary_77516 = glm::vec3 (0.0f, -1.0f, 0.0f);
	}
	glm::vec3 side = ternary_77516;
	// (the gun's sights at its eyes' line, the hand below them)
	const qvr::onesaw::AimHold at1 = qvr::onesaw::aimHold (static_cast<int> (G->vr_am_kind));
	glm::vec3 sh2 = sh - glm::vec3 (0.0f, 0.0f, at1.below * G->vr_am_arm);
	glm::vec3 hold = sh2 + (qbi::normalize (tl - sh2) * (at1.out * reach));
	glm::vec3 low = sh + (qbi::normalize (glm::vec3 (0.349999994f, 0.0f, -0.939999998f) + (side * 0.150000006f)) *
	                      (0.899999976f * reach));
	low = sh + (qbi::normalize (glm::vec3 (0.349999994f, 0.0f, -0.939999998f) + (side * 0.349999994f)) *
	            (0.800000012f * reach));
	glm::vec3 at = low + ((hold - low) * a);
	// (a long gun's muzzle kept off the floor)
	glm::vec3 v2 = qvr::onesaw::hanging (low.z, E (p)->vr_agp_muz.x, side);
	glm::vec3 v3 = qbi::normalize (tl - at);
	glm::vec3 d = qbi::normalize (v2 + ((v3 - v2) * a));
	qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), d, glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
	if (a > 0.0f)
	{
		v2 = at + qc::VR_AGP_InFrame (E (p)->vr_agp_muz);
		v2 = qbi::normalize (tl - v2);
		d = qbi::normalize (d + ((v2 - d) * a));
		qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), d, glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
	}
	G->vr_agp_gunat = at;
}

// vr_armedgrunt_pose.qc:1200
glm::vec3 VR_AGP_SecondReach (Ent p, glm::vec3 at, float most)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_SecondReach);
	qc::VR_AGP_Geo (p);
	glm::vec3 sec = E (p)->vr_agp_sec;
	if (qveq (sec, glm::vec3 (0.0f, 0.0f, 0.0f)) || (sec.z >= 999.0f))
	{
		return at;
	}
	glm::vec3 off = qc::VR_AGP_InFrame (sec);
	// (the right hand's own: nearer, the off wrist bends past what it takes)
	float reachL = most;
	float i = 0.0f;
	while (frame.turn () && (i < 3.0f))
	{
		glm::vec3 h = at + off;
		float d = qbi::vlen (h - G->vr_am_sh_l);
		if (d <= reachL)
		{
			return at;
		}
		at = at - (qbi::normalize (h - G->vr_am_sh_l) * (d - reachL));
		glm::vec3 fromSh = at - G->vr_am_sh_r;
		if (qbi::vlen (fromSh) > most)
		{
			glm::vec3 v0 = qbi::normalize (fromSh) * most;
			at = G->vr_am_sh_r + v0;
		}
		i = i + 1.0f;
	}
	return at;
}

// vr_armedgrunt_pose.qc:1229
void VR_AGP_ArmsGun (Ent g_, Ent p, Ent pL)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ArmsGun);
	float ternary_77551, t0;
	glm::vec3 ternary_77508, gR, v0;
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	if (qvne (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		g_.set (&qfields::vr_ag_aimdir, E (g_)->vr_ag_aim);
	}
	g_.set (&qfields::vr_ag_aimw,
	        qc::VR_AGP_Ease (E (g_)->vr_ag_aimw,
	                         qvne (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f)) ? 1.0f : 0.0f,
	                         qvne (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f)) ? 7.0f : 4.0f));
	float a = qc::VR_Smooth (E (g_)->vr_ag_aimw);
	qc::VR_AGP_Body (g_);
	if (E (g_)->enemy)
	{
		v0 = qc::VR_AGP_TargetLocal (game::self (), g_);
		ternary_77508 = v0;
	}
	else
	{
		ternary_77508 = glm::vec3 (200.0f, 0.0f, 10.0f);
	}
	glm::vec3 tl = ternary_77508;
	if (qvne (E (g_)->vr_ag_aimdir, glm::vec3 (0.0f, 0.0f, 0.0f)) && p.bits ())
	{
		v0 = qc::VR_AGP_ToLocal (E (p)->origin - E (g_)->origin);
		glm::vec3 v1 = qc::VR_AGP_ToLocal (E (g_)->vr_ag_aimdir);
		tl = v0 + (v1 * qbi::max_ (64.0f, qbi::vlen (tl)));
	}
	v0.x = tl.x;
	v0.y = tl.y;
	v0.z = 0.0f;
	float fl = qbi::vlen (v0);
	if ((fl > 1.0f) && (tl.x < (fl * 0.865999997f)))
	{
		float ty = tl.y > 0.0f ? 0.5f : -0.5f;
		tl.x = fl * 0.865999997f;
		tl.y = fl * ty;
	}
	float scale = G->vr_am_arm / 16.7000008f;
	if (pL.bits () || G->vr_agp_onehand || !qc::VR_AGP_Long (p))
	{
		qc::VR_AGP_ArmsOne (g_, p, 0.0f, a, tl);
		gR = G->vr_agp_gunat;
	}
	else
	{
		glm::vec3 g0 = qbi::normalize (G->vr_am_gun_fw);
		glm::vec3 butt = E (p)->vr_agp_butt;
		butt.x = qbi::min_ (butt.x, -0.5f * G->vr_am_arm);
		glm::vec3 pocket = G->vr_am_sh_r + (glm::vec3 (1.5f, 2.5f, -1.5f) * scale);
		float sh = a * qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agarms_shoulder)));
		v0 = qbi::normalize (g0 + glm::vec3 (0.5f, 0.0f, -0.25f));
		glm::vec3 d = qbi::normalize (
		    v0 + ((qbi::normalize (tl - (G->vr_am_grip_r + ((pocket - G->vr_am_grip_r) * sh))) - v0) * a));
		qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), d, glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
		QSETV (OFS_RETURN, qc::VR_AGP_Arc (G->vr_am_grip_r - G->vr_am_sh_r, g0, d));
		v0 = G->vr_am_sh_r + QV (OFS_RETURN);
		gR = v0 + (((pocket - qc::VR_AGP_InFrame (butt)) - v0) * sh);
		if (a > 0.0f)
		{
			d = qbi::normalize (d + ((qbi::normalize (tl - (gR + qc::VR_AGP_InFrame (E (p)->vr_agp_muz))) - d) * a));
			qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), d, glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
			QSETV (OFS_RETURN, qc::VR_AGP_Arc (G->vr_am_grip_r - G->vr_am_sh_r, g0, d));
			v0 = G->vr_am_sh_r + QV (OFS_RETURN);
			gR = v0 + (((pocket - qc::VR_AGP_InFrame (butt)) - v0) * sh);
		}
		glm::vec3 fromSh = gR - G->vr_am_sh_r;
		float most = 0.920000017f * (G->vr_am_arm + 2.5f);
		if (qbi::vlen (fromSh) > most)
		{
			gR = G->vr_am_sh_r + (qbi::normalize (fromSh) * most);
		}
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_second_reach) != 0.0f)
		{
			v0 = qc::VR_AGP_SecondReach (p, gR, most);
			gR = v0 + ((gR - v0) * a);
		}
	}
	glm::vec3 fwR = G->vr_agp_fw;
	glm::vec3 upR = G->vr_agp_up;
	float k = 1.0f - ((G->time - (pL ? E (p)->vr_ag_kick_at : E (g_)->vr_ag_kick_at)) / 0.200000003f);
	glm::vec3 right = qc::VR_Cross (fwR, upR);
	if ((k > 0.0f) && ((pL ? E (p)->vr_ag_kick_at : E (g_)->vr_ag_kick_at) > 0.0f))
	{
		// Keep both hands in step with the engine pose in vr_builtins_agpose.inc.
		t0 = qvr::agpose::shotKick (static_cast<int> (E (p)->weapon), k);
		float kk = t0 * (qc::VR_AG_Class (E (p)->weapon) == 3.0f ? 1.5f : 1.0f);
		gR = (gR - (fwR * (3.0f * kk))) + (glm::vec3 (0.0f, 0.0f, 1.0f) * kk);
		fwR = qc::VR_AG_Rotate (fwR, right, 12.0f * kk);
		upR = qc::VR_AG_Rotate (upR, right, 12.0f * kk);
	}
	float hk = qc::VR_AG_KickLeft (p);
	if (hk > 0.0f)
	{
		fwR = qc::VR_AG_Rotate (fwR, right, hk);
		upR = qc::VR_AG_Rotate (upR, right, hk);
	}
	if (E (g_)->vr_agp_rl_at > 0.0f)
	{
		t0 = G->time - E (g_)->vr_agp_rl_at;
		ternary_77551 = t0 / qbi::max_ (0.100000001f, qc::VR_AG_ReloadTime (g_));
	}
	else
	{
		ternary_77551 = -1.0f;
	}
	float rl = ternary_77551;
	if ((rl >= 0.0f) && (rl <= 1.0f) && QCPP_ENOT (pL))
	{
		float s = qbi::sin (rl * 3.14159274f);
		fwR = qc::VR_AG_Rotate (fwR, right, -25.0f * s);
		upR = qc::VR_AG_Rotate (upR, right, -25.0f * s);
		upR = qc::VR_AG_Rotate (upR, fwR, -30.0f * s);
		gR = gR + (glm::vec3 (1.0f, 2.0f, -1.0f) * s);
		glm::vec3 belt = G->vr_am_sh_l + (glm::vec3 (3.0f, -4.0f, -15.0f) * scale);
		G->vr_agp_fw = fwR;
		G->vr_agp_up = upR;
		glm::vec3 magL = E (p)->vr_agp_muz * 0.400000006f;
		if (qvne (E (p)->vr_agp_sec, glm::vec3 (0.0f, 0.0f, 0.0f)) && (E (p)->vr_agp_sec.z < 999.0f))
		{
			magL = E (p)->vr_agp_sec;
		}
		glm::vec3 mag = gR + qc::VR_AGP_InFrame (magL);
		float u = rl < 0.400000006f ? qc::VR_Smooth (rl / 0.400000006f)
		                            : 1.0f - qc::VR_Smooth ((rl - 0.400000006f) / 0.449999988f);
		G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_LEFT);
		G->vr_agp_wl = 1.0f;
		G->vr_agp_vl = (mag + ((belt - mag) * u)) - G->vr_am_anchor_at;
	}
	G->vr_agp_wr = 1.0f;
	G->vr_agp_v = gR - G->vr_am_anchor_at;
	G->vr_agp_fw = qc::VR_AGP_ToWorld (fwR);
	G->vr_agp_up = qc::VR_AGP_ToWorld (upR);
	G->vr_agp_wo = 0.0f;
	if (pL)
	{
		qc::VR_AGP_ArmsOne (g_, pL, 1.0f, a, tl);
		glm::vec3 gL = G->vr_agp_gunat;
		glm::vec3 fwL = G->vr_agp_fw;
		glm::vec3 upL = G->vr_agp_up;
		float kl = 1.0f - ((G->time - E (pL)->vr_ag_kick_at) / 0.200000003f);
		if (kl > 0.0f && E (pL)->vr_ag_kick_at > 0.0f)
		{
			glm::vec3 rightL = qc::VR_Cross (fwL, upL);
			float kkl = qvr::agpose::shotKick (static_cast<int> (E (pL)->weapon), kl);
			gL = (gL - (fwL * (3.0f * kkl))) + (glm::vec3 (0.0f, 0.0f, 1.0f) * kkl);
			fwL = qc::VR_AG_Rotate (fwL, rightL, 12.0f * kkl);
			upL = qc::VR_AG_Rotate (upL, rightL, 12.0f * kkl);
		}
		G->vr_agp_fwl = qc::VR_AGP_ToWorld (fwL);
		G->vr_agp_upl = qc::VR_AGP_ToWorld (upL);
		G->vr_agp_fw = qc::VR_AGP_ToWorld (fwR);
		G->vr_agp_up = qc::VR_AGP_ToWorld (upR);
		G->vr_agp_wl = 1.0f;
		G->vr_agp_vl = gL - G->vr_am_anchor_at;
		// vr_agp_flags = VR_AGP_LEFT | VR_AGP_LEFTWPN;
		G->vr_agp_flags = 10.0f;
	}
}

// vr_armedgrunt_pose.qc:1416
void VR_AGP_Phase (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Phase);
	qc::VR_AGP_Times (g_);
	float s = G->time - E (g_)->vr_ag_act_at;
	float tS = G->vr_agp_tw + G->vr_agp_ts;
	float punch = E (g_)->vr_ag_act == qk::VR_AGP_PUNCH;
	// (the saw's bar held still in its cut)
	float follow = E (g_)->vr_ag_act == qk::VR_AGP_SAW ? 0.0f : 1.0f;
	// (the blow: VR_AGP_Fists', VR_AGP_Melee's)
	float h = punch != 0.0f ? 0.800000012f : 0.550000012f;
	G->vr_agp_ww = 0.0f;
	G->vr_agp_wf = 0.0f;
	if (s < G->vr_agp_tw)
	{
		G->vr_agp_ww = qc::VR_Smooth (E (g_)->vr_ag_act == qk::VR_AGP_SWING
		                                  ? qvr::meleetell::windFrac (s, G->vr_agp_tw, VR_AGP_TellClass (g_))
		                                  : s / G->vr_agp_tw);
		return;
	}
	if (s < tS)
	{
		float u = (s - G->vr_agp_tw) / G->vr_agp_ts;
		if (E (g_)->vr_ag_act == qk::VR_AGP_SWING)
		{
			u = qvr::meleetell::strikeFrac (u); // (meleetell: its strike and follow-through each by its multiplier)
		}
		else if (punch != 0.0f)
		{
			u = qvr::meleetell::punchFrac (u); // (meleeunarmed: a punch's)
		}
		if (!QI (punch))
		{
			u = qc::VR_Smooth (u);
		}
		if (u < h)
		{
			// (fastest as it passes the blow)
			G->vr_agp_ww = punch != 0.0f ? 1.0f - qc::VR_Smooth (u / h) : qbi::cos ((1.57079995f * u) / h);
			return;
		}
		G->vr_agp_wf = follow * (punch != 0.0f ? qc::VR_Smooth ((u - h) / (1.0f - h))
		                                       : qbi::sin ((1.57079995f * (u - h)) / (1.0f - h)));
		return;
	}
	if (s < (tS + G->vr_agp_th))
	{
		G->vr_agp_wf = follow;
		return;
	}
	G->vr_agp_wf = follow * (1.0f - qc::VR_Smooth (((s - tS) - G->vr_agp_th) / qbi::max_ (G->vr_agp_tr, 0.00999999978f)));
}

// vr_armedgrunt_pose.qc:1458
float VR_AGP_TorsoNow (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TorsoNow);
	glm::vec3 w, f, draw, elbow;
	if (VR_QC_AgOneSawTorso (PROG_TO_EDICT (g_.ofs ())))
	{
		return 1.0f;
	}
	G->vr_agp_tq = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agp_drawr = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agp_drawl = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agp_elr = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agp_ell = glm::vec3 (0.0f, 0.0f, 0.0f);
	float act = E (g_)->vr_ag_act;
	// (meleetell: its sideways stance near its enemy, a melee weapon held, the weapon's shoulder back; the engine's
	// agTorsoNow too; 0 off)
	float stance = 0.0f;
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_strike_torso) > 0.0f && E (g_)->health > 0.0f && !E (g_)->vr_ag_tug_pl &&
	    (act == 0.0f || act == qk::VR_AGP_SWING))
	{
		const Ent prop = E (g_)->vr_ag_prop;
		if (prop && qc::VR_AG_Class (E (prop)->weapon) == 1.0f &&
		    E (prop)->weapon != 14.0f) // (VR_AG_CLASS_MELEE; not the chainsaw)
		{
			// (meleesmooth: its distance from where it is drawn; the engine's agTorsoNow too)
			const glm::vec3 tl = qc::VR_AGP_TargetLocal (game::self (), g_) -
			                     qc::VR_AGP_ToLocal (qvr::meleetell::drawnLag (PROG_TO_EDICT (g_.ofs ())));
			stance = qvr::meleetell::stanceYaw (qc::VR_Smooth (E (g_)->vr_agp_rdy),
			                                    qbi::vlen (glm::vec3 (tl.x, tl.y, 0.0f))) *
			         qbi::cvar_hget (G->cvarh_vr_agrunt_strike_torso) * (1.0f - qbi::min_ (1.0f, E (g_)->vr_agk_tugw));
		}
	}
	if ((act != qk::VR_AGP_PUNCH) && (act != qk::VR_AGP_SWING) && (act != qk::VR_AGP_SAW))
	{
		if (stance != 0.0f)
		{
			G->vr_agp_tq = glm::vec3 (-stance, 0.0f, 0.0f);
			return 1.0f;
		}
		// (a bayonet's thrust: its body all its Bayonet Thrust keys', thrusttune)
		return 0.0f;
	}
	float torso = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_torso);
	float shoulder = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_shoulder);
	if ((torso <= 0.0f) && (shoulder <= 0.0f))
	{
		return 0.0f;
	}
	qc::VR_AGP_Phase (g_);
	float left = 0.0f;
	float both = 0.0f;
	float kind = E (g_)->vr_ag_act_kind;
	if (act == qk::VR_AGP_PUNCH)
	{
		left = (kind == 0.0f) || (kind == 2.0f);
		// a jab
		switch (qcpp_case (kind))
		{
			case 0:
				w = glm::vec3 (-6.0f, -1.0f, -1.0f);
				f = glm::vec3 (12.0f, 4.0f, 2.0f);
				draw = glm::vec3 (-2.0f, 0.0f, 1.0f);
				elbow = glm::vec3 (-1.0f, -0.300000012f, -0.5f);
				// a cross
				break;
			case 1:
				w = glm::vec3 (-16.0f, -3.0f, -3.0f);
				f = glm::vec3 (26.0f, 6.0f, 4.0f);
				draw = glm::vec3 (-4.0f, 0.0f, 1.0f);
				elbow = glm::vec3 (-1.0f, -0.400000006f, -0.300000012f);
				// an uppercut
				break;
			case 4:
				w = glm::vec3 (-12.0f, 8.0f, 5.0f);
				f = glm::vec3 (16.0f, -7.0f, -4.0f);
				draw = glm::vec3 (-2.0f, 0.0f, -4.0f);
				elbow = glm::vec3 (-0.600000024f, -0.300000012f, -1.0f);
				// a hook
				break;
			default:
				w = glm::vec3 (-22.0f, 0.0f, -4.0f);
				f = glm::vec3 (30.0f, 4.0f, 5.0f);
				draw = glm::vec3 (-2.0f, -3.0f, 1.0f);
				elbow = glm::vec3 (-0.300000012f, -1.0f, 0.5f);
				break;
		}
	}
	else if (act == qk::VR_AGP_SAW)
	{
		w = glm::vec3 (-14.0f, -5.0f, -2.0f);
		f = glm::vec3 (0.0f, 0.0f, 0.0f);
		draw = glm::vec3 (-4.0f, 0.0f, 0.0f);
		elbow = glm::vec3 (-1.0f, -0.5f, -0.300000012f);
		// overhead (raised high already)
	}
	else
	{
		switch (qcpp_case (kind))
		{
			case 0:
				w = glm::vec3 (-14.0f, -9.0f, -7.0f);
				f = glm::vec3 (12.0f, 15.0f, 6.0f);
				draw = glm::vec3 (0.0f, 0.0f, 0.0f);
				elbow = glm::vec3 (-0.400000006f, -0.699999988f, 0.800000012f);
				// diagonal
				break;
			case 1:
				w = glm::vec3 (-28.0f, -5.0f, -8.0f);
				f = glm::vec3 (24.0f, 10.0f, 8.0f);
				draw = glm::vec3 (-5.0f, -1.0f, 4.0f);
				elbow = glm::vec3 (-0.5f, -0.800000012f, 0.600000024f);
				// horizontal
				break;
			case 2:
				w = glm::vec3 (-32.0f, 0.0f, -3.0f);
				f = glm::vec3 (28.0f, 4.0f, 3.0f);
				draw = glm::vec3 (-5.0f, -2.0f, 1.0f);
				elbow = glm::vec3 (-0.600000024f, -0.800000012f, 0.300000012f);
				// backhand (its hand out, off the chest)
				break;
			default:
				w = glm::vec3 (16.0f, 4.0f, 5.0f);
				f = glm::vec3 (-20.0f, -5.0f, -6.0f);
				draw = glm::vec3 (3.0f, 3.0f, 1.0f);
				elbow = glm::vec3 (0.300000012f, -0.600000024f, 0.5f);
				break;
		}
		float t0 = E (g_)->vr_ag_prop.bits ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGP_Heavy (E (g_)->vr_ag_prop);
		}
		if (t0 && F (OFS_RETURN))
		{
			w = w * 1.14999998f;
			f = f * 1.14999998f;
		}
		w = w * qvr::meleetell::twist (); // (meleetell: its shoulders turned plainer to the chamber's side)
		if (E (g_)->vr_ag_prop2)
		{
			left = E (g_)->vr_ag_act_hand == 1.0f;
			// (a scissor: the twists cancel, the lean stays)
			both = E (g_)->vr_ag_act_hand == 2.0f;
		}
	}
	float v = E (g_)->vr_ag_act_var;
	float a = 0.800000012f + (0.400000006f * v);
	float v2 = v * 7.30999994f;
	float b = 0.800000012f + (0.400000006f * (v2 - qbi::floor (v2)));
	float side = left != 0.0f ? -1.0f : 1.0f;
	float twist = both != 0.0f ? 0.0f : 1.0f;
	G->vr_agp_tq.x = (((((w.x * G->vr_agp_ww) + (f.x * G->vr_agp_wf)) * a) * torso) * side) * twist;
	G->vr_agp_tq.y = (((w.y * G->vr_agp_ww) + (f.y * G->vr_agp_wf)) * b) * torso;
	G->vr_agp_tq.z = (((((w.z * G->vr_agp_ww) + (f.z * G->vr_agp_wf)) * b) * shoulder) * side) * twist;
	if (stance != 0.0f)
	{
		G->vr_agp_tq.x = G->vr_agp_tq.x - (stance * (1.0f - G->vr_agp_ww) *
		                                   (1.0f - G->vr_agp_wf)); // (its stance, given way to the swing's turn)
	}
	draw = draw * ((G->vr_agp_ww * shoulder) * b);
	QSETV (OFS_RETURN, qbi::normalize (elbow));
	elbow = QV (OFS_RETURN) * ((0.800000012f * G->vr_agp_ww) * qbi::min_ (1.0f, shoulder));
	if ((!left) || both)
	{
		G->vr_agp_drawr = draw;
		G->vr_agp_elr = elbow;
	}
	if (left || both)
	{
		G->vr_agp_drawl = qc::VR_AGP_Mirror (draw);
		G->vr_agp_ell = qc::VR_AGP_Mirror (elbow);
	}
	return 1.0f;
}

// vr_armedgrunt_pose.qc:1543
glm::vec3 VR_AGP_TurnDir (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TurnDir);
	glm::vec3 v0;
	if (qvne (G->vr_agp_tq, G->vr_agp_trq))
	{
		G->vr_agp_trq = G->vr_agp_tq;
		float r = G->vr_agp_tq.z * 0.0174532924f;
		float p = G->vr_agp_tq.y * 0.0174532924f;
		float y = G->vr_agp_tq.x * 0.0174532924f;
		float t0 = qbi::cos (r);
		float t1 = qbi::cos (p);
		float t90 = qbi::cos (y);
		v0.x = t0;
		v0.y = t1;
		v0.z = t90;
		G->vr_agp_trc = v0;
		t0 = qbi::sin (r);
		t1 = qbi::sin (p);
		float t91 = qbi::sin (y);
		v0.x = t0;
		v0.y = t1;
		v0.z = t91;
		G->vr_agp_trs = v0;
	}
	return bi::turnrpy (d, G->vr_agp_trc, G->vr_agp_trs);
}

// vr_armedgrunt_pose.qc:1560
glm::vec3 VR_AGP_TurnPose (Ent g_, glm::vec3 posL, glm::vec3 handL)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TurnPose);
	glm::vec3 piv = qc::VR_AM_Fit (g_, qk::VR_AGP_WAIST);
	// (meleesmooth: the waist where the body is drawn, as posL and handL are; the engine's agTurnPose too)
	const glm::vec3 shift = qvr::meleetell::turnShift (PROG_TO_EDICT (g_.ofs ()), handL);
	const glm::vec3 pivR = piv + shift * G->vr_agp_wr;
	const glm::vec3 pivL = piv + shift * G->vr_agp_wl;
	piv = piv + shift;
	glm::vec3 o = qc::VR_AM_Fit (g_, glm::vec3 (0.0f, 0.0f, 0.0f));
	float fr = 1.0f;
	float fl = 1.0f;
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 mv = handL - G->vr_am_anchor_at;
	fr = qbi::min_ (1.0f,
	                qbi::max_ (0.0f,
	                           ((0.850000024f * G->vr_am_arm) - qbi::vlen (posL - (G->vr_am_sh_r + mv))) /
	                               (0.200000003f * G->vr_am_arm)));
	float t0 = 0.850000024f * G->vr_am_arm;
	t0 = t0 - qbi::vlen (((handL * G->vr_agp_wl) + G->vr_agp_vl) - (G->vr_am_sh_l + mv));
	fl = qbi::min_ (1.0f, qbi::max_ (0.0f, t0 / (0.200000003f * G->vr_am_arm)));
	glm::vec3 pr = posL + ((qc::VR_AM_Fit (g_, G->vr_agp_drawr) - o) * fr);
	pr = pivR + qc::VR_AGP_TurnDir (pr - pivR);
	glm::vec3 v0 = (handL * G->vr_agp_wl) + G->vr_agp_vl;
	glm::vec3 pl = v0 + ((qc::VR_AM_Fit (g_, G->vr_agp_drawl) - o) * fl);
	pl = pivL + qc::VR_AGP_TurnDir (pl - pivL);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 moved = handL - G->vr_am_anchor_at;
	float far_ = qbi::vlen (posL - (G->vr_am_sh_r + moved));
	glm::vec3 sh = piv + qc::VR_AGP_TurnDir ((G->vr_am_sh_r + moved) - piv);
	if (qbi::vlen (pr - sh) > far_)
	{
		pr = sh + (qbi::normalize (pr - sh) * far_);
	}
	far_ = qbi::vlen (((handL * G->vr_agp_wl) + G->vr_agp_vl) - (G->vr_am_sh_l + moved));
	sh = piv + qc::VR_AGP_TurnDir ((G->vr_am_sh_l + moved) - piv);
	if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFT) && (qbi::vlen (pl - sh) > far_))
	{
		pl = sh + (qbi::normalize (pl - sh) * far_);
	}
	G->vr_agp_v = G->vr_agp_v + (pr - posL);
	G->vr_agp_vl = pl - (handL * G->vr_agp_wl);
	qc::VR_AGP_Body (g_);
	G->vr_agp_fw = qc::VR_AGP_ToWorld (qc::VR_AGP_TurnDir (qc::VR_AGP_ToLocal (G->vr_agp_fw)));
	G->vr_agp_up = qc::VR_AGP_ToWorld (qc::VR_AGP_TurnDir (qc::VR_AGP_ToLocal (G->vr_agp_up)));
	if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFTWPN) != 0.0f)
	{
		G->vr_agp_fwl = qc::VR_AGP_ToWorld (qc::VR_AGP_TurnDir (qc::VR_AGP_ToLocal (G->vr_agp_fwl)));
		G->vr_agp_upl = qc::VR_AGP_ToWorld (qc::VR_AGP_TurnDir (qc::VR_AGP_ToLocal (G->vr_agp_upl)));
	}
	return pr;
}

// vr_armedgrunt_pose.qc:1625
float VR_AGK_Class (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Class);
	if (!p)
	{
		return VR_AGK_FISTS;
	}
	float c = qc::VR_AG_Class (E (p)->weapon);
	if (E (p)->weapon == armed::chainsaw && qc::VR_AM_OneSaw (E (g_)->vr_ag_kind))
	{
		return 4.0f; // (VR_AGK_SAW: in one hand, whatever its other holds)
	}
	if (E (g_)->vr_ag_prop2)
	{
		// return c == VR_AG_CLASS_MELEE ? VR_AGK_TWOMELEE : VR_AGK_TWOGUNS;
		if (c == VR_AG_CLASS_MELEE)
		{
			return 5.0f;
		}
		return 6.0f;
	}
	if (c == VR_AG_CLASS_MELEE)
	{
		if ((E (p)->weapon != WID_CHAINSAW) && qc::VR_AGP_Pole (p))
		{
			// (a pole weapon: its own keys on VR_AGP_Melee's pole pose)
			return VR_AGK_POLE;
		}
		// return p.weapon == WID_CHAINSAW ? VR_AGK_SAW : (VR_AGP_TwoHanded(p) ? VR_AGK_MELEE2 : VR_AGK_SWORD + <p's meleetell class>);
		// (rigsplit: one-handed its readable swing's class: VR_AGK_SWORD 23, VR_AGK_AXE 24, VR_AGK_HAMMER 25)
		if (E (p)->weapon == WID_CHAINSAW)
		{
			return 4.0f;
		}
		return qc::VR_AGP_TwoHanded (p) != 0.0f
		           ? VR_AGK_MELEE2
		           : 23.0f + (float)qvr::meleetell::weaponClass (qc::VR_AGP_Heavy (p) != 0.0f,
		                                                         E (p)->weapon,
		                                                         qc::VR_ADMelee_Kind (E (p)->weaponflags));
	}
	int t0 = QI (qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 1000.0f);
	t0 = QI (QF (t0) + qc::VR_AGH_Code (p));
	glm::vec3 h = bi::weapondrawnpose (G->world, QF (t0), 24.0f);
	// return h_z ? h_z : VR_AGK_GUN;
	if (h.z != 0.0f)
	{
		return h.z;
	}
	return 1.0f;
}

// vr_armedgrunt_pose.qc:1650
float VR_AGK_IsGun (float cls_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_IsGun);
	bool t1 = cls_ == VR_AGK_TWOGUNS;
	return (cls_ == VR_AGK_GUN) || t1 || ((cls_ >= VR_AGK_PISTOL) && (cls_ <= VR_AGK_WIDOWMAKER));
}

// vr_armedgrunt_pose.qc:1658
void VR_AGK_Add (float code, float w, float mirror)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Add);
	float ternary;
	glm::vec3 v0;
	if (w <= 0.00100000005f)
	{
		return;
	}
	if (G->vr_agk_rep != 0.0f)
	{
		// (an enforcer's code past 2^16: its float's fraction in steps of 1/128)
		float wr = qbi::min_ (w, 0.99000001f);
		if (mirror != 0.0f)
		{
			ternary = 0.0f - (code + wr);
		}
		else
		{
			ternary = code + wr;
		}
		bi::weapondrawnpose (G->vr_agk_repent, ternary, 23.0f);
	}
	// (the key looked up once: its parts in vr_agk_k_*)
	glm::vec3 has = bi::agposekey (code);
	if (has.x == 0.0f)
	{
		return;
	}
	glm::vec3 rp = G->vr_agk_k_rp;
	glm::vec3 rr = G->vr_agk_k_rr;
	glm::vec3 lp = G->vr_agk_k_lp;
	glm::vec3 lr = G->vr_agk_k_lr;
	glm::vec3 er = G->vr_agk_k_er;
	glm::vec3 el = G->vr_agk_k_el;
	glm::vec3 t = G->vr_agk_k_t;
	if (mirror != 0.0f)
	{
		glm::vec3 k = rp;
		rp = qc::VR_AGP_Mirror (lp);
		lp = qc::VR_AGP_Mirror (k);
		k = rr;
		v0.x = 0.0f - lr.x;
		v0.y = lr.y;
		v0.z = 0.0f - lr.z;
		rr = v0;
		v0.x = 0.0f - k.x;
		v0.y = k.y;
		v0.z = 0.0f - k.z;
		lr = v0;
		k = er;
		er = qc::VR_AGP_Mirror (el);
		el = qc::VR_AGP_Mirror (k);
		v0.x = 0.0f - t.x;
		v0.y = t.y;
		v0.z = 0.0f - t.z;
		t = v0;
	}
	G->vr_agk_rp = G->vr_agk_rp + (rp * w);
	G->vr_agk_rr = G->vr_agk_rr + (rr * w);
	G->vr_agk_lp = G->vr_agk_lp + (lp * w);
	G->vr_agk_lr = G->vr_agk_lr + (lr * w);
	G->vr_agk_er = G->vr_agk_er + (er * w);
	G->vr_agk_el = G->vr_agk_el + (el * w);
	G->vr_agk_t = G->vr_agk_t + (t * w);
	if (!QI (mirror))
	{
		G->vr_agk_gp = G->vr_agk_gp + (G->vr_agk_k_gp * w);
		G->vr_agk_gr = G->vr_agk_gr + (G->vr_agk_k_gr * w);
	}
	G->vr_agk_on = 1.0f;
}

// vr_armedgrunt_pose.qc:1713
float VR_AGK_Mode (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Mode);
	glm::vec3 m = bi::weapondrawnpose (G->world, code, 27.0f);
	return qbi::rint (m.x);
}

// vr_armedgrunt_pose.qc:1724
void VR_AGK_Blend (Ent g_, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Blend);
	glm::vec3 v0;
	qc::VR_AGP_Times (g_);
	v0.x = G->vr_agp_tw;
	v0.y = G->vr_agp_ts;
	v0.z = G->vr_agp_th;
	glm::vec3 b = bi::agstrikeblend (code, G->time - E (g_)->vr_ag_act_at, v0, G->vr_agp_tr);
	G->vr_agk_ba = b.x;
	G->vr_agk_bb = b.y;
	G->vr_agk_bf = b.z;
}

// vr_armedgrunt_pose.qc:1734
void VR_AGK_AddBlend (float code, float mirror)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_AddBlend);
	if (G->vr_agk_ba >= 0.0f)
	{
		qc::VR_AGK_Add (code + G->vr_agk_ba, 1.0f - G->vr_agk_bf, mirror);
	}
	if (G->vr_agk_bb >= 0.0f)
	{
		qc::VR_AGK_Add (code + G->vr_agk_bb, G->vr_agk_bf, mirror);
	}
}

// vr_armedgrunt_pose.qc:1747
void VR_AGK_Keys (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Keys);
	float wa;
	G->vr_agk_rp = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_rr = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_lp = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_lr = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_er = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_el = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_t = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_gp = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_gr = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_thr_rp = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agk_mode = 0.0f;
	G->vr_agk_on = 0.0f;
	G->vr_agk_rep = E (g_)->vr_agk_live;
	G->vr_agk_repent = g_;
	float cls_ = qc::VR_AGK_Class (g_, p);
	float base = (qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * VR_AGK_KIND) + (cls_ * VR_AGK_CLASS);
	float t0 = qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 100.0f;
	glm::vec3 st = bi::weapondrawnpose (G->world, t0 + cls_, 28.0f);
	G->vr_agk_stretch = st.x * qc::VR_AGK_TugStretch (g_);
	// (the cast's: its Cast key, his off hand's palm at you; VR_AGP_CAST)
	float wc = 0.0f;
	if (E (g_)->vr_ag_act == qk::VR_AGP_CAST)
	{
		qc::VR_AGP_Times (g_);
		float sc = G->time - E (g_)->vr_ag_act_at;
		wc = sc < G->vr_agp_tw
		         ? qc::VR_Smooth (sc / G->vr_agp_tw)
		         : (sc < (G->vr_agp_tw + G->vr_agp_ts)
		                ? 1.0f
		                : 1.0f - qc::VR_Smooth (
		                             ((sc - G->vr_agp_tw) - G->vr_agp_ts) / qbi::max_ (G->vr_agp_tr, 0.00999999978f)));
	}
	// (the pickup's: its bend's)
	float wp = 0.0f;
	if ((E (g_)->vr_ag_took_at > 0.0f) && p.bits ())
	{
		if (G->time < E (g_)->vr_ag_took_grab)
		{
			wp = qc::VR_Smooth ((G->time - E (g_)->vr_ag_took_at) /
			                    qbi::max_ (0.00999999978f, E (g_)->vr_ag_took_grab - E (g_)->vr_ag_took_at));
		}
		else
		{
			wp = 1.0f - qc::VR_Smooth ((G->time - E (g_)->vr_ag_took_grab) / qk::VR_AG_LIFT_TIME);
		}
	}
	if (cls_ == VR_AGK_FISTS)
	{
		wa = qbi::min_ (1.0f, E (g_)->vr_ag_readyw / 0.75f);
	}
	else
	{
		if (qc::VR_AGK_IsGun (cls_) != 0.0f)
		{
			wa = qc::VR_Smooth (E (g_)->vr_ag_aimw);
		}
		else
		{
			wa = qc::VR_Smooth (E (g_)->vr_agp_rdy);
			// (the stances under either key: the Pickup's or the Cast's, each in their place)
		}
	}
	wp = qbi::max_ (0.0f, wp - wc) + wc;
	qc::VR_AGK_Add (base, (1.0f - wp) * (1.0f - wa), 0.0f);
	// VR_AGK_Add(base + VR_AGK_AIM * VR_AGK_POSE, (1 - wp) * wa, FALSE);
	qc::VR_AGK_Add (base + 10.0f, (1.0f - wp) * wa, 0.0f);
	float wrun = ((1.0f - wp) * E (g_)->vr_agp_runw) * (1.0f - wa);
	// VR_AGK_Add(base + VR_AGK_RUN * VR_AGK_POSE, wrun, FALSE);
	qc::VR_AGK_Add (base + 20.0f, wrun, 0.0f);
	// VR_AGK_Add(base + VR_AGK_PICKUP * VR_AGK_POSE, wp - wc, FALSE);
	qc::VR_AGK_Add (base + 30.0f, wp - wc, 0.0f);
	// VR_AGK_Add(base + VR_AGK_CAST * VR_AGK_POSE, wc, FALSE);
	qc::VR_AGK_Add (base + 40.0f, wc, 0.0f);
	G->vr_agk_gun = 0.0f;
	if (p)
	{
		F (OFS_RETURN) = qc::VR_AGK_IsGun (cls_);
	}
	if ((p.bits () && F (OFS_RETURN)) && (cls_ != VR_AGK_TWOGUNS))
	{
		G->vr_agk_gun = 1.0f;
	}
	if (G->vr_agk_gun != 0.0f)
	{
		// float mp = VR_AGK_Mode(base + VR_AGK_PICKUP * VR_AGK_POSE);
		float mp = qc::VR_AGK_Mode (base + 30.0f);
		// float mr = VR_AGK_Mode(base + VR_AGK_RUN * VR_AGK_POSE);
		float mr = qc::VR_AGK_Mode (base + 20.0f);
		// float mc = VR_AGK_Mode(base + VR_AGK_CAST * VR_AGK_POSE);
		float mc = qc::VR_AGK_Mode (base + 40.0f);
		if ((wc >= 0.5f) && mc)
		{
			// (the Cast's: Free, his off hand off the gun to cast)
			G->vr_agk_mode = mc;
		}
		else if (((wp - wc) >= 0.5f) && mp)
		{
			G->vr_agk_mode = mp;
		}
		else if (((1.0f - wp) * wa) >= 0.5f)
		{
			// vr_agk_mode = VR_AGK_Mode(base + VR_AGK_AIM * VR_AGK_POSE);
			G->vr_agk_mode = qc::VR_AGK_Mode (base + 10.0f);
		}
		else if ((((1.0f - wp) * E (g_)->vr_agp_runw) >= 0.5f) && mr)
		{
			G->vr_agk_mode = mr;
		}
		else
		{
			G->vr_agk_mode = qc::VR_AGK_Mode (base);
		}
	}
	float act = E (g_)->vr_ag_act;
	const bool oneSaw = cls_ == 4.0f && qc::VR_AM_OneSaw (E (g_)->vr_ag_kind);
	if (oneSaw && act == qk::VR_AGP_SWING)
	{
		return; // (its other hand's blade swung: the saw's keys are its saw's strokes')
	}
	t0 = (act == qk::VR_AGP_PUNCH) || (act == qk::VR_AGP_SWING);
	float t2 = act == qk::VR_AGP_SAW;
	if (t0 || t2)
	{
		float k = E (g_)->vr_ag_act_kind;
		// float pose = VR_AGK_SAWTHRUST;
		float pose = oneSaw ? static_cast<float> (qvr::onesaw::strokePose (static_cast<int> (k))) : 18.0f;
		float mir = 0.0f;
		if (act == qk::VR_AGP_PUNCH)
		{
			pose = k == 0.0f ? VR_AGK_JAB : (k == 1.0f ? VR_AGK_CROSS : (k == 4.0f ? VR_AGK_UPPERCUT : VR_AGK_HOOK));
			// (a left hook: the right's mirrored)
			mir = k == 2.0f;
		}
		else if (act == qk::VR_AGP_SWING)
		{
			// (a pole weapon: its one thrust)
			pose = cls_ == VR_AGK_POLE ? VR_AGK_THRUST : VR_AGK_OVERHEAD + qbi::min_ (3.0f, k);
			t0 = E (g_)->vr_ag_prop2.bits ();
			if (QI (t0))
			{
				t2 = E (g_)->vr_ag_act_hand == 2.0f;
			}
			if (t0 && t2)
			{
				pose = VR_AGK_DUAL;
			}
			else if (E (g_)->vr_ag_prop2)
			{
				mir = E (g_)->vr_ag_act_hand == 1.0f;
			}
		}
		qc::VR_AGK_Blend (g_, base + (pose * VR_AGK_POSE));
		qc::VR_AGK_AddBlend (base + (pose * VR_AGK_POSE), mir);
		return;
	}
	if ((act == qk::VR_AGP_THRUST) && G->vr_agk_gun)
	{
		glm::vec3 rp0 = G->vr_agk_rp;
		// VR_AGK_Blend(g, base + VR_AGK_BAYONET * VR_AGK_POSE);
		qc::VR_AGK_Blend (g_, base + 210.0f);
		// VR_AGK_AddBlend(base + VR_AGK_BAYONET * VR_AGK_POSE, FALSE);
		qc::VR_AGK_AddBlend (base + 210.0f, 0.0f);
		G->vr_agk_thr_rp = G->vr_agk_rp - rp0;
		G->vr_agk_rp = rp0;
		return;
	}
	if (act == qk::VR_AGP_SHOVE)
	{
		float sb = base;
		if (G->vr_agk_gun && (cls_ != VR_AGK_PISTOL) && (qc::VR_AGH_Hands (g_, p) == 1.0f))
		{
			// sb = VR_AM_PoseKind(g.vr_ag_kind) * VR_AGK_KIND + VR_AGK_PISTOL * VR_AGK_CLASS;
			sb = (qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * VR_AGK_KIND) + 17000.0f;
		}
		// sb = sb + VR_AGK_SHOVE * VR_AGK_POSE;
		sb = sb + 200.0f;
		qc::VR_AGK_Blend (g_, sb);
		qc::VR_AGK_AddBlend (sb, 0.0f);
		float wka = G->vr_agk_ba >= 0.0f ? 1.0f - G->vr_agk_bf : 0.0f;
		float wkb = G->vr_agk_bb >= 0.0f ? G->vr_agk_bf : 0.0f;
		if (G->vr_agk_gun && (G->vr_agk_gun != 0.0f) && ((wka + wkb) >= 0.5f))
		{
			float ph = wkb > wka ? G->vr_agk_bb : G->vr_agk_ba;
			float ms = qc::VR_AGK_Mode (sb + ph);
			if (ms != 0.0f)
			{
				G->vr_agk_mode = ms;
			}
		}
	}
}

// vr_armedgrunt_pose.qc:1909
void VR_AGK_Query (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Query);
	float t0 = qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 100.0f;
	glm::vec3 h = bi::weapondrawnpose (g_, t0 + qc::VR_AGK_Class (g_, p), 19.0f);
	G->vr_agk_hpose = h.x;
	G->vr_agk_hphase = h.y;
	G->vr_agk_hplay = h.z;
}

// vr_armedgrunt_pose.qc:1920
float VR_AGK_KeyTime (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_KeyTime);
	glm::vec3 v0;
	v0.x = G->vr_agp_tw;
	v0.y = G->vr_agp_ts;
	v0.z = G->vr_agp_th;
	return bi::agkeytime (code, v0, G->vr_agp_tr);
}

// vr_armedgrunt_pose.qc:1927
void VR_AGK_TellTimes (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_TellTimes);
	glm::vec3 v0;
	v0.x = G->vr_agp_tw;
	v0.y = G->vr_agp_ts;
	v0.z = G->vr_agp_th;
	g_.set (&qfields::vr_rs_times, v0);
	g_.set (&qfields::vr_rs_trec, G->vr_agp_tr);
}

// vr_armedgrunt_pose.qc:1935
void VR_AGK_Hold (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Hold);
	int t0;
	float pose = G->vr_agk_hpose;
	float cls_ = qc::VR_AGK_Class (g_, p);
	float was = E (g_)->vr_agk_held;
	g_.set (&qfields::vr_agk_held, 1.0f);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	if (!G->vr_agk_tgt)
	{
		G->vr_agk_tgt = Ent (bi::spawn ().ofs ());
		G->vr_agk_tgt.set (&qfields::classname, qstr::vr_agk_target);
	}
	float gun = qc::VR_AGK_IsGun (cls_);
	float aimed = (pose == 1.0f) || (pose == VR_AGK_CAST) || (pose >= 10.0f);
	bi::setorigin (G->vr_agk_tgt,
	               (E (g_)->origin + (G->v_forward * (gun != 0.0f ? 200.0f : 40.0f))) + glm::vec3 (0.0f, 0.0f, 10.0f));
	if (E (g_)->vr_rs_aimon != 0.0f)
	{
		// (the Rig Studio's aim target: an enemy's point standing there)
		bi::setorigin (G->vr_agk_tgt, E (g_)->vr_rs_aim);
	}
	g_.set (&qfields::enemy, Ent (aimed != 0.0f ? G->vr_agk_tgt.ofs () : G->world.ofs ()));
	g_.set (&qfields::vr_ag_aim, aimed && gun ? G->v_forward : glm::vec3 (0.0f, 0.0f, 0.0f));
	if ((aimed && gun) && E (g_)->vr_rs_aimon)
	{
		// (as VR_AG_AimDir from its gun, no error)
		g_.set (&qfields::vr_ag_aim, qbi::normalize (E (g_)->vr_rs_aim - (p ? E (p)->origin : E (g_)->origin)));
	}
	g_.set (&qfields::vr_ag_aimw, aimed != 0.0f ? 1.0f : 0.0f);
	g_.set (&qfields::vr_agp_rdy, aimed != 0.0f ? 1.0f : 0.0f);
	g_.set (&qfields::vr_ag_readyw, cls_ == VR_AGK_FISTS ? (aimed != 0.0f ? 0.75f : 0.0f) : 0.699999988f);
	g_.set (&qfields::vr_agp_runw, pose == 2.0f ? 1.0f : 0.0f);
	if (pose == 2.0f)
	{
		g_.set (&qfields::frame, G->vr_am_f_run + 2.0f);
	}
	if ((pose == 3.0f) && p.bits ())
	{
		g_.set (&qfields::frame, (G->vr_am_f_take + qbi::max_ (1.0f, G->vr_am_n_take)) - 1.0f);
		g_.set (&qfields::vr_ag_took_at, G->time - 5.0f);
		g_.set (&qfields::vr_ag_took_grab, G->time - 0.00100000005f);
		// (its weapon in its hand already: no take run, VR_AG_PlaceProp)
		g_.set (&qfields::vr_ag_took_done, 1.0f);
		g_.set (&qfields::vr_ag_took_org,
		        ((E (g_)->origin + (G->v_forward * 18.0f)) + (G->v_right * 4.0f)) + glm::vec3 (0.0f, 0.0f, -22.0f));
		g_.set (&qfields::vr_ag_took_fw, G->v_forward);
		g_.set (&qfields::vr_ag_took_up, glm::vec3 (0.0f, 0.0f, 1.0f));
	}
	else
	{
		g_.set (&qfields::vr_ag_took_at, 0.0f);
	}
	glm::vec3 tl = bi::weapondrawnpose (g_, -1.0f, 19.0f);
	if (pose == VR_AGK_CAST)
	{
		g_.set (&qfields::vr_ag_act, qk::VR_AGP_CAST);
		g_.set (&qfields::vr_ag_act_at, (G->time - qk::VR_AGP_CAST_RAISE) - 0.00999999978f);
		g_.set (&qfields::vr_ag_act_hit, 2.0f);
		g_.set (&qfields::vr_ag_act_tick, G->time);
		g_.set (&qfields::vr_ag_act_speed, 1.0f);
		qc::VR_AGP_Times (g_);
		qc::VR_AGK_TellTimes (g_);
		if (tl.z != 0.0f)
		{
			g_.set (&qfields::vr_ag_act_at, G->time - tl.y);
		}
	}
	else if (E (g_)->vr_ag_act == qk::VR_AGP_CAST)
	{
		g_.set (&qfields::vr_ag_act, 0.0f);
	}
	if (pose < 10.0f)
	{
		g_.set (&qfields::vr_agk_play, G->vr_agk_hplay);
		return;
	}
	// g.vr_ag_act = pose == 20 ? VR_AGP_SHOVE : pose == VR_AGK_BAYONET ? VR_AGP_THRUST : pose <= 13 ? VR_AGP_PUNCH :
	g_.set (&qfields::vr_ag_act,
	        pose == 20.0f
	            ? qk::VR_AGP_SHOVE
	            : (pose == 21.0f
	                   ? qk::VR_AGP_THRUST
	                   : (pose <= 13.0f ? qk::VR_AGP_PUNCH : (pose == 18.0f ? qk::VR_AGP_SAW : qk::VR_AGP_SWING))));
	g_.set (&qfields::vr_ag_act_kind,
	        pose == 10.0f
	            ? 0.0f
	            : (pose == 11.0f
	                   ? 1.0f
	                   : (pose == 12.0f
	                          ? 3.0f
	                          : (pose == 13.0f
	                                 ? 4.0f
	                                 : (pose == 18.0f ? 0.0f
	                                                  : (pose == 19.0f ? 2.0f : (pose >= 20.0f ? 0.0f : pose - 14.0f)))))));
	const int stroke = cls_ == 4.0f && qc::VR_AM_OneSaw (E (g_)->vr_ag_kind)
	                       ? qvr::onesaw::strokeOf (static_cast<int> (pose))
	                       : -1;
	if (stroke >= 0)
	{
		// (the ogre's saw in one hand: each of its strokes by its own keys' pose)
		g_.set (&qfields::vr_ag_act, armed::actSaw);
		g_.set (&qfields::vr_ag_act_kind, static_cast<float> (stroke));
	}
	g_.set (&qfields::vr_ag_act_hand, pose == 19.0f ? 2.0f : 0.0f);
	g_.set (&qfields::vr_ag_act_var, 0.5f);
	// (no blow dealt, no cut)
	g_.set (&qfields::vr_ag_act_hit, 2.0f);
	g_.set (&qfields::vr_ag_act_hitl, 1.0f);
	g_.set (&qfields::vr_ag_act_tick, G->time);
	if (tl.z != 0.0f)
	{
		g_.set (&qfields::vr_ag_act_speed, 1.0f);
		qc::VR_AGP_Times (g_);
		qc::VR_AGK_TellTimes (g_);
		g_.set (&qfields::vr_ag_act_at, G->time - tl.y);
		g_.set (&qfields::vr_agk_play, G->vr_agk_hplay);
		g_.set (&qfields::vr_agk_play_end, 0.0f);
		return;
	}
	float play = was && (G->vr_agk_hplay != E (g_)->vr_agk_play);
	if (play || (G->time >= E (g_)->vr_agk_play_end))
	{
		g_.set (&qfields::vr_ag_act_speed, tl.x);
	}
	qc::VR_AGP_Times (g_);
	if (play != 0.0f)
	{
		// (Play: the strike from its start, in place)
		g_.set (&qfields::vr_ag_act_at, G->time);
		float t90 = qc::VR_AGP_Length (g_);
		g_.set (&qfields::vr_agk_play_end, (G->time + t90) + 0.400000006f);
		t0 = QI (qc::VR_AGP_Speed (g_));
		bi::dprint (bi::sprintf (qstr::agk_the_studio_plays_its_strike, pose, t0, qc::VR_AGP_Length (g_)));
	}
	g_.set (&qfields::vr_agk_play, G->vr_agk_hplay);
	if (G->time >= E (g_)->vr_agk_play_end)
	{
		// g.vr_ag_act_at = time - VR_AGK_KeyTime(VR_AM_PoseKind(g.vr_ag_kind) * VR_AGK_KIND + cls * VR_AGK_CLASS + pose * VR_AGK_POSE +
		t0 = QI (qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 100000.0f);
		float t92 = qc::VR_AGK_KeyTime (((QF (t0) + (cls_ * 1000.0f)) + (pose * 10.0f)) + G->vr_agk_hphase);
		g_.set (&qfields::vr_ag_act_at, G->time - t92);
	}
}

// vr_armedgrunt_pose.qc:2054
void VR_AGK_Release (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Release);
	bi::dprint (qstr::agk_the_studio_s_hold_let);
	g_.set (&qfields::vr_agk_held, 0.0f);
	g_.set (&qfields::vr_ag_took_at, 0.0f);
	g_.set (&qfields::vr_ag_act, 0.0f);
	g_.set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::enemy, G->world);
}

// vr_armedgrunt_pose.qc:2083
void VR_AGK_TargetPain (Ent self, Ent, float)
{
	const FnFrame frame (fnum::VR_AGK_TargetPain);
	// void(entity attacker, float damage) VR_AGK_TargetPain = { self.health = 100000; };
	self.set (&qfields::health, 100000.0f);
}

// vr_armedgrunt_pose.qc:2084
void VR_AGK_TargetDie (Ent self)
{
	const FnFrame frame (fnum::VR_AGK_TargetDie);
	// void() VR_AGK_TargetDie = { self.health = 100000; }; // (th_die is a void(): no arguments)
	self.set (&qfields::health, 100000.0f);
}

// vr_armedgrunt_pose.qc:2086
Ent VR_AGK_LiveTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_LiveTarget);
	if (!G->vr_agk_ltgt)
	{
		G->vr_agk_ltgt = Ent (bi::spawn ().ofs ());
		G->vr_agk_ltgt.set (&qfields::classname, qstr::vr_agk_live_target);
		G->vr_agk_ltgt.set (&qfields::netname, qstr::the_pose_studio_s_target);
		// (its AI shoots only with a clear shot at it: CheckAttack)
		G->vr_agk_ltgt.set (&qfields::solid, qk::SOLID_BBOX);
		G->vr_agk_ltgt.set (&qfields::movetype, qk::MOVETYPE_NONE);
		G->vr_agk_ltgt.set (&qfields::takedamage, qk::DAMAGE_AIM);
		G->vr_agk_ltgt.set (&qfields::th_pain, game::Fn (fnum::VR_AGK_TargetPain));
		G->vr_agk_ltgt.set (&qfields::th_die, game::Fn (fnum::VR_AGK_TargetDie));
		G->vr_agk_ltgt.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
		bi::setsize (G->vr_agk_ltgt, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 24.0f));
	}
	G->vr_agk_ltgt.set (&qfields::health, 100000.0f);
	return G->vr_agk_ltgt;
}

// vr_armedgrunt_pose.qc:2106
void VR_AGK_LiveEnd (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_LiveEnd);
	g_.set (&qfields::vr_agk_live, 0.0f);
	g_.set (&qfields::enemy, G->world);
	g_.set (&qfields::vr_ag_act, 0.0f);
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (g_, E (g_)->vr_agk_home);
	QSETF (g_, fld::angles_y, 662036, E (g_)->vr_agk_home_yaw);
	if (E (g_)->vr_agk_live_hp > 0.0f)
	{
		g_.set (&qfields::health, E (g_)->vr_agk_live_hp);
	}
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (QF (pl) && (float)((int)G->vr_agk_live_cheats & (int)1.0f))
	{
		Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_GODMODE));
	}
	if (QF (pl) && (float)((int)G->vr_agk_live_cheats & (int)2.0f))
	{
		Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_NOTARGET));
	}
	G->vr_agk_live_cheats = 0.0f;
	if (G->vr_agk_ltgt)
	{
		bi::setorigin (G->vr_agk_ltgt, E (g_)->vr_agk_home + glm::vec3 (0.0f, 0.0f, 4000.0f));
	}
}

// vr_armedgrunt_pose.qc:2135
void VR_AGK_Live (Ent g_, Ent p, float loop)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Live);
	float t1 = F (77529); // (read before written on a path: the VM's slot)
	float t2 = F (87049); // (read before written on a path: the VM's slot)
	glm::vec3 at;
	if (E (g_)->vr_agk_live_t == G->time)
	{
		// (two weapons: called for each)
		return;
	}
	g_.set (&qfields::vr_agk_live_t, G->time);
	int tg = qc::VR_AGK_LiveTarget ().ofs ();
	float t0 = !E (g_)->vr_agk_live;
	if (!QI (t0))
	{
		t1 = E (g_)->vr_agk_live_n != G->vr_agk_hplay;
	}
	if (t0 || t1)
	{
		if (!QI (E (g_)->vr_agk_live))
		{
			g_.set (&qfields::vr_agk_home, E (g_)->origin);
			g_.set (&qfields::vr_agk_home_yaw, E (g_)->angles.y);
			g_.set (&qfields::vr_agk_live_hp, E (g_)->health);
			t0 = E (g_)->vr_ag_prop != G->world;
			g_.set (&qfields::vr_agk_live_armed, t0);
			int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
			if (pl)
			{
				t0 = !(float)((int)E (pl)->flags & (int)qk::FL_GODMODE);
			}
			t0 = QF (pl) && t0;
			if (QI (t0))
			{
				t0 = (float)((int)E (pl)->flags | (int)qk::FL_GODMODE);
				Ent (pl).set (&qfields::flags, t0);
				G->vr_agk_live_cheats = (float)((int)G->vr_agk_live_cheats | (int)1.0f);
			}
			if (pl)
			{
				t0 = !(float)((int)E (pl)->flags & (int)qk::FL_NOTARGET);
			}
			if (QF (pl) && t0)
			{
				Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)qk::FL_NOTARGET));
				G->vr_agk_live_cheats = (float)((int)G->vr_agk_live_cheats | (int)2.0f);
			}
		}
		else
		{
			t0 = E (g_)->vr_ag_prop.bits ();
			if (!QI (t0))
			{
				t1 = !E (g_)->vr_agk_live_armed;
			}
			if (t0 || t1)
			{
				bi::setorigin (g_, E (g_)->vr_agk_home);
			}
		}
		g_.set (&qfields::vr_agk_live, 1.0f);
		g_.set (&qfields::vr_agk_live_n, G->vr_agk_hplay);
		g_.set (&qfields::vr_agk_live_at, G->time);
		g_.set (&qfields::vr_agk_live_hits, 0.0f);
		g_.set (&qfields::vr_agk_live_knock, 0.0f);
		// (its AI on again)
		t1 = QF (QCPP_ADDRESS (g_, fld::nextthink, 662153));
		QCPP_STOREP (QI (t1), QI (G->time + 0.0500000007f));
	}
	float len = loop == 0.0f ? 19.0f : (loop == 2.0f ? 3.0f : (loop == 4.0f ? 3.5f : (loop == 5.0f ? 5.0f : 7.0f)));
	float s = G->time - E (g_)->vr_agk_live_at;
	if (s >= len)
	{
		g_.set (&qfields::vr_agk_live_at, G->time);
		s = 0.0f;
		g_.set (&qfields::vr_agk_live_hits, 0.0f);
		g_.set (&qfields::vr_agk_live_knock, 0.0f);
		t0 = E (g_)->vr_ag_prop.bits ();
		if (!QI (t0))
		{
			t1 = !E (g_)->vr_agk_live_armed;
		}
		if (t0 || t1)
		{
			// (back on its spot after a pickup's walk)
			bi::setorigin (g_, E (g_)->vr_agk_home);
		}
	}
	float u = loop == 3.0f ? 8.0f : (loop == 4.0f ? 9.5f + s : (loop == 5.0f ? 15.0f + s : s));
	t0 = ((loop == 2.0f) && (s == 0.0f)) && p.bits ();
	t1 = E (p)->weaponinst.bits ();
	if (t0 && t1 && (qc::VR_AG_ClipOf (game::self (), E (p)->weapon, E (p)->weaponinst) > 0.0f))
	{
		// (its next shot a reload)
		E (p)->weaponinst.set (&qfields::wi_clip, 0.0f);
	}
	g_.set (&qfields::health, 1000.0f);
	g_.set (&qfields::vr_ag_reserve, qbi::max_ (E (g_)->vr_ag_reserve, 50.0f));
	glm::vec3 home = E (g_)->vr_agk_home;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->vr_agk_home_yaw);
	bi::traceline (home + glm::vec3 (0.0f, 0.0f, 16.0f),
	               (home + (G->v_forward * 600.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f),
	               1.0f,
	               g_);
	glm::vec3 far_ = (G->trace_endpos - (G->v_forward * 40.0f)) - glm::vec3 (0.0f, 0.0f, 16.0f);
	if (u < 7.0f)
	{
		float a = (u * (u < 3.5f ? 50.0f : -50.0f)) + (u < 3.5f ? 0.0f : 350.0f);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
		at = (home + (G->v_forward * 220.0f)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * (130.0f * qbi::sin (u * 0.899999976f)));
	}
	else if (u < 9.5f)
	{
		at = far_;
	}
	else if (u < 13.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * ((u - 9.5f) * 40.0f));
		// (within its reach: its strikes)
		at = E (g_)->origin + (G->v_forward * 44.0f);
	}
	else
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		at = E (g_)->origin + (G->v_forward * (u < 15.0f ? 160.0f : 300.0f));
	}
	bi::setorigin (Ent (tg), at);
	if (E (g_)->enemy.ofs () != tg)
	{
		const SelfScope selfScope (g_);
		game::self ().set (&qfields::enemy, Ent (tg));
		qc::FoundTarget (game::self ());
	}
	t1 = u >= 13.1999998f;
	t0 = (loop == 0.0f) && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_agk_live_hits;
		t2 = 1.0f + qbi::floor ((u - 13.1999998f) / 0.699999988f);
		t1 = t1 < t2;
	}
	if (t0 && t1 && (E (g_)->vr_agk_live_hits < 3.0f))
	{
		QSETF (g_, fld::vr_agk_live_hits, 662330, E (g_)->vr_agk_live_hits + 1.0f);
		qc::T_Damage (g_, Ent (tg), Ent (tg), 3.0f);
		g_.set (&qfields::health, 1000.0f);
	}
	t0 = u >= 15.0f && !E (g_)->vr_agk_live_knock;
	t1 = E (g_)->vr_ag_prop.bits ();
	if (t0 && t1)
	{
		g_.set (&qfields::vr_agk_live_knock, 1.0f);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 60.0f));
		qc::VR_AG_Disarm (g_, G->v_forward, 120.0f, qstr::the_pose_studio);
	}
	t0 = !E (g_)->vr_agk_live_knock;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_prop.bits ();
		if (!QI (t1))
		{
			t2 = !E (g_)->vr_agk_live_armed;
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		bi::setorigin (g_, home);
		g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// vr_armedgrunt_pose.qc:2252
void VR_AGP_LeftBlade (Ent g_, Ent pL)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_LeftBlade);
	qc::VR_AGP_MeleeLeft (g_, pL);
	glm::vec3 keepFw = G->vr_agp_fw;
	glm::vec3 keepUp = G->vr_agp_up;
	qc::VR_AGP_BladeHand (pL, G->vr_agp_fwl, G->vr_agp_upl);
	G->vr_agp_fwl = G->vr_agp_fw;
	G->vr_agp_upl = G->vr_agp_up;
	G->vr_agp_fw = keepFw;
	G->vr_agp_up = keepUp;
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// (MeleeLeft's grip: fitted to its body already)
	G->vr_agp_vl = G->vr_agp_vl - G->vr_am_anchor_at;
	G->vr_agp_wl = 1.0f;
	// vr_agp_flags = VR_AGP_LEFT | VR_AGP_LEFTWPN;
	G->vr_agp_flags = 10.0f;
}

// vr_armedgrunt_pose.qc:2278
float VR_AGP_LodIdle (Ent g_, float still)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_LodIdle);
	float t1 = !G->vr_agp_quiet;
	return (!still) && t1 && (E (g_)->health > 0.0f) && !E (g_)->vr_ag_act && (E (g_)->vr_ag_took_at <= 0.0f) &&
	       !E (g_)->vr_agk_held && !E (g_)->vr_agk_live && (E (g_)->vr_ag_aimw <= 0.0f) &&
	       (E (g_)->vr_agp_lod_pose < G->time) && (E (g_)->enemy == E (g_)->vr_agp_lod_en) && !bi::isragdoll (g_);
}

// vr_armedgrunt_pose.qc:2284
float VR_AGP_Lod (Ent g_, float still)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Lod);
	float t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod);
	float t1 = (t0 != 0.0f) && (E (g_)->vr_agp_rdy <= 0.0f);
	float skip = t0 && t1 && qc::VR_AGP_LodIdle (g_, still);
	if (skip != 0.0f)
	{
		float lodFrames = qbi::floor (qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod_frames));
		// float every = (g.enemy || g.vr_ag_prop.weapon == WID_CHAINSAW) ? min(2, lodFrames) : lodFrames;
		t0 = E (g_)->enemy.bits ();
		if (!QI (t0))
		{
			t1 = E (E (g_)->vr_ag_prop)->weapon == 14.0f;
		}
		float every = t0 || t1 ? qbi::min_ (2.0f, lodFrames) : lodFrames;
		skip = every >= 2.0f && E (g_)->vr_agp_lod_skip < (every - 1.0f);
	}
	if (skip != 0.0f)
	{
		skip = bi::unseenfar (g_, qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod_near), E (g_)->vr_ag_prop);
	}
	if (skip != 0.0f)
	{
		g_.set (&qfields::vr_agp_lod_skip, E (g_)->vr_agp_lod_skip + 1.0f);
		return skip;
	}
	G->vr_agp_lod_dt = E (g_)->vr_agp_lod_skip > 0.0f && E (g_)->vr_agp_lod_pose > 0.0f
	                       ? G->time - E (g_)->vr_agp_lod_pose
	                       : 0.0f;
	g_.set (&qfields::vr_agp_lod_skip, 0.0f);
	g_.set (&qfields::vr_agp_lod_en, E (g_)->enemy);
	g_.set (&qfields::vr_agp_lod_pose, G->time);
	g_.set (&qfields::vr_agp_lod_org, E (g_)->origin);
	return skip;
}

// vr_armedgrunt_pose.qc:2315
void VR_AGP_LodCarry (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_LodCarry);
	int t1 = I (87048); // (read before written on a path: the VM's slot)
	glm::vec3 moved = E (g_)->origin - E (g_)->vr_agp_lod_org;
	if (qvne (moved, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::setorigin (p, E (p)->origin + moved);
		float t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_prop2 != p);
		}
		if (t0 && QF (t1))
		{
			bi::setorigin (E (g_)->vr_ag_prop2, E (E (g_)->vr_ag_prop2)->origin + moved);
		}
		g_.set (&qfields::vr_agp_lod_org, E (g_)->origin);
	}
}

// vr_armedgrunt_pose.qc:2330
void VR_AGP_CastLands (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_CastLands);
	g_.set (&qfields::vr_ag_act_hit, 1.0f);
	if ((E (g_)->vr_ag_act_cast == 1.0f) && E (g_)->enemy.bits ())
	{
		glm::vec3 v0 = qc::VR_AGP_Palm (g_);
		qc::VR_AGP_CastVolley (g_, v0, bi::weapondrawnpose (g_, qc::VR_AGP_CastSide (g_), 42.0f), 4.0f);
	}
}

// vr_armedgrunt_pose.qc:2341
void VR_AGP_ShoveLands (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ShoveLands);
	g_.set (&qfields::vr_ag_act_hit, 1.0f);
	g_.set (&qfields::vr_ag_shove_s, G->time - E (g_)->vr_ag_act_at);
	qc::VR_AG_Log (game::Str (
	    QI (bi::sprintf (qstr::agp_shove_lands_3f_s_in, E (g_)->vr_ag_shove_s, G->vr_agp_tw, G->vr_agp_ts).bits ())));
	const SelfScope selfScope (g_);
	qc::VR_EnemyShove_Hit ();
}

// vr_armedgrunt_pose.qc:2362
void VR_AGP_ThrustPose (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ThrustPose);
	qc::VR_AGP_Times (g_);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	qc::VR_AGP_Body (g_);
	float s = G->time - E (g_)->vr_ag_act_at;
	// (its right grip as the aimed hold has it, its body's space)
	glm::vec3 grip = G->vr_am_anchor_at + G->vr_agp_v;
	glm::vec3 way = qbi::normalize (qc::VR_AGP_TargetLocal (game::self (), g_) - grip);
	if (qveq (way, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		way = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	glm::vec3 wy = qbi::normalize (qc::VR_Cross (glm::vec3 (0.0f, 0.0f, 1.0f), way));
	if (qveq (wy, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		wy = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	glm::vec3 wz = qc::VR_Cross (way, wy);
	glm::vec3 fw0 = qc::VR_AGP_ToLocal (G->vr_agp_fw);
	float tS = G->vr_agp_tw + G->vr_agp_ts;
	// (the gun's turn onto the way)
	float on = 1.0f;
	if (s < G->vr_agp_tw)
	{
		on = qc::VR_Smooth (s / G->vr_agp_tw);
	}
	else if (s < tS)
	{
		float u1 = (s - G->vr_agp_tw) / G->vr_agp_ts;
		if (!G->vr_agp_quiet && !E (g_)->vr_ag_act_hit && (u1 >= qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_hit)))
		{
			g_.set (&qfields::vr_ag_act_hit, 1.0f);
			glm::vec3 at = ((grip + (way * G->vr_agk_thr_rp.x)) + (wy * G->vr_agk_thr_rp.y)) + (wz * G->vr_agk_thr_rp.z);
			glm::vec3 v0 = E (g_)->origin;
			v0 = v0 + qc::VR_AGP_ToWorld (at);
			qc::VR_AGP_Strike (g_, p, v0, qc::VR_AGP_ToWorld (way));
			qc::VR_AGP_Body (g_);
		}
	}
	else if (s >= (tS + G->vr_agp_th))
	{
		on = 1.0f - qc::VR_Smooth (qbi::min_ (1.0f, ((s - tS) - G->vr_agp_th) / qbi::max_ (G->vr_agp_tr, 0.00999999978f)));
	}
	G->vr_agp_thrust_out = G->vr_agk_thr_rp.x;
	G->vr_agp_v = ((G->vr_agp_v + (way * G->vr_agk_thr_rp.x)) + (wy * G->vr_agk_thr_rp.y)) + (wz * G->vr_agk_thr_rp.z);
	glm::vec3 fw = qc::VR_AGP_Nlerp (fw0, way, on);
	glm::vec3 up = qc::VR_AGP_ToLocal (G->vr_agp_up);
	up = qbi::normalize (up - (fw * qdot (up, fw)));
	if (qveq (up, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		up = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	G->vr_agp_fw = qc::VR_AGP_ToWorld (fw);
	G->vr_agp_up = qc::VR_AGP_ToWorld (up);
}

// vr_armedgrunt_pose.qc:2411
void VR_AGP_Pose (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Pose);
	// (a flashlight in its eyes: vr_armedgrunt_dazzle.qc)
	qc::VR_AG_DazzleTick (g_);
	if (!QI (bi::agpose (g_, p)))
	{
		qc::VR_AGP_PoseQC (g_, p);
	}
	if (qc::VR_MeleeArc_Shown () != 0.0f)
	{
		qc::VR_MeleeArc_ShowSwings (g_);
	}
}

// vr_armedgrunt_pose.qc:2425
void VR_AGP_PoseQC (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_PoseQC);
	float ternary_77589, t0;
	glm::vec3 v0;
	G->vr_agk_hpose = -1.0f;
	if (!QI (G->vr_agp_quiet))
	{
		// (the Pose Studio's hold; it learns its kind and class)
		qc::VR_AGK_Query (g_, p);
		if (G->vr_agk_test_hold != 0.0f)
		{
			// (test 90: the studio's hold without the studio)
			G->vr_agk_hpose = G->vr_agk_test_hold - 1.0f;
			G->vr_agk_hphase = G->vr_agk_test_phase;
		}
	}
	float frozen = qc::VR_AG_Still (g_);
	if (frozen != 0.0f)
	{
		g_.set (&qfields::nextthink, G->time + 0.5f);
		g_.set (&qfields::enemy, G->world);
		g_.set (&qfields::vr_ag_act, 0.0f);
		g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!((g_ == G->vr_as_subject) && qbi::cvar_hget (G->cvarh_vr_armourstudio_anim)))
		{
			g_.set (&qfields::frame, qc::VR_AM_StandFrame (g_, 0.0f));
		}
	}
	if ((frozen && (G->vr_agk_hpose >= 0.0f)) && (G->vr_agk_hpose < 100.0f))
	{
		// (the Pose Studio's pose picked on its panel)
		qc::VR_AGK_Hold (g_, p);
		if (G->vr_agk_hpose >= 10.0f && E (g_)->vr_ag_act == armed::actSaw && qc::VR_AM_OneSaw (E (g_)->vr_ag_kind))
		{
			// (its legs' own step under the stroke, as in a fight: VR_AGP_Attack)
			const float legs = qvr::onesaw::legsFrame (static_cast<int> (E (g_)->vr_ag_act_kind),
			                                           G->time - E (g_)->vr_ag_act_at,
			                                           {G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_th, G->vr_agp_tr});
			if (legs >= 0.0f)
			{
				g_.set (&qfields::frame, legs);
			}
		}
	}
	else
	{
		if (E (g_)->vr_agk_held && (!G->vr_agp_quiet))
		{
			qc::VR_AGK_Release (g_);
		}
	}
	if ((!G->vr_agp_quiet) && (G->vr_agk_hpose >= 100.0f) && (E (g_)->health > 0.0f))
	{
		// (the Pose Studio's Live mode: its loops)
		qc::VR_AGK_Live (g_, p, G->vr_agk_hpose - 100.0f);
	}
	else if ((!G->vr_agp_quiet) && E (g_)->vr_agk_live)
	{
		qc::VR_AGK_LiveEnd (g_);
	}
	// (its row's vertices: vr_armedmon.qc)
	glm::vec3 hand = qc::VR_AM_Hand (g_);
	if (G->trace_fraction == 0.0f)
	{
		// (no such model now: a ragdoll's, another's; it stays where it was)
		return;
	}
	// (its poses placed from its chest, not its animation's hand)
	hand = qc::VR_AM_Anchor (g_);
	glm::vec3 rear = qc::VR_AM_GunRear (g_);
	glm::vec3 muzzle = qc::VR_AM_GunMuzzle (g_);
	glm::vec3 gx = qbi::normalize (muzzle - rear);
	glm::vec3 gz = qc::VR_AM_GunUp (g_);
	gz = qbi::normalize (gz - (gx * qdot (gz, gx)));
	if (qveq (gz, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		gz = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	glm::vec3 gy = qc::VR_Cross (gz, gx);
	if (E (g_)->vr_ag_act && ((G->time - E (g_)->vr_ag_act_tick) > 0.25f))
	{
		// (its attack's frames stopped: a pain, a knockdown)
		g_.set (&qfields::vr_ag_act, 0.0f);
	}
	if ((E (g_)->vr_ag_act == qk::VR_AGP_CAST) && !G->vr_agp_quiet && !E (g_)->vr_ag_act_hit &&
	    ((G->time - E (g_)->vr_ag_act_tick) < 0.150000006f))
	{
		qc::VR_AGP_Times (g_);
		if ((G->time - E (g_)->vr_ag_act_at) >= (G->vr_agp_tw - 0.00100000005f))
		{
			qc::VR_AGP_CastLands (g_);
		}
	}
	if ((E (g_)->vr_ag_act == qk::VR_AGP_SHOVE) && !G->vr_agp_quiet && !E (g_)->vr_ag_act_hit &&
	    ((G->time - E (g_)->vr_ag_act_tick) < 0.150000006f))
	{
		qc::VR_AGP_Times (g_);
		if ((G->time - E (g_)->vr_ag_act_at) >= ((G->vr_agp_tw + G->vr_agp_ts) - 0.00100000005f))
		{
			qc::VR_AGP_ShoveLands (g_);
		}
		// (two held: the right hand's in `p`, the left's here; the slots don't say which)
	}
	int pL = G->world.ofs ();
	if (p.bits () && E (g_)->vr_ag_prop2.bits ())
	{
		int pa = E (g_)->vr_ag_prop.ofs ();
		int pb = E (g_)->vr_ag_prop2.ofs ();
		p = Ent (E (pa)->vr_ag_left != 0.0f ? pb : pa);
		pL = E (pa)->vr_ag_left != 0.0f ? pa : pb;
	}
	qc::VR_AGP_Body (g_);
	glm::vec3 handL = qc::VR_AGP_ToLocal (hand - E (g_)->origin);
	G->vr_agp_flags = 0.0f;
	G->vr_agp_gunpose = 0.0f;
	// (VR_AGPar_Pose sets it: this pose's parry)
	G->vr_agpar_mw = 0.0f;
	G->vr_agp_wl = 0.0f;
	G->vr_agp_vl = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agp_polel = 0.0f;
	G->vr_agp_fw = gx;
	G->vr_agp_up = gz;
	G->vr_agp_wo = 1.0f;
	float c = p ? qc::VR_AG_Class (E (p)->weapon) : VR_AG_CLASS_FISTS;
	qc::VR_AGP_Demo (g_, c);
	// (the Pose Studio's keys: laid on below; the blows' lines moved with them, VR_AGP_Strike)
	qc::VR_AGK_Keys (g_, p);
	if ((c == VR_AG_CLASS_MELEE) && !G->vr_agp_quiet)
	{
		t0 = qc::VR_AGP_RightSwings (g_) != 0.0f;
		if (QI (t0))
		{
			qc::VR_DRP_Frame (g_, p);
		}
		if (pL)
		{
			t0 = E (g_)->vr_ag_act_hand != 0.0f;
		}
		if (QF (pL) && t0)
		{
			qc::VR_DRP_Frame (g_, Ent (pL));
		}
		// else if(pL && !vr_agp_quiet && g.vr_ag_prop == pL && VR_AG_Class(pL.weapon) == VR_AG_CLASS_MELEE)
	}
	else
	{
		if (QF (pL) && (!G->vr_agp_quiet) && (E (g_)->vr_ag_prop.ofs () == pL) && (qc::VR_AG_Class (E (pL)->weapon) == 1.0f))
		{
			qc::VR_DRP_Frame (g_, Ent (pL));
		}
	}
	if (c == VR_AG_CLASS_FISTS)
	{
		qc::VR_AGP_Fists (g_, handL);
	}
	else
	{
		t0 = c == VR_AG_CLASS_MELEE;
		if (QI (t0))
		{
			const bool gunL = pL && qc::VR_AG_Class (E (pL)->weapon) != 1.0f;
			const int gun = gunL ? pL : 0;
			const bool one = VR_QC_AgOneSaw (PROG_TO_EDICT (g_.ofs ()),
			                                 PROG_TO_EDICT (p.ofs ()),
			                                 PROG_TO_EDICT (gun)); // (the ogre's saw in one hand: the engine's)
			if (!one)
			{
				qc::VR_AGP_Melee (g_, p);
			}
			// (its parry raised into a blow's way: vr_armedgrunt_parry.qc)
			qc::VR_AGPar_Pose (g_, p);
			if (one)
			{
				if (pL && !gunL)
				{
					qc::VR_AGP_LeftBlade (g_, Ent (pL));
				}
			}
			else if (E (p)->weapon == WID_CHAINSAW)
			{
				QSETV (OFS_RETURN, qc::VR_AGP_ToWorld (glm::vec3 (0.0f, 0.0f, 1.0f)));
				qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), G->vr_agp_fw, glm::vec3 (0.0f, 0.0f, 1.0f), QV (OFS_RETURN));
			}
			else
			{
				qc::VR_AGP_BladeHand (p, G->vr_agp_fw, G->vr_agp_up);
			}
			if (pL && !one)
			{
				qc::VR_AGP_LeftBlade (g_, Ent (pL));
			}
			// (a gun and an axe: vr_ag_gunaxe)
		}
		else
		{
			if (pL)
			{
				t0 = qc::VR_AG_Class (E (pL)->weapon) == VR_AG_CLASS_MELEE;
			}
			float bladeL = QF (pL) && t0;
			float gunHands = pL ? 0.0f : qc::VR_AGH_Hands (g_, p);
			float offMode = pL ? 0.0f : G->vr_agk_mode;
			if (offMode == VR_AGK_OFF_GUN)
			{
				gunHands = 2.0f;
			}
			// (the gun one-handed beside a blade: as beside a second gun)
			G->vr_agp_onehand = bladeL || (gunHands == 1.0f);
			qc::VR_AGP_ArmsGun (g_, p, Ent (bladeL != 0.0f ? G->world.ofs () : pL));
			G->vr_agp_onehand = 0.0f;
			if ((E (g_)->vr_ag_act == qk::VR_AGP_THRUST) && QCPP_ENOT (pL))
			{
				// (a bayonet's thrust on its aimed hold: agbayonet)
				qc::VR_AGP_ThrustPose (g_, p);
			}
			if ((gunHands == 1.0f) || (offMode == VR_AGK_OFF_FREE))
			{
				// (a reload's hand, VR_AGP_LEFT, still goes to its belt)
				G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_FREE);
			}
			else
			{
				if ((gunHands == 2.0f) && ((G->vr_agh_set == 2.0f) || (offMode == VR_AGK_OFF_GUN)))
				{
					G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_TWO);
				}
			}
			G->vr_agp_gunpose = 1.0f;
			qc::VR_AGPar_Pose (g_, p);
			if (bladeL != 0.0f)
			{
				glm::vec3 keepFwR = G->vr_agp_fw;
				glm::vec3 keepUpR = G->vr_agp_up;
				glm::vec3 keepVR = G->vr_agp_v;
				float keepWR = G->vr_agp_wr;
				// float keepFl = vr_agp_flags - (vr_agp_flags & (VR_AGP_LEFT | VR_AGP_LEFTWPN));
				float keepFl = G->vr_agp_flags - (float)((int)G->vr_agp_flags & (int)10.0f);
				qc::VR_AGP_LeftBlade (g_, Ent (pL));
				G->vr_agp_fw = keepFwR;
				G->vr_agp_up = keepUpR;
				G->vr_agp_v = keepVR;
				G->vr_agp_wr = keepWR;
				G->vr_agp_flags = (float)((int)(float)((int)keepFl | (int)qk::VR_AGP_LEFT) | (int)qk::VR_AGP_LEFTWPN);
			}
			// (dazzled by a flashlight: its off hand before its eyes; vr_armedgrunt_dazzle.qc)
		}
	}
	qc::VR_AGP_Shield (g_, p);
	glm::vec3 bob = qc::VR_AGP_RunBob (g_);
	G->vr_agp_v = G->vr_agp_v + bob;
	G->vr_agp_vl = G->vr_agp_vl + (bob * G->vr_agp_wl);
	G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_ANCHOR);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 moved = handL - G->vr_am_anchor_at;
	float most = (0.930000007f * G->vr_am_arm) + 2.5f;
	glm::vec3 grip = (handL * G->vr_agp_wr) + G->vr_agp_v;
	glm::vec3 fromSh = grip - (G->vr_am_sh_r + moved);
	if (qbi::vlen (fromSh) > most)
	{
		v0 = G->vr_am_sh_r + moved;
		v0 = v0 + (qbi::normalize (fromSh) * most);
		G->vr_agp_v = v0 - (handL * G->vr_agp_wr);
	}
	if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFT) != 0.0f)
	{
		grip = (handL * G->vr_agp_wl) + G->vr_agp_vl;
		fromSh = grip - (G->vr_am_sh_l + moved);
		if (qbi::vlen (fromSh) > most)
		{
			v0 = G->vr_am_sh_l + moved;
			v0 = v0 + (qbi::normalize (fromSh) * most);
			G->vr_agp_vl = v0 - (handL * G->vr_agp_wl);
		}
	}
	qc::VR_AGP_Body (g_);
	glm::vec3 posL = (handL * G->vr_agp_wr) + G->vr_agp_v;
	// (its hand reaching down to a weapon on the floor: sent as no weapon)
	float reaching = 0.0f;
	// (its chest's bend forward taking a weapon up: degrees)
	float takeBend = 0.0f;
	// (... the take's weight: 0 standing, 1 at its lowest; the client's kneel, vr_aglegs)
	float takeW = 0.0f;
	if ((((E (g_)->vr_ag_took_at > 0.0f) && p.bits ()) && QF (pL)) && (G->vr_agp_wl > 0.0f))
	{
		// (vr_agarms: the left weapon's place whole, as the lay it eases from)
		G->vr_agp_vl = (handL * G->vr_agp_wl) + G->vr_agp_vl;
		G->vr_agp_wl = 0.0f;
	}
	if ((E (g_)->vr_ag_took_at > 0.0f) && p.bits ())
	{
		float u = qbi::min_ (1.0f, qbi::max_ (0.0f, (G->time - E (g_)->vr_ag_took_grab) / qk::VR_AG_LIFT_TIME));
		if ((u >= 1.0f) && (!G->vr_agp_quiet))
		{
			g_.set (&qfields::vr_ag_took_at, 0.0f);
		}
		u = (u * u) * (3.0f - (2.0f * u));
		glm::vec3 lay = qc::VR_AGP_ToLocal (E (g_)->vr_ag_took_org - E (g_)->origin);
		float dk = (G->time - E (g_)->vr_ag_took_at) /
		           qbi::max_ (0.00999999978f, E (g_)->vr_ag_took_grab - E (g_)->vr_ag_took_at);
		dk = qbi::min_ (1.0f, qbi::max_ (0.0f, dk));
		takeW = G->time < E (g_)->vr_ag_took_grab ? (dk * dk) * (3.0f - (2.0f * dk)) : 1.0f - u;
		takeBend = qbi::cvar_hget (qbi::cvar_hget (G->cvarh_vr_aglegs) != 0.0f ? G->cvarh_vr_agrunt_take_bend_kneel
		                                                                       : G->cvarh_vr_agrunt_take_bend) *
		           takeW;
		if (QCPP_ENOT (pL) && (G->time < E (g_)->vr_ag_took_grab))
		{
			float d = (G->time - E (g_)->vr_ag_took_at) /
			          qbi::max_ (0.00999999978f, E (g_)->vr_ag_took_grab - E (g_)->vr_ag_took_at);
			d = qbi::min_ (1.0f, qbi::max_ (0.0f, d));
			d = (d * d) * (3.0f - (2.0f * d));
			G->vr_agp_wr = 1.0f - d;
			qc::VR_AM_Row (E (g_)->vr_ag_kind);
			QSETV (OFS_RETURN, qc::VR_AGP_Hang (0.0f));
			G->vr_agp_v = ((QV (OFS_RETURN) - G->vr_am_anchor_at) * (1.0f - d)) + (lay * d);
			G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_REACH);
			reaching = 1.0f;
			posL = lay;
			G->vr_agp_fw = E (g_)->vr_ag_took_fw;
			G->vr_agp_up = E (g_)->vr_ag_took_up;
		}
		else if (pL)
		{
			G->vr_agp_vl = lay + ((G->vr_agp_vl - lay) * u);
			qc::VR_AGP_TurnFrame (E (g_)->vr_ag_took_fw, E (g_)->vr_ag_took_up, G->vr_agp_fwl, G->vr_agp_upl, u);
			G->vr_agp_fwl = G->vr_agp_sfw;
			G->vr_agp_upl = G->vr_agp_sup;
		}
		else
		{
			posL = lay + ((posL - lay) * u);
			G->vr_agp_wr = 0.0f;
			G->vr_agp_v = posL;
			qc::VR_AGP_TurnFrame (E (g_)->vr_ag_took_fw, E (g_)->vr_ag_took_up, G->vr_agp_fw, G->vr_agp_up, u);
			G->vr_agp_fw = G->vr_agp_sfw;
			G->vr_agp_up = G->vr_agp_sup;
		}
	}
	float body = E (g_)->vr_ag_took_at <= 0.0f && qc::VR_AGP_TorsoNow (g_);
	t0 = (G->vr_agk_on != 0.0f) &&
	     (qvne (G->vr_agk_t, glm::vec3 (0.0f, 0.0f, 0.0f)) || qvne (G->vr_agk_er, glm::vec3 (0.0f, 0.0f, 0.0f)) ||
	      qvne (G->vr_agk_el, glm::vec3 (0.0f, 0.0f, 0.0f)));
	float keyBody = G->vr_agk_on && t0;
	if ((!body) && keyBody && (E (g_)->vr_ag_took_at <= 0.0f))
	{
		body = 1.0f;
	}
	if (body != 0.0f)
	{
		G->vr_agp_tq = G->vr_agp_tq + G->vr_agk_t;
		G->vr_agp_elr = G->vr_agp_elr + G->vr_agk_er;
		G->vr_agp_ell = G->vr_agp_ell + G->vr_agk_el;
		posL = qc::VR_AGP_TurnPose (g_, posL, handL);
		G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_BODY);
	}
	else if ((takeBend > 0.100000001f) || keyBody)
	{
		G->vr_agp_tq = G->vr_agk_t;
		G->vr_agp_tq.y = G->vr_agp_tq.y + takeBend;
		G->vr_agp_elr = G->vr_agk_er;
		G->vr_agp_ell = G->vr_agk_el;
		G->vr_agp_flags = (float)((int)(float)((int)G->vr_agp_flags | (int)qk::VR_AGP_BODY) | (int)qk::VR_AGP_FIXED);
		body = 1.0f;
	}
	t0 = (G->vr_agp_gunpose != 0.0f) && !(float)((int)G->vr_agp_flags & (int)qk::VR_AGP_FIXED);
	if (G->vr_agp_gunpose && t0 && qbi::cvar_hget (G->cvarh_vr_agrunt_upper))
	{
		glm::vec3 tw = glm::vec3 (0.0f, 0.0f, 0.0f);
		float aw = qc::VR_Smooth (E (g_)->vr_ag_aimw);
		if ((aw > 0.0f) && qvne (E (g_)->vr_ag_aimdir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			glm::vec3 al = qc::VR_AGP_ToLocal (E (g_)->vr_ag_aimdir);
			float share = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_twist) * aw;
			tw.x = qbi::max_ (-25.0f, qbi::min_ (25.0f, (share * bi::atan2 (al.y, al.x)) * 57.2957764f));
			t0 = 0.0f - share;
			v0.x = al.x;
			v0.y = al.y;
			v0.z = 0.0f;
			tw.y = qbi::max_ (-20.0f, qbi::min_ (20.0f, (t0 * bi::atan2 (al.z, qbi::vlen (v0))) * 57.2957764f));
		}
		QSETF (g_, fld::vr_agp_twist_x, 663378, qc::VR_AGP_Ease (E (g_)->vr_agp_twist.x, tw.x, 60.0f));
		QSETF (g_, fld::vr_agp_twist_y, 663384, qc::VR_AGP_Ease (E (g_)->vr_agp_twist.y, tw.y, 60.0f));
		v0.x = E (g_)->vr_agp_twist.x;
		v0.y = E (g_)->vr_agp_twist.y;
		v0.z = 0.0f;
		glm::vec3 tq = v0;
		float ke = G->time - E (g_)->vr_ag_kick_at;
		if ((ke >= 0.0f) && (ke < 0.400000006f) && (E (g_)->vr_ag_kick_at > 0.0f))
		{
			// (back and forward again, no snap)
			tq.y = tq.y - (3.0f * qbi::sin ((ke / 0.400000006f) * 3.14159274f));
		}
		if (E (g_)->vr_agp_rl_at > 0.0f)
		{
			t0 = G->time - E (g_)->vr_agp_rl_at;
			ternary_77589 = t0 / qbi::max_ (0.100000001f, qc::VR_AG_ReloadTime (g_));
		}
		else
		{
			ternary_77589 = -1.0f;
		}
		float rlp = ternary_77589;
		if ((rlp >= 0.0f) && (rlp <= 1.0f))
		{
			float rs = qbi::sin (rlp * 3.14159274f);
			tq.x = tq.x + (8.0f * rs);
			tq.y = tq.y + (6.0f * rs);
		}
		if (qvne (tq, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			G->vr_agp_tq = (float)((int)G->vr_agp_flags & (int)qk::VR_AGP_BODY) != 0.0f ? G->vr_agp_tq + tq : tq;
			G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_BODY);
			body = 1.0f;
		}
	}
	if (qvne (G->vr_agp_shpole, glm::vec3 (0.0f, 0.0f, 0.0f)) && !(float)((int)G->vr_agp_flags & (int)qk::VR_AGP_FIXED))
	{
		if (!QI (body))
		{
			G->vr_agp_tq = glm::vec3 (0.0f, 0.0f, 0.0f);
			G->vr_agp_elr = glm::vec3 (0.0f, 0.0f, 0.0f);
			G->vr_agp_ell = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		G->vr_agp_ell = G->vr_agp_ell + G->vr_agp_shpole;
		G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_BODY);
		body = 1.0f;
	}
	G->vr_agp_shpole = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (qbi::vlen (G->vr_agp_elr) > 1.0f)
	{
		G->vr_agp_elr = qbi::normalize (G->vr_agp_elr);
	}
	if (qbi::vlen (G->vr_agp_ell) > 1.0f)
	{
		G->vr_agp_ell = qbi::normalize (G->vr_agp_ell);
	}
	if (G->vr_agk_on != 0.0f)
	{
		qc::VR_AGP_Body (g_);
		if (!QI (reaching))
		{
			posL = posL + G->vr_agk_rp;
		}
		G->vr_agp_v = G->vr_agp_v + G->vr_agk_rp;
		if (qbi::vlen (G->vr_agk_rr) > 0.00999999978f)
		{
			glm::vec3 kax = qbi::normalize (qc::VR_AGP_ToWorld (G->vr_agk_rr));
			G->vr_agp_fw = qc::VR_AG_Rotate (G->vr_agp_fw, kax, qbi::vlen (G->vr_agk_rr));
			G->vr_agp_up = qc::VR_AG_Rotate (G->vr_agp_up, kax, qbi::vlen (G->vr_agk_rr));
		}
		if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFT) != 0.0f)
		{
			if (G->vr_agp_polel && (E (g_)->vr_ag_took_at <= 0.0f))
			{
				glm::vec3 shaft = qc::VR_AGP_ToWorld (G->vr_agp_vl - (G->vr_agp_v - G->vr_agk_rp));
				if (qbi::vlen (G->vr_agk_rr) > 0.00999999978f)
				{
					v0 = qbi::normalize (qc::VR_AGP_ToWorld (G->vr_agk_rr));
					shaft = qc::VR_AG_Rotate (shaft, v0, qbi::vlen (G->vr_agk_rr));
				}
				QSETV (OFS_RETURN, qc::VR_AGP_ToLocal (shaft));
				G->vr_agp_vl = G->vr_agp_v + QV (OFS_RETURN);
			}
			G->vr_agp_vl = G->vr_agp_vl + G->vr_agk_lp;
		}
		if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFTWPN) && (qbi::vlen (G->vr_agk_lr) > 0.00999999978f))
		{
			glm::vec3 kaxl = qbi::normalize (qc::VR_AGP_ToWorld (G->vr_agk_lr));
			G->vr_agp_fwl = qc::VR_AG_Rotate (G->vr_agp_fwl, kaxl, qbi::vlen (G->vr_agk_lr));
			G->vr_agp_upl = qc::VR_AG_Rotate (G->vr_agp_upl, kaxl, qbi::vlen (G->vr_agk_lr));
		}
	}
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f)
	{
		// (sprintf: 7 arguments at most)
		bi::dprint (bi::sprintf (qstr::agpose_s_act_g_kind_g,
		                         p ? E (p)->netname.id () : qstr::fists.id (),
		                         E (g_)->vr_ag_act,
		                         E (g_)->vr_ag_act_kind,
		                         G->time - E (g_)->vr_ag_act_at,
		                         G->vr_agp_wr,
		                         posL));
		v0 = qc::VR_AGP_ToLocal (G->vr_agp_fw);
		glm::vec3 v1 = qc::VR_AGP_ToLocal (G->vr_agp_up);
		bi::dprint (bi::sprintf (qstr::fw_v_up_v_torso_v,
		                         v0,
		                         v1,
		                         G->vr_agp_tq,
		                         body != 0.0f ? G->vr_agp_ww : 0.0f,
		                         body != 0.0f ? G->vr_agp_wf : 0.0f));
	}
	if (p)
	{
		glm::vec3 a = qc::VR_AxeStick_Angles (G->vr_agp_fw, G->vr_agp_up);
		p.set (&qfields::v_angle, a);
		p.set (&qfields::angles, a);
		// (a model's pitch)
		QSETF (p, fld::angles, 663616, 0.0f - a.x);
		// (a ragdoll's weapon rides its limb from here: VR_AG_RagProp)
		p.set (&qfields::vr_ag_pfw, G->vr_agp_fw);
		p.set (&qfields::vr_ag_pup, G->vr_agp_up);
		v0 = E (g_)->origin;
		bi::setorigin (p, v0 + qc::VR_AGP_ToWorld (posL));
		glm::vec3 meet = reaching != 0.0f ? glm::vec3 (0.0f, 0.0f, 0.0f) : qc::VR_AGPar_Meet (g_, p);
		if (qvne (meet, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			qc::VR_AM_Row (E (g_)->vr_ag_kind);
			glm::vec3 sh = G->vr_am_sh_r + moved;
			float reach = qbi::max_ (most, qbi::vlen (posL - sh));
			glm::vec3 met = posL + meet;
			if (qbi::vlen (met - sh) > reach)
			{
				met = sh + (qbi::normalize (met - sh) * reach);
			}
			meet = met - posL;
			posL = met;
			G->vr_agp_v = G->vr_agp_v + meet;
			qc::VR_AGP_Body (g_);
			v0 = E (g_)->origin;
			bi::setorigin (p, v0 + qc::VR_AGP_ToWorld (posL));
		}
		if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFTWPN) != 0.0f)
		{
			glm::vec3 al_77622 = qc::VR_AxeStick_Angles (G->vr_agp_fwl, G->vr_agp_upl);
			Ent (pL).set (&qfields::v_angle, al_77622);
			Ent (pL).set (&qfields::angles, al_77622);
			QSETF (pL, fld::angles, 663682, 0.0f - al_77622.x);
			Ent (pL).set (&qfields::vr_ag_pfw, G->vr_agp_fwl);
			Ent (pL).set (&qfields::vr_ag_pup, G->vr_agp_upl);
			// (wl: vr_agarms' anchor; 0 before)
			v0 = E (g_)->origin;
			bi::setorigin (Ent (pL), v0 + qc::VR_AGP_ToWorld ((handL * G->vr_agp_wl) + G->vr_agp_vl));
		}
		if ((E (p)->weapon == WID_CHAINSAW) && (!G->vr_agp_quiet))
		{
			qc::VR_AGP_Saw (g_, p);
			qc::VR_AGP_Body (g_);
		}
		// (another's blow, later, unmoved)
	}
	G->vr_agk_on = 0.0f;
	glm::vec3 shturn = G->vr_agp_shturn;
	// (VR_AGP_Shield's, this pose's only)
	G->vr_agp_shturn = glm::vec3 (0.0f, 0.0f, 0.0f);
	float shstretch = G->vr_agp_shstretch;
	G->vr_agp_shstretch = 0.0f;
	if (G->vr_agp_quiet != 0.0f)
	{
		return;
	}
	float offFl = 0.0f;
	// if(p && vr_agk_gun && !reaching && !(vr_agp_flags & (VR_AGP_LEFT | VR_AGP_LEFTWPN)))
	if ((p.bits () && G->vr_agk_gun) && !reaching && !(float)((int)G->vr_agp_flags & (int)10.0f))
	{
		if ((qbi::vlen (G->vr_agk_gp) > 0.00100000005f) || (qbi::vlen (G->vr_agk_gr) > 0.00999999978f))
		{
			offFl = (float)((int)offFl | (int)4.0f);
		}
		if ((qbi::vlen (G->vr_agk_lp) > 0.00100000005f) || (qbi::vlen (G->vr_agk_lr) > 0.00999999978f))
		{
			offFl = (float)((int)offFl | (int)8.0f);
		}
		if (QCPP_ENOT (pL) && (G->vr_agk_mode == VR_AGK_OFF_GUN))
		{
			offFl = (float)((int)offFl | (int)32.0f);
		}
	}
	else
	{
		int t13 = QI ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFT));
		if ((!reaching) && QF (t13) && !(float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFTWPN) &&
		    (qbi::vlen (shturn) > 0.00999999978f))
		{
			G->vr_agk_lp = glm::vec3 (0.0f, 0.0f, 0.0f);
			G->vr_agk_lr = shturn;
			offFl = (float)((int)offFl | (int)8.0f);
		}
	}
	float stf = qbi::max_ (1.0f, G->vr_agk_stretch);
	stf = qbi::min_ (stf + shstretch, qbi::max_ (stf, 1.5f));
	float stretchB = qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, (stf - 1.0f) * 500.0f)));
	if ((stretchB > 0.0f) && (!reaching))
	{
		offFl = (float)((int)offFl | (int)16.0f);
	}
	float sendFl = G->vr_agp_flags;
	if (offFl != 0.0f)
	{
		t0 = (float)((int)offFl | (int)((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_FREE) != 0.0f ? 1.0f : 0.0f));
		offFl = (float)((int)t0 | (int)((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_TWO) != 0.0f ? 2.0f : 0.0f));
		sendFl = (float)((int)(float)((int)sendFl | (int)qk::VR_AGP_FREE) | (int)qk::VR_AGP_TWO);
	}
	float takeB = 0.0f;
	if (body != 0.0f)
	{
		// (the waist they were turned about)
		G->vr_agp_waist = qc::VR_AM_Fit (g_, qk::VR_AGP_WAIST);
		if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_FIXED) != 0.0f)
		{
			takeB = qbi::rint (qbi::min_ (1.0f, qbi::max_ (0.0f, takeW)) * 127.0f) + (pL ? 128.0f : 0.0f);
		}
		// agposesend(g, reaching ? world : p, pL, sendFl + offFl * 256 + (body ? 65536 : 0), stretchB + takeB * 256, gx, gy, gz);
	}
	bi::agposesend (g_,
	                Ent (reaching != 0.0f ? G->world.ofs () : p.ofs ()),
	                Ent (pL),
	                (sendFl + (offFl * 256.0f)) + (body != 0.0f ? 65536.0f : 0.0f),
	                stretchB + (takeB * 256.0f),
	                gx,
	                gy,
	                gz);
}

// vr_armedgrunt_pose.qc:2997
void VR_AGP_PoserThink ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: VR_AGP_PoserThink");
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_PoserThink);
	int g_ = E (G->self)->owner.ofs ();
	if (QCPP_ENOT (g_) || (E (g_)->vr_ag_poser != G->self) || !E (g_)->vr_ag || (E (g_)->health <= 0.0f) ||
	    (E (g_)->modelindex == 0.0f))
	{
		if (E (g_)->vr_ag_poser == G->self)
		{
			Ent (g_).set (&qfields::vr_ag_poser, G->world);
		}
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time);
	if (E (g_)->vr_ag_prop.bits () || E (g_)->vr_knockdown)
	{
		return;
	}
	if (qc::VR_AGP_Lod (Ent (g_), qc::VR_AG_Still (Ent (g_))) != 0.0f)
	{
		return;
	}
	if (G->vr_agp_lod_dt > G->frametime)
	{
		float keepFt = G->frametime;
		G->frametime = G->vr_agp_lod_dt;
		qc::VR_AGP_Pose (Ent (g_), G->world);
		G->frametime = keepFt;
		return;
	}
	qc::VR_AGP_Pose (Ent (g_), G->world);
}

// vr_armedgrunt_pose.qc:3027
void VR_AGP_Spawn (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Spawn);
	if (E (g_)->vr_ag_poser)
	{
		return;
	}
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, qstr::vr_ag_poser);
	Ent (e).set (&qfields::owner, g_);
	Ent (e).set (&qfields::think, game::Fn (fnum::VR_AGP_PoserThink));
	Ent (e).set (&qfields::nextthink, G->time);
	g_.set (&qfields::vr_ag_poser, Ent (e));
}

// vr_armedgrunt_pose.qc:3048
void VR_AGP_Begin (float act)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Begin);
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	float blade;
	int t0;
	float last = E (G->self)->vr_ag_act_kind;
	game::self ().set (&qfields::vr_ag_act, act);
	game::self ().set (&qfields::vr_ag_act_cast, 0.0f);
	if (act == qk::VR_AGP_PUNCH)
	{
		float r = qbi::random ();
		float kind = r < 0.300000012f
		                 ? 0.0f
		                 : (r < 0.550000012f ? 1.0f : (r < 0.720000029f ? 2.0f : (r < 0.899999976f ? 3.0f : 4.0f)));
		if (E (G->self)->vr_ag_act_combo > 0.0f)
		{
			float wasLeft = (last == 0.0f) || (last == 2.0f);
			kind = wasLeft != 0.0f ? (qbi::random () < 0.600000024f ? 1.0f : (qbi::random () < 0.5f ? 3.0f : 4.0f))
			                       : (qbi::random () < 0.600000024f ? 0.0f : 2.0f);
		}
		game::self ().set (&qfields::vr_ag_act_kind, kind);
	}
	else if (act == qk::VR_AGP_SWING)
	{
		float k2 = qbi::floor (qbi::random () * 4.0f);
		if (k2 == last)
		{
			k2 = (float)((int)((k2 + 1.0f) + qbi::floor (qbi::random () * 3.0f)) & (int)3.0f);
		}
		game::self ().set (&qfields::vr_ag_act_kind, qbi::min_ (3.0f, k2));
		float hand = 0.0f;
		t0 = E (G->self)->vr_ag_prop2.ofs ();
		if (t0)
		{
			t1 = qc::VR_AG_Class (E (G->self)->vr_ag_wid2) != VR_AG_CLASS_MELEE;
		}
		if (QF (t0) && t1)
		{
			// (a gun and an axe: the blade's hand alone)
			hand = E (E (G->self)->vr_ag_prop)->vr_ag_left != 0.0f ? 1.0f : 0.0f;
		}
		else if (E (G->self)->vr_ag_prop2)
		{
			const bool blade = qc::VR_AGP_SawsBlade (game::self ()); // (a saw is no blade to swing: the left one's)
			hand = blade || E (G->self)->vr_ag_act_hand == 0.0f ? 1.0f : 0.0f;
			if (!blade && qbi::random () < 0.25f)
			{
				hand = 2.0f;
			}
		}
		game::self ().set (&qfields::vr_ag_act_hand, hand);
	}
	else
	{
		// (the ogre's saw in one hand: across, down or straight in, never the same twice; its drill straight in)
		float stroke = 0.0f;
		if (act == armed::actSaw && qc::VR_AM_OneSaw (game::self ()->vr_ag_kind) &&
		    ((int)game::self ()->vr_ag_wflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) == 0)
		{
			const float strokes = static_cast<float> (qvr::onesaw::NumStrokes);
			stroke = qbi::floor (qbi::random () * strokes);
			if (stroke == last)
			{
				stroke = stroke + 1.0f < strokes ? stroke + 1.0f : 0.0f;
			}
			// (the strike demo's chosen one: 2 the thrust, 3 the swing, 4 the smash)
			const float shown = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_demo) - 2.0f;
			stroke = game::self ()->vr_ag_demo != 0.0f && shown >= 0.0f && shown < strokes ? shown : stroke;
		}
		game::self ().set (&qfields::vr_ag_act_kind, stroke);
	}
	game::self ().set (&qfields::vr_ag_act_at, G->time);
	t0 = QI (qbi::min_ (1.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_agrunt_melee_speed))));
	t0 = QI (QF (t0) * qc::VR_Attr_Mult (G->self, qk::VR_ATTR_ST_MELEE));
	QSETI (G->self, fld::vr_ag_act_speed, 664217, t0);
	game::self ().set (&qfields::vr_ag_act_var, qbi::random ());
	game::self ().set (&qfields::vr_ag_act_hit, 0.0f);
	game::self ().set (&qfields::vr_ag_act_hitl, 0.0f);
	game::self ().set (&qfields::vr_ag_saw_bites, 0.0f);
	game::self ().set (&qfields::vr_ag_act_tick, G->time);
	game::self ().set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (act == qk::VR_AGP_SWING)
	{
		// float blade = (self.vr_ag_wid == WID_SWORD) && !VR_AGP_Heavy(self.vr_ag_prop);
		blade = (E (G->self)->vr_ag_wid == 13.0f) && !qc::VR_AGP_Heavy (Ent (QI (E (G->self)->vr_ag_prop.bits ())));
		int w = blade != 0.0f ? qstr::knight_sword1_wav.id () : qstr::weapons_ax1_wav.id ();
		// (the swing's whoosh; its hit sounds are the weapon's)
		qc::VR_SoundVaried (G->self, qk::CHAN_WEAPON, game::Str (w), 1.0f, qk::ATTN_NORM);
	}
	game::playFrame (game::Fn (fnum::vr_agp_act));
}

// vr_armedgrunt_pose.qc:3108
void VR_AGP_ShoveAim (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ShoveAim);
	int p = E (g_)->vr_ag_prop.ofs ();
	g_.set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(p && g.enemy && VR_AG_Class(p.weapon) != VR_AG_CLASS_MELEE)
	if (QF (p) && E (g_)->enemy.bits () && (qc::VR_AG_Class (E (p)->weapon) != 1.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// (straight ahead: ai_face turns it to you)
		g_.set (&qfields::vr_ag_aim, G->v_forward);
	}
}

// vr_armedgrunt_pose.qc:3123
void VR_AGP_Shove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Shove);
	if (qc::VR_AGP_Thrusts (G->self) != 0.0f)
	{
		// (a bayonet on its gun: the thrust instead, agbayonet)
		qc::VR_AGP_Thrust ();
		return;
	}
	game::self ().set (&qfields::vr_ag_act, qk::VR_AGP_SHOVE);
	game::self ().set (&qfields::vr_ag_act_cast, 0.0f);
	game::self ().set (&qfields::vr_ag_act_kind, 0.0f);
	game::self ().set (&qfields::vr_ag_act_hand, 0.0f);
	game::self ().set (&qfields::vr_ag_act_at, G->time);
	game::self ().set (&qfields::vr_ag_act_var, qbi::random ());
	game::self ().set (&qfields::vr_ag_act_hit, 0.0f);
	// (no left blow)
	game::self ().set (&qfields::vr_ag_act_hitl, 1.0f);
	game::self ().set (&qfields::vr_ag_act_tick, G->time);
	game::self ().set (&qfields::vr_ag_demo, 0.0f);
	qc::VR_AGP_ShoveAim (G->self);
	qc::VR_AG_Log (game::Str (
	    QI (bi::sprintf (qstr::agp_shove_starts_s,
	                     E (G->self)->vr_ag_prop ? E (E (G->self)->vr_ag_prop)->netname.id () : qstr::fists.id ())
	            .bits ())));
	game::playFrame (game::Fn (fnum::vr_agp_act));
}

// vr_armedgrunt_pose.qc:3149
void VR_AGP_Cast ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Cast);
	int p = E (G->self)->vr_ag_prop.ofs ();
	game::self ().set (&qfields::vr_ag_act, qk::VR_AGP_CAST);
	game::self ().set (&qfields::vr_ag_act_cast, 1.0f);
	game::self ().set (&qfields::vr_ag_act_kind, 0.0f);
	game::self ().set (&qfields::vr_ag_act_hand, 0.0f);
	game::self ().set (&qfields::vr_ag_act_at, G->time);
	game::self ().set (&qfields::vr_ag_act_speed, 1.0f);
	game::self ().set (&qfields::vr_ag_act_var, qbi::random ());
	game::self ().set (&qfields::vr_ag_act_hit, 0.0f);
	// (no left blow)
	game::self ().set (&qfields::vr_ag_act_hitl, 1.0f);
	game::self ().set (&qfields::vr_ag_act_tick, G->time);
	game::self ().set (&qfields::vr_ag_demo, 0.0f);
	// (a gun kept at you)
	qc::VR_AGP_ShoveAim (G->self);
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::agp_casting_s, p ? E (p)->netname.id () : qstr::fists.id ()).bits ())));
	game::playFrame (game::Fn (fnum::vr_agp_act));
}

// vr_armedgrunt_pose.qc:3172
void VR_AGP_Thrust ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Thrust);
	qc::VR_AGP_Begin (qk::VR_AGP_THRUST);
	// (its gun at you: its aimed hold under the thrust)
	qc::VR_AGP_ShoveAim (G->self);
	qc::VR_AG_Log (game::Str (
	    QI (bi::sprintf (qstr::agp_bayonet_thrust_starts_s, E (E (G->self)->vr_ag_prop)->netname.bits ()).bits ())));
}

// Humanoid `g_` holds a saw in one hand and a melee weapon in the other.
bool VR_AGP_SawsBlade (Ent g_)
{
	return g_->vr_ag_prop2 && g_->vr_ag_wid == armed::chainsaw && qc::VR_AM_OneSaw (g_->vr_ag_kind) &&
	       qc::VR_AG_Class (g_->vr_ag_wid2) == armed::classMelee;
}

// vr_armedgrunt_pose.qc:3180
void VR_AGP_Attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Attack);
	int p = E (G->self)->vr_ag_prop.ofs ();
	float t0 = qc::VR_AGP_Thrusts (G->self) != 0.0f;
	if (QI (t0))
	{
		qc::VR_AGP_Thrust ();
		return;
	}
	if (p)
	{
		t0 = E (p)->weapon == WID_CHAINSAW;
	}
	t0 = QF (p) && t0 && (E (E (p)->weaponinst)->wi_clip > 0.0f);
	if (QI (t0) && qc::VR_AGP_SawsBlade (game::self ()) && qbi::random () < 0.4f)
	{
		qc::VR_AGP_Begin (qk::VR_AGP_SWING); // (the ogre's blade in its other hand has its turn)
		return;
	}
	if (QI (t0))
	{
		qc::VR_AGP_Begin (qk::VR_AGP_SAW);
		return;
	}
	if (p)
	{
		t0 = qc::VR_AG_Class (E (p)->weapon) == VR_AG_CLASS_MELEE;
	}
	if (QF (p) && t0)
	{
		qc::VR_AGP_Begin (qk::VR_AGP_SWING);
		return;
	}
	if (!p)
	{
		game::self ().set (&qfields::vr_ag_act_combo, 0.0f);
		qc::VR_AGP_Begin (qk::VR_AGP_PUNCH);
		return;
	}
	qc::VR_EnemyShove_Blow (); // (a gun: its shove, drawn; vr_ag_swing1's frames moved its body only: launchershove)
}

// vr_armedgrunt_pose.qc:3206
void VR_AGP_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Frame);
	float ternary_77506, t1;
	game::self ().set (&qfields::vr_ag_act_tick, G->time);
	// (vr_agrunt_strike_demo's: at the air, standing)
	int t0 = QI (E (G->self)->vr_ag_demo);
	float demo = QF (t0) && float ((QF (t0) != 0.0f) && QCPP_ENOT (E (G->self)->enemy));
	if (!QI (demo))
	{
		if ((E (G->self)->vr_ag_act == qk::VR_AGP_PUNCH) || (E (G->self)->vr_ag_act == qk::VR_AGP_SWING) ||
		    (E (G->self)->vr_ag_act == qk::VR_AGP_SAW) || (E (G->self)->vr_ag_act == qk::VR_AGP_THRUST))
		{
			// QVR: a blow's turn after you held (vr_enemy_melee_turn: fight.qc), as other monsters'
			qc::VR_MeleeArc_Face (game::self ());
		}
		else
		{
			qc::ai_face (game::self ());
		}
	}
	float s = G->time - E (G->self)->vr_ag_act_at;
	// (slowed: its legs' frames and its step in as slow, as far in all)
	float sp = qc::VR_AGP_Speed (G->self);
	qc::VR_AGP_Times (G->self);
	// (its stand frames: its legs under the arms)
	F (OFS_RETURN) = qbi::floor ((s * sp) * 10.0f);
	// (meleetell: a swing's feet planted, its stand frame held, from the act's start to the end of its strike; then on
	// from there)
	const bool tellSwing = E (G->self)->vr_ag_act == qk::VR_AGP_SWING;
	if (tellSwing && qvr::meleetell::plant ())
	{
		F (OFS_RETURN) = s < G->vr_agp_tw + G->vr_agp_ts ? 0.0f
		                                                 : qbi::floor (((s - G->vr_agp_tw - G->vr_agp_ts) * sp) * 10.0f);
	}
	F (OFS_RETURN) = qc::VR_AM_StandFrame (G->self, F (OFS_RETURN));
	if (game::self ()->vr_ag_act == armed::actSaw && qc::VR_AM_OneSaw (game::self ()->vr_ag_kind))
	{
		// (its legs' own step under the stroke)
		const float legs = qvr::onesaw::legsFrame (static_cast<int> (game::self ()->vr_ag_act_kind),
		                                           s,
		                                           {G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_th, G->vr_agp_tr});
		F (OFS_RETURN) = legs >= 0.0f ? legs : F (OFS_RETURN);
	}
	game::self ().set (&qfields::frame, F (OFS_RETURN));
	if ((E (G->self)->vr_ag_act == qk::VR_AGP_SHOVE) || (E (G->self)->vr_ag_act == qk::VR_AGP_CAST))
	{
		// (no step in: the shove and the cast are from where it stands, as the model's frames were)
		qc::VR_AGP_ShoveAim (G->self);
	}
	else
	{
		t1 = !demo;
		const bool oneSaw = game::self ()->vr_ag_act == armed::actSaw && qc::VR_AM_OneSaw (game::self ()->vr_ag_kind);
		if ((s < (G->vr_agp_tw + G->vr_agp_ts + (oneSaw ? G->vr_agp_th : 0.0f))) && t1 && !E (G->self)->vr_ag_act_cast)
		{
			if (E (G->self)->vr_ag_act == qk::VR_AGP_THRUST)
			{
				// (its gun kept at you under the thrust)
				qc::VR_AGP_ShoveAim (G->self);
			}
			float step = (s < G->vr_agp_tw ? 1.0f : 3.0f) * sp;
			if (E (G->self)->vr_ag_act == qk::VR_AGP_THRUST)
			{
				step = qbi::cvar_hget (s < G->vr_agp_tw ? G->cvarh_vr_agrunt_thrust_step_draw
				                                        : G->cvarh_vr_agrunt_thrust_step_drive) *
				       sp;
				if (s < G->vr_agp_tw)
				{
					step = step / qvr::meleetell::skillWindup (); // (as far in all whatever its draw's length)
				}
			}
			if (E (G->self)->vr_ag_act == qk::VR_AGP_PUNCH)
			{
				// (meleeunarmed: as far in all whatever its phases' multipliers, as a slowed one's)
				step = step * qvr::meleetell::punchStride (s >= G->vr_agp_tw);
			}
			if (tellSwing)
			{
				// (meleetell: one short step in over the wind-up's motion, none in its hold; planted in the strike, or
				// the old 3 units a tenth of a second with Plant the Feet off)
				const int tellCls = VR_AGP_TellClass (G->self);
				step = s < G->vr_agp_tw           ? qvr::meleetell::stepAt (s, G->vr_agp_tw, tellCls) -
				                                        qvr::meleetell::stepAt (s - 0.1f, G->vr_agp_tw, tellCls)
				       : qvr::meleetell::plant () ? 0.0f
				                                  : step;
			}
			if (oneSaw)
			{
				step = qvr::onesaw::stepIn (s, G->vr_agp_tw) * sp; // (into you as it cuts, as id's ogre's own)
			}
			if (E (G->self)->vr_ag_act == qk::VR_AGP_SWING)
			{
				t0 = QI (qc::VR_AG_MeleeStandoff (G->self));
				ternary_77506 = QF (t0);
			}
			else
			{
				ternary_77506 = E (G->self)->vr_ag_act == qk::VR_AGP_THRUST
				                    ? qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_keep)
				                    : 0.0f;
			}
			float keep = oneSaw ? qvr::onesaw::stepKeep : ternary_77506;
			if (keep > 0.0f)
			{
				QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
				glm::vec3 to = QV (OFS_RETURN) - E (G->self)->origin;
				to.z = 0.0f;
				step = qbi::min_ (step, qbi::vlen (to) - keep);
			}
			if (step > 0.25f)
			{
				qc::ai_charge (game::self (), step);
			}
		}
	}
	if ((s < qc::VR_AGP_Length (G->self)) || !E (G->self)->vr_ag_act)
	{
		if (E (G->self)->vr_ag_act != 0.0f)
		{
			return;
		}
	}
	float was = E (G->self)->vr_ag_act;
	game::self ().set (&qfields::vr_ag_act, 0.0f);
	if (E (G->self)->vr_ag_act_cast != 0.0f)
	{
		// (a cast: no follow-up)
		was = -1.0f;
	}
	game::self ().set (&qfields::vr_ag_act_cast, 0.0f);
	t1 = E (G->self)->enemy.bits ();
	t0 = QI ((was == qk::VR_AGP_PUNCH) && t1);
	if (t0)
	{
		t1 = E (E (G->self)->enemy)->health > 0.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (G->self)->vr_ag_act_combo < 2.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = qbi::random () < 0.550000012f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		// vlen(VR_AI_Origin(self.enemy) - self.origin) < VR_AG_GRIP_REACH + 8)
		QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
		t1 = qbi::vlen (QV (OFS_RETURN) - E (G->self)->origin) < 60.0f;
	}
	if (QF (t0) && t1)
	{
		game::self ().set (&qfields::vr_ag_act_combo, E (G->self)->vr_ag_act_combo + 1.0f);
		qc::VR_AGP_Begin (qk::VR_AGP_PUNCH);
		return;
	}
	t0 = QI ((was == qk::VR_AGP_SWING) && E (G->self)->vr_ag_prop2.bits () && (E (G->self)->vr_ag_act_hand != 2.0f));
	t1 = E (G->self)->enemy.bits ();
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (E (G->self)->enemy)->health > 0.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = qbi::random () < 0.449999988f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
		t1 = qbi::vlen (QV (OFS_RETURN) - E (G->self)->origin);
		t1 = t1 < qc::VR_AG_MeleeStart (G->self);
	}
	if (QF (t0) && t1)
	{
		// (two held: the other hand follows up)
		qc::VR_AGP_Begin (qk::VR_AGP_SWING);
		return;
	}
	if (demo != 0.0f)
	{
		game::self ().set (&qfields::vr_ag_demo, 0.0f);
		QCALLD (E (G->self)->th_stand);
		return;
	}
	game::self ().set (&qfields::vr_ag_demo, 0.0f);
	qc::VR_AG_AfterAttack ();
}

// vr_armedgrunt_pose.qc:3294
void VR_AGP_Demo (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Demo);
	float t0;
	if ((!qbi::cvar_hget (G->cvarh_vr_agrunt_strike_demo) || G->vr_agp_quiet) || E (g_)->enemy.bits () ||
	    E (g_)->vr_ag_act || (E (g_)->health <= 0.0f) || E (g_)->vr_knockdown || (E (g_)->vr_ag_took_at > 0.0f) ||
	    ((c != VR_AG_CLASS_FISTS) && (c != VR_AG_CLASS_MELEE)))
	{
		return;
	}
	if ((E (g_)->vr_ag_demo_next <= 0.0f) || (E (g_)->vr_ag_demo_next > (G->time + 4.0f)))
	{
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random ();
		// (2 and up: one stroke again and again, every 2.5 s of the level's clock)
		const bool shown = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_demo) >= 2.0f;
		g_.set (&qfields::vr_ag_demo_next, shown ? (qbi::floor (G->time / 2.5f) + 1.0f) * 2.5f : t0);
		return;
	}
	if (G->time < E (g_)->vr_ag_demo_next)
	{
		return;
	}
	t0 = G->time + 1.60000002f;
	t0 = t0 + (qbi::random () * 0.800000012f);
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_strike_demo) >= 2.0f)
	{
		t0 = (qbi::floor (G->time / 2.5f) + 1.0f) * 2.5f;
	}
	g_.set (&qfields::vr_ag_demo_next, t0);
	const SelfScope selfScope (g_);
	game::self ().set (&qfields::vr_ag_demo, 1.0f);
	qc::VR_AGP_Attack ();
	// (no blow dealt: the air, never a neighbour in the row)
	game::self ().set (&qfields::vr_ag_act_hit, 2.0f);
	game::self ().set (&qfields::vr_ag_act_hitl, 1.0f);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_vr_armedgrunt_pose[] = {
	// vr_armedgrunt_pose.qc:3045
	{fnum::vr_agp_act, 0, fnum::vr_agp_act, [] (Ent) { qc::VR_AGP_Frame (); }},
};
// clang-format on
extern const game::FrameTable vr_armedgrunt_pose_frames {frames_vr_armedgrunt_pose,
                                                         (int)Q_COUNTOF (frames_vr_armedgrunt_pose)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
