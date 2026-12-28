// vr_stealth.cpp -- the game code of QuakeC's vr_stealth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_shared_world.hpp"
#include "decls/vr_stealth.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_arena.h"
#include "decls/vr_mg.h"
#include "decls/weapons.h"
#include "gview/vr_stealth.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"
#include "vr_radiuslist.h"
#include "../vr/tunables/vr_tunables_stealth.hpp"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the noise think's zones)
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int stl_post_yaw = 749;
constexpr int nextthink = 46;
constexpr int classname = 28;
constexpr int stl_walk_check = 764;
constexpr int stl_post_walk = 751;
constexpr int wt_state = 1949;
constexpr int stl_notice = 807;
constexpr int stl_scan_time = 766;
constexpr int flags = 76;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Stealth_On = 2041;
constexpr int VR_Stealth_Line = 2042;
constexpr int VR_Stealth_Log = 2043;
constexpr int VR_Stealth_ClassOf = 2044;
constexpr int VR_Stealth_Applies = 2045;
constexpr int VR_Stealth_AppliesAlive = 2046;
constexpr int VR_Stealth_AD = 2047;
constexpr int VR_Stealth_Path = 2048;
constexpr int VR_Stealth_SetPath = 2049;
constexpr int VR_Stealth_Walks = 2050;
constexpr int VR_Stealth_Found = 2051;
constexpr int VR_Stealth_MeterOn = 2052;
constexpr int VR_Stealth_Hearing = 2053;
constexpr int VR_Stealth_Ambusher = 2054;
constexpr int VR_Stealth_Anim = 2055;
constexpr int VR_Stealth_Via = 2056;
constexpr int VR_Stealth_WayTo = 2057;
constexpr int VR_Stealth_MarkerVia = 2058;
constexpr int VR_Stealth_TrailNav = 2059;
constexpr int VR_Stealth_GateSight = 2060;
constexpr int VR_Stealth_Carried = 2061;
constexpr int VR_Stealth_ViaAfter = 2062;
constexpr int VR_Stealth_Crossed = 2063;
constexpr int VR_Stealth_ChaseGate = 2064;
constexpr int VR_Stealth_MarkerThink = 2065;
constexpr int VR_Stealth_MarkerAt = 2066;
constexpr int VR_Stealth_Phase = 2067;
constexpr int VR_Stealth_Reset = 2068;
constexpr int VR_Stealth_Finish = 2069;
constexpr int VR_Stealth_GoBack = 2070;
constexpr int VR_Stealth_Voice = 2071;
constexpr int VR_Stealth_ShareLater = 2072;
constexpr int VR_Stealth_Share = 2073;
constexpr int VR_Stealth_ShareThinkNow = 2074;
constexpr int VR_Stealth_ShareThink = 2075;
constexpr int VR_Stealth_AlertVia = 2076;
constexpr int VR_Stealth_Alert = 2077;
constexpr int VR_Stealth_Spot = 2078;
constexpr int VR_Stealth_Hostile = 2079;
constexpr int VR_Stealth_LightOf = 2080;
constexpr int VR_Stealth_LightShare = 2081;
constexpr int VR_Stealth_MoveShare = 2082;
constexpr int VR_Stealth_CrouchShare = 2083;
constexpr int VR_Stealth_SeeNow = 2084;
constexpr int VR_Stealth_See = 2085;
constexpr int VR_Stealth_Beam = 2086;
constexpr int VR_Stealth_InView = 2087;
constexpr int VR_Stealth_LookAbout = 2088;
constexpr int VR_Stealth_TickNow = 2089;
constexpr int VR_Stealth_Tick = 2090;
constexpr int VR_Stealth_Turn = 2091;
constexpr int VR_Stealth_Molten = 2092;
constexpr int VR_Stealth_Scouts = 2093;
constexpr int VR_Stealth_ScoutNext = 2094;
constexpr int VR_Stealth_ScoutLook = 2095;
constexpr int VR_Stealth_ScoutWalk = 2096;
constexpr int VR_Stealth_StandNow = 2097;
constexpr int VR_Stealth_Stand = 2098;
constexpr int VR_Stealth_WalkNow = 2099;
constexpr int VR_Stealth_Walk = 2100;
constexpr int VR_Stealth_TrailOff = 2101;
constexpr int VR_Stealth_SpotAbout = 2102;
constexpr int VR_Stealth_TrailSpot = 2103;
constexpr int VR_Stealth_TrailSearch = 2104;
constexpr int VR_Stealth_TrailTo = 2105;
constexpr int VR_Stealth_Carry = 2106;
constexpr int VR_Stealth_TrailAhead = 2107;
constexpr int VR_Stealth_Teleported = 2108;
constexpr int VR_Stealth_TrailGate = 2109;
constexpr int VR_Stealth_GateMid = 2110;
constexpr int VR_Stealth_Trail = 2111;
constexpr int VR_Stealth_LoseNow = 2112;
constexpr int VR_Stealth_Lose = 2113;
constexpr int VR_Stealth_Noise = 2114;
constexpr int VR_Stealth_Gather = 2115;
constexpr int VR_Stealth_InLiquid = 2116;
constexpr int VR_Stealth_NoiseLine = 2117;
constexpr int VR_Stealth_NoisePath = 2118;
constexpr int VR_Stealth_NoiseGates = 2119;
constexpr int VR_Stealth_ClueNear = 2120;
constexpr int VR_Stealth_HeardClue = 2121;
constexpr int VR_Stealth_NoiseThinkNow = 2122;
constexpr int VR_Stealth_NoiseThink = 2123;
constexpr int VR_Stealth_Shot = 2124;
constexpr int VR_Stealth_PropNoise = 2125;
constexpr int VR_Stealth_Blast = 2126;
constexpr int VR_Stealth_GrazeNow = 2127;
constexpr int VR_Stealth_Graze = 2128;
constexpr int VR_Stealth_GrazeMissile = 2129;
constexpr int VR_Stealth_SneakMult = 2130;
constexpr int VR_Stealth_Died = 2131;
constexpr int VR_Stealth_Cry = 2132;
constexpr int VR_Stealth_Killed = 2133;
constexpr int VR_Stealth_BoxNear = 2134;
constexpr int VR_Stealth_Contact = 2135;
constexpr int VR_Stealth_PlayerFrameNow = 2136;
constexpr int VR_Stealth_PlayerFrame = 2137;
constexpr int VR_Stealth_Frame = 2138;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm alert_kind_g_power_2f_at {55952}; // "alert (kind %g, power %.2f) at %v%s"
constexpr game::StrImm bang {55954}; // "!"
constexpr game::StrImm came_out {55979}; // "came out"
constexpr game::StrImm demon_idle1_wav {55576}; // "demon/idle1.wav"
constexpr game::StrImm dog_idle_wav {55571}; // "dog/idle.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grem_idle_wav {55944}; // "grem/idle.wav"
constexpr game::StrImm heard_a_clue_at_v {55985}; // "heard a clue at %v"
constexpr game::StrImm hostile {55958}; // "hostile"
constexpr game::StrImm hostile_shared {55947}; // "hostile (shared)"
constexpr game::StrImm idle_again {55943}; // "idle again"
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm lost_him_1f_s_unseen_trail {55981}; // "lost him (%.1f s unseen, trail %g)"
constexpr game::StrImm monster_armagon {53658}; // "monster_armagon"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_boss_final {55936}; // "monster_boss_final"
constexpr game::StrImm monster_brute {55780}; // "monster_brute"
constexpr game::StrImm monster_d1boss {55782}; // "monster_d1boss"
constexpr game::StrImm monster_d2boss {55783}; // "monster_d2boss"
constexpr game::StrImm monster_demodog {55938}; // "monster_demodog"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_kamikaze {55779}; // "monster_kamikaze"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_oldone {53858}; // "monster_oldone"
constexpr game::StrImm monster_oldone_new {53860}; // "monster_oldone_new"
constexpr game::StrImm monster_scourge {53656}; // "monster_scourge"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_shub {55937}; // "monster_shub_"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm not_through_in_time {55980}; // "not through in time"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm phase_g_stuck_g_walks_g {55941}; // "phase %g (stuck %g, walks %g)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm qmark {55948}; // "?"
constexpr game::StrImm reset_quake_s_ai {55942}; // "reset (Quake's AI)"
constexpr game::StrImm scourge_idle_wav {55945}; // "scourge/idle.wav"
constexpr game::StrImm scouting_spot_g_at_v {55966}; // "scouting: spot %g at %v"
constexpr game::StrImm shambler_sidle_wav {55600}; // "shambler/sidle.wav"
constexpr game::StrImm soldier_idle_wav {55583}; // "soldier/idle.wav"
constexpr game::StrImm stealth_2f_noise_g_range_0f {55982}; // "stealth: %.2f noise %g, range %.0f, at %v (%s)\n"
constexpr game::StrImm stealth_2f_s_at_v_s {55935}; // "stealth: %.2f %s at %v: %s\n"
constexpr game::StrImm stealth_2f_s_hears_noise_g {55984}; // "stealth: %.2f %s hears noise %g (range %g) through gate %..."
constexpr game::StrImm stealth_2f_s_hears_noise_g_2 {55986}; // "stealth: %.2f %s hears noise %g (range %g) at %g units (r..."
constexpr game::StrImm stealth_2f_s_meter_2f_rate {55959}; // "stealth: %.2f %s meter %.2f (rate %.2f: light %.2f near %..."
constexpr game::StrImm stl_marker {55939}; // "stl_marker"
constexpr game::StrImm stl_noise {55983}; // "stl_noise"
constexpr game::StrImm stl_share {55946}; // "stl_share"
constexpr game::StrImm stuck_g_walking_to_v_goal {55967}; // "stuck %g walking to %v (goal %s, yaw %.0f, ideal %.0f)"
constexpr game::StrImm through_gate_g {55953}; // " through gate %g"
constexpr game::StrImm through_gate_g_back_g_point {55940}; // "through gate %g (back %g): point %v via %g, post via %g"
constexpr game::StrImm touched {54656}; // "touched"
constexpr game::StrImm trail_1_on_through_his_teleporter {55977}; // "trail 1: on through his teleporter at %v"
constexpr game::StrImm trail_1_through_his_teleporter_at {55976}; // "trail 1: through his teleporter at %v"
constexpr game::StrImm trail_1_through_his_teleporter_s {55978}; // "trail 1 through his teleporter: %s"
constexpr game::StrImm trail_3_on_at_him {55973}; // "trail 3: on at him"
constexpr game::StrImm trail_3_searching_about_v {55972}; // "trail 3: searching about %v"
constexpr game::StrImm trail_g_to_v_his_way {55974}; // "trail %g: to %v (his way %v)"
constexpr game::StrImm trigger_teleport {53551}; // "trigger_teleport"
constexpr game::StrImm walk_over_0f_to_go_via {55968}; // "walk over: %.0f to go (via %g), stuck %g, timed out %g, m..."
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_stealth.qc:16
float VR_Stealth_On ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_On);
	return qbi::cvar_hget (G->cvarh_vr_ai_enhanced) && (!G->deathmatch);
}

// vr_stealth.qc:23
void VR_Stealth_Line (glm::vec3 a, glm::vec3 b, float nomonsters, Ent ig)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Line);
	float t0 = qbi::cvar_hget (G->cvarh_vr_stealth_seethrough);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Stealth_On ();
	}
	if (t0 && F (OFS_RETURN))
	{
		bi::traceseethrough (a, b, nomonsters, ig);
		return;
	}
	bi::traceline (a, b, nomonsters, ig);
}

// vr_stealth.qc:33
void VR_Stealth_Log (Ent m, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Log);
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::stealth_2f_s_at_v_s, G->time, E (m)->classname.bits (), E (m)->origin, s));
	}
}

// vr_stealth.qc:42
void VR_Stealth_ClassOf (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ClassOf);
	int c = E (m)->classname.id ();
	m.set (&qfields::stl_class, 1.0f);
	m.set (&qfields::stl_hear, 1.0f);
	m.set (&qfields::stl_sight, 1.0f);
	// AD support: AD's monsters run AD's AI (its thinks and path: vr_ad_stealth.qc)
	m.set (&qfields::stl_ad, qc::VR_AD_StealthKind (m));
	// if((m.flags & (FL_FLY | FL_SWIM)) || m.stl_ad < 0 || (!m.stl_ad && (!m.th_stand || !m.th_walk)) ||
	int t0 = QI ((float)((int)E (m)->flags & (int)3.0f));
	float t1 = (QF (t0) != 0.0f) || (E (m)->stl_ad < 0.0f);
	t0 = QI (QF (t0) || t1 || (!E (m)->stl_ad && (!(E (m)->th_stand) || !(E (m)->th_walk))) ||
	         QCPP_SEQ (c, qstr::monster_boss) || QCPP_SEQ (c, qstr::monster_boss_final) ||
	         QCPP_SEQ (c, qstr::monster_oldone));
	t1 = QCPP_SEQ (c, qstr::monster_oldone_new);
	// (Dwell's bosses: DWELL.md P2b)
	if (QF (t0) || t1 || QCPP_SEQ (bi::substring (Str (c), 0.0f, 13.0f).id (), qstr::monster_shub) ||
	    QCPP_SEQ (c, qstr::monster_dragon) || QCPP_SEQ (c, qstr::monster_lava_man) ||
	    QCPP_SEQ (c, qstr::monster_armagon) || QCPP_SEQ (c, qstr::monster_super_shambler) ||
	    QCPP_SEQ (c, qstr::monster_d1boss) || QCPP_SEQ (c, qstr::monster_d2boss))
	{
		m.set (&qfields::stl_class, -1.0f);
		return;
	}
	if (QCPP_SEQ (c, qstr::monster_dog) || QCPP_SEQ (c, qstr::monster_demodog))
	{
		m.set (&qfields::stl_hear, 1.60000002f);
		return;
	}
	// (AD support: AD's zombies)
	if (QCPP_SEQ (c, qstr::monster_zombie) || QCPP_SEQ (c, qstr::monster_mummy) ||
	    (float)((int)E (m)->vr_ad_mon & (int)qk::VR_ADM_ZOMBIE))
	{
		m.set (&qfields::stl_hear, 0.400000006f);
		m.set (&qfields::stl_sight, 0.600000024f);
		return;
	}
	if (QCPP_SEQ (c, qstr::monster_demon1) || QCPP_SEQ (c, qstr::monster_shambler))
	{
		m.set (&qfields::stl_hear, 1.39999998f);
		return;
	}
	// (Dwell's: a screaming runner, all ears, half blind; DWELL.md P2b)
	if (QCPP_SEQ (c, qstr::monster_kamikaze))
	{
		m.set (&qfields::stl_hear, 1.20000005f);
		m.set (&qfields::stl_sight, 0.800000012f);
		return;
	}
	// (Dwell's Brute: the ogre's slow senses)
	if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_brute))
	{
		m.set (&qfields::stl_hear, 0.800000012f);
		m.set (&qfields::stl_sight, 0.899999976f);
	}
}

// vr_stealth.qc:83
float VR_Stealth_Applies (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Applies);
	if ((!qc::VR_Stealth_On () || E (m)->health <= 0.0f || E (m)->charmed || (E (m)->takedamage == qk::DAMAGE_NO)) ||
	    E (m)->solid == qk::SOLID_NOT || E (m)->vr_oblivious || E (m)->vr_knockdown)
	{
		return 0.0f;
	}
	if (!QI (E (m)->stl_class))
	{
		qc::VR_Stealth_ClassOf (m);
	}
	if (E (m)->stl_ad > 0.0f && qc::VR_AD_StealthPassive (m))
	{
		// (AD support: AD's passive mode: it ignores him until a fight starts, as AD's)
		return 0.0f;
	}
	return E (m)->stl_class > 0.0f;
}

// vr_stealth.qc:107
float VR_Stealth_AppliesAlive (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_AppliesAlive);
	float h = E (m)->health;
	m.set (&qfields::health, qbi::max_ (1.0f, h));
	float applies = qc::VR_Stealth_Applies (m);
	m.set (&qfields::health, h);
	return applies;
}

// vr_stealth.qc:117
float VR_Stealth_AD (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_AD);
	if (!QI (E (m)->stl_class))
	{
		qc::VR_Stealth_ClassOf (m);
	}
	return E (m)->stl_ad > 0.0f;
}

// vr_stealth.qc:127
Ent VR_Stealth_Path (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Path);
	if (qc::VR_Stealth_AD (m) != 0.0f)
	{
		float t0 = qc::VR_AD_StealthPath (m).bits ();
		return Ent (QI (t0));
	}
	return E (m)->movetarget;
}

// vr_stealth.qc:132
void VR_Stealth_SetPath (Ent m, Ent xPath)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_SetPath);
	if (qc::VR_Stealth_AD (m) != 0.0f)
	{
		qc::VR_AD_StealthSetPath (m, xPath);
		return;
	}
	m.set (&qfields::movetarget, xPath);
}

