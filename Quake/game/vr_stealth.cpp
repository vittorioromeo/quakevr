// vr_stealth.cpp -- the game code of QuakeC's vr_stealth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	float t0;
	// return cvar_hget(cvarh_vr_ai_enhanced) && !deathmatch;
	t0 = qbi::cvar_hget (G->cvarh_vr_ai_enhanced);
	return t0 && (!G->deathmatch);
}

// vr_stealth.qc:23
void VR_Stealth_Line (glm::vec3 a, glm::vec3 b, float nomonsters, Ent ig)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Line);
	float t0;
	// if(cvar_hget(cvarh_vr_stealth_seethrough) && VR_Stealth_On())
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_seethrough);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Stealth_On ();
	}
	if (t0 && F (OFS_RETURN))
	{
		// traceseethrough(a, b, nomonsters, ig);
		bi::traceseethrough (a, b, nomonsters, ig);
		// return;
		return;
	}
	// traceline(a, b, nomonsters, ig);
	bi::traceline (a, b, nomonsters, ig);
	// };
}

// vr_stealth.qc:33
void VR_Stealth_Log (Ent m, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Log);
	bool t0;
	// if(cvar_hget(cvarh_vr_stealth_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f;
	if (t0)
	{
		// bprint(sprintf("stealth: %.2f %s at %v: %s\n", time, m.classname, m.origin, s));
		bi::bprint (bi::sprintf (qstr::stealth_2f_s_at_v_s, G->time, E (m)->classname.bits (), E (m)->origin, s));
	}
	// };
}

// vr_stealth.qc:42
void VR_Stealth_ClassOf (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ClassOf);
	float t1;
	int t2 = I (80711); // (read before written on a path: the VM's slot)
	int t3 = I (80712); // (read before written on a path: the VM's slot)
	int c, t0;
	// string c = m.classname;
	c = E (m)->classname.id ();
	// m.stl_class = 1;
	m.set (&qfields::stl_class, 1.0f);
	// m.stl_hear = 1;
	m.set (&qfields::stl_hear, 1.0f);
	// m.stl_sight = 1;
	m.set (&qfields::stl_sight, 1.0f);
	// m.stl_ad = VR_AD_StealthKind(m); // AD support: AD's monsters run AD's AI (its thinks and path: vr_ad_stealth.qc)
	m.set (&qfields::stl_ad, qc::VR_AD_StealthKind (m));
	// if((m.flags & (FL_FLY | FL_SWIM)) || m.stl_ad < 0 || (!m.stl_ad && (!m.th_stand || !m.th_walk)) ||
	t0 = QI ((float)((int)E (m)->flags & (int)3.0f));
	t1 = QF (t0) != 0.0f;
	if (!QI (t1))
	{
		t1 = E (m)->stl_ad < 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = !E (m)->stl_ad;
		if (QI (t1))
		{
			t2 = QI (!(E (m)->th_stand));
			if (!t2)
			{
				t3 = QI (!(E (m)->th_walk));
			}
			t2 = QI (QF (t2) || QF (t3));
		}
		t1 = t1 && QF (t2);
	}
	t0 = QI (QF (t0) || t1);
	// c == "monster_boss" || c == "monster_boss_final" ||
	t0 = QI (QF (t0) || QCPP_SEQ (c, qstr::monster_boss));
	t0 = QI (QF (t0) || QCPP_SEQ (c, qstr::monster_boss_final));
	// c == "monster_oldone" || c == "monster_oldone_new" || substring(c, 0, 13) == "monster_shub_" ||
	t0 = QI (QF (t0) || QCPP_SEQ (c, qstr::monster_oldone));
	t1 = QCPP_SEQ (c, qstr::monster_oldone_new);
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ (bi::substring (Str (c), 0.0f, 13.0f).id (), qstr::monster_shub);
	}
	t0 = QI (QF (t0) || t1);
	// c == "monster_dragon" || c == "monster_lava_man" || c == "monster_armagon" || c == "monster_super_shambler" ||
	t0 = QI (QF (t0) || QCPP_SEQ (c, qstr::monster_dragon));
	t0 = QI (QF (t0) || QCPP_SEQ (c, qstr::monster_lava_man));
	t0 = QI (QF (t0) || QCPP_SEQ (c, qstr::monster_armagon));
	t0 = QI (QF (t0) || QCPP_SEQ (c, qstr::monster_super_shambler));
	// c == "monster_d1boss" || c == "monster_d2boss") // (Dwell's bosses: DWELL.md P2b)
	t0 = QI (QF (t0) || QCPP_SEQ (c, qstr::monster_d1boss));
	if (QF (t0) || QCPP_SEQ (c, qstr::monster_d2boss))
	{
		// m.stl_class = -1;
		m.set (&qfields::stl_class, -1.0f);
		// return;
		return;
	}
	// if(c == "monster_dog" || c == "monster_demodog")
	if (QCPP_SEQ (c, qstr::monster_dog) || QCPP_SEQ (c, qstr::monster_demodog))
	{
		// m.stl_hear = 1.6;
		m.set (&qfields::stl_hear, 1.60000002f);
		// };
		return;
	}
	// else if(c == "monster_zombie" || c == "monster_mummy" || (m.vr_ad_mon & VR_ADM_ZOMBIE)) // (AD support: AD's zombies)
	t1 = QCPP_SEQ (c, qstr::monster_mummy);
	t0 = QI (QCPP_SEQ (c, qstr::monster_zombie) || t1);
	if (!t0)
	{
		t1 = (float)((int)E (m)->vr_ad_mon & (int)G->FL_CLIENT_);
	}
	if (QF (t0) || t1)
	{
		// m.stl_hear = 0.4;
		m.set (&qfields::stl_hear, 0.400000006f);
		// m.stl_sight = 0.6;
		m.set (&qfields::stl_sight, 0.600000024f);
		// };
		return;
	}
	// else if(c == "monster_demon1" || c == "monster_shambler")
	if (QCPP_SEQ (c, qstr::monster_demon1) || QCPP_SEQ (c, qstr::monster_shambler))
	{
		// m.stl_hear = 1.4;
		m.set (&qfields::stl_hear, 1.39999998f);
		// };
		return;
	}
	// else if(c == "monster_kamikaze") // (Dwell's: a screaming runner, all ears, half blind; DWELL.md P2b)
	if (QCPP_SEQ (c, qstr::monster_kamikaze))
	{
		// m.stl_hear = 1.2;
		m.set (&qfields::stl_hear, 1.20000005f);
		// m.stl_sight = 0.8;
		m.set (&qfields::stl_sight, 0.800000012f);
		// };
		return;
	}
	// else if(c == "monster_ogre" || c == "monster_brute") // (Dwell's Brute: the ogre's slow senses)
	if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_brute))
	{
		// m.stl_hear = 0.8;
		m.set (&qfields::stl_hear, 0.800000012f);
		// m.stl_sight = 0.9;
		m.set (&qfields::stl_sight, 0.899999976f);
	}
	// };
}

// vr_stealth.qc:83
float VR_Stealth_Applies (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Applies);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_Stealth_On() || m.health <= 0 || m.charmed || m.takedamage == DAMAGE_NO || m.solid == SOLID_NOT || m.vr_oblivious ||
	t0 = !qc::VR_Stealth_On () || E (m)->health <= 0.0f;
	t1 = E (m)->charmed;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (m)->takedamage == G->cVR_OffHand;
	}
	t0 = (t0 || t1) || E (m)->solid == G->cVR_OffHand;
	t0 = t0 || E (m)->vr_oblivious;
	// m.vr_knockdown)
	if (t0 || E (m)->vr_knockdown)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!m.stl_class)
	if (!QI (E (m)->stl_class))
	{
		// VR_Stealth_ClassOf(m);
		qc::VR_Stealth_ClassOf (m);
	}
	// if(m.stl_ad > 0 && VR_AD_StealthPassive(m))
	if (E (m)->stl_ad > 0.0f && qc::VR_AD_StealthPassive (m))
	{
		// return FALSE; // (AD support: AD's passive mode: it ignores him until a fight starts, as AD's)
		return 0.0f;
	}
	// return m.stl_class > 0;
	return E (m)->stl_class > 0.0f;
}

// vr_stealth.qc:107
float VR_Stealth_AppliesAlive (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_AppliesAlive);
	float h, applies;
	// float h = m.health;
	h = E (m)->health;
	// m.health = max(1, h);
	m.set (&qfields::health, qbi::max_ (1.0f, h));
	// float applies = VR_Stealth_Applies(m);
	applies = qc::VR_Stealth_Applies (m);
	// m.health = h;
	m.set (&qfields::health, h);
	// return applies;
	return applies;
}

// vr_stealth.qc:117
float VR_Stealth_AD (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_AD);
	// if(!m.stl_class)
	if (!QI (E (m)->stl_class))
	{
		// VR_Stealth_ClassOf(m);
		qc::VR_Stealth_ClassOf (m);
	}
	// return m.stl_ad > 0;
	return E (m)->stl_ad > 0.0f;
}

// vr_stealth.qc:127
Ent VR_Stealth_Path (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Path);
	float t0;
	int ternary;
	// return VR_Stealth_AD(m) ? VR_AD_StealthPath(m) : m.movetarget;
	t0 = qc::VR_Stealth_AD (m) != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_AD_StealthPath (m).bits ();
		ternary = QI (t0);
		return Ent (ternary);
	}
	ternary = E (m)->movetarget.ofs ();
	return Ent (ternary);
}

// vr_stealth.qc:132
void VR_Stealth_SetPath (Ent m, Ent xPath)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_SetPath);
	float t0;
	// if(VR_Stealth_AD(m))
	t0 = qc::VR_Stealth_AD (m) != 0.0f;
	if (QI (t0))
	{
		// VR_AD_StealthSetPath(m, xPath);
		qc::VR_AD_StealthSetPath (m, xPath);
		// return;
		return;
	}
	// m.movetarget = xPath;
	m.set (&qfields::movetarget, xPath);
	// };
}

// vr_stealth.qc:142
float VR_Stealth_Walks (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Walks);
	float t0;
	int ternary;
	// return VR_Stealth_AD(m) ? m.stl_ad == 1 : m.th_walk != m.th_stand;
	t0 = qc::VR_Stealth_AD (m) != 0.0f;
	if (QI (t0))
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
	bool t0;
	// if(VR_Stealth_AD(self))
	t0 = qc::VR_Stealth_AD (self) != 0.0f;
	if (t0)
	{
		// VR_AD_StealthFound();
		qc::VR_AD_StealthFound ();
		// return;
		return;
	}
	// FoundTarget();
	qc::FoundTarget (self);
	// };
}

bool VR_Stealth_Waking (Ent self)
{
	QCPP_VM ();
	return self && self->think == G->VR_Stealth_Found;
}

// vr_stealth.qc:159
float VR_Stealth_MeterOn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_MeterOn);
	float t0;
	// return cvar_hget(cvarh_vr_stealth_meter) && VR_Stealth_Applies(self);
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_meter);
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
	bool t0;
	// return cvar_hget(cvarh_vr_stealth_senses) ? m.stl_hear : 1;
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_senses) != 0.0f;
	if (t0)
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
	float t0;
	// return (m.spawnflags & 1) && cvar_hget(cvarh_vr_stealth_ambush_deaf);
	t0 = (float)((int)E (m)->spawnflags & (int)1.0f);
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
	float og, t0;
	int os;
	// entity os = self;
	os = G->self.ofs ();
	// float og = stl_anim_guard;
	og = G->stl_anim_guard;
	// self = m;
	G->self = m;
	// stl_anim_guard = TRUE;
	G->stl_anim_guard = G->TRUE_;
	// if(VR_Stealth_AD(self))
	t0 = qc::VR_Stealth_AD (G->self) != 0.0f;
	if (QI (t0))
	{
		// VR_AD_StealthAnim(xWalking);
		qc::VR_AD_StealthAnim (xWalking);
		// else if(xWalking)
	}
	else if (xWalking != 0.0f)
	{
		// self.th_walk();
		QCALLD (E (G->self)->th_walk);
		// else
		// self.pausetime = 99999999;
	}
	else
	{
		game::self ().set (&qfields::pausetime, 100000000.0f);
		// self.th_stand();
		QCALLD (E (G->self)->th_stand);
		// stl_anim_guard = og;
	}
	G->stl_anim_guard = og;
	// self = os;
	G->self = Ent (os);
	// };
}

// vr_stealth.qc:208
float VR_Stealth_Via (float xGate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Via);
	float face, t0;
	// if(xGate <= 0)
	if (xGate <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// if(portal_ai_gateinfo(xGate, 1) & 4)
	t0 = (float)((int)bi::portal_ai_gateinfo (xGate, 1.0f) & (int)4.0f);
	if (t0 != 0.0f)
	{
		// float face = portal_ai_gateinfo(xGate, 2);
		face = bi::portal_ai_gateinfo (xGate, 2.0f);
		// if(face > 0)
		if (face > 0.0f)
		{
			// return face;
			return face;
		}
		// return -xGate;
	}
	return 0.0f - xGate;
}

// vr_stealth.qc:227
glm::vec3 VR_Stealth_WayTo (glm::vec3 point, float xVia)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_WayTo);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	glm::vec3 mid, n, ternary;
	bool t0;
	// if(!xVia || !(portal_ai_gateinfo(fabs(xVia), 1) & 1))
	t0 = !xVia;
	if (!t0)
	{
		t1 = (float)((int)bi::portal_ai_gateinfo (qbi::fabs (xVia), 1.0f) & (int)1.0f);
		t1 = !t1;
	}
	if (t0 || t1)
	{
		// return point;
		return point;
	}
	// vector mid = portal_ai_gate(fabs(xVia), 0, VEC_ORIGIN);
	mid = bi::portal_ai_gate (qbi::fabs (xVia), 0.0f, G->VEC_ORIGIN_);
	// vector n = portal_ai_gate(fabs(xVia), 1, VEC_ORIGIN);
	n = bi::portal_ai_gate (qbi::fabs (xVia), 1.0f, G->VEC_ORIGIN_);
	// return xVia > 0 ? mid - n * 48 : mid + n * 48;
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
	float via, t0;
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int k;
	glm::vec3 v0;
	// entity k = m.stl_marker;
	k = E (m)->stl_marker.ofs ();
	// if(k == world || k.owner != m || k.classname != "stl_marker" || !VR_Stealth_On())
	t0 = k == G->world.ofs ();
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
		// return 0;
		return 0.0f;
	}
	// float via = m.stl_lost_via;
	via = E (m)->stl_lost_via;
	// if(m.stl_state == STL_ALERT && m.stl_phase == STL_WALK)
	t0 = E (m)->stl_state == G->TRUE_;
	if (QI (t0))
	{
		t1 = QI (E (m)->stl_phase == G->VR_ATT_DAGGER_);
	}
	if (t0 && QF (t1))
	{
		// via = m.stl_via;
		via = E (m)->stl_via;
		// else if(m.stl_state == STL_ALERT && m.stl_phase == STL_RETURN)
	}
	else
	{
		t0 = E (m)->stl_state == G->TRUE_;
		if (QI (t0))
		{
			t1 = QI (E (m)->stl_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		if (t0 && QF (t1))
		{
			// via = m.stl_post_via;
			via = E (m)->stl_post_via;
		}
		// if(via <= 0 || vlen(k.origin - VR_Stealth_WayTo(k.origin, via)) > 1)
	}
	t0 = via <= 0.0f;
	if (!QI (t0))
	{
		v0 = E (k)->origin;
		t1 = QI (qbi::vlen (v0 - qc::VR_Stealth_WayTo (E (k)->origin, via)) > 1.0f);
	}
	if (t0 || QF (t1))
	{
		// return 0;
		return 0.0f;
	}
	// return via;
	return via;
}

// vr_stealth.qc:268
float VR_Stealth_TrailNav (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailNav);
	float t2 = F (80711); // (read before written on a path: the VM's slot)
	float t0;
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int k;
	// entity k = m.stl_marker;
	k = E (m)->stl_marker.ofs ();
	// if(k == world || k.owner != m || k.classname != "stl_marker" || !VR_Stealth_On())
	t0 = k == G->world.ofs ();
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
		// return FALSE;
		return 0.0f;
	}
	// if(m.stl_state == STL_ALERT && m.enemy == world)
	t0 = E (m)->stl_state == G->TRUE_;
	if (QI (t0))
	{
		t1 = QI (E (m)->enemy == G->world);
	}
	if (t0 && QF (t1))
	{
		// return cvar_hget(cvarh_vr_nav_alert) &&
		t0 = qbi::cvar_hget (G->cvarh_vr_nav_alert);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			// (m.stl_phase == STL_WALK || m.stl_phase == STL_RETURN || m.stl_phase == STL_SEARCH);
			t1 = QI (E (m)->stl_phase == G->VR_ATT_DAGGER_);
			if (!t1)
			{
				t2 = E (m)->stl_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			t1 = QI (QF (t1) || t2);
			if (!t1)
			{
				t2 = E (m)->stl_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			t1 = QI (QF (t1) || t2);
		}
		return t0 && QF (t1);
	}
	// return cvar_hget(cvarh_vr_nav_trail) && m.stl_trail > 0 && m.enemy != world;
	t0 = qbi::cvar_hget (G->cvarh_vr_nav_trail);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (E (m)->stl_trail > 0.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (m)->enemy != G->world);
	}
	return t0 && QF (t1);
}

// vr_stealth.qc:285
float VR_Stealth_GateSight (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_GateSight);
	float t0;
	// return cvar_hget(cvarh_vr_stealth_gates) && VR_Stealth_MeterOn();
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_gates);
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
	float c, s;
	glm::vec3 d, r;
	// float c = cos(xYaw * (3.14159265 / 180));
	c = qbi::cos (xYaw * 0.0174532924f);
	// float s = sin(xYaw * (3.14159265 / 180));
	s = qbi::sin (xYaw * 0.0174532924f);
	// vector d = p - xFrom;
	d = p - xFrom;
	// r_x = d_x * c - d_y * s;
	r.x = (d.x * c) - (d.y * s);
	// r_y = d_x * s + d_y * c;
	r.y = (d.x * s) + (d.y * c);
	// r_z = d_z;
	r.z = d.z;
	// return xTo + r;
	return xTo + r;
}

// vr_stealth.qc:305
float VR_Stealth_ViaAfter (float xVia, float xFace, float xBack)
{
	const FnFrame frame (fnum::VR_Stealth_ViaAfter);
	// if(xVia > 0 && xVia == xFace)
	if ((xVia > 0.0f) && (xVia == xFace))
	{
		// return 0;
		return 0.0f;
	}
	// return xBack;
	return xBack;
}

// vr_stealth.qc:315
void VR_Stealth_Crossed (Ent m, glm::vec3 xFrom, float xYaw, float xFace, float xBack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Crossed);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 to;
	// if(!(m.flags & FL_MONSTER) || !VR_Stealth_On())
	t0 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	if (!QI (t0))
	{
		t1 = !qc::VR_Stealth_On ();
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// vector to = m.origin;
	to = E (m)->origin;
	// m.stl_point = VR_Stealth_Carried(m.stl_point, xFrom, to, xYaw);
	m.set (&qfields::stl_point, qc::VR_Stealth_Carried (E (m)->stl_point, xFrom, to, xYaw));
	// m.stl_via = VR_Stealth_ViaAfter(m.stl_via, xFace, xBack);
	m.set (&qfields::stl_via, qc::VR_Stealth_ViaAfter (E (m)->stl_via, xFace, xBack));
	// m.stl_post = VR_Stealth_Carried(m.stl_post, xFrom, to, xYaw);
	m.set (&qfields::stl_post, qc::VR_Stealth_Carried (E (m)->stl_post, xFrom, to, xYaw));
	// m.stl_post_via = VR_Stealth_ViaAfter(m.stl_post_via, xFace, xBack);
	m.set (&qfields::stl_post_via, qc::VR_Stealth_ViaAfter (E (m)->stl_post_via, xFace, xBack));
	// m.stl_post_yaw = anglemod(m.stl_post_yaw + xYaw);
	m.set (&qfields::stl_post_yaw, bi::anglemod (E (m)->stl_post_yaw + xYaw));
	// m.stl_lost_at = VR_Stealth_Carried(m.stl_lost_at, xFrom, to, xYaw);
	m.set (&qfields::stl_lost_at, qc::VR_Stealth_Carried (E (m)->stl_lost_at, xFrom, to, xYaw));
	// m.stl_lost_via = VR_Stealth_ViaAfter(m.stl_lost_via, xFace, xBack);
	m.set (&qfields::stl_lost_via, qc::VR_Stealth_ViaAfter (E (m)->stl_lost_via, xFace, xBack));
	// m.stl_walk_from = VR_Stealth_Carried(m.stl_walk_from, xFrom, to, xYaw);
	QSETV (OFS_RETURN, qc::VR_Stealth_Carried (E (m)->stl_walk_from, xFrom, to, xYaw));
	m.set (&qfields::stl_walk_from, QV (OFS_RETURN));
	// if(m.stl_marker.owner == m && m.stl_marker.classname == "stl_marker")
	if (E (E (m)->stl_marker)->owner == m && QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker))
	{
		// if(m.stl_state == STL_ALERT && m.stl_phase == STL_WALK)
		if (E (m)->stl_state == G->TRUE_ && E (m)->stl_phase == G->VR_ATT_DAGGER_)
		{
			// setorigin(m.stl_marker, VR_Stealth_WayTo(m.stl_point, m.stl_via));
			QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (E (m)->stl_point, E (m)->stl_via));
			bi::setorigin (E (m)->stl_marker, QV (OFS_RETURN));
			// else if(m.stl_state == STL_ALERT && m.stl_phase == STL_RETURN)
		}
		else
		{
			if (E (m)->stl_state == G->TRUE_ && E (m)->stl_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				// setorigin(m.stl_marker, VR_Stealth_WayTo(m.stl_post, m.stl_post_via));
				QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (E (m)->stl_post, E (m)->stl_post_via));
				bi::setorigin (E (m)->stl_marker, QV (OFS_RETURN));
				// else if(m.stl_trail_gate == world) // (through his teleporter: the marker is where he came out, a fixed spot)
			}
			else if (E (m)->stl_trail_gate == G->world)
			{
				// setorigin(m.stl_marker, VR_Stealth_Carried(m.stl_marker.origin, xFrom, to, xYaw));
				QSETV (OFS_RETURN, qc::VR_Stealth_Carried (E (E (m)->stl_marker)->origin, xFrom, to, xYaw));
				bi::setorigin (E (m)->stl_marker, QV (OFS_RETURN));
			}
			// if(cvar_hget(cvarh_vr_stealth_debug))
		}
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f;
	if (QI (t0))
	{
		// m.stl_via, m.stl_post_via));
		bi::sprintf (qstr::through_gate_g_back_g_point, xFace, xBack, E (m)->stl_point, E (m)->stl_via, E (m)->stl_post_via);
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
	// };
}

