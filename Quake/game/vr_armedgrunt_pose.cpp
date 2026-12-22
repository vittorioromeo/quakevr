// vr_armedgrunt_pose.cpp -- the game code of QuakeC's vr_armedgrunt_pose.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr_armedkinds.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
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
#include "../vr/tunables/vr_tunables_drill.hpp"

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
constexpr int VR_AGP_WriteDir = 20117;
constexpr int VR_AGP_WriteVec = 20118;
constexpr int VR_AGP_WriteShorts = 20119;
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
constexpr game::StrImm vr_saw_cut_wav {57688}; // "vr/saw_cut.wav"
constexpr game::StrImm vr_saw_idle_wav {57686}; // "vr/saw_idle.wav"
constexpr game::StrImm vr_saw_run_wav {57687}; // "vr/saw_run.wav"
constexpr game::StrImm vr_saw_stall_wav {57689}; // "vr/saw_stall.wav"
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
	// g.vr_ag_act_hit = 1;
	g_.set (&qfields::vr_ag_act_hit, 1.0f);
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vector fw = VR_AGP_ToWorld(fist - wind);
	const glm::vec3 fw = qc::VR_AGP_ToWorld (way);
	// VR_AGP_Strike(g, world, g.origin + VR_AGP_ToWorld(fist) - normalize(fw) * 6, normalize(fw));
	glm::vec3 from = E (g_)->origin;
	from = from + qc::VR_AGP_ToWorld (fist);
	from = from - qbi::normalize (fw) * 6.0f;
	qc::VR_AGP_Strike (g_, G->world, from, qbi::normalize (fw));
	// VR_AGP_Body(g);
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
	float dt, want, ternary, step, ternary_77504, w, t0;
	// float dt = min(0.1, max(0, time - g.vr_agk_tugt));
	dt = qbi::min_ (0.100000001f, qbi::max_ (0.0f, G->time - E (g_)->vr_agk_tugt));
	// g.vr_agk_tugt = time;
	g_.set (&qfields::vr_agk_tugt, G->time);
	// float want = g.vr_ag_tug_pl ? 1 : 0;
	if (E (g_)->vr_ag_tug_pl)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	want = ternary;
	// float step = dt / VR_AGK_TUG_EASE;
	step = dt / qk::VR_AGK_TUG_EASE;
	// g.vr_agk_tugw = want > g.vr_agk_tugw ? min(want, g.vr_agk_tugw + step) : max(want, g.vr_agk_tugw - step);
	if (want > E (g_)->vr_agk_tugw)
	{
		t0 = qbi::min_ (want, E (g_)->vr_agk_tugw + step);
		ternary_77504 = t0;
	}
	else
	{
		ternary_77504 = qbi::max_ (want, E (g_)->vr_agk_tugw - step);
	}
	g_.set (&qfields::vr_agk_tugw, ternary_77504);
	// float w = g.vr_agk_tugw * g.vr_agk_tugw * (3 - 2 * g.vr_agk_tugw); // (smooth)
	t0 = E (g_)->vr_agk_tugw * E (g_)->vr_agk_tugw;
	w = t0 * (3.0f - (2.0f * E (g_)->vr_agk_tugw));
	// vr_agk_tugs = 1 + (max(1, cvar_hget(cvarh_vr_agrunt_tug_ik_stretch)) - 1) * w;
	t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_ik_stretch)) - 1.0f;
	G->vr_agk_tugs = 1.0f + (t0 * w);
	// return vr_agk_tugs;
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
	glm::vec3 v0;
	// vector(vector l) VR_AGP_ToWorld = { return vr_agp_f * l_x - vr_agp_r * l_y + '0 0 1' * l_z; };
	v0 = (G->vr_agp_f * l.x) - (G->vr_agp_r * l.y);
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * l.z);
}

// vr_armedgrunt_pose.qc:141
glm::vec3 VR_AGP_ToLocal (glm::vec3 w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ToLocal);
	glm::vec3 o;
	// o_x = w * vr_agp_f;
	o.x = qdot (w, G->vr_agp_f);
	// o_y = -(w * vr_agp_r);
	o.y = 0.0f - qdot (w, G->vr_agp_r);
	// o_z = w_z;
	o.z = w.z;
	// return o;
	return o;
}

// vr_armedgrunt_pose.qc:149
glm::vec3 VR_AGP_Nlerp (glm::vec3 a, glm::vec3 b, float t)
{
	const FnFrame frame (fnum::VR_AGP_Nlerp);
	glm::vec3 m, ternary, v0;
	bool t0;
	// vector m = a + (b - a) * t;
	m = a + ((b - a) * t);
	// return vlen(m) > 0.0001 ? normalize(m) : b;
	t0 = qbi::vlen (m) > 9.99999975e-05f;
	if (t0)
	{
		v0 = qbi::normalize (m);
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
	glm::vec3 v0;
	// vector(vector a, vector c, vector b, float t) VR_AGP_Bezier = { return a * ((1 - t) * (1 - t)) + c * (2 * t * (1 - t)) + b * (t * t); };
	v0 = a * ((1.0f - t) * (1.0f - t));
	v0 = v0 + (c * ((2.0f * t) * (1.0f - t)));
	return v0 + (b * (t * t));
}

// vr_armedgrunt_pose.qc:154
float VR_AGP_Ease (float x, float to, float rate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Ease);
	float ternary, t0;
	// float(float x, float to, float rate) VR_AGP_Ease = { return x < to ? min(to, x + rate * frametime) : max(to, x - rate * frametime); };
	if (x < to)
	{
		t0 = qbi::min_ (to, x + (rate * G->frametime));
		ternary = t0;
		return ternary;
	}
	ternary = qbi::max_ (to, x - (rate * G->frametime));
	return ternary;
}

// vr_armedgrunt_pose.qc:159
float VR_AGP_Heavy (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Heavy);
	float wid;
	int t0;
	// if(p.owner.vr_ag_prop2)
	if (E (E (p)->owner)->vr_ag_prop2)
	{
		// return FALSE; // (two held: one in each hand)
		return 0.0f;
	}
	// float wid = p.weapon;
	wid = E (p)->weapon;
	// if(wid == WID_SWORD)
	if (wid == 13.0f)
	{
		// return VR_ADMelee_Heavy(VR_ADMelee_Kind(p.weaponflags)); // (AD's hammer and mace; swords one-handed)
		return qc::VR_ADMelee_Heavy (qc::VR_ADMelee_Kind (E (p)->weaponflags));
	}
	// return wid == WID_AXE || wid == WID_MJOLNIR || wid == WID_CHAINSAW || wid == WID_SUPERAXE;
	t0 = QI ((wid == 2.0f) || (wid == 3.0f));
	t0 = QI (QF (t0) || (wid == 14.0f));
	return QF (t0) || (wid == 18.0f);
}

// vr_armedgrunt_pose.qc:176
float VR_AGH_Code (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGH_Code);
	float wid, k, ternary, t0;
	int t1 = I (87042); // (read before written on a path: the VM's slot)
	// float wid = p.weapon;
	wid = E (p)->weapon;
	// if(vr_ad_data && p.weaponinst && p.weaponinst.wi_adup)
	t0 = G->vr_ad_data && E (p)->weaponinst.bits ();
	if (QI (t0))
	{
		t1 = QI (E (E (p)->weaponinst)->wi_adup);
	}
	if (t0 && QF (t1))
	{
		// if(wid == WID_AXE) { return VR_AG_CODE_SHADOWAXE; }
		if (wid == 2.0f)
		{
			return G->VR_AG_CODE_SHADOWAXE_;
		}
		// if(wid == WID_SUPER_SHOTGUN) { return VR_AG_CODE_WIDOWMAKER; }
		if (wid == 5.0f)
		{
			return G->VR_AG_CODE_WIDOWMAKER_;
		}
		// if(wid == WID_LIGHTNING) { return VR_AG_CODE_PLASMAGUN; }
		if (wid == 11.0f)
		{
			return G->VR_AG_CODE_PLASMAGUN_;
		}
		// if(wid == WID_SWORD)
	}
	if (wid == 13.0f)
	{
		// float k = VR_ADMelee_Kind(p.weaponflags);
		k = qc::VR_ADMelee_Kind (E (p)->weaponflags);
		// return VR_ADMelee_Heavy(k) ? VR_AG_CODE_ADMELEE + k : WID_SWORD;
		t0 = qc::VR_ADMelee_Heavy (k) != 0.0f;
		if (QI (t0))
		{
			ternary = G->BOT_PARRY_NEAR_ + k;
			return ternary;
		}
		ternary = 13.0f;
		return ternary;
	}
	// return wid;
	return wid;
}

// vr_armedgrunt_pose.qc:196
float VR_AGH_Hands (Ent g_, Ent p)
{
	QCPP_ENTERF (20077);
	float t0;
	glm::vec3 h;
	// vr_agh_set = 0;
	G->vr_agh_set = 0.0f;
	// if(!p || !g || g.vr_ag_prop2)
	t0 = QCPP_ENOT (p) || QCPP_ENOT (g_);
	if (t0 || E (g_)->vr_ag_prop2.bits ())
	{
		// return 0;
		return QRET (0.0f);
	}
	// vector h = weapondrawnpose(world, VR_AM_PoseKind(g.vr_ag_kind) * 1000 + VR_AGH_Code(p), 24);
	t0 = qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 1000.0f;
	t0 = t0 + qc::VR_AGH_Code (p);
	h = bi::weapondrawnpose (G->world, t0, 24.0f);
	// vr_agh_set = h_y;
	G->vr_agh_set = h.y;
	// return h_x;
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
	float h;
	int ternary, t0;
	// if(p.owner.vr_ag_prop2)
	if (E (E (p)->owner)->vr_ag_prop2)
	{
		// return FALSE; // (two held: one in each hand)
		return 0.0f;
	}
	// float h = VR_AGH_Hands(p.owner, p);
	h = qc::VR_AGH_Hands (E (p)->owner, p);
	// if(VR_AGP_Pole(p))
	t0 = QI (qc::VR_AGP_Pole (p) != 0.0f);
	if (t0)
	{
		// return vr_agh_set != 1; // (a pole weapon in both hands unless its Weapon Holds row says One-Handed)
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
	float t2 = F (87043); // (read before written on a path: the VM's slot)
	float sp, ternary, t0, t1;
	// float sp = g.vr_ag_act_speed;
	sp = E (g_)->vr_ag_act_speed;
	// return (sp > 0 && sp != 1 && (g.vr_ag_act == VR_AGP_SWING || g.vr_ag_act == VR_AGP_PUNCH || g.vr_ag_act == VR_AGP_THRUST)) ?
	t1 = sp != 1.0f;
	t0 = (sp > 0.0f) && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_act == G->VR_ATT_DAGGER_;
		if (!QI (t1))
		{
			t2 = E (g_)->vr_ag_act == G->TRUE_;
		}
		t1 = (t1 || t2) || E (g_)->vr_ag_act == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	if (t0 && t1)
	{
		// min(3, max(0.1, sp)) : 1;
		t0 = qbi::min_ (3.0f, qbi::max_ (0.100000001f, sp));
		ternary = t0;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_armedgrunt_pose.qc:253
void VR_AGP_Times (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Times);
	float k, ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, heavy, ternary_77507, ternary_77508,
	    ternary_77509, sp, t0;
	// vr_agp_th = 0;
	G->vr_agp_th = 0.0f;
	// if(g.vr_ag_act == VR_AGP_PUNCH)
	if (E (g_)->vr_ag_act == qk::VR_AGP_PUNCH)
	{
		// float k = g.vr_ag_act_kind;
		k = E (g_)->vr_ag_act_kind;
		// vr_agp_tw = k == 0 ? 0.08 : k == 1 ? 0.12 : 0.14;
		if (k == 0.0f)
		{
			ternary = 0.0799999982f;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77502 = 0.119999997f;
			}
			else
			{
				ternary_77502 = 0.140000001f;
			}
			ternary = ternary_77502;
		}
		G->vr_agp_tw = ternary;
		// vr_agp_ts = k == 0 ? 0.1 : k == 1 ? 0.11 : 0.13;
		if (k == 0.0f)
		{
			ternary_77503 = 0.100000001f;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77504 = 0.109999999f;
			}
			else
			{
				ternary_77504 = 0.129999995f;
			}
			ternary_77503 = ternary_77504;
		}
		G->vr_agp_ts = ternary_77503;
		// vr_agp_tr = k == 0 ? 0.18 : 0.24;
		if (k == 0.0f)
		{
			ternary_77505 = 0.180000007f;
		}
		else
		{
			ternary_77505 = 0.239999995f;
		}
		G->vr_agp_tr = ternary_77505;
		// (meleeunarmed: each phase by its multiplier, vr_unarmed_tell_mul_*; the engine's agTimes too)
		qvr::meleetell::punchTimes (G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_tr);
		// else if(g.vr_ag_act == VR_AGP_SAW)
	}
	else if (E (g_)->vr_ag_act == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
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
		// else if(g.vr_ag_act == VR_AGP_THRUST)
	}
	else if (E (g_)->vr_ag_act == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// vr_agp_tw = max(0.01, cvar_hget(cvarh_vr_agrunt_thrust_draw_t));
		G->vr_agp_tw = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_draw_t));
		// vr_agp_ts = max(0.01, cvar_hget(cvarh_vr_agrunt_thrust_drive_t));
		G->vr_agp_ts = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_drive_t));
		// vr_agp_th = max(0, cvar_hget(cvarh_vr_agrunt_thrust_hold_t));
		G->vr_agp_th = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_hold_t));
		// vr_agp_tr = max(0.01, cvar_hget(cvarh_vr_agrunt_thrust_back_t));
		G->vr_agp_tr = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_back_t));
		// (meleeskill: its draw back and its way back to its aim by the difficulty)
		qvr::meleetell::skillTimes (G->vr_agp_tw, G->vr_agp_tr);
		// else if(g.vr_ag_act == VR_AGP_CAST)
	}
	else if (E (g_)->vr_ag_act == G->AID_LAVA_NAILS_)
	{
		// vr_agp_tw = VR_AGP_CAST_RAISE;
		G->vr_agp_tw = qk::VR_AGP_CAST_RAISE;
		// vr_agp_ts = VR_AGP_CAST_HOLD;
		G->vr_agp_ts = qk::VR_AGP_CAST_HOLD;
		// vr_agp_tr = VR_AGP_CAST_LOWER;
		G->vr_agp_tr = qk::VR_AGP_CAST_LOWER;
		// else if(g.vr_ag_act == VR_AGP_SHOVE)
	}
	else if (E (g_)->vr_ag_act == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// vr_agp_tw = VR_AGP_SHOVE_WIND;
		G->vr_agp_tw = qk::VR_AGP_SHOVE_WIND;
		// vr_agp_ts = VR_AGP_SHOVE_PUSH;
		G->vr_agp_ts = qk::VR_AGP_SHOVE_PUSH;
		// vr_agp_th = VR_AGP_SHOVE_RECOVER;
		G->vr_agp_th = qk::VR_AGP_SHOVE_RECOVER;
		// vr_agp_tr = VR_AGP_SHOVE_BACK;
		G->vr_agp_tr = qk::VR_AGP_SHOVE_BACK;
		// (meleeunarmed: each phase by its multiplier, as a punch's)
		qvr::meleetell::shoveTimes (G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_th, G->vr_agp_tr);
		// else
		// float heavy = g.vr_ag_prop && VR_AGP_Heavy(g.vr_ag_prop); // (its weight: as before, in one hand or two)
	}
	else
	{
		t0 = E (g_)->vr_ag_prop.bits ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGP_Heavy (E (g_)->vr_ag_prop);
		}
		heavy = t0 && F (OFS_RETURN);
		// vr_agp_tw = heavy ? 0.36 : 0.28;
		if (heavy != 0.0f)
		{
			ternary_77507 = 0.360000014f;
		}
		else
		{
			ternary_77507 = 0.280000001f;
		}
		G->vr_agp_tw = ternary_77507;
		// vr_agp_ts = heavy ? 0.18 : 0.15;
		if (heavy != 0.0f)
		{
			ternary_77508 = 0.180000007f;
		}
		else
		{
			ternary_77508 = 0.150000006f;
		}
		G->vr_agp_ts = ternary_77508;
		// vr_agp_tr = heavy ? 0.36 : 0.3;
		if (heavy != 0.0f)
		{
			ternary_77509 = 0.360000014f;
		}
		else
		{
			ternary_77509 = 0.300000012f;
		}
		G->vr_agp_tr = ternary_77509;
		if (E (g_)->vr_ag_act == qk::VR_AGP_SWING) // (meleetell: the swing's times; its recovery from above)
		{
			qvr::meleetell::swingTimes (VR_AGP_TellClass (g_), E (g_)->vr_ag_act_kind, G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_tr);
		}
		// float sp = VR_AGP_Speed(g);
	}
	sp = qc::VR_AGP_Speed (g_);
	// if(sp != 1) // (slowed, or an elite's quicker: every phase as much)
	if (sp != 1.0f)
	{
		// vr_agp_tw = vr_agp_tw / sp;
		G->vr_agp_tw = G->vr_agp_tw / sp;
		// vr_agp_ts = vr_agp_ts / sp;
		G->vr_agp_ts = G->vr_agp_ts / sp;
		// vr_agp_th = vr_agp_th / sp;
		G->vr_agp_th = G->vr_agp_th / sp;
		// vr_agp_tr = vr_agp_tr / sp;
		G->vr_agp_tr = G->vr_agp_tr / sp;
	}
	// };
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
	int t;
	glm::vec3 at, v0;
	// entity t = g.enemy;
	t = E (g_)->enemy.ofs ();
	// if(!t)
	if (!t)
	{
		// return '40 0 10';
		return glm::vec3 (40.0f, 0.0f, 10.0f);
	}
	// vector at = VR_AI_Origin(t) + '0 0 1' * ((t.flags & FL_CLIENT) ? 8 : (t.mins_z + t.maxs_z) * 0.5);
	v0 = qc::VR_AI_Origin (self, Ent (t));
	if ((float)((int)E (t)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ternary = 8.0f;
	}
	else
	{
		ternary = (E (t)->mins.z + E (t)->maxs.z) * 0.5f;
	}
	at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ternary);
	// return VR_AGP_ToLocal(at - g.origin);
	return qc::VR_AGP_ToLocal (at - E (g_)->origin);
}

// vr_armedgrunt_pose.qc:338
void VR_AGP_CastShot (Ent g_, glm::vec3 org, float offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_CastShot);
	// entity oldself = self;
	// self = g;
	{
		const SelfScope selfScope (g_);
		// vr_hk_shot_from = 1;
		G->vr_hk_shot_from = 1.0f;
		// vr_hk_shot_org = org;
		G->vr_hk_shot_org = org;
		// hknight_shot(offset);
		qc::hknight_shot (offset);
		// vr_hk_shot_from = 0;
		G->vr_hk_shot_from = 0.0f;
		// self = oldself;
	}
	// vr_am_cast_shots = vr_am_cast_shots + 1;
	G->vr_am_cast_shots = G->vr_am_cast_shots + 1.0f;
	// };
}

// vr_armedgrunt_pose.qc:352
float VR_AGP_CastSide (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_CastSide);
	float ternary;
	int t1 = I (87042); // (read before written on a path: the VM's slot)
	int t0;
	// return (g.vr_ag_prop && g.vr_ag_prop.vr_ag_left) ? 0 : 1;
	t0 = E (g_)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = QI (E (E (g_)->vr_ag_prop)->vr_ag_left);
	}
	if (QF (t0) && QF (t1))
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_armedgrunt_pose.qc:356
glm::vec3 VR_AGP_Palm (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Palm);
	float side, ternary;
	glm::vec3 at, v0;
	// float side = VR_AGP_CastSide(g);
	side = qc::VR_AGP_CastSide (g_);
	// vector at = weapondrawnpose(g, side, 41);
	at = bi::weapondrawnpose (g_, side, 41.0f);
	// if(at != '0 0 0')
	if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return at;
		return at;
	}
	// makevectors([0, g.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	// return g.origin + v_forward * 20 + v_right * (side ? -8 : 8) + '0 0 1' * (g.maxs_z * 0.6);
	v0 = E (g_)->origin + (G->v_forward * 20.0f);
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
	float t1 = F (87042); // (read before written on a path: the VM's slot)
	float t0;
	int g_;
	// entity g = self.owner;
	g_ = self->owner.ofs ();
	// if(!g || g.health <= 0 || !g.enemy || g.enemy.health <= 0 || self.cnt > 3)
	t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t1 = E (g_)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_ENOT (E (g_)->enemy);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (E (g_)->enemy)->health <= 0.0f;
	}
	if ((t0 || t1) || self->cnt > 3.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// VR_AGP_CastShot(g, VR_AGP_Palm(g), self.cnt); // (his palm as drawn now: it follows his hand)
	QSETV (OFS_RETURN, qc::VR_AGP_Palm (Ent (g_)));
	qc::VR_AGP_CastShot (Ent (g_), QV (OFS_RETURN), self->cnt);
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_armedgrunt_pose.qc:385
void VR_AGP_CastVolley (Ent g_, glm::vec3 org, glm::vec3 grip, float by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_CastVolley);
	int c;
	glm::vec3 ternary, v0;
	// g.vr_ag_act_cast = 2;
	g_.set (&qfields::vr_ag_act_cast, 2.0f);
	// if(!g.enemy)
	if (!E (g_)->enemy)
	{
		// return;
		return;
	}
	// VR_AGP_CastShot(g, org, -2); // (the first at the blow)
	qc::VR_AGP_CastShot (g_, org, -2.0f);
	// entity c = spawn();
	c = bi::spawn ().ofs ();
	// c.classname = "vr_ag_caster";
	Ent (c).set (&qfields::classname, qstr::vr_ag_caster);
	// c.owner = g;
	Ent (c).set (&qfields::owner, g_);
	// c.cnt = -1;
	Ent (c).set (&qfields::cnt, -1.0f);
	// c.weapon = by;
	Ent (c).set (&qfields::weapon, by);
	// c.view_ofs = org - g.origin;
	Ent (c).set (&qfields::view_ofs, org - E (g_)->origin);
	// c.think = VR_AGP_CastTick;
	Ent (c).set (&qfields::think, G->VR_AGP_CastTick);
	// c.nextthink = time + 0.1;
	Ent (c).set (&qfields::nextthink, G->time + 0.100000001f);
	// vr_am_casts = vr_am_casts + 1;
	G->vr_am_casts = G->vr_am_casts + 1.0f;
	// vr_am_cast_org = org;
	G->vr_am_cast_org = org;
	// vr_am_cast_grip = grip;
	G->vr_am_cast_grip = grip;
	// vr_am_cast_tip = g.vr_ag_prop ? weaponmuzzle(g.vr_ag_prop) : g.origin;
	if (E (g_)->vr_ag_prop)
	{
		v0 = qc::weaponmuzzle (E (g_)->vr_ag_prop);
		ternary = v0;
	}
	else
	{
		ternary = E (g_)->origin;
	}
	G->vr_am_cast_tip = ternary;
	// vr_am_cast_by = by;
	G->vr_am_cast_by = by;
	// VR_AG_Log(sprintf("agp: cast its fireballs from its palm at %v, %.0f from its shoulder", org, vlen(org - grip)));
	F (OFS_RETURN) = qbi::vlen (org - grip);
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::agp_cast_its_fireballs_from_its, org, F (OFS_RETURN)).bits ())));
	// };
}

// vr_armedgrunt_pose.qc:414
float VR_AGP_Bayonet (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Bayonet);
	float t0 = F (77500); // (read before written on a path: the VM's slot)
	// return p && VR_AG_Class(p.weapon) != VR_AG_CLASS_MELEE && VR_Attach_Strikes(VR_Attach_Of(p.weaponinst));
	if (p)
	{
		t0 = qc::VR_AG_Class (E (p)->weapon) != 1.0f;
	}
	t0 = p.bits () && t0;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Attach_Strikes (qc::VR_Attach_Of (E (p)->weaponinst));
	}
	return t0 && F (OFS_RETURN);
}

// vr_armedgrunt_pose.qc:418
float VR_AGP_Thrusts (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Thrusts);
	float t0, t1;
	// float(entity g) VR_AGP_Thrusts = { return VR_AGP_Bayonet(g.vr_ag_prop) && !g.vr_ag_prop2; };
	t0 = qc::VR_AGP_Bayonet (E (g_)->vr_ag_prop);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_ENOT (E (g_)->vr_ag_prop2);
	}
	return t0 && t1;
}

// vr_armedgrunt_pose.qc:429
void VR_AGP_BayonetStab (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_BayonetStab);
	float xdmg, t0, t4;
	int victim;
	glm::vec3 way, org;
	// float xdmg = cvar_hget(cvarh_vr_agrunt_melee_dmg_bayonet) + VR_HotBlade_Extra(self, xHand);
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_dmg_bayonet);
	xdmg = t0 + qc::VR_HotBlade_Extra (G->self, xHand);
	// vector way = normalize(self.handvel);
	way = qbi::normalize (E (G->self)->handvel);
	// self.muzzlepos = self.muzzlepos + way * 6.5; // (the blade's tip, past the muzzle: ATTACHMENTS.md, "The bayonet")
	game::self ().set (&qfields::muzzlepos, E (G->self)->muzzlepos + (way * 6.5f));
	// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 14))
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 14.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// vector org = trace_endpos - v_forward * 4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.axhitme = 1;
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// vr_agp_stabs = vr_agp_stabs + 1;
		G->vr_agp_stabs = G->vr_agp_stabs + 1.0f;
		// vr_agp_stab_dmg = xdmg;
		G->vr_agp_stab_dmg = xdmg;
		// vr_agp_stab_on = victim;
		G->vr_agp_stab_on = Ent (victim);
		// if(T_Damage_VRMelee(victim, self, self, xdmg))
		t0 = qc::T_Damage_VRMelee (Ent (victim), G->self, G->self, xdmg) != 0.0f;
		if (QI (t0))
		{
			// VR_HitBloodSplash(victim, org, xdmg);
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		// VR_SoundVaried(self, VRGetHandChannel(xHand), VR_Melee_HitSoundOn(victim, "knight/sword2.wav", TRUE), 1.0, ATTN_NORM);
		t4 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
		I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::knight_sword2_wav, G->TRUE_).id ();
		qc::VR_SoundVaried (G->self, t4, game::Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		// return;
		return;
	}
	// VR_Melee_WallMark(xHand, xdmg, FALSE); // (a wall: a stab's mark, as a sword's point leaves)
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, G->cVR_OffHand);
	// VR_SoundVaried(self, VRGetHandChannel(xHand), "player/axhit2.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (G->self,
	                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                    qstr::player_axhit2_wav,
	                    1.0f,
	                    G->TRUE_);
	// };
}

// vr_armedgrunt_pose.qc:458
void VR_AGP_Strike (Ent g_, Ent p, glm::vec3 from, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Strike);
	float kl, ternary_77509, ternary_77520, h, ternary_77529, ternary_77530, wid, cells, t0;
	int t2 = I (87048); // (read before written on a path: the VM's slot)
	int ternary, t, oldself, ternary_77531, ternary_77534;
	glm::vec3 kr, ternary_77513, ternary_77516, a, ternary_77526, v0;
	// if(!VR_AG_BlowLands(g, p))
	t0 = qc::VR_AG_BlowLands (g_, p);
	if (!QI (t0))
	{
		// g.vr_ag_strikes = g.vr_ag_strikes + 1;
		g_.set (&qfields::vr_ag_strikes, E (g_)->vr_ag_strikes + 1.0f);
		// vr_agp_events = vr_agp_events + 1;
		G->vr_agp_events = G->vr_agp_events + 1.0f;
		// VR_AG_Log(sprintf("agp: %s blow at %s: outside its arc or reach, missed", p ? p.netname : "a fist's",
		if (p)
		{
			ternary = E (p)->netname.id ();
		}
		else
		{
			ternary = qstr::a_fist_s.id ();
			// g.enemy.classname));
		}
		qc::VR_AG_Log (game::Str (
		    QI (bi::sprintf (qstr::agp_s_blow_at_s_outside, ternary, E (E (g_)->enemy)->classname.bits ()).bits ())));
		// return;
		return;
	}
	// if(p && VR_MeleeArc_Shown())
	if (p)
	{
		F (OFS_RETURN) = qc::VR_MeleeArc_Shown ();
	}
	if (p.bits () && F (OFS_RETURN))
	{
		// VR_MeleeArc_ShowLanded(p); // QVR: Show Melee Arcs: its swing red, a dot at its tip (vr_meleerules.qc)
		qc::VR_MeleeArc_ShowLanded (p);
	}
	// if(vr_agk_on)
	if (G->vr_agk_on != 0.0f)
	{
		// float kl = p ? p.vr_ag_left : (g.vr_ag_act_kind == 0 || g.vr_ag_act_kind == 2);
		if (p)
		{
			ternary_77509 = E (p)->vr_ag_left;
		}
		else
		{
			t0 = E (g_)->vr_ag_act_kind == 0.0f;
			if (!QI (t0))
			{
				t2 = QI (E (g_)->vr_ag_act_kind == 2.0f);
			}
			ternary_77509 = t0 || QF (t2);
		}
		kl = ternary_77509;
		// vector kr = kl ? vr_agk_lr : vr_agk_rr;
		if (kl != 0.0f)
		{
			ternary_77513 = G->vr_agk_lr;
		}
		else
		{
			ternary_77513 = G->vr_agk_rr;
		}
		kr = ternary_77513;
		// VR_AGP_Body(g);
		qc::VR_AGP_Body (g_);
		// from = from + VR_AGP_ToWorld(kl ? vr_agk_lp : vr_agk_rp);
		if (kl != 0.0f)
		{
			ternary_77516 = G->vr_agk_lp;
		}
		else
		{
			ternary_77516 = G->vr_agk_rp;
		}
		from = from + qc::VR_AGP_ToWorld (ternary_77516);
		// if(vlen(kr) > 0.01)
		t0 = qbi::vlen (kr) > 0.00999999978f;
		if (QI (t0))
		{
			// dir = VR_AG_Rotate(dir, normalize(VR_AGP_ToWorld(kr)), vlen(kr));
			v0 = qbi::normalize (qc::VR_AGP_ToWorld (kr));
			dir = qc::VR_AG_Rotate (dir, v0, qbi::vlen (kr));
		}
		// if(g.enemy)
	}
	if (E (g_)->enemy)
	{
		// entity t = g.enemy;
		t = E (g_)->enemy.ofs ();
		// dir = normalize(VR_AI_Origin(t) + '0 0 1' * ((t.flags & FL_CLIENT) ? 8 : (t.mins_z + t.maxs_z) * 0.5) - from);
		v0 = qc::VR_AI_Origin (game::self (), Ent (t));
		if ((float)((int)E (t)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			ternary_77520 = 8.0f;
		}
		else
		{
			ternary_77520 = (E (t)->mins.z + E (t)->maxs.z) * 0.5f;
		}
		dir = qbi::normalize ((v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ternary_77520)) - from);
	}
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = g;
	G->self = g_;
	// vr_drp_w = p; // (the directional parry reads which weapon swings: vr_dirparry.qc)
	G->vr_drp_w = p;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// self.handpos = from;
	game::self ().set (&qfields::handpos, from);
	// vector a = vectoangles(dir);
	a = bi::vectoangles (dir);
	// a_x = -a_x;
	a.x = 0.0f - a.x;
	// self.handrot = a;
	game::self ().set (&qfields::handrot, a);
	// self.shotrot = '0 0 0';
	game::self ().set (&qfields::shotrot, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.handvel = dir * 300;
	game::self ().set (&qfields::handvel, dir * 300.0f);
	// self.muzzlepos = p ? weaponmuzzle(p) : from + dir * 4;
	if (p)
	{
		v0 = qc::weaponmuzzle (p);
		ternary_77526 = v0;
	}
	else
	{
		ternary_77526 = from + (dir * 4.0f);
	}
	t0 = QF (QCPP_ADDRESS (G->self, fld::muzzlepos, 658485));
	QCPP_STOREPV3 (QI (t0), ternary_77526);
	// if(p && vlen(self.muzzlepos - from) < 4)
	if (p)
	{
		t0 = qbi::vlen (E (G->self)->muzzlepos - from) < 4.0f;
	}
	if (p.bits () && t0)
	{
		// self.muzzlepos = from + dir * 24;
		game::self ().set (&qfields::muzzlepos, from + (dir * 24.0f));
	}
	// self.weapon = p ? p.weapon : WID_FIST;
	if (p)
	{
		ternary_77529 = E (p)->weapon;
	}
	else
	{
		ternary_77529 = 0.0f;
	}
	game::self ().set (&qfields::weapon, ternary_77529);
	// self.weaponflags = p ? p.weaponflags : 0;
	if (p)
	{
		ternary_77530 = E (p)->weaponflags;
	}
	else
	{
		ternary_77530 = 0.0f;
	}
	game::self ().set (&qfields::weaponflags, ternary_77530);
	// self.weaponinst = p ? p.weaponinst : world;
	if (p)
	{
		ternary_77531 = E (p)->weaponinst.ofs ();
	}
	else
	{
		ternary_77531 = G->world.ofs ();
	}
	game::self ().set (&qfields::weaponinst, Ent (ternary_77531));
	// makevectors(a);
	bi::makevectors (a);
	// VRSetMeleeHitSoundPlayed(h, FALSE);
	qc::VRSetMeleeHitSoundPlayed (game::self (), h, G->cVR_OffHand);
	// float wid = self.weapon;
	wid = E (G->self)->weapon;
	// float cells = self.ammo_cells;
	cells = E (G->self)->ammo_cells;
	// self.ammo_cells = 0; // (Mjolnir as the hammer: no lightning)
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
			// else if(g.vr_ag_act == VR_AGP_THRUST && VR_AGP_Bayonet(p)) { VR_AGP_BayonetStab(h); }
			break;
		default:
			if (E (g_)->vr_ag_act == G->QVR_HS_RIGHT_HIP_HOLSTER_ && qc::VR_AGP_Bayonet (p))
			{
				qc::VR_AGP_BayonetStab (h);
				// else                               { W_GunMelee(h); }
			}
			else
			{
				qc::W_GunMelee (h);
				// self.ammo_cells = cells;
			}
			break;
	}
	game::self ().set (&qfields::ammo_cells, cells);
	// self.weaponinst = world;
	game::self ().set (&qfields::weaponinst, G->world);
	// self.vr_ag_strikes = self.vr_ag_strikes + 1;
	game::self ().set (&qfields::vr_ag_strikes, E (G->self)->vr_ag_strikes + 1.0f);
	// vr_agp_events = vr_agp_events + 1;
	G->vr_agp_events = G->vr_agp_events + 1.0f;
	// VR_AG_Log(sprintf("agp: %s blow (%s) at %s", p ? p.netname : "a fist's", vtos(from), self.enemy.classname));
	if (p)
	{
		ternary_77534 = E (p)->netname.id ();
	}
	else
	{
		ternary_77534 = qstr::a_fist_s.id ();
	}
	bi::vtos (from);
	qc::VR_AG_Log (game::Str (QI (
	    bi::sprintf (qstr::agp_s_blow_s_at_s, ternary_77534, F (OFS_RETURN), E (E (G->self)->enemy)->classname.bits ())
	        .bits ())));
	// vr_drp_w = world;
	G->vr_drp_w = G->world;
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

