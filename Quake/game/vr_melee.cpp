// vr_melee.cpp -- the game code of QuakeC's vr_melee.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_melee.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/vr_reload.h"
#include "gview/vr_melee.h"
#include "game_fields.h"
#include "game_ent.h"
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "console.h"
#include "../vr/tunables/vr_tunables_misc_m.hpp"
#include "../vr/tunables/vr_tunables_embed.hpp"
#include "../vr/cvars/vr_cvars_embed.hpp"
#include "../vr/cvars/vr_cvars_debug.hpp"
#include "vr/vr_climbrope.hpp" // (momentummelee: a rope's swing carries the blade, climbrope::riding)
#include "vr/vr_mem.hpp"

namespace
{
namespace g
{
constexpr int vr_rib_p0 = 7301;
constexpr int vr_rib_p1 = 7445;
constexpr int vr_rib_r = 7637;
constexpr int vr_rib_i = 7589;
constexpr int vr_rib_wd = 7685;
constexpr int vr_rib_wn = 7877;
constexpr int vr_rib_wat = 7733;
constexpr int mh_cp = 6534;
constexpr int mh_pp = 6507;
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int parm2 = 10;
constexpr int parm3 = 13;
constexpr int parm4 = 16;
constexpr int vr_mpt_n = 7153;
constexpr int return_ = 1;
constexpr int vr_rib_n = 8021;
} // namespace g
namespace fld
{
constexpr int mh_lenient = 1333;
constexpr int mh_near = 1262;
constexpr int mh_grip = 1265;
constexpr int mh_far = 1271;
constexpr int mh_hi = 1646;
constexpr int mh_pp = 1184;
constexpr int mh_cp = 1211;
constexpr int mh_hd_lo = 1238;
constexpr int mh_hd_hi = 1241;
constexpr int mh_hd_cg = 1253;
constexpr int mh_hd_cf = 1256;
constexpr int mh_hd_cy = 1259;
constexpr int mh_pend_way = 1402;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Melee_Wrist = 1180;
constexpr int VR_PlayerTime = 1181;
constexpr int VR_Melee_TurnVel = 1182;
constexpr int VR_Melee_Track = 1183;
constexpr int VR_Melee_PointVel = 1184;
constexpr int VR_Blow_Strikable = 1185;
constexpr int VR_Blow_StrikesAsWall = 1186;
constexpr int VR_Melee_Way = 1187;
constexpr int VR_Melee_Wiggled = 1188;
constexpr int VR_Melee_Reloading = 1189;
constexpr int VR_Melee_WristMoved = 1190;
constexpr int VR_Melee_CameFar = 1191;
constexpr int VR_Melee_PulledBack = 1192;
constexpr int VR_Melee_PommelWeight = 1193;
constexpr int VR_Melee_Decide = 1194;
constexpr int VR_Melee_DecideOn = 1195;
constexpr int VR_Melee_SlapLands = 1196;
constexpr int VR_Melee_Multi = 1197;
constexpr int VR_Melee_HitHas = 1198;
constexpr int VR_Melee_HitAdd = 1199;
constexpr int VR_Melee_HitClear = 1200;
constexpr int VR_Melee_MultiRoom = 1201;
constexpr int VR_Melee_Armed = 1202;
constexpr int VR_Melee_WallArmed = 1203;
constexpr int VR_Melee_Rearm = 1204;
constexpr int VR_Melee_WallTaken = 1205;
constexpr int VR_Melee_WallInto = 1206;
constexpr int VR_Melee_WallEntered = 1207;
constexpr int VR_Melee_WallDecide = 1208;
constexpr int VR_Melee_WallHeld = 1209;
constexpr int VR_Melee_WallLeft = 1210;
constexpr int VR_Melee_WallFresh = 1211;
constexpr int VR_Melee_BoxTarget = 1212;
constexpr int VR_Melee_CorpseTarget = 1213;
constexpr int VR_Melee_StartsIn = 1214;
constexpr int VR_Melee_PunchedIn = 1215;
constexpr int VR_Melee_RibAdd = 1216;
constexpr int VR_Melee_HeadLines = 1217;
constexpr int VR_Melee_HeadAt = 1218;
constexpr int VR_Melee_ArcRib = 1219;
constexpr int VR_Melee_Ribs = 1220;
constexpr int VR_Melee_RibScore = 1221;
constexpr int VR_Melee_ShowFast = 1222;
constexpr int VR_Melee_Sweep = 1224;
constexpr int VR_Melee_SweepNow = 1225;
constexpr int VR_Blow_Contact = 1226;
constexpr int VR_Blow_Strength = 1227;
constexpr int VR_Blow_Counter = 1228;
constexpr int VR_Blow_Exhaust = 1229;
constexpr int VR_Melee_KindName = 1230;
constexpr int VR_Melee_HitSound = 1231;
constexpr int VR_Melee_Category = 1232;
constexpr int VR_Melee_SwingNeed = 1233;
constexpr int VR_Melee_LandNeed = 1234;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm along_2f_lead_2f_need_1f {54445}; // " along %.2f lead %.2f need %.1f run %.2f wrist %.2f\n"
constexpr game::StrImm backhand {54434}; // "backhand"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm butt_strike {54492}; // "butt strike"
constexpr game::StrImm chisel_strike {54493}; // "chisel strike"
constexpr game::StrImm chop {54498}; // "chop"
constexpr game::StrImm cut {54499}; // "cut"
constexpr game::StrImm diagonal_down {54438}; // "diagonal, down"
constexpr game::StrImm diagonal_up {54439}; // "diagonal, up"
constexpr game::StrImm down {54440}; // "down"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm gun {54508}; // "gun"
constexpr game::StrImm hook {54432}; // "hook"
constexpr game::StrImm horizontal {54437}; // "horizontal"
constexpr game::StrImm jab {54491}; // "jab"
constexpr game::StrImm melee_debug_a_blow_a_button {54450}; // "melee debug: a blow (a button's: deliberate)\n"
constexpr game::StrImm melee_debug_a_blow_heavy_two {54451}; // "melee debug: a blow (heavy two-handed, deliberate: arc %...."
constexpr game::StrImm melee_debug_a_blow_nl {54452}; // "melee debug: a blow\n"
constexpr game::StrImm melee_debug_a_wall_met_2f {54459}; // "melee debug: a wall met %.2f s ago, come in at grip %.1f ..."
constexpr game::StrImm melee_debug_going_down_at_2f {54455}; // "melee debug: going down at %.2f onto a surface facing %v ..."
constexpr game::StrImm melee_debug_hand_g_s_at {54444}; // "melee debug: hand %g %s at %s (point %g, %.2f on the weap..."
constexpr game::StrImm melee_debug_heavy_two_handed_slow {54446}; // "melee debug: heavy two-handed, slow (%.2f m/s) and no del..."
constexpr game::StrImm melee_debug_heavy_two_handed_strength {54453}; // "melee debug: heavy two-handed strength %.2f (by its speed..."
constexpr game::StrImm melee_debug_pulled_back_no_blow {54447}; // "melee debug: pulled back, no blow\n"
constexpr game::StrImm melee_debug_s_brushes_a_wall {54458}; // "melee debug: %s brushes a wall, into it at %.1f m/s\n"
constexpr game::StrImm melee_debug_taken_down_to_reload {54449}; // "melee debug: taken down to reload, no blow\n"
constexpr game::StrImm melee_debug_the_butt_came_2f {54443}; // "melee debug: the butt came %.2f m, under vr_melee_butt_ru..."
constexpr game::StrImm melee_debug_the_wall_struck_again {54462}; // "melee debug: the wall struck again by the same swing (%s)..."
constexpr game::StrImm melee_debug_wiggled_no_blow_nl {54448}; // "melee debug: wiggled, no blow\n"
constexpr game::StrImm melee_hand_g_holds_its_weapon {54427}; // "melee: hand %g holds its weapon off its handle, %.2f of t..."
constexpr game::StrImm melee_sound_s_nl {54505}; // "melee sound: %s\n"
constexpr game::StrImm n1f_m_s_after_1f_2f {54461}; // "%.1f m/s after %.1f, %.2f s ago"
constexpr game::StrImm near_end {54429}; // "near end"
constexpr game::StrImm overhead {54431}; // "overhead"
constexpr game::StrImm passes {54457}; // "passes"
constexpr game::StrImm pommel {54509}; // "pommel"
constexpr game::StrImm pommel_strike {54494}; // "pommel strike"
constexpr game::StrImm punch {54495}; // "punch"
constexpr game::StrImm rising {54436}; // "rising"
constexpr game::StrImm slap {54496}; // "slap"
constexpr game::StrImm slash {54497}; // "slash"
constexpr game::StrImm stab {54490}; // "stab"
constexpr game::StrImm straight {54433}; // "straight"
constexpr game::StrImm strike {54500}; // "strike"
constexpr game::StrImm strikes {54456}; // "strikes"
constexpr game::StrImm swing {54501}; // "swing"
constexpr game::StrImm the_open_hand {54441}; // "the open hand"
constexpr game::StrImm the_tip {54380}; // "the tip"
constexpr game::StrImm the_weapon_still_on_it {54460}; // "the weapon still on it"
constexpr game::StrImm tip {54428}; // "tip"
constexpr game::StrImm uppercut {54430}; // "uppercut"
constexpr game::StrImm vr_pommel1_wav {54506}; // "vr/pommel1.wav"
constexpr game::StrImm vr_pommel2_wav {54236}; // "vr/pommel2.wav"
constexpr game::StrImm vr_pommel3_wav {54507}; // "vr/pommel3.wav"
constexpr game::StrImm vr_slap1_wav {54502}; // "vr/slap1.wav"
constexpr game::StrImm vr_slap2_wav {54503}; // "vr/slap2.wav"
constexpr game::StrImm vr_slap3_wav {54504}; // "vr/slap3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;

// vrblade: blow `b` of player `p`'s hand `xHand` struck in VR by a blade carried in that hand (VR_Melee_Thing's sword
// with no weapon in the hand: the loose bayonet), not flat play's button blow
bool carriedBladeVR (Ent p, float xHand, Ent b)
{
	QCPP_VM ();
	return E (b)->mh_thing == G->TRUE_ && (xHand == G->cVR_OffHand ? E (p)->weapon2 : E (p)->weapon) == 0.0f &&
	       qc::VR_FlatPlay (p) == 0.0f;
}

// meleedisarm (MELEE_AUDIT_1211.md part 2): whether a pointed blade's blow by its tip is a stab. Off (vr_embed_keepblade
// 0): the tip's speed along the blade at least VR_MELEE_STAB_ALONG (0.4), as before: a slash with its tip leading or the
// arm pushing out through the cut crossed it, read as a stab and lodged. On: that share at least vr_embed_stab_along
// (0.7, within 45 degrees of the line), and the hand itself driving the blade along its line by at least
// vr_embed_stab_thrust of the tip's speed: a thrust moves the grip with the tip (about 0.8-1), a slash swings the tip
// round the hand (the tip's speed several times the grip's, mostly across the blade).
bool stabByTip (Ent b, float along)
{
	QCPP_VM ();
	if (qvr::vr_embed_keepblade.value == 0.0f)
	{
		return along >= G->VR_RAGDOLL_LETGO_SPARE_; // VR_MELEE_STAB_ALONG
	}
	const float vfar = qbi::vlen (E (b)->mh_vfar);
	const float thrust = vfar > 0.0f ? qdot (E (b)->mh_vgrip, qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip)) / vfar : 0.0f;
	const bool stab = along >= qvr::vr_embed_stab_along.value && thrust >= qvr::vr_embed_stab_thrust.value;
	if (qvr::vr_debug_axestick.value != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (Str::engine ("meleedisarm: tip along %.2f (least %.2f), hand thrust %.2f (least %.2f): %s\n"),
		                 along,
		                 qvr::vr_embed_stab_along.value,
		                 thrust,
		                 qvr::vr_embed_stab_thrust.value,
		                 Str::engine (stab ? "a stab" : "no stab").bits ()));
	}
	return stab;
}
} // namespace

namespace
{
// momentummelee: the momentum (play space, m/s) the last blow each blow record (VR_Blow: a hand of a player) landed by,
// and the server time it did: VR_Decap_Slash adds it to the blade's own speed in that frame (VR_Melee_MomentumOf).
// Not saved: a frame's.
struct MomentumBlow
{
	int blow = 0;
	float time = -1.0f;
	glm::vec3 vel {0.0f};
};
constexpr int momentumSlots = 32; // (two hands of 16 players)
// units the blade's grip may move in the world in a frame beyond your body's carry and the hand's own motion (the head's
// own steps, a smooth turn's arc) before the frame counts as a jump (a teleport, a snap turn): VR_Melee_Track
constexpr float momentumJumpSlack = 8.0f;
MomentumBlow momentumBlows[momentumSlots];
MomentumBlow momentumLatest; // (the last blow landed by momentum, any hand: the live test's, VR_Melee_MomentumLatest)
bool momentumLog = false; // (the momentum test's: each carried decision printed, as with developer 2)

// (gemrev 2.10) The blows are times on the server's clock: a new map or a loaded game (vr_mem.hpp's ServerWorld)
// forgets them, or a past map's later time read as a blow since (VR_Melee_MomentumLatest) and outlived new ones.
void forgetMomentum ()
{
	for (MomentumBlow& m : momentumBlows)
		m = MomentumBlow {};
	momentumLatest = MomentumBlow {};
}
qvr::mem::Reset momentumReset {"melee", qvr::mem::ResetEvent::ServerWorld, qvr::mem::ResetPhase::State, &forgetMomentum};

// momentummelee: the body's world velocity that carries the blade: yours and a lift's (VR_Reload_CarrierVel), plus the
// swing of a rope you ride (the climb moves your body by its origin with no velocity: the rope's at your lowest hand,
// climbrope::riding; a 450 u/s swing otherwise carried nothing and its frames looked like jumps, VR_Melee_Track).
glm::vec3 bodyCarry (const int p)
{
	glm::vec3 v = qc::VR_Reload_CarrierVel (p);
	int rope = 0;
	glm::vec3 ropeVel (0.0f);
	if (qvr::climbrope::riding (NUM_FOR_EDICT (PROG_TO_EDICT (p)) - 1, rope, ropeVel))
		v = v + ropeVel;
	return v;
}

void momentumKeep (const game::Ent b, const glm::vec3 vel)
{
	const float now = game::glob<QG_VIEW> ().time;
	if (qbi::vlen (vel) > 0.0f)
		momentumLatest = MomentumBlow {b.ofs (), now, vel};
	MomentumBlow* slot = nullptr;
	for (MomentumBlow& m : momentumBlows)
	{
		if (m.blow == b.ofs ())
		{
			slot = &m;
			break;
		}
		if (slot == nullptr || m.time < slot->time)
			slot = &m; // (the oldest, for a new blow)
	}
	*slot = MomentumBlow {b.ofs (), now, vel};
}
} // namespace