// vr_stealth.qc:354
void VR_Stealth_ChaseGate (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ChaseGate);
	float via, t0;
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int goal;
	// float via = VR_Stealth_Via(self.vr_ai_gate);
	via = qc::VR_Stealth_Via (self->vr_ai_gate);
	// if(via <= 0 && self.stl_trail_gate != world && self.goalentity == self.stl_marker && VR_Stealth_TrailNav(self))
	t0 = via <= 0.0f;
	if (QI (t0))
	{
		t1 = QI (self->stl_trail_gate != G->world);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (self->goalentity == self->stl_marker);
	}
	if ((t0 && QF (t1)) && qc::VR_Stealth_TrailNav (self))
	{
		// VR_AI_MoveToGoal(dist); // (on along his trail through the teleporter he is seen through: VR_Stealth_LoseNow)
		qc::VR_AI_MoveToGoal (self, dist);
		// return;
		return;
	}
	// if(via > 0 && VR_NAV_Step(dist))
	t0 = via > 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_NAV_Step (self, dist);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return;
		return;
	}
	// if(via <= 0)
	if (via <= 0.0f)
	{
		// self.ideal_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		self.set (&qfields::ideal_yaw, bi::vectoyaw (QV (OFS_RETURN) - self->origin));
		// ChangeYaw();
		bi::ChangeYaw ();
		// return;
		return;
	}
	// entity goal = self.goalentity;
	goal = self->goalentity.ofs ();
	// self.goalentity = VR_Stealth_MarkerAt(self, VR_Stealth_WayTo(VEC_ORIGIN, via));
	QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (G->VEC_ORIGIN_, via));
	I (OFS_RETURN) = qc::VR_Stealth_MarkerAt (self, QV (OFS_RETURN)).ofs ();
	self.set (&qfields::goalentity, Ent (I (OFS_RETURN)));
	// movetogoal(dist);
	bi::movetogoal (dist);
	// self.goalentity = goal;
	self.set (&qfields::goalentity, Ent (goal));
	// };
}

// vr_stealth.qc:382
void VR_Stealth_MarkerThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_MarkerThink);
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.owner.stl_marker != self || self.owner.health <= 0)
	t0 = QI (E (self->owner)->stl_marker != self);
	if (!t0)
	{
		t1 = QI (E (self->owner)->health <= 0.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.nextthink = time + 5;
	self.set (&qfields::nextthink, G->time + 5.0f);
	// };
}

// vr_stealth.qc:392
Ent VR_Stealth_MarkerAt (Ent m, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_MarkerAt);
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int t0;
	// if(m.stl_marker == world || m.stl_marker.classname != "stl_marker")
	t0 = QI (E (m)->stl_marker == G->world);
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (E (m)->stl_marker)->classname, qstr::stl_marker));
	}
	if (QF (t0) || QF (t1))
	{
		// m.stl_marker = spawn();
		m.set (&qfields::stl_marker, bi::spawn ());
		// m.stl_marker.classname = "stl_marker";
		E (m)->stl_marker.set (&qfields::classname, qstr::stl_marker);
		// m.stl_marker.owner = m;
		E (m)->stl_marker.set (&qfields::owner, m);
		// m.stl_marker.think = VR_Stealth_MarkerThink;
		E (m)->stl_marker.set (&qfields::think, G->VR_Stealth_MarkerThink);
		// m.stl_marker.nextthink = time + 5;
		E (m)->stl_marker.set (&qfields::nextthink, G->time + 5.0f);
	}
	// setorigin(m.stl_marker, navshaftclear(m, at)); // (never in a raised lift's shaft: at its edge, vr_navshaft.cpp)
	bi::navshaftclear (m, at);
	bi::setorigin (E (m)->stl_marker, QV (OFS_RETURN));
	// return m.stl_marker;
	return E (m)->stl_marker;
}

// vr_stealth.qc:406
void VR_Stealth_Phase (Ent m, float xPhase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Phase);
	int t0, t1;
	glm::vec3 ternary;
	// m.stl_phase = xPhase;
	m.set (&qfields::stl_phase, xPhase);
	// m.stl_phase_time = time;
	m.set (&qfields::stl_phase_time, G->time);
	// m.stl_stuck = 0;
	m.set (&qfields::stl_stuck, 0.0f);
	// m.stl_walk_from = m.origin;
	m.set (&qfields::stl_walk_from, E (m)->origin);
	// m.stl_walk_check = time + 1;
	m.set (&qfields::stl_walk_check, G->time + 1.0f);
	// if(xPhase == STL_SEARCH)
	if (xPhase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// m.stl_look_base = m.angles_y;
		m.set (&qfields::stl_look_base, E (m)->angles.y);
		// m.stl_look_time = time + 0.8;
		m.set (&qfields::stl_look_time, G->time + 0.800000012f);
		// m.stl_trail_end = m.origin;
		m.set (&qfields::stl_trail_end, E (m)->origin);
		// m.stl_trail_way = '0 0 0';
		m.set (&qfields::stl_trail_way, glm::vec3 (0.0f, 0.0f, 0.0f));
		// m.stl_trail_look = time + 1.2;
		m.set (&qfields::stl_trail_look, G->time + 1.20000005f);
		// m.stl_scout_walk = 0;
		m.set (&qfields::stl_scout_walk, 0.0f);
		// m.stl_scouted = 0;
		m.set (&qfields::stl_scouted, 0.0f);
		// else if(xPhase == STL_WALK || xPhase == STL_RETURN)
	}
	else if ((xPhase == G->VR_ATT_DAGGER_) || (xPhase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// m.stl_look_time = time + 10 + vlen((xPhase == STL_WALK ? m.stl_point : m.stl_post) - m.origin) / 10;
		t0 = QI (G->time + 10.0f);
		if (xPhase == G->VR_ATT_DAGGER_)
		{
			ternary = E (m)->stl_point;
		}
		else
		{
			ternary = E (m)->stl_post;
		}
		t1 = QI (qbi::vlen (ternary - E (m)->origin) / 10.0f);
		t0 = QI (QF (t0) + QF (t1));
		m.set (&qfields::stl_look_time, QF (t0));
	}
	// if(cvar_hget(cvarh_vr_stealth_debug))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f);
	if (t0)
	{
		// VR_Stealth_Log(m, sprintf("phase %g (stuck %g, walks %g)", xPhase, m.stl_stuck, VR_Stealth_Walks(m)));
		F (OFS_RETURN) = qc::VR_Stealth_Walks (m);
		bi::sprintf (qstr::phase_g_stuck_g_walks_g, xPhase, E (m)->stl_stuck, F (OFS_RETURN));
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
	// };
}

// vr_stealth.qc:437
void VR_Stealth_Reset (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Reset);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	int t0;
	// m.stl_meter = 0;
	m.set (&qfields::stl_meter, 0.0f);
	// m.stl_lit = 0;
	m.set (&qfields::stl_lit, 0.0f);
	// m.stl_settle = 0;
	m.set (&qfields::stl_settle, 0.0f);
	// if(m.stl_state != STL_ALERT)
	if (E (m)->stl_state != G->TRUE_)
	{
		// return;
		return;
	}
	// m.stl_state = STL_IDLE;
	m.set (&qfields::stl_state, 0.0f);
	// m.stl_phase = 0;
	m.set (&qfields::stl_phase, 0.0f);
	// if(m.enemy != world || m.health <= 0)
	t0 = QI (E (m)->enemy != G->world);
	if (!t0)
	{
		t1 = E (m)->health <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// m.goalentity = m.stl_post_goal;
	m.set (&qfields::goalentity, E (m)->stl_post_goal);
	// VR_Stealth_SetPath(m, m.stl_post_goal);
	qc::VR_Stealth_SetPath (m, E (m)->stl_post_goal);
	// VR_Stealth_Anim(m, m.stl_post_walk);
	qc::VR_Stealth_Anim (m, E (m)->stl_post_walk);
	// VR_Stealth_Log(m, "reset (Quake's AI)");
	qc::VR_Stealth_Log (m, qstr::reset_quake_s_ai);
	// };
}

// vr_stealth.qc:459
void VR_Stealth_Finish (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Finish);
	// m.stl_state = STL_IDLE;
	m.set (&qfields::stl_state, 0.0f);
	// m.stl_phase = 0;
	m.set (&qfields::stl_phase, 0.0f);
	// m.stl_wary = time + cvar_hget(cvarh_vr_stealth_sensitive_time);
	m.set (&qfields::stl_wary, G->time + qbi::cvar_hget (G->cvarh_vr_stealth_sensitive_time));
	// m.goalentity = m.stl_post_goal;
	m.set (&qfields::goalentity, E (m)->stl_post_goal);
	// VR_Stealth_SetPath(m, m.stl_post_goal);
	qc::VR_Stealth_SetPath (m, E (m)->stl_post_goal);
	// if(m.stl_post_walk)
	if (E (m)->stl_post_walk != 0.0f)
	{
		// VR_Stealth_Anim(m, TRUE);
		qc::VR_Stealth_Anim (m, G->TRUE_);
		// else
		// m.ideal_yaw = m.stl_post_yaw;
	}
	else
	{
		m.set (&qfields::ideal_yaw, E (m)->stl_post_yaw);
		// m.stl_settle = TRUE;
		m.set (&qfields::stl_settle, G->TRUE_);
		// VR_Stealth_Anim(m, FALSE);
		qc::VR_Stealth_Anim (m, G->cVR_OffHand);
		// VR_Stealth_Log(m, "idle again");
	}
	qc::VR_Stealth_Log (m, qstr::idle_again);
	// };
}

// vr_stealth.qc:479
void VR_Stealth_GoBack (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_GoBack);
	float path, t0, t1;
	glm::vec3 to, way;
	// vector to = m.stl_post - m.origin;
	to = E (m)->stl_post - E (m)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// float path = m.stl_post_walk && (!cvar_hget(cvarh_vr_nav_alert) || vlen(to) < 64);
	t0 = E (m)->stl_post_walk;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_nav_alert) || qbi::vlen (to) < 64.0f;
	}
	path = t0 && t1;
	// if((m.stl_post_via <= 0 && (path || vlen(to) < 32)) || (m.spawnflags & 1) || !VR_Stealth_Walks(m))
	t0 = E (m)->stl_post_via <= 0.0f;
	if (QI (t0))
	{
		t1 = path != 0.0f;
		if (!QI (t1))
		{
			t1 = qbi::vlen (to) < 32.0f;
		}
		t1 = path || t1;
	}
	t0 = t0 && t1;
	if (!QI (t0))
	{
		t1 = (float)((int)E (m)->spawnflags & (int)1.0f);
	}
	if ((t0 || t1) || !qc::VR_Stealth_Walks (m))
	{
		// VR_Stealth_Finish(m);
		qc::VR_Stealth_Finish (m);
		// return;
		return;
	}
	// VR_Stealth_Phase(m, STL_RETURN);
	qc::VR_Stealth_Phase (m, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// vector way = VR_Stealth_WayTo(m.stl_post, m.stl_post_via);
	way = qc::VR_Stealth_WayTo (E (m)->stl_post, E (m)->stl_post_via);
	// m.goalentity = VR_Stealth_MarkerAt(m, way);
	m.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (m, way));
	// m.ideal_yaw = vectoyaw(way - m.origin); // (movetogoal keeps stepping its way while it can)
	m.set (&qfields::ideal_yaw, bi::vectoyaw (way - E (m)->origin));
	// VR_Stealth_Anim(m, TRUE);
	qc::VR_Stealth_Anim (m, G->TRUE_);
	// };
}

// vr_stealth.qc:500
void VR_Stealth_Voice (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Voice);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t2 = F (80711); // (read before written on a path: the VM's slot)
	float t0;
	int c, s;
	// if(VR_Stealth_AD(m))
	t0 = qc::VR_Stealth_AD (m) != 0.0f;
	if (QI (t0))
	{
		// VR_AD_StealthVoice(m); // (AD support: its own idle sound)
		qc::VR_AD_StealthVoice (m);
		// return;
		return;
	}
	// string c = m.classname;
	c = E (m)->classname.id ();
	// string s = "";
	s = qstr::empty.id ();
	// if(c == "monster_army") { s = "soldier/idle.wav"; }
	if (QCPP_SEQ (c, qstr::monster_army))
	{
		s = qstr::soldier_idle_wav.id ();
		// else if(c == "monster_knight") { s = "knight/idle.wav"; }
	}
	else if (QCPP_SEQ (c, qstr::monster_knight))
	{
		s = qstr::knight_idle_wav.id ();
		// else if(c == "monster_ogre") { s = "ogre/ogidle.wav"; }
	}
	else if (QCPP_SEQ (c, qstr::monster_ogre))
	{
		s = qstr::ogre_ogidle_wav.id ();
		// else if(c == "monster_demon1") { s = "demon/idle1.wav"; }
	}
	else if (QCPP_SEQ (c, qstr::monster_demon1))
	{
		s = qstr::demon_idle1_wav.id ();
		// else if(c == "monster_dog") { s = "dog/idle.wav"; }
	}
	else if (QCPP_SEQ (c, qstr::monster_dog))
	{
		s = qstr::dog_idle_wav.id ();
		// else if(c == "monster_shambler") { s = "shambler/sidle.wav"; }
	}
	else if (QCPP_SEQ (c, qstr::monster_shambler))
	{
		s = qstr::shambler_sidle_wav.id ();
		// else if(c == "monster_zombie") { s = "zombie/z_idle.wav"; }
	}
	else if (QCPP_SEQ (c, qstr::monster_zombie))
	{
		s = qstr::zombie_z_idle_wav.id ();
		// else if(c == "monster_gremlin") { s = "grem/idle.wav"; }
	}
	else if (QCPP_SEQ (c, qstr::monster_gremlin))
	{
		s = qstr::grem_idle_wav.id ();
		// else if(c == "monster_scourge") { s = "scourge/idle.wav"; }
	}
	else if (QCPP_SEQ (c, qstr::monster_scourge))
	{
		s = qstr::scourge_idle_wav.id ();
	}
	// if(s != "" && !(!MG_WorldCampaign() && (m.spawnflags & SPAWNFLAG_SF_SILENT_WAKEUP)))
	t0 = QCPP_SNE (s, qstr::empty);
	if (QI (t0))
	{
		t1 = !qc::MG_WorldCampaign ();
		if (QI (t1))
		{
			t2 = (float)((int)E (m)->spawnflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_);
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// sound(m, CHAN_VOICE, s, 0.7, ATTN_NORM);
		qc::sound (m, G->VR_ATT_DAGGER_, Str (s), 0.699999988f, G->TRUE_);
	}
	// };
}

// vr_stealth.qc:530
void VR_Stealth_ShareLater (Ent m, float xHostile, Ent foe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ShareLater);
	int ev;
	// if(cvar_hget(cvarh_vr_stealth_share_near) <= 0 && cvar_hget(cvarh_vr_stealth_share_view) <= 0)
	if (qbi::cvar_hget (G->cvarh_vr_stealth_share_near) <= 0.0f && qbi::cvar_hget (G->cvarh_vr_stealth_share_view) <= 0.0f)
	{
		// return;
		return;
	}
	// entity ev = spawn();
	ev = bi::spawn ().ofs ();
	// ev.classname = "stl_share";
	Ent (ev).set (&qfields::classname, qstr::stl_share);
	// ev.owner = m;
	Ent (ev).set (&qfields::owner, m);
	// ev.cnt = xHostile;
	Ent (ev).set (&qfields::cnt, xHostile);
	// ev.enemy = foe;
	Ent (ev).set (&qfields::enemy, foe);
	// ev.oldenemy = m.enemy; // (a monster killed while it fought another: that one was its foe, no comrade to tell)
	Ent (ev).set (&qfields::oldenemy, E (m)->enemy);
	// ev.lefty = (m.health <= 0);
	Ent (ev).set (&qfields::lefty, E (m)->health <= 0.0f);
	// ev.ltime = time; // (when: VR_Stealth_Killed marks the ones that fought it then, stl_foe_died)
	Ent (ev).set (&qfields::ltime, G->time);
	// setorigin(ev, m.origin);
	bi::setorigin (Ent (ev), E (m)->origin);
	// ev.angles = m.angles;
	Ent (ev).set (&qfields::angles, E (m)->angles);
	// ev.view_ofs = m.view_ofs;
	Ent (ev).set (&qfields::view_ofs, E (m)->view_ofs);
	// ev.think = VR_Stealth_ShareThink;
	Ent (ev).set (&qfields::think, G->VR_Stealth_ShareThink);
	// ev.nextthink = time;
	Ent (ev).set (&qfields::nextthink, G->time);
	// };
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
	// entity m = ev.owner;
	m = E (ev)->owner.ofs ();
	// float xHostile = ev.cnt;
	xHostile = E (ev)->cnt;
	// float dead = ev.lefty;
	dead = E (ev)->lefty;
	// float near = cvar_hget(cvarh_vr_stealth_share_near);
	near_ = qbi::cvar_hget (G->cvarh_vr_stealth_share_near);
	// float view = cvar_hget(cvarh_vr_stealth_share_view);
	view = qbi::cvar_hget (G->cvarh_vr_stealth_share_view);
	// if(!xHostile)
	if (!QI (xHostile))
	{
		// view = view * 0.5;
		view = view * 0.5f;
	}
	// float reach = max(near, view);
	reach = qbi::max_ (near_, view);
	// if(reach <= 0 || (!dead && m.health <= 0) || !VR_Stealth_On())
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
		// return;
		return;
	}
	// QVR hearing: a monster told of him (by an ally's share or seen fighting) passes it on only within the hops
	const float hops = qvr::vr_stealth_share_hops.value;
	if (xHostile && hops > 0.0f && E (m)->stl_relay >= hops)
		return;
	// if(xHostile && ev.enemy.classname != "player")
	t0 = xHostile != 0.0f;
	if (QI (t0))
	{
		t0 = QCPP_SNE (E (E (ev)->enemy)->classname, qstr::player);
	}
	if (xHostile && t0)
	{
		// return;
		return;
	}
	// if(!xHostile && (dead || m.stl_state != STL_ALERT))
	t0 = !xHostile;
	if (QI (t0))
	{
		t1 = dead != 0.0f;
		if (!QI (t1))
		{
			t1 = E (m)->stl_state != G->TRUE_;
		}
		t1 = dead || t1;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// entity os = self;
	os = G->self.ofs ();
	// vector org = dead ? ev.origin : m.origin;
	if (dead != 0.0f)
	{
		ternary = E (ev)->origin;
	}
	else
	{
		ternary = E (m)->origin;
	}
	org = ternary;
	// vector eye = org + ev.view_ofs;
	eye = org + E (ev)->view_ofs;
	// for(entity e = findradius(org, reach); e; e = e.chain)
	RadiusList inRange (org, reach);
	e = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e == m || (dead && (e == ev.oldenemy || e.stl_foe_died == ev.ltime)) || !(e.flags & FL_MONSTER) ||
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
			t1 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			// e.health <= 0 || e.enemy != world ||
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
			// !VR_Stealth_Applies(e) ||
			t1 = !qc::VR_Stealth_Applies (Ent (e));
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			// VR_Stealth_Ambusher(e) || (!xHostile && e.stl_state == STL_ALERT))
			F (OFS_RETURN) = qc::VR_Stealth_Ambusher (Ent (e));
		}
		t0 = t0 || F (OFS_RETURN);
		if (!QI (t0))
		{
			t1 = !xHostile;
			if (QI (t1))
			{
				t2 = E (e)->stl_state == G->TRUE_;
			}
			t1 = t1 && t2;
		}
		if (t0 || t1)
		{
			// continue;
			// VR_Stealth_Line(eye, e.origin + e.view_ofs, TRUE, m);
		}
		else
		{
			qc::VR_Stealth_Line (eye, E (e)->origin + E (e)->view_ofs, G->TRUE_, Ent (m));
			// if(trace_fraction < 1)
			if (G->trace_fraction < 1.0f)
			{
				// continue;
				// float d = vlen(e.origin - org);
			}
			else
			{
				d = qbi::vlen (E (e)->origin - org);
				// if(d > near)
				if (d > near_)
				{
					// self = e;
					G->self = Ent (e);
					// float sees = d <= view && infront(dead ? ev : m);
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
					// self = os;
					G->self = Ent (os);
					// if(!sees)
					if (!QI (sees))
					{
						// continue;
						goto s163462;
					}
					// if(xHostile)
				}
				if (xHostile != 0.0f)
				{
					// e.enemy = ev.enemy;
					Ent (e).set (&qfields::enemy, E (ev)->enemy);
					Ent (e).set (&qfields::stl_relay, E (m)->stl_relay + 1.0f); // QVR hearing: told, one hand on
					// e.think = VR_Stealth_Found;
					Ent (e).set (&qfields::think, G->VR_Stealth_Found);
					// e.nextthink = time + 0.1 + random() * 0.2;
					t0 = G->time + 0.100000001f;
					t1 = qbi::random () * 0.200000003f;
					t0 = t0 + t1;
					t1 = QF (QCPP_ADDRESS (e, fld::nextthink, 163449));
					QCPP_STOREP (QI (t1), QI (t0));
					// VR_Stealth_Log(e, "hostile (shared)");
					qc::VR_Stealth_Log (Ent (e), qstr::hostile_shared);
					// else
					// VR_Stealth_AlertVia(e, m.stl_point, m.stl_via, STL_A_SHARED, 0.5, FALSE); // (in line: the same room)
				}
				else
				{
					qc::VR_Stealth_AlertVia (Ent (e),
					                         E (m)->stl_point,
					                         E (m)->stl_via,
					                         G->QVR_VRBITS0_MAINHAND_PREVGRABBING_,
					                         0.5f,
					                         G->cVR_OffHand);
					// }
				}
			}
		}
	s163462:
		e = inRange.next ();
	}
	// };
}

// vr_stealth.qc:620
void VR_Stealth_ShareThinkNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ShareThinkNow);
	int ev;
	// entity ev = self;
	ev = G->self.ofs ();
	// VR_Stealth_Share(ev);
	qc::VR_Stealth_Share (Ent (ev));
	// remove(ev);
	bi::remove (Ent (ev));
	// };
}

// vr_stealth.qc:627
void VR_Stealth_ShareThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ShareThink);
	// stealthprofile(1);
	bi::stealthprofile (1.0f);
	// VR_Stealth_ShareThinkNow();
	qc::VR_Stealth_ShareThinkNow ();
	// stealthprofile(0);
	bi::stealthprofile (0.0f);
	// };
}