// vr_stealth.qc:142
float VR_Stealth_Walks (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Walks);
	int ternary;
	if (qc::VR_Stealth_AD (m) != 0.0f)
	{
		ternary = QI (E (m)->stl_ad == 1.0f);
		return QF (ternary);
	}
	ternary = QI (E (m)->th_walk != E (m)->th_stand);
	return QF (ternary);
}

// vr_stealth.qc:148
void VR_Stealth_Found (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Found);
	if (qc::VR_Stealth_AD (self) != 0.0f)
	{
		qc::VR_AD_StealthFound ();
		return;
	}
	qc::FoundTarget (self);
}

bool VR_Stealth_Waking (Ent self)
{
	QCPP_VM ();
	return self && self->think == game::Fn (fnum::VR_Stealth_Found);
}

// vr_stealth.qc:159
float VR_Stealth_MeterOn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_MeterOn);
	float t0 = qbi::cvar_hget (G->cvarh_vr_stealth_meter);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Stealth_Applies (self);
	}
	return t0 && F (OFS_RETURN);
}

// vr_stealth.qc:164
float VR_Stealth_Hearing (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Hearing);
	float ternary;
	if (qbi::cvar_hget (G->cvarh_vr_stealth_senses) != 0.0f)
	{
		ternary = E (m)->stl_hear;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_stealth.qc:169
float VR_Stealth_Ambusher (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Ambusher);
	float t0 = (float)((int)E (m)->spawnflags & (int)1.0f);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_stealth_ambush_deaf);
	}
	return t0 && F (OFS_RETURN);
}

// vr_stealth.qc:175
void VR_Stealth_Anim (Ent m, float xWalking)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Anim);
	int os = G->self.ofs ();
	float og = G->stl_anim_guard;
	G->self = m;
	G->stl_anim_guard = 1.0f;
	if (qc::VR_Stealth_AD (G->self) != 0.0f)
	{
		qc::VR_AD_StealthAnim (xWalking);
	}
	else if (xWalking != 0.0f)
	{
		QCALLD (E (G->self)->th_walk);
	}
	else
	{
		game::self ().set (&qfields::pausetime, 100000000.0f);
		QCALLD (E (G->self)->th_stand);
	}
	G->stl_anim_guard = og;
	G->self = Ent (os);
}

// vr_stealth.qc:208
float VR_Stealth_Via (float xGate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Via);
	if (xGate <= 0.0f)
	{
		return 0.0f;
	}
	if ((float)((int)bi::portal_ai_gateinfo (xGate, 1.0f) & (int)4.0f))
	{
		float face = bi::portal_ai_gateinfo (xGate, 2.0f);
		if (face > 0.0f)
		{
			return face;
		}
	}
	return 0.0f - xGate;
}

// vr_stealth.qc:227
glm::vec3 VR_Stealth_WayTo (glm::vec3 point, float xVia)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_WayTo);
	glm::vec3 ternary;
	if (!xVia || !((float)((int)bi::portal_ai_gateinfo (qbi::fabs (xVia), 1.0f) & (int)1.0f)))
	{
		return point;
	}
	glm::vec3 mid = bi::portal_ai_gate (qbi::fabs (xVia), 0.0f, qk::VEC_ORIGIN);
	glm::vec3 n = bi::portal_ai_gate (qbi::fabs (xVia), 1.0f, qk::VEC_ORIGIN);
	if (xVia > 0.0f)
	{
		ternary = mid - (n * 48.0f);
		return ternary;
	}
	ternary = mid + (n * 48.0f);
	return ternary;
}

// vr_stealth.qc:241
float VR_Stealth_MarkerVia (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_MarkerVia);
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int k = E (m)->stl_marker.ofs ();
	float t0 = k == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = QI (E (k)->owner != m);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (k)->classname, qstr::stl_marker));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_Stealth_On ());
	}
	if (t0 || QF (t1))
	{
		return 0.0f;
	}
	float via = E (m)->stl_lost_via;
	t0 = E (m)->stl_state == qk::STL_ALERT;
	if (QI (t0))
	{
		t1 = QI (E (m)->stl_phase == qk::STL_WALK);
	}
	if (t0 && QF (t1))
	{
		via = E (m)->stl_via;
	}
	else
	{
		t0 = E (m)->stl_state == qk::STL_ALERT;
		if (QI (t0))
		{
			t1 = QI (E (m)->stl_phase == qk::STL_RETURN);
		}
		if (t0 && QF (t1))
		{
			via = E (m)->stl_post_via;
		}
	}
	t0 = via <= 0.0f;
	if (!QI (t0))
	{
		glm::vec3 v0 = E (k)->origin;
		t1 = QI (qbi::vlen (v0 - qc::VR_Stealth_WayTo (E (k)->origin, via)) > 1.0f);
	}
	if (t0 || QF (t1))
	{
		return 0.0f;
	}
	return via;
}

// vr_stealth.qc:268
float VR_Stealth_TrailNav (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailNav);
	int k = E (m)->stl_marker.ofs ();
	if ((k == G->world.ofs ()) || (E (k)->owner != m) || QCPP_SNE (E (k)->classname, qstr::stl_marker) ||
	    !qc::VR_Stealth_On ())
	{
		return 0.0f;
	}
	if ((E (m)->stl_state == qk::STL_ALERT) && (E (m)->enemy == G->world))
	{
		return qbi::cvar_hget (G->cvarh_vr_nav_alert) &&
		       ((E (m)->stl_phase == qk::STL_WALK) || (E (m)->stl_phase == qk::STL_RETURN) ||
		        (E (m)->stl_phase == qk::STL_SEARCH));
	}
	return qbi::cvar_hget (G->cvarh_vr_nav_trail) && (E (m)->stl_trail > 0.0f) && (E (m)->enemy != G->world);
}

// vr_stealth.qc:285
float VR_Stealth_GateSight (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_GateSight);
	float t0 = qbi::cvar_hget (G->cvarh_vr_stealth_gates);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Stealth_MeterOn (self);
	}
	return t0 && F (OFS_RETURN);
}

// vr_stealth.qc:291
glm::vec3 VR_Stealth_Carried (glm::vec3 p, glm::vec3 xFrom, glm::vec3 xTo, float xYaw)
{
	const FnFrame frame (fnum::VR_Stealth_Carried);
	glm::vec3 r;
	float c = qbi::cos (xYaw * 0.0174532924f);
	float s = qbi::sin (xYaw * 0.0174532924f);
	glm::vec3 d = p - xFrom;
	r.x = (d.x * c) - (d.y * s);
	r.y = (d.x * s) + (d.y * c);
	r.z = d.z;
	return xTo + r;
}

// vr_stealth.qc:305
float VR_Stealth_ViaAfter (float xVia, float xFace, float xBack)
{
	const FnFrame frame (fnum::VR_Stealth_ViaAfter);
	if ((xVia > 0.0f) && (xVia == xFace))
	{
		return 0.0f;
	}
	return xBack;
}

// vr_stealth.qc:315
void VR_Stealth_Crossed (Ent m, glm::vec3 xFrom, float xYaw, float xFace, float xBack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Crossed);
	if (!(float)((int)E (m)->flags & (int)qk::FL_MONSTER) || !qc::VR_Stealth_On ())
	{
		return;
	}
	glm::vec3 to = E (m)->origin;
	m.set (&qfields::stl_point, qc::VR_Stealth_Carried (E (m)->stl_point, xFrom, to, xYaw));
	m.set (&qfields::stl_via, qc::VR_Stealth_ViaAfter (E (m)->stl_via, xFace, xBack));
	m.set (&qfields::stl_post, qc::VR_Stealth_Carried (E (m)->stl_post, xFrom, to, xYaw));
	m.set (&qfields::stl_post_via, qc::VR_Stealth_ViaAfter (E (m)->stl_post_via, xFace, xBack));
	m.set (&qfields::stl_post_yaw, bi::anglemod (E (m)->stl_post_yaw + xYaw));
	m.set (&qfields::stl_lost_at, qc::VR_Stealth_Carried (E (m)->stl_lost_at, xFrom, to, xYaw));
	m.set (&qfields::stl_lost_via, qc::VR_Stealth_ViaAfter (E (m)->stl_lost_via, xFace, xBack));
	QSETV (OFS_RETURN, qc::VR_Stealth_Carried (E (m)->stl_walk_from, xFrom, to, xYaw));
	m.set (&qfields::stl_walk_from, QV (OFS_RETURN));
	if (E (E (m)->stl_marker)->owner == m && QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker))
	{
		if (E (m)->stl_state == qk::STL_ALERT && E (m)->stl_phase == qk::STL_WALK)
		{
			QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (E (m)->stl_point, E (m)->stl_via));
			bi::setorigin (E (m)->stl_marker, QV (OFS_RETURN));
		}
		else
		{
			if (E (m)->stl_state == qk::STL_ALERT && E (m)->stl_phase == qk::STL_RETURN)
			{
				QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (E (m)->stl_post, E (m)->stl_post_via));
				bi::setorigin (E (m)->stl_marker, QV (OFS_RETURN));
				// (through his teleporter: the marker is where he came out, a fixed spot)
			}
			else if (E (m)->stl_trail_gate == G->world)
			{
				QSETV (OFS_RETURN, qc::VR_Stealth_Carried (E (E (m)->stl_marker)->origin, xFrom, to, xYaw));
				bi::setorigin (E (m)->stl_marker, QV (OFS_RETURN));
			}
		}
	}
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
	{
		bi::sprintf (qstr::through_gate_g_back_g_point, xFace, xBack, E (m)->stl_point, E (m)->stl_via, E (m)->stl_post_via);
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
}

// vr_stealth.qc:354
void VR_Stealth_ChaseGate (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ChaseGate);
	float via = qc::VR_Stealth_Via (self->vr_ai_gate);
	if (((via <= 0.0f) && (self->stl_trail_gate != G->world) && (self->goalentity == self->stl_marker)) &&
	    qc::VR_Stealth_TrailNav (self))
	{
		// (on along his trail through the teleporter he is seen through: VR_Stealth_LoseNow)
		qc::VR_AI_MoveToGoal (self, dist);
		return;
	}
	if ((via > 0.0f) && qc::VR_NAV_Step (self, dist))
	{
		return;
	}
	if (via <= 0.0f)
	{
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		self.set (&qfields::ideal_yaw, bi::vectoyaw (QV (OFS_RETURN) - self->origin));
		bi::ChangeYaw ();
		return;
	}
	int goal = self->goalentity.ofs ();
	QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (qk::VEC_ORIGIN, via));
	self.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (self, QV (OFS_RETURN)));
	bi::movetogoal (dist);
	self.set (&qfields::goalentity, Ent (goal));
}

// vr_stealth.qc:382
void VR_Stealth_MarkerThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_MarkerThink);
	if ((E (self->owner)->stl_marker != self) || (E (self->owner)->health <= 0.0f))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::nextthink, G->time + 5.0f);
}

// vr_stealth.qc:392
Ent VR_Stealth_MarkerAt (Ent m, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_MarkerAt);
	if ((E (m)->stl_marker == G->world) || QCPP_SNE (E (E (m)->stl_marker)->classname, qstr::stl_marker))
	{
		m.set (&qfields::stl_marker, bi::spawn ());
		E (m)->stl_marker.set (&qfields::classname, qstr::stl_marker);
		E (m)->stl_marker.set (&qfields::owner, m);
		E (m)->stl_marker.set (&qfields::think, game::Fn (fnum::VR_Stealth_MarkerThink));
		E (m)->stl_marker.set (&qfields::nextthink, G->time + 5.0f);
	}
	// (never in a raised lift's shaft: at its edge, vr_navshaft.cpp)
	bi::navshaftclear (m, at);
	bi::setorigin (E (m)->stl_marker, QV (OFS_RETURN));
	return E (m)->stl_marker;
}

// vr_stealth.qc:406
void VR_Stealth_Phase (Ent m, float xPhase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Phase);
	m.set (&qfields::stl_phase, xPhase);
	m.set (&qfields::stl_phase_time, G->time);
	m.set (&qfields::stl_stuck, 0.0f);
	m.set (&qfields::stl_walk_from, E (m)->origin);
	m.set (&qfields::stl_walk_check, G->time + 1.0f);
	if (xPhase == qk::STL_SEARCH)
	{
		m.set (&qfields::stl_look_base, E (m)->angles.y);
		m.set (&qfields::stl_look_time, G->time + 0.800000012f);
		m.set (&qfields::stl_trail_end, E (m)->origin);
		m.set (&qfields::stl_trail_way, glm::vec3 (0.0f, 0.0f, 0.0f));
		m.set (&qfields::stl_trail_look, G->time + 1.20000005f);
		m.set (&qfields::stl_scout_walk, 0.0f);
		m.set (&qfields::stl_scouted, 0.0f);
	}
	else if ((xPhase == qk::STL_WALK) || (xPhase == qk::STL_RETURN))
	{
		m.set (&qfields::stl_look_time,
		       (G->time + 10.0f) +
		           (qbi::vlen ((xPhase == qk::STL_WALK ? E (m)->stl_point : E (m)->stl_post) - E (m)->origin) / 10.0f));
	}
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Stealth_Walks (m);
		bi::sprintf (qstr::phase_g_stuck_g_walks_g, xPhase, E (m)->stl_stuck, F (OFS_RETURN));
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
}

// vr_stealth.qc:437
void VR_Stealth_Reset (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Reset);
	m.set (&qfields::stl_meter, 0.0f);
	m.set (&qfields::stl_lit, 0.0f);
	m.set (&qfields::stl_settle, 0.0f);
	if (E (m)->stl_state != qk::STL_ALERT)
	{
		return;
	}
	m.set (&qfields::stl_state, qk::STL_IDLE);
	m.set (&qfields::stl_phase, 0.0f);
	if ((E (m)->enemy != G->world) || (E (m)->health <= 0.0f))
	{
		return;
	}
	m.set (&qfields::goalentity, E (m)->stl_post_goal);
	qc::VR_Stealth_SetPath (m, E (m)->stl_post_goal);
	qc::VR_Stealth_Anim (m, E (m)->stl_post_walk);
	qc::VR_Stealth_Log (m, qstr::reset_quake_s_ai);
}

// vr_stealth.qc:459
void VR_Stealth_Finish (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Finish);
	m.set (&qfields::stl_state, qk::STL_IDLE);
	m.set (&qfields::stl_phase, 0.0f);
	m.set (&qfields::stl_wary, G->time + qbi::cvar_hget (G->cvarh_vr_stealth_sensitive_time));
	m.set (&qfields::goalentity, E (m)->stl_post_goal);
	qc::VR_Stealth_SetPath (m, E (m)->stl_post_goal);
	if (E (m)->stl_post_walk != 0.0f)
	{
		qc::VR_Stealth_Anim (m, 1.0f);
	}
	else
	{
		m.set (&qfields::ideal_yaw, E (m)->stl_post_yaw);
		m.set (&qfields::stl_settle, 1.0f);
		qc::VR_Stealth_Anim (m, 0.0f);
	}
	qc::VR_Stealth_Log (m, qstr::idle_again);
}

// vr_stealth.qc:479
void VR_Stealth_GoBack (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_GoBack);
	glm::vec3 to = E (m)->stl_post - E (m)->origin;
	to.z = 0.0f;
	float t0 = E (m)->stl_post_walk;
	float path = t0 && float ((t0 != 0.0f) && (!qbi::cvar_hget (G->cvarh_vr_nav_alert) || qbi::vlen (to) < 64.0f));
	if ((((E (m)->stl_post_via <= 0.0f) && (path || (qbi::vlen (to) < 32.0f))) ||
	     (float)((int)E (m)->spawnflags & (int)1.0f)) ||
	    !qc::VR_Stealth_Walks (m))
	{
		qc::VR_Stealth_Finish (m);
		return;
	}
	qc::VR_Stealth_Phase (m, qk::STL_RETURN);
	glm::vec3 way = qc::VR_Stealth_WayTo (E (m)->stl_post, E (m)->stl_post_via);
	m.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (m, way));
	// (movetogoal keeps stepping its way while it can)
	m.set (&qfields::ideal_yaw, bi::vectoyaw (way - E (m)->origin));
	qc::VR_Stealth_Anim (m, 1.0f);
}

