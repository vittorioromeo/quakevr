// vr_wpnstate_test.cpp -- vr_systems_test 41 (any open floor ahead: wpnstate, his VR notes vrtesthall_2026-12-02_17-36-33,
// 17-38-07 and 17-38-46: "the state of the weapon should be defined in a single place and it should be shared regardless
// of where or whether I'm using the weapon in my hand or holding it from any arbitrary part of it or if it's a prop or if
// it's embedded"; docs/vr-port/WEAPON_STATE.md).
//   VR, a matrix of guns and a melee weapon by the way the hand holds them (its grip, or off it: dropped and taken again
//   by a point along it, carried) and what is done to them stuck in a grunt:
//   - stuck: the gun in the body is the record the hand had (.weaponinst, its clip), not a copy;
//   - the hold: a hand that held it off its grip stays drawn where it held it (the view's pin: not by its handle, not
//     moved to a grip hotspot), the server's .vr_embed_handle without its bit; by its grip: by its handle;
//   - the heavy revolver by its grip, stuck: the eject button swings its cylinder out and ejects its shells, a shell
//     brought to its loading port (the view's port of the stuck gun) goes into an empty chamber; let go, the cylinder
//     stays out (its record) and is drawn swung out where it is stuck (setupWorldRevolvers);
//   - let go of any: its record and clip are the same.
// Runs over frames (VR_WpnStateTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// "wpnstate: N passed, M failed"; a case's give-up after giveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_reload.h"
#include "decls/weapons.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_wpnstate_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;

using game::Ent;
using game::Str;

constexpr float giveUp = 10.0f; // s of game time a case may take
constexpr float stabSpeed = 6.0f; // m/s: the mock hand's stab (embedghost's)
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float handOff = 0.0f; // QC cVR_OffHand
constexpr int mainBit = 2; // VR_Embed_Bit(cVR_MainHand)
constexpr float attBayonet = 1.0f; // QC VR_ATT_BAYONET
constexpr int foregripCarried = 2; // QC QVR_WPNFLAG_FOREGRIP_CARRIED
constexpr int noMag = 16; // QC QVR_WPNFLAG_NOMAG
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float gruntHealth = 1000.0f; // the grunt's health: stabbed, never killed
constexpr float widShotgun = 4.0f, widNailgun = 6.0f, widSword = 13.0f, widRevolver = 31.0f;
constexpr float swungOut = 45.0f; // degrees: the revolver's crane drawn at least this far out (embedghost's)
constexpr int landFrames = 144; // frames the dropped gun may take to lie still
constexpr int takeFrames = 72; // frames the hand may take to take it
constexpr float thrustCheck = 3.0f; // m/s: the hand's speed for the point-first checks (a thrust's)
constexpr float dropNear = 24.0f; // units: a weapon dropped from a still hand starts this near it (its drawn place)
constexpr int drawnFrames = 8; // frames for the view to draw what the server has (a frame or two in a listen game)
constexpr int pressFrames = 6; // frames the eject button is held
constexpr int swingFrames = 72; // frames the crane may take to swing out
constexpr int letGoFrames = 72; // frames the hand may take to let go
constexpr float stabReach = 10.0f; // units past the chest the blade's tip is driven (VR_EH_Blow's)
constexpr float stabRun = 36.0f; // units the hand runs up (VR_EH_Blow's)
constexpr float stickLevel = 1.0f; // QC AXESTICK_LEVEL: a blade stuck in the level
constexpr float standsOnBlade = 32.0f; // units over the feet a gun stuck upright in the floor by its bayonet may stand
constexpr int holsterSlot = 2; // the holster the revolver is put in (QC's holster index: a hip)
constexpr int holsterChambers = 1 | (1 << 2) | (2 << 4); // .wi_rv: chambers 0 and 1 live, 2 spent, from the hammer

// the cases: the weapon and where the hand holds it (-1 its grip, else the fraction along its drawn length vr_mock_hand_to
// weaponpalmfwd takes it by: 0 its back end, 1 its model's forward end). (wpnstate3: until then the ends were whichever
// weaponpalm found first; the sword's 0.85 was taken mid-blade. The sword now 0.4: on the blade, its point the far end the
// stab's run-up drives in. The nailgun, dropped from a still hand, is taken ~10 units from its handle at 0.1, 0.25, 0.9
// or 0.92 alike, 0.9 of its melee line to its tip: its stab leads with ~1 unit and does not stick, ROUND26 "wpnstate3")
struct Case
{
	float wid;
	float at;
};
constexpr Case cases[] = {{widShotgun, -1.0f},
                          {widRevolver, -1.0f},
                          {widSword, -1.0f},
                          {widShotgun, 0.25f},
                          {widNailgun, 0.92f},
                          {widSword, 0.4f},
                          {widNailgun, -1.0f}}; // (last: its magazine ejected lies where the others fall)
constexpr int caseCount = sizeof (cases) / sizeof (cases[0]);

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game (its verdict lines are broadcast)
	Drop, // off-grip cases: the weapon given, then let fall to the floor
	Land, // until it lies still
	Reach, // the hand onto it, the grip closed
	Take, // until the hand has it
	Stab, // the mock hand's stab (VR_EH_Blow's states)
	Drawn, // until the view draws the hold
	Press, // the revolver: the eject button held
	Settle, // let up: until the server and the view have it
	Load, // the revolver: a shell at its port
	LetGo, // the grip let go: until the hand is off it and the view draws it lying stuck
	HolsterOpen, // wpnstate3: a revolver holstered with its cylinder out: until the view draws it swung out there
	HolsterShut, // and shut: until the view draws it whole
};

// the case running (not saved: a test's own)
namespace stuckaway
{
enum class Step
{
	Idle,
	Waiting, // asked, or a map just loaded: until your client is in the game
	Stab, // VR_EH_Blow's states
	Settle,
	Hold, // held in the body
	Home, // let go of: until the holster has it
	Arrive, // a teleport or a removal: a few frames
	Loading, // a level change or a load: until the clock starts over
	Walk, // into the gate
	Landed,
	Body, // the player moved off: the body stays
};

struct Test
{
	Step step = Step::Idle;
	int index = 0, last = 0, frames = 0, caseFrames = 0;
	int tries = 0; // set-ups made of the case running
	bool began = false, second = false, changed = false, over = false;
	float lastTime = 0.0f;
	float passed = 0.0f, failed = 0.0f; // (a level change clears the test's own counters)
	int player = 0, grunt = 0, stuck[2] = {}; // by hand (0 the off, 1 the main)
	float uid = 0.0f;
	glm::vec3 home {0.0f}, body {0.0f};
};
} // namespace stuckaway

struct WpnStateTest
{
	stuckaway::Test away; // (vr_systems_test 103's)
	Step step = Step::Idle;
	float started = 0.0f, caseStart = 0.0f;
	int player = 0, index = 0, rec = 0, lying = 0, held = 0, frames = 0, presses = 0;
	int wflags0 = 0; // the stuck gun's flags before its eject button
	float clip0 = 0.0f, flat0 = 0.0f, flags0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f, embed0 = 0.0f;
	// the holster case: the holster's weapon, flags and record before it (put back after)
	float hsWid0 = 0.0f, hsFlags0 = 0.0f;
	int hsInst0 = 0, hsRec = 0;
};
WpnStateTest ws;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

float wid ()
{
	return cases[ws.index].wid;
}

bool offGrip ()
{
	return cases[ws.index].at >= 0.0f;
}

const char* caseName ()
{
	return offGrip () ? "held off its grip" : "held by its grip";
}

const char* gunName ()
{
	return qc::WeaponIdToWeaponName (wid ()).c_str ();
}

void say (const char* what, bool ok)
{
	char line[256];
	q_snprintf (line, sizeof (line), "%s %s: %s", gunName (), caseName (), what);
	check (ok, line);
}

void removeGrunt ()
{
	QCPP_VM ();
	if (G->vr_et_m != G->world)
		game::bi::remove (G->vr_et_m);
	G->vr_et_m = G->world;
}

