// vr_propbayonet_test.cpp -- vr_systems_test 23 (open floor ahead, vrtesthall: on e1m1 the 4th case's gun lands on the start
// steps out of the mock arm's reach, embedfix3; propbayonet, his VR note
// vrtutorial_2026-11-30_16-54-49: a gun with a bayonet or dagger on it stabbed into enemies and stayed in only when held by
// its grip; held anywhere else, as a prop, it should stab and stay in with its blade too, and fire only from its grip).
//   VR, per case: a gun given with a bayonet on. Held by its grip (VR_EH_Blow's own give): stabbed into a grunt it sticks
//   and hurts, and its trigger fires it where it is stuck. Held off its grip: the gun dropped to the floor and taken again
//   by one of its ends (vr_mock_hand_to weaponpalm, the hand against it: vr_test_handcontact), carried there
//   (QVR_WPNFLAG_FOREGRIP_CARRIED); stabbed into a grunt it sticks and hurts the same, the hand drives it marked off its
//   grip (vr_hold_offgrip), and its trigger fires nothing (VR_PropFire_Held: none). Then the grip let go of.
// Runs over frames (VR_PropBayonetTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// "propbayonet: N passed, M failed"; a case's give-up after giveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_embed.h"
#include "decls/weapons.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_propbayonet_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"

#ifdef QVR_TESTS

namespace
{
namespace qb
{
} // namespace qb
namespace bi = game::bi;

using game::Ent;
using game::Str;

constexpr float giveUp = 8.0f; // s of game time a case may take
constexpr float stabSpeed = 6.0f; // m/s: the mock hand's stab (embedghost's)
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float mainBit = 2.0f; // VR_Embed_Bit(cVR_MainHand)
constexpr float attBayonet = 1.0f; // QC VR_ATT_BAYONET
constexpr int foregripCarried = 2; // QC QVR_WPNFLAG_FOREGRIP_CARRIED
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float gruntHealth = 1000.0f; // the grunt's health: stabbed and shot, never killed
constexpr int landFrames = 144; // frames the dropped gun may take to lie still
constexpr int takeFrames = 72; // frames the hand may take to take it
constexpr int fireFrames = 36; // frames the trigger is held (0.5 s)
constexpr int letGoFrames = 72; // frames the hand may take to let go
constexpr float stabReach = 10.0f; // units past the chest the blade's tip is driven (VR_EH_Blow's)
constexpr float stabRun = 36.0f; // units the hand runs up (VR_EH_Blow's)

// the cases: the gun (test 97's VR_AER_Wid index: 0 shotgun, 2 nailgun) and where the hand holds it (-1 its grip, else the
// fraction along its drawn length vr_mock_hand_to weaponpalm takes it by: its two ends)
struct Case
{
	int gun;
	float at;
};
constexpr Case cases[] = {{0, -1.0f}, {2, -1.0f}, {0, 0.08f}, {0, 0.25f}, {2, 0.92f}};
constexpr int caseCount = sizeof (cases) / sizeof (cases[0]);

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game (its verdict lines are broadcast)
	Drop, // off-grip cases: the gun given, then let fall to the floor
	Land, // until it lies still
	Reach, // the hand onto one of its ends, the grip closed
	Take, // until the hand has it
	Stab, // the mock hand's stab (VR_EH_Blow's states)
	Fire, // the trigger held
	LetGo, // the grip let go: until the hand is off it
};

// the case running (not saved: a test's own)
struct PropBayonetTest
{
	Step step = Step::Idle;
	float started = 0.0f, caseStart = 0.0f;
	int player = 0, index = 0, rec = 0, lying = 0, held = 0, frames = 0;
	float wid = 0.0f, shots0 = 0.0f, flat0 = 0.0f, flags0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f, embed0 = 0.0f,
	      efire0 = 0.0f;
};
PropBayonetTest pb;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

bool offGrip ()
{
	return cases[pb.index].at >= 0.0f;
}

const char* caseName ()
{
	return offGrip () ? "held off its grip" : "held by its grip";
}

