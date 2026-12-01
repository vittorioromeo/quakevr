// vr_embedghost_test.cpp -- vr_systems_test 22 (any open floor: embedghost, his VR notes vrtesthall_2026-11-30_17-36-25
// and 17-43-51: a super shotgun or heavy revolver stuck in an enemy by its bayonet, its eject button pressed, left "some
// sort of ghost" gun in the hand that could not fire and stayed after letting go; the revolver's cylinder did not visibly
// open on the first press).
//   For every gun that takes a bayonet (test 97's list, the AD Plasma Gun aside: the thunderbolt again), VR: the gun given
//   with a bayonet on, stabbed into a grunt by the mock hand (VR_EH_Blow) so it sticks and the hand holds it; the eject
//   button pressed and let go; then the hand holds no second gun (its weapon none, its model the empty hand's from before
//   the press, the view drawing no gun in it), the super shotgun broken open where it is stuck, the heavy revolver's
//   cylinder swung out on that first press and drawn swung out where it is stuck (weapondrawnpose 60); the grip let go:
//   the hand empty, nothing drawn in it, the gun still stuck.
// Runs over frames (VR_EmbedGhostTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// "embedghost: N passed, M failed"; a gun's give-up after giveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_embed.h"
#include "decls/weapons.h"
#include "gview/vr_embedghost_test.h"
#include "game_fields.h"
#include "game_ent.h"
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

constexpr float giveUp = 6.0f; // s of game time a gun's case may take
constexpr float stabSpeed = 6.0f; // m/s: the mock hand's stab (test 77's)
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float attBayonet = 1.0f; // QC VR_ATT_BAYONET
constexpr float widSsg = 5.0f; // QC WID_SUPER_SHOTGUN
constexpr float widRevolver = 31.0f; // QC WID_REVOLVER
constexpr int ssgOpenFlag = 32; // QC QVR_WPNFLAG_SSG_OPEN
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float swungOut = 45.0f; // degrees: the revolver's crane drawn at least this far out (rvSwingOut 95 when there)
constexpr int pressFrames = 6; // frames the eject button is held (the mock's press seen by the reload frame)
constexpr int drawnFrames = 8; // frames for the view to draw what the server has (a frame or two in a listen game)
constexpr int swingFrames = 72; // frames the crane may take to swing out (1 s at 72 fps: it swings out in ~0.3 s)
constexpr int letGoFrames = 72; // frames the hand may take to let go
// test 97's guns (VR_AER_Wid): 0 shotgun, 1 super shotgun, 2 nailgun, 3.. 7 thunderbolt .. revolver (4 the AD Plasma
// Gun: skipped, the thunderbolt with an upgrade), 8.. 10 the grenade launcher, proximity gun, rocket launcher
constexpr int guns[] = {0, 1, 2, 3, 5, 6, 7, 8, 9, 10};
constexpr int gunCount = sizeof (guns) / sizeof (guns[0]);

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game (its verdict lines are broadcast)
	Stab, // the mock hand's stab (VR_EH_Blow's states)
	Press, // the eject button held
	Settle, // let up: until the view draws what it did
	LetGo, // the grip let go: until the hand is off it
};

// the case running (not saved: a test's own)
struct EmbedGhostTest
{
	Step step = Step::Idle;
	float started = 0.0f, caseStart = 0.0f;
	int player = 0, gun = 0, held = 0, model0 = 0, frames = 0, presses = 0;
	float wid = 0.0f, flat0 = 0.0f, flags0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f, embed0 = 0.0f, efire0 = 0.0f;
};
EmbedGhostTest eg;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

glm::vec3 probe ()
{
	QCPP_VM ();
	return bi::weapondrawnpose (Ent (eg.player), handMain, 60.0f);
}

void finish ()
{
	QCPP_VM ();
	const Ent p (eg.player);
	if (p)
	{
		p.set (&qfields::vr_flatscreen, eg.flat0);
		p.set (&qfields::flags, eg.flags0);
	}
	Cvar_SetValue ("vr_hit_stagger", eg.stagger0);
	Cvar_SetValue ("vr_melee_push", eg.push0);
	Cvar_SetValue ("vr_embed", eg.embed0);
	Cvar_SetValue ("vr_embed_fire", eg.efire0);
	Cbuf_AddText ("-grabmain\nvr_mock_hand_to_absolute 0\n");
	if (G->vr_et_m != G->world)
		game::bi::remove (G->vr_et_m);
	G->vr_et_m = G->world;
	eg = EmbedGhostTest {};
	qc::VR_Test_Verdict ();
}

