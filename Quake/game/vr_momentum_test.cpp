// vr_momentum_test.cpp -- vr_systems_test 94 (momentummelee: his ask 2026-12-05, a VR player holding a melee weapon
// still, carried fast by a rocket jump, a rope's swing or a fall, strikes as a swing of that speed; archive notes in
// docs/vr-port/archive/ROUND26.md, "momentummelee"). VR, any open floor (vrtesthall), god, notarget:
//   The mock hand takes a sword and holds it still, aimed at a grunt ahead (the embed test's VR_EH_Blow up to its aim).
//   Then each case gives you (or the grunt) a velocity and asks the blow's decision on the blade's outer edge where it
//   meets him (VR_Melee_DecideOn: the real layout, the hand's own speed ~0) and the decap/dismember slash
//   (VR_Decap_Slash, the same as vr_limbs' cut):
//     rocketpast  700 u/s across the blade + 300 up (a rocket jump past him): a slash; beheads/cuts limbs
//     ropeswing   450 u/s across (a rope's swing into him): a slash; beheads/cuts limbs
//     fallpoint   693 u/s along the blade's point (the speed of a 300-unit fall, point first): a stab that sticks
//                 (its speed over vr_embed_stab_speed); no beheading (a stab)
//     walk        200 u/s across: a hit as before (the body's carry), no beheading
//     run         320 u/s across: a hit as before, no beheading
//     fiend       you still, the grunt at 600 u/s onto the blade (a leaping fiend): relative speed: beheads
//     still       nothing moving: no blow
//   teleport: you set 128 units aside between two frames (a teleport; a snap turn is the same jump of the blade): that
//   frame tracks no sweep (the blow's mh_dt 0) and no blow lands.
// Ends on its verdict line "momentum: N passed, M failed"; a give-up after giveUp s of game time is a FAIL "timed out".
// vr_systems_test 95 ("momentumlive", vrtesthall) and 96 ("momentumrope", vrropesdemo): the live scenarios (liveFrame).
// A test file: built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/combat.h" // (T_RadiusDamage)
#include "decls/vr_util.h" // (VRSetHandEmpty)
#include "decls/vr_wpnholster.h" // (VRMetersToUnits)
#include "gview/vr_momentum_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "vr/vr_climbrope.hpp" // (vr_systems_test 96: climbrope::riding)
#include "vr/vr_srvrandom.hpp" // (vr_systems_test 95: srvrandom::seedNow)
#include "vr/vr_box3d.hpp" // (vr_systems_test 95: box3d::ragdollBladeShapes)

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 8.0f; // s of game time the aim may take
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float widSword = 13.0f; // QC WID_SWORD
constexpr float kindSlash = 0.0f, kindStab = 1.0f; // QC VR_MKIND_SLASH, VR_MKIND_STAB
constexpr float partEdge = 0.0f; // QC VR_MPT_EDGE
constexpr int settleFrames = 24; // frames the still hand is tracked before the cases (its speed down to ~0)
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float teleportAside = 128.0f; // units the teleport case sets you aside

enum class Step
{
	Idle,
	Waiting, // until your client is in the game
	Aim, // VR_EH_Blow up to its aimed, still hand (state 3)
	Settle, // the still hand tracked a few frames
	Teleport, // set aside: the next frame's track
	Live, // vr_systems_test 95: the live scenarios (liveFrame)
};

// vr_systems_test 95's scenarios, in turn (each a dry pass, the grunt out of the way, then the real one where needed)
enum class Live
{
	RocketDry, // the rocket jump with no grunt: where the blade's point goes
	Rocket, // again, a fresh grunt standing where the point went
	SnapDry, // the snap turn with no grunt: where the point lands
	SnapBack, // turned back
	Snap, // again, a fresh grunt standing where it lands
	FallAim, // the hand aimed straight down, held
	Fall, // dropped from 330 units above a fresh grunt, the point over his middle
	FallTough, // fallstick: again onto a grunt the stab doesn't kill: the blade sticks in him, you land clear and crouch with him
	PullOut, // the hand pulled back up along the blade: it comes out into it, he stays down
	FallStand, // fallstick (3): again, standing as you land, and you let go: the blade stays in him
	Regrab, // crouched, the hand back on the hilt, the grip pressed: held again
	PullAcross, // the hand drawn level across the blade: he is dragged along on it (then PullOut)
	RopeWait, // vr_systems_test 96: the Tarzan swing test (vr_rope_wall_test vrropesdemo_swing) puts you on Beat 4's rope
	Rope, // the swing: a grunt put ahead of the blade on its way
	Done,
};

constexpr float floorFlags = 512.0f; // QC FL_ONGROUND
constexpr float rocketSide = 160.0f; // units aside the rocket jump starts
constexpr float rocketDamage = 120.0f; // a rocket's (T_RadiusDamage, W_Rocket_Touch)
constexpr float roomLook = 600.0f; // units looked along either side for the rocket jump's room
constexpr float runSpeed = 320.0f; // a run (sv_maxspeed)
constexpr float gruntHealth = 30.0f; // a grunt's (monster_army)
constexpr float toughHealth = 1000.0f; // fallstick: a grunt the fall's stab doesn't kill
constexpr float pullBack = 50.0f; // units the hand is drawn back along the blade's way in (vr_embed_edge_test's)
constexpr float pullTime = 1.6f; // s it takes (vr_embed_edge_test's)
// fallstick7: units the hand is drawn past the blade's depth in him (then pullBack at most, at pullBack / pullTime's
// pace): a player draws it until it comes out, not a fixed 50 units past it (127 cm: crouched by him after the re-grab, a
// hand no arm reaches; the hold let go "out of the arm's reach" with 1.1 units still in)
constexpr float pullPast = 10.0f;
constexpr int pullFrames = 72 * 4; // frames the pull-out may take (a safety net: FAIL "timed out")
constexpr float standEye = 1.7f; // m, the mock's head over the play space's floor standing (vr_backend_mock standingPose)
constexpr float crouchEye = 0.62f; // m, crouched (his replay's deep crouch: vr_avatar_lie's CROUCH_EYE)
constexpr int crouchFrames = 36; // frames the head takes going down from standing to crouched (0.5 s)
constexpr float hiltUnderEye = 0.45f; // m, a held hilt under the eyes (chest high): the head kept so far over it
constexpr float lowerSpeed = 60.0f; // u/s the hand holding the hilt lets him down, landed (1.6 m/s)
constexpr float lowerSlack = 2.0f; // units the hand goes under where it holds the hilt at most (it doesn't push it in)
constexpr int holdLanded = 36; // frames after landing the hand must still hold the blade
constexpr int collapseFrames = 6; // fallstick (4): frames after the contact he is knocked down in, at most (at once)
constexpr float lieMid = 14.0f; // units over the floor his middle is under, lying (standing 32; staggering 26-29)
constexpr int lieFrames = 72 * 4; // frames more the tough fall may take, waiting for him to lie down (a safety net)
constexpr float stepFar = 10.0f, stepNear = 5.0f; // units level from the hilt you step in from / to, holding it (landed)
constexpr float liftMost = 4.0f; // units his middle may rise on the pull out along the blade (he stays on the floor)
constexpr float acrossPull = 12.0f; // units the hand is drawn level across the blade (fallstick (4): he lies with it low
// by the floor, the hand crouched near it: 24 took the arm past its reach)
constexpr float acrossTime = 0.5f; // s it takes
// units level the pull across drags him at least (fallstick (5), his call: dragged 42 units, then the hold breaking at
// the arm's reach, is right), and his middle rises at most (dragged, not lifted)
constexpr float dragLeast = 20.0f, dragLift = 8.0f;
constexpr float handOverFloor = 6.0f; // units over the floor the pull out's hand stays at least (a fist on the floor)
constexpr int letGoFrames = 6; // frames the grip is held before it is let go (a press and release lets go of a stuck blade)
// fallstick (6): m the crouch may still be from its goal when the grip is pressed (the goal follows the hilt, which
// settles as he does: an exact match came too late)
constexpr float crouchNear = 0.03f;
// fallstick (6): units the blade's capsule (2 u round) may press into the floor under his falling chest: its line, the
// blade, stays over it (Box3D's soft contact gives most of a radius for a moment; seen 1.8)
constexpr float capsuleSink = 2.0f;
constexpr float handRest = 0.25f; // fallstick7: units a frame the hand may still move when the re-grab's grip is pressed
constexpr int regrabRetry = 24; // fallstick (4): frames after a press that didn't take it the grip is let go to press again
constexpr int regrabFrames = 72 * 2; // frames the re-grab may take (a safety net: FAIL "timed out")
constexpr float fallHeight = 330.0f; // units the fall starts above the grunt (a 300+ unit fall)
constexpr float handLow = 20.0f; // units above your feet the grip hangs, the arm straight down (0.76 m)
constexpr float handOut = 6.0f; // units from your middle it hangs (level: at your side)
constexpr float ropePlaceSpeed = 550.0f; // u/s: the swing this fast (going down), the grunt is put ahead of the blade
constexpr float ropeLead = 8.0f; // frames of the swing ahead of the blade the grunt is put
constexpr float ropeChest = 20.0f; // units over the grunt's origin the blade meets him (his chest)
constexpr int ropeFramesMost = 72 * 10; // frames the rope case may take (a safety net: FAIL "timed out")
constexpr float flFly = 1.0f; // QC FL_FLY: the grunt held in the air (no gravity)
constexpr float solidBBox = 2.0f, solidSlideBox = 3.0f; // QC SOLID_BBOX, SOLID_SLIDEBOX
constexpr int dryFrames = 40; // frames the dry rocket jump is followed
constexpr int liveFrames = 288; // frames a real case may take (a safety net: FAIL "timed out")
constexpr za::U64 liveSeed = 1; // the server's random numbers at the live test's start: the staggers' ragdolls the same each run
constexpr int trailMax = 64;

