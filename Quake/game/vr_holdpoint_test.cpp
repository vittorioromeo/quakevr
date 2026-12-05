// vr_holdpoint_test.cpp -- vr_systems_test 45 (any open floor ahead: holdpoint, his VR notes vrtesthall_2026-12-03_01-12-04
// to 01-19-11: a bayonet gun held only by its pump after letting go of its grip did not stab; held from an arbitrary point
// it did. Grabbing a stuck weapon anywhere snapped the hand to its handle, and pulled out the hand jumped to its handle).
//   VR, per case, the shotgun with a bayonet on:
//   - "pump": given to the off hand, the main hand on its pump (heldspot 0, a two-hand hotspot), the off hand lets go: the
//     main hand carries it by the pump (QVR_WPNFLAG_FOREGRIP_CARRIED). "anywhere": the same with the main hand on it
//     anywhere (held 0.55, a free grip). Each stabbed into a grunt: it sticks, hurts, the hand marked off its grip; then
//     pulled out: free in the hand, still carried where it held it (the handle as far from the hand as before).
//   - "grab mid": stabbed in by its grip, let go; the main hand grips it halfway between its handle and the wound: the
//     hand holds it there (marked off its grip, the view's pin where it took it, not by its handle); pulled out, carried
//     there. "grab handle": gripped by its handle: held by it, pulled out by its grip (not carried).
//   - "sword grab blade" (blades): the knight's sword stabbed in by its grip, gripped up its blade (0.35 of its drawn
//     length: ~15 units from its handle): out, the hand drawn as far along it from its handle as when its grip closed
//     (blades4: measured at the press; the body, and the blade in it, sway after).
// Runs over frames (VR_HoldPointTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// "holdpoint: N passed, M failed"; a case's give-up after giveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h" // (VR_Carry_Held)
#include "decls/vr_embed.h"
#include "decls/weapons.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_holdpoint_test.h"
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
constexpr float stabSpeed = 6.0f; // m/s: the mock hand's stab (propbayonet's)
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float handOff = 0.0f; // QC cVR_OffHand
constexpr int mainBit = 2; // VR_Embed_Bit(cVR_MainHand)
constexpr float attBayonet = 1.0f; // QC VR_ATT_BAYONET
constexpr float widShotgun = 4.0f; // QC WID_SHOTGUN (test 97's VR_AER_Wid 0)
constexpr float widNailgun = 6.0f; // QC WID_NAILGUN (a magazine gun)
constexpr int noMag = 16; // QC QVR_WPNFLAG_NOMAG
constexpr int offBit = 1; // VR_Embed_Bit(cVR_OffHand), vr_mag_pull's
constexpr float hsMagazine = 13.0f; // QVR_HS_MAGAZINE (body::HS_MAGAZINE): a hand on the other gun's magazine
constexpr float magDrop = 30.0f; // units the off hand pulls the magazine away from the main hand
constexpr int foregripCarried = 2; // QC QVR_WPNFLAG_FOREGRIP_CARRIED
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float gruntHealth = 1000.0f; // the grunt's health: stabbed, never killed
constexpr int reachFrames = 24; // frames the hand is put on its point
constexpr int holdFrames = 72; // frames a grip, a hand-off or a let-go may take
constexpr int settleFrames = 18; // frames the view takes to draw a new hold (its pin, the carry)
constexpr int pullFrames = 216; // frames the pull may take to free it
constexpr float stabReach = 10.0f; // units past the chest the blade's tip is driven (propbayonet's)
constexpr float stabRun = 36.0f; // units the hand runs up (propbayonet's)
constexpr float pullBack = 48.0f; // units the hand pulls back along the stab
constexpr float keptUnits = 0.5f; // the handle's distance from the hand kept within this, carried out
constexpr float offHandleUnits = 6.0f; // a hold off the handle: the handle at least this far from the hand

enum class Kind
{
	Pump, // carried by the pump after the grip let go (a two-hand hotspot)
	Anywhere, // carried where the main hand held it anywhere after the grip let go (a free grip)
	GrabMid, // stuck by its grip, let go, gripped halfway along it
	GrabHandle, // stuck by its grip, let go, gripped by its handle
	Magazine, // the nailgun stuck by its grip, still held: the off hand grips its magazine and pulls it out
};

