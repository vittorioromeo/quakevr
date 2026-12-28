// vr_grenade.cpp -- the game code of QuakeC's vr_grenade.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_grenade.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int vr_pouch_tried = 1840;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Grenade_Fuse = 1297;
constexpr int VR_GrenShot_Is = 1298;
constexpr int VR_GrenShot_Update = 1299;
constexpr int VR_GrenShot_Make = 1300;
constexpr int VR_GrenShot_Spent = 1301;
constexpr int VR_GrenShot_Boom = 1302;
constexpr int VR_GrenShot_SetOff = 1303;
constexpr int VR_GrenShot_BlowSetsOff = 1304;
constexpr int VR_GrenShot_Knock = 1305;
constexpr int VR_GrenShot_Damage = 1306;
constexpr int VR_Grenade_On = 1307;
constexpr int VR_Grenade_Light = 1308;
constexpr int VR_Grenade_Sparks = 1309;
constexpr int VR_Grenade_Relight = 1310;
constexpr int VR_Grenade_Setup = 1311;
constexpr int VR_Grenade_Make = 1312;
constexpr int VR_Grenade_Detach = 1313;
constexpr int VR_Grenade_Explode = 1314;
constexpr int VR_Grenade_BounceSound = 1315;
constexpr int VR_Grenade_OnBody = 1316;
constexpr int VR_Grenade_Spent = 1317;
constexpr int VR_Grenade_Touch = 1318;
constexpr int VR_Grenade_Caught = 1319;
constexpr int VR_Grenade_Is = 1320;
constexpr int VR_Grenade_Return = 1321;
constexpr int VR_Grenade_PalmDir = 1322;
constexpr int VR_Grenade_HandCatches = 1323;
constexpr int VR_Grenade_Take = 1324;
constexpr int VR_Grenade_TrapHold = 1325;
constexpr int VR_Grenade_Trap = 1326;
constexpr int VR_Grenade_TrapTick = 1327;
constexpr int VR_Grenade_Meet = 1328;
constexpr int VR_Grenade_InFlight = 1329;
constexpr int VR_Grenade_Catchable = 1330;
constexpr int VR_Grenade_CatchCheck = 1331;
constexpr int VR_Grenade_HandTouch = 1332;
constexpr int VR_Grenade_Released = 1333;
constexpr int VR_Grenade_Cue = 1334;
constexpr int VR_Grenade_Think = 1335;
constexpr int VR_HandGrenade_Ammo = 1336;
constexpr int VR_HandGrenade_MaxAmmo = 1337;
constexpr int VR_HandGrenade_AmmoBack = 1338;
constexpr int VR_HandGrenade_WantsMulti = 1339;
constexpr int VR_HandGrenade_Armed = 1340;
constexpr int VR_HandGrenade_Unarmed = 1341;
constexpr int VR_HandGrenade_AtPouch = 1342;
constexpr int VR_HandGrenade_Haptic = 1343;
constexpr int VR_HandGrenade_AmmoChanged = 1344;
constexpr int VR_HandGrenade_Model = 1345;
constexpr int VR_HandGrenade_Look = 1346;
constexpr int VR_HandGrenade_GoLive = 1347;
constexpr int VR_HandGrenade_Arm = 1348;
constexpr int VR_HandGrenade_Make = 1349;
constexpr int VR_HandGrenade_Mine = 1350;
constexpr int VR_HandGrenade_Take = 1351;
constexpr int VR_HandGrenade_LetGo = 1352;
constexpr int VR_HandGrenade_Trigger = 1353;
constexpr int VR_HandGrenade_LevelEnd = 1354;
constexpr int VR_HandGrenade_PouchHandEmpty = 1355;
constexpr int VR_HandGrenade_GrabCandidate = 1356;
constexpr int VR_HandGrenade_HandFrame = 1357;
constexpr int VR_Lob_Clear = 1358;
constexpr int VR_Lob_Velocity = 1359;
constexpr int VR_Lob_Aim = 1360;
constexpr int SUB_Null = 879;
constexpr int VR_Carry_Handtouch = 1073;
constexpr int VR_Carry_Weapontouch = 1074;
constexpr int GrenadeExplode = 2872;
constexpr int GrenadeTouch = 2873;
constexpr int ProximityGrenadeExplode = 2877;
constexpr int ProximityGrenadeTouch = 2878;
constexpr int ProximityBomb = 2879;
constexpr int OgreGrenadeExplode = 5605;
constexpr int MultiGrenadeExplode = 7707;
constexpr int MultiGrenadeTouch = 7708;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blast_s_s {54633}; // "a blast, %s's"
constexpr game::StrImm a_blow_s {54634}; // "a blow: %s"
constexpr game::StrImm a_dud {54623}; // "a dud"
constexpr game::StrImm a_hit {54632}; // "a hit"
constexpr game::StrImm a_running_chainsaw {54626}; // "a running chainsaw"
constexpr game::StrImm blow {54630}; // "blow"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm grenade_a_hand_grenade_let_go {54658}; // "grenade: a hand grenade let go of unarmed: a dud (take it..."
constexpr game::StrImm grenade_an_unarmed_hand_grenade_back {54688}; // "grenade: an unarmed hand grenade back in the pouch at the..."
constexpr game::StrImm grenade_an_unarmed_hand_grenade_in {54646}; // "grenade: an unarmed hand grenade in hand %g\n"
constexpr game::StrImm grenade_caught_again_in_hand_g {54649}; // "grenade: caught again in hand %g, the fuse left at %.2f s\n"
constexpr game::StrImm grenade_caught_in_hand_g_the {54648}; // "grenade: caught in hand %g, the fuse %.2f s -> %.2f s\n"
constexpr game::StrImm grenade_caught_lit_in_hand_g {54647}; // "grenade: caught lit in hand %g, the fuse %.2f s -> restar..."
constexpr game::StrImm grenade_hand_grenade_armed_s_goes {54671}; // "grenade: hand grenade armed (%s): goes off in %.2f s\n"
constexpr game::StrImm grenade_hand_s_put_back_in {54686}; // "grenade: hand %s put back in the pouch by hand %g, %g %s\n"
constexpr game::StrImm grenade_hand_s_taken_from_the {54681}; // "grenade: hand %s taken from the pouch by hand %g, %g %s l..."
constexpr game::StrImm grenade_let_go_of_at_v {54659}; // "grenade: let go of at %v (%.0f u/s), %.2f s left\n"
constexpr game::StrImm grenade_let_go_of_at_v_2 {54660}; // "grenade: let go of at %v (%.0f u/s), unarmed\n"
constexpr game::StrImm grenade_no_multi_rockets_a_grenade {54679}; // "grenade: no multi-rockets: a grenade instead\n"
constexpr game::StrImm grenade_proximity_grenade_armed_s_a {54670}; // "grenade: proximity grenade armed (%s): a mine once let go..."
constexpr game::StrImm grenade_s_batted_by_a_blow {54629}; // "grenade: %s batted by a blow (%s): %.0f u/s\n"
constexpr game::StrImm grenade_s_caught_in_flight_by {54651}; // "grenade: %s caught in flight by hand %g (%s), at %.0f u/s\n"
constexpr game::StrImm grenade_s_drops_from_the_open {54654}; // "grenade: %s drops from the open hand %g (no grip in %.2f ..."
constexpr game::StrImm grenade_s_first_bounces_at_v {54644}; // "grenade: %s first bounces at %v, %.0f u/s\n"
constexpr game::StrImm grenade_s_goes_off_at_v {54622}; // "grenade: %s goes off at %v (%s's)\n"
constexpr game::StrImm grenade_s_has_g_health_left {54642}; // "grenade: %s has %g health left\n"
constexpr game::StrImm grenade_s_hits_s_at_v {54645}; // "grenade: %s hits %s at %v\n"
constexpr game::StrImm grenade_s_in_flight_met_by {54631}; // "grenade: %s in flight met by a blow (%s): batted by the s..."
constexpr game::StrImm grenade_s_s_drawn_v_nl {54621}; // "grenade: %s (%s) drawn %v\n"
constexpr game::StrImm grenade_s_s_goes_off_as {54650}; // "grenade: %s %s: goes off as your launcher's (120 damage, ..."
constexpr game::StrImm grenade_s_set_off_by_s {54625}; // "grenade: %s set off by %s (%s) at %v, %s's (%s, %.0f u/s)\n"
constexpr game::StrImm grenade_s_stopped_by_the_open {54652}; // "grenade: %s stopped by the open palm of hand %g at %.0f u..."
constexpr game::StrImm grenade_s_went_off_in_s {54641}; // "grenade: %s went off in %s's hand at %v\n"
constexpr game::StrImm grenade_the_pouch_has_no_multi {54676}; // "grenade: the pouch has no multi-grenade (no multi-rockets)\n"
constexpr game::StrImm grenade_the_pouch_is_empty_no {54677}; // "grenade: the pouch is empty (no multi-rockets, no rockets)\n"
constexpr game::StrImm grenade_the_pouch_is_empty_no_2 {54678}; // "grenade: the pouch is empty (no rockets)\n"
constexpr game::StrImm grenade_the_pouch_is_full_the {54685}; // "grenade: the pouch is full: the grenade drops\n"
constexpr game::StrImm grenade_the_proximity_grenade_let_go {54675}; // "grenade: the proximity grenade let go of armed at %v (%.0..."
constexpr game::StrImm lob_s_at_s_0f_across {54694}; // "lob: %s at %s, %.0f across, %.0f up: %s, %.1f deg, %.2f s;"
constexpr game::StrImm multi_grenade {54683}; // "multi-grenade"
constexpr game::StrImm multi_rockets {54684}; // "multi-rockets"
constexpr game::StrImm multigrenade {54666}; // "MultiGrenade"
constexpr game::StrImm n0f_u_s_v_quake_s {54695}; // " %.0f u/s %v (Quake's %v)\n"
constexpr game::StrImm n1f_m_s_of_1f_1f {54628}; // "%.1f m/s of %.1f, %.1f damage of %.1f"
constexpr game::StrImm n2f_s_before_its_fuse {54624}; // "%.2f s before its fuse"
constexpr game::StrImm not_a_hand_s_blow {54627}; // "not a hand's blow"
constexpr game::StrImm out_of_reach_the_furthest {54693}; // "out of reach: the furthest"
constexpr game::StrImm progs_vr_round {54664}; // "progs/vr_round_"
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm proximity_grenade_2 {54682}; // "proximity grenade"
constexpr game::StrImm rockets {54058}; // "rockets"
constexpr game::StrImm the_higher_arc_a_wall_in {54692}; // "the higher arc (a wall in the way)"
constexpr game::StrImm the_lever_flies_off_as_it {54657}; // "the lever flies off as it leaves the hand"
constexpr game::StrImm the_lower_arc {54691}; // "the lower arc"
constexpr game::StrImm the_palm_s_grip_2f_s {54653}; // "the palm's grip, %.2f s after it met it"
constexpr game::StrImm the_palm_s_reach_1f_units {54655}; // "the palm's reach, %.1f units off"
constexpr game::StrImm the_pin_pulled {54687}; // "the pin pulled"
constexpr game::StrImm thrown_back {54661}; // "thrown back"
constexpr game::StrImm touched {54656}; // "touched"
constexpr game::StrImm vr_grenade_fuse_wav {54635}; // "vr/grenade_fuse.wav"
constexpr game::StrImm vr_grenade_pin_wav {54639}; // "vr/grenade_pin.wav"
constexpr game::StrImm vr_grenade_pouch_wav {54680}; // "vr/grenade_pouch.wav"
constexpr game::StrImm vr_grenade_tick_wav {54663}; // "vr/grenade_tick.wav"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm went_off {54640}; // "went off"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_grenade.qc:109
float VR_Grenade_Fuse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Fuse);
	F (OFS_PARM0) = G->cvarh_vr_grenade_fuse;
	QCPP_BUILTIN (123952, 1, 241); // cvar_hget
	F (OFS_PARM0) = 1.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (123955, 2, 58); // max
	F (OFS_PARM0) = 5.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (123958, 2, 57); // min
	return F (OFS_RETURN);
}