struct MomentumTest
{
	Step step = Step::Idle;
	float started = 0.0f, caseStart = 0.0f;
	int player = 0, frames = 0;
	float flags0 = 0.0f, flat0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f, snap0 = 0.0f;
	glm::vec3 home {0.0f};
	bool sawJump = false;
	// vr_systems_test 95
	bool live = false;
	Live at = Live::RocketDry;
	glm::vec3 gruntHome {0.0f}, across {0.0f}, fwLevel {0.0f}, aimDir {0.0f}, start {0.0f}, place {0.0f}, tip0 {0.0f};
	glm::vec3 askRel {0.0f}; // fallstick: the hand's place asked (corrected), from your origin
	glm::vec3 trail[trailMax] {};
	int trailN = 0, lowered = 0;
	float yaw0 = 0.0f, contact = 0.0f, contactBody = 0.0f, health0 = 0.0f, landed = 0.0f;
	bool hit = false, stuck = false, turned = false, corrected = false;
	bool tough = false; // fallstick: the second fall (FallTough), onto a grunt the stab doesn't kill
	bool holding = false, landInside = false; // fallstick: the hand kept on the stuck blade; landed in his box
	glm::vec3 holdOff {0.0f}; // fallstick: the hand from the stuck blade's origin when it went in
	float holdSlide = 0.0f; // fallstick: the blade's vr_stick_slide then
	bool standing = false; // fallstick (3): the third fall (FallStand): you stay standing and let go
	bool crouching = false; // the mock's head driven: at eye, going to eyeWant (m over the play space's floor)
	float eye = standEye, eyeWant = standEye;
	int grabAt = 0; // Regrab: the frame the grip was pressed
	glm::vec3 handWas {0.0f}; // Regrab: the hand's place a frame ago (fallstick7: the grip pressed once it has come to rest)
	bool heldLanded = false; // FallTough: the hand held it holdLanded frames after landing
	int heldLost = 0; // FallTough: the frame the hand's hold was lost (0: not)
	float handTop = 0.0f; // the hand's height asked last, holding on (landed: it only goes down)
	glm::vec3 host0 {0.0f}; // his middle when a pull started
	float hostMoved = 0.0f, hostRose = 0.0f, hostDragged = 0.0f; // the most his middle moved / rose / moved level since
	// fallstick (4): the blade's hilt (its origin, the grip) and its capsule's lowest (vr_box3d_bladebody.cpp) over the
	// floor at their lowest since the fall began; the frame he was knocked down after the contact, and whether he
	// staggered upright first (kdStagger) or went over at once
	float hiltLow = 0.0f, capsuleLow = 0.0f;
	int capsules = 0, downAt = 0, contactAt = 0;
	bool kdStagger = false;
	// vr_systems_test 96
	bool rope = false, rode = false, placed = false;
	int ropeFrames = 0; // frames since you left the rope
	float ropePeak = 0.0f, ropeAtContact = 0.0f, handAtContact = 0.0f;
};
MomentumTest mt;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	QCPP_VM ();
	const Ent p (mt.player);
	if (p)
	{
		p.set (&qfields::flags, mt.flags0);
		p.set (&qfields::vr_flatscreen, mt.flat0);
		p.set (&qfields::velocity, glm::vec3 (0.0f));
	}
	Cvar_SetValue ("vr_hit_stagger", mt.stagger0);
	Cvar_SetValue ("vr_melee_push", mt.push0);
	if (mt.live)
		Cvar_SetValue ("vr_snap_turn", mt.snap0);
	Cbuf_AddText (
	    "-grabmain\nvr_mock_hand_aim main off\nvr_mock_hand_glide 0\nvr_mock_hand_to_absolute 0\n"
	    "vr_mock_stick main 0 0\nvr_mock_hand head\nvr_mock_walk_to off\n");
	qc::VR_Melee_MomentumLog (0.0f);
	if (G->vr_et_m != G->world)
		bi::remove (G->vr_et_m);
	G->vr_et_m = G->world;
	mt = MomentumTest {};
	qc::VR_Test_Verdict ();
}

struct Outcome
{
	bool did = false;
	float kind = -1.0f, speed = 0.0f, decap = 0.0f;
};

// the blow's decision on the outer edge part where it meets the grunt, and the decap slash's, with these velocities
Outcome decide (const char* name, const glm::vec3 you, const glm::vec3 him)
{
	QCPP_VM ();
	const Ent p (mt.player);
	const Ent m = G->vr_et_m;
	const Ent b = qc::VR_Blow (p, handMain);
	qc::VR_Melee_LayoutOf (b);
	int part = -1;
	for (int i = 0; i < (int)G->vr_mpt_n && i < 9; i++)
	{
		if (G->vr_mpt_kind[i] == partEdge && (part < 0 || G->vr_mpt_f[i] > G->vr_mpt_f[part]))
			part = i;
	}
	Outcome o;
	if (part < 0 || !m)
	{
		Con_Printf ("momentum: %s: no edge part (%d) or no grunt\n", name, part);
		return o;
	}
	// where the blade meets him: on the side it comes from (the sweep's entry), else where its edge is
	const glm::vec3 mid = m->origin + (m->mins + m->maxs) * 0.5f, rel = you - him;
	const glm::vec3 at = qbi::vlen (rel) > 0.0f ? mid - qbi::normalize (rel) * 16.0f : qc::VR_Melee_At (G->vr_mpt_f[part]);
	const glm::vec3 v0 = p->velocity, m0 = m->velocity;
	p.set (&qfields::velocity, you);
	m.set (&qfields::velocity, him);
	o.did = qc::VR_Melee_DecideOn (p, handMain, b, (float)part, partEdge, m, at) != 0.0f;
	o.kind = b->mh_kind;
	o.speed = b->mh_speed;
	if (o.did)
	{
		b.set (&qfields::mh_c_f, G->vr_mpt_f[part]);
		G->vr_decap_quiet = 1.0f;
		o.decap = qc::VR_Decap_Slash (p, handMain, at, 1.0f);
		G->vr_decap_quiet = 0.0f;
	}
	const float relU = qbi::vlen (rel);
	Con_Printf (
	    "momentum: %s: relative %.0f u/s (%.1f m/s), hand %.1f m/s: %s, kind %g, speed %.1f m/s (damage %.1f), "
	    "decap/limb slash %g (%s)\n",
	    name,
	    relU,
	    relU / qc::VRMetersToUnits (),
	    qbi::vlen (b->mh_vgrip),
	    o.did ? "a blow" : "no blow",
	    o.kind,
	    o.speed,
	    b->mh_dmgspeed,
	    o.decap,
	    o.decap != 0.0f ? "cuts" : G->vr_decap_no.c_str ());
	p.set (&qfields::velocity, v0);
	m.set (&qfields::velocity, m0);
	return o;
}

void cases ()
{
	QCPP_VM ();
	const Ent p (mt.player);
	const Ent b = qc::VR_Blow (p, handMain);
	const glm::vec3 fw = qbi::normalize (b->mh_far - b->mh_grip);
	glm::vec3 across = qbi::normalize (glm::vec3 (-fw.y, fw.x, 0.0f)); // (level, square to the blade)
	if (qbi::vlen (across) < 0.5f)
		across = glm::vec3 (0.0f, 1.0f, 0.0f);
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	const float floorU = Cvar_VariableValue ("vr_melee_momentum_floor");
	const float decapNeed = Cvar_VariableValue ("vr_decap_speed"), stabNeed = Cvar_VariableValue ("vr_embed_stab_speed");
	Con_Printf ("momentum: the blade along %.2f %.2f %.2f; floor %.0f u/s, decap needs %.1f m/s, a stab sticks from %.1f\n",
	            fw.x,
	            fw.y,
	            fw.z,
	            floorU,
	            decapNeed,
	            stabNeed);
	qc::VR_Melee_MomentumLog (1.0f);
	Outcome o = decide ("rocketpast", across * 700.0f + up * 300.0f, glm::vec3 (0.0f));
	check (o.did && o.kind == kindSlash && o.decap != 0.0f,
	       "rocketpast: a still sword carried past at 700 u/s slashes, beheads/cuts");
	o = decide ("ropeswing", across * 450.0f, glm::vec3 (0.0f));
	check (o.did && o.kind == kindSlash && o.decap != 0.0f,
	       "ropeswing: a still sword swung into him at 450 u/s slashes, beheads/cuts");
	o = decide ("fallpoint", fw * 693.0f, glm::vec3 (0.0f));
	check (o.did && o.kind == kindStab && o.speed >= stabNeed && o.decap == 0.0f,
	       "fallpoint: point first at a 300-unit fall's 693 u/s: a stab fast enough to stick, no beheading");
	o = decide ("walk", across * 200.0f, glm::vec3 (0.0f));
	check (o.decap == 0.0f, "walk: walking (200 u/s) into him with the sword out: no beheading or limb cut");
	o = decide ("run", across * 320.0f, glm::vec3 (0.0f));
	check (o.decap == 0.0f, "run: running (320 u/s) into him with the sword out: no beheading or limb cut");
	o = decide ("fiend", glm::vec3 (0.0f), across * -600.0f);
	check (o.did && o.decap != 0.0f, "fiend: a monster leaping onto the still sword at 600 u/s: its relative speed cuts");
	o = decide ("still", glm::vec3 (0.0f), glm::vec3 (0.0f));
	check (!o.did, "still: nothing moving, the hand still: no blow");
	qc::VR_Melee_MomentumLog (0.0f);
}