void finish ()
{
	QCPP_VM ();
	const Ent p (ws.player);
	if (p)
	{
		p.set (&qfields::vr_flatscreen, ws.flat0);
		p.set (&qfields::flags, ws.flags0);
	}
	Cvar_SetValue ("vr_hit_stagger", ws.stagger0);
	Cvar_SetValue ("vr_melee_push", ws.push0);
	Cvar_SetValue ("vr_embed", ws.embed0);
	Cbuf_AddText ("-grabmain\nvr_mock_button main secondary 0\nvr_test_handcontact 1 0\nvr_mock_hand_to_absolute 0\n");
	removeGrunt ();
	G->vr_eh_givecmd = Str ();
	ws = WpnStateTest {};
	qc::VR_Test_Verdict ();
}

// the weapon given to the main hand; a gun with its bayonet on (as embedghost's stab gives it)
void give ()
{
	QCPP_VM ();
	const Ent p (ws.player);
	qc::VR_EH_Give (game::self (), wid (), 0.0f);
	const Ent rec (qc::VRGetEntWeaponInst (p, handMain));
	if (wid () != widSword)
	{
		rec.set (&qfields::wi_attach, attBayonet);
		p.set (&qfields::weaponmodel, qc::VR_Attach_HandModel (p, handMain));
	}
	qc::W_SetCurrentAmmoFor (game::self (), handMain);
	ws.rec = rec.ofs ();
}

// wpnstate3: a heavy revolver holstered with its cylinder swung out (its record's), two live shells and a spent one in:
// drawn swung out where it is holstered, its three shells in (setupHolsterRevolvers); its record shut, drawn whole.
void startHolster ()
{
	QCPP_VM ();
	const Ent p (ws.player);
	const float hs = qc::VR_FlatHolster_Hotspot (holsterSlot);
	ws.hsWid0 = qc::getHolsterWeapon (p, hs);
	ws.hsFlags0 = qc::getHolsterWeaponFlags (p, hs);
	ws.hsInst0 = qc::VRGetEntHolsterWeaponInst (p, hs).ofs ();
	const Ent rec (qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (widRevolver)));
	rec.set (&qfields::wi_rv, (float)holsterChambers);
	rec.set (&qfields::wi_rv_at, 0.0f);
	rec.set (&qfields::wi_rv_open, 1.0f);
	rec.set (&qfields::wi_clip, 2.0f);
	ws.hsRec = rec.ofs ();
	qc::VR_FlatHolster_Set (p, hs, widRevolver, 0.0f, rec);
	ws.frames = 0;
	ws.caseStart = G->time;
	ws.step = Step::HolsterOpen;
}

// the holster as it was, the test's record gone; the verdict
void endHolster ()
{
	QCPP_VM ();
	const Ent p (ws.player);
	qc::VR_FlatHolster_Set (p, qc::VR_FlatHolster_Hotspot (holsterSlot), ws.hsWid0, ws.hsFlags0, Ent (ws.hsInst0));
	if (ws.hsRec && !Ent (ws.hsRec).ed ()->free)
		game::bi::remove (Ent (ws.hsRec));
	finish ();
}

void holsterFrame ()
{
	QCPP_VM ();
	const Ent p (ws.player);
	const glm::vec3 drawn = bi::weapondrawnpose (p, (float)holsterSlot, 64.0f);
	const bool open = ws.step == Step::HolsterOpen;
	const bool done = open ? drawn.z == 1.0f && drawn.x >= swungOut : drawn == glm::vec3 (0.0f);
	if (ws.frames < drawnFrames || (!done && ws.frames < swingFrames))
		return;
	Con_Printf ("wpnstate: a revolver holstered, its record %s: drawn swing %.0f, %g shells drawn, in parts %g\n",
	            open ? "open" : "shut",
	            drawn.x,
	            drawn.y,
	            drawn.z);
	const Ent rec (ws.hsRec);
	if (open)
	{
		check (drawn.z == 1.0f && drawn.x >= swungOut && drawn.y == 3.0f,
		       "holstered, its record open: drawn swung out in the holster, its 3 shells in (its record's state)");
		rec.set (&qfields::wi_rv_open, 0.0f);
		ws.frames = 0;
		ws.step = Step::HolsterShut;
		return;
	}
	check (drawn == glm::vec3 (0.0f), "holstered, its record shut: drawn whole (not in parts)");
	endHolster ();
}

void startCase (int i)
{
	QCPP_VM ();
	removeGrunt ();
	Cbuf_AddText ("-grabmain\nvr_mock_button main secondary 0\nvr_test_handcontact 1 0\n");
	// holdpoint: each case from the standing pose's hands (place and turn): an off-grip case drops its weapon from the hand,
	// and where the last case's stab left the hand (stuck in a body or not) changed where and how it fell
	Cbuf_AddText ("vr_mock_hand main\nvr_mock_hand off\n");
	if (ws.held && !Ent (ws.held).ed ()->free)
		game::bi::remove (Ent (ws.held));
	if (i >= caseCount)
	{
		startHolster ();
		return;
	}
	ws.index = i;
	ws.held = 0;
	ws.lying = 0;
	ws.rec = 0;
	ws.frames = 0;
	ws.presses = 0;
	ws.caseStart = G->time;
	const Ent p (ws.player);
	p.set (&qfields::ammo_shells, 100.0f);
	p.set (&qfields::ammo_nails, 200.0f);
	qc::VRSetHandEmpty (p, handMain);
	qc::W_SetCurrentAmmoFor (game::self (), handMain);
	bi::setorigin (p, G->vr_eh_home);
	if (offGrip ())
	{
		G->vr_eh_givecmd = Str::engine ("echo wpnstate: the weapon carried as taken\n"); // (VR_EH_Blow gives nothing)
		ws.step = Step::Drop;
		return;
	}
	G->vr_eh_givecmd = Str (); // (VR_EH_Blow's own give, by its grip; the bayonet put on below)
	qc::VR_ET_To (0.0f);
	ws.step = Step::Stab;
}

int lyingGun ();

void dropFrame ()
{
	QCPP_VM ();
	// (a drop, not a release: the hand's throw estimate is the last case's let-go, 6 m/s at its stab. A weapon dropped
	// then was thrown with it from where that hand let go, ~250 units off, out of the mock's reach (the old nailgun
	// failure). Dropped once that estimate is past a release's (VR_Throw_Stale): it falls from the hand.)
	const Ent p (ws.player);
	if (ws.frames < 12 || (qc::VR_Throw_Stale (p, handMain) == 0.0f && ws.frames < landFrames))
		return;
	give ();
	const float age = p->handthrowage;
	// (wpnstate3: let go of from a perfectly still hand, as the mock holds it. Written for this call only: the move
	// rewrites it every frame)
	p.set (&qfields::handvel, glm::vec3 (0.0f));
	qc::DropWeaponInHand (game::self (), p, handMain, wid (), 0.0f);
	const int g = lyingGun ();
	const float off = g ? qbi::vlen (E (g)->origin - p->handpos) : -1.0f;
	Con_Printf ("wpnstate: %s let go of (its throw estimate %.2f s old): %.1f units from the hand\n", gunName (), age, off);
	say ("let go of from a still hand (not thrown): it starts at the hand, at rest",
	     g && off < dropNear && qbi::vlen (E (g)->velocity) < 1.0f);
	ws.frames = 0;
	ws.step = Step::Land;
}

int lyingGun ()
{
	QCPP_VM ();
	for (int e = bi::nextent (G->world).ofs (); e; e = bi::nextent (Ent (e)).ofs ())
	{
		if (E (e)->weaponinst.ofs () == ws.rec && !ZA_STRCMP (E (e)->classname.c_str (), "thrown_weapon"))
			return e;
	}
	return 0;
}