namespace qc
{

glm::vec3 VR_Melee_MomentumOf (Ent b)
{
	const float now = game::glob<QG_VIEW> ().time;
	for (const MomentumBlow& m : momentumBlows)
	{
		if (m.blow == b.ofs () && m.time == now)
			return m.vel;
	}
	return glm::vec3 (0.0f);
}

// The momentum (play space, m/s) of the last blow any hand landed by momentum at server time xSince or later (zero:
// none): the live momentum test's contact speed (vr_momentum_test.cpp, vr_systems_test 95).
glm::vec3 VR_Melee_MomentumLatest (float xSince)
{
	return momentumLatest.time >= xSince ? momentumLatest.vel : glm::vec3 (0.0f);
}

void VR_Melee_MomentumLog (float xOn)
{
	momentumLog = xOn != 0.0f;
}

// vr_melee.qc:1262
void ArraySet_vr_rib_p0 (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24795);
	// vector vr_rib_p0[48];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rib_p0[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rib_p0[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rib_p0[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rib_p0[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rib_p0[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rib_p0[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rib_p0[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rib_p0[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rib_p0[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rib_p0[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rib_p0[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rib_p0[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							G->vr_rib_p0[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rib_p0[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rib_p0[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rib_p0[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rib_p0[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rib_p0[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rib_p0[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rib_p0[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rib_p0[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rib_p0[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rib_p0[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rib_p0[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rib_p0[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rib_p0[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rib_p0[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rib_p0[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rib_p0[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rib_p0[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rib_p0[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rib_p0[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rib_p0[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rib_p0[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rib_p0[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rib_p0[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rib_p0[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rib_p0[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rib_p0[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rib_p0[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rib_p0[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rib_p0[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rib_p0[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rib_p0[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rib_p0[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rib_p0[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rib_p0[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rib_p0[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee.qc:1263
void ArraySet_vr_rib_p1 (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24796);
	// vector vr_rib_p1[48];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rib_p1[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rib_p1[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rib_p1[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rib_p1[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rib_p1[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rib_p1[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rib_p1[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rib_p1[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rib_p1[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rib_p1[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rib_p1[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rib_p1[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							G->vr_rib_p1[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rib_p1[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rib_p1[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rib_p1[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rib_p1[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rib_p1[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rib_p1[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rib_p1[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rib_p1[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rib_p1[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rib_p1[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rib_p1[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rib_p1[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rib_p1[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rib_p1[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rib_p1[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rib_p1[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rib_p1[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rib_p1[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rib_p1[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rib_p1[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rib_p1[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rib_p1[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rib_p1[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rib_p1[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rib_p1[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rib_p1[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rib_p1[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rib_p1[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rib_p1[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rib_p1[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rib_p1[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rib_p1[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rib_p1[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rib_p1[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rib_p1[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee.qc:1264
void ArraySet_vr_rib_i (float indexs___, float value___)
{
	QCPP_ENTERF (24797);
	// float vr_rib_i[48];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rib_i[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rib_i[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rib_i[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rib_i[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rib_i[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rib_i[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rib_i[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rib_i[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rib_i[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rib_i[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rib_i[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rib_i[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							G->vr_rib_i[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rib_i[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rib_i[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rib_i[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rib_i[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rib_i[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rib_i[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rib_i[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rib_i[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rib_i[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rib_i[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rib_i[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rib_i[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rib_i[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rib_i[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rib_i[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rib_i[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rib_i[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rib_i[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rib_i[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rib_i[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rib_i[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rib_i[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rib_i[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rib_i[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rib_i[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rib_i[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rib_i[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rib_i[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rib_i[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rib_i[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rib_i[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rib_i[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rib_i[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rib_i[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rib_i[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee.qc:1265
void ArraySet_vr_rib_r (float indexs___, float value___)
{
	QCPP_ENTERF (24798);
	// float vr_rib_r[48];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rib_r[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rib_r[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rib_r[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rib_r[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rib_r[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rib_r[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rib_r[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rib_r[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rib_r[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rib_r[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rib_r[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rib_r[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							G->vr_rib_r[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rib_r[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rib_r[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rib_r[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rib_r[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rib_r[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rib_r[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rib_r[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rib_r[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rib_r[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rib_r[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rib_r[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rib_r[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rib_r[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rib_r[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rib_r[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rib_r[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rib_r[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rib_r[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rib_r[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rib_r[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rib_r[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rib_r[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rib_r[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rib_r[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rib_r[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rib_r[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rib_r[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rib_r[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rib_r[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rib_r[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rib_r[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rib_r[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rib_r[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rib_r[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rib_r[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_melee.qc:1262
void ArrayGet_vr_rib_p0 (float __indexg)
{
	QCPP_ENTERF (24801);
	// vector vr_rib_p0[48];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rib_p0);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rib_p0 + 3);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rib_p0 + 6);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 9);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 12);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 15);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 18);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 21);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 24);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 27);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 30);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 33);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 36);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 39);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 42);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 45);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 48);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 51);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 54);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 57);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 60);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 63);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 66);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 69);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 72);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 75);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rib_p0 + 78);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 81);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 84);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 87);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 90);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 93);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 96);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 99);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 102);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 105);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 108);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 111);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rib_p0 + 114);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 117);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 120);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 123);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 126);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 129);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rib_p0 + 132);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rib_p0 + 135);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rib_p0 + 138);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rib_p0 + 141);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rib_p0 + 141);
	return;
}

// vr_melee.qc:1263
void ArrayGet_vr_rib_p1 (float __indexg)
{
	QCPP_ENTERF (24802);
	// vector vr_rib_p1[48];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rib_p1);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rib_p1 + 3);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rib_p1 + 6);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 9);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 12);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 15);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 18);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 21);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 24);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 27);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 30);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 33);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 36);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 39);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 42);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 45);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 48);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 51);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 54);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 57);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 60);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 63);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 66);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 69);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 72);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 75);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rib_p1 + 78);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 81);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 84);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 87);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 90);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 93);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 96);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 99);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 102);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 105);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 108);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 111);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rib_p1 + 114);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 117);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 120);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 123);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 126);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 129);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rib_p1 + 132);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rib_p1 + 135);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rib_p1 + 138);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rib_p1 + 141);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rib_p1 + 141);
	return;
}

// vr_melee.qc:1265
void ArrayGet_vr_rib_r (float __indexg)
{
	QCPP_ENTERF (24803);
	// float vr_rib_r[48];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rib_r);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rib_r + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rib_r + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rib_r + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rib_r + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rib_r + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rib_r + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rib_r + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rib_r + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rib_r + 47);
	return;
}

// vr_melee.qc:1266
void ArraySet_vr_rib_wd (float indexs___, float value___)
{
	QCPP_ENTERF (24804);
	// float vr_rib_wd[48];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rib_wd[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rib_wd[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rib_wd[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rib_wd[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rib_wd[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rib_wd[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rib_wd[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rib_wd[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rib_wd[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rib_wd[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rib_wd[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rib_wd[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							G->vr_rib_wd[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rib_wd[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rib_wd[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rib_wd[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rib_wd[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rib_wd[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rib_wd[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rib_wd[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rib_wd[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rib_wd[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rib_wd[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rib_wd[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rib_wd[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rib_wd[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rib_wd[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rib_wd[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rib_wd[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rib_wd[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rib_wd[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rib_wd[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rib_wd[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rib_wd[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rib_wd[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rib_wd[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rib_wd[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rib_wd[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rib_wd[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rib_wd[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rib_wd[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rib_wd[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rib_wd[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rib_wd[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rib_wd[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rib_wd[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rib_wd[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rib_wd[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee.qc:1264
void ArrayGet_vr_rib_i (float __indexg)
{
	QCPP_ENTERF (24805);
	// float vr_rib_i[48];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rib_i);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rib_i + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rib_i + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rib_i + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rib_i + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rib_i + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rib_i + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rib_i + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rib_i + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rib_i + 47);
	return;
}

// vr_melee.qc:1267
void ArraySet_vr_rib_wat (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24806);
	// vector vr_rib_wat[48];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rib_wat[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rib_wat[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rib_wat[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rib_wat[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rib_wat[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rib_wat[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rib_wat[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rib_wat[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rib_wat[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rib_wat[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rib_wat[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rib_wat[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							G->vr_rib_wat[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rib_wat[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rib_wat[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rib_wat[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rib_wat[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rib_wat[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rib_wat[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rib_wat[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rib_wat[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rib_wat[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rib_wat[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rib_wat[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rib_wat[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rib_wat[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rib_wat[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rib_wat[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rib_wat[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rib_wat[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rib_wat[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rib_wat[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rib_wat[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rib_wat[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rib_wat[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rib_wat[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rib_wat[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rib_wat[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rib_wat[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rib_wat[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rib_wat[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rib_wat[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rib_wat[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rib_wat[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rib_wat[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rib_wat[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rib_wat[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rib_wat[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee.qc:1268
void ArraySet_vr_rib_wn (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24807);
	// vector vr_rib_wn[48];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rib_wn[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rib_wn[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rib_wn[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rib_wn[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rib_wn[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rib_wn[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rib_wn[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rib_wn[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rib_wn[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rib_wn[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rib_wn[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rib_wn[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							G->vr_rib_wn[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rib_wn[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rib_wn[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rib_wn[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rib_wn[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rib_wn[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rib_wn[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rib_wn[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rib_wn[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rib_wn[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rib_wn[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rib_wn[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rib_wn[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rib_wn[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rib_wn[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rib_wn[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rib_wn[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rib_wn[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rib_wn[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rib_wn[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rib_wn[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rib_wn[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rib_wn[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rib_wn[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rib_wn[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rib_wn[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rib_wn[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rib_wn[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rib_wn[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rib_wn[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rib_wn[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rib_wn[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rib_wn[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rib_wn[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rib_wn[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rib_wn[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee.qc:1266
void ArrayGet_vr_rib_wd (float __indexg)
{
	QCPP_ENTERF (24808);
	// float vr_rib_wd[48];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rib_wd);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rib_wd + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rib_wd + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rib_wd + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rib_wd + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rib_wd + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rib_wd + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rib_wd + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rib_wd + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rib_wd + 47);
	return;
}

// vr_melee.qc:1268
void ArrayGet_vr_rib_wn (float __indexg)
{
	QCPP_ENTERF (24809);
	// vector vr_rib_wn[48];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rib_wn);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rib_wn + 3);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rib_wn + 6);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 9);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 12);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 15);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 18);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 21);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 24);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 27);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 30);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 33);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 36);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 39);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 42);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 45);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 48);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 51);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 54);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 57);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 60);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 63);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 66);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 69);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 72);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 75);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rib_wn + 78);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 81);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 84);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 87);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 90);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 93);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 96);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 99);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 102);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 105);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 108);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 111);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rib_wn + 114);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 117);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 120);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 123);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 126);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 129);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rib_wn + 132);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rib_wn + 135);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rib_wn + 138);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rib_wn + 141);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rib_wn + 141);
	return;
}

// vr_melee.qc:1267
void ArrayGet_vr_rib_wat (float __indexg)
{
	QCPP_ENTERF (24810);
	// vector vr_rib_wat[48];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rib_wat);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rib_wat + 3);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rib_wat + 6);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 9);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 12);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 15);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 18);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 21);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 24);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 27);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 30);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 33);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 36);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 39);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 42);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 45);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 48);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 51);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 54);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 57);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 60);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 63);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 66);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 69);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 72);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 75);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rib_wat + 78);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 81);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 84);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 87);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 90);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 93);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 96);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 99);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 102);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 105);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 108);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 111);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rib_wat + 114);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 117);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 120);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 123);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 126);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 129);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rib_wat + 132);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rib_wat + 135);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rib_wat + 138);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rib_wat + 141);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rib_wat + 141);
	return;
}


// vr_melee.qc:41
glm::vec3 VR_Melee_Wrist (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Wrist);
	float t5 = F (77546); // (read before written on a path: the VM's slot)
	float ownOff, pitch, ternary, yaw, ternary_77508, d, cy;
	glm::vec3 h, oldForward, oldRight, oldUp, w, v6;
	// vector h = VRGetEntHandPos(p, xHand);
	h = (E (p)->handpos * float (xHand != G->cVR_OffHand)) + (E (p)->offhandpos * float (xHand == G->cVR_OffHand));
	// if(VRGet2HAiming(p))
	if (!((!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
	{
		// return h;
		return h;
	}
	// float ownOff = xHand == cVR_OffHand && !clientpref(p, cvarh_vr_handcal_off_mirror);
	ownOff = xHand == G->cVR_OffHand && !bi::clientpref (p, G->cvarh_vr_handcal_off_mirror);
	// float pitch = clientpref(p, ownOff ? cvarh_vr_offhandpitch : cvarh_vr_gunangle) * 0.0174533;
	if (ownOff != 0.0f)
	{
		ternary = G->cvarh_vr_offhandpitch;
	}
	else
	{
		ternary = G->cvarh_vr_gunangle;
	}
	pitch = bi::clientpref (p, ternary) * 0.0174532998f;
	// float yaw = clientpref(p, ownOff ? cvarh_vr_offhandyaw : cvarh_vr_gunyaw) * 0.0174533;
	if (ownOff != 0.0f)
	{
		ternary_77508 = G->cvarh_vr_offhandyaw;
	}
	else
	{
		ternary_77508 = G->cvarh_vr_gunyaw;
	}
	yaw = bi::clientpref (p, ternary_77508) * 0.0174532998f;
	// if(xHand == cVR_OffHand && !ownOff)
	if ((xHand == G->cVR_OffHand) && (!ownOff))
	{
		// yaw = -yaw;
		yaw = 0.0f - yaw;
	}
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	// makevectors(VRGetEntHandRot(p, xHand));
	bi::makevectors (
	    (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand)));
	// float d = VR_MELEE_WRIST_BACK * VRMetersToUnits();
	F (OFS_RETURN) = qc::VRMetersToUnits ();
	d = G->VR_CARRY_GRIP_WINDOW_ * F (OFS_RETURN);
	// float cy = cos(yaw);
	cy = qbi::cos (yaw);
	// vector w = h - v_right * (d * sin(yaw)) - v_up * (d * cy * sin(pitch)) - v_forward * (d * cy * cos(pitch));
	t5 = d * qbi::sin (yaw);
	v6 = h - (G->v_right * t5);
	t5 = d * cy;
	t5 = t5 * qbi::sin (pitch);
	v6 = v6 - (G->v_up * t5);
	t5 = d * cy;
	t5 = t5 * qbi::cos (pitch);
	w = v6 - (G->v_forward * t5);
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// return w;
	return w;
}

// vr_melee.qc:72
float VR_PlayerTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PlayerTime);
	// return time + vr_player_time_offset;
	return G->time + G->vr_player_time_offset;
}

// vr_melee.qc:88
glm::vec3 VR_Melee_TurnVel (glm::vec3 xR0, glm::vec3 xR1, float xSpan)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_TurnVel);
	float sn, th, k, a, hw, hs, t0;
	glm::vec3 chord, n, v0, v1;
	// vector chord = (xR1 - xR0) * (1 / xSpan);
	chord = (xR1 - xR0) * (1.0f / xSpan);
	// vector n = VR_Cross(xR0, xR1);
	n = qc::VR_Cross (xR0, xR1);
	// float sn = vlen(n);
	sn = qbi::vlen (n);
	// float th = atan2(sn, xR0 * xR1);
	th = bi::atan2 (sn, qdot (xR0, xR1));
	// if(sn < 0.000001 || th < 0.001)
	if ((sn < 9.99999997e-07f) || (th < 0.00100000005f))
	{
		// return chord;
		return chord;
	}
	// n = n * (1 / sn);
	n = n * (1.0f / sn);
	// float k = VR_MELEE_VEL_SPAN / xSpan;
	k = G->VR_MELEE_VEL_SPAN_ / xSpan;
	// float a = th * 0.5 * (1 - k);
	a = (th * 0.5f) * (1.0f - k);
	// float hw = min(th * k * 0.5, 1.5);
	hw = qbi::min_ ((th * k) * 0.5f, 1.5f);
	// float hs = th * 0.5;
	hs = th * 0.5f;
	// chord = chord * (sin(hw) / hw) * (hs / sin(hs));
	t0 = qbi::sin (hw) / hw;
	v0 = chord * t0;
	t0 = hs / qbi::sin (hs);
	chord = v0 * t0;
	// return chord * cos(a) + VR_Cross(n, chord) * sin(a) + n * (n * chord) * (1 - cos(a));
	v0 = chord * qbi::cos (a);
	v1 = qc::VR_Cross (n, chord);
	v1 = v1 * qbi::sin (a);
	v0 = v0 + v1;
	v1 = n * qdot (n, chord);
	t0 = 1.0f - qbi::cos (a);
	return v0 + (v1 * t0);
}

// vr_melee.qc:107
float VR_Melee_Track (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Track);
	float t1 = F (77584); // (read before written on a path: the VM's slot)
	float t6 = F (79170); // (read before written on a path: the VM's slot)
	float now, dt, ptime, pdt, thing, wid, m2u, same, jumped, ternary, ternary_77535, ternary_77540, t0, t4, t5;
	int ternary_77539;
	glm::vec3 head, rnear, rgrip, rfar, rwrist, vwrist, vgripOwn, ternary_77532, ternary_77536, ternary_77541,
	    ternary_77544, ternary_77547, ternary_77550, ternary_77553, ternary_77556, ternary_77559, ternary_77562,
	    ternary_77565, hy, ternary_77571, ternary_77574, ternary_77577, v0, v1, v3;
	// float now = time + vr_player_time_offset + frametime;
	now = (G->time + G->vr_player_time_offset) + G->frametime;
	// float dt = now - b.mh_time;
	dt = now - E (b)->mh_time;
	// float ptime = self.vr_posetime;
	ptime = self->vr_posetime;
	// if(ptime >= 0 && b.mh_ptime >= 0)
	t0 = ptime >= 0.0f;
	if (QI (t0))
	{
		t1 = E (b)->mh_ptime >= 0.0f;
	}
	if (t0 && t1)
	{
		// float pdt = ptime - b.mh_ptime;
		pdt = ptime - E (b)->mh_ptime;
		// if(pdt < -0.5 * VR_POSE_CLOCK_WRAP)
		if (pdt < -512.0f)
		{
			// pdt = pdt + VR_POSE_CLOCK_WRAP;
			pdt = pdt + 1024.0f;
		}
		// if(pdt == 0 && dt > 0 && dt < 0.05)
		t0 = (pdt == 0.0f) && (dt > 0.0f);
		if (t0 && (dt < 0.0500000007f))
		{
			// return FALSE; // (the same frame's pose again: no news, not a stop)
			return 0.0f;
		}
		// if(pdt > 0 && pdt <= 0.25 && dt > 0 && dt <= 0.25)
		t0 = (pdt > 0.0f) && (pdt <= 0.25f);
		t0 = t0 && (dt > 0.0f);
		if (t0 && (dt <= 0.25f))
		{
			// dt = pdt;
			dt = pdt;
		}
		// float thing = VR_Melee_Thing(self, xHand);
	}
	thing = qc::VR_Melee_Thing (self, xHand);
	// float wid = VRGetEntWeapon(self, xHand);
	t5 = self->weapon2 * (xHand == G->cVR_OffHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + t5;
	// if(!VR_Melee_Line(self, xHand, thing) || !VR_HandLinesKept(self) || !VR_HandMotionTracked(self, xHand) ||
	t4 = !qc::VR_Melee_Line (self, xHand, thing);
	if (!QI (t4))
	{
		t5 = !qc::VR_HandLinesKept (self);
	}
	t4 = (t4 || t5) || !qc::VR_HandMotionTracked (self, xHand);
	if (!QI (t4))
	{
		// VR_HandButtonSwing(self, xHand))
		F (OFS_RETURN) = qc::VR_HandButtonSwing (self, xHand);
	}
	if (t4 || F (OFS_RETURN))
	{
		// b.mh_n = 0;
		b.set (&qfields::mh_n, 0.0f);
		// b.mh_thing = thing;
		b.set (&qfields::mh_thing, thing);
		// b.mh_free = FALSE;
		b.set (&qfields::mh_free, 0.0f);
		// b.mh_heavy2h = VR_Heavy_TwoHanded(self, xHand);
		b.set (&qfields::mh_heavy2h, qc::VR_Heavy_TwoHanded (self, xHand));
		// b.mh_lenient = VR_Weight_Leniency(self, xHand) * VR_Heavy_SpeedFactor(b.mh_heavy2h);
		t4 = qc::VR_Weight_Leniency (self, xHand);
		t4 = t4 * qc::VR_Heavy_SpeedFactor (E (b)->mh_heavy2h);
		b.set (&qfields::mh_lenient, t4);
		// b.mh_curve = VR_Weight_MeleeCurve(self, xHand);
		b.set (&qfields::mh_curve, qc::VR_Weight_MeleeCurve (self, xHand));
		// b.mh_vnear = b.mh_vgrip = b.mh_vfar = '0 0 0';
		b.set (&qfields::mh_vfar, glm::vec3 (0.0f, 0.0f, 0.0f));
		b.set (&qfields::mh_vgrip, glm::vec3 (0.0f, 0.0f, 0.0f));
		b.set (&qfields::mh_vnear, glm::vec3 (0.0f, 0.0f, 0.0f));
		// b.mh_fast = 0;
		b.set (&qfields::mh_fast, 0.0f);
		// b.mh_time = now;
		b.set (&qfields::mh_time, now);
		// b.mh_ptime = ptime;
		b.set (&qfields::mh_ptime, ptime);
		// return FALSE;
		return 0.0f;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos (self);
	// vector rnear = VR_Blow_ToPlaySpace(vr_mline_near - head) * (1 / m2u);
	rnear = qc::VR_Blow_ToPlaySpace (self, G->vr_mline_near - head) * (1.0f / m2u);
	// vector rgrip = VR_Blow_ToPlaySpace(vr_mline_grip - head) * (1 / m2u);
	rgrip = qc::VR_Blow_ToPlaySpace (self, G->vr_mline_grip - head) * (1.0f / m2u);
	// vector rfar = VR_Blow_ToPlaySpace(vr_mline_far - head) * (1 / m2u);
	rfar = qc::VR_Blow_ToPlaySpace (self, G->vr_mline_far - head) * (1.0f / m2u);
	// vector rwrist = VR_Blow_ToPlaySpace(VR_Melee_Wrist(self, xHand) - head) * (1 / m2u);
	rwrist = qc::VR_Blow_ToPlaySpace (self, qc::VR_Melee_Wrist (self, xHand) - head) * (1.0f / m2u);
	// vector vwrist = '0 0 0';
	vwrist = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(rgrip == b.mh_rgrip && rfar == b.mh_rfar && dt > 0 && dt < 0.05 && thing == b.mh_thing)
	t4 = qveq (rgrip, E (b)->mh_rgrip) && qveq (rfar, E (b)->mh_rfar);
	t4 = t4 && (dt > 0.0f);
	t5 = dt < 0.0500000007f;
	t4 = t4 && t5;
	if (QI (t4))
	{
		t5 = thing == E (b)->mh_thing;
	}
	if (t4 && t5)
	{
		// return FALSE;
		return 0.0f;
	}
	// float same = b.mh_n > 0 && thing == b.mh_thing && wid == b.mh_wid && dt > 0 && dt <= 0.1;
	t4 = E (b)->mh_n > 0.0f;
	if (QI (t4))
	{
		t5 = thing == E (b)->mh_thing;
	}
	t4 = (t4 && t5) && wid == E (b)->mh_wid;
	t4 = t4 && (dt > 0.0f);
	t5 = dt <= 0.100000001f;
	same = t4 && t5;
	// if(vr_mline_free != b.mh_free || (vr_mline_free && (vr_mline_tip != b.mh_free_tip || fabs(vr_mline_hs - b.mh_free_hs) > 0.05)))
	t4 = G->vr_mline_free != E (b)->mh_free;
	if (!QI (t4))
	{
		t5 = G->vr_mline_free != 0.0f;
		if (QI (t5))
		{
			t5 = G->vr_mline_tip != E (b)->mh_free_tip || qbi::fabs (G->vr_mline_hs - E (b)->mh_free_hs) > 0.0500000007f;
		}
		t5 = G->vr_mline_free && t5;
	}
	if (t4 || t5)
	{
		// same = FALSE;
		same = G->cVR_OffHand;
	}
	// momentummelee: a teleport, a snap turn, a respawn or a portal's carry moves the blade in the world farther than your
	// body's speed and the hand's own motion could in this frame: no sweep across it (the last points were left behind
	// there), as after a switch of weapon. The carried speed itself is your velocity's, which none of those set.
	if (same != 0.0f && E (b)->mh_n > 0.0f)
	{
		const float bodyU = qbi::vlen (bodyCarry (self.ofs ())) * dt;
		const float handU = qbi::vlen (rgrip - E (b)->mh_rgrip) * m2u;
		if (qbi::vlen (G->vr_mline_grip - E (b)->mh_grip) > bodyU + handU + momentumJumpSlack)
		{
			same = 0.0f;
		}
	}
	// float jumped = FALSE;
	jumped = 0.0f;
	// vector vgripOwn = '0 0 0';
	vgripOwn = glm::vec3 (0.0f, 0.0f, 0.0f);
	// b.mh_vnear_last = b.mh_vnear;
	b.set (&qfields::mh_vnear_last, E (b)->mh_vnear);
	// b.mh_vgrip_last = b.mh_vgrip;
	b.set (&qfields::mh_vgrip_last, E (b)->mh_vgrip);
	// b.mh_vfar_last = b.mh_vfar;
	b.set (&qfields::mh_vfar_last, E (b)->mh_vfar);
	// if(same)
	if (same != 0.0f)
	{
		// if(vlen(rgrip - b.mh_rgrip) > max(0.3, VR_MELEE_JUMP * dt))
		F (OFS_RETURN) = qbi::vlen (rgrip - E (b)->mh_rgrip);
		F (OFS_PARM0) = 0.300000012f;
		F (OFS_PARM1) = G->VR_MELEE_JUMP_ * dt;
		t4 = F (OFS_RETURN);
		QCPP_BUILTIN (114724, 2, 58); // max
		if (t4 > F (OFS_RETURN))
		{
			// same = FALSE;
			same = G->cVR_OffHand;
			// else if(vlen(rfar - b.mh_rfar) > max(0.6, VR_MELEE_TIPJUMP * dt) ||
		}
		else
		{
			F (OFS_RETURN) = qbi::vlen (rfar - E (b)->mh_rfar);
			F (OFS_PARM0) = 0.600000024f;
			F (OFS_PARM1) = G->VR_MELEE_TIPJUMP_ * dt;
			t4 = F (OFS_RETURN);
			QCPP_BUILTIN (114736, 2, 58); // max
			t4 = t4 > F (OFS_RETURN);
			if (!QI (t4))
			{
				// (self.handdrop & (xHand == cVR_MainHand ? VR_HANDJUMP_MAIN : VR_HANDJUMP_OFF)))
				t5 = self->handdrop;
				if (xHand == G->TRUE_)
				{
					ternary = G->FL_CLIENT_;
				}
				else
				{
					ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
				}
				t5 = (float)((int)t5 & (int)ternary);
			}
			if (t4 || t5)
			{
				// jumped = TRUE;
				jumped = G->TRUE_;
			}
			// if(same && !jumped)
		}
	}
	if (same && (!jumped))
	{
		// b.mh_vgrip = (rgrip - b.mh_rgrip) * (1 / dt);
		v0 = (rgrip - E (b)->mh_rgrip) * (1.0f / dt);
		b.set (&qfields::mh_vgrip, v0);
		// b.mh_vnear = b.mh_vgrip + VR_Melee_TurnVel(b.mh_rnear - b.mh_rgrip, rnear - rgrip, dt);
		v0 = E (b)->mh_vgrip;
		v1 = E (b)->mh_rnear - E (b)->mh_rgrip;
		v0 = v0 + qc::VR_Melee_TurnVel (v1, rnear - rgrip, dt);
		b.set (&qfields::mh_vnear, v0);
		// b.mh_vfar = b.mh_vgrip + VR_Melee_TurnVel(b.mh_rfar - b.mh_rgrip, rfar - rgrip, dt);
		v0 = E (b)->mh_vgrip;
		v1 = E (b)->mh_rfar - E (b)->mh_rgrip;
		v0 = v0 + qc::VR_Melee_TurnVel (v1, rfar - rgrip, dt);
		b.set (&qfields::mh_vfar, v0);
		// vwrist = (rwrist - b.mh_rwrist) * (1 / dt);
		vwrist = (rwrist - E (b)->mh_rwrist) * (1.0f / dt);
		// else
		// b.mh_vnear = b.mh_vgrip = b.mh_vfar = '0 0 0';
	}
	else
	{
		b.set (&qfields::mh_vfar, glm::vec3 (0.0f, 0.0f, 0.0f));
		b.set (&qfields::mh_vgrip, glm::vec3 (0.0f, 0.0f, 0.0f));
		b.set (&qfields::mh_vnear, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(jumped)
		if (jumped != 0.0f)
		{
			// vgripOwn = (rgrip - b.mh_rgrip) * (1 / dt);
			vgripOwn = (rgrip - E (b)->mh_rgrip) * (1.0f / dt);
		}
		// b.mh_rnear = rnear;
	}
	b.set (&qfields::mh_rnear, rnear);
	// b.mh_rgrip = rgrip;
	b.set (&qfields::mh_rgrip, rgrip);
	// b.mh_rfar = rfar;
	b.set (&qfields::mh_rfar, rfar);
	// b.mh_rpunch = normalize(VR_Blow_ToPlaySpace(VRForwardOf(VRGetEntHandRot(self, xHand))));
	b.set (&qfields::mh_rpunch,
	       qbi::normalize (
	           qc::VR_Blow_ToPlaySpace (self,
	                                    qc::VRForwardOf ((self->handrot * float (xHand != G->cVR_OffHand)) +
	                                                     (self->offhandrot * float (xHand == G->cVR_OffHand))))));
	// b.mh_rwrist = rwrist;
	b.set (&qfields::mh_rwrist, rwrist);
	// b.mh_near = vr_mline_near;
	b.set (&qfields::mh_near, G->vr_mline_near);
	// b.mh_pgrip = same ? b.mh_grip : vr_mline_grip;
	if (same != 0.0f)
	{
		ternary_77532 = E (b)->mh_grip;
	}
	else
	{
		ternary_77532 = G->vr_mline_grip;
	}
	b.set (&qfields::mh_pgrip, ternary_77532);
	// b.mh_grip = vr_mline_grip;
	b.set (&qfields::mh_grip, G->vr_mline_grip);
	// b.mh_far = vr_mline_far;
	b.set (&qfields::mh_far, G->vr_mline_far);
	// b.mh_dt = (same && !jumped) ? dt : 0;
	if (same && (!jumped))
	{
		ternary_77535 = dt;
	}
	else
	{
		ternary_77535 = 0.0f;
	}
	b.set (&qfields::mh_dt, ternary_77535);
	// b.mh_time = now;
	b.set (&qfields::mh_time, now);
	// b.mh_ptime = ptime;
	b.set (&qfields::mh_ptime, ptime);
	// b.mh_thing = thing;
	b.set (&qfields::mh_thing, thing);
	// b.mh_wid = wid;
	b.set (&qfields::mh_wid, wid);
	// b.mh_heavy2h = VR_Heavy_TwoHanded(self, xHand);
	b.set (&qfields::mh_heavy2h, qc::VR_Heavy_TwoHanded (self, xHand));
	// b.mh_lenient = VR_Weight_Leniency(self, xHand) * VR_Heavy_SpeedFactor(b.mh_heavy2h);
	t5 = qc::VR_Weight_Leniency (self, xHand);
	t5 = t5 * qc::VR_Heavy_SpeedFactor (E (b)->mh_heavy2h);
	t6 = QF (QCPP_ADDRESS (b, fld::mh_lenient, 114864));
	QCPP_STOREP (QI (t6), QI (t5));
	// b.mh_curve = VR_Weight_MeleeCurve(self, xHand);
	F (OFS_RETURN) = qc::VR_Weight_MeleeCurve (self, xHand);
	b.set (&qfields::mh_curve, F (OFS_RETURN));
	// if(!jumped)
	if (!QI (jumped))
	{
		// b.mh_fast = max(vlen(b.mh_vfar), vlen(b.mh_vgrip)); // (a jump: as it was, no news)
		t5 = qbi::vlen (E (b)->mh_vfar);
		F (OFS_RETURN) = qbi::vlen (E (b)->mh_vgrip);
		F (OFS_RETURN) = qbi::max_ (t5, F (OFS_RETURN));
		b.set (&qfields::mh_fast, F (OFS_RETURN));
	}
	// if(same)
	if (same != 0.0f)
	{
		// b.mh_hi = b.mh_hi + 1;
		t6 = QF (QCPP_ADDRESS (b, fld::mh_hi, 114886));
		QCPP_STOREP (QI (t6), QI (E (b)->mh_hi + 1.0f));
		// if(b.mh_hi >= VR_MELEE_HISTORY)
		if (E (b)->mh_hi >= 24.0f)
		{
			// b.mh_hi = 0;
			b.set (&qfields::mh_hi, 0.0f);
		}
		// b.mh_hfar[b.mh_hi] = b.mh_vfar; // (a jump: none)
		t5 = E (b)->mh_hi * 3.0f;
		v3.x = (qc::ArrayGet_mh_hfar (t5), F (OFS_RETURN));
		v3.y = (qc::ArrayGet_mh_hfar (t5 + 1.0f), F (OFS_RETURN));
		v3.z = (qc::ArrayGet_mh_hfar (t5 + 2.0f), F (OFS_RETURN));
		QSETV3 (b, QI (v3.x), 114905, E (b)->mh_vfar);
		// b.mh_hgrip[b.mh_hi] = jumped ? vgripOwn : b.mh_vgrip;
		t5 = E (b)->mh_hi * 3.0f;
		v3.x = (qc::ArrayGet_mh_hgrip (t5), F (OFS_RETURN));
		v3.y = (qc::ArrayGet_mh_hgrip (t5 + 1.0f), F (OFS_RETURN));
		v3.z = (qc::ArrayGet_mh_hgrip (t5 + 2.0f), F (OFS_RETURN));
		if (jumped != 0.0f)
		{
			ternary_77536 = vgripOwn;
		}
		else
		{
			ternary_77536 = E (b)->mh_vgrip;
		}
		QSETV3 (b, QI (v3.x), 114923, ternary_77536);
		// b.mh_hwrist[b.mh_hi] = vwrist;
		t5 = E (b)->mh_hi * 3.0f;
		v3.x = (qc::ArrayGet_mh_hwrist (t5), F (OFS_RETURN));
		v3.y = (qc::ArrayGet_mh_hwrist (t5 + 1.0f), F (OFS_RETURN));
		v3.z = (qc::ArrayGet_mh_hwrist (t5 + 2.0f), F (OFS_RETURN));
		QSETV3 (b, QI (v3.x), 114936, vwrist);
		// b.mh_hdt[b.mh_hi] = dt;
		qc::ArrayGet_mh_hdt (E (b)->mh_hi);
		QSETF (b, I (OFS_RETURN), 114940, dt);
		// else
		// b.mh_hdt[b.mh_hi] = 0; // (nothing to look back through)
	}
	else
	{
		qc::ArrayGet_mh_hdt (E (b)->mh_hi);
		QSETF (b, I (OFS_RETURN), 114945, 0.0f);
		// if(vr_mline_free && (!b.mh_free || vr_mline_tip != b.mh_free_tip) && cvar_hget(cvarh_developer))
	}
	t5 = G->vr_mline_free != 0.0f;
	if (QI (t5))
	{
		t5 = !E (b)->mh_free;
		if (!QI (t5))
		{
			t6 = G->vr_mline_tip != E (b)->mh_free_tip;
		}
		t5 = t5 || t6;
	}
	if ((G->vr_mline_free && t5) && qbi::cvar_hget (G->cvarh_developer))
	{
		// vr_mline_hs, vlen(vr_mline_far - vr_mline_near), vr_mline_tip ? "tip" : "near end", vr_mline_grip, vr_mline_near,
		t6 = qbi::vlen (G->vr_mline_far - G->vr_mline_near);
		if (G->vr_mline_tip != 0.0f)
		{
			ternary_77539 = qstr::tip.id ();
		}
		else
		{
			ternary_77539 = qstr::near_end.id ();
			// vr_mline_far));
		}
		bi::dprint (bi::sprintf (qstr::melee_hand_g_holds_its_weapon,
		                         xHand,
		                         G->vr_mline_hs,
		                         t6,
		                         ternary_77539,
		                         G->vr_mline_grip,
		                         G->vr_mline_near,
		                         G->vr_mline_far));
	}
	// b.mh_free = vr_mline_free;
	b.set (&qfields::mh_free, G->vr_mline_free);
	// b.mh_free_hs = vr_mline_hs;
	b.set (&qfields::mh_free_hs, G->vr_mline_hs);
	// b.mh_free_tip = vr_mline_tip;
	b.set (&qfields::mh_free_tip, G->vr_mline_tip);
	// b.mh_free_gw = vr_mline_gw;
	b.set (&qfields::mh_free_gw, G->vr_mline_gw);
	// b.mh_free_back = vr_mline_back;
	b.set (&qfields::mh_free_back, G->vr_mline_back);
	// b.mh_bfrom = vr_mline_from_x; // (its own also when carried off its handle: its parts there, VR_Melee_FreeLayout)
	b.set (&qfields::mh_bfrom, G->vr_mline_from.x);
	// b.mh_pole = VR_PoleHeld(xHand) ? VR_PoleHeadFrom(xHand) : 0; // (a pole weapon: its shaft blunt, VR_Melee_PoleLayout)
	t5 = qc::VR_PoleHeld (self, xHand) != 0.0f;
	if (QI (t5))
	{
		t5 = qc::VR_PoleHeadFrom (self, xHand);
		ternary_77540 = t5;
	}
	else
	{
		ternary_77540 = 0.0f;
	}
	b.set (&qfields::mh_pole, ternary_77540);
	// VR_Melee_LayoutOf(b);
	qc::VR_Melee_LayoutOf (b);
	// VR_MELEE_KEEP(0)
	if (0.0f < G->vr_mpt_n)
	{
		if (same != 0.0f)
		{
			ternary_77541 = E (b)->mh_cp_0_;
		}
		else
		{
			ternary_77541 = qc::VR_Melee_At (G->vr_mpt_f[0]);
		}
		QSETV3 (b, fld::mh_pp, 115015, ternary_77541);
		QSETV (OFS_RETURN, qc::VR_Melee_At (G->vr_mpt_f[0]));
		QSETV3 (b, fld::mh_cp, 115019, QV (OFS_RETURN));
	}
	// VR_MELEE_KEEP(1)
	if (1.0f < G->vr_mpt_n)
	{
		if (same != 0.0f)
		{
			ternary_77544 = QCPP_LOADV3 (b, I (g::mh_cp + 3));
		}
		else
		{
			ternary_77544 = qc::VR_Melee_At (G->vr_mpt_f[1]);
		}
		QSETV3 (b, I (g::mh_pp + 3), 115030, ternary_77544);
		QSETV (OFS_RETURN, qc::VR_Melee_At (G->vr_mpt_f[1]));
		QSETV3 (b, I (g::mh_cp + 3), 115034, QV (OFS_RETURN));
	}
	// VR_MELEE_KEEP(2)
	if (2.0f < G->vr_mpt_n)
	{
		if (same != 0.0f)
		{
			ternary_77547 = QCPP_LOADV3 (b, I (g::mh_cp + 6));
		}
		else
		{
			ternary_77547 = qc::VR_Melee_At (G->vr_mpt_f[2]);
		}
		QSETV3 (b, I (g::mh_pp + 6), 115045, ternary_77547);
		QSETV (OFS_RETURN, qc::VR_Melee_At (G->vr_mpt_f[2]));
		QSETV3 (b, I (g::mh_cp + 6), 115049, QV (OFS_RETURN));
	}
	// VR_MELEE_KEEP(3)
	if (3.0f < G->vr_mpt_n)
	{
		if (same != 0.0f)
		{
			ternary_77550 = QCPP_LOADV3 (b, I (g::mh_cp + 9));
		}
		else
		{
			ternary_77550 = qc::VR_Melee_At (G->vr_mpt_f[3]);
		}
		QSETV3 (b, I (g::mh_pp + 9), 115060, ternary_77550);
		QSETV (OFS_RETURN, qc::VR_Melee_At (G->vr_mpt_f[3]));
		QSETV3 (b, I (g::mh_cp + 9), 115064, QV (OFS_RETURN));
	}
	// VR_MELEE_KEEP(4)
	if (4.0f < G->vr_mpt_n)
	{
		if (same != 0.0f)
		{
			ternary_77553 = QCPP_LOADV3 (b, I (g::mh_cp + 12));
		}
		else
		{
			ternary_77553 = qc::VR_Melee_At (G->vr_mpt_f[4]);
		}
		QSETV3 (b, I (g::mh_pp + 12), 115075, ternary_77553);
		QSETV (OFS_RETURN, qc::VR_Melee_At (G->vr_mpt_f[4]));
		QSETV3 (b, I (g::mh_cp + 12), 115079, QV (OFS_RETURN));
	}
	// VR_MELEE_KEEP(5)
	if (5.0f < G->vr_mpt_n)
	{
		if (same != 0.0f)
		{
			ternary_77556 = QCPP_LOADV3 (b, I (g::mh_cp + 15));
		}
		else
		{
			ternary_77556 = qc::VR_Melee_At (G->vr_mpt_f[5]);
		}
		QSETV3 (b, I (g::mh_pp + 15), 115090, ternary_77556);
		QSETV (OFS_RETURN, qc::VR_Melee_At (G->vr_mpt_f[5]));
		QSETV3 (b, I (g::mh_cp + 15), 115094, QV (OFS_RETURN));
	}
	// VR_MELEE_KEEP(6)
	if (6.0f < G->vr_mpt_n)
	{
		if (same != 0.0f)
		{
			ternary_77559 = QCPP_LOADV3 (b, I (g::mh_cp + 18));
		}
		else
		{
			ternary_77559 = qc::VR_Melee_At (G->vr_mpt_f[6]);
		}
		QSETV3 (b, I (g::mh_pp + 18), 115105, ternary_77559);
		QSETV (OFS_RETURN, qc::VR_Melee_At (G->vr_mpt_f[6]));
		QSETV3 (b, I (g::mh_cp + 18), 115109, QV (OFS_RETURN));
	}
	// VR_MELEE_KEEP(7)
	if (7.0f < G->vr_mpt_n)
	{
		if (same != 0.0f)
		{
			ternary_77562 = QCPP_LOADV3 (b, I (g::mh_cp + 21));
		}
		else
		{
			ternary_77562 = qc::VR_Melee_At (G->vr_mpt_f[7]);
		}
		QSETV3 (b, I (g::mh_pp + 21), 115120, ternary_77562);
		QSETV (OFS_RETURN, qc::VR_Melee_At (G->vr_mpt_f[7]));
		QSETV3 (b, I (g::mh_cp + 21), 115124, QV (OFS_RETURN));
	}
	// VR_MELEE_KEEP(8)
	if (8.0f < G->vr_mpt_n)
	{
		if (same != 0.0f)
		{
			ternary_77565 = QCPP_LOADV3 (b, I (g::mh_cp + 24));
		}
		else
		{
			ternary_77565 = qc::VR_Melee_At (G->vr_mpt_f[8]);
		}
		QSETV3 (b, I (g::mh_pp + 24), 115135, ternary_77565);
		QSETV (OFS_RETURN, qc::VR_Melee_At (G->vr_mpt_f[8]));
		QSETV3 (b, I (g::mh_cp + 24), 115139, QV (OFS_RETURN));
	}
	// b.mh_n = vr_mpt_n;
	b.set (&qfields::mh_n, G->vr_mpt_n);
	// VR_Melee_HeadOf(self, xHand, thing);
	qc::VR_Melee_HeadOf (self, xHand, thing);
	// b.mh_hd_lo = vr_mhead_lo;
	b.set (&qfields::mh_hd_lo, G->vr_mhead_lo);
	// b.mh_hd_hi = vr_mhead_hi;
	b.set (&qfields::mh_hd_hi, G->vr_mhead_hi);
	// b.mh_bwidth = vr_mline_shape_y;
	b.set (&qfields::mh_bwidth, G->vr_mline_shape.y);
	// vector hy = VR_Melee_ModelY(self, xHand, vr_mline_far - vr_mline_grip);
	hy = qc::VR_Melee_ModelY (self, xHand, G->vr_mline_far - G->vr_mline_grip);
	// b.mh_hd_pg = same ? b.mh_hd_cg : vr_mline_grip;
	if (same != 0.0f)
	{
		ternary_77571 = E (b)->mh_hd_cg;
	}
	else
	{
		ternary_77571 = G->vr_mline_grip;
	}
	b.set (&qfields::mh_hd_pg, ternary_77571);
	// b.mh_hd_pf = same ? b.mh_hd_cf : vr_mline_far;
	if (same != 0.0f)
	{
		ternary_77574 = E (b)->mh_hd_cf;
	}
	else
	{
		ternary_77574 = G->vr_mline_far;
	}
	b.set (&qfields::mh_hd_pf, ternary_77574);
	// b.mh_hd_py = same ? b.mh_hd_cy : hy;
	if (same != 0.0f)
	{
		ternary_77577 = E (b)->mh_hd_cy;
	}
	else
	{
		ternary_77577 = hy;
	}
	b.set (&qfields::mh_hd_py, ternary_77577);
	// b.mh_hd_cg = vr_mline_grip;
	b.set (&qfields::mh_hd_cg, G->vr_mline_grip);
	// b.mh_hd_cf = vr_mline_far;
	b.set (&qfields::mh_hd_cf, G->vr_mline_far);
	// b.mh_hd_cy = hy;
	b.set (&qfields::mh_hd_cy, hy);
	// return same;
	return same;
}

// vr_melee.qc:305
glm::vec3 VR_Melee_PointVel (Ent b, float xF)
{
	const FnFrame frame (fnum::VR_Melee_PointVel);
	// if(xF < 0 && !b.mh_free)
	if (xF < 0.0f && !E (b)->mh_free)
	{
		// return b.mh_vnear;
		return E (b)->mh_vnear;
	}
	// return b.mh_vgrip + (b.mh_vfar - b.mh_vgrip) * xF;
	return E (b)->mh_vgrip + ((E (b)->mh_vfar - E (b)->mh_vgrip) * xF);
}

// vr_melee.qc:316
float VR_Blow_Strikable (Ent self, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blow_Strikable);
	float t0, t1;
	// return e != self && e != world && e.takedamage && e.solid != SOLID_NOT && e.solid != SOLID_TRIGGER &&
	t0 = (e != self) && (e != G->world);
	t1 = E (e)->takedamage;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->solid != G->cVR_OffHand;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->solid != G->TRUE_;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// e.owner != self && e.carry_player != self && !VR_Throw_SparedBlows(e, self);
		t1 = E (e)->owner != self;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->carry_player != self;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_Throw_SparedBlows (e, self);
	}
	return t0 && t1;
}

// vr_melee.qc:327
float VR_Blow_StrikesAsWall (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blow_StrikesAsWall);
	// return e.solid == SOLID_BSP;
	return E (e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
}

// vr_melee.qc:339
Str VR_Melee_Way (Ent self, Ent, glm::vec3 xVel, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Way);
	float speed, ahead, up, side, t1;
	int ternary, ternary_77515;
	glm::vec3 d, fwd;
	// float speed = vlen(xVel);
	speed = qbi::vlen (xVel);
	// if(speed <= 0)
	if (speed <= 0.0f)
	{
		// return "";
		return qstr::empty;
	}
	// vector d = xVel * (1 / speed);
	d = xVel * (1.0f / speed);
	// vector fwd = VR_Blow_Facing();
	fwd = qc::VR_Blow_Facing (self);
	// float ahead = d * fwd;
	ahead = qdot (d, fwd);
	// float up = d_z;
	up = d.z;
	// float side = sqrt(max(0, 1 - ahead * ahead - up * up));
	side = qbi::sqrt (qbi::max_ (0.0f, (1.0f - (ahead * ahead)) - (up * up)));
	// if(xThing == VR_MTHING_FIST)
	if (xThing == G->cVR_OffHand)
	{
		// if(up > 0.6)
		if (up > 0.600000024f)
		{
			// return "uppercut";
			return qstr::uppercut;
		}
		// if(up < -0.6)
		if (up < -0.600000024f)
		{
			// return "overhead";
			return qstr::overhead;
		}
		// if(side > fabs(ahead))
		t1 = side > qbi::fabs (ahead);
		if (QI (t1))
		{
			// return "hook";
			return qstr::hook;
		}
		// return ahead >= 0 ? "straight" : "backhand";
		if (ahead >= 0.0f)
		{
			ternary = qstr::straight.id ();
			return Str (ternary);
		}
		ternary = qstr::backhand.id ();
		return Str (ternary);
	}
	// if(up < -0.8)
	if (up < -0.800000012f)
	{
		// return "overhead";
		return qstr::overhead;
	}
	// if(up > 0.8)
	if (up > 0.800000012f)
	{
		// return "rising";
		return qstr::rising;
	}
	// if(fabs(up) < 0.4)
	t1 = qbi::fabs (up) < 0.400000006f;
	if (QI (t1))
	{
		// return "horizontal";
		return qstr::horizontal;
	}
	// return up < 0 ? "diagonal, down" : "diagonal, up";
	if (up < 0.0f)
	{
		ternary_77515 = qstr::diagonal_down.id ();
		return Str (ternary_77515);
	}
	ternary_77515 = qstr::diagonal_up.id ();
	return Str (ternary_77515);
}