// vr_grenade.qc:137
float VR_GrenShot_Is (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Is);
	return E (g_)->vr_shootnade && !E (g_)->vr_shot_off;
}

// vr_grenade.qc:144
void VR_GrenShot_Update (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Update);
	if (!qc::VR_GrenShot_Is (g_) || !qbi::cvar_hget (G->cvarh_vr_grenade_shoot) || (E (g_)->carry_player != G->world) ||
	    (E (g_)->vr_gren_trap != G->world) || (E (g_)->solid == qk::SOLID_NOT))
	{
		g_.set (&qfields::takedamage, qk::DAMAGE_NO);
		g_.set (&qfields::vr_shot_radius, 0.0f);
		return;
	}
	// (not DAMAGE_AIM: no autoaim at it, and Quake's grenades bounce off it)
	g_.set (&qfields::takedamage, qk::DAMAGE_YES);
	// (what some touches test: Hipnotic's laser)
	g_.set (&qfields::health, 1.0f);
	g_.set (&qfields::vr_shot_radius,
	        qbi::max_ (0.5f, E (g_)->vr_shot_half + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grenade_shoot_pad))));
}

// vr_grenade.qc:159
void VR_GrenShot_Make (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Make);
	// (as drawn: vr_grenade_scale)
	glm::vec3 lo = bi::drawnbounds (g_, 0.0f);
	glm::vec3 hi = bi::drawnbounds (g_, 1.0f);
	g_.set (&qfields::vr_shootnade, 1.0f);
	g_.set (&qfields::vr_shot_off, 0.0f);
	g_.set (&qfields::vr_shot_half, qbi::max_ (hi.x - lo.x, qbi::max_ (hi.y - lo.y, hi.z - lo.z)) * 0.5f);
	g_.set (&qfields::vr_shot_ownfrom, G->time + qk::VR_GRENSHOT_OWN_GRACE);
	// (its size as drawn: vr_grenade_scale)
	bi::dprint (bi::sprintf (qstr::grenade_s_s_drawn_v_nl, E (g_)->classname.bits (), E (g_)->model.bits (), hi - lo));
	qc::VR_GrenShot_Update (g_);
}

// vr_grenade.qc:172
void VR_GrenShot_Spent (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Spent);
	g_.set (&qfields::vr_shot_off, 1.0f);
	qc::VR_GrenShot_Update (g_);
}

// vr_grenade.qc:179
void VR_GrenShot_Boom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Boom);
	bi::dprint (bi::sprintf (qstr::grenade_s_goes_off_at_v,
	                         E (G->self)->classname.bits (),
	                         E (G->self)->origin,
	                         E (E (G->self)->owner)->classname.bits ()));
	game::self ().set (&qfields::think, E (G->self)->vr_shot_boom);
	QCALLD (E (G->self)->think);
}

// vr_grenade.qc:188
void VR_GrenShot_SetOff (Ent g_, Ent xBy, float xDelay, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_SetOff);
	qc::VR_GrenShot_Spent (g_);
	// if(xBy != world && xBy != g && (xBy.flags & (FL_CLIENT | FL_MONSTER)))
	if ((xBy != G->world) && (xBy != g_) && (float)((int)E (xBy)->flags & (int)40.0f))
	{
		g_.set (&qfields::owner, xBy);
	}
	int fuse = qstr::a_dud.id ();
	if ((!E (g_)->vr_hgren) || E (g_)->vr_hgren_armed)
	{
		fuse = bi::sprintf (qstr::n2f_s_before_its_fuse,
		                    (E (g_)->vr_grenade != 0.0f ? E (g_)->vr_gren_fuse : E (g_)->nextthink) - G->time)
		           .id ();
	}
	bi::dprint (bi::sprintf (qstr::grenade_s_set_off_by_s,
	                         E (g_)->classname.bits (),
	                         E (xBy)->classname.bits (),
	                         xHow,
	                         E (g_)->origin,
	                         E (QI (E (g_)->owner.bits ()))->classname.bits (),
	                         fuse,
	                         qbi::vlen (E (g_)->velocity)));
	if (E (g_)->vr_grenade != 0.0f)
	{
		if (E (g_)->vr_hgren && !E (g_)->vr_hgren_armed)
		{
			// (a dud: no pin, no fuse; it goes off all the same)
			g_.set (&qfields::vr_hgren_armed, 1.0f);
			qc::VR_HandGrenade_GoLive (g_);
		}
		// (its tick: VR_Grenade_Think)
		g_.set (&qfields::vr_gren_fuse, G->time + xDelay);
		G->vr_gren_fuse_last = qbi::max_ (G->vr_gren_fuse_last, E (g_)->vr_gren_fuse);
		return;
	}
	// (Quake's grenade: its think is its blast)
	g_.set (&qfields::vr_shot_boom, E (g_)->think);
	if (E (g_)->vr_ammo_boom)
	{
		// (a launcher's round lying about: its think is its fading; vr_reload.qc)
		g_.set (&qfields::vr_shot_boom, E (g_)->vr_ammo_boom);
	}
	g_.set (&qfields::think, game::Fn (fnum::VR_GrenShot_Boom));
	g_.set (&qfields::nextthink, G->time + xDelay);
}

// vr_grenade.qc:236
float VR_GrenShot_BlowSetsOff (Ent self, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_BlowSetsOff);
	if (G->vr_grenshot_saw != 0.0f)
	{
		G->vr_grenshot_why = qstr::a_running_chainsaw;
		return 1.0f;
	}
	float hand = G->hit_hand;
	if ((hand != qk::cVR_MainHand) && (hand != qk::cVR_OffHand))
	{
		G->vr_grenshot_why = qstr::not_a_hand_s_blow;
		return 0.0f;
	}
	int b = qc::VR_Blow (self, hand).ofs ();
	float heavy = ((E (b)->mh_thing == qk::VR_MTHING_SWORD) || (E (b)->mh_thing == qk::VR_MTHING_AXE) ||
	               (E (b)->mh_thing == qk::VR_MTHING_CLUB) || (E (b)->mh_thing == qk::VR_MTHING_SAW) ||
	               (E (b)->mh_thing == qk::VR_MTHING_CROWBAR)) &&
	              E (b)->mh_kind != qk::VR_MKIND_POMMEL;
	float need = qbi::max_ (0.0f,
	                        qbi::cvar_hget (heavy != 0.0f ? G->cvarh_vr_grenade_melee_speed_weapon
	                                                      : G->cvarh_vr_grenade_melee_speed));
	float least = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grenade_melee_damage));
	G->vr_grenshot_why = game::Str (bi::sprintf (qstr::n1f_m_s_of_1f_1f, E (b)->mh_speed, need, damage, least).id ());
	return (E (b)->mh_speed >= need) && (damage >= least);
}

// vr_grenade.qc:261
void VR_GrenShot_Knock (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Knock);
	float hand = G->hit_hand;
	glm::vec3 v = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((hand == qk::cVR_MainHand) || (hand == qk::cVR_OffHand))
	{
		int b = qc::VR_Blow (self, hand).ofs ();
		v = E (b)->mh_vfar;
		if (E (b)->mh_kind == qk::VR_MKIND_POMMEL || E (b)->mh_kind == qk::VR_MKIND_PUNCH)
		{
			v = E (b)->mh_vgrip;
		}
		glm::vec3 v0 = qc::VR_Blow_ToWorld (self, v);
		v0 = v0 * qc::VRMetersToUnits ();
		v = v0 + self->velocity;
	}
	else
	{
		v = G->hit_dir * qk::VR_GRENSHOT_KNOCK_MIN;
	}
	float speed = qbi::vlen (v);
	if (speed < 1.0f)
	{
		// (no way known: away from you)
		v = E (g_)->origin - self->origin;
		speed = 1.0f;
	}
	float want = qbi::min_ (qk::VR_BAT_MAX_SPEED, qbi::max_ (qk::VR_GRENSHOT_KNOCK_MIN, speed));
	v = v * (want / qbi::max_ (1.0f, qbi::vlen (v)));
	if ((float)((int)E (g_)->flags & (int)qk::FL_ONGROUND) && (v.z < (want * qk::VR_GRENSHOT_KNOCK_LIFT)))
	{
		v.z = want * qk::VR_GRENSHOT_KNOCK_LIFT;
	}
	bi::dprint (
	    bi::sprintf (qstr::grenade_s_batted_by_a_blow, E (g_)->classname.bits (), G->vr_grenshot_why, qbi::vlen (v)));
	qc::VR_Deflect_Send (self, g_, v, hand < 0.0f ? qk::cVR_MainHand : hand, qstr::blow);
}