void landFrame ()
{
	QCPP_VM ();
	const int g = lyingGun ();
	const Ent p (ws.player);
	// (wpnstate3: a gun carried off its grip hangs muzzle down from the hand; let go of, its bayonet falls point first
	// faster than vr_embed's least speed and sticks in the floor (QC AXESTICK_LEVEL), the gun standing on it. Not the
	// player's colliders: test 41's "~19 units up" of wpnstate2. Either way it is at rest on the floor.)
	const bool inFloor = g && E (g)->vr_stick_kind == stickLevel && E (g)->origin.z < p->absmin.z + standsOnBlade;
	const bool still = g && qbi::vlen (E (g)->velocity) < 1.0f && (E (g)->origin.z < p->absmin.z + 12.0f || inFloor);
	if (!still && ws.frames < landFrames)
		return;
	Con_Printf ("wpnstate: %s let go of: at rest %d, %.1f units over the feet, %s\n",
	            gunName (),
	            still ? 1 : 0,
	            g ? E (g)->origin.z - p->absmin.z : 0.0f,
	            inFloor ? "stuck point first in the floor by its blade" : "lying");
	say ("let go of, it comes to rest on the floor (lying, or stuck in it point first)", still);
	if (!still)
	{
		Con_Printf (
		    "wpnstate: %s let go of: %s, speed %.1f, %.1f units over the feet (the hand %.1f), %.1f units "
		    "from the body's middle\n",
		    gunName (),
		    g ? "lying" : "not found",
		    g ? qbi::vlen (E (g)->velocity) : 0.0f,
		    g ? E (g)->origin.z - p->absmin.z : 0.0f,
		    p->handpos.z - p->absmin.z,
		    g ? qbi::vlen (glm::vec3 (E (g)->origin.x - p->origin.x, E (g)->origin.y - p->origin.y, 0.0f)) : 0.0f);
		if (g)
			Con_Printf ("wpnstate: %s let go of: stuck kind %g (by %d), movetype %g, its pitch %.0f\n",
			            gunName (),
			            E (g)->vr_stick_kind,
			            E (g)->vr_stick_by.ofs (),
			            E (g)->movetype,
			            E (g)->angles.x);
		// (what holds it up: its contacts, vr_physics_list's)
		Cbuf_AddText ("vr_debug_box3d 1\nvr_physics_list thrown_weapon\nvr_debug_box3d 0\n");
		startCase (ws.index + 1);
		return;
	}
	ws.lying = g;
	// (the mock's arm is short: the player stepped up to it, as propbayonet's)
	const float yaw = p->angles.y * 0.0174532924f;
	const glm::vec3 to (E (g)->origin.x - qbi::cos (yaw) * 24.0f, E (g)->origin.y - qbi::sin (yaw) * 24.0f, p->origin.z);
	bi::setorigin (p, to);
	ws.frames = 0;
	ws.step = Step::Reach;
}

void reachFrame ()
{
	if (ws.frames == 1 || ws.frames == 7 || ws.frames == 13 || ws.frames == 19)
	{
		char cmd[96];
		// (wpnstate3: its fraction from the end behind to its muzzle or point however it lies: dropped from a still hand,
		// it lies another way round than set down, and weaponpalm's ends are whichever its drawn points find first)
		q_snprintf (cmd, sizeof (cmd), "vr_mock_hand_to main weaponpalmfwd %g\n", cases[ws.index].at);
		Cbuf_AddText (cmd);
		return;
	}
	if (ws.frames == 24)
	{
		Cbuf_AddText ("vr_test_handcontact 1 1\n+grabmain\n");
		ws.frames = 0;
		ws.step = Step::Take;
	}
}

// The sword carried off its grip: which end leads a blow by the hand's way (VR_Melee_ThrustsPointFirst, VR_Melee_FreeLine):
// driven along its blade point first, its point; across it or pommel first, not (the hand's velocity set for the calls
// only, put back after).
void pointFirstChecks ()
{
	QCPP_VM ();
	const Ent p (ws.player);
	const glm::vec3 vel0 = p->handvel;
	p.set (&qfields::handvel, glm::vec3 (0.0f));
	qc::VR_Melee_Line (p, handMain, qc::VR_Melee_Thing (p, handMain));
	const float hs = G->vr_mline_hs;
	const glm::vec3 along = G->vr_mline_tip != 0.0f ? G->vr_mline_far - G->vr_mline_near : G->vr_mline_near - G->vr_mline_far;
	const glm::vec3 a = qbi::normalize (along);
	const glm::vec3 across = qbi::normalize (glm::vec3 (-a.y, a.x, 0.0f));
	p.set (&qfields::handvel, a * thrustCheck);
	const float point = qc::VR_Melee_ThrustsPointFirst (p, handMain, along);
	p.set (&qfields::handvel, across * thrustCheck);
	const float swung = qc::VR_Melee_ThrustsPointFirst (p, handMain, along);
	p.set (&qfields::handvel, a * -thrustCheck);
	const float pommel = qc::VR_Melee_ThrustsPointFirst (p, handMain, along);
	p.set (&qfields::handvel, vel0);
	Con_Printf ("wpnstate: the sword held %.2f of the way to its point: point first %g, swung across %g, pommel first %g\n",
	            hs,
	            point,
	            swung,
	            pommel);
	say ("a thrust along its blade, point first, strikes with its point", point != 0.0f);
	say ("swung across it or pommel first, its point does not lead", swung == 0.0f && pommel == 0.0f);
}

void takeFrame ()
{
	QCPP_VM ();
	const Ent p (ws.player);
	const bool taken = p->weapon == wid () && qc::VRGetEntWeaponInst (p, handMain).ofs () == ws.rec;
	if (!taken && ws.frames < takeFrames)
		return;
	const int flags = (int)p->weaponflags;
	Con_Printf ("wpnstate: %s taken at %.2f: weapon %g, flags %d, the hand %.1f units from it\n",
	            gunName (),
	            cases[ws.index].at,
	            p->weapon,
	            flags,
	            ws.lying && !Ent (ws.lying).ed ()->free ? qbi::vlen (p->handpos - E (ws.lying)->origin) : -1.0f);
	say ("taken off the floor by a point along it, carried there (not by its grip)",
	     taken && (flags & foregripCarried) != 0);
	Cbuf_AddText ("vr_test_handcontact 1 0\n");
	if (!taken || !(flags & foregripCarried))
	{
		startCase (ws.index + 1);
		return;
	}
	if (wid () == widSword)
		pointFirstChecks ();
	qc::VR_ET_To (0.0f);
	ws.step = Step::Stab;
}

void stabFrame ()
{
	QCPP_VM ();
	const Ent p (ws.player);
	const float was = G->vr_et_s;
	const float done = qc::VR_EH_Blow (wid (), stabSpeed, 0.0f, 0.0f, G->time - G->vr_et_t0);
	if (was == 0.0f && G->vr_et_m != G->world)
		G->vr_et_m.set (&qfields::health, gruntHealth);
	if (was == 1.0f && G->vr_et_s == 2.0f && !offGrip ())
		give (); // (VR_EH_Give's weapon, a gun's bayonet on)
	if (was == 2.0f && G->vr_et_s == 3.0f)
	{
		ws.clip0 = qc::VRGetEntWeaponClip (p, handMain);
		if (offGrip ())
		{
			// (the run-up from where the hand holds it: propbayonet's)
			const Ent b (qc::VR_Blow (game::self (), handMain));
			const glm::vec3 chest = qc::VR_EH_Target (G->vr_et_m);
			G->vr_eh_end = chest - (b->mh_far - p->handpos) + G->vr_eh_fw * stabReach;
			G->vr_eh_start = G->vr_eh_end - G->vr_eh_fw * stabRun;
			char cmd[128];
			q_snprintf (cmd,
			            sizeof (cmd),
			            "vr_mock_hand_glide 0\nvr_mock_hand_to main %g %g %g\n",
			            G->vr_eh_start.x,
			            G->vr_eh_start.y,
			            G->vr_eh_start.z);
			Cbuf_AddText (cmd);
		}
	}
	if (done == 0.0f)
		return;
	const game::Ent w = qc::VR_EH_Blade (game::self ());
	say ("stabbed in, it sticks and the hand holds it", w.ofs () != 0);
	if (!w)
	{
		startCase (ws.index + 1);
		return;
	}
	ws.held = w.ofs ();
	const Ent stuck (w);
	Con_Printf ("wpnstate: %s %s stuck: its record %d (the hand's %d), clip %g (the hand's %g)\n",
	            gunName (),
	            caseName (),
	            stuck->weaponinst.ofs (),
	            ws.rec,
	            ws.rec ? Ent (ws.rec)->wi_clip : -1.0f,
	            ws.clip0);
	say ("stuck: the gun in the body carries the hand's own record (one state, not a copy)",
	     ws.rec == 0 || stuck->weaponinst.ofs () == ws.rec);
	const bool marked = ((int)stuck->vr_hold_offgrip & mainBit) != 0;
	say (offGrip () ? "stuck: marked held off its grip" : "stuck: held by its grip", marked == offGrip ());
	if (G->vr_et_m != G->world && G->vr_et_m->health > 0.0f)
		G->vr_et_m.set (&qfields::health, gruntHealth);
	ws.frames = 0;
	ws.step = Step::Drawn;
}