// vr_melee.qc:383
float VR_Melee_Wiggled (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Wiggled);
	// if(b.mh_thing == VR_MTHING_FIST)
	if (E (b)->mh_thing == G->cVR_OffHand)
	{
		// return FALSE;
		return 0.0f;
	}
	// return meleewiggled(b);
	return bi::meleewiggled (b);
}

// vr_melee.qc:396
float VR_Melee_Reloading (Ent self, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Reloading);
	float ahead, t0;
	glm::vec3 from, moved, fwd;
	// if(b.mh_thing != VR_MTHING_GUN || b.mh_vgrip_z >= 0)
	if (E (b)->mh_thing != G->QVR_HS_LEFT_SHOULDER_HOLSTER_ || E (b)->mh_vgrip.z >= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector from = meleegripago(b, VR_MELEE_RELOAD_TIME);
	from = bi::meleegripago (b, G->VR_PARRY_ROCK_);
	// if(from_z > VR_MELEE_RELOAD_FROM)
	if (from.z > G->VR_MELEE_RELOAD_FROM_)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector moved = b.mh_rgrip - from;
	moved = E (b)->mh_rgrip - from;
	// vector fwd = VR_Blow_Facing();
	fwd = qc::VR_Blow_Facing (self);
	// float ahead = moved * fwd;
	ahead = qdot (moved, fwd);
	// if(ahead < 0)
	if (ahead < 0.0f)
	{
		// moved = moved - fwd * ahead;
		moved = moved - (fwd * ahead);
	}
	// return -moved_z >= VR_MELEE_RELOAD_DOWN * vlen(moved);
	t0 = 0.0f - moved.z;
	return t0 >= (G->VR_MELEE_RELOAD_DOWN_ * qbi::vlen (moved));
}

// vr_melee.qc:426
float VR_Melee_WristMoved (Ent b, float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WristMoved);
	float need, ternary, t0, t1;
	// float need = cvar_hget(cvarh_vr_melee_wrist_speed) * (b.mh_lenient > 0 ? b.mh_lenient : 1);
	t1 = qbi::cvar_hget (G->cvarh_vr_melee_wrist_speed);
	if (E (b)->mh_lenient > 0.0f)
	{
		ternary = E (b)->mh_lenient;
	}
	else
	{
		ternary = 1.0f;
	}
	need = t1 * ternary;
	// if(b.mh_thing == VR_MTHING_FIST)
	if (E (b)->mh_thing == G->cVR_OffHand)
	{
		// need = need * VR_MELEE_WRIST_PUNCH;
		need = need * G->VR_ATT_DAGGER_;
		// else if(xHow == VR_MHOW_SWING)
	}
	else if (xHow == G->TRUE_)
	{
		// need = need * VR_MELEE_WRIST_SWING;
		need = need * G->VR_MELEE_WRIST_SWING_;
		// else if(xHow == VR_MHOW_POMMEL)
	}
	else if (xHow == G->VR_ATT_DAGGER_)
	{
		// need = need * VR_MELEE_WRIST_POMMEL;
		need = need * G->VR_MELEE_WRIST_POMMEL_;
	}
	// return meleewristspeed(b) >= need;
	t0 = bi::meleewristspeed (b) >= need;
	return t0;
}

// vr_melee.qc:446
float VR_Melee_CameFar (Ent b, float xHow, float xOver)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_CameFar);
	float need, t0;
	// float need = VR_MELEE_RUN;
	need = G->VR_CARRY_GRIP_WINDOW_;
	// if(xHow == VR_MHOW_SWING)
	if (xHow == G->TRUE_)
	{
		// need = need + VR_MELEE_SLOW_RUN * min(1, max(0, (VR_MELEE_SLOW_FROM - xOver) / (VR_MELEE_SLOW_FROM - 1)));
		need = need + (G->VR_RAGDOLL_LETGO_SPARE_ * qbi::min_ (1.0f, qbi::max_ (0.0f, G->VR_ATT_DAGGER_ - xOver)));
		// else if(xHow == VR_MHOW_POMMEL)
	}
	else if (xHow == G->VR_ATT_DAGGER_)
	{
		// need = max(need, VR_MELEE_POMMEL_RUN);
		need = qbi::max_ (need, G->VR_MELEE_POMMEL_RUN_);
	}
	// return meleerun(b, TRUE) >= need;
	t0 = bi::meleerun (b, G->TRUE_) >= need;
	return t0;
}

// vr_melee.qc:462
float VR_Melee_PulledBack (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_PulledBack);
	float t1 = F (79170); // (read before written on a path: the VM's slot)
	float vfar, t0;
	glm::vec3 axis, ternary;
	// float vfar = vlen(b.mh_vfar);
	vfar = qbi::vlen (E (b)->mh_vfar);
	// vector axis = b.mh_thing == VR_MTHING_FIST ? b.mh_rpunch : normalize(b.mh_rfar - b.mh_rgrip);
	if (E (b)->mh_thing == G->cVR_OffHand)
	{
		ternary = E (b)->mh_rpunch;
	}
	else
	{
		ternary = qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip);
	}
	axis = ternary;
	// return vfar > 0 && (b.mh_vfar * axis) / vfar <= VR_MELEE_PULLBACK;
	t0 = vfar > 0.0f;
	if (QI (t0))
	{
		t1 = (qdot (E (b)->mh_vfar, axis) / vfar) <= G->VR_MELEE_PULLBACK_;
	}
	return t0 && t1;
}

// bayonet6 (his flat test 2026-12-04: hugging the training dummy, the left button's swing "still goes through
// unregistered"): a flat-screen button blow (VR_FlatPlay, its press's action: VR_HandMotionAction) is pulled back only
// when the hand goes back towards him (its way back after the strike, the wind-up), by his level facing. The blade's own
// axis (VR_Melee_PulledBack) is the drawn swing's turn, not his: the overhead swing turns the wrist down through the
// strike, so a target right against him met the blade while it still stood up off the fist, coming down onto him, and
// read as pulled back (a loose bayonet held by its handle, the dagger, the sword: no blow). A tracked hand keeps the axis.
float VR_Melee_FlatPulledBack (Ent self, Ent b)
{
	QCPP_VM ();
	const glm::vec3 v = E (b)->mh_vgrip;
	const float yaw = glm::radians (E (self)->v_angle.y);
	const glm::vec3 fw (za::cos (yaw), za::sin (yaw), 0.0f);
	const float len = za::sqrt (glm::dot (v, v));
	return len > 0.0f && glm::dot (v, fw) / len <= G->VR_MELEE_PULLBACK_ ? 1.0f : 0.0f;
}

// vr_melee.qc:470
float VR_Melee_PommelWeight (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_PommelWeight);
	bool t0;
	// if(xThing == VR_MTHING_SWORD)
	if (xThing == G->TRUE_)
	{
		// return VR_MELEE_POMMEL_SWORD;
		return G->VR_MELEE_POMMEL_SWORD_;
	}
	// if(xThing == VR_MTHING_AXE || xThing == VR_MTHING_CLUB || xThing == VR_MTHING_SAW)
	t0 = (xThing == G->VR_ATT_DAGGER_) || (xThing == G->AID_LAVA_NAILS_);
	if (t0 || (xThing == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// return VR_MELEE_POMMEL_AXE;
		return G->cVR_Forcegrab_AfterFoe;
	}
	// if(xThing == VR_MTHING_CROWBAR)
	if (xThing == G->AID_PLASMA_)
	{
		// return VR_MELEE_POMMEL_CROWBAR;
		return G->VR_MELEE_POMMEL_SWORD_;
	}
	// return 1;
	return 1.0f;
}