// vr_grenade.qc:299
float VR_GrenShot_Damage (Ent self, Ent targ, Ent inflictor, Ent attacker, float damage, float xMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Damage);
	if (!qc::VR_GrenShot_Is (targ) || !E (targ)->takedamage || (E (targ)->solid == qk::SOLID_NOT) ||
	    (inflictor == targ) || (damage <= 0.0f))
	{
		return 0.0f;
	}
	if (xMelee != 0.0f)
	{
		if (!QI (qbi::cvar_hget (G->cvarh_vr_grenade_shoot_melee)))
		{
			return 0.0f;
		}
		if (!QI (qc::VR_GrenShot_BlowSetsOff (self, damage)))
		{
			if (G->time < (E (targ)->vr_deflect_time + qk::VR_GRENSHOT_BATTED))
			{
				// (this swing batted it already)
				return 0.0f;
			}
			if ((qbi::cvar_hget (G->cvarh_vr_deflect) && (qbi::vlen (E (targ)->velocity) >= qk::VR_GREN_FLYING)) &&
			    qc::VR_Deflect_IsProjectile (targ))
			{
				bi::dprint (bi::sprintf (qstr::grenade_s_in_flight_met_by, E (targ)->classname.bits (), G->vr_grenshot_why));
				// (VR_Deflect bats it this frame; an empty hand catches it)
				return 0.0f;
			}
			if ((float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				qc::VR_GrenShot_Knock (self, targ);
			}
			return 0.0f;
		}
	}
	int how = qstr::a_hit.id ();
	float delay = 0.0f;
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		how = bi::sprintf (qstr::a_blast_s_s, E (inflictor)->classname.bits ()).id ();
		delay = qk::VR_GRENSHOT_CHAIN;
	}
	else if (xMelee != 0.0f)
	{
		how = bi::sprintf (qstr::a_blow_s, G->vr_grenshot_why).id ();
	}
	else if (inflictor != attacker)
	{
		how = E (inflictor)->classname.id ();
	}
	qc::VR_Highlight_GrenShot (targ, attacker, Str (how));
	qc::VR_GrenShot_SetOff (targ, attacker, delay, Str (how));
	return 1.0f;
}

// vr_grenade.qc:351
float VR_Grenade_On (float xPlayers)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_On);
	float mode = qbi::cvar_hget (G->cvarh_vr_grenade_catch);
	if (xPlayers != 0.0f)
	{
		return mode >= 2.0f;
	}
	return mode >= 1.0f;
}

// vr_grenade.qc:365
void VR_Grenade_Light (Ent g_, float xNewFuse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Light);
	if (xNewFuse || (E (g_)->vr_gren_full <= 0.0f))
	{
		g_.set (&qfields::vr_gren_full, qbi::max_ (0.100000001f, E (g_)->vr_gren_fuse - G->time));
	}
	g_.set (&qfields::vr_gren_ticknext, G->time + 0.150000006f);
	g_.set (&qfields::vr_gren_sparknext, G->time + 0.0599999987f);
	if (!QI (E (g_)->vr_gren_lit))
	{
		g_.set (&qfields::vr_gren_lit, 1.0f);
		qc::sound (g_, qk::CHAN_BODY, qstr::vr_grenade_fuse_wav, 1.0f, qk::ATTN_NORM);
	}
}

// vr_grenade.qc:381
void VR_Grenade_Sparks (Ent g_, float xCount, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Sparks);
	bi::particle2 (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 2.0f),
	               glm::vec3 (0.0f, 0.0f, 1.0f) * xSpeed,
	               qk::QVR_PARTICLE_PRESET_SPARKS,
	               xCount);
}

// vr_grenade.qc:389
void VR_Grenade_Relight (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Relight);
	float t90 = qc::VR_Grenade_Fuse ();
	g_.set (&qfields::vr_gren_fuse, G->time + t90);
	G->vr_gren_fuse_last = qbi::max_ (G->vr_gren_fuse_last, E (g_)->vr_gren_fuse);
	g_.set (&qfields::vr_gren_set, 1.0f);
	g_.set (&qfields::vr_gren_free, 0.0f);
	// (VR_Grenade_Light plays the fizz again on CHAN_BODY: the old one is replaced)
	g_.set (&qfields::vr_gren_lit, 0.0f);
	qc::VR_Grenade_Light (g_, 1.0f);
	G->vr_gren_rearms = G->vr_gren_rearms + 1.0f;
	qc::sound_pitch (g_, qk::CHAN_ITEM, qstr::vr_grenade_pin_wav, 0.5f, qk::ATTN_NORM, 150.0f);
	qc::VR_Grenade_Sparks (g_, 12.0f, 90.0f);
}

// vr_grenade.qc:404
void VR_Grenade_Setup (Ent g_, game::Fn xBoom, float xFuse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Setup);
	g_.set (&qfields::vr_grenade, 1.0f);
	g_.set (&qfields::vr_gren_boom, xBoom);
	g_.set (&qfields::vr_gren_boom0, xBoom);
	g_.set (&qfields::vr_gren_fuse, G->time + xFuse);
	G->vr_gren_fuse_last = qbi::max_ (G->vr_gren_fuse_last, E (g_)->vr_gren_fuse);
	if ((xFuse > 0.0f) && qbi::cvar_hget (G->cvarh_vr_grenade_countdown))
	{
		// (a launcher's or a monster's: its countdown as a hand grenade's)
		qc::VR_Grenade_Light (g_, 1.0f);
	}
	g_.set (&qfields::vr_gren_made, G->time);
	g_.set (&qfields::vr_gren_thrower, E (g_)->owner);
	glm::vec3 v0 = bi::drawnbounds (g_, 0.0f);
	bi::setsize (g_, v0, bi::drawnbounds (g_, 1.0f));
	g_.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	g_.set (&qfields::vr_gren_touch, E (g_)->touch);
	g_.set (&qfields::touch, game::Fn (fnum::VR_Grenade_Touch));
	g_.set (&qfields::flags, (float)((int)E (g_)->flags | (int)qk::FL_FORCEGRABBABLE));
	// nothing to take: VR_Carry_Setup keeps it as carry_use
	g_.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	g_.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	qc::SetThrownWeaponDealDamage (g_, 0.0f);
	qc::SetThrownWeaponDisappearOnHit (g_, 0.0f);
	// (a rigid body: vr_rigid)
	qc::VR_Carry_Setup (g_);
	// Quake's tumble, in radians
	g_.set (&qfields::vr_spin, qc::VRThrowSpinCapped (E (g_)->avelocity * 0.0174532998f));
	g_.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::vr_gren_lastvel, E (g_)->velocity);
	g_.set (&qfields::vr_gren_lastorg, E (g_)->origin);
	g_.set (&qfields::think, game::Fn (fnum::VR_Grenade_Think));
	g_.set (&qfields::nextthink, G->time);
	bi::setorigin (g_, E (g_)->origin);
}

// vr_grenade.qc:440
void VR_Grenade_Make (Ent g_, game::Fn xBoom, float xFuse, float xPlayers)
{
	const FnFrame frame (fnum::VR_Grenade_Make);
	if (qc::VR_Grenade_On (xPlayers) != 0.0f)
	{
		qc::VR_Grenade_Setup (g_, xBoom, xFuse);
	}
	// (caught or not, a shot sets it off: vr_grenade_shoot)
	qc::VR_GrenShot_Make (g_);
	// (a projectile: it meets a knocked-down body and goes off on it, as on one standing: weapons.qc)
	qc::VR_Proj_Mark (g_);
}

// vr_grenade.qc:451
void VR_Grenade_Detach (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Detach);
	int p = E (g_)->carry_player.ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	qc::VR_Hand_ReleaseThing (Ent (p), g_, qstr::went_off);
	g_.set (&qfields::carry_player, G->world);
	g_.set (&qfields::carry_2h, 0.0f);
}

// vr_grenade.qc:464
void VR_Grenade_Explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Explode);
	int holder = E (G->self)->carry_player.ofs ();
	if (holder != G->world.ofs ())
	{
		qc::VR_Grenade_Detach (G->self);
		if ((float)((int)E (E (G->self)->vr_gren_thrower)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			// (the player's own attack would be halved and scaled by Self Damage)
			game::self ().set (&qfields::owner, E (G->self)->vr_gren_thrower);
			// (the thrower's own blast, even if it was returned once)
			game::self ().set (&qfields::vr_gren_boom, E (G->self)->vr_gren_boom0);
		}
		bi::dprint (bi::sprintf (qstr::grenade_s_went_off_in_s,
		                         E (G->self)->classname.bits (),
		                         E (holder)->netname.bits (),
		                         E (G->self)->origin));
	}
	else
	{
		bi::dprint (bi::sprintf (qstr::grenade_s_goes_off_at_v,
		                         E (G->self)->classname.bits (),
		                         E (G->self)->origin,
		                         E (E (G->self)->owner)->classname.bits ()));
	}
	qc::VR_Grenade_Spent (G->self);
	// (not falling out of the hand)
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	QCALLD (E (G->self)->vr_gren_boom);
	if (holder != G->world.ofs ())
	{
		bi::dprint (bi::sprintf (qstr::grenade_s_has_g_health_left, E (holder)->netname.bits (), E (holder)->health));
	}
}

// vr_grenade.qc:491
void VR_Grenade_BounceSound (Ent self, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_BounceSound);
	if (G->time < self->vr_gren_bouncenext)
	{
		return;
	}
	self.set (&qfields::vr_gren_bouncenext, G->time + 0.0799999982f);
	qc::sound (self, qk::CHAN_VOICE, qstr::weapons_bounce_wav, qbi::min_ (1.0f, 0.25f + (xSpeed / 400.0f)), qk::ATTN_NORM);
	self.set (&qfields::vr_gren_bounces, self->vr_gren_bounces + 1.0f);
	if (self->vr_gren_bounces == 1.0f)
	{
		bi::dprint (bi::sprintf (qstr::grenade_s_first_bounces_at_v, self->classname.bits (), self->origin, xSpeed));
	}
}

// vr_grenade.qc:509
float VR_Grenade_OnBody (Ent self, Ent xWho)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_OnBody);
	if ((!(float)((int)E (xWho)->flags & (int)qk::FL_CLIENT) || !E (xWho)->ishuman) ||
	    !(!(!(float)((int)E (xWho)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))))
	{
		return 1.0f;
	}
	glm::vec3 d = (self->origin + ((self->mins + self->maxs) * 0.5f)) - E (xWho)->origin;
	d.z = 0.0f;
	float t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_box3d_player_radius)) * 0.00999999978f;
	t0 = t0 * qc::VRMetersToUnits ();
	float r = (t0 + self->maxs.x) + qk::VR_GREN_BODY_MARGIN;
	return float (qbi::vlen (d) <= r);
}

// vr_grenade.qc:522
void VR_Grenade_Spent (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Spent);
	g_.set (&qfields::vr_gren_fuse, 0.0f);
	g_.set (&qfields::vr_gren_lit, 0.0f);
	g_.set (&qfields::vr_gren_free, 0.0f);
	g_.set (&qfields::vr_rigid, 0.0f);
	g_.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::flags, E (g_)->flags - (float)((int)E (g_)->flags & (int)qk::FL_FORCEGRABBABLE));
	g_.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	g_.set (&qfields::vr_wpntouch, game::Fn (fnum::SUB_Null));
	qc::VR_GrenShot_Spent (g_);
}