// vr_stealth.qc:500
void VR_Stealth_Voice (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Voice);
	if (qc::VR_Stealth_AD (m) != 0.0f)
	{
		// (AD support: its own idle sound)
		qc::VR_AD_StealthVoice (m);
		return;
	}
	int c = E (m)->classname.id ();
	int s = qstr::empty.id ();
	if (QCPP_SEQ (c, qstr::monster_army))
	{
		s = qstr::soldier_idle_wav.id ();
	}
	else if (QCPP_SEQ (c, qstr::monster_knight))
	{
		s = qstr::knight_idle_wav.id ();
	}
	else if (QCPP_SEQ (c, qstr::monster_ogre))
	{
		s = qstr::ogre_ogidle_wav.id ();
	}
	else if (QCPP_SEQ (c, qstr::monster_demon1))
	{
		s = qstr::demon_idle1_wav.id ();
	}
	else if (QCPP_SEQ (c, qstr::monster_dog))
	{
		s = qstr::dog_idle_wav.id ();
	}
	else if (QCPP_SEQ (c, qstr::monster_shambler))
	{
		s = qstr::shambler_sidle_wav.id ();
	}
	else if (QCPP_SEQ (c, qstr::monster_zombie))
	{
		s = qstr::zombie_z_idle_wav.id ();
	}
	else if (QCPP_SEQ (c, qstr::monster_gremlin))
	{
		s = qstr::grem_idle_wav.id ();
	}
	else if (QCPP_SEQ (c, qstr::monster_scourge))
	{
		s = qstr::scourge_idle_wav.id ();
	}
	if (QCPP_SNE (s, qstr::empty) &&
	    !(!qc::MG_WorldCampaign () && (float)((int)E (m)->spawnflags & (int)qk::SPAWNFLAG_SF_SILENT_WAKEUP)))
	{
		qc::sound (m, qk::CHAN_VOICE, Str (s), 0.699999988f, qk::ATTN_NORM);
	}
}

// vr_stealth.qc:530
void VR_Stealth_ShareLater (Ent m, float xHostile, Ent foe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ShareLater);
	if (qbi::cvar_hget (G->cvarh_vr_stealth_share_near) <= 0.0f && qbi::cvar_hget (G->cvarh_vr_stealth_share_view) <= 0.0f)
	{
		return;
	}
	int ev = bi::spawn ().ofs ();
	Ent (ev).set (&qfields::classname, qstr::stl_share);
	Ent (ev).set (&qfields::owner, m);
	Ent (ev).set (&qfields::cnt, xHostile);
	Ent (ev).set (&qfields::enemy, foe);
	// (a monster killed while it fought another: that one was its foe, no comrade to tell)
	Ent (ev).set (&qfields::oldenemy, E (m)->enemy);
	Ent (ev).set (&qfields::lefty, E (m)->health <= 0.0f);
	// (when: VR_Stealth_Killed marks the ones that fought it then, stl_foe_died)
	Ent (ev).set (&qfields::ltime, G->time);
	bi::setorigin (Ent (ev), E (m)->origin);
	Ent (ev).set (&qfields::angles, E (m)->angles);
	Ent (ev).set (&qfields::view_ofs, E (m)->view_ofs);
	Ent (ev).set (&qfields::think, game::Fn (fnum::VR_Stealth_ShareThink));
	Ent (ev).set (&qfields::nextthink, G->time);
}

// vr_stealth.qc:554
void VR_Stealth_Share (Ent ev)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Share);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t2 = F (80711); // (read before written on a path: the VM's slot)
	float xHostile, dead, near_, view, reach, d, sees, t0;
	int m, os, e, ternary_77519;
	glm::vec3 org, ternary, eye;
	m = E (ev)->owner.ofs ();
	xHostile = E (ev)->cnt;
	dead = E (ev)->lefty;
	near_ = qbi::cvar_hget (G->cvarh_vr_stealth_share_near);
	view = qbi::cvar_hget (G->cvarh_vr_stealth_share_view);
	if (!QI (xHostile))
	{
		view = view * 0.5f;
	}
	reach = qbi::max_ (near_, view);
	t0 = reach <= 0.0f;
	if (!QI (t0))
	{
		t1 = !dead;
		if (QI (t1))
		{
			t2 = E (m)->health <= 0.0f;
		}
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Stealth_On ();
	}
	if (t0 || t1)
	{
		return;
	}
	// QVR hearing: a monster told of him (by an ally's share or seen fighting) passes it on only within the hops
	const float hops = qvr::vr_stealth_share_hops.value;
	if (xHostile && hops > 0.0f && E (m)->stl_relay >= hops)
		return;
	t0 = xHostile != 0.0f;
	if (QI (t0))
	{
		t0 = QCPP_SNE (E (E (ev)->enemy)->classname, qstr::player);
	}
	if (xHostile && t0)
	{
		return;
	}
	t0 = !xHostile;
	if (QI (t0))
	{
		t1 = dead != 0.0f;
		if (!QI (t1))
		{
			t1 = E (m)->stl_state != qk::STL_ALERT;
		}
		t1 = dead || t1;
	}
	if (t0 && t1)
	{
		return;
	}
	os = G->self.ofs ();
	if (dead != 0.0f)
	{
		ternary = E (ev)->origin;
	}
	else
	{
		ternary = E (m)->origin;
	}
	org = ternary;
	eye = org + E (ev)->view_ofs;
	RadiusList inRange (org, reach);
	e = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		t0 = e == m;
		if (!QI (t0))
		{
			t1 = dead != 0.0f;
			if (QI (t1))
			{
				t1 = e == E (ev)->oldenemy.ofs ();
				if (!QI (t1))
				{
					t2 = E (e)->stl_foe_died == E (ev)->ltime;
				}
				t1 = t1 || t2;
			}
			t1 = dead && t1;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = !(float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (e)->enemy != G->world;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = !qc::VR_Stealth_Applies (Ent (e));
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Stealth_Ambusher (Ent (e));
		}
		t0 = t0 || F (OFS_RETURN);
		if (!QI (t0))
		{
			t1 = !xHostile;
			if (QI (t1))
			{
				t2 = E (e)->stl_state == qk::STL_ALERT;
			}
			t1 = t1 && t2;
		}
		if (t0 || t1)
		{
		}
		else
		{
			qc::VR_Stealth_Line (eye, E (e)->origin + E (e)->view_ofs, 1.0f, Ent (m));
			if (G->trace_fraction < 1.0f)
			{
			}
			else
			{
				d = qbi::vlen (E (e)->origin - org);
				if (d > near_)
				{
					G->self = Ent (e);
					t0 = d <= view;
					if (QI (t0))
					{
						t1 = dead != 0.0f;
						if (QI (t1))
						{
							ternary_77519 = ev.ofs ();
						}
						else
						{
							ternary_77519 = m;
						}
						F (OFS_RETURN) = qc::infront (game::self (), Ent (ternary_77519));
					}
					sees = t0 && F (OFS_RETURN);
					G->self = Ent (os);
					if (!QI (sees))
					{
						goto s163462;
					}
				}
				if (xHostile != 0.0f)
				{
					Ent (e).set (&qfields::enemy, E (ev)->enemy);
					Ent (e).set (&qfields::stl_relay, E (m)->stl_relay + 1.0f); // QVR hearing: told, one hand on
					Ent (e).set (&qfields::think, game::Fn (fnum::VR_Stealth_Found));
					t0 = G->time + 0.100000001f;
					t1 = qbi::random () * 0.200000003f;
					t0 = t0 + t1;
					t1 = QF (QCPP_ADDRESS (e, fld::nextthink, 163449));
					QCPP_STOREP (QI (t1), QI (t0));
					qc::VR_Stealth_Log (Ent (e), qstr::hostile_shared);
					// (in line: the same room)
				}
				else
				{
					qc::VR_Stealth_AlertVia (Ent (e), E (m)->stl_point, E (m)->stl_via, qk::STL_A_SHARED, 0.5f, 0.0f);
				}
			}
		}
	s163462:
		e = inRange.next ();
	}
}

// vr_stealth.qc:620
void VR_Stealth_ShareThinkNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ShareThinkNow);
	int ev = G->self.ofs ();
	qc::VR_Stealth_Share (Ent (ev));
	bi::remove (Ent (ev));
}

// vr_stealth.qc:627
void VR_Stealth_ShareThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ShareThink);
	bi::stealthprofile (1.0f);
	qc::VR_Stealth_ShareThinkNow ();
	bi::stealthprofile (0.0f);
}

// vr_stealth.qc:638
void VR_Stealth_AlertVia (Ent m, glm::vec3 at, float xVia, float xKind, float xPower, float xShare)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_AlertVia);
	if ((E (m)->enemy != G->world) || !qc::VR_Stealth_Applies (m))
	{
		return;
	}
	if ((E (m)->stl_state == qk::STL_ALERT) && ((G->time - E (m)->stl_alert_time) < 1.0f) &&
	    (xPower <= E (m)->stl_alert_power))
	{
		return;
	}
	float first = E (m)->stl_state != qk::STL_ALERT;
	if (first != 0.0f)
	{
		m.set (&qfields::stl_post, E (m)->origin);
		m.set (&qfields::stl_post_via, 0.0f);
		QSETF (m, fld::stl_post_yaw, 163509, E (m)->angles.y);
		I (OFS_RETURN) = qc::VR_Stealth_Path (m).ofs ();
		m.set (&qfields::stl_post_goal, Ent (I (OFS_RETURN)));
		if (qc::VR_Stealth_AD (m) != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AD_StealthOnPath (m);
			m.set (&qfields::stl_post_walk, F (OFS_RETURN));
		}
		else
		{
			QSETI (m,
			       fld::stl_post_walk,
			       163531,
			       QI (QCPP_SEQ (E (E (m)->movetarget)->classname, qstr::path_corner) && (E (m)->pausetime < 100000000.0f)));
		}
		m.set (&qfields::stl_settle, 0.0f);
		qc::VR_Stealth_Voice (m);
		if (qbi::cvar_hget (G->cvarh_vr_stealth_marks) != 0.0f)
		{
			bi::floattext (E (m)->origin + glm::vec3 (0.0f, 0.0f, 40.0f),
			               qstr::qmark,
			               glm::vec3 (1.0f, 0.850000024f, 0.200000003f),
			               1.0f);
		}
	}
	m.set (&qfields::stl_state, qk::STL_ALERT);
	m.set (&qfields::stl_point, at);
	m.set (&qfields::stl_via, xVia);
	m.set (&qfields::stl_alert_time, G->time);
	m.set (&qfields::stl_alert_power, xPower);
	m.set (&qfields::stl_alert_kind, xKind);
	if (first || (E (m)->stl_phase == qk::STL_SEARCH) || (E (m)->stl_phase == qk::STL_RETURN))
	{
		qc::VR_Stealth_Phase (m, qk::STL_TURN);
		qc::VR_Stealth_Anim (m, 0.0f);
	}
	else if (E (m)->stl_phase == qk::STL_WALK)
	{
		QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (at, xVia));
		I (OFS_RETURN) = qc::VR_Stealth_MarkerAt (m, QV (OFS_RETURN)).ofs ();
		m.set (&qfields::goalentity, Ent (I (OFS_RETURN)));
	}
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
	{
		// (built only when logged)
		bi::sprintf (qstr::alert_kind_g_power_2f_at,
		             xKind,
		             xPower,
		             at,
		             xVia != 0.0f ? QI (bi::sprintf (qstr::through_gate_g, xVia).bits ()) : qstr::empty.id ());
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
	if (first && xShare)
	{
		qc::VR_Stealth_ShareLater (m, 0.0f, G->world);
	}
}

// vr_stealth.qc:697
void VR_Stealth_Alert (Ent m, glm::vec3 at, float xKind, float xPower, float xShare)
{
	const FnFrame frame (fnum::VR_Stealth_Alert);
	qc::VR_Stealth_AlertVia (m, at, 0.0f, xKind, xPower, xShare);
}

// vr_stealth.qc:703
void VR_Stealth_Spot (Ent m, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Spot);
	if ((E (m)->enemy != G->world) || (float)((int)E (p)->flags & (int)qk::FL_NOTARGET) ||
	    (float)((int)E (p)->items & (int)qk::IT_INVISIBILITY))
	{
		return;
	}
	const SelfScope selfScope (m);
	game::self ().set (&qfields::enemy, p);
	game::self ().set (&qfields::stl_relay, 0.0f); // QVR hearing: its own senses
	qc::VR_Stealth_Found (game::self ());
}

// vr_stealth.qc:717
void VR_Stealth_Hostile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Hostile);
	if (self->stl_state == qk::STL_ALERT)
	{
		qc::VR_Stealth_SetPath (self, self->stl_post_goal);
	}
	self.set (&qfields::stl_state, qk::STL_IDLE);
	self.set (&qfields::stl_phase, 0.0f);
	self.set (&qfields::stl_meter, 0.0f);
	self.set (&qfields::stl_settle, 0.0f);
	self.set (&qfields::stl_lost_time, G->time);
	// (woken onto him: unseen until a sighting, VR_Stealth_LoseNow)
	self.set (&qfields::stl_lost_seen, 0.0f);
	if (qbi::cvar_hget (G->cvarh_vr_nav_trail) && (self->enemy != G->world))
	{
		glm::vec3 v0 = E (self->enemy)->origin;
		self.set (&qfields::stl_lost_org, v0);
		self.set (&qfields::stl_lost_at, v0);
		self.set (&qfields::stl_lost_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::stl_lost_via, 0.0f);
		self.set (&qfields::stl_trail, 0.0f);
		self.set (&qfields::stl_trail_gate, G->world);
	}
	if (!qc::VR_Stealth_Applies (self) || QCPP_SNE (E (self->enemy)->classname, qstr::player))
	{
		return;
	}
	if (qbi::cvar_hget (G->cvarh_vr_stealth_marks) != 0.0f)
	{
		bi::floattext (self->origin + glm::vec3 (0.0f, 0.0f, 40.0f),
		               qstr::bang,
		               glm::vec3 (1.0f, 0.200000003f, 0.100000001f),
		               1.0f);
	}
	qc::VR_Stealth_Log (self, qstr::hostile);
	qc::VR_Stealth_ShareLater (self, 1.0f, self->enemy);
}

// vr_stealth.qc:755
float VR_Stealth_LightOf (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_LightOf);
	float ternary;
	float force = qbi::cvar_hget (G->cvarh_vr_stealth_light_force);
	if (force >= 0.0f)
	{
		return force;
	}
	if (G->time >= E (p)->stl_light_time || G->time < (E (p)->stl_light_time - 1.0f))
	{
		p.set (&qfields::stl_light_time, G->time + 0.100000001f);
		float l = bi::clientlight (p);
		if (l < 0.0f)
		{
			l = bi::stealthlight (E (p)->origin);
		}
		if (l < 0.0f)
		{
			ternary = 128.0f;
		}
		else
		{
			ternary = l;
		}
		p.set (&qfields::stl_light, ternary);
	}
	return E (p)->stl_light;
}

// vr_stealth.qc:776
float VR_Stealth_LightShare (float xLight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_LightShare);
	float lo = qbi::cvar_hget (G->cvarh_vr_stealth_light_dark);
	float hi = qbi::cvar_hget (G->cvarh_vr_stealth_light_bright);
	if (xLight <= lo)
	{
		return 0.0f;
	}
	if ((xLight >= hi) || (hi <= lo))
	{
		return 1.0f;
	}
	float t = (xLight - lo) / (hi - lo);
	return (t * t) * (3.0f - (2.0f * t));
}

// vr_stealth.qc:792
float VR_Stealth_MoveShare (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_MoveShare);
	float ternary;
	glm::vec3 v = E (p)->velocity;
	v.z = 0.0f;
	float s = qbi::vlen (v);
	if (s < 30.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_stealth_still);
	}
	if (s > qbi::cvar_hget (G->cvarh_vr_stealth_run_speed))
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_stealth.qc:805
float VR_Stealth_CrouchShare (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_CrouchShare);
	if (qveq (E (p)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)) || E (p)->stl_stand_eye <= 8.0f)
	{
		return 1.0f;
	}
	float f = (E (p)->stl_stand_eye - (E (p)->headpos.z - E (p)->absmin.z)) / (0.400000006f * E (p)->stl_stand_eye);
	f = qbi::max_ (0.0f, qbi::min_ (1.0f, f));
	return 1.0f + ((qbi::cvar_hget (G->cvarh_vr_stealth_crouch) - 1.0f) * f);
}