void drawnFrame ()
{
	QCPP_VM ();
	if (ws.frames < drawnFrames)
		return;
	const Ent p (ws.player);
	const glm::vec3 pin = bi::weapondrawnpose (p, handMain, 63.0f);
	// (the server's own, derived at its frame's end: VR_Embed_Derive)
	const bool handleBit = ((int)p->vr_embed_handle & mainBit) != 0;
	say (offGrip () ? "stuck: the server's hold is not by its handle (vr_embed_handle)"
	                : "stuck: the server's hold is by its handle (vr_embed_handle)",
	     handleBit != offGrip ());
	Con_Printf ("wpnstate: %s %s: the view's hold on it: on %g, by its handle %g, spot %g\n",
	            gunName (),
	            caseName (),
	            pin.x,
	            pin.y,
	            pin.z);
	if (offGrip ())
		say ("drawn on it where it held it (not by its handle, not moved to a grip hotspot)",
		     pin.x == 1.0f && pin.y == 0.0f && pin.z == -1.0f);
	else
		say ("drawn on it by its handle", pin.x == 1.0f && pin.y == 1.0f);
	ws.frames = 0;
	if ((wid () == widRevolver || wid () == widNailgun) && !offGrip ())
	{
		Cbuf_AddText ("vr_mock_button main secondary 1\n");
		ws.presses = 1;
		ws.wflags0 = (int)Ent (ws.held)->weaponflags;
		ws.step = Step::Press;
		return;
	}
	Cbuf_AddText ("-grabmain\n");
	ws.step = Step::LetGo;
}

// the nailgun stuck by its bayonet, held by its grip: the eject button takes its magazine out (its flags' QVR_WPNFLAG_NOMAG)
// as in the hand (vr_reload.cpp VR_Reload_HandFrame's bracket)
void magSettleFrame ()
{
	QCPP_VM ();
	const Ent w (ws.held);
	const int flags = w && !w.ed ()->free ? (int)w->weaponflags : ws.wflags0;
	if (flags == ws.wflags0 && ws.frames < swingFrames)
		return;
	Con_Printf ("wpnstate: the stuck nailgun's eject: its flags %d (were %d), its clip %g\n",
	            flags,
	            ws.wflags0,
	            ws.rec ? Ent (ws.rec)->wi_clip : -1.0f);
	say ("stuck: the eject button takes its magazine out (as in the hand)", (flags & ~ws.wflags0) == noMag);
	if (ws.rec)
		ws.clip0 = Ent (ws.rec)->wi_clip;
	Cbuf_AddText ("-grabmain\n");
	ws.frames = 0;
	ws.step = Step::LetGo;
}

void pressFrame ()
{
	if (ws.frames < pressFrames)
		return;
	Cbuf_AddText ("vr_mock_button main secondary 0\n");
	ws.frames = 0;
	ws.step = Step::Settle;
}

void settleFrame ()
{
	QCPP_VM ();
	if (wid () == widNailgun)
	{
		magSettleFrame ();
		return;
	}
	const Ent rec (ws.rec);
	if (ws.frames < drawnFrames || (ws.presses == 1 && !(rec && rec->wi_rv_open != 0.0f) && ws.frames < swingFrames))
		return;
	if (ws.presses == 1)
	{
		say ("stuck: the eject button swings its cylinder out", rec && rec->wi_rv_open != 0.0f);
		Cbuf_AddText ("vr_mock_button main secondary 1\n");
		ws.presses = 2;
		ws.frames = 0;
		ws.step = Step::Press;
		return;
	}
	Con_Printf ("wpnstate: the stuck revolver after its second press: chambers %g, open %g\n", rec->wi_rv, rec->wi_rv_open);
	say ("stuck: the second press ejects its shells, the cylinder still out", rec->wi_rv == 0.0f && rec->wi_rv_open != 0.0f);
	ws.frames = 0;
	ws.step = Step::Load;
}

void loadFrame ()
{
	QCPP_VM ();
	const Ent p (ws.player);
	const Ent w (ws.held);
	const Ent rec (ws.rec);
	const float near = qbi::vlen (p->loadportpos - w->origin);
	Con_Printf ("wpnstate: the stuck revolver's loading port: %.1f units from it\n", near);
	say ("stuck: the view gives the hand the stuck gun's loading port", near < 16.0f);
	const float aid = qc::WeaponIdToAmmoId (widRevolver, 0.0f);
	const Ent r (qc::VR_Reload_MakeRound (0.0f, aid, 1.0f, p->offhandpos, p->offhandrot));
	bi::setorigin (r, r->origin + p->loadportpos - qc::VR_Reload_RoundRef (r));
	r.set (&qfields::vr_ammo_fresh, 0.0f);
	const float wasRv = rec->wi_rv;
	const float gone = qc::VR_Reload_HeldFrame (handOff, r);
	Con_Printf ("wpnstate: a shell held at the stuck revolver's port: taken %g, chambers %g (were %g), clip %g\n",
	            gone,
	            rec->wi_rv,
	            wasRv,
	            rec->wi_clip);
	say ("stuck, swung out: a shell brought to its port goes into an empty chamber", gone != 0.0f && rec->wi_rv != wasRv);
	if (!r.ed ()->free)
		game::bi::remove (r);
	ws.clip0 = rec->wi_clip;
	Cbuf_AddText ("-grabmain\n");
	ws.frames = 0;
	ws.step = Step::LetGo;
}