// vr_grenade.qc:537
void VR_Grenade_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Touch);
	if ((qc::VR_OwnerSpared (game::self (), G->other) || (E (G->self)->carry_player != G->world) ||
	     !E (G->self)->vr_gren_fuse) ||
	    E (G->self)->vr_gren_trap != G->world)
	{
		return;
	}
	if (E (G->other)->takedamage != qk::DAMAGE_AIM)
	{
		// (a bounce off a door, a lift, another prop: its sound)
		QCALLD (E (G->self)->vr_gren_touch);
		return;
	}
	if (!QI (qc::VR_Grenade_OnBody (game::self (), G->other)))
	{
		// (in a VR player's box, but by the hands: to be caught)
		return;
	}
	bi::dprint (bi::sprintf (qstr::grenade_s_hits_s_at_v,
	                         E (G->self)->classname.bits (),
	                         E (G->other)->classname.bits (),
	                         E (G->self)->origin));
	float fuse = E (G->self)->vr_gren_fuse;
	float oldFlags = E (G->self)->flags;
	qc::VR_Grenade_Spent (G->self);
	QCALLD (E (G->self)->vr_gren_touch);
	if (E (G->self)->touch == game::Fn (fnum::VR_Grenade_Touch))
	{
		game::self ().set (&qfields::vr_gren_fuse, fuse);
		G->vr_gren_fuse_last = qbi::max_ (G->vr_gren_fuse_last, E (G->self)->vr_gren_fuse);
		game::self ().set (&qfields::vr_rigid, 1.0f);
		game::self ().set (&qfields::flags, oldFlags);
		game::self ().set (&qfields::handtouch, game::Fn (fnum::VR_Carry_Handtouch));
		game::self ().set (&qfields::vr_wpntouch, game::Fn (fnum::VR_Carry_Weapontouch));
		// (shots meet it again: VR_GrenShot_Update at its tick)
		game::self ().set (&qfields::vr_shot_off, 0.0f);
	}
}

// vr_grenade.qc:571
void VR_Grenade_Caught (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Caught);
	int p = self->carry_player.ofs ();
	float hand = qk::cVR_MainHand;
	if ((E (p)->offhand_held == self) && (E (p)->mainhand_held != self))
	{
		hand = qk::cVR_OffHand;
	}
	if (!QI (qc::VR_HandGrenade_Armed (self)))
	{
		bi::dprint (bi::sprintf (qstr::grenade_an_unarmed_hand_grenade_in, hand));
		// (no fuse to set: its pin, VR_HandGrenade_Arm)
		return;
	}
	if (self->vr_gren_lit && self->vr_gren_free)
	{
		bi::dprint (bi::sprintf (qstr::grenade_caught_lit_in_hand_g, hand, self->vr_gren_fuse - G->time));
		qc::VR_Grenade_Relight (self);
		return;
	}
	float left = self->vr_gren_fuse - G->time;
	float newFuse = !self->vr_gren_set || qbi::cvar_hget (G->cvarh_vr_grenade_fuse_regrab);
	if (newFuse != 0.0f)
	{
		float fuse = qbi::min_ (5.0f, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_grenade_held_fuse)));
		self.set (&qfields::vr_gren_fuse, qbi::max_ (self->vr_gren_fuse, G->time + fuse));
		G->vr_gren_fuse_last = qbi::max_ (G->vr_gren_fuse_last, self->vr_gren_fuse);
		self.set (&qfields::vr_gren_set, 1.0f);
		bi::dprint (bi::sprintf (qstr::grenade_caught_in_hand_g_the, hand, left, self->vr_gren_fuse - G->time));
	}
	else
	{
		bi::dprint (bi::sprintf (qstr::grenade_caught_again_in_hand_g, hand, left));
	}
	qc::VR_Grenade_Light (self, newFuse);
}

// vr_grenade.qc:609
float VR_Grenade_Is (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Is);
	return E (e)->vr_grenade || (E (e)->think == game::Fn (fnum::OgreGrenadeExplode)) ||
	       (E (e)->think == game::Fn (fnum::MultiGrenadeExplode));
}

// vr_grenade.qc:620
void VR_Grenade_Return (Ent g_, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Return);
	if (!qbi::cvar_hget (G->cvarh_vr_grenade_return_full) || E (g_)->vr_gren_returned)
	{
		return;
	}
	if (E (g_)->vr_grenade != 0.0f)
	{
		if (E (g_)->vr_gren_boom != game::Fn (fnum::OgreGrenadeExplode))
		{
			return;
		}
		g_.set (&qfields::vr_gren_boom, game::Fn (fnum::GrenadeExplode));
		g_.set (&qfields::vr_gren_touch, game::Fn (fnum::GrenadeTouch));
	}
	else if (E (g_)->think == game::Fn (fnum::OgreGrenadeExplode))
	{
		// (Quake's grenade, vr_grenade_catch 0: its fuse and touch)
		g_.set (&qfields::think, game::Fn (fnum::GrenadeExplode));
		g_.set (&qfields::touch, game::Fn (fnum::GrenadeTouch));
	}
	else
	{
		return;
	}
	g_.set (&qfields::vr_gren_returned, 1.0f);
	bi::dprint (bi::sprintf (qstr::grenade_s_s_goes_off_as, E (g_)->classname.bits (), xHow));
}

// vr_grenade.qc:650
glm::vec3 VR_Grenade_PalmDir (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_PalmDir);
	glm::vec3 ternary;
	glm::vec3 oldForward = G->v_forward;
	glm::vec3 oldRight = G->v_right;
	glm::vec3 oldUp = G->v_up;
	bi::makevectors (
	    (E (p)->handrot * float (xHand != qk::cVR_OffHand)) + (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)));
	// (cVR_MainHand: the right controller)
	if (xHand == qk::cVR_MainHand)
	{
		ternary = G->v_right * -1.0f;
	}
	else
	{
		ternary = G->v_right;
	}
	glm::vec3 palm = ternary;
	G->v_forward = oldForward;
	G->v_right = oldRight;
	G->v_up = oldUp;
	return palm;
}

// vr_grenade.qc:672
float VR_Grenade_HandCatches (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_HandCatches);
	if ((!self->ishuman || self->health <= 0.0f) || !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))))
	{
		return 0.0f;
	}
	if (qc::VR_FlatPlay (self) && (G->time > self->vr_flatcatch_until))
	{
		return 0.0f;
	}
	F (OFS_RETURN) = qc::VR_Melee_Thing (self, xHand);
	if (F (OFS_RETURN) != qk::VR_MTHING_FIST || !qc::VR_Hand_Free (self, xHand, 0.0f))
	{
		return 0.0f;
	}
	// (flat play: the free hand guiding the other's throw: flatthrow2)
	if (qc::VR_FlatThrow_Guides (self, xHand) != 0.0f)
	{
		return 0.0f;
	}
	if (E (b)->mh_pushing ||
	    (G->time <= self->vr_bashdef_until && (self->vr_bashdef_hand == xHand || self->vr_bashdef_hand < 0.0f)))
	{
		return 0.0f;
	}
	float t0 = qbi::vlen (E (b)->mh_vfar);
	return float (t0 < qc::VR_Deflect_Need (b));
}

// vr_grenade.qc:699
void VR_Grenade_Take (Ent p, float xHand, Ent g_, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Take);
	bi::dprint (
	    bi::sprintf (qstr::grenade_s_caught_in_flight_by, E (g_)->classname.bits (), xHand, xHow, qbi::vlen (E (g_)->velocity)));
	g_.set (&qfields::vr_gren_trap, G->world);
	qc::VR_Carry_Start (p, xHand, g_);
}

// vr_grenade.qc:708
void VR_Grenade_TrapHold (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_TrapHold);
	int p = E (g_)->vr_gren_trap.ofs ();
	float h = E (g_)->vr_gren_trap_hand;
	glm::vec3 v4 = (E (p)->handpos * float (h != qk::cVR_OffHand)) + (E (p)->offhandpos * float (h == qk::cVR_OffHand));
	QSETV (OFS_RETURN, qc::VR_Grenade_PalmDir (Ent (p), h));
	glm::vec3 at = v4 + (QV (OFS_RETURN) * (qk::VR_GREN_PALM + E (g_)->maxs.x));
	bi::setorigin (g_, at - ((E (g_)->mins + E (g_)->maxs) * 0.5f));
	glm::vec3 v6 = (E (p)->handvel * float (h != qk::cVR_OffHand)) + (E (p)->offhandvel * float (h == qk::cVR_OffHand));
	glm::vec3 v7 = v6 * qc::VRMetersToUnits ();
	g_.set (&qfields::velocity, v7);
}

// vr_grenade.qc:720
float VR_Grenade_Trap (Ent self, float xHand, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Trap);
	float window = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grenade_catch_window)));
	if (window <= 0.0f)
	{
		return 0.0f;
	}
	glm::vec3 palm = qc::VR_Grenade_PalmDir (self, xHand);
	float t0 = qdot (palm, qbi::normalize (E (g_)->velocity * -1.0f));
	if (t0 < qk::VR_GREN_PALM_FACING)
	{
		// (the edge or back of the hand: it flies on)
		return 0.0f;
	}
	t0 = qbi::vlen (E (g_)->velocity);
	float t1 = qdot (palm, qbi::normalize (E (g_)->velocity * -1.0f));
	bi::dprint (bi::sprintf (qstr::grenade_s_stopped_by_the_open, E (g_)->classname.bits (), xHand, t0, t1, window));
	g_.set (&qfields::vr_gren_trap, self);
	g_.set (&qfields::vr_gren_trap_hand, xHand);
	g_.set (&qfields::vr_gren_trap_time, G->time);
	g_.set (&qfields::vr_gren_trap_until, G->time + window);
	g_.set (&qfields::movetype, qk::MOVETYPE_NONE);
	g_.set (&qfields::flags, E (g_)->flags - (float)((int)E (g_)->flags & (int)qk::FL_ONGROUND));
	qc::VR_Grenade_TrapHold (g_);
	// (a soft slap into the palm)
	qc::sound (g_, qk::CHAN_VOICE, qstr::weapons_bounce_wav, 0.349999994f, qk::ATTN_NORM);
	qc::VR_Haptic_GrenadeTrap (xHand);
	return 1.0f;
}