// vr_stealth.qc:638
void VR_Stealth_AlertVia (Ent m, glm::vec3 at, float xVia, float xKind, float xPower, float xShare)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_AlertVia);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float first;
	int ternary, t0;
	// if(m.enemy != world || !VR_Stealth_Applies(m))
	t0 = QI (E (m)->enemy != G->world);
	if (!t0)
	{
		t1 = !qc::VR_Stealth_Applies (m);
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// if(m.stl_state == STL_ALERT && time - m.stl_alert_time < 1 && xPower <= m.stl_alert_power)
	t0 = QI (E (m)->stl_state == G->TRUE_);
	if (t0)
	{
		t1 = (G->time - E (m)->stl_alert_time) < 1.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = xPower <= E (m)->stl_alert_power;
	}
	if (QF (t0) && t1)
	{
		// return;
		return;
	}
	// float first = (m.stl_state != STL_ALERT);
	first = E (m)->stl_state != G->TRUE_;
	// if(first)
	if (first != 0.0f)
	{
		// m.stl_post = m.origin;
		m.set (&qfields::stl_post, E (m)->origin);
		// m.stl_post_via = 0;
		m.set (&qfields::stl_post_via, 0.0f);
		// m.stl_post_yaw = m.angles_y;
		t1 = QF (QCPP_ADDRESS (m, fld::stl_post_yaw, 163509));
		QCPP_STOREP (QI (t1), QI (E (m)->angles.y));
		// m.stl_post_goal = VR_Stealth_Path(m);
		I (OFS_RETURN) = qc::VR_Stealth_Path (m).ofs ();
		m.set (&qfields::stl_post_goal, Ent (I (OFS_RETURN)));
		// if(VR_Stealth_AD(m))
		t0 = QI (qc::VR_Stealth_AD (m) != 0.0f);
		if (t0)
		{
			// m.stl_post_walk = VR_AD_StealthOnPath(m);
			F (OFS_RETURN) = qc::VR_AD_StealthOnPath (m);
			m.set (&qfields::stl_post_walk, F (OFS_RETURN));
			// else
			// m.stl_post_walk = ((m.movetarget.classname == "path_corner") && (m.pausetime < 99999999));
		}
		else
		{
			t0 = QI (QCPP_SEQ (E (E (m)->movetarget)->classname, qstr::path_corner));
			if (t0)
			{
				t1 = E (m)->pausetime < 100000000.0f;
			}
			t0 = QI (QF (t0) && t1);
			t1 = QF (QCPP_ADDRESS (m, fld::stl_post_walk, 163531));
			QCPP_STOREP (QI (t1), t0);
			// m.stl_settle = 0;
		}
		m.set (&qfields::stl_settle, 0.0f);
		// VR_Stealth_Voice(m);
		qc::VR_Stealth_Voice (m);
		// if(cvar_hget(cvarh_vr_stealth_marks))
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_marks) != 0.0f);
		if (t0)
		{
			// floattext(m.origin + '0 0 40', "?", '1 0.85 0.2', 1);
			bi::floattext (E (m)->origin + glm::vec3 (0.0f, 0.0f, 40.0f),
			               qstr::qmark,
			               glm::vec3 (1.0f, 0.850000024f, 0.200000003f),
			               1.0f);
		}
		// m.stl_state = STL_ALERT;
	}
	m.set (&qfields::stl_state, G->TRUE_);
	// m.stl_point = at;
	m.set (&qfields::stl_point, at);
	// m.stl_via = xVia;
	m.set (&qfields::stl_via, xVia);
	// m.stl_alert_time = time;
	m.set (&qfields::stl_alert_time, G->time);
	// m.stl_alert_power = xPower;
	m.set (&qfields::stl_alert_power, xPower);
	// m.stl_alert_kind = xKind;
	m.set (&qfields::stl_alert_kind, xKind);
	// if(first || m.stl_phase == STL_SEARCH || m.stl_phase == STL_RETURN)
	t0 = QI (first != 0.0f);
	if (!t0)
	{
		t0 = QI (E (m)->stl_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	t0 = QI (first || QF (t0));
	if (!t0)
	{
		t1 = E (m)->stl_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (QF (t0) || t1)
	{
		// VR_Stealth_Phase(m, STL_TURN);
		qc::VR_Stealth_Phase (m, G->TRUE_);
		// VR_Stealth_Anim(m, FALSE);
		qc::VR_Stealth_Anim (m, G->cVR_OffHand);
		// else if(m.stl_phase == STL_WALK)
	}
	else if (E (m)->stl_phase == G->VR_ATT_DAGGER_)
	{
		// m.goalentity = VR_Stealth_MarkerAt(m, VR_Stealth_WayTo(at, xVia));
		QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (at, xVia));
		I (OFS_RETURN) = qc::VR_Stealth_MarkerAt (m, QV (OFS_RETURN)).ofs ();
		m.set (&qfields::goalentity, Ent (I (OFS_RETURN)));
	}
	// if(cvar_hget(cvarh_vr_stealth_debug))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f);
	if (t0)
	{
		// xVia ? sprintf(" through gate %g", xVia) : "")); // (built only when logged)
		if (xVia != 0.0f)
		{
			t0 = QI (bi::sprintf (qstr::through_gate_g, xVia).bits ());
			ternary = t0;
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		bi::sprintf (qstr::alert_kind_g_power_2f_at, xKind, xPower, at, ternary);
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
	// if(first && xShare)
	if (first && xShare)
	{
		// VR_Stealth_ShareLater(m, FALSE, world);
		qc::VR_Stealth_ShareLater (m, G->cVR_OffHand, G->world);
	}
	// };
}

// vr_stealth.qc:697
void VR_Stealth_Alert (Ent m, glm::vec3 at, float xKind, float xPower, float xShare)
{
	const FnFrame frame (fnum::VR_Stealth_Alert);
	// VR_Stealth_AlertVia(m, at, 0, xKind, xPower, xShare);
	qc::VR_Stealth_AlertVia (m, at, 0.0f, xKind, xPower, xShare);
	// };
}

// vr_stealth.qc:703
void VR_Stealth_Spot (Ent m, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Spot);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	int t0;
	// if(m.enemy != world || (p.flags & FL_NOTARGET) || (p.items & IT_INVISIBILITY))
	t0 = QI (E (m)->enemy != G->world);
	if (!t0)
	{
		t1 = (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = (float)((int)E (p)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// entity os = self;
	// self = m;
	const SelfScope selfScope (m);
	// self.enemy = p;
	game::self ().set (&qfields::enemy, p);
	game::self ().set (&qfields::stl_relay, 0.0f); // QVR hearing: its own senses
	// VR_Stealth_Found();
	qc::VR_Stealth_Found (game::self ());
	// self = os;
	// };
}

// vr_stealth.qc:717
void VR_Stealth_Hostile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Hostile);
	float t0, t1;
	glm::vec3 v0;
	// if(self.stl_state == STL_ALERT)
	if (self->stl_state == G->TRUE_)
	{
		// VR_Stealth_SetPath(self, self.stl_post_goal);
		qc::VR_Stealth_SetPath (self, self->stl_post_goal);
	}
	// self.stl_state = STL_IDLE;
	self.set (&qfields::stl_state, 0.0f);
	// self.stl_phase = 0;
	self.set (&qfields::stl_phase, 0.0f);
	// self.stl_meter = 0;
	self.set (&qfields::stl_meter, 0.0f);
	// self.stl_settle = 0;
	self.set (&qfields::stl_settle, 0.0f);
	// self.stl_lost_time = time;
	self.set (&qfields::stl_lost_time, G->time);
	// self.stl_lost_seen = 0; // (woken onto him: unseen until a sighting, VR_Stealth_LoseNow)
	self.set (&qfields::stl_lost_seen, 0.0f);
	// if(cvar_hget(cvarh_vr_nav_trail) && self.enemy != world)
	t0 = qbi::cvar_hget (G->cvarh_vr_nav_trail);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->enemy != G->world;
	}
	if (t0 && t1)
	{
		// self.stl_lost_at = self.stl_lost_org = self.enemy.origin;
		v0 = E (self->enemy)->origin;
		self.set (&qfields::stl_lost_org, v0);
		self.set (&qfields::stl_lost_at, v0);
		// self.stl_lost_vel = '0 0 0';
		self.set (&qfields::stl_lost_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.stl_lost_via = 0;
		self.set (&qfields::stl_lost_via, 0.0f);
		// self.stl_trail = 0;
		self.set (&qfields::stl_trail, 0.0f);
		// self.stl_trail_gate = world;
		self.set (&qfields::stl_trail_gate, G->world);
	}
	// if(!VR_Stealth_Applies(self) || self.enemy.classname != "player")
	if (!qc::VR_Stealth_Applies (self) || QCPP_SNE (E (self->enemy)->classname, qstr::player))
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_stealth_marks))
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_marks) != 0.0f;
	if (QI (t0))
	{
		// floattext(self.origin + '0 0 40', "!", '1 0.2 0.1', 1);
		bi::floattext (self->origin + glm::vec3 (0.0f, 0.0f, 40.0f),
		               qstr::bang,
		               glm::vec3 (1.0f, 0.200000003f, 0.100000001f),
		               1.0f);
	}
	// VR_Stealth_Log(self, "hostile");
	qc::VR_Stealth_Log (self, qstr::hostile);
	// VR_Stealth_ShareLater(self, TRUE, self.enemy);
	qc::VR_Stealth_ShareLater (self, G->TRUE_, self->enemy);
	// };
}

// vr_stealth.qc:755
float VR_Stealth_LightOf (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_LightOf);
	float force, l, ternary;
	// float force = cvar_hget(cvarh_vr_stealth_light_force);
	force = qbi::cvar_hget (G->cvarh_vr_stealth_light_force);
	// if(force >= 0)
	if (force >= 0.0f)
	{
		// return force;
		return force;
	}
	// if(time >= p.stl_light_time || time < p.stl_light_time - 1)
	if (G->time >= E (p)->stl_light_time || G->time < (E (p)->stl_light_time - 1.0f))
	{
		// p.stl_light_time = time + 0.1;
		p.set (&qfields::stl_light_time, G->time + 0.100000001f);
		// float l = clientlight(p);
		l = bi::clientlight (p);
		// if(l < 0)
		if (l < 0.0f)
		{
			// l = stealthlight(p.origin);
			l = bi::stealthlight (E (p)->origin);
		}
		// p.stl_light = l < 0 ? 128 : l;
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
	// return p.stl_light;
	return E (p)->stl_light;
}

// vr_stealth.qc:776
float VR_Stealth_LightShare (float xLight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_LightShare);
	float lo, hi, t;
	// float lo = cvar_hget(cvarh_vr_stealth_light_dark);
	lo = qbi::cvar_hget (G->cvarh_vr_stealth_light_dark);
	// float hi = cvar_hget(cvarh_vr_stealth_light_bright);
	hi = qbi::cvar_hget (G->cvarh_vr_stealth_light_bright);
	// if(xLight <= lo)
	if (xLight <= lo)
	{
		// return 0;
		return 0.0f;
	}
	// if(xLight >= hi || hi <= lo)
	if ((xLight >= hi) || (hi <= lo))
	{
		// return 1;
		return 1.0f;
	}
	// float t = (xLight - lo) / (hi - lo);
	t = (xLight - lo) / (hi - lo);
	// return t * t * (3 - 2 * t);
	return (t * t) * (3.0f - (2.0f * t));
}

// vr_stealth.qc:792
float VR_Stealth_MoveShare (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_MoveShare);
	float s, ternary;
	glm::vec3 v;
	bool t1;
	// vector v = p.velocity;
	v = E (p)->velocity;
	// v_z = 0;
	v.z = 0.0f;
	// float s = vlen(v);
	s = qbi::vlen (v);
	// if(s < 30)
	if (s < 30.0f)
	{
		// return cvar_hget(cvarh_vr_stealth_still);
		return qbi::cvar_hget (G->cvarh_vr_stealth_still);
	}
	// return s > cvar_hget(cvarh_vr_stealth_run_speed) ? 2 : 1;
	t1 = s > qbi::cvar_hget (G->cvarh_vr_stealth_run_speed);
	if (t1)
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
	float f, t0;
	// if(p.headpos == '0 0 0' || p.stl_stand_eye <= 8)
	if (qveq (E (p)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)) || E (p)->stl_stand_eye <= 8.0f)
	{
		// return 1;
		return 1.0f;
	}
	// float f = (p.stl_stand_eye - (p.headpos_z - p.absmin_z)) / (0.4 * p.stl_stand_eye);
	t0 = E (p)->stl_stand_eye - (E (p)->headpos.z - E (p)->absmin.z);
	f = t0 / (0.400000006f * E (p)->stl_stand_eye);
	// f = max(0, min(1, f));
	f = qbi::max_ (0.0f, qbi::min_ (1.0f, f));
	// return 1 + (cvar_hget(cvarh_vr_stealth_crouch) - 1) * f;
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_crouch) - 1.0f;
	return 1.0f + (t0 * f);
}

// vr_stealth.qc:818
float VR_Stealth_SeeNow (Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_SeeNow);
	const Ent self = game::self ();
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float d, far_, nearShare, ternary, dot, facing, ternary_77509, ternary_77510, light, ternary_77512, rate,
	    ternary_77514, ternary_77515, dt, t0;
	glm::vec3 eye, v0;
	// if(!visible(client))
	t0 = qc::visible (self, client);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector eye = self.origin + self.view_ofs;
	eye = self->origin + self->view_ofs;
	// float d = vlen(VR_AI_Origin(client) + client.view_ofs - eye);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, client));
	d = qbi::vlen ((QV (OFS_RETURN) + E (client)->view_ofs) - eye);
	// float far = cvar_hget(cvarh_vr_stealth_sight_range);
	far_ = qbi::cvar_hget (G->cvarh_vr_stealth_sight_range);
	// if(d >= far)
	if (d >= far_)
	{
		// return FALSE;
		return 0.0f;
	}
	// float nearShare = d <= 128 ? 1 : 1 - (d - 128) / max(1, far - 128);
	if (d <= 128.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		t0 = d - 128.0f;
		t1 = far_ - 128.0f;
		t0 = t0 / qbi::max_ (1.0f, t1);
		ternary = 1.0f - t0;
	}
	nearShare = ternary;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// float dot = normalize(VR_AI_Origin(client) - self.origin) * v_forward;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, client));
	QSETV (OFS_RETURN, qbi::normalize (QV (OFS_RETURN) - self->origin));
	dot = qdot (QV (OFS_RETURN), G->v_forward);
	// float facing = dot > 0.3 ? 1 : (dot > -0.3 ? cvar_hget(cvarh_vr_stealth_peripheral) : 0);
	if (dot > 0.300000012f)
	{
		ternary_77509 = 1.0f;
	}
	else
	{
		if (dot > -0.300000012f)
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_stealth_peripheral);
			ternary_77510 = t0;
		}
		else
		{
			ternary_77510 = 0.0f;
		}
		ternary_77509 = ternary_77510;
	}
	facing = ternary_77509;
	// float light = (self.stl_lit > time && self.stl_lit_by == client) ? 1 : VR_Stealth_LightShare(VR_Stealth_LightOf(client));
	if (self->stl_lit > G->time && self->stl_lit_by == client)
	{
		ternary_77512 = 1.0f;
	}
	else
	{
		ternary_77512 = qc::VR_Stealth_LightShare (qc::VR_Stealth_LightOf (client));
	}
	light = ternary_77512;
	// float rate = light * nearShare * facing * VR_Stealth_MoveShare(client) * VR_Stealth_CrouchShare(client) *
	t0 = (light * nearShare) * facing;
	t0 = t0 * qc::VR_Stealth_MoveShare (client);
	t0 = t0 * qc::VR_Stealth_CrouchShare (client);
	// (cvar_hget(cvarh_vr_stealth_senses) ? self.stl_sight : 1) *
	t1 = qbi::cvar_hget (G->cvarh_vr_stealth_senses) != 0.0f;
	if (QI (t1))
	{
		ternary_77514 = self->stl_sight;
	}
	else
	{
		ternary_77514 = 1.0f;
	}
	t0 = t0 * ternary_77514;
	// (time < self.stl_wary ? cvar_hget(cvarh_vr_stealth_sensitive) : 1) / max(0.05, cvar_hget(cvarh_vr_stealth_meter_time));
	t1 = G->time < self->stl_wary;
	if (QI (t1))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_stealth_sensitive);
		ternary_77515 = t1;
	}
	else
	{
		ternary_77515 = 1.0f;
	}
	t0 = t0 * ternary_77515;
	rate = t0 / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_stealth_meter_time));
	// if(rate <= 0)
	if (rate <= 0.0f)
	{
		// if(client == self.stl_suspect)
		if (client == self->stl_suspect)
		{
			// self.stl_rate = 0;
			self.set (&qfields::stl_rate, 0.0f);
		}
		// return FALSE;
		return 0.0f;
	}
	// if(client != self.stl_suspect)
	if (client != self->stl_suspect)
	{
		// if(self.stl_suspect.classname == "player" && self.stl_suspect.health > 0 && time - self.stl_seen <= 0.25 &&
		t0 = QCPP_SEQ (E (self->stl_suspect)->classname, qstr::player);
		if (QI (t0))
		{
			t1 = E (self->stl_suspect)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (G->time - self->stl_seen) <= 0.25f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// time >= self.stl_seen && rate <= self.stl_rate)
			t1 = G->time >= self->stl_seen;
		}
		if ((t0 && t1) && rate <= self->stl_rate)
		{
			// return FALSE;
			return 0.0f;
		}
		// self.stl_suspect = client;
		self.set (&qfields::stl_suspect, client);
	}
	// self.stl_rate = rate;
	self.set (&qfields::stl_rate, rate);
	// float dt = time - self.stl_seen;
	dt = G->time - self->stl_seen;
	// if(dt > 0.25 || dt < 0)
	if ((dt > 0.25f) || (dt < 0.0f))
	{
		// dt = 0.1;
		dt = 0.100000001f;
	}
	// self.stl_seen = time;
	self.set (&qfields::stl_seen, G->time);
	// self.stl_meter = self.stl_meter + rate * dt;
	t0 = self->stl_meter + (rate * dt);
	self.set (&qfields::stl_meter, t0);
	// if(cvar_hget(cvarh_vr_stealth_debug) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug) >= 2.0f;
	if (QI (t0))
	{
		// self.stl_meter, rate, light, nearShare, facing));
		bi::bprint (bi::sprintf (qstr::stealth_2f_s_meter_2f_rate,
		                         G->time,
		                         self->classname.bits (),
		                         self->stl_meter,
		                         rate,
		                         light,
		                         nearShare,
		                         facing));
	}
	// if(self.stl_meter >= 1)
	if (self->stl_meter >= 1.0f)
	{
		// self.stl_meter = 1;
		self.set (&qfields::stl_meter, 1.0f);
		// self.enemy = client;
		self.set (&qfields::enemy, client);
		// VR_Stealth_Found();
		qc::VR_Stealth_Found (self);
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.stl_meter >= cvar_hget(cvarh_vr_stealth_glimpse))
	t0 = self->stl_meter;
	t0 = t0 >= qbi::cvar_hget (G->cvarh_vr_stealth_glimpse);
	if (QI (t0))
	{
		// if(self.vr_ai_gate > 0 && cvar_hget(cvarh_vr_stealth_gates))
		t0 = self->vr_ai_gate > 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_stealth_gates);
		}
		if (t0 && F (OFS_RETURN))
		{
			// VR_Stealth_AlertVia(self, VR_AI_Origin(client), VR_Stealth_Via(self.vr_ai_gate), STL_A_GLIMPSE, 1, TRUE);
			v0 = qc::VR_AI_Origin (self, client);
			F (OFS_RETURN) = qc::VR_Stealth_Via (self->vr_ai_gate);
			qc::VR_Stealth_AlertVia (G->self, v0, F (OFS_RETURN), G->MOVETYPE_BOUNCE_, 1.0f, G->TRUE_);
			// return FALSE;
			return 0.0f;
		}
		// VR_Stealth_Alert(self, client.origin, STL_A_GLIMPSE, 1, TRUE);
		qc::VR_Stealth_Alert (G->self, E (client)->origin, G->MOVETYPE_BOUNCE_, 1.0f, G->TRUE_);
	}
	// return FALSE;
	return 0.0f;
}

// vr_stealth.qc:894
float VR_Stealth_See (Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_See);
	float r;
	// stealthprofile(1);
	bi::stealthprofile (1.0f);
	// float r = VR_Stealth_SeeNow(client);
	r = qc::VR_Stealth_SeeNow (client);
	// stealthprofile(0);
	bi::stealthprofile (0.0f);
	// return r;
	return r;
}

// vr_stealth.qc:907
void VR_Stealth_Beam (Ent m, Ent p, glm::vec3 eye)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Beam);
	float d, t0, t4;
	glm::vec3 b, lens, dir, mid, to, spot, guess, v0, v1;
	// vector b = flashlightbeam(p, 2);
	b = bi::flashlightbeam (p, 2.0f);
	// if(b_x < 1)
	if (b.x < 1.0f)
	{
		// return;
		return;
	}
	// vector lens = flashlightbeam(p, 0);
	lens = bi::flashlightbeam (p, 0.0f);
	// vector dir = flashlightbeam(p, 1);
	dir = bi::flashlightbeam (p, 1.0f);
	// vector mid = (m.absmin + m.absmax) * 0.5;
	mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	// vector to = mid - lens;
	to = mid - lens;
	// float d = vlen(to);
	d = qbi::vlen (to);
	// if(d < b_y && d > 1 && normalize(to) * dir > b_z)
	t4 = d > 1.0f;
	t0 = (d < b.y) && t4;
	if (QI (t0))
	{
		t4 = qdot (qbi::normalize (to), dir);
		t4 = t4 > b.z;
	}
	if (t0 && t4)
	{
		// VR_Stealth_Line(lens, mid, TRUE, p);
		qc::VR_Stealth_Line (lens, mid, G->TRUE_, p);
		// if(trace_fraction >= 1 || trace_ent == m)
		if ((G->trace_fraction >= 1.0f) || (G->trace_ent == m))
		{
			// m.stl_lit = time + 0.5;
			m.set (&qfields::stl_lit, G->time + 0.5f);
			// m.stl_lit_by = p;
			m.set (&qfields::stl_lit_by, p);
			// VR_Stealth_Alert(m, lens, STL_A_BEAM, 1.5, TRUE);
			qc::VR_Stealth_Alert (m, lens, G->IID_EMPATHY_SHIELDS_, 1.5f, G->TRUE_);
			// return;
			return;
		}
		// VR_Stealth_Line(lens, lens + dir * b_y, FALSE, p);
	}
	qc::VR_Stealth_Line (lens, lens + (dir * b.y), G->cVR_OffHand, p);
	// if(trace_fraction >= 1 || trace_ent == m)
	t4 = G->trace_ent == m;
	if ((G->trace_fraction >= 1.0f) || t4)
	{
		// return;
		return;
	}
	// vector spot = trace_endpos - dir * 4;
	spot = G->trace_endpos - (dir * 4.0f);
	// if(vlen(spot - eye) > 1000 || normalize(spot - eye) * v_forward < 0.3)
	t0 = qbi::vlen (spot - eye) > 1000.0f;
	if (!QI (t0))
	{
		t4 = qdot (qbi::normalize (spot - eye), G->v_forward) < 0.300000012f;
	}
	if (t0 || t4)
	{
		// return;
		return;
	}
	// VR_Stealth_Line(eye, spot, TRUE, m);
	qc::VR_Stealth_Line (eye, spot, G->TRUE_, m);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// return;
		return;
	}
	// vector guess = lens + '256 0 0' * crandom() + '0 256 0' * crandom();
	v0 = glm::vec3 (256.0f, 0.0f, 0.0f) * qc::crandom ();
	v0 = lens + v0;
	v1 = glm::vec3 (0.0f, 256.0f, 0.0f) * qc::crandom ();
	guess = v0 + v1;
	// VR_Stealth_Alert(m, guess, STL_A_BEAMSEEN, 0.6, TRUE);
	qc::VR_Stealth_Alert (m, guess, G->IID_HORN_OF_CONJURING_, 0.600000024f, G->TRUE_);
	// };
}