// ---- vr_systems_test 95: the live scenarios (real physics; the hand held still in the room) ----

// a turn of `d` degrees put in -180..180
float turnOf (const float d)
{
	float a = d;
	while (a > 180.0f)
		a -= 360.0f;
	while (a < -180.0f)
		a += 360.0f;
	return a;
}

// how far a turn of `d` degrees is from none
float turnSize (const float d)
{
	const float a = turnOf (d);
	return a < 0.0f ? -a : a;
}

// the blade's outer point in the world this frame
glm::vec3 tipNow ()
{
	QCPP_VM ();
	return qc::VR_Blow (Ent (mt.player), handMain)->mh_far;
}

// the grunt out of the way (a dry pass): not solid, not hurt
void gruntAway ()
{
	QCPP_VM ();
	const Ent m = G->vr_et_m;
	if (m == G->world)
		return;
	m.set (&qfields::solid, 0.0f);
	m.set (&qfields::takedamage, 0.0f);
	bi::setorigin (m, mt.gruntHome + glm::vec3 (0.0f, 0.0f, -4000.0f));
}

// a fresh grunt standing at `at` (level: its floor height), facing you; the last one put away
bool gruntAt (const glm::vec3 at, const float health)
{
	QCPP_VM ();
	const Ent p (mt.player);
	if (G->vr_et_m != G->world && G->vr_et_m->health > 0.0f)
		bi::remove (G->vr_et_m);
	const Ent was = G->self;
	G->self = p;
	const Ent m = qc::VR_ET_Grunt (200.0f);
	G->self = was;
	G->vr_et_m = m;
	if (m == G->world)
		return false;
	bi::setorigin (m, glm::vec3 (at.x, at.y, mt.gruntHome.z));
	m.set (&qfields::velocity, glm::vec3 (0.0f));
	if (health > 0.0f)
		m.set (&qfields::health, health); // (the test spawn's is a dummy's)
	mt.health0 = m->health;
	return true;
}

// units free from you along `dir` (level; at most roomLook)
float roomTowards (const glm::vec3 dir)
{
	QCPP_VM ();
	const Ent p (mt.player);
	bi::traceline (p->origin, p->origin + dir * roomLook, 1.0f, p);
	return G->trace_fraction * roomLook;
}

// you put at `at`, still, off the floor's hold
void youAt (const glm::vec3 at)
{
	QCPP_VM ();
	const Ent p (mt.player);
	bi::setorigin (p, at);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	p.set (&qfields::flags, (float)((int)p->flags & ~(int)floorFlags));
}

// a rocket's explosion beside and a little under you (a rocket jump fired at the floor behind you): its knockback
void rocketJump ()
{
	QCPP_VM ();
	const Ent p (mt.player);
	const Ent boom = bi::spawn ();
	bi::setorigin (boom, p->origin - mt.across * 28.0f + glm::vec3 (0.0f, 0.0f, -16.0f));
	// running at it first (a run's speed along the way), as a rocket jump is made
	p.set (&qfields::velocity, p->velocity + mt.across * runSpeed);
	qc::T_RadiusDamage (boom, p, rocketDamage, G->vr_et_m); // (not the grunt: the blade's to meet him)
	bi::remove (boom);
	Con_Printf ("momentum: live: rocket jump: you launched at %.0f u/s (%.0f %.0f %.0f)\n",
	            qbi::vlen (p->velocity),
	            p->velocity.x,
	            p->velocity.y,
	            p->velocity.z);
}

void nextCase (const Live to)
{
	QCPP_VM ();
	mt.at = to;
	mt.frames = 0;
	mt.trailN = 0;
	mt.hit = false;
	mt.stuck = false;
	mt.turned = false;
	mt.contact = 0.0f;
	mt.contactBody = 0.0f;
	mt.landed = 0.0f;
	mt.landInside = false;
	mt.holding = false; // (each fall's hold measured afresh: holdOff kept for Regrab)
	mt.heldLanded = false;
	mt.heldLost = 0;
	mt.caseStart = G->time;
	if (to == Live::FallTough || to == Live::FallStand)
	{
		// fallstick (4): measured from this fall on, through the re-grab and the pulls after it
		mt.hiltLow = mt.capsuleLow = 1e9f;
		mt.capsules = mt.downAt = mt.contactAt = 0;
		mt.kdStagger = false;
	}
}

// the rope you ride (the Tarzan swing test's): its velocity at your lowest hand (u/s)
bool ridingRope (glm::vec3& vel)
{
	int rope = 0;
	return qvr::climbrope::riding (NUM_FOR_EDICT (PROG_TO_EDICT (mt.player)) - 1, rope, vel);
}

// a blow landed by momentum since the case started: its speed (m/s) and yours at that frame (u/s)
void watchContact ()
{
	QCPP_VM ();
	const glm::vec3 v = qc::VR_Melee_MomentumLatest (mt.caseStart);
	if (!mt.hit && qbi::vlen (v) > 0.0f)
	{
		mt.hit = true;
		mt.contactAt = qbi::max_ (1, mt.frames);
		mt.contact = qbi::vlen (v);
		mt.contactBody = qbi::vlen (Ent (mt.player)->velocity);
		Con_Printf ("momentum: live: contact at frame %d: a blow by momentum at %.1f m/s, you at %.0f u/s\n",
		            mt.frames,
		            mt.contact,
		            mt.contactBody);
	}
}

// a blade stuck in `m` (held or not), else world (VR_EH_Blade reads a player's hand: the one you hold)
Ent bladeIn (const Ent m)
{
	QCPP_VM ();
	if (m == G->world)
		return G->world;
	for (int i = 1; i < qcvm->num_edicts; i++)
	{
		edict_t* ed = EDICT_NUM (i);
		if (!ed->free && Ent (EDICT_TO_PROG (ed))->vr_stick_ent == m)
			return Ent (EDICT_TO_PROG (ed));
	}
	return G->world;
}

// the blade your main hand holds stuck in `m`
// fallstick (6): with `set vr_momentum_shots 1` before the test, a screenshot at falltough's moments (land, collapse,
// hold, pull-out) for review; named in the log ("shot <what>"). Off by default: no files.
void shot (const char* what)
{
	if (Cvar_VariableValue ("vr_momentum_shots") == 0.0f)
		return;
	Con_Printf ("momentum: live: shot %s\n", what);
	Cbuf_AddText ("screenshot\n");
}

bool heldIn (const Ent m)
{
	QCPP_VM ();
	const Ent w = qc::VR_EH_Blade (Ent (mt.player));
	return w != G->world && w->vr_stick_ent == m;
}

// your box in `m`'s (by more than a unit each way)
bool overlaps (const Ent p, const Ent m)
{
	QCPP_VM ();
	const glm::vec3 pmin = p->absmin, pmax = p->absmax, gmin = m->absmin, gmax = m->absmax;
	return pmin.x < gmax.x - 1.0f && pmax.x > gmin.x + 1.0f && pmin.y < gmax.y - 1.0f && pmax.y > gmin.y + 1.0f &&
	       pmin.z < gmax.z - 1.0f && pmax.z > gmin.z + 1.0f;
}

// fallstick (3): the mock's head back up (standing)
void standUp ()
{
	mt.crouching = false;
	mt.eye = mt.eyeWant = standEye;
	Cbuf_AddText ("vr_mock_hand head\n");
}

// fallstick (3): a player holding a hilt crouches as it goes down: the head kept hiltUnderEye over the hilt (z), between
// crouched and standing (liveFrame moves it there at a crouch's pace)
void crouchTo (const float hiltZ)
{
	QCPP_VM ();
	const float overFloor = (hiltZ - (mt.gruntHome.z - 24.0f)) / qc::VRMetersToUnits ();
	mt.crouching = true;
	mt.eyeWant = qbi::min_ (standEye, qbi::max_ (crouchEye, overFloor + hiltUnderEye));
}

// fallstick (3): a pull starts: his middle now, nothing moved yet
void pullStart (const Ent m)
{
	QCPP_VM ();
	mt.host0 = (m->absmin + m->absmax) * 0.5f;
	mt.hostMoved = 0.0f;
	mt.hostDragged = 0.0f;
	mt.hostRose = 0.0f;
}

bool cutOrKilled (const Ent m)
{
	QCPP_VM ();
	return m != G->world && (m->health <= 0.0f || m->vr_headless != 0.0f);
}