// gun `i` of `guns` next: VR_EH_Blow's state 0 puts you home, a fresh grunt ahead, the grip pressed
void startGun (int i)
{
	QCPP_VM ();
	if (G->vr_et_m != G->world)
		game::bi::remove (G->vr_et_m);
	G->vr_et_m = G->world;
	if (i >= gunCount)
	{
		finish ();
		return;
	}
	eg.gun = i;
	eg.wid = qc::VR_AER_Wid ((float)guns[i]);
	eg.held = 0;
	eg.caseStart = G->time;
	qc::VR_ET_To (0.0f);
	eg.step = Step::Stab;
}

const char* gunName ()
{
	return qc::WeaponIdToWeaponName (eg.wid).c_str ();
}

// the hand's state after the press (`after`) or after letting go
void handChecks (bool letGo)
{
	QCPP_VM ();
	const Ent p (eg.player);
	const glm::vec3 pr = probe ();
	const Str model = p->weaponmodel;
	Con_Printf ("embedghost: %s %s (press %d): hand weapon %g, model %s (was %s), drawn: revolver swing %.1f for entity %g, a gun in the hand %g\n",
	            gunName (),
	            letGo ? "let go" : "eject pressed",
	            eg.presses,
	            p->weapon,
	            model.c_str (),
	            Str (eg.model0).c_str (),
	            pr.x,
	            pr.y,
	            pr.z);
	check (p->weapon == 0.0f && model.id () == eg.model0,
	       letGo ? "let go: the hand is empty, its own model (no ghost gun)"
	             : "eject pressed: the hand holds no second gun");
	check (pr.z == 0.0f,
	       letGo ? "let go: the view draws no gun in the hand" : "eject pressed: the view draws no gun in the hand");
}

void stabFrame ()
{
	QCPP_VM ();
	const Ent p (eg.player);
	const float was = G->vr_et_s;
	const float done = qc::VR_EH_Blow (eg.wid, stabSpeed, 0.0f, 0.0f, G->time - G->vr_et_t0);
	if (was == 1.0f && G->vr_et_s == 2.0f)
	{
		// given (VR_EH_Give): its bayonet on, as test 97's VR_AER_Frame puts it
		const Ent rec (qc::VRGetEntWeaponInst (p, handMain));
		rec.set (&qfields::wi_attach, attBayonet);
		p.set (&qfields::weaponmodel, qc::VR_Attach_HandModel (p, handMain));
		qc::W_SetCurrentAmmoFor (game::self (), handMain);
	}
	if (done == 0.0f)
		return;
	const game::Ent w = qc::VR_EH_Blade (game::self ());
	Con_Printf ("embedghost: %s stabbed: %s\n", gunName (), w ? "stuck, held" : "not stuck");
	check (w.ofs () != 0 && qc::VR_PropFire_Held (p, handMain) == w,
	       "the gun with its bayonet stabbed in sticks, the hand drives it");
	if (!w)
	{
		startGun (eg.gun + 1);
		return;
	}
	eg.held = w.ofs ();
	eg.model0 = p->weaponmodel.id ();
	Cbuf_AddText ("vr_mock_button main secondary 1\n");
	eg.presses = 1;
	eg.frames = 0;
	eg.step = Step::Press;
}