// vr_stealth.qc:952
Ent VR_Stealth_InView (Ent start, int fld_, float flags, glm::vec3 eye, float range)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_InView);
	// return findflagsinview(start, fld, flags, eye, range, 0.3);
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
	if (!game::truthy (own) || kind != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || most <= 0.0f) // (STL_N_GUN: his shots only)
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
	for (game::Ent e = qc::VR_Stealth_InView (G->world, fld::flags, G->FL_MONSTER_, eye, view); e;
	     e = qc::VR_Stealth_InView (Ent (e), fld::flags, G->FL_MONSTER_, eye, view))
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
		me.set (&qfields::think, G->VR_Stealth_Found);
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
	float bodies, torches, t0, t2;
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int e;
	glm::vec3 at;
	if (seesFight (m.ofs (), eye))
	{
		return; // QVR aihear: an ally seen fighting him: it joins
	}
	// float bodies = cvar_hget(cvarh_vr_stealth_corpses);
	bodies = qbi::cvar_hget (G->cvarh_vr_stealth_corpses);
	// float torches = cvar_hget(cvarh_vr_stealth_torch);
	torches = qbi::cvar_hget (G->cvarh_vr_stealth_torch);
	// if(torches > 0)
	if (torches > 0.0f)
	{
		// for(e = VR_Stealth_InView(world, wt_state, 1, eye, torches); e; e = VR_Stealth_InView(e, wt_state, 1, eye, torches))
		e = qc::VR_Stealth_InView (G->world, fld::wt_state, 1.0f, eye, torches).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.wt_fire < 0.1)
			if (E (e)->wt_fire < 0.100000001f)
			{
				// continue;
				// at = (e.absmin + e.absmax) * 0.5;
			}
			else
			{
				at = (E (e)->absmin + E (e)->absmax) * 0.5f;
				// VR_Stealth_Line(eye, at, TRUE, m);
				qc::VR_Stealth_Line (eye, at, G->TRUE_, m);
				// if(trace_fraction >= 1)
				if (G->trace_fraction >= 1.0f)
				{
					// VR_Stealth_Alert(m, at, STL_A_TORCH, 0.8, TRUE);
					qc::VR_Stealth_Alert (m, at, G->VR_GRAB_GRENADE_POUCH_, 0.800000012f, G->TRUE_);
					// return;
					return;
				}
				// }
			}
			e = qc::VR_Stealth_InView (Ent (e), fld::wt_state, 1.0f, eye, torches).ofs ();
		}
	}
	// if(bodies > 0)
	if (bodies > 0.0f)
	{
		// for(e = VR_Stealth_InView(world, stl_notice, STL_NOTICE_BODY, eye, bodies); e;
		e = qc::VR_Stealth_InView (G->world, fld::stl_notice, G->TRUE_, eye, bodies).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e == m || e == m.stl_body || (e.stl_found && time - e.stl_found > 30))
			t0 = e == m.ofs ();
			if (!QI (t0))
			{
				t1 = QI (e == E (m)->stl_body.ofs ());
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (E (e)->stl_found);
				t2 = QF (t1) != 0.0f;
				if (QI (t2))
				{
					t2 = (G->time - E (e)->stl_found) > 30.0f;
				}
				t1 = QI (QF (t1) && t2);
			}
			if (t0 || QF (t1))
			{
				// continue;
				// at = (e.absmin + e.absmax) * 0.5;
			}
			else
			{
				at = (E (e)->absmin + E (e)->absmax) * 0.5f;
				// VR_Stealth_Line(eye, at, TRUE, m);
				qc::VR_Stealth_Line (eye, at, G->TRUE_, m);
				// if(trace_fraction >= 1)
				if (G->trace_fraction >= 1.0f)
				{
					// if(!e.stl_found)
					if (!QI (E (e)->stl_found))
					{
						// e.stl_found = time;
						Ent (e).set (&qfields::stl_found, G->time);
					}
					// m.stl_body = e;
					m.set (&qfields::stl_body, Ent (e));
					// VR_Stealth_Alert(m, at, STL_A_BODY, 0.8, TRUE);
					qc::VR_Stealth_Alert (m, at, G->VR_GRAB_AMMO_POUCH_, 0.800000012f, G->TRUE_);
					// return;
					return;
				}
				// }
			}
			e = qc::VR_Stealth_InView (Ent (e), fld::stl_notice, G->TRUE_, eye, bodies).ofs ();
		}
	}
	// };
}

// vr_stealth.qc:1008
void VR_Stealth_TickNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TickNow);
	const Ent self = game::self ();
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float dt, t0;
	int p;
	glm::vec3 eye;
	// if(!VR_Stealth_Applies(self))
	t0 = qc::VR_Stealth_Applies (G->self);
	if (!QI (t0))
	{
		// if(self.stl_state == STL_ALERT || self.stl_meter > 0)
		if (self->stl_state == G->TRUE_ || self->stl_meter > 0.0f)
		{
			// VR_Stealth_Reset(self);
			qc::VR_Stealth_Reset (G->self);
		}
		// return;
		return;
	}
	// float dt = time - self.stl_decayed;
	dt = G->time - self->stl_decayed;
	// self.stl_decayed = time;
	self.set (&qfields::stl_decayed, G->time);
	// if(dt > 0 && dt < 1 && self.stl_meter > 0 && time - self.stl_seen > 0.25)
	t1 = dt < 1.0f;
	t0 = (dt > 0.0f) && t1;
	if (QI (t0))
	{
		t1 = self->stl_meter > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (G->time - self->stl_seen) > 0.25f;
	}
	if (t0 && t1)
	{
		// self.stl_meter = max(0, self.stl_meter - dt * cvar_hget(cvarh_vr_stealth_meter_decay));
		t0 = self->stl_meter;
		t1 = dt * qbi::cvar_hget (G->cvarh_vr_stealth_meter_decay);
		self.set (&qfields::stl_meter, qbi::max_ (0.0f, t0 - t1));
	}
	// if(time < self.stl_scan_time && time > self.stl_scan_time - 2)
	if (G->time < self->stl_scan_time && G->time > (self->stl_scan_time - 2.0f))
	{
		// return;
		return;
	}
	// self.stl_scan_time = time + 0.2 + random() * 0.1;
	t0 = G->time + 0.200000003f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	t1 = QF (QCPP_ADDRESS (G->self, fld::stl_scan_time, 164301));
	QCPP_STOREP (QI (t1), QI (t0));
	// vector eye = self.origin + self.view_ofs;
	eye = self->origin + self->view_ofs;
	// if(cvar_hget(cvarh_vr_stealth_flashlight))
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_flashlight) != 0.0f;
	if (QI (t0))
	{
		// for(entity p = stl_players; p; p = p.stl_pnext)
		p = G->stl_players.ofs ();
		for (;;)
		{
			frame.loop ();
			if (!p)
				break;
			// if(p.health > 0 && !(p.flags & FL_NOTARGET))
			t0 = E (p)->health > 0.0f;
			if (QI (t0))
			{
				t1 = !(float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			}
			if (t0 && t1)
			{
				// makevectors(self.angles);
				bi::makevectors (self->angles);
				// VR_Stealth_Beam(self, p, eye);
				qc::VR_Stealth_Beam (G->self, Ent (p), eye);
				// if(self.enemy != world)
				if (self->enemy != G->world)
				{
					// return;
					return;
				}
				// }
			}
			p = E (p)->stl_pnext.ofs ();
		}
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// VR_Stealth_LookAbout(self, eye);
	qc::VR_Stealth_LookAbout (G->self, eye);
	// };
}

// vr_stealth.qc:1049
void VR_Stealth_Tick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Tick);
	// stealthprofile(1);
	bi::stealthprofile (1.0f);
	// VR_Stealth_TickNow();
	qc::VR_Stealth_TickNow ();
	// stealthprofile(0);
	bi::stealthprofile (0.0f);
	// };
}

// vr_stealth.qc:1059
void VR_Stealth_Turn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Turn);
	float ys, t0;
	// float ys = self.yaw_speed;
	ys = self->yaw_speed;
	// self.yaw_speed = ys * max(0.1, cvar_hget(cvarh_vr_stealth_turn));
	t0 = ys * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_stealth_turn));
	self.set (&qfields::yaw_speed, t0);
	// ChangeYaw();
	bi::ChangeYaw ();
	// self.yaw_speed = ys;
	self.set (&qfields::yaw_speed, ys);
	// };
}

// vr_stealth.qc:1071
float VR_Stealth_Molten (Ent m, glm::vec3 to, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Molten);
	float c, t1;
	glm::vec3 ahead, v0;
	// to_z = 0;
	to.z = 0.0f;
	// if(vlen(to) < 1)
	t1 = qbi::vlen (to) < 1.0f;
	if (QI (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector ahead = m.origin + normalize(to) * (m.maxs_x + 8 + dist);
	v0 = E (m)->origin;
	ahead = v0 + (qbi::normalize (to) * ((E (m)->maxs.x + 8.0f) + dist));
	// ahead_z = m.absmin_z + 16;
	ahead.z = E (m)->absmin.z + 16.0f;
	// traceline(ahead, ahead - '0 0 80', TRUE, m);
	bi::traceline (ahead, ahead - glm::vec3 (0.0f, 0.0f, 80.0f), G->TRUE_, m);
	// float c = pointcontents(trace_endpos + '0 0 1');
	c = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f));
	// return c == CONTENT_LAVA || c == CONTENT_SLIME;
	return (c == G->CONTENT_LAVA_) || (c == G->CONTENT_SLIME_);
}

// vr_stealth.qc:1087
float VR_Stealth_Scouts (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Scouts);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t0;
	// return cvar_hget(cvarh_vr_stealth_scout_time) > 0 && m.stl_alert_kind > 0 && m.stl_alert_kind < STL_A_GLIMPSE &&
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_scout_time) > 0.0f;
	if (QI (t0))
	{
		t1 = E (m)->stl_alert_kind > 0.0f;
	}
	t0 = (t0 && t1) && E (m)->stl_alert_kind < G->MOVETYPE_BOUNCE_;
	if (QI (t0))
	{
		// cvar_hget(cvarh_vr_stealth_investigate) && !(m.spawnflags & 1) && VR_Stealth_Walks(m);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_stealth_investigate);
	}
	t0 = (t0 && F (OFS_RETURN)) && !(float)((int)E (m)->spawnflags & (int)1.0f);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Stealth_Walks (m);
	}
	return t0 && F (OFS_RETURN);
}

// vr_stealth.qc:1094
void VR_Stealth_ScoutNext (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ScoutNext);
	int t0, t1;
	glm::vec3 at;
	// vector at = VR_Stealth_SpotAbout(m, m.stl_trail_end, m.stl_trail_way, cvar_hget(cvarh_vr_nav_trail_search));
	at = qc::VR_Stealth_SpotAbout (m, E (m)->stl_trail_end, E (m)->stl_trail_way, qbi::cvar_hget (G->cvarh_vr_nav_trail_search));
	// m.goalentity = VR_Stealth_MarkerAt(m, at);
	m.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (m, at));
	// m.stl_scout_walk = 1;
	m.set (&qfields::stl_scout_walk, 1.0f);
	// m.stl_scouted = m.stl_scouted + 1;
	m.set (&qfields::stl_scouted, E (m)->stl_scouted + 1.0f);
	// m.stl_trail_look = time + 2 + vlen(at - m.origin) / 15; // (the time it allows itself: a grunt walks ~18 units a second)
	t0 = QI (G->time + 2.0f);
	t1 = QI (qbi::vlen (at - E (m)->origin) / 15.0f);
	t0 = QI (QF (t0) + QF (t1));
	m.set (&qfields::stl_trail_look, QF (t0));
	// m.stl_walk_from = m.origin;
	m.set (&qfields::stl_walk_from, E (m)->origin);
	// m.stl_walk_check = time + 1;
	m.set (&qfields::stl_walk_check, G->time + 1.0f);
	// m.stl_stuck = 0;
	m.set (&qfields::stl_stuck, 0.0f);
	// m.ideal_yaw = vectoyaw(at - m.origin);
	m.set (&qfields::ideal_yaw, bi::vectoyaw (at - E (m)->origin));
	// VR_Stealth_Anim(m, TRUE);
	qc::VR_Stealth_Anim (m, G->TRUE_);
	// if(cvar_hget(cvarh_vr_stealth_debug))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f);
	if (t0)
	{
		// VR_Stealth_Log(m, sprintf("scouting: spot %g at %v", m.stl_scouted, at));
		bi::sprintf (qstr::scouting_spot_g_at_v, E (m)->stl_scouted, at);
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
	// };
}

// vr_stealth.qc:1113
void VR_Stealth_ScoutLook (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ScoutLook);
	float t1;
	int t0;
	// m.stl_scout_walk = 0;
	m.set (&qfields::stl_scout_walk, 0.0f);
	// m.stl_trail_look = time + 1 + random() * 0.6;
	t0 = QI (G->time + 1.0f);
	t1 = qbi::random () * 0.600000024f;
	t0 = QI (QF (t0) + t1);
	m.set (&qfields::stl_trail_look, QF (t0));
	// m.stl_look_base = m.angles_y;
	m.set (&qfields::stl_look_base, E (m)->angles.y);
	// m.stl_look_time = time;
	m.set (&qfields::stl_look_time, G->time);
	// VR_Stealth_Anim(m, FALSE);
	qc::VR_Stealth_Anim (m, G->cVR_OffHand);
	// };
}

// vr_stealth.qc:1123
float VR_Stealth_ScoutWalk (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ScoutWalk);
	const Ent self = game::self ();
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float there, ternary, t0;
	int k;
	glm::vec3 d;
	// entity k = self.stl_marker;
	k = self->stl_marker.ofs ();
	// vector d = k.origin - self.origin;
	d = E (k)->origin - self->origin;
	// float there = vlen('1 0 0' * d_x + '0 1 0' * d_y) < 48 && fabs(d_z) < 72;
	t0 = qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * d.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * d.y)) < 48.0f;
	if (QI (t0))
	{
		t1 = qbi::fabs (d.z) < 72.0f;
	}
	there = t0 && t1;
	// if(time >= self.stl_walk_check)
	if (G->time >= self->stl_walk_check)
	{
		// self.stl_stuck = vlen(self.origin - self.stl_walk_from) < 8 ? self.stl_stuck + 1 : 0;
		t0 = qbi::vlen (self->origin - self->stl_walk_from) < 8.0f;
		if (QI (t0))
		{
			ternary = self->stl_stuck + 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		self.set (&qfields::stl_stuck, ternary);
		// self.stl_walk_from = self.origin;
		self.set (&qfields::stl_walk_from, self->origin);
		// self.stl_walk_check = time + 1;
		t1 = QF (QCPP_ADDRESS (G->self, fld::stl_walk_check, 164516));
		QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
	}
	// if(there || self.stl_stuck >= 2 || time >= self.stl_trail_look || k.classname != "stl_marker" ||
	t0 = there != 0.0f;
	if (!QI (t0))
	{
		t0 = self->stl_stuck >= 2.0f;
	}
	t0 = there || t0;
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
		// time - self.stl_phase_time > cvar_hget(cvarh_vr_stealth_scout_time) || VR_Stealth_Molten(self, d, dist))
		t1 = G->time - self->stl_phase_time;
		t1 = t1 > qbi::cvar_hget (G->cvarh_vr_stealth_scout_time);
	}
	if ((t0 || t1) || qc::VR_Stealth_Molten (G->self, d, dist))
	{
		// VR_Stealth_ScoutLook(self);
		qc::VR_Stealth_ScoutLook (G->self);
		// return TRUE;
		return G->TRUE_;
	}
	// self.goalentity = k;
	self.set (&qfields::goalentity, Ent (k));
	// VR_AI_MoveToGoal(dist);
	qc::VR_AI_MoveToGoal (self, dist);
	// return TRUE;
	return G->TRUE_;
}

// vr_stealth.qc:1146
float VR_Stealth_StandNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_StandNow);
	const Ent self = game::self ();
	float scout, howLong, ternary, t0;
	int t2 = I (80710); // (read before written on a path: the VM's slot)
	glm::vec3 to;
	// if(stl_anim_guard && self.stl_state == STL_ALERT)
	t0 = G->stl_anim_guard != 0.0f;
	if (QI (t0))
	{
		t0 = self->stl_state == G->TRUE_;
	}
	if (G->stl_anim_guard && t0)
	{
		// return TRUE; // (its animation being switched: VR_Stealth_Anim)
		return G->TRUE_;
	}
	// if(self.stl_state != STL_ALERT)
	if (self->stl_state != G->TRUE_)
	{
		// if(self.stl_settle)
		if (self->stl_settle != 0.0f)
		{
			// if(!VR_Stealth_Applies(self))
			t0 = qc::VR_Stealth_Applies (G->self);
			if (!QI (t0))
			{
				// self.stl_settle = 0;
				self.set (&qfields::stl_settle, 0.0f);
				// return FALSE;
				return 0.0f;
			}
			// self.ideal_yaw = self.stl_post_yaw;
			self.set (&qfields::ideal_yaw, self->stl_post_yaw);
			// VR_Stealth_Turn();
			qc::VR_Stealth_Turn (self);
			// if(FacingIdeal())
			t0 = qc::FacingIdeal (self) != 0.0f;
			if (QI (t0))
			{
				// self.stl_settle = 0;
				self.set (&qfields::stl_settle, 0.0f);
			}
			// return FALSE;
		}
		return 0.0f;
	}
	// if(!VR_Stealth_Applies(self))
	t0 = qc::VR_Stealth_Applies (G->self);
	if (!QI (t0))
	{
		// VR_Stealth_Reset(self);
		qc::VR_Stealth_Reset (G->self);
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.stl_phase == STL_TURN)
	if (self->stl_phase == G->TRUE_)
	{
		// self.ideal_yaw = vectoyaw(self.stl_point - self.origin);
		self.set (&qfields::ideal_yaw, bi::vectoyaw (self->stl_point - self->origin));
		// VR_Stealth_Turn();
		qc::VR_Stealth_Turn (self);
		// if(FacingIdeal() || time - self.stl_phase_time > 2.5)
		t0 = qc::FacingIdeal (self);
		t2 = QI (t0 != 0.0f);
		if (!t2)
		{
			t2 = QI ((G->time - self->stl_phase_time) > 2.5f);
		}
		if (t0 || QF (t2))
		{
			// vector to = self.stl_point - self.origin;
			to = self->stl_point - self->origin;
			// to_z = 0;
			to.z = 0.0f;
			// if((vlen(to) > 64 || self.stl_via) && cvar_hget(cvarh_vr_stealth_investigate) && !(self.spawnflags & 1) &&
			t0 = qbi::vlen (to) > 64.0f;
			t2 = QI (self->stl_via);
			t0 = (t0 || QF (t2)) && qbi::cvar_hget (G->cvarh_vr_stealth_investigate);
			if (QI (t0))
			{
				t2 = QI (!(float)((int)self->spawnflags & (int)1.0f));
			}
			t0 = t0 && QF (t2);
			if (QI (t0))
			{
				// VR_Stealth_Walks(self)) // (a kind that doesn't walk searches where it stands)
				F (OFS_RETURN) = qc::VR_Stealth_Walks (G->self);
			}
			if (t0 && F (OFS_RETURN))
			{
				// VR_Stealth_Phase(self, STL_WALK);
				qc::VR_Stealth_Phase (G->self, G->VR_ATT_DAGGER_);
				// self.goalentity = VR_Stealth_MarkerAt(self, VR_Stealth_WayTo(self.stl_point, self.stl_via));
				QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (self->stl_point, self->stl_via));
				I (OFS_RETURN) = qc::VR_Stealth_MarkerAt (G->self, QV (OFS_RETURN)).ofs ();
				self.set (&qfields::goalentity, Ent (I (OFS_RETURN)));
				// VR_Stealth_Anim(self, TRUE);
				qc::VR_Stealth_Anim (G->self, G->TRUE_);
				// return TRUE;
				return G->TRUE_;
			}
			// VR_Stealth_Phase(self, STL_SEARCH);
			qc::VR_Stealth_Phase (G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.stl_phase == STL_SEARCH)
	if (self->stl_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// float scout = VR_Stealth_Scouts(self);
		scout = qc::VR_Stealth_Scouts (G->self);
		// float howLong = scout ? cvar_hget(cvarh_vr_stealth_scout_time) : cvar_hget(cvarh_vr_stealth_search_time);
		if (scout != 0.0f)
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_stealth_scout_time);
			ternary = t0;
		}
		else
		{
			ternary = qbi::cvar_hget (G->cvarh_vr_stealth_search_time);
		}
		howLong = ternary;
		// if(scout && !self.stl_scout_walk && time >= self.stl_trail_look && time - self.stl_phase_time < howLong - 1)
		t0 = scout != 0.0f;
		if (QI (t0))
		{
			t0 = !self->stl_scout_walk;
		}
		t0 = scout && t0;
		if (QI (t0))
		{
			t2 = QI (G->time >= self->stl_trail_look);
		}
		t0 = t0 && QF (t2);
		if (QI (t0))
		{
			t2 = QI ((G->time - self->stl_phase_time) < (howLong - 1.0f));
		}
		if (t0 && QF (t2))
		{
			// VR_Stealth_ScoutNext(self);
			qc::VR_Stealth_ScoutNext (G->self);
			// return TRUE;
			return G->TRUE_;
		}
		// if(scout && self.stl_scout_walk)
		if (scout && self->stl_scout_walk)
		{
			// VR_Stealth_Anim(self, TRUE); // (walking to its spot, in a stand frame: walk on)
			qc::VR_Stealth_Anim (G->self, G->TRUE_);
			// return TRUE;
			return G->TRUE_;
		}
		// if(time >= self.stl_look_time)
		if (G->time >= self->stl_look_time)
		{
			// self.stl_look_time = time + 1 + random() * 0.6;
			t0 = G->time + 1.0f;
			t2 = QI (qbi::random () * 0.600000024f);
			t0 = t0 + QF (t2);
			self.set (&qfields::stl_look_time, t0);
			// self.ideal_yaw = anglemod(self.stl_look_base + (random() - 0.5) * 120);
			t0 = self->stl_look_base;
			t2 = QI (qbi::random () - 0.5f);
			self.set (&qfields::ideal_yaw, bi::anglemod (t0 + (QF (t2) * 120.0f)));
		}
		// VR_Stealth_Turn();
		qc::VR_Stealth_Turn (self);
		// if(time - self.stl_phase_time > howLong)
		if ((G->time - self->stl_phase_time) > howLong)
		{
			// VR_Stealth_GoBack(self);
			qc::VR_Stealth_GoBack (G->self);
		}
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Stealth_Anim(self, TRUE); // (walking or going back, in a stand frame: walk on)
	qc::VR_Stealth_Anim (G->self, G->TRUE_);
	// return TRUE;
	return G->TRUE_;
}

// vr_stealth.qc:1228
float VR_Stealth_Stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Stand);
	float r;
	// stealthprofile(1);
	bi::stealthprofile (1.0f);
	// float r = VR_Stealth_StandNow();
	r = qc::VR_Stealth_StandNow ();
	// stealthprofile(0);
	bi::stealthprofile (0.0f);
	// return r;
	return r;
}