// vr_grenade.qc:748
float VR_Grenade_TrapTick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_TrapTick);
	const Ent self = game::self ();
	int p = self->vr_gren_trap.ofs ();
	float h = self->vr_gren_trap_hand;
	float lost = (E (p)->health <= 0.0f) || !qc::VRIsHandEmpty (Ent (p), h);
	if (!lost && ((!(!(float)((int)E (p)->vrbits0 & (int)qk::FL_CLIENT))) * (h != qk::cVR_OffHand)) +
	                 ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand)))
	{
		bi::sprintf (qstr::the_palm_s_grip_2f_s, G->time - self->vr_gren_trap_time);
		qc::VR_Grenade_Take (Ent (p), h, G->self, Str (QI (F (OFS_RETURN))));
		return 0.0f;
	}
	if (!lost && G->time <= self->vr_gren_trap_until)
	{
		qc::VR_Grenade_TrapHold (G->self);
		return 1.0f;
	}
	self.set (&qfields::vr_gren_trap, G->world);
	// (a rigid body again: movetype, solid, vr_rigid)
	qc::VR_Carry_Loose (G->self);
	glm::vec3 v3 = (E (p)->handvel * float (h != qk::cVR_OffHand)) + (E (p)->offhandvel * float (h == qk::cVR_OffHand));
	glm::vec3 v4 = v3 * qc::VRMetersToUnits ();
	self.set (&qfields::velocity, v4);
	bi::dprint (
	    bi::sprintf (qstr::grenade_s_drops_from_the_open, self->classname.bits (), h, G->time - self->vr_gren_trap_time));
	return 0.0f;
}

// vr_grenade.qc:774
float VR_Grenade_Meet (float xHand, Ent g_, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Meet);
	const Ent self = game::self ();
	if ((((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	     ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))) != 0.0f)
	{
		qc::VR_Grenade_Take (G->self, xHand, g_, xHow);
		return 1.0f;
	}
	return qc::VR_Grenade_Trap (self, xHand, g_);
}

// vr_grenade.qc:785
float VR_Grenade_InFlight (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_InFlight);
	return E (g_)->vr_grenade && E (g_)->vr_gren_fuse && (E (g_)->carry_player == G->world) &&
	       (qbi::vlen (E (g_)->velocity) >= qk::VR_GREN_FLYING);
}

// vr_grenade.qc:791
float VR_Grenade_Catchable (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Catchable);
	return E (g_)->vr_grenade && (E (g_)->vr_gren_fuse > G->time) && (E (g_)->carry_player == G->world) &&
	       (E (g_)->vr_gren_trap == G->world) && ((G->time - E (g_)->vr_gren_made) >= qk::VR_GREN_CATCH_AGE) &&
	       (qbi::vlen (E (g_)->velocity) >= qk::VR_GREN_FLYING);
}

// vr_grenade.qc:800
void VR_Grenade_CatchCheck (float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_CatchCheck);
	const Ent self = game::self ();
	// (no fuse burning anywhere: nothing to catch)
	if (G->time >= G->vr_gren_fuse_last)
	{
		return;
	}
	if (!qc::VR_Grenade_On (0.0f) || !qc::VR_Grenade_HandCatches (self, xHand, b))
	{
		return;
	}
	glm::vec3 v4 = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	               (self->offhandpos * float (xHand == qk::cVR_OffHand));
	QSETV (OFS_RETURN, qc::VR_Grenade_PalmDir (G->self, xHand));
	glm::vec3 palm = v4 + (QV (OFS_RETURN) * qk::VR_GREN_PALM);
	float t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grenade_catch_radius)) * 0.00999999978f;
	float reach = t1 * qc::VRMetersToUnits ();
	float dt = qbi::max_ (G->frametime, 0.0109999999f);
	RadiusList inRange (palm, 160.0f);
	int g_ = inRange.next ();
	while (frame.turn () && g_)
	{
		if (!QI (qc::VR_Grenade_Catchable (Ent (g_))))
		{
		}
		else
		{
			glm::vec3 mid = E (g_)->origin + ((E (g_)->mins + E (g_)->maxs) * 0.5f);
			float d = qc::VR_SegmentDistanceEps (mid - (E (g_)->velocity * dt),
			                                     mid + (E (g_)->velocity * (dt * 0.5f)),
			                                     palm,
			                                     palm,
			                                     9.99999975e-05f,
			                                     9.99999975e-05f);
			if (d <= (reach + E (g_)->maxs.x))
			{
				bi::sprintf (qstr::the_palm_s_reach_1f_units, d);
				if (qc::VR_Grenade_Meet (xHand, Ent (g_), Str (QI (F (OFS_RETURN)))) != 0.0f)
				{
					return;
				}
			}
		}
		g_ = inRange.next ();
	}
}

// vr_grenade.qc:834
float VR_Grenade_HandTouch (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_HandTouch);
	if (!E (G->self)->vr_grenade || !E (G->self)->vr_gren_fuse ||
	    ((qbi::vlen (E (G->self)->velocity) < qk::VR_GREN_FLYING) && (E (G->self)->vr_gren_trap == G->world)))
	{
		return 0.0f;
	}
	if (!QI (qc::VR_Grenade_Catchable (G->self)))
	{
		return 1.0f;
	}
	int g_ = G->self.ofs ();
	G->self = xPlayer;
	int t90 = qc::VR_Blow (game::self (), xHand).ofs ();
	if (qc::VR_Grenade_HandCatches (game::self (), xHand, Ent (t90)) != 0.0f)
	{
		qc::VR_Grenade_Meet (xHand, Ent (g_), qstr::touched);
	}
	G->self = Ent (g_);
	return 1.0f;
}

// vr_grenade.qc:855
void VR_Grenade_Released (Ent xBox, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Released);
	if (!QI (E (xBox)->vr_grenade))
	{
		return;
	}
	if (!QI (qc::VR_HandGrenade_Armed (xBox)))
	{
		if (bi::clientpref (G->self, G->cvarh_vr_handgrenade_arm) == 1.0f)
		{
			qc::VR_HandGrenade_Arm (G->self, xBox, xHand, qstr::the_lever_flies_off_as_it);
		}
		else
		{
			bi::dprint (qstr::grenade_a_hand_grenade_let_go);
		}
	}
	xBox.set (&qfields::owner, G->self);
	// (not caught again by the hand it leaves)
	xBox.set (&qfields::vr_gren_made, G->time);
	// (nor shot by you as it leaves the hand)
	xBox.set (&qfields::vr_shot_ownfrom, G->time + qk::VR_GRENSHOT_OWN_GRACE);
	// (it hurts by going off, not as a thrown box)
	qc::SetThrownWeaponDealDamage (xBox, 0.0f);
	if (qc::VR_HandGrenade_Armed (xBox) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::grenade_let_go_of_at_v,
		                         E (xBox)->velocity,
		                         qbi::vlen (E (xBox)->velocity),
		                         E (xBox)->vr_gren_fuse - G->time));
	}
	else
	{
		bi::dprint (bi::sprintf (qstr::grenade_let_go_of_at_v_2, E (xBox)->velocity, qbi::vlen (E (xBox)->velocity)));
	}
	if (qbi::vlen (E (xBox)->velocity) >= qk::VR_GREN_FLYING)
	{
		// (thrown; dropped, it keeps its thrower's blast)
		qc::VR_Grenade_Return (xBox, qstr::thrown_back);
	}
	if (E (xBox)->vr_hgren_prox && E (xBox)->vr_hgren_armed)
	{
		qc::VR_HandGrenade_Mine (xBox, G->self);
	}
}

// vr_grenade.qc:896
void VR_Grenade_Cue (float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Cue);
	// (sparks once a hand set its fuse: not a launcher's in flight)
	if (E (G->self)->vr_gren_set && (G->time >= E (G->self)->vr_gren_sparknext))
	{
		game::self ().set (&qfields::vr_gren_sparknext, G->time + 0.0599999987f);
		qc::VR_Grenade_Sparks (G->self, 2.0f, 60.0f);
	}
	if (G->time < E (G->self)->vr_gren_ticknext)
	{
		return;
	}
	float left = E (G->self)->vr_gren_fuse - G->time;
	// (its fuse when lit: the ticks quicken over it, whatever its length)
	float full = qbi::max_ (0.100000001f, E (G->self)->vr_gren_full);
	G->vr_gren_ticks = G->vr_gren_ticks + 1.0f;
	// float gap = VR_GREN_TICK_FAST + (VR_GREN_TICK_SLOW - VR_GREN_TICK_FAST) * min(1, max(0, left / full));
	float gap = 0.0799999982f + (0.420000017f * qbi::min_ (1.0f, qbi::max_ (0.0f, left / full)));
	game::self ().set (&qfields::vr_gren_ticknext, G->time + gap);
	qc::sound (G->self, qk::CHAN_AUTO, qstr::vr_grenade_tick_wav, 0.800000012f, qk::ATTN_NORM);
	float t0 = xHeld != 0.0f;
	if (QI (t0))
	{
		t0 = E (E (G->self)->carry_player)->ishuman;
	}
	if (xHeld && t0)
	{
		int p = E (G->self)->carry_player.ofs ();
		int oldSelf = G->self.ofs ();
		G->self = Ent (p);
		if (E (p)->mainhand_held.ofs () == oldSelf)
		{
			qc::VR_Haptic_GrenadeTick (qk::cVR_MainHand);
		}
		if (E (p)->offhand_held.ofs () == oldSelf)
		{
			qc::VR_Haptic_GrenadeTick (qk::cVR_OffHand);
		}
		G->self = Ent (oldSelf);
	}
}

// vr_grenade.qc:931
void VR_Grenade_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Think);
	game::self ().set (&qfields::nextthink, G->time);
	float held = E (G->self)->carry_player != G->world;
	if (held && !E (G->self)->vr_gren_held)
	{
		qc::VR_Grenade_Caught (game::self ());
	}
	float wasHeld = E (G->self)->vr_gren_held;
	game::self ().set (&qfields::vr_gren_held, held);
	// (not in a hand or a palm)
	qc::VR_GrenShot_Update (G->self);
	if ((G->time >= E (G->self)->vr_gren_fuse) && qc::VR_HandGrenade_Armed (G->self) &&
	    (E (G->self)->vr_gren_fuse > 0.0f || !E (G->self)->vr_hgren_prox))
	{
		qc::VR_Grenade_Explode ();
		return;
	}
	if ((E (G->self)->vr_gren_trap != G->world) && qc::VR_Grenade_TrapTick ())
	{
		game::self ().set (&qfields::vr_gren_lastvel, E (G->self)->velocity);
		game::self ().set (&qfields::vr_gren_lastorg, E (G->self)->origin);
		// (in an open palm)
		return;
	}
	if (E (G->self)->vr_gren_lit != 0.0f)
	{
		if (!QI (held))
		{
			game::self ().set (&qfields::vr_gren_free, 1.0f);
		}
		qc::VR_Grenade_Cue (held);
	}
	float moved = qbi::vlen (E (G->self)->origin - E (G->self)->vr_gren_lastorg);
	if ((!held) && (!wasHeld) && (G->frametime > 0.0f) && ((G->time - E (G->self)->vr_deflect_time) > 0.0500000007f) &&
	    (moved < (((qbi::vlen (E (G->self)->vr_gren_lastvel) * G->frametime) * 2.0f) + 16.0f)))
	{
		glm::vec3 dv = E (G->self)->velocity - E (G->self)->vr_gren_lastvel;
		float t92 = qc::VR_Deflect_Gravity (G->self);
		dv.z = dv.z + (t92 * G->frametime);
		if ((qbi::vlen (dv) > qk::VR_GREN_BOUNCE) && (qdot (dv, E (G->self)->vr_gren_lastvel) < 0.0f) &&
		    QCPP_SNE (bi::substring (E (G->self)->model, 0.0f, 15.0f).id (), qstr::progs_vr_round))
		{
			qc::VR_Grenade_BounceSound (game::self (), qbi::vlen (dv));
		}
	}
	game::self ().set (&qfields::vr_gren_lastvel, E (G->self)->velocity);
	game::self ().set (&qfields::vr_gren_lastorg, E (G->self)->origin);
}