// vr_armedgrunt_pose.qc:536
void VR_AGP_Fists (Ent g_, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Fists);
	float ternary, k, s, kind, left, m, u, pe, u2, kg, t2;
	int t0;
	glm::vec3 r, l, sh, ternary_77517, guard, ternary_77523, tl, d, hit, wind, ctl, ternary_77541, ternary_77544, fist,
	    v0, v4, v7;
	// g.vr_ag_readyw = VR_AGP_Ease(g.vr_ag_readyw, g.enemy ? 0.75 : 0, 3);
	if (E (g_)->enemy)
	{
		ternary = 0.75f;
	}
	else
	{
		ternary = 0.0f;
	}
	g_.set (&qfields::vr_ag_readyw, qc::VR_AGP_Ease (E (g_)->vr_ag_readyw, ternary, 3.0f));
	// float k = g.vr_ag_readyw;
	k = E (g_)->vr_ag_readyw;
	// vector r = VR_AGP_GUARD_R;
	r = G->VR_AGP_GUARD_R_;
	// vector l = VR_AGP_GUARD_L;
	l = G->VR_AGP_GUARD_L_;
	// float s = time - g.vr_ag_act_at;
	s = G->time - E (g_)->vr_ag_act_at;
	// if(g.vr_ag_act == VR_AGP_PUNCH)
	if (E (g_)->vr_ag_act == qk::VR_AGP_PUNCH)
	{
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (g_);
		// float kind = g.vr_ag_act_kind; // 0 a jab (left), 1 a cross (right), 2 a hook (left), 3 a hook (right), 4 an uppercut (right)
		kind = E (g_)->vr_ag_act_kind;
		// float left = kind == 0 || kind == 2;
		left = (kind == 0.0f) || (kind == 2.0f);
		// vector sh = left ? VR_AGP_SHOULDER_L : VR_AGP_SHOULDER_R;
		if (left != 0.0f)
		{
			ternary_77517 = G->VR_AGP_SHOULDER_L_;
		}
		else
		{
			ternary_77517 = G->VR_AGP_SHOULDER_R_;
		}
		sh = ternary_77517;
		// vector guard = left ? l : r;
		if (left != 0.0f)
		{
			ternary_77523 = l;
		}
		else
		{
			ternary_77523 = r;
		}
		guard = ternary_77523;
		// vector tl = VR_AGP_TargetLocal(g);
		tl = qc::VR_AGP_TargetLocal (game::self (), g_);
		// if(kind == 4)
		if (kind == 4.0f)
		{
			// tl_z = tl_z + 4;
			tl.z = tl.z + 4.0f;
		}
		// vector d = tl - sh;
		d = tl - sh;
		// vector hit = sh + normalize(d) * min(vlen(d) - 2, VR_AGP_ARM_REACH);
		v0 = qbi::normalize (d);
		F (OFS_PARM0) = qbi::vlen (d) - 2.0f;
		F (OFS_PARM1) = G->MGP_POISE_;
		QCPP_BUILTIN (658649, 2, 57); // min
		hit = sh + (v0 * F (OFS_RETURN));
		// vector wind = guard - '3 0 0';
		wind = guard - glm::vec3 (3.0f, 0.0f, 0.0f);
		// vector ctl = (guard + hit) * 0.5;
		ctl = (guard + hit) * 0.5f;
		// if(kind == 2 || kind == 3)
		if ((kind == 2.0f) || (kind == 3.0f))
		{
			// wind = guard + (left ? '-4 8 0' : '-4 -8 0');
			if (left != 0.0f)
			{
				ternary_77541 = glm::vec3 (-4.0f, 8.0f, 0.0f);
			}
			else
			{
				ternary_77541 = glm::vec3 (-4.0f, -8.0f, 0.0f);
			}
			wind = guard + ternary_77541;
			// ctl = sh + (left ? '12 12 3' : '12 -12 3');
			if (left != 0.0f)
			{
				ternary_77544 = glm::vec3 (12.0f, 12.0f, 3.0f);
			}
			else
			{
				ternary_77544 = glm::vec3 (12.0f, -12.0f, 3.0f);
			}
			ctl = sh + ternary_77544;
			// else if(kind == 4)
		}
		else if (kind == 4.0f)
		{
			// wind = '6 -6 2';
			wind = glm::vec3 (6.0f, -6.0f, 2.0f);
			// ctl = '13 -5 3';
			ctl = glm::vec3 (13.0f, -5.0f, 3.0f);
		}
		// float m = 1; // (the stance's share: all of it in a punch)
		m = 1.0f;
		// if(s < vr_agp_tw)
		if (s < G->vr_agp_tw)
		{
			// fist = VR_Lerp(guard, wind, VR_Smooth(s / vr_agp_tw));
			t0 = QI (qc::VR_Smooth (s / G->vr_agp_tw));
			fist = guard + ((wind - guard) * QF (t0));
			// m = k + (1 - k) * VR_Smooth(s * VR_AGP_Speed(g) / 0.06);
			t0 = QI (1.0f - k);
			t2 = s * qc::VR_AGP_Speed (g_);
			t0 = QI (QF (t0) * qc::VR_Smooth (t2 / 0.0599999987f));
			m = k + QF (t0);
			// else if(s < vr_agp_tw + vr_agp_ts)
		}
		else if (s < (G->vr_agp_tw + G->vr_agp_ts))
		{
			// float u = (s - vr_agp_tw) / vr_agp_ts;
			// (meleeunarmed: its strike to the blow and its follow-through each by its multiplier)
			u = qvr::meleetell::punchFrac ((s - G->vr_agp_tw) / G->vr_agp_ts);
			// float pe = VR_Smooth(u);
			pe = qc::VR_Smooth (u);
			// fist = VR_AGP_Bezier(wind, ctl, hit, pe);
			fist = qc::VR_AGP_Bezier (wind, ctl, hit, pe);
			// if(!g.vr_ag_act_hit && u >= 0.8)
			if ((!E (g_)->vr_ag_act_hit) && (u >= qvr::meleetell::punchBlow))
			{
				VR_AGP_PunchBlow (g_, fist, fist - wind);
			}
			// else
			// float u2 = (s - vr_agp_tw - vr_agp_ts) / vr_agp_tr;
		}
		else
		{
			// (meleeunarmed: a blow the strike's last frames stepped over -- its follow-through shorter than a frame --
			// lands now from its full reach, never lost)
			if (!E (g_)->vr_ag_act_hit)
			{
				VR_AGP_PunchBlow (g_, hit, hit - wind);
			}
			u2 = ((s - G->vr_agp_tw) - G->vr_agp_ts) / G->vr_agp_tr;
			// fist = VR_Lerp(hit, guard, VR_Smooth(u2));
			t0 = QI (qc::VR_Smooth (u2));
			fist = hit + ((guard - hit) * QF (t0));
			// m = 1 - (1 - k) * VR_Smooth((u2 - 0.6) / 0.4);
			t0 = QI (1.0f - k);
			t0 = QI (QF (t0) * qc::VR_Smooth ((u2 - 0.600000024f) / 0.400000006f));
			m = 1.0f - QF (t0);
			// k = m;
		}
		k = m;
		// if(left) { l = fist; } else { r = fist; }
		if (left != 0.0f)
		{
			l = fist;
		}
		else
		{
			r = fist;
			// VR_AM_Row(g.vr_ag_kind);
		}
	}
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// float kg = min(1, k / 0.75);
	kg = qbi::min_ (1.0f, k / 0.75f);
	// vr_agp_wr = 1;
	G->vr_agp_wr = 1.0f;
	// vr_agp_v = VR_Lerp(VR_AGP_Hang(0), VR_AM_Fit(g, r), kg) - vr_am_anchor_at;
	v4 = qc::VR_AGP_Hang (0.0f);
	v7 = qc::VR_AM_Fit (g_, r);
	G->vr_agp_v = (v4 + ((v7 - v4) * kg)) - G->vr_am_anchor_at;
	// vr_agp_flags = VR_AGP_LEFT;
	G->vr_agp_flags = qk::VR_AGP_LEFT;
	// vr_agp_wl = 1;
	G->vr_agp_wl = 1.0f;
	// vr_agp_vl = VR_Lerp(VR_AGP_Hang(1), VR_AM_Fit(g, l), kg) - vr_am_anchor_at;
	v4 = qc::VR_AGP_Hang (1.0f);
	v7 = qc::VR_AM_Fit (g_, l);
	G->vr_agp_vl = (v4 + ((v7 - v4) * kg)) - G->vr_am_anchor_at;
	// };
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
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity g) VR_AGP_RightSwings = { return !g.vr_ag_prop2 || g.vr_ag_act_hand != 1; };
	t0 = QI (QCPP_ENOT (E (g_)->vr_ag_prop2));
	if (!t0)
	{
		t1 = E (g_)->vr_ag_act_hand != 1.0f;
	}
	return QF (t0) || t1;
}

// vr_armedgrunt_pose.qc:632
float VR_AGP_SwingOneHand (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_SwingOneHand);
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	float t0;
	// return g.vr_ag_act == VR_AGP_SWING && p && p.weapon != WID_CHAINSAW &&
	t0 = (E (g_)->vr_ag_act == G->VR_ATT_DAGGER_) && p.bits ();
	if (QI (t0))
	{
		t1 = E (p)->weapon != 14.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// !g.vr_ag_prop2 && !VR_AGP_Pole(p); // (a pole weapon's thrust: both hands stay on the shaft)
		t1 = QCPP_ENOT (E (g_)->vr_ag_prop2);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_AGP_Pole (p);
	}
	return t0 && t1;
}

// vr_armedgrunt_pose.qc:646
glm::vec3 VR_AGP_PoleAim (glm::vec3 tl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_PoleAim);
	glm::vec3 d;
	// vector d = tl - VR_AGP_POLE_READY;
	d = tl - G->VR_AGP_POLE_READY_;
	// d_x = max(d_x, 8);
	d.x = qbi::max_ (d.x, 8.0f);
	// return normalize(d);
	return qbi::normalize (d);
}

// vr_armedgrunt_pose.qc:660
void VR_AGP_Melee (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Melee);
	float saw, pole, ternary_77515, rk, two, s, pts, pu, pu1, pu2, kind, tStrike, u, u1, u3, u2, span, t0;
	float dz = 0.0f; // (read by the studio's probe below when no swing set it)
	glm::vec3 ready, ternary, readyFw, ternary_77512, sawCarry, sawCarryFw, ternary_77524, ternary_77527, pos, fw, edge,
	    pfw, pback, pout, tl, w, wfw, c, e, efw, cfw, from, v3, v9, v13, v15, v18;
	// float saw = p.weapon == WID_CHAINSAW;
	saw = E (p)->weapon == 14.0f;
	// float pole = !saw && VR_AGP_Pole(p);
	pole = !saw && qc::VR_AGP_Pole (p);
	// g.vr_ag_readyw = VR_AGP_Ease(g.vr_ag_readyw, 0.7, 3);
	g_.set (&qfields::vr_ag_readyw, qc::VR_AGP_Ease (E (g_)->vr_ag_readyw, 0.699999988f, 3.0f));
	// vector ready = saw ? VR_AGP_SAW_READY : VR_AGP_READY;
	if (saw != 0.0f)
	{
		ternary = G->VR_AGP_SAW_READY_;
	}
	else
	{
		ternary = G->VR_AGP_READY_;
	}
	ready = ternary;
	// vector readyFw = normalize(saw ? VR_AGP_SAW_FW : VR_AGP_READY_FW);
	if (saw != 0.0f)
	{
		ternary_77512 = G->VR_AGP_SAW_FW_;
	}
	else
	{
		ternary_77512 = G->VR_AGP_READY_FW_;
	}
	readyFw = qbi::normalize (ternary_77512);
	// g.vr_agp_rdy = VR_AGP_Ease(g.vr_agp_rdy, g.enemy ? 1 : 0, 2.5);
	if (E (g_)->enemy)
	{
		ternary_77515 = 1.0f;
	}
	else
	{
		ternary_77515 = 0.0f;
	}
	F (OFS_RETURN) = qc::VR_AGP_Ease (E (g_)->vr_agp_rdy, ternary_77515, 2.5f);
	g_.set (&qfields::vr_agp_rdy, F (OFS_RETURN));
	// float rk = VR_Smooth(g.vr_agp_rdy);
	rk = qc::VR_Smooth (E (g_)->vr_agp_rdy);
	// float two = VR_AGP_TwoHanded(p);
	two = qc::VR_AGP_TwoHanded (p);
	// if(saw)
	if (saw != 0.0f)
	{
		// VR_AGP_SawHold(g, 0);
		qc::VR_AGP_SawHold (g_, 0.0f);
		// vector sawCarry = vr_agp_sawat;
		sawCarry = G->vr_agp_sawat;
		// vector sawCarryFw = vr_agp_sawfw;
		sawCarryFw = G->vr_agp_sawfw;
		// VR_AGP_SawHold(g, 1);
		qc::VR_AGP_SawHold (g_, 1.0f);
		// ready = VR_Lerp(sawCarry, vr_agp_sawat, rk);
		ready = sawCarry + ((G->vr_agp_sawat - sawCarry) * rk);
		// readyFw = VR_AGP_Nlerp(sawCarryFw, vr_agp_sawfw, rk);
		readyFw = qc::VR_AGP_Nlerp (sawCarryFw, G->vr_agp_sawfw, rk);
		// else if(pole)
	}
	else if (pole != 0.0f)
	{
		// VR_AGP_Body(g);
		qc::VR_AGP_Body (g_);
		// ready = VR_Lerp(VR_AGP_PORT, VR_AGP_POLE_READY, rk);
		ready = glm::vec3 (9.0f, -5.0f, 3.0f) + (glm::vec3 (-6.0f, 0.0f, 2.0f) * rk);
		// readyFw = VR_AGP_Nlerp(normalize(VR_AGP_PORT_FW), VR_AGP_PoleAim(VR_AGP_TargetLocal(g)), rk);
		QSETV (OFS_RETURN, qbi::normalize (G->VR_AGP_PORT_FW_));
		v3 = QV (OFS_RETURN);
		QSETV (OFS_RETURN, qc::VR_AGP_PoleAim (qc::VR_AGP_TargetLocal (game::self (), g_)));
		readyFw = qc::VR_AGP_Nlerp (v3, QV (OFS_RETURN), rk);
		// else
		// ready = VR_Lerp(two ? VR_AGP_PORT : VR_AGP_CARRY_R, ready, rk);
	}
	else
	{
		qvr::meleetell::guard (VR_AGP_TellClass (g_), ready, readyFw); // (meleetell: its class's natural guard)
		if (two != 0.0f)
		{
			ternary_77524 = G->VR_AGP_PORT_;
		}
		else
		{
			ternary_77524 = G->VR_AGP_CARRY_R_;
		}
		ready = ternary_77524 + ((ready - ternary_77524) * rk);
		// readyFw = VR_AGP_Nlerp(normalize(two ? VR_AGP_PORT_FW : VR_AGP_CARRY_R_FW), readyFw, rk);
		if (two != 0.0f)
		{
			ternary_77527 = G->VR_AGP_PORT_FW_;
		}
		else
		{
			ternary_77527 = G->VR_AGP_CARRY_R_FW_;
		}
		readyFw = qc::VR_AGP_Nlerp (qbi::normalize (ternary_77527), readyFw, rk);
		// vector pos = ready;
	}
	pos = ready;
	// vector fw = readyFw;
	fw = readyFw;
	// vector edge = '1 0 0';
	edge = glm::vec3 (1.0f, 0.0f, 0.0f);
	// float s = time - g.vr_ag_act_at;
	s = G->time - E (g_)->vr_ag_act_at;
	// if(pole && g.vr_ag_act == VR_AGP_SWING && VR_AGP_RightSwings(g))
	t0 = pole != 0.0f;
	if (QI (t0))
	{
		t0 = E (g_)->vr_ag_act == G->VR_ATT_DAGGER_;
	}
	t0 = pole && t0;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AGP_RightSwings (g_);
	}
	if (t0 && F (OFS_RETURN))
	{
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (g_);
		// VR_AGP_Body(g);
		qc::VR_AGP_Body (g_);
		// vector pfw = VR_AGP_PoleAim(VR_AGP_TargetLocal(g));
		pfw = qc::VR_AGP_PoleAim (qc::VR_AGP_TargetLocal (game::self (), g_));
		// vector pback = VR_AGP_POLE_READY - pfw * VR_AGP_POLE_DRAW;
		pback = G->VR_AGP_POLE_READY_ - (pfw * G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// vector pout = VR_AGP_POLE_READY + pfw * VR_AGP_POLE_REACH;
		pout = G->VR_AGP_POLE_READY_ + (pfw * G->FL_CLIENT_);
		// float pts = vr_agp_tw + vr_agp_ts;
		pts = G->vr_agp_tw + G->vr_agp_ts;
		// if(s < vr_agp_tw)
		if (s < G->vr_agp_tw)
		{
			// float pu = VR_Smooth(s / vr_agp_tw);
			pu = qc::VR_Smooth (s / G->vr_agp_tw);
			// pos = VR_Lerp(ready, pback, pu);
			pos = ready + ((pback - ready) * pu);
			// fw = VR_AGP_Nlerp(readyFw, pfw, pu);
			fw = qc::VR_AGP_Nlerp (readyFw, pfw, pu);
			// else if(s < pts)
		}
		else if (s < pts)
		{
			// float pu1 = VR_Smooth((s - vr_agp_tw) / vr_agp_ts);
			pu1 = qc::VR_Smooth (qvr::meleetell::strikeFrac ((s - G->vr_agp_tw) / G->vr_agp_ts));
			// pos = VR_Lerp(pback, pout, pu1);
			pos = pback + ((pout - pback) * pu1);
			// fw = pfw;
			fw = pfw;
			// if(!g.vr_ag_act_hit && pu1 >= 0.55)
			if ((!E (g_)->vr_ag_act_hit) && (pu1 >= qvr::meleetell::blowEased))
			{
				// g.vr_ag_act_hit = 1;
				g_.set (&qfields::vr_ag_act_hit, 1.0f);
				// VR_AGP_Body(g);
				qc::VR_AGP_Body (g_);
				// VR_AGP_Strike(g, p, g.origin + VR_AGP_ToWorld(pos), normalize(VR_AGP_ToWorld(pfw)));
				v9 = E (g_)->origin;
				v9 = v9 + qc::VR_AGP_ToWorld (pos);
				QSETV (OFS_RETURN, qbi::normalize (qc::VR_AGP_ToWorld (pfw)));
				qc::VR_AGP_Strike (g_, p, v9, QV (OFS_RETURN));
				// VR_AGP_Body(g);
				qc::VR_AGP_Body (g_);
			}
			// else
			// float pu2 = VR_Smooth(min(1, (s - pts) / max(vr_agp_tr, 0.01)));
		}
		else
		{
			t0 = s - pts;
			t0 = t0 / qbi::max_ (G->vr_agp_tr, 0.00999999978f);
			pu2 = qc::VR_Smooth (qbi::min_ (1.0f, t0));
			// pos = VR_Lerp(pout, ready, pu2);
			pos = pout + ((ready - pout) * pu2);
			// fw = VR_AGP_Nlerp(pfw, readyFw, pu2);
			fw = qc::VR_AGP_Nlerp (pfw, readyFw, pu2);
			// edge = '0 0 1';
		}
		edge = glm::vec3 (0.0f, 0.0f, 1.0f);
		// else if((g.vr_ag_act == VR_AGP_SWING || g.vr_ag_act == VR_AGP_SAW) && VR_AGP_RightSwings(g))
	}
	else
	{
		t0 = E (g_)->vr_ag_act == G->VR_ATT_DAGGER_ || E (g_)->vr_ag_act == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGP_RightSwings (g_);
		}
		if (t0 && F (OFS_RETURN))
		{
			// VR_AGP_Times(g);
			qc::VR_AGP_Times (g_);
			// vector tl = VR_AGP_TargetLocal(g);
			tl = qc::VR_AGP_TargetLocal (game::self (), g_);
			// float dz = min(12, max(-12, tl_z - 8));
			dz = qbi::min_ (12.0f, qbi::max_ (-12.0f, tl.z - 8.0f));
			// float kind = g.vr_ag_act_kind;
			kind = E (g_)->vr_ag_act_kind;
			// if(saw)
			if (saw != 0.0f)
			{
				// w = '5 -8 4'; wfw = '0.95 0 0.3';
				w = glm::vec3 (5.0f, -8.0f, 4.0f);
				wfw = glm::vec3 (0.949999988f, 0.0f, 0.300000012f);
				// e = '14 -2 0'; e_z = e_z + dz; // (its front handle kept in reach)
				e = glm::vec3 (14.0f, -2.0f, 0.0f);
				e.z = e.z + dz;
				// efw = normalize(tl - e);
				efw = qbi::normalize (tl - e);
				// c = (w + e) * 0.5;
				c = (w + e) * 0.5f;
				// else
				// VR_AGP_SwingKeys(kind);
			}
			else
			{
				VR_AGP_SwingKeysOf (g_, kind);
				// w = vr_agp_kw; wfw = vr_agp_kwfw; c = vr_agp_kc; e = vr_agp_ke; efw = vr_agp_kefw;
				w = G->vr_agp_kw;
				wfw = G->vr_agp_kwfw;
				c = G->vr_agp_kc;
				e = G->vr_agp_ke;
				efw = G->vr_agp_kefw;
				// if(!saw)
			}
			const int tellCls = VR_AGP_TellClass (g_);
			const bool tell = E (g_)->vr_ag_act == qk::VR_AGP_SWING && !QI (saw);
			if (tell)
			{
				w = qvr::meleetell::chamberOf (tellCls, w, c); // (meleetell: drawn further back)
			}
			if (!QI (saw))
			{
				// c_z = c_z + dz * 0.5;
				c.z = c.z + (dz * 0.5f);
				// e_z = e_z + dz;
				e.z = e.z + dz;
			}
			// wfw = normalize(wfw);
			wfw = qbi::normalize (wfw);
			// efw = normalize(efw);
			efw = qbi::normalize (efw);
			// vector cfw = normalize(c - VR_AGP_SHOULDER_R) * 2;
			cfw = qbi::normalize (c - G->VR_AGP_SHOULDER_R_) * 2.0f;
			// edge = normalize(efw - wfw);
			edge = qbi::normalize (efw - wfw);
			// float tStrike = vr_agp_tw + vr_agp_ts;
			tStrike = G->vr_agp_tw + G->vr_agp_ts;
			// if(s < vr_agp_tw)
			if (s < G->vr_agp_tw)
			{
				// float u = VR_Smooth(s / vr_agp_tw);
				u = qc::VR_Smooth (tell ? qvr::meleetell::windFrac (s, G->vr_agp_tw, tellCls) : s / G->vr_agp_tw);
				// pos = VR_Lerp(ready, w, u);
				pos = ready + ((w - ready) * u);
				// fw = VR_AGP_Nlerp(readyFw, wfw, u);
				fw = qc::VR_AGP_Nlerp (readyFw, wfw, u);
				// else if(s < tStrike)
			}
			else if (s < tStrike)
			{
				// float u1 = VR_Smooth((s - vr_agp_tw) / vr_agp_ts);
				// (meleetell: a swing's strike and follow-through each by its multiplier; the blow at the strike's end)
				u1 = (s - G->vr_agp_tw) / G->vr_agp_ts;
				u1 = qc::VR_Smooth (tell ? qvr::meleetell::strikeFrac (u1) : u1);
				// pos = VR_AGP_Bezier(w, c, e, u1);
				pos = qc::VR_AGP_Bezier (w, c, e, u1);
				// fw = normalize(VR_AGP_Bezier(wfw, cfw, efw, u1));
				fw = qbi::normalize (qc::VR_AGP_Bezier (wfw, cfw, efw, u1));
				// if(!g.vr_ag_act_hit && u1 >= 0.55 && !saw)
				t0 = (!E (g_)->vr_ag_act_hit) && (u1 >= qvr::meleetell::blowEased);
				if (t0 && (!saw))
				{
					// g.vr_ag_act_hit = 1;
					g_.set (&qfields::vr_ag_act_hit, 1.0f);
					// VR_AGP_Body(g);
					qc::VR_AGP_Body (g_);
					// vector from = g.origin + VR_AGP_ToWorld(pos);
					v13 = E (g_)->origin;
					from = v13 + qc::VR_AGP_ToWorld (pos);
					// VR_AGP_Strike(g, p, from, normalize(VR_AGP_ToWorld(tl - pos)));
					qc::VR_AGP_Strike (g_, p, from, qbi::normalize (qc::VR_AGP_ToWorld (tl - pos)));
					// VR_AGP_Body(g);
					qc::VR_AGP_Body (g_);
				}
				// else if(s < tStrike + vr_agp_th)
			}
			else if (s < (tStrike + G->vr_agp_th))
			{
				// float u3 = (s - tStrike) / max(vr_agp_th, 0.01);
				t0 = s - tStrike;
				u3 = t0 / qbi::max_ (G->vr_agp_th, 0.00999999978f);
				// pos = e + efw * (1.5 * sin(u3 * 6.2832 * 3));
				t0 = 1.5f * qbi::sin ((u3 * 6.28319979f) * 3.0f);
				pos = e + (efw * t0);
				// fw = efw;
				fw = efw;
				// else
				// float u2 = VR_Smooth((s - tStrike - vr_agp_th) / vr_agp_tr);
			}
			else
			{
				u2 = qc::VR_Smooth (((s - tStrike) - G->vr_agp_th) / G->vr_agp_tr);
				// pos = VR_Lerp(e, ready, u2);
				pos = e + ((ready - e) * u2);
				// fw = VR_AGP_Nlerp(efw, readyFw, u2);
				fw = qc::VR_AGP_Nlerp (efw, readyFw, u2);
				// edge = normalize(edge - fw * (edge * fw));
			}
		}
	}
	edge = qbi::normalize (edge - (fw * qdot (edge, fw)));
	// if(edge == '0 0 0') { edge = '0 0 1'; }
	if (qveq (edge, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		edge = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vr_agp_wr = 1;
	G->vr_agp_wr = 1.0f;
	// vr_agp_v = VR_AM_Fit(g, pos) - vr_am_anchor_at;
	QSETV (OFS_RETURN, qc::VR_AM_Fit (g_, pos));
	G->vr_agp_v = QV (OFS_RETURN) - G->vr_am_anchor_at;
	if (saw == 0.0f) // (the Rig Studio's probe: meleetell::note)
	{
		qvr::meleetell::note (PROG_TO_EDICT (g_.ofs ()), VR_AGP_TellClass (g_), G->vr_am_fit_scale, G->vr_am_fit_shift, dz, pos);
	}
	// if(saw)
	if (saw != 0.0f)
	{
		// vr_agp_v = VR_AGP_SawReach(p, vr_agp_v + vr_am_anchor_at, fw) - vr_am_anchor_at;
		QSETV (OFS_RETURN, qc::VR_AGP_SawReach (p, G->vr_agp_v + G->vr_am_anchor_at, fw));
		G->vr_agp_v = QV (OFS_RETURN) - G->vr_am_anchor_at;
	}
	// vr_agp_fw = VR_AGP_ToWorld(fw);
	G->vr_agp_fw = qc::VR_AGP_ToWorld (fw);
	// vr_agp_up = VR_AGP_ToWorld(edge);
	G->vr_agp_up = qc::VR_AGP_ToWorld (edge);
	// vr_agp_wo = 0;
	G->vr_agp_wo = 0.0f;
	// if(pole && two)
	if (pole && two)
	{
		// float span = VR_AGP_POLE_SPAN;
		span = qk::VR_AGP_POLE_SPAN;
		// if(g.vr_ag_act == VR_AGP_SWING)
		if (E (g_)->vr_ag_act == qk::VR_AGP_SWING)
		{
			// span = max(5, min(VR_AGP_POLE_SPAN + VR_AGP_POLE_DRAW, (VR_AGP_POLE_READY + fw * VR_AGP_POLE_SPAN - pos) * fw));
			F (OFS_RETURN) = qbi::min_ (15.0f, qdot ((G->VR_AGP_POLE_READY_ + (fw * G->IID_WETSUIT_)) - pos, fw));
			span = qbi::max_ (5.0f, F (OFS_RETURN));
		}
		// vr_agp_flags = VR_AGP_LEFT;
		G->vr_agp_flags = qk::VR_AGP_LEFT;
		// vr_agp_wl = 1;
		G->vr_agp_wl = 1.0f;
		// vr_agp_vl = VR_AM_Fit(g, pos + fw * span) - vr_am_anchor_at;
		QSETV (OFS_RETURN, qc::VR_AM_Fit (g_, pos + (fw * span)));
		G->vr_agp_vl = QV (OFS_RETURN) - G->vr_am_anchor_at;
		// vr_agp_polel = 1;
		G->vr_agp_polel = 1.0f;
		// };
		return;
	}
	// else if(!two || VR_AGP_SwingOneHand(g, p))
	t0 = !two;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AGP_SwingOneHand (g_, p);
	}
	if (t0 || F (OFS_RETURN))
	{
		// vr_agp_flags = VR_AGP_LEFT;
		G->vr_agp_flags = qk::VR_AGP_LEFT;
		// vr_agp_wl = 1;
		G->vr_agp_wl = 1.0f;
		// vr_agp_vl = VR_Lerp(VR_AGP_Hang(1), VR_AM_Fit(g, VR_AGP_FREE_L), rk) - vr_am_anchor_at;
		v15 = qc::VR_AGP_Hang (1.0f);
		v18 = qc::VR_AM_Fit (g_, G->VR_AGP_FREE_L_);
		G->vr_agp_vl = (v15 + ((v18 - v15) * rk)) - G->vr_am_anchor_at;
		// };
		return;
	}
	// else if((VR_AGH_Hands(g, p) == 2) && (vr_agh_set == 2))
	t0 = qc::VR_AGH_Hands (g_, p) == 2.0f;
	if (t0 && (G->vr_agh_set == 2.0f))
	{
		// vr_agp_flags = VR_AGP_TWO; // (the Weapon Holds' Two-Handed: a blade with no second grip held round the hand)
		G->vr_agp_flags = qk::VR_AGP_TWO;
	}
	// };
}

// vr_armedgrunt_pose.qc:848
void VR_AGP_MeleeLeft (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_MeleeLeft);
	float t4 = F (87048); // (read before written on a path: the VM's slot)
	float r, s, dz, tStrike, u, u1, u2, t3;
	glm::vec3 carry, carryFw, pos, readyFw, fw, ready, edge, tl, w, wfw, c, e, efw, cfw, v2, v4;
	// float r = VR_Smooth(g.vr_agp_rdy);
	r = qc::VR_Smooth (E (g_)->vr_agp_rdy);
	// vector carry = VR_AGP_Mirror(VR_AGP_CARRY_R);
	carry = qc::VR_AGP_Mirror (G->VR_AGP_CARRY_R_);
	// vector carryFw = VR_AGP_Mirror(VR_AGP_CARRY_R_FW);
	carryFw = qc::VR_AGP_Mirror (G->VR_AGP_CARRY_R_FW_);
	// vector pos = VR_Lerp(carry, VR_AGP_READY_L, r);
	pos = carry + ((glm::vec3 (10.0f, 7.0f, 4.0f) - carry) * r);
	// vector readyFw = VR_AGP_Nlerp(normalize(carryFw), normalize(VR_AGP_READY_L_FW), r);
	v2 = qbi::normalize (carryFw);
	readyFw = qc::VR_AGP_Nlerp (v2, qbi::normalize (G->VR_AGP_READY_L_FW_), r);
	// vector fw = readyFw;
	fw = readyFw;
	// vector ready = pos;
	ready = pos;
	// vector edge = '1 0 0';
	edge = glm::vec3 (1.0f, 0.0f, 0.0f);
	// float s = time - g.vr_ag_act_at;
	s = G->time - E (g_)->vr_ag_act_at;
	// if(g.vr_ag_act == VR_AGP_SWING && g.vr_ag_act_hand != 0)
	t3 = E (g_)->vr_ag_act == G->VR_ATT_DAGGER_;
	if (QI (t3))
	{
		t4 = E (g_)->vr_ag_act_hand != 0.0f;
	}
	if (t3 && t4)
	{
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (g_);
		// vector tl = VR_AGP_TargetLocal(g);
		tl = qc::VR_AGP_TargetLocal (game::self (), g_);
		// float dz = min(12, max(-12, tl_z - 8));
		dz = qbi::min_ (12.0f, qbi::max_ (-12.0f, tl.z - 8.0f));
		// VR_AGP_SwingKeys(g.vr_ag_act_kind);
		VR_AGP_SwingKeysOf (g_, E (g_)->vr_ag_act_kind);
		// vector w = VR_AGP_Mirror(vr_agp_kw);
		w = qc::VR_AGP_Mirror (G->vr_agp_kw);
		// vector wfw = normalize(VR_AGP_Mirror(vr_agp_kwfw));
		wfw = qbi::normalize (qc::VR_AGP_Mirror (G->vr_agp_kwfw));
		// vector c = VR_AGP_Mirror(vr_agp_kc);
		c = qc::VR_AGP_Mirror (G->vr_agp_kc);
		const int tellCls = VR_AGP_TellClass (g_);
		w = qvr::meleetell::chamberOf (tellCls, w, c); // (meleetell: drawn further back)
		// vector e = VR_AGP_Mirror(vr_agp_ke);
		e = qc::VR_AGP_Mirror (G->vr_agp_ke);
		// vector efw = normalize(VR_AGP_Mirror(vr_agp_kefw));
		efw = qbi::normalize (qc::VR_AGP_Mirror (G->vr_agp_kefw));
		// c_z = c_z + dz * 0.5;
		c.z = c.z + (dz * 0.5f);
		// e_z = e_z + dz;
		e.z = e.z + dz;
		// vector cfw = normalize(c - VR_AGP_SHOULDER_L) * 2;
		cfw = qbi::normalize (c - G->VR_AGP_SHOULDER_L_) * 2.0f;
		// edge = normalize(efw - wfw);
		edge = qbi::normalize (efw - wfw);
		// float tStrike = vr_agp_tw + vr_agp_ts;
		tStrike = G->vr_agp_tw + G->vr_agp_ts;
		// if(s < vr_agp_tw)
		if (s < G->vr_agp_tw)
		{
			// float u = VR_Smooth(s / vr_agp_tw);
			u = qc::VR_Smooth (qvr::meleetell::windFrac (s, G->vr_agp_tw, tellCls)); // (then its hold)
			// pos = VR_Lerp(ready, w, u);
			pos = ready + ((w - ready) * u);
			// fw = VR_AGP_Nlerp(readyFw, wfw, u);
			fw = qc::VR_AGP_Nlerp (readyFw, wfw, u);
			// else if(s < tStrike)
		}
		else if (s < tStrike)
		{
			// float u1 = VR_Smooth((s - vr_agp_tw) / vr_agp_ts);
			u1 = qc::VR_Smooth (qvr::meleetell::strikeFrac ((s - G->vr_agp_tw) / G->vr_agp_ts));
			// pos = VR_AGP_Bezier(w, c, e, u1);
			pos = qc::VR_AGP_Bezier (w, c, e, u1);
			// fw = normalize(VR_AGP_Bezier(wfw, cfw, efw, u1));
			fw = qbi::normalize (qc::VR_AGP_Bezier (wfw, cfw, efw, u1));
			// if(!g.vr_ag_act_hitl && g.vr_ag_act_hit != 2 && u1 >= 0.55)
			t3 = !E (g_)->vr_ag_act_hitl && E (g_)->vr_ag_act_hit != 2.0f;
			if (t3 && (u1 >= qvr::meleetell::blowEased))
			{
				// g.vr_ag_act_hitl = 1;
				g_.set (&qfields::vr_ag_act_hitl, 1.0f);
				// VR_AGP_Body(g);
				qc::VR_AGP_Body (g_);
				// VR_AGP_Strike(g, p, g.origin + VR_AGP_ToWorld(pos), normalize(VR_AGP_ToWorld(tl - pos)));
				v4 = E (g_)->origin;
				v4 = v4 + qc::VR_AGP_ToWorld (pos);
				qc::VR_AGP_Strike (g_, p, v4, qbi::normalize (qc::VR_AGP_ToWorld (tl - pos)));
				// g.vr_ag_strikes_l = g.vr_ag_strikes_l + 1;
				g_.set (&qfields::vr_ag_strikes_l, E (g_)->vr_ag_strikes_l + 1.0f);
			}
			// else
			// float u2 = VR_Smooth((s - tStrike) / vr_agp_tr);
		}
		else
		{
			u2 = qc::VR_Smooth ((s - tStrike) / G->vr_agp_tr);
			// pos = VR_Lerp(e, ready, u2);
			pos = e + ((ready - e) * u2);
			// fw = VR_AGP_Nlerp(efw, readyFw, u2);
			fw = qc::VR_AGP_Nlerp (efw, readyFw, u2);
			// edge = normalize(edge - fw * (edge * fw));
		}
	}
	edge = qbi::normalize (edge - (fw * qdot (edge, fw)));
	// if(edge == '0 0 0') { edge = '0 0 1'; }
	if (qveq (edge, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		edge = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vr_agp_vl = VR_AM_Fit(g, pos);
	G->vr_agp_vl = qc::VR_AM_Fit (g_, pos);
	// vr_agp_fwl = VR_AGP_ToWorld(fw);
	G->vr_agp_fwl = qc::VR_AGP_ToWorld (fw);
	// vr_agp_upl = VR_AGP_ToWorld(edge);
	G->vr_agp_upl = qc::VR_AGP_ToWorld (edge);
	// };
}

// vr_armedgrunt_pose.qc:912
void VR_AGP_Saw (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Saw);
	float t2 = F (87048); // (read before written on a path: the VM's slot)
	float act, s, revving, cutting, ternary, want, ternary_77508, ternary_77509, ternary_77511, ternary_77514, t0, t1;
	int inst;
	glm::vec3 at;
	// entity inst = p.weaponinst;
	inst = E (p)->weaponinst.ofs ();
	// float act = g.vr_ag_act == VR_AGP_SAW;
	act = E (g_)->vr_ag_act == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// VR_AGP_Times(g);
	qc::VR_AGP_Times (g_);
	// float s = time - g.vr_ag_act_at;
	s = G->time - E (g_)->vr_ag_act_at;
	// float revving = act && s >= vr_agp_tw * 0.5 && s < vr_agp_tw + vr_agp_ts + vr_agp_th;
	t0 = act != 0.0f;
	if (QI (t0))
	{
		t0 = s >= (G->vr_agp_tw * 0.5f);
	}
	revving = (act && t0) && s < ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th);
	// float cutting = act && s >= vr_agp_tw + vr_agp_ts * 0.6 && s < vr_agp_tw + vr_agp_ts + vr_agp_th;
	t0 = act != 0.0f;
	if (QI (t0))
	{
		t0 = s >= (G->vr_agp_tw + (G->vr_agp_ts * 0.600000024f));
	}
	cutting = (act && t0) && s < ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th);
	const bool one = qc::VR_AM_OneSaw (E (g_)->vr_ag_kind);
	if (one && act != 0.0f)
	{
		cutting = s >= qvr::onesaw::cutsFrom (static_cast<int> (E (g_)->vr_ag_act_kind),
		                                      {G->vr_agp_tw, G->vr_agp_ts, G->vr_agp_th, G->vr_agp_tr}) &&
		          s < ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th);
	}
	const float kept = one && E (g_)->health > 0.0f ? 10.0f : 0.0f; // (an ogre always has fuel left for its saw)
	// if(g.health > 0 && g.enemy && (g.enemy.flags & FL_CLIENT))
	t2 = E (g_)->enemy.bits ();
	t0 = (E (g_)->health > 0.0f) && t2;
	if (QI (t0))
	{
		t2 = (float)((int)E (E (g_)->enemy)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t2)
	{
		// g.vr_ag_saw_fought = 1; // (alerted to you, its engine running: dropped later, running: VR_AG_DropHeld)
		g_.set (&qfields::vr_ag_saw_fought, 1.0f);
	}
	// if(inst.wi_clip > 0)
	if (E (inst)->wi_clip > 0.0f || kept > 0.0f)
	{
		// inst.wi_clip = max(0, inst.wi_clip - frametime * (cvar_hget(cvarh_vr_chainsaw_idle_fuel_use) +
		t0 = E (inst)->wi_clip;
		// (revving ? cvar_hget(cvarh_vr_chainsaw_fuel_use) : 0)));
		t1 = qbi::cvar_hget (G->cvarh_vr_chainsaw_idle_fuel_use);
		if (revving != 0.0f)
		{
			t2 = qbi::cvar_hget (G->cvarh_vr_chainsaw_fuel_use);
			ternary = t2;
		}
		else
		{
			ternary = 0.0f;
		}
		t2 = G->frametime * (t1 + ternary);
		Ent (inst).set (&qfields::wi_clip, qbi::max_ (kept, t0 - t2));
	}
	// float want = inst.wi_clip <= 0 ? VR_SAW_LOOP_NONE : revving ? VR_SAW_LOOP_RUN : VR_SAW_LOOP_IDLE;
	if (E (inst)->wi_clip <= 0.0f)
	{
		ternary_77508 = G->cVR_OffHand;
	}
	else
	{
		if (revving != 0.0f)
		{
			ternary_77509 = G->VR_ATT_DAGGER_;
		}
		else
		{
			ternary_77509 = G->TRUE_;
		}
		ternary_77508 = ternary_77509;
	}
	want = ternary_77508;
	// if(cutting && inst.wi_clip > 0 && time >= g.vr_ag_saw_next && g.vr_ag_act_hit != 2) // (2: a test holding the pose)
	t0 = cutting != 0.0f;
	if (QI (t0))
	{
		t0 = E (inst)->wi_clip > 0.0f;
	}
	t0 = cutting && t0;
	if (QI (t0))
	{
		t2 = G->time >= E (g_)->vr_ag_saw_next;
	}
	t0 = t0 && t2;
	if (QI (t0))
	{
		t2 = E (g_)->vr_ag_act_hit != 2.0f;
	}
	if (t0 && t2)
	{
		// g.vr_ag_saw_next = time + VR_SAW_TICK;
		g_.set (&qfields::vr_ag_saw_next, G->time + qk::VR_SAW_TICK);
		// entity oldself = self;
		// self = g;
		const SelfScope selfScope (g_);
		// self.handpos = p.origin;
		game::self ().set (&qfields::handpos, E (p)->origin);
		// self.muzzlepos = weaponmuzzle(p);
		QSETV (OFS_RETURN, qc::weaponmuzzle (p));
		QSETV3 (G->self, fld::muzzlepos, 659573, QV (OFS_RETURN));
		// self.weapon = WID_CHAINSAW;
		game::self ().set (&qfields::weapon, 14.0f);
		// self.weaponflags = p.weaponflags | QVR_WPNFLAG_SAW_RUNNING;
		t2 = QF (QCPP_ADDRESS (G->self, fld::weaponflags, 659579));
		QCPP_STOREP (QI (t2), QI ((float)((int)E (p)->weaponflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)));
		// self.weaponinst = inst;
		game::self ().set (&qfields::weaponinst, Ent (inst));
		// makevectors(p.v_angle);
		bi::makevectors (E (p)->v_angle);
		// if(VR_Chainsaw_Cut(cVR_MainHand))
		t0 = qc::VR_Chainsaw_Cut (G->TRUE_) != 0.0f;
		if (QI (t0))
		{
			// want = VR_SAW_LOOP_CUT;
			want = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			// g.vr_ag_saw_snd = g.vr_ag_saw_snd == VR_SAW_LOOP_CUT ? VR_SAW_LOOP_CUT : -1; // (the cut's loop, at once)
			if (E (g_)->vr_ag_saw_snd == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				ternary_77511 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			else
			{
				ternary_77511 = -1.0f;
			}
			g_.set (&qfields::vr_ag_saw_snd, ternary_77511);
			// vr_agp_events = vr_agp_events + 1;
			G->vr_agp_events = G->vr_agp_events + 1.0f;
			// self.vr_ag_strikes = self.vr_ag_strikes + 1;
			t2 = QF (QCPP_ADDRESS (G->self, fld::vr_ag_strikes, 659601));
			QCPP_STOREP (QI (t2), QI (E (G->self)->vr_ag_strikes + 1.0f));
		}
		// self.weaponinst = world;
		game::self ().set (&qfields::weaponinst, G->world);
		// self = oldself;
		// else if(g.vr_ag_saw_snd == VR_SAW_LOOP_CUT && cutting)
	}
	else if ((E (g_)->vr_ag_saw_snd == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && cutting)
	{
		// want = VR_SAW_LOOP_CUT; // (between ticks)
		want = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(want != g.vr_ag_saw_snd)
	if (want != E (g_)->vr_ag_saw_snd)
	{
		// if(want == VR_SAW_LOOP_NONE && g.vr_ag_saw_snd > 0)
		if (want == G->cVR_OffHand && E (g_)->vr_ag_saw_snd > 0.0f)
		{
			// sound(p, CHAN_WEAPON, "vr/saw_stall.wav", 1, ATTN_NORM);
			qc::sound (p, G->TRUE_, qc::VR_Saw_MonsterSound (E (p)->weaponflags, 0.0f), 1.0f, G->TRUE_);
			// else if(want != VR_SAW_LOOP_NONE)
		}
		else if (want != G->cVR_OffHand)
		{
			// sound(p, CHAN_WEAPON, want == VR_SAW_LOOP_CUT ? "vr/saw_cut.wav" : want == VR_SAW_LOOP_RUN ? "vr/saw_run.wav" :
			qc::sound (p, G->TRUE_, qc::VR_Saw_MonsterSound (E (p)->weaponflags, want), 1.0f, G->TRUE_);
		}
		// g.vr_ag_saw_snd = want;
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

	// if(want != VR_SAW_LOOP_NONE && time >= g.vr_ag_saw_puff)
	if (want != G->cVR_OffHand && G->time >= E (g_)->vr_ag_saw_puff)
	{
		// g.vr_ag_saw_puff = time + (revving ? 0.12 : 0.35);
		if (revving != 0.0f)
		{
			ternary_77514 = 0.119999997f;
		}
		else
		{
			ternary_77514 = 0.349999994f;
		}
		g_.set (&qfields::vr_ag_saw_puff, G->time + ternary_77514);
		// vector at = modelpoint(p, p.angles, VR_SAW_EXHAUST);
		at = bi::modelpoint (p, E (p)->angles, drill ? glm::vec3 (8.3f, -2.6f, 14.2f) : G->VR_SAW_EXHAUST_); // (vr_chainsaw.cpp drillExhaustPoint)
		// particle2(p.origin + at, '0 0 20', QVR_PARTICLE_PRESET_SAWSMOKE, 1);
		bi::particle2 (E (p)->origin + at, glm::vec3 (0.0f, 0.0f, 20.0f), G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 1.0f);
	}
	// };
}

// vr_armedgrunt_pose.qc:983
void VR_AGP_Geo (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Geo);
	// if(p.vr_agp_geo)
	if (E (p)->vr_agp_geo != 0.0f)
	{
		// return;
		return;
	}
	// p.vr_agp_geo = 1;
	p.set (&qfields::vr_agp_geo, 1.0f);
	// p.vr_agp_muz = weapondrawnpose(p, 0, 8);
	p.set (&qfields::vr_agp_muz, bi::weapondrawnpose (p, 0.0f, 8.0f));
	// p.vr_agp_butt = weapondrawnpose(p, 0, 9);
	p.set (&qfields::vr_agp_butt, bi::weapondrawnpose (p, 0.0f, 9.0f));
	// p.vr_agp_sec = weapondrawnpose(p, 0, 10);
	p.set (&qfields::vr_agp_sec, bi::weapondrawnpose (p, 0.0f, 10.0f));
	// VR_AG_Log(sprintf("agarms: %s muzzle %v butt %v second %v", p.netname, p.vr_agp_muz, p.vr_agp_butt, p.vr_agp_sec));
	qc::VR_AG_Log (game::Str (
	    QI (bi::sprintf (qstr::agarms_s_muzzle_v_butt_v,
	                     E (p)->netname.bits (),
	                     E (p)->vr_agp_muz,
	                     E (p)->vr_agp_butt,
	                     E (p)->vr_agp_sec)
	            .bits ())));
	// };
}

// vr_armedgrunt_pose.qc:997
float VR_AGP_Long (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Long);
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	float t0;
	// VR_AGP_Geo(p);
	qc::VR_AGP_Geo (p);
	// return (p.vr_agp_sec != '0 0 0' && p.vr_agp_sec_z < 999) || p.vr_agp_butt_x < -7;
	t0 = qvne (E (p)->vr_agp_sec, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (QI (t0))
	{
		t1 = E (p)->vr_agp_sec.z < 999.0f;
	}
	t0 = t0 && t1;
	if (!QI (t0))
	{
		t1 = E (p)->vr_agp_butt.x < -7.0f;
	}
	return t0 || t1;
}

// vr_armedgrunt_pose.qc:1003
glm::vec3 VR_AM_Anchor (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Anchor);
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// return modelvertex(g, vr_am_anchor);
	return qc::modelvertex (g_, G->vr_am_anchor);
}

// vr_armedgrunt_pose.qc:1010
glm::vec3 VR_AGP_Arc (glm::vec3 v, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Arc);
	float s, c, t0;
	glm::vec3 k, ternary, v0;
	// vector k = VR_Cross(a, b);
	k = qc::VR_Cross (a, b);
	// float s = vlen(k);
	s = qbi::vlen (k);
	// float c = a * b;
	c = qdot (a, b);
	// if(s < 0.00001)
	if (s < 9.99999975e-06f)
	{
		// if(c > 0)
		if (c > 0.0f)
		{
			// return v;
			return v;
		}
		// k = VR_Cross(a, fabs(a_z) < 0.9 ? '0 0 1' : '1 0 0');
		t0 = qbi::fabs (a.z) < 0.899999976f;
		if (QI (t0))
		{
			ternary = glm::vec3 (0.0f, 0.0f, 1.0f);
		}
		else
		{
			ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
		}
		k = qc::VR_Cross (a, ternary);
		// return VR_AG_Rotate(v, normalize(k), 180);
		return qc::VR_AG_Rotate (v, qbi::normalize (k), 180.0f);
	}
	// return VR_AG_Rotate(v, k * (1 / s), atan2(s, c) * (180 / 3.14159265));
	v0 = k * (1.0f / s);
	t0 = bi::atan2 (s, c) * 57.2957764f;
	return qc::VR_AG_Rotate (v, v0, t0);
}

// vr_armedgrunt_pose.qc:1032
void VR_AGP_TurnFrame (glm::vec3 fw0, glm::vec3 up0, glm::vec3 fw1, glm::vec3 up1, float u)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TurnFrame);
	float s, th, r, t0;
	glm::vec3 k, ternary, upArc, u1, up;
	// fw0 = normalize(fw0);
	fw0 = qbi::normalize (fw0);
	// fw1 = normalize(fw1);
	fw1 = qbi::normalize (fw1);
	// vector k = VR_Cross(fw0, fw1);
	k = qc::VR_Cross (fw0, fw1);
	// float s = vlen(k);
	s = qbi::vlen (k);
	// float th = atan2(s, fw0 * fw1) * (180 / 3.14159265);
	th = bi::atan2 (s, qdot (fw0, fw1)) * 57.2957764f;
	// if(s < 0.00001)
	if (s < 9.99999975e-06f)
	{
		// k = VR_Cross(fw0, fabs(fw0_z) < 0.9 ? '0 0 1' : '1 0 0');
		t0 = qbi::fabs (fw0.z) < 0.899999976f;
		if (QI (t0))
		{
			ternary = glm::vec3 (0.0f, 0.0f, 1.0f);
		}
		else
		{
			ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
		}
		k = qc::VR_Cross (fw0, ternary);
		// s = vlen(k);
		s = qbi::vlen (k);
	}
	// k = k * (1 / s);
	k = k * (1.0f / s);
	// vector upArc = VR_AG_Rotate(up0, k, th);
	upArc = qc::VR_AG_Rotate (up0, k, th);
	// upArc = normalize(upArc - fw1 * (upArc * fw1));
	upArc = qbi::normalize (upArc - (fw1 * qdot (upArc, fw1)));
	// vector u1 = normalize(up1 - fw1 * (up1 * fw1));
	u1 = qbi::normalize (up1 - (fw1 * qdot (up1, fw1)));
	// float r = atan2(VR_Cross(upArc, u1) * fw1, upArc * u1) * (180 / 3.14159265);
	t0 = qdot (qc::VR_Cross (upArc, u1), fw1);
	r = bi::atan2 (t0, qdot (upArc, u1)) * 57.2957764f;
	// vr_agp_sfw = normalize(VR_AG_Rotate(fw0, k, th * u));
	G->vr_agp_sfw = qbi::normalize (qc::VR_AG_Rotate (fw0, k, th * u));
	// vector up = VR_AG_Rotate(VR_AG_Rotate(up0, k, th * u), vr_agp_sfw, r * u);
	QSETV (OFS_RETURN, qc::VR_AG_Rotate (up0, k, th * u));
	up = qc::VR_AG_Rotate (QV (OFS_RETURN), G->vr_agp_sfw, r * u);
	// vr_agp_sup = normalize(up - vr_agp_sfw * (up * vr_agp_sfw));
	G->vr_agp_sup = qbi::normalize (up - (G->vr_agp_sfw * qdot (up, G->vr_agp_sfw)));
	// };
}