struct Case
{
	Kind kind;
	const char* name;
	float along; // grab cases off the handle: the fraction along its drawn length the palm grips it (weaponpalm)
	float wid = 0.0f; // blades (his VR note 2026-12-04): a melee weapon's case (its own stab, no bayonet); 0 the gun's
};
constexpr float widSword = 13.0f; // QC WID_SWORD (flags 0: the knight's sword)
constexpr Case cases[] = {{Kind::Pump, "pump", 0.0f},
                          {Kind::Anywhere, "anywhere", 0.0f},
                          {Kind::GrabMid, "grab mid", 0.5f},
                          {Kind::GrabHandle, "grab handle", 0.0f},
                          {Kind::Magazine, "magazine", 0.0f},
                          {Kind::GrabMid, "sword grab blade", 0.35f, widSword}};
// blades: a melee weapon out of a body by a grip off its handle: the hand drawn on it where it gripped it, within this
// of the handle's distance it took it at (his note: "my hand is grabbing it from very far away, [...] 30 centimeters")
constexpr float bladeKeptUnits = 2.0f;
constexpr int caseCount = sizeof (cases) / sizeof (cases[0]);

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game (its verdict lines are broadcast)
	Help, // carried cases: the gun in the off hand, the main hand put on it, the grip closed
	HandOff, // the off hand lets go: until the main hand carries it
	Stab, // the mock hand's stab (VR_EH_Blow's states)
	LetGo, // grab cases: the hand lets go of the stuck gun
	Reach, // grab cases: the hand put on it
	Grip, // grab cases: until the hand holds it
	Pull, // pulled back along the stab: until it is free
	Out, // free: the view's carry settles
	MagReach, // magazine: the off hand put on the stuck gun's magazine (the mock's "mag"), its grip closed
	MagGrip, // magazine: until it holds the magazine (vr_mag_pull)
	MagPull, // magazine: pulled away: until the stuck gun's magazine is out (its flags' QVR_WPNFLAG_NOMAG)
	MagDone, // magazine: both hands let go: the stuck gun removed
};

// the case running (not saved: a test's own)
struct HoldPointTest
{
	Step step = Step::Idle;
	float started = 0.0f, caseStart = 0.0f;
	int player = 0, index = 0, held = 0, frames = 0;
	float flat0 = 0.0f, flags0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f, embed0 = 0.0f, glide0 = 0.0f;
	float spot = -1.0f; // grab cases: the view's pin's grip hotspot (-1: where the hand took it)
	float handleFrom = 0.0f; // the handle's distance from the hand as it held it (carried, or taking the stuck gun)
	float pressFrom = 0.0f; // grab cases: the handle's distance from the hand as its grip closed on the stuck one
	float pressAlong = 0.0f; // ... the hand's distance along it from its handle (towards its muzzle or tip) then
	int wflags0 = 0; // magazine: the stuck gun's flags as stuck
	glm::vec3 point {0.0f}; // grab cases: where the hand grips it
};
HoldPointTest hp;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

Kind kind ()
{
	return cases[hp.index].kind;
}

bool carriedCase ()
{
	return kind () == Kind::Pump || kind () == Kind::Anywhere;
}

// the case's gun: the shotgun with its bayonet, the nailgun (a magazine) with its bayonet
float caseWid ()
{
	if (cases[hp.index].wid != 0.0f)
		return cases[hp.index].wid;
	return kind () == Kind::Magazine ? widNailgun : widShotgun;
}

const char* caseName ()
{
	return cases[hp.index].name;
}

void removeGrunt ()
{
	QCPP_VM ();
	if (G->vr_et_m != G->world)
		game::bi::remove (G->vr_et_m);
	G->vr_et_m = G->world;
}

// the handle's distance from the main hand carrying its gun as the view draws it (weapondrawnpose 4: its handle in the
// hand's frame); -1 not carried as drawn
float carriedHandleFrom ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	if (bi::weapondrawnpose (p, handMain, 2.0f) == glm::vec3 (0.0f))
		return -1.0f;
	return qbi::vlen (bi::weapondrawnpose (p, handMain, 4.0f));
}

void finish ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	if (p)
	{
		p.set (&qfields::vr_flatscreen, hp.flat0);
		p.set (&qfields::flags, hp.flags0);
	}
	Cvar_SetValue ("vr_hit_stagger", hp.stagger0);
	Cvar_SetValue ("vr_melee_push", hp.push0);
	Cvar_SetValue ("vr_embed", hp.embed0);
	Cvar_SetValue ("vr_mock_hand_glide", hp.glide0);
	Cbuf_AddText ("-grabmain\n-graboff\nvr_mock_button main grip 0\nvr_mock_button off grip 0\nvr_mock_hand_to_absolute 0\n");
	removeGrunt ();
	G->vr_eh_givecmd = Str ();
	hp = HoldPointTest {};
	qc::VR_Test_Verdict ();
}