// vr_stealth.qc:1237
float VR_Stealth_WalkNow (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_WalkNow);
	const Ent self = game::self ();
	float t3 = F (80711); // (read before written on a path: the VM's slot)
	float via, ternary, ternary_77511, molten, ternary_77513, t0, t1;
	glm::vec3 goal, ternary_77505, to;
	// if(stl_anim_guard && self.stl_state == STL_ALERT)
	t0 = G->stl_anim_guard != 0.0f;
	if (QI (t0))
	{
		t0 = self->stl_state == G->TRUE_;
	}
	if (G->stl_anim_guard && t0)
	{
		// return TRUE; // (its animation being switched: VR_Stealth_Anim)
		return G->TRUE_;
	}
	// if(self.stl_state != STL_ALERT)
	if (self->stl_state != G->TRUE_)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Stealth_Applies(self))
	t0 = qc::VR_Stealth_Applies (G->self);
	if (!QI (t0))
	{
		// VR_Stealth_Reset(self);
		qc::VR_Stealth_Reset (G->self);
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.stl_phase == STL_SEARCH && self.stl_scout_walk && VR_Stealth_Scouts(self))
	t1 = self->stl_scout_walk;
	if (((self->stl_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && t1) && qc::VR_Stealth_Scouts (G->self))
	{
		// return VR_Stealth_ScoutWalk(dist);
		return qc::VR_Stealth_ScoutWalk (dist);
	}
	// if(self.stl_phase != STL_WALK && self.stl_phase != STL_RETURN)
	if (self->stl_phase != G->VR_ATT_DAGGER_ && self->stl_phase != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// VR_Stealth_Anim(self, FALSE);
		qc::VR_Stealth_Anim (G->self, G->cVR_OffHand);
		// return TRUE;
		return G->TRUE_;
	}
	// float via = self.stl_phase == STL_WALK ? self.stl_via : self.stl_post_via;
	if (self->stl_phase == G->VR_ATT_DAGGER_)
	{
		ternary = self->stl_via;
	}
	else
	{
		ternary = self->stl_post_via;
	}
	via = ternary;
	// vector goal = VR_Stealth_WayTo(self.stl_phase == STL_WALK ? self.stl_point : self.stl_post, via);
	if (self->stl_phase == G->VR_ATT_DAGGER_)
	{
		ternary_77505 = self->stl_point;
	}
	else
	{
		ternary_77505 = self->stl_post;
	}
	goal = qc::VR_Stealth_WayTo (ternary_77505, via);
	// goal = navshaftclear(self, goal); // (a point in a raised lift's shaft: walked to its edge, NAVMESH.md 24)
	goal = bi::navshaftclear (G->self, goal);
	// vector to = goal - self.origin;
	to = goal - self->origin;
	// to_z = 0;
	to.z = 0.0f;
	// if(self.stl_phase == STL_RETURN && !via && self.stl_post_walk && (!cvar_hget(cvarh_vr_nav_alert) || vlen(to) < 64))
	t0 = (self->stl_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (!via);
	t1 = self->stl_post_walk;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_nav_alert);
		if (!QI (t1))
		{
			t3 = qbi::vlen (to) < 64.0f;
		}
		t1 = t1 || t3;
	}
	if (t0 && t1)
	{
		// VR_Stealth_Finish(self); // (back through the gate to its path's room: on along its path)
		qc::VR_Stealth_Finish (G->self);
		// return TRUE;
		return G->TRUE_;
	}
	// if(time >= self.stl_walk_check)
	if (G->time >= self->stl_walk_check)
	{
		// self.stl_stuck = vlen(self.origin - self.stl_walk_from) < 8 ? self.stl_stuck + 1 : 0;
		t0 = qbi::vlen (self->origin - self->stl_walk_from) < 8.0f;
		if (QI (t0))
		{
			ternary_77511 = self->stl_stuck + 1.0f;
		}
		else
		{
			ternary_77511 = 0.0f;
		}
		self.set (&qfields::stl_stuck, ternary_77511);
		// self.stl_walk_from = self.origin;
		self.set (&qfields::stl_walk_from, self->origin);
		// self.stl_walk_check = time + 1;
		self.set (&qfields::stl_walk_check, G->time + 1.0f);
		// if(self.stl_stuck && cvar_hget(cvarh_vr_stealth_debug))
		t0 = self->stl_stuck;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_stealth_debug);
		}
		if (t0 && F (OFS_RETURN))
		{
			// self.goalentity.classname, self.angles_y, self.ideal_yaw));
			bi::sprintf (qstr::stuck_g_walking_to_v_goal,
			             self->stl_stuck,
			             goal,
			             E (self->goalentity)->classname.bits (),
			             self->angles.y,
			             self->ideal_yaw);
			qc::VR_Stealth_Log (G->self, Str (Str (QI (F (OFS_RETURN)))));
		}
		// if(!self.stl_stuck)
		if (!QI (self->stl_stuck))
		{
			// self.ideal_yaw = vectoyaw(goal - self.origin);
			self.set (&qfields::ideal_yaw, bi::vectoyaw (goal - self->origin));
		}
		// float molten = VR_Stealth_Molten(self, to, dist);
	}
	molten = qc::VR_Stealth_Molten (G->self, to, dist);
	// if((via <= 0 && vlen(to) < (self.stl_phase == STL_WALK ? 64 : 24)) || self.stl_stuck >= 3 || time > self.stl_look_time ||
	t0 = via <= 0.0f;
	if (QI (t0))
	{
		t3 = qbi::vlen (to);
		if (self->stl_phase == G->VR_ATT_DAGGER_)
		{
			ternary_77513 = 64.0f;
		}
		else
		{
			ternary_77513 = 24.0f;
		}
		t1 = t3 < ternary_77513;
	}
	t0 = t0 && t1;
	if (!QI (t0))
	{
		t1 = self->stl_stuck >= 3.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = G->time > self->stl_look_time;
	}
	// molten)
	if ((t0 || t1) || molten)
	{
		// if(cvar_hget(cvarh_vr_stealth_debug))
		t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f;
		if (QI (t0))
		{
			// VR_Stealth_Log(self, sprintf("walk over: %.0f to go (via %g), stuck %g, timed out %g, molten %g", vlen(to), via,
			F (OFS_RETURN) = qbi::vlen (to);
			// self.stl_stuck, time > self.stl_look_time, molten));
			bi::sprintf (qstr::walk_over_0f_to_go_via,
			             F (OFS_RETURN),
			             via,
			             self->stl_stuck,
			             float (G->time > self->stl_look_time),
			             molten);
			qc::VR_Stealth_Log (G->self, Str (Str (QI (F (OFS_RETURN)))));
		}
		// if(self.stl_phase == STL_WALK)
		if (self->stl_phase == G->VR_ATT_DAGGER_)
		{
			// VR_Stealth_Phase(self, STL_SEARCH);
			qc::VR_Stealth_Phase (G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// VR_Stealth_Anim(self, FALSE);
			qc::VR_Stealth_Anim (G->self, G->cVR_OffHand);
			// return TRUE;
			return G->TRUE_;
		}
		// VR_Stealth_Finish(self);
		qc::VR_Stealth_Finish (G->self);
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.goalentity != self.stl_marker || self.stl_marker.origin != goal)
	t1 = self->stl_marker.bits ();
	if (self->goalentity.ofs () != QI (t1) || qvne (E (self->stl_marker)->origin, goal))
	{
		// self.goalentity = VR_Stealth_MarkerAt(self, goal);
		self.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (G->self, goal));
	}
	// VR_AI_MoveToGoal(dist); // (round the props in its way: vr_ai_props.qc)
	qc::VR_AI_MoveToGoal (self, dist);
	// return TRUE;
	return G->TRUE_;
}

// vr_stealth.qc:1321
float VR_Stealth_Walk (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Walk);
	float r;
	// stealthprofile(1);
	bi::stealthprofile (1.0f);
	// float r = VR_Stealth_WalkNow(dist);
	r = qc::VR_Stealth_WalkNow (dist);
	// stealthprofile(0);
	bi::stealthprofile (0.0f);
	// return r;
	return r;
}

// vr_stealth.qc:1338
void VR_Stealth_TrailOff (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailOff);
	int t0, t1;
	// if(m.goalentity == m.stl_marker && m.stl_marker != world && m.enemy != world)
	t1 = E (m)->stl_marker.ofs ();
	t0 = QI (E (m)->goalentity.ofs () == t1);
	if (t0)
	{
		t1 = QI (E (m)->stl_marker != G->world);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (m)->enemy != G->world);
	}
	if (QF (t0) && QF (t1))
	{
		// m.goalentity = m.enemy;
		m.set (&qfields::goalentity, E (m)->enemy);
	}
	// m.stl_trail = 0;
	m.set (&qfields::stl_trail, 0.0f);
	// m.stl_trail_gate = world;
	m.set (&qfields::stl_trail_gate, G->world);
	// };
}

// vr_stealth.qc:1351
glm::vec3 VR_Stealth_SpotAbout (Ent m, glm::vec3 e, glm::vec3 v, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_SpotAbout);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float k, yaw, c, t0;
	glm::vec3 at, v0;
	// if(r <= 0)
	if (r <= 0.0f)
	{
		// return e;
		return e;
	}
	// v_z = 0;
	v.z = 0.0f;
	// for(float k = 0; k < 4; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 4.0f))
			break;
		// float yaw = random() * 360;
		yaw = qbi::random () * 360.0f;
		// if(vlen(v) >= 60 && random() < 0.5)
		t0 = qbi::vlen (v) >= 60.0f;
		if (QI (t0))
		{
			t1 = qbi::random () < 0.5f;
		}
		if (t0 && t1)
		{
			// yaw = vectoyaw(v) + (random() - 0.5) * 120;
			t0 = bi::vectoyaw (v);
			t1 = qbi::random () - 0.5f;
			yaw = t0 + (t1 * 120.0f);
		}
		// makevectors('0 1 0' * yaw);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
		// traceline(e, e + v_forward * r * (0.4 + 0.6 * random()), TRUE, m);
		v0 = G->v_forward * r;
		t0 = 0.600000024f * qbi::random ();
		bi::traceline (e, e + (v0 * (0.400000006f + t0)), G->TRUE_, m);
		// vector at = trace_endpos - v_forward * min(24, vlen(trace_endpos - e));
		at = G->trace_endpos - (G->v_forward * qbi::min_ (24.0f, qbi::vlen (G->trace_endpos - e)));
		// traceline(at, at - '0 0 96', FALSE, m);
		bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 96.0f), G->cVR_OffHand, m);
		// if(trace_fraction < 1 && trace_ent == world)
		t1 = G->trace_ent == G->world;
		if ((G->trace_fraction < 1.0f) && t1)
		{
			// float c = pointcontents(trace_endpos + '0 0 1');
			c = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f));
			// if(c != CONTENT_LAVA && c != CONTENT_SLIME)
			t1 = c != G->CONTENT_SLIME_;
			if ((c != G->CONTENT_LAVA_) && t1)
			{
				// return at;
				return at;
			}
			// }
		}
		k = k + 1.0f;
	}
	// return e;
	return e;
}

// vr_stealth.qc:1383
glm::vec3 VR_Stealth_TrailSpot (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailSpot);
	// return VR_Stealth_SpotAbout(m, m.stl_trail_end, m.stl_trail_way, cvar_hget(cvarh_vr_nav_trail_search));
	return qc::VR_Stealth_SpotAbout (m, E (m)->stl_trail_end, E (m)->stl_trail_way, qbi::cvar_hget (G->cvarh_vr_nav_trail_search));
}

// vr_stealth.qc:1389
void VR_Stealth_TrailSearch (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailSearch);
	float t4 = F (80710); // (read before written on a path: the VM's slot)
	float there;
	int t0;
	glm::vec3 d, at;
	// vector d = m.stl_marker.origin - m.origin;
	d = E (E (m)->stl_marker)->origin - E (m)->origin;
	// float there = vlen('1 0 0' * d_x + '0 1 0' * d_y) < 48 && fabs(d_z) < 72;
	t0 = QI (qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * d.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * d.y)) < 48.0f);
	if (t0)
	{
		t4 = qbi::fabs (d.z) < 72.0f;
	}
	there = QF (t0) && t4;
	// if(!there && time < m.stl_trail_look)
	t0 = QI (!there);
	if (t0)
	{
		t4 = G->time < E (m)->stl_trail_look;
	}
	if (QF (t0) && t4)
	{
		// return;
		return;
	}
	// vector at = VR_Stealth_TrailSpot(m);
	at = qc::VR_Stealth_TrailSpot (m);
	// m.stl_trail_look = time + 1 + vlen(at - m.origin) / 60;
	t0 = QI (G->time + 1.0f);
	t4 = qbi::vlen (at - E (m)->origin) / 60.0f;
	t0 = QI (QF (t0) + t4);
	m.set (&qfields::stl_trail_look, QF (t0));
	// m.goalentity = VR_Stealth_MarkerAt(m, at);
	m.set (&qfields::goalentity, qc::VR_Stealth_MarkerAt (m, at));
	// };
}

// vr_stealth.qc:1402
void VR_Stealth_TrailTo (Ent m, float xStep, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailTo);
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// m.stl_trail = xStep;
	m.set (&qfields::stl_trail, xStep);
	// m.stl_trail_time = time;
	m.set (&qfields::stl_trail_time, G->time);
	// m.stl_walk_from = m.origin;
	m.set (&qfields::stl_walk_from, E (m)->origin);
	// if(xStep >= 3 && cvar_hget(cvarh_vr_nav_trail) && m.stl_marker != world && m.stl_marker.classname == "stl_marker")
	t0 = QI (xStep >= 3.0f);
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nav_trail);
	}
	t0 = QI (QF (t0) && F (OFS_RETURN));
	if (t0)
	{
		t1 = QI (E (m)->stl_marker != G->world);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker));
	}
	if (QF (t0) && QF (t1))
	{
		// m.stl_trail_end = m.stl_marker.origin;
		v0 = E (E (m)->stl_marker)->origin;
		m.set (&qfields::stl_trail_end, v0);
		// m.stl_trail_look = 0;
		m.set (&qfields::stl_trail_look, 0.0f);
		// if(cvar_hget(cvarh_vr_stealth_debug))
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f);
		if (t0)
		{
			// VR_Stealth_Log(m, sprintf("trail 3: searching about %v", m.stl_trail_end));
			bi::sprintf (qstr::trail_3_searching_about_v, E (m)->stl_trail_end);
			qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
		}
		// m.goalentity = m.stl_marker;
		m.set (&qfields::goalentity, E (m)->stl_marker);
		// VR_Stealth_TrailSearch(m);
		qc::VR_Stealth_TrailSearch (m);
		// return;
		return;
	}
	// if(xStep >= 3)
	if (xStep >= 3.0f)
	{
		// if(m.goalentity == m.stl_marker && m.stl_marker != world)
		t1 = E (m)->stl_marker.ofs ();
		t0 = QI (E (m)->goalentity.ofs () == t1);
		if (t0)
		{
			t1 = QI (E (m)->stl_marker != G->world);
		}
		if (QF (t0) && QF (t1))
		{
			// m.goalentity = m.enemy;
			m.set (&qfields::goalentity, E (m)->enemy);
		}
		// if(cvar_hget(cvarh_vr_stealth_debug))
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f);
		if (t0)
		{
			// VR_Stealth_Log(m, "trail 3: on at him");
			qc::VR_Stealth_Log (m, qstr::trail_3_on_at_him);
		}
		// return;
		return;
	}
	// if(xStep == 1)
	if (xStep == 1.0f)
	{
		// m.stl_trail_way = m.stl_lost_vel;
		m.set (&qfields::stl_trail_way, E (m)->stl_lost_vel);
	}
	// m.goalentity = VR_Stealth_MarkerAt(m, at);
	I (OFS_RETURN) = qc::VR_Stealth_MarkerAt (m, at).ofs ();
	m.set (&qfields::goalentity, Ent (I (OFS_RETURN)));
	// if(cvar_hget(cvarh_vr_stealth_debug))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f);
	if (t0)
	{
		// VR_Stealth_Log(m, sprintf("trail %g: to %v (his way %v)", xStep, at, m.stl_trail_way));
		bi::sprintf (qstr::trail_g_to_v_his_way, xStep, at, E (m)->stl_trail_way);
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
	// };
}

// vr_stealth.qc:1448
glm::vec3 VR_Stealth_Carry (Ent m, glm::vec3 p, glm::vec3 v, float left)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Carry);
	float speed, k, frac, a, t0;
	glm::vec3 dir, at, hit, n, next, ternary, slide, side, v0;
	bool t4;
	// float speed = vlen(v);
	speed = qbi::vlen (v);
	// vector dir = normalize(v);
	dir = qbi::normalize (v);
	// vector at = p;
	at = p;
	// for(float k = 0; k < 3 && left > 16; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		t4 = left > 16.0f;
		if (!((k < 3.0f) && t4))
			break;
		// traceline(at, at + dir * left, TRUE, m);
		bi::traceline (at, at + (dir * left), G->TRUE_, m);
		// vector hit = trace_endpos;
		hit = G->trace_endpos;
		// float frac = trace_fraction;
		frac = G->trace_fraction;
		// vector n = trace_plane_normal;
		n = G->trace_plane_normal;
		// n_z = 0;
		n.z = 0.0f;
		// left = left - vlen(hit - at);
		left = left - qbi::vlen (hit - at);
		// vector next = hit;
		next = hit;
		// if(frac < 1)
		if (frac < 1.0f)
		{
			// next = vlen(n) > 0.1 ? hit + normalize(n) * 24 : hit - dir * 24;
			t0 = qbi::vlen (n) > 0.100000001f;
			if (QI (t0))
			{
				v0 = qbi::normalize (n) * 24.0f;
				ternary = hit + v0;
			}
			else
			{
				ternary = hit - (dir * 24.0f);
			}
			next = ternary;
		}
		// traceline(next, next - '0 0 96', TRUE, m);
		bi::traceline (next, next - glm::vec3 (0.0f, 0.0f, 96.0f), G->TRUE_, m);
		// if(trace_fraction >= 1)
		if (G->trace_fraction >= 1.0f)
		{
			// break; // (off a ledge: it stays at the last spot with a floor)
			break;
		}
		// at = next;
		at = next;
		// if(frac >= 1 || vlen(n) <= 0.1)
		t0 = frac >= 1.0f;
		if (!QI (t0))
		{
			t4 = qbi::vlen (n) <= 0.100000001f;
		}
		if (t0 || t4)
		{
			// break;
			break;
		}
		// n = normalize(n);
		n = qbi::normalize (n);
		// vector slide = dir - n * (dir * n);
		slide = dir - (n * qdot (dir, n));
		// if(vlen(slide) < 0.35)
		t0 = qbi::vlen (slide) < 0.349999994f;
		if (QI (t0))
		{
			// vector side = '1 0 0' * (0 - n_y) + '0 1 0' * n_x;
			side = (glm::vec3 (1.0f, 0.0f, 0.0f) * (0.0f - n.y)) + (glm::vec3 (0.0f, 1.0f, 0.0f) * n.x);
			// traceline(at, at + side * left, TRUE, m);
			bi::traceline (at, at + (side * left), G->TRUE_, m);
			// float a = trace_fraction;
			a = G->trace_fraction;
			// traceline(at, at - side * left, TRUE, m);
			bi::traceline (at, at - (side * left), G->TRUE_, m);
			// if(trace_fraction > a || (trace_fraction == a && slide * side < 0))
			t0 = G->trace_fraction > a;
			if (!QI (t0))
			{
				t4 = G->trace_fraction == a && qdot (slide, side) < 0.0f;
			}
			if (t0 || t4)
			{
				// side = '0 0 0' - side;
				side = glm::vec3 (0.0f, 0.0f, 0.0f) - side;
			}
			// slide = side;
			slide = side;
		}
		// dir = normalize(slide);
		dir = qbi::normalize (slide);
		// }
		k = k + 1.0f;
	}
	// stl_ahead_way = dir * speed;
	G->stl_ahead_way = dir * speed;
	// return at;
	return at;
}

// vr_stealth.qc:1500
glm::vec3 VR_Stealth_TrailAhead (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailAhead);
	float t2 = F (80710); // (read before written on a path: the VM's slot)
	float ahead, carry, ternary, t0;
	glm::vec3 v, v0;
	// float ahead = cvar_hget(cvarh_vr_stealth_chase_predict);
	ahead = qbi::cvar_hget (G->cvarh_vr_stealth_chase_predict);
	// vector v = m.stl_lost_vel;
	v = E (m)->stl_lost_vel;
	// v_z = 0;
	v.z = 0.0f;
	// stl_ahead_way = v;
	G->stl_ahead_way = v;
	// float carry = cvar_hget(cvarh_vr_nav_trail) ? cvar_hget(cvarh_vr_nav_trail_carry) : 0;
	t0 = qbi::cvar_hget (G->cvarh_vr_nav_trail) != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_nav_trail_carry);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	carry = ternary;
	// if(carry > 0 && vlen(v) >= 60 && !m.stl_lost_via)
	t0 = carry > 0.0f;
	if (QI (t0))
	{
		t2 = qbi::vlen (v) >= 60.0f;
	}
	if ((t0 && t2) && !E (m)->stl_lost_via)
	{
		// return VR_Stealth_Carry(m, m.stl_lost_at, v, min(vlen(v) * carry, 1500));
		return qc::VR_Stealth_Carry (m, E (m)->stl_lost_at, v, qbi::min_ (qbi::vlen (v) * carry, 1500.0f));
	}
	// if(ahead <= 0 || vlen(v) < 60 || m.stl_lost_via)
	t0 = ahead <= 0.0f || qbi::vlen (v) < 60.0f;
	if (t0 || E (m)->stl_lost_via)
	{
		// return m.stl_lost_at;
		return E (m)->stl_lost_at;
	}
	// traceline(m.stl_lost_at, m.stl_lost_at + v * ahead, TRUE, m);
	bi::traceline (E (m)->stl_lost_at, E (m)->stl_lost_at + (v * ahead), G->TRUE_, m);
	// return trace_endpos - normalize(v) * 16;
	v0 = qbi::normalize (v) * 16.0f;
	return G->trace_endpos - v0;
}

// vr_stealth.qc:1521
void VR_Stealth_Teleported (Ent p, Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Teleported);
	// p.stl_tele_time = time;
	p.set (&qfields::stl_tele_time, G->time);
	// p.stl_tele_gate = t;
	p.set (&qfields::stl_tele_gate, t);
	// p.stl_tele_to = p.origin;
	p.set (&qfields::stl_tele_to, E (p)->origin);
	// };
}