void liveFrame ()
{
	QCPP_VM ();
	const Ent p (mt.player);
	const Ent m = G->vr_et_m;
	mt.frames++;
	const float yaw = p->v_viewangle.y;
	if (mt.crouching && mt.eye != mt.eyeWant)
	{
		// a player crouching (or rising), the mock's head moved at a crouch's pace: all the way in crouchFrames frames
		const float step = (standEye - crouchEye) / (float)crouchFrames;
		mt.eye = mt.eyeWant < mt.eye ? qbi::max_ (mt.eyeWant, mt.eye - step) : qbi::min_ (mt.eyeWant, mt.eye + step);
		Cbuf_AddText (va ("vr_mock_hand head 0 %g 0\n", mt.eye));
	}
	if (m != G->world && (mt.at == Live::PullOut || mt.at == Live::PullAcross) && mt.frames > 1)
	{
		const glm::vec3 mid = (m->absmin + m->absmax) * 0.5f;
		mt.hostMoved = qbi::max_ (mt.hostMoved, qbi::vlen (mid - mt.host0));
		mt.hostRose = qbi::max_ (mt.hostRose, mid.z - mt.host0.z);
		mt.hostDragged = qbi::max_ (mt.hostDragged, qbi::vlen (glm::vec3 (mid.x - mt.host0.x, mid.y - mt.host0.y, 0.0f)));
	}
	if (m != G->world && mt.tough && mt.at != Live::FallAim && mt.at != Live::Fall && mt.at != Live::Done)
	{
		// fallstick (4): the hilt never in the floor, whatever he does on it
		const Ent w = bladeIn (m);
		const float floorZ = mt.gruntHome.z - 24.0f;
		if (w != G->world)
		{
			mt.hiltLow = qbi::min_ (mt.hiltLow, w->origin.z - floorZ);
			float lowest = 0.0f;
			const int n = qvr::box3d::ragdollBladeShapes (NUM_FOR_EDICT (PROG_TO_EDICT (m.ofs ())), lowest);
			if (n > 0)
			{
				mt.capsules = qbi::max_ (mt.capsules, n);
				mt.capsuleLow = qbi::min_ (mt.capsuleLow, lowest - floorZ);
			}
		}
		if (mt.contactAt > 0 && mt.downAt == 0 && m->vr_knockdown != 0.0f)
		{
			mt.downAt = mt.frames;
			mt.kdStagger = m->vr_kd_stagger != 0.0f;
		}
	}
	switch (mt.at)
	{
		case Live::RocketDry:
			if (mt.frames == 1)
			{
				gruntAway ();
				youAt (mt.start);
			}
			else if (mt.frames == 6)
			{
				mt.tip0 = tipNow ();
				rocketJump ();
			}
			else if (mt.frames > 6 && mt.trailN < trailMax)
			{
				mt.trail[mt.trailN++] = tipNow ();
				if (mt.trailN >= dryFrames)
				{
					// the grunt where the point has gone farthest across while it rose 30 units at most
					int k = -1;
					float best = 0.0f;
					for (int i = 0; i < mt.trailN; i++)
					{
						const glm::vec3 d = mt.trail[i] - mt.tip0;
						const float along = qdot (d, mt.across);
						if (d.z <= 30.0f && d.z >= -20.0f && along <= 200.0f && along > best)
						{
							k = i;
							best = along;
						}
					}
					const glm::vec3 last = mt.trail[mt.trailN - 1] - mt.tip0;
					Con_Printf ("momentum: live: rocket: dry: the point went %.0f across, %.0f up in %d frames\n",
					            qdot (last, mt.across),
					            last.z,
					            mt.trailN);
					if (k < 0)
					{
						check (false, "rocket: the dry jump's point never passed level within 200 units");
						nextCase (Live::SnapDry);
						break;
					}
					mt.place = mt.trail[k] + mt.across * 8.0f;
					Con_Printf (
					    "momentum: live: rocket: the dry jump's point %.0f units across, %.0f up at frame %d: the grunt "
					    "there\n",
					    qdot (mt.trail[k] - mt.tip0, mt.across),
					    mt.trail[k].z - mt.tip0.z,
					    k + 1);
					nextCase (Live::Rocket);
				}
			}
			break;
		case Live::Rocket:
			if (mt.frames == 1)
			{
				youAt (mt.start);
				if (!gruntAt (mt.place, mt.at == Live::Rocket ? gruntHealth : 0.0f))
				{
					check (false, "rocket: no grunt made");
					nextCase (Live::SnapDry);
				}
			}
			else if (mt.frames == 6)
			{
				mt.caseStart = G->time;
				rocketJump ();
			}
			else if (mt.frames > 6)
			{
				watchContact ();
				if (cutOrKilled (m) || mt.frames > 6 + 72)
				{
					Con_Printf ("momentum: live: rocket: grunt health %.0f -> %.0f, headless %g\n",
					            mt.health0,
					            m->health,
					            m->vr_headless);
					check (mt.hit && mt.contactBody >= Cvar_VariableValue ("vr_melee_momentum_floor"),
					       "rocket: a real rocket jump carries the still sword past the grunt: a blow by momentum");
					check (cutOrKilled (m), "rocket: the blow cuts him down (killed or beheaded) as a swing would");
					nextCase (Live::SnapDry);
				}
			}
			break;
		case Live::SnapDry:
		case Live::Snap:
			if (mt.frames == 1)
			{
				youAt (mt.home);
				if (mt.at == Live::SnapDry)
					gruntAway ();
				else if (!gruntAt (mt.place, mt.at == Live::Rocket ? gruntHealth : 0.0f))
				{
					check (false, "snap: no grunt made");
					nextCase (Live::FallAim);
				}
			}
			else if (mt.frames == 12)
			{
				mt.tip0 = tipNow ();
				mt.yaw0 = yaw;
				mt.caseStart = G->time;
				mt.health0 = m->health;
				Cbuf_AddText ("vr_mock_stick main 1 0\n");
			}
			else if (mt.frames > 12)
			{
				watchContact ();
				if (!mt.turned && turnSize (yaw - mt.yaw0) > 20.0f)
				{
					mt.turned = true;
					mt.landed = (float)mt.frames;
					Cbuf_AddText ("vr_mock_stick main 0 0\n");
				}
				if (mt.turned && mt.frames >= (int)mt.landed + 6)
				{
					const glm::vec3 t1 = tipNow ();
					Con_Printf ("momentum: live: snap: turned %.0f degrees, the point jumped %.0f units\n",
					            turnOf (yaw - mt.yaw0),
					            qbi::vlen (t1 - mt.tip0));
					if (mt.at == Live::SnapDry)
					{
						mt.place = t1;
						nextCase (Live::SnapBack);
						Cbuf_AddText ("vr_mock_stick main -1 0\n");
					}
					else
					{
						Con_Printf ("momentum: live: snap: grunt health %.0f -> %.0f\n", mt.health0, m->health);
						check (!mt.hit && m->health >= mt.health0,
						       "snap: a snap turn swings the blade into a grunt beside you: no blow, no harm");
						Cbuf_AddText ("vr_mock_stick main -1 0\n");
						nextCase (Live::FallAim);
					}
				}
				else if (mt.frames > 12 + 72)
				{
					check (false, "snap: the snap turn never turned you (timed out)");
					nextCase (Live::FallAim);
				}
			}
			break;
		case Live::SnapBack:
			if (turnSize (yaw - mt.yaw0) < 5.0f || mt.frames > 72)
			{
				Cbuf_AddText ("vr_mock_stick main 0 0\n");
				nextCase (Live::Snap);
			}
			break;
		case Live::FallAim:
			if (mt.frames == 1)
			{
				Cbuf_AddText ("vr_mock_stick main 0 0\n");
				if (mt.tough)
				{
					// fallstick: the first fall's sword out of his corpse and back in the hand; aimed and lowered again
					const Ent w = bladeIn (m); // (none: world)
					if (w != G->world)
					{
						qc::VR_Embed_Free (w, Str::engine ("momentum test: the next case"));
						if (p->weapon != widSword && !PROG_TO_EDICT (w.ofs ())->free)
							bi::remove (w); // (out in the world, not taken back by the hand)
					}
					else if (p->weapon == widSword)
					{
						Cbuf_AddText ("vr_mock_hand main\n"); // (the hand back to its own pose: the pulls moved it)
						// fallstick (4): pulled out into the hand, it is held as it was in him (the hold's grip, not the
						// hand's): a fresh one given, held as a sword is
						qc::VRSetHandEmpty (p, handMain);
					}
					if (p->weapon != widSword)
						qc::VR_EH_Give (p, widSword, 0.0f);
					mt.lowered = 0;
					mt.corrected = false;
				}
				gruntAway ();
				youAt (mt.home);
			}
			else if (mt.frames >= 8 && (mt.frames - 8) % 6 == 0)
			{
				// the aim turns what the hand holds by its muzzle, not along the blade: steered until the blade points
				// down (a little ahead of straight down: no yaw looking straight down), as VR_EH_Blow steers its aim
				const Ent b = qc::VR_Blow (p, handMain);
				const glm::vec3 want = qbi::normalize (mt.fwLevel * 0.05f - glm::vec3 (0.0f, 0.0f, 1.0f));
				const glm::vec3 have = qbi::normalize (b->mh_far - b->mh_grip);
				const bool there = mt.frames > 8 && qdot (have, want) > 0.996f;
				if (mt.frames % 24 == 8)
					Con_Printf ("momentum: live: aim: f %d: the blade along %.2f %.2f %.2f (want %.2f), lowered %d, weapon %g\n",
					            mt.frames,
					            have.x,
					            have.y,
					            have.z,
					            qdot (have, want),
					            mt.lowered,
					            p->weapon);
				if (!there && mt.frames < 8 + 6 * 24 && mt.lowered == 0)
				{
					mt.aimDir = mt.frames == 8 ? want : qbi::normalize (mt.aimDir + want - have);
					const glm::vec3 aim = b->mh_grip + mt.aimDir * 8000.0f;
					Cbuf_AddText (va ("vr_mock_hand_aim main %f %f %f\n", aim.x, aim.y, aim.z));
					break;
				}
				if (mt.lowered == 0)
				{
					// the arm hanging straight down, as a player holds a sword point down to fall on him: the hand at
					// your side (handOut units from your middle, the side it was on), handLow units above your feet; the
					// aim kept (its point 8000 units off)
					glm::vec3 out = b->mh_grip - p->origin;
					out.z = 0.0f;
					out = qbi::vlen (out) > 1.0f ? qbi::normalize (out) : mt.fwLevel;
					mt.place = glm::vec3 (p->origin.x, p->origin.y, p->origin.z + p->mins.z + handLow) + out * handOut;
					Cbuf_AddText (va ("vr_mock_hand_to main %f %f %f\n", mt.place.x, mt.place.y, mt.place.z));
					mt.lowered = mt.frames;
					break;
				}
				if (!mt.corrected)
				{
					// (the hand's tracked point isn't the grip: asked again off by what the grip missed by)
					const glm::vec3 ask = mt.place + (mt.place - b->mh_grip);
					mt.askRel = ask - p->origin;
					Cbuf_AddText (va ("vr_mock_hand_to main %f %f %f\n", ask.x, ask.y, ask.z));
					mt.corrected = true;
					break;
				}
				const glm::vec3 d = b->mh_far - p->origin, fw = have;
				Con_Printf (
				    "momentum: live: fall: the arm down: the blade along %.2f %.2f %.2f, its point %.0f below "
				    "your feet, the grip %.0f above them, %.0f from your middle (%.0f off the hand's place asked), the "
				    "point %.0f from it\n",
				    fw.x,
				    fw.y,
				    fw.z,
				    -(d.z - p->mins.z),
				    b->mh_grip.z - (p->origin.z + p->mins.z),
				    qbi::vlen (glm::vec3 (b->mh_grip.x - p->origin.x, b->mh_grip.y - p->origin.y, 0.0f)),
				    qbi::vlen (b->mh_grip - mt.place),
				    qbi::vlen (glm::vec3 (d.x, d.y, 0.0f)));
				check (d.z < p->mins.z, "fall: the arm down, the point reaches below your feet");
				// you above him, the point over his middle (your feet above his top)
				// (under the hall's ceiling: put in it, you were put back on the floor and never fell)
				mt.start = glm::vec3 (mt.gruntHome.x - d.x, mt.gruntHome.y - d.y, mt.gruntHome.z);
				bi::traceline (mt.start, mt.start + glm::vec3 (0.0f, 0.0f, fallHeight + 64.0f), 1.0f, p);
				mt.start.z = qbi::min_ (mt.gruntHome.z + fallHeight, G->trace_endpos.z - p->maxs.z - 2.0f);
				Con_Printf (
				    "momentum: live: fall: from %.0f units over the floor (your feet), %.0f over his top (the ceiling "
				    "%.0f over the floor, %g; your height %.0f)\n",
				    mt.start.z - mt.gruntHome.z,
				    mt.start.z + p->mins.z - (mt.gruntHome.z + 40.0f),
				    G->trace_endpos.z - (mt.gruntHome.z - 24.0f),
				    G->trace_fraction,
				    p->maxs.z - p->mins.z);
				nextCase (mt.standing ? Live::FallStand : mt.tough ? Live::FallTough : Live::Fall);
			}
			break;
		case Live::Fall:
		case Live::FallTough:
		case Live::FallStand:
		{
			const bool tough = mt.at != Live::Fall, standing = mt.at == Live::FallStand;
			const char* const name = standing ? "fallstand" : tough ? "falltough" : "fall";
			if (mt.frames == 1)
			{
				if (!gruntAt (mt.gruntHome, tough ? toughHealth : gruntHealth))
				{
					check (false, "fall: no grunt made");
					nextCase (Live::Done);
					break;
				}
				youAt (mt.start);
				mt.caseStart = G->time;
				Con_Printf ("momentum: live: %s: put at %.0f %.0f %.0f (asked %.0f %.0f %.0f), his at %.0f %.0f %.0f; you hold weapon %g\n",
				            name,
				            p->origin.x,
				            p->origin.y,
				            p->origin.z,
				            mt.start.x,
				            mt.start.y,
				            mt.start.z,
				            G->vr_et_m->origin.x,
				            G->vr_et_m->origin.y,
				            G->vr_et_m->origin.z,
				            p->weapon);
			}
			else
			{
				if (mt.frames == 2 && p->origin.z < mt.start.z - 8.0f && mt.start.z > mt.gruntHome.z + 160.0f)
				{
					// put back where you were (stuck up there: the ceiling, your head's height): again 16 units lower
					Con_Printf ("momentum: live: fall: put back to %.0f over the floor from %.0f: 16 lower\n",
					            p->origin.z - mt.gruntHome.z,
					            mt.start.z - mt.gruntHome.z);
					mt.start.z -= 16.0f;
					youAt (mt.start);
					mt.frames = 1;
					break;
				}
				watchContact ();
				if (bladeIn (m) != G->world)
					mt.stuck = true;
				const bool onFloor = ((int)p->flags & (int)floorFlags) != 0;
				if (mt.frames % 12 == 0 || mt.hit || mt.frames <= 3)
				{
					const Ent b = qc::VR_Blow (p, handMain);
					if (mt.frames % 12 == 0 || mt.landed == 0.0f)
						Con_Printf (
						    "momentum: live: fall: f %d your feet %.0f over his top, the point %.0f, %.0f level "
						    "from his middle; %.0f u/s down; his health %.0f%s\n",
						    mt.frames,
						    p->absmin.z - m->absmax.z,
						    b->mh_far.z - m->absmax.z,
						    qbi::vlen (glm::vec3 (b->mh_far.x - m->origin.x, b->mh_far.y - m->origin.y, 0.0f)),
						    -p->velocity.z,
						    m->health,
						    onFloor ? ", on the ground" : "");
				}
				if (tough && heldIn (m))
				{
					// you hold on to it as he goes down (a player's hand stays on the hilt): the hand kept where it held
					// it by the blade, less what the blade slid since (a hand following the sliding blade drew it out
					// after itself, and itself after it, until it came out: the landing's hold varied run to run)
					const Ent w = qc::VR_EH_Blade (p);
					if (!mt.holding)
					{
						mt.holdOff = p->handpos - w->origin;
						mt.holdSlide = w->vr_stick_slide;
						mt.holding = true;
					}
					glm::vec3 at = w->origin - w->vr_stick_dir * (w->vr_stick_slide - mt.holdSlide) + mt.holdOff;
					if (mt.landed > 0.0f)
					{
						// fallstick (3): landed, the hand lets him down: it goes down at lowerSpeed, never more than lowerSlack
						// under where it holds the hilt (his weight brings the hilt down after it, until he lies on the floor),
						// never up after it (a hand drawn up after a hilt the hold lifts held him up on the blade, over your
						// head: out of the arm's reach); and you crouch as it goes down
						const float follow = at.z;
						at.z = qbi::max_ (qbi::min_ (follow, mt.handTop) - lowerSpeed / 72.0f, follow - lowerSlack);
						at.z = qbi::min_ (at.z, mt.handTop);
						mt.handTop = at.z;
						if (!standing)
						{
							crouchTo (at.z);
							// and you step in after it as he staggers about (the hold lost at the arm's reach as he drew
							// 4 -> 17 units away level, the hilt over your head)
							const float lv = qbi::vlen (glm::vec3 (at.x - p->origin.x, at.y - p->origin.y, 0.0f));
							// (the autopilot stops itself at stepNear; aimed afresh every 6 frames while it is farther)
							if (lv > stepFar && mt.frames % 6 == 0)
								Cbuf_AddText (va ("vr_mock_walk_to %f %f %g\n", at.x, at.y, stepNear));
						}
					}
					else
						mt.handTop = at.z;
					Cbuf_AddText (va ("vr_mock_hand_to main %f %f %f\n", at.x, at.y, at.z));
					if (onFloor && mt.landed > 0.0f && mt.frames % 6 == 0)
					{
						// (landed, holding on: the hilt in his body going down is low, past a standing arm's reach by up
						// to 25 cm: a player crouches with him, as the test does (FallTough), or lets go (FallStand))
						const float d = qbi::vlen (glm::vec3 (w->origin.x - p->origin.x, w->origin.y - p->origin.y, 0.0f));
						Con_Printf (
						    "momentum: live: %s: f %d: you %.0f units level from the hilt, %.0f over it; the arm "
						    "%.1f cm past its reach (over the floor: your origin %.0f, eyes %.0f, the hand %.0f asked %.0f, "
						    "the blade %.0f, his top %.0f)\n",
						    name,
						    mt.frames,
						    d,
						    p->origin.z + p->view_ofs.z - w->origin.z,
						    p->vr_embed_armgap.y,
						    p->origin.z - mt.gruntHome.z + 24.0f,
						    p->origin.z + p->view_ofs.z - mt.gruntHome.z + 24.0f,
						    p->handpos.z - mt.gruntHome.z + 24.0f,
						    at.z - mt.gruntHome.z + 24.0f,
						    w->origin.z - mt.gruntHome.z + 24.0f,
						    m->absmax.z - mt.gruntHome.z + 24.0f);
					}
				}
				if (mt.hit && onFloor && mt.landed == 0.0f)
				{
					mt.landed = (float)mt.frames;
					// fallstick: the landing's frame: not in his box, whatever his solid (knocked down: a corpse-like
					// box, the ragdoll's, that grows about you as he lies down: walked through, as a corpse's)
					mt.landInside = m->health > 0.0f && m->solid != 0.0f && overlaps (p, m);
					if (tough)
						Con_Printf ("momentum: live: %s: landed %.0f units level from him (inside his box %d, solid %g)\n",
						            name,
						            qbi::vlen (glm::vec3 (p->origin.x - m->origin.x, p->origin.y - m->origin.y, 0.0f)),
						            (int)mt.landInside,
						            m->solid);
					// fallstick (3): a player holding on crouches with him as he goes down (FallTough); one who stays
					// standing lets go (FallStand: the grip pressed and released lets go of a stuck blade)
					if (standing)
						Cbuf_AddText ("+grabmain\n");
					else if (tough)
						shot ("land");
				}
				if (tough && !standing && mt.landed > 0.0f && mt.frames == (int)mt.landed + 24)
					shot ("collapse");
				if (standing && mt.landed > 0.0f && mt.frames == (int)mt.landed + letGoFrames)
					Cbuf_AddText ("-grabmain\n");
				// (fallstick (3): you wait until he is down on the floor: knocked down, he staggers upright with the hilt
				// about your head's height for 1-2 s first, the hold at the arm's reach overhead; then the pull out)
				const float midNow = (m->absmin.z + m->absmax.z) * 0.5f - (mt.gruntHome.z - 24.0f);
				const bool waitDown = tough && midNow > lieMid;
				if (tough && !standing && mt.landed > 0.0f)
				{
					if (mt.frames == (int)mt.landed + holdLanded)
						mt.heldLanded = heldIn (m);
					if (mt.holding && !heldIn (m) && mt.heldLost == 0)
					{
						mt.heldLost = mt.frames;
						Con_Printf (
						    "momentum: live: falltough: the hold lost %d frames after landing (his middle %.0f units over "
						    "the floor)\n",
						    mt.frames - (int)mt.landed,
						    midNow);
					}
				}
				if ((mt.landed > 0.0f && mt.frames >= (int)mt.landed + 72 && !waitDown) ||
				    mt.frames > liveFrames + (tough ? lieFrames : 0))
				{
					if (tough)
						Con_Printf ("momentum: live: %s: he is down: his middle %.0f units over the floor (f %d)\n",
						            name,
						            midNow,
						            mt.frames);
					if (tough && !standing)
						shot ("hold");
					const glm::vec3 pmin = p->absmin, gmax = m->absmax;
					// (inside a live, blocking body; a corpse or its ragdoll, solid 0 or 5, is walked over and through)
					const bool blocks = m->health > 0.0f && (m->solid == solidBBox || m->solid == solidSlideBox);
					const bool inside = (blocks && overlaps (p, m)) || mt.landInside;
					const glm::vec3 off = p->origin - m->origin;
					Con_Printf (
					    "momentum: live: %s: from %.0f over the floor: grunt health %.0f -> %.0f; stuck in him %d; you landed %s: %.0f units "
					    "level from him, your feet %.0f above his top (solid %g, knocked down %g), at %.0f u/s\n",
					    name,
					    mt.start.z - mt.gruntHome.z,
					    mt.health0,
					    m->health,
					    (int)mt.stuck,
					    onFloor ? "on something" : "NOT on anything",
					    qbi::vlen (glm::vec3 (off.x, off.y, 0.0f)),
					    pmin.z - gmax.z,
					    m->solid,
					    m->vr_knockdown,
					    qbi::vlen (p->velocity));
					if (!tough)
					{
						check (mt.hit && mt.contact >= Cvar_VariableValue ("vr_embed_stab_speed"),
						       "fall: falling 300+ units point down onto a grunt: a stab by momentum, fast enough to stick");
						check (mt.stuck || cutOrKilled (m), "fall: the point embeds in him (or kills him outright)");
						check (onFloor && !inside && mt.frames <= liveFrames,
						       "fall: you land sanely: standing, not inside him (alive)");
						mt.tough = true; // (aimed again: the sword may be left in his corpse)
						nextCase (Live::FallAim);
						break;
					}
					Con_Printf ("momentum: live: %s: the blade in him %d, your hand on it %d (your eyes %.2f m over the floor)\n",
					            name,
					            (int)(bladeIn (m) != G->world),
					            (int)heldIn (m),
					            mt.eye);
					// fallstick (4): down at once, no stagger upright; the hilt (and the blade's capsule) never in the floor
					Con_Printf (
					    "momentum: live: %s: knocked down %d frames after the contact (%s); the hilt at its lowest %.1f units "
					    "over the floor, the blade's capsule %.1f (%d made)\n",
					    name,
					    mt.downAt > 0 ? mt.downAt - mt.contactAt : -1,
					    mt.kdStagger ? "staggering upright" : "over at once",
					    mt.hiltLow,
					    mt.capsules > 0 ? mt.capsuleLow : 0.0f,
					    mt.capsules);
					check (mt.downAt > 0 && !mt.kdStagger && mt.downAt - mt.contactAt <= collapseFrames,
					       standing ? "fallstand: the fall's stab knocks him straight down (no stagger upright)"
					                : "falltough: the fall's stab knocks him straight down (no stagger upright)");
					check (mt.hiltLow > 0.0f && mt.capsules > 0 && mt.capsuleLow > -capsuleSink,
					       standing ? "fallstand: the hilt stays above the floor as he goes down (the blade meets it)"
					                : "falltough: the hilt stays above the floor as he goes down (the blade meets it)");
					if (standing)
					{
						// fallstick (3): stood up as you land and let go: it stays in him, for a hand to take again
						check (mt.hit && m->health > 0.0f, "fallstand: again, a stab by momentum he survives");
						check (bladeIn (m) != G->world && !heldIn (m),
						       "fallstand: standing, you let go of it: the blade stays in him");
						check (onFloor && !inside && mt.frames <= liveFrames + lieFrames,
						       "fallstand: you land sanely, beside him");
						nextCase (bladeIn (m) != G->world ? Live::Regrab : Live::Done);
						break;
					}
					check (mt.hit && mt.contact >= Cvar_VariableValue ("vr_embed_stab_speed"),
					       "falltough: falling point down onto a grunt the stab doesn't kill: a stab by momentum");
					check (m->health > 0.0f, "falltough: he survives the stab (a tough grunt)");
					check (mt.stuck && bladeIn (m) != G->world,
					       "falltough: the blade sticks in him and stays in (the embed tried as a hand stab's)");
					check (mt.heldLanded, "falltough: your hand keeps hold of it, landed (half a second on)");
					check (midNow <= lieMid && bladeIn (m) != G->world && mt.frames <= liveFrames + lieFrames,
					       "falltough: he goes down and lies on the floor, the blade in him");
					check (onFloor && !inside && mt.frames <= liveFrames + lieFrames,
					       "falltough: you land sanely: standing on or beside him, never inside his box");
					// (held all the way down: the pull at once; let go of as he staggered, the hilt over your head: crouch
					// by him and take it again first)
					nextCase (heldIn (m) ? Live::PullOut : bladeIn (m) != G->world ? Live::Regrab : Live::Done);
				}
			}
			break;
		}
		case Live::PullOut:
		{
			// the hand drawn back along the blade's way in, from where it holds the hilt, as vr_embed_edge_test's "pulled
			// out of a knocked down body" does: the blade comes out into it
			const Ent w = bladeIn (m);
			if (mt.frames == 1)
			{
				if (w == G->world)
					break; // (checked below: nothing to pull)
				pullStart (m);
				Cbuf_AddText ("vr_mock_walk_to off\n");
				const float pullLen = qbi::min_ (pullBack,
				                                 qbi::max_ (0.0f, w->vr_stick_depth + w->vr_stick_slide) + pullPast);
				glm::vec3 ask = p->handpos - w->vr_stick_dir * pullLen;
				// fallstick (5): never into the floor (a hand pulling a blade lying level by it, as after the pull across:
				// a player's hand stops on the floor; the mock's went in, and the hilt in its fist)
				ask.z = qbi::max_ (ask.z, mt.gruntHome.z - 24.0f + handOverFloor);
				Cbuf_AddText (va ("vr_mock_hand_glide %g\nvr_mock_hand_to main %f %f %f\n",
				                  pullTime * pullLen / pullBack,
				                  ask.x,
				                  ask.y,
				                  ask.z));
				break;
			}
			const bool inHand = p->weapon == widSword;
			if (!mt.standing && mt.frames == 14)
				shot ("pullout");
			if (w != G->world && mt.frames % 12 == 2)
				Con_Printf (
				    "momentum: live: pullout: f %d: the hand %.0f %.0f %.0f, the blade %.0f %.0f %.0f, %.1f in (goal %.1f), "
				    "his middle %.0f over the floor, hands %g (down %g, stagger %g); you %.0f %.0f %.0f, eyes %.2f m, arm "
				    "%.1f cm past its reach\n",
				    mt.frames,
				    p->handpos.x,
				    p->handpos.y,
				    p->handpos.z,
				    w->origin.x,
				    w->origin.y,
				    w->origin.z,
				    w->vr_stick_depth + w->vr_stick_slide,
				    w->vr_stick_goal,
				    (m->absmin.z + m->absmax.z) * 0.5f - mt.gruntHome.z - p->mins.z,
				    w->vr_hold_hands,
				    m->vr_knockdown,
				    m->vr_kd_stagger,
				    p->origin.x,
				    p->origin.y,
				    p->origin.z,
				    mt.eye,
				    p->vr_embed_armgap.y);
			if ((w == G->world && inHand) || mt.frames > pullFrames)
			{
				Con_Printf ("momentum: live: pullout: after %d frames: blade %s, the hand holds weapon %g; his health %.0f\n",
				            mt.frames,
				            w == G->world ? "out" : "STILL IN",
				            p->weapon,
				            m != G->world ? m->health : 0.0f);
				Con_Printf (
				    "momentum: live: pullout: his middle rose %.1f units at most, moved %.1f; the hilt's lowest %.1f "
				    "over the floor since the fall\n",
				    mt.hostRose,
				    mt.hostMoved,
				    mt.hiltLow);
				check (mt.hiltLow > 0.0f,
				       mt.standing ? "pullout (re-grabbed): the hilt never went into the floor"
				                   : "pullout: the hilt never went into the floor");
				check (w == G->world && inHand && mt.frames <= pullFrames,
				       mt.standing ? "pullout (re-grabbed): pulling the hand back along the blade frees it into it"
				                   : "pullout: pulling the hand back along the blade frees it into it");
				check (mt.hostRose < liftMost,
				       mt.standing ? "pullout (re-grabbed): he stays on the floor (his weight holds him; the blade slides out)"
				                   : "pullout: he stays on the floor (his weight holds him; the blade slides out)");
				// (the grip released only if Regrab pressed it: else it lets the sword pulled out into the hand fall)
				Cbuf_AddText (mt.grabAt > 0 ? "vr_mock_hand_glide 0\n-grabmain\n" : "vr_mock_hand_glide 0\n");
				standUp ();
				if (mt.standing)
					nextCase (Live::Done);
				else
				{
					mt.standing = true; // fallstick (3): again, standing, letting go
					nextCase (Live::FallAim);
				}
			}
			break;
		}
		case Live::Regrab:
		{
			// fallstick (3): crouched as far as the hilt asks, the hand put back where it held it, the grip pressed: held
			// again
			const Ent w = bladeIn (m);
			if (w == G->world)
			{
				check (false, "regrab: the blade came out of him before the hand took it again");
				nextCase (Live::Done);
				break;
			}
			// (the hilt: back from its origin along its way in as far as the hand held it from it; he lies otherwise now)
			const glm::vec3 at = w->origin - w->vr_stick_dir * qbi::vlen (mt.holdOff);
			const float lv = qbi::vlen (glm::vec3 (at.x - p->origin.x, at.y - p->origin.y, 0.0f));
			if (mt.frames == 1)
				mt.grabAt = 0;
			if (lv > stepFar && mt.frames % 6 == 1)
				Cbuf_AddText (va ("vr_mock_walk_to %f %f %g\n", at.x, at.y, stepNear)); // (stepping in by him)
			crouchTo (at.z);
			if (!heldIn (m) && lv <= stepFar)
				Cbuf_AddText ("vr_mock_hand_to main weaponpalmfwd 0.12\n"); // fallstick (4): the palm on its handle, as it lies
			else if (!heldIn (m))
				Cbuf_AddText (va ("vr_mock_hand_to main %f %f %f\n", at.x, at.y, at.z));
			if (mt.frames % 24 == 0)
				Con_Printf (
				    "momentum: live: regrab: f %d: you %.0f units level from the hilt, it %.0f over the floor (its way in "
				    "%.2f %.2f %.2f), your eyes %.2f m (to %.2f), the hand %.0f units off it; grip at %d\n",
				    mt.frames,
				    lv,
				    at.z - (mt.gruntHome.z - 24.0f),
				    w->vr_stick_dir.x,
				    w->vr_stick_dir.y,
				    w->vr_stick_dir.z,
				    mt.eye,
				    mt.eyeWant,
				    qbi::vlen (p->handpos - at),
				    mt.grabAt);
			if (mt.grabAt > 0 && !heldIn (m) && mt.frames >= mt.grabAt + regrabRetry)
			{
				// fallstick (4): pressed short of the hilt (he settled on it since): let go and pressed again, as a player does
				Cbuf_AddText ("-grabmain\n");
				mt.grabAt = 0;
			}
			else if (mt.grabAt == 0 && qbi::fabs (mt.eye - mt.eyeWant) <= crouchNear && lv <= stepFar &&
			         mt.frames > 12 && qbi::vlen (p->handpos - mt.handWas) <= handRest)
			{
				// (fallstick7: the hand come to rest on the handle first, as a player's: pressed while it still went
				// there, the hold was taken 11 units off the hilt's and the pulls after it went wrong)
				mt.grabAt = mt.frames;
				Cbuf_AddText ("+grabmain\n");
				Con_Printf ("momentum: live: regrab: f %d: the grip pressed, the hand %.1f units off the hilt's hold\n",
				            mt.frames,
				            qbi::vlen (p->handpos - at));
			}
			mt.handWas = p->handpos;
			if (heldIn (m) || mt.frames > regrabFrames)
			{
				Con_Printf (
				    "momentum: live: regrab: after %d frames: held %d; the hand %.1f units from the hilt's hold, arm %.1f cm "
				    "past its reach\n",
				    mt.frames,
				    (int)heldIn (m),
				    qbi::vlen (p->handpos - at),
				    p->vr_embed_armgap.y);
				check (heldIn (m) && mt.frames <= regrabFrames, "regrab: crouched, the hand on the hilt takes it again");
				nextCase (!heldIn (m) ? Live::Done : mt.standing ? Live::PullAcross : Live::PullOut);
			}
			break;
		}
		case Live::PullAcross:
		{
			// the hand drawn level across the blade (it goes in near straight down): he comes along on it, as before
			const Ent w = bladeIn (m);
			if (mt.frames == 1)
			{
				if (w == G->world)
					break; // (checked below)
				pullStart (m);
				glm::vec3 side = glm::vec3 (w->vr_stick_dir.y, -w->vr_stick_dir.x, 0.0f); // (across: its way in x up)
				side = qbi::vlen (side) > 0.1f ? qbi::normalize (side) : mt.fwLevel;
				glm::vec3 ask = p->handpos + side * acrossPull;
				ask.z = qbi::max_ (ask.z, mt.gruntHome.z - 24.0f + handOverFloor); // (fallstick (5): not into the floor)
				Cbuf_AddText (
				    va ("vr_mock_hand_glide %g\nvr_mock_hand_to main %f %f %f\n", acrossTime, ask.x, ask.y, ask.z));
				break;
			}
			// fallstick (5): until it comes out, the hold breaks (at the arm's reach: right, his call) or the pull is over
			if (w == G->world || !heldIn (m) || mt.frames >= (int)(acrossTime * 72.0f) + 24)
			{
				Con_Printf (
				    "momentum: live: pullacross: after %d frames: blade %s, held %d; his middle moved %.1f units at "
				    "most (level %.1f, rose %.1f)\n",
				    mt.frames,
				    w == G->world ? "out" : "in",
				    (int)heldIn (m),
				    mt.hostMoved,
				    mt.hostDragged,
				    mt.hostRose);
				check (mt.hostDragged >= dragLeast && mt.hostRose < dragLift,
				       "pullacross: a pull across the blade drags him along on it (not lifted)");
				check (w != G->world, "pullacross: the blade stays in him (held, or the hold broken at the arm's reach)");
				Cbuf_AddText ("vr_mock_hand_glide 0\n");
				nextCase (heldIn (m) ? Live::PullOut : Live::Done);
			}
			break;
		}
		case Live::RopeWait:
		{
			glm::vec3 ropeVel (0.0f);
			if (ridingRope (ropeVel))
			{
				// the blade held out level across the swing (Beat 4's goes along +Y): the edge leads, as a slash. Out to
				// the side the hand is on, a little down; the aim's point 8000 units off (it keeps its way, not a place)
				const Ent b = qc::VR_Blow (p, handMain);
				const float side = b->mh_grip.x >= p->origin.x ? 1.0f : -1.0f;
				const glm::vec3 aim = b->mh_grip + qbi::normalize (glm::vec3 (side, 0.0f, -0.25f)) * 8000.0f;
				Cbuf_AddText (va ("vr_mock_hand_aim main %f %f %f\n", aim.x, aim.y, aim.z));
				mt.rode = true;
				nextCase (Live::Rope);
			}
			else if (mt.frames > ropeFramesMost)
			{
				check (false, "rope: never on the rope (vr_rope_wall_test vrropesdemo_swing; timed out)");
				nextCase (Live::Done);
			}
			break;
		}
		case Live::Rope:
		{
			glm::vec3 ropeVel (0.0f);
			const bool riding = ridingRope (ropeVel);
			const float ropeSpeed = qbi::vlen (ropeVel);
			const Ent b = qc::VR_Blow (p, handMain);
			if (riding)
				mt.ropePeak = qbi::max_ (mt.ropePeak, ropeSpeed);
			if (!mt.placed && riding && ropeSpeed >= ropePlaceSpeed && ropeVel.z < 0.0f)
			{
				// a fresh grunt held in the air ahead of the blade's outer half, ropeLead frames on along the swing
				const glm::vec3 outer = b->mh_grip + (b->mh_far - b->mh_grip) * 0.7f;
				const glm::vec3 at = outer + ropeVel * (ropeLead / 72.0f) - glm::vec3 (0.0f, 0.0f, ropeChest);
				if (gruntAt (at, gruntHealth))
				{
					const Ent g = G->vr_et_m;
					bi::setorigin (g, at); // (gruntAt stands him on the hall's floor height)
					g.set (&qfields::flags, (float)((int)g->flags | (int)flFly));
					mt.placed = true;
					mt.caseStart = G->time;
					Con_Printf (
					    "momentum: live: rope: swinging at %.0f u/s (%.0f %.0f %.0f): a grunt put %.0f units "
					    "ahead of the blade, %.0f aside from your body's line, its point %.0f from your origin\n",
					    ropeSpeed,
					    ropeVel.x,
					    ropeVel.y,
					    ropeVel.z,
					    ropeLead / 72.0f * ropeSpeed,
					    at.x > p->origin.x ? at.x - p->origin.x : p->origin.x - at.x,
					    qbi::vlen (b->mh_far - p->origin));
				}
			}
			if (mt.placed)
			{
				const bool had = mt.hit;
				watchContact ();
				if (mt.hit && !had)
				{
					mt.ropeAtContact = ropeSpeed;
					mt.handAtContact = qbi::vlen (b->mh_vgrip);
					Con_Printf (
					    "momentum: live: rope: contact speed %.0f u/s (%.1f m/s) on the rope, the hand's own "
					    "%.2f m/s\n",
					    ropeSpeed,
					    ropeSpeed / qc::VRMetersToUnits (),
					    mt.handAtContact);
				}
			}
			mt.ropeFrames = riding ? 0 : mt.ropeFrames + 1;
			if (mt.hit && mt.landed == 0.0f)
				mt.landed = (float)mt.frames; // (the contact's frame)
			const bool over = (mt.hit && mt.frames >= (int)mt.landed + 12) || mt.ropeFrames > 24;
			if (over || mt.frames > ropeFramesMost)
			{
				Con_Printf ("momentum: live: rope: the swing's fastest %.0f u/s; grunt health %.0f -> %.0f, headless %g\n",
				            mt.ropePeak,
				            mt.health0,
				            m != G->world ? m->health : 0.0f,
				            m != G->world ? m->vr_headless : 0.0f);
				check (mt.placed, "rope: the swing reached 550 u/s going down: a grunt put in the blade's way");
				check (mt.hit && mt.ropeAtContact >= Cvar_VariableValue ("vr_melee_momentum_floor"),
				       "rope: the swing carries the still sword into him: a blow by momentum");
				check (mt.hit && mt.handAtContact < 1.0f,
				       "rope: the hand itself still (under 1 m/s): the rope's swing did it");
				check (mt.placed && cutOrKilled (m), "rope: the blow cuts him down (killed or beheaded) as a swing would");
				nextCase (Live::Done);
			}
			break;
		}
		case Live::Done:
			break;
	}
	if (mt.at == Live::Done)
		finish ();
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine (mt.rope   ? "momentumrope"
	                                     : mt.live ? "momentumlive"
	                                               : "momentum"),
	                        1.0f); // (VR_TEST_LOUD)
	mt.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (mt.player);
	mt.snap0 = Cvar_VariableValue ("vr_snap_turn");
	if (mt.live)
		Cvar_Set ("vr_snap_turn", "45");
	mt.flags0 = p->flags;
	mt.flat0 = p->vr_flatscreen;
	mt.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	mt.push0 = Cvar_VariableValue ("vr_melee_push");
	p.set (&qfields::vr_flatscreen, 0.0f);
	p.set (&qfields::flags, (float)((int)mt.flags0 | flGodNotarget));
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	Cbuf_AddText ("vr_mock_hand_to_absolute 1\n");
	G->vr_eh_home = p->origin;
	G->vr_eh_givecmd = Str ();
	G->vr_ee_target = G->world;
	G->vr_eh_ahead = 0.0f;
	G->vr_eh_down = 0.0f;
	G->vr_eh_along = 0.0f;
	G->vr_eh_flags = 0.0f;
	G->vr_et_m = G->world;
	mt.caseStart = G->time;
	qc::VR_ET_To (0.0f);
	mt.step = Step::Aim;
}
} // namespace