// the shotgun given to `hand` with its bayonet on (VR_EH_Give's, either hand)
void giveWithBayonet (float hand)
{
	QCPP_VM ();
	const Ent p (hp.player);
	qc::VRSetEntWeapon (p, hand, caseWid ());
	qc::VRSetEntWeaponFlags (p, hand, 0.0f);
	qc::VRSetEntWeaponInst (p, hand, qc::WeaponInst_New (0.0f));
	const Ent rec (qc::VRGetEntWeaponInst (p, hand));
	rec.set (&qfields::wi_attach, attBayonet);
	p.set (hand == handMain ? &qfields::weaponmodel : &qfields::weaponmodel2, qc::VR_Attach_HandModel (p, hand));
	qc::W_SetCurrentAmmoFor (game::self (), hand);
}

void startCase (int i)
{
	QCPP_VM ();
	removeGrunt ();
	Cbuf_AddText ("-grabmain\n-graboff\nvr_mock_button main grip 0\nvr_mock_button off grip 0\n");
	if (i >= caseCount)
	{
		finish ();
		return;
	}
	hp.index = i;
	hp.held = 0;
	hp.frames = 0;
	hp.handleFrom = 0.0f;
	hp.caseStart = G->time;
	const Ent p (hp.player);
	p.set (&qfields::ammo_shells, 100.0f);
	p.set (&qfields::ammo_nails, 100.0f);
	qc::VRSetHandEmpty (p, handMain);
	qc::VRSetHandEmpty (p, handOff);
	qc::W_SetCurrentAmmoFor (game::self (), handMain);
	bi::setorigin (p, G->vr_eh_home);
	if (carriedCase ())
	{
		G->vr_eh_givecmd = Str::engine ("echo holdpoint: the gun carried as handed off\n"); // (VR_EH_Blow gives nothing)
		giveWithBayonet (handOff);
		hp.step = Step::Help;
		return;
	}
	G->vr_eh_givecmd = Str (); // (VR_EH_Blow's own give, by its grip; the bayonet put on below)
	qc::VR_ET_To (0.0f);
	hp.step = Step::Stab;
}

// the main hand onto the off hand's gun (its pump, or anywhere on it), the grip closed; then the off hand lets go
void helpFrame ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	if (hp.frames == 6)
		Cbuf_AddText ("+graboff\nvr_mock_button off grip 1\n");
	if (hp.frames == 12 || hp.frames == 15 || hp.frames == 18 || hp.frames == 21)
		Cbuf_AddText (kind () == Kind::Pump ? "vr_mock_hand_to main heldspot 0\n" : "vr_mock_hand_to main held 0.55\n");
	if (hp.frames == 24)
		Cbuf_AddText ("+grabmain\nvr_mock_button main grip 1\n");
	if (hp.frames < 24 + settleFrames)
		return;
	const float help = bi::weaponanygrip (p, handMain);
	Con_Printf ("holdpoint: %s: the main hand helps hold the off hand's gun: weaponanygrip %g\n", caseName (), help);
	check (help == (kind () == Kind::Pump ? 1.0f : 2.0f),
	       kind () == Kind::Pump ? "pump: the main hand holds the gun by its pump hotspot"
	                             : "anywhere: the main hand holds the gun anywhere on it");
	Cbuf_AddText ("-graboff\nvr_mock_button off grip 0\n");
	hp.frames = 0;
	hp.step = Step::HandOff;
}

void handOffFrame ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	const bool carried = p->weapon == widShotgun && ((int)p->weaponflags & foregripCarried) != 0;
	if ((!carried || hp.frames < settleFrames) && hp.frames < holdFrames)
		return;
	hp.handleFrom = carriedHandleFrom ();
	Con_Printf ("holdpoint: %s: handed off: main weapon %g, flags %d, the handle %.1f units from the hand as drawn\n",
	            caseName (),
	            p->weapon,
	            (int)p->weaponflags,
	            hp.handleFrom);
	check (carried && hp.handleFrom > offHandleUnits,
	       kind () == Kind::Pump ? "pump: the grip let go, the main hand carries it by the pump"
	                             : "anywhere: the grip let go, the main hand carries it where it holds it");
	if (!carried)
	{
		startCase (hp.index + 1);
		return;
	}
	qc::VR_ET_To (0.0f);
	hp.step = Step::Stab;
}