// vr_stealth.qc:818
float VR_Stealth_SeeNow (Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_SeeNow);
	const Ent self = game::self ();
	if (!QI (qc::visible (self, client)))
	{
		return 0.0f;
	}
	glm::vec3 eye = self->origin + self->view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, client));
	float d = qbi::vlen ((QV (OFS_RETURN) + E (client)->view_ofs) - eye);
	float far_ = qbi::cvar_hget (G->cvarh_vr_stealth_sight_range);
	if (d >= far_)
	{
		return 0.0f;
	}
	float nearShare = d <= 128.0f ? 1.0f : 1.0f - ((d - 128.0f) / qbi::max_ (1.0f, far_ - 128.0f));
	bi::makevectors (self->angles);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, client));
	QSETV (OFS_RETURN, qbi::normalize (QV (OFS_RETURN) - self->origin));
	float dot = qdot (QV (OFS_RETURN), G->v_forward);
	float facing = dot > 0.300000012f ? 1.0f
	                                  : (dot > -0.300000012f ? qbi::cvar_hget (G->cvarh_vr_stealth_peripheral) : 0.0f);
	float light = self->stl_lit > G->time && self->stl_lit_by == client
	                  ? 1.0f
	                  : qc::VR_Stealth_LightShare (qc::VR_Stealth_LightOf (client));
	float t0 = (light * nearShare) * facing;
	t0 = t0 * qc::VR_Stealth_MoveShare (client);
	t0 = t0 * qc::VR_Stealth_CrouchShare (client);
	t0 = t0 * (qbi::cvar_hget (G->cvarh_vr_stealth_senses) != 0.0f ? self->stl_sight : 1.0f);
	t0 = t0 * (G->time < self->stl_wary ? qbi::cvar_hget (G->cvarh_vr_stealth_sensitive) : 1.0f);
	float rate = t0 / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_stealth_meter_time));
	if (rate <= 0.0f)
	{
		if (client == self->stl_suspect)
		{
			self.set (&qfields::stl_rate, 0.0f);
		}
		return 0.0f;
	}
	if (client != self->stl_suspect)
	{
		if ((QCPP_SEQ (E (self->stl_suspect)->classname, qstr::player) && (E (self->stl_suspect)->health > 0.0f) &&
		     ((G->time - self->stl_seen) <= 0.25f) && (G->time >= self->stl_seen)) &&
		    rate <= self->stl_rate)
		{
			return 0.0f;
		}
		self.set (&qfields::stl_suspect, client);
	}
	self.set (&qfields::stl_rate, rate);
	float dt = G->time - self->stl_seen;
	if ((dt > 0.25f) || (dt < 0.0f))
	{
		dt = 0.100000001f;
	}
	self.set (&qfields::stl_seen, G->time);
	self.set (&qfields::stl_meter, self->stl_meter + (rate * dt));
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) >= 2.0f)
	{
		bi::bprint (bi::sprintf (qstr::stealth_2f_s_meter_2f_rate,
		                         G->time,
		                         self->classname.bits (),
		                         self->stl_meter,
		                         rate,
		                         light,
		                         nearShare,
		                         facing));
	}
	if (self->stl_meter >= 1.0f)
	{
		self.set (&qfields::stl_meter, 1.0f);
		self.set (&qfields::enemy, client);
		qc::VR_Stealth_Found (self);
		return 1.0f;
	}
	if (self->stl_meter >= qbi::cvar_hget (G->cvarh_vr_stealth_glimpse))
	{
		if ((self->vr_ai_gate > 0.0f) && qbi::cvar_hget (G->cvarh_vr_stealth_gates))
		{
			glm::vec3 v0 = qc::VR_AI_Origin (self, client);
			float t91 = qc::VR_Stealth_Via (self->vr_ai_gate);
			qc::VR_Stealth_AlertVia (G->self, v0, t91, qk::STL_A_GLIMPSE, 1.0f, 1.0f);
			return 0.0f;
		}
		qc::VR_Stealth_Alert (G->self, E (client)->origin, qk::STL_A_GLIMPSE, 1.0f, 1.0f);
	}
	return 0.0f;
}

// vr_stealth.qc:894
float VR_Stealth_See (Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_See);
	bi::stealthprofile (1.0f);
	float r = qc::VR_Stealth_SeeNow (client);
	bi::stealthprofile (0.0f);
	return r;
}

// vr_stealth.qc:907
void VR_Stealth_Beam (Ent m, Ent p, glm::vec3 eye)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Beam);
	glm::vec3 b = bi::flashlightbeam (p, 2.0f);
	if (b.x < 1.0f)
	{
		return;
	}
	glm::vec3 lens = bi::flashlightbeam (p, 0.0f);
	glm::vec3 dir = bi::flashlightbeam (p, 1.0f);
	glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	glm::vec3 to = mid - lens;
	float d = qbi::vlen (to);
	float t4 = d > 1.0f;
	float t0 = (d < b.y) && t4;
	if (QI (t0))
	{
		t4 = qdot (qbi::normalize (to), dir);
		t4 = t4 > b.z;
	}
	if (t0 && t4)
	{
		qc::VR_Stealth_Line (lens, mid, 1.0f, p);
		if ((G->trace_fraction >= 1.0f) || (G->trace_ent == m))
		{
			m.set (&qfields::stl_lit, G->time + 0.5f);
			m.set (&qfields::stl_lit_by, p);
			qc::VR_Stealth_Alert (m, lens, qk::STL_A_BEAM, 1.5f, 1.0f);
			return;
		}
	}
	qc::VR_Stealth_Line (lens, lens + (dir * b.y), 0.0f, p);
	if ((G->trace_fraction >= 1.0f) || (G->trace_ent == m))
	{
		return;
	}
	glm::vec3 spot = G->trace_endpos - (dir * 4.0f);
	if ((qbi::vlen (spot - eye) > 1000.0f) || (qdot (qbi::normalize (spot - eye), G->v_forward) < 0.300000012f))
	{
		return;
	}
	qc::VR_Stealth_Line (eye, spot, 1.0f, m);
	if (G->trace_fraction < 1.0f)
	{
		return;
	}
	glm::vec3 v0 = glm::vec3 (256.0f, 0.0f, 0.0f) * qc::crandom ();
	glm::vec3 guess = (lens + v0) + (glm::vec3 (0.0f, 256.0f, 0.0f) * qc::crandom ());
	qc::VR_Stealth_Alert (m, guess, qk::STL_A_BEAMSEEN, 0.600000024f, 1.0f);
}

// vr_stealth.qc:952
Ent VR_Stealth_InView (Ent start, int fld_, float flags, glm::vec3 eye, float range)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_InView);
	return bi::findflagsinview (start, fld_, flags, eye, range, 0.300000012f);
}

// QVR aihear (his VR notes 2026-11-30, e1m1_2026-11-30_17-16-45 and 17-17-15: enemies not reacting to gunfire in their
// room, nor to allies seen hit or alerted; vr_systems_test 31-32, STEALTH.md "Noise" and "Hostile and Alert propagation").
// Written on game_ent.h, outside the function table (called from the translated functions below).
namespace
{
constexpr int flNotarget = 128; // QC FL_NOTARGET
constexpr int itInvisibility = 524288; // QC IT_INVISIBILITY
constexpr float quakeNear = 120.0f; // Quake's RANGE_NEAR: a shot this near in sight wakes even an ambusher (show_hostile)

// A monster placed in ambush (deaf: Quake's meaning, it wakes only on really seeing the player) still turns to look at a
// shot of his in line with it (the same room, clear air) within vr_stealth_ambush_hear: Alert at him (an Alert ambusher
// turns, never leaves its post), no relay to others; within Quake's near range and in sight it wakes at once, as
// Quake's own show_hostile rule did. Round a corner, past a prop, through water or farther it stays deaf.
void ambushHears (int e, glm::vec3 org, float range, int src, float kind, float own)
{
	QCPP_VM ();
	const float most = qvr::vr_stealth_ambush_hear.value;
	if (!game::truthy (own) || kind != 4.0f || most <= 0.0f) // (STL_N_GUN: his shots only)
		return;
	const game::Ent m (e), s (src);
	const float d = qbi::vlen ((m->origin + m->view_ofs) - org);
	const float reach = range * qc::VR_Stealth_Hearing (Ent (e));
	if (d > most || d > reach || qc::VR_Stealth_NoisePath (org, Ent (e), Ent (src)) < 1.0f)
		return;
	m.set (&qfields::stl_heard, G->time);
	m.set (&qfields::stl_heard_kind, kind);
	m.set (&qfields::stl_heard_src, s);
	const game::Ent was = G->self;
	G->self = m;
	const bool seen = d <= quakeNear && !((int)s->flags & flNotarget) && !((int)s->items & itInvisibility) &&
	                  qc::visible (game::self (), Ent (src)) != 0.0f;
	G->self = was;
	if (seen)
		qc::VR_Stealth_Spot (Ent (e), Ent (src));
	else
		qc::VR_Stealth_Alert (Ent (e), s->origin, kind, reach / qbi::max_ (1.0f, d), 0.0f);
}

// An Idle or Alert monster (not in ambush: Quake's, no monster wakes it) that sees an ally fighting a player (Hostile
// at him: hit, shooting, chasing) within vr_stealth_share_view, in front of it (the corpses' cone) and in line, joins
// it, Hostile at him (as the share when the ally turned does: VR_Stealth_Found a moment on); not only at that moment.
// TRUE when it joined.
bool seesFight (int m, glm::vec3 eye)
{
	QCPP_VM ();
	if (Ent (m)->enemy != G->world)
		return false;
	const float view = qbi::cvar_hget (G->cvarh_vr_stealth_share_view);
	if (qvr::vr_stealth_share_fight.value == 0.0f || view <= 0.0f || qc::VR_Stealth_Ambusher (Ent (m)) != 0.0f)
		return false;
	for (game::Ent e = qc::VR_Stealth_InView (G->world, fld::flags, qk::FL_MONSTER, eye, view); e;
	     e = qc::VR_Stealth_InView (Ent (e), fld::flags, qk::FL_MONSTER, eye, view))
	{
		const game::Ent a (e);
		if (e.ofs () == m || a->health <= 0.0f)
			continue;
		const float hops = qvr::vr_stealth_share_hops.value; // QVR hearing: an ally only told of him shows nothing
		if (hops > 0.0f && a->stl_relay >= hops)
			continue;
		const game::Ent foe = a->enemy;
		if (foe == G->world || !QCPP_SEQ (foe->classname, QSTR (53483, "player")) || foe->health <= 0.0f ||
		    ((int)foe->flags & flNotarget) || ((int)foe->items & itInvisibility))
			continue;
		qc::VR_Stealth_Line (eye, a->origin + a->view_ofs, 1.0f, Ent (m));
		if (G->trace_fraction < 1.0f)
			continue;
		const game::Ent me (m);
		me.set (&qfields::enemy, foe);
		me.set (&qfields::stl_relay, a->stl_relay + 1.0f);
		me.set (&qfields::think, game::Fn (fnum::VR_Stealth_Found));
		me.set (&qfields::nextthink, G->time + 0.1f + qbi::random () * 0.2f);
		qc::VR_Stealth_Log (Ent (m), Str (game::Str::engine ("hostile (an ally seen fighting)")));
		return true;
	}
	return false;
}
} // namespace

// vr_stealth.qc:957
void VR_Stealth_LookAbout (Ent m, glm::vec3 eye)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_LookAbout);
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int e;
	glm::vec3 at;
	if (seesFight (m.ofs (), eye))
	{
		return; // QVR aihear: an ally seen fighting him: it joins
	}
	float bodies = qbi::cvar_hget (G->cvarh_vr_stealth_corpses);
	float torches = qbi::cvar_hget (G->cvarh_vr_stealth_torch);
	if (torches > 0.0f)
	{
		e = qc::VR_Stealth_InView (G->world, fld::wt_state, 1.0f, eye, torches).ofs ();
		while (frame.turn () && e)
		{
			if (E (e)->wt_fire < 0.100000001f)
			{
			}
			else
			{
				at = (E (e)->absmin + E (e)->absmax) * 0.5f;
				qc::VR_Stealth_Line (eye, at, 1.0f, m);
				if (G->trace_fraction >= 1.0f)
				{
					qc::VR_Stealth_Alert (m, at, qk::STL_A_TORCH, 0.800000012f, 1.0f);
					return;
				}
			}
			e = qc::VR_Stealth_InView (Ent (e), fld::wt_state, 1.0f, eye, torches).ofs ();
		}
	}
	if (bodies > 0.0f)
	{
		e = qc::VR_Stealth_InView (G->world, fld::stl_notice, qk::STL_NOTICE_BODY, eye, bodies).ofs ();
		while (frame.turn () && e)
		{
			float t0 = e == m.ofs ();
			if (!QI (t0))
			{
				t1 = QI (e == E (m)->stl_body.ofs ());
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (E (e)->stl_found && ((G->time - E (e)->stl_found) > 30.0f));
			}
			if (t0 || QF (t1))
			{
			}
			else
			{
				at = (E (e)->absmin + E (e)->absmax) * 0.5f;
				qc::VR_Stealth_Line (eye, at, 1.0f, m);
				if (G->trace_fraction >= 1.0f)
				{
					if (!QI (E (e)->stl_found))
					{
						Ent (e).set (&qfields::stl_found, G->time);
					}
					m.set (&qfields::stl_body, Ent (e));
					qc::VR_Stealth_Alert (m, at, qk::STL_A_BODY, 0.800000012f, 1.0f);
					return;
				}
			}
			e = qc::VR_Stealth_InView (Ent (e), fld::stl_notice, 1.0f, eye, bodies).ofs ();
		}
	}
}

// vr_stealth.qc:1008
void VR_Stealth_TickNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TickNow);
	const Ent self = game::self ();
	if (!QI (qc::VR_Stealth_Applies (G->self)))
	{
		if (self->stl_state == qk::STL_ALERT || self->stl_meter > 0.0f)
		{
			qc::VR_Stealth_Reset (G->self);
		}
		return;
	}
	float dt = G->time - self->stl_decayed;
	self.set (&qfields::stl_decayed, G->time);
	if ((dt > 0.0f) && (dt < 1.0f) && (self->stl_meter > 0.0f) && ((G->time - self->stl_seen) > 0.25f))
	{
		self.set (&qfields::stl_meter,
		          qbi::max_ (0.0f, self->stl_meter - (dt * qbi::cvar_hget (G->cvarh_vr_stealth_meter_decay))));
	}
	if (G->time < self->stl_scan_time && G->time > (self->stl_scan_time - 2.0f))
	{
		return;
	}
	float t0 = G->time + 0.200000003f;
	t0 = t0 + (qbi::random () * 0.100000001f);
	float t1 = QF (QCPP_ADDRESS (G->self, fld::stl_scan_time, 164301));
	QCPP_STOREP (QI (t1), QI (t0));
	glm::vec3 eye = self->origin + self->view_ofs;
	if (qbi::cvar_hget (G->cvarh_vr_stealth_flashlight) != 0.0f)
	{
		int p = G->stl_players.ofs ();
		while (frame.turn () && p)
		{
			t0 = E (p)->health > 0.0f;
			if (QI (t0))
			{
				t1 = !(float)((int)E (p)->flags & (int)qk::FL_NOTARGET);
			}
			if (t0 && t1)
			{
				bi::makevectors (self->angles);
				qc::VR_Stealth_Beam (G->self, Ent (p), eye);
				if (self->enemy != G->world)
				{
					return;
				}
			}
			p = E (p)->stl_pnext.ofs ();
		}
	}
	bi::makevectors (self->angles);
	qc::VR_Stealth_LookAbout (G->self, eye);
}

// vr_stealth.qc:1049
void VR_Stealth_Tick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Tick);
	bi::stealthprofile (1.0f);
	qc::VR_Stealth_TickNow ();
	bi::stealthprofile (0.0f);
}

// vr_stealth.qc:1059
void VR_Stealth_Turn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Turn);
	float ys = self->yaw_speed;
	self.set (&qfields::yaw_speed, ys * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_stealth_turn)));
	bi::ChangeYaw ();
	self.set (&qfields::yaw_speed, ys);
}

// vr_stealth.qc:1071
float VR_Stealth_Molten (Ent m, glm::vec3 to, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Molten);
	to.z = 0.0f;
	if (qbi::vlen (to) < 1.0f)
	{
		return 0.0f;
	}
	glm::vec3 v0 = E (m)->origin;
	glm::vec3 ahead = v0 + (qbi::normalize (to) * ((E (m)->maxs.x + 8.0f) + dist));
	ahead.z = E (m)->absmin.z + 16.0f;
	bi::traceline (ahead, ahead - glm::vec3 (0.0f, 0.0f, 80.0f), 1.0f, m);
	float c = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f));
	return (c == qk::CONTENT_LAVA) || (c == qk::CONTENT_SLIME);
}

// vr_stealth.qc:1087
float VR_Stealth_Scouts (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Scouts);
	return (((qbi::cvar_hget (G->cvarh_vr_stealth_scout_time) > 0.0f) && (E (m)->stl_alert_kind > 0.0f)) &&
	        E (m)->stl_alert_kind < qk::STL_A_GLIMPSE && qbi::cvar_hget (G->cvarh_vr_stealth_investigate)) &&
	       !(float)((int)E (m)->spawnflags & (int)1.0f) && qc::VR_Stealth_Walks (m);
}