// vr_armedgrunt_pose.qc:1058
void VR_AGP_SawHold (Ent g_, float rdy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_SawHold);
	glm::vec3 g0, d, ternary, at, v0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vector g0 = normalize(vr_am_gun_fw);
	g0 = qbi::normalize (G->vr_am_gun_fw);
	// vector d = rdy ? normalize(VR_AGP_SAW_RDY_FW) : normalize(g0 + '0.5 0 -0.25');
	if (rdy != 0.0f)
	{
		v0 = qbi::normalize (G->VR_AGP_SAW_RDY_FW_);
		ternary = v0;
	}
	else
	{
		ternary = qbi::normalize (g0 + glm::vec3 (0.5f, 0.0f, -0.25f));
	}
	d = ternary;
	// vector at = vr_am_sh_r + VR_AGP_Arc(vr_am_grip_r - vr_am_sh_r, g0, d);
	QSETV (OFS_RETURN, qc::VR_AGP_Arc (G->vr_am_grip_r - G->vr_am_sh_r, g0, d));
	at = G->vr_am_sh_r + QV (OFS_RETURN);
	// vr_agp_sawat_x = (at_x - vr_am_fit_shift_x) / vr_am_fit_scale_x;
	G->vr_agp_sawat.x = (at.x - G->vr_am_fit_shift.x) / G->vr_am_fit_scale.x;
	// vr_agp_sawat_y = (at_y - vr_am_fit_shift_y) / vr_am_fit_scale_y;
	G->vr_agp_sawat.y = (at.y - G->vr_am_fit_shift.y) / G->vr_am_fit_scale.y;
	// vr_agp_sawat_z = (at_z - vr_am_fit_shift_z) / vr_am_fit_scale_z;
	G->vr_agp_sawat.z = (at.z - G->vr_am_fit_shift.z) / G->vr_am_fit_scale.z;
	// vr_agp_sawfw = d;
	G->vr_agp_sawfw = d;
	// };
}

// vr_armedgrunt_pose.qc:1076
glm::vec3 VR_AGP_SawReach (Ent p, glm::vec3 at, glm::vec3 fw)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_SawReach);
	float most, i, d, mr, dr;
	glm::vec3 sec, up, side, off, h, v0;
	// VR_AGP_Geo(p);
	qc::VR_AGP_Geo (p);
	// vector sec = p.vr_agp_sec;
	sec = E (p)->vr_agp_sec;
	// if(sec == '0 0 0' || sec_z >= 999)
	if (qveq (sec, glm::vec3 (0.0f, 0.0f, 0.0f)) || (sec.z >= 999.0f))
	{
		// return at;
		return at;
	}
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// vector up = normalize('0 0 1' - fw * fw_z);
	up = qbi::normalize (glm::vec3 (0.0f, 0.0f, 1.0f) - (fw * fw.z));
	// vector side = VR_Cross(up, fw);
	side = qc::VR_Cross (up, fw);
	// vector off = fw * sec_x + side * sec_y + up * sec_z;
	v0 = (fw * sec.x) + (side * sec.y);
	off = v0 + (up * sec.z);
	// float most = VR_AGP_SAW_REACH * vr_am_arm;
	most = qk::VR_AGP_SAW_REACH * G->vr_am_arm;
	// for(float i = 0; i < 3; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// vector h = at + off;
		h = at + off;
		// float d = vlen(h - vr_am_sh_l);
		d = qbi::vlen (h - G->vr_am_sh_l);
		// if(d > most)
		if (d > most)
		{
			// at = at - normalize(h - vr_am_sh_l) * (d - most);
			at = at - (qbi::normalize (h - G->vr_am_sh_l) * (d - most));
		}
		// float mr = VR_AGP_SAW_REACH_R * vr_am_arm;
		mr = qk::VR_AGP_SAW_REACH_R * G->vr_am_arm;
		// float dr = vlen(at - vr_am_sh_r);
		dr = qbi::vlen (at - G->vr_am_sh_r);
		// if(dr > mr)
		if (dr > mr)
		{
			// at = vr_am_sh_r + (at - vr_am_sh_r) * (mr / dr);
			at = G->vr_am_sh_r + ((at - G->vr_am_sh_r) * (mr / dr));
		}
		// }
		i = i + 1.0f;
	}
	// return at;
	return at;
}

// vr_armedgrunt_pose.qc:1112
void VR_AGP_Orient (glm::vec3 t, glm::vec3 b, glm::vec3 r, glm::vec3 hint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Orient);
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	float ang, t0;
	glm::vec3 x0, z0, r0, rp, hp;
	// b = normalize(b);
	b = qbi::normalize (b);
	// vector x0 = VR_AGP_Arc('1 0 0', t, b);
	x0 = qc::VR_AGP_Arc (glm::vec3 (1.0f, 0.0f, 0.0f), t, b);
	// vector z0 = VR_AGP_Arc('0 0 1', t, b);
	z0 = qc::VR_AGP_Arc (glm::vec3 (0.0f, 0.0f, 1.0f), t, b);
	// vector r0 = VR_AGP_Arc(r, t, b);
	r0 = qc::VR_AGP_Arc (r, t, b);
	// vector rp = r0 - b * (r0 * b);
	rp = r0 - (b * qdot (r0, b));
	// vector hp = hint - b * (hint * b);
	hp = hint - (b * qdot (hint, b));
	// if(vlen(rp) > 0.001 && vlen(hp) > 0.001)
	t0 = qbi::vlen (rp) > 0.00100000005f;
	if (QI (t0))
	{
		t1 = qbi::vlen (hp) > 0.00100000005f;
	}
	if (t0 && t1)
	{
		// rp = normalize(rp);
		rp = qbi::normalize (rp);
		// hp = normalize(hp);
		hp = qbi::normalize (hp);
		// float ang = atan2(VR_Cross(rp, hp) * b, rp * hp) * (180 / 3.14159265);
		t0 = qdot (qc::VR_Cross (rp, hp), b);
		ang = bi::atan2 (t0, qdot (rp, hp)) * 57.2957764f;
		// x0 = VR_AG_Rotate(x0, b, ang);
		x0 = qc::VR_AG_Rotate (x0, b, ang);
		// z0 = VR_AG_Rotate(z0, b, ang);
		z0 = qc::VR_AG_Rotate (z0, b, ang);
	}
	// vr_agp_fw = normalize(x0);
	G->vr_agp_fw = qbi::normalize (x0);
	// vr_agp_up = normalize(z0 - vr_agp_fw * (z0 * vr_agp_fw));
	G->vr_agp_up = qbi::normalize (z0 - (G->vr_agp_fw * qdot (z0, G->vr_agp_fw)));
	// };
}

// vr_armedgrunt_pose.qc:1132
glm::vec3 VR_AGP_InFrame (glm::vec3 l)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_InFrame);
	glm::vec3 v0, v1;
	// vector(vector l) VR_AGP_InFrame = { return vr_agp_fw * l_x + VR_Cross(vr_agp_up, vr_agp_fw) * l_y + vr_agp_up * l_z; };
	v0 = G->vr_agp_fw * l.x;
	v1 = qc::VR_Cross (G->vr_agp_up, G->vr_agp_fw) * l.y;
	v0 = v0 + v1;
	return v0 + (G->vr_agp_up * l.z);
}

// vr_armedgrunt_pose.qc:1136
glm::vec3 VR_AGP_RunBob (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_RunBob);
	float running, ternary, ph, t0;
	glm::vec3 v0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// float running = g.frame >= vr_am_f_run && g.frame < vr_am_f_run + 8;
	running = E (g_)->frame >= G->vr_am_f_run && E (g_)->frame < (G->vr_am_f_run + 8.0f);
	// g.vr_agp_runw = VR_AGP_Ease(g.vr_agp_runw, running ? 1 : 0, 4);
	if (running != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	g_.set (&qfields::vr_agp_runw, qc::VR_AGP_Ease (E (g_)->vr_agp_runw, ternary, 4.0f));
	// float ph = time * 1.25 * 6.2832;
	ph = (G->time * 1.25f) * 6.28319979f;
	// return '0 0 1' * (0.8 * g.vr_agp_runw * sin(ph * 2)) + '0 1 0' * (0.6 * g.vr_agp_runw * sin(ph));
	t0 = 0.800000012f * E (g_)->vr_agp_runw;
	t0 = t0 * qbi::sin (ph * 2.0f);
	v0 = glm::vec3 (0.0f, 0.0f, 1.0f) * t0;
	t0 = 0.600000024f * E (g_)->vr_agp_runw;
	t0 = t0 * qbi::sin (ph);
	return v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * t0);
}

// vr_armedgrunt_pose.qc:1147
void VR_AGP_BladeHand (Ent p, glm::vec3 fw, glm::vec3 edge)
{
	const FnFrame frame (fnum::VR_AGP_BladeHand);
	glm::vec3 t, ternary, v0;
	bool t0;
	// VR_AGP_Geo(p);
	qc::VR_AGP_Geo (p);
	// vector t = vlen(p.vr_agp_muz) > 1 ? normalize(p.vr_agp_muz) : '1 0 0';
	t0 = qbi::vlen (E (p)->vr_agp_muz) > 1.0f;
	if (t0)
	{
		v0 = qbi::normalize (E (p)->vr_agp_muz);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	t = ternary;
	// VR_AGP_Orient(t, fw, '1 0 0', edge);
	qc::VR_AGP_Orient (t, fw, glm::vec3 (1.0f, 0.0f, 0.0f), edge);
	// };
}

// vr_armedgrunt_pose.qc:1155
glm::vec3 VR_AGP_Hang (float left)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Hang);
	glm::vec3 sh, ternary, d, ternary_77509;
	// vector sh = left ? vr_am_sh_l : vr_am_sh_r;
	if (left != 0.0f)
	{
		ternary = G->vr_am_sh_l;
	}
	else
	{
		ternary = G->vr_am_sh_r;
	}
	sh = ternary;
	// vector d = normalize(left ? '0.3 0.15 -1' : '0.3 -0.15 -1');
	if (left != 0.0f)
	{
		ternary_77509 = glm::vec3 (0.300000012f, 0.150000006f, -1.0f);
	}
	else
	{
		ternary_77509 = glm::vec3 (0.300000012f, -0.150000006f, -1.0f);
	}
	d = qbi::normalize (ternary_77509);
	// return sh + d * (0.8 * vr_am_arm + 2.5); // (its elbow bent as at rest)
	return sh + (d * ((0.800000012f * G->vr_am_arm) + 2.5f));
}

// vr_armedgrunt_pose.qc:1169
void VR_AGP_ArmsOne (Ent, Ent p, float left, float a, glm::vec3 tl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ArmsOne);
	float reach;
	glm::vec3 sh, ternary, side, ternary_77516, sh2, hold, low, at, d, v2, v3;
	// VR_AGP_Geo(p);
	qc::VR_AGP_Geo (p);
	// vector sh = left ? vr_am_sh_l : vr_am_sh_r;
	if (left != 0.0f)
	{
		ternary = G->vr_am_sh_l;
	}
	else
	{
		ternary = G->vr_am_sh_r;
	}
	sh = ternary;
	// float reach = vr_am_arm + 2;
	reach = G->vr_am_arm + 2.0f;
	// vector side = left ? '0 1 0' : '0 -1 0';
	if (left != 0.0f)
	{
		ternary_77516 = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	else
	{
		ternary_77516 = glm::vec3 (0.0f, -1.0f, 0.0f);
	}
	side = ternary_77516;
	// vector sh2 = sh - '0 0 3' * (vr_am_arm / 16.7); // (the gun's sights at its eyes' line, the hand below them)
	const qvr::onesaw::AimHold at1 = qvr::onesaw::aimHold (static_cast<int> (G->vr_am_kind));
	sh2 = sh - glm::vec3 (0.0f, 0.0f, at1.below * G->vr_am_arm);
	// vector hold = sh2 + normalize(tl - sh2) * (0.85 * reach);
	hold = sh2 + (qbi::normalize (tl - sh2) * (at1.out * reach));
	// vector low = sh + normalize('0.35 0 -0.94' + side * 0.15) * (0.9 * reach);
	low = sh + (qbi::normalize (glm::vec3 (0.349999994f, 0.0f, -0.939999998f) + (side * 0.150000006f)) *
	            (0.899999976f * reach));
	// low = sh + normalize('0.35 0 -0.94' + side * 0.35) * (0.8 * reach);
	low = sh + (qbi::normalize (glm::vec3 (0.349999994f, 0.0f, -0.939999998f) + (side * 0.349999994f)) *
	            (0.800000012f * reach));
	// vector at = VR_Lerp(low, hold, a);
	at = low + ((hold - low) * a);
	// vector d = normalize(VR_Lerp(normalize('0.75 0 -0.65' + side * 0.1), normalize(tl - at), a));
	// (a long gun's muzzle kept off the floor)
	v2 = qvr::onesaw::hanging (low.z, E (p)->vr_agp_muz.x, side);
	v3 = qbi::normalize (tl - at);
	d = qbi::normalize (v2 + ((v3 - v2) * a));
	// VR_AGP_Orient('1 0 0', d, '0 0 1', '0 0 1');
	qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), d, glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(a > 0)
	if (a > 0.0f)
	{
		// d = normalize(VR_Lerp(d, normalize(tl - (at + VR_AGP_InFrame(p.vr_agp_muz))), a));
		v2 = at + qc::VR_AGP_InFrame (E (p)->vr_agp_muz);
		v2 = qbi::normalize (tl - v2);
		d = qbi::normalize (d + ((v2 - d) * a));
		// VR_AGP_Orient('1 0 0', d, '0 0 1', '0 0 1');
		qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), d, glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
	}
	// vr_agp_gunat = at;
	G->vr_agp_gunat = at;
	// };
}

// vr_armedgrunt_pose.qc:1200
glm::vec3 VR_AGP_SecondReach (Ent p, glm::vec3 at, float most)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_SecondReach);
	float reachL, i, d, t1;
	glm::vec3 sec, off, h, fromSh, v0;
	// VR_AGP_Geo(p);
	qc::VR_AGP_Geo (p);
	// vector sec = p.vr_agp_sec;
	sec = E (p)->vr_agp_sec;
	// if(sec == '0 0 0' || sec_z >= 999)
	if (qveq (sec, glm::vec3 (0.0f, 0.0f, 0.0f)) || (sec.z >= 999.0f))
	{
		// return at;
		return at;
	}
	// vector off = VR_AGP_InFrame(sec);
	off = qc::VR_AGP_InFrame (sec);
	// float reachL = most; // (the right hand's own: nearer, the off wrist bends past what it takes)
	reachL = most;
	// for(float i = 0; i < 3; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// vector h = at + off;
		h = at + off;
		// float d = vlen(h - vr_am_sh_l);
		d = qbi::vlen (h - G->vr_am_sh_l);
		// if(d <= reachL)
		if (d <= reachL)
		{
			// return at;
			return at;
		}
		// at = at - normalize(h - vr_am_sh_l) * (d - reachL);
		at = at - (qbi::normalize (h - G->vr_am_sh_l) * (d - reachL));
		// vector fromSh = at - vr_am_sh_r;
		fromSh = at - G->vr_am_sh_r;
		// if(vlen(fromSh) > most)
		t1 = qbi::vlen (fromSh) > most;
		if (QI (t1))
		{
			// at = vr_am_sh_r + normalize(fromSh) * most;
			v0 = qbi::normalize (fromSh) * most;
			at = G->vr_am_sh_r + v0;
		}
		// }
		i = i + 1.0f;
	}
	// return at;
	return at;
}

// vr_armedgrunt_pose.qc:1229
void VR_AGP_ArmsGun (Ent g_, Ent p, Ent pL)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ArmsGun);
	float t4 = F (87048); // (read before written on a path: the VM's slot)
	float ternary, ternary_77503, a, fl, ty, ternary_77513, scale, sh, most, k, ternary_77542, ternary_77546, kk,
	    ternary_77548, hk, rl, ternary_77551, s, u, ternary_77563, kl, kkl, t0;
	glm::vec3 tl, ternary_77508, gR, fwR, upR, g0, butt, pocket, d, fromSh, right, belt, magL, mag, gL, fwL, upL,
	    rightL, v0, v1, v3, v9;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// if(g.vr_ag_aim != '0 0 0')
	if (qvne (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// g.vr_ag_aimdir = g.vr_ag_aim;
		g_.set (&qfields::vr_ag_aimdir, E (g_)->vr_ag_aim);
	}
	// g.vr_ag_aimw = VR_AGP_Ease(g.vr_ag_aimw, g.vr_ag_aim != '0 0 0' ? 1 : 0, g.vr_ag_aim != '0 0 0' ? 7 : 4);
	if (qvne (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	if (qvne (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary_77503 = 7.0f;
	}
	else
	{
		ternary_77503 = 4.0f;
	}
	g_.set (&qfields::vr_ag_aimw, qc::VR_AGP_Ease (E (g_)->vr_ag_aimw, ternary, ternary_77503));
	// float a = VR_Smooth(g.vr_ag_aimw);
	a = qc::VR_Smooth (E (g_)->vr_ag_aimw);
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vector tl = g.enemy ? VR_AGP_TargetLocal(g) : '200 0 10';
	if (E (g_)->enemy)
	{
		v0 = qc::VR_AGP_TargetLocal (game::self (), g_);
		ternary_77508 = v0;
	}
	else
	{
		ternary_77508 = glm::vec3 (200.0f, 0.0f, 10.0f);
	}
	tl = ternary_77508;
	// if(g.vr_ag_aimdir != '0 0 0' && p)
	if (qvne (E (g_)->vr_ag_aimdir, glm::vec3 (0.0f, 0.0f, 0.0f)) && p.bits ())
	{
		// tl = VR_AGP_ToLocal(p.origin - g.origin) + VR_AGP_ToLocal(g.vr_ag_aimdir) * max(64, vlen(tl));
		v0 = qc::VR_AGP_ToLocal (E (p)->origin - E (g_)->origin);
		v1 = qc::VR_AGP_ToLocal (E (g_)->vr_ag_aimdir);
		v1 = v1 * qbi::max_ (64.0f, qbi::vlen (tl));
		tl = v0 + v1;
	}
	// float fl = vlen([tl_x, tl_y, 0]);
	v0.x = tl.x;
	v0.y = tl.y;
	v0.z = 0.0f;
	fl = qbi::vlen (v0);
	// if(fl > 1 && tl_x < fl * 0.866)
	t0 = fl > 1.0f;
	if (QI (t0))
	{
		t4 = tl.x < (fl * 0.865999997f);
	}
	if (t0 && t4)
	{
		// float ty = tl_y > 0 ? 0.5 : -0.5;
		if (tl.y > 0.0f)
		{
			ternary_77513 = 0.5f;
		}
		else
		{
			ternary_77513 = -0.5f;
		}
		ty = ternary_77513;
		// tl_x = fl * 0.866;
		tl.x = fl * 0.865999997f;
		// tl_y = fl * ty;
		tl.y = fl * ty;
	}
	// float scale = vr_am_arm / 16.7;
	scale = G->vr_am_arm / 16.7000008f;
	// if(pL || vr_agp_onehand || !VR_AGP_Long(p))
	t0 = pL.bits () || G->vr_agp_onehand;
	if (!QI (t0))
	{
		t4 = !qc::VR_AGP_Long (p);
	}
	if (t0 || t4)
	{
		// VR_AGP_ArmsOne(g, p, 0, a, tl);
		qc::VR_AGP_ArmsOne (g_, p, 0.0f, a, tl);
		// gR = vr_agp_gunat;
		gR = G->vr_agp_gunat;
		// else
		// vector g0 = normalize(vr_am_gun_fw);
	}
	else
	{
		g0 = qbi::normalize (G->vr_am_gun_fw);
		// vector butt = p.vr_agp_butt;
		butt = E (p)->vr_agp_butt;
		// butt_x = min(butt_x, -0.5 * vr_am_arm);
		butt.x = qbi::min_ (butt.x, -0.5f * G->vr_am_arm);
		// vector pocket = vr_am_sh_r + '1.5 2.5 -1.5' * scale;
		pocket = G->vr_am_sh_r + (glm::vec3 (1.5f, 2.5f, -1.5f) * scale);
		// float sh = a * min(1, max(0, cvar_hget(cvarh_vr_agarms_shoulder)));
		sh = a * qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agarms_shoulder)));
		// vector d = normalize(VR_Lerp(normalize(g0 + '0.5 0 -0.25'), normalize(tl - VR_Lerp(vr_am_grip_r, pocket, sh)), a));
		v0 = qbi::normalize (g0 + glm::vec3 (0.5f, 0.0f, -0.25f));
		v3 = qbi::normalize (tl - (G->vr_am_grip_r + ((pocket - G->vr_am_grip_r) * sh)));
		d = qbi::normalize (v0 + ((v3 - v0) * a));
		// VR_AGP_Orient('1 0 0', d, '0 0 1', '0 0 1');
		qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), d, glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
		// gR = VR_Lerp(vr_am_sh_r + VR_AGP_Arc(vr_am_grip_r - vr_am_sh_r, g0, d), pocket - VR_AGP_InFrame(butt), sh);
		QSETV (OFS_RETURN, qc::VR_AGP_Arc (G->vr_am_grip_r - G->vr_am_sh_r, g0, d));
		v0 = G->vr_am_sh_r + QV (OFS_RETURN);
		v3 = pocket - qc::VR_AGP_InFrame (butt);
		gR = v0 + ((v3 - v0) * sh);
		// if(a > 0)
		if (a > 0.0f)
		{
			// d = normalize(VR_Lerp(d, normalize(tl - (gR + VR_AGP_InFrame(p.vr_agp_muz))), a));
			v0 = gR + qc::VR_AGP_InFrame (E (p)->vr_agp_muz);
			v0 = qbi::normalize (tl - v0);
			d = qbi::normalize (d + ((v0 - d) * a));
			// VR_AGP_Orient('1 0 0', d, '0 0 1', '0 0 1');
			qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), d, glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
			// gR = VR_Lerp(vr_am_sh_r + VR_AGP_Arc(vr_am_grip_r - vr_am_sh_r, g0, d), pocket - VR_AGP_InFrame(butt), sh);
			QSETV (OFS_RETURN, qc::VR_AGP_Arc (G->vr_am_grip_r - G->vr_am_sh_r, g0, d));
			v0 = G->vr_am_sh_r + QV (OFS_RETURN);
			v9 = pocket - qc::VR_AGP_InFrame (butt);
			gR = v0 + ((v9 - v0) * sh);
		}
		// vector fromSh = gR - vr_am_sh_r;
		fromSh = gR - G->vr_am_sh_r;
		// float most = 0.92 * (vr_am_arm + 2.5);
		most = 0.920000017f * (G->vr_am_arm + 2.5f);
		// if(vlen(fromSh) > most)
		t0 = qbi::vlen (fromSh) > most;
		if (QI (t0))
		{
			// gR = vr_am_sh_r + normalize(fromSh) * most;
			v0 = qbi::normalize (fromSh) * most;
			gR = G->vr_am_sh_r + v0;
		}
		// if(cvar_hget(cvarh_vr_agrunt_second_reach))
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_second_reach) != 0.0f;
		if (QI (t0))
		{
			// gR = VR_Lerp(VR_AGP_SecondReach(p, gR, most), gR, a);
			v0 = qc::VR_AGP_SecondReach (p, gR, most);
			gR = v0 + ((gR - v0) * a);
		}
		// fwR = vr_agp_fw;
	}
	fwR = G->vr_agp_fw;
	// upR = vr_agp_up;
	upR = G->vr_agp_up;
	// float k = 1 - (time - (pL ? p.vr_ag_kick_at : g.vr_ag_kick_at)) / 0.2;
	if (pL)
	{
		ternary_77542 = E (p)->vr_ag_kick_at;
	}
	else
	{
		ternary_77542 = E (g_)->vr_ag_kick_at;
	}
	k = 1.0f - ((G->time - ternary_77542) / 0.200000003f);
	// vector right = VR_Cross(fwR, upR);
	right = qc::VR_Cross (fwR, upR);
	// if(k > 0 && (pL ? p.vr_ag_kick_at : g.vr_ag_kick_at) > 0)
	t0 = k > 0.0f;
	if (QI (t0))
	{
		if (pL)
		{
			ternary_77546 = E (p)->vr_ag_kick_at;
		}
		else
		{
			ternary_77546 = E (g_)->vr_ag_kick_at;
		}
		t4 = ternary_77546 > 0.0f;
	}
	if (t0 && t4)
	{
		// Keep both hands in step with the engine pose in vr_builtins_agpose.inc.
		t0 = qvr::agpose::shotKick (static_cast<int> (E (p)->weapon), k);
		t4 = qc::VR_AG_Class (E (p)->weapon) == 3.0f;
		if (QI (t4))
		{
			ternary_77548 = 1.5f;
		}
		else
		{
			ternary_77548 = 1.0f;
		}
		kk = t0 * ternary_77548;
		// gR = gR - fwR * (3 * kk) + '0 0 1' * kk;
		gR = (gR - (fwR * (3.0f * kk))) + (glm::vec3 (0.0f, 0.0f, 1.0f) * kk);
		// fwR = VR_AG_Rotate(fwR, right, 12 * kk);
		fwR = qc::VR_AG_Rotate (fwR, right, 12.0f * kk);
		// upR = VR_AG_Rotate(upR, right, 12 * kk);
		upR = qc::VR_AG_Rotate (upR, right, 12.0f * kk);
	}
	// float hk = VR_AG_KickLeft(p);
	hk = qc::VR_AG_KickLeft (p);
	// if(hk > 0)
	if (hk > 0.0f)
	{
		// fwR = VR_AG_Rotate(fwR, right, hk);
		fwR = qc::VR_AG_Rotate (fwR, right, hk);
		// upR = VR_AG_Rotate(upR, right, hk);
		upR = qc::VR_AG_Rotate (upR, right, hk);
	}
	// float rl = g.vr_agp_rl_at > 0 ? (time - g.vr_agp_rl_at) / max(0.1, VR_AG_ReloadTime(g)) : -1;
	if (E (g_)->vr_agp_rl_at > 0.0f)
	{
		t0 = G->time - E (g_)->vr_agp_rl_at;
		ternary_77551 = t0 / qbi::max_ (0.100000001f, qc::VR_AG_ReloadTime (g_));
	}
	else
	{
		ternary_77551 = -1.0f;
	}
	rl = ternary_77551;
	// if((rl >= 0) && (rl <= 1) && (!pL))
	t0 = (rl >= 0.0f) && (rl <= 1.0f);
	t4 = QCPP_ENOT (pL);
	if (t0 && t4)
	{
		// float s = sin(rl * 3.14159265);
		s = qbi::sin (rl * 3.14159274f);
		// fwR = VR_AG_Rotate(fwR, right, -25 * s);
		fwR = qc::VR_AG_Rotate (fwR, right, -25.0f * s);
		// upR = VR_AG_Rotate(upR, right, -25 * s);
		upR = qc::VR_AG_Rotate (upR, right, -25.0f * s);
		// upR = VR_AG_Rotate(upR, fwR, -30 * s);
		upR = qc::VR_AG_Rotate (upR, fwR, -30.0f * s);
		// gR = gR + '1 2 -1' * s;
		gR = gR + (glm::vec3 (1.0f, 2.0f, -1.0f) * s);
		// vector belt = vr_am_sh_l + '3 -4 -15' * scale;
		belt = G->vr_am_sh_l + (glm::vec3 (3.0f, -4.0f, -15.0f) * scale);
		// vr_agp_fw = fwR;
		G->vr_agp_fw = fwR;
		// vr_agp_up = upR;
		G->vr_agp_up = upR;
		// vector magL = p.vr_agp_muz * 0.4;
		magL = E (p)->vr_agp_muz * 0.400000006f;
		// if((p.vr_agp_sec != '0 0 0') && (p.vr_agp_sec_z < 999))
		t0 = qvne (E (p)->vr_agp_sec, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t0))
		{
			t4 = E (p)->vr_agp_sec.z < 999.0f;
		}
		if (t0 && t4)
		{
			// magL = p.vr_agp_sec;
			magL = E (p)->vr_agp_sec;
		}
		// vector mag = gR + VR_AGP_InFrame(magL);
		mag = gR + qc::VR_AGP_InFrame (magL);
		// float u = rl < 0.4 ? VR_Smooth(rl / 0.4) : 1 - VR_Smooth((rl - 0.4) / 0.45);
		if (rl < 0.400000006f)
		{
			t0 = qc::VR_Smooth (rl / 0.400000006f);
			ternary_77563 = t0;
		}
		else
		{
			ternary_77563 = 1.0f - qc::VR_Smooth ((rl - 0.400000006f) / 0.449999988f);
		}
		u = ternary_77563;
		// vr_agp_flags = vr_agp_flags | VR_AGP_LEFT;
		G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_LEFT);
		// vr_agp_wl = 1;
		G->vr_agp_wl = 1.0f;
		// vr_agp_vl = VR_Lerp(mag, belt, u) - vr_am_anchor_at;
		G->vr_agp_vl = (mag + ((belt - mag) * u)) - G->vr_am_anchor_at;
	}
	// vr_agp_wr = 1;
	G->vr_agp_wr = 1.0f;
	// vr_agp_v = gR - vr_am_anchor_at;
	G->vr_agp_v = gR - G->vr_am_anchor_at;
	// vr_agp_fw = VR_AGP_ToWorld(fwR);
	G->vr_agp_fw = qc::VR_AGP_ToWorld (fwR);
	// vr_agp_up = VR_AGP_ToWorld(upR);
	G->vr_agp_up = qc::VR_AGP_ToWorld (upR);
	// vr_agp_wo = 0;
	G->vr_agp_wo = 0.0f;
	// if(pL)
	if (pL)
	{
		// VR_AGP_ArmsOne(g, pL, 1, a, tl);
		qc::VR_AGP_ArmsOne (g_, pL, 1.0f, a, tl);
		// vector gL = vr_agp_gunat;
		gL = G->vr_agp_gunat;
		// vector fwL = vr_agp_fw;
		fwL = G->vr_agp_fw;
		// vector upL = vr_agp_up;
		upL = G->vr_agp_up;
		// float kl = 1 - (time - pL.vr_ag_kick_at) / 0.2;
		kl = 1.0f - ((G->time - E (pL)->vr_ag_kick_at) / 0.200000003f);
		// if(kl > 0 && pL.vr_ag_kick_at > 0)
		if (kl > 0.0f && E (pL)->vr_ag_kick_at > 0.0f)
		{
			// vector rightL = VR_Cross(fwL, upL);
			rightL = qc::VR_Cross (fwL, upL);
			kkl = qvr::agpose::shotKick (static_cast<int> (E (pL)->weapon), kl);
			// gL = gL - fwL * (3 * kkl) + '0 0 1' * kkl;
			gL = (gL - (fwL * (3.0f * kkl))) + (glm::vec3 (0.0f, 0.0f, 1.0f) * kkl);
			// fwL = VR_AG_Rotate(fwL, rightL, 12 * kkl);
			fwL = qc::VR_AG_Rotate (fwL, rightL, 12.0f * kkl);
			// upL = VR_AG_Rotate(upL, rightL, 12 * kkl);
			upL = qc::VR_AG_Rotate (upL, rightL, 12.0f * kkl);
		}
		// vr_agp_fwl = VR_AGP_ToWorld(fwL);
		G->vr_agp_fwl = qc::VR_AGP_ToWorld (fwL);
		// vr_agp_upl = VR_AGP_ToWorld(upL);
		G->vr_agp_upl = qc::VR_AGP_ToWorld (upL);
		// vr_agp_fw = VR_AGP_ToWorld(fwR);
		G->vr_agp_fw = qc::VR_AGP_ToWorld (fwR);
		// vr_agp_up = VR_AGP_ToWorld(upR);
		G->vr_agp_up = qc::VR_AGP_ToWorld (upR);
		// vr_agp_wl = 1;
		G->vr_agp_wl = 1.0f;
		// vr_agp_vl = gL - vr_am_anchor_at;
		G->vr_agp_vl = gL - G->vr_am_anchor_at;
		// vr_agp_flags = VR_AGP_LEFT | VR_AGP_LEFTWPN;
		G->vr_agp_flags = 10.0f;
	}
	// };
}