void letGoFrame ()
{
	QCPP_VM ();
	const bool off = qc::VR_EH_Blade (game::self ()).ofs () == 0;
	const Ent w (ws.held);
	const Ent rec (ws.rec);
	const bool rv = wid () == widRevolver && !offGrip ();
	glm::vec3 drawn (0.0f);
	if (rv && w && !w.ed ()->free)
	{
		drawn = bi::weapondrawnpose (w, 0.0f, 62.0f);
	}
	if ((!off || ws.frames < drawnFrames || (rv && drawn.x < swungOut && ws.frames < swingFrames)) &&
	    ws.frames < letGoFrames + swingFrames)
		return;
	say ("the grip let go: the hand is off it", off);
	if (w && !w.ed ()->free)
	{
		say ("let go: still the same record, its clip as it was",
		     ws.rec == 0 || (w->weaponinst.ofs () == ws.rec && (!rec || rec->wi_clip == ws.clip0 || ws.clip0 == 0.0f)));
		if (rv)
		{
			Con_Printf ("wpnstate: the revolver let go where it is stuck: open %g, drawn swing %.0f, %g shells drawn\n",
			            rec->wi_rv_open,
			            drawn.x,
			            drawn.y);
			say ("let go: its cylinder stays out (its record)", rec->wi_rv_open != 0.0f);
			say ("let go: drawn swung out where it is stuck, its shell in", drawn.x >= swungOut && drawn.y == 1.0f);
		}
	}
	startCase (ws.index + 1);
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("wpnstate"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	ws.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (ws.player);
	ws.flat0 = p->vr_flatscreen;
	ws.flags0 = p->flags;
	ws.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	ws.push0 = Cvar_VariableValue ("vr_melee_push");
	ws.embed0 = Cvar_VariableValue ("vr_embed");
	p.set (&qfields::vr_flatscreen, 0.0f);
	p.set (&qfields::flags, (float)((int)ws.flags0 | flGodNotarget));
	Cvar_Set ("vr_embed", "1");
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	Cbuf_AddText ("vr_mock_hand_to_absolute 1\n");
	G->vr_eh_home = p->origin;
	G->vr_eh_givecmd = Str ();
	G->vr_eh_flags = 0.0f;
	G->vr_ee_target = G->world;
	G->vr_eh_ahead = 0.0f;
	G->vr_eh_down = 0.0f;
	G->vr_eh_along = 0.0f;
	G->vr_et_m = G->world;
	startCase (0);
}

//
// stuckaway -- vr_systems_test 103 (player11: a player's three reports on beta 11, items 2 and 3; map
// vrtesthall, setpos 0 300 25 0 90 0): a weapon stuck in a grunt, held by its hand (the main, the off, both, or a pair,
// one in each), and every way it, its holder or the body can go meanwhile:
//   held      bound to its magnetic holster, held in the body far past the return time: it stays there in the hand; let go
//             of, the holster calls it: out of the body, home once, both hands free, the body left where it lies
//   called    the same, the holster's call (its button) given the moment it is let go of
//   level     home as "called", then a level change: one weapon arrives (the reported duplicate)
//   removed   the stuck weapon's entity removed under the hand (a deathmatch timeout's SUB_Remove): the hand is free
//   timeout   deathmatch: a held stuck weapon outlives the thrown weapons' timeout
//   teleport  the holder through a teleporter: the weapon in the hand that held it
//   change    a level change with it held in the body; the same with a gib skewered on the blade held
//   save      saved and loaded held in the body
//   restart   the map restarted
//   death     its holder dies: it stays in the body, no hand holds it
//   gate      backwards through a real see-through teleporter (map vrteleporters, setpos a few units before one, facing
//             away from it): not run by itself, only asked for (scratch1 26)
// After each: the weapon there once (hands, holsters and props counted), in the hands that held it (or home), no hand
// busy, no hold left on the body, and the body does not come along when the player moves.
// Its state (ws.away) is kept over the level changes; it ends on
// its verdict line "stuckaway: N passed, M failed"; a case's give-up after giveUp frames is a FAIL "timed out". Its
// `scratch1`: the first case to run, `scratch2`: how many (0: all). A test file: built only with the tests (QVR_TESTS).
namespace stuckaway
{
constexpr int giveUp = 72 * 25; // frames a case may take
constexpr float stabSpeed = 6.0f; // m/s: the mock hand's stab (embedghost's)
constexpr float handMain = 1.0f, handOff = 0.0f; // QC cVR_MainHand, cVR_OffHand
constexpr int bitMain = 2, bitOff = 1; // VR_Embed_Bit
constexpr float attBayonet = 1.0f; // QC VR_ATT_BAYONET
constexpr float widShotgun = 4.0f, widSword = 13.0f;
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float gruntHealth = 1000.0f; // stabbed, never killed by it
constexpr int holsterSlots = 6;
constexpr float boundSlot = 3.0f; // the right hip's holster
constexpr float stabFrom = 54.0f; // units from the grunt to you (VR_EH_Blow's)
constexpr glm::vec3 mapGun {-384.0f, 456.0f, 24.0f}; // vrtesthall's own shotgun (make_vrtesthall_map.py), a prop at times
constexpr float mapGunNear = 100.0f; // units it may fall from there
constexpr int mostTries = 5; // set-ups a case may take (a mock stab may miss, a hand pull its blade out again)
constexpr int settleFrames = 40; // frames after a stab: the blade at its depth
constexpr int heldFrames = 72 * 7; // held in the body so long: past vr_magholster_return_time (3), _land_time (1) and the flight
constexpr int homeFrames = 72 * 7; // frames the holster may take to have it home once let go of
constexpr int arriveFrames = 20; // frames after a level change or a load before the check
constexpr float stepAway = 150.0f; // units the player is moved for the body's check
constexpr float bodyStays = 40.0f; // units the body may shift meanwhile (it settles)

enum class Way
{
	Held,
	Called,
	Level,
	Removed,
	Timeout,
	Teleport,
	Portal, // to a place near by
	Change,
	Save,
	Restart,
	Death,
	Gate, // a see-through teleporter of the map's
};
enum class Hands
{
	Main,
	Off,
	Both,
	Pair, // two weapons, one in each hand
};
struct Case
{
	Way way;
	Hands hands;
	float wid;
	bool gib; // a gib skewered on the main hand's blade (the weapon held, not stuck)
};
constexpr Case cases[] {
    // (the pairs first: their second stab is aimed by the view's own facing, which a teleport turns)
    {Way::Save, Hands::Pair, widShotgun, false},     {Way::Change, Hands::Pair, widShotgun, false},
    {Way::Teleport, Hands::Pair, widShotgun, false}, {Way::Held, Hands::Main, widShotgun, false},
    {Way::Held, Hands::Off, widShotgun, false},      {Way::Held, Hands::Both, widShotgun, false},
    {Way::Called, Hands::Main, widShotgun, false},   {Way::Called, Hands::Main, widSword, false},
    {Way::Removed, Hands::Main, widShotgun, false},  {Way::Removed, Hands::Both, widShotgun, false},
    {Way::Timeout, Hands::Main, widShotgun, false},  {Way::Teleport, Hands::Main, widShotgun, false},
    {Way::Teleport, Hands::Off, widShotgun, false},  {Way::Teleport, Hands::Both, widShotgun, false},
    {Way::Death, Hands::Main, widShotgun, false},    {Way::Level, Hands::Main, widShotgun, false},
    {Way::Change, Hands::Main, widShotgun, false},   {Way::Change, Hands::Off, widShotgun, false},
    {Way::Change, Hands::Both, widShotgun, false},   {Way::Change, Hands::Main, widSword, false},
    {Way::Change, Hands::Main, widSword, true},      {Way::Save, Hands::Main, widShotgun, false},
    {Way::Save, Hands::Off, widShotgun, false},      {Way::Restart, Hands::Main, widShotgun, false},
    {Way::Portal, Hands::Main, widShotgun, false},   {Way::Portal, Hands::Both, widShotgun, false},
    {Way::Gate, Hands::Main, widShotgun, false},     {Way::Gate, Hands::Both, widShotgun, false},
};
constexpr int gateCases = 2; // the last ones: on their own map
constexpr float gateWalk = 300.0f; // units a second, backwards into it
constexpr float gateFar = 100.0f; // units gone in a frame: through it
constexpr int caseCount = static_cast<int> (sizeof (cases) / sizeof (cases[0]));
constexpr const char*
    wayNames[] {"held", "called", "level", "removed", "timeout", "teleport", "portal", "change", "save", "restart", "death", "gate"};
constexpr const char* handNames[] {"the main hand", "the off hand", "both hands", "a pair"};


const Case& now ()
{
	return cases[ws.away.index];
}

// the test's counters as this run left them, whatever map or save was loaded meanwhile
void counters ()
{
	QCPP_VM ();
	if (!G->vr_test_tag.c_str ()[0])
		qc::VR_Test_BeginFlags (Str::engine ("stuckaway"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	G->vr_test_pass = ws.away.passed;
	G->vr_test_fail = ws.away.failed;
}

void say (const char* what, bool ok)
{
	QCPP_VM ();
	char line[256];
	q_snprintf (line,
	            sizeof (line),
	            "%s, %s%s%s: %s",
	            wayNames[static_cast<int> (now ().way)],
	            handNames[static_cast<int> (now ().hands)],
	            now ().wid == widSword ? ", the sword" : "",
	            now ().gib ? ", a gib on it" : "",
	            what);
	counters ();
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (line));
	ws.away.passed = G->vr_test_pass;
	ws.away.failed = G->vr_test_fail;
}

void to (Step s)
{
	ws.away.step = s;
	ws.away.frames = 0;
	ws.away.over = false;
}

float kindOf (float hand)
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	return hand == handOff ? p->vr_hold_kind_off : p->vr_hold_kind_main;
}

// (G->IID_WETSUIT_: VR_HOLD_EMBED's number)
bool magnetic ()
{
	const Way w = now ().way;
	return w == Way::Held || w == Way::Called || w == Way::Level;
}

// the hands that shall hold it (VR_Embed_Bit's)
int handBits ()
{
	const Hands h = now ().hands;
	return h == Hands::Main ? bitMain : h == Hands::Off ? bitOff : bitMain | bitOff;
}

// every weapon of the case's kind: in the hands, the holsters, and lying or stuck about
struct Count
{
	int hands = 0, holsters = 0, props = 0, stuck = 0;
	bool main = false, off = false;
	int all () const
	{
		return hands + holsters + props;
	}
};
Count count ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	Count c;
	c.main = p->weapon == now ().wid;
	c.off = p->weapon2 == now ().wid;
	c.hands = c.main + c.off;
	for (int s = 0; s < holsterSlots; ++s)
		c.holsters += qc::getHolsterWeapon (p, qc::VR_FlatHolster_Hotspot (static_cast<float> (s))) == now ().wid;
	for (int e = bi::nextent (G->world).ofs (); e; e = bi::nextent (Ent (e)).ofs ())
	{
		if (ZA_STRCMP (E (e)->classname.c_str (), "thrown_weapon") != 0 || E (e)->weapon != now ().wid)
			continue;
		const glm::vec3 at = E (e)->origin;
		if (qbi::vlen (at - mapGun) < mapGunNear)
			continue;
		if (qc::VR_AxeStick_IsStuck (Ent (e)) == 0.0f)
			Con_Printf ("stuckaway: case %d: one lies at %.0f %.0f %.0f\n", ws.away.index, at.x, at.y, at.z);
		++c.props;
		c.stuck += qc::VR_AxeStick_IsStuck (Ent (e)) != 0.0f;
	}
	return c;
}

void removeProps ()
{
	QCPP_VM ();
	for (int e = bi::nextent (G->world).ofs (); e;)
	{
		const int next = bi::nextent (Ent (e)).ofs ();
		if (!ZA_STRCMP (E (e)->classname.c_str (), "thrown_weapon") || E (e)->vr_gib != 0.0f)
		{
			qc::VR_Embed_DropHands (Ent (e), Str::engine ("test"));
			bi::remove (Ent (e));
		}
		e = next;
	}
}

// the weapon in the main hand, a gun with its bayonet on; bound to its holster for the holster's cases
void give ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	qc::VR_EH_Give (p, now ().wid, 0.0f);
	const Ent rec (qc::WeaponInst_Ensure (p, qc::VRGetEntWeaponInst (p, handMain), now ().wid, 0.0f));
	qc::VRSetEntWeaponInst (p, handMain, rec);
	if (now ().wid == widShotgun)
	{
		rec.set (&qfields::wi_attach, attBayonet);
		p.set (&qfields::weaponmodel, qc::VR_Attach_HandModel (p, handMain));
	}
	qc::W_SetCurrentAmmoFor (p, handMain);
	if (magnetic ())
	{
		ws.away.uid = rec->wi_uid;
		qc::VR_MagHolster_SetBound (p, boundSlot, ws.away.uid);
	}
}