namespace qc
{
void VR_MomentumTest_Start ()
{
	mt = MomentumTest {};
	mt.started = game::glob<QG_VIEW> ().time;
	mt.step = Step::Waiting;
}

void VR_MomentumLiveTest_Start ()
{
	VR_MomentumTest_Start ();
	mt.live = true;
	// fallstick: the same run each time (the tough grunt's stagger, random, took him out of your arm's reach or not:
	// "your hand keeps hold of it, landed" varied); sv_random_seed, if set, instead (to try others)
	const float seed = Cvar_VariableValue ("sv_random_seed");
	qvr::srvrandom::seedNow (seed > 0.0f ? static_cast<za::U64> (seed) : liveSeed);
}

void VR_MomentumRopeTest_Start ()
{
	VR_MomentumTest_Start ();
	mt.live = true;
	mt.rope = true;
}

void VR_MomentumTest_Frame ()
{
	if (mt.step == Step::Idle)
		return;
	QCPP_VM ();
	if (mt.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > mt.started + giveUp)
		{
			mt = MomentumTest {};
			Con_Printf ("momentum: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (mt.player);
	if (!mt.live && G->vr_et_m != G->world && G->vr_et_m->health > 0.0f)
		G->vr_et_m.set (&qfields::health, 1000.0f); // (never killed)
	qc::VR_PE_HoldStill ();
	if (mt.step == Step::Live)
	{
		liveFrame ();
		G->self = was;
		return;
	}
	mt.frames++;
	if (G->time > mt.caseStart + giveUp)
	{
		Con_Printf ("momentum: timed out at step %d (VR_EH_Blow state %g)\n", (int)mt.step, G->vr_et_s);
		check (false, "timed out");
		finish ();
	}
	else if (mt.step == Step::Aim)
	{
		qc::VR_EH_Blow (widSword, 3.0f, 0.0f, 1.0f, G->time - G->vr_et_t0);
		if (G->vr_et_s >= 3.0f)
		{
			mt.frames = 0;
			mt.step = Step::Settle;
		}
	}
	else if (mt.step == Step::Settle && mt.frames >= settleFrames && mt.live)
	{
		const Ent p (mt.player);
		const Ent b = qc::VR_Blow (p, handMain);
		const glm::vec3 fw = qbi::normalize (b->mh_far - b->mh_grip);
		mt.across = qbi::normalize (glm::vec3 (-fw.y, fw.x, 0.0f));
		mt.fwLevel = qbi::normalize (glm::vec3 (fw.x, fw.y, 0.0f));
		mt.home = p->origin;
		mt.gruntHome = G->vr_et_m->origin;
		// the rocket jump from here, towards the side with more room (the hall's walls)
		const float room0 = roomTowards (mt.across), room1 = roomTowards (-mt.across);
		if (room1 > room0)
			mt.across = -mt.across;
		Con_Printf ("momentum: live: room %.0f / %.0f units either side: the jump goes the roomier way\n", room0, room1);
		mt.start = mt.home;
		qc::VR_Melee_MomentumLog (1.0f);
		nextCase (Live::RocketDry);
		if (mt.rope)
		{
			// vr_systems_test 96: the aim's grunt put away; the Tarzan swing test takes you to Beat 4's rope (the off hand
			// on it), cuts it behind you and swings you down on it; the sword stays in the still main hand
			gruntAway ();
			Cbuf_AddText ("vr_rope_wall_test vrropesdemo_swing\n");
			nextCase (Live::RopeWait);
		}
		mt.step = Step::Live;
	}
	else if (mt.step == Step::Settle && mt.frames >= settleFrames)
	{
		cases ();
		const Ent p (mt.player);
		mt.home = p->origin;
		bi::setorigin (p, p->origin + glm::vec3 (0.0f, teleportAside, 0.0f));
		mt.frames = 0;
		mt.step = Step::Teleport;
	}
	else if (mt.step == Step::Teleport)
	{
		const Ent p (mt.player);
		const Ent b = qc::VR_Blow (p, handMain);
		if (b->mh_dt == 0.0f && b->mh_n > 0.0f)
			mt.sawJump = true; // (the jump's frame tracked as no sweep: its points start there afresh)
		if (mt.frames >= 3)
		{
			Con_Printf ("momentum: teleport: set %.0f units aside: %s\n",
			            teleportAside,
			            mt.sawJump ? "that frame swept nothing (dt 0)" : "swept across it");
			check (mt.sawJump, "teleport: set 128 units aside, the blade's sweep is not drawn across the jump");
			bi::setorigin (p, mt.home);
			finish ();
		}
	}
	G->self = was;
}
} // namespace qc

#endif