// vr_grenade.qc:997
float VR_HandGrenade_Ammo (Ent p, Ent g_)
{
	const FnFrame frame (fnum::VR_HandGrenade_Ammo);
	float ternary;
	if (E (g_)->vr_hgren_multi != 0.0f)
	{
		ternary = E (p)->ammo_multi_rockets;
		return ternary;
	}
	ternary = E (p)->ammo_rockets;
	return ternary;
}

// vr_grenade.qc:1003
float VR_HandGrenade_MaxAmmo (Ent p, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_MaxAmmo);
	float ternary;
	if (E (g_)->vr_hgren_multi != 0.0f)
	{
		ternary = qk::AID_MULTI_ROCKETS;
	}
	else
	{
		ternary = qk::AID_ROCKETS;
	}
	return qc::VR_MaxAmmo (p, ternary);
}

// vr_grenade.qc:1009
void VR_HandGrenade_AmmoBack (Ent p, Ent g_)
{
	const FnFrame frame (fnum::VR_HandGrenade_AmmoBack);
	if (E (g_)->vr_hgren_multi != 0.0f)
	{
		p.set (&qfields::ammo_multi_rockets, E (p)->ammo_multi_rockets + 1.0f);
		return;
	}
	p.set (&qfields::ammo_rockets, E (p)->ammo_rockets + 1.0f);
}

// vr_grenade.qc:1022
float VR_HandGrenade_WantsMulti (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_WantsMulti);
	float ternary;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = qk::QVR_VRBITS0_MAINHAND_SECONDARY;
	}
	else
	{
		ternary = qk::QVR_VRBITS0_OFFHAND_SECONDARY;
	}
	return !(!(float)((int)E (p)->vrbits0 & (int)ternary));
}

// vr_grenade.qc:1028
float VR_HandGrenade_Armed (Ent g_)
{
	const FnFrame frame (fnum::VR_HandGrenade_Armed);
	return (!E (g_)->vr_hgren) || E (g_)->vr_hgren_armed;
}

// vr_grenade.qc:1034
float VR_HandGrenade_Unarmed (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Unarmed);
	return E (g_)->vr_hgren && !E (g_)->vr_hgren_armed;
}

// vr_grenade.qc:1040
float VR_HandGrenade_AtPouch (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_AtPouch);
	float ternary;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_handgrenade)))
	{
		return 0.0f;
	}
	if (xHand == qk::VR_HAND_FIELD)
	{
		ternary = E (p)->mainhand_hotspot;
	}
	else
	{
		ternary = E (p)->offhand_hotspot;
	}
	return ternary == qk::QVR_HS_GRENADE_POUCH;
}

// vr_grenade.qc:1050
void VR_HandGrenade_Haptic (Ent p, float xHand, float xDuration, float xFrequency, float xAmplitude)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Haptic);
	if (!QI (E (p)->ishuman))
	{
		return;
	}
	const SelfScope selfScope (p);
	bi::haptic (xHand, 0.0f, xDuration, xFrequency, xAmplitude);
}

// vr_grenade.qc:1063
void VR_HandGrenade_AmmoChanged (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_AmmoChanged);
	const SelfScope selfScope (p);
	qc::W_SetCurrentAmmo (game::self ());
}

// vr_grenade.qc:1074
Str VR_HandGrenade_Model (float xProx, float xMulti)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Model);
	int ternary, ternary_77502;
	// return xProx ? VR_RELOAD_PROX : (xMulti ? VR_RELOAD_MULTI : VR_RELOAD_GRENADE);
	if (xProx != 0.0f)
	{
		ternary = G->VR_RELOAD_PROX_;
		return Str (ternary);
	}
	if (xMulti != 0.0f)
	{
		ternary_77502 = G->VR_RELOAD_MULTI_;
	}
	else
	{
		ternary_77502 = G->VR_RELOAD_GRENADE_;
	}
	ternary = ternary_77502;
	return Str (ternary);
}

// vr_grenade.qc:1081
void VR_HandGrenade_Look (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Look);
	float ternary;
	if (E (g_)->vr_hgren_armed != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qk::VR_HGREN_SKIN_UNARMED;
	}
	g_.set (&qfields::skin, ternary);
}

// vr_grenade.qc:1088
void VR_HandGrenade_GoLive (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_GoLive);
	int ternary, ternary_77501;
	if (E (g_)->vr_hgren_prox != 0.0f)
	{
		ternary = qstr::proximity_grenade.id ();
	}
	else
	{
		if (E (g_)->vr_hgren_multi != 0.0f)
		{
			ternary_77501 = qstr::multigrenade.id ();
		}
		else
		{
			ternary_77501 = qstr::grenade.id ();
		}
		ternary = ternary_77501;
	}
	g_.set (&qfields::classname, game::Str (ternary));
	// (no longer passing through a gun to its muzzle: VR_Reload_LooseFrame)
	g_.set (&qfields::vr_ammo_pass, 0.0f);
	qc::VR_HandGrenade_Look (g_);
	// (held: the hand's kind a grenade's now, no longer a round's: vr_carry.qc)
	qc::VR_Hand_Rekind (g_);
}

// vr_grenade.qc:1100
void VR_HandGrenade_Arm (Ent self, Ent g_, float xHand, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Arm);
	// (the launcher's and the ogre's: from the pin, or the release, to the blast)
	float fuse = qc::VR_Grenade_Fuse ();
	g_.set (&qfields::vr_hgren_armed, 1.0f);
	// the live grenade's look: its lit band, and its smoke trail
	qc::VR_HandGrenade_GoLive (g_);
	if (bi::clientpref (self, G->cvarh_vr_handgrenade_arm) != 1.0f)
	{
		qc::sound (g_, qk::CHAN_AUTO, qstr::vr_grenade_pin_wav, 1.0f, qk::ATTN_NORM);
	}
	bi::particle2 (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 2.0f),
	               glm::vec3 (0.0f, 0.0f, 90.0f),
	               qk::QVR_PARTICLE_PRESET_SPARKS,
	               6.0f);
	if (E (g_)->carry_player != G->world)
	{
		qc::VR_HandGrenade_Haptic (E (g_)->carry_player, xHand, 0.0799999982f, 180.0f, 0.699999988f);
	}
	if (E (g_)->vr_hgren_prox != 0.0f)
	{
		// (no fuse: VR_Grenade_Think)
		g_.set (&qfields::vr_gren_fuse, 0.0f);
		bi::dprint (bi::sprintf (qstr::grenade_proximity_grenade_armed_s_a, xHow));
		return;
	}
	g_.set (&qfields::vr_gren_fuse, G->time + fuse);
	G->vr_gren_fuse_last = qbi::max_ (G->vr_gren_fuse_last, E (g_)->vr_gren_fuse);
	// (the pin set it: a catch doesn't, unless Fuse Resets Every Catch)
	g_.set (&qfields::vr_gren_set, 1.0f);
	qc::VR_Grenade_Light (g_, 1.0f);
	bi::dprint (bi::sprintf (qstr::grenade_hand_grenade_armed_s_goes, xHow, fuse));
}

// vr_grenade.qc:1135
Ent VR_HandGrenade_Make (Ent p, float xFront, float xAid, glm::vec3 xOrg, glm::vec3 xAngles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Make);
	float ternary_77515, ternary_77516;
	int ternary;
	float prox = xFront == WID_PROXIMITY_GUN;
	float multi = (!prox) && (xAid == qk::AID_MULTI_ROCKETS);
	int g_ = bi::spawn ().ofs ();
	// g.classname = VR_RELOAD_FRONTCLASS;
	Ent (g_).set (&qfields::classname, game::Str (G->VR_RELOAD_FRONTCLASS_));
	Ent (g_).set (&qfields::owner, p);
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (g_).set (&qfields::solid, qk::SOLID_BBOX);
	bi::setmodel (Ent (g_), Str (QI (qc::VR_HandGrenade_Model (prox, multi).bits ())));
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (g_), xOrg);
	Ent (g_).set (&qfields::angles, xAngles);
	if (multi != 0.0f)
	{
		// (a model's pitch is the other way)
		glm::vec3 v0 = (glm::vec3 (-1.0f, 0.0f, 0.0f) * xAngles.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * xAngles.y);
		bi::makevectors (v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * xAngles.z));
		glm::vec3 a = qc::VR_AxeStick_Angles (G->v_up * -1.0f, G->v_forward);
		v0 = (glm::vec3 (-1.0f, 0.0f, 0.0f) * a.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * a.y);
		Ent (g_).set (&qfields::angles, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * a.z));
	}
	Ent (g_).set (&qfields::vr_hgren_multi, multi);
	Ent (g_).set (&qfields::vr_hgren_prox, prox);
	if (multi != 0.0f)
	{
		// (rogue's: a launcher's grenade on what it hits, its cluster on its fuse)
		Ent (g_).set (&qfields::touch, game::Fn (fnum::MultiGrenadeTouch));
		qc::VR_Grenade_Setup (Ent (g_), game::Fn (fnum::MultiGrenadeExplode), 0.0f);
		// (a proximity grenade: a mine once armed and let go of)
	}
	else
	{
		if (prox != 0.0f)
		{
			ternary = game::Fn (fnum::SUB_Null).num ();
		}
		else
		{
			ternary = game::Fn (fnum::GrenadeTouch).num ();
		}
		Ent (g_).set (&qfields::touch, game::Fn (ternary));
		qc::VR_Grenade_Setup (Ent (g_), game::Fn (fnum::GrenadeExplode), 0.0f);
		// (a small round lying about: as the shells)
	}
	Ent (g_).set (&qfields::flags, (float)((int)E (g_)->flags | (int)qk::FL_EASYHANDTOUCH));
	Ent (g_).set (&qfields::vr_hgren, 1.0f);
	// (the pin: VR_HandGrenade_Arm)
	Ent (g_).set (&qfields::vr_gren_fuse, 0.0f);
	// g.vr_ammo_front = prox ? WID_PROXIMITY_GUN : WID_GRENADE_LAUNCHER;
	if (prox != 0.0f)
	{
		ternary_77515 = 9.0f;
	}
	else
	{
		ternary_77515 = 8.0f;
	}
	Ent (g_).set (&qfields::vr_ammo_front, ternary_77515);
	if (multi != 0.0f)
	{
		ternary_77516 = qk::AID_MULTI_ROCKETS;
	}
	else
	{
		ternary_77516 = qk::AID_ROCKETS;
	}
	Ent (g_).set (&qfields::vr_ammo_aid, ternary_77516);
	Ent (g_).set (&qfields::vr_ammo_count, 1.0f);
	Ent (g_).set (&qfields::vr_ammo_born, G->time);
	// muted, no smoke trail, until it is armed
	qc::VR_HandGrenade_Look (Ent (g_));
	qc::VR_GrenShot_Make (Ent (g_));
	return Ent (g_);
}