void emptyAll ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	qc::VRSetHandEmpty (p, handMain);
	qc::VRSetHandEmpty (p, handOff);
	for (int s = 0; s < holsterSlots; ++s)
	{
		qc::VR_FlatHolster_Set (p, qc::VR_FlatHolster_Hotspot (static_cast<float> (s)), 0.0f, 0.0f, qc::WeaponInst_New (0.0f));
		qc::VR_MagHolster_SetBound (p, static_cast<float> (s), 0.0f);
	}
	p.set (&qfields::vr_mag_flying, 0.0f);
	qc::W_SetCurrentAmmo (p);
}

void verdict ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	removeProps ();
	Cbuf_AddText ("-grabmain\n-graboff\nvr_mock_hand_to_absolute 0\nvr_mock_hand main\nvr_mock_hand off\n");
	Cvar_Set ("vr_hit_stagger", "1");
	Cvar_Set ("vr_melee_push", "1");
	p.set (&qfields::flags, (float)((int)p->flags & ~flGodNotarget));
	G->vr_eh_givecmd = Str ();
	G->vr_ee_target = G->world;
	counters ();
	ws.away = Test {};
	qc::VR_Test_Verdict ();
}

// the case's start, on whatever map the last one ended
void setUp ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	removeProps ();
	if (G->vr_et_m != G->world && !G->vr_et_m.ed ()->free && !ws.away.changed)
		bi::remove (G->vr_et_m);
	emptyAll ();
	ws.away.second = ws.away.changed = false;
	ws.away.stuck[0] = ws.away.stuck[1] = ws.away.grunt = 0;
	ws.away.uid = 0.0f;
	ws.away.caseFrames = 0;
	p.set (&qfields::vr_flatscreen, 0.0f);
	p.set (&qfields::flags, (float)((int)p->flags | flGodNotarget));
	p.set (&qfields::health, 100.0f);
	p.set (&qfields::ammo_shells, 100.0f);
	p.set (&qfields::angles, glm::vec3 (0.0f, now ().way == Way::Gate ? 270.0f : 90.0f, 0.0f)); // (a gate: behind you)
	p.set (&qfields::fixangle, 1.0f);
	bi::setorigin (p, ws.away.home);
	G->vr_eh_home = ws.away.home;
	G->vr_eh_givecmd = Str::engine ("echo stuckaway: the weapon in the hand\n"); // (VR_EH_Blow gives nothing: give ())
	G->vr_eh_flags = 0.0f;
	G->vr_ee_target = G->world;
	G->vr_eh_ahead = G->vr_eh_down = G->vr_eh_along = G->vr_eh_part = 0.0f;
	G->vr_et_m = G->world;
	Cvar_Set ("vr_embed", "1");
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	Cbuf_AddText ("-grabmain\n-graboff\nvr_mock_hand main\nvr_mock_hand off\nvr_mock_hand_to_absolute 1\n");
	qc::VR_ET_To (0.0f);
	Con_Printf ("stuckaway: case %d: %s, %s\n",
	            ws.away.index,
	            wayNames[static_cast<int> (now ().way)],
	            handNames[static_cast<int> (now ().hands)]);
	to (Step::Stab);
}

void nextCase ()
{
	ws.away.tries = 0;
	if (++ws.away.index >= ws.away.last)
	{
		--ws.away.index;
		verdict ();
		return;
	}
	setUp ();
}

// a set-up that did not come out as the case wants: made again
bool again ()
{
	if (++ws.away.tries >= mostTries)
		return false;
	setUp ();
	return true;
}

// the off hand brought to the main hand's place and closed there
void offToMain ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	char cmd[128];
	q_snprintf (cmd,
	            sizeof (cmd),
	            "vr_mock_hand_glide 0\nvr_mock_hand_to off %g %g %g\n+graboff\n",
	            p->handpos.x,
	            p->handpos.y,
	            p->handpos.z);
	Cbuf_AddText (cmd);
}

void stabFrame ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	const float was = G->vr_et_s;
	const float done = qc::VR_EH_Blow (now ().wid, stabSpeed, 0.0f, 0.0f, G->time - G->vr_et_t0);
	if (was == 0.0f && G->vr_et_m != G->world)
	{
		G->vr_et_m.set (&qfields::health, gruntHealth);
		ws.away.grunt = G->vr_et_m.ofs ();
	}
	if (was == 1.0f && G->vr_et_s == 2.0f)
		give ();
	if (done == 0.0f)
		return;
	const Ent w = qc::VR_EH_Blade (p);
	if (!w)
	{
		if (again ())
			return;
		say ("stabbed in, it sticks and the hand holds it", false);
		nextCase ();
		return;
	}
	ws.away.stuck[1] = w.ofs ();
	if (now ().hands != Hands::Main)
		offToMain ();
	to (Step::Settle);
}

void leave ();

void settleFrame ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	const Ent w (ws.away.stuck[1]);
	const Hands h = now ().hands;
	if (ws.away.frames == settleFrames / 2 && h != Hands::Main && !ws.away.second)
	{
		qc::VR_Embed_TakeHand (w, p, handOff);
		if (h == Hands::Off || h == Hands::Pair)
			qc::VR_Embed_DropHand (w, handMain, Str::engine ("the test: the off hand's now"));
	}
	if (ws.away.frames < settleFrames)
		return;
	if (h == Hands::Pair && !ws.away.second)
	{
		// (the off hand has the first one stuck: the second into the same grunt by the main hand)
		ws.away.second = true;
		ws.away.stuck[0] = ws.away.stuck[1];
		G->vr_ee_target = Ent (ws.away.grunt);
		// (the grunt has shifted on the first blade: you stand as far from him as at the first)
		const glm::vec3 at = G->vr_ee_target->origin;
		glm::vec3 way = at - p->origin;
		way.z = 0.0f;
		const glm::vec3 beside = at - qbi::normalize (way) * stabFrom;
		G->vr_eh_home = glm::vec3 (beside.x, beside.y, ws.away.home.z);
		G->vr_eh_part = 1.0f; // (its head: the first is in the way at its chest)
		Cbuf_AddText ("-grabmain\nvr_mock_hand main\n");
		qc::VR_ET_To (0.0f);
		to (Step::Stab);
		return;
	}
	const bool main = kindOf (handMain) == G->IID_WETSUIT_, off = kindOf (handOff) == G->IID_WETSUIT_;
	const int bits = handBits ();
	const bool set = main == ((bits & bitMain) != 0) && off == ((bits & bitOff) != 0);
	if (!set && again ())
		return;
	say ("set up: stuck in him, held so", set);
	if (now ().hands == Hands::Off)
	{
		ws.away.stuck[0] = ws.away.stuck[1];
		Cbuf_AddText ("-grabmain\nvr_mock_hand main\n");
	}
	leave ();
}