void stabFrame ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	const float was = G->vr_et_s;
	const float done = qc::VR_EH_Blow (caseWid (), stabSpeed, 0.0f, 0.0f, G->time - G->vr_et_t0);
	if (was == 0.0f && G->vr_et_m != G->world)
		G->vr_et_m.set (&qfields::health, gruntHealth);
	// (a hand that held the last case's gun out of a body grips again on a fresh press: VR_EH_Blow waits for its grip)
	if (G->vr_et_s == 1.0f && hp.frames % 24 == 12)
		Cbuf_AddText ("-grabmain\nvr_mock_button main grip 0\n");
	if (G->vr_et_s == 1.0f && hp.frames % 24 == 18)
		Cbuf_AddText ("+grabmain\nvr_mock_button main grip 1\n");
	if (was == 1.0f && G->vr_et_s == 2.0f && !carriedCase () && cases[hp.index].wid == 0.0f)
		giveWithBayonet (handMain); // (VR_EH_Give's gun, its bayonet on)
	if (was == 2.0f && G->vr_et_s == 3.0f)
	{
		const Ent b (qc::VR_Blow (game::self (), handMain));
		const glm::vec3 lg = bi::weapondrawnpose (p, handMain, 4.0f), lt = bi::weapondrawnpose (p, handMain, 5.0f);
		Con_Printf ("holdpoint: %s: carried as drawn, in the hand's frame: handle %.1f %.1f %.1f, tip %.1f %.1f %.1f\n",
		            caseName (),
		            lg.x,
		            lg.y,
		            lg.z,
		            lt.x,
		            lt.y,
		            lt.z);
		Con_Printf ("holdpoint: %s: the blow's line: grip %.1f, tip %.1f units from the hand, free %g, thing %g\n",
		            caseName (),
		            qbi::vlen (b->mh_grip - p->handpos),
		            qbi::vlen (b->mh_far - p->handpos),
		            b->mh_free,
		            qc::VR_Melee_Thing (p, handMain));
		if (carriedCase ())
		{
			// (the run-up from where the hand holds it: propbayonet's)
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
	const Ent w (qc::VR_EH_Blade (game::self ()));
	const float hurt = G->vr_et_m != G->world ? gruntHealth - G->vr_et_m->health : 0.0f;
	Con_Printf ("holdpoint: %s: stabbed: %s, the grunt hurt %g\n", caseName (), w ? "stuck, held" : "not stuck", hurt);
	check (w.ofs () != 0 && hurt > 0.0f, "the bayonet stabbed in hurts and sticks, the hand holds it");
	if (!w)
	{
		startCase (hp.index + 1);
		return;
	}
	hp.held = w.ofs ();
	if (G->vr_et_m != G->world && G->vr_et_m->health > 0.0f)
		G->vr_et_m.set (&qfields::health, gruntHealth);
	const bool marked = ((int)w->vr_hold_offgrip & mainBit) != 0;
	hp.frames = 0;
	if (carriedCase ())
	{
		check (marked, "carried: stuck, the hand marked off its grip");
		hp.step = Step::Pull;
		return;
	}
	check (!marked, "by its grip: stuck, the hand on its grip");
	if (kind () == Kind::Magazine)
	{
		hp.wflags0 = (int)w->weaponflags;
		check ((hp.wflags0 & noMag) == 0, "magazine: the stuck nailgun has its magazine in");
		hp.step = Step::MagReach;
		return;
	}
	Cbuf_AddText ("-grabmain\nvr_mock_button main grip 0\n");
	hp.step = Step::LetGo;
}

void letGoFrame ()
{
	QCPP_VM ();
	const Ent w (hp.held);
	const bool off = qc::VR_EH_Blade (game::self ()).ofs () == 0;
	if (!off && hp.frames < holdFrames)
		return;
	check (off && w && !w.ed ()->free && qc::VR_AxeStick_IsStuck (w), "let go: the gun stays stuck, the hand off it");
	if (!off || !w || w.ed ()->free)
	{
		startCase (hp.index + 1);
		return;
	}
	// halfway between its handle and the wound (its barrel), or its handle
	const glm::vec3 handle = w->origin;
	hp.point = kind () == Kind::GrabMid ? handle + (w->vr_stick_at - handle) * 0.5f : handle;
	Con_Printf ("holdpoint: %s: let go of the stuck %s\n", caseName (), w->classname.c_str ());
	hp.frames = 0;
	hp.step = Step::Reach;
}

void reachFrame ()
{
	if (hp.frames == 1 || hp.frames == 7 || hp.frames == 13 || hp.frames == 19)
	{
		// (mid-way: the palm on it there, as weaponpalm takes a gun off the floor; its handle: the hand's point there)
		char cmd[128];
		if (kind () == Kind::GrabMid)
			q_snprintf (cmd, sizeof (cmd), "vr_mock_hand_glide 0\nvr_mock_hand_to main weaponpalm %g\n", cases[hp.index].along);
		else
			q_snprintf (cmd,
			            sizeof (cmd),
			            "vr_mock_hand_glide 0\nvr_mock_hand_to main %g %g %g\n",
			            hp.point.x,
			            hp.point.y,
			            hp.point.z);
		Cbuf_AddText (cmd);
		return;
	}
	if (hp.frames == reachFrames)
	{
		QCPP_VM ();
		const Ent p (hp.player), w (hp.held);
		// (along the weapon as drawn: its handle to its muzzle, a blade's tip; the wound's way if it has none)
		const glm::vec3 muzzle = bi::weapondrawnpose (w, 0.0f, 6.0f);
		const glm::vec3 axis = qbi::normalize (
		    qbi::vlen (muzzle - w->origin) > 1.0f ? muzzle - w->origin : w->vr_stick_at - w->origin);
		const glm::vec3 d = p->handpos - w->origin;
		hp.pressFrom = qbi::vlen (d);
		hp.pressAlong = qdot (d, axis);
		Con_Printf ("holdpoint: %s: pressed with the hand %.1f units from its handle: %.1f along it (%.1f off)\n",
		            caseName (),
		            hp.pressFrom,
		            hp.pressAlong,
		            qbi::vlen (d - axis * hp.pressAlong));
		Cbuf_AddText ("+grabmain\nvr_mock_button main grip 1\n");
		hp.frames = 0;
		hp.step = Step::Grip;
	}
}

void gripFrame ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	const Ent w (qc::VR_EH_Blade (game::self ()));
	if ((!w || hp.frames < settleFrames) && hp.frames < holdFrames)
		return;
	check (w.ofs () == hp.held, "gripped: the hand holds the stuck gun");
	if (!w)
	{
		// (what the grip took instead: its hold kind, 2 a ragdoll's limb; the grab bits)
		Con_Printf ("holdpoint: %s: not gripped: the hand's hold kind %g, grab bits %d\n",
		            caseName (),
		            p->vr_hold_kind_main,
		            (int)p->vrbits0);
		startCase (hp.index + 1);
		return;
	}
	hp.handleFrom = qbi::vlen (p->handpos - w->origin); // (where the hand took it: the carry's measure once out)
	hp.spot = bi::weapondrawnpose (p, handMain, 63.0f).z;
	const bool marked = ((int)w->vr_hold_offgrip & mainBit) != 0;
	const bool byHandle = ((int)p->vr_embed_handle & mainBit) != 0;
	const glm::vec3 pin = bi::weapondrawnpose (p, handMain, 63.0f);
	Con_Printf (
	    "holdpoint: %s: gripped %.1f units from its handle: marked off its grip %d, by its handle %d, the view's "
	    "pin: on %g, by its handle %g, spot %g\n",
	    caseName (),
	    hp.handleFrom,
	    (int)marked,
	    (int)byHandle,
	    pin.x,
	    pin.y,
	    pin.z);
	if (kind () == Kind::GrabMid)
		check (marked && !byHandle && pin.x == 1.0f && pin.y == 0.0f,
		       "gripped mid-way: held where gripped (marked off its grip, drawn there, not by its handle)");
	else
		check (!marked && byHandle && pin.x == 1.0f && pin.y == 1.0f, "gripped at its handle: held by its handle");
	hp.frames = 0;
	hp.step = Step::Pull;
}