const char* gunName ()
{
	return qc::WeaponIdToWeaponName (pb.wid).c_str ();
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
	const Ent p (pb.player);
	if (p)
	{
		p.set (&qfields::vr_flatscreen, pb.flat0);
		p.set (&qfields::flags, pb.flags0);
	}
	Cvar_SetValue ("vr_hit_stagger", pb.stagger0);
	Cvar_SetValue ("vr_melee_push", pb.push0);
	Cvar_SetValue ("vr_embed", pb.embed0);
	Cvar_SetValue ("vr_embed_fire", pb.efire0);
	Cbuf_AddText ("-grabmain\nvr_mock_button main trigger 0\nvr_test_handcontact 1 0\nvr_mock_hand_to_absolute 0\n");
	removeGrunt ();
	G->vr_eh_givecmd = Str ();
	pb = PropBayonetTest {};
	qc::VR_Test_Verdict ();
}

// the gun given to the main hand with its bayonet on (as embedghost's stab gives it)
void giveWithBayonet ()
{
	QCPP_VM ();
	const Ent p (pb.player);
	qc::VR_EH_Give (game::self (), pb.wid, 0.0f);
	const Ent rec (qc::VRGetEntWeaponInst (p, handMain));
	rec.set (&qfields::wi_attach, attBayonet);
	p.set (&qfields::weaponmodel, qc::VR_Attach_HandModel (p, handMain));
	qc::W_SetCurrentAmmoFor (game::self (), handMain);
	pb.rec = rec.ofs ();
}

void startCase (int i)
{
	QCPP_VM ();
	removeGrunt ();
	Cbuf_AddText ("-grabmain\nvr_mock_button main trigger 0\nvr_test_handcontact 1 0\n");
	if (i >= caseCount)
	{
		finish ();
		return;
	}
	pb.index = i;
	pb.wid = qc::VR_AER_Wid ((float)cases[i].gun);
	pb.held = 0;
	pb.lying = 0;
	pb.rec = 0;
	pb.frames = 0;
	pb.caseStart = G->time;
	const Ent p (pb.player);
	p.set (&qfields::ammo_shells, 100.0f);
	p.set (&qfields::ammo_nails, 200.0f);
	qc::VRSetHandEmpty (p, handMain);
	qc::W_SetCurrentAmmoFor (game::self (), handMain);
	bi::setorigin (p, G->vr_eh_home);
	if (offGrip ())
	{
		G->vr_eh_givecmd = Str::engine ("echo propbayonet: the gun carried as taken\n"); // (VR_EH_Blow gives nothing)
		pb.step = Step::Drop;
		return;
	}
	G->vr_eh_givecmd = Str (); // (VR_EH_Blow's own give, by its grip; the bayonet put on below)
	qc::VR_ET_To (0.0f);
	pb.step = Step::Stab;
}

// off its grip: the gun given, then let go of where the hand is (it falls to the floor ahead)
void dropFrame ()
{
	QCPP_VM ();
	if (pb.frames < 12)
		return;
	giveWithBayonet ();
	qc::DropWeaponInHand (game::self (), Ent (pb.player), handMain, pb.wid, 0.0f);
	pb.frames = 0;
	pb.step = Step::Land;
}

int lyingGun ()
{
	QCPP_VM ();
	for (int e = bi::nextent (G->world).ofs (); e; e = bi::nextent (Ent (e)).ofs ())
	{
		if (E (e)->weaponinst.ofs () == pb.rec && !ZA_STRCMP (E (e)->classname.c_str (), "thrown_weapon"))
			return e;
	}
	return 0;
}

void landFrame ()
{
	QCPP_VM ();
	const int g = lyingGun ();
	const Ent p (pb.player);
	const bool still = g && qbi::vlen (E (g)->velocity) < 1.0f && E (g)->origin.z < p->absmin.z + 12.0f; // (vr_pickup_test 17's)
	if (!still && pb.frames < landFrames)
		return;
	if (!still)
		Con_Printf ("propbayonet: %s let go of: %s, speed %.1f, %.1f units over the feet\n",
		            gunName (),
		            g ? "lying" : "not found",
		            g ? qbi::vlen (E (g)->velocity) : 0.0f,
		            g ? E (g)->origin.z - p->absmin.z : 0.0f);
	check (still, "off its grip: the gun let go of lies on the floor");
	if (!still)
	{
		startCase (pb.index + 1);
		return;
	}
	pb.lying = g;
	// (the mock's arm is short: the player stepped up to it, as vr_attach_test's pick-up)
	const float yaw = p->angles.y * 0.0174532924f;
	const glm::vec3 to (E (g)->origin.x - qbi::cos (yaw) * 24.0f, E (g)->origin.y - qbi::sin (yaw) * 24.0f, p->origin.z);
	bi::setorigin (p, to);
	pb.frames = 0;
	pb.step = Step::Reach;
}