// vr_stealth.qc:1094
void VR_Stealth_ScoutNext (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ScoutNext);
	glm::vec3 at = qc::VR_Stealth_SpotAbout (m,
	                                         E (m)->stl_trail_end,
	                                         E (m)->stl_trail_way,
	                                         qbi::cvar_hget (G->cvarh_vr_nav_trail_search));
	m.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (m, at));
	m.set (&qfields::stl_scout_walk, 1.0f);
	m.set (&qfields::stl_scouted, E (m)->stl_scouted + 1.0f);
	// (the time it allows itself: a grunt walks ~18 units a second)
	m.set (&qfields::stl_trail_look, (G->time + 2.0f) + (qbi::vlen (at - E (m)->origin) / 15.0f));
	m.set (&qfields::stl_walk_from, E (m)->origin);
	m.set (&qfields::stl_walk_check, G->time + 1.0f);
	m.set (&qfields::stl_stuck, 0.0f);
	m.set (&qfields::ideal_yaw, bi::vectoyaw (at - E (m)->origin));
	qc::VR_Stealth_Anim (m, 1.0f);
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
	{
		bi::sprintf (qstr::scouting_spot_g_at_v, E (m)->stl_scouted, at);
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
}

// vr_stealth.qc:1113
void VR_Stealth_ScoutLook (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ScoutLook);
	m.set (&qfields::stl_scout_walk, 0.0f);
	m.set (&qfields::stl_trail_look, (G->time + 1.0f) + (qbi::random () * 0.600000024f));
	m.set (&qfields::stl_look_base, E (m)->angles.y);
	m.set (&qfields::stl_look_time, G->time);
	qc::VR_Stealth_Anim (m, 0.0f);
}

// vr_stealth.qc:1123
float VR_Stealth_ScoutWalk (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ScoutWalk);
	const Ent self = game::self ();
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	int k = self->stl_marker.ofs ();
	glm::vec3 d = E (k)->origin - self->origin;
	float t0 = qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * d.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * d.y)) < 48.0f;
	if (QI (t0))
	{
		t1 = qbi::fabs (d.z) < 72.0f;
	}
	float there = t0 && t1;
	if (G->time >= self->stl_walk_check)
	{
		self.set (&qfields::stl_stuck,
		          qbi::vlen (self->origin - self->stl_walk_from) < 8.0f ? self->stl_stuck + 1.0f : 0.0f);
		self.set (&qfields::stl_walk_from, self->origin);
		t1 = QF (QCPP_ADDRESS (G->self, fld::stl_walk_check, 164516));
		QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
	}
	t0 = there || (self->stl_stuck >= 2.0f);
	if (!QI (t0))
	{
		t1 = G->time >= self->stl_trail_look;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SNE (E (k)->classname, qstr::stl_marker);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = G->time - self->stl_phase_time;
		t1 = t1 > qbi::cvar_hget (G->cvarh_vr_stealth_scout_time);
	}
	if ((t0 || t1) || qc::VR_Stealth_Molten (G->self, d, dist))
	{
		qc::VR_Stealth_ScoutLook (G->self);
		return 1.0f;
	}
	self.set (&qfields::goalentity, Ent (k));
	qc::VR_AI_MoveToGoal (self, dist);
	return 1.0f;
}

// vr_stealth.qc:1146
float VR_Stealth_StandNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_StandNow);
	const Ent self = game::self ();
	if (G->stl_anim_guard && (G->stl_anim_guard != 0.0f) && (self->stl_state == qk::STL_ALERT))
	{
		// (its animation being switched: VR_Stealth_Anim)
		return 1.0f;
	}
	if (self->stl_state != qk::STL_ALERT)
	{
		if (self->stl_settle != 0.0f)
		{
			if (!QI (qc::VR_Stealth_Applies (G->self)))
			{
				self.set (&qfields::stl_settle, 0.0f);
				return 0.0f;
			}
			self.set (&qfields::ideal_yaw, self->stl_post_yaw);
			qc::VR_Stealth_Turn (self);
			if (qc::FacingIdeal (self) != 0.0f)
			{
				self.set (&qfields::stl_settle, 0.0f);
			}
		}
		return 0.0f;
	}
	if (!QI (qc::VR_Stealth_Applies (G->self)))
	{
		qc::VR_Stealth_Reset (G->self);
		return 1.0f;
	}
	if (self->stl_phase == qk::STL_TURN)
	{
		self.set (&qfields::ideal_yaw, bi::vectoyaw (self->stl_point - self->origin));
		qc::VR_Stealth_Turn (self);
		if (qc::FacingIdeal (self) || ((G->time - self->stl_phase_time) > 2.5f))
		{
			glm::vec3 to = self->stl_point - self->origin;
			to.z = 0.0f;
			float t0 = qbi::vlen (to) > 64.0f;
			int t2 = QI (self->stl_via);
			// (a kind that doesn't walk searches where it stands)
			if ((t0 || QF (t2)) && qbi::cvar_hget (G->cvarh_vr_stealth_investigate) &&
			    !(float)((int)self->spawnflags & (int)1.0f) && qc::VR_Stealth_Walks (G->self))
			{
				qc::VR_Stealth_Phase (G->self, qk::STL_WALK);
				QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (self->stl_point, self->stl_via));
				self.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (G->self, QV (OFS_RETURN)));
				qc::VR_Stealth_Anim (G->self, 1.0f);
				return 1.0f;
			}
			qc::VR_Stealth_Phase (G->self, qk::STL_SEARCH);
		}
		return 1.0f;
	}
	if (self->stl_phase == qk::STL_SEARCH)
	{
		float scout = qc::VR_Stealth_Scouts (G->self);
		float howLong = scout != 0.0f ? qbi::cvar_hget (G->cvarh_vr_stealth_scout_time)
		                              : qbi::cvar_hget (G->cvarh_vr_stealth_search_time);
		if (scout && !self->stl_scout_walk && (G->time >= self->stl_trail_look) &&
		    ((G->time - self->stl_phase_time) < (howLong - 1.0f)))
		{
			qc::VR_Stealth_ScoutNext (G->self);
			return 1.0f;
		}
		if (scout && self->stl_scout_walk)
		{
			// (walking to its spot, in a stand frame: walk on)
			qc::VR_Stealth_Anim (G->self, 1.0f);
			return 1.0f;
		}
		if (G->time >= self->stl_look_time)
		{
			self.set (&qfields::stl_look_time, (G->time + 1.0f) + (qbi::random () * 0.600000024f));
			self.set (&qfields::ideal_yaw, bi::anglemod (self->stl_look_base + ((qbi::random () - 0.5f) * 120.0f)));
		}
		qc::VR_Stealth_Turn (self);
		if ((G->time - self->stl_phase_time) > howLong)
		{
			qc::VR_Stealth_GoBack (G->self);
		}
		return 1.0f;
	}
	// (walking or going back, in a stand frame: walk on)
	qc::VR_Stealth_Anim (G->self, 1.0f);
	return 1.0f;
}

// vr_stealth.qc:1228
float VR_Stealth_Stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Stand);
	bi::stealthprofile (1.0f);
	float r = qc::VR_Stealth_StandNow ();
	bi::stealthprofile (0.0f);
	return r;
}

// vr_stealth.qc:1237
float VR_Stealth_WalkNow (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_WalkNow);
	const Ent self = game::self ();
	if (G->stl_anim_guard && (self->stl_state == qk::STL_ALERT))
	{
		// (its animation being switched: VR_Stealth_Anim)
		return 1.0f;
	}
	if (self->stl_state != qk::STL_ALERT)
	{
		return 0.0f;
	}
	if (!QI (qc::VR_Stealth_Applies (G->self)))
	{
		qc::VR_Stealth_Reset (G->self);
		return 1.0f;
	}
	float t1 = self->stl_scout_walk;
	if (((self->stl_phase == qk::STL_SEARCH) && t1) && qc::VR_Stealth_Scouts (G->self))
	{
		return qc::VR_Stealth_ScoutWalk (dist);
	}
	if (self->stl_phase != qk::STL_WALK && self->stl_phase != qk::STL_RETURN)
	{
		qc::VR_Stealth_Anim (G->self, 0.0f);
		return 1.0f;
	}
	float via = self->stl_phase == qk::STL_WALK ? self->stl_via : self->stl_post_via;
	glm::vec3 goal = qc::VR_Stealth_WayTo (self->stl_phase == qk::STL_WALK ? self->stl_point : self->stl_post, via);
	// (a point in a raised lift's shaft: walked to its edge, NAVMESH.md 24)
	goal = bi::navshaftclear (G->self, goal);
	glm::vec3 to = goal - self->origin;
	to.z = 0.0f;
	if ((self->stl_phase == qk::STL_RETURN) && (!via) && self->stl_post_walk &&
	    (!qbi::cvar_hget (G->cvarh_vr_nav_alert) || (qbi::vlen (to) < 64.0f)))
	{
		// (back through the gate to its path's room: on along its path)
		qc::VR_Stealth_Finish (G->self);
		return 1.0f;
	}
	if (G->time >= self->stl_walk_check)
	{
		self.set (&qfields::stl_stuck,
		          qbi::vlen (self->origin - self->stl_walk_from) < 8.0f ? self->stl_stuck + 1.0f : 0.0f);
		self.set (&qfields::stl_walk_from, self->origin);
		self.set (&qfields::stl_walk_check, G->time + 1.0f);
		float t0 = self->stl_stuck;
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_stealth_debug);
		}
		if (t0 && F (OFS_RETURN))
		{
			bi::sprintf (qstr::stuck_g_walking_to_v_goal,
			             self->stl_stuck,
			             goal,
			             E (self->goalentity)->classname.bits (),
			             self->angles.y,
			             self->ideal_yaw);
			qc::VR_Stealth_Log (G->self, Str (Str (QI (F (OFS_RETURN)))));
		}
		if (!QI (self->stl_stuck))
		{
			self.set (&qfields::ideal_yaw, bi::vectoyaw (goal - self->origin));
		}
	}
	float molten = qc::VR_Stealth_Molten (G->self, to, dist);
	if ((((via <= 0.0f) && (qbi::vlen (to) < (self->stl_phase == qk::STL_WALK ? 64.0f : 24.0f))) ||
	     (self->stl_stuck >= 3.0f) || (G->time > self->stl_look_time)) ||
	    molten)
	{
		if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
		{
			F (OFS_RETURN) = qbi::vlen (to);
			bi::sprintf (qstr::walk_over_0f_to_go_via,
			             F (OFS_RETURN),
			             via,
			             self->stl_stuck,
			             float (G->time > self->stl_look_time),
			             molten);
			qc::VR_Stealth_Log (G->self, Str (Str (QI (F (OFS_RETURN)))));
		}
		if (self->stl_phase == qk::STL_WALK)
		{
			qc::VR_Stealth_Phase (G->self, qk::STL_SEARCH);
			qc::VR_Stealth_Anim (G->self, 0.0f);
			return 1.0f;
		}
		qc::VR_Stealth_Finish (G->self);
		return 1.0f;
	}
	if (self->goalentity.ofs () != QI (self->stl_marker.bits ()) || qvne (E (self->stl_marker)->origin, goal))
	{
		self.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (G->self, goal));
	}
	// (round the props in its way: vr_ai_props.qc)
	qc::VR_AI_MoveToGoal (self, dist);
	return 1.0f;
}

// vr_stealth.qc:1321
float VR_Stealth_Walk (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Walk);
	bi::stealthprofile (1.0f);
	float r = qc::VR_Stealth_WalkNow (dist);
	bi::stealthprofile (0.0f);
	return r;
}

// vr_stealth.qc:1338
void VR_Stealth_TrailOff (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailOff);
	if ((E (m)->goalentity.ofs () == E (m)->stl_marker.ofs ()) && (E (m)->stl_marker != G->world) &&
	    (E (m)->enemy != G->world))
	{
		m.set (&qfields::goalentity, E (m)->enemy);
	}
	m.set (&qfields::stl_trail, 0.0f);
	m.set (&qfields::stl_trail_gate, G->world);
}

// vr_stealth.qc:1351
glm::vec3 VR_Stealth_SpotAbout (Ent m, glm::vec3 e, glm::vec3 v, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_SpotAbout);
	if (r <= 0.0f)
	{
		return e;
	}
	v.z = 0.0f;
	float k = 0.0f;
	while (frame.turn () && (k < 4.0f))
	{
		float yaw = qbi::random () * 360.0f;
		if ((qbi::vlen (v) >= 60.0f) && (qbi::random () < 0.5f))
		{
			float t0 = bi::vectoyaw (v);
			yaw = t0 + ((qbi::random () - 0.5f) * 120.0f);
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
		bi::traceline (e, e + ((G->v_forward * r) * (0.400000006f + (0.600000024f * qbi::random ()))), 1.0f, m);
		glm::vec3 at = G->trace_endpos - (G->v_forward * qbi::min_ (24.0f, qbi::vlen (G->trace_endpos - e)));
		bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 96.0f), 0.0f, m);
		if ((G->trace_fraction < 1.0f) && (G->trace_ent == G->world))
		{
			float c = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f));
			if ((c != qk::CONTENT_LAVA) && (c != qk::CONTENT_SLIME))
			{
				return at;
			}
		}
		k = k + 1.0f;
	}
	return e;
}

// vr_stealth.qc:1383
glm::vec3 VR_Stealth_TrailSpot (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailSpot);
	return qc::VR_Stealth_SpotAbout (m, E (m)->stl_trail_end, E (m)->stl_trail_way, qbi::cvar_hget (G->cvarh_vr_nav_trail_search));
}

// vr_stealth.qc:1389
void VR_Stealth_TrailSearch (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailSearch);
	glm::vec3 d = E (E (m)->stl_marker)->origin - E (m)->origin;
	float there = (qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * d.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * d.y)) < 48.0f) &&
	              (qbi::fabs (d.z) < 72.0f);
	if (!there && (G->time < E (m)->stl_trail_look))
	{
		return;
	}
	glm::vec3 at = qc::VR_Stealth_TrailSpot (m);
	m.set (&qfields::stl_trail_look, (G->time + 1.0f) + (qbi::vlen (at - E (m)->origin) / 60.0f));
	m.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (m, at));
}

// vr_stealth.qc:1402
void VR_Stealth_TrailTo (Ent m, float xStep, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailTo);
	m.set (&qfields::stl_trail, xStep);
	m.set (&qfields::stl_trail_time, G->time);
	m.set (&qfields::stl_walk_from, E (m)->origin);
	int t0 = QI (xStep >= 3.0f);
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nav_trail);
	}
	if (QF (t0) && F (OFS_RETURN) && (E (m)->stl_marker != G->world) &&
	    QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker))
	{
		m.set (&qfields::stl_trail_end, E (E (m)->stl_marker)->origin);
		m.set (&qfields::stl_trail_look, 0.0f);
		if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
		{
			bi::sprintf (qstr::trail_3_searching_about_v, E (m)->stl_trail_end);
			qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
		}
		m.set (&qfields::goalentity, E (m)->stl_marker);
		qc::VR_Stealth_TrailSearch (m);
		return;
	}
	if (xStep >= 3.0f)
	{
		if ((E (m)->goalentity.ofs () == E (m)->stl_marker.ofs ()) && (E (m)->stl_marker != G->world))
		{
			m.set (&qfields::goalentity, E (m)->enemy);
		}
		if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
		{
			qc::VR_Stealth_Log (m, qstr::trail_3_on_at_him);
		}
		return;
	}
	if (xStep == 1.0f)
	{
		m.set (&qfields::stl_trail_way, E (m)->stl_lost_vel);
	}
	I (OFS_RETURN) = qc::VR_Stealth_MarkerAt (m, at).ofs ();
	m.set (&qfields::goalentity, Ent (I (OFS_RETURN)));
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
	{
		bi::sprintf (qstr::trail_g_to_v_his_way, xStep, at, E (m)->stl_trail_way);
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
}