void pullFrame ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	if (hp.frames == 1)
		qc::VR_EH_HandTo (p->handpos - G->vr_eh_fw * pullBack, 0.6f);
	const bool free = qc::VR_EH_Blade (game::self ()).ofs () == 0;
	if (!free && hp.frames < pullFrames)
		return;
	const bool inHand = p->weapon == caseWid ();
	Con_Printf ("holdpoint: %s: pulled back: %s, main weapon %g, flags %d\n",
	            caseName (),
	            free ? "free" : "still stuck",
	            p->weapon,
	            (int)p->weaponflags);
	check (free && inHand, "pulled back along the stab: it comes out into the hand");
	if (!free || !inHand)
	{
		if (hp.held && !Ent (hp.held).ed ()->free)
			game::bi::remove (Ent (hp.held));
		startCase (hp.index + 1);
		return;
	}
	hp.frames = 0;
	hp.step = Step::Out;
}

void outFrame ()
{
	QCPP_VM ();
	if (hp.frames < settleFrames)
		return;
	const Ent p (hp.player);
	const bool carried = ((int)p->weaponflags & foregripCarried) != 0;
	const float from = carriedHandleFrom ();
	Con_Printf (
	    "holdpoint: %s: out: carried %d, the handle %.1f units from the hand as drawn (held at %.1f, %.1f as the "
	    "grip closed)\n",
	    caseName (),
	    (int)carried,
	    from,
	    hp.handleFrom,
	    hp.pressFrom);
	const glm::vec3 lh = bi::weapondrawnpose (p, handMain, 4.0f), lt = bi::weapondrawnpose (p, handMain, 5.0f);
	const glm::vec3 axis = qbi::normalize (lt - lh);
	const float along = qdot (-lh, axis);
	Con_Printf (
	    "holdpoint: %s: out: the hand %.1f units along it from its handle towards its tip (%.1f off; %.1f as the "
	    "grip closed), the tip %.1f units from its handle\n",
	    caseName (),
	    along,
	    qbi::vlen (-lh - axis * along),
	    hp.pressAlong,
	    qbi::vlen (lt - lh));
	// blades4: measured against the hand as its grip closed on it (the view takes its hold then), not some frames on: the
	// body it is stuck in sways, and the stuck blade with it (its handle 2-4 units from the still hand by then)
	if (cases[hp.index].wid != 0.0f)
		check (from > offHandleUnits && qbi::fabs (from - hp.pressFrom) < bladeKeptUnits &&
		           qbi::fabs (along - hp.pressAlong) < bladeKeptUnits,
		       "blade out: the hand drawn where it gripped it (as far along it from its handle as when it took it)");
	else if (kind () == Kind::GrabHandle)
		check (!carried, "out by its handle: in the hand by its grip");
	else
		check (carried && from > offHandleUnits &&
		           ((kind () == Kind::GrabMid && hp.spot >= 0.0f) || qbi::fabs (from - hp.handleFrom) < keptUnits),
		       "out: still held where the hand held it (carried there, not moved to its handle)");
	startCase (hp.index + 1);
}