void reachFrame ()
{
	if (pb.frames == 1 || pb.frames == 7 || pb.frames == 13 || pb.frames == 19)
	{
		char cmd[96];
		q_snprintf (cmd, sizeof (cmd), "vr_mock_hand_to main weaponpalm %g\n", cases[pb.index].at);
		Cbuf_AddText (cmd);
		return;
	}
	if (pb.frames == 24)
	{
		Cbuf_AddText ("vr_test_handcontact 1 1\n+grabmain\n");
		pb.frames = 0;
		pb.step = Step::Take;
	}
}

void takeFrame ()
{
	QCPP_VM ();
	const Ent p (pb.player);
	const bool taken = p->weapon == pb.wid && qc::VRGetEntWeaponInst (p, handMain).ofs () == pb.rec;
	if (!taken && pb.frames < takeFrames)
		return;
	const int flags = (int)p->weaponflags;
	Con_Printf ("propbayonet: %s taken by its end %.2f: weapon %g, flags %d (carried %d), the hand %.1f units from it\n",
	            gunName (),
	            cases[pb.index].at,
	            p->weapon,
	            flags,
	            flags & foregripCarried,
	            pb.lying && !Ent (pb.lying).ed ()->free ? qbi::vlen (p->handpos - E (pb.lying)->origin) : -1.0f);
	check (taken && (flags & foregripCarried) != 0, "off its grip: taken by its end, carried there (not by its grip)");
	Cbuf_AddText ("vr_test_handcontact 1 0\n");
	if (!taken || !(flags & foregripCarried))
	{
		startCase (pb.index + 1);
		return;
	}
	qc::VR_ET_To (0.0f);
	pb.step = Step::Stab;
}