// vr_armedgrunt_pose.qc:1369
void VR_AGP_WriteDir (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_WriteDir);
	// WriteShort(MSG_BROADCAST, rint(d_x * 32000));
	qc::WriteShort (G->cVR_OffHand, qbi::rint (d.x * 32000.0f));
	// WriteShort(MSG_BROADCAST, rint(d_y * 32000));
	qc::WriteShort (G->cVR_OffHand, qbi::rint (d.y * 32000.0f));
	// WriteShort(MSG_BROADCAST, rint(d_z * 32000));
	qc::WriteShort (G->cVR_OffHand, qbi::rint (d.z * 32000.0f));
	// };
}

// vr_armedgrunt_pose.qc:1376
void VR_AGP_WriteVec (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_WriteVec);
	// WriteCoord(MSG_BROADCAST, v_x);
	qc::WriteCoord (G->cVR_OffHand, v.x);
	// WriteCoord(MSG_BROADCAST, v_y);
	qc::WriteCoord (G->cVR_OffHand, v.y);
	// WriteCoord(MSG_BROADCAST, v_z);
	qc::WriteCoord (G->cVR_OffHand, v.z);
	// };
}

// vr_armedgrunt_pose.qc:1384
void VR_AGP_WriteShorts (glm::vec3 v, float per)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_WriteShorts);
	// WriteShort(MSG_BROADCAST, rint(max(-32000, min(32000, v_x * per))));
	F (OFS_RETURN) = qbi::min_ (32000.0f, v.x * per);
	F (OFS_RETURN) = qbi::rint (qbi::max_ (-32000.0f, F (OFS_RETURN)));
	qc::WriteShort (G->cVR_OffHand, F (OFS_RETURN));
	// WriteShort(MSG_BROADCAST, rint(max(-32000, min(32000, v_y * per))));
	F (OFS_RETURN) = qbi::min_ (32000.0f, v.y * per);
	F (OFS_RETURN) = qbi::rint (qbi::max_ (-32000.0f, F (OFS_RETURN)));
	qc::WriteShort (G->cVR_OffHand, F (OFS_RETURN));
	// WriteShort(MSG_BROADCAST, rint(max(-32000, min(32000, v_z * per))));
	F (OFS_RETURN) = qbi::min_ (32000.0f, v.z * per);
	F (OFS_RETURN) = qbi::rint (qbi::max_ (-32000.0f, F (OFS_RETURN)));
	qc::WriteShort (G->cVR_OffHand, F (OFS_RETURN));
	// };
}

// vr_armedgrunt_pose.qc:1416
void VR_AGP_Phase (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Phase);
	float s, tS, punch, follow, ternary, h, ternary_77506, u, ternary_77508, ternary_77509, t0;
	// VR_AGP_Times(g);
	qc::VR_AGP_Times (g_);
	// float s = time - g.vr_ag_act_at;
	s = G->time - E (g_)->vr_ag_act_at;
	// float tS = vr_agp_tw + vr_agp_ts;
	tS = G->vr_agp_tw + G->vr_agp_ts;
	// float punch = g.vr_ag_act == VR_AGP_PUNCH;
	punch = E (g_)->vr_ag_act == qk::VR_AGP_PUNCH;
	// float follow = g.vr_ag_act == VR_AGP_SAW ? 0 : 1; // (the saw's bar held still in its cut)
	if (E (g_)->vr_ag_act == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	follow = ternary;
	// float h = punch ? 0.8 : 0.55;                      // (the blow: VR_AGP_Fists', VR_AGP_Melee's)
	if (punch != 0.0f)
	{
		ternary_77506 = 0.800000012f;
	}
	else
	{
		ternary_77506 = 0.550000012f;
	}
	h = ternary_77506;
	// vr_agp_ww = 0;
	G->vr_agp_ww = 0.0f;
	// vr_agp_wf = 0;
	G->vr_agp_wf = 0.0f;
	// if(s < vr_agp_tw)
	if (s < G->vr_agp_tw)
	{
		// vr_agp_ww = VR_Smooth(s / vr_agp_tw);
		G->vr_agp_ww = qc::VR_Smooth (E (g_)->vr_ag_act == qk::VR_AGP_SWING
		                                  ? qvr::meleetell::windFrac (s, G->vr_agp_tw, VR_AGP_TellClass (g_))
		                                  : s / G->vr_agp_tw);
		// };
		return;
	}
	// else if(s < tS)
	if (s < tS)
	{
		// float u = (s - vr_agp_tw) / vr_agp_ts;
		u = (s - G->vr_agp_tw) / G->vr_agp_ts;
		if (E (g_)->vr_ag_act == qk::VR_AGP_SWING)
		{
			u = qvr::meleetell::strikeFrac (u); // (meleetell: its strike and follow-through each by its multiplier)
		}
		else if (punch != 0.0f)
		{
			u = qvr::meleetell::punchFrac (u); // (meleeunarmed: a punch's)
		}
		// if(!punch)
		if (!QI (punch))
		{
			// u = VR_Smooth(u);
			u = qc::VR_Smooth (u);
		}
		// if(u < h)
		if (u < h)
		{
			// vr_agp_ww = punch ? 1 - VR_Smooth(u / h) : cos(1.5708 * u / h); // (fastest as it passes the blow)
			if (punch != 0.0f)
			{
				ternary_77508 = 1.0f - qc::VR_Smooth (u / h);
			}
			else
			{
				ternary_77508 = qbi::cos ((1.57079995f * u) / h);
			}
			G->vr_agp_ww = ternary_77508;
			// else
			return;
		}
		// vr_agp_wf = follow * (punch ? VR_Smooth((u - h) / (1 - h)) : sin(1.5708 * (u - h) / (1 - h)));
		if (punch != 0.0f)
		{
			t0 = qc::VR_Smooth ((u - h) / (1.0f - h));
			ternary_77509 = t0;
		}
		else
		{
			ternary_77509 = qbi::sin ((1.57079995f * (u - h)) / (1.0f - h));
		}
		G->vr_agp_wf = follow * ternary_77509;
		// };
		return;
	}
	// else if(s < tS + vr_agp_th)
	if (s < (tS + G->vr_agp_th))
	{
		// vr_agp_wf = follow;
		G->vr_agp_wf = follow;
		// };
		return;
	}
	// vr_agp_wf = follow * (1 - VR_Smooth((s - tS - vr_agp_th) / max(vr_agp_tr, 0.01)));
	t0 = (s - tS) - G->vr_agp_th;
	t0 = 1.0f - qc::VR_Smooth (t0 / qbi::max_ (G->vr_agp_tr, 0.00999999978f));
	G->vr_agp_wf = follow * t0;
	// };
}

// vr_armedgrunt_pose.qc:1458
float VR_AGP_TorsoNow (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TorsoNow);
	float act, torso, shoulder, left, both, kind, v, a, v2, b, side, ternary, twist, ternary_77525, t0;
	glm::vec3 w, f, draw, elbow, v0;
	if (VR_QC_AgOneSawTorso (PROG_TO_EDICT (g_.ofs ())))
	{
		return 1.0f;
	}
	// vr_agp_tq = '0 0 0';
	G->vr_agp_tq = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agp_drawr = '0 0 0';
	G->vr_agp_drawr = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agp_drawl = '0 0 0';
	G->vr_agp_drawl = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agp_elr = '0 0 0';
	G->vr_agp_elr = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agp_ell = '0 0 0';
	G->vr_agp_ell = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float act = g.vr_ag_act;
	act = E (g_)->vr_ag_act;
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
	// if(act != VR_AGP_PUNCH && act != VR_AGP_SWING && act != VR_AGP_SAW)
	t0 = (act != G->TRUE_) && (act != G->VR_ATT_DAGGER_);
	if (t0 && (act != G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		if (stance != 0.0f)
		{
			G->vr_agp_tq = glm::vec3 (-stance, 0.0f, 0.0f);
			return 1.0f;
		}
		// return FALSE; // (a bayonet's thrust: its body all its Bayonet Thrust keys', thrusttune)
		return 0.0f;
	}
	// float torso = cvar_hget(cvarh_vr_agrunt_strike_torso);
	torso = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_torso);
	// float shoulder = cvar_hget(cvarh_vr_agrunt_strike_shoulder);
	shoulder = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_shoulder);
	// if(torso <= 0 && shoulder <= 0)
	if ((torso <= 0.0f) && (shoulder <= 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_AGP_Phase(g);
	qc::VR_AGP_Phase (g_);
	// float left = FALSE;
	left = 0.0f;
	// float both = FALSE;
	both = 0.0f;
	// float kind = g.vr_ag_act_kind;
	kind = E (g_)->vr_ag_act_kind;
	// if(act == VR_AGP_PUNCH)
	if (act == qk::VR_AGP_PUNCH)
	{
		// left = (kind == 0 || kind == 2);
		left = (kind == 0.0f) || (kind == 2.0f);
		// if(kind == 0)      { w = '-6 -1 -1';  f = '12 4 2';   draw = '-2 0 1';  elbow = '-1 -0.3 -0.5'; } // a jab
		switch (qcpp_case (kind))
		{
			case 0:
				w = glm::vec3 (-6.0f, -1.0f, -1.0f);
				f = glm::vec3 (12.0f, 4.0f, 2.0f);
				draw = glm::vec3 (-2.0f, 0.0f, 1.0f);
				elbow = glm::vec3 (-1.0f, -0.300000012f, -0.5f);
				// else if(kind == 1) { w = '-16 -3 -3'; f = '26 6 4';   draw = '-4 0 1';  elbow = '-1 -0.4 -0.3'; } // a cross
				break;
			case 1:
				w = glm::vec3 (-16.0f, -3.0f, -3.0f);
				f = glm::vec3 (26.0f, 6.0f, 4.0f);
				draw = glm::vec3 (-4.0f, 0.0f, 1.0f);
				elbow = glm::vec3 (-1.0f, -0.400000006f, -0.300000012f);
				// else if(kind == 4) { w = '-12 8 5';   f = '16 -7 -4'; draw = '-2 0 -4'; elbow = '-0.6 -0.3 -1'; } // an uppercut
				break;
			case 4:
				w = glm::vec3 (-12.0f, 8.0f, 5.0f);
				f = glm::vec3 (16.0f, -7.0f, -4.0f);
				draw = glm::vec3 (-2.0f, 0.0f, -4.0f);
				elbow = glm::vec3 (-0.600000024f, -0.300000012f, -1.0f);
				// else               { w = '-22 0 -4';  f = '30 4 5';   draw = '-2 -3 1'; elbow = '-0.3 -1 0.5';  } // a hook
				break;
			default:
				w = glm::vec3 (-22.0f, 0.0f, -4.0f);
				f = glm::vec3 (30.0f, 4.0f, 5.0f);
				draw = glm::vec3 (-2.0f, -3.0f, 1.0f);
				elbow = glm::vec3 (-0.300000012f, -1.0f, 0.5f);
				// else if(act == VR_AGP_SAW)
				break;
		}
	}
	else if (act == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// w = '-14 -5 -2'; f = '0 0 0'; draw = '-4 0 0'; elbow = '-1 -0.5 -0.3';
		w = glm::vec3 (-14.0f, -5.0f, -2.0f);
		f = glm::vec3 (0.0f, 0.0f, 0.0f);
		draw = glm::vec3 (-4.0f, 0.0f, 0.0f);
		elbow = glm::vec3 (-1.0f, -0.5f, -0.300000012f);
		// else
		// if(kind == 0)      { w = '-14 -9 -7'; f = '12 15 6';   draw = '0 0 0';   elbow = '-0.4 -0.7 0.8'; } // overhead (raised high already)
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
				// else if(kind == 1) { w = '-28 -5 -8'; f = '24 10 8';   draw = '-5 -1 4'; elbow = '-0.5 -0.8 0.6'; } // diagonal
				break;
			case 1:
				w = glm::vec3 (-28.0f, -5.0f, -8.0f);
				f = glm::vec3 (24.0f, 10.0f, 8.0f);
				draw = glm::vec3 (-5.0f, -1.0f, 4.0f);
				elbow = glm::vec3 (-0.5f, -0.800000012f, 0.600000024f);
				// else if(kind == 2) { w = '-32 0 -3';  f = '28 4 3';    draw = '-5 -2 1'; elbow = '-0.6 -0.8 0.3'; } // horizontal
				break;
			case 2:
				w = glm::vec3 (-32.0f, 0.0f, -3.0f);
				f = glm::vec3 (28.0f, 4.0f, 3.0f);
				draw = glm::vec3 (-5.0f, -2.0f, 1.0f);
				elbow = glm::vec3 (-0.600000024f, -0.800000012f, 0.300000012f);
				// else               { w = '16 4 5';    f = '-20 -5 -6'; draw = '3 3 1';   elbow = '0.3 -0.6 0.5';  } // backhand (its hand out, off the chest)
				break;
			default:
				w = glm::vec3 (16.0f, 4.0f, 5.0f);
				f = glm::vec3 (-20.0f, -5.0f, -6.0f);
				draw = glm::vec3 (3.0f, 3.0f, 1.0f);
				elbow = glm::vec3 (0.300000012f, -0.600000024f, 0.5f);
				// if(g.vr_ag_prop && VR_AGP_Heavy(g.vr_ag_prop))
				break;
		}
		t0 = E (g_)->vr_ag_prop.bits ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGP_Heavy (E (g_)->vr_ag_prop);
		}
		if (t0 && F (OFS_RETURN))
		{
			// w = w * 1.15;
			w = w * 1.14999998f;
			// f = f * 1.15;
			f = f * 1.14999998f;
		}
		w = w * qvr::meleetell::twist (); // (meleetell: its shoulders turned plainer to the chamber's side)
		// if(g.vr_ag_prop2)
		if (E (g_)->vr_ag_prop2)
		{
			// left = g.vr_ag_act_hand == 1;
			left = E (g_)->vr_ag_act_hand == 1.0f;
			// both = g.vr_ag_act_hand == 2; // (a scissor: the twists cancel, the lean stays)
			both = E (g_)->vr_ag_act_hand == 2.0f;
		}
		// float v = g.vr_ag_act_var;
	}
	v = E (g_)->vr_ag_act_var;
	// float a = 0.8 + 0.4 * v;
	a = 0.800000012f + (0.400000006f * v);
	// float v2 = v * 7.31;
	v2 = v * 7.30999994f;
	// float b = 0.8 + 0.4 * (v2 - floor(v2));
	t0 = v2 - qbi::floor (v2);
	b = 0.800000012f + (0.400000006f * t0);
	// float side = left ? -1 : 1;
	if (left != 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	side = ternary;
	// float twist = both ? 0 : 1;
	if (both != 0.0f)
	{
		ternary_77525 = 0.0f;
	}
	else
	{
		ternary_77525 = 1.0f;
	}
	twist = ternary_77525;
	// vr_agp_tq_x = (w_x * vr_agp_ww + f_x * vr_agp_wf) * a * torso * side * twist;
	G->vr_agp_tq.x = (((((w.x * G->vr_agp_ww) + (f.x * G->vr_agp_wf)) * a) * torso) * side) * twist;
	// vr_agp_tq_y = (w_y * vr_agp_ww + f_y * vr_agp_wf) * b * torso;
	G->vr_agp_tq.y = (((w.y * G->vr_agp_ww) + (f.y * G->vr_agp_wf)) * b) * torso;
	// vr_agp_tq_z = (w_z * vr_agp_ww + f_z * vr_agp_wf) * b * shoulder * side * twist;
	G->vr_agp_tq.z = (((((w.z * G->vr_agp_ww) + (f.z * G->vr_agp_wf)) * b) * shoulder) * side) * twist;
	if (stance != 0.0f)
	{
		G->vr_agp_tq.x = G->vr_agp_tq.x - (stance * (1.0f - G->vr_agp_ww) *
		                                   (1.0f - G->vr_agp_wf)); // (its stance, given way to the swing's turn)
	}
	// draw = draw * (vr_agp_ww * shoulder * b);
	draw = draw * ((G->vr_agp_ww * shoulder) * b);
	// elbow = normalize(elbow) * (0.8 * vr_agp_ww * min(1, shoulder));
	QSETV (OFS_RETURN, qbi::normalize (elbow));
	t0 = 0.800000012f * G->vr_agp_ww;
	v0 = QV (OFS_RETURN);
	t0 = t0 * qbi::min_ (1.0f, shoulder);
	elbow = v0 * t0;
	// if(!left || both)
	if ((!left) || both)
	{
		// vr_agp_drawr = draw;
		G->vr_agp_drawr = draw;
		// vr_agp_elr = elbow;
		G->vr_agp_elr = elbow;
	}
	// if(left || both)
	if (left || both)
	{
		// vr_agp_drawl = VR_AGP_Mirror(draw);
		G->vr_agp_drawl = qc::VR_AGP_Mirror (draw);
		// vr_agp_ell = VR_AGP_Mirror(elbow);
		G->vr_agp_ell = qc::VR_AGP_Mirror (elbow);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_pose.qc:1543
glm::vec3 VR_AGP_TurnDir (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TurnDir);
	float r, p, y, t0, t1;
	glm::vec3 v0;
	// if(vr_agp_tq != vr_agp_trq)
	if (qvne (G->vr_agp_tq, G->vr_agp_trq))
	{
		// vr_agp_trq = vr_agp_tq;
		G->vr_agp_trq = G->vr_agp_tq;
		// float r = vr_agp_tq_z * (3.14159265 / 180);
		r = G->vr_agp_tq.z * 0.0174532924f;
		// float p = vr_agp_tq_y * (3.14159265 / 180);
		p = G->vr_agp_tq.y * 0.0174532924f;
		// float y = vr_agp_tq_x * (3.14159265 / 180);
		y = G->vr_agp_tq.x * 0.0174532924f;
		// vr_agp_trc = [cos(r), cos(p), cos(y)];
		t0 = qbi::cos (r);
		t1 = qbi::cos (p);
		F (OFS_RETURN) = qbi::cos (y);
		v0.x = t0;
		v0.y = t1;
		v0.z = F (OFS_RETURN);
		G->vr_agp_trc = v0;
		// vr_agp_trs = [sin(r), sin(p), sin(y)];
		t0 = qbi::sin (r);
		t1 = qbi::sin (p);
		F (OFS_RETURN) = qbi::sin (y);
		v0.x = t0;
		v0.y = t1;
		v0.z = F (OFS_RETURN);
		G->vr_agp_trs = v0;
	}
	// return turnrpy(d, vr_agp_trc, vr_agp_trs);
	return bi::turnrpy (d, G->vr_agp_trc, G->vr_agp_trs);
}

// vr_armedgrunt_pose.qc:1560
glm::vec3 VR_AGP_TurnPose (Ent g_, glm::vec3 posL, glm::vec3 handL)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_TurnPose);
	float fr, fl, far_, t0, t1;
	glm::vec3 piv, o, mv, pr, pl, moved, sh, v0, v1;
	// vector piv = VR_AM_Fit(g, VR_AGP_WAIST);
	piv = qc::VR_AM_Fit (g_, G->VR_AGP_WAIST_);
	// (meleesmooth: the waist where the body is drawn, as posL and handL are; the engine's agTurnPose too)
	const glm::vec3 shift = qvr::meleetell::turnShift (PROG_TO_EDICT (g_.ofs ()), handL);
	const glm::vec3 pivR = piv + shift * G->vr_agp_wr;
	const glm::vec3 pivL = piv + shift * G->vr_agp_wl;
	piv = piv + shift;
	// vector o = VR_AM_Fit(g, '0 0 0');
	o = qc::VR_AM_Fit (g_, glm::vec3 (0.0f, 0.0f, 0.0f));
	// float fr = 1;
	fr = 1.0f;
	// float fl = 1;
	fl = 1.0f;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vector mv = handL - vr_am_anchor_at;
	mv = handL - G->vr_am_anchor_at;
	// fr = min(1, max(0, (0.85 * vr_am_arm - vlen(posL - (vr_am_sh_r + mv))) / (0.2 * vr_am_arm)));
	t0 = 0.850000024f * G->vr_am_arm;
	t0 = t0 - qbi::vlen (posL - (G->vr_am_sh_r + mv));
	fr = qbi::min_ (1.0f, qbi::max_ (0.0f, t0 / (0.200000003f * G->vr_am_arm)));
	// fl = min(1, max(0, (0.85 * vr_am_arm - vlen(handL * vr_agp_wl + vr_agp_vl - (vr_am_sh_l + mv))) / (0.2 * vr_am_arm)));
	t0 = 0.850000024f * G->vr_am_arm;
	t0 = t0 - qbi::vlen (((handL * G->vr_agp_wl) + G->vr_agp_vl) - (G->vr_am_sh_l + mv));
	fl = qbi::min_ (1.0f, qbi::max_ (0.0f, t0 / (0.200000003f * G->vr_am_arm)));
	// vector pr = posL + (VR_AM_Fit(g, vr_agp_drawr) - o) * fr;
	v0 = qc::VR_AM_Fit (g_, G->vr_agp_drawr) - o;
	pr = posL + (v0 * fr);
	// pr = piv + VR_AGP_TurnDir(pr - piv);
	pr = pivR + qc::VR_AGP_TurnDir (pr - pivR);
	// vector pl = handL * vr_agp_wl + vr_agp_vl + (VR_AM_Fit(g, vr_agp_drawl) - o) * fl;
	v0 = (handL * G->vr_agp_wl) + G->vr_agp_vl;
	v1 = qc::VR_AM_Fit (g_, G->vr_agp_drawl) - o;
	pl = v0 + (v1 * fl);
	// pl = piv + VR_AGP_TurnDir(pl - piv);
	pl = pivL + qc::VR_AGP_TurnDir (pl - pivL);
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vector moved = handL - vr_am_anchor_at;
	moved = handL - G->vr_am_anchor_at;
	// float far = vlen(posL - (vr_am_sh_r + moved));
	far_ = qbi::vlen (posL - (G->vr_am_sh_r + moved));
	// vector sh = piv + VR_AGP_TurnDir(vr_am_sh_r + moved - piv);
	sh = piv + qc::VR_AGP_TurnDir ((G->vr_am_sh_r + moved) - piv);
	// if(vlen(pr - sh) > far)
	t0 = qbi::vlen (pr - sh) > far_;
	if (QI (t0))
	{
		// pr = sh + normalize(pr - sh) * far;
		v0 = qbi::normalize (pr - sh) * far_;
		pr = sh + v0;
	}
	// far = vlen(handL * vr_agp_wl + vr_agp_vl - (vr_am_sh_l + moved));
	far_ = qbi::vlen (((handL * G->vr_agp_wl) + G->vr_agp_vl) - (G->vr_am_sh_l + moved));
	// sh = piv + VR_AGP_TurnDir(vr_am_sh_l + moved - piv);
	sh = piv + qc::VR_AGP_TurnDir ((G->vr_am_sh_l + moved) - piv);
	// if((vr_agp_flags & VR_AGP_LEFT) && vlen(pl - sh) > far)
	t0 = (float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFT);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qbi::vlen (pl - sh) > far_;
	}
	if (t0 && t1)
	{
		// pl = sh + normalize(pl - sh) * far;
		v0 = qbi::normalize (pl - sh) * far_;
		pl = sh + v0;
	}
	// vr_agp_v = vr_agp_v + (pr - posL);
	G->vr_agp_v = G->vr_agp_v + (pr - posL);
	// vr_agp_vl = pl - handL * vr_agp_wl;
	G->vr_agp_vl = pl - (handL * G->vr_agp_wl);
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vr_agp_fw = VR_AGP_ToWorld(VR_AGP_TurnDir(VR_AGP_ToLocal(vr_agp_fw)));
	G->vr_agp_fw = qc::VR_AGP_ToWorld (qc::VR_AGP_TurnDir (qc::VR_AGP_ToLocal (G->vr_agp_fw)));
	// vr_agp_up = VR_AGP_ToWorld(VR_AGP_TurnDir(VR_AGP_ToLocal(vr_agp_up)));
	G->vr_agp_up = qc::VR_AGP_ToWorld (qc::VR_AGP_TurnDir (qc::VR_AGP_ToLocal (G->vr_agp_up)));
	// if(vr_agp_flags & VR_AGP_LEFTWPN)
	if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFTWPN) != 0.0f)
	{
		// vr_agp_fwl = VR_AGP_ToWorld(VR_AGP_TurnDir(VR_AGP_ToLocal(vr_agp_fwl)));
		G->vr_agp_fwl = qc::VR_AGP_ToWorld (qc::VR_AGP_TurnDir (qc::VR_AGP_ToLocal (G->vr_agp_fwl)));
		// vr_agp_upl = VR_AGP_ToWorld(VR_AGP_TurnDir(VR_AGP_ToLocal(vr_agp_upl)));
		G->vr_agp_upl = qc::VR_AGP_ToWorld (qc::VR_AGP_TurnDir (qc::VR_AGP_ToLocal (G->vr_agp_upl)));
	}
	// return pr;
	return pr;
}

// vr_armedgrunt_pose.qc:1625
float VR_AGK_Class (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Class);
	float c, ternary, ternary_77503, ternary_77504, ternary_77508;
	int t0;
	glm::vec3 h;
	// if(!p)
	if (!p)
	{
		// return VR_AGK_FISTS;
		return 0.0f;
	}
	// float c = VR_AG_Class(p.weapon);
	c = qc::VR_AG_Class (E (p)->weapon);
	if (E (p)->weapon == armed::chainsaw && qc::VR_AM_OneSaw (E (g_)->vr_ag_kind))
	{
		return 4.0f; // (VR_AGK_SAW: in one hand, whatever its other holds)
	}
	// if(g.vr_ag_prop2)
	if (E (g_)->vr_ag_prop2)
	{
		// return c == VR_AG_CLASS_MELEE ? VR_AGK_TWOMELEE : VR_AGK_TWOGUNS;
		if (c == 1.0f)
		{
			ternary = 5.0f;
			return ternary;
		}
		ternary = 6.0f;
		return ternary;
	}
	// if(c == VR_AG_CLASS_MELEE)
	if (c == 1.0f)
	{
		// if(p.weapon != WID_CHAINSAW && VR_AGP_Pole(p))
		t0 = QI (E (p)->weapon != 14.0f);
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_AGP_Pole (p);
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			// return VR_AGK_POLE; // (a pole weapon: its own keys on VR_AGP_Melee's pole pose)
			return 22.0f;
		}
		// return p.weapon == WID_CHAINSAW ? VR_AGK_SAW : (VR_AGP_TwoHanded(p) ? VR_AGK_MELEE2 : VR_AGK_SWORD + <p's meleetell class>);
		// (rigsplit: one-handed its readable swing's class: VR_AGK_SWORD 23, VR_AGK_AXE 24, VR_AGK_HAMMER 25)
		if (E (p)->weapon == 14.0f)
		{
			ternary_77503 = 4.0f;
			return ternary_77503;
		}
		t0 = QI (qc::VR_AGP_TwoHanded (p) != 0.0f);
		if (t0)
		{
			ternary_77504 = 3.0f;
		}
		else
		{
			ternary_77504 = 23.0f + (float)qvr::meleetell::weaponClass (qc::VR_AGP_Heavy (p) != 0.0f,
			                                                            E (p)->weapon,
			                                                            qc::VR_ADMelee_Kind (E (p)->weaponflags));
		}
		ternary_77503 = ternary_77504;
		return ternary_77503;
	}
	// vector h = weapondrawnpose(world, VR_AM_PoseKind(g.vr_ag_kind) * 1000 + VR_AGH_Code(p), 24);
	t0 = QI (qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 1000.0f);
	t0 = QI (QF (t0) + qc::VR_AGH_Code (p));
	h = bi::weapondrawnpose (G->world, QF (t0), 24.0f);
	// return h_z ? h_z : VR_AGK_GUN;
	if (h.z != 0.0f)
	{
		ternary_77508 = h.z;
		return ternary_77508;
	}
	ternary_77508 = 1.0f;
	return ternary_77508;
}

// vr_armedgrunt_pose.qc:1650
float VR_AGK_IsGun (float cls_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_IsGun);
	float t0;
	bool t1;
	// return cls == VR_AGK_GUN || cls == VR_AGK_TWOGUNS || (cls >= VR_AGK_PISTOL && cls <= VR_AGK_WIDOWMAKER);
	t1 = cls_ == 6.0f;
	t0 = (cls_ == 1.0f) || t1;
	if (!QI (t0))
	{
		t1 = (cls_ >= 17.0f) && (cls_ <= 21.0f);
	}
	return t0 || t1;
}

// vr_armedgrunt_pose.qc:1658
void VR_AGK_Add (float code, float w, float mirror)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Add);
	float wr, ternary;
	glm::vec3 has, rp, rr, lp, lr, er, el, t, k, v0;
	// if(w <= 0.001)
	if (w <= 0.00100000005f)
	{
		// return;
		return;
	}
	// if(vr_agk_rep)
	if (G->vr_agk_rep != 0.0f)
	{
		// float wr = min(w, 0.99); // (an enforcer's code past 2^16: its float's fraction in steps of 1/128)
		wr = qbi::min_ (w, 0.99000001f);
		// weapondrawnpose(vr_agk_repent, mirror ? -(code + wr) : code + wr, 23);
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
	// vector has = agposekey(code); // (the key looked up once: its parts in vr_agk_k_*)
	has = bi::agposekey (code);
	// if(has_x == 0)
	if (has.x == 0.0f)
	{
		// return;
		return;
	}
	// vector rp = vr_agk_k_rp;
	rp = G->vr_agk_k_rp;
	// vector rr = vr_agk_k_rr;
	rr = G->vr_agk_k_rr;
	// vector lp = vr_agk_k_lp;
	lp = G->vr_agk_k_lp;
	// vector lr = vr_agk_k_lr;
	lr = G->vr_agk_k_lr;
	// vector er = vr_agk_k_er;
	er = G->vr_agk_k_er;
	// vector el = vr_agk_k_el;
	el = G->vr_agk_k_el;
	// vector t = vr_agk_k_t;
	t = G->vr_agk_k_t;
	// if(mirror)
	if (mirror != 0.0f)
	{
		// vector k = rp;
		k = rp;
		// rp = VR_AGP_Mirror(lp);
		rp = qc::VR_AGP_Mirror (lp);
		// lp = VR_AGP_Mirror(k);
		lp = qc::VR_AGP_Mirror (k);
		// k = rr;
		k = rr;
		// rr = [-lr_x, lr_y, -lr_z];
		v0.x = 0.0f - lr.x;
		v0.y = lr.y;
		v0.z = 0.0f - lr.z;
		rr = v0;
		// lr = [-k_x, k_y, -k_z];
		v0.x = 0.0f - k.x;
		v0.y = k.y;
		v0.z = 0.0f - k.z;
		lr = v0;
		// k = er;
		k = er;
		// er = VR_AGP_Mirror(el);
		er = qc::VR_AGP_Mirror (el);
		// el = VR_AGP_Mirror(k);
		el = qc::VR_AGP_Mirror (k);
		// t = [-t_x, t_y, -t_z];
		v0.x = 0.0f - t.x;
		v0.y = t.y;
		v0.z = 0.0f - t.z;
		t = v0;
	}
	// vr_agk_rp = vr_agk_rp + rp * w;
	G->vr_agk_rp = G->vr_agk_rp + (rp * w);
	// vr_agk_rr = vr_agk_rr + rr * w;
	G->vr_agk_rr = G->vr_agk_rr + (rr * w);
	// vr_agk_lp = vr_agk_lp + lp * w;
	G->vr_agk_lp = G->vr_agk_lp + (lp * w);
	// vr_agk_lr = vr_agk_lr + lr * w;
	G->vr_agk_lr = G->vr_agk_lr + (lr * w);
	// vr_agk_er = vr_agk_er + er * w;
	G->vr_agk_er = G->vr_agk_er + (er * w);
	// vr_agk_el = vr_agk_el + el * w;
	G->vr_agk_el = G->vr_agk_el + (el * w);
	// vr_agk_t = vr_agk_t + t * w;
	G->vr_agk_t = G->vr_agk_t + (t * w);
	// if(!mirror)
	if (!QI (mirror))
	{
		// vr_agk_gp = vr_agk_gp + vr_agk_k_gp * w;
		G->vr_agk_gp = G->vr_agk_gp + (G->vr_agk_k_gp * w);
		// vr_agk_gr = vr_agk_gr + vr_agk_k_gr * w;
		G->vr_agk_gr = G->vr_agk_gr + (G->vr_agk_k_gr * w);
	}
	// vr_agk_on = TRUE;
	G->vr_agk_on = G->TRUE_;
	// };
}

// vr_armedgrunt_pose.qc:1713
float VR_AGK_Mode (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Mode);
	glm::vec3 m;
	// vector m = weapondrawnpose(world, code, 27);
	m = bi::weapondrawnpose (G->world, code, 27.0f);
	// return rint(m_x);
	return qbi::rint (m.x);
}

// vr_armedgrunt_pose.qc:1724
void VR_AGK_Blend (Ent g_, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Blend);
	glm::vec3 b, v0;
	// VR_AGP_Times(g);
	qc::VR_AGP_Times (g_);
	// vector b = agstrikeblend(code, time - g.vr_ag_act_at, [vr_agp_tw, vr_agp_ts, vr_agp_th], vr_agp_tr);
	v0.x = G->vr_agp_tw;
	v0.y = G->vr_agp_ts;
	v0.z = G->vr_agp_th;
	b = bi::agstrikeblend (code, G->time - E (g_)->vr_ag_act_at, v0, G->vr_agp_tr);
	// vr_agk_ba = b_x;
	G->vr_agk_ba = b.x;
	// vr_agk_bb = b_y;
	G->vr_agk_bb = b.y;
	// vr_agk_bf = b_z;
	G->vr_agk_bf = b.z;
	// };
}

// vr_armedgrunt_pose.qc:1734
void VR_AGK_AddBlend (float code, float mirror)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_AddBlend);
	// if(vr_agk_ba >= 0)
	if (G->vr_agk_ba >= 0.0f)
	{
		// VR_AGK_Add(code + vr_agk_ba, 1 - vr_agk_bf, mirror);
		qc::VR_AGK_Add (code + G->vr_agk_ba, 1.0f - G->vr_agk_bf, mirror);
	}
	// if(vr_agk_bb >= 0)
	if (G->vr_agk_bb >= 0.0f)
	{
		// VR_AGK_Add(code + vr_agk_bb, vr_agk_bf, mirror);
		qc::VR_AGK_Add (code + G->vr_agk_bb, G->vr_agk_bf, mirror);
	}
	// };
}