// vr_stealth.qc:1448
glm::vec3 VR_Stealth_Carry (Ent m, glm::vec3 p, glm::vec3 v, float left)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Carry);
	float speed = qbi::vlen (v);
	glm::vec3 dir = qbi::normalize (v);
	glm::vec3 at = p;
	float k = 0.0f;
	while (frame.turn ())
	{
		bool t4 = left > 16.0f;
		if (!((k < 3.0f) && t4))
			break;
		bi::traceline (at, at + (dir * left), 1.0f, m);
		glm::vec3 hit = G->trace_endpos;
		float frac = G->trace_fraction;
		glm::vec3 n = G->trace_plane_normal;
		n.z = 0.0f;
		left = left - qbi::vlen (hit - at);
		glm::vec3 next = hit;
		if (frac < 1.0f)
		{
			next = qbi::vlen (n) > 0.100000001f ? hit + (qbi::normalize (n) * 24.0f) : hit - (dir * 24.0f);
		}
		bi::traceline (next, next - glm::vec3 (0.0f, 0.0f, 96.0f), 1.0f, m);
		if (G->trace_fraction >= 1.0f)
		{
			// (off a ledge: it stays at the last spot with a floor)
			break;
		}
		at = next;
		float t0 = frac >= 1.0f;
		if (!QI (t0))
		{
			t4 = qbi::vlen (n) <= 0.100000001f;
		}
		if (t0 || t4)
		{
			break;
		}
		n = qbi::normalize (n);
		glm::vec3 slide = dir - (n * qdot (dir, n));
		if (qbi::vlen (slide) < 0.349999994f)
		{
			glm::vec3 side = (glm::vec3 (1.0f, 0.0f, 0.0f) * (0.0f - n.y)) + (glm::vec3 (0.0f, 1.0f, 0.0f) * n.x);
			bi::traceline (at, at + (side * left), 1.0f, m);
			float a = G->trace_fraction;
			bi::traceline (at, at - (side * left), 1.0f, m);
			if ((G->trace_fraction > a) || (G->trace_fraction == a && qdot (slide, side) < 0.0f))
			{
				side = glm::vec3 (0.0f, 0.0f, 0.0f) - side;
			}
			slide = side;
		}
		dir = qbi::normalize (slide);
		k = k + 1.0f;
	}
	G->stl_ahead_way = dir * speed;
	return at;
}

// vr_stealth.qc:1500
glm::vec3 VR_Stealth_TrailAhead (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailAhead);
	float ahead = qbi::cvar_hget (G->cvarh_vr_stealth_chase_predict);
	glm::vec3 v = E (m)->stl_lost_vel;
	v.z = 0.0f;
	G->stl_ahead_way = v;
	float carry = qbi::cvar_hget (G->cvarh_vr_nav_trail) != 0.0f ? qbi::cvar_hget (G->cvarh_vr_nav_trail_carry) : 0.0f;
	if (((carry > 0.0f) && (qbi::vlen (v) >= 60.0f)) && !E (m)->stl_lost_via)
	{
		return qc::VR_Stealth_Carry (m, E (m)->stl_lost_at, v, qbi::min_ (qbi::vlen (v) * carry, 1500.0f));
	}
	if (ahead <= 0.0f || qbi::vlen (v) < 60.0f || E (m)->stl_lost_via)
	{
		return E (m)->stl_lost_at;
	}
	bi::traceline (E (m)->stl_lost_at, E (m)->stl_lost_at + (v * ahead), 1.0f, m);
	return G->trace_endpos - (qbi::normalize (v) * 16.0f);
}

// vr_stealth.qc:1521
void VR_Stealth_Teleported (Ent p, Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Teleported);
	p.set (&qfields::stl_tele_time, G->time);
	p.set (&qfields::stl_tele_gate, t);
	p.set (&qfields::stl_tele_to, E (p)->origin);
}

// vr_stealth.qc:1534
Ent VR_Stealth_TrailGate (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailGate);
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	float w = qbi::cvar_hget (G->cvarh_vr_stealth_chase_tele);
	int p = E (m)->enemy.ofs ();
	float t0 = w <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (p)->classname, qstr::player));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (p)->stl_tele_gate == G->world);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (m)->stl_lost_via > 0.0f);
	}
	if (t0 || QF (t1))
	{
		return G->world;
	}
	t0 = QCPP_SNE (E (E (p)->stl_tele_gate)->classname, qstr::trigger_teleport);
	if (!QI (t0))
	{
		t1 = QI (E (E (p)->stl_tele_gate)->solid != qk::SOLID_TRIGGER);
	}
	if (t0 || QF (t1))
	{
		Ent (p).set (&qfields::stl_tele_gate, G->world);
		return G->world;
	}
	float image = E (m)->stl_lost_via < 0.0f;
	t0 = image != 0.0f;
	if (QI (t0))
	{
		t0 = !qbi::cvar_hget (G->cvarh_vr_nav_trail);
		if (!QI (t0))
		{
			glm::vec3 v0 = qc::VR_Stealth_GateMid (E (p)->stl_tele_gate);
			t1 = QI (qbi::vlen (v0 - qc::VR_Stealth_WayTo (E (m)->stl_lost_at, E (m)->stl_lost_via)) > 128.0f);
		}
		t0 = t0 || QF (t1);
	}
	if (image && t0)
	{
		return G->world;
	}
	float dt = E (p)->stl_tele_time - E (m)->stl_lost_time;
	if ((dt > w) || (dt < (E (m)->stl_lost_seen && (!image) ? -0.200000003f : 0.0f - w)))
	{
		return G->world;
	}
	if (!QI (qc::VR_TeleportTakes (E (p)->stl_tele_gate, m)))
	{
		return G->world;
	}
	return E (p)->stl_tele_gate;
}

// vr_stealth.qc:1571
glm::vec3 VR_Stealth_GateMid (Ent t)
{
	const FnFrame frame (fnum::VR_Stealth_GateMid);
	glm::vec3 c = (E (t)->absmin + E (t)->absmax) * 0.5f;
	c.z = qbi::min_ (c.z, E (t)->absmin.z + 24.0f);
	return c;
}

// vr_stealth.qc:1578
void VR_Stealth_Trail (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Trail);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_stealth_chase_trail)))
	{
		qc::VR_Stealth_TrailOff (m);
		return;
	}
	if (E (m)->stl_trail == 0.0f)
	{
		m.set (&qfields::stl_trail_gate, qc::VR_Stealth_TrailGate (m));
		if (E (m)->stl_trail_gate != G->world)
		{
			qc::VR_Stealth_TrailTo (m, 1.0f, E (E (m)->enemy)->stl_tele_to);
			if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
			{
				QSETV (OFS_RETURN, qc::VR_Stealth_GateMid (E (m)->stl_trail_gate));
				bi::sprintf (qstr::trail_1_through_his_teleporter_at, QV (OFS_RETURN));
				qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
			}
			return;
		}
		QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (E (m)->stl_lost_at, E (m)->stl_lost_via));
		qc::VR_Stealth_TrailTo (m, 1.0f, QV (OFS_RETURN));
		return;
	}
	if ((E (m)->stl_trail_gate == G->world) && (E (E (m)->enemy)->stl_tele_time > E (m)->stl_trail_time))
	{
		I (OFS_RETURN) = qc::VR_Stealth_TrailGate (m).ofs ();
		m.set (&qfields::stl_trail_gate, Ent (I (OFS_RETURN)));
		if (E (m)->stl_trail_gate != G->world)
		{
			qc::VR_Stealth_TrailTo (m, 1.0f, E (E (m)->enemy)->stl_tele_to);
			if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
			{
				QSETV (OFS_RETURN, qc::VR_Stealth_GateMid (E (m)->stl_trail_gate));
				bi::sprintf (qstr::trail_1_on_through_his_teleporter, QV (OFS_RETURN));
				qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
			}
			return;
		}
	}
	if (E (m)->stl_trail >= 3.0f)
	{
		if (((E (m)->goalentity.ofs () == E (m)->stl_marker.ofs ()) && (E (m)->stl_marker != G->world)) &&
		    qbi::cvar_hget (G->cvarh_vr_nav_trail))
		{
			qc::VR_Stealth_TrailSearch (m);
		}
		return;
	}
	glm::vec3 d = E (E (m)->stl_marker)->origin - E (m)->origin;
	float there = (qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * d.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * d.y)) < 48.0f) &&
	              (qbi::fabs (d.z) < 72.0f);
	float way = qbi::vlen (E (E (m)->stl_marker)->origin - E (m)->stl_walk_from) / 60.0f;
	if (E (m)->stl_trail_gate != G->world)
	{
		QSETV (OFS_RETURN, qc::VR_Stealth_GateMid (E (m)->stl_trail_gate));
		way = (qbi::vlen (QV (OFS_RETURN) - E (m)->stl_walk_from) / 60.0f) + qbi::cvar_hget (G->cvarh_vr_nav_tele_time);
	}
	float carry = qbi::cvar_hget (G->cvarh_vr_nav_trail) != 0.0f ? qbi::cvar_hget (G->cvarh_vr_nav_trail_carry) : 0.0f;
	if ((E (m)->stl_trail == 2.0f) && (carry > 0.0f))
	{
		way = qbi::min_ (way, carry);
	}
	if (!there && ((G->time - E (m)->stl_trail_time) < (1.0f + way)))
	{
		return;
	}
	if ((E (m)->stl_trail == 2.0f) && (carry > 0.0f) && !there &&
	    QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker))
	{
		qc::VR_Stealth_MarkerAt (m, E (m)->origin);
	}
	if (E (m)->stl_trail_gate != G->world)
	{
		if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
		{
			bi::sprintf (qstr::trail_1_through_his_teleporter_s,
			             there != 0.0f ? qstr::came_out.id () : qstr::not_through_in_time.id ());
			qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
		}
		m.set (&qfields::stl_trail_gate, G->world);
		qc::VR_Stealth_TrailTo (m, 3.0f, qk::VEC_ORIGIN);
		return;
	}
	if (E (m)->stl_trail == 1.0f)
	{
		glm::vec3 ahead = qc::VR_Stealth_TrailAhead (m);
		if (qbi::vlen (ahead - E (m)->stl_lost_at) > 32.0f)
		{
			m.set (&qfields::stl_trail_way, G->stl_ahead_way);
			qc::VR_Stealth_TrailTo (m, 2.0f, ahead);
			return;
		}
	}
	qc::VR_Stealth_TrailTo (m, 3.0f, qk::VEC_ORIGIN);
}

// vr_stealth.qc:1670
float VR_Stealth_LoseNow (float xVis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_LoseNow);
	const Ent self = game::self ();
	if (xVis != 0.0f && self->stl_relay != 0.0f)
	{
		self.set (&qfields::stl_relay, 0.0f); // QVR hearing: it sees its foe itself now
	}
	if (QCPP_SNE (E (self->enemy)->classname, qstr::player) || !qbi::cvar_hget (G->cvarh_vr_stealth_lose) ||
	    !qc::VR_Stealth_Applies (G->self))
	{
		if (self->stl_trail != 0.0f)
		{
			qc::VR_Stealth_TrailOff (G->self);
		}
		return 0.0f;
	}
	int t0 = QI (xVis && self->stl_trail && (self->stl_trail_gate != G->world) && (self->vr_ai_gate > 0.0f));
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nav_trail);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		self.set (&qfields::stl_lost_time, G->time);
		self.set (&qfields::stl_lost_seen, 1.0f);
		return 0.0f;
	}
	if (xVis || !self->stl_lost_time)
	{
		float dt = G->time - self->stl_lost_time;
		if (self->stl_lost_time && (dt > 0.00999999978f) && (dt < 0.5f))
		{
			self.set (&qfields::stl_lost_vel,
			          (self->stl_lost_vel * 0.600000024f) +
			              ((E (self->enemy)->origin - self->stl_lost_org) * (0.400000006f / dt)));
		}
		else
		{
			if (self->stl_lost_time && (dt >= 0.5f) && (dt < 1.5f) && self->stl_lost_seen &&
			    (qbi::cvar_hget (G->cvarh_vr_nav_trail_carry) > 0.0f))
			{
				self.set (&qfields::stl_lost_vel, (E (self->enemy)->origin - self->stl_lost_org) * (1.0f / dt));
			}
			else
			{
				self.set (&qfields::stl_lost_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
		}
		self.set (&qfields::stl_lost_org, E (self->enemy)->origin);
		self.set (&qfields::stl_lost_time, G->time);
		self.set (&qfields::stl_lost_at, E (self->enemy)->origin);
		self.set (&qfields::stl_lost_via, 0.0f);
		self.set (&qfields::stl_lost_seen, xVis);
		// (seen through a teleporter: his image there)
		if (xVis && (self->vr_ai_gate > 0.0f) && qbi::cvar_hget (G->cvarh_vr_stealth_gates))
		{
			QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
			self.set (&qfields::stl_lost_at, QV (OFS_RETURN));
			self.set (&qfields::stl_lost_via, qc::VR_Stealth_Via (self->vr_ai_gate));
		}
		if (self->stl_trail != 0.0f)
		{
			qc::VR_Stealth_TrailOff (G->self);
		}
		return 0.0f;
	}
	float give = qbi::cvar_hget (G->cvarh_vr_stealth_lose_time);
	float far_ = qbi::cvar_hget (G->cvarh_vr_stealth_lose_far);
	if ((far_ > 0.0f) && (self->stl_trail_gate == G->world) && (qbi::vlen (E (self->enemy)->origin - self->origin) > far_))
	{
		give = give * 0.25f;
	}
	if ((G->time - self->stl_lost_time) < give)
	{
		qc::VR_Stealth_Trail (G->self);
		return 0.0f;
	}
	glm::vec3 at = self->stl_lost_at;
	float via = self->stl_lost_via;
	if (self->stl_trail >= 3.0f)
	{
		at = self->origin;
		via = 0.0f;
	}
	else if (self->stl_trail == 2.0f)
	{
		at = E (self->stl_marker)->origin;
		via = 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
	{
		bi::sprintf (qstr::lost_him_1f_s_unseen_trail, G->time - self->stl_lost_time, self->stl_trail);
		qc::VR_Stealth_Log (G->self, Str (Str (QI (F (OFS_RETURN)))));
	}
	self.set (&qfields::stl_trail, 0.0f);
	self.set (&qfields::stl_trail_gate, G->world);
	self.set (&qfields::movetarget, G->world);
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::oldenemy, G->world);
	self.set (&qfields::enemy, G->world);
	// (AD support: AD's own path field)
	qc::VR_Stealth_SetPath (G->self, G->world);
	qc::VR_Stealth_AlertVia (G->self, at, via, qk::STL_A_LOST, 3.0f, 0.0f);
	return 1.0f;
}

// vr_stealth.qc:1761
float VR_Stealth_Lose (float xVis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Lose);
	if (qc::VR_ARENA_NavOn () != 0.0f)
	{
		return 0.0f;
	}
	bi::stealthprofile (1.0f);
	float r = qc::VR_Stealth_LoseNow (xVis);
	bi::stealthprofile (0.0f);
	return r;
}

// vr_stealth.qc:1779
void VR_Stealth_Noise (glm::vec3 org, float range, Ent src, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Noise);
	if (((range < 16.0f) || !qc::VR_Stealth_On ()) || !qbi::cvar_hget (G->cvarh_vr_stealth_noise))
	{
		return;
	}
	if (QCPP_SEQ (E (src)->classname, qstr::player))
	{
		if ((float)((int)E (src)->flags & (int)qk::FL_NOTARGET) != 0.0f)
		{
			// (notarget: the monsters pay him no heed, Quake's cheat; his blasts are still heard)
			return;
		}
		if ((G->time - E (src)->stl_loud_time) > 0.5f || range > E (src)->stl_loud)
		{
			src.set (&qfields::stl_loud, range);
			src.set (&qfields::stl_loud_time, G->time);
		}
	}
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) >= 2.0f)
	{
		bi::bprint (bi::sprintf (qstr::stealth_2f_noise_g_range_0f, G->time, kind, range, org, E (src)->classname.bits ()));
	}
	int ev = bi::spawn ().ofs ();
	Ent (ev).set (&qfields::classname, qstr::stl_noise);
	bi::setorigin (Ent (ev), org);
	Ent (ev).set (&qfields::owner, src);
	Ent (ev).set (&qfields::dmg, range);
	Ent (ev).set (&qfields::cnt, kind);
	Ent (ev).set (&qfields::think, game::Fn (fnum::VR_Stealth_NoiseThink));
	Ent (ev).set (&qfields::nextthink, G->time);
}

// vr_stealth.qc:1812
Ent VR_Stealth_Gather (glm::vec3 org, float rad)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Gather);
	QVR_TRACY_SCOPE (tracyZone, "game: stealth gather");
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	int first = G->world.ofs ();
	int last = G->world.ofs ();
	RadiusList inRange (org, rad);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t0 = !(float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (!QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 || t1)
		{
		}
		else
		{
			Ent (e).set (&qfields::stl_next, G->world);
			if (last)
			{
				Ent (last).set (&qfields::stl_next, Ent (e));
			}
			else
			{
				first = e;
			}
			last = e;
		}
		e = inRange.next ();
	}
	return Ent (first);
}

// vr_stealth.qc:1836
float VR_Stealth_InLiquid (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_InLiquid);
	float c = bi::pointcontents (v);
	return (c == qk::CONTENT_WATER) || (c == qk::CONTENT_SLIME) || (c == qk::CONTENT_LAVA);
}