// vr_melee.qc:499
float VR_Melee_Decide (Ent self, float xHand, Ent b, float xI, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Decide);
	float t1 = F (77552); // (read before written on a path: the VM's slot)
	float ternary, minSpeed, f, vfar, vgrip, kind, speed, need, land, weight, along, ternary_77523, lead, swordOrPole,
	    ternary_77526, swordOrPoleNear, sp, ternary_77529, ternary_77530, bodyDriven, heavyArc, deliberate, arcNeed,
	    pressed, how, sspeed, sneed, ternary_77541, s, ternary_77549, arcStrength, t0;
	int ternary_77537, ternary_77538;
	glm::vec3 vp, axis, way, swung, ternary_77545;
	// meleedisarm: a tip blow the old gate read as a stab that stabByTip makes a slash: it lands as that stab did (its
	// need, the sword tip's), so only what it is changes, not whether it lands (always false with vr_embed_keepblade 0)
	bool landAsStab = false;
	// if(vr_msw_decide > 0)
	if (G->vr_msw_decide > 0.0f)
	{
		// b.mh_part = vr_mpt_name[xI];
		qc::ArrayGet_vr_mpt_name (xI);
		b.set (&qfields::mh_part, game::Str (I (OFS_RETURN)));
		// b.mh_kind = xKind == VR_MPT_EDGE ? VR_MKIND_SLASH : VR_MKIND_POMMEL;
		if (xKind == G->cVR_OffHand)
		{
			ternary = G->cVR_OffHand;
		}
		else
		{
			ternary = G->VR_ATT_DAGGER_;
		}
		b.set (&qfields::mh_kind, ternary);
		// b.mh_speed = 6;
		b.set (&qfields::mh_speed, 6.0f);
		// b.mh_dmgspeed = 6;
		b.set (&qfields::mh_dmgspeed, 6.0f);
		// b.mh_core = vr_msw_decide;
		b.set (&qfields::mh_core, G->vr_msw_decide);
		// b.mh_strength = vr_msw_decide;
		b.set (&qfields::mh_strength, G->vr_msw_decide);
		// b.mh_way = "down";
		b.set (&qfields::mh_way, qstr::down);
		// return TRUE;
		return G->TRUE_;
	}
	// float minSpeed = VR_Melee_MinSpeedOf(b);
	minSpeed = qc::VR_Melee_MinSpeedOf (b);
	// float f = vr_mpt_f[xI];
	f = (qc::ArrayGet_vr_mpt_f (xI), F (OFS_RETURN));
	// b.mh_c_f = f;
	b.set (&qfields::mh_c_f, f);
	// vector vp = VR_Melee_PointVel(b, f);
	vp = qc::VR_Melee_PointVel (b, f);
	// vector axis = normalize(b.mh_rfar - b.mh_rgrip);
	axis = qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip);
	// float vfar = vlen(b.mh_vfar);
	vfar = qbi::vlen (E (b)->mh_vfar);
	// float vgrip = vlen(b.mh_vgrip);
	vgrip = qbi::vlen (E (b)->mh_vgrip);
	// float kind = VR_MKIND_SLASH;
	kind = 0.0f;
	// float speed = vgrip; // the arm's: the grip's speed
	speed = vgrip;
	// float need = minSpeed;
	need = minSpeed;
	// float land = 1; // the share over `need` it lands at (VR_MELEE_PUNCH_LAND, VR_MELEE_GUN_LAND)
	land = 1.0f;
	// float weight = 1;
	weight = 1.0f;
	// vector way = b.mh_vfar;
	way = E (b)->mh_vfar;
	// b.mh_part = vr_mpt_name[xI];
	qc::ArrayGet_vr_mpt_name (xI);
	b.set (&qfields::mh_part, game::Str (I (OFS_RETURN)));
	// float along = vfar > 0 ? (b.mh_vfar * axis) / vfar : 0;
	if (vfar > 0.0f)
	{
		ternary_77523 = qdot (E (b)->mh_vfar, axis) / vfar;
	}
	else
	{
		ternary_77523 = 0.0f;
	}
	along = ternary_77523;
	// float lead = 0;
	lead = 0.0f;
	// if(xKind == VR_MPT_FIST)
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// kind = VR_MKIND_PUNCH;
		kind = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		// if(!VR_Melee_ClosedFist(xHand))
		t0 = qc::VR_Melee_ClosedFist (self, xHand);
		if (!QI (t0))
		{
			// if(!VR_Melee_Slaps(xHand, b))
			t0 = qc::VR_Melee_Slaps (self, xHand, b);
			if (!QI (t0))
			{
				// return FALSE;
				return 0.0f;
			}
			// kind = VR_MKIND_SLAP;
			kind = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// b.mh_part = "the open hand";
			b.set (&qfields::mh_part, qstr::the_open_hand);
		}
		// way = b.mh_vgrip;
		way = E (b)->mh_vgrip;
		// need = VR_Melee_SwingNeed(xHand, b, b.mh_vgrip);
		need = qc::VR_Melee_SwingNeed (xHand, b, E (b)->mh_vgrip);
		// land = VR_MELEE_PUNCH_LAND;
		land = G->VR_MELEE_PUNCH_LAND_;
		// weight = cvar_hget(cvarh_vr_melee_punch_mult);
		weight = qbi::cvar_hget (G->cvarh_vr_melee_punch_mult);
		// if(kind == VR_MKIND_SLAP)
		if (kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// weight = weight * cvar_hget(cvarh_vr_melee_slap_mult);
			weight = weight * qbi::cvar_hget (G->cvarh_vr_melee_slap_mult);
			// else if(VR_Carry_IsHolding(self, xHand))
		}
		else
		{
			t0 = qc::VR_Carry_IsHolding (self, xHand) != 0.0f;
			if (QI (t0))
			{
				// weight = weight * VR_Carry_PunchMult(self, xHand); // a box, a rock, a brick in hand: an improvised weapon
				weight = weight * qc::VR_Carry_PunchMult (self, xHand);
			}
			// else if(xKind == VR_MPT_EDGE || xKind == VR_MPT_BLUNT)
		}
	}
	else
	{
		t1 = xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		if ((xKind == G->cVR_OffHand) || t1)
		{
			// float swordOrPole = ((b.mh_thing == VR_MTHING_SWORD || b.mh_pole > 0) && !b.mh_free);
			t0 = E (b)->mh_thing == G->TRUE_;
			if (!QI (t0))
			{
				t1 = E (b)->mh_pole > 0.0f;
			}
			t0 = t0 || t1;
			if (QI (t0))
			{
				t1 = !E (b)->mh_free;
			}
			swordOrPole = t0 && t1;
			// if(xKind == VR_MPT_BLUNT && swordOrPole && along >= 0.7)
			t1 = along >= 0.699999988f;
			if (((xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && swordOrPole) && t1)
			{
				// meleedisarm: on, a stab only with the hand driving it too (stabByTip); else the tip's slash, landing
				// as that stab did
				const bool stab = qvr::vr_embed_keepblade.value == 0.0f || stabByTip (b, along);
				// xKind = VR_MPT_EDGE;
				xKind = G->cVR_OffHand;
				// f = 1;
				f = 1.0f;
				// b.mh_c_f = 1;
				b.set (&qfields::mh_c_f, 1.0f);
				// b.mh_part = "the tip";
				b.set (&qfields::mh_part, qstr::the_tip);
				// kind = VR_MKIND_STAB;
				kind = stab ? G->TRUE_ : 0.0f;
				landAsStab = !stab;
				// need = minSpeed * VR_MELEE_STAB_SPEED;
				need = minSpeed * G->VR_BLADE_FROM_AXE_;
				// else if(xKind == VR_MPT_EDGE && along >= VR_MELEE_STAB_ALONG && f >= 0.5 && b.mh_thing != VR_MTHING_AXE &&
			}
			else
			{
				t0 = (xKind == G->cVR_OffHand) && (along >= G->VR_RAGDOLL_LETGO_SPARE_);
				t1 = f >= 0.5f;
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (b)->mh_thing != G->VR_ATT_DAGGER_;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					// b.mh_thing != VR_MTHING_CROWBAR)
					t1 = E (b)->mh_thing != G->AID_PLASMA_;
				}
				if (t0 && t1)
				{
					// kind = VR_MKIND_STAB;
					// meleedisarm: on, a stab only with the stricter gates (stabByTip); else a slash, landing as that
					// stab did (off: stabByTip is the along >= VR_MELEE_STAB_ALONG above, always a stab here)
					landAsStab = !stabByTip (b, along);
					kind = landAsStab ? 0.0f : G->TRUE_;
					// need = minSpeed * VR_MELEE_STAB_SPEED;
					need = minSpeed * G->VR_BLADE_FROM_AXE_;
					// else
					// need = minSpeed * VR_MELEE_ARM;
				}
				else
				{
					need = minSpeed * G->VR_MELEE_ARM_;
					// if(b.mh_thing == VR_MTHING_GUN)
					if (E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
					{
						// land = VR_MELEE_GUN_LAND;
						land = G->VR_MELEE_GUN_LAND_;
					}
					// if(b.mh_thing == VR_MTHING_CROWBAR && vr_mpt_fh[xI] >= VR_CROWBAR_HOOK_F)
					t0 = E (b)->mh_thing == G->AID_PLASMA_;
					if (QI (t0))
					{
						qc::ArrayGet_vr_mpt_fh (xI);
						t1 = F (OFS_RETURN) >= G->VR_CROWBAR_HOOK_F_;
					}
					if (t0 && t1)
					{
						// weight = VR_MELEE_CROWBAR_HOOK; // the hook: a hooked blow
						weight = G->VR_MELEE_CROWBAR_HOOK_;
					}
					// if(xKind == VR_MPT_BLUNT)
					if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
					{
						// kind = VR_MKIND_POMMEL;
						kind = G->VR_ATT_DAGGER_;
						// way = vp;
						way = vp;
						// weight = b.mh_pole > 0 ? 1 : VR_Melee_PommelWeight(b.mh_thing); // (a pole's shaft: a staff's whole blow)
						if (E (b)->mh_pole > 0.0f)
						{
							ternary_77526 = 1.0f;
						}
						else
						{
							ternary_77526 = qc::VR_Melee_PommelWeight (E (b)->mh_thing);
						}
						weight = ternary_77526;
					}
					// else
					// float swordOrPoleNear = ((b.mh_thing == VR_MTHING_SWORD || b.mh_pole > 0) && !b.mh_free);
				}
			}
		}
		else
		{
			t0 = E (b)->mh_thing == G->TRUE_;
			if (!QI (t0))
			{
				t1 = E (b)->mh_pole > 0.0f;
			}
			t0 = t0 || t1;
			if (QI (t0))
			{
				t1 = !E (b)->mh_free;
			}
			swordOrPoleNear = t0 && t1;
			// if(swordOrPoleNear && (along >= VR_MELEE_STAB_ALONG || VR_FlatPlay(self) || vr_mclose_blade))
			t0 = swordOrPoleNear != 0.0f;
			if (QI (t0))
			{
				t0 = along >= G->VR_RAGDOLL_LETGO_SPARE_;
				if (!QI (t0))
				{
					F (OFS_RETURN) = qc::VR_FlatPlay (self);
				}
				t0 = (t0 || F (OFS_RETURN)) || G->vr_mclose_blade;
			}
			// vrblade: in VR a carried blade's pommel (the hilt's end, behind the hand) touching first is its blunt, weak
			// blow, never read as a stab by its tip: its tip and edge strike by their own touch (bayonet7b: as a sword its
			// held stab registered on the pommel's touch, early in the thrust)
			if (swordOrPoleNear && t0 && carriedBladeVR (self, xHand, b))
			{
				t0 = 0.0f;
			}
			if (swordOrPoleNear && t0)
			{
				// xKind = VR_MPT_EDGE;
				xKind = G->cVR_OffHand;
				// f = 1;
				f = 1.0f;
				// b.mh_c_f = 1;
				b.set (&qfields::mh_c_f, 1.0f);
				// b.mh_part = "the tip";
				b.set (&qfields::mh_part, qstr::the_tip);
				// way = b.mh_vfar;
				way = E (b)->mh_vfar;
				// speed = vgrip;
				speed = vgrip;
				// weight = 1;
				weight = 1.0f;
				// if(along >= VR_MELEE_STAB_ALONG)
				if (stabByTip (b, along)) // (meleedisarm: on, the stricter stab: else a slash by the tip)
				{
					// kind = VR_MKIND_STAB;
					kind = G->TRUE_;
					// need = minSpeed * VR_MELEE_STAB_SPEED;
					need = minSpeed * G->VR_BLADE_FROM_AXE_;
					// else
					// kind = VR_MKIND_SLASH;
				}
				else
				{
					kind = G->cVR_OffHand;
					// need = minSpeed * VR_MELEE_ARM;
					// (meleedisarm: a tip blow along the blade that the stricter gates made a slash lands as its stab did;
					// off this is only reached under VR_MELEE_STAB_ALONG: the arm's need)
					landAsStab = along >= G->VR_RAGDOLL_LETGO_SPARE_;
					need = minSpeed * (landAsStab ? G->VR_BLADE_FROM_AXE_ : G->VR_MELEE_ARM_);
					// else
					// float sp = vlen(vp);
				}
			}
			else
			{
				sp = qbi::vlen (vp);
				// lead = sp > 0 ? (vp * axis) / -sp : 0;
				if (sp > 0.0f)
				{
					t1 = 0.0f - sp;
					ternary_77529 = qdot (vp, axis) / t1;
				}
				else
				{
					ternary_77529 = 0.0f;
				}
				lead = ternary_77529;
				// kind = VR_MKIND_POMMEL;
				kind = G->VR_ATT_DAGGER_;
				// way = vp;
				way = vp;
				// speed = sp;
				speed = sp;
				// if(vgrip < minSpeed * (b.mh_thing == VR_MTHING_GUN ? VR_MELEE_GUN_BUTT : 1))
				if (E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
				{
					ternary_77530 = G->VR_MELEE_GUN_BUTT_;
				}
				else
				{
					ternary_77530 = 1.0f;
				}
				if (vgrip < (minSpeed * ternary_77530))
				{
					// return FALSE; // the arm drives it too (a sword waved round swings its guard fast)
					return 0.0f;
				}
				// if(b.mh_thing == VR_MTHING_GUN && meleerun(b, TRUE) < cvar_hget(cvarh_vr_melee_butt_run))
				t0 = E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				if (QI (t0))
				{
					t1 = bi::meleerun (b, G->TRUE_);
					t1 = t1 < qbi::cvar_hget (G->cvarh_vr_melee_butt_run);
				}
				if (t0 && t1)
				{
					// if(cvar_hget(cvarh_developer) >= 2)
					t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
					if (QI (t0))
					{
						// dprint(sprintf("melee debug: the butt came %.2f m, under vr_melee_butt_run: no butt strike\n", meleerun(b, TRUE)));
						bi::dprint (bi::sprintf (qstr::melee_debug_the_butt_came_2f, bi::meleerun (b, G->TRUE_)));
					}
					// return FALSE;
					return 0.0f;
				}
				// weight = VR_Melee_PommelWeight(b.mh_thing);
				weight = qc::VR_Melee_PommelWeight (E (b)->mh_thing);
				// if(cvar_hget(cvarh_developer) >= 2)
			}
		}
	}
	t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
	if (QI (t0))
	{
		// VR_Melee_KindName(kind, b.mh_thing), vr_mpt_name[xI], xI, vr_mpt_fh[xI], vgrip, vfar)); // (8 at most)
		I (OFS_RETURN) = qc::VR_Melee_KindName (kind, E (b)->mh_thing).id ();
		t0 = F (OFS_RETURN);
		qc::ArrayGet_vr_mpt_name (xI);
		t1 = F (OFS_RETURN);
		qc::ArrayGet_vr_mpt_fh (xI);
		bi::dprint (bi::sprintf (qstr::melee_debug_hand_g_s_at, xHand, t0, t1, xI, F (OFS_RETURN), vgrip, vfar));
		// dprint(sprintf(" along %.2f lead %.2f need %.1f run %.2f wrist %.2f\n", along, lead, need, meleerun(b, TRUE),
		// meleewristspeed(b)));
		t0 = bi::meleerun (b, G->TRUE_);
		bi::dprint (bi::sprintf (qstr::along_2f_lead_2f_need_1f, along, lead, need, t0, bi::meleewristspeed (b)));
	}
	// bayonet6: a flat-screen button blow's edge goes by its blade's speed too, not its arm's alone: the drawn swing turns
	// the wrist down through the strike, and a body met late in it (leaned in to, vr_flat_melee_lunge: the dummy's back 4
	// units off) met the blade as the hand eased into the strike's end (the sword: grip 3.6, its blade 6.9, need 4)
	if (xKind == G->cVR_OffHand && qc::VR_HandMotionAction (self, xHand) != 0.0f && qc::VR_FlatPlay (self) != 0.0f)
	{
		speed = qbi::max_ (speed, vfar);
	}
	// if(speed < need * land)
	if (speed < (need * land))
	{
		// return FALSE;
		return 0.0f;
	}
	// float bodyDriven = vr_mbody_hit != '0 0 0' && vlen(vr_mbody_hit) >= 0.5 * speed;
	t0 = qvne (G->vr_mbody_hit, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (QI (t0))
	{
		t1 = qbi::vlen (G->vr_mbody_hit) >= (0.5f * speed);
	}
	bodyDriven = t0 && t1;
	// float heavyArc = 0;
	heavyArc = 0.0f;
	// float deliberate = FALSE;
	deliberate = 0.0f;
	// float arcNeed = max(0.05, cvar_hget(cvarh_vr_heavy_swing_arc));
	arcNeed = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_heavy_swing_arc));
	// if(b.mh_heavy2h > 0 && xKind != VR_MPT_FIST)
	t1 = xKind != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if ((E (b)->mh_heavy2h > 0.0f) && t1)
	{
		// heavyArc = meleearc(b, need * 0.5);
		heavyArc = bi::meleearc (b, need * 0.5f);
		// if(speed < need * land / VR_Heavy_SpeedFactor(b.mh_heavy2h))
		t0 = need * land;
		t0 = t0 / qc::VR_Heavy_SpeedFactor (E (b)->mh_heavy2h);
		if (speed < t0)
		{
			// if(heavyArc < arcNeed)
			if (heavyArc < arcNeed)
			{
				// if(cvar_hget(cvarh_developer) >= 2)
				t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
				if (QI (t0))
				{
					// speed, heavyArc, arcNeed));
					bi::dprint (bi::sprintf (qstr::melee_debug_heavy_two_handed_slow, speed, heavyArc, arcNeed));
				}
				// return FALSE;
				return 0.0f;
			}
			// deliberate = TRUE;
			deliberate = G->TRUE_;
		}
		// if(bodyDriven)
	}
	if (bodyDriven != 0.0f)
	{
		// deliberate = TRUE;
		deliberate = G->TRUE_;
	}
	// float pressed = VR_HandMotionAction(self, xHand);
	pressed = qc::VR_HandMotionAction (self, xHand);
	// if(pressed)
	if (pressed != 0.0f)
	{
		// deliberate = TRUE;
		deliberate = G->TRUE_;
	}
	// float how = VR_MHOW_OTHER;
	how = 0.0f;
	// if(b.mh_thing != VR_MTHING_GUN && b.mh_thing != VR_MTHING_FIST)
	if (E (b)->mh_thing != G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && E (b)->mh_thing != G->cVR_OffHand)
	{
		// if(xKind == VR_MPT_EDGE && kind != VR_MKIND_STAB)
		if ((xKind == G->cVR_OffHand) && (kind != G->TRUE_) && !landAsStab) // (meleedisarm: checked as the stab it was)
		{
			// how = VR_MHOW_SWING;
			how = G->TRUE_;
			// else if(xKind == VR_MPT_NEAR)
		}
		else if (xKind == G->VR_ATT_DAGGER_)
		{
			// how = VR_MHOW_POMMEL;
			how = G->VR_ATT_DAGGER_;
		}
		// if((xKind == VR_MPT_EDGE || xKind == VR_MPT_FIST) && !bodyDriven && VR_Melee_PulledBack(b))
	}
	t0 = (xKind == G->cVR_OffHand) || (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t1 = !bodyDriven;
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (bayonet6: a flat-screen button blow by the hand's way, VR_Melee_FlatPulledBack)
		F (OFS_RETURN) = pressed != 0.0f && qc::VR_FlatPlay (self) != 0.0f
		                     ? VR_Melee_FlatPulledBack (self, b)
		                     : qc::VR_Melee_PulledBack (b);
	}
	if (t0 && F (OFS_RETURN))
	{
		// if(cvar_hget(cvarh_developer) >= 2)
		t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
		if (QI (t0))
		{
			// dprint("melee debug: pulled back, no blow\n");
			bi::dprint (qstr::melee_debug_pulled_back_no_blow);
		}
		// return FALSE;
		return 0.0f;
	}
	// if(!deliberate && !VR_Melee_CameFar(b, how, speed * VR_Heavy_SpeedFactor(b.mh_heavy2h) / (need * land)))
	t0 = !deliberate;
	if (QI (t0))
	{
		t1 = speed * qc::VR_Heavy_SpeedFactor (E (b)->mh_heavy2h);
		t1 = !qc::VR_Melee_CameFar (b, how, t1 / (need * land));
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!bodyDriven && !pressed && !VR_Melee_WristMoved(b, how))
	t1 = !pressed;
	t0 = (!bodyDriven) && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_Melee_WristMoved (b, how);
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!deliberate && VR_Melee_Wiggled(b))
	t0 = !deliberate;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Melee_Wiggled (b);
	}
	if (t0 && F (OFS_RETURN))
	{
		// if(cvar_hget(cvarh_developer) >= 2)
		t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
		if (QI (t0))
		{
			// dprint("melee debug: wiggled, no blow\n");
			bi::dprint (qstr::melee_debug_wiggled_no_blow_nl);
		}
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Melee_Reloading(b))
	t0 = qc::VR_Melee_Reloading (self, b) != 0.0f;
	if (QI (t0))
	{
		// if(cvar_hget(cvarh_developer) >= 2)
		t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
		if (QI (t0))
		{
			// dprint("melee debug: taken down to reload, no blow\n");
			bi::dprint (qstr::melee_debug_taken_down_to_reload);
		}
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_developer) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
	if (QI (t0))
	{
		// dprint(pressed ? "melee debug: a blow (a button's: deliberate)\n"
		if (pressed != 0.0f)
		{
			ternary_77537 = qstr::melee_debug_a_blow_a_button.id ();
			// : deliberate ? sprintf("melee debug: a blow (heavy two-handed, deliberate: arc %.2f m)\n", heavyArc) : "melee debug: a blow\n");
		}
		else
		{
			if (deliberate != 0.0f)
			{
				t0 = bi::sprintf (qstr::melee_debug_a_blow_heavy_two, heavyArc).bits ();
				ternary_77538 = QI (t0);
			}
			else
			{
				ternary_77538 = qstr::melee_debug_a_blow_nl.id ();
			}
			ternary_77537 = ternary_77538;
		}
		bi::dprint (Str (ternary_77537));
	}
	// float sspeed = speed;
	sspeed = speed;
	// float sneed = need;
	sneed = need;
	// if(b.mh_thing == VR_MTHING_SWORD && (kind == VR_MKIND_SLASH || kind == VR_MKIND_STAB) && (!b.mh_free || b.mh_free_tip))
	t0 = E (b)->mh_thing == G->TRUE_;
	if (QI (t0))
	{
		t1 = (kind == G->cVR_OffHand) || (kind == G->TRUE_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (!E (b)->mh_free) || E (b)->mh_free_tip;
	}
	if (t0 && t1)
	{
		// sspeed = vfar;
		sspeed = vfar;
		// sneed = need * (kind == VR_MKIND_STAB ? VR_MELEE_TIP_STAB : VR_MELEE_TIP_SLASH);
		if (kind == G->TRUE_ || landAsStab) // (meleedisarm: a stab made a slash lands as it did)
		{
			ternary_77541 = G->VR_MELEE_GUN_LAND_;
		}
		else
		{
			ternary_77541 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		sneed = need * ternary_77541;
	}
	// if(vr_mbody_hit != '0 0 0')
	if (qvne (G->vr_mbody_hit, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vector swung = (xKind == VR_MPT_EDGE || xKind == VR_MPT_BLUNT || xKind == VR_MPT_FIST) ? b.mh_vgrip : vp;
		t0 = (xKind == G->cVR_OffHand) || (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		if (t0 || (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
		{
			ternary_77545 = E (b)->mh_vgrip;
		}
		else
		{
			ternary_77545 = vp;
		}
		swung = ternary_77545;
		// if(sspeed == vfar && sspeed != speed)
		if ((sspeed == vfar) && (sspeed != speed))
		{
			// swung = b.mh_vfar;
			swung = E (b)->mh_vfar;
		}
		// sspeed = vlen(swung - vr_mbody_hit + vr_mbody_dmg);
		sspeed = qbi::vlen ((swung - G->vr_mbody_hit) + G->vr_mbody_dmg);
	}
	// sspeed = sspeed * VR_MELEE_STRENGTH_SPEED;
	sspeed = sspeed * G->VR_MELEE_STRENGTH_SPEED_;
	// float s = VR_MELEE_WEAKEST + (1 - VR_MELEE_WEAKEST) * (sspeed - sneed) / (sneed * (VR_MELEE_GOOD - 1)) *
	t0 = (0.5f * (sspeed - sneed)) / sneed;
	// (b.mh_curve > 0 ? b.mh_curve : 1);
	if (E (b)->mh_curve > 0.0f)
	{
		ternary_77549 = E (b)->mh_curve;
	}
	else
	{
		ternary_77549 = 1.0f;
	}
	s = G->cVR_Forcegrab_AfterFoe + (t0 * ternary_77549);
	// b.mh_kind = kind;
	b.set (&qfields::mh_kind, kind);
	// b.mh_speed = speed;
	b.set (&qfields::mh_speed, speed);
	// b.mh_dmgspeed = sspeed;
	b.set (&qfields::mh_dmgspeed, sspeed);
	// b.mh_core = min(VR_MELEE_STRONGEST, max(VR_MELEE_WEAKEST, s));
	F (OFS_RETURN) = qbi::max_ (G->cVR_Forcegrab_AfterFoe, s);
	F (OFS_RETURN) = qbi::min_ (G->VR_MELEE_STRONGEST_, F (OFS_RETURN));
	b.set (&qfields::mh_core, F (OFS_RETURN));
	// if(b.mh_heavy2h > 0 && heavyArc >= arcNeed)
	t1 = heavyArc >= arcNeed;
	if ((E (b)->mh_heavy2h > 0.0f) && t1)
	{
		// float arcStrength = cvar_hget(cvarh_vr_heavy_swing_strength) * min(1.3, 0.7 + 0.3 * heavyArc / arcNeed);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_heavy_swing_strength);
		F (OFS_PARM0) = 1.29999995f;
		F (OFS_PARM1) = 0.699999988f + ((0.300000012f * heavyArc) / arcNeed);
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (115970, 2, 57); // min
		arcStrength = t0 * F (OFS_RETURN);
		// arcStrength = VR_MELEE_WEAKEST + (arcStrength - VR_MELEE_WEAKEST) * b.mh_heavy2h;
		t1 = E (b)->mh_heavy2h;
		arcStrength = G->cVR_Forcegrab_AfterFoe + ((arcStrength - G->cVR_Forcegrab_AfterFoe) * t1);
		// b.mh_core = min(VR_MELEE_STRONGEST, max(b.mh_core, arcStrength));
		F (OFS_RETURN) = qbi::max_ (E (b)->mh_core, arcStrength);
		F (OFS_RETURN) = qbi::min_ (G->VR_MELEE_STRONGEST_, F (OFS_RETURN));
		b.set (&qfields::mh_core, F (OFS_RETURN));
	}
	// if(b.mh_heavy2h > 0 && cvar_hget(cvarh_developer) >= 2)
	if (E (b)->mh_heavy2h > 0.0f && qbi::cvar_hget (G->cvarh_developer) >= 2.0f)
	{
		// min(VR_MELEE_STRONGEST, max(VR_MELEE_WEAKEST, s)), heavyArc));
		F (OFS_RETURN) = qbi::max_ (G->cVR_Forcegrab_AfterFoe, s);
		F (OFS_RETURN) = qbi::min_ (G->VR_MELEE_STRONGEST_, F (OFS_RETURN));
		bi::dprint (bi::sprintf (qstr::melee_debug_heavy_two_handed_strength, E (b)->mh_core, F (OFS_RETURN), heavyArc));
	}
	// b.mh_strength = b.mh_core * weight;
	b.set (&qfields::mh_strength, E (b)->mh_core * weight);
	// b.mh_way = VR_Melee_Way(b, way, b.mh_thing);
	b.set (&qfields::mh_way, qc::VR_Melee_Way (self, b, way, E (b)->mh_thing));
	// return TRUE;
	return G->TRUE_;
}

// vr_melee.qc:807
float VR_Melee_DecideOn (Ent self, float xHand, Ent b, float xI, float xKind, Ent xThing, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_DecideOn);
	float t1 = F (77537); // (read before written on a path: the VM's slot)
	float toward, ternary, did0, did1, did, t0;
	glm::vec3 lineW, tctr, to, play, add, gnear, ggrip, gfar, v0;
	// vr_mclose_blade = FALSE;
	G->vr_mclose_blade = G->cVR_OffHand;
	// if(xThing != world && !b.mh_free && (b.mh_thing == VR_MTHING_SWORD || b.mh_pole > 0))
	t0 = xThing != G->world;
	if (QI (t0))
	{
		t1 = !E (b)->mh_free;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (b)->mh_thing == G->TRUE_ || E (b)->mh_pole > 0.0f;
	}
	if (t0 && t1)
	{
		// vector lineW = b.mh_far - b.mh_grip;
		lineW = E (b)->mh_far - E (b)->mh_grip;
		// if(vlen(lineW) > 0.01)
		t0 = qbi::vlen (lineW) > 0.00999999978f;
		if (QI (t0))
		{
			// vector tctr = xThing.origin + (xThing.mins + xThing.maxs) * 0.5;
			tctr = E (xThing)->origin + ((E (xThing)->mins + E (xThing)->maxs) * 0.5f);
			// vr_mclose_blade = (((tctr - b.mh_grip) * normalize(lineW)) > 0);
			v0 = tctr - E (b)->mh_grip;
			t0 = qdot (v0, qbi::normalize (lineW));
			G->vr_mclose_blade = t0 > 0.0f;
		}
		// float toward = 0;
	}
	toward = 0.0f;
	// momentummelee: what the body carries is the blade's world velocity relative to what it meets: your velocity (and
	// the lift or train you stand on, VR_Reload_CarrierVel) less the target's (a leaping fiend meets a held blade at
	// both speeds). It counts when it goes towards the struck point (toward > 0); all of it, not only that component.
	glm::vec3 rel (0.0f);
	float relSpeed = 0.0f;
	momentumKeep (b, glm::vec3 (0.0f)); // (this decision's: none unless it lands by momentum, below)
	// if(xThing != world && VR_Melee_BodyCarries(xHand, b.mh_thing))
	t0 = xThing != G->world;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Melee_BodyCarries (self, xHand, E (b)->mh_thing);
	}
	if (t0 && F (OFS_RETURN))
	{
		rel = bodyCarry (self.ofs ()); // (with a rope's swing you ride)
		if (E (xThing)->movetype != 7.0f) // (MOVETYPE_PUSH: a door or lift met is a wall, its motion not a blow)
		{
			rel = rel - E (xThing)->velocity;
		}
		relSpeed = qbi::vlen (rel);
		// (was: from your origin to the struck point, which a blade carried sideways past him, a rocket jump's or a rope's
		// pass, never went along: now from the struck point into his middle, the way the blade goes on into him)
		const glm::vec3 mid = E (xThing)->origin + (E (xThing)->mins + E (xThing)->maxs) * 0.5f;
		to = qbi::vlen (mid - xAt) >= 1.0f ? qbi::normalize (mid - xAt) : qbi::normalize (xAt - self->origin);
		t0 = qdot (rel, to);
		t0 = t0 / qc::VRMetersToUnits ();
		t1 = G->vr_hand_time_scale > 0.0f;
		if (QI (t1))
		{
			ternary = G->vr_hand_time_scale;
		}
		else
		{
			ternary = 1.0f;
		}
		toward = t0 * ternary;
	}
	// if(toward <= 0)
	if (toward <= 0.0f)
	{
		// b.mh_bodyspeed = 0;
		b.set (&qfields::mh_bodyspeed, 0.0f);
		// float did0 = VR_Melee_Decide(xHand, b, xI, xKind);
		did0 = qc::VR_Melee_Decide (self, xHand, b, xI, xKind);
		// vr_mclose_blade = FALSE;
		G->vr_mclose_blade = G->cVR_OffHand;
		// return did0;
		return did0;
	}
	// if(xKind != VR_MPT_FIST && vr_mpt_f[xI] < cvar_hget(cvarh_vr_melee_body_min_part))
	t0 = xKind != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI (t0))
	{
		qc::ArrayGet_vr_mpt_f (xI);
		t1 = F (OFS_RETURN);
		t1 = t1 < qbi::cvar_hget (G->cvarh_vr_melee_body_min_part);
	}
	if (t0 && t1)
	{
		// b.mh_bodyspeed = 0;
		b.set (&qfields::mh_bodyspeed, 0.0f);
		// float did1 = VR_Melee_Decide(xHand, b, xI, xKind);
		did1 = qc::VR_Melee_Decide (self, xHand, b, xI, xKind);
		// vr_mclose_blade = FALSE;
		G->vr_mclose_blade = G->cVR_OffHand;
		// return did1;
		return did1;
	}
	// momentummelee: the whole relative velocity, in play space (m/s), as the hand's own is
	play = qc::VR_Blow_ToPlaySpace (self, rel) * (ternary / qc::VRMetersToUnits ()); // (ternary: the hand time scale)
	// vector add = play * max(0, cvar_hget(cvarh_vr_melee_body_speed));
	add = play * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_body_speed));
	// vector gnear = b.mh_vnear, ggrip = b.mh_vgrip, gfar = b.mh_vfar;
	gnear = E (b)->mh_vnear;
	ggrip = E (b)->mh_vgrip;
	gfar = E (b)->mh_vfar;
	// vr_mbody_hit = add;
	G->vr_mbody_hit = add;
	// momentummelee: momentum (a rocket jump, a rope's swing, a fall, a leaping monster met: relative speed at least
	// vr_melee_momentum_floor u/s, above a run) strikes as a swing of that speed: its damage whole, and the decap and
	// dismember slash (VR_Decap_Slash) gets it (VR_Melee_MomentumOf). Below it (walking, running into something): as
	// before, a hit and a stick, vr_melee_body_damage of it for damage, no beheading by a run.
	const float floorU = qvr::vr_melee_momentum_floor.value;
	const bool momentum = floorU > 0.0f && relSpeed >= floorU;
	// vr_mbody_dmg = play * max(0, cvar_hget(cvarh_vr_melee_body_damage));
	G->vr_mbody_dmg = momentum ? add : play * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_body_damage));
	if (qbi::cvar_hget (G->cvarh_developer) >= 2.0f || momentumLog)
	{
		Con_Printf ("melee momentum: hand %g at %s: relative %.0f u/s (%.1f m/s, %.1f towards), floor %.0f: %s\n",
		            static_cast<double> (xHand),
		            E (xThing)->classname.c_str (),
		            static_cast<double> (relSpeed),
		            static_cast<double> (qbi::vlen (play)),
		            static_cast<double> (toward),
		            static_cast<double> (floorU),
		            momentum ? "momentum, a swing's" : "a carry");
	}
	// b.mh_vnear = gnear + add;
	b.set (&qfields::mh_vnear, gnear + add);
	// b.mh_vgrip = ggrip + add;
	b.set (&qfields::mh_vgrip, ggrip + add);
	// b.mh_vfar = gfar + add;
	b.set (&qfields::mh_vfar, gfar + add);
	// b.mh_bodyspeed = toward;
	b.set (&qfields::mh_bodyspeed, qbi::vlen (play));
	// float did = VR_Melee_Decide(xHand, b, xI, xKind);
	did = qc::VR_Melee_Decide (self, xHand, b, xI, xKind);
	// vr_mclose_blade = FALSE;
	G->vr_mclose_blade = G->cVR_OffHand;
	if (did != 0.0f)
	{
		momentumKeep (b, momentum ? add : glm::vec3 (0.0f));
	}
	// b.mh_vnear = gnear;
	b.set (&qfields::mh_vnear, gnear);
	// b.mh_vgrip = ggrip;
	b.set (&qfields::mh_vgrip, ggrip);
	// b.mh_vfar = gfar;
	b.set (&qfields::mh_vfar, gfar);
	// vr_mbody_hit = '0 0 0';
	G->vr_mbody_hit = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_mbody_dmg = '0 0 0';
	G->vr_mbody_dmg = glm::vec3 (0.0f, 0.0f, 0.0f);
	// return did;
	return did;
}

// vr_melee.qc:863
float VR_Melee_SlapLands (Ent b, Ent xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_SlapLands);
	float t1 = F (79170); // (read before written on a path: the VM's slot)
	float t0, t2;
	// return b.mh_kind != VR_MKIND_SLAP || (xEnt.takedamage && !xEnt.vr_gib);
	t0 = E (b)->mh_kind != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (!QI (t0))
	{
		t1 = E (xEnt)->takedamage;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = !E (xEnt)->vr_gib;
		}
		t1 = t1 && t2;
	}
	return t0 || t1;
}

// vr_melee.qc:875
float VR_Melee_Multi (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Multi);
	float t1 = F (79170); // (read before written on a path: the VM's slot)
	float t0;
	// return (b.mh_thing != VR_MTHING_FIST) && (b.mh_thing != VR_MTHING_NONE);
	t0 = E (b)->mh_thing != G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = E (b)->mh_thing != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	return t0 && t1;
}