// vr_armedgrunt_pose.qc:1747
void VR_AGK_Keys (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Keys);
	float cls_, base, wc, sc, ternary, ternary_77509, wp, wa, wrun, mp, mr, mc, act, k, pose, mir, ternary_77520,
	    ternary_77521, ternary_77522, ternary_77523, sb, wka, ternary_77529, wkb, ternary_77531, ph, ternary_77533, ms,
	    t0, t2;
	glm::vec3 st, rp0;
	// vr_agk_rp = '0 0 0';
	G->vr_agk_rp = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_rr = '0 0 0';
	G->vr_agk_rr = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_lp = '0 0 0';
	G->vr_agk_lp = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_lr = '0 0 0';
	G->vr_agk_lr = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_er = '0 0 0';
	G->vr_agk_er = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_el = '0 0 0';
	G->vr_agk_el = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_t = '0 0 0';
	G->vr_agk_t = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_gp = '0 0 0';
	G->vr_agk_gp = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_gr = '0 0 0';
	G->vr_agk_gr = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_thr_rp = '0 0 0';
	G->vr_agk_thr_rp = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agk_mode = 0;
	G->vr_agk_mode = 0.0f;
	// vr_agk_on = FALSE;
	G->vr_agk_on = G->cVR_OffHand;
	// vr_agk_rep = g.vr_agk_live;
	G->vr_agk_rep = E (g_)->vr_agk_live;
	// vr_agk_repent = g;
	G->vr_agk_repent = g_;
	// float cls = VR_AGK_Class(g, p);
	cls_ = qc::VR_AGK_Class (g_, p);
	// float base = VR_AM_PoseKind(g.vr_ag_kind) * VR_AGK_KIND + cls * VR_AGK_CLASS;
	t0 = qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 100000.0f;
	base = t0 + (cls_ * 1000.0f);
	// vector st = weapondrawnpose(world, VR_AM_PoseKind(g.vr_ag_kind) * 100 + cls, 28);
	t0 = qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 100.0f;
	st = bi::weapondrawnpose (G->world, t0 + cls_, 28.0f);
	// vr_agk_stretch = st_x * VR_AGK_TugStretch(g);
	G->vr_agk_stretch = st.x * qc::VR_AGK_TugStretch (g_);
	// float wc = 0; // (the cast's: its Cast key, his off hand's palm at you; VR_AGP_CAST)
	wc = 0.0f;
	// if(g.vr_ag_act == VR_AGP_CAST)
	if (E (g_)->vr_ag_act == qk::VR_AGP_CAST)
	{
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (g_);
		// float sc = time - g.vr_ag_act_at;
		sc = G->time - E (g_)->vr_ag_act_at;
		// wc = sc < vr_agp_tw ? VR_Smooth(sc / vr_agp_tw) : sc < vr_agp_tw + vr_agp_ts ? 1 :
		if (sc < G->vr_agp_tw)
		{
			t0 = qc::VR_Smooth (sc / G->vr_agp_tw);
			ternary = t0;
		}
		else
		{
			if (sc < (G->vr_agp_tw + G->vr_agp_ts))
			{
				ternary_77509 = 1.0f;
				// 1 - VR_Smooth((sc - vr_agp_tw - vr_agp_ts) / max(vr_agp_tr, 0.01));
			}
			else
			{
				t0 = (sc - G->vr_agp_tw) - G->vr_agp_ts;
				ternary_77509 = 1.0f - qc::VR_Smooth (t0 / qbi::max_ (G->vr_agp_tr, 0.00999999978f));
			}
			ternary = ternary_77509;
		}
		wc = ternary;
	}
	// float wp = 0; // (the pickup's: its bend's)
	wp = 0.0f;
	// if(g.vr_ag_took_at > 0 && p)
	if ((E (g_)->vr_ag_took_at > 0.0f) && p.bits ())
	{
		// if(time < g.vr_ag_took_grab)
		if (G->time < E (g_)->vr_ag_took_grab)
		{
			// wp = VR_Smooth((time - g.vr_ag_took_at) / max(0.01, g.vr_ag_took_grab - g.vr_ag_took_at));
			t0 = G->time - E (g_)->vr_ag_took_at;
			wp = qc::VR_Smooth (t0 / qbi::max_ (0.00999999978f, E (g_)->vr_ag_took_grab - E (g_)->vr_ag_took_at));
			// else
			// wp = 1 - VR_Smooth((time - g.vr_ag_took_grab) / VR_AG_LIFT_TIME);
		}
		else
		{
			wp = 1.0f - qc::VR_Smooth ((G->time - E (g_)->vr_ag_took_grab) / G->VR_BLADE_FROM_CLUB_);
			// if(cls == VR_AGK_FISTS)
		}
	}
	if (cls_ == 0.0f)
	{
		// wa = min(1, g.vr_ag_readyw / 0.75);
		wa = qbi::min_ (1.0f, E (g_)->vr_ag_readyw / 0.75f);
		// else if(VR_AGK_IsGun(cls))
	}
	else
	{
		t0 = qc::VR_AGK_IsGun (cls_) != 0.0f;
		if (QI (t0))
		{
			// wa = VR_Smooth(g.vr_ag_aimw);
			wa = qc::VR_Smooth (E (g_)->vr_ag_aimw);
			// else
			// wa = VR_Smooth(g.vr_agp_rdy);
		}
		else
		{
			wa = qc::VR_Smooth (E (g_)->vr_agp_rdy);
			// wp = max(0, wp - wc) + wc; // (the stances under either key: the Pickup's or the Cast's, each in their place)
		}
	}
	wp = qbi::max_ (0.0f, wp - wc) + wc;
	// VR_AGK_Add(base, (1 - wp) * (1 - wa), FALSE);
	qc::VR_AGK_Add (base, (1.0f - wp) * (1.0f - wa), G->cVR_OffHand);
	// VR_AGK_Add(base + VR_AGK_AIM * VR_AGK_POSE, (1 - wp) * wa, FALSE);
	qc::VR_AGK_Add (base + 10.0f, (1.0f - wp) * wa, G->cVR_OffHand);
	// float wrun = (1 - wp) * g.vr_agp_runw * (1 - wa);
	t0 = (1.0f - wp) * E (g_)->vr_agp_runw;
	wrun = t0 * (1.0f - wa);
	// VR_AGK_Add(base + VR_AGK_RUN * VR_AGK_POSE, wrun, FALSE);
	qc::VR_AGK_Add (base + 20.0f, wrun, G->cVR_OffHand);
	// VR_AGK_Add(base + VR_AGK_PICKUP * VR_AGK_POSE, wp - wc, FALSE);
	qc::VR_AGK_Add (base + 30.0f, wp - wc, G->cVR_OffHand);
	// VR_AGK_Add(base + VR_AGK_CAST * VR_AGK_POSE, wc, FALSE);
	qc::VR_AGK_Add (base + 40.0f, wc, G->cVR_OffHand);
	// vr_agk_gun = FALSE;
	G->vr_agk_gun = G->cVR_OffHand;
	// if(p && VR_AGK_IsGun(cls) && cls != VR_AGK_TWOGUNS)
	if (p)
	{
		F (OFS_RETURN) = qc::VR_AGK_IsGun (cls_);
	}
	if ((p.bits () && F (OFS_RETURN)) && (cls_ != 6.0f))
	{
		// vr_agk_gun = TRUE;
		G->vr_agk_gun = G->TRUE_;
	}
	// if(vr_agk_gun)
	if (G->vr_agk_gun != 0.0f)
	{
		// float mp = VR_AGK_Mode(base + VR_AGK_PICKUP * VR_AGK_POSE);
		mp = qc::VR_AGK_Mode (base + 30.0f);
		// float mr = VR_AGK_Mode(base + VR_AGK_RUN * VR_AGK_POSE);
		mr = qc::VR_AGK_Mode (base + 20.0f);
		// float mc = VR_AGK_Mode(base + VR_AGK_CAST * VR_AGK_POSE);
		mc = qc::VR_AGK_Mode (base + 40.0f);
		// if(wc >= 0.5 && mc)
		if ((wc >= 0.5f) && mc)
		{
			// vr_agk_mode = mc; // (the Cast's: Free, his off hand off the gun to cast)
			G->vr_agk_mode = mc;
			// else if(wp - wc >= 0.5 && mp)
		}
		else if (((wp - wc) >= 0.5f) && mp)
		{
			// vr_agk_mode = mp;
			G->vr_agk_mode = mp;
			// else if((1 - wp) * wa >= 0.5)
		}
		else if (((1.0f - wp) * wa) >= 0.5f)
		{
			// vr_agk_mode = VR_AGK_Mode(base + VR_AGK_AIM * VR_AGK_POSE);
			G->vr_agk_mode = qc::VR_AGK_Mode (base + 10.0f);
			// else if((1 - wp) * g.vr_agp_runw >= 0.5 && mr)
		}
		else if ((((1.0f - wp) * E (g_)->vr_agp_runw) >= 0.5f) && mr)
		{
			// vr_agk_mode = mr;
			G->vr_agk_mode = mr;
			// else
			// vr_agk_mode = VR_AGK_Mode(base);
		}
		else
		{
			G->vr_agk_mode = qc::VR_AGK_Mode (base);
			// float act = g.vr_ag_act;
		}
	}
	act = E (g_)->vr_ag_act;
	// if(act == VR_AGP_PUNCH || act == VR_AGP_SWING || act == VR_AGP_SAW)
	t0 = (act == G->TRUE_) || (act == G->VR_ATT_DAGGER_);
	t2 = act == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (t0 || t2)
	{
		// float k = g.vr_ag_act_kind;
		k = E (g_)->vr_ag_act_kind;
		// float pose = VR_AGK_SAWTHRUST;
		pose = 18.0f;
		// float mir = FALSE;
		mir = 0.0f;
		// if(act == VR_AGP_PUNCH)
		if (act == qk::VR_AGP_PUNCH)
		{
			// pose = k == 0 ? VR_AGK_JAB : k == 1 ? VR_AGK_CROSS : k == 4 ? VR_AGK_UPPERCUT : VR_AGK_HOOK;
			if (k == 0.0f)
			{
				ternary_77520 = 10.0f;
			}
			else
			{
				if (k == 1.0f)
				{
					ternary_77521 = 11.0f;
				}
				else
				{
					if (k == 4.0f)
					{
						ternary_77522 = 13.0f;
					}
					else
					{
						ternary_77522 = 12.0f;
					}
					ternary_77521 = ternary_77522;
				}
				ternary_77520 = ternary_77521;
			}
			pose = ternary_77520;
			// mir = k == 2; // (a left hook: the right's mirrored)
			mir = k == 2.0f;
			// else if(act == VR_AGP_SWING)
		}
		else if (act == G->VR_ATT_DAGGER_)
		{
			// pose = cls == VR_AGK_POLE ? VR_AGK_THRUST : VR_AGK_OVERHEAD + min(3, k); // (a pole weapon: its one thrust)
			if (cls_ == 22.0f)
			{
				ternary_77523 = 14.0f;
			}
			else
			{
				ternary_77523 = 14.0f + qbi::min_ (3.0f, k);
			}
			pose = ternary_77523;
			// if(g.vr_ag_prop2 && g.vr_ag_act_hand == 2)
			t0 = E (g_)->vr_ag_prop2.bits ();
			if (QI (t0))
			{
				t2 = E (g_)->vr_ag_act_hand == 2.0f;
			}
			if (t0 && t2)
			{
				// pose = VR_AGK_DUAL;
				pose = 19.0f;
				// else if(g.vr_ag_prop2)
			}
			else if (E (g_)->vr_ag_prop2)
			{
				// mir = g.vr_ag_act_hand == 1;
				mir = E (g_)->vr_ag_act_hand == 1.0f;
			}
			// VR_AGK_Blend(g, base + pose * VR_AGK_POSE);
		}
		qc::VR_AGK_Blend (g_, base + (pose * 10.0f));
		// VR_AGK_AddBlend(base + pose * VR_AGK_POSE, mir);
		qc::VR_AGK_AddBlend (base + (pose * 10.0f), mir);
		// };
		return;
	}
	// else if(act == VR_AGP_THRUST && vr_agk_gun)
	if ((act == qk::VR_AGP_THRUST) && G->vr_agk_gun)
	{
		// vector rp0 = vr_agk_rp;
		rp0 = G->vr_agk_rp;
		// VR_AGK_Blend(g, base + VR_AGK_BAYONET * VR_AGK_POSE);
		qc::VR_AGK_Blend (g_, base + 210.0f);
		// VR_AGK_AddBlend(base + VR_AGK_BAYONET * VR_AGK_POSE, FALSE);
		qc::VR_AGK_AddBlend (base + 210.0f, G->cVR_OffHand);
		// vr_agk_thr_rp = vr_agk_rp - rp0;
		G->vr_agk_thr_rp = G->vr_agk_rp - rp0;
		// vr_agk_rp = rp0;
		G->vr_agk_rp = rp0;
		// };
		return;
	}
	// else if(act == VR_AGP_SHOVE)
	if (act == qk::VR_AGP_SHOVE)
	{
		// float sb = base;
		sb = base;
		// if(vr_agk_gun && cls != VR_AGK_PISTOL && VR_AGH_Hands(g, p) == 1)
		t0 = G->vr_agk_gun && (cls_ != 17.0f);
		if (QI (t0))
		{
			t2 = qc::VR_AGH_Hands (g_, p) == 1.0f;
		}
		if (t0 && t2)
		{
			// sb = VR_AM_PoseKind(g.vr_ag_kind) * VR_AGK_KIND + VR_AGK_PISTOL * VR_AGK_CLASS;
			t0 = qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 100000.0f;
			sb = t0 + 17000.0f;
		}
		// sb = sb + VR_AGK_SHOVE * VR_AGK_POSE;
		sb = sb + 200.0f;
		// VR_AGK_Blend(g, sb);
		qc::VR_AGK_Blend (g_, sb);
		// VR_AGK_AddBlend(sb, FALSE);
		qc::VR_AGK_AddBlend (sb, G->cVR_OffHand);
		// float wka = vr_agk_ba >= 0 ? 1 - vr_agk_bf : 0;
		if (G->vr_agk_ba >= 0.0f)
		{
			ternary_77529 = 1.0f - G->vr_agk_bf;
		}
		else
		{
			ternary_77529 = 0.0f;
		}
		wka = ternary_77529;
		// float wkb = vr_agk_bb >= 0 ? vr_agk_bf : 0;
		if (G->vr_agk_bb >= 0.0f)
		{
			ternary_77531 = G->vr_agk_bf;
		}
		else
		{
			ternary_77531 = 0.0f;
		}
		wkb = ternary_77531;
		// if(vr_agk_gun && wka + wkb >= 0.5)
		t0 = G->vr_agk_gun != 0.0f;
		if (QI (t0))
		{
			t0 = (wka + wkb) >= 0.5f;
		}
		if (G->vr_agk_gun && t0)
		{
			// float ph = wkb > wka ? vr_agk_bb : vr_agk_ba;
			if (wkb > wka)
			{
				ternary_77533 = G->vr_agk_bb;
			}
			else
			{
				ternary_77533 = G->vr_agk_ba;
			}
			ph = ternary_77533;
			// float ms = VR_AGK_Mode(sb + ph);
			ms = qc::VR_AGK_Mode (sb + ph);
			// if(ms)
			if (ms != 0.0f)
			{
				// vr_agk_mode = ms;
				G->vr_agk_mode = ms;
			}
			// };
		}
	}
}

// vr_armedgrunt_pose.qc:1909
void VR_AGK_Query (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Query);
	float t0;
	glm::vec3 h;
	// vector h = weapondrawnpose(g, VR_AM_PoseKind(g.vr_ag_kind) * 100 + VR_AGK_Class(g, p), 19);
	t0 = qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 100.0f;
	t0 = t0 + qc::VR_AGK_Class (g_, p);
	h = bi::weapondrawnpose (g_, t0, 19.0f);
	// vr_agk_hpose = h_x;
	G->vr_agk_hpose = h.x;
	// vr_agk_hphase = h_y;
	G->vr_agk_hphase = h.y;
	// vr_agk_hplay = h_z;
	G->vr_agk_hplay = h.z;
	// };
}

// vr_armedgrunt_pose.qc:1920
float VR_AGK_KeyTime (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_KeyTime);
	glm::vec3 v0;
	// return agkeytime(code, [vr_agp_tw, vr_agp_ts, vr_agp_th], vr_agp_tr);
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
	// g.vr_rs_times = [vr_agp_tw, vr_agp_ts, vr_agp_th];
	v0.x = G->vr_agp_tw;
	v0.y = G->vr_agp_ts;
	v0.z = G->vr_agp_th;
	g_.set (&qfields::vr_rs_times, v0);
	// g.vr_rs_trec = vr_agp_tr;
	g_.set (&qfields::vr_rs_trec, G->vr_agp_tr);
	// };
}

// vr_armedgrunt_pose.qc:1935
void VR_AGK_Hold (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Hold);
	float pose, cls_, was, gun, aimed, ternary, ternary_77514, ternary_77515, ternary_77516, ternary_77517,
	    ternary_77518, ternary_77522, ternary_77523, ternary_77524, ternary_77525, ternary_77526, ternary_77527,
	    ternary_77528, ternary_77529, ternary_77530, ternary_77531, ternary_77532, ternary_77533, play;
	int ternary_77507, t0;
	glm::vec3 ternary_77508, ternary_77511, tl, v0;
	// float pose = vr_agk_hpose;
	pose = G->vr_agk_hpose;
	// float cls = VR_AGK_Class(g, p);
	cls_ = qc::VR_AGK_Class (g_, p);
	// float was = g.vr_agk_held;
	was = E (g_)->vr_agk_held;
	// g.vr_agk_held = 1;
	g_.set (&qfields::vr_agk_held, 1.0f);
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// makevectors([0, g.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	// if(!vr_agk_tgt)
	if (!G->vr_agk_tgt)
	{
		// vr_agk_tgt = spawn();
		G->vr_agk_tgt = Ent (bi::spawn ().ofs ());
		// vr_agk_tgt.classname = "vr_agk_target";
		G->vr_agk_tgt.set (&qfields::classname, qstr::vr_agk_target);
	}
	// float gun = VR_AGK_IsGun(cls);
	gun = qc::VR_AGK_IsGun (cls_);
	// float aimed = pose == 1 || pose == VR_AGK_CAST || pose >= 10;
	t0 = QI ((pose == 1.0f) || (pose == 4.0f));
	aimed = QF (t0) || (pose >= 10.0f);
	// setorigin(vr_agk_tgt, g.origin + v_forward * (gun ? 200 : 40) + '0 0 10');
	v0 = E (g_)->origin;
	if (gun != 0.0f)
	{
		ternary = 200.0f;
	}
	else
	{
		ternary = 40.0f;
	}
	bi::setorigin (G->vr_agk_tgt, (v0 + (G->v_forward * ternary)) + glm::vec3 (0.0f, 0.0f, 10.0f));
	// if(g.vr_rs_aimon)
	if (E (g_)->vr_rs_aimon != 0.0f)
	{
		// setorigin(vr_agk_tgt, g.vr_rs_aim); // (the Rig Studio's aim target: an enemy's point standing there)
		bi::setorigin (G->vr_agk_tgt, E (g_)->vr_rs_aim);
	}
	// g.enemy = aimed ? vr_agk_tgt : world;
	if (aimed != 0.0f)
	{
		ternary_77507 = G->vr_agk_tgt.ofs ();
	}
	else
	{
		ternary_77507 = G->world.ofs ();
	}
	g_.set (&qfields::enemy, Ent (ternary_77507));
	// g.vr_ag_aim = (aimed && gun) ? v_forward : '0 0 0';
	if (aimed && gun)
	{
		ternary_77508 = G->v_forward;
	}
	else
	{
		ternary_77508 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	g_.set (&qfields::vr_ag_aim, ternary_77508);
	// if(aimed && gun && g.vr_rs_aimon)
	if ((aimed && gun) && E (g_)->vr_rs_aimon)
	{
		// g.vr_ag_aim = normalize(g.vr_rs_aim - (p ? p.origin : g.origin)); // (as VR_AG_AimDir from its gun, no error)
		v0 = E (g_)->vr_rs_aim;
		if (p)
		{
			ternary_77511 = E (p)->origin;
		}
		else
		{
			ternary_77511 = E (g_)->origin;
		}
		g_.set (&qfields::vr_ag_aim, qbi::normalize (v0 - ternary_77511));
	}
	// g.vr_ag_aimw = aimed ? 1 : 0;
	if (aimed != 0.0f)
	{
		ternary_77514 = 1.0f;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	g_.set (&qfields::vr_ag_aimw, ternary_77514);
	// g.vr_agp_rdy = aimed ? 1 : 0;
	if (aimed != 0.0f)
	{
		ternary_77515 = 1.0f;
	}
	else
	{
		ternary_77515 = 0.0f;
	}
	g_.set (&qfields::vr_agp_rdy, ternary_77515);
	// g.vr_ag_readyw = cls == VR_AGK_FISTS ? (aimed ? 0.75 : 0) : 0.7;
	if (cls_ == 0.0f)
	{
		if (aimed != 0.0f)
		{
			ternary_77516 = 0.75f;
		}
		else
		{
			ternary_77516 = 0.0f;
		}
		ternary_77517 = ternary_77516;
	}
	else
	{
		ternary_77517 = 0.699999988f;
	}
	g_.set (&qfields::vr_ag_readyw, ternary_77517);
	// g.vr_agp_runw = pose == 2 ? 1 : 0;
	if (pose == 2.0f)
	{
		ternary_77518 = 1.0f;
	}
	else
	{
		ternary_77518 = 0.0f;
	}
	g_.set (&qfields::vr_agp_runw, ternary_77518);
	// if(pose == 2)
	if (pose == 2.0f)
	{
		// g.frame = vr_am_f_run + 2;
		g_.set (&qfields::frame, G->vr_am_f_run + 2.0f);
	}
	// if(pose == 3 && p)
	if ((pose == 3.0f) && p.bits ())
	{
		// g.frame = vr_am_f_take + max(1, vr_am_n_take) - 1;
		g_.set (&qfields::frame, (G->vr_am_f_take + qbi::max_ (1.0f, G->vr_am_n_take)) - 1.0f);
		// g.vr_ag_took_at = time - 5;
		g_.set (&qfields::vr_ag_took_at, G->time - 5.0f);
		// g.vr_ag_took_grab = time - 0.001;
		g_.set (&qfields::vr_ag_took_grab, G->time - 0.00100000005f);
		// g.vr_ag_took_done = 1; // (its weapon in its hand already: no take run, VR_AG_PlaceProp)
		g_.set (&qfields::vr_ag_took_done, 1.0f);
		// g.vr_ag_took_org = g.origin + v_forward * 18 + v_right * 4 + '0 0 -22';
		v0 = E (g_)->origin + (G->v_forward * 18.0f);
		g_.set (&qfields::vr_ag_took_org, (v0 + (G->v_right * 4.0f)) + glm::vec3 (0.0f, 0.0f, -22.0f));
		// g.vr_ag_took_fw = v_forward;
		g_.set (&qfields::vr_ag_took_fw, G->v_forward);
		// g.vr_ag_took_up = '0 0 1';
		g_.set (&qfields::vr_ag_took_up, glm::vec3 (0.0f, 0.0f, 1.0f));
		// else
		// g.vr_ag_took_at = 0;
	}
	else
	{
		g_.set (&qfields::vr_ag_took_at, 0.0f);
		// vector tl = weapondrawnpose(g, -1, 19);
	}
	tl = bi::weapondrawnpose (g_, -1.0f, 19.0f);
	// if(pose == VR_AGK_CAST)
	if (pose == 4.0f)
	{
		// g.vr_ag_act = VR_AGP_CAST;
		g_.set (&qfields::vr_ag_act, qk::VR_AGP_CAST);
		// g.vr_ag_act_at = time - VR_AGP_CAST_RAISE - 0.01;
		g_.set (&qfields::vr_ag_act_at, (G->time - G->VR_BLADE_FROM_CLUB_) - 0.00999999978f);
		// g.vr_ag_act_hit = 2;
		g_.set (&qfields::vr_ag_act_hit, 2.0f);
		// g.vr_ag_act_tick = time;
		g_.set (&qfields::vr_ag_act_tick, G->time);
		// g.vr_ag_act_speed = 1;
		g_.set (&qfields::vr_ag_act_speed, 1.0f);
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (g_);
		// VR_AGK_TellTimes(g);
		qc::VR_AGK_TellTimes (g_);
		// if(tl_z)
		if (tl.z != 0.0f)
		{
			// g.vr_ag_act_at = time - tl_y;
			g_.set (&qfields::vr_ag_act_at, G->time - tl.y);
		}
		// else if(g.vr_ag_act == VR_AGP_CAST)
	}
	else if (E (g_)->vr_ag_act == G->AID_LAVA_NAILS_)
	{
		// g.vr_ag_act = 0;
		g_.set (&qfields::vr_ag_act, 0.0f);
	}
	// if(pose < 10)
	if (pose < 10.0f)
	{
		// g.vr_agk_play = vr_agk_hplay;
		g_.set (&qfields::vr_agk_play, G->vr_agk_hplay);
		// return;
		return;
	}
	// g.vr_ag_act = pose == 20 ? VR_AGP_SHOVE : pose == VR_AGK_BAYONET ? VR_AGP_THRUST : pose <= 13 ? VR_AGP_PUNCH :
	if (pose == 20.0f)
	{
		ternary_77522 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	else
	{
		if (pose == 21.0f)
		{
			ternary_77523 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		else
		{
			if (pose <= 13.0f)
			{
				ternary_77524 = G->TRUE_;
				// pose == 18 ? VR_AGP_SAW : VR_AGP_SWING;
			}
			else
			{
				if (pose == 18.0f)
				{
					ternary_77525 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				else
				{
					ternary_77525 = G->VR_ATT_DAGGER_;
				}
				ternary_77524 = ternary_77525;
			}
			ternary_77523 = ternary_77524;
		}
		ternary_77522 = ternary_77523;
	}
	g_.set (&qfields::vr_ag_act, ternary_77522);
	// g.vr_ag_act_kind = pose == 10 ? 0 : pose == 11 ? 1 : pose == 12 ? 3 : pose == 13 ? 4 : pose == 18 ? 0 : pose == 19 ? 2 :
	if (pose == 10.0f)
	{
		ternary_77526 = 0.0f;
	}
	else
	{
		if (pose == 11.0f)
		{
			ternary_77527 = 1.0f;
		}
		else
		{
			if (pose == 12.0f)
			{
				ternary_77528 = 3.0f;
			}
			else
			{
				if (pose == 13.0f)
				{
					ternary_77529 = 4.0f;
				}
				else
				{
					if (pose == 18.0f)
					{
						ternary_77530 = 0.0f;
					}
					else
					{
						if (pose == 19.0f)
						{
							ternary_77531 = 2.0f;
							// pose >= 20 ? 0 : pose - 14;
						}
						else
						{
							if (pose >= 20.0f)
							{
								ternary_77532 = 0.0f;
							}
							else
							{
								ternary_77532 = pose - 14.0f;
							}
							ternary_77531 = ternary_77532;
						}
						ternary_77530 = ternary_77531;
					}
					ternary_77529 = ternary_77530;
				}
				ternary_77528 = ternary_77529;
			}
			ternary_77527 = ternary_77528;
		}
		ternary_77526 = ternary_77527;
	}
	g_.set (&qfields::vr_ag_act_kind, ternary_77526);
	// g.vr_ag_act_hand = pose == 19 ? 2 : 0;
	if (pose == 19.0f)
	{
		ternary_77533 = 2.0f;
	}
	else
	{
		ternary_77533 = 0.0f;
	}
	g_.set (&qfields::vr_ag_act_hand, ternary_77533);
	// g.vr_ag_act_var = 0.5;
	g_.set (&qfields::vr_ag_act_var, 0.5f);
	// g.vr_ag_act_hit = 2; // (no blow dealt, no cut)
	g_.set (&qfields::vr_ag_act_hit, 2.0f);
	// g.vr_ag_act_hitl = 1;
	g_.set (&qfields::vr_ag_act_hitl, 1.0f);
	// g.vr_ag_act_tick = time;
	g_.set (&qfields::vr_ag_act_tick, G->time);
	// if(tl_z)
	if (tl.z != 0.0f)
	{
		// g.vr_ag_act_speed = 1;
		g_.set (&qfields::vr_ag_act_speed, 1.0f);
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (g_);
		// VR_AGK_TellTimes(g);
		qc::VR_AGK_TellTimes (g_);
		// g.vr_ag_act_at = time - tl_y;
		g_.set (&qfields::vr_ag_act_at, G->time - tl.y);
		// g.vr_agk_play = vr_agk_hplay;
		g_.set (&qfields::vr_agk_play, G->vr_agk_hplay);
		// g.vr_agk_play_end = 0;
		g_.set (&qfields::vr_agk_play_end, 0.0f);
		// return;
		return;
	}
	// float play = was && vr_agk_hplay != g.vr_agk_play;
	t0 = QI (was != 0.0f);
	if (t0)
	{
		t0 = QI (G->vr_agk_hplay != E (g_)->vr_agk_play);
	}
	play = was && QF (t0);
	// if(play || time >= g.vr_agk_play_end)
	t0 = QI (play != 0.0f);
	if (!t0)
	{
		t0 = QI (G->time >= E (g_)->vr_agk_play_end);
	}
	if (play || QF (t0))
	{
		// g.vr_ag_act_speed = tl_x;
		g_.set (&qfields::vr_ag_act_speed, tl.x);
	}
	// VR_AGP_Times(g);
	qc::VR_AGP_Times (g_);
	// if(play)
	if (play != 0.0f)
	{
		// g.vr_ag_act_at = time; // (Play: the strike from its start, in place)
		g_.set (&qfields::vr_ag_act_at, G->time);
		// g.vr_agk_play_end = time + VR_AGP_Length(g) + 0.4;
		F (OFS_RETURN) = qc::VR_AGP_Length (g_);
		g_.set (&qfields::vr_agk_play_end, (G->time + F (OFS_RETURN)) + 0.400000006f);
		// dprint(sprintf("agk: the studio plays its strike (pose %g) at %.2fx: %.3f s\n", pose, VR_AGP_Speed(g),
		// VR_AGP_Length(g)));
		t0 = QI (qc::VR_AGP_Speed (g_));
		F (OFS_RETURN) = qc::VR_AGP_Length (g_);
		bi::dprint (bi::sprintf (qstr::agk_the_studio_plays_its_strike, pose, t0, F (OFS_RETURN)));
	}
	// g.vr_agk_play = vr_agk_hplay;
	g_.set (&qfields::vr_agk_play, G->vr_agk_hplay);
	// if(time >= g.vr_agk_play_end)
	if (G->time >= E (g_)->vr_agk_play_end)
	{
		// g.vr_ag_act_at = time - VR_AGK_KeyTime(VR_AM_PoseKind(g.vr_ag_kind) * VR_AGK_KIND + cls * VR_AGK_CLASS + pose * VR_AGK_POSE +
		t0 = QI (qc::VR_AM_PoseKind (E (g_)->vr_ag_kind) * 100000.0f);
		t0 = QI (QF (t0) + (cls_ * 1000.0f));
		// vr_agk_hphase);
		F (OFS_RETURN) = qc::VR_AGK_KeyTime ((QF (t0) + (pose * 10.0f)) + G->vr_agk_hphase);
		g_.set (&qfields::vr_ag_act_at, G->time - F (OFS_RETURN));
	}
	// };
}

// vr_armedgrunt_pose.qc:2054
void VR_AGK_Release (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Release);
	// dprint("agk: the studio's hold let go (its Swing stopped, its pose dropped)\n");
	bi::dprint (qstr::agk_the_studio_s_hold_let);
	// g.vr_agk_held = 0;
	g_.set (&qfields::vr_agk_held, 0.0f);
	// g.vr_ag_took_at = 0;
	g_.set (&qfields::vr_ag_took_at, 0.0f);
	// g.vr_ag_act = 0;
	g_.set (&qfields::vr_ag_act, 0.0f);
	// g.vr_ag_aim = '0 0 0';
	g_.set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.enemy = world;
	g_.set (&qfields::enemy, G->world);
	// };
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
	// if(!vr_agk_ltgt)
	if (!G->vr_agk_ltgt)
	{
		// vr_agk_ltgt = spawn();
		G->vr_agk_ltgt = Ent (bi::spawn ().ofs ());
		// vr_agk_ltgt.classname = "vr_agk_live_target";
		G->vr_agk_ltgt.set (&qfields::classname, qstr::vr_agk_live_target);
		// vr_agk_ltgt.netname = "the Pose Studio's target";
		G->vr_agk_ltgt.set (&qfields::netname, qstr::the_pose_studio_s_target);
		// vr_agk_ltgt.solid = SOLID_BBOX; // (its AI shoots only with a clear shot at it: CheckAttack)
		G->vr_agk_ltgt.set (&qfields::solid, G->VR_ATT_DAGGER_);
		// vr_agk_ltgt.movetype = MOVETYPE_NONE;
		G->vr_agk_ltgt.set (&qfields::movetype, 0.0f);
		// vr_agk_ltgt.takedamage = DAMAGE_AIM;
		G->vr_agk_ltgt.set (&qfields::takedamage, qk::DAMAGE_AIM);
		// vr_agk_ltgt.th_pain = VR_AGK_TargetPain;
		G->vr_agk_ltgt.set (&qfields::th_pain, G->VR_AGK_TargetPain);
		// vr_agk_ltgt.th_die = VR_AGK_TargetDie;
		G->vr_agk_ltgt.set (&qfields::th_die, G->VR_AGK_TargetDie);
		// vr_agk_ltgt.view_ofs = '0 0 22';
		G->vr_agk_ltgt.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
		// setsize(vr_agk_ltgt, '-8 -8 -24', '8 8 24');
		bi::setsize (G->vr_agk_ltgt, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 24.0f));
	}
	// vr_agk_ltgt.health = 100000;
	G->vr_agk_ltgt.set (&qfields::health, 100000.0f);
	// return vr_agk_ltgt;
	return G->vr_agk_ltgt;
}

// vr_armedgrunt_pose.qc:2106
void VR_AGK_LiveEnd (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_LiveEnd);
	int pl, t0;
	// g.vr_agk_live = 0;
	g_.set (&qfields::vr_agk_live, 0.0f);
	// g.enemy = world;
	g_.set (&qfields::enemy, G->world);
	// g.vr_ag_act = 0;
	g_.set (&qfields::vr_ag_act, 0.0f);
	// g.velocity = '0 0 0';
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(g, g.vr_agk_home);
	bi::setorigin (g_, E (g_)->vr_agk_home);
	// g.angles_y = g.vr_agk_home_yaw;
	QSETF (g_, fld::angles_y, 662036, E (g_)->vr_agk_home_yaw);
	// if(g.vr_agk_live_hp > 0)
	if (E (g_)->vr_agk_live_hp > 0.0f)
	{
		// g.health = g.vr_agk_live_hp;
		g_.set (&qfields::health, E (g_)->vr_agk_live_hp);
	}
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(pl && (vr_agk_live_cheats & 1))
	if (QF (pl) && (float)((int)G->vr_agk_live_cheats & (int)1.0f))
	{
		// pl.flags = pl.flags - (pl.flags & FL_GODMODE);
		t0 = QI (E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_GODMODE));
		Ent (pl).set (&qfields::flags, QF (t0));
	}
	// if(pl && (vr_agk_live_cheats & 2))
	if (QF (pl) && (float)((int)G->vr_agk_live_cheats & (int)2.0f))
	{
		// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
		t0 = QI (E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_NOTARGET));
		Ent (pl).set (&qfields::flags, QF (t0));
	}
	// vr_agk_live_cheats = 0;
	G->vr_agk_live_cheats = 0.0f;
	// if(vr_agk_ltgt)
	if (G->vr_agk_ltgt)
	{
		// setorigin(vr_agk_ltgt, g.vr_agk_home + '0 0 4000');
		bi::setorigin (G->vr_agk_ltgt, E (g_)->vr_agk_home + glm::vec3 (0.0f, 0.0f, 4000.0f));
	}
	// };
}