namespace
{
// QVR hearing (his words 2026-12-03: gunfire at e1m1's bridge alerted most of the map): a noise round a corner travels the
// way round it. The places in clear air about a noise (along 16 level rays, a few steps each, to the walls) are found
// once per noise (its place and time); a monster's ear blocked from the noise but seen from one of them hears it along
// that way (noise to the place, the place to the ear), the shortest first.
constexpr int cornerDirs = 16;
constexpr float cornerDir[cornerDirs][2] =
    {{1.0f, 0.0f},
     {0.92388f, 0.38268f},
     {0.70711f, 0.70711f},
     {0.38268f, 0.92388f},
     {0.0f, 1.0f},
     {-0.38268f, 0.92388f},
     {-0.70711f, 0.70711f},
     {-0.92388f, 0.38268f},
     {-1.0f, 0.0f},
     {-0.92388f, -0.38268f},
     {-0.70711f, -0.70711f},
     {-0.38268f, -0.92388f},
     {0.0f, -1.0f},
     {0.38268f, -0.92388f},
     {0.70711f, -0.70711f},
     {0.92388f, -0.38268f}};
constexpr float cornerSteps[] = {48.0f, 112.0f, 192.0f, 288.0f, 416.0f, 576.0f, 768.0f};
constexpr int cornerStepCount = (int)(sizeof (cornerSteps) / sizeof (cornerSteps[0]));
constexpr float cornerRay = 832.0f; // units: how far each ray looks
constexpr float cornerWall = 16.0f; // units: a place kept this far off the wall a ray met
constexpr int cornerMax = cornerDirs * (cornerStepCount + 1);
constexpr int cornerTests = 12; // line tests at most per ear (the shortest ways first)
constexpr float cornerDetour = 1.6f; // a way round longer than this many times the straight line is no corner
constexpr float cornerDetourAdd = 128.0f; // plus this (short lines: a doorway's step aside)

// the places about the last noise asked (not saved: rebuilt for each noise)
struct CornerPlaces
{
	glm::vec3 org {};
	float time = -1.0f;
	int ig = -1;
	int n = 0;
	glm::vec3 at[cornerMax] = {};
	float len[cornerMax] = {};
};
qvr::seat::SharedWorld<CornerPlaces, qvr::seat::Replication::Authoritative> corners_ {"stealth corners"};

const CornerPlaces& cornerPlaces (glm::vec3 org, int ig)
{
	QCPP_VM ();
	auto& corners = corners_.get ();
	if (corners.time == G->time && corners.ig == ig && corners.org == org)
		return corners;
	QVR_TRACY_SCOPE (tracyZone, "game: stealth noise corner places");
	corners.org = org;
	corners.time = G->time;
	corners.ig = ig;
	corners.n = 0;
	for (int d = 0; d < cornerDirs; d++)
	{
		const glm::vec3 dir (cornerDir[d][0], cornerDir[d][1], 0.0f);
		qc::VR_Stealth_Line (org, org + dir * cornerRay, 1.0f, Ent (ig));
		const float open = G->trace_fraction * cornerRay - cornerWall;
		float last = 0.0f;
		for (int s = 0; s < cornerStepCount && cornerSteps[s] <= open; s++)
		{
			last = cornerSteps[s];
			corners.at[corners.n] = org + dir * last;
			corners.len[corners.n++] = last;
		}
		if (open > last + 32.0f)
		{
			corners.at[corners.n] = org + dir * open;
			corners.len[corners.n++] = open;
		}
	}
	return corners;
}

// (stealthnoise) Which ways round a corner can make the ear hear the noise: the listener's reach (range times its
// hearing) times what VR_Stealth_NoiseLine returns for that way (f, its liquid share, times the corner's share) at least
// the ear's distance -- the caller's own test, in the same float steps (VR_Stealth_NoiseThinkNow). A longer way gives a
// smaller share, so the ways not heard are the longest ones: the search round the corner tries the others alone, in the
// same order, and finds the same way, or none where the one it would have found was not heard either (then the caller
// hears nothing, as before). Without it a listener out of reach of any way round (most of them: far, or a wall's share
// too small) had every way tried, a line test each, up to cornerTests (ROUND28 "stealthnoise"). reach 0: every way
// counts (callers that don't know it: the gates, the ambushers).
struct WayBound
{
	float reach = 0.0f, hearAt = 0.0f, f = 1.0f, wall = 0.0f, rooms = 0.0f, d = 0.0f;
	[[nodiscard]] bool counts (float way) const
	{
		if (reach <= 0.0f || f < 0.0f || wall < 0.0f || d <= 0.0f)
			return true;
		return !(reach * (f * qbi::max_ (rooms, wall * d / qbi::max_ (d, way))) < hearAt);
	}
};

// the length of the shortest way round one corner from the noise to the ear (within most); 0: none (or none that counts)
float cornerWay (glm::vec3 org, glm::vec3 ear, int ig, float most, const WayBound& bound)
{
	QCPP_VM ();
	QVR_TRACY_SCOPE (tracyZone, "game: stealth noise corner");
	const auto& corners = cornerPlaces (org, ig);
	float way[cornerMax];
	bool tried[cornerMax];
	for (int i = 0; i < corners.n; i++)
	{
		way[i] = corners.len[i] + qbi::vlen (ear - corners.at[i]);
		tried[i] = way[i] > most || !bound.counts (way[i]);
	}
	for (int t = 0; t < cornerTests; t++)
	{
		int best = -1;
		for (int i = 0; i < corners.n; i++)
			if (!tried[i] && (best < 0 || way[i] < way[best]))
				best = i;
		if (best < 0)
			return 0.0f;
		tried[best] = true;
		qc::VR_Stealth_Line (corners.at[best], ear, 1.0f, Ent (ig));
		if (G->trace_fraction >= 1.0f)
			return way[best];
	}
	return 0.0f;
}
// VR_Stealth_NoiseLine's work, for a caller that knows the listener's reach (WayBound; reach 0: every way round counts)
float noiseLine (glm::vec3 org, glm::vec3 ear, Ent m, Ent src, float reach, float hearAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_NoiseLine);
	float ternary_77510;
	float f = 1.0f;
	float t0 = qc::VR_Stealth_InLiquid (org);
	if (t0 != qc::VR_Stealth_InLiquid (ear))
	{
		f = qbi::cvar_hget (G->cvarh_vr_stealth_noise_wall);
	}
	int ig = src != G->world ? src.ofs () : m.ofs ();
	qc::VR_Stealth_Line (org, ear, 1.0f, Ent (ig));
	if (G->trace_fraction < 1.0f)
	{
		t0 = bi::pvsvisible (ear, org) != 0.0f;
		if (QI (t0) && qvr::vr_stealth_noise_corners.value != 0.0f)
		{
			// QVR hearing: round one corner, along the way round it; the rooms beyond, less
			const float d = qbi::vlen (ear - org);
			const float wall = qbi::cvar_hget (G->cvarh_vr_stealth_noise_wall);
			const float rooms = qvr::vr_stealth_noise_rooms.value;
			const WayBound bound {reach, hearAt, f, wall, rooms, d};
			// (none looked for where no way round would count, the shortest one -- the straight line's length -- included)
			const float way = wall > rooms && bound.counts (d)
			                      ? cornerWay (org, ear, ig, d * cornerDetour + cornerDetourAdd, bound)
			                      : 0.0f;
			ternary_77510 = way > 0.0f ? qbi::max_ (rooms, wall * d / qbi::max_ (d, way)) : rooms;
		}
		else
		{
			ternary_77510 = QI (t0) ? qbi::cvar_hget (G->cvarh_vr_stealth_noise_wall)
			                        : qbi::cvar_hget (G->cvarh_vr_stealth_noise_solid);
		}
		return f * ternary_77510;
	}
	qc::VR_Stealth_Line (org, ear, 0.0f, Ent (ig));
	// if(trace_fraction < 1 && trace_ent != m && trace_ent != world && !(trace_ent.flags & (FL_MONSTER | FL_CLIENT)))
	if ((G->trace_fraction < 1.0f) && (G->trace_ent != m) && (G->trace_ent != G->world) &&
	    !(float)((int)E (G->trace_ent)->flags & (int)40.0f))
	{
		return f * qbi::cvar_hget (G->cvarh_vr_stealth_noise_absorb);
	}
	return f;
}

// VR_Stealth_NoisePath for a listener whose reach is known (VR_Stealth_NoiseThinkNow: heard where reach times the
// result is at least hearAt)
float noisePathFor (glm::vec3 org, Ent m, Ent src, float reach, float hearAt)
{
	const FnFrame frame (fnum::VR_Stealth_NoisePath);
	QVR_TRACY_SCOPE (tracyZone, "game: stealth noise path");
	return noiseLine (org, E (m)->origin + E (m)->view_ofs, m, src, reach, hearAt);
}
} // namespace

// vr_stealth.qc:1845
float VR_Stealth_NoiseLine (glm::vec3 org, glm::vec3 ear, Ent m, Ent src)
{
	return noiseLine (org, ear, m, src, 0.0f, 0.0f);
}

// vr_stealth.qc:1868
float VR_Stealth_NoisePath (glm::vec3 org, Ent m, Ent src)
{
	const FnFrame frame (fnum::VR_Stealth_NoisePath);
	return qc::VR_Stealth_NoiseLine (org, E (m)->origin + E (m)->view_ofs, m, src);
}

// vr_stealth.qc:1878
void VR_Stealth_NoiseGates (glm::vec3 org, float range, Ent src, float kind, float own)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_NoiseGates);
	QVR_TRACY_SCOPE (tracyZone, "game: stealth noise gates");
	float t1 = F (77540); // (read before written on a path: the VM's slot)
	int t2 = I (80711); // (read before written on a path: the VM's slot)
	float count = qbi::cvar_hget (G->cvarh_vr_stealth_gates) != 0.0f ? bi::portal_ai_gateinfo (0.0f, 0.0f) : 0.0f;
	float g_ = 1.0f;
	while (frame.turn () && (g_ <= count))
	{
		if (((float)((int)bi::portal_ai_gateinfo (g_, 1.0f) & (int)3.0f)) != 3.0f)
		{
			// (shut, or no real exit: a one-way Quake teleport's destination isn't an opening)
		}
		else
		{
			glm::vec3 n = bi::portal_ai_gate (g_, 1.0f, qk::VEC_ORIGIN);
			glm::vec3 mid = bi::portal_ai_gate (g_, 0.0f, qk::VEC_ORIGIN);
			glm::vec3 img = bi::portal_ai_map (g_, org, 0.0f);
			float b = qdot (img - mid, n);
			float t0 = b >= 0.0f;
			if (!QI (t0))
			{
				F (OFS_RETURN) = qbi::vlen (bi::portal_ai_gate (g_, 2.0f, img) - img);
				t1 = F (OFS_RETURN) >= (range * 1.60000002f);
			}
			if (t0 || t1)
			{
				// (not beyond this gate, or out of reach of it)
			}
			else
			{
				int e = qc::VR_Stealth_Gather (img, range * 1.60000002f).ofs ();
				while (frame.turn () && e)
				{
					t0 = E (e)->enemy != G->world;
					if (!QI (t0))
					{
						t1 = !qc::VR_Stealth_Applies (Ent (e));
					}
					t0 = t0 || t1;
					if (!QI (t0))
					{
						F (OFS_RETURN) = qc::VR_Stealth_Ambusher (Ent (e));
					}
					if (t0 || F (OFS_RETURN))
					{
					}
					else
					{
						glm::vec3 ear = E (e)->origin + E (e)->view_ofs;
						float a = qdot (ear - mid, n);
						if (a <= 0.0f)
						{
							// (not on the gate's side)
						}
						else
						{
							glm::vec3 cross = ear + ((img - ear) * (a / (a - b)));
							glm::vec3 p = bi::portal_ai_gate (g_, 2.0f, cross);
							float d = qbi::vlen (ear - p) + qbi::vlen (p - img);
							float reach = range * qc::VR_Stealth_Hearing (Ent (e));
							if (reach < d)
							{
							}
							else
							{
								float f = qbi::vlen (p - cross) > 1.0f ? qbi::cvar_hget (G->cvarh_vr_stealth_noise_wall)
								                                       : 1.0f;
								f = f * qc::VR_Stealth_NoiseLine (p + (n * 2.0f), ear, Ent (e), src);
								bi::portal_ai_gate (g_, 3.0f, p - (n * 2.0f));
								f = f * qc::VR_Stealth_NoiseLine (org, QV (OFS_RETURN), G->world, src);
								reach = reach * f;
								t0 = reach < d;
								if (!QI (t0))
								{
									t1 = E (e)->stl_heard == G->time;
									if (QI (t1))
									{
										t2 = QI (E (e)->stl_heard_src == src);
									}
									t1 = t1 && QF (t2);
									if (QI (t1))
									{
										t2 = QI (E (e)->stl_state == qk::STL_ALERT);
									}
									t1 = t1 && QF (t2);
									if (QI (t1))
									{
										t2 = QI (reach / qbi::max_ (1.0f, d));
										t2 = QI (QF (t2) <= E (e)->stl_alert_power);
									}
									t1 = t1 && QF (t2);
								}
								if (t0 || t1)
								{
									// (out of reach this way, or heard as loud the other way)
								}
								else
								{
									Ent (e).set (&qfields::stl_heard, G->time);
									Ent (e).set (&qfields::stl_heard_kind, kind);
									Ent (e).set (&qfields::stl_heard_src, src);
									if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) >= 2.0f)
									{
										bi::bprint (bi::sprintf (qstr::stealth_2f_s_hears_noise_g,
										                         G->time,
										                         E (e)->classname.bits (),
										                         kind,
										                         range,
										                         g_,
										                         d,
										                         reach));
									}
									float spotted = 0.0f;
									if (own != 0.0f)
									{
										const SelfScope selfScope {Ent (e)};
										t0 = !(float)((int)E (src)->flags & (int)qk::FL_NOTARGET);
										if (QI (t0))
										{
											t1 = !(float)((int)E (src)->items & (int)qk::IT_INVISIBILITY);
										}
										t0 = t0 && t1;
										if (QI (t0))
										{
											F (OFS_RETURN) = qc::visible (game::self (), src);
										}
										spotted = t0 && F (OFS_RETURN);
									}
									if (spotted != 0.0f)
									{
										qc::VR_Stealth_Spot (Ent (e), src);
									}
									else
									{
										glm::vec3 ternary_77536 = own != 0.0f ? bi::portal_ai_map (g_, E (src)->origin, 0.0f)
										                                      : img;
										F (OFS_RETURN) = qc::VR_Stealth_Via (g_);
										t0 = F (OFS_RETURN);
										t1 = reach / qbi::max_ (1.0f, d);
										qc::VR_Stealth_AlertVia (Ent (e), ternary_77536, t0, kind, t1, 1.0f);
									}
								}
							}
						}
					}
					e = E (e)->stl_next.ofs ();
				}
			}
		}
		g_ = g_ + 1.0f;
	}
}

// vr_stealth.qc:1955
float VR_Stealth_ClueNear (Ent m, glm::vec3 org, Ent src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ClueNear);
	float near_ = qbi::cvar_hget (G->cvarh_vr_stealth_hunt_clue);
	return (near_ > 0.0f && E (m)->stl_trail > 0.0f && (src != m) && QCPP_SEQ (E (E (m)->enemy)->classname, qstr::player)) &&
	       qbi::cvar_hget (G->cvarh_vr_nav_trail) && (qbi::vlen (org - E (E (m)->enemy)->origin) <= near_);
}