// holdpoint (c): the off hand on the stuck nailgun's magazine (the view's box for it: vr_view_weapon.cpp
// embeddedMagazines), its grip closed
void magReachFrame ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	// (the mock's moves at once: a glide is timed in real time, its pull's speed and where the magazine is let go with it
	// the machine's; at once, the hands 30 units further apart in a frame: pulled off, never back at the well)
	if (hp.frames == 1)
		Cbuf_AddText ("vr_mock_hand_glide 0\n");
	if (hp.frames % 6 == 0 && p->offhand_hotspot != hsMagazine) // (again as it settles: the body pushes the player)
		Cbuf_AddText ("vr_mock_hand_to off mag 0\n");
	// (the grip closed once the view puts the hand on the magazine: its hotspot sent, the press taken there)
	if (hp.frames < reachFrames || (p->offhand_hotspot != hsMagazine && hp.frames < holdFrames))
		return;
	Cbuf_AddText ("+graboff\nvr_mock_button off grip 1\n");
	hp.frames = 0;
	hp.step = Step::MagGrip;
}

void magGripFrame ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	const bool gripped = ((int)p->vr_mag_pull & offBit) != 0;
	if (!gripped && hp.frames < holdFrames)
		return;
	Con_Printf ("holdpoint: magazine: the off hand %s the stuck nailgun's magazine (hotspot %g)\n",
	            gripped ? "grips" : "does not grip",
	            p->offhand_hotspot);
	check (gripped, "magazine: the off hand grips the stuck nailgun's magazine");
	if (!gripped)
	{
		hp.frames = 0;
		hp.step = Step::MagDone;
		return;
	}
	char cmd[128];
	const glm::vec3 to = p->offhandpos + qbi::normalize (p->offhandpos - p->handpos) * magDrop; // (the hands further apart)
	q_snprintf (cmd, sizeof (cmd), "vr_mock_hand_to off %g %g %g\n", to.x, to.y, to.z);
	Cbuf_AddText (cmd);
	hp.frames = 0;
	hp.step = Step::MagPull;
}