// vr_armedgrunt_pose.qc:2135
void VR_AGK_Live (Ent g_, Ent p, float loop)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGK_Live);
	float t1 = F (77529); // (read before written on a path: the VM's slot)
	float t2 = F (87049); // (read before written on a path: the VM's slot)
	float len, ternary, ternary_77507, ternary_77508, ternary_77509, s, u, ternary_77512, ternary_77513, ternary_77514,
	    a, ternary_77525, ternary_77526, ternary_77527, t0;
	int tg, pl;
	glm::vec3 home, far_, at, v0;
	// if(g.vr_agk_live_t == time)
	if (E (g_)->vr_agk_live_t == G->time)
	{
		// return; // (two weapons: called for each)
		return;
	}
	// g.vr_agk_live_t = time;
	g_.set (&qfields::vr_agk_live_t, G->time);
	// entity tg = VR_AGK_LiveTarget();
	tg = qc::VR_AGK_LiveTarget ().ofs ();
	// if(!g.vr_agk_live || g.vr_agk_live_n != vr_agk_hplay)
	t0 = !E (g_)->vr_agk_live;
	if (!QI (t0))
	{
		t1 = E (g_)->vr_agk_live_n != G->vr_agk_hplay;
	}
	if (t0 || t1)
	{
		// if(!g.vr_agk_live)
		if (!QI (E (g_)->vr_agk_live))
		{
			// g.vr_agk_home = g.origin;
			g_.set (&qfields::vr_agk_home, E (g_)->origin);
			// g.vr_agk_home_yaw = g.angles_y;
			g_.set (&qfields::vr_agk_home_yaw, E (g_)->angles.y);
			// g.vr_agk_live_hp = g.health;
			g_.set (&qfields::vr_agk_live_hp, E (g_)->health);
			// g.vr_agk_live_armed = g.vr_ag_prop != world;
			t0 = E (g_)->vr_ag_prop != G->world;
			g_.set (&qfields::vr_agk_live_armed, t0);
			// entity pl = VR_Player();
			pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
			// if(pl && !(pl.flags & FL_GODMODE))
			if (pl)
			{
				t0 = !(float)((int)E (pl)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			}
			t0 = QF (pl) && t0;
			if (QI (t0))
			{
				// pl.flags = pl.flags | FL_GODMODE;
				t0 = (float)((int)E (pl)->flags | (int)qk::FL_GODMODE);
				Ent (pl).set (&qfields::flags, t0);
				// vr_agk_live_cheats = vr_agk_live_cheats | 1;
				G->vr_agk_live_cheats = (float)((int)G->vr_agk_live_cheats | (int)1.0f);
			}
			// if(pl && !(pl.flags & FL_NOTARGET))
			if (pl)
			{
				t0 = !(float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
			}
			if (QF (pl) && t0)
			{
				// pl.flags = pl.flags | FL_NOTARGET;
				Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)qk::FL_NOTARGET));
				// vr_agk_live_cheats = vr_agk_live_cheats | 2;
				G->vr_agk_live_cheats = (float)((int)G->vr_agk_live_cheats | (int)2.0f);
			}
			// else if(g.vr_ag_prop || !g.vr_agk_live_armed)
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
				// setorigin(g, g.vr_agk_home);
				bi::setorigin (g_, E (g_)->vr_agk_home);
			}
			// g.vr_agk_live = 1;
		}
		g_.set (&qfields::vr_agk_live, 1.0f);
		// g.vr_agk_live_n = vr_agk_hplay;
		g_.set (&qfields::vr_agk_live_n, G->vr_agk_hplay);
		// g.vr_agk_live_at = time;
		g_.set (&qfields::vr_agk_live_at, G->time);
		// g.vr_agk_live_hits = 0;
		g_.set (&qfields::vr_agk_live_hits, 0.0f);
		// g.vr_agk_live_knock = 0;
		g_.set (&qfields::vr_agk_live_knock, 0.0f);
		// g.nextthink = time + 0.05; // (its AI on again)
		t1 = QF (QCPP_ADDRESS (g_, fld::nextthink, 662153));
		QCPP_STOREP (QI (t1), QI (G->time + 0.0500000007f));
	}
	// float len = loop == 0 ? 19 : loop == 2 ? 3 : loop == 4 ? 3.5 : loop == 5 ? 5 : 7;
	if (loop == 0.0f)
	{
		ternary = 19.0f;
	}
	else
	{
		if (loop == 2.0f)
		{
			ternary_77507 = 3.0f;
		}
		else
		{
			if (loop == 4.0f)
			{
				ternary_77508 = 3.5f;
			}
			else
			{
				if (loop == 5.0f)
				{
					ternary_77509 = 5.0f;
				}
				else
				{
					ternary_77509 = 7.0f;
				}
				ternary_77508 = ternary_77509;
			}
			ternary_77507 = ternary_77508;
		}
		ternary = ternary_77507;
	}
	len = ternary;
	// float s = time - g.vr_agk_live_at;
	s = G->time - E (g_)->vr_agk_live_at;
	// if(s >= len)
	if (s >= len)
	{
		// g.vr_agk_live_at = time;
		g_.set (&qfields::vr_agk_live_at, G->time);
		// s = 0;
		s = 0.0f;
		// g.vr_agk_live_hits = 0;
		g_.set (&qfields::vr_agk_live_hits, 0.0f);
		// g.vr_agk_live_knock = 0;
		g_.set (&qfields::vr_agk_live_knock, 0.0f);
		// if(g.vr_ag_prop || !g.vr_agk_live_armed)
		t0 = E (g_)->vr_ag_prop.bits ();
		if (!QI (t0))
		{
			t1 = !E (g_)->vr_agk_live_armed;
		}
		if (t0 || t1)
		{
			// setorigin(g, g.vr_agk_home); // (back on its spot after a pickup's walk)
			bi::setorigin (g_, E (g_)->vr_agk_home);
		}
		// float u = loop == 3 ? 8 : loop == 4 ? 9.5 + s : loop == 5 ? 15 + s : s;
	}
	if (loop == 3.0f)
	{
		ternary_77512 = 8.0f;
	}
	else
	{
		if (loop == 4.0f)
		{
			ternary_77513 = 9.5f + s;
		}
		else
		{
			if (loop == 5.0f)
			{
				ternary_77514 = 15.0f + s;
			}
			else
			{
				ternary_77514 = s;
			}
			ternary_77513 = ternary_77514;
		}
		ternary_77512 = ternary_77513;
	}
	u = ternary_77512;
	// if(loop == 2 && s == 0 && p && p.weaponinst && VR_AG_ClipOf(p.weapon, p.weaponinst) > 0)
	t0 = ((loop == 2.0f) && (s == 0.0f)) && p.bits ();
	t1 = E (p)->weaponinst.bits ();
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_AG_ClipOf (game::self (), E (p)->weapon, E (p)->weaponinst) > 0.0f;
	}
	if (t0 && t1)
	{
		// p.weaponinst.wi_clip = 0; // (its next shot a reload)
		E (p)->weaponinst.set (&qfields::wi_clip, 0.0f);
	}
	// g.health = 1000;
	g_.set (&qfields::health, 1000.0f);
	// g.vr_ag_reserve = max(g.vr_ag_reserve, 50);
	g_.set (&qfields::vr_ag_reserve, qbi::max_ (E (g_)->vr_ag_reserve, 50.0f));
	// vector home = g.vr_agk_home;
	home = E (g_)->vr_agk_home;
	// makevectors([0, g.vr_agk_home_yaw, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->vr_agk_home_yaw);
	// traceline(home + '0 0 16', home + v_forward * 600 + '0 0 16', TRUE, g);
	bi::traceline (home + glm::vec3 (0.0f, 0.0f, 16.0f),
	               (home + (G->v_forward * 600.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f),
	               G->TRUE_,
	               g_);
	// vector far = trace_endpos - v_forward * 40 - '0 0 16';
	far_ = (G->trace_endpos - (G->v_forward * 40.0f)) - glm::vec3 (0.0f, 0.0f, 16.0f);
	// if(u < 7)
	if (u < 7.0f)
	{
		// float a = u * (u < 3.5 ? 50 : -50) + (u < 3.5 ? 0 : 350);
		if (u < 3.5f)
		{
			ternary_77525 = 50.0f;
		}
		else
		{
			ternary_77525 = -50.0f;
		}
		t0 = u * ternary_77525;
		if (u < 3.5f)
		{
			ternary_77526 = 0.0f;
		}
		else
		{
			ternary_77526 = 350.0f;
		}
		a = t0 + ternary_77526;
		// makevectors([0, a, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
		// at = home + v_forward * 220 + '0 0 1' * (130 * sin(u * 0.9));
		v0 = home + (G->v_forward * 220.0f);
		t0 = 130.0f * qbi::sin (u * 0.899999976f);
		at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * t0);
		// else if(u < 9.5)
	}
	else if (u < 9.5f)
	{
		// at = far;
		at = far_;
		// else if(u < 13)
	}
	else if (u < 13.0f)
	{
		// makevectors([0, (u - 9.5) * 40, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * ((u - 9.5f) * 40.0f));
		// at = g.origin + v_forward * 44; // (within its reach: its strikes)
		at = E (g_)->origin + (G->v_forward * 44.0f);
		// else
		// makevectors([0, g.angles_y, 0]);
	}
	else
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// at = g.origin + v_forward * (u < 15 ? 160 : 300);
		v0 = E (g_)->origin;
		if (u < 15.0f)
		{
			ternary_77527 = 160.0f;
		}
		else
		{
			ternary_77527 = 300.0f;
		}
		at = v0 + (G->v_forward * ternary_77527);
		// setorigin(tg, at);
	}
	bi::setorigin (Ent (tg), at);
	// if(g.enemy != tg)
	if (E (g_)->enemy.ofs () != tg)
	{
		// oldself = self;
		// self = g;
		const SelfScope selfScope (g_);
		// self.enemy = tg;
		game::self ().set (&qfields::enemy, Ent (tg));
		// FoundTarget();
		qc::FoundTarget (game::self ());
		// self = oldself;
	}
	// if(loop == 0 && u >= 13.2 && g.vr_agk_live_hits < 1 + floor((u - 13.2) / 0.7) && g.vr_agk_live_hits < 3)
	t1 = u >= 13.1999998f;
	t0 = (loop == 0.0f) && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_agk_live_hits;
		t2 = 1.0f + qbi::floor ((u - 13.1999998f) / 0.699999988f);
		t1 = t1 < t2;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_agk_live_hits < 3.0f;
	}
	if (t0 && t1)
	{
		// g.vr_agk_live_hits = g.vr_agk_live_hits + 1;
		t1 = QF (QCPP_ADDRESS (g_, fld::vr_agk_live_hits, 662330));
		QCPP_STOREP (QI (t1), QI (E (g_)->vr_agk_live_hits + 1.0f));
		// T_Damage(g, tg, tg, 3);
		qc::T_Damage (g_, Ent (tg), Ent (tg), 3.0f);
		// g.health = 1000;
		g_.set (&qfields::health, 1000.0f);
	}
	// if(u >= 15 && !g.vr_agk_live_knock && g.vr_ag_prop)
	t0 = u >= 15.0f && !E (g_)->vr_agk_live_knock;
	t1 = E (g_)->vr_ag_prop.bits ();
	if (t0 && t1)
	{
		// g.vr_agk_live_knock = 1;
		g_.set (&qfields::vr_agk_live_knock, 1.0f);
		// makevectors([0, g.angles_y + 60, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 60.0f));
		// VR_AG_Disarm(g, v_forward, 120, "the Pose Studio");
		qc::VR_AG_Disarm (g_, G->v_forward, 120.0f, qstr::the_pose_studio);
	}
	// if(!g.vr_agk_live_knock && (g.vr_ag_prop || !g.vr_agk_live_armed))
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
		// setorigin(g, home);
		bi::setorigin (g_, home);
		// g.velocity = '0 0 0';
		g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// vr_armedgrunt_pose.qc:2252
void VR_AGP_LeftBlade (Ent g_, Ent pL)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_LeftBlade);
	glm::vec3 keepFw, keepUp;
	// VR_AGP_MeleeLeft(g, pL);
	qc::VR_AGP_MeleeLeft (g_, pL);
	// vector keepFw = vr_agp_fw;
	keepFw = G->vr_agp_fw;
	// vector keepUp = vr_agp_up;
	keepUp = G->vr_agp_up;
	// VR_AGP_BladeHand(pL, vr_agp_fwl, vr_agp_upl);
	qc::VR_AGP_BladeHand (pL, G->vr_agp_fwl, G->vr_agp_upl);
	// vr_agp_fwl = vr_agp_fw;
	G->vr_agp_fwl = G->vr_agp_fw;
	// vr_agp_upl = vr_agp_up;
	G->vr_agp_upl = G->vr_agp_up;
	// vr_agp_fw = keepFw;
	G->vr_agp_fw = keepFw;
	// vr_agp_up = keepUp;
	G->vr_agp_up = keepUp;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vr_agp_vl = vr_agp_vl - vr_am_anchor_at; // (MeleeLeft's grip: fitted to its body already)
	G->vr_agp_vl = G->vr_agp_vl - G->vr_am_anchor_at;
	// vr_agp_wl = 1;
	G->vr_agp_wl = 1.0f;
	// vr_agp_flags = VR_AGP_LEFT | VR_AGP_LEFTWPN;
	G->vr_agp_flags = 10.0f;
	// };
}

// vr_armedgrunt_pose.qc:2278
float VR_AGP_LodIdle (Ent g_, float still)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_LodIdle);
	float t0, t1;
	// return !still && !vr_agp_quiet && g.health > 0 && !g.vr_ag_act && g.vr_ag_took_at <= 0 && !g.vr_agk_held &&
	t1 = !G->vr_agp_quiet;
	t0 = (!still) && t1;
	if (QI (t0))
	{
		t1 = E (g_)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (g_)->vr_ag_act;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_took_at <= 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (g_)->vr_agk_held;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// !g.vr_agk_live && g.vr_ag_aimw <= 0 && g.vr_agp_lod_pose < time && g.enemy == g.vr_agp_lod_en && !isragdoll(g);
		t1 = !E (g_)->vr_agk_live;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_aimw <= 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_agp_lod_pose < G->time;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->enemy == E (g_)->vr_agp_lod_en;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !bi::isragdoll (g_);
	}
	return t0 && t1;
}

// vr_armedgrunt_pose.qc:2284
float VR_AGP_Lod (Ent g_, float still)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Lod);
	float skip, lodFrames, every, ternary, ternary_77505, t0, t1;
	// float skip = (cvar_hget(cvarh_vr_agrunt_pose_lod) && g.vr_agp_rdy <= 0 && VR_AGP_LodIdle(g, still));
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (g_)->vr_agp_rdy <= 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AGP_LodIdle (g_, still);
	}
	skip = t0 && F (OFS_RETURN);
	// if(skip)
	if (skip != 0.0f)
	{
		// float lodFrames = floor(cvar_hget(cvarh_vr_agrunt_pose_lod_frames));
		lodFrames = qbi::floor (qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod_frames));
		// float every = (g.enemy || g.vr_ag_prop.weapon == WID_CHAINSAW) ? min(2, lodFrames) : lodFrames;
		t0 = E (g_)->enemy.bits ();
		if (!QI (t0))
		{
			t1 = E (E (g_)->vr_ag_prop)->weapon == 14.0f;
		}
		if (t0 || t1)
		{
			t0 = qbi::min_ (2.0f, lodFrames);
			ternary = t0;
		}
		else
		{
			ternary = lodFrames;
		}
		every = ternary;
		// skip = (every >= 2 && g.vr_agp_lod_skip < every - 1);
		skip = every >= 2.0f && E (g_)->vr_agp_lod_skip < (every - 1.0f);
	}
	// if(skip)
	if (skip != 0.0f)
	{
		// skip = unseenfar(g, cvar_hget(cvarh_vr_agrunt_pose_lod_near), g.vr_ag_prop);
		skip = bi::unseenfar (g_, qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod_near), E (g_)->vr_ag_prop);
	}
	// if(skip)
	if (skip != 0.0f)
	{
		// g.vr_agp_lod_skip = g.vr_agp_lod_skip + 1;
		g_.set (&qfields::vr_agp_lod_skip, E (g_)->vr_agp_lod_skip + 1.0f);
		// return skip;
		return skip;
	}
	// vr_agp_lod_dt = (g.vr_agp_lod_skip > 0 && g.vr_agp_lod_pose > 0) ? time - g.vr_agp_lod_pose : 0;
	if (E (g_)->vr_agp_lod_skip > 0.0f && E (g_)->vr_agp_lod_pose > 0.0f)
	{
		ternary_77505 = G->time - E (g_)->vr_agp_lod_pose;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	G->vr_agp_lod_dt = ternary_77505;
	// g.vr_agp_lod_skip = 0;
	g_.set (&qfields::vr_agp_lod_skip, 0.0f);
	// g.vr_agp_lod_en = g.enemy;
	g_.set (&qfields::vr_agp_lod_en, E (g_)->enemy);
	// g.vr_agp_lod_pose = time;
	g_.set (&qfields::vr_agp_lod_pose, G->time);
	// g.vr_agp_lod_org = g.origin;
	g_.set (&qfields::vr_agp_lod_org, E (g_)->origin);
	// return skip;
	return skip;
}

// vr_armedgrunt_pose.qc:2315
void VR_AGP_LodCarry (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_LodCarry);
	float t0;
	int t1 = I (87048); // (read before written on a path: the VM's slot)
	glm::vec3 moved;
	// vector moved = g.origin - g.vr_agp_lod_org;
	moved = E (g_)->origin - E (g_)->vr_agp_lod_org;
	// if(moved != '0 0 0')
	if (qvne (moved, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// setorigin(p, p.origin + moved);
		bi::setorigin (p, E (p)->origin + moved);
		// if(g.vr_ag_prop2 && g.vr_ag_prop2 != p)
		t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_prop2 != p);
		}
		if (t0 && QF (t1))
		{
			// setorigin(g.vr_ag_prop2, g.vr_ag_prop2.origin + moved);
			bi::setorigin (E (g_)->vr_ag_prop2, E (E (g_)->vr_ag_prop2)->origin + moved);
		}
		// g.vr_agp_lod_org = g.origin;
		g_.set (&qfields::vr_agp_lod_org, E (g_)->origin);
	}
	// };
}

// vr_armedgrunt_pose.qc:2330
void VR_AGP_CastLands (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_CastLands);
	glm::vec3 v0;
	// g.vr_ag_act_hit = 1;
	g_.set (&qfields::vr_ag_act_hit, 1.0f);
	// if(g.vr_ag_act_cast == 1 && g.enemy)
	if ((E (g_)->vr_ag_act_cast == 1.0f) && E (g_)->enemy.bits ())
	{
		// VR_AGP_CastVolley(g, VR_AGP_Palm(g), weapondrawnpose(g, VR_AGP_CastSide(g), 42), 4);
		v0 = qc::VR_AGP_Palm (g_);
		F (OFS_RETURN) = qc::VR_AGP_CastSide (g_);
		qc::VR_AGP_CastVolley (g_, v0, bi::weapondrawnpose (g_, F (OFS_RETURN), 42.0f), 4.0f);
	}
	// };
}

// vr_armedgrunt_pose.qc:2341
void VR_AGP_ShoveLands (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ShoveLands);
	// g.vr_ag_act_hit = 1;
	g_.set (&qfields::vr_ag_act_hit, 1.0f);
	// g.vr_ag_shove_s = time - g.vr_ag_act_at;
	g_.set (&qfields::vr_ag_shove_s, G->time - E (g_)->vr_ag_act_at);
	// VR_AG_Log(sprintf("agp: shove lands %.3f s in (wind-up %.2f, push %.2f)", g.vr_ag_shove_s, vr_agp_tw, vr_agp_ts));
	qc::VR_AG_Log (game::Str (
	    QI (bi::sprintf (qstr::agp_shove_lands_3f_s_in, E (g_)->vr_ag_shove_s, G->vr_agp_tw, G->vr_agp_ts).bits ())));
	// entity shoveSelf = self;
	// self = g;
	const SelfScope selfScope (g_);
	// VR_EnemyShove_Hit();
	qc::VR_EnemyShove_Hit ();
	// self = shoveSelf;
	// };
}