// vr_melee.qc:880
float VR_Melee_HitHas (Ent b, Ent xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HitHas);
	float n, t0;
	int t1 = I (79170); // (read before written on a path: the VM's slot)
	int t2 = I (79171); // (read before written on a path: the VM's slot)
	// float n = b.mh_hit_n;
	n = E (b)->mh_hit_n;
	// return ((n > 0) && (b.mh_hit_e0 == xEnt)) || ((n > 1) && (b.mh_hit_e1 == xEnt)) ||
	t0 = n > 0.0f;
	if (QI (t0))
	{
		t1 = QI (E (b)->mh_hit_e0 == xEnt);
	}
	t0 = t0 && QF (t1);
	if (!QI (t0))
	{
		t1 = QI (n > 1.0f);
		if (t1)
		{
			t2 = QI (E (b)->mh_hit_e1 == xEnt);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// ((n > 2) && (b.mh_hit_e2 == xEnt)) || ((n > 3) && (b.mh_hit_e3 == xEnt)) ||
		t1 = QI (n > 2.0f);
		if (t1)
		{
			t2 = QI (E (b)->mh_hit_e2 == xEnt);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (n > 3.0f);
		if (t1)
		{
			t2 = QI (E (b)->mh_hit_e3 == xEnt);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// ((n > 4) && (b.mh_hit_e4 == xEnt)) || ((n > 5) && (b.mh_hit_e5 == xEnt)) ||
		t1 = QI (n > 4.0f);
		if (t1)
		{
			t2 = QI (E (b)->mh_hit_e4 == xEnt);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (n > 5.0f);
		if (t1)
		{
			t2 = QI (E (b)->mh_hit_e5 == xEnt);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// ((n > 6) && (b.mh_hit_e6 == xEnt)) || ((n > 7) && (b.mh_hit_e7 == xEnt));
		t1 = QI (n > 6.0f);
		if (t1)
		{
			t2 = QI (E (b)->mh_hit_e6 == xEnt);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (n > 7.0f);
		if (t1)
		{
			t2 = QI (E (b)->mh_hit_e7 == xEnt);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	return t0 || QF (t1);
}

// vr_melee.qc:889
void VR_Melee_HitAdd (Ent b, Ent xEnt, float xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HitAdd);
	float t0, t1;
	// if(VR_Melee_HitHas(b, xEnt) || (b.mh_hit_n >= VR_MELEE_MULTI_LIST))
	t0 = qc::VR_Melee_HitHas (b, xEnt);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (b)->mh_hit_n >= G->FL_CLIENT_;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(b.mh_hit_n == 0)      b.mh_hit_e0 = xEnt;
	switch (qcpp_case (E (b)->mh_hit_n))
	{
		case 0:
			b.set (&qfields::mh_hit_e0, xEnt);
			// else if(b.mh_hit_n == 1) b.mh_hit_e1 = xEnt;
			break;
		case 1:
			b.set (&qfields::mh_hit_e1, xEnt);
			// else if(b.mh_hit_n == 2) b.mh_hit_e2 = xEnt;
			break;
		case 2:
			b.set (&qfields::mh_hit_e2, xEnt);
			// else if(b.mh_hit_n == 3) b.mh_hit_e3 = xEnt;
			break;
		case 3:
			b.set (&qfields::mh_hit_e3, xEnt);
			// else if(b.mh_hit_n == 4) b.mh_hit_e4 = xEnt;
			break;
		case 4:
			b.set (&qfields::mh_hit_e4, xEnt);
			// else if(b.mh_hit_n == 5) b.mh_hit_e5 = xEnt;
			break;
		case 5:
			b.set (&qfields::mh_hit_e5, xEnt);
			// else if(b.mh_hit_n == 6) b.mh_hit_e6 = xEnt;
			break;
		case 6:
			b.set (&qfields::mh_hit_e6, xEnt);
			// else                     b.mh_hit_e7 = xEnt;
			break;
		default:
			b.set (&qfields::mh_hit_e7, xEnt);
			// b.mh_hit_n = b.mh_hit_n + 1;
			break;
	}
	b.set (&qfields::mh_hit_n, E (b)->mh_hit_n + 1.0f);
	// if(!xGib)
	if (!QI (xGib))
	{
		// b.mh_hit_cap = b.mh_hit_cap + 1;
		b.set (&qfields::mh_hit_cap, E (b)->mh_hit_cap + 1.0f);
	}
	// };
}

// vr_melee.qc:911
void VR_Melee_HitClear (Ent b)
{
	const FnFrame frame (fnum::VR_Melee_HitClear);
	// b.mh_hit_n = 0;
	b.set (&qfields::mh_hit_n, 0.0f);
	// b.mh_hit_cap = 0;
	b.set (&qfields::mh_hit_cap, 0.0f);
	// b.mh_hit_world = FALSE;
	b.set (&qfields::mh_hit_world, 0.0f);
	// };
}

// vr_melee.qc:921
float VR_Melee_MultiRoom (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_MultiRoom);
	float most, t0, t1;
	// float most = min(VR_MELEE_MULTI_MOST, max(1, floor(cvar_hget(cvarh_vr_melee_multi_max))));
	most = qbi::min_ (G->QVR_HS_RIGHT_HIP_HOLSTER_,
	                  qbi::max_ (1.0f, qbi::floor (qbi::cvar_hget (G->cvarh_vr_melee_multi_max))));
	// return ((b.mh_hit_n > 0) || b.mh_hit_world) && (b.mh_hit_cap < most) && (b.mh_hit_n < VR_MELEE_MULTI_LIST);
	t1 = E (b)->mh_hit_world;
	t0 = (E (b)->mh_hit_n > 0.0f) || t1;
	if (QI (t0))
	{
		t1 = E (b)->mh_hit_cap < most;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (b)->mh_hit_n < G->FL_CLIENT_;
	}
	return t0 && t1;
}

// vr_melee.qc:931
float VR_Melee_Armed (Ent self, float xHand, Ent b, Ent xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Armed);
	float t0, t4, t5;
	// if(VR_Ragdoll_HandSpares(xEnt, self, xHand))
	t0 = qc::VR_Ragdoll_HandSpares (xEnt, self, xHand) != 0.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VRGetMeleeHitSoundPlayed(xHand))
	t5 = self->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand);
	if (!QI ((self->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + t5))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(VR_Melee_Multi(b))
	t4 = qc::VR_Melee_Multi (b) != 0.0f;
	if (QI (t4))
	{
		// return VR_Melee_MultiRoom(b) && !VR_Melee_HitHas(b, xEnt);
		t4 = qc::VR_Melee_MultiRoom (b);
		t5 = t4 != 0.0f;
		if (QI (t5))
		{
			t5 = !qc::VR_Melee_HitHas (b, xEnt);
		}
		return t4 && t5;
	}
	// return b.mh_hit_ent != world && xEnt != b.mh_hit_ent;
	t4 = E (b)->mh_hit_ent != G->world;
	if (QI (t4))
	{
		t5 = xEnt != E (b)->mh_hit_ent;
	}
	return t4 && t5;
}

// vr_melee.qc:950
float VR_Melee_WallArmed (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WallArmed);
	float t4, t5;
	// if(!VRGetMeleeHitSoundPlayed(xHand))
	if (!QI ((self->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	         (self->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Melee_Multi(b) && !b.mh_hit_world && b.mh_hit_n > 0;
	t4 = qc::VR_Melee_Multi (b);
	t5 = t4 != 0.0f;
	if (QI (t5))
	{
		t5 = !E (b)->mh_hit_world;
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		t5 = E (b)->mh_hit_n > 0.0f;
	}
	return t4 && t5;
}

// vr_melee.qc:961
void VR_Melee_Rearm (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Rearm);
	float rearm, t4, t5;
	glm::vec3 v;
	// if(!VRGetMeleeHitSoundPlayed(xHand) || VR_PlayerTime() < b.mh_hit_time + 0.1)
	t5 = self->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand);
	t4 = !((self->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + t5);
	if (!QI (t4))
	{
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		t5 = F (OFS_RETURN) < (E (b)->mh_hit_time + 0.100000001f);
	}
	if (t4 || t5)
	{
		// return;
		return;
	}
	// float rearm = b.mh_fast < VR_Melee_MinSpeedOf(b) * VR_MELEE_REARM_SLOW;
	t4 = E (b)->mh_fast;
	F (OFS_RETURN) = qc::VR_Melee_MinSpeedOf (b);
	t5 = F (OFS_RETURN) * G->cVR_Forcegrab_AfterFoe;
	rearm = t4 < t5;
	// if(!rearm && VR_PlayerTime() - b.mh_hit_touch > VR_MELEE_REARM_OUT)
	t4 = !rearm;
	if (QI (t4))
	{
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		t5 = (F (OFS_RETURN) - E (b)->mh_hit_touch) > G->VR_MELEE_RELOAD_FROM_;
	}
	if (t4 && t5)
	{
		// if(VR_PlayerTime() - b.mh_hit_time > VR_MELEE_REARM_TIME)
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		if ((F (OFS_RETURN) - E (b)->mh_hit_time) > G->VR_MELEE_POMMEL_SWORD_)
		{
			// rearm = TRUE;
			rearm = G->TRUE_;
			// else if(b.mh_hit_dir != '0 0 0')
		}
		else if (qvne (E (b)->mh_hit_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// vector v = b.mh_vfar;
			v = E (b)->mh_vfar;
			// if(vlen(b.mh_vgrip) > vlen(v))
			t4 = qbi::vlen (E (b)->mh_vgrip);
			t4 = t4 > qbi::vlen (v);
			if (QI (t4))
			{
				// v = b.mh_vgrip;
				v = E (b)->mh_vgrip;
			}
			// rearm = normalize(v) * b.mh_hit_dir < VR_MELEE_REARM_TURN;
			rearm = qdot (qbi::normalize (v), E (b)->mh_hit_dir) < G->VR_MELEE_REARM_TURN_;
		}
		// if(rearm)
	}
	if (rearm != 0.0f)
	{
		// VRSetMeleeHitSoundPlayed(xHand, FALSE);
		qc::VRSetMeleeHitSoundPlayed (self, xHand, G->cVR_OffHand);
		// b.mh_hit_ent = world;
		b.set (&qfields::mh_hit_ent, G->world);
		// VR_Melee_HitClear(b);
		qc::VR_Melee_HitClear (b);
	}
	// };
}

// vr_melee.qc:996
float VR_Melee_WallTaken (Ent self, glm::vec3 xP0, glm::vec3 xP1, glm::vec3 xNormal, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WallTaken);
	float taken, t0;
	int ternary;
	glm::vec3 d, off;
	// vector d = normalize(xP1 - xP0);
	d = qbi::normalize (xP1 - xP0);
	// if(d_z >= VR_MELEE_WALL_DOWN)
	if (d.z >= G->VR_MELEE_PULLBACK_)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(vr_melee_wallwin <= 0 && xNormal_z >= VR_MELEE_FLOOR)
	if ((G->vr_melee_wallwin <= 0.0f) && (xNormal.z >= G->VR_SLAP_RADIAL_))
	{
		// taken = FALSE;
		taken = G->cVR_OffHand;
		// else if(xNormal_z >= VR_MELEE_FLOOR)
	}
	else if (xNormal.z >= G->VR_SLAP_RADIAL_)
	{
		// vector off = xAt - VRGetHeadPos(self);
		off = xAt - qc::VRGetHeadPos (self);
		// off_z = 0;
		off.z = 0.0f;
		// taken = off * VRForwardOf('0 1 0' * self.v_viewangle_y) >= VR_MELEE_FLOOR_AHEAD * VRMetersToUnits();
		t0 = qdot (off, qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y));
		F (OFS_RETURN) = qc::VRMetersToUnits ();
		taken = t0 >= (G->VR_MELEE_POMMEL_RUN_ * F (OFS_RETURN));
		// else
		// taken = d * xNormal <= -VR_MELEE_WALL_INTO;
	}
	else
	{
		taken = qdot (d, xNormal) <= -0.25f;
		// if(cvar_hget(cvarh_developer) >= 2)
	}
	t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
	if (QI (t0))
	{
		// -(d * xNormal), taken ? "strikes" : "passes"));
		t0 = 0.0f - qdot (d, xNormal);
		if (taken != 0.0f)
		{
			ternary = qstr::strikes.id ();
		}
		else
		{
			ternary = qstr::passes.id ();
		}
		bi::dprint (bi::sprintf (qstr::melee_debug_going_down_at_2f, d.z, xNormal, t0, ternary));
	}
	// return taken;
	return taken;
}

// vr_melee.qc:1030
float VR_Melee_WallInto (Ent self, Ent b, float xI, glm::vec3 xP0, glm::vec3 xP1, glm::vec3 xNormal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WallInto);
	float t1 = F (77519); // (read before written on a path: the VM's slot)
	float f, swept, t0;
	glm::vec3 nrm, before;
	// vector nrm = VR_Blow_ToPlaySpace(xNormal);
	nrm = qc::VR_Blow_ToPlaySpace (self, xNormal);
	// float f = vr_mpt_f[xI];
	f = (qc::ArrayGet_vr_mpt_f (xI), F (OFS_RETURN));
	// vector before = b.mh_vgrip_last + (b.mh_vfar_last - b.mh_vgrip_last) * f;
	before = E (b)->mh_vgrip_last + ((E (b)->mh_vfar_last - E (b)->mh_vgrip_last) * f);
	// if(f < 0 && !b.mh_free)
	t0 = f < 0.0f;
	if (QI (t0))
	{
		t1 = !E (b)->mh_free;
	}
	if (t0 && t1)
	{
		// before = b.mh_vnear_last;
		before = E (b)->mh_vnear_last;
	}
	// float swept = 0;
	swept = 0.0f;
	// if(b.mh_dt > 0)
	if (E (b)->mh_dt > 0.0f)
	{
		// swept = (xP1 - xP0) * xNormal / (b.mh_dt * VRMetersToUnits());
		t0 = qdot (xP1 - xP0, xNormal);
		t1 = E (b)->mh_dt;
		t1 = t1 * qc::VRMetersToUnits ();
		swept = t0 / t1;
	}
	// return min(min(VR_Melee_PointVel(b, f) * nrm, before * nrm), swept) * -1;
	t0 = qdot (qc::VR_Melee_PointVel (b, f), nrm);
	t0 = qbi::min_ (qbi::min_ (t0, qdot (before, nrm)), swept) * -1.0f;
	return t0;
}

// vr_melee.qc:1050
float VR_Melee_WallEntered (Ent self, Ent b, float xI, glm::vec3 xP0, glm::vec3 xP1, glm::vec3 xNormal, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WallEntered);
	float into, again, t0, t1;
	// if(!VR_Melee_WallTaken(xP0, xP1, xNormal, xAt))
	t0 = qc::VR_Melee_WallTaken (self, xP0, xP1, xNormal, xAt);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float into = VR_Melee_WallInto(b, xI, xP0, xP1, xNormal);
	into = qc::VR_Melee_WallInto (self, b, xI, xP0, xP1, xNormal);
	// if(vr_melee_wallwin <= 0)
	if (G->vr_melee_wallwin <= 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(into < VR_MELEE_WALL_ENTRY * VR_Melee_MinSpeedOf(b))
	F (OFS_RETURN) = qc::VR_Melee_MinSpeedOf (b);
	if (into < (G->cVR_Forcegrab_AfterFoe * F (OFS_RETURN)))
	{
		// if(cvar_hget(cvarh_developer) >= 2)
		t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
		if (QI (t0))
		{
			// dprint(sprintf("melee debug: %s brushes a wall, into it at %.1f m/s\n", vr_mpt_name[xI], into));
			qc::ArrayGet_vr_mpt_name (xI);
			bi::dprint (bi::sprintf (qstr::melee_debug_s_brushes_a_wall, F (OFS_RETURN), into));
		}
		// return FALSE;
		return 0.0f;
	}
	// float again = VR_PlayerTime() - b.mh_wall_time <= vr_melee_wallwin;
	F (OFS_RETURN) = qc::VR_PlayerTime ();
	again = (F (OFS_RETURN) - E (b)->mh_wall_time) <= G->vr_melee_wallwin;
	// b.mh_wall_time = VR_PlayerTime();
	b.set (&qfields::mh_wall_time, qc::VR_PlayerTime ());
	// b.mh_wall_n = xNormal;
	b.set (&qfields::mh_wall_n, xNormal);
	// if(again && vlen(b.mh_wall_vgrip) >= max(vlen(b.mh_vgrip), vlen(b.mh_vgrip_last)))
	t0 = again != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::vlen (E (b)->mh_wall_vgrip);
		t1 = qbi::vlen (E (b)->mh_vgrip);
		t0 = t0 >= qbi::max_ (t1, qbi::vlen (E (b)->mh_vgrip_last));
	}
	if (again && t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// b.mh_wall_vnear = b.mh_vnear;
	b.set (&qfields::mh_wall_vnear, E (b)->mh_vnear);
	// b.mh_wall_vgrip = b.mh_vgrip;
	b.set (&qfields::mh_wall_vgrip, E (b)->mh_vgrip);
	// b.mh_wall_vfar = b.mh_vfar;
	b.set (&qfields::mh_wall_vfar, E (b)->mh_vfar);
	// if(vlen(b.mh_vgrip_last) > vlen(b.mh_vgrip))
	t0 = qbi::vlen (E (b)->mh_vgrip_last);
	t0 = t0 > qbi::vlen (E (b)->mh_vgrip);
	if (QI (t0))
	{
		// b.mh_wall_vnear = b.mh_vnear_last;
		b.set (&qfields::mh_wall_vnear, E (b)->mh_vnear_last);
		// b.mh_wall_vgrip = b.mh_vgrip_last;
		b.set (&qfields::mh_wall_vgrip, E (b)->mh_vgrip_last);
		// b.mh_wall_vfar = b.mh_vfar_last;
		b.set (&qfields::mh_wall_vfar, E (b)->mh_vfar_last);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_melee.qc:1093
float VR_Melee_WallDecide (Ent self, float xHand, Ent b, float xI)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WallDecide);
	float landed, t0, t1;
	glm::vec3 vnear, vgrip, vfar;
	// vector vnear = b.mh_vnear;
	vnear = E (b)->mh_vnear;
	// vector vgrip = b.mh_vgrip;
	vgrip = E (b)->mh_vgrip;
	// vector vfar = b.mh_vfar;
	vfar = E (b)->mh_vfar;
	// if(vr_melee_wallwin <= 0)
	if (G->vr_melee_wallwin <= 0.0f)
	{
		// return VR_Melee_Decide(xHand, b, xI, vr_mpt_kind[xI]);
		qc::ArrayGet_vr_mpt_kind (xI);
		return qc::VR_Melee_Decide (self, xHand, b, xI, F (OFS_RETURN));
	}
	// if(vlen(b.mh_wall_vgrip) > vlen(vgrip))
	t0 = qbi::vlen (E (b)->mh_wall_vgrip);
	t0 = t0 > qbi::vlen (vgrip);
	if (QI (t0))
	{
		// b.mh_vnear = b.mh_wall_vnear;
		b.set (&qfields::mh_vnear, E (b)->mh_wall_vnear);
		// b.mh_vgrip = b.mh_wall_vgrip;
		b.set (&qfields::mh_vgrip, E (b)->mh_wall_vgrip);
		// b.mh_vfar = b.mh_wall_vfar;
		b.set (&qfields::mh_vfar, E (b)->mh_wall_vfar);
	}
	// if(cvar_hget(cvarh_developer) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
	if (QI (t0))
	{
		// VR_PlayerTime() - b.mh_wall_time, vlen(b.mh_wall_vgrip), vlen(vgrip)));
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		t0 = F (OFS_RETURN) - E (b)->mh_wall_time;
		t1 = qbi::vlen (E (b)->mh_wall_vgrip);
		F (OFS_RETURN) = qbi::vlen (vgrip);
		bi::dprint (bi::sprintf (qstr::melee_debug_a_wall_met_2f, t0, t1, F (OFS_RETURN)));
	}
	// float landed = VR_Melee_Decide(xHand, b, xI, vr_mpt_kind[xI]);
	qc::ArrayGet_vr_mpt_kind (xI);
	landed = qc::VR_Melee_Decide (self, xHand, b, xI, F (OFS_RETURN));
	// b.mh_vnear = vnear;
	b.set (&qfields::mh_vnear, vnear);
	// b.mh_vgrip = vgrip;
	b.set (&qfields::mh_vgrip, vgrip);
	// b.mh_vfar = vfar;
	b.set (&qfields::mh_vfar, vfar);
	// return landed;
	return landed;
}

// vr_melee.qc:1125
float VR_Melee_WallHeld (Ent self, Ent b, float xI, glm::vec3 xP0, glm::vec3 xP1, float xR)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WallHeld);
	float t1 = F (77509); // (read before written on a path: the VM's slot)
	float t0;
	bool t2;
	// if(vr_melee_wallwin <= 0 || vr_mpt_kind[xI] == VR_MPT_GRIP || VR_PlayerTime() - b.mh_wall_time > vr_melee_wallwin ||
	t0 = G->vr_melee_wallwin <= 0.0f;
	if (!QI (t0))
	{
		qc::ArrayGet_vr_mpt_kind (xI);
		t1 = F (OFS_RETURN) == G->TRUE_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		t1 = (F (OFS_RETURN) - E (b)->mh_wall_time) > G->vr_melee_wallwin;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// normalize(xP1 - xP0) * b.mh_wall_n > VR_MELEE_WALL_LEAVE)
		t1 = qdot (qbi::normalize (xP1 - xP0), E (b)->mh_wall_n) > G->cVR_Forcegrab_AfterFoe;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// traceline(b.mh_grip, xP1, TRUE, self);
	bi::traceline (E (b)->mh_grip, xP1, G->TRUE_, self);
	// if(trace_startsolid || trace_fraction >= 1)
	if (G->trace_startsolid || (G->trace_fraction >= 1.0f))
	{
		// if(trace_startsolid)
		if (G->trace_startsolid != 0.0f)
		{
			// return FALSE; // (the hand itself in it)
			return 0.0f;
		}
		// traceline(xP1, xP1 - b.mh_wall_n * (xR + 1), TRUE, self);
		bi::traceline (xP1, xP1 - (E (b)->mh_wall_n * (xR + 1.0f)), G->TRUE_, self);
		// if(trace_startsolid || trace_fraction >= 1)
		if (G->trace_startsolid || (G->trace_fraction >= 1.0f))
		{
			// return FALSE;
			return 0.0f;
		}
		// if(trace_plane_normal * b.mh_wall_n < VR_MELEE_WALL_SAME || (VR_Blow_Strikable(trace_ent) && !VR_Blow_StrikesAsWall(trace_ent)))
	}
	t0 = qdot (G->trace_plane_normal, E (b)->mh_wall_n) < G->VR_SLAP_RADIAL_;
	if (!QI (t0))
	{
		t1 = qc::VR_Blow_Strikable (self, G->trace_ent);
		t2 = t1 != 0.0f;
		if (t2)
		{
			t2 = !qc::VR_Blow_StrikesAsWall (G->trace_ent);
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// trace_fraction = 1;
	G->trace_fraction = 1.0f;
	// return TRUE;
	return G->TRUE_;
}

// vr_melee.qc:1155
void VR_Melee_WallLeft (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WallLeft);
	float off, t0;
	// if(!b.mh_wall_on)
	if (!QI (E (b)->mh_wall_on))
	{
		// return;
		return;
	}
	// float off = min(min(b.mh_near * b.mh_wall_bn, b.mh_grip * b.mh_wall_bn), b.mh_far * b.mh_wall_bn) - b.mh_wall_bd;
	t0 = qdot (E (b)->mh_near, E (b)->mh_wall_bn);
	off = qbi::min_ (qbi::min_ (t0, qdot (E (b)->mh_grip, E (b)->mh_wall_bn)), qdot (E (b)->mh_far, E (b)->mh_wall_bn)) -
	      E (b)->mh_wall_bd;
	// if(off >= VR_MELEE_WALL_OFF * VRMetersToUnits())
	F (OFS_RETURN) = qc::VRMetersToUnits ();
	if (off >= (G->VR_CARRY_GRIP_WINDOW_ * F (OFS_RETURN)))
	{
		// b.mh_wall_on = FALSE;
		b.set (&qfields::mh_wall_on, 0.0f);
	}
	// };
}

// vr_melee.qc:1174
float VR_Melee_WallFresh (Ent b, glm::vec3 xNormal, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WallFresh);
	float t1 = F (79191); // (read before written on a path: the VM's slot)
	float fresh, t0;
	int why;
	// if(vr_melee_wallwin <= 0 || b.mh_wall_blow <= 0 || xNormal * b.mh_wall_bn < VR_MELEE_WALL_SAME ||
	t0 = G->vr_melee_wallwin <= 0.0f;
	if (!QI (t0))
	{
		t1 = E (b)->mh_wall_blow <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qdot (xNormal, E (b)->mh_wall_bn) < G->VR_SLAP_RADIAL_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// fabs(xAt * b.mh_wall_bn - b.mh_wall_bd) > 4)
		t1 = qbi::fabs (qdot (xAt, E (b)->mh_wall_bn) - E (b)->mh_wall_bd) > 4.0f;
	}
	if (t0 || t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float fresh = TRUE;
	fresh = G->TRUE_;
	// string why = "";
	why = qstr::empty.id ();
	// if(b.mh_wall_on)
	if (E (b)->mh_wall_on != 0.0f)
	{
		// fresh = FALSE;
		fresh = G->cVR_OffHand;
		// why = "the weapon still on it";
		why = qstr::the_weapon_still_on_it.id ();
		// else if(VR_PlayerTime() - b.mh_wall_blow < VR_MELEE_WALL_FOLLOW && b.mh_speed < VR_MELEE_WALL_WEAKER * b.mh_wall_bspeed)
	}
	else
	{
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		if ((F (OFS_RETURN) - E (b)->mh_wall_blow) < G->VR_MELEE_CROWBAR_HOOK_ &&
		    E (b)->mh_speed < (G->VR_MELEE_POMMEL_SWORD_ * E (b)->mh_wall_bspeed))
		{
			// fresh = FALSE;
			fresh = G->cVR_OffHand;
			// why = sprintf("%.1f m/s after %.1f, %.2f s ago", b.mh_speed, b.mh_wall_bspeed, VR_PlayerTime() - b.mh_wall_blow);
			F (OFS_RETURN) = qc::VR_PlayerTime ();
			why = bi::sprintf (qstr::n1f_m_s_after_1f_2f, E (b)->mh_speed, E (b)->mh_wall_bspeed, F (OFS_RETURN) - E (b)->mh_wall_blow)
			          .id ();
		}
		// if(!fresh && cvar_hget(cvarh_developer) >= 2)
	}
	if (!fresh && qbi::cvar_hget (G->cvarh_developer) >= 2.0f)
	{
		// dprint(sprintf("melee debug: the wall struck again by the same swing (%s): no blow\n", why));
		bi::dprint (bi::sprintf (qstr::melee_debug_the_wall_struck_again, why));
	}
	// return fresh;
	return fresh;
}

// vr_melee.qc:1204
float VR_Melee_BoxTarget (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_BoxTarget);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t2 = F (77502); // (read before written on a path: the VM's slot)
	float t0, t3;
	// return e.solid == SOLID_SLIDEBOX || e.solid == SOLID_BBOX ||
	t0 = E (e)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (!QI (t0))
	{
		t1 = E (e)->solid == G->VR_ATT_DAGGER_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (e.solid == SOLID_NOT_BUT_TOUCHABLE && e.vr_knockdown == 1 && e.health > 0 && (e.flags & FL_MONSTER)) ||
		t1 = E (e)->solid == G->AID_LAVA_NAILS_;
		if (QI (t1))
		{
			t2 = E (e)->vr_knockdown == 1.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (e)->health > 0.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		}
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (e.solid == SOLID_NOT_BUT_TOUCHABLE && (e.vr_gib || e.vr_cratekind == 3) && e.carry_player == world &&
		t1 = E (e)->solid == G->AID_LAVA_NAILS_;
		if (QI (t1))
		{
			t2 = E (e)->vr_gib;
			t3 = t2 != 0.0f;
			if (!QI (t3))
			{
				t3 = E (e)->vr_cratekind == 3.0f;
			}
			t2 = t2 || t3;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (e)->carry_player == G->world;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			// (!VR_SmallGib_BlowSpared(e) || VR_SmallGib_BlowBursts(e)));
			t2 = !qc::VR_SmallGib_BlowSpared (e) || qc::VR_SmallGib_BlowBursts (e);
		}
		t1 = t1 && t2;
	}
	return t0 || t1;
}

// vr_melee.qc:1216
float VR_Melee_CorpseTarget (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_CorpseTarget);
	float t0, t1;
	// return (e.solid == SOLID_NOT_BUT_TOUCHABLE) && e.takedamage && ((e.vr_corpse == 2) || e.vr_corpse_dying) &&
	t1 = E (e)->takedamage;
	t0 = (E (e)->solid == G->AID_LAVA_NAILS_) && t1;
	if (QI (t0))
	{
		t1 = (E (e)->vr_corpse == 2.0f) || E (e)->vr_corpse_dying;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// !e.vr_gib && (e.health <= 0) && cvar_hget(cvarh_vr_corpse_gib);
		t1 = !E (e)->vr_gib;
	}
	t0 = (t0 && t1) && E (e)->health <= 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_corpse_gib);
	}
	return t0 && F (OFS_RETURN);
}

// vr_melee.qc:1224
float VR_Melee_StartsIn (Ent e, glm::vec3 xP0, glm::vec3 xP1, float xR)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_StartsIn);
	float t0;
	glm::vec3 pad, v0;
	// if(!VR_Melee_BoxTarget(e))
	t0 = qc::VR_Melee_BoxTarget (e);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(hitmodel_target(e))
	t0 = bi::hitmodel_target (e) != 0.0f;
	if (QI (t0))
	{
		// return hitmodel_segment(e, xP0, xP1, xR, HITCLASS_MELEE) == 0;
		t0 = bi::hitmodel_segment (e, xP0, xP1, xR, G->VR_ATT_DAGGER_) == 0.0f;
		return t0;
	}
	// vector pad = '1 1 1' * xR;
	pad = glm::vec3 (1.0f, 1.0f, 1.0f) * xR;
	// return VR_SegmentBox(xP0, xP1, e.origin + e.mins - pad, e.origin + e.maxs + pad) == 0;
	v0 = (E (e)->origin + E (e)->mins) - pad;
	t0 = qc::VR_SegmentBox (xP0, xP1, v0, (E (e)->origin + E (e)->maxs) + pad) == 0.0f;
	return t0;
}