// vr_grenade.qc:1183
void VR_HandGrenade_Mine (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Mine);
	qc::VR_Grenade_Spent (g_);
	g_.set (&qfields::vr_grenade, 0.0f);
	g_.set (&qfields::flags, E (g_)->flags - (float)((int)E (g_)->flags & (int)qk::FL_EASYHANDTOUCH));
	g_.set (&qfields::carry_use, game::Fn (fnum::SUB_Null));
	g_.set (&qfields::classname, qstr::proximity_grenade);
	g_.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	g_.set (&qfields::solid, qk::SOLID_BBOX);
	bi::setsize (g_, glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	g_.set (&qfields::owner, p);
	g_.set (&qfields::lastvictim, p);
	g_.set (&qfields::takedamage, qk::DAMAGE_NO);
	g_.set (&qfields::health, 5.0f);
	g_.set (&qfields::state, 0.0f);
	g_.set (&qfields::avelocity, glm::vec3 (100.0f, 600.0f, 100.0f));
	g_.set (&qfields::touch, game::Fn (fnum::ProximityGrenadeTouch));
	g_.set (&qfields::think, game::Fn (fnum::ProximityBomb));
	g_.set (&qfields::nextthink, G->time + 2.0f);
	g_.set (&qfields::delay, (G->time + 15.0f) + (10.0f * qbi::random ()));
	g_.set (&qfields::th_die, game::Fn (fnum::ProximityGrenadeExplode));
	G->NumProximityGrenades = G->NumProximityGrenades + 1.0f;
	bi::dprint (bi::sprintf (qstr::grenade_the_proximity_grenade_let_go, E (g_)->origin, qbi::vlen (E (g_)->velocity)));
}

// vr_grenade.qc:1221
void VR_HandGrenade_Take (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Take);
	const Ent self = game::self ();
	float front = WID_GRENADE_LAUNCHER;
	float aid = qk::AID_ROCKETS;
	float other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	float ow = (self->weapon * (other != 0.0f)) + (self->weapon2 * (other == 0.0f));
	float wantsMulti = qc::VR_HandGrenade_WantsMulti (G->self, xHand);
	float want = self->vr_hgren_want;
	self.set (&qfields::vr_hgren_want, 0.0f);
	if (want != 0.0f)
	{
		wantsMulti = 0.0f;
		if ((want == qk::VR_HGREN_WANT_MULTI) && (self->ammo_multi_rockets >= 1.0f))
		{
			aid = qk::AID_MULTI_ROCKETS;
		}
		else
		{
			if (want == qk::VR_HGREN_WANT_MULTI)
			{
				qc::VR_HandGrenade_Haptic (G->self, xHand, 0.119999997f, 30.0f, 0.800000012f);
				bi::dprint (qstr::grenade_the_pouch_has_no_multi);
				return;
			}
			if (ow == WID_PROXIMITY_GUN)
			{
				front = WID_PROXIMITY_GUN;
			}
		}
	}
	else if (wantsMulti != 0.0f)
	{
		if (self->ammo_multi_rockets >= 1.0f)
		{
			aid = qk::AID_MULTI_ROCKETS;
			// else if(VR_WeaponUtil_EntHasWeapon(self, WID_PROXIMITY_GUN))
		}
		else
		{
			if (qc::VR_WeaponUtil_EntHasWeapon (G->self, 9.0f) != 0.0f)
			{
				front = WID_PROXIMITY_GUN;
			}
		}
	}
	else if (ow == WID_PROXIMITY_GUN)
	{
		front = WID_PROXIMITY_GUN;
		// else if(ow == WID_GRENADE_LAUNCHER && WeaponIdToAmmoId(ow, VRGetEntWeaponFlags(self, other)) == AID_MULTI_ROCKETS &&
	}
	else
	{
		if ((ow == 8.0f) &&
		    (qc::WeaponIdToAmmoId (ow, (self->weaponflags * (other != 0.0f)) + (self->weaponflags2 * (other == 0.0f))) ==
		     qk::AID_MULTI_ROCKETS) &&
		    (self->ammo_multi_rockets >= 1.0f))
		{
			aid = qk::AID_MULTI_ROCKETS;
		}
	}
	if (aid == qk::AID_ROCKETS && self->ammo_rockets < 1.0f)
	{
		qc::VR_HandGrenade_Haptic (G->self, xHand, 0.119999997f, 30.0f, 0.800000012f);
		bi::dprint (Str (wantsMulti != 0.0f ? qstr::grenade_the_pouch_is_empty_no.id ()
		                                    : qstr::grenade_the_pouch_is_empty_no_2.id ()));
		return;
	}
	if ((wantsMulti && (aid != qk::AID_MULTI_ROCKETS)) && (front != WID_PROXIMITY_GUN))
	{
		bi::dprint (qstr::grenade_no_multi_rockets_a_grenade);
	}
	int p = G->self.ofs ();
	glm::vec3 v4 = (E (p)->handpos * float (xHand != qk::cVR_OffHand)) +
	               (E (p)->offhandpos * float (xHand == qk::cVR_OffHand));
	int g_ = qc::VR_HandGrenade_Make (Ent (p),
	                                  front,
	                                  aid,
	                                  v4,
	                                  (E (p)->handrot * float (xHand != qk::cVR_OffHand)) +
	                                      (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)))
	             .ofs ();
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId (Ent (p), aid, 1.0f);
	qc::VR_HandGrenade_AmmoChanged (Ent (p));
	// (the pouch's own sound)
	G->vr_carry_quiet = 1.0f;
	qc::VR_Carry_Start (Ent (p), xHand, Ent (g_));
	G->vr_carry_quiet = 0.0f;
	// (in a hand: no shot meets it)
	qc::VR_GrenShot_Update (Ent (g_));
	Ent (g_).set (&qfields::carry_offset,
	              bi::carrypouch (Ent (g_),
	                              (E (p)->handrot * float (xHand != qk::cVR_OffHand)) +
	                                  (E (p)->offhandrot * float (xHand == qk::cVR_OffHand)),
	                              E (g_)->carry_offset));
	qc::sound (Ent (p),
	           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	           qstr::vr_grenade_pouch_wav,
	           0.899999976f,
	           qk::ATTN_NORM);
	qc::VR_HandGrenade_Haptic (Ent (p), xHand, 0.100000001f, 90.0f, 0.800000012f);
	int ternary_77509 = E (g_)->vr_hgren_prox != 0.0f
	                        ? qstr::proximity_grenade_2.id ()
	                        : (E (g_)->vr_hgren_multi != 0.0f ? qstr::multi_grenade.id () : qstr::grenade.id ());
	float t17 = qc::VR_HandGrenade_Ammo (Ent (p), Ent (g_));
	bi::dprint (bi::sprintf (qstr::grenade_hand_s_taken_from_the,
	                         ternary_77509,
	                         xHand,
	                         t17,
	                         E (g_)->vr_hgren_multi != 0.0f ? qstr::multi_rockets.id () : qstr::rockets.id ()));
}

// vr_grenade.qc:1299
float VR_HandGrenade_LetGo (float xHand, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_LetGo);
	if (!qc::VR_HandGrenade_Unarmed (g_) || !qc::VR_HandGrenade_AtPouch (G->self, xHand))
	{
		return 0.0f;
	}
	float t0 = qc::VR_HandGrenade_Ammo (G->self, g_) + 1.0f;
	if (t0 > qc::VR_HandGrenade_MaxAmmo (G->self, g_))
	{
		qc::VR_HandGrenade_Haptic (G->self, xHand, 0.119999997f, 30.0f, 0.800000012f);
		bi::dprint (qstr::grenade_the_pouch_is_full_the);
		return 0.0f;
	}
	qc::VR_Hand_Release (G->self, xHand, qstr::grenade);
	g_.set (&qfields::carry_player, G->world);
	qc::VR_HandGrenade_AmmoBack (G->self, g_);
	qc::VR_HandGrenade_AmmoChanged (G->self);
	qc::sound (G->self,
	           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	           qstr::vr_grenade_pouch_wav,
	           0.600000024f,
	           qk::ATTN_NORM);
	qc::VR_HandGrenade_Haptic (G->self, xHand, 0.0799999982f, 90.0f, 0.600000024f);
	qc::VR_CollectFx_Note (g_);
	// (drawn going in: vr_collect_fx)
	qc::VR_CollectFx_Send (game::self (), xHand, g_, qk::QVR_HS_GRENADE_POUCH);
	int ternary = E (g_)->vr_hgren_multi != 0.0f ? qstr::multi_grenade.id () : qstr::grenade.id ();
	float t4 = qc::VR_HandGrenade_Ammo (G->self, g_);
	bi::dprint (bi::sprintf (qstr::grenade_hand_s_put_back_in,
	                         ternary,
	                         xHand,
	                         t4,
	                         E (g_)->vr_hgren_multi != 0.0f ? qstr::multi_rockets.id () : qstr::rockets.id ()));
	bi::remove (g_);
	return 1.0f;
}

// vr_grenade.qc:1329
float VR_HandGrenade_Trigger (float xHand, Ent g_, float xPressed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Trigger);
	if (!QI (E (g_)->vr_hgren))
	{
		float t0 = qc::VR_FlatPlay (G->self);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_FlatGrenade_Owns (game::self (), g_);
		}
		return t0 && F (OFS_RETURN);
	}
	if (xPressed != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_HandGrenade_Unarmed (g_);
	}
	if ((xPressed && F (OFS_RETURN) && (bi::clientpref (G->self, G->cvarh_vr_handgrenade_arm) != 1.0f)) &&
	    !qc::VR_FlatPlay (G->self))
	{
		qc::VR_HandGrenade_Arm (G->self, g_, xHand, qstr::the_pin_pulled);
	}
	return 1.0f;
}