// vr_armedgrunt_pose.qc:2362
void VR_AGP_ThrustPose (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ThrustPose);
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	float s, tS, on, u1, t0;
	glm::vec3 grip, way, wy, wz, fw0, at, fw, up, v0;
	// VR_AGP_Times(g);
	qc::VR_AGP_Times (g_);
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// float s = time - g.vr_ag_act_at;
	s = G->time - E (g_)->vr_ag_act_at;
	// vector grip = vr_am_anchor_at + vr_agp_v; // (its right grip as the aimed hold has it, its body's space)
	grip = G->vr_am_anchor_at + G->vr_agp_v;
	// vector way = normalize(VR_AGP_TargetLocal(g) - grip);
	way = qbi::normalize (qc::VR_AGP_TargetLocal (game::self (), g_) - grip);
	// if(way == '0 0 0') { way = '1 0 0'; }
	if (qveq (way, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		way = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	// vector wy = normalize(VR_Cross('0 0 1', way));
	wy = qbi::normalize (qc::VR_Cross (glm::vec3 (0.0f, 0.0f, 1.0f), way));
	// if(wy == '0 0 0') { wy = '0 1 0'; }
	if (qveq (wy, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		wy = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	// vector wz = VR_Cross(way, wy);
	wz = qc::VR_Cross (way, wy);
	// vector fw0 = VR_AGP_ToLocal(vr_agp_fw);
	fw0 = qc::VR_AGP_ToLocal (G->vr_agp_fw);
	// float tS = vr_agp_tw + vr_agp_ts;
	tS = G->vr_agp_tw + G->vr_agp_ts;
	// float on = 1; // (the gun's turn onto the way)
	on = 1.0f;
	// if(s < vr_agp_tw)
	if (s < G->vr_agp_tw)
	{
		// on = VR_Smooth(s / vr_agp_tw);
		on = qc::VR_Smooth (s / G->vr_agp_tw);
		// else if(s < tS)
	}
	else if (s < tS)
	{
		// float u1 = (s - vr_agp_tw) / vr_agp_ts;
		u1 = (s - G->vr_agp_tw) / G->vr_agp_ts;
		// if(!vr_agp_quiet && !g.vr_ag_act_hit && u1 >= cvar_hget(cvarh_vr_agrunt_thrust_hit))
		t0 = !G->vr_agp_quiet;
		if (QI (t0))
		{
			t1 = !E (g_)->vr_ag_act_hit;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = u1 >= qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_hit);
		}
		if (t0 && t1)
		{
			// g.vr_ag_act_hit = 1;
			g_.set (&qfields::vr_ag_act_hit, 1.0f);
			// vector at = grip + way * vr_agk_thr_rp_x + wy * vr_agk_thr_rp_y + wz * vr_agk_thr_rp_z;
			v0 = (grip + (way * G->vr_agk_thr_rp.x)) + (wy * G->vr_agk_thr_rp.y);
			at = v0 + (wz * G->vr_agk_thr_rp.z);
			// VR_AGP_Strike(g, p, g.origin + VR_AGP_ToWorld(at), VR_AGP_ToWorld(way));
			v0 = E (g_)->origin;
			v0 = v0 + qc::VR_AGP_ToWorld (at);
			qc::VR_AGP_Strike (g_, p, v0, qc::VR_AGP_ToWorld (way));
			// VR_AGP_Body(g);
			qc::VR_AGP_Body (g_);
		}
		// else if(s >= tS + vr_agp_th)
	}
	else if (s >= (tS + G->vr_agp_th))
	{
		// on = 1 - VR_Smooth(min(1, (s - tS - vr_agp_th) / max(vr_agp_tr, 0.01)));
		t0 = (s - tS) - G->vr_agp_th;
		t0 = t0 / qbi::max_ (G->vr_agp_tr, 0.00999999978f);
		on = 1.0f - qc::VR_Smooth (qbi::min_ (1.0f, t0));
	}
	// vr_agp_thrust_out = vr_agk_thr_rp_x;
	G->vr_agp_thrust_out = G->vr_agk_thr_rp.x;
	// vr_agp_v = vr_agp_v + way * vr_agk_thr_rp_x + wy * vr_agk_thr_rp_y + wz * vr_agk_thr_rp_z;
	v0 = (G->vr_agp_v + (way * G->vr_agk_thr_rp.x)) + (wy * G->vr_agk_thr_rp.y);
	G->vr_agp_v = v0 + (wz * G->vr_agk_thr_rp.z);
	// vector fw = VR_AGP_Nlerp(fw0, way, on);
	fw = qc::VR_AGP_Nlerp (fw0, way, on);
	// vector up = VR_AGP_ToLocal(vr_agp_up);
	up = qc::VR_AGP_ToLocal (G->vr_agp_up);
	// up = normalize(up - fw * (up * fw));
	up = qbi::normalize (up - (fw * qdot (up, fw)));
	// if(up == '0 0 0') { up = '0 0 1'; }
	if (qveq (up, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		up = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	// vr_agp_fw = VR_AGP_ToWorld(fw);
	G->vr_agp_fw = qc::VR_AGP_ToWorld (fw);
	// vr_agp_up = VR_AGP_ToWorld(up);
	G->vr_agp_up = qc::VR_AGP_ToWorld (up);
	// };
}

// vr_armedgrunt_pose.qc:2411
void VR_AGP_Pose (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Pose);
	float t0;
	// VR_AG_DazzleTick(g); // (a flashlight in its eyes: vr_armedgrunt_dazzle.qc)
	qc::VR_AG_DazzleTick (g_);
	// if(!agpose(g, p))
	t0 = bi::agpose (g_, p);
	if (!QI (t0))
	{
		// VR_AGP_PoseQC(g, p);
		qc::VR_AGP_PoseQC (g_, p);
	}
	// if(VR_MeleeArc_Shown())
	t0 = qc::VR_MeleeArc_Shown () != 0.0f;
	if (QI (t0))
	{
		// VR_MeleeArc_ShowSwings(g);
		qc::VR_MeleeArc_ShowSwings (g_);
	}
	// };
}

// vr_armedgrunt_pose.qc:2425
void VR_AGP_PoseQC (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_PoseQC);
	float frozen, c, ternary_77529, bladeL, gunHands, ternary_77532, offMode, ternary_77534, keepWR, keepFl, most,
	    reaching, takeBend, takeW, u, dk, ternary_77571, ternary_77572, d, body, keyBody, aw, share, ke, rlp,
	    ternary_77589, rs, ternary_77604, ternary_77605, reach, shstretch, offFl, stf, stretchB, sendFl, ternary_77633,
	    ternary_77634, takeB, ternary_77636, ternary_77638, t0;
	int pL, pa, pb, ternary, ternary_77524, ternary_77535, ternary_77603, ternary_77637, ternary_77639, t13;
	glm::vec3 hand, rear, muzzle, gx, gz, gy, handL, keepFwR, keepUpR, keepVR, bob, moved, grip, fromSh, posL, lay, tw,
	    al, tq, ternary_77591, kax, shaft, kaxl, a, meet, ternary_77612, sh, met, al_77622, shturn, f, v0, v1;
	// vr_agk_hpose = -1;
	G->vr_agk_hpose = -1.0f;
	// if(!vr_agp_quiet)
	if (!QI (G->vr_agp_quiet))
	{
		// VR_AGK_Query(g, p); // (the Pose Studio's hold; it learns its kind and class)
		qc::VR_AGK_Query (g_, p);
		// if(vr_agk_test_hold)
		if (G->vr_agk_test_hold != 0.0f)
		{
			// vr_agk_hpose = vr_agk_test_hold - 1; // (test 90: the studio's hold without the studio)
			G->vr_agk_hpose = G->vr_agk_test_hold - 1.0f;
			// vr_agk_hphase = vr_agk_test_phase;
			G->vr_agk_hphase = G->vr_agk_test_phase;
		}
		// float frozen = VR_AG_Still(g);
	}
	frozen = qc::VR_AG_Still (g_);
	// if(frozen)
	if (frozen != 0.0f)
	{
		// g.nextthink = time + 0.5;
		g_.set (&qfields::nextthink, G->time + 0.5f);
		// g.enemy = world;
		g_.set (&qfields::enemy, G->world);
		// g.vr_ag_act = 0;
		g_.set (&qfields::vr_ag_act, 0.0f);
		// g.velocity = '0 0 0';
		g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(!(g == vr_as_subject && cvar_hget(cvarh_vr_armourstudio_anim)))
		t0 = g_ == G->vr_as_subject;
		if (QI (t0))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_armourstudio_anim);
		}
		if (!(t0 && F (OFS_RETURN)))
		{
			// g.frame = VR_AM_StandFrame(g, 0);
			F (OFS_RETURN) = qc::VR_AM_StandFrame (g_, 0.0f);
			g_.set (&qfields::frame, F (OFS_RETURN));
		}
		// if(frozen && vr_agk_hpose >= 0 && vr_agk_hpose < 100)
	}
	if ((frozen && (G->vr_agk_hpose >= 0.0f)) && (G->vr_agk_hpose < 100.0f))
	{
		// VR_AGK_Hold(g, p); // (the Pose Studio's pose picked on its panel)
		qc::VR_AGK_Hold (g_, p);
		// else if(g.vr_agk_held && !vr_agp_quiet)
	}
	else
	{
		t0 = E (g_)->vr_agk_held;
		if (t0 && (!G->vr_agp_quiet))
		{
			// VR_AGK_Release(g);
			qc::VR_AGK_Release (g_);
		}
		// if(!vr_agp_quiet && vr_agk_hpose >= 100 && g.health > 0)
	}
	t13 = QI (G->vr_agk_hpose >= 100.0f);
	t0 = (!G->vr_agp_quiet) && QF (t13);
	if (QI (t0))
	{
		t13 = QI (E (g_)->health > 0.0f);
	}
	if (t0 && QF (t13))
	{
		// VR_AGK_Live(g, p, vr_agk_hpose - 100); // (the Pose Studio's Live mode: its loops)
		qc::VR_AGK_Live (g_, p, G->vr_agk_hpose - 100.0f);
		// else if(!vr_agp_quiet && g.vr_agk_live)
	}
	else if ((!G->vr_agp_quiet) && E (g_)->vr_agk_live)
	{
		// VR_AGK_LiveEnd(g);
		qc::VR_AGK_LiveEnd (g_);
	}
	// vector hand = VR_AM_Hand(g); // (its row's vertices: vr_armedmon.qc)
	hand = qc::VR_AM_Hand (g_);
	// if(trace_fraction == 0)
	if (G->trace_fraction == 0.0f)
	{
		// return; // (no such model now: a ragdoll's, another's; it stays where it was)
		return;
	}
	// hand = VR_AM_Anchor(g); // (its poses placed from its chest, not its animation's hand)
	hand = qc::VR_AM_Anchor (g_);
	// vector rear = VR_AM_GunRear(g);
	rear = qc::VR_AM_GunRear (g_);
	// vector muzzle = VR_AM_GunMuzzle(g);
	muzzle = qc::VR_AM_GunMuzzle (g_);
	// vector gx = normalize(muzzle - rear);
	gx = qbi::normalize (muzzle - rear);
	// vector gz = VR_AM_GunUp(g);
	gz = qc::VR_AM_GunUp (g_);
	// gz = normalize(gz - gx * (gz * gx));
	gz = qbi::normalize (gz - (gx * qdot (gz, gx)));
	// if(gz == '0 0 0') { gz = '0 0 1'; }
	if (qveq (gz, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		gz = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	// vector gy = VR_Cross(gz, gx);
	gy = qc::VR_Cross (gz, gx);
	// if(g.vr_ag_act && time - g.vr_ag_act_tick > 0.25)
	t0 = E (g_)->vr_ag_act;
	t13 = QI (t0 != 0.0f);
	if (t13)
	{
		t13 = QI ((G->time - E (g_)->vr_ag_act_tick) > 0.25f);
	}
	if (t0 && QF (t13))
	{
		// g.vr_ag_act = 0; // (its attack's frames stopped: a pain, a knockdown)
		g_.set (&qfields::vr_ag_act, 0.0f);
	}
	// if(g.vr_ag_act == VR_AGP_CAST && !vr_agp_quiet && !g.vr_ag_act_hit && time - g.vr_ag_act_tick < 0.15)
	t13 = QI (!G->vr_agp_quiet);
	t0 = (E (g_)->vr_ag_act == G->AID_LAVA_NAILS_) && QF (t13);
	if (QI (t0))
	{
		t13 = QI (!E (g_)->vr_ag_act_hit);
	}
	t0 = t0 && QF (t13);
	if (QI (t0))
	{
		t13 = QI ((G->time - E (g_)->vr_ag_act_tick) < 0.150000006f);
	}
	if (t0 && QF (t13))
	{
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (g_);
		// if(time - g.vr_ag_act_at >= vr_agp_tw - 0.001)
		if ((G->time - E (g_)->vr_ag_act_at) >= (G->vr_agp_tw - 0.00100000005f))
		{
			// VR_AGP_CastLands(g);
			qc::VR_AGP_CastLands (g_);
		}
		// if(g.vr_ag_act == VR_AGP_SHOVE && !vr_agp_quiet && !g.vr_ag_act_hit && time - g.vr_ag_act_tick < 0.15)
	}
	t13 = QI (!G->vr_agp_quiet);
	t0 = (E (g_)->vr_ag_act == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && QF (t13);
	if (QI (t0))
	{
		t13 = QI (!E (g_)->vr_ag_act_hit);
	}
	t0 = t0 && QF (t13);
	if (QI (t0))
	{
		t13 = QI ((G->time - E (g_)->vr_ag_act_tick) < 0.150000006f);
	}
	if (t0 && QF (t13))
	{
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (g_);
		// if(time - g.vr_ag_act_at >= vr_agp_tw + vr_agp_ts - 0.001)
		if ((G->time - E (g_)->vr_ag_act_at) >= ((G->vr_agp_tw + G->vr_agp_ts) - 0.00100000005f))
		{
			// VR_AGP_ShoveLands(g);
			qc::VR_AGP_ShoveLands (g_);
		}
		// entity pL = world; // (two held: the right hand's in `p`, the left's here; the slots don't say which)
	}
	pL = G->world.ofs ();
	// if(p && g.vr_ag_prop2)
	if (p.bits () && E (g_)->vr_ag_prop2.bits ())
	{
		// entity pa = g.vr_ag_prop;
		pa = E (g_)->vr_ag_prop.ofs ();
		// entity pb = g.vr_ag_prop2;
		pb = E (g_)->vr_ag_prop2.ofs ();
		// p = pa.vr_ag_left ? pb : pa;
		if (E (pa)->vr_ag_left != 0.0f)
		{
			ternary = pb;
		}
		else
		{
			ternary = pa;
		}
		p = Ent (ternary);
		// pL = pa.vr_ag_left ? pa : pb;
		if (E (pa)->vr_ag_left != 0.0f)
		{
			ternary_77524 = pa;
		}
		else
		{
			ternary_77524 = pb;
		}
		pL = ternary_77524;
	}
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// vector handL = VR_AGP_ToLocal(hand - g.origin);
	handL = qc::VR_AGP_ToLocal (hand - E (g_)->origin);
	// vr_agp_flags = 0;
	G->vr_agp_flags = 0.0f;
	// vr_agp_gunpose = 0;
	G->vr_agp_gunpose = 0.0f;
	// vr_agpar_mw = 0; // (VR_AGPar_Pose sets it: this pose's parry)
	G->vr_agpar_mw = 0.0f;
	// vr_agp_wl = 0;
	G->vr_agp_wl = 0.0f;
	// vr_agp_vl = '0 0 0';
	G->vr_agp_vl = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agp_polel = 0;
	G->vr_agp_polel = 0.0f;
	// vr_agp_fw = gx;
	G->vr_agp_fw = gx;
	// vr_agp_up = gz;
	G->vr_agp_up = gz;
	// vr_agp_wo = 1;
	G->vr_agp_wo = 1.0f;
	// float c = p ? VR_AG_Class(p.weapon) : VR_AG_CLASS_FISTS;
	if (p)
	{
		t0 = qc::VR_AG_Class (E (p)->weapon);
		ternary_77529 = t0;
	}
	else
	{
		ternary_77529 = 0.0f;
	}
	c = ternary_77529;
	// VR_AGP_Demo(g, c);
	qc::VR_AGP_Demo (g_, c);
	// VR_AGK_Keys(g, p); // (the Pose Studio's keys: laid on below; the blows' lines moved with them, VR_AGP_Strike)
	qc::VR_AGK_Keys (g_, p);
	// if(c == VR_AG_CLASS_MELEE && !vr_agp_quiet)
	t13 = QI (!G->vr_agp_quiet);
	if ((c == 1.0f) && QF (t13))
	{
		// if(VR_AGP_RightSwings(g))
		t0 = qc::VR_AGP_RightSwings (g_) != 0.0f;
		if (QI (t0))
		{
			// VR_DRP_Frame(g, p);
			qc::VR_DRP_Frame (g_, p);
		}
		// if(pL && g.vr_ag_act_hand != 0)
		if (pL)
		{
			t0 = E (g_)->vr_ag_act_hand != 0.0f;
		}
		if (QF (pL) && t0)
		{
			// VR_DRP_Frame(g, pL);
			qc::VR_DRP_Frame (g_, Ent (pL));
		}
		// else if(pL && !vr_agp_quiet && g.vr_ag_prop == pL && VR_AG_Class(pL.weapon) == VR_AG_CLASS_MELEE)
	}
	else
	{
		t0 = QF (pL) && (!G->vr_agp_quiet);
		if (QI (t0))
		{
			t13 = QI (E (g_)->vr_ag_prop.ofs () == pL);
		}
		t0 = t0 && QF (t13);
		if (QI (t0))
		{
			t13 = QI (qc::VR_AG_Class (E (pL)->weapon) == 1.0f);
		}
		if (t0 && QF (t13))
		{
			// VR_DRP_Frame(g, pL);
			qc::VR_DRP_Frame (g_, Ent (pL));
		}
		// if(c == VR_AG_CLASS_FISTS)
	}
	if (c == 0.0f)
	{
		// VR_AGP_Fists(g, handL);
		qc::VR_AGP_Fists (g_, handL);
		// else if(c == VR_AG_CLASS_MELEE)
	}
	else
	{
		t0 = c == 1.0f;
		if (QI (t0))
		{
			const bool gunL = pL && qc::VR_AG_Class (E (pL)->weapon) != 1.0f;
			const int gun = gunL ? pL : 0;
			const bool one = VR_QC_AgOneSaw (PROG_TO_EDICT (g_.ofs ()),
			                                 PROG_TO_EDICT (p.ofs ()),
			                                 PROG_TO_EDICT (gun)); // (the ogre's saw in one hand: the engine's)
			if (!one)
			{
				// VR_AGP_Melee(g, p);
				qc::VR_AGP_Melee (g_, p);
			}
			// VR_AGPar_Pose(g, p); // (its parry raised into a blow's way: vr_armedgrunt_parry.qc)
			qc::VR_AGPar_Pose (g_, p);
			// if(p.weapon == WID_CHAINSAW)
			if (one)
			{
				if (pL && !gunL)
				{
					qc::VR_AGP_LeftBlade (g_, Ent (pL));
				}
			}
			else if (E (p)->weapon == 14.0f)
			{
				// VR_AGP_Orient('1 0 0', vr_agp_fw, '0 0 1', VR_AGP_ToWorld('0 0 1'));
				QSETV (OFS_RETURN, qc::VR_AGP_ToWorld (glm::vec3 (0.0f, 0.0f, 1.0f)));
				qc::VR_AGP_Orient (glm::vec3 (1.0f, 0.0f, 0.0f), G->vr_agp_fw, glm::vec3 (0.0f, 0.0f, 1.0f), QV (OFS_RETURN));
				// else
				// VR_AGP_BladeHand(p, vr_agp_fw, vr_agp_up);
			}
			else
			{
				qc::VR_AGP_BladeHand (p, G->vr_agp_fw, G->vr_agp_up);
				// if(pL)
			}
			if (pL && !one)
			{
				// VR_AGP_LeftBlade(g, pL);
				qc::VR_AGP_LeftBlade (g_, Ent (pL));
			}
			// else
			// float bladeL = pL && VR_AG_Class(pL.weapon) == VR_AG_CLASS_MELEE; // (a gun and an axe: vr_ag_gunaxe)
		}
		else
		{
			if (pL)
			{
				t0 = qc::VR_AG_Class (E (pL)->weapon) == 1.0f;
			}
			bladeL = QF (pL) && t0;
			// float gunHands = pL ? 0 : VR_AGH_Hands(g, p);
			if (pL)
			{
				ternary_77532 = 0.0f;
			}
			else
			{
				ternary_77532 = qc::VR_AGH_Hands (g_, p);
			}
			gunHands = ternary_77532;
			// float offMode = pL ? 0 : vr_agk_mode;
			if (pL)
			{
				ternary_77534 = 0.0f;
			}
			else
			{
				ternary_77534 = G->vr_agk_mode;
			}
			offMode = ternary_77534;
			// if(offMode == VR_AGK_OFF_GUN)
			if (offMode == 1.0f)
			{
				// gunHands = 2;
				gunHands = 2.0f;
			}
			// vr_agp_onehand = (bladeL || (gunHands == 1)); // (the gun one-handed beside a blade: as beside a second gun)
			G->vr_agp_onehand = bladeL || (gunHands == 1.0f);
			// VR_AGP_ArmsGun(g, p, bladeL ? world : pL);
			if (bladeL != 0.0f)
			{
				ternary_77535 = G->world.ofs ();
			}
			else
			{
				ternary_77535 = pL;
			}
			qc::VR_AGP_ArmsGun (g_, p, Ent (ternary_77535));
			// vr_agp_onehand = 0;
			G->vr_agp_onehand = 0.0f;
			// if(g.vr_ag_act == VR_AGP_THRUST && !pL)
			if ((E (g_)->vr_ag_act == qk::VR_AGP_THRUST) && QCPP_ENOT (pL))
			{
				// VR_AGP_ThrustPose(g, p); // (a bayonet's thrust on its aimed hold: agbayonet)
				qc::VR_AGP_ThrustPose (g_, p);
			}
			// if(gunHands == 1 || offMode == VR_AGK_OFF_FREE)
			t13 = QI (offMode == 2.0f);
			if ((gunHands == 1.0f) || QF (t13))
			{
				// vr_agp_flags = vr_agp_flags | VR_AGP_FREE; // (a reload's hand, VR_AGP_LEFT, still goes to its belt)
				G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// else if((gunHands == 2) && (vr_agh_set == 2 || offMode == VR_AGK_OFF_GUN))
			}
			else
			{
				t0 = gunHands == 2.0f;
				if (QI (t0))
				{
					t13 = QI ((G->vr_agh_set == 2.0f) || (offMode == 1.0f));
				}
				if (t0 && QF (t13))
				{
					// vr_agp_flags = vr_agp_flags | VR_AGP_TWO;
					G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_TWO);
				}
				// vr_agp_gunpose = 1;
			}
			G->vr_agp_gunpose = 1.0f;
			// VR_AGPar_Pose(g, p);
			qc::VR_AGPar_Pose (g_, p);
			// if(bladeL)
			if (bladeL != 0.0f)
			{
				// vector keepFwR = vr_agp_fw;
				keepFwR = G->vr_agp_fw;
				// vector keepUpR = vr_agp_up;
				keepUpR = G->vr_agp_up;
				// vector keepVR = vr_agp_v;
				keepVR = G->vr_agp_v;
				// float keepWR = vr_agp_wr;
				keepWR = G->vr_agp_wr;
				// float keepFl = vr_agp_flags - (vr_agp_flags & (VR_AGP_LEFT | VR_AGP_LEFTWPN));
				keepFl = G->vr_agp_flags - (float)((int)G->vr_agp_flags & (int)10.0f);
				// VR_AGP_LeftBlade(g, pL);
				qc::VR_AGP_LeftBlade (g_, Ent (pL));
				// vr_agp_fw = keepFwR;
				G->vr_agp_fw = keepFwR;
				// vr_agp_up = keepUpR;
				G->vr_agp_up = keepUpR;
				// vr_agp_v = keepVR;
				G->vr_agp_v = keepVR;
				// vr_agp_wr = keepWR;
				G->vr_agp_wr = keepWR;
				// vr_agp_flags = keepFl | VR_AGP_LEFT | VR_AGP_LEFTWPN;
				G->vr_agp_flags = (float)((int)(float)((int)keepFl | (int)G->VR_ATT_DAGGER_) | (int)G->FL_CLIENT_);
			}
			// VR_AGP_Shield(g, p); // (dazzled by a flashlight: its off hand before its eyes; vr_armedgrunt_dazzle.qc)
		}
	}
	qc::VR_AGP_Shield (g_, p);
	// vector bob = VR_AGP_RunBob(g);
	bob = qc::VR_AGP_RunBob (g_);
	// vr_agp_v = vr_agp_v + bob;
	G->vr_agp_v = G->vr_agp_v + bob;
	// vr_agp_vl = vr_agp_vl + bob * vr_agp_wl;
	G->vr_agp_vl = G->vr_agp_vl + (bob * G->vr_agp_wl);
	// vr_agp_flags = vr_agp_flags | VR_AGP_ANCHOR;
	G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_ANCHOR);
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vector moved = handL - vr_am_anchor_at;
	moved = handL - G->vr_am_anchor_at;
	// float most = 0.93 * vr_am_arm + 2.5;
	most = (0.930000007f * G->vr_am_arm) + 2.5f;
	// vector grip = handL * vr_agp_wr + vr_agp_v;
	grip = (handL * G->vr_agp_wr) + G->vr_agp_v;
	// vector fromSh = grip - (vr_am_sh_r + moved);
	fromSh = grip - (G->vr_am_sh_r + moved);
	// if(vlen(fromSh) > most)
	t0 = qbi::vlen (fromSh) > most;
	if (QI (t0))
	{
		// vr_agp_v = vr_am_sh_r + moved + normalize(fromSh) * most - handL * vr_agp_wr;
		v0 = G->vr_am_sh_r + moved;
		v1 = qbi::normalize (fromSh) * most;
		v0 = v0 + v1;
		G->vr_agp_v = v0 - (handL * G->vr_agp_wr);
	}
	// if(vr_agp_flags & VR_AGP_LEFT)
	if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFT) != 0.0f)
	{
		// grip = handL * vr_agp_wl + vr_agp_vl;
		grip = (handL * G->vr_agp_wl) + G->vr_agp_vl;
		// fromSh = grip - (vr_am_sh_l + moved);
		fromSh = grip - (G->vr_am_sh_l + moved);
		// if(vlen(fromSh) > most)
		t0 = qbi::vlen (fromSh) > most;
		if (QI (t0))
		{
			// vr_agp_vl = vr_am_sh_l + moved + normalize(fromSh) * most - handL * vr_agp_wl;
			v0 = G->vr_am_sh_l + moved;
			v1 = qbi::normalize (fromSh) * most;
			v0 = v0 + v1;
			G->vr_agp_vl = v0 - (handL * G->vr_agp_wl);
		}
		// VR_AGP_Body(g);
	}
	qc::VR_AGP_Body (g_);
	// vector posL = handL * vr_agp_wr + vr_agp_v;
	posL = (handL * G->vr_agp_wr) + G->vr_agp_v;
	// float reaching = FALSE; // (its hand reaching down to a weapon on the floor: sent as no weapon)
	reaching = 0.0f;
	// float takeBend = 0;     // (its chest's bend forward taking a weapon up: degrees)
	takeBend = 0.0f;
	// float takeW = 0;        // (... the take's weight: 0 standing, 1 at its lowest; the client's kneel, vr_aglegs)
	takeW = 0.0f;
	// if(g.vr_ag_took_at > 0 && p && pL && vr_agp_wl > 0)
	t13 = QI (G->vr_agp_wl > 0.0f);
	if ((((E (g_)->vr_ag_took_at > 0.0f) && p.bits ()) && QF (pL)) && QF (t13))
	{
		// vr_agp_vl = handL * vr_agp_wl + vr_agp_vl; // (vr_agarms: the left weapon's place whole, as the lay it eases from)
		G->vr_agp_vl = (handL * G->vr_agp_wl) + G->vr_agp_vl;
		// vr_agp_wl = 0;
		G->vr_agp_wl = 0.0f;
	}
	// if(g.vr_ag_took_at > 0 && p)
	if ((E (g_)->vr_ag_took_at > 0.0f) && p.bits ())
	{
		// float u = min(1, max(0, (time - g.vr_ag_took_grab) / VR_AG_LIFT_TIME));
		u = qbi::min_ (1.0f, qbi::max_ (0.0f, (G->time - E (g_)->vr_ag_took_grab) / G->VR_BLADE_FROM_CLUB_));
		// if(u >= 1 && !vr_agp_quiet)
		if ((u >= 1.0f) && (!G->vr_agp_quiet))
		{
			// g.vr_ag_took_at = 0;
			g_.set (&qfields::vr_ag_took_at, 0.0f);
		}
		// u = u * u * (3 - 2 * u);
		u = (u * u) * (3.0f - (2.0f * u));
		// vector lay = VR_AGP_ToLocal(g.vr_ag_took_org - g.origin);
		lay = qc::VR_AGP_ToLocal (E (g_)->vr_ag_took_org - E (g_)->origin);
		// float dk = (time - g.vr_ag_took_at) / max(0.01, g.vr_ag_took_grab - g.vr_ag_took_at);
		t0 = G->time - E (g_)->vr_ag_took_at;
		t13 = QI (E (g_)->vr_ag_took_grab - E (g_)->vr_ag_took_at);
		dk = t0 / qbi::max_ (0.00999999978f, QF (t13));
		// dk = min(1, max(0, dk));
		dk = qbi::min_ (1.0f, qbi::max_ (0.0f, dk));
		// takeW = time < g.vr_ag_took_grab ? dk * dk * (3 - 2 * dk) : 1 - u;
		if (G->time < E (g_)->vr_ag_took_grab)
		{
			t13 = QI (3.0f - (2.0f * dk));
			ternary_77571 = (dk * dk) * QF (t13);
		}
		else
		{
			ternary_77571 = 1.0f - u;
		}
		takeW = ternary_77571;
		// takeBend = cvar_hget(cvar_hget(cvarh_vr_aglegs) ? cvarh_vr_agrunt_take_bend_kneel : cvarh_vr_agrunt_take_bend) * takeW;
		t0 = qbi::cvar_hget (G->cvarh_vr_aglegs) != 0.0f;
		if (QI (t0))
		{
			ternary_77572 = G->cvarh_vr_agrunt_take_bend_kneel;
		}
		else
		{
			ternary_77572 = G->cvarh_vr_agrunt_take_bend;
		}
		takeBend = qbi::cvar_hget (ternary_77572) * takeW;
		// if(!pL && time < g.vr_ag_took_grab)
		t0 = QCPP_ENOT (pL);
		if (QI (t0))
		{
			t13 = QI (G->time < E (g_)->vr_ag_took_grab);
		}
		if (t0 && QF (t13))
		{
			// float d = (time - g.vr_ag_took_at) / max(0.01, g.vr_ag_took_grab - g.vr_ag_took_at);
			t0 = G->time - E (g_)->vr_ag_took_at;
			d = t0 / qbi::max_ (0.00999999978f, E (g_)->vr_ag_took_grab - E (g_)->vr_ag_took_at);
			// d = min(1, max(0, d));
			d = qbi::min_ (1.0f, qbi::max_ (0.0f, d));
			// d = d * d * (3 - 2 * d);
			t13 = QI (3.0f - (2.0f * d));
			d = (d * d) * QF (t13);
			// vr_agp_wr = 1 - d;
			G->vr_agp_wr = 1.0f - d;
			// VR_AM_Row(g.vr_ag_kind);
			qc::VR_AM_Row (E (g_)->vr_ag_kind);
			// vr_agp_v = (VR_AGP_Hang(0) - vr_am_anchor_at) * (1 - d) + lay * d;
			QSETV (OFS_RETURN, qc::VR_AGP_Hang (0.0f));
			G->vr_agp_v = ((QV (OFS_RETURN) - G->vr_am_anchor_at) * (1.0f - d)) + (lay * d);
			// vr_agp_flags = vr_agp_flags | VR_AGP_REACH;
			G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_REACH);
			// reaching = TRUE;
			reaching = G->TRUE_;
			// posL = lay;
			posL = lay;
			// vr_agp_fw = g.vr_ag_took_fw;
			G->vr_agp_fw = E (g_)->vr_ag_took_fw;
			// vr_agp_up = g.vr_ag_took_up;
			G->vr_agp_up = E (g_)->vr_ag_took_up;
			// else if(pL)
		}
		else if (pL)
		{
			// vr_agp_vl = lay + (vr_agp_vl - lay) * u;
			G->vr_agp_vl = lay + ((G->vr_agp_vl - lay) * u);
			// VR_AGP_TurnFrame(g.vr_ag_took_fw, g.vr_ag_took_up, vr_agp_fwl, vr_agp_upl, u);
			qc::VR_AGP_TurnFrame (E (g_)->vr_ag_took_fw, E (g_)->vr_ag_took_up, G->vr_agp_fwl, G->vr_agp_upl, u);
			// vr_agp_fwl = vr_agp_sfw;
			G->vr_agp_fwl = G->vr_agp_sfw;
			// vr_agp_upl = vr_agp_sup;
			G->vr_agp_upl = G->vr_agp_sup;
			// else
			// posL = lay + (posL - lay) * u;
		}
		else
		{
			posL = lay + ((posL - lay) * u);
			// vr_agp_wr = 0;
			G->vr_agp_wr = 0.0f;
			// vr_agp_v = posL;
			G->vr_agp_v = posL;
			// VR_AGP_TurnFrame(g.vr_ag_took_fw, g.vr_ag_took_up, vr_agp_fw, vr_agp_up, u);
			qc::VR_AGP_TurnFrame (E (g_)->vr_ag_took_fw, E (g_)->vr_ag_took_up, G->vr_agp_fw, G->vr_agp_up, u);
			// vr_agp_fw = vr_agp_sfw;
			G->vr_agp_fw = G->vr_agp_sfw;
			// vr_agp_up = vr_agp_sup;
			G->vr_agp_up = G->vr_agp_sup;
			// float body = g.vr_ag_took_at <= 0 && VR_AGP_TorsoNow(g);
		}
	}
	body = E (g_)->vr_ag_took_at <= 0.0f && qc::VR_AGP_TorsoNow (g_);
	// float keyBody = vr_agk_on && (vr_agk_t != '0 0 0' || vr_agk_er != '0 0 0' || vr_agk_el != '0 0 0');
	t0 = G->vr_agk_on != 0.0f;
	if (QI (t0))
	{
		t0 = qvne (G->vr_agk_t, glm::vec3 (0.0f, 0.0f, 0.0f)) || qvne (G->vr_agk_er, glm::vec3 (0.0f, 0.0f, 0.0f));
		t13 = QI (qvne (G->vr_agk_el, glm::vec3 (0.0f, 0.0f, 0.0f)));
		t0 = t0 || QF (t13);
	}
	keyBody = G->vr_agk_on && t0;
	// if(!body && keyBody && g.vr_ag_took_at <= 0)
	t0 = (!body) && keyBody;
	if (QI (t0))
	{
		t13 = QI (E (g_)->vr_ag_took_at <= 0.0f);
	}
	if (t0 && QF (t13))
	{
		// body = TRUE;
		body = G->TRUE_;
	}
	// if(body)
	if (body != 0.0f)
	{
		// vr_agp_tq = vr_agp_tq + vr_agk_t;
		G->vr_agp_tq = G->vr_agp_tq + G->vr_agk_t;
		// vr_agp_elr = vr_agp_elr + vr_agk_er;
		G->vr_agp_elr = G->vr_agp_elr + G->vr_agk_er;
		// vr_agp_ell = vr_agp_ell + vr_agk_el;
		G->vr_agp_ell = G->vr_agp_ell + G->vr_agk_el;
		// posL = VR_AGP_TurnPose(g, posL, handL);
		posL = qc::VR_AGP_TurnPose (g_, posL, handL);
		// vr_agp_flags = vr_agp_flags | VR_AGP_BODY;
		G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_BODY);
		// else if(takeBend > 0.1 || keyBody)
	}
	else if ((takeBend > 0.100000001f) || keyBody)
	{
		// vr_agp_tq = vr_agk_t;
		G->vr_agp_tq = G->vr_agk_t;
		// vr_agp_tq_y = vr_agp_tq_y + takeBend;
		G->vr_agp_tq.y = G->vr_agp_tq.y + takeBend;
		// vr_agp_elr = vr_agk_er;
		G->vr_agp_elr = G->vr_agk_er;
		// vr_agp_ell = vr_agk_el;
		G->vr_agp_ell = G->vr_agk_el;
		// vr_agp_flags = vr_agp_flags | VR_AGP_BODY | VR_AGP_FIXED;
		G->vr_agp_flags = (float)((int)(float)((int)G->vr_agp_flags | (int)G->FL_MONSTER_) | (int)G->TRUE_);
		// body = TRUE;
		body = G->TRUE_;
	}
	// if(vr_agp_gunpose && !(vr_agp_flags & VR_AGP_FIXED) && cvar_hget(cvarh_vr_agrunt_upper))
	t0 = G->vr_agp_gunpose != 0.0f;
	if (QI (t0))
	{
		t0 = !(float)((int)G->vr_agp_flags & (int)G->TRUE_);
	}
	t0 = G->vr_agp_gunpose && t0;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_upper);
	}
	if (t0 && F (OFS_RETURN))
	{
		// vector tw = '0 0 0';
		tw = glm::vec3 (0.0f, 0.0f, 0.0f);
		// float aw = VR_Smooth(g.vr_ag_aimw);
		aw = qc::VR_Smooth (E (g_)->vr_ag_aimw);
		// if(aw > 0 && g.vr_ag_aimdir != '0 0 0')
		t0 = aw > 0.0f;
		if (QI (t0))
		{
			t13 = QI (qvne (E (g_)->vr_ag_aimdir, glm::vec3 (0.0f, 0.0f, 0.0f)));
		}
		if (t0 && QF (t13))
		{
			// vector al = VR_AGP_ToLocal(g.vr_ag_aimdir);
			al = qc::VR_AGP_ToLocal (E (g_)->vr_ag_aimdir);
			// float share = cvar_hget(cvarh_vr_agrunt_aim_twist) * aw;
			share = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_twist) * aw;
			// tw_x = max(-25, min(25, share * atan2(al_y, al_x) * (180 / 3.14159265)));
			t0 = share * bi::atan2 (al.y, al.x);
			tw.x = qbi::max_ (-25.0f, qbi::min_ (25.0f, t0 * 57.2957764f));
			// tw_y = max(-20, min(20, -share * atan2(al_z, vlen([al_x, al_y, 0])) * (180 / 3.14159265)));
			t0 = 0.0f - share;
			v0.x = al.x;
			v0.y = al.y;
			v0.z = 0.0f;
			F (OFS_RETURN) = qbi::vlen (v0);
			t0 = t0 * bi::atan2 (al.z, F (OFS_RETURN));
			tw.y = qbi::max_ (-20.0f, qbi::min_ (20.0f, t0 * 57.2957764f));
		}
		// g.vr_agp_twist_x = VR_AGP_Ease(g.vr_agp_twist_x, tw_x, 60);
		F (OFS_RETURN) = qc::VR_AGP_Ease (E (g_)->vr_agp_twist.x, tw.x, 60.0f);
		QSETF (g_, fld::vr_agp_twist_x, 663378, F (OFS_RETURN));
		// g.vr_agp_twist_y = VR_AGP_Ease(g.vr_agp_twist_y, tw_y, 60);
		F (OFS_RETURN) = qc::VR_AGP_Ease (E (g_)->vr_agp_twist.y, tw.y, 60.0f);
		QSETF (g_, fld::vr_agp_twist_y, 663384, F (OFS_RETURN));
		// vector tq = [g.vr_agp_twist_x, g.vr_agp_twist_y, 0];
		v0.x = E (g_)->vr_agp_twist.x;
		v0.y = E (g_)->vr_agp_twist.y;
		v0.z = 0.0f;
		tq = v0;
		// float ke = time - g.vr_ag_kick_at;
		ke = G->time - E (g_)->vr_ag_kick_at;
		// if(ke >= 0 && ke < 0.4 && g.vr_ag_kick_at > 0)
		t13 = QI (ke < 0.400000006f);
		t0 = (ke >= 0.0f) && QF (t13);
		if (QI (t0))
		{
			t13 = QI (E (g_)->vr_ag_kick_at > 0.0f);
		}
		if (t0 && QF (t13))
		{
			// tq_y = tq_y - 3 * sin(ke / 0.4 * 3.14159265); // (back and forward again, no snap)
			t0 = 3.0f * qbi::sin ((ke / 0.400000006f) * 3.14159274f);
			tq.y = tq.y - t0;
		}
		// float rlp = g.vr_agp_rl_at > 0 ? (time - g.vr_agp_rl_at) / max(0.1, VR_AG_ReloadTime(g)) : -1;
		if (E (g_)->vr_agp_rl_at > 0.0f)
		{
			t0 = G->time - E (g_)->vr_agp_rl_at;
			ternary_77589 = t0 / qbi::max_ (0.100000001f, qc::VR_AG_ReloadTime (g_));
		}
		else
		{
			ternary_77589 = -1.0f;
		}
		rlp = ternary_77589;
		// if(rlp >= 0 && rlp <= 1)
		t13 = QI (rlp <= 1.0f);
		if ((rlp >= 0.0f) && QF (t13))
		{
			// float rs = sin(rlp * 3.14159265);
			rs = qbi::sin (rlp * 3.14159274f);
			// tq_x = tq_x + 8 * rs;
			tq.x = tq.x + (8.0f * rs);
			// tq_y = tq_y + 6 * rs;
			tq.y = tq.y + (6.0f * rs);
		}
		// if(tq != '0 0 0')
		if (qvne (tq, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// vr_agp_tq = (vr_agp_flags & VR_AGP_BODY) ? vr_agp_tq + tq : tq;
			if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_BODY) != 0.0f)
			{
				ternary_77591 = G->vr_agp_tq + tq;
			}
			else
			{
				ternary_77591 = tq;
			}
			G->vr_agp_tq = ternary_77591;
			// vr_agp_flags = vr_agp_flags | VR_AGP_BODY;
			G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_BODY);
			// body = TRUE;
			body = G->TRUE_;
		}
		// if(vr_agp_shpole != '0 0 0' && !(vr_agp_flags & VR_AGP_FIXED))
	}
	t0 = qvne (G->vr_agp_shpole, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (QI (t0))
	{
		t13 = QI (!(float)((int)G->vr_agp_flags & (int)G->TRUE_));
	}
	if (t0 && QF (t13))
	{
		// if(!body)
		if (!QI (body))
		{
			// vr_agp_tq = '0 0 0';
			G->vr_agp_tq = glm::vec3 (0.0f, 0.0f, 0.0f);
			// vr_agp_elr = '0 0 0';
			G->vr_agp_elr = glm::vec3 (0.0f, 0.0f, 0.0f);
			// vr_agp_ell = '0 0 0';
			G->vr_agp_ell = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		// vr_agp_ell = vr_agp_ell + vr_agp_shpole;
		G->vr_agp_ell = G->vr_agp_ell + G->vr_agp_shpole;
		// vr_agp_flags = vr_agp_flags | VR_AGP_BODY;
		G->vr_agp_flags = (float)((int)G->vr_agp_flags | (int)qk::VR_AGP_BODY);
		// body = TRUE;
		body = G->TRUE_;
	}
	// vr_agp_shpole = '0 0 0';
	G->vr_agp_shpole = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(vlen(vr_agp_elr) > 1) { vr_agp_elr = normalize(vr_agp_elr); }
	t0 = qbi::vlen (G->vr_agp_elr) > 1.0f;
	if (QI (t0))
	{
		G->vr_agp_elr = qbi::normalize (G->vr_agp_elr);
	}
	// if(vlen(vr_agp_ell) > 1) { vr_agp_ell = normalize(vr_agp_ell); }
	t0 = qbi::vlen (G->vr_agp_ell) > 1.0f;
	if (QI (t0))
	{
		G->vr_agp_ell = qbi::normalize (G->vr_agp_ell);
	}
	// if(vr_agk_on)
	if (G->vr_agk_on != 0.0f)
	{
		// VR_AGP_Body(g);
		qc::VR_AGP_Body (g_);
		// if(!reaching)
		if (!QI (reaching))
		{
			// posL = posL + vr_agk_rp;
			posL = posL + G->vr_agk_rp;
		}
		// vr_agp_v = vr_agp_v + vr_agk_rp;
		G->vr_agp_v = G->vr_agp_v + G->vr_agk_rp;
		// if(vlen(vr_agk_rr) > 0.01)
		t0 = qbi::vlen (G->vr_agk_rr) > 0.00999999978f;
		if (QI (t0))
		{
			// vector kax = normalize(VR_AGP_ToWorld(vr_agk_rr));
			kax = qbi::normalize (qc::VR_AGP_ToWorld (G->vr_agk_rr));
			// vr_agp_fw = VR_AG_Rotate(vr_agp_fw, kax, vlen(vr_agk_rr));
			G->vr_agp_fw = qc::VR_AG_Rotate (G->vr_agp_fw, kax, qbi::vlen (G->vr_agk_rr));
			// vr_agp_up = VR_AG_Rotate(vr_agp_up, kax, vlen(vr_agk_rr));
			G->vr_agp_up = qc::VR_AG_Rotate (G->vr_agp_up, kax, qbi::vlen (G->vr_agk_rr));
		}
		// if(vr_agp_flags & VR_AGP_LEFT)
		if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFT) != 0.0f)
		{
			// if(vr_agp_polel && g.vr_ag_took_at <= 0)
			t0 = G->vr_agp_polel != 0.0f;
			if (QI (t0))
			{
				t0 = E (g_)->vr_ag_took_at <= 0.0f;
			}
			if (G->vr_agp_polel && t0)
			{
				// vector shaft = VR_AGP_ToWorld(vr_agp_vl - (vr_agp_v - vr_agk_rp));
				shaft = qc::VR_AGP_ToWorld (G->vr_agp_vl - (G->vr_agp_v - G->vr_agk_rp));
				// if(vlen(vr_agk_rr) > 0.01)
				t0 = qbi::vlen (G->vr_agk_rr) > 0.00999999978f;
				if (QI (t0))
				{
					// shaft = VR_AG_Rotate(shaft, normalize(VR_AGP_ToWorld(vr_agk_rr)), vlen(vr_agk_rr));
					v0 = qbi::normalize (qc::VR_AGP_ToWorld (G->vr_agk_rr));
					shaft = qc::VR_AG_Rotate (shaft, v0, qbi::vlen (G->vr_agk_rr));
				}
				// vr_agp_vl = vr_agp_v + VR_AGP_ToLocal(shaft);
				QSETV (OFS_RETURN, qc::VR_AGP_ToLocal (shaft));
				G->vr_agp_vl = G->vr_agp_v + QV (OFS_RETURN);
			}
			// vr_agp_vl = vr_agp_vl + vr_agk_lp;
			G->vr_agp_vl = G->vr_agp_vl + G->vr_agk_lp;
		}
		// if((vr_agp_flags & VR_AGP_LEFTWPN) && vlen(vr_agk_lr) > 0.01)
		t0 = (float)((int)G->vr_agp_flags & (int)G->FL_CLIENT_);
		t13 = QI (t0 != 0.0f);
		if (t13)
		{
			t13 = QI (qbi::vlen (G->vr_agk_lr) > 0.00999999978f);
		}
		if (t0 && QF (t13))
		{
			// vector kaxl = normalize(VR_AGP_ToWorld(vr_agk_lr));
			kaxl = qbi::normalize (qc::VR_AGP_ToWorld (G->vr_agk_lr));
			// vr_agp_fwl = VR_AG_Rotate(vr_agp_fwl, kaxl, vlen(vr_agk_lr));
			G->vr_agp_fwl = qc::VR_AG_Rotate (G->vr_agp_fwl, kaxl, qbi::vlen (G->vr_agk_lr));
			// vr_agp_upl = VR_AG_Rotate(vr_agp_upl, kaxl, vlen(vr_agk_lr));
			G->vr_agp_upl = qc::VR_AG_Rotate (G->vr_agp_upl, kaxl, qbi::vlen (G->vr_agk_lr));
		}
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 2)
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f;
	if (QI (t0))
	{
		// dprint(sprintf("agpose %s act %g kind %g s %.3f wr %.2f grip %v", p ? p.netname : "fists", g.vr_ag_act,
		if (p)
		{
			ternary_77603 = E (p)->netname.id ();
		}
		else
		{
			ternary_77603 = qstr::fists.id ();
			// g.vr_ag_act_kind, time - g.vr_ag_act_at, vr_agp_wr, posL)); // (sprintf: 7 arguments at most)
		}
		bi::dprint (bi::sprintf (qstr::agpose_s_act_g_kind_g,
		                         ternary_77603,
		                         E (g_)->vr_ag_act,
		                         E (g_)->vr_ag_act_kind,
		                         G->time - E (g_)->vr_ag_act_at,
		                         G->vr_agp_wr,
		                         posL));
		// dprint(sprintf(" fw %v up %v torso %v wind %.2f follow %.2f\n", VR_AGP_ToLocal(vr_agp_fw), VR_AGP_ToLocal(vr_agp_up),
		v0 = qc::VR_AGP_ToLocal (G->vr_agp_fw);
		// vr_agp_tq, body ? vr_agp_ww : 0, body ? vr_agp_wf : 0));
		v1 = qc::VR_AGP_ToLocal (G->vr_agp_up);
		if (body != 0.0f)
		{
			ternary_77604 = G->vr_agp_ww;
		}
		else
		{
			ternary_77604 = 0.0f;
		}
		if (body != 0.0f)
		{
			ternary_77605 = G->vr_agp_wf;
		}
		else
		{
			ternary_77605 = 0.0f;
		}
		bi::dprint (bi::sprintf (qstr::fw_v_up_v_torso_v, v0, v1, G->vr_agp_tq, ternary_77604, ternary_77605));
	}
	// if(p)
	if (p)
	{
		// vector a = VR_AxeStick_Angles(vr_agp_fw, vr_agp_up);
		a = qc::VR_AxeStick_Angles (G->vr_agp_fw, G->vr_agp_up);
		// p.v_angle = a;
		p.set (&qfields::v_angle, a);
		// p.angles = a;
		p.set (&qfields::angles, a);
		// p.angles_x = -a_x; // (a model's pitch)
		QSETF (p, fld::angles, 663616, 0.0f - a.x);
		// p.vr_ag_pfw = vr_agp_fw; // (a ragdoll's weapon rides its limb from here: VR_AG_RagProp)
		p.set (&qfields::vr_ag_pfw, G->vr_agp_fw);
		// p.vr_ag_pup = vr_agp_up;
		p.set (&qfields::vr_ag_pup, G->vr_agp_up);
		// setorigin(p, g.origin + VR_AGP_ToWorld(posL));
		v0 = E (g_)->origin;
		v0 = v0 + qc::VR_AGP_ToWorld (posL);
		bi::setorigin (p, v0);
		// vector meet = reaching ? '0 0 0' : VR_AGPar_Meet(g, p);
		if (reaching != 0.0f)
		{
			ternary_77612 = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		else
		{
			ternary_77612 = qc::VR_AGPar_Meet (g_, p);
		}
		meet = ternary_77612;
		// if(meet != '0 0 0')
		if (qvne (meet, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// VR_AM_Row(g.vr_ag_kind);
			qc::VR_AM_Row (E (g_)->vr_ag_kind);
			// vector sh = vr_am_sh_r + moved;
			sh = G->vr_am_sh_r + moved;
			// float reach = max(most, vlen(posL - sh));
			reach = qbi::max_ (most, qbi::vlen (posL - sh));
			// vector met = posL + meet;
			met = posL + meet;
			// if(vlen(met - sh) > reach)
			t0 = qbi::vlen (met - sh) > reach;
			if (QI (t0))
			{
				// met = sh + normalize(met - sh) * reach;
				v0 = qbi::normalize (met - sh) * reach;
				met = sh + v0;
			}
			// meet = met - posL;
			meet = met - posL;
			// posL = met;
			posL = met;
			// vr_agp_v = vr_agp_v + meet;
			G->vr_agp_v = G->vr_agp_v + meet;
			// VR_AGP_Body(g);
			qc::VR_AGP_Body (g_);
			// setorigin(p, g.origin + VR_AGP_ToWorld(posL));
			v0 = E (g_)->origin;
			v0 = v0 + qc::VR_AGP_ToWorld (posL);
			bi::setorigin (p, v0);
		}
		// if(vr_agp_flags & VR_AGP_LEFTWPN)
		if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFTWPN) != 0.0f)
		{
			// vector al = VR_AxeStick_Angles(vr_agp_fwl, vr_agp_upl);
			al_77622 = qc::VR_AxeStick_Angles (G->vr_agp_fwl, G->vr_agp_upl);
			// pL.v_angle = al;
			Ent (pL).set (&qfields::v_angle, al_77622);
			// pL.angles = al;
			Ent (pL).set (&qfields::angles, al_77622);
			// pL.angles_x = -al_x;
			QSETF (pL, fld::angles, 663682, 0.0f - al_77622.x);
			// pL.vr_ag_pfw = vr_agp_fwl;
			Ent (pL).set (&qfields::vr_ag_pfw, G->vr_agp_fwl);
			// pL.vr_ag_pup = vr_agp_upl;
			Ent (pL).set (&qfields::vr_ag_pup, G->vr_agp_upl);
			// setorigin(pL, g.origin + VR_AGP_ToWorld(handL * vr_agp_wl + vr_agp_vl)); // (wl: vr_agarms' anchor; 0 before)
			v0 = E (g_)->origin;
			v0 = v0 + qc::VR_AGP_ToWorld ((handL * G->vr_agp_wl) + G->vr_agp_vl);
			bi::setorigin (Ent (pL), v0);
		}
		// if(p.weapon == WID_CHAINSAW && !vr_agp_quiet)
		if ((E (p)->weapon == 14.0f) && (!G->vr_agp_quiet))
		{
			// VR_AGP_Saw(g, p);
			qc::VR_AGP_Saw (g_, p);
			// VR_AGP_Body(g);
			qc::VR_AGP_Body (g_);
		}
		// vr_agk_on = FALSE; // (another's blow, later, unmoved)
	}
	G->vr_agk_on = G->cVR_OffHand;
	// vector shturn = vr_agp_shturn;
	shturn = G->vr_agp_shturn;
	// vr_agp_shturn = '0 0 0'; // (VR_AGP_Shield's, this pose's only)
	G->vr_agp_shturn = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float shstretch = vr_agp_shstretch;
	shstretch = G->vr_agp_shstretch;
	// vr_agp_shstretch = 0;
	G->vr_agp_shstretch = 0.0f;
	// if(vr_agp_quiet)
	if (G->vr_agp_quiet != 0.0f)
	{
		// return;
		return;
	}
	// float offFl = 0;
	offFl = 0.0f;
	// if(p && vr_agk_gun && !reaching && !(vr_agp_flags & (VR_AGP_LEFT | VR_AGP_LEFTWPN)))
	t13 = QI (!reaching);
	t0 = (p.bits () && G->vr_agk_gun) && QF (t13);
	if (QI (t0))
	{
		t13 = QI (!(float)((int)G->vr_agp_flags & (int)10.0f));
	}
	if (t0 && QF (t13))
	{
		// if(vlen(vr_agk_gp) > 0.001 || vlen(vr_agk_gr) > 0.01)
		t0 = qbi::vlen (G->vr_agk_gp) > 0.00100000005f;
		if (!QI (t0))
		{
			t13 = QI (qbi::vlen (G->vr_agk_gr) > 0.00999999978f);
		}
		if (t0 || QF (t13))
		{
			// offFl = offFl | 4;
			offFl = (float)((int)offFl | (int)4.0f);
		}
		// if(vlen(vr_agk_lp) > 0.001 || vlen(vr_agk_lr) > 0.01)
		t0 = qbi::vlen (G->vr_agk_lp) > 0.00100000005f;
		if (!QI (t0))
		{
			t13 = QI (qbi::vlen (G->vr_agk_lr) > 0.00999999978f);
		}
		if (t0 || QF (t13))
		{
			// offFl = offFl | 8;
			offFl = (float)((int)offFl | (int)8.0f);
		}
		// if(!pL && vr_agk_mode == VR_AGK_OFF_GUN)
		if (QCPP_ENOT (pL) && (G->vr_agk_mode == 1.0f))
		{
			// offFl = offFl | 32;
			offFl = (float)((int)offFl | (int)32.0f);
		}
		// else if(!reaching && (vr_agp_flags & VR_AGP_LEFT) && !(vr_agp_flags & VR_AGP_LEFTWPN) && vlen(shturn) > 0.01)
	}
	else
	{
		t13 = QI ((float)((int)G->vr_agp_flags & (int)G->VR_ATT_DAGGER_));
		t0 = (!reaching) && QF (t13);
		if (QI (t0))
		{
			t13 = QI (!(float)((int)G->vr_agp_flags & (int)G->FL_CLIENT_));
		}
		t0 = t0 && QF (t13);
		if (QI (t0))
		{
			t13 = QI (qbi::vlen (shturn) > 0.00999999978f);
		}
		if (t0 && QF (t13))
		{
			// vr_agk_lp = '0 0 0';
			G->vr_agk_lp = glm::vec3 (0.0f, 0.0f, 0.0f);
			// vr_agk_lr = shturn;
			G->vr_agk_lr = shturn;
			// offFl = offFl | 8;
			offFl = (float)((int)offFl | (int)8.0f);
		}
		// float stf = max(1, vr_agk_stretch);
	}
	stf = qbi::max_ (1.0f, G->vr_agk_stretch);
	// stf = min(stf + shstretch, max(stf, 1.5));
	t0 = stf + shstretch;
	stf = qbi::min_ (t0, qbi::max_ (stf, 1.5f));
	// float stretchB = rint(min(255, max(0, (stf - 1) * 500)));
	stretchB = qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, (stf - 1.0f) * 500.0f)));
	// if(stretchB > 0 && !reaching)
	if ((stretchB > 0.0f) && (!reaching))
	{
		// offFl = offFl | 16;
		offFl = (float)((int)offFl | (int)16.0f);
	}
	// float sendFl = vr_agp_flags;
	sendFl = G->vr_agp_flags;
	// if(offFl)
	if (offFl != 0.0f)
	{
		// offFl = offFl | ((vr_agp_flags & VR_AGP_FREE) ? 1 : 0) | ((vr_agp_flags & VR_AGP_TWO) ? 2 : 0);
		if ((float)((int)G->vr_agp_flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			ternary_77633 = 1.0f;
		}
		else
		{
			ternary_77633 = 0.0f;
		}
		t0 = (float)((int)offFl | (int)ternary_77633);
		if ((float)((int)G->vr_agp_flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			ternary_77634 = 2.0f;
		}
		else
		{
			ternary_77634 = 0.0f;
		}
		offFl = (float)((int)t0 | (int)ternary_77634);
		// sendFl = sendFl | VR_AGP_FREE | VR_AGP_TWO;
		sendFl = (float)((int)(float)((int)sendFl | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) |
		                 (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	// float takeB = 0;
	takeB = 0.0f;
	// if(body)
	if (body != 0.0f)
	{
		// vr_agp_waist = VR_AM_Fit(g, VR_AGP_WAIST); // (the waist they were turned about)
		G->vr_agp_waist = qc::VR_AM_Fit (g_, G->VR_AGP_WAIST_);
		// if(vr_agp_flags & VR_AGP_FIXED)
		if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_FIXED) != 0.0f)
		{
			// takeB = rint(min(1, max(0, takeW)) * 127) + (pL ? 128 : 0);
			t0 = qbi::rint (qbi::min_ (1.0f, qbi::max_ (0.0f, takeW)) * 127.0f);
			if (pL)
			{
				ternary_77636 = 128.0f;
			}
			else
			{
				ternary_77636 = 0.0f;
			}
			takeB = t0 + ternary_77636;
		}
		// if(agposesend(g, reaching ? world : p, pL, sendFl + offFl * 256 + (body ? 65536 : 0), stretchB + takeB * 256, gx, gy, gz))
	}
	if (reaching != 0.0f)
	{
		ternary_77637 = G->world.ofs ();
	}
	else
	{
		ternary_77637 = p.ofs ();
	}
	t0 = sendFl + (offFl * 256.0f);
	if (body != 0.0f)
	{
		ternary_77638 = 65536.0f;
	}
	else
	{
		ternary_77638 = 0.0f;
	}
	t0 = bi::agposesend (g_, Ent (ternary_77637), Ent (pL), t0 + ternary_77638, stretchB + (takeB * 256.0f), gx, gy, gz) !=
	     0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// WriteByte(MSG_BROADCAST, 39); // svc_quakevr
	qc::WriteByte (G->cVR_OffHand, 39.0f);
	// WriteByte(MSG_BROADCAST, 36); // QVR_SVC_ARMPOSE
	qc::WriteByte (G->cVR_OffHand, 36.0f);
	// WriteEntity(MSG_BROADCAST, g);
	qc::WriteEntity (G->cVR_OffHand, g_);
	// WriteEntity(MSG_BROADCAST, reaching ? world : p);
	if (reaching != 0.0f)
	{
		ternary_77639 = G->world.ofs ();
	}
	else
	{
		ternary_77639 = p.ofs ();
	}
	qc::WriteEntity (G->cVR_OffHand, Ent (ternary_77639));
	// WriteByte(MSG_BROADCAST, sendFl);
	qc::WriteByte (G->cVR_OffHand, sendFl);
	// WriteByte(MSG_BROADCAST, rint(min(1, max(0, vr_agp_wr)) * 255));
	F (OFS_RETURN) = qbi::max_ (0.0f, G->vr_agp_wr);
	F (OFS_RETURN) = qbi::rint (qbi::min_ (1.0f, F (OFS_RETURN)) * 255.0f);
	qc::WriteByte (G->cVR_OffHand, F (OFS_RETURN));
	// VR_AGP_WriteVec(vr_agp_v);
	qc::VR_AGP_WriteShorts (G->vr_agp_v, 64.0f); // (meleesmooth: sixty-fourths, not WriteCoord's eighths)
	// VR_AGP_WriteDir(VR_AGP_ToLocal(vr_agp_fw));
	qc::VR_AGP_WriteDir (qc::VR_AGP_ToLocal (G->vr_agp_fw));
	// VR_AGP_WriteDir(VR_AGP_ToLocal(vr_agp_up));
	qc::VR_AGP_WriteDir (qc::VR_AGP_ToLocal (G->vr_agp_up));
	// f_x = vr_agp_fw * gx; f_y = vr_agp_fw * gy; f_z = vr_agp_fw * gz;
	f.x = qdot (G->vr_agp_fw, gx);
	f.y = qdot (G->vr_agp_fw, gy);
	f.z = qdot (G->vr_agp_fw, gz);
	// VR_AGP_WriteDir(f);
	qc::VR_AGP_WriteDir (f);
	// f_x = vr_agp_up * gx; f_y = vr_agp_up * gy; f_z = vr_agp_up * gz;
	f.x = qdot (G->vr_agp_up, gx);
	f.y = qdot (G->vr_agp_up, gy);
	f.z = qdot (G->vr_agp_up, gz);
	// VR_AGP_WriteDir(f);
	qc::VR_AGP_WriteDir (f);
	// WriteByte(MSG_BROADCAST, rint(min(1, max(0, vr_agp_wo)) * 255));
	F (OFS_RETURN) = qbi::max_ (0.0f, G->vr_agp_wo);
	F (OFS_RETURN) = qbi::rint (qbi::min_ (1.0f, F (OFS_RETURN)) * 255.0f);
	qc::WriteByte (G->cVR_OffHand, F (OFS_RETURN));
	// WriteByte(MSG_BROADCAST, rint(min(1, max(0, vr_agp_wl)) * 255));
	F (OFS_RETURN) = qbi::max_ (0.0f, G->vr_agp_wl);
	F (OFS_RETURN) = qbi::rint (qbi::min_ (1.0f, F (OFS_RETURN)) * 255.0f);
	qc::WriteByte (G->cVR_OffHand, F (OFS_RETURN));
	// VR_AGP_WriteVec(vr_agp_vl);
	qc::VR_AGP_WriteShorts (G->vr_agp_vl, 64.0f);
	// if(vr_agp_flags & VR_AGP_LEFTWPN)
	if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_LEFTWPN) != 0.0f)
	{
		// WriteEntity(MSG_BROADCAST, pL);
		qc::WriteEntity (G->cVR_OffHand, Ent (pL));
		// VR_AGP_WriteDir(VR_AGP_ToLocal(vr_agp_fwl));
		qc::VR_AGP_WriteDir (qc::VR_AGP_ToLocal (G->vr_agp_fwl));
		// VR_AGP_WriteDir(VR_AGP_ToLocal(vr_agp_upl));
		qc::VR_AGP_WriteDir (qc::VR_AGP_ToLocal (G->vr_agp_upl));
	}
	// if(body)
	if (body != 0.0f)
	{
		// WriteShort(MSG_BROADCAST, rint(vr_agp_tq_x * 100));
		qc::WriteShort (G->cVR_OffHand, qbi::rint (G->vr_agp_tq.x * 100.0f));
		// WriteShort(MSG_BROADCAST, rint(vr_agp_tq_y * 100));
		qc::WriteShort (G->cVR_OffHand, qbi::rint (G->vr_agp_tq.y * 100.0f));
		// WriteShort(MSG_BROADCAST, rint(vr_agp_tq_z * 100));
		qc::WriteShort (G->cVR_OffHand, qbi::rint (G->vr_agp_tq.z * 100.0f));
		// VR_AGP_WriteDir(vr_agp_elr);
		qc::VR_AGP_WriteDir (G->vr_agp_elr);
		// VR_AGP_WriteDir(vr_agp_ell);
		qc::VR_AGP_WriteDir (G->vr_agp_ell);
		// VR_AGP_WriteVec(vr_agp_waist); // (the waist they were turned about)
		qc::VR_AGP_WriteVec (G->vr_agp_waist);
		// if(vr_agp_flags & VR_AGP_FIXED)
		if ((float)((int)G->vr_agp_flags & (int)qk::VR_AGP_FIXED) != 0.0f)
		{
			// WriteByte(MSG_BROADCAST, takeB);
			qc::WriteByte (G->cVR_OffHand, takeB);
		}
		// if(offFl)
	}
	if (offFl != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, offFl);
		qc::WriteByte (G->cVR_OffHand, offFl);
		// if(offFl & 4)
		if ((float)((int)offFl & (int)4.0f) != 0.0f)
		{
			// VR_AGP_WriteShorts(vr_agk_gp, 100);
			qc::VR_AGP_WriteShorts (G->vr_agk_gp, 100.0f);
			// VR_AGP_WriteShorts(vr_agk_gr, 10);
			qc::VR_AGP_WriteShorts (G->vr_agk_gr, 10.0f);
		}
		// if(offFl & 8)
		if ((float)((int)offFl & (int)8.0f) != 0.0f)
		{
			// VR_AGP_WriteShorts(vr_agk_lp, 100);
			qc::VR_AGP_WriteShorts (G->vr_agk_lp, 100.0f);
			// VR_AGP_WriteShorts(vr_agk_lr, 10);
			qc::VR_AGP_WriteShorts (G->vr_agk_lr, 10.0f);
		}
		// if(offFl & 16)
		if ((float)((int)offFl & (int)16.0f) != 0.0f)
		{
			// WriteByte(MSG_BROADCAST, stretchB); // [16: byte (the IK stretch - 1) x 500]
			qc::WriteByte (G->cVR_OffHand, stretchB);
		}
		// };
	}
}