// vr_melee.qc:1244
float VR_Melee_PunchedIn (Ent e, float xKind, glm::vec3 xP0, glm::vec3 xP1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_PunchedIn);
	float t1 = F (79191); // (read before written on a path: the VM's slot)
	float nearer, t0;
	glm::vec3 mid;
	// if(xKind != VR_MPT_FIST)
	if (xKind != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector mid = (e.absmin + e.absmax) * 0.5;
	mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	// float nearer = vlen(xP0 - mid) - vlen(xP1 - mid);
	t0 = qbi::vlen (xP0 - mid);
	nearer = t0 - qbi::vlen (xP1 - mid);
	// return nearer > 0.5 && nearer >= 0.5 * vlen(xP1 - xP0);
	t0 = nearer > 0.5f;
	if (QI (t0))
	{
		t1 = 0.5f * qbi::vlen (xP1 - xP0);
		t1 = nearer >= t1;
	}
	return t0 && t1;
}

// vr_melee.qc:1275
void VR_Melee_RibAdd (glm::vec3 xP0, glm::vec3 xP1, float xI, float xR)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_RibAdd);
	float t0;
	// if(vr_rib_n >= VR_MELEE_RIBS)
	if (G->vr_rib_n >= G->VR_MELEE_RIBS_)
	{
		// return;
		return;
	}
	// vr_rib_p0[vr_rib_n] = xP0;
	qc::ArraySet_vr_rib_p0 ((G->vr_rib_n * 3.0f) / 3.0f, xP0);
	// vr_rib_p1[vr_rib_n] = xP1;
	qc::ArraySet_vr_rib_p1 ((G->vr_rib_n * 3.0f) / 3.0f, xP1);
	// vr_rib_i[vr_rib_n] = xI;
	qc::ArraySet_vr_rib_i (G->vr_rib_n, xI);
	// vr_rib_r[vr_rib_n] = xR;
	qc::ArraySet_vr_rib_r (G->vr_rib_n, xR);
	// vr_rib_n = vr_rib_n + 1;
	G->vr_rib_n = G->vr_rib_n + 1.0f;
	// vr_rib_rmax = max(vr_rib_rmax, xR);
	G->vr_rib_rmax = qbi::max_ (G->vr_rib_rmax, xR);
	// vr_rib_lo_x = min(vr_rib_lo_x, min(xP0_x, xP1_x) - xR);
	t0 = qbi::min_ (xP0.x, xP1.x) - xR;
	G->vr_rib_lo.x = qbi::min_ (G->vr_rib_lo.x, t0);
	// vr_rib_lo_y = min(vr_rib_lo_y, min(xP0_y, xP1_y) - xR);
	t0 = qbi::min_ (xP0.y, xP1.y) - xR;
	G->vr_rib_lo.y = qbi::min_ (G->vr_rib_lo.y, t0);
	// vr_rib_lo_z = min(vr_rib_lo_z, min(xP0_z, xP1_z) - xR);
	t0 = qbi::min_ (xP0.z, xP1.z) - xR;
	G->vr_rib_lo.z = qbi::min_ (G->vr_rib_lo.z, t0);
	// vr_rib_hi_x = max(vr_rib_hi_x, max(xP0_x, xP1_x) + xR);
	t0 = qbi::max_ (xP0.x, xP1.x) + xR;
	G->vr_rib_hi.x = qbi::max_ (G->vr_rib_hi.x, t0);
	// vr_rib_hi_y = max(vr_rib_hi_y, max(xP0_y, xP1_y) + xR);
	t0 = qbi::max_ (xP0.y, xP1.y) + xR;
	G->vr_rib_hi.y = qbi::max_ (G->vr_rib_hi.y, t0);
	// vr_rib_hi_z = max(vr_rib_hi_z, max(xP0_z, xP1_z) + xR);
	t0 = qbi::max_ (xP0.z, xP1.z) + xR;
	G->vr_rib_hi.z = qbi::max_ (G->vr_rib_hi.z, t0);
	// };
}

// vr_melee.qc:1297
float VR_Melee_HeadLines (float xLo, float xHi, float xIn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HeadLines);
	float span, t0;
	// float span = xHi - xLo - 2 * xIn;
	span = (xHi - xLo) - (2.0f * xIn);
	// if(span <= 0 || xIn <= 0)
	if ((span <= 0.0f) || (xIn <= 0.0f))
	{
		// return 1;
		return 1.0f;
	}
	// return min(VR_MELEE_HEAD_MOST, 1 + ceil(span / xIn));
	t0 = 1.0f + qbi::ceil (span / xIn);
	return qbi::min_ (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, t0);
}

// vr_melee.qc:1308
float VR_Melee_HeadAt (float xLo, float xHi, float xIn, float xK, float xN)
{
	const FnFrame frame (fnum::VR_Melee_HeadAt);
	float t1;
	// if(xN <= 1)
	if (xN <= 1.0f)
	{
		// return (xLo + xHi) * 0.5;
		return (xLo + xHi) * 0.5f;
	}
	// return xLo + xIn + (xHi - xLo - 2 * xIn) * xK / (xN - 1);
	t1 = ((xHi - xLo) - (2.0f * xIn)) * xK;
	return (xLo + xIn) + (t1 / (xN - 1.0f));
}

// vr_melee.qc:1322
void VR_Melee_ArcRib (Ent b, glm::vec3 xP0, glm::vec3 xP1, float xI, float xR)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ArcRib);
	float l0, l1, t1;
	glm::vec3 r0, r1, mid, v0, v1;
	// vector r0 = xP0 - b.mh_pgrip;
	r0 = xP0 - E (b)->mh_pgrip;
	// vector r1 = xP1 - b.mh_grip;
	r1 = xP1 - E (b)->mh_grip;
	// float l0 = vlen(r0);
	l0 = qbi::vlen (r0);
	// float l1 = vlen(r1);
	l1 = qbi::vlen (r1);
	// if(l0 >= 1 && l1 >= 1 && r0 * r1 > -0.9 * l0 * l1)
	t1 = l1 >= 1.0f;
	if (((l0 >= 1.0f) && t1) && qdot (r0, r1) > ((-0.899999976f * l0) * l1))
	{
		// vector mid = (b.mh_pgrip + b.mh_grip) * 0.5 + normalize(r0 * (1 / l0) + r1 * (1 / l1)) * ((l0 + l1) * 0.5);
		v0 = (E (b)->mh_pgrip + E (b)->mh_grip) * 0.5f;
		v1 = r0 * (1.0f / l0);
		mid = v0 + (qbi::normalize (v1 + (r1 * (1.0f / l1))) * ((l0 + l1) * 0.5f));
		// if(vlen(mid - (xP0 + xP1) * 0.5) > VR_MELEE_ARC_SAG * xR)
		if (qbi::vlen (mid - ((xP0 + xP1) * 0.5f)) > (G->cVR_Forcegrab_AfterFoe * xR))
		{
			// VR_Melee_RibAdd(xP0, mid, xI, xR);
			qc::VR_Melee_RibAdd (xP0, mid, xI, xR);
			// VR_Melee_RibAdd(mid, xP1, xI, xR);
			qc::VR_Melee_RibAdd (mid, xP1, xI, xR);
			// return;
			return;
		}
		// VR_Melee_RibAdd(xP0, xP1, xI, xR);
	}
	qc::VR_Melee_RibAdd (xP0, xP1, xI, xR);
	// };
}

// vr_melee.qc:1346
void VR_Melee_Ribs (Ent b, float xR)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Ribs);
	float t6 = F (79191); // (read before written on a path: the VM's slot)
	float n, i, more, j, u, ternary, len, plen, thick, inset, na, ny, ia, iy, sa, sy, t0;
	glm::vec3 p0, p1, q0, q1, lo, hi, cn, pn, v0, v1;
	// float n = b.mh_n;
	n = E (b)->mh_n;
	// vr_rib_n = 0;
	G->vr_rib_n = 0.0f;
	// vr_rib_rmax = 0;
	G->vr_rib_rmax = 0.0f;
	// vr_rib_lo = '1 1 1' * 1000000;
	G->vr_rib_lo = glm::vec3 (1000000.0f, 1000000.0f, 1000000.0f);
	// vr_rib_hi = '-1 -1 -1' * 1000000;
	G->vr_rib_hi = glm::vec3 (-1000000.0f, -1000000.0f, -1000000.0f);
	// for(i = 0; i < n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// vector p0 = b.mh_pp[i];
		t0 = i * 3.0f;
		v0.x = (qc::ArrayGet_mh_pp (t0), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_pp (t0 + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_pp (t0 + 2.0f), F (OFS_RETURN));
		p0 = QCPP_LOADV3 (b, QI (v0.x));
		// vector p1 = b.mh_cp[i];
		t0 = i * 3.0f;
		v0.x = (qc::ArrayGet_mh_cp (t0), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_cp (t0 + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_cp (t0 + 2.0f), F (OFS_RETURN));
		p1 = QCPP_LOADV3 (b, QI (v0.x));
		// VR_Melee_ArcRib(b, p0, p1, i, xR);
		qc::VR_Melee_ArcRib (b, p0, p1, i, xR);
		// if(i + 1 >= n || !VR_Melee_Strikes(vr_mpt_kind[i]) || !VR_Melee_Strikes(vr_mpt_kind[i + 1]))
		t0 = (i + 1.0f) >= n;
		if (!QI (t0))
		{
			t6 = !qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN)));
		}
		t0 = t0 || t6;
		if (!QI (t0))
		{
			t6 = !qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i + 1.0f), F (OFS_RETURN)));
		}
		if (t0 || t6)
		{
			// continue;
			// vector q0 = b.mh_pp[i + 1];
		}
		else
		{
			t0 = (i + 1.0f) * 3.0f;
			v0.x = (qc::ArrayGet_mh_pp (t0), F (OFS_RETURN));
			v0.y = (qc::ArrayGet_mh_pp (t0 + 1.0f), F (OFS_RETURN));
			v0.z = (qc::ArrayGet_mh_pp (t0 + 2.0f), F (OFS_RETURN));
			q0 = QCPP_LOADV3 (b, QI (v0.x));
			// vector q1 = b.mh_cp[i + 1];
			t0 = (i + 1.0f) * 3.0f;
			v0.x = (qc::ArrayGet_mh_cp (t0), F (OFS_RETURN));
			v0.y = (qc::ArrayGet_mh_cp (t0 + 1.0f), F (OFS_RETURN));
			v0.z = (qc::ArrayGet_mh_cp (t0 + 2.0f), F (OFS_RETURN));
			q1 = QCPP_LOADV3 (b, QI (v0.x));
			// float more = min(VR_MELEE_RIB_MORE, ceil(max(vlen(q0 - p0), vlen(q1 - p1)) / (VR_MELEE_RIB_GAP * xR)) - 1);
			t0 = qbi::vlen (q0 - p0);
			F (OFS_RETURN) = qbi::vlen (q1 - p1);
			t0 = qbi::ceil (qbi::max_ (t0, F (OFS_RETURN)) / (G->VR_MELEE_GUN_LAND_ * xR)) - 1.0f;
			more = qbi::min_ (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, t0);
			// for(j = 1; j <= more; ++j)
			j = 1.0f;
			for (;;)
			{
				frame.loop ();
				if (!(j <= more))
					break;
				// float u = j / (more + 1);
				u = j / (more + 1.0f);
				// VR_Melee_RibAdd(p0 + (q0 - p0) * u, p1 + (q1 - p1) * u, u < 0.5 ? i : i + 1, xR);
				v0 = p0 + ((q0 - p0) * u);
				v1 = p1 + ((q1 - p1) * u);
				if (u < 0.5f)
				{
					ternary = i;
				}
				else
				{
					ternary = i + 1.0f;
				}
				qc::VR_Melee_RibAdd (v0, v1, ternary, xR);
				// }
				j = j + 1.0f;
			}
			// }
		}
		i = i + 1.0f;
	}
	// if(n <= 0 || b.mh_hd_hi == '0 0 0')
	t0 = n <= 0.0f;
	if (!QI (t0))
	{
		t6 = qveq (E (b)->mh_hd_hi, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (t0 || t6)
	{
		// return;
		return;
	}
	// vector lo = b.mh_hd_lo;
	lo = E (b)->mh_hd_lo;
	// vector hi = b.mh_hd_hi;
	hi = E (b)->mh_hd_hi;
	// float len = vlen(b.mh_hd_cf - b.mh_hd_cg);
	len = qbi::vlen (E (b)->mh_hd_cf - E (b)->mh_hd_cg);
	// float plen = vlen(b.mh_hd_pf - b.mh_hd_pg);
	plen = qbi::vlen (E (b)->mh_hd_pf - E (b)->mh_hd_pg);
	// if(len < 1 || plen < 1)
	if ((len < 1.0f) || (plen < 1.0f))
	{
		// return;
		return;
	}
	// float thick = max(xR, hi_z * len);
	thick = qbi::max_ (xR, hi.z * len);
	// float inset = thick / len;
	inset = thick / len;
	// float na = VR_Melee_HeadLines(lo_x, hi_x, inset);
	na = qc::VR_Melee_HeadLines (lo.x, hi.x, inset);
	// float ny = VR_Melee_HeadLines(lo_y, hi_y, inset);
	ny = qc::VR_Melee_HeadLines (lo.y, hi.y, inset);
	// vector cn = normalize(VR_Cross(b.mh_hd_cy, b.mh_hd_cf - b.mh_hd_cg)) * len;
	cn = qbi::normalize (qc::VR_Cross (E (b)->mh_hd_cy, E (b)->mh_hd_cf - E (b)->mh_hd_cg)) * len;
	// vector pn = normalize(VR_Cross(b.mh_hd_py, b.mh_hd_pf - b.mh_hd_pg)) * plen;
	pn = qbi::normalize (qc::VR_Cross (E (b)->mh_hd_py, E (b)->mh_hd_pf - E (b)->mh_hd_pg)) * plen;
	// for(ia = 0; ia < na; ++ia)
	ia = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(ia < na))
			break;
		// float sa = VR_Melee_HeadAt(lo_x, hi_x, inset, ia, na);
		sa = qc::VR_Melee_HeadAt (lo.x, hi.x, inset, ia, na);
		// for(iy = 0; iy < ny; ++iy)
		iy = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(iy < ny))
				break;
			// float sy = VR_Melee_HeadAt(lo_y, hi_y, inset, iy, ny);
			sy = qc::VR_Melee_HeadAt (lo.y, hi.y, inset, iy, ny);
			// VR_Melee_RibAdd(b.mh_hd_pg + (b.mh_hd_pf - b.mh_hd_pg) * sa + pn * sy,
			v0 = E (b)->mh_hd_pg + ((E (b)->mh_hd_pf - E (b)->mh_hd_pg) * sa);
			v0 = v0 + (pn * sy);
			// b.mh_hd_cg + (b.mh_hd_cf - b.mh_hd_cg) * sa + cn * sy, n - 1, thick);
			v1 = E (b)->mh_hd_cg + ((E (b)->mh_hd_cf - E (b)->mh_hd_cg) * sa);
			qc::VR_Melee_RibAdd (v0, v1 + (cn * sy), n - 1.0f, thick);
			// }
			iy = iy + 1.0f;
		}
		// }
		ia = ia + 1.0f;
	}
	// };
}

// vr_melee.qc:1409
float VR_Melee_RibScore (Ent b, Ent e, glm::vec3 xP0, glm::vec3 xP1, float xIn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_RibScore);
	float inner, ternary, ternary_77516, t0, t1, t2;
	[[maybe_unused]] glm::vec3 line;
	glm::vec3 c;
	// vector c = (e.absmin + e.absmax) * 0.5;
	c = (E (e)->absmin + E (e)->absmax) * 0.5f;
	// vector line = b.mh_far - b.mh_grip;
	line = E (b)->mh_far - E (b)->mh_grip;
	// float inner = VR_Blade_Along(b.mh_grip, b.mh_far, xP1) < VR_Blade_From(b.mh_thing, b.mh_bfrom);
	t0 = qc::VR_Blade_Along (E (b)->mh_grip, E (b)->mh_far, xP1);
	inner = t0 < qc::VR_Blade_From (E (b)->mh_thing, E (b)->mh_bfrom);
	// return (xIn ? 2 : 0) + (inner ? 1 : 0) + VR_PointSegmentDistance(c, xP0, xP1) / max(1, vlen(e.absmax - e.absmin) * 0.5);
	if (xIn != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	if (inner != 0.0f)
	{
		ternary_77516 = 1.0f;
	}
	else
	{
		ternary_77516 = 0.0f;
	}
	t0 = ternary + ternary_77516;
	t1 = qc::VR_PointSegmentDistance (c, xP0, xP1);
	t2 = qbi::vlen (E (e)->absmax - E (e)->absmin) * 0.5f;
	t1 = t1 / qbi::max_ (1.0f, t2);
	return t0 + t1;
}

// vr_melee.qc:1419
float VR_Melee_ShowFast (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ShowFast);
	float t1 = F (77512); // (read before written on a path: the VM's slot)
	float i, tip, kind, strength, speed, dmgspeed, core, fast, t0, t2;
	int part, way;
	// float tip = -1;
	tip = -1.0f;
	// for(i = 0; i < vr_mpt_n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_mpt_n))
			break;
		// if(VR_Melee_Strikes(vr_mpt_kind[i]))
		t0 = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN))) != 0.0f;
		if (QI (t0))
		{
			// tip = i;
			tip = i;
		}
		// }
		i = i + 1.0f;
	}
	// if(tip < 0 || b.mh_fast < VR_Melee_MinSpeedOf(b) * 0.5)
	t0 = tip < 0.0f;
	if (!QI (t0))
	{
		t1 = E (b)->mh_fast;
		t2 = qc::VR_Melee_MinSpeedOf (b) * 0.5f;
		t1 = t1 < t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float kind = b.mh_kind, strength = b.mh_strength, speed = b.mh_speed, dmgspeed = b.mh_dmgspeed, core = b.mh_core;
	kind = E (b)->mh_kind;
	strength = E (b)->mh_strength;
	speed = E (b)->mh_speed;
	dmgspeed = E (b)->mh_dmgspeed;
	core = E (b)->mh_core;
	// string part = b.mh_part, way = b.mh_way;
	part = E (b)->mh_part.id ();
	way = E (b)->mh_way.id ();
	// float fast = VR_Melee_Decide(xHand, b, tip, vr_mpt_kind[tip]);
	qc::ArrayGet_vr_mpt_kind (tip);
	fast = qc::VR_Melee_Decide (self, xHand, b, tip, F (OFS_RETURN));
	// b.mh_kind = kind;
	b.set (&qfields::mh_kind, kind);
	// b.mh_strength = strength;
	b.set (&qfields::mh_strength, strength);
	// b.mh_speed = speed;
	b.set (&qfields::mh_speed, speed);
	// b.mh_dmgspeed = dmgspeed;
	b.set (&qfields::mh_dmgspeed, dmgspeed);
	// b.mh_core = core;
	b.set (&qfields::mh_core, core);
	// b.mh_part = part;
	b.set (&qfields::mh_part, game::Str (part));
	// b.mh_way = way;
	b.set (&qfields::mh_way, game::Str (way));
	// return fast;
	return fast;
}

// vr_melee.qc:1449
void VR_Melee_Show (float p0, Ent p1)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	QCCpp_EnterFn (vm, 1223);
	constexpr int l_xHand = 77499;
	constexpr int l_b = 77500;
	constexpr int l_return = 1;
	constexpr int l_from = 77502;
	constexpr int l_k = 77501;
	constexpr int l_locked_1326 = 77508;
	constexpr int l_locked_1327 = 77509;
	constexpr int l_locked_1308 = 77505;
	// meleeshow(xHand, 0, b.mh_grip, b.mh_far, VR_Melee_ShowFast(xHand, b));
	I (g::parm0) = I (l_xHand);
	I (g::parm1) = I (l_b);
	QCPP_CALL (117446, 2, qct::VR_Melee_ShowFast);
	QCPP_LOADV (g::parm2, I (l_b), fld::mh_grip);
	QCPP_LOADV (g::parm3, I (l_b), fld::mh_far);
	I (g::parm0) = I (l_xHand);
	F (g::parm1) = 0.0f;
	I (g::parm4) = I (l_return);
	QCPP_BUILTIN (117452, 5, 289); // meleeshow
	// vector from = '0 0 0'; // (its first striking point: where its blade starts, Edit Blade Shape's Blade Start)
	QCPP_VSTORE (l_from, 654); // '0 0 0'
	// for(k = 0; k < vr_mpt_n && from == '0 0 0'; ++k)
	F (l_k) = 0.0f;
	for (;;)
	{
		F (l_locked_1326) = F (l_k) < F (g::vr_mpt_n);
		F (l_locked_1327) = QCPP_VEQ (l_from, 654); // '0 0 0'
		F (l_locked_1326) = F (l_locked_1326) && F (l_locked_1327);
		if (!I (l_locked_1326))
			break;
		// if(VR_Melee_Strikes(vr_mpt_kind[k]) && vr_mpt_f[k] > 0)
		I (g::parm0) = I (l_k);
		QCPP_CALL (117460, 1, qct::ArrayGet_vr_mpt_kind);
		I (g::parm0) = I (l_return);
		QCPP_CALL (117462, 1, qct::VR_Melee_Strikes);
		I (l_locked_1326) = I (g::return_);
		F (l_locked_1327) = F (l_locked_1326) != 0.0f;
		if (I (l_locked_1327))
		{
			I (g::parm0) = I (l_k);
			QCPP_CALL (117467, 1, qct::ArrayGet_vr_mpt_f);
			F (l_locked_1327) = F (l_return) > 0.0f;
		}
		F (l_locked_1326) = F (l_locked_1326) && F (l_locked_1327);
		if (I (l_locked_1326))
		{
			// from = b.mh_cp[k];
			F (l_locked_1326) = F (l_k) * 3.0f;
			I (g::parm0) = I (l_locked_1326);
			QCPP_CALL (117473, 1, qct::ArrayGet_mh_cp);
			I (l_locked_1308) = I (l_return);
			F (g::parm0) = F (l_locked_1326) + 1.0f;
			QCPP_CALL (117476, 1, qct::ArrayGet_mh_cp);
			I (l_locked_1308 + 1) = I (l_return);
			F (g::parm0) = F (l_locked_1326) + 2.0f;
			QCPP_CALL (117479, 1, qct::ArrayGet_mh_cp);
			I (l_locked_1308 + 2) = I (l_return);
			QCPP_LOADV (l_from, I (l_b), I (l_locked_1308));
		}
		// }
		F (l_k) = F (l_k) + 1.0f;
	}
	// meleeshow(xHand, 1, b.mh_near, from, 0);
	QCPP_LOADV (g::parm2, I (l_b), fld::mh_near);
	I (g::parm0) = I (l_xHand);
	F (g::parm1) = 1.0f;
	QCPP_VSTORE (g::parm3, l_from);
	F (g::parm4) = 0.0f;
	QCPP_BUILTIN (117489, 5, 289); // meleeshow
	// for(k = 0; k < vr_rib_n; ++k)
	F (l_k) = 0.0f;
	for (;;)
	{
		F (l_locked_1326) = F (l_k) < F (g::vr_rib_n);
		if (!I (l_locked_1326))
			break;
		// meleeshow(xHand, 2, vr_rib_p0[k], vr_rib_p1[k], vr_rib_r[k]);
		F (l_locked_1326) = F (l_k) * 3.0f;
		F (g::parm0) = F (l_locked_1326) / 3.0f;
		QCPP_CALL (117495, 1, qct::ArrayGet_vr_rib_p0);
		F (l_locked_1326) = F (l_k) * 3.0f;
		F (g::parm0) = F (l_locked_1326) / 3.0f;
		I (l_locked_1326) = I (g::return_);
		QCPP_CALL (117499, 1, qct::ArrayGet_vr_rib_p1);
		I (g::parm0) = I (l_k);
		I (l_locked_1327) = I (g::return_);
		QCPP_CALL (117502, 1, qct::ArrayGet_vr_rib_r);
		I (g::parm0) = I (l_xHand);
		F (g::parm1) = 2.0f;
		QCPP_VSTORE (g::parm2, l_locked_1326);
		QCPP_VSTORE (g::parm3, l_locked_1327);
		I (g::parm4) = I (l_return);
		QCPP_BUILTIN (117508, 5, 289); // meleeshow
		// }
		F (l_k) = F (l_k) + 1.0f;
	}
	// if(b.mh_hd_hi != '0 0 0')
	QCPP_LOADV (l_locked_1308, I (l_b), fld::mh_hd_hi);
	F (l_locked_1326) = QCPP_VNE (l_locked_1308, 654); // '0 0 0'
	if (I (l_locked_1326))
	{
		// meleeshow(xHand, 3, b.mh_hd_lo, b.mh_hd_hi, 0);
		QCPP_LOADV (g::parm2, I (l_b), fld::mh_hd_lo);
		QCPP_LOADV (g::parm3, I (l_b), fld::mh_hd_hi);
		I (g::parm0) = I (l_xHand);
		F (g::parm1) = 3.0f;
		F (g::parm4) = 0.0f;
		QCPP_BUILTIN (117519, 5, 289); // meleeshow
		// meleeshow(xHand, 4, b.mh_hd_cg, b.mh_hd_cf, 0);
		QCPP_LOADV (g::parm2, I (l_b), fld::mh_hd_cg);
		QCPP_LOADV (g::parm3, I (l_b), fld::mh_hd_cf);
		I (g::parm0) = I (l_xHand);
		F (g::parm1) = 4.0f;
		F (g::parm4) = 0.0f;
		QCPP_BUILTIN (117525, 5, 289); // meleeshow
		// meleeshow(xHand, 5, b.mh_hd_cy, '0 0 0', 0);
		QCPP_LOADV (g::parm2, I (l_b), fld::mh_hd_cy);
		I (g::parm0) = I (l_xHand);
		F (g::parm1) = 5.0f;
		QCPP_VSTORE (g::parm3, 654); // '0 0 0'
		F (g::parm4) = 0.0f;
		QCPP_BUILTIN (117531, 5, 289); // meleeshow
	}
	// };
	QCPP_RETURN (0, 117532);
	return;
}

// vr_melee.qc:1493
float VR_Melee_Sweep (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Sweep);
	float lc, struck;
	// float lc = lagcompbegin(self);
	lc = bi::lagcompbegin (self);
	// float struck = VR_Melee_SweepNow(xHand, b);
	struck = qc::VR_Melee_SweepNow (self, xHand, b);
	// if(lc)
	if (lc != 0.0f)
	{
		// lagcompend();
		bi::lagcompend ();
	}
	// return struck;
	return struck;
}