// vr_stealth.qc:1534
Ent VR_Stealth_TrailGate (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TrailGate);
	float w, image, dt, ternary, t0;
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int p;
	glm::vec3 v0;
	// float w = cvar_hget(cvarh_vr_stealth_chase_tele);
	w = qbi::cvar_hget (G->cvarh_vr_stealth_chase_tele);
	// entity p = m.enemy;
	p = E (m)->enemy.ofs ();
	// if(w <= 0 || p.classname != "player" || p.stl_tele_gate == world || m.stl_lost_via > 0)
	t0 = w <= 0.0f;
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
		// return world;
		return G->world;
	}
	// if(p.stl_tele_gate.classname != "trigger_teleport" || p.stl_tele_gate.solid != SOLID_TRIGGER)
	t0 = QCPP_SNE (E (E (p)->stl_tele_gate)->classname, qstr::trigger_teleport);
	if (!QI (t0))
	{
		t1 = QI (E (E (p)->stl_tele_gate)->solid != G->TRUE_);
	}
	if (t0 || QF (t1))
	{
		// p.stl_tele_gate = world;
		Ent (p).set (&qfields::stl_tele_gate, G->world);
		// return world;
		return G->world;
	}
	// float image = m.stl_lost_via < 0;
	image = E (m)->stl_lost_via < 0.0f;
	// if(image && (!cvar_hget(cvarh_vr_nav_trail) ||
	t0 = image != 0.0f;
	if (QI (t0))
	{
		t0 = !qbi::cvar_hget (G->cvarh_vr_nav_trail);
		if (!QI (t0))
		{
			// vlen(VR_Stealth_GateMid(p.stl_tele_gate) - VR_Stealth_WayTo(m.stl_lost_at, m.stl_lost_via)) > 128))
			v0 = qc::VR_Stealth_GateMid (E (p)->stl_tele_gate);
			t1 = QI (qbi::vlen (v0 - qc::VR_Stealth_WayTo (E (m)->stl_lost_at, E (m)->stl_lost_via)) > 128.0f);
		}
		t0 = t0 || QF (t1);
	}
	if (image && t0)
	{
		// return world;
		return G->world;
	}
	// float dt = p.stl_tele_time - m.stl_lost_time;
	t1 = QI (E (m)->stl_lost_time);
	dt = E (p)->stl_tele_time - QF (t1);
	// if(dt > w || dt < ((m.stl_lost_seen && !image) ? -0.2 : 0 - w))
	t0 = dt > w;
	if (!QI (t0))
	{
		t1 = QI (E (m)->stl_lost_seen);
		if (QF (t1) && (!image))
		{
			ternary = -0.200000003f;
		}
		else
		{
			ternary = 0.0f - w;
		}
		t1 = QI (dt < ternary);
	}
	if (t0 || QF (t1))
	{
		// return world;
		return G->world;
	}
	// if(!VR_TeleportTakes(p.stl_tele_gate, m))
	t0 = qc::VR_TeleportTakes (E (p)->stl_tele_gate, m);
	if (!QI (t0))
	{
		// return world;
		return G->world;
	}
	// return p.stl_tele_gate;
	return E (p)->stl_tele_gate;
}

// vr_stealth.qc:1571
glm::vec3 VR_Stealth_GateMid (Ent t)
{
	const FnFrame frame (fnum::VR_Stealth_GateMid);
	glm::vec3 c;
	// vector c = (t.absmin + t.absmax) * 0.5;
	c = (E (t)->absmin + E (t)->absmax) * 0.5f;
	// c_z = min(c_z, t.absmin_z + 24);
	c.z = qbi::min_ (c.z, E (t)->absmin.z + 24.0f);
	// return c;
	return c;
}

// vr_stealth.qc:1578
void VR_Stealth_Trail (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Trail);
	float there, way, carry, ternary, t0;
	int t4 = I (80710); // (read before written on a path: the VM's slot)
	int ternary_77507;
	glm::vec3 d, ahead;
	// if(!cvar_hget(cvarh_vr_stealth_chase_trail))
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_chase_trail);
	if (!QI (t0))
	{
		// VR_Stealth_TrailOff(m);
		qc::VR_Stealth_TrailOff (m);
		// return;
		return;
	}
	// if(m.stl_trail == 0)
	if (E (m)->stl_trail == 0.0f)
	{
		// m.stl_trail_gate = VR_Stealth_TrailGate(m);
		I (OFS_RETURN) = qc::VR_Stealth_TrailGate (m).ofs ();
		m.set (&qfields::stl_trail_gate, Ent (I (OFS_RETURN)));
		// if(m.stl_trail_gate != world)
		if (E (m)->stl_trail_gate != G->world)
		{
			// VR_Stealth_TrailTo(m, 1, m.enemy.stl_tele_to);
			qc::VR_Stealth_TrailTo (m, 1.0f, E (E (m)->enemy)->stl_tele_to);
			// if(cvar_hget(cvarh_vr_stealth_debug))
			t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f;
			if (QI (t0))
			{
				// VR_Stealth_Log(m, sprintf("trail 1: through his teleporter at %v", VR_Stealth_GateMid(m.stl_trail_gate)));
				QSETV (OFS_RETURN, qc::VR_Stealth_GateMid (E (m)->stl_trail_gate));
				bi::sprintf (qstr::trail_1_through_his_teleporter_at, QV (OFS_RETURN));
				qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
			}
			// return;
			return;
		}
		// VR_Stealth_TrailTo(m, 1, VR_Stealth_WayTo(m.stl_lost_at, m.stl_lost_via));
		QSETV (OFS_RETURN, qc::VR_Stealth_WayTo (E (m)->stl_lost_at, E (m)->stl_lost_via));
		qc::VR_Stealth_TrailTo (m, 1.0f, QV (OFS_RETURN));
		// return;
		return;
	}
	// if(m.stl_trail_gate == world && m.enemy.stl_tele_time > m.stl_trail_time)
	t0 = E (m)->stl_trail_gate == G->world;
	if (QI (t0))
	{
		t4 = QI (E (E (m)->enemy)->stl_tele_time > E (m)->stl_trail_time);
	}
	if (t0 && QF (t4))
	{
		// m.stl_trail_gate = VR_Stealth_TrailGate(m);
		I (OFS_RETURN) = qc::VR_Stealth_TrailGate (m).ofs ();
		m.set (&qfields::stl_trail_gate, Ent (I (OFS_RETURN)));
		// if(m.stl_trail_gate != world)
		if (E (m)->stl_trail_gate != G->world)
		{
			// VR_Stealth_TrailTo(m, 1, m.enemy.stl_tele_to);
			qc::VR_Stealth_TrailTo (m, 1.0f, E (E (m)->enemy)->stl_tele_to);
			// if(cvar_hget(cvarh_vr_stealth_debug))
			t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f;
			if (QI (t0))
			{
				// VR_Stealth_Log(m, sprintf("trail 1: on through his teleporter at %v", VR_Stealth_GateMid(m.stl_trail_gate)));
				QSETV (OFS_RETURN, qc::VR_Stealth_GateMid (E (m)->stl_trail_gate));
				bi::sprintf (qstr::trail_1_on_through_his_teleporter, QV (OFS_RETURN));
				qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
			}
			// return;
			return;
		}
		// if(m.stl_trail >= 3)
	}
	if (E (m)->stl_trail >= 3.0f)
	{
		// if(m.goalentity == m.stl_marker && m.stl_marker != world && cvar_hget(cvarh_vr_nav_trail))
		t4 = E (m)->stl_marker.ofs ();
		t0 = E (m)->goalentity.ofs () == t4;
		if (QI (t0))
		{
			t4 = QI (E (m)->stl_marker != G->world);
		}
		if ((t0 && QF (t4)) && qbi::cvar_hget (G->cvarh_vr_nav_trail))
		{
			// VR_Stealth_TrailSearch(m);
			qc::VR_Stealth_TrailSearch (m);
		}
		// return;
		return;
	}
	// vector d = m.stl_marker.origin - m.origin;
	d = E (E (m)->stl_marker)->origin - E (m)->origin;
	// float there = vlen('1 0 0' * d_x + '0 1 0' * d_y) < 48 && fabs(d_z) < 72;
	t0 = qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * d.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * d.y)) < 48.0f;
	if (QI (t0))
	{
		t4 = QI (qbi::fabs (d.z) < 72.0f);
	}
	there = t0 && QF (t4);
	// float way = vlen(m.stl_marker.origin - m.stl_walk_from) / 60;
	way = qbi::vlen (E (E (m)->stl_marker)->origin - E (m)->stl_walk_from) / 60.0f;
	// if(m.stl_trail_gate != world)
	if (E (m)->stl_trail_gate != G->world)
	{
		// way = vlen(VR_Stealth_GateMid(m.stl_trail_gate) - m.stl_walk_from) / 60 + cvar_hget(cvarh_vr_nav_tele_time);
		QSETV (OFS_RETURN, qc::VR_Stealth_GateMid (E (m)->stl_trail_gate));
		t0 = qbi::vlen (QV (OFS_RETURN) - E (m)->stl_walk_from) / 60.0f;
		way = t0 + qbi::cvar_hget (G->cvarh_vr_nav_tele_time);
	}
	// float carry = cvar_hget(cvarh_vr_nav_trail) ? cvar_hget(cvarh_vr_nav_trail_carry) : 0;
	t0 = qbi::cvar_hget (G->cvarh_vr_nav_trail) != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_nav_trail_carry);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	carry = ternary;
	// if(m.stl_trail == 2 && carry > 0)
	t4 = QI (carry > 0.0f);
	if ((E (m)->stl_trail == 2.0f) && QF (t4))
	{
		// way = min(way, carry);
		way = qbi::min_ (way, carry);
	}
	// if(!there && time - m.stl_trail_time < 1 + way)
	t0 = !there;
	if (QI (t0))
	{
		t4 = QI ((G->time - E (m)->stl_trail_time) < (1.0f + way));
	}
	if (t0 && QF (t4))
	{
		// return;
		return;
	}
	// if(m.stl_trail == 2 && carry > 0 && !there && m.stl_marker.classname == "stl_marker")
	t0 = (E (m)->stl_trail == 2.0f) && (carry > 0.0f);
	t4 = QI (!there);
	t0 = t0 && QF (t4);
	if (QI (t0))
	{
		t4 = QI (QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker));
	}
	if (t0 && QF (t4))
	{
		// VR_Stealth_MarkerAt(m, m.origin);
		qc::VR_Stealth_MarkerAt (m, E (m)->origin);
	}
	// if(m.stl_trail_gate != world)
	if (E (m)->stl_trail_gate != G->world)
	{
		// if(cvar_hget(cvarh_vr_stealth_debug))
		t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f;
		if (QI (t0))
		{
			// VR_Stealth_Log(m, sprintf("trail 1 through his teleporter: %s", there ? "came out" : "not through in time"));
			if (there != 0.0f)
			{
				ternary_77507 = qstr::came_out.id ();
			}
			else
			{
				ternary_77507 = qstr::not_through_in_time.id ();
			}
			bi::sprintf (qstr::trail_1_through_his_teleporter_s, ternary_77507);
			qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
		}
		// m.stl_trail_gate = world;
		m.set (&qfields::stl_trail_gate, G->world);
		// VR_Stealth_TrailTo(m, 3, VEC_ORIGIN);
		qc::VR_Stealth_TrailTo (m, 3.0f, G->VEC_ORIGIN_);
		// return;
		return;
	}
	// if(m.stl_trail == 1)
	if (E (m)->stl_trail == 1.0f)
	{
		// vector ahead = VR_Stealth_TrailAhead(m);
		ahead = qc::VR_Stealth_TrailAhead (m);
		// if(vlen(ahead - m.stl_lost_at) > 32)
		t0 = qbi::vlen (ahead - E (m)->stl_lost_at) > 32.0f;
		if (QI (t0))
		{
			// m.stl_trail_way = stl_ahead_way;
			m.set (&qfields::stl_trail_way, G->stl_ahead_way);
			// VR_Stealth_TrailTo(m, 2, ahead);
			qc::VR_Stealth_TrailTo (m, 2.0f, ahead);
			// return;
			return;
		}
		// VR_Stealth_TrailTo(m, 3, VEC_ORIGIN);
	}
	qc::VR_Stealth_TrailTo (m, 3.0f, G->VEC_ORIGIN_);
	// };
}

// vr_stealth.qc:1670
float VR_Stealth_LoseNow (float xVis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_LoseNow);
	const Ent self = game::self ();
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float dt, give, far_, via;
	int t0;
	glm::vec3 at, v0, v1;
	if (xVis != 0.0f && self->stl_relay != 0.0f)
	{
		self.set (&qfields::stl_relay, 0.0f); // QVR hearing: it sees its foe itself now
	}
	// if(self.enemy.classname != "player" || !cvar_hget(cvarh_vr_stealth_lose) || !VR_Stealth_Applies(self))
	t0 = QI (QCPP_SNE (E (self->enemy)->classname, qstr::player));
	if (!t0)
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_stealth_lose);
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = !qc::VR_Stealth_Applies (G->self);
	}
	if (QF (t0) || t1)
	{
		// if(self.stl_trail)
		if (self->stl_trail != 0.0f)
		{
			// VR_Stealth_TrailOff(self);
			qc::VR_Stealth_TrailOff (G->self);
		}
		// return FALSE;
		return 0.0f;
	}
	// if(xVis && self.stl_trail && self.stl_trail_gate != world && self.vr_ai_gate > 0 && cvar_hget(cvarh_vr_nav_trail))
	t0 = QI (xVis && self->stl_trail);
	if (t0)
	{
		t1 = self->stl_trail_gate != G->world;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = self->vr_ai_gate > 0.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nav_trail);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// self.stl_lost_time = time;
		self.set (&qfields::stl_lost_time, G->time);
		// self.stl_lost_seen = 1;
		self.set (&qfields::stl_lost_seen, 1.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(xVis || !self.stl_lost_time)
	t0 = QI (xVis != 0.0f);
	if (!t0)
	{
		t0 = QI (!self->stl_lost_time);
	}
	if (xVis || QF (t0))
	{
		// float dt = time - self.stl_lost_time;
		dt = G->time - self->stl_lost_time;
		// if(self.stl_lost_time && dt > 0.01 && dt < 0.5)
		t0 = QI (self->stl_lost_time);
		t0 = QI (QF (t0) && (dt > 0.00999999978f));
		if (QF (t0) && (dt < 0.5f))
		{
			// self.stl_lost_vel = self.stl_lost_vel * 0.6 + (self.enemy.origin - self.stl_lost_org) * (0.4 / dt);
			v1 = E (self->enemy)->origin - self->stl_lost_org;
			v0 = (self->stl_lost_vel * 0.600000024f) + (v1 * (0.400000006f / dt));
			self.set (&qfields::stl_lost_vel, v0);
			// else if(self.stl_lost_time && dt >= 0.5 && dt < 1.5 && self.stl_lost_seen && cvar_hget(cvarh_vr_nav_trail_carry) > 0)
		}
		else
		{
			t0 = QI (self->stl_lost_time);
			t0 = QI (QF (t0) && (dt >= 0.5f));
			t0 = QI (QF (t0) && (dt < 1.5f));
			t1 = self->stl_lost_seen;
			t0 = QI (QF (t0) && t1);
			if (t0)
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_nav_trail_carry) > 0.0f;
			}
			if (QF (t0) && t1)
			{
				// self.stl_lost_vel = (self.enemy.origin - self.stl_lost_org) * (1 / dt);
				v0 = E (self->enemy)->origin - self->stl_lost_org;
				v0 = v0 * (1.0f / dt);
				self.set (&qfields::stl_lost_vel, v0);
				// else
				// self.stl_lost_vel = '0 0 0';
			}
			else
			{
				self.set (&qfields::stl_lost_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
				// self.stl_lost_org = self.enemy.origin;
			}
		}
		v0 = E (self->enemy)->origin;
		self.set (&qfields::stl_lost_org, v0);
		// self.stl_lost_time = time;
		self.set (&qfields::stl_lost_time, G->time);
		// self.stl_lost_at = self.enemy.origin;
		v0 = E (self->enemy)->origin;
		self.set (&qfields::stl_lost_at, v0);
		// self.stl_lost_via = 0;
		self.set (&qfields::stl_lost_via, 0.0f);
		// self.stl_lost_seen = xVis;
		self.set (&qfields::stl_lost_seen, xVis);
		// if(xVis && self.vr_ai_gate > 0 && cvar_hget(cvarh_vr_stealth_gates)) // (seen through a teleporter: his image there)
		t0 = QI (xVis != 0.0f);
		if (t0)
		{
			t0 = QI (self->vr_ai_gate > 0.0f);
		}
		t0 = QI (xVis && QF (t0));
		if (t0)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_stealth_gates);
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			// self.stl_lost_at = VR_AI_Origin(self.enemy);
			QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
			self.set (&qfields::stl_lost_at, QV (OFS_RETURN));
			// self.stl_lost_via = VR_Stealth_Via(self.vr_ai_gate);
			F (OFS_RETURN) = qc::VR_Stealth_Via (self->vr_ai_gate);
			self.set (&qfields::stl_lost_via, F (OFS_RETURN));
		}
		// if(self.stl_trail)
		if (self->stl_trail != 0.0f)
		{
			// VR_Stealth_TrailOff(self);
			qc::VR_Stealth_TrailOff (G->self);
		}
		// return FALSE;
		return 0.0f;
	}
	// float give = cvar_hget(cvarh_vr_stealth_lose_time);
	give = qbi::cvar_hget (G->cvarh_vr_stealth_lose_time);
	// float far = cvar_hget(cvarh_vr_stealth_lose_far);
	far_ = qbi::cvar_hget (G->cvarh_vr_stealth_lose_far);
	// if(far > 0 && self.stl_trail_gate == world && vlen(self.enemy.origin - self.origin) > far)
	t0 = QI (far_ > 0.0f);
	if (t0)
	{
		t1 = self->stl_trail_gate == G->world;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = qbi::vlen (E (self->enemy)->origin - self->origin) > far_;
	}
	if (QF (t0) && t1)
	{
		// give = give * 0.25;
		give = give * 0.25f;
	}
	// if(time - self.stl_lost_time < give)
	if ((G->time - self->stl_lost_time) < give)
	{
		// VR_Stealth_Trail(self);
		qc::VR_Stealth_Trail (G->self);
		// return FALSE;
		return 0.0f;
	}
	// vector at = self.stl_lost_at;
	at = self->stl_lost_at;
	// float via = self.stl_lost_via;
	via = self->stl_lost_via;
	// if(self.stl_trail >= 3)
	if (self->stl_trail >= 3.0f)
	{
		// at = self.origin;
		at = self->origin;
		// via = 0;
		via = 0.0f;
		// else if(self.stl_trail == 2)
	}
	else if (self->stl_trail == 2.0f)
	{
		// at = self.stl_marker.origin;
		at = E (self->stl_marker)->origin;
		// via = 0;
		via = 0.0f;
	}
	// if(cvar_hget(cvarh_vr_stealth_debug))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f);
	if (t0)
	{
		// VR_Stealth_Log(self, sprintf("lost him (%.1f s unseen, trail %g)", time - self.stl_lost_time, self.stl_trail));
		bi::sprintf (qstr::lost_him_1f_s_unseen_trail, G->time - self->stl_lost_time, self->stl_trail);
		qc::VR_Stealth_Log (G->self, Str (Str (QI (F (OFS_RETURN)))));
	}
	// self.stl_trail = 0;
	self.set (&qfields::stl_trail, 0.0f);
	// self.stl_trail_gate = world;
	self.set (&qfields::stl_trail_gate, G->world);
	// self.enemy = self.oldenemy = self.goalentity = self.movetarget = world;
	self.set (&qfields::movetarget, G->world);
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::oldenemy, G->world);
	self.set (&qfields::enemy, G->world);
	// VR_Stealth_SetPath(self, world); // (AD support: AD's own path field)
	qc::VR_Stealth_SetPath (G->self, G->world);
	// VR_Stealth_AlertVia(self, at, via, STL_A_LOST, 3, FALSE);
	qc::VR_Stealth_AlertVia (G->self, at, via, G->QVR_PARTICLE_PRESET_CONTACTSPARKS_, 3.0f, G->cVR_OffHand);
	// return TRUE;
	return G->TRUE_;
}

// vr_stealth.qc:1761
float VR_Stealth_Lose (float xVis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Lose);
	float r;
	bool t0;
	// if(VR_ARENA_NavOn()) { return FALSE; }
	t0 = qc::VR_ARENA_NavOn () != 0.0f;
	if (t0)
	{
		return 0.0f;
	}
	// stealthprofile(1);
	bi::stealthprofile (1.0f);
	// float r = VR_Stealth_LoseNow(xVis);
	r = qc::VR_Stealth_LoseNow (xVis);
	// stealthprofile(0);
	bi::stealthprofile (0.0f);
	// return r;
	return r;
}

// vr_stealth.qc:1779
void VR_Stealth_Noise (glm::vec3 org, float range, Ent src, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Noise);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t0;
	int ev;
	// if(range < 16 || !VR_Stealth_On() || !cvar_hget(cvarh_vr_stealth_noise))
	t0 = range < 16.0f;
	if (!QI (t0))
	{
		t1 = !qc::VR_Stealth_On ();
	}
	if ((t0 || t1) || !qbi::cvar_hget (G->cvarh_vr_stealth_noise))
	{
		// return;
		return;
	}
	// if(src.classname == "player")
	if (QCPP_SEQ (E (src)->classname, qstr::player))
	{
		// if(src.flags & FL_NOTARGET)
		if ((float)((int)E (src)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// return; // (notarget: the monsters pay him no heed, Quake's cheat; his blasts are still heard)
			return;
		}
		// if(time - src.stl_loud_time > 0.5 || range > src.stl_loud)
		if ((G->time - E (src)->stl_loud_time) > 0.5f || range > E (src)->stl_loud)
		{
			// src.stl_loud = range;
			src.set (&qfields::stl_loud, range);
			// src.stl_loud_time = time;
			src.set (&qfields::stl_loud_time, G->time);
		}
		// if(cvar_hget(cvarh_vr_stealth_debug) >= 2)
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug) >= 2.0f;
	if (QI (t0))
	{
		// bprint(sprintf("stealth: %.2f noise %g, range %.0f, at %v (%s)\n", time, kind, range, org, src.classname));
		bi::bprint (bi::sprintf (qstr::stealth_2f_noise_g_range_0f, G->time, kind, range, org, E (src)->classname.bits ()));
	}
	// entity ev = spawn();
	ev = bi::spawn ().ofs ();
	// ev.classname = "stl_noise";
	Ent (ev).set (&qfields::classname, qstr::stl_noise);
	// setorigin(ev, org);
	bi::setorigin (Ent (ev), org);
	// ev.owner = src;
	Ent (ev).set (&qfields::owner, src);
	// ev.dmg = range;
	Ent (ev).set (&qfields::dmg, range);
	// ev.cnt = kind;
	Ent (ev).set (&qfields::cnt, kind);
	// ev.think = VR_Stealth_NoiseThink;
	Ent (ev).set (&qfields::think, G->VR_Stealth_NoiseThink);
	// ev.nextthink = time;
	Ent (ev).set (&qfields::nextthink, G->time);
	// };
}

// vr_stealth.qc:1812
Ent VR_Stealth_Gather (glm::vec3 org, float rad)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Gather);
	QVR_TRACY_SCOPE (tracyZone, "game: stealth gather");
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t0;
	int first, last, e;
	// entity first = world;
	first = G->world.ofs ();
	// entity last = world;
	last = G->world.ofs ();
	// for(entity e = findradius(org, rad); e; e = e.chain)
	RadiusList inRange (org, rad);
	e = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!(e.flags & FL_MONSTER) || e.health <= 0)
		t0 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		if (!QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// continue;
			// e.stl_next = world;
		}
		else
		{
			Ent (e).set (&qfields::stl_next, G->world);
			// if(last)
			if (last)
			{
				// last.stl_next = e;
				Ent (last).set (&qfields::stl_next, Ent (e));
				// else
				// first = e;
			}
			else
			{
				first = e;
				// last = e;
			}
			last = e;
			// }
		}
		e = inRange.next ();
	}
	// return first;
	return Ent (first);
}