// vr_armedgrunt_pose.qc:2997
void VR_AGP_PoserThink ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: VR_AGP_PoserThink");
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_PoserThink);
	float keepFt, t0;
	int t1 = I (87048); // (read before written on a path: the VM's slot)
	int g_;
	// entity g = self.owner;
	g_ = E (G->self)->owner.ofs ();
	// if(!g || g.vr_ag_poser != self || !g.vr_ag || g.health <= 0 || g.modelindex == 0)
	t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->vr_ag_poser != G->self);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!E (g_)->vr_ag);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->health <= 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->modelindex == 0.0f);
	}
	if (t0 || QF (t1))
	{
		// if(g.vr_ag_poser == self) { g.vr_ag_poser = world; }
		if (E (g_)->vr_ag_poser == G->self)
		{
			Ent (g_).set (&qfields::vr_ag_poser, G->world);
		}
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// if(g.vr_ag_prop || g.vr_knockdown)
	if (E (g_)->vr_ag_prop.bits () || E (g_)->vr_knockdown)
	{
		// return;
		return;
	}
	// if(VR_AGP_Lod(g, VR_AG_Still(g)))
	F (OFS_RETURN) = qc::VR_AG_Still (Ent (g_));
	t0 = qc::VR_AGP_Lod (Ent (g_), F (OFS_RETURN)) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(vr_agp_lod_dt > frametime)
	if (G->vr_agp_lod_dt > G->frametime)
	{
		// float keepFt = frametime;
		keepFt = G->frametime;
		// frametime = vr_agp_lod_dt;
		G->frametime = G->vr_agp_lod_dt;
		// VR_AGP_Pose(g, world);
		qc::VR_AGP_Pose (Ent (g_), G->world);
		// frametime = keepFt;
		G->frametime = keepFt;
		// return;
		return;
	}
	// VR_AGP_Pose(g, world);
	qc::VR_AGP_Pose (Ent (g_), G->world);
	// };
}

// vr_armedgrunt_pose.qc:3027
void VR_AGP_Spawn (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Spawn);
	int e;
	// if(g.vr_ag_poser)
	if (E (g_)->vr_ag_poser)
	{
		// return;
		return;
	}
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = "vr_ag_poser";
	Ent (e).set (&qfields::classname, qstr::vr_ag_poser);
	// e.owner = g;
	Ent (e).set (&qfields::owner, g_);
	// e.think = VR_AGP_PoserThink;
	Ent (e).set (&qfields::think, G->VR_AGP_PoserThink);
	// e.nextthink = time;
	Ent (e).set (&qfields::nextthink, G->time);
	// g.vr_ag_poser = e;
	g_.set (&qfields::vr_ag_poser, Ent (e));
	// };
}

// vr_armedgrunt_pose.qc:3045
void vr_agp_act ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_agp_act);
	// void() vr_agp_act = [0, vr_agp_act] { VR_AGP_Frame(); };
	game::self ().state (0.0f, G->vr_agp_act);
	qc::VR_AGP_Frame ();
}

// vr_armedgrunt_pose.qc:3048
void VR_AGP_Begin (float act)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Begin);
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	float last, r, kind, ternary, ternary_77504, ternary_77505, ternary_77506, wasLeft, ternary_77508, ternary_77509,
	    ternary_77510, ternary_77511, k2, hand, ternary_77514, ternary_77515, blade;
	int w, ternary_77518, t0;
	// float last = self.vr_ag_act_kind;
	last = E (G->self)->vr_ag_act_kind;
	// self.vr_ag_act = act;
	game::self ().set (&qfields::vr_ag_act, act);
	// self.vr_ag_act_cast = 0;
	game::self ().set (&qfields::vr_ag_act_cast, 0.0f);
	// if(act == VR_AGP_PUNCH)
	if (act == qk::VR_AGP_PUNCH)
	{
		// float r = random();
		r = qbi::random ();
		// float kind = r < 0.3 ? 0 : r < 0.55 ? 1 : r < 0.72 ? 2 : r < 0.9 ? 3 : 4;
		if (r < 0.300000012f)
		{
			ternary = 0.0f;
		}
		else
		{
			if (r < 0.550000012f)
			{
				ternary_77504 = 1.0f;
			}
			else
			{
				if (r < 0.720000029f)
				{
					ternary_77505 = 2.0f;
				}
				else
				{
					if (r < 0.899999976f)
					{
						ternary_77506 = 3.0f;
					}
					else
					{
						ternary_77506 = 4.0f;
					}
					ternary_77505 = ternary_77506;
				}
				ternary_77504 = ternary_77505;
			}
			ternary = ternary_77504;
		}
		kind = ternary;
		// if(self.vr_ag_act_combo > 0)
		if (E (G->self)->vr_ag_act_combo > 0.0f)
		{
			// float wasLeft = last == 0 || last == 2;
			wasLeft = (last == 0.0f) || (last == 2.0f);
			// kind = wasLeft ? (random() < 0.6 ? 1 : (random() < 0.5 ? 3 : 4)) : (random() < 0.6 ? 0 : 2);
			if (wasLeft != 0.0f)
			{
				t0 = QI (qbi::random () < 0.600000024f);
				if (t0)
				{
					ternary_77508 = 1.0f;
				}
				else
				{
					t0 = QI (qbi::random () < 0.5f);
					if (t0)
					{
						ternary_77509 = 3.0f;
					}
					else
					{
						ternary_77509 = 4.0f;
					}
					ternary_77508 = ternary_77509;
				}
				ternary_77510 = ternary_77508;
			}
			else
			{
				t0 = QI (qbi::random () < 0.600000024f);
				if (t0)
				{
					ternary_77511 = 0.0f;
				}
				else
				{
					ternary_77511 = 2.0f;
				}
				ternary_77510 = ternary_77511;
			}
			kind = ternary_77510;
		}
		// self.vr_ag_act_kind = kind;
		game::self ().set (&qfields::vr_ag_act_kind, kind);
		// else if(act == VR_AGP_SWING)
	}
	else if (act == G->VR_ATT_DAGGER_)
	{
		// float k2 = floor(random() * 4);
		k2 = qbi::floor (qbi::random () * 4.0f);
		// if(k2 == last) { k2 = (k2 + 1 + floor(random() * 3)) & 3; }
		if (k2 == last)
		{
			t0 = QI (k2 + 1.0f);
			t0 = QI (QF (t0) + qbi::floor (qbi::random () * 3.0f));
			k2 = (float)((int)QF (t0) & (int)3.0f);
		}
		// self.vr_ag_act_kind = min(3, k2);
		game::self ().set (&qfields::vr_ag_act_kind, qbi::min_ (3.0f, k2));
		// float hand = 0;
		hand = 0.0f;
		// if(self.vr_ag_prop2 && VR_AG_Class(self.vr_ag_wid2) != VR_AG_CLASS_MELEE)
		t0 = E (G->self)->vr_ag_prop2.ofs ();
		if (t0)
		{
			t1 = qc::VR_AG_Class (E (G->self)->vr_ag_wid2) != 1.0f;
		}
		if (QF (t0) && t1)
		{
			// hand = self.vr_ag_prop.vr_ag_left ? 1 : 0; // (a gun and an axe: the blade's hand alone)
			if (E (E (G->self)->vr_ag_prop)->vr_ag_left != 0.0f)
			{
				ternary_77514 = 1.0f;
			}
			else
			{
				ternary_77514 = 0.0f;
			}
			hand = ternary_77514;
			// else if(self.vr_ag_prop2)
		}
		else if (E (G->self)->vr_ag_prop2)
		{
			// hand = self.vr_ag_act_hand == 0 ? 1 : 0;
			const bool blade = qc::VR_AGP_SawsBlade (game::self ()); // (a saw is no blade to swing: the left one's)
			if (blade || E (G->self)->vr_ag_act_hand == 0.0f)
			{
				ternary_77515 = 1.0f;
			}
			else
			{
				ternary_77515 = 0.0f;
			}
			hand = ternary_77515;
			// if(random() < 0.25)
			t0 = QI (!blade && qbi::random () < 0.25f);
			if (t0)
			{
				// hand = 2;
				hand = 2.0f;
			}
			// self.vr_ag_act_hand = hand;
		}
		game::self ().set (&qfields::vr_ag_act_hand, hand);
		// else
		// self.vr_ag_act_kind = 0;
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
		// self.vr_ag_act_at = time;
	}
	game::self ().set (&qfields::vr_ag_act_at, G->time);
	// self.vr_ag_act_speed = min(1, max(0.1, cvar_hget(cvarh_vr_agrunt_melee_speed))) * VR_Attr_Mult(self, VR_ATTR_ST_MELEE);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_speed);
	F (OFS_RETURN) = qbi::max_ (0.100000001f, F (OFS_RETURN));
	t0 = QI (qbi::min_ (1.0f, F (OFS_RETURN)));
	t0 = QI (QF (t0) * qc::VR_Attr_Mult (G->self, G->AID_LAVA_NAILS_));
	t1 = QF (QCPP_ADDRESS (G->self, fld::vr_ag_act_speed, 664217));
	QCPP_STOREP (QI (t1), t0);
	// self.vr_ag_act_var = random();
	F (OFS_RETURN) = qbi::random ();
	game::self ().set (&qfields::vr_ag_act_var, F (OFS_RETURN));
	// self.vr_ag_act_hit = 0;
	game::self ().set (&qfields::vr_ag_act_hit, 0.0f);
	// self.vr_ag_act_hitl = 0;
	game::self ().set (&qfields::vr_ag_act_hitl, 0.0f);
	// self.vr_ag_act_tick = time;
	game::self ().set (&qfields::vr_ag_act_tick, G->time);
	// self.vr_ag_aim = '0 0 0';
	game::self ().set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(act == VR_AGP_SWING)
	if (act == qk::VR_AGP_SWING)
	{
		// float blade = (self.vr_ag_wid == WID_SWORD) && !VR_AGP_Heavy(self.vr_ag_prop);
		t0 = QI (E (G->self)->vr_ag_wid == 13.0f);
		if (t0)
		{
			t1 = !qc::VR_AGP_Heavy (Ent (QI (E (G->self)->vr_ag_prop.bits ())));
		}
		blade = QF (t0) && t1;
		// string w = blade ? "knight/sword1.wav" : "weapons/ax1.wav";
		if (blade != 0.0f)
		{
			ternary_77518 = qstr::knight_sword1_wav.id ();
		}
		else
		{
			ternary_77518 = qstr::weapons_ax1_wav.id ();
		}
		w = ternary_77518;
		// VR_SoundVaried(self, CHAN_WEAPON, w, 1, ATTN_NORM); // (the swing's whoosh; its hit sounds are the weapon's)
		qc::VR_SoundVaried (G->self, G->TRUE_, game::Str (w), 1.0f, G->TRUE_);
	}
	// vr_agp_act();
	qc::vr_agp_act ();
	// };
}

// vr_armedgrunt_pose.qc:3108
void VR_AGP_ShoveAim (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_ShoveAim);
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	int p, t0;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// g.vr_ag_aim = '0 0 0';
	g_.set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(p && g.enemy && VR_AG_Class(p.weapon) != VR_AG_CLASS_MELEE)
	t0 = QI (QF (p) && E (g_)->enemy.bits ());
	if (t0)
	{
		t1 = qc::VR_AG_Class (E (p)->weapon) != 1.0f;
	}
	if (QF (t0) && t1)
	{
		// makevectors([0, g.angles_y, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// g.vr_ag_aim = v_forward; // (straight ahead: ai_face turns it to you)
		g_.set (&qfields::vr_ag_aim, G->v_forward);
	}
	// };
}

// vr_armedgrunt_pose.qc:3123
void VR_AGP_Shove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Shove);
	float t0;
	int ternary;
	// if(VR_AGP_Thrusts(self))
	t0 = qc::VR_AGP_Thrusts (G->self) != 0.0f;
	if (QI (t0))
	{
		// VR_AGP_Thrust(); // (a bayonet on its gun: the thrust instead, agbayonet)
		qc::VR_AGP_Thrust ();
		// return;
		return;
	}
	// self.vr_ag_act = VR_AGP_SHOVE;
	game::self ().set (&qfields::vr_ag_act, qk::VR_AGP_SHOVE);
	// self.vr_ag_act_cast = 0;
	game::self ().set (&qfields::vr_ag_act_cast, 0.0f);
	// self.vr_ag_act_kind = 0;
	game::self ().set (&qfields::vr_ag_act_kind, 0.0f);
	// self.vr_ag_act_hand = 0;
	game::self ().set (&qfields::vr_ag_act_hand, 0.0f);
	// self.vr_ag_act_at = time;
	game::self ().set (&qfields::vr_ag_act_at, G->time);
	// self.vr_ag_act_var = random();
	F (OFS_RETURN) = qbi::random ();
	game::self ().set (&qfields::vr_ag_act_var, F (OFS_RETURN));
	// self.vr_ag_act_hit = 0;
	game::self ().set (&qfields::vr_ag_act_hit, 0.0f);
	// self.vr_ag_act_hitl = 1; // (no left blow)
	game::self ().set (&qfields::vr_ag_act_hitl, 1.0f);
	// self.vr_ag_act_tick = time;
	game::self ().set (&qfields::vr_ag_act_tick, G->time);
	// self.vr_ag_demo = 0;
	game::self ().set (&qfields::vr_ag_demo, 0.0f);
	// VR_AGP_ShoveAim(self);
	qc::VR_AGP_ShoveAim (G->self);
	// VR_AG_Log(sprintf("agp: shove starts (%s)", self.vr_ag_prop ? self.vr_ag_prop.netname : "fists"));
	if (E (G->self)->vr_ag_prop)
	{
		ternary = E (E (G->self)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary = qstr::fists.id ();
	}
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::agp_shove_starts_s, ternary).bits ())));
	// vr_agp_act();
	qc::vr_agp_act ();
	// };
}

// vr_armedgrunt_pose.qc:3149
void VR_AGP_Cast ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Cast);
	int p, ternary;
	// entity p = self.vr_ag_prop;
	p = E (G->self)->vr_ag_prop.ofs ();
	// self.vr_ag_act = VR_AGP_CAST;
	game::self ().set (&qfields::vr_ag_act, qk::VR_AGP_CAST);
	// self.vr_ag_act_cast = 1;
	game::self ().set (&qfields::vr_ag_act_cast, 1.0f);
	// self.vr_ag_act_kind = 0;
	game::self ().set (&qfields::vr_ag_act_kind, 0.0f);
	// self.vr_ag_act_hand = 0;
	game::self ().set (&qfields::vr_ag_act_hand, 0.0f);
	// self.vr_ag_act_at = time;
	game::self ().set (&qfields::vr_ag_act_at, G->time);
	// self.vr_ag_act_speed = 1;
	game::self ().set (&qfields::vr_ag_act_speed, 1.0f);
	// self.vr_ag_act_var = random();
	F (OFS_RETURN) = qbi::random ();
	game::self ().set (&qfields::vr_ag_act_var, F (OFS_RETURN));
	// self.vr_ag_act_hit = 0;
	game::self ().set (&qfields::vr_ag_act_hit, 0.0f);
	// self.vr_ag_act_hitl = 1; // (no left blow)
	game::self ().set (&qfields::vr_ag_act_hitl, 1.0f);
	// self.vr_ag_act_tick = time;
	game::self ().set (&qfields::vr_ag_act_tick, G->time);
	// self.vr_ag_demo = 0;
	game::self ().set (&qfields::vr_ag_demo, 0.0f);
	// VR_AGP_ShoveAim(self); // (a gun kept at you)
	qc::VR_AGP_ShoveAim (G->self);
	// VR_AG_Log(sprintf("agp: casting (%s)", p ? p.netname : "fists"));
	if (p)
	{
		ternary = E (p)->netname.id ();
	}
	else
	{
		ternary = qstr::fists.id ();
	}
	qc::VR_AG_Log (game::Str (QI (bi::sprintf (qstr::agp_casting_s, ternary).bits ())));
	// vr_agp_act();
	qc::vr_agp_act ();
	// };
}

// vr_armedgrunt_pose.qc:3172
void VR_AGP_Thrust ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Thrust);
	// VR_AGP_Begin(VR_AGP_THRUST);
	qc::VR_AGP_Begin (qk::VR_AGP_THRUST);
	// VR_AGP_ShoveAim(self); // (its gun at you: its aimed hold under the thrust)
	qc::VR_AGP_ShoveAim (G->self);
	// VR_AG_Log(sprintf("agp: bayonet thrust starts (%s)", self.vr_ag_prop.netname));
	qc::VR_AG_Log (game::Str (
	    QI (bi::sprintf (qstr::agp_bayonet_thrust_starts_s, E (E (G->self)->vr_ag_prop)->netname.bits ()).bits ())));
	// };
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
	float t0;
	int t1 = I (87048); // (read before written on a path: the VM's slot)
	int p;
	// entity p = self.vr_ag_prop;
	p = E (G->self)->vr_ag_prop.ofs ();
	// if(VR_AGP_Thrusts(self))
	t0 = qc::VR_AGP_Thrusts (G->self) != 0.0f;
	if (QI (t0))
	{
		// VR_AGP_Thrust();
		qc::VR_AGP_Thrust ();
		// };
		return;
	}
	// else if(p && p.weapon == WID_CHAINSAW && p.weaponinst.wi_clip > 0)
	if (p)
	{
		t0 = E (p)->weapon == 14.0f;
	}
	t0 = QF (p) && t0;
	if (QI (t0))
	{
		t1 = QI (E (E (p)->weaponinst)->wi_clip > 0.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0) && qc::VR_AGP_SawsBlade (game::self ()) && qbi::random () < 0.4f)
	{
		qc::VR_AGP_Begin (qk::VR_AGP_SWING); // (the ogre's blade in its other hand has its turn)
		return;
	}
	if (QI (t0))
	{
		// VR_AGP_Begin(VR_AGP_SAW);
		qc::VR_AGP_Begin (G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// else if(p && VR_AG_Class(p.weapon) == VR_AG_CLASS_MELEE)
	if (p)
	{
		t0 = qc::VR_AG_Class (E (p)->weapon) == 1.0f;
	}
	if (QF (p) && t0)
	{
		// VR_AGP_Begin(VR_AGP_SWING);
		qc::VR_AGP_Begin (qk::VR_AGP_SWING);
		// };
		return;
	}
	// else if(!p)
	if (!p)
	{
		// self.vr_ag_act_combo = 0;
		game::self ().set (&qfields::vr_ag_act_combo, 0.0f);
		// VR_AGP_Begin(VR_AGP_PUNCH);
		qc::VR_AGP_Begin (qk::VR_AGP_PUNCH);
		// };
		return;
	}
	// vr_ag_swing1(); // (a gun's butt: the shove's frames, W_GunMelee)
	qc::vr_ag_swing1 (game::self ());
	// };
}

// vr_armedgrunt_pose.qc:3206
void VR_AGP_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Frame);
	float demo, s, sp, step, ternary, ternary_77504, keep, ternary_77506, ternary_77507, was, t1;
	int t0;
	glm::vec3 to;
	// self.vr_ag_act_tick = time;
	game::self ().set (&qfields::vr_ag_act_tick, G->time);
	// float demo = self.vr_ag_demo && !self.enemy; // (vr_agrunt_strike_demo's: at the air, standing)
	t0 = QI (E (G->self)->vr_ag_demo);
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_ENOT (E (G->self)->enemy);
	}
	demo = QF (t0) && t1;
	// if(!demo)
	if (!QI (demo))
	{
		// if(self.vr_ag_act == VR_AGP_PUNCH || self.vr_ag_act == VR_AGP_SWING || self.vr_ag_act == VR_AGP_SAW ||
		t0 = QI (E (G->self)->vr_ag_act == G->TRUE_);
		if (!t0)
		{
			t1 = E (G->self)->vr_ag_act == G->VR_ATT_DAGGER_;
		}
		t0 = QI (QF (t0) || t1);
		if (!t0)
		{
			t1 = E (G->self)->vr_ag_act == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		t0 = QI (QF (t0) || t1);
		if (!t0)
		{
			// self.vr_ag_act == VR_AGP_THRUST)
			t1 = E (G->self)->vr_ag_act == qk::VR_AGP_THRUST;
		}
		if (QF (t0) || t1)
		{
			// VR_MeleeArc_Face(); // QVR: a blow's turn after you held (vr_enemy_melee_turn: fight.qc), as other monsters'
			qc::VR_MeleeArc_Face (game::self ());
			// else
			// ai_face();
		}
		else
		{
			qc::ai_face (game::self ());
			// float s = time - self.vr_ag_act_at;
		}
	}
	s = G->time - E (G->self)->vr_ag_act_at;
	// float sp = VR_AGP_Speed(self); // (slowed: its legs' frames and its step in as slow, as far in all)
	sp = qc::VR_AGP_Speed (G->self);
	// VR_AGP_Times(self);
	qc::VR_AGP_Times (G->self);
	// self.frame = VR_AM_StandFrame(self, floor(s * sp * 10)); // (its stand frames: its legs under the arms)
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
	// if(self.vr_ag_act == VR_AGP_SHOVE || self.vr_ag_act == VR_AGP_CAST)
	t0 = QI (E (G->self)->vr_ag_act == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (!t0)
	{
		t1 = E (G->self)->vr_ag_act == G->AID_LAVA_NAILS_;
	}
	if (QF (t0) || t1)
	{
		// VR_AGP_ShoveAim(self); // (no step in: the shove and the cast are from where it stands, as the model's frames were)
		qc::VR_AGP_ShoveAim (G->self);
		// else if(s < vr_agp_tw + vr_agp_ts && !demo && !self.vr_ag_act_cast)
	}
	else
	{
		t1 = !demo;
		t0 = QI ((s < (G->vr_agp_tw + G->vr_agp_ts)) && t1);
		if (t0)
		{
			t1 = !E (G->self)->vr_ag_act_cast;
		}
		if (QF (t0) && t1)
		{
			// if(self.vr_ag_act == VR_AGP_THRUST)
			if (E (G->self)->vr_ag_act == qk::VR_AGP_THRUST)
			{
				// VR_AGP_ShoveAim(self); // (its gun kept at you under the thrust)
				qc::VR_AGP_ShoveAim (G->self);
			}
			// float step = (s < vr_agp_tw ? 1 : 3) * sp;
			if (s < G->vr_agp_tw)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 3.0f;
			}
			step = ternary * sp;
			// if(self.vr_ag_act == VR_AGP_THRUST)
			if (E (G->self)->vr_ag_act == qk::VR_AGP_THRUST)
			{
				// step = cvar_hget(s < vr_agp_tw ? cvarh_vr_agrunt_thrust_step_draw : cvarh_vr_agrunt_thrust_step_drive) * sp;
				if (s < G->vr_agp_tw)
				{
					ternary_77504 = G->cvarh_vr_agrunt_thrust_step_draw;
				}
				else
				{
					ternary_77504 = G->cvarh_vr_agrunt_thrust_step_drive;
				}
				step = qbi::cvar_hget (ternary_77504) * sp;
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
			// float keep = self.vr_ag_act == VR_AGP_SWING ? VR_AG_MeleeStandoff(self) :
			if (E (G->self)->vr_ag_act == qk::VR_AGP_SWING)
			{
				t0 = QI (qc::VR_AG_MeleeStandoff (G->self));
				ternary_77506 = QF (t0);
				// self.vr_ag_act == VR_AGP_THRUST ? cvar_hget(cvarh_vr_agrunt_thrust_keep) : 0;
			}
			else
			{
				if (E (G->self)->vr_ag_act == G->QVR_HS_RIGHT_HIP_HOLSTER_)
				{
					t0 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_thrust_keep));
					ternary_77507 = QF (t0);
				}
				else
				{
					ternary_77507 = 0.0f;
				}
				ternary_77506 = ternary_77507;
			}
			keep = ternary_77506;
			// if(keep > 0)
			if (keep > 0.0f)
			{
				// vector to = VR_AI_Origin(self.enemy) - self.origin;
				QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
				to = QV (OFS_RETURN) - E (G->self)->origin;
				// to_z = 0;
				to.z = 0.0f;
				// step = min(step, vlen(to) - keep);
				t0 = QI (qbi::vlen (to) - keep);
				step = qbi::min_ (step, QF (t0));
			}
			// if(step > 0.25)
			if (step > 0.25f)
			{
				// ai_charge(step);
				qc::ai_charge (game::self (), step);
			}
			// if(s < VR_AGP_Length(self) || !self.vr_ag_act)
		}
	}
	t0 = QI (s < qc::VR_AGP_Length (G->self));
	if (!t0)
	{
		t1 = !E (G->self)->vr_ag_act;
	}
	if (QF (t0) || t1)
	{
		// if(self.vr_ag_act)
		if (E (G->self)->vr_ag_act != 0.0f)
		{
			// return;
			return;
		}
		// float was = self.vr_ag_act;
	}
	was = E (G->self)->vr_ag_act;
	// self.vr_ag_act = 0;
	game::self ().set (&qfields::vr_ag_act, 0.0f);
	// if(self.vr_ag_act_cast)
	if (E (G->self)->vr_ag_act_cast != 0.0f)
	{
		// was = -1; // (a cast: no follow-up)
		was = -1.0f;
	}
	// self.vr_ag_act_cast = 0;
	game::self ().set (&qfields::vr_ag_act_cast, 0.0f);
	// if(was == VR_AGP_PUNCH && self.enemy && self.enemy.health > 0 && self.vr_ag_act_combo < 2 && random() < 0.55 &&
	t1 = E (G->self)->enemy.bits ();
	t0 = QI ((was == G->TRUE_) && t1);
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
		// self.vr_ag_act_combo = self.vr_ag_act_combo + 1;
		game::self ().set (&qfields::vr_ag_act_combo, E (G->self)->vr_ag_act_combo + 1.0f);
		// VR_AGP_Begin(VR_AGP_PUNCH);
		qc::VR_AGP_Begin (qk::VR_AGP_PUNCH);
		// return;
		return;
	}
	// if(was == VR_AGP_SWING && self.vr_ag_prop2 && self.vr_ag_act_hand != 2 && self.enemy && self.enemy.health > 0 &&
	t1 = E (G->self)->vr_ag_prop2.bits ();
	t0 = QI ((was == G->VR_ATT_DAGGER_) && t1);
	if (t0)
	{
		t1 = E (G->self)->vr_ag_act_hand != 2.0f;
	}
	t0 = QI (QF (t0) && t1);
	t1 = E (G->self)->enemy.bits ();
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (E (G->self)->enemy)->health > 0.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		// random() < 0.45 && vlen(VR_AI_Origin(self.enemy) - self.origin) < VR_AG_MeleeStart(self))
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
		// VR_AGP_Begin(VR_AGP_SWING); // (two held: the other hand follows up)
		qc::VR_AGP_Begin (qk::VR_AGP_SWING);
		// return;
		return;
	}
	// if(demo)
	if (demo != 0.0f)
	{
		// self.vr_ag_demo = 0;
		game::self ().set (&qfields::vr_ag_demo, 0.0f);
		// self.th_stand();
		QCALLD (E (G->self)->th_stand);
		// return;
		return;
	}
	// self.vr_ag_demo = 0;
	game::self ().set (&qfields::vr_ag_demo, 0.0f);
	// VR_AG_AfterAttack();
	qc::VR_AG_AfterAttack ();
	// };
}

// vr_armedgrunt_pose.qc:3294
void VR_AGP_Demo (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGP_Demo);
	float t0;
	int t1;
	// if(!cvar_hget(cvarh_vr_agrunt_strike_demo) || vr_agp_quiet || g.enemy || g.vr_ag_act || g.health <= 0 ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_strike_demo);
	t0 = (t0 || G->vr_agp_quiet) || E (g_)->enemy.bits ();
	t1 = QI (E (g_)->vr_ag_act);
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->health <= 0.0f);
	}
	t0 = t0 || QF (t1);
	// g.vr_knockdown || g.vr_ag_took_at > 0 || (c != VR_AG_CLASS_FISTS && c != VR_AG_CLASS_MELEE))
	t1 = QI (E (g_)->vr_knockdown);
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->vr_ag_took_at > 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI ((c != 0.0f) && (c != 1.0f));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// if(g.vr_ag_demo_next <= 0 || g.vr_ag_demo_next > time + 4)
	t0 = E (g_)->vr_ag_demo_next <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (E (g_)->vr_ag_demo_next > (G->time + 4.0f));
	}
	if (t0 || QF (t1))
	{
		// g.vr_ag_demo_next = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random ();
		// (2 and up: one stroke again and again, every 2.5 s of the level's clock)
		const bool shown = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_demo) >= 2.0f;
		g_.set (&qfields::vr_ag_demo_next, shown ? (qbi::floor (G->time / 2.5f) + 1.0f) * 2.5f : t0);
		// return;
		return;
	}
	// if(time < g.vr_ag_demo_next)
	if (G->time < E (g_)->vr_ag_demo_next)
	{
		// return;
		return;
	}
	// g.vr_ag_demo_next = time + 1.6 + random() * 0.8;
	t0 = G->time + 1.60000002f;
	t1 = QI (qbi::random () * 0.800000012f);
	t0 = t0 + QF (t1);
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_strike_demo) >= 2.0f)
	{
		t0 = (qbi::floor (G->time / 2.5f) + 1.0f) * 2.5f;
	}
	g_.set (&qfields::vr_ag_demo_next, t0);
	// entity oldself = self;
	// self = g;
	const SelfScope selfScope (g_);
	// self.vr_ag_demo = 1;
	game::self ().set (&qfields::vr_ag_demo, 1.0f);
	// VR_AGP_Attack();
	qc::VR_AGP_Attack ();
	// self.vr_ag_act_hit = 2; // (no blow dealt: the air, never a neighbour in the row)
	game::self ().set (&qfields::vr_ag_act_hit, 2.0f);
	// self.vr_ag_act_hitl = 1;
	game::self ().set (&qfields::vr_ag_act_hitl, 1.0f);
	// self = oldself;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGK_TugStretch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGK_TugStretch (Ent (I (OFS_PARM0)));
}
void VR_AGP_Body ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Body (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGP_ToWorld ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_ToWorld (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_ToLocal ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_ToLocal (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_Nlerp ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_Nlerp (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_Bezier ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_Bezier (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_Ease ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_Ease (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_AGP_Heavy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_Heavy (Ent (I (OFS_PARM0)));
}
void VR_AGH_Code ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGH_Code (Ent (I (OFS_PARM0)));
}
void VR_AGH_Hands ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGH_Hands (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGP_Pole ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_Pole (Ent (I (OFS_PARM0)));
}
void VR_AGP_TwoHanded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_TwoHanded (Ent (I (OFS_PARM0)));
}
void VR_AGP_Speed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_Speed (Ent (I (OFS_PARM0)));
}
void VR_AGP_Times ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Times (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGP_Length ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_Length (Ent (I (OFS_PARM0)));
}
void VR_AGP_TargetLocal ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_TargetLocal (game::self (), Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_CastShot ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_CastShot (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGP_CastSide ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_CastSide (Ent (I (OFS_PARM0)));
}
void VR_AGP_Palm ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_Palm (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_CastTick ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_CastTick ();
	QCPP_DONEG ();
}
void VR_AGP_CastVolley ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_CastVolley (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AGP_Bayonet ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_Bayonet (Ent (I (OFS_PARM0)));
}
void VR_AGP_Thrusts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_Thrusts (Ent (I (OFS_PARM0)));
}
void VR_AGP_BayonetStab ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_BayonetStab (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGP_Strike ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Strike (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AGP_Fists ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Fists (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGP_Mirror ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_Mirror (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_RightSwings ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_RightSwings (Ent (I (OFS_PARM0)));
}
void VR_AGP_SwingOneHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_SwingOneHand (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGP_PoleAim ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_PoleAim (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_Melee ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Melee (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGP_MeleeLeft ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_MeleeLeft (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGP_Saw ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Saw (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGP_Geo ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Geo (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGP_Long ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_Long (Ent (I (OFS_PARM0)));
}
void VR_AM_Anchor ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AM_Anchor (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_Arc ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_Arc (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_TurnFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_TurnFrame (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_AGP_SawHold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_SawHold (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGP_SawReach ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_SawReach (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_Orient ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Orient (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AGP_InFrame ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_InFrame (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_RunBob ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_RunBob (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_BladeHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_BladeHand (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGP_Hang ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_Hang (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_ArmsOne ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_ArmsOne (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_AGP_SecondReach ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_SecondReach (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_ArmsGun ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_ArmsGun (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_AGP_WriteDir ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_WriteDir (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGP_WriteVec ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_WriteVec (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGP_WriteShorts ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_WriteShorts (QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGP_Phase ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Phase (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGP_TorsoNow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_TorsoNow (Ent (I (OFS_PARM0)));
}
void VR_AGP_TurnDir ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_TurnDir (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGP_TurnPose ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGP_TurnPose (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AGK_Class ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGK_Class (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGK_IsGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGK_IsGun (F (OFS_PARM0));
}
void VR_AGK_Add ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_Add (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGK_Mode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGK_Mode (F (OFS_PARM0));
}
void VR_AGK_Blend ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_Blend (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGK_AddBlend ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_AddBlend (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGK_Keys ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_Keys (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGK_Query ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_Query (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGK_KeyTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGK_KeyTime (F (OFS_PARM0));
}
void VR_AGK_TellTimes ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_TellTimes (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGK_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_Hold (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGK_Release ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_Release (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGK_TargetPain ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_TargetPain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGK_TargetDie ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_TargetDie (game::self ());
	QCPP_DONEG ();
}
void VR_AGK_LiveTarget ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGK_LiveTarget ().ofs ();
}
void VR_AGK_LiveEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_LiveEnd (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGK_Live ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGK_Live (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGP_LeftBlade ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_LeftBlade (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGP_LodIdle ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_LodIdle (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGP_Lod ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGP_Lod (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGP_LodCarry ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_LodCarry (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGP_CastLands ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_CastLands (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGP_ShoveLands ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_ShoveLands (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGP_ThrustPose ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_ThrustPose (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGP_Pose ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Pose (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGP_PoseQC ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_PoseQC (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGP_PoserThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_PoserThink ();
	QCPP_DONEG ();
}
void VR_AGP_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Spawn (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void vr_agp_act ()
{
	float* const qg = qcvm->globals;
	qc::vr_agp_act ();
	QCPP_DONEG ();
}
void VR_AGP_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Begin (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGP_ShoveAim ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_ShoveAim (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGP_Shove ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Shove ();
	QCPP_DONEG ();
}
void VR_AGP_Cast ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Cast ();
	QCPP_DONEG ();
}
void VR_AGP_Thrust ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Thrust ();
	QCPP_DONEG ();
}
void VR_AGP_Attack ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Attack ();
	QCPP_DONEG ();
}
void VR_AGP_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Frame ();
	QCPP_DONEG ();
}
void VR_AGP_Demo ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGP_Demo (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
} // namespace qct