// vr_melee.qc:1504
float VR_Melee_SweepNow (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_SweepNow);
	float n, r, ternary, edgeI, edgeScore, hiltT, hiltI, wallT, wallI, wallDepth, traceOuter, traceScore, k, i, rr, t,
	    striker, past, ternary_77559, held, tsc, sc, depth, better, entered, cnt, reach, corpses, armed, precise,
	    boxPad, near_, eScore, eOuter, pad, rsc, t0, t1, t2;
	int edgeEnt, hiltEnt, wallEnt, traceEnt, e;
	glm::vec3 hand, edgeAt, edgeDir, hiltAt, hiltDir, wallAt, wallNormal, wallDir, traceAt, traceDir, p0, p1, sum, mid,
	    lo, hi, ctr, eAt, eDir, at, v0, v1;
	// float n = b.mh_n;
	n = E (b)->mh_n;
	// if(n <= 0)
	if (n <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Melee_LayoutOf(b); // (this hand's: the globals hold the last hand tracked)
	qc::VR_Melee_LayoutOf (b);
	// vr_melee_wallwin = cvar_hget(cvarh_vr_melee_wall_hold);
	G->vr_melee_wallwin = qbi::cvar_hget (G->cvarh_vr_melee_wall_hold);
	// float r = VR_MELEE_RADIUS * max(0.25, cvar_hget(cvarh_vr_melee_range_multiplier)) * (b.mh_bwidth > 0 ? b.mh_bwidth : 1);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier);
	t0 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * qbi::max_ (0.25f, F (OFS_RETURN));
	if (E (b)->mh_bwidth > 0.0f)
	{
		ternary = E (b)->mh_bwidth;
	}
	else
	{
		ternary = 1.0f;
	}
	r = t0 * ternary;
	// vector hand = b.mh_grip;
	hand = E (b)->mh_grip;
	// VR_Melee_Ribs(b, r);
	qc::VR_Melee_Ribs (b, r);
	// if(!vr_msw_probe && !vr_msw_more && cvar_hget(cvarh_vr_debug_melee_blades))
	t1 = !G->vr_msw_more;
	t0 = (!G->vr_msw_probe) && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_debug_melee_blades);
	}
	if (t0 && F (OFS_RETURN))
	{
		// VR_Melee_Show(xHand, b);
		qc::VR_Melee_Show (xHand, b);
	}
	// float edgeI = -1;
	edgeI = -1.0f;
	// entity edgeEnt = world;
	edgeEnt = G->world.ofs ();
	// vector edgeAt = '0 0 0';
	edgeAt = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector edgeDir = '0 0 0';
	edgeDir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float edgeScore = 1000000;
	edgeScore = 1000000.0f;
	// float hiltT = 2;
	hiltT = 2.0f;
	// float hiltI = -1;
	hiltI = -1.0f;
	// entity hiltEnt = world;
	hiltEnt = G->world.ofs ();
	// vector hiltAt = '0 0 0';
	hiltAt = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector hiltDir = '0 0 0';
	hiltDir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float wallT = 2;
	wallT = 2.0f;
	// float wallI = -1;
	wallI = -1.0f;
	// entity wallEnt = world;
	wallEnt = G->world.ofs ();
	// vector wallAt = '0 0 0';
	wallAt = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector wallNormal = '0 0 0';
	wallNormal = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector wallDir = '0 0 0';
	wallDir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float wallDepth = -1000000;
	wallDepth = -1000000.0f;
	// entity traceEnt = world; // (a box target the lines' traces met first, its best line, its outermost)
	traceEnt = G->world.ofs ();
	// float traceOuter = -1;
	traceOuter = -1.0f;
	// float traceScore = 1000000;
	traceScore = 1000000.0f;
	// vector traceAt = '0 0 0';
	traceAt = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector traceDir = '0 0 0';
	traceDir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// for(k = 0; k < vr_rib_n; ++k)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->vr_rib_n))
			break;
		// vr_rib_wd[k] = -1000000;
		qc::ArraySet_vr_rib_wd (k, -1000000.0f);
		// p0 = vr_rib_p0[k];
		p0 = (qc::ArrayGet_vr_rib_p0 ((k * 3.0f) / 3.0f), QV (OFS_RETURN));
		// p1 = vr_rib_p1[k];
		p1 = (qc::ArrayGet_vr_rib_p1 ((k * 3.0f) / 3.0f), QV (OFS_RETURN));
		// if(p0 == p1)
		if (qveq (p0, p1))
		{
			// continue;
			// i = vr_rib_i[k];
		}
		else
		{
			i = (qc::ArrayGet_vr_rib_i (k), F (OFS_RETURN));
			// rr = vr_rib_r[k];
			rr = (qc::ArrayGet_vr_rib_r (k), F (OFS_RETURN));
			// striker = VR_Melee_Strikes(vr_mpt_kind[i]);
			striker = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN)));
			// traceline(p0, p1, MOVE_HITMODEL_MELEE, self); // (a monster: its model, precise hits)
			bi::traceline (p0, p1, G->MOVE_HITMODEL_MELEE_, self);
			// if(trace_fraction >= 1 && !trace_startsolid)
			t1 = !G->trace_startsolid;
			if ((G->trace_fraction >= 1.0f) && t1)
			{
				// float past = FALSE;
				past = 0.0f;
				// if(striker)
				if (striker != 0.0f)
				{
					// traceline(p1, p1 + normalize(p1 - p0) * rr, TRUE, self);
					v0 = qbi::normalize (p1 - p0) * rr;
					bi::traceline (p1, p1 + v0, G->TRUE_, self);
					// if(trace_fraction < 1 && !trace_startsolid)
					t1 = !G->trace_startsolid;
					if ((G->trace_fraction < 1.0f) && t1)
					{
						// past = TRUE;
						past = G->TRUE_;
					}
					// trace_fraction = past ? 1 : 2; // (a wall within reach past the sweep's end: there)
				}
				if (past != 0.0f)
				{
					ternary_77559 = 1.0f;
				}
				else
				{
					ternary_77559 = 2.0f;
				}
				G->trace_fraction = ternary_77559;
			}
			// float held = FALSE;
			held = 0.0f;
			// if(trace_startsolid || trace_fraction > 1)
			if (G->trace_startsolid || (G->trace_fraction > 1.0f))
			{
				// if(!VR_Melee_WallHeld(b, i, p0, p1, rr))
				t0 = qc::VR_Melee_WallHeld (self, b, i, p0, p1, rr);
				if (!QI (t0))
				{
					// continue;
					goto s117882;
				}
				// held = TRUE;
				held = G->TRUE_;
			}
			// if(!held && VR_Blow_Strikable(trace_ent) && !VR_Blow_StrikesAsWall(trace_ent))
			t0 = !held && qc::VR_Blow_Strikable (self, G->trace_ent);
			if (QI (t0))
			{
				t1 = !qc::VR_Blow_StrikesAsWall (G->trace_ent);
			}
			if (t0 && t1)
			{
				// if(trace_ent == b.mh_hit_ent)
				if (G->trace_ent == E (b)->mh_hit_ent)
				{
					// b.mh_hit_touch = VR_PlayerTime();
					F (OFS_RETURN) = qc::VR_PlayerTime ();
					b.set (&qfields::mh_hit_touch, F (OFS_RETURN));
				}
				// if(vr_mpt_kind[i] == VR_MPT_GRIP || (trace_ent == b.mh_struck && VR_Melee_StartsIn(trace_ent, p0, p1, rr)))
				qc::ArrayGet_vr_mpt_kind (i);
				t0 = F (OFS_RETURN) == G->TRUE_;
				if (!QI (t0))
				{
					t1 = G->trace_ent == E (b)->mh_struck && qc::VR_Melee_StartsIn (G->trace_ent, p0, p1, rr);
				}
				if (t0 || t1)
				{
					// continue; // (a blow enters what it strikes: below)
					// if(VR_Melee_BoxTarget(trace_ent))
				}
				else
				{
					t0 = qc::VR_Melee_BoxTarget (G->trace_ent) != 0.0f;
					if (QI (t0))
					{
						// if(striker && (traceEnt == world || traceEnt == trace_ent) && (vr_msw_probe || VR_Melee_Armed(xHand, b, trace_ent)))
						t0 = striker != 0.0f;
						if (QI (t0))
						{
							t1 = traceEnt == G->trace_ent.ofs ();
							t0 = (traceEnt == G->world.ofs ()) || t1;
						}
						t0 = striker && t0;
						if (QI (t0))
						{
							if (!(G->vr_msw_probe != 0.0f))
							{
								F (OFS_RETURN) = qc::VR_Melee_Armed (self, xHand, b, G->trace_ent);
							}
							t1 = G->vr_msw_probe || F (OFS_RETURN);
						}
						if (t0 && t1)
						{
							// float tsc = VR_Melee_RibScore(b, trace_ent, p0, p1, FALSE);
							tsc = qc::VR_Melee_RibScore (b, G->trace_ent, p0, p1, G->cVR_OffHand);
							// traceEnt = trace_ent;
							traceEnt = G->trace_ent.ofs ();
							// if(traceOuter < 0 || fabs(vr_mpt_f[i]) > fabs(vr_mpt_f[traceOuter]))
							t0 = traceOuter < 0.0f;
							if (!QI (t0))
							{
								F (OFS_RETURN) = qbi::fabs ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)));
								t1 = F (OFS_RETURN);
								t1 = t1 > qbi::fabs ((qc::ArrayGet_vr_mpt_f (traceOuter), F (OFS_RETURN)));
							}
							if (t0 || t1)
							{
								// traceOuter = i;
								traceOuter = i;
							}
							// if(tsc < traceScore)
							if (tsc < traceScore)
							{
								// traceScore = tsc;
								traceScore = tsc;
								// traceAt = trace_endpos;
								traceAt = G->trace_endpos;
								// traceDir = normalize(p1 - p0);
								traceDir = qbi::normalize (p1 - p0);
							}
							// continue;
							// float sc = VR_Melee_RibScore(b, trace_ent, p0, p1, FALSE);
						}
					}
					else
					{
						sc = qc::VR_Melee_RibScore (b, G->trace_ent, p0, p1, G->cVR_OffHand);
						// if(striker && sc < edgeScore && (vr_msw_probe || VR_Melee_Armed(xHand, b, trace_ent)))
						t0 = striker && (sc < edgeScore);
						if (QI (t0))
						{
							if (!(G->vr_msw_probe != 0.0f))
							{
								F (OFS_RETURN) = qc::VR_Melee_Armed (self, xHand, b, G->trace_ent);
							}
							t1 = G->vr_msw_probe || F (OFS_RETURN);
						}
						if (t0 && t1)
						{
							// edgeScore = sc;
							edgeScore = sc;
							// edgeI = i;
							edgeI = i;
							// edgeEnt = trace_ent;
							edgeEnt = G->trace_ent.ofs ();
							// edgeAt = trace_endpos;
							edgeAt = G->trace_endpos;
							// edgeDir = normalize(p1 - p0);
							edgeDir = qbi::normalize (p1 - p0);
							// else if(!striker && trace_fraction < hiltT && (vr_msw_probe || VR_Melee_Armed(xHand, b, trace_ent)))
						}
						else
						{
							t1 = G->trace_fraction < hiltT;
							t0 = (!striker) && t1;
							if (QI (t0))
							{
								if (!(G->vr_msw_probe != 0.0f))
								{
									F (OFS_RETURN) = qc::VR_Melee_Armed (self, xHand, b, G->trace_ent);
								}
								t1 = G->vr_msw_probe || F (OFS_RETURN);
							}
							if (t0 && t1)
							{
								// hiltT = trace_fraction;
								hiltT = G->trace_fraction;
								// hiltI = i;
								hiltI = i;
								// hiltEnt = trace_ent;
								hiltEnt = G->trace_ent.ofs ();
								// hiltAt = trace_endpos;
								hiltAt = G->trace_endpos;
								// hiltDir = normalize(p1 - p0);
								hiltDir = qbi::normalize (p1 - p0);
							}
							// else if(vr_mpt_kind[i] != VR_MPT_GRIP)
						}
					}
				}
			}
			else
			{
				qc::ArrayGet_vr_mpt_kind (i);
				if (F (OFS_RETURN) != G->TRUE_)
				{
					// float depth = (trace_endpos - p1) * trace_plane_normal;
					depth = qdot (G->trace_endpos - p1, G->trace_plane_normal);
					// float better = depth > wallDepth + 0.01;
					better = depth > (wallDepth + 0.00999999978f);
					// if(!better && depth > wallDepth - 0.01)
					t0 = !better;
					if (QI (t0))
					{
						t1 = depth > (wallDepth - 0.00999999978f);
					}
					if (t0 && t1)
					{
						// better = ((striker && wallI >= 0 && !VR_Melee_Strikes(vr_mpt_kind[wallI])) ||
						t0 = striker && (wallI >= 0.0f);
						if (QI (t0))
						{
							t1 = !qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (wallI), F (OFS_RETURN)));
						}
						t0 = t0 && t1;
						if (!QI (t0))
						{
							// (striker == VR_Melee_Strikes(vr_mpt_kind[max(0, wallI)]) && trace_fraction < wallT));
							t1 = striker == qc::VR_Melee_Strikes (
							                    (qc::ArrayGet_vr_mpt_kind (qbi::max_ (0.0f, wallI)), F (OFS_RETURN)));
							t1 = t1 && (G->trace_fraction < wallT);
						}
						better = t0 || t1;
					}
					// float entered = (held || vr_msw_probe);
					entered = held || G->vr_msw_probe;
					// if(!entered)
					if (!QI (entered))
					{
						// entered = VR_Melee_WallEntered(b, i, p0, p1, trace_plane_normal, trace_endpos);
						entered = qc::VR_Melee_WallEntered (self, b, i, p0, p1, G->trace_plane_normal, G->trace_endpos);
					}
					// if(entered)
					if (entered != 0.0f)
					{
						// vr_rib_wd[k] = depth;
						qc::ArraySet_vr_rib_wd (k, depth);
						// vr_rib_wat[k] = trace_endpos;
						qc::ArraySet_vr_rib_wat ((k * 3.0f) / 3.0f, G->trace_endpos);
						// vr_rib_wn[k] = trace_plane_normal;
						qc::ArraySet_vr_rib_wn ((k * 3.0f) / 3.0f, G->trace_plane_normal);
						// if(better)
						if (better != 0.0f)
						{
							// wallT = trace_fraction;
							wallT = G->trace_fraction;
							// wallDepth = depth;
							wallDepth = depth;
							// wallI = i;
							wallI = i;
							// wallEnt = trace_ent;
							wallEnt = G->trace_ent.ofs ();
							// wallAt = trace_endpos;
							wallAt = G->trace_endpos;
							// wallNormal = trace_plane_normal;
							wallNormal = G->trace_plane_normal;
							// wallDir = normalize(p1 - p0);
							wallDir = qbi::normalize (p1 - p0);
						}
						// }
					}
				}
			}
		}
	s117882:
		k = k + 1.0f;
	}
	// if(wallI >= 0)
	if (wallI >= 0.0f)
	{
		// vector sum = '0 0 0';
		sum = glm::vec3 (0.0f, 0.0f, 0.0f);
		// float cnt = 0;
		cnt = 0.0f;
		// for(k = 0; k < vr_rib_n; ++k)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < G->vr_rib_n))
				break;
			// if(vr_rib_wd[k] >= wallDepth - 1 && vr_rib_wn[k] * wallNormal > 0.9 &&
			qc::ArrayGet_vr_rib_wd (k);
			t0 = F (OFS_RETURN) >= (wallDepth - 1.0f);
			if (QI (t0))
			{
				t1 = qdot ((qc::ArrayGet_vr_rib_wn ((k * 3.0f) / 3.0f), QV (OFS_RETURN)), wallNormal);
				t1 = t1 > 0.899999976f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				// VR_Melee_Strikes(vr_mpt_kind[vr_rib_i[k]]) == VR_Melee_Strikes(vr_mpt_kind[wallI]))
				F (OFS_RETURN) = qc::VR_Melee_Strikes (
				    (qc::ArrayGet_vr_mpt_kind ((qc::ArrayGet_vr_rib_i (k), F (OFS_RETURN))), F (OFS_RETURN)));
				t1 = F (OFS_RETURN);
				t1 = t1 == qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (wallI), F (OFS_RETURN)));
			}
			if (t0 && t1)
			{
				// sum = sum + vr_rib_wat[k];
				sum = sum + (qc::ArrayGet_vr_rib_wat ((k * 3.0f) / 3.0f), QV (OFS_RETURN));
				// cnt = cnt + 1;
				cnt = cnt + 1.0f;
			}
			// }
			k = k + 1.0f;
		}
		// if(cnt > 1)
		if (cnt > 1.0f)
		{
			// wallAt = sum * (1 / cnt);
			wallAt = sum * (1.0f / cnt);
		}
		// vector mid = (b.mh_pp[0] + b.mh_cp[0] + b.mh_pp[n - 1] + b.mh_cp[n - 1]) * 0.25;
	}
	v0 = E (b)->mh_pp_0_ + E (b)->mh_cp_0_;
	t0 = (n - 1.0f) * 3.0f;
	v1.x = (qc::ArrayGet_mh_pp (t0), F (OFS_RETURN));
	v1.y = (qc::ArrayGet_mh_pp (t0 + 1.0f), F (OFS_RETURN));
	v1.z = (qc::ArrayGet_mh_pp (t0 + 2.0f), F (OFS_RETURN));
	v0 = v0 + QCPP_LOADV3 (b, QI (v1.x));
	t0 = (n - 1.0f) * 3.0f;
	v1.x = (qc::ArrayGet_mh_cp (t0), F (OFS_RETURN));
	v1.y = (qc::ArrayGet_mh_cp (t0 + 1.0f), F (OFS_RETURN));
	v1.z = (qc::ArrayGet_mh_cp (t0 + 2.0f), F (OFS_RETURN));
	mid = (v0 + QCPP_LOADV3 (b, QI (v1.x))) * 0.25f;
	// float reach = max(max(vlen(b.mh_pp[0] - mid), vlen(b.mh_cp[0] - mid)),
	t0 = qbi::vlen (E (b)->mh_pp_0_ - mid);
	F (OFS_RETURN) = qbi::vlen (E (b)->mh_cp_0_ - mid);
	F (OFS_RETURN) = qbi::max_ (t0, F (OFS_RETURN));
	// max(vlen(b.mh_pp[n - 1] - mid), vlen(b.mh_cp[n - 1] - mid)));
	t0 = (n - 1.0f) * 3.0f;
	t1 = F (OFS_RETURN);
	v0.x = (qc::ArrayGet_mh_pp (t0), F (OFS_RETURN));
	v0.y = (qc::ArrayGet_mh_pp (t0 + 1.0f), F (OFS_RETURN));
	v0.z = (qc::ArrayGet_mh_pp (t0 + 2.0f), F (OFS_RETURN));
	F (OFS_RETURN) = qbi::vlen (QCPP_LOADV3 (b, QI (v0.x)) - mid);
	t0 = (n - 1.0f) * 3.0f;
	t2 = F (OFS_RETURN);
	v0.x = (qc::ArrayGet_mh_cp (t0), F (OFS_RETURN));
	v0.y = (qc::ArrayGet_mh_cp (t0 + 1.0f), F (OFS_RETURN));
	v0.z = (qc::ArrayGet_mh_cp (t0 + 2.0f), F (OFS_RETURN));
	F (OFS_RETURN) = qbi::vlen (QCPP_LOADV3 (b, QI (v0.x)) - mid);
	reach = qbi::max_ (t1, qbi::max_ (t2, F (OFS_RETURN)));
	// entity e = findradius(mid, reach + vr_rib_rmax + 96);
	e = bi::findradius (mid, (reach + G->vr_rib_rmax) + 96.0f).ofs ();
	// float corpses = VR_Melee_Multi(b); // (corpses too: VR_Melee_CorpseTarget)
	corpses = qc::VR_Melee_Multi (b);
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((VR_Blow_Strikable(e) || VR_SmallGib_BlowBursts(e) || VR_Skewer_AirTarget(xHand, e)) &&
		t0 = qc::VR_Blow_Strikable (self, Ent (e));
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			F (OFS_RETURN) = qc::VR_SmallGib_BlowBursts (Ent (e));
		}
		t0 = (t0 || F (OFS_RETURN)) || qc::VR_Skewer_AirTarget (self, xHand, Ent (e));
		if (QI (t0))
		{
			// (VR_Melee_BoxTarget(e) || (corpses && VR_Melee_CorpseTarget(e))) && !VR_Skewer_SweepPasses(xHand, b, e))
			t1 = qc::VR_Melee_BoxTarget (Ent (e));
			t2 = t1 != 0.0f;
			if (!QI (t2))
			{
				if (corpses != 0.0f)
				{
					F (OFS_RETURN) = qc::VR_Melee_CorpseTarget (Ent (e));
				}
				t2 = corpses && F (OFS_RETURN);
			}
			t1 = t1 || t2;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_Skewer_SweepPasses (self, xHand, b, Ent (e));
		}
		if (t0 && t1)
		{
			// vector lo = e.origin + e.mins;
			lo = E (e)->origin + E (e)->mins;
			// vector hi = e.origin + e.maxs;
			hi = E (e)->origin + E (e)->maxs;
			// float armed = vr_msw_probe || VR_Melee_Armed(xHand, b, e);
			if (!(G->vr_msw_probe != 0.0f))
			{
				F (OFS_RETURN) = qc::VR_Melee_Armed (self, xHand, b, Ent (e));
			}
			armed = G->vr_msw_probe || F (OFS_RETURN);
			// float precise = hitmodel_target(e);
			precise = bi::hitmodel_target (Ent (e));
			// float boxPad = 0;
			boxPad = 0.0f;
			// if(precise)
			if (precise != 0.0f)
			{
				// boxPad = VR_HITMODEL_REACH;
				boxPad = G->HIT_NEAR_;
			}
			// float near = (lo_x - boxPad <= vr_rib_hi_x && hi_x + boxPad >= vr_rib_lo_x &&
			t0 = (lo.x - boxPad) <= G->vr_rib_hi.x;
			if (QI (t0))
			{
				t1 = (hi.x + boxPad) >= G->vr_rib_lo.x;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				// lo_y - boxPad <= vr_rib_hi_y && hi_y + boxPad >= vr_rib_lo_y &&
				t1 = (lo.y - boxPad) <= G->vr_rib_hi.y;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = (hi.y + boxPad) >= G->vr_rib_lo.y;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				// lo_z - boxPad <= vr_rib_hi_z && hi_z + boxPad >= vr_rib_lo_z);
				t1 = (lo.z - boxPad) <= G->vr_rib_hi.z;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = (hi.z + boxPad) >= G->vr_rib_lo.z;
			}
			near_ = t0 && t1;
			// vector ctr = (lo + hi) * 0.5;
			ctr = (lo + hi) * 0.5f;
			// float eScore = 1000000;
			eScore = 1000000.0f;
			// float eOuter = -1;
			eOuter = -1.0f;
			// vector eAt = '0 0 0';
			eAt = glm::vec3 (0.0f, 0.0f, 0.0f);
			// vector eDir = '0 0 0';
			eDir = glm::vec3 (0.0f, 0.0f, 0.0f);
			// for(k = 0; near && k < vr_rib_n; ++k)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(near_ && (k < G->vr_rib_n)))
					break;
				// p0 = vr_rib_p0[k];
				p0 = (qc::ArrayGet_vr_rib_p0 ((k * 3.0f) / 3.0f), QV (OFS_RETURN));
				// p1 = vr_rib_p1[k];
				p1 = (qc::ArrayGet_vr_rib_p1 ((k * 3.0f) / 3.0f), QV (OFS_RETURN));
				// i = vr_rib_i[k];
				i = (qc::ArrayGet_vr_rib_i (k), F (OFS_RETURN));
				// rr = vr_rib_r[k];
				rr = (qc::ArrayGet_vr_rib_r (k), F (OFS_RETURN));
				// float pad = rr + boxPad;
				pad = rr + boxPad;
				// t = VR_SegmentBox(p0, p1, lo - '1 1 1' * pad, hi + '1 1 1' * pad);
				t = qc::VR_SegmentBox (p0,
				                       p1,
				                       lo - (glm::vec3 (1.0f, 1.0f, 1.0f) * pad),
				                       hi + (glm::vec3 (1.0f, 1.0f, 1.0f) * pad));
				// if(t < 0)
				if (t < 0.0f)
				{
					// continue;
					// if(precise)
				}
				else
				{
					if (precise != 0.0f)
					{
						// t = hitmodel_segment(e, p0, p1, rr, HITCLASS_MELEE);
						t = bi::hitmodel_segment (Ent (e), p0, p1, rr, G->VR_ATT_DAGGER_);
						// if(t < 0)
						if (t < 0.0f)
						{
							// continue;
							goto s118297;
						}
						// if(!armed || vr_mpt_kind[i] == VR_MPT_GRIP)
					}
					t0 = !armed;
					if (!QI (t0))
					{
						qc::ArrayGet_vr_mpt_kind (i);
						t1 = F (OFS_RETURN) == G->TRUE_;
					}
					if (t0 || t1)
					{
						// if(e == b.mh_hit_ent)
						if (e == E (b)->mh_hit_ent.ofs ())
						{
							// b.mh_hit_touch = VR_PlayerTime(); // still in what it struck
							F (OFS_RETURN) = qc::VR_PlayerTime ();
							b.set (&qfields::mh_hit_touch, F (OFS_RETURN));
						}
						// if(!armed)
						if (QI (armed))
							goto s118297;
						// break;
						break;
					}
					// if(t <= 0 && e == b.mh_struck && !VR_Melee_PunchedIn(e, vr_mpt_kind[i], p0, p1))
					t0 = t <= 0.0f;
					if (QI (t0))
					{
						t1 = e == E (b)->mh_struck.ofs ();
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						qc::ArrayGet_vr_mpt_kind (i);
						t1 = !qc::VR_Melee_PunchedIn (Ent (e), F (OFS_RETURN), p0, p1);
					}
					if (t0 && t1)
					{
						// if(e == b.mh_hit_ent)
						if (e == E (b)->mh_hit_ent.ofs ())
						{
							// b.mh_hit_touch = VR_PlayerTime();
							F (OFS_RETURN) = qc::VR_PlayerTime ();
							b.set (&qfields::mh_hit_touch, F (OFS_RETURN));
						}
						// continue;
						// striker = VR_Melee_Strikes(vr_mpt_kind[i]);
					}
					else
					{
						striker = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN)));
						// float rsc = 0;
						rsc = 0.0f;
						// if(striker)
						if (striker != 0.0f)
						{
							// rsc = VR_Melee_RibScore(b, e, p0, p1, t <= 0);
							rsc = qc::VR_Melee_RibScore (b, Ent (e), p0, p1, float (t <= 0.0f));
							// if(rsc >= eScore && eOuter >= 0 && fabs(vr_mpt_f[i]) <= fabs(vr_mpt_f[eOuter]))
							t1 = eOuter >= 0.0f;
							t0 = (rsc >= eScore) && t1;
							if (QI (t0))
							{
								F (OFS_RETURN) = qbi::fabs ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)));
								t1 = F (OFS_RETURN);
								t1 = t1 <= qbi::fabs ((qc::ArrayGet_vr_mpt_f (eOuter), F (OFS_RETURN)));
							}
							if (!(t0 && t1))
								goto s118218;
							// continue;
							// else if(t >= hiltT)
						}
						else
						{
							if (t >= hiltT)
							{
								// continue;
								goto s118297;
							}
							// vector at = p0 + (p1 - p0) * t;
						s118218:
							at = p0 + ((p1 - p0) * t);
							// if(!precise)
							if (!QI (precise))
							{
								// at_x = min(hi_x, max(lo_x, at_x));
								at.x = qbi::min_ (hi.x, qbi::max_ (lo.x, at.x));
								// at_y = min(hi_y, max(lo_y, at_y));
								at.y = qbi::min_ (hi.y, qbi::max_ (lo.y, at.y));
								// at_z = min(hi_z, max(lo_z, at_z));
								F (OFS_RETURN) = qbi::max_ (lo.z, at.z);
								at.z = qbi::min_ (hi.z, F (OFS_RETURN));
								// else if(rr > r)
							}
							else if (rr > r)
							{
								// at = at + normalize(ctr - at) * min(rr - r, vlen(ctr - at));
								QSETV (OFS_RETURN, qbi::normalize (ctr - at));
								t0 = rr - r;
								v0 = QV (OFS_RETURN);
								v0 = v0 * qbi::min_ (t0, qbi::vlen (ctr - at));
								at = at + v0;
							}
							// traceline(hand, at, TRUE, self);
							bi::traceline (hand, at, G->TRUE_, self);
							// if(trace_fraction < 1)
							if (G->trace_fraction < 1.0f)
							{
								// continue;
								// if(striker)
							}
							else if (striker != 0.0f)
							{
								// if(eOuter < 0 || fabs(vr_mpt_f[i]) > fabs(vr_mpt_f[eOuter]))
								t0 = eOuter < 0.0f;
								if (!QI (t0))
								{
									F (OFS_RETURN) = qbi::fabs ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)));
									t1 = F (OFS_RETURN);
									t1 = t1 > qbi::fabs ((qc::ArrayGet_vr_mpt_f (eOuter), F (OFS_RETURN)));
								}
								if (t0 || t1)
								{
									// eOuter = i;
									eOuter = i;
								}
								// if(rsc < eScore)
								if (rsc < eScore)
								{
									// eScore = rsc;
									eScore = rsc;
									// eAt = at;
									eAt = at;
									// eDir = normalize(p1 - p0);
									eDir = qbi::normalize (p1 - p0);
								}
								// else
								// hiltT = t;
							}
							else
							{
								hiltT = t;
								// hiltI = i;
								hiltI = i;
								// hiltEnt = e;
								hiltEnt = e;
								// hiltAt = at;
								hiltAt = at;
								// hiltDir = normalize(p1 - p0);
								hiltDir = qbi::normalize (p1 - p0);
								// }
							}
						}
					}
				}
			s118297:
				k = k + 1.0f;
			}
			// if(eOuter >= 0 && eScore < edgeScore)
			t1 = eScore < edgeScore;
			if ((eOuter >= 0.0f) && t1)
			{
				// edgeScore = eScore;
				edgeScore = eScore;
				// edgeI = eOuter;
				edgeI = eOuter;
				// edgeEnt = e;
				edgeEnt = e;
				// edgeAt = eAt;
				edgeAt = eAt;
				// edgeDir = eDir;
				edgeDir = eDir;
			}
			// e = e.chain;
		}
		e = E (e)->chain.ofs ();
	}
	// }
	// if(traceEnt != world && (edgeEnt == traceEnt || traceScore < edgeScore))
	t0 = traceEnt != G->world.ofs ();
	if (QI (t0))
	{
		t2 = traceScore < edgeScore;
		t1 = (edgeEnt == traceEnt) || t2;
	}
	if (t0 && t1)
	{
		// if(edgeEnt != traceEnt || fabs(vr_mpt_f[traceOuter]) > fabs(vr_mpt_f[edgeI]))
		t0 = edgeEnt != traceEnt;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qbi::fabs ((qc::ArrayGet_vr_mpt_f (traceOuter), F (OFS_RETURN)));
			t1 = F (OFS_RETURN);
			t1 = t1 > qbi::fabs ((qc::ArrayGet_vr_mpt_f (edgeI), F (OFS_RETURN)));
		}
		if (t0 || t1)
		{
			// edgeI = traceOuter;
			edgeI = traceOuter;
		}
		// if(edgeEnt != traceEnt || traceScore < edgeScore)
		t1 = traceScore < edgeScore;
		if ((edgeEnt != traceEnt) || t1)
		{
			// edgeScore = traceScore;
			edgeScore = traceScore;
			// edgeAt = traceAt;
			edgeAt = traceAt;
			// edgeDir = traceDir;
			edgeDir = traceDir;
		}
		// edgeEnt = traceEnt;
		edgeEnt = traceEnt;
	}
	// if(vr_msw_probe)
	if (G->vr_msw_probe != 0.0f)
	{
		// vr_msw_edge = edgeEnt;
		G->vr_msw_edge = Ent (edgeEnt);
		// vr_msw_edge_at = edgeAt;
		G->vr_msw_edge_at = edgeAt;
		// vr_msw_edge_i = edgeI;
		G->vr_msw_edge_i = edgeI;
		// vr_msw_wall_at = wallAt;
		G->vr_msw_wall_at = wallAt;
		// vr_msw_wall_i = wallI;
		G->vr_msw_wall_i = wallI;
		// return FALSE;
		return 0.0f;
	}
	// if(edgeI >= 0 && VR_Melee_DecideOn(xHand, b, edgeI, vr_mpt_kind[edgeI], edgeEnt, edgeAt) && VR_Melee_SlapLands(b, edgeEnt))
	t0 = edgeI >= 0.0f;
	if (QI (t0))
	{
		qc::ArrayGet_vr_mpt_kind (edgeI);
		F (OFS_RETURN) = qc::VR_Melee_DecideOn (self, xHand, b, edgeI, F (OFS_RETURN), Ent (edgeEnt), edgeAt);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Melee_SlapLands (b, Ent (edgeEnt));
	}
	if (t0 && F (OFS_RETURN))
	{
		// if(b.mh_pend_ent == world || b.mh_pend_ent != edgeEnt || b.mh_c_f >= VR_Blade_From(b.mh_thing, b.mh_bfrom))
		t0 = E (b)->mh_pend_ent == G->world;
		if (!QI (t0))
		{
			t1 = E (b)->mh_pend_ent.ofs () != edgeEnt;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (b)->mh_c_f;
			t1 = t1 >= qc::VR_Blade_From (E (b)->mh_thing, E (b)->mh_bfrom);
		}
		if (t0 || t1)
		{
			// b.mh_pend_ent = world;
			b.set (&qfields::mh_pend_ent, G->world);
			// b.mh_c_ent = edgeEnt;
			b.set (&qfields::mh_c_ent, Ent (edgeEnt));
			// b.mh_c_pos = edgeAt;
			b.set (&qfields::mh_c_pos, edgeAt);
			// b.mh_c_dir = edgeDir;
			b.set (&qfields::mh_c_dir, edgeDir);
			// b.mh_c_normal = b.mh_c_dir * -1;
			b.set (&qfields::mh_c_normal, E (b)->mh_c_dir * -1.0f);
			// return TRUE;
			return G->TRUE_;
		}
		// if(hiltI >= 0 && b.mh_pend_ent == world && VR_Melee_DecideOn(xHand, b, hiltI, vr_mpt_kind[hiltI], hiltEnt, hiltAt))
	}
	t0 = hiltI >= 0.0f;
	if (QI (t0))
	{
		t1 = E (b)->mh_pend_ent == G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		qc::ArrayGet_vr_mpt_kind (hiltI);
		F (OFS_RETURN) = qc::VR_Melee_DecideOn (self, xHand, b, hiltI, F (OFS_RETURN), Ent (hiltEnt), hiltAt);
	}
	if (t0 && F (OFS_RETURN))
	{
		// b.mh_c_ent = hiltEnt;
		b.set (&qfields::mh_c_ent, Ent (hiltEnt));
		// b.mh_c_pos = hiltAt;
		b.set (&qfields::mh_c_pos, hiltAt);
		// b.mh_c_dir = hiltDir;
		b.set (&qfields::mh_c_dir, hiltDir);
		// b.mh_c_normal = b.mh_c_dir * -1;
		b.set (&qfields::mh_c_normal, E (b)->mh_c_dir * -1.0f);
		// if(b.mh_kind != VR_MKIND_POMMEL)
		if (E (b)->mh_kind != G->VR_ATT_DAGGER_)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// b.mh_pend_ent = hiltEnt;
		b.set (&qfields::mh_pend_ent, Ent (hiltEnt));
		// b.mh_pend_time = VR_PlayerTime();
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		b.set (&qfields::mh_pend_time, F (OFS_RETURN));
		// b.mh_pend_pos = hiltAt;
		b.set (&qfields::mh_pend_pos, hiltAt);
		// b.mh_pend_dir = b.mh_c_dir;
		b.set (&qfields::mh_pend_dir, E (b)->mh_c_dir);
		// b.mh_pend_kind = b.mh_kind;
		b.set (&qfields::mh_pend_kind, E (b)->mh_kind);
		// b.mh_pend_strength = b.mh_strength;
		b.set (&qfields::mh_pend_strength, E (b)->mh_strength);
		// b.mh_pend_speed = b.mh_speed;
		b.set (&qfields::mh_pend_speed, E (b)->mh_speed);
		// b.mh_pend_dmgspeed = b.mh_dmgspeed;
		b.set (&qfields::mh_pend_dmgspeed, E (b)->mh_dmgspeed);
		// b.mh_pend_core = b.mh_core;
		b.set (&qfields::mh_pend_core, E (b)->mh_core);
		// b.mh_pend_part = b.mh_part;
		b.set (&qfields::mh_pend_part, E (b)->mh_part);
		// b.mh_pend_way = b.mh_way;
		t1 = QF (QCPP_ADDRESS (b, fld::mh_pend_way, 118453));
		QCPP_STOREP (QI (t1), E (b)->mh_way);
	}
	// if(b.mh_pend_ent != world && VR_PlayerTime() - b.mh_pend_time >= VR_Melee_PommelWait())
	t0 = E (b)->mh_pend_ent != G->world;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		t1 = F (OFS_RETURN) - E (b)->mh_pend_time;
		t1 = t1 >= qc::VR_Melee_PommelWait ();
	}
	if (t0 && t1)
	{
		// b.mh_c_ent = b.mh_pend_ent;
		b.set (&qfields::mh_c_ent, E (b)->mh_pend_ent);
		// b.mh_c_pos = b.mh_pend_pos;
		b.set (&qfields::mh_c_pos, E (b)->mh_pend_pos);
		// b.mh_c_dir = b.mh_pend_dir;
		b.set (&qfields::mh_c_dir, E (b)->mh_pend_dir);
		// b.mh_c_normal = b.mh_c_dir * -1;
		b.set (&qfields::mh_c_normal, E (b)->mh_c_dir * -1.0f);
		// b.mh_kind = b.mh_pend_kind;
		b.set (&qfields::mh_kind, E (b)->mh_pend_kind);
		// b.mh_strength = b.mh_pend_strength;
		b.set (&qfields::mh_strength, E (b)->mh_pend_strength);
		// b.mh_speed = b.mh_pend_speed;
		b.set (&qfields::mh_speed, E (b)->mh_pend_speed);
		// b.mh_dmgspeed = b.mh_pend_dmgspeed;
		b.set (&qfields::mh_dmgspeed, E (b)->mh_pend_dmgspeed);
		// b.mh_core = b.mh_pend_core;
		b.set (&qfields::mh_core, E (b)->mh_pend_core);
		// b.mh_part = b.mh_pend_part;
		b.set (&qfields::mh_part, E (b)->mh_pend_part);
		// b.mh_way = b.mh_pend_way;
		b.set (&qfields::mh_way, E (b)->mh_pend_way);
		// b.mh_pend_ent = world;
		b.set (&qfields::mh_pend_ent, G->world);
		// return b.mh_c_ent.takedamage && VR_Melee_Armed(xHand, b, b.mh_c_ent);
		t0 = E (E (b)->mh_c_ent)->takedamage;
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Melee_Armed (self, xHand, b, E (b)->mh_c_ent);
		}
		return t0 && F (OFS_RETURN);
	}
	// if(edgeI < 0 && hiltI < 0 && wallI >= 0 && VR_Melee_WallArmed(xHand, b) &&
	t0 = (edgeI < 0.0f) && (hiltI < 0.0f);
	t1 = wallI >= 0.0f;
	t0 = (t0 && t1) && qc::VR_Melee_WallArmed (self, xHand, b);
	if (QI (t0))
	{
		// (vr_melee_wallwin <= 0 || VR_PlayerTime() - b.mh_wall_blow >= VR_MELEE_WALL_AGAIN) &&
		t1 = G->vr_melee_wallwin <= 0.0f;
		if (!QI (t1))
		{
			F (OFS_RETURN) = qc::VR_PlayerTime ();
			t2 = (F (OFS_RETURN) - E (b)->mh_wall_blow) >= G->VR_MELEE_POMMEL_RUN_;
		}
		t1 = t1 || t2;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_Melee_WallDecide(xHand, b, wallI) && VR_Melee_SlapLands(b, wallEnt) && VR_Melee_WallFresh(b, wallNormal, wallAt))
		F (OFS_RETURN) = qc::VR_Melee_WallDecide (self, xHand, b, wallI);
	}
	if (((t0 && F (OFS_RETURN)) && qc::VR_Melee_SlapLands (b, Ent (wallEnt))) &&
	    qc::VR_Melee_WallFresh (b, wallNormal, wallAt))
	{
		// b.mh_c_ent = wallEnt;
		b.set (&qfields::mh_c_ent, Ent (wallEnt));
		// b.mh_c_pos = wallAt;
		b.set (&qfields::mh_c_pos, wallAt);
		// b.mh_c_dir = wallDir;
		b.set (&qfields::mh_c_dir, wallDir);
		// b.mh_c_normal = wallNormal;
		b.set (&qfields::mh_c_normal, wallNormal);
		// b.mh_c_blunt = vr_mpt_kind[wallI] != VR_MPT_EDGE;
		qc::ArrayGet_vr_mpt_kind (wallI);
		b.set (&qfields::mh_c_blunt, F (OFS_RETURN) != G->cVR_OffHand);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_melee.qc:1942
float VR_Blow_Contact (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blow_Contact);
	float t1 = F (79191); // (read before written on a path: the VM's slot)
	int b, t0;
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// if(b.mh_c_ent == world && b.mh_c_pos == '0 0 0')
	t0 = QI (E (b)->mh_c_ent == G->world);
	if (t0)
	{
		t1 = qveq (E (b)->mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (QF (t0) && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// trace_ent = b.mh_c_ent;
	G->trace_ent = E (b)->mh_c_ent;
	// trace_endpos = b.mh_c_pos;
	G->trace_endpos = E (b)->mh_c_pos;
	// trace_plane_normal = b.mh_c_normal;
	G->trace_plane_normal = E (b)->mh_c_normal;
	// v_forward = b.mh_c_dir;
	G->v_forward = E (b)->mh_c_dir;
	// trace_fraction = 0.5;
	G->trace_fraction = 0.5f;
	// trace_startsolid = FALSE;
	G->trace_startsolid = G->cVR_OffHand;
	// trace_allsolid = FALSE;
	G->trace_allsolid = G->cVR_OffHand;
	// return TRUE;
	return G->TRUE_;
}

// vr_melee.qc:1960
float VR_Blow_Strength (Ent self, float xHand)
{
	const FnFrame frame (fnum::VR_Blow_Strength);
	float t0;
	// return VR_Blow(xHand).mh_strength;
	t0 = E (qc::VR_Blow (self, xHand))->mh_strength;
	return t0;
}

// vr_melee.qc:1966
float VR_Blow_Counter (Ent self, float xHand)
{
	const FnFrame frame (fnum::VR_Blow_Counter);
	float c, ternary;
	// float c = VR_Blow(xHand).mh_counter;
	c = E (qc::VR_Blow (self, xHand))->mh_counter;
	// return c > 0 ? c : 1;
	if (c > 0.0f)
	{
		ternary = c;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_melee.qc:1973
float VR_Blow_Exhaust (Ent self, float xHand)
{
	const FnFrame frame (fnum::VR_Blow_Exhaust);
	float c, ternary;
	// float c = VR_Blow(xHand).mh_exhaust;
	c = E (qc::VR_Blow (self, xHand))->mh_exhaust;
	// return c > 0 ? c : 1;
	if (c > 0.0f)
	{
		ternary = c;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_melee.qc:1979
Str VR_Melee_KindName (float xKind, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_KindName);
	int ternary, ternary_77502, ternary_77503;
	// if(xKind == VR_MKIND_STAB)
	if (xKind == G->TRUE_)
	{
		// return xThing == VR_MTHING_SWORD ? "stab" : "jab";
		if (xThing == G->TRUE_)
		{
			ternary = qstr::stab.id ();
			return Str (ternary);
		}
		ternary = qstr::jab.id ();
		return Str (ternary);
	}
	// if(xKind == VR_MKIND_POMMEL)
	if (xKind == G->VR_ATT_DAGGER_)
	{
		// return xThing == VR_MTHING_GUN ? "butt strike" : (xThing == VR_MTHING_CROWBAR ? "chisel strike" : "pommel strike");
		if (xThing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			ternary_77502 = qstr::butt_strike.id ();
			return Str (ternary_77502);
		}
		if (xThing == G->AID_PLASMA_)
		{
			ternary_77503 = qstr::chisel_strike.id ();
		}
		else
		{
			ternary_77503 = qstr::pommel_strike.id ();
		}
		ternary_77502 = ternary_77503;
		return Str (ternary_77502);
	}
	// if(xKind == VR_MKIND_PUNCH)
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return "punch";
		return qstr::punch;
	}
	// if(xKind == VR_MKIND_SLAP)
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return "slap";
		return qstr::slap;
	}
	// if(xThing == VR_MTHING_SWORD)
	if (xThing == G->TRUE_)
	{
		// return "slash";
		return qstr::slash;
	}
	// if(xThing == VR_MTHING_AXE)
	if (xThing == G->VR_ATT_DAGGER_)
	{
		// return "chop";
		return qstr::chop;
	}
	// if(xThing == VR_MTHING_SAW)
	if (xThing == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return "cut";
		return qstr::cut;
	}
	// if(xThing == VR_MTHING_CROWBAR)
	if (xThing == G->AID_PLASMA_)
	{
		// return "strike";
		return qstr::strike;
	}
	// return "swing";
	return qstr::swing;
}

// vr_melee.qc:2023
Str VR_Melee_HitSound (Str xSound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HitSound);
	float j, ternary, k, ternary_77505, t0;
	int ternary_77502, ternary_77503, ternary_77506, ternary_77507;
	// if(vr_melee_slap)
	if (G->vr_melee_slap != 0.0f)
	{
		// float j = min(3, 1 + floor(random() * 3));
		t0 = 1.0f + qbi::floor (qbi::random () * 3.0f);
		j = qbi::min_ (3.0f, t0);
		// if(vr_melee_slap_last)
		if (G->vr_melee_slap_last != 0.0f)
		{
			// j = vr_melee_slap_last + (random() < 0.5 ? 1 : 2);
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 2.0f;
			}
			j = G->vr_melee_slap_last + ternary;
			// if(j > 3)
			if (j > 3.0f)
			{
				// j = j - 3;
				j = j - 3.0f;
			}
			// vr_melee_slap_last = j;
		}
		G->vr_melee_slap_last = j;
		// xSound = j == 1 ? "vr/slap1.wav" : (j == 2 ? "vr/slap2.wav" : "vr/slap3.wav");
		if (j == 1.0f)
		{
			ternary_77502 = qstr::vr_slap1_wav.id ();
		}
		else
		{
			if (j == 2.0f)
			{
				ternary_77503 = qstr::vr_slap2_wav.id ();
			}
			else
			{
				ternary_77503 = qstr::vr_slap3_wav.id ();
			}
			ternary_77502 = ternary_77503;
		}
		xSound = Str (ternary_77502);
		// dprint(sprintf("melee sound: %s\n", xSound));
		bi::dprint (bi::sprintf (qstr::melee_sound_s_nl, xSound));
		// return xSound;
		return xSound;
	}
	// if(vr_melee_blunt)
	if (G->vr_melee_blunt != 0.0f)
	{
		// float k = min(3, 1 + floor(random() * 3));
		t0 = 1.0f + qbi::floor (qbi::random () * 3.0f);
		k = qbi::min_ (3.0f, t0);
		// if(vr_melee_pommel_last)
		if (G->vr_melee_pommel_last != 0.0f)
		{
			// k = vr_melee_pommel_last + (random() < 0.5 ? 1 : 2);
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				ternary_77505 = 1.0f;
			}
			else
			{
				ternary_77505 = 2.0f;
			}
			k = G->vr_melee_pommel_last + ternary_77505;
			// if(k > 3)
			if (k > 3.0f)
			{
				// k = k - 3;
				k = k - 3.0f;
			}
			// vr_melee_pommel_last = k;
		}
		G->vr_melee_pommel_last = k;
		// xSound = k == 1 ? "vr/pommel1.wav" : (k == 2 ? "vr/pommel2.wav" : "vr/pommel3.wav");
		if (k == 1.0f)
		{
			ternary_77506 = qstr::vr_pommel1_wav.id ();
		}
		else
		{
			if (k == 2.0f)
			{
				ternary_77507 = qstr::vr_pommel2_wav.id ();
			}
			else
			{
				ternary_77507 = qstr::vr_pommel3_wav.id ();
			}
			ternary_77506 = ternary_77507;
		}
		xSound = Str (ternary_77506);
	}
	// dprint(sprintf("melee sound: %s\n", xSound));
	bi::dprint (bi::sprintf (qstr::melee_sound_s_nl, xSound));
	// return xSound;
	return xSound;
}

// vr_melee.qc:2060
Str VR_Melee_Category (float xKind, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Category);
	// if(xThing == VR_MTHING_GUN)
	if (xThing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return "gun";
		return qstr::gun;
	}
	// if(xKind == VR_MKIND_STAB)
	if (xKind == G->TRUE_)
	{
		// return "stab";
		return qstr::stab;
	}
	// if(xKind == VR_MKIND_POMMEL)
	if (xKind == G->VR_ATT_DAGGER_)
	{
		// return "pommel";
		return qstr::pommel;
	}
	// if(xKind == VR_MKIND_PUNCH)
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return "punch";
		return qstr::punch;
	}
	// if(xKind == VR_MKIND_SLAP)
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return "slap";
		return qstr::slap;
	}
	// return "slash";
	return qstr::slash;
}