void stabFrame ()
{
	QCPP_VM ();
	const Ent p (pb.player);
	const float was = G->vr_et_s;
	const float done = qc::VR_EH_Blow (pb.wid, stabSpeed, 0.0f, 0.0f, G->time - G->vr_et_t0);
	if (was == 0.0f && G->vr_et_m != G->world)
		G->vr_et_m.set (&qfields::health, gruntHealth);
	if (was == 1.0f && G->vr_et_s == 2.0f && !offGrip ())
		giveWithBayonet (); // (VR_EH_Give's gun, its bayonet on)
	if (was == 2.0f && G->vr_et_s == 3.0f)
	{
		// the run-up: VR_EH_Blow's puts the blade's line from the hand (its grip); held off its grip the hand is elsewhere on
		// it: the tip driven the same way past the chest from where the hand holds it
		const game::Ent b = qc::VR_Blow (game::self (), handMain);
		const glm::vec3 hand = p->handpos;
		const Ent b0 (b);
		Con_Printf ("propbayonet: %s %s: the blow's line grip %.1f, tip %.1f units from the hand\n",
		            gunName (),
		            caseName (),
		            qbi::vlen (b0->mh_grip - hand),
		            qbi::vlen (b0->mh_far - hand));
		if (offGrip ())
		{
			const glm::vec3 chest = qc::VR_EH_Target (G->vr_et_m);
			G->vr_eh_end = chest - (b0->mh_far - hand) + G->vr_eh_fw * stabReach;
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
	const float hurt = G->vr_et_m != G->world ? gruntHealth - G->vr_et_m->health : 0.0f;
	Con_Printf ("propbayonet: %s %s stabbed: %s, the grunt hurt %g\n",
	            gunName (),
	            caseName (),
	            w ? "stuck, held" : "not stuck",
	            hurt);
	check (w.ofs () != 0,
	       offGrip () ? "off its grip: the bayonet stabbed in sticks, the hand holds it"
	                  : "by its grip: the bayonet stabbed in sticks");
	check (hurt > 0.0f, offGrip () ? "off its grip: the stab hurts the grunt" : "by its grip: the stab hurts the grunt");
	if (!w)
	{
		startCase (pb.index + 1);
		return;
	}
	const Ent stuck (w);
	pb.held = w.ofs ();
	const bool marked = ((int)stuck->vr_hold_offgrip & (int)mainBit) != 0;
	const game::Ent fires = qc::VR_PropFire_Held (p, handMain);
	if (offGrip ())
		check (marked && fires.ofs () == 0,
		       "off its grip: the stuck gun marked held off its grip, not one the trigger fires");
	else
		check (!marked && fires == w, "by its grip: the stuck gun one the trigger fires");
	if (G->vr_et_m != G->world && G->vr_et_m->health > 0.0f)
		G->vr_et_m.set (&qfields::health, gruntHealth);
	pb.shots0 = G->vr_pfire_shots;
	qc::VRSetAttackFinished (game::self (), handMain, 0.0f);
	Cbuf_AddText ("vr_mock_button main trigger 1\n");
	pb.frames = 0;
	pb.step = Step::Fire;
}

void fireFrame ()
{
	QCPP_VM ();
	const float shots = G->vr_pfire_shots - pb.shots0;
	if (pb.frames < fireFrames && !(shots > 0.0f && !offGrip ()))
		return;
	Cbuf_AddText ("vr_mock_button main trigger 0\n");
	Con_Printf ("propbayonet: %s %s, trigger held: %g shots from the stuck gun\n", gunName (), caseName (), shots);
	if (offGrip ())
		check (shots == 0.0f, "off its grip: the trigger does not fire the stuck gun");
	else
		check (shots >= 1.0f, "by its grip: the trigger fires the stuck gun");
	Cbuf_AddText ("-grabmain\n");
	pb.frames = 0;
	pb.step = Step::LetGo;
}

void letGoFrame ()
{
	QCPP_VM ();
	const bool off = qc::VR_EH_Blade (game::self ()).ofs () == 0;
	if (!off && pb.frames < letGoFrames)
		return;
	check (off, "the grip let go: the hand is off the stuck gun");
	const Ent w (pb.held);
	if (w && !w.ed ()->free)
	{
		check (w->vr_hold_offgrip == 0.0f, "let go: no hand marked on it");
		game::bi::remove (w);
	}
	startCase (pb.index + 1);
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("propbayonet"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	pb.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (pb.player);
	pb.flat0 = p->vr_flatscreen;
	pb.flags0 = p->flags;
	pb.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	pb.push0 = Cvar_VariableValue ("vr_melee_push");
	pb.embed0 = Cvar_VariableValue ("vr_embed");
	pb.efire0 = Cvar_VariableValue ("vr_embed_fire");
	p.set (&qfields::vr_flatscreen, 0.0f);
	p.set (&qfields::flags, (float)((int)pb.flags0 | flGodNotarget));
	Cvar_Set ("vr_embed", "1");
	Cvar_Set ("vr_embed_fire", "1");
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
void VR_PropBayonetTest_Start ()
{
	pb = PropBayonetTest {};
	pb.started = game::glob<QG_VIEW> ().time;
	pb.step = Step::Waiting;
}

void VR_PropBayonetTest_Frame ()
{
	if (pb.step == Step::Idle)
		return;
	QCPP_VM ();
	if (pb.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > pb.started + giveUp)
		{
			pb = PropBayonetTest {};
			Con_Printf ("propbayonet: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (pb.player);
	qc::VR_PE_HoldStill ();
	pb.frames++;
	if (G->time > pb.caseStart + giveUp)
	{
		Con_Printf ("propbayonet: %s %s timed out at step %d\n", gunName (), caseName (), (int)pb.step);
		check (false, "timed out");
		const int lying = lyingGun ();
		if (lying)
			game::bi::remove (Ent (lying));
		if (pb.held && !Ent (pb.held).ed ()->free)
			game::bi::remove (Ent (pb.held));
		startCase (pb.index + 1);
	}
	else if (pb.step == Step::Drop)
		dropFrame ();
	else if (pb.step == Step::Land)
		landFrame ();
	else if (pb.step == Step::Reach)
		reachFrame ();
	else if (pb.step == Step::Take)
		takeFrame ();
	else if (pb.step == Step::Stab)
		stabFrame ();
	else if (pb.step == Step::Fire)
		fireFrame ();
	else if (pb.step == Step::LetGo)
		letGoFrame ();
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