// what the case does with it held in him
void leave ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	const Ent w (ws.away.stuck[now ().hands == Hands::Off ? 0 : 1]);
	switch (now ().way)
	{
		case Way::Held:
			to (Step::Hold);
			return;
		case Way::Called:
		case Way::Level:
			// (called while the hand still holds it, then let go of)
			Cbuf_AddText ("vr_magholster_return\n");
			to (Step::Hold);
			ws.away.frames = heldFrames - 36;
			return;
		case Way::Removed:
			bi::remove (w);
			to (Step::Arrive);
			return;
		case Way::Timeout:
			qc::SetThrownWeaponTimeout (w, G->time + 0.5f);
			G->deathmatch = 1.0f;
			to (Step::Arrive);
			return;
		case Way::Teleport:
			bi::makevectors (glm::vec3 (0.0f, p->angles.y, 0.0f));
			qc::VR_EE_Teleport (p, G->v_forward * -250.0f);
			// (the exit faces +x: thrown out that way, whatever the hands' weapons turned meanwhile)
			say ("the teleporter throws you out the way it faces", p->velocity.x > 299.0f && p->velocity.y == 0.0f);
			to (Step::Arrive);
			return;
		case Way::Portal:
		{
			// (what the engine calls as you go through one: portalCrossed, 20 units on from the body)
			const glm::vec3 from = p->origin;
			bi::makevectors (glm::vec3 (0.0f, p->angles.y, 0.0f));
			bi::setorigin (p, from - G->v_forward * 20.0f);
			qc::VR_Carry_Teleported (p, from);
			to (Step::Arrive);
			return;
		}
		case Way::Gate:
			ws.away.body = p->origin;
			to (Step::Walk);
			return;
		case Way::Change:
			if (now ().gib)
			{
				// (out into the hand; then a gib on the blade)
				qc::VR_Embed_Free (w, Str::engine ("the test: pulled out"));
				G->self = p;
				const Ent g = bi::spawn ();
				g.set (&qfields::classname, Str::engine ("gib"));
				bi::setmodel (g, Str::engine ("progs/gib1.mdl"));
				bi::setorigin (g, p->handpos);
				g.set (&qfields::vr_gib, 1.0f);
				qc::VR_Skewer_Take (g, p, handMain);
			}
			Cbuf_AddText ("changelevel vrtesthall\n");
			to (Step::Loading);
			return;
		case Way::Save:
			Cbuf_AddText ("save stuckaway_test\n");
			to (Step::Loading);
			return;
		case Way::Restart:
			Cbuf_AddText ("restart\n");
			to (Step::Loading);
			return;
		case Way::Death:
			p.set (&qfields::flags, (float)((int)p->flags & ~64));
			p.set (&qfields::health, -1.0f);
			to (Step::Arrive);
			return;
	}
}

// what must be so after any of them
void checkLeft (int want, bool inHands)
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	const Count c = count ();
	const Ent m (ws.away.grunt);
	Con_Printf (
	    "stuckaway: case %d: %d in the hands (main %d, off %d), %d in holsters, %d props (%d stuck); the hands' kinds "
	    "%g %g\n",
	    ws.away.index,
	    c.hands,
	    c.main,
	    c.off,
	    c.holsters,
	    c.props,
	    c.stuck,
	    kindOf (handOff),
	    kindOf (handMain));
	say (want == 1   ? "the weapon is there once"
	     : want == 0 ? "the weapon is gone"
	                 : "both weapons are there once",
	     c.all () == want);
	if (inHands)
	{
		const int bits = handBits ();
		const bool main = now ().hands == Hands::Both ? c.main || c.off : c.main == ((bits & bitMain) != 0);
		const bool off = now ().hands == Hands::Both ? true : c.off == ((bits & bitOff) != 0);
		say ("in the hand that held it", main && off && c.stuck == 0);
	}
	say ("no hand is left busy",
	     kindOf (handMain) != G->IID_WETSUIT_ && kindOf (handOff) != G->IID_WETSUIT_ &&
	         (c.main || qc::VR_Hand_Free (p, handMain, 0.0f) != 0.0f) &&
	         (c.off || qc::VR_Hand_Free (p, handOff, 0.0f) != 0.0f));
	if (ws.away.grunt && !ws.away.changed && !m.ed ()->free)
	{
		// (-1: no such hold)
		say ("no hold is left on the body",
		     qc::ragdolltug (m, p, handMain, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f &&
		         qc::ragdolltug (m, p, handOff, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f);
	}
}

void holdFrame ()
{
	QCPP_VM ();
	if (G->vr_et_m != G->world && G->vr_et_m->health > 0.0f)
		G->vr_et_m.set (&qfields::health, gruntHealth);
	if (ws.away.frames == 30 && now ().way == Way::Held)
	{
		// (killed on the blade: the reported ragdoll. The hold goes on in the corpse.)
		const Ent m (ws.away.grunt);
		const Ent p (ws.away.player);
		m.set (&qfields::health, 1.0f);
		qc::T_Damage (m, p, p, 5.0f);
	}
	if (ws.away.frames < heldFrames)
		return;
	const Ent w (ws.away.stuck[now ().hands == Hands::Off ? 0 : 1]);
	const bool there = !w.ed ()->free && !ZA_STRCMP (w->classname.c_str (), "thrown_weapon");
	const int bits = handBits ();
	Con_Printf ("stuckaway: case %d: held on: %s, stuck %g, hands %g, its flight %g\n",
	            ws.away.index,
	            there ? "there" : "gone",
	            w->vr_stick_kind,
	            w->vr_hold_hands,
	            w->vr_mag_fly);
	say ("held in him, the holster does not call it back",
	     there && qc::VR_AxeStick_IsStuck (w) != 0.0f && w->vr_mag_fly == 0.0f && (int)w->vr_hold_hands == bits);
	Cbuf_AddText ("-grabmain\n-graboff\n");
	to (Step::Home);
}

void homeFrame ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	const float hs = qc::VR_FlatHolster_Hotspot (boundSlot);
	if (ws.away.frames == 4 && now ().way != Way::Held)
		Cbuf_AddText ("vr_magholster_return\n");
	if (qc::getHolsterWeapon (p, hs) != now ().wid && ws.away.frames < homeFrames)
		return;
	const Count c = count ();
	say ("let go of, it comes home to its holster", c.holsters == 1 && c.props == 0);
	if (now ().way == Way::Level)
	{
		Cbuf_AddText ("changelevel vrtesthall\n");
		to (Step::Loading);
		return;
	}
	checkLeft (1, false);
	const Ent m (ws.away.grunt);
	ws.away.body = m->origin;
	bi::makevectors (glm::vec3 (0.0f, p->angles.y, 0.0f));
	bi::setorigin (p, p->origin - G->v_forward * stepAway);
	to (Step::Body);
}

void bodyFrame ()
{
	QCPP_VM ();
	if (ws.away.frames < 72)
		return;
	const Ent m (ws.away.grunt);
	const float went = m.ed ()->free ? 0.0f : qbi::vlen (m->origin - ws.away.body);
	Con_Printf ("stuckaway: case %d: the body went %.1f units as you went %.0f\n", ws.away.index, went, stepAway);
	say ("the body does not follow you", went < bodyStays);
	nextCase ();
}