// vr_stealth.qc:1964
void VR_Stealth_HeardClue (Ent m, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_HeardClue);
	m.set (&qfields::stl_lost_at, at);
	m.set (&qfields::stl_lost_org, at);
	m.set (&qfields::stl_lost_via, 0.0f);
	m.set (&qfields::stl_lost_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
	m.set (&qfields::stl_lost_time, G->time);
	m.set (&qfields::stl_lost_seen, 0.0f);
	// (its marker kept as its goal: the trail's step 1 moves it, next think)
	m.set (&qfields::stl_trail, 0.0f);
	m.set (&qfields::stl_trail_gate, G->world);
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
	{
		bi::sprintf (qstr::heard_a_clue_at_v, at);
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
}

// vr_stealth.qc:1980
void VR_Stealth_NoiseThinkNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_NoiseThinkNow);
	float t91;
	QVR_TRACY_SCOPE (tracyZone, "game: stealth noise");
	int ev = G->self.ofs ();
	glm::vec3 org = E (ev)->origin;
	float range = E (ev)->dmg;
	int src = E (ev)->owner.ofs ();
	float kind = E (ev)->cnt;
	float own = QCPP_SEQ (E (src)->classname, qstr::player) &&
	            ((kind == qk::STL_N_STEP) || (kind == qk::STL_N_MELEE) || (kind == qk::STL_N_GUN));
	int e = qc::VR_Stealth_Gather (org, range * 1.60000002f).ofs ();
	while (frame.turn () && e)
	{
		float hunt = E (e)->enemy != G->world;
		int t0 = QI ((hunt && !qc::VR_Stealth_ClueNear (Ent (e), org, Ent (src))) || !qc::VR_Stealth_Applies (Ent (e)));
		if (!t0)
		{
			float t90 = qc::VR_Stealth_Ambusher (Ent (e));
			const float amb = t90;
			if (amb != 0.0f && hunt == 0.0f)
			{
				ambushHears (e, org, range, src, kind, own); // QVR aihear: his shot in line turns it to look
			}
			t91 = amb;
		}
		if (QF (t0) || t91)
		{
		}
		else
		{
			float d = qbi::vlen ((E (e)->origin + E (e)->view_ofs) - org);
			float reach = range * qc::VR_Stealth_Hearing (Ent (e));
			if (reach < d)
			{
			}
			else
			{
				reach = reach * noisePathFor (org, Ent (e), Ent (src), reach, d);
				if (reach < d)
				{
				}
				else
				{
					Ent (e).set (&qfields::stl_heard, G->time);
					Ent (e).set (&qfields::stl_heard_kind, kind);
					Ent (e).set (&qfields::stl_heard_src, Ent (src));
					if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) >= 2.0f)
					{
						bi::bprint (
						    bi::sprintf (qstr::stealth_2f_s_hears_noise_g_2, G->time, E (e)->classname.bits (), kind, range, d, reach));
					}
					if (hunt != 0.0f)
					{
						qc::VR_Stealth_HeardClue (Ent (e), org);
					}
					else
					{
						float spotted = 0.0f;
						if (own != 0.0f)
						{
							G->self = Ent (e);
							spotted = !(float)((int)E (src)->flags & (int)qk::FL_NOTARGET) &&
							          !(float)((int)E (src)->items & (int)qk::IT_INVISIBILITY) &&
							          qc::visible (game::self (), Ent (src));
							G->self = Ent (ev);
						}
						if (spotted != 0.0f)
						{
							qc::VR_Stealth_Spot (Ent (e), Ent (src));
						}
						else
						{
							qc::VR_Stealth_Alert (Ent (e),
							                      own != 0.0f ? E (src)->origin : org,
							                      kind,
							                      reach / qbi::max_ (1.0f, d),
							                      1.0f);
						}
					}
				}
			}
		}
		e = E (e)->stl_next.ofs ();
	}
	qc::VR_Stealth_NoiseGates (org, range, Ent (src), kind, own);
	bi::remove (Ent (ev));
}

// vr_stealth.qc:2038
void VR_Stealth_NoiseThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_NoiseThink);
	bi::stealthprofile (1.0f);
	qc::VR_Stealth_NoiseThinkNow ();
	bi::stealthprofile (0.0f);
}

// vr_stealth.qc:2047
void VR_Stealth_Shot (Ent shooter, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Shot);
	achieve::shot (shooter, xWeapon);
	float r = 1000.0f;
	// if(xWeapon == WID_SHOTGUN) { r = 1100; }
	switch (qcpp_case (xWeapon))
	{
		case 4:
			r = 1100.0f;
			// else if(xWeapon == WID_SUPER_SHOTGUN) { r = 1300; }
			break;
		case 5:
			r = 1300.0f;
			// else if(xWeapon == WID_NAILGUN) { r = 800; }
			break;
		case 6:
			r = 800.0f;
			// else if(xWeapon == WID_NAILPISTOL) { r = 700; }
			break;
		case 29:
			r = 700.0f;
			// else if(xWeapon == WID_FLAREGUN) { r = 600; }
			break;
		case 30:
			r = 600.0f;
			// else if(xWeapon == WID_REVOLVER) { r = 1200; }
			break;
		case 31:
			r = 1200.0f;
			// else if(xWeapon == WID_SUPER_NAILGUN) { r = 900; }
			break;
		case 7:
			r = 900.0f;
			break;
		default:
			if ((xWeapon == WID_GRENADE_LAUNCHER) || (xWeapon == WID_PROXIMITY_GUN))
			{
				r = 600.0f;
			}
			else
			{
				if ((xWeapon == WID_ROCKET_LAUNCHER) || (xWeapon == WID_LIGHTNING) || (xWeapon == WID_LASER_CANNON))
				{
					r = 900.0f;
				}
				else if (xWeapon == WID_CHAINSAW)
				{
					r = 700.0f;
				}
				else if (xWeapon == WID_GRAPPLE)
				{
					r = 250.0f;
				}
			}
			break;
	}
	if ((G->time - E (shooter)->stl_shot_time) < 0.200000003f && G->time >= E (shooter)->stl_shot_time)
	{
		return;
	}
	shooter.set (&qfields::stl_shot_time, G->time);
	qc::VR_Stealth_Noise (E (shooter)->origin, r * qbi::cvar_hget (G->cvarh_vr_stealth_noise_guns), shooter, qk::STL_N_GUN);
}

// vr_stealth.qc:2070
void VR_Stealth_PropNoise (Ent prop, float volume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_PropNoise);
	if (G->time < 4.0f)
	{
		// (a new map's props settling)
		return;
	}
	qc::VR_Stealth_Noise (E (prop)->origin,
	                      qbi::cvar_hget (G->cvarh_vr_stealth_noise_props) * qbi::min_ (volume, 1.5f),
	                      prop,
	                      qk::STL_N_PROP);
}

// vr_stealth.qc:2081
void VR_Stealth_Blast (glm::vec3 org, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Blast);
	qc::VR_Stealth_Noise (org,
	                      qbi::max_ (800.0f, damage * 8.0f) * qbi::cvar_hget (G->cvarh_vr_stealth_noise_blasts),
	                      G->world,
	                      qk::STL_N_BLAST);
}

// vr_stealth.qc:2089
void VR_Stealth_GrazeNow (glm::vec3 from, glm::vec3 to, Ent shooter, Ent hit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_GrazeNow);
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	float g_ = qbi::cvar_hget (G->cvarh_vr_stealth_graze);
	float t0 = g_ <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (shooter)->classname, qstr::player));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_Stealth_On ());
	}
	if (t0 || QF (t1))
	{
		return;
	}
	float len = qbi::vlen (to - from);
	if (len < 1.0f)
	{
		return;
	}
	glm::vec3 dir = (to - from) * (1.0f / len);
	int e = qc::VR_Stealth_Gather ((from + to) * 0.5f, ((len * 0.5f) + g_) + 64.0f).ofs ();
	while (frame.turn () && e)
	{
		t0 = e == hit.ofs ();
		if (!QI (t0))
		{
			t1 = QI (E (e)->enemy != G->world);
		}
		if (t0 || QF (t1))
		{
		}
		else
		{
			glm::vec3 c = (E (e)->absmin + E (e)->absmax) * 0.5f;
			float t = qdot (c - from, dir);
			t1 = QI (t > len);
			t0 = (t < 0.0f) || QF (t1);
			if (!QI (t0))
			{
				t1 = QI ((qbi::vlen (c - (from + (dir * t))) - (E (e)->size.x * 0.5f)) > g_);
			}
			if (t0 || QF (t1))
			{
			}
			else
			{
				qc::VR_Stealth_Alert (Ent (e), from, qk::STL_A_GRAZE, 2.0f, 1.0f);
			}
		}
		e = E (e)->stl_next.ofs ();
	}
}

// vr_stealth.qc:2118
void VR_Stealth_Graze (glm::vec3 from, glm::vec3 to, Ent shooter, Ent hit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Graze);
	bi::stealthprofile (1.0f);
	qc::VR_Stealth_GrazeNow (from, to, shooter, hit);
	bi::stealthprofile (0.0f);
}

// vr_stealth.qc:2126
void VR_Stealth_GrazeMissile (Ent mis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_GrazeMissile);
	if (QCPP_SNE (E (E (mis)->owner)->classname, qstr::player) || qveq (E (mis)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) ||
	    (qbi::cvar_hget (G->cvarh_vr_stealth_graze) <= 0.0f) || !qc::VR_Stealth_On ())
	{
		return;
	}
	glm::vec3 v0 = E (mis)->origin;
	glm::vec3 v1 = qbi::normalize (E (mis)->velocity) * 4096.0f;
	bi::traceline (E (mis)->origin, v0 + v1, 0.0f, mis);
	qc::VR_Stealth_Graze (E (mis)->origin, G->trace_endpos, E (mis)->owner, G->trace_ent);
}

// vr_stealth.qc:2140
float VR_Stealth_SneakMult (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_SneakMult);
	if ((!(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) || !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER) ||
	     (E (targ)->health <= 0.0f) || (E (targ)->enemy != G->world) || (E (targ)->stl_state == qk::STL_ALERT)) ||
	    !qc::VR_Stealth_Applies (targ))
	{
		return 1.0f;
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_stealth_sneak));
}

// vr_stealth.qc:2151
void VR_Stealth_Died (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Died);
	if (!QI ((float)((int)E (m)->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	QSETF (m, fld::stl_notice, 166716, (float)((int)E (m)->stl_notice | (int)qk::STL_NOTICE_BODY));
	m.set (&qfields::stl_state, qk::STL_IDLE);
	if ((E (m)->stl_marker != G->world) && QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker))
	{
		bi::remove (E (m)->stl_marker);
	}
	m.set (&qfields::stl_marker, G->world);
}

// vr_stealth.qc:2169
void VR_Stealth_Cry (Ent m, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Cry);
	float r = qbi::cvar_hget (G->cvarh_vr_stealth_share_hear);
	if ((r <= 0.0f) || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER) || QCPP_SNE (E (by)->classname, qstr::player) ||
	    (E (m)->stl_cry_time == G->time) || !qc::VR_Stealth_AppliesAlive (m))
	{
		return;
	}
	m.set (&qfields::stl_cry_time, G->time);
	qc::VR_Stealth_Noise (E (m)->origin + E (m)->view_ofs, r, m, qk::STL_N_VOICE);
}

// vr_stealth.qc:2184
void VR_Stealth_Killed (Ent m, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Killed);
	if (!(float)((int)E (m)->flags & (int)qk::FL_MONSTER) || QCPP_SNE (E (by)->classname, qstr::player) ||
	    (E (m)->enemy == by) || !qc::VR_Stealth_AppliesAlive (m))
	{
		return;
	}
	int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->enemy == m)
		{
			Ent (e).set (&qfields::stl_foe_died, G->time);
		}
		e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
	}
	m.set (&qfields::stl_relay, 0.0f); // QVR hearing: hurt by him: its own senses
	qc::VR_Stealth_ShareLater (m, 1.0f, by);
	qc::VR_Stealth_Cry (m, by);
}

// vr_stealth.qc:2206
float VR_Stealth_BoxNear (glm::vec3 xMin, glm::vec3 xMax, Ent e, float xGrow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_BoxNear);
	return (xMin.x <= (E (e)->absmax.x + xGrow)) && (xMax.x >= (E (e)->absmin.x - xGrow)) &&
	       (xMin.y <= (E (e)->absmax.y + xGrow)) && (xMax.y >= (E (e)->absmin.y - xGrow)) &&
	       (xMin.z <= (E (e)->absmax.z + xGrow)) && (xMax.z >= (E (e)->absmin.z - xGrow));
}

// vr_stealth.qc:2213
void VR_Stealth_Contact ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Contact);
	const Ent self = game::self ();
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	int h1 = self->mainhand_held.ofs ();
	int h2 = self->offhand_held.ofs ();
	int e = qc::VR_Stealth_Gather (self->origin, 160.0f).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (E (e)->enemy != G->world);
		if (!t0)
		{
			t1 = !qc::VR_Stealth_Applies (Ent (e));
		}
		if (QF (t0) || t1)
		{
		}
		else
		{
			t0 = QI (qc::VR_Stealth_BoxNear (self->absmin, self->absmax, Ent (e), 4.0f));
			t1 = (QF (t0) != 0.0f) || (qvne (self->handpos, glm::vec3 (0.0f, 0.0f, 0.0f)) &&
			                           qc::VR_Stealth_BoxNear (self->handpos, self->handpos, Ent (e), 4.0f));
			t0 = QI (QF (t0) || t1);
			if (!t0)
			{
				t1 = qvne (self->offhandpos, glm::vec3 (0.0f, 0.0f, 0.0f)) &&
				     qc::VR_Stealth_BoxNear (self->offhandpos, self->offhandpos, Ent (e), 4.0f);
			}
			t0 = QI (QF (t0) || t1);
			if (!t0)
			{
				t1 = h1 != G->world.ofs () && qc::VR_Stealth_BoxNear (E (h1)->absmin, E (h1)->absmax, Ent (e), 2.0f);
			}
			t0 = QI (QF (t0) || t1);
			if (!t0)
			{
				t1 = h2 != G->world.ofs () && qc::VR_Stealth_BoxNear (E (h2)->absmin, E (h2)->absmax, Ent (e), 2.0f);
			}
			float touch = QF (t0) || t1;
			if (touch != 0.0f)
			{
				qc::VR_Stealth_Log (Ent (e), qstr::touched);
				qc::VR_Stealth_Spot (Ent (e), G->self);
			}
		}
		e = E (e)->stl_next.ofs ();
	}
}

// vr_stealth.qc:2236
void VR_Stealth_PlayerFrameNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_PlayerFrameNow);
	const Ent self = game::self ();
	if (!qc::VR_Stealth_On () || self->health <= 0.0f)
	{
		self.set (&qfields::stl_hud, -1.0f);
		return;
	}
	if (qvne (self->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		float eye = self->headpos.z - self->absmin.z;
		self.set (&qfields::stl_stand_eye,
		          eye > self->stl_stand_eye ? eye : qbi::max_ (eye, self->stl_stand_eye - (G->frametime * 0.5f)));
	}
	// if(VRHasBit(self.vrbits0, QVR_VRBITS0_OFFHAND_CLIMBING) || VRHasBit(self.vrbits0, QVR_VRBITS0_MAINHAND_CLIMBING))
	if (!(!(float)((int)self->vrbits0 & (int)32768.0f)) || !(!(float)((int)self->vrbits0 & (int)65536.0f)))
	{
		self.set (&qfields::stl_climb_time, G->time);
	}
	glm::vec3 v = self->velocity;
	v.z = 0.0f;
	float t0 = (float)((int)self->flags & (int)qk::FL_ONGROUND);
	float t3 = t0 != 0.0f;
	if (QI (t3))
	{
		t3 = qbi::vlen (v);
		t3 = t3 > qbi::cvar_hget (G->cvarh_vr_stealth_run_speed);
	}
	if ((t0 && t3 && ((G->time - self->stl_climb_time) > 0.5f) && (G->time >= self->stl_step_time)) &&
	    !(float)((int)self->flags & (int)qk::FL_NOTARGET))
	{
		self.set (&qfields::stl_step_time, G->time + 0.25f);
		qc::VR_Stealth_Noise (self->origin, qbi::cvar_hget (G->cvarh_vr_stealth_noise_run), G->self, qk::STL_N_STEP);
	}
	if (qbi::cvar_hget (G->cvarh_vr_stealth_contact) != 0.0f)
	{
		qc::VR_Stealth_Contact ();
	}
	t0 = qc::VR_Stealth_LightShare (qc::VR_Stealth_LightOf (G->self));
	self.set (&qfields::stl_vis, t0 * qc::VR_Stealth_CrouchShare (G->self));
	float ago = G->time - self->stl_loud_time;
	float loud = (ago >= 0.0f) && (ago < 1.5f) ? qbi::min_ (1.0f, self->stl_loud / 1200.0f) * (1.0f - (ago / 1.5f)) : 0.0f;
	self.set (&qfields::stl_hud, qbi::rint (self->stl_vis * 100.0f) + (1000.0f * qbi::rint (loud * 100.0f)));
}

// vr_stealth.qc:2270
void VR_Stealth_PlayerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_PlayerFrame);
	bi::stealthprofile (1.0f);
	qc::VR_Stealth_PlayerFrameNow ();
	bi::stealthprofile (0.0f);
}

// vr_stealth.qc:2279
void VR_Stealth_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Frame);
	float on;
	int e, last, p;
	bi::stealthprofile (-1.0f);
	on = qc::VR_Stealth_On ();
	if ((!on) && G->stl_was_on)
	{
		e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			qc::VR_Stealth_Reset (Ent (e));
			e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
		}
	}
	G->stl_was_on = on;
	last = G->world.ofs ();
	G->stl_players = G->world;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		Ent (p).set (&qfields::stl_pnext, G->world);
		if (last)
		{
			Ent (last).set (&qfields::stl_pnext, Ent (p));
		}
		else
		{
			G->stl_players = Ent (p);
		}
		last = p;
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
#ifdef QVR_TESTS
	qc::VR_Stealth_TestFrame ();
#endif
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