// vr_stealth.qc:1836
float VR_Stealth_InLiquid (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_InLiquid);
	float c, t0;
	// float c = pointcontents(v);
	c = bi::pointcontents (v);
	// return c == CONTENT_WATER || c == CONTENT_SLIME || c == CONTENT_LAVA;
	t0 = (c == G->CONTENT_WATER_) || (c == G->CONTENT_SLIME_);
	return t0 || (c == G->CONTENT_LAVA_);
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
		qc::VR_Stealth_Line (org, org + dir * cornerRay, G->TRUE_, Ent (ig));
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
		qc::VR_Stealth_Line (corners.at[best], ear, G->TRUE_, Ent (ig));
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
	float f, ternary_77510, t0, t1;
	int ig, ternary;
	// float f = 1;
	f = 1.0f;
	// if(VR_Stealth_InLiquid(org) != VR_Stealth_InLiquid(ear))
	t0 = qc::VR_Stealth_InLiquid (org);
	t0 = t0 != qc::VR_Stealth_InLiquid (ear);
	if (QI (t0))
	{
		// f = cvar_hget(cvarh_vr_stealth_noise_wall);
		f = qbi::cvar_hget (G->cvarh_vr_stealth_noise_wall);
	}
	// entity ig = src != world ? src : m;
	if (src != G->world)
	{
		ternary = src.ofs ();
	}
	else
	{
		ternary = m.ofs ();
	}
	ig = ternary;
	// VR_Stealth_Line(org, ear, TRUE, ig);
	qc::VR_Stealth_Line (org, ear, G->TRUE_, Ent (ig));
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// return f * (pvsvisible(ear, org) ? cvar_hget(cvarh_vr_stealth_noise_wall) : cvar_hget(cvarh_vr_stealth_noise_solid));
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
		else if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_stealth_noise_wall);
			ternary_77510 = t0;
		}
		else
		{
			ternary_77510 = qbi::cvar_hget (G->cvarh_vr_stealth_noise_solid);
		}
		return f * ternary_77510;
	}
	// VR_Stealth_Line(org, ear, FALSE, ig);
	qc::VR_Stealth_Line (org, ear, G->cVR_OffHand, Ent (ig));
	// if(trace_fraction < 1 && trace_ent != m && trace_ent != world && !(trace_ent.flags & (FL_MONSTER | FL_CLIENT)))
	t0 = (G->trace_fraction < 1.0f) && (G->trace_ent != m);
	t1 = G->trace_ent != G->world;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !(float)((int)E (G->trace_ent)->flags & (int)40.0f);
	}
	if (t0 && t1)
	{
		// return f * cvar_hget(cvarh_vr_stealth_noise_absorb);
		t0 = f * qbi::cvar_hget (G->cvarh_vr_stealth_noise_absorb);
		return t0;
	}
	// return f;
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
	// return VR_Stealth_NoiseLine(org, m.origin + m.view_ofs, m, src);
	return qc::VR_Stealth_NoiseLine (org, E (m)->origin + E (m)->view_ofs, m, src);
}

// vr_stealth.qc:1878
void VR_Stealth_NoiseGates (glm::vec3 org, float range, Ent src, float kind, float own)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_NoiseGates);
	QVR_TRACY_SCOPE (tracyZone, "game: stealth noise gates");
	float t1 = F (77540); // (read before written on a path: the VM's slot)
	float count, ternary, g_, b, a, d, reach, f, ternary_77533, spotted, t0;
	int t2 = I (80711); // (read before written on a path: the VM's slot)
	int e;
	glm::vec3 n, mid, img, ear, cross, p, ternary_77536, v0;
	// float count = cvar_hget(cvarh_vr_stealth_gates) ? portal_ai_gateinfo(0, 0) : 0;
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_gates) != 0.0f;
	if (QI (t0))
	{
		t0 = bi::portal_ai_gateinfo (0.0f, 0.0f);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	count = ternary;
	// for(float g = 1; g <= count; g++)
	g_ = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(g_ <= count))
			break;
		// if((portal_ai_gateinfo(g, 1) & 3) != 3)
		t0 = (float)((int)bi::portal_ai_gateinfo (g_, 1.0f) & (int)3.0f);
		if (t0 != 3.0f)
		{
			// continue; // (shut, or no real exit: a one-way Quake teleport's destination isn't an opening)
			// vector n = portal_ai_gate(g, 1, VEC_ORIGIN);
		}
		else
		{
			n = bi::portal_ai_gate (g_, 1.0f, G->VEC_ORIGIN_);
			// vector mid = portal_ai_gate(g, 0, VEC_ORIGIN);
			mid = bi::portal_ai_gate (g_, 0.0f, G->VEC_ORIGIN_);
			// vector img = portal_ai_map(g, org, FALSE);
			img = bi::portal_ai_map (g_, org, G->cVR_OffHand);
			// float b = (img - mid) * n;
			b = qdot (img - mid, n);
			// if(b >= 0 || vlen(portal_ai_gate(g, 2, img) - img) >= range * 1.6)
			t0 = b >= 0.0f;
			if (!QI (t0))
			{
				F (OFS_RETURN) = qbi::vlen (bi::portal_ai_gate (g_, 2.0f, img) - img);
				t1 = F (OFS_RETURN) >= (range * 1.60000002f);
			}
			if (t0 || t1)
			{
				// continue; // (not beyond this gate, or out of reach of it)
				// for(entity e = VR_Stealth_Gather(img, range * 1.6); e; e = e.stl_next)
			}
			else
			{
				e = qc::VR_Stealth_Gather (img, range * 1.60000002f).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!e)
						break;
					// if(e.enemy != world || !VR_Stealth_Applies(e) || VR_Stealth_Ambusher(e))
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
						// continue;
						// vector ear = e.origin + e.view_ofs;
					}
					else
					{
						ear = E (e)->origin + E (e)->view_ofs;
						// float a = (ear - mid) * n;
						a = qdot (ear - mid, n);
						// if(a <= 0)
						if (a <= 0.0f)
						{
							// continue; // (not on the gate's side)
							// vector cross = ear + (img - ear) * (a / (a - b));
						}
						else
						{
							cross = ear + ((img - ear) * (a / (a - b)));
							// vector p = portal_ai_gate(g, 2, cross);
							p = bi::portal_ai_gate (g_, 2.0f, cross);
							// float d = vlen(ear - p) + vlen(p - img);
							t0 = qbi::vlen (ear - p);
							d = t0 + qbi::vlen (p - img);
							// float reach = range * VR_Stealth_Hearing(e);
							reach = range * qc::VR_Stealth_Hearing (Ent (e));
							// if(reach < d)
							if (reach < d)
							{
								// continue;
								// float f = vlen(p - cross) > 1 ? cvar_hget(cvarh_vr_stealth_noise_wall) : 1;
							}
							else
							{
								t0 = qbi::vlen (p - cross) > 1.0f;
								if (QI (t0))
								{
									t0 = qbi::cvar_hget (G->cvarh_vr_stealth_noise_wall);
									ternary_77533 = t0;
								}
								else
								{
									ternary_77533 = 1.0f;
								}
								f = ternary_77533;
								// f = f * VR_Stealth_NoiseLine(p + n * 2, ear, e, src);
								f = f * qc::VR_Stealth_NoiseLine (p + (n * 2.0f), ear, Ent (e), src);
								// f = f * VR_Stealth_NoiseLine(org, portal_ai_gate(g, 3, p - n * 2), world, src);
								bi::portal_ai_gate (g_, 3.0f, p - (n * 2.0f));
								f = f * qc::VR_Stealth_NoiseLine (org, QV (OFS_RETURN), G->world, src);
								// reach = reach * f;
								reach = reach * f;
								// if(reach < d || (e.stl_heard == time && e.stl_heard_src == src && e.stl_state == STL_ALERT &&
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
										t2 = QI (E (e)->stl_state == G->TRUE_);
									}
									t1 = t1 && QF (t2);
									if (QI (t1))
									{
										// reach / max(1, d) <= e.stl_alert_power))
										t2 = QI (reach / qbi::max_ (1.0f, d));
										t2 = QI (QF (t2) <= E (e)->stl_alert_power);
									}
									t1 = t1 && QF (t2);
								}
								if (t0 || t1)
								{
									// continue; // (out of reach this way, or heard as loud the other way)
									// e.stl_heard = time;
								}
								else
								{
									Ent (e).set (&qfields::stl_heard, G->time);
									// e.stl_heard_kind = kind;
									Ent (e).set (&qfields::stl_heard_kind, kind);
									// e.stl_heard_src = src;
									Ent (e).set (&qfields::stl_heard_src, src);
									// if(cvar_hget(cvarh_vr_stealth_debug) >= 2)
									t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug) >= 2.0f;
									if (QI (t0))
									{
										// e.classname, kind, range, g, d, reach));
										bi::bprint (bi::sprintf (qstr::stealth_2f_s_hears_noise_g,
										                         G->time,
										                         E (e)->classname.bits (),
										                         kind,
										                         range,
										                         g_,
										                         d,
										                         reach));
									}
									// float spotted = FALSE;
									spotted = 0.0f;
									// if(own)
									if (own != 0.0f)
									{
										// entity os = self;
										// self = e;
										const SelfScope selfScope {Ent (e)};
										// spotted = (!(src.flags & FL_NOTARGET) && !(src.items & IT_INVISIBILITY) && visible(src));
										t0 = !(float)((int)E (src)->flags & (int)G->VR_HANDGUARD_MAIN_);
										if (QI (t0))
										{
											t1 = !(float)((int)E (src)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
										}
										t0 = t0 && t1;
										if (QI (t0))
										{
											F (OFS_RETURN) = qc::visible (game::self (), src);
										}
										spotted = t0 && F (OFS_RETURN);
										// self = os;
									}
									// if(spotted)
									if (spotted != 0.0f)
									{
										// VR_Stealth_Spot(e, src);
										qc::VR_Stealth_Spot (Ent (e), src);
										// else
										// VR_Stealth_AlertVia(e, own ? portal_ai_map(g, src.origin, FALSE) : img, VR_Stealth_Via(g), kind,
									}
									else
									{
										if (own != 0.0f)
										{
											v0 = bi::portal_ai_map (g_, E (src)->origin, G->cVR_OffHand);
											ternary_77536 = v0;
										}
										else
										{
											ternary_77536 = img;
										}
										F (OFS_RETURN) = qc::VR_Stealth_Via (g_);
										// reach / max(1, d), TRUE);
										t0 = F (OFS_RETURN);
										t1 = reach / qbi::max_ (1.0f, d);
										qc::VR_Stealth_AlertVia (Ent (e), ternary_77536, t0, kind, t1, G->TRUE_);
										// }
									}
								}
							}
						}
					}
					e = E (e)->stl_next.ofs ();
				}
				// }
			}
		}
		g_ = g_ + 1.0f;
	}
	// };
}

// vr_stealth.qc:1955
float VR_Stealth_ClueNear (Ent m, glm::vec3 org, Ent src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_ClueNear);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float near_, t0;
	// float near = cvar_hget(cvarh_vr_stealth_hunt_clue);
	near_ = qbi::cvar_hget (G->cvarh_vr_stealth_hunt_clue);
	// return near > 0 && m.stl_trail > 0 && src != m && m.enemy.classname == "player" && cvar_hget(cvarh_vr_nav_trail) &&
	t0 = near_ > 0.0f && E (m)->stl_trail > 0.0f;
	t1 = src != m;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (E (m)->enemy)->classname, qstr::player);
	}
	t0 = (t0 && t1) && qbi::cvar_hget (G->cvarh_vr_nav_trail);
	if (QI (t0))
	{
		// vlen(org - m.enemy.origin) <= near;
		t1 = qbi::vlen (org - E (E (m)->enemy)->origin) <= near_;
	}
	return t0 && t1;
}

// vr_stealth.qc:1964
void VR_Stealth_HeardClue (Ent m, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_HeardClue);
	int t0;
	// m.stl_lost_at = at;
	m.set (&qfields::stl_lost_at, at);
	// m.stl_lost_org = at;
	m.set (&qfields::stl_lost_org, at);
	// m.stl_lost_via = 0;
	m.set (&qfields::stl_lost_via, 0.0f);
	// m.stl_lost_vel = '0 0 0';
	m.set (&qfields::stl_lost_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
	// m.stl_lost_time = time;
	m.set (&qfields::stl_lost_time, G->time);
	// m.stl_lost_seen = 0;
	m.set (&qfields::stl_lost_seen, 0.0f);
	// m.stl_trail = 0; // (its marker kept as its goal: the trail's step 1 moves it, next think)
	m.set (&qfields::stl_trail, 0.0f);
	// m.stl_trail_gate = world;
	m.set (&qfields::stl_trail_gate, G->world);
	// if(cvar_hget(cvarh_vr_stealth_debug))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f);
	if (t0)
	{
		// VR_Stealth_Log(m, sprintf("heard a clue at %v", at));
		bi::sprintf (qstr::heard_a_clue_at_v, at);
		qc::VR_Stealth_Log (m, Str (Str (QI (F (OFS_RETURN)))));
	}
	// };
}

// vr_stealth.qc:1980
void VR_Stealth_NoiseThinkNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_NoiseThinkNow);
	QVR_TRACY_SCOPE (tracyZone, "game: stealth noise");
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float range, kind, own, hunt, d, reach, spotted;
	int ev, src, e, t0;
	glm::vec3 org, ternary;
	// entity ev = self;
	ev = G->self.ofs ();
	// vector org = ev.origin;
	org = E (ev)->origin;
	// float range = ev.dmg;
	range = E (ev)->dmg;
	// entity src = ev.owner;
	src = E (ev)->owner.ofs ();
	// float kind = ev.cnt;
	kind = E (ev)->cnt;
	// float own = (src.classname == "player") && (kind == STL_N_STEP || kind == STL_N_MELEE || kind == STL_N_GUN);
	t0 = QI (QCPP_SEQ (E (src)->classname, qstr::player));
	if (t0)
	{
		t1 = (kind == G->TRUE_) || (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		t1 = t1 || (kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	own = QF (t0) && t1;
	// for(entity e = VR_Stealth_Gather(org, range * 1.6); e; e = e.stl_next)
	e = qc::VR_Stealth_Gather (org, range * 1.60000002f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float hunt = e.enemy != world;
		hunt = E (e)->enemy != G->world;
		// if((hunt && !VR_Stealth_ClueNear(e, org, src)) || !VR_Stealth_Applies(e) || VR_Stealth_Ambusher(e))
		t0 = QI (hunt != 0.0f);
		if (t0)
		{
			t0 = QI (!qc::VR_Stealth_ClueNear (Ent (e), org, Ent (src)));
		}
		t0 = QI (hunt && QF (t0));
		if (!t0)
		{
			t1 = !qc::VR_Stealth_Applies (Ent (e));
		}
		t0 = QI (QF (t0) || t1);
		if (!t0)
		{
			F (OFS_RETURN) = qc::VR_Stealth_Ambusher (Ent (e));
			const float amb = F (OFS_RETURN);
			if (amb != 0.0f && hunt == 0.0f)
			{
				ambushHears (e, org, range, src, kind, own); // QVR aihear: his shot in line turns it to look
			}
			F (OFS_RETURN) = amb;
		}
		if (QF (t0) || F (OFS_RETURN))
		{
			// continue;
			// float d = vlen(e.origin + e.view_ofs - org);
		}
		else
		{
			d = qbi::vlen ((E (e)->origin + E (e)->view_ofs) - org);
			// float reach = range * VR_Stealth_Hearing(e);
			reach = range * qc::VR_Stealth_Hearing (Ent (e));
			// if(reach < d)
			if (reach < d)
			{
				// continue;
				// reach = reach * VR_Stealth_NoisePath(org, e, src);
			}
			else
			{
				reach = reach * noisePathFor (org, Ent (e), Ent (src), reach, d);
				// if(reach < d)
				if (reach < d)
				{
					// continue;
					// e.stl_heard = time;
				}
				else
				{
					Ent (e).set (&qfields::stl_heard, G->time);
					// e.stl_heard_kind = kind;
					Ent (e).set (&qfields::stl_heard_kind, kind);
					// e.stl_heard_src = src;
					Ent (e).set (&qfields::stl_heard_src, Ent (src));
					// if(cvar_hget(cvarh_vr_stealth_debug) >= 2)
					t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) >= 2.0f);
					if (t0)
					{
						// bprint(sprintf("stealth: %.2f %s hears noise %g (range %g) at %g units (reach %.0f)\n", time, e.classname, kind, range, d, reach));
						bi::bprint (
						    bi::sprintf (qstr::stealth_2f_s_hears_noise_g_2, G->time, E (e)->classname.bits (), kind, range, d, reach));
					}
					// if(hunt)
					if (hunt != 0.0f)
					{
						// VR_Stealth_HeardClue(e, org);
						qc::VR_Stealth_HeardClue (Ent (e), org);
						// continue;
						// float spotted = FALSE;
					}
					else
					{
						spotted = 0.0f;
						// if(own)
						if (own != 0.0f)
						{
							// self = e;
							G->self = Ent (e);
							// spotted = (!(src.flags & FL_NOTARGET) && !(src.items & IT_INVISIBILITY) && visible(src));
							t0 = QI (!(float)((int)E (src)->flags & (int)G->VR_HANDGUARD_MAIN_));
							if (t0)
							{
								t1 = !(float)((int)E (src)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
							}
							t0 = QI (QF (t0) && t1);
							if (t0)
							{
								F (OFS_RETURN) = qc::visible (game::self (), Ent (src));
							}
							spotted = QF (t0) && F (OFS_RETURN);
							// self = ev;
							G->self = Ent (ev);
						}
						// if(spotted)
						if (spotted != 0.0f)
						{
							// VR_Stealth_Spot(e, src);
							qc::VR_Stealth_Spot (Ent (e), Ent (src));
							// else
							// VR_Stealth_Alert(e, own ? src.origin : org, kind, reach / max(1, d), TRUE);
						}
						else
						{
							if (own != 0.0f)
							{
								ternary = E (src)->origin;
							}
							else
							{
								ternary = org;
							}
							t0 = QI (reach / qbi::max_ (1.0f, d));
							qc::VR_Stealth_Alert (Ent (e), ternary, kind, QF (t0), G->TRUE_);
							// }
						}
					}
				}
			}
		}
		e = E (e)->stl_next.ofs ();
	}
	// VR_Stealth_NoiseGates(org, range, src, kind, own);
	qc::VR_Stealth_NoiseGates (org, range, Ent (src), kind, own);
	// remove(ev);
	bi::remove (Ent (ev));
	// };
}

// vr_stealth.qc:2038
void VR_Stealth_NoiseThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_NoiseThink);
	// stealthprofile(1);
	bi::stealthprofile (1.0f);
	// VR_Stealth_NoiseThinkNow();
	qc::VR_Stealth_NoiseThinkNow ();
	// stealthprofile(0);
	bi::stealthprofile (0.0f);
	// };
}

// vr_stealth.qc:2047
void VR_Stealth_Shot (Ent shooter, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Shot);
	achieve::shot (shooter, xWeapon);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float r, t0;
	// float r = 1000;
	r = 1000.0f;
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
			// else if(xWeapon == WID_GRENADE_LAUNCHER || xWeapon == WID_PROXIMITY_GUN) { r = 600; }
			break;
		default:
			t1 = xWeapon == 9.0f;
			if ((xWeapon == 8.0f) || t1)
			{
				r = 600.0f;
				// else if(xWeapon == WID_ROCKET_LAUNCHER || xWeapon == WID_LIGHTNING || xWeapon == WID_LASER_CANNON) { r = 900; }
			}
			else
			{
				t0 = (xWeapon == 10.0f) || (xWeapon == 11.0f);
				t1 = xWeapon == 12.0f;
				if (t0 || t1)
				{
					r = 900.0f;
					// else if(xWeapon == WID_CHAINSAW) { r = 700; }
				}
				else if (xWeapon == 14.0f)
				{
					r = 700.0f;
					// else if(xWeapon == WID_GRAPPLE) { r = 250; }
				}
				else if (xWeapon == 1.0f)
				{
					r = 250.0f;
				}
				// if(time - shooter.stl_shot_time < 0.2 && time >= shooter.stl_shot_time)
			}
			break;
	}
	if ((G->time - E (shooter)->stl_shot_time) < 0.200000003f && G->time >= E (shooter)->stl_shot_time)
	{
		// return;
		return;
	}
	// shooter.stl_shot_time = time;
	shooter.set (&qfields::stl_shot_time, G->time);
	// VR_Stealth_Noise(shooter.origin, r * cvar_hget(cvarh_vr_stealth_noise_guns), shooter, STL_N_GUN);
	t0 = r * qbi::cvar_hget (G->cvarh_vr_stealth_noise_guns);
	qc::VR_Stealth_Noise (E (shooter)->origin, t0, shooter, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// vr_stealth.qc:2070
void VR_Stealth_PropNoise (Ent prop, float volume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_PropNoise);
	float t0;
	// if(time < 4)
	if (G->time < 4.0f)
	{
		// return; // (a new map's props settling)
		return;
	}
	// VR_Stealth_Noise(prop.origin, cvar_hget(cvarh_vr_stealth_noise_props) * min(volume, 1.5), prop, STL_N_PROP);
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_noise_props);
	t0 = t0 * qbi::min_ (volume, 1.5f);
	qc::VR_Stealth_Noise (E (prop)->origin, t0, prop, G->VR_ATT_DAGGER_);
	// };
}

// vr_stealth.qc:2081
void VR_Stealth_Blast (glm::vec3 org, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Blast);
	float t0;
	// VR_Stealth_Noise(org, max(800, damage * 8) * cvar_hget(cvarh_vr_stealth_noise_blasts), world, STL_N_BLAST);
	t0 = qbi::max_ (800.0f, damage * 8.0f);
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_stealth_noise_blasts);
	qc::VR_Stealth_Noise (org, t0, G->world, G->AID_LAVA_NAILS_);
	// };
}

// vr_stealth.qc:2089
void VR_Stealth_GrazeNow (glm::vec3 from, glm::vec3 to, Ent shooter, Ent hit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_GrazeNow);
	float g_, len, t, t0;
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int e;
	glm::vec3 dir, c;
	// float g = cvar_hget(cvarh_vr_stealth_graze);
	g_ = qbi::cvar_hget (G->cvarh_vr_stealth_graze);
	// if(g <= 0 || shooter.classname != "player" || !VR_Stealth_On())
	t0 = g_ <= 0.0f;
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
		// return;
		return;
	}
	// float len = vlen(to - from);
	len = qbi::vlen (to - from);
	// if(len < 1)
	if (len < 1.0f)
	{
		// return;
		return;
	}
	// vector dir = (to - from) * (1 / len);
	dir = (to - from) * (1.0f / len);
	// for(entity e = VR_Stealth_Gather((from + to) * 0.5, len * 0.5 + g + 64); e; e = e.stl_next)
	e = qc::VR_Stealth_Gather ((from + to) * 0.5f, ((len * 0.5f) + g_) + 64.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e == hit || e.enemy != world)
		t0 = e == hit.ofs ();
		if (!QI (t0))
		{
			t1 = QI (E (e)->enemy != G->world);
		}
		if (t0 || QF (t1))
		{
			// continue;
			// vector c = (e.absmin + e.absmax) * 0.5;
		}
		else
		{
			c = (E (e)->absmin + E (e)->absmax) * 0.5f;
			// float t = (c - from) * dir;
			t = qdot (c - from, dir);
			// if(t < 0 || t > len || vlen(c - (from + dir * t)) - e.size_x * 0.5 > g)
			t1 = QI (t > len);
			t0 = (t < 0.0f) || QF (t1);
			if (!QI (t0))
			{
				t1 = QI ((qbi::vlen (c - (from + (dir * t))) - (E (e)->size.x * 0.5f)) > g_);
			}
			if (t0 || QF (t1))
			{
				// continue;
				// VR_Stealth_Alert(e, from, STL_A_GRAZE, 2, TRUE);
			}
			else
			{
				qc::VR_Stealth_Alert (Ent (e), from, G->IID_WETSUIT_, 2.0f, G->TRUE_);
				// }
			}
		}
		e = E (e)->stl_next.ofs ();
	}
	// };
}