// vr_grenade.qc:1348
void VR_HandGrenade_LevelEnd (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_LevelEnd);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float hand = h != 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		int g_ = qc::VR_Carry_Held (self, hand).ofs ();
		float t0 = g_ != G->world.ofs () && qc::VR_HandGrenade_Unarmed (Ent (g_));
		if (QI (t0))
		{
			t1 = qc::VR_HandGrenade_Ammo (self, Ent (g_));
			t1 = t1 < qc::VR_HandGrenade_MaxAmmo (self, Ent (g_));
		}
		if (t0 && t1)
		{
			qc::VR_HandGrenade_AmmoBack (self, Ent (g_));
			qc::VR_Hand_Release (self, hand, qstr::grenade);
			Ent (g_).set (&qfields::carry_player, G->world);
			bi::remove (Ent (g_));
			bi::dprint (qstr::grenade_an_unarmed_hand_grenade_back);
		}
		h = h + 1.0f;
	}
}

// vr_grenade.qc:1367
float VR_HandGrenade_PouchHandEmpty (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_PouchHandEmpty);
	float ternary;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = qk::QVR_VRBITS0_MAINHAND_CLIMBING;
	}
	else
	{
		ternary = qk::QVR_VRBITS0_OFFHAND_CLIMBING;
	}
	float climbing = !(!(float)((int)E (p)->vrbits0 & (int)ternary));
	return qc::VR_Hand_Free (p, xHand, 0.0f) && (!climbing);
}

// vr_grenade.qc:1376
float VR_HandGrenade_GrabCandidate (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_GrabCandidate);
	float bit = xHand == qk::cVR_MainHand ? 2.0f : 1.0f;
	if (((self->health <= 0.0f) || !qc::VR_HandGrenade_AtPouch (self, xHand) || !self->ishuman) ||
	    (!G->deathmatch && G->time < self->vr_readytime))
	{
		return 0.0f;
	}
	// (pouchtrigger: the grip's press or the trigger's, vr_pouch_grab_button: VR_PouchTrig_Started)
	float t0 = qc::VR_HandGrenade_PouchHandEmpty (self, xHand);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_PouchTrig_Started (self, xHand);
	}
	return t0 && F (OFS_RETURN) && !(float)((int)self->vr_pouch_tried & (int)bit);
}

// vr_grenade.qc:1390
void VR_HandGrenade_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_HandFrame);
	const Ent self = game::self ();
	float bit = xHand == qk::cVR_MainHand ? 2.0f : 1.0f;
	float at = qc::VR_HandGrenade_AtPouch (G->self, xHand);
	if (self->health <= 0.0f)
	{
		at = 0.0f;
	}
	float was = (float)((int)self->vr_pouch_at & (int)bit) != 0.0f;
	self.set (&qfields::vr_pouch_at, self->vr_pouch_at - (float)((int)self->vr_pouch_at & (int)bit));
	if (at != 0.0f)
	{
		self.set (&qfields::vr_pouch_at, (float)((int)self->vr_pouch_at | (int)bit));
	}
	// if(!VR_HandGrabUtil_IsHandGrabbing(self, xHand)) (pouchtrigger: nor the trigger that takes: VR_PouchTrig_Pressing)
	if (!qc::VR_PouchTrig_Pressing (G->self, xHand))
	{
		QSETF (G->self, fld::vr_pouch_tried, 126448, self->vr_pouch_tried - (float)((int)self->vr_pouch_tried & (int)bit));
	}
	if (!at || !self->ishuman || (!G->deathmatch && G->time < self->vr_readytime))
	{
		return;
	}
	float emptyHand = qc::VR_HandGrenade_PouchHandEmpty (G->self, xHand);
	if (!QI (was))
	{
		int held = qc::VR_Carry_Held (G->self, xHand).ofs ();
		if (emptyHand && (self->ammo_rockets >= 1.0f || self->ammo_multi_rockets >= 1.0f))
		{
			// (as a holster with a gun in it)
			qc::VR_HandGrenade_Haptic (G->self, xHand, 0.0399999991f, 160.0f, 0.349999994f);
		}
		else
		{
			if (held != G->world.ofs () && qc::VR_HandGrenade_Unarmed (Ent (held)))
			{
				// (to put it back)
				qc::VR_HandGrenade_Haptic (G->self, xHand, 0.0399999991f, 160.0f, 0.349999994f);
			}
		}
	}
	if (qc::VR_Grab_Answers (xHand, qk::VR_GRAB_GRENADE_POUCH) != 0.0f)
	{
		self.set (&qfields::vr_pouch_tried, (float)((int)self->vr_pouch_tried | (int)bit));
		qc::VR_HandGrenade_Take (xHand);
		qc::VR_PouchTrig_Took (G->self, xHand); // (pouchtrigger: taken by the trigger, held while it is)
	}
}

// vr_grenade.qc:1437
float VR_Lob_Clear (glm::vec3 xFrom, glm::vec3 xVel, float xG, float xTime, glm::vec3 xTo, Ent xSkip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lob_Clear);
	glm::vec3 last = xFrom;
	float i = 1.0f;
	while (frame.turn () && (i <= qk::VR_LOB_STEPS))
	{
		float t = (xTime * i) / qk::VR_LOB_STEPS;
		glm::vec3 at = (xFrom + (xVel * t)) - (((glm::vec3 (0.0f, 0.0f, 0.5f) * xG) * t) * t);
		bi::traceline (last, at, 1.0f, xSkip);
		if (G->trace_fraction < 1.0f)
		{
			// (it hits the floor by the target: as good)
			return float (qbi::vlen (G->trace_endpos - xTo) < 40.0f);
		}
		last = at;
		i = i + 1.0f;
	}
	return 1.0f;
}

// vr_grenade.qc:1461
glm::vec3 VR_Lob_Velocity (glm::vec3 xFrom, glm::vec3 xTo, float xSpeed, Ent xSkip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lob_Velocity);
	float angle;
	float g_ = qbi::cvar_hget (G->cvarh_sv_gravity);
	glm::vec3 d = xTo - xFrom;
	glm::vec3 flat = d;
	flat.z = 0.0f;
	float x = qbi::vlen (flat);
	float y = d.z;
	float speed = xSpeed;
	G->vr_lob_how = 0.0f;
	G->vr_lob_time = 0.0f;
	G->vr_lob_speed = speed;
	if ((g_ <= 0.0f) || (x < 1.0f))
	{
		G->vr_lob_time = qbi::vlen (d) / qbi::max_ (1.0f, speed);
		return qbi::normalize (d) * speed;
	}
	glm::vec3 ahead = flat * (1.0f / x);
	float v2 = speed * speed;
	float disc = (v2 * v2) - (g_ * (((g_ * x) * x) + ((2.0f * y) * v2)));
	if (disc < 0.0f)
	{
		speed = qbi::min_ (xSpeed * qk::VR_LOB_HARDER, qbi::sqrt (g_ * (y + qbi::vlen (d))) * 1.02999997f);
		v2 = speed * speed;
		disc = (v2 * v2) - (g_ * (((g_ * x) * x) + ((2.0f * y) * v2)));
		G->vr_lob_speed = speed;
	}
	if (disc >= 0.0f)
	{
		float low = bi::atan2 (v2 - qbi::sqrt (disc), g_ * x);
		float high = bi::atan2 (v2 + qbi::sqrt (disc), g_ * x);
		angle = low;
		glm::vec3 vlow = (ahead * (speed * qbi::cos (low))) + (glm::vec3 (0.0f, 0.0f, 1.0f) * (speed * qbi::sin (low)));
		float tlow = x / (speed * qbi::cos (low));
		if (!QI (qc::VR_Lob_Clear (xFrom, vlow, g_, tlow, xTo, xSkip)))
		{
			glm::vec3 vhigh = (ahead * (speed * qbi::cos (high))) +
			                  (glm::vec3 (0.0f, 0.0f, 1.0f) * (speed * qbi::sin (high)));
			float thigh = x / qbi::max_ (1.0f, speed * qbi::cos (high));
			if (qc::VR_Lob_Clear (xFrom, vhigh, g_, thigh, xTo, xSkip) != 0.0f)
			{
				angle = high;
				G->vr_lob_how = 1.0f;
			}
			// (the furthest along the slope to it)
		}
	}
	else
	{
		angle = 0.785398006f + (0.5f * bi::atan2 (y, x));
		G->vr_lob_how = 2.0f;
	}
	G->vr_lob_time = x / qbi::max_ (1.0f, speed * qbi::cos (angle));
	return (ahead * (speed * qbi::cos (angle))) + (glm::vec3 (0.0f, 0.0f, 1.0f) * (speed * qbi::sin (angle)));
}

// vr_grenade.qc:1520
void VR_Lob_Aim (Ent self, Ent xMissile, glm::vec3 xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lob_Aim);
	int e = self->enemy.ofs ();
	if (!qbi::cvar_hget (G->cvarh_vr_ogre_aim_height) || (e == G->world.ofs ()))
	{
		return;
	}
	glm::vec3 quake = E (xMissile)->velocity;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, Ent (e)));
	glm::vec3 at = QV (OFS_RETURN) + ((E (e)->mins + E (e)->maxs) * 0.5f);
	glm::vec3 vel = qc::VR_Lob_Velocity (xFrom, at, qk::VR_LOB_SPEED, self);
	glm::vec3 walk = qc::VR_AI_Vector (self, E (e)->velocity);
	walk.z = 0.0f;
	if ((qbi::vlen (walk) > 10.0f) && (G->vr_lob_time > 0.0f))
	{
		vel = qc::VR_Lob_Velocity (xFrom, at + (walk * (G->vr_lob_time * qk::VR_LOB_LEAD)), qk::VR_LOB_SPEED, self);
	}
	xMissile.set (&qfields::velocity, vel);
	glm::vec3 flat = at - xFrom;
	flat.z = 0.0f;
	int how = qstr::the_lower_arc.id ();
	if (G->vr_lob_how == 1.0f)
	{
		how = qstr::the_higher_arc_a_wall_in.id ();
	}
	else if (G->vr_lob_how == 2.0f)
	{
		how = qstr::out_of_reach_the_furthest.id ();
	}
	float t90 = qbi::vlen (flat);
	float t0 = at.z - xFrom.z;
	float t1 = t90;
	float t6 = bi::atan2 (vel.z, qbi::vlen (vel - (glm::vec3 (0.0f, 0.0f, 1.0f) * vel.z))) * 57.2957802f;
	bi::dprint (
	    bi::sprintf (qstr::lob_s_at_s_0f_across, self->classname.bits (), E (e)->classname.bits (), t1, t0, how, t6, G->vr_lob_time));
	bi::dprint (bi::sprintf (qstr::n0f_u_s_v_quake_s, G->vr_lob_speed, vel, quake));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