void magPullFrame ()
{
	QCPP_VM ();
	const Ent p (hp.player);
	const Ent w (hp.held);
	const int flags = w && !w.ed ()->free ? (int)w->weaponflags : hp.wflags0;
	const bool out = (flags & noMag) != 0;
	if (!out && hp.frames < pullFrames)
		return;
	if (hp.frames < settleFrames)
		return;
	const bool holds = !qc::VRIsHandEmpty (p, handOff) || qc::VR_Carry_Held (p, handOff).ofs () != G->world.ofs ();
	Con_Printf ("holdpoint: magazine: pulled: the stuck gun's flags %d (were %d), the off hand %s (kind %g)\n",
	            flags,
	            hp.wflags0,
	            holds ? "holds it" : "is empty",
	            p->vr_hold_kind_off);
	check (out, "magazine: pulled, the stuck nailgun's magazine is out (as from the gun in the hand)");
	check (holds, "magazine: the off hand holds the magazine pulled out");
	check (w && !w.ed ()->free && ((int)w->vr_hold_offgrip & mainBit) == 0, "magazine: the gun still stuck, held");
	hp.frames = 0;
	hp.step = Step::MagDone;
}

void magDoneFrame ()
{
	QCPP_VM ();
	if (hp.frames == 1)
		Cbuf_AddText ("-graboff\nvr_mock_button off grip 0\n-grabmain\nvr_mock_button main grip 0\n");
	if (hp.frames < settleFrames)
		return;
	if (hp.held && !Ent (hp.held).ed ()->free)
		game::bi::remove (Ent (hp.held));
	startCase (hp.index + 1);
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("holdpoint"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	hp.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (hp.player);
	hp.flat0 = p->vr_flatscreen;
	hp.flags0 = p->flags;
	hp.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	hp.push0 = Cvar_VariableValue ("vr_melee_push");
	hp.embed0 = Cvar_VariableValue ("vr_embed");
	hp.glide0 = Cvar_VariableValue ("vr_mock_hand_glide");
	p.set (&qfields::vr_flatscreen, 0.0f);
	p.set (&qfields::flags, (float)((int)hp.flags0 | flGodNotarget));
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
void VR_HoldPointTest_Start ()
{
	hp = HoldPointTest {};
	hp.started = game::glob<QG_VIEW> ().time;
	hp.step = Step::Waiting;
}

void VR_HoldPointTest_Frame ()
{
	if (hp.step == Step::Idle)
		return;
	QCPP_VM ();
	if (hp.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > hp.started + giveUp)
		{
			hp = HoldPointTest {};
			Con_Printf ("holdpoint: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (hp.player);
	qc::VR_PE_HoldStill ();
	hp.frames++;
	if (G->time > hp.caseStart + giveUp)
	{
		Con_Printf ("holdpoint: %s timed out at step %d (stab state %g)\n", caseName (), (int)hp.step, G->vr_et_s);
		check (false, "timed out");
		if (hp.held && !Ent (hp.held).ed ()->free)
			game::bi::remove (Ent (hp.held));
		startCase (hp.index + 1);
	}
	else if (hp.step == Step::Help)
		helpFrame ();
	else if (hp.step == Step::HandOff)
		handOffFrame ();
	else if (hp.step == Step::Stab)
		stabFrame ();
	else if (hp.step == Step::LetGo)
		letGoFrame ();
	else if (hp.step == Step::Reach)
		reachFrame ();
	else if (hp.step == Step::Grip)
		gripFrame ();
	else if (hp.step == Step::Pull)
		pullFrame ();
	else if (hp.step == Step::Out)
		outFrame ();
	else if (hp.step == Step::MagReach)
		magReachFrame ();
	else if (hp.step == Step::MagGrip)
		magGripFrame ();
	else if (hp.step == Step::MagPull)
		magPullFrame ();
	else if (hp.step == Step::MagDone)
		magDoneFrame ();
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