// vr_stealth.qc:2118
void VR_Stealth_Graze (glm::vec3 from, glm::vec3 to, Ent shooter, Ent hit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Graze);
	// stealthprofile(1);
	bi::stealthprofile (1.0f);
	// VR_Stealth_GrazeNow(from, to, shooter, hit);
	qc::VR_Stealth_GrazeNow (from, to, shooter, hit);
	// stealthprofile(0);
	bi::stealthprofile (0.0f);
	// };
}

// vr_stealth.qc:2126
void VR_Stealth_GrazeMissile (Ent mis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_GrazeMissile);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0, v1;
	// if(mis.owner.classname != "player" || mis.velocity == '0 0 0' || cvar_hget(cvarh_vr_stealth_graze) <= 0 || !VR_Stealth_On())
	t0 = QI (QCPP_SNE (E (E (mis)->owner)->classname, qstr::player));
	if (!t0)
	{
		t1 = qveq (E (mis)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_stealth_graze) <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = !qc::VR_Stealth_On ();
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// traceline(mis.origin, mis.origin + normalize(mis.velocity) * 4096, FALSE, mis);
	v0 = E (mis)->origin;
	v1 = qbi::normalize (E (mis)->velocity) * 4096.0f;
	bi::traceline (E (mis)->origin, v0 + v1, G->cVR_OffHand, mis);
	// VR_Stealth_Graze(mis.origin, trace_endpos, mis.owner, trace_ent);
	qc::VR_Stealth_Graze (E (mis)->origin, G->trace_endpos, E (mis)->owner, G->trace_ent);
	// };
}

// vr_stealth.qc:2140
float VR_Stealth_SneakMult (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_SneakMult);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t0;
	// if(!(attacker.flags & FL_CLIENT) || !(targ.flags & FL_MONSTER) || targ.health <= 0 || targ.enemy != world ||
	t0 = !(float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	if (!QI (t0))
	{
		t1 = !(float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (targ)->enemy != G->world;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// targ.stl_state == STL_ALERT || !VR_Stealth_Applies(targ))
		t1 = E (targ)->stl_state == G->TRUE_;
	}
	if ((t0 || t1) || !qc::VR_Stealth_Applies (targ))
	{
		// return 1;
		return 1.0f;
	}
	// return max(0, cvar_hget(cvarh_vr_stealth_sneak));
	return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_stealth_sneak));
}

// vr_stealth.qc:2151
void VR_Stealth_Died (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Died);
	float t0;
	int t1;
	// if(!(m.flags & FL_MONSTER))
	if (!QI ((float)((int)E (m)->flags & (int)G->FL_MONSTER_)))
	{
		// return;
		return;
	}
	// m.stl_notice = m.stl_notice | STL_NOTICE_BODY;
	t1 = QCPP_ADDRESS (m, fld::stl_notice, 166716);
	QCPP_STOREP (t1, QI ((float)((int)E (m)->stl_notice | (int)G->TRUE_)));
	// m.stl_state = STL_IDLE;
	m.set (&qfields::stl_state, 0.0f);
	// if(m.stl_marker != world && m.stl_marker.classname == "stl_marker")
	t0 = E (m)->stl_marker != G->world;
	if (QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker));
	}
	if (t0 && QF (t1))
	{
		// remove(m.stl_marker);
		bi::remove (E (m)->stl_marker);
	}
	// m.stl_marker = world;
	m.set (&qfields::stl_marker, G->world);
	// };
}

// vr_stealth.qc:2169
void VR_Stealth_Cry (Ent m, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Cry);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float r, t0;
	// float r = cvar_hget(cvarh_vr_stealth_share_hear);
	r = qbi::cvar_hget (G->cvarh_vr_stealth_share_hear);
	// if(r <= 0 || !(m.flags & FL_MONSTER) || by.classname != "player" || m.stl_cry_time == time ||
	t0 = r <= 0.0f;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SNE (E (by)->classname, qstr::player);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (m)->stl_cry_time == G->time;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// !VR_Stealth_AppliesAlive(m))
		t1 = !qc::VR_Stealth_AppliesAlive (m);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// m.stl_cry_time = time;
	m.set (&qfields::stl_cry_time, G->time);
	// VR_Stealth_Noise(m.origin + m.view_ofs, r, m, STL_N_VOICE);
	qc::VR_Stealth_Noise (E (m)->origin + E (m)->view_ofs, r, m, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// };
}

// vr_stealth.qc:2184
void VR_Stealth_Killed (Ent m, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Killed);
	float t0;
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int e;
	// if(!(m.flags & FL_MONSTER) || by.classname != "player" || m.enemy == by || !VR_Stealth_AppliesAlive(m))
	t0 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (by)->classname, qstr::player));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (m)->enemy == by);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_Stealth_AppliesAlive (m));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// for(entity e = findflags(world, flags, FL_MONSTER); e; e = findflags(e, flags, FL_MONSTER))
	e = bi::findflags (G->world, fld::flags, G->FL_MONSTER_).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.enemy == m)
		if (E (e)->enemy == m)
		{
			// e.stl_foe_died = time;
			Ent (e).set (&qfields::stl_foe_died, G->time);
		}
		// }
		e = bi::findflags (Ent (e), fld::flags, G->FL_MONSTER_).ofs ();
	}
	// VR_Stealth_ShareLater(m, TRUE, by);
	m.set (&qfields::stl_relay, 0.0f); // QVR hearing: hurt by him: its own senses
	qc::VR_Stealth_ShareLater (m, G->TRUE_, by);
	// VR_Stealth_Cry(m, by);
	qc::VR_Stealth_Cry (m, by);
	// };
}

// vr_stealth.qc:2206
float VR_Stealth_BoxNear (glm::vec3 xMin, glm::vec3 xMax, Ent e, float xGrow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_BoxNear);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t0;
	// return xMin_x <= e.absmax_x + xGrow && xMax_x >= e.absmin_x - xGrow && xMin_y <= e.absmax_y + xGrow &&
	t0 = xMin.x <= (E (e)->absmax.x + xGrow);
	if (QI (t0))
	{
		t1 = xMax.x >= (E (e)->absmin.x - xGrow);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = xMin.y <= (E (e)->absmax.y + xGrow);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// xMax_y >= e.absmin_y - xGrow && xMin_z <= e.absmax_z + xGrow && xMax_z >= e.absmin_z - xGrow;
		t1 = xMax.y >= (E (e)->absmin.y - xGrow);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = xMin.z <= (E (e)->absmax.z + xGrow);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = xMax.z >= (E (e)->absmin.z - xGrow);
	}
	return t0 && t1;
}

// vr_stealth.qc:2213
void VR_Stealth_Contact ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Contact);
	const Ent self = game::self ();
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float touch;
	int h1, h2, e, t0;
	// entity h1 = self.mainhand_held;
	h1 = self->mainhand_held.ofs ();
	// entity h2 = self.offhand_held;
	h2 = self->offhand_held.ofs ();
	// for(entity e = VR_Stealth_Gather(self.origin, 160); e; e = e.stl_next)
	e = qc::VR_Stealth_Gather (self->origin, 160.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.enemy != world || !VR_Stealth_Applies(e))
		t0 = QI (E (e)->enemy != G->world);
		if (!t0)
		{
			t1 = !qc::VR_Stealth_Applies (Ent (e));
		}
		if (QF (t0) || t1)
		{
			// continue;
			// float touch = VR_Stealth_BoxNear(self.absmin, self.absmax, e, 4) ||
		}
		else
		{
			t0 = QI (qc::VR_Stealth_BoxNear (self->absmin, self->absmax, Ent (e), 4.0f));
			t1 = QF (t0) != 0.0f;
			if (!QI (t1))
			{
				// (self.handpos != '0 0 0' && VR_Stealth_BoxNear(self.handpos, self.handpos, e, 4)) ||
				t1 = qvne (self->handpos, glm::vec3 (0.0f, 0.0f, 0.0f)) &&
				     qc::VR_Stealth_BoxNear (self->handpos, self->handpos, Ent (e), 4.0f);
			}
			t0 = QI (QF (t0) || t1);
			if (!t0)
			{
				// (self.offhandpos != '0 0 0' && VR_Stealth_BoxNear(self.offhandpos, self.offhandpos, e, 4)) ||
				t1 = qvne (self->offhandpos, glm::vec3 (0.0f, 0.0f, 0.0f)) &&
				     qc::VR_Stealth_BoxNear (self->offhandpos, self->offhandpos, Ent (e), 4.0f);
			}
			t0 = QI (QF (t0) || t1);
			if (!t0)
			{
				// (h1 != world && VR_Stealth_BoxNear(h1.absmin, h1.absmax, e, 2)) ||
				t1 = h1 != G->world.ofs () && qc::VR_Stealth_BoxNear (E (h1)->absmin, E (h1)->absmax, Ent (e), 2.0f);
			}
			t0 = QI (QF (t0) || t1);
			if (!t0)
			{
				// (h2 != world && VR_Stealth_BoxNear(h2.absmin, h2.absmax, e, 2));
				t1 = h2 != G->world.ofs () && qc::VR_Stealth_BoxNear (E (h2)->absmin, E (h2)->absmax, Ent (e), 2.0f);
			}
			touch = QF (t0) || t1;
			// if(touch)
			if (touch != 0.0f)
			{
				// VR_Stealth_Log(e, "touched");
				qc::VR_Stealth_Log (Ent (e), qstr::touched);
				// VR_Stealth_Spot(e, self);
				qc::VR_Stealth_Spot (Ent (e), G->self);
			}
			// }
		}
		e = E (e)->stl_next.ofs ();
	}
	// };
}

// vr_stealth.qc:2236
void VR_Stealth_PlayerFrameNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_PlayerFrameNow);
	const Ent self = game::self ();
	float t7 = F (80715); // (read before written on a path: the VM's slot)
	float eye, ternary, ago, loud, ternary_77506, t0, t3;
	glm::vec3 v;
	// if(!VR_Stealth_On() || self.health <= 0)
	if (!qc::VR_Stealth_On () || self->health <= 0.0f)
	{
		// self.stl_hud = -1;
		self.set (&qfields::stl_hud, -1.0f);
		// return;
		return;
	}
	// if(self.headpos != '0 0 0')
	if (qvne (self->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// float eye = self.headpos_z - self.absmin_z;
		eye = self->headpos.z - self->absmin.z;
		// self.stl_stand_eye = eye > self.stl_stand_eye ? eye : max(eye, self.stl_stand_eye - frametime * 0.5);
		if (eye > self->stl_stand_eye)
		{
			ternary = eye;
		}
		else
		{
			ternary = qbi::max_ (eye, self->stl_stand_eye - (G->frametime * 0.5f));
		}
		self.set (&qfields::stl_stand_eye, ternary);
	}
	// if(VRHasBit(self.vrbits0, QVR_VRBITS0_OFFHAND_CLIMBING) || VRHasBit(self.vrbits0, QVR_VRBITS0_MAINHAND_CLIMBING))
	t3 = !(!(float)((int)self->vrbits0 & (int)32768.0f));
	if (!(t3 != 0.0f))
	{
		t7 = !(!(float)((int)self->vrbits0 & (int)65536.0f));
	}
	if (t3 || t7)
	{
		// self.stl_climb_time = time;
		self.set (&qfields::stl_climb_time, G->time);
	}
	// vector v = self.velocity;
	v = self->velocity;
	// v_z = 0;
	v.z = 0.0f;
	// if((self.flags & FL_ONGROUND) && vlen(v) > cvar_hget(cvarh_vr_stealth_run_speed) && time - self.stl_climb_time > 0.5 &&
	t0 = (float)((int)self->flags & (int)G->FL_ONGROUND_);
	t3 = t0 != 0.0f;
	if (QI (t3))
	{
		t3 = qbi::vlen (v);
		t3 = t3 > qbi::cvar_hget (G->cvarh_vr_stealth_run_speed);
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = (G->time - self->stl_climb_time) > 0.5f;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		// time >= self.stl_step_time && !(self.flags & FL_NOTARGET))
		t3 = G->time >= self->stl_step_time;
	}
	if ((t0 && t3) && !(float)((int)self->flags & (int)G->VR_HANDGUARD_MAIN_))
	{
		// self.stl_step_time = time + 0.25;
		self.set (&qfields::stl_step_time, G->time + 0.25f);
		// VR_Stealth_Noise(self.origin, cvar_hget(cvarh_vr_stealth_noise_run), self, STL_N_STEP);
		qc::VR_Stealth_Noise (self->origin, qbi::cvar_hget (G->cvarh_vr_stealth_noise_run), G->self, G->TRUE_);
	}
	// if(cvar_hget(cvarh_vr_stealth_contact))
	t0 = qbi::cvar_hget (G->cvarh_vr_stealth_contact) != 0.0f;
	if (QI (t0))
	{
		// VR_Stealth_Contact();
		qc::VR_Stealth_Contact ();
	}
	// self.stl_vis = VR_Stealth_LightShare(VR_Stealth_LightOf(self)) * VR_Stealth_CrouchShare(self);
	t0 = qc::VR_Stealth_LightShare (qc::VR_Stealth_LightOf (G->self));
	t0 = t0 * qc::VR_Stealth_CrouchShare (G->self);
	self.set (&qfields::stl_vis, t0);
	// float ago = time - self.stl_loud_time;
	ago = G->time - self->stl_loud_time;
	// float loud = (ago >= 0 && ago < 1.5) ? min(1, self.stl_loud / 1200) * (1 - ago / 1.5) : 0;
	if ((ago >= 0.0f) && (ago < 1.5f))
	{
		ternary_77506 = qbi::min_ (1.0f, self->stl_loud / 1200.0f) * (1.0f - (ago / 1.5f));
	}
	else
	{
		ternary_77506 = 0.0f;
	}
	loud = ternary_77506;
	// self.stl_hud = rint(self.stl_vis * 100) + 1000 * rint(loud * 100);
	t0 = qbi::rint (self->stl_vis * 100.0f);
	t3 = 1000.0f * qbi::rint (loud * 100.0f);
	t0 = t0 + t3;
	self.set (&qfields::stl_hud, t0);
	// };
}

// vr_stealth.qc:2270
void VR_Stealth_PlayerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_PlayerFrame);
	// stealthprofile(1);
	bi::stealthprofile (1.0f);
	// VR_Stealth_PlayerFrameNow();
	qc::VR_Stealth_PlayerFrameNow ();
	// stealthprofile(0);
	bi::stealthprofile (0.0f);
	// };
}

// vr_stealth.qc:2279
void VR_Stealth_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_Frame);
	float on;
	int e, last, p;
	// stealthprofile(-1);
	bi::stealthprofile (-1.0f);
	// float on = VR_Stealth_On();
	on = qc::VR_Stealth_On ();
	// if(!on && stl_was_on)
	if ((!on) && G->stl_was_on)
	{
		// for(entity e = findflags(world, flags, FL_MONSTER); e; e = findflags(e, flags, FL_MONSTER))
		e = bi::findflags (G->world, fld::flags, G->FL_MONSTER_).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// VR_Stealth_Reset(e);
			qc::VR_Stealth_Reset (Ent (e));
			// }
			e = bi::findflags (Ent (e), fld::flags, G->FL_MONSTER_).ofs ();
		}
	}
	// stl_was_on = on;
	G->stl_was_on = on;
	// entity last = world;
	last = G->world.ofs ();
	// stl_players = world;
	G->stl_players = G->world;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// p.stl_pnext = world;
		Ent (p).set (&qfields::stl_pnext, G->world);
		// if(last)
		if (last)
		{
			// last.stl_pnext = p;
			Ent (last).set (&qfields::stl_pnext, Ent (p));
			// else
			// stl_players = p;
		}
		else
		{
			G->stl_players = Ent (p);
			// last = p;
		}
		last = p;
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
#ifdef QVR_TESTS
	// VR_Stealth_TestFrame();
	qc::VR_Stealth_TestFrame ();
#endif
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Stealth_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_On ();
}
void VR_Stealth_Line ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Line (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_Stealth_Log ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Log (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Stealth_ClassOf ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_ClassOf (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_Applies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Applies (Ent (I (OFS_PARM0)));
}
void VR_Stealth_AppliesAlive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_AppliesAlive (Ent (I (OFS_PARM0)));
}
void VR_Stealth_AD ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_AD (Ent (I (OFS_PARM0)));
}
void VR_Stealth_Path ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Stealth_Path (Ent (I (OFS_PARM0))).ofs ();
}
void VR_Stealth_SetPath ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_SetPath (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Stealth_Walks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Walks (Ent (I (OFS_PARM0)));
}
void VR_Stealth_Found ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Found (game::self ());
	QCPP_DONEG ();
}
void VR_Stealth_MeterOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_MeterOn (game::self ());
}
void VR_Stealth_Hearing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Hearing (Ent (I (OFS_PARM0)));
}
void VR_Stealth_Ambusher ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Ambusher (Ent (I (OFS_PARM0)));
}
void VR_Stealth_Anim ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Anim (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Stealth_Via ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Via (F (OFS_PARM0));
}
void VR_Stealth_WayTo ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Stealth_WayTo (QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Stealth_MarkerVia ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_MarkerVia (Ent (I (OFS_PARM0)));
}
void VR_Stealth_TrailNav ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_TrailNav (Ent (I (OFS_PARM0)));
}
void VR_Stealth_GateSight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_GateSight (game::self ());
}
void VR_Stealth_Carried ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Stealth_Carried (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_Stealth_ViaAfter ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_ViaAfter (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Stealth_Crossed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Crossed (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Stealth_ChaseGate ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_ChaseGate (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Stealth_MarkerThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_MarkerThink (game::self ());
	QCPP_DONEG ();
}
void VR_Stealth_MarkerAt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Stealth_MarkerAt (Ent (I (OFS_PARM0)), QV (OFS_PARM1)).ofs ();
}
void VR_Stealth_Phase ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Phase (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Stealth_Reset ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Reset (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Finish (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_GoBack ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_GoBack (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_Voice ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Voice (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_ShareLater ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_ShareLater (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Stealth_Share ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Share (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_ShareThinkNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_ShareThinkNow ();
	QCPP_DONEG ();
}
void VR_Stealth_ShareThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_ShareThink ();
	QCPP_DONEG ();
}
void VR_Stealth_AlertVia ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_AlertVia (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_Stealth_Alert ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Alert (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Stealth_Spot ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Spot (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Stealth_Hostile ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Hostile (game::self ());
	QCPP_DONEG ();
}
void VR_Stealth_LightOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_LightOf (Ent (I (OFS_PARM0)));
}
void VR_Stealth_LightShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_LightShare (F (OFS_PARM0));
}
void VR_Stealth_MoveShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_MoveShare (Ent (I (OFS_PARM0)));
}
void VR_Stealth_CrouchShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_CrouchShare (Ent (I (OFS_PARM0)));
}
void VR_Stealth_SeeNow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_SeeNow (Ent (I (OFS_PARM0)));
}
void VR_Stealth_See ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_See (Ent (I (OFS_PARM0)));
}
void VR_Stealth_Beam ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Beam (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Stealth_InView ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Stealth_InView (Ent (I (OFS_PARM0)), I (OFS_PARM1), F (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4))
	                     .ofs ();
}
void VR_Stealth_LookAbout ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_LookAbout (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Stealth_TickNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_TickNow ();
	QCPP_DONEG ();
}
void VR_Stealth_Tick ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Tick ();
	QCPP_DONEG ();
}
void VR_Stealth_Turn ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Turn (game::self ());
	QCPP_DONEG ();
}
void VR_Stealth_Molten ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Molten (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
}
void VR_Stealth_Scouts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Scouts (Ent (I (OFS_PARM0)));
}
void VR_Stealth_ScoutNext ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_ScoutNext (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_ScoutLook ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_ScoutLook (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_ScoutWalk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_ScoutWalk (F (OFS_PARM0));
}
void VR_Stealth_StandNow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_StandNow ();
}
void VR_Stealth_Stand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Stand ();
}
void VR_Stealth_WalkNow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_WalkNow (F (OFS_PARM0));
}
void VR_Stealth_Walk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Walk (F (OFS_PARM0));
}
void VR_Stealth_TrailOff ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_TrailOff (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_SpotAbout ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Stealth_SpotAbout (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_Stealth_TrailSpot ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Stealth_TrailSpot (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Stealth_TrailSearch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_TrailSearch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_TrailTo ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_TrailTo (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Stealth_Carry ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Stealth_Carry (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_Stealth_TrailAhead ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Stealth_TrailAhead (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Stealth_Teleported ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Teleported (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Stealth_TrailGate ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Stealth_TrailGate (Ent (I (OFS_PARM0))).ofs ();
}
void VR_Stealth_GateMid ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Stealth_GateMid (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Stealth_Trail ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Trail (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_LoseNow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_LoseNow (F (OFS_PARM0));
}
void VR_Stealth_Lose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_Lose (F (OFS_PARM0));
}
void VR_Stealth_Noise ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Noise (QV (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Stealth_Gather ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Stealth_Gather (QV (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void VR_Stealth_InLiquid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_InLiquid (QV (OFS_PARM0));
}
void VR_Stealth_NoiseLine ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_NoiseLine (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), Ent (I (OFS_PARM3)));
}
void VR_Stealth_NoisePath ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_NoisePath (QV (OFS_PARM0), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
}
void VR_Stealth_NoiseGates ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_NoiseGates (QV (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Stealth_ClueNear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_ClueNear (Ent (I (OFS_PARM0)), QV (OFS_PARM1), Ent (I (OFS_PARM2)));
}
void VR_Stealth_HeardClue ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_HeardClue (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Stealth_NoiseThinkNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_NoiseThinkNow ();
	QCPP_DONEG ();
}
void VR_Stealth_NoiseThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_NoiseThink ();
	QCPP_DONEG ();
}
void VR_Stealth_Shot ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Shot (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Stealth_PropNoise ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_PropNoise (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Stealth_Blast ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Blast (QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Stealth_GrazeNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_GrazeNow (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_Stealth_Graze ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Graze (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_Stealth_GrazeMissile ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_GrazeMissile (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_SneakMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_SneakMult (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Stealth_Died ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Died (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Stealth_Cry ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Cry (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Stealth_Killed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Killed (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Stealth_BoxNear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stealth_BoxNear (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Stealth_Contact ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Contact ();
	QCPP_DONEG ();
}
void VR_Stealth_PlayerFrameNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_PlayerFrameNow ();
	QCPP_DONEG ();
}
void VR_Stealth_PlayerFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_PlayerFrame ();
	QCPP_DONEG ();
}
void VR_Stealth_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