// vr_melee.qc:2086
float VR_Melee_SwingNeed (float, Ent b, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_SwingNeed);
	float minSpeed, s, vz, ternary, t0;
	// float minSpeed = VR_Melee_MinSpeedOf(b);
	minSpeed = qc::VR_Melee_MinSpeedOf (b);
	// if(b.mh_thing != VR_MTHING_FIST)
	if (E (b)->mh_thing != G->cVR_OffHand)
	{
		// return minSpeed * VR_MELEE_ARM;
		return minSpeed * G->VR_MELEE_ARM_;
	}
	// float s = vlen(xVel);
	s = qbi::vlen (xVel);
	// float vz = s > 0 ? xVel_z / s : 0;
	if (s > 0.0f)
	{
		ternary = xVel.z / s;
	}
	else
	{
		ternary = 0.0f;
	}
	vz = ternary;
	// return minSpeed * (1 + VR_MELEE_UP * max(0, vz) + VR_MELEE_DOWN * max(0, -vz - VR_MELEE_DOWN_FROM));
	t0 = 1.0f + (G->cVR_Forcegrab_AfterFoe * qbi::max_ (0.0f, vz));
	return minSpeed * (t0 + (G->VR_MELEE_GUN_LAND_ * qbi::max_ (0.0f, (0.0f - vz) - G->VR_RAGDOLL_LETGO_SPARE_)));
}

// vr_melee.qc:2100
float VR_Melee_LandNeed (float xHand, Ent b, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_LandNeed);
	float need;
	// float need = VR_Melee_SwingNeed(xHand, b, xVel);
	need = qc::VR_Melee_SwingNeed (xHand, b, xVel);
	// if(b.mh_thing == VR_MTHING_FIST)
	if (E (b)->mh_thing == G->cVR_OffHand)
	{
		// return need * VR_MELEE_PUNCH_LAND;
		return need * G->VR_MELEE_PUNCH_LAND_;
	}
	// if(b.mh_thing == VR_MTHING_GUN)
	if (E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return need * VR_MELEE_GUN_LAND;
		return need * G->VR_MELEE_GUN_LAND_;
	}
	// return need;
	return need;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_rib_p0 ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rib_p0 (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rib_p1 ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rib_p1 (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rib_i ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rib_i (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rib_r ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rib_r (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_rib_p0 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rib_p0 (F (OFS_PARM0));
}
void ArrayGet_vr_rib_p1 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rib_p1 (F (OFS_PARM0));
}
void ArrayGet_vr_rib_r ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rib_r (F (OFS_PARM0));
}
void ArraySet_vr_rib_wd ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rib_wd (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_rib_i ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rib_i (F (OFS_PARM0));
}
void ArraySet_vr_rib_wat ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rib_wat (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rib_wn ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rib_wn (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_rib_wd ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rib_wd (F (OFS_PARM0));
}
void ArrayGet_vr_rib_wn ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rib_wn (F (OFS_PARM0));
}
void ArrayGet_vr_rib_wat ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rib_wat (F (OFS_PARM0));
}
void VR_Melee_Wrist ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Melee_Wrist (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_PlayerTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PlayerTime ();
}
void VR_Melee_TurnVel ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Melee_TurnVel (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Melee_Track ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Track (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Melee_PointVel ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Melee_PointVel (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Blow_Strikable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blow_Strikable (game::self (), Ent (I (OFS_PARM0)));
}
void VR_Blow_StrikesAsWall ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blow_StrikesAsWall (Ent (I (OFS_PARM0)));
}
void VR_Melee_Way ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Melee_Way (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2)).id ();
}
void VR_Melee_Wiggled ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Wiggled (Ent (I (OFS_PARM0)));
}
void VR_Melee_Reloading ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Reloading (game::self (), Ent (I (OFS_PARM0)));
}
void VR_Melee_WristMoved ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_WristMoved (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Melee_CameFar ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_CameFar (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Melee_PulledBack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_PulledBack (Ent (I (OFS_PARM0)));
}
void VR_Melee_PommelWeight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_PommelWeight (F (OFS_PARM0));
}
void VR_Melee_Decide ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Decide (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_Melee_DecideOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_DecideOn (game::self (),
	                                        F (OFS_PARM0),
	                                        Ent (I (OFS_PARM1)),
	                                        F (OFS_PARM2),
	                                        F (OFS_PARM3),
	                                        Ent (I (OFS_PARM4)),
	                                        QV (OFS_PARM5));
}
void VR_Melee_SlapLands ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_SlapLands (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Melee_Multi ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Multi (Ent (I (OFS_PARM0)));
}
void VR_Melee_HitHas ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_HitHas (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Melee_HitAdd ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_HitAdd (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Melee_HitClear ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_HitClear (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Melee_MultiRoom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_MultiRoom (Ent (I (OFS_PARM0)));
}
void VR_Melee_Armed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Armed (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
}
void VR_Melee_WallArmed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_WallArmed (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Melee_Rearm ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_Rearm (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Melee_WallTaken ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_WallTaken (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_Melee_WallInto ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_WallInto (game::self (),
	                                        Ent (I (OFS_PARM0)),
	                                        F (OFS_PARM1),
	                                        QV (OFS_PARM2),
	                                        QV (OFS_PARM3),
	                                        QV (OFS_PARM4));
}
void VR_Melee_WallEntered ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_WallEntered (game::self (),
	                                           Ent (I (OFS_PARM0)),
	                                           F (OFS_PARM1),
	                                           QV (OFS_PARM2),
	                                           QV (OFS_PARM3),
	                                           QV (OFS_PARM4),
	                                           QV (OFS_PARM5));
}
void VR_Melee_WallDecide ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_WallDecide (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Melee_WallHeld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_WallHeld (game::self (),
	                                        Ent (I (OFS_PARM0)),
	                                        F (OFS_PARM1),
	                                        QV (OFS_PARM2),
	                                        QV (OFS_PARM3),
	                                        F (OFS_PARM4));
}
void VR_Melee_WallLeft ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_WallLeft (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Melee_WallFresh ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_WallFresh (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Melee_BoxTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_BoxTarget (Ent (I (OFS_PARM0)));
}
void VR_Melee_CorpseTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_CorpseTarget (Ent (I (OFS_PARM0)));
}
void VR_Melee_StartsIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_StartsIn (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Melee_PunchedIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_PunchedIn (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_Melee_RibAdd ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_RibAdd (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Melee_HeadLines ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_HeadLines (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Melee_HeadAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_HeadAt (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_Melee_ArcRib ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_ArcRib (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Melee_Ribs ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_Ribs (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Melee_RibScore ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_RibScore (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4));
}
void VR_Melee_ShowFast ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_ShowFast (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Melee_Show ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_Show (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Melee_Sweep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Sweep (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Melee_SweepNow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_SweepNow (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Blow_Contact ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blow_Contact (game::self (), F (OFS_PARM0));
}
void VR_Blow_Strength ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blow_Strength (game::self (), F (OFS_PARM0));
}
void VR_Blow_Counter ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blow_Counter (game::self (), F (OFS_PARM0));
}
void VR_Blow_Exhaust ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blow_Exhaust (game::self (), F (OFS_PARM0));
}
void VR_Melee_KindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Melee_KindName (F (OFS_PARM0), F (OFS_PARM1)).id ();
}
void VR_Melee_HitSound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Melee_HitSound (Str (I (OFS_PARM0))).id ();
}
void VR_Melee_Category ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Melee_Category (F (OFS_PARM0), F (OFS_PARM1)).id ();
}
void VR_Melee_SwingNeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_SwingNeed (F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_Melee_LandNeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_LandNeed (F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
} // namespace qct