void settleFrame ()
{
	QCPP_VM ();
	const Ent w (eg.held);
	const bool rv = eg.wid == widRevolver;
	const glm::vec3 pr = probe ();
	if (eg.frames < drawnFrames || (rv && eg.presses == 1 && pr.x < swungOut && eg.frames < swingFrames))
		return;
	handChecks (false);
	if (eg.presses == 1)
	{
		if (eg.wid == widSsg)
			check (((int)w->weaponflags & ssgOpenFlag) != 0, "the super shotgun stuck: broken open where it is");
		if (rv)
		{
			const Ent rec = w.ent (&qfields::weaponinst);
			check (rec && rec->wi_rv_open != 0.0f, "the heavy revolver stuck: its cylinder swings out on the first press");
			check (pr.y == (float)NUM_FOR_EDICT (w.ed ()) && pr.x >= swungOut,
			       "the heavy revolver stuck: drawn swung out where it is stuck");
		}
		// the second press (his: the revolver's, where the ghost showed): the same hand checks after it
		Cbuf_AddText ("vr_mock_button main secondary 1\n");
		eg.presses = 2;
		eg.frames = 0;
		eg.step = Step::Press;
		return;
	}
	Cbuf_AddText ("-grabmain\n");
	eg.frames = 0;
	eg.step = Step::LetGo;
}

void letGoFrame ()
{
	QCPP_VM ();
	const bool off = qc::VR_EH_Blade (game::self ()).ofs () == 0;
	if (!off && eg.frames < letGoFrames)
		return;
	if (off && eg.frames < drawnFrames)
		return; // (the view a few frames on)
	check (off, "the grip let go: the hand is off the stuck gun");
	handChecks (true);
	const Ent w (eg.held);
	check (!w.ed ()->free && qc::VR_AxeStick_IsStuck (w) != 0.0f, "let go: the gun stays stuck");
	if (!w.ed ()->free)
		game::bi::remove (w);
	startGun (eg.gun + 1);
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("embedghost"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	eg.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (eg.player);
	eg.flat0 = p->vr_flatscreen;
	eg.flags0 = p->flags;
	eg.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	eg.push0 = Cvar_VariableValue ("vr_melee_push");
	eg.embed0 = Cvar_VariableValue ("vr_embed");
	eg.efire0 = Cvar_VariableValue ("vr_embed_fire");
	p.set (&qfields::vr_flatscreen, 0.0f);
	p.set (&qfields::flags, (float)((int)eg.flags0 | flGodNotarget));
	Cvar_Set ("vr_embed", "1");
	Cvar_Set ("vr_embed_fire", "1");
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	Cbuf_AddText ("vr_mock_hand_to_absolute 1\n");
	G->vr_eh_home = p->origin;
	G->vr_eh_givecmd = Str ();
	G->vr_ee_target = G->world;
	G->vr_eh_ahead = 0.0f;
	G->vr_eh_down = 0.0f;
	G->vr_eh_along = 0.0f;
	G->vr_et_m = G->world;
	startGun (0);
}
} // namespace

namespace qc
{
void VR_EmbedGhostTest_Start ()
{
	eg = EmbedGhostTest {};
	eg.started = game::glob<QG_VIEW> ().time;
	eg.step = Step::Waiting;
}

void VR_EmbedGhostTest_Frame ()
{
	if (eg.step == Step::Idle)
		return;
	QCPP_VM ();
	if (eg.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > eg.started + giveUp)
		{
			eg = EmbedGhostTest {};
			Con_Printf ("embedghost: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (eg.player);
	if (G->vr_et_m != G->world && G->vr_et_m->health > 0.0f)
		G->vr_et_m.set (&qfields::health, 1000.0f); // (stabbed, never killed)
	qc::VR_PE_HoldStill ();
	eg.frames++;
	if (G->time > eg.caseStart + giveUp)
	{
		Con_Printf ("embedghost: %s timed out at step %d\n", gunName (), (int)eg.step);
		check (false, "timed out");
		Cbuf_AddText ("vr_mock_button main secondary 0\n");
		if (eg.held && !Ent (eg.held).ed ()->free)
			game::bi::remove (Ent (eg.held));
		startGun (eg.gun + 1);
	}
	else if (eg.step == Step::Stab)
		stabFrame ();
	else if (eg.step == Step::Press && eg.frames >= pressFrames)
	{
		Cbuf_AddText ("vr_mock_button main secondary 0\n");
		eg.frames = 0;
		eg.step = Step::Settle;
	}
	else if (eg.step == Step::Settle)
		settleFrame ();
	else if (eg.step == Step::LetGo)
		letGoFrame ();
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
