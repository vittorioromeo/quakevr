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
struct WpnStateTest
{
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
} // namespace qc
#endif // QVR_TESTS