// backwards into the gate behind you, till it has carried you
void walkFrame ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	const float went = qbi::vlen (p->origin - ws.away.body);
	ws.away.body = p->origin;
	if (went > gateFar)
	{
		Con_Printf ("stuckaway: case %d: through the gate at frame %d, %.0f units off\n", ws.away.index, ws.away.frames, went);
		say ("the gate carries you", true);
		p.set (&qfields::velocity, glm::vec3 (0.0f));
		to (Step::Arrive);
		return;
	}
	// (270: the way in is +y)
	p.set (&qfields::velocity, glm::vec3 (0.0f, gateWalk, p->velocity.z));
	if (ws.away.frames > 72 * 3)
	{
		say ("the gate carries you", false);
		nextCase ();
	}
}

void arriveFrame ()
{
	QCPP_VM ();
	const Ent p (ws.away.player);
	const Way way = now ().way;
	if (ws.away.frames < (way == Way::Timeout ? 72 : arriveFrames * 2))
		return;
	const Ent w (ws.away.stuck[now ().hands == Hands::Off ? 0 : 1]);
	if (way == Way::Timeout)
	{
		G->deathmatch = 0.0f;
		say ("a held stuck weapon outlives the thrown weapons' timeout",
		     !w.ed ()->free && (int)w->vr_hold_hands == handBits ());
		qc::VR_Embed_DropHands (w, Str::engine ("test"));
	}
	else if (way == Way::Death)
	{
		say ("its holder dead, it stays in him, no hand on it",
		     !w.ed ()->free && qc::VR_AxeStick_IsStuck (w) != 0.0f && w->vr_hold_hands == 0.0f);
		checkLeft (1, false);
		p.set (&qfields::health, 100.0f);
		p.set (&qfields::deadflag, 0.0f);
	}
	else
		checkLeft (way == Way::Removed           ? 0
		           : now ().hands == Hands::Pair ? 2
		                                         : 1,
		           way == Way::Teleport || way == Way::Portal || way == Way::Gate);
	nextCase ();
}

void landedFrame ()
{
	QCPP_VM ();
	const Way way = now ().way;
	if (ws.away.frames < arriveFrames)
		return;
	const Count c = count ();
	const int want = now ().hands == Hands::Pair ? 2 : 1;
	if (way == Way::Level)
	{
		checkLeft (1, false);
		say ("in its holster", c.holsters == 1);
	}
	else if (way == Way::Save)
	{
		// (held on in the body as saved, or let go of in it, or out in the hand: there once, and no hand stuck to nothing)
		const Ent p (ws.away.player);
		bool sound = true;
		for (int hand = 0; hand < 2; ++hand)
			sound = sound && (kindOf (static_cast<float> (hand)) != G->IID_WETSUIT_ ||
			                  qc::VR_Hand_BusyHolds (p, static_cast<float> (hand), G->IID_WETSUIT_) != 0.0f);
		Con_Printf ("stuckaway: case %d: loaded: %d in the hands, %d in holsters, %d props (%d stuck), the hands' kinds %g %g\n",
		            ws.away.index,
		            c.hands,
		            c.holsters,
		            c.props,
		            c.stuck,
		            kindOf (handOff),
		            kindOf (handMain));
		say (want == 1 ? "the weapon is there once" : "both weapons are there once", c.all () == want);
		say ("a hand on it holds what is there", sound);
	}
	else if (way == Way::Restart)
	{
		say ("nothing of it left behind", c.props == 0);
		say ("no hand is left busy", kindOf (handMain) != G->IID_WETSUIT_ && kindOf (handOff) != G->IID_WETSUIT_);
	}
	else
		checkLeft (want, true);
	nextCase ();
}

void begin ()
{
	QCPP_VM ();
	const int first = static_cast<int> (Cvar_VariableValue ("scratch1"));
	const int many = static_cast<int> (Cvar_VariableValue ("scratch2"));
	const Ent p (ws.away.player);
	ws.away.index = first >= 0 && first < caseCount ? first : 0;
	const int end = ws.away.index < caseCount - gateCases ? caseCount - gateCases : caseCount;
	ws.away.last = many > 0 && ws.away.index + many < end ? ws.away.index + many : end;
	ws.away.began = true;
	ws.away.home = p->origin;
	setUp ();
}

void start ()
{
	qc::VR_Test_BeginFlags (Str::engine ("stuckaway"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	ws.away = Test {};
	to (Step::Waiting);
}

void frame ()
{
	if (ws.away.step == Step::Idle)
		return;
	QCPP_VM ();
	ws.away.over = ws.away.over || G->time < ws.away.lastTime; // (the clock starts over: another map, or a save's)
	ws.away.lastTime = G->time;
	ws.away.frames++;
	if (++ws.away.caseFrames > giveUp)
	{
		say ("timed out", false);
		Con_Printf ("stuckaway: case %d timed out at step %d\n", ws.away.index, static_cast<int> (ws.away.step));
		ws.away.caseFrames = 0;
		if (!ws.away.player || !ws.away.began)
		{
			counters ();
			ws.away = Test {};
			qc::VR_Test_Verdict ();
			return;
		}
		const Ent was = G->self;
		G->self = Ent (ws.away.player);
		nextCase ();
		G->self = was;
		return;
	}
	if (!(svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned))
		return;
	ws.away.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent was = G->self;
	G->self = Ent (ws.away.player);
	switch (ws.away.step)
	{
		case Step::Waiting:
			begin ();
			break;
		case Step::Loading:
			if (now ().way == Way::Save && !ws.away.over && ws.away.frames == 30)
				Cbuf_AddText ("load stuckaway_test\n"); // (30 frames on: the clock is seen to go back)
			if (ws.away.over)
			{
				ws.away.changed = true;
				to (Step::Landed);
			}
			break;
		case Step::Stab:
			qc::VR_PE_HoldStill ();
			stabFrame ();
			break;
		case Step::Settle:
			qc::VR_PE_HoldStill ();
			settleFrame ();
			break;
		case Step::Hold:
			qc::VR_PE_HoldStill ();
			holdFrame ();
			break;
		case Step::Home:
			homeFrame ();
			break;
		case Step::Walk:
			walkFrame ();
			break;
		case Step::Arrive:
			arriveFrame ();
			break;
		case Step::Landed:
			landedFrame ();
			break;
		case Step::Body:
			bodyFrame ();
			break;
		case Step::Idle:
			break;
	}
	G->self = was;
}

} // namespace stuckaway
} // namespace

namespace qc
{
void VR_WpnStateTest_Start ()
{
	ws = WpnStateTest {};
	ws.started = game::glob<QG_VIEW> ().time;
	ws.step = Step::Waiting;
}

void VR_WpnStateTest_Frame ()
{
	if (ws.step == Step::Idle)
		return;
	QCPP_VM ();
	if (ws.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > ws.started + giveUp)
		{
			ws = WpnStateTest {};
			Con_Printf ("wpnstate: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (ws.player);
	qc::VR_PE_HoldStill ();
	ws.frames++;
	if (G->time > ws.caseStart + giveUp)
	{
		Con_Printf ("wpnstate: %s %s timed out at step %d\n", gunName (), caseName (), (int)ws.step);
		check (false, "timed out");
		if (ws.step == Step::HolsterOpen || ws.step == Step::HolsterShut)
		{
			endHolster ();
			G->self = was;
			return;
		}
		const int lying = lyingGun ();
		if (lying)
			game::bi::remove (Ent (lying));
		startCase (ws.index + 1);
	}
	else if (ws.step == Step::Drop)
		dropFrame ();
	else if (ws.step == Step::Land)
		landFrame ();
	else if (ws.step == Step::Reach)
		reachFrame ();
	else if (ws.step == Step::Take)
		takeFrame ();
	else if (ws.step == Step::Stab)
		stabFrame ();
	else if (ws.step == Step::Drawn)
		drawnFrame ();
	else if (ws.step == Step::Press)
		pressFrame ();
	else if (ws.step == Step::Settle)
		settleFrame ();
	else if (ws.step == Step::Load)
		loadFrame ();
	else if (ws.step == Step::LetGo)
		letGoFrame ();
	else if (ws.step == Step::HolsterOpen || ws.step == Step::HolsterShut)
		holsterFrame ();
	G->self = was;
}

void VR_StuckAwayTest_Start ()
{
	stuckaway::start ();
}

void VR_StuckAwayTest_Frame ()
{
	stuckaway::frame ();
}
} // namespace qc
#endif // QVR_TESTS
