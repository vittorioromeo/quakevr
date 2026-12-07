// vr_sysweap2_test.cpp -- vr_systems_test 76 (sysweap2, archive/ROUND26.md "sysweap2"): one loader for guns nobody holds (systems
// audit B top 6 / Thrown 11): each verb on a gun lying ahead of the player, through the in-hand code with that gun on his
// other hand for the call (vr_reload.cpp FreeGunOnHand). Synchronous: every check in one server frame, the guns removed
// and the player's fields put back after. Any map's start (e1m1: the hands empty).
//   revolver  a round dropped (loose) into the open lying revolver's cylinder loads; into the shut one it doesn't
//   ssg       a hit from above on a lying super shotgun's barrels breaks it open; a hit from below shuts it
//   pull      an empty hand closing on a lying nailgun's magazine (its outer half) and drawing back pulls it out into the
//             hand (the gun's flags and record: out); the gun stays where it lies
//   attach    a loose bayonet carried to a lying shotgun's muzzle goes on (its record's wi_attach)
//   load      a shotgun shell held at a lying shotgun's load port loads by the one loader (reloadFreeLoad)
//   loadBeside, ssgBeside, revolverBeside (rvweap M8) two of a kind lying side by side, one full / shut / the other's:
//             the shell, the hit, the push from below work the one the hand is at, whichever the server finds first
// Ends on its verdict line ("sysweap2: N passed, M failed"). Written on game_ent.h. A test file: built only with the tests
// (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_reload.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "gview/vr_sysweap2_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "cvar.h"
#include "decls/vr_util.h"
#include "vr_mpwpnhands.h"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float handOff = 0.0f; // QC cVR_OffHand
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float widShotgun = 4.0f, widSsg = 5.0f, widNailgun = 6.0f, widRevolver = 31.0f; // QC WID_*
constexpr int flagSsgOpen = 32; // QVR_WPNFLAG_SSG_OPEN
constexpr float hitSpeed = 6.0f; // m/s: a hand's strike (above vr_reload_ssg_hit_*_speed)
constexpr float pullBack = 24.0f; // units a gripping hand draws back from the gun: past the magazine's length

int noMag () // QVR_WPNFLAG_NOMAG
{
	QCPP_VM ();
	return (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
}

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

// The player's main hand's fields the verbs set, put back after.
struct MainHand
{
	glm::vec3 pos, vel;
	float bits, grab, release, pull;
	explicit MainHand (const Ent p) :
	    pos (p->handpos),
	    vel (p->handvel),
	    bits (p->vrbits0),
	    grab (p->mainhand_lastgrabtime),
	    release (p->mainhand_lastreleasetime),
	    pull (p->vr_mag_pull)
	{
	}
	void restore (const Ent p) const
	{
		p.set (&qfields::handpos, pos);
		p.set (&qfields::handvel, vel);
		p.set (&qfields::vrbits0, bits);
		p.set (&qfields::mainhand_lastgrabtime, grab);
		p.set (&qfields::mainhand_lastreleasetime, release);
		p.set (&qfields::vr_mag_pull, pull);
	}
};

// A gun of weapon id `wid` lying still ahead of `p` (flat, along his yaw), its record fresh.
Ent lyingGun (const Ent p, float wid)
{
	QCPP_VM ();
	bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
	const glm::vec3 from = p->origin + G->v_forward * 40.0f;
	const Ent w = qc::VR_ET_ThrowSword (p, wid, from, glm::vec3 (0.0f), G->v_forward, 0.0f);
	if (w == G->world)
		return w;
	w.set (&qfields::velocity, glm::vec3 (0.0f));
	w.set (&qfields::angles, glm::vec3 (0.0f, p->v_angle.y, 0.0f));
	return w;
}

void drop (const Ent e)
{
	if (e.ofs () && !e.ed ()->free)
		bi::remove (e);
}

// A loose round (wid 0) for gun `w` with its reference at `at`, along `axis` (its way in).
Ent roundAt (const Ent w, const glm::vec3& at, const glm::vec3& axis)
{
	QCPP_VM ();
	const Ent r = qc::VR_Reload_MakeRound (0.0f, qc::WeaponIdToAmmoId (E (w)->weapon, 0.0f), 1.0f, at, glm::vec3 (0.0f));
	if (r == G->world)
		return r;
	r.set (&qfields::angles, bi::vectoangles (axis));
	bi::setorigin (r, E (r)->origin + (at - qc::VR_Reload_RoundRef (r)));
	r.set (&qfields::vr_ammo_fresh_at, 0.0f);
	r.set (&qfields::vr_ammo_front, 0.0f);
	r.set (&qfields::velocity, glm::vec3 (0.0f));
	return r;
}

void revolver (const Ent p)
{
	QCPP_VM ();
	const Ent w = lyingGun (p, widRevolver);
	if (w == G->world)
	{
		check (false, "revolver: a revolver lying ahead");
		return;
	}
	const Ent rec (E (w)->weaponinst);
	rec.set (&qfields::wi_clip, 0.0f);
	float loaded[2] {};
	for (int open = 0; open < 2; open++)
	{
		rec.set (&qfields::wi_rv_open, (float)open);
		rec.set (&qfields::wi_clip, 0.0f);
		bi::loadportof (w, open ? 95.0f : 0.0f);
		const Ent r = roundAt (w, E (w)->loadportpos, E (w)->loadportaxis);
		qc::VR_Reload_PropRound (w, r);
		loaded[open] = E (rec)->wi_clip;
		drop (r);
	}
	Con_Printf ("sysweap2: revolver: a round dropped into it shut: clip %g; open: clip %g\n", loaded[0], loaded[1]);
	check (loaded[0] == 0.0f, "revolver: a round dropped at the shut lying revolver's port doesn't load (control)");
	check (loaded[1] == 1.0f, "revolver: a round dropped into the open lying revolver's cylinder loads");
	drop (w);
}

// The main hand put at `at` moving `vel` (m/s), the off hand's gun put on it for the call (reloadFreeSsgFrame).
bool ssgHit (const Ent p, const Ent w, bool fromAbove)
{
	QCPP_VM ();
	const bool open = (int)E (w)->weaponflags & flagSsgOpen;
	const float k = (float)(int)(open ? qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle) : 0.0f) * 4.0f;
	const glm::vec3 port = bi::weapondrawnpose (w, k, 66.0f);
	const glm::vec3 muzzle = bi::weapondrawnpose (w, 0.0f, 6.0f);
	glm::vec3 along = muzzle - port;
	if (open) // (its barrels turned down: SsgHit's line)
	{
		bi::makevectors (glm::vec3 (0.0f, E (w)->angles.y, 0.0f));
		const float a = qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle) / 57.2958f;
		along = qbi::normalize (G->v_forward * qbi::cos (a) - G->v_up * qbi::sin (a)) * qbi::vlen (muzzle - port);
	}
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	const float side = fromAbove ? 1.0f : -1.0f;
	p.set (&qfields::handpos, port + along * 0.8f + up * (2.0f * side));
	p.set (&qfields::handvel, up * (-hitSpeed * side));
	qc::reloadFreeSsgFrame (handMain);
	return ((int)E (w)->weaponflags & flagSsgOpen) != 0;
}

void ssg (const Ent p)
{
	QCPP_VM ();
	const Ent w = lyingGun (p, widSsg);
	if (w == G->world)
	{
		check (false, "ssg: a super shotgun lying ahead");
		return;
	}
	const MainHand hand (p);
	const float loaded0 = p->vr_ssg_loaded;
	p.set (&qfields::vr_ssg_loaded, -100.0f);
	w.set (&qfields::weaponflags, (float)((int)E (w)->weaponflags & ~flagSsgOpen));
	p.set (&qfields::handvel, glm::vec3 (0.0f));
	qc::reloadFreeSsgFrame (handMain);
	const bool still = ((int)E (w)->weaponflags & flagSsgOpen) != 0;
	const bool broke = ssgHit (p, w, true);
	ssgHit (p, w, false); // (from below on the open one: shuts it)
	const bool shut = !((int)E (w)->weaponflags & flagSsgOpen);
	hand.restore (p);
	p.set (&qfields::vr_ssg_loaded, loaded0);
	Con_Printf ("sysweap2: ssg: a still hand opens it %d; a hit from above opens it %d; then from below shuts it %d\n",
	            still,
	            broke,
	            shut);
	check (!still, "ssg: a still hand at a lying super shotgun's barrels leaves it shut (control)");
	check (broke, "ssg: a hit from above on a lying super shotgun's barrels breaks it open");
	check (broke && shut, "ssg: a hit from below on the open lying super shotgun shuts it");
	drop (w);
}

void pull (const Ent p)
{
	QCPP_VM ();
	const Ent w = lyingGun (p, widNailgun);
	if (w == G->world)
	{
		check (false, "pull: a nailgun lying ahead");
		return;
	}
	const Ent rec (E (w)->weaponinst);
	rec.set (&qfields::wi_clip, 20.0f);
	w.set (&qfields::weaponflags, (float)((int)E (w)->weaponflags & ~noMag ()));
	glm::vec3 box[4];
	for (int i = 0; i < 4; i++)
		box[i] = bi::weapondrawnpose (w, (float)i, 65.0f);
	if (box[1] == glm::vec3 (0.0f))
	{
		check (false, "pull: the lying nailgun's magazine box (its model's)");
		drop (w);
		return;
	}
	const MainHand hand (p);
	const glm::vec3 origin0 = E (w)->origin;
	const glm::vec3 base = box[0] - box[1] * 0.8f; // (its outer half)
	p.set (&qfields::handvel, glm::vec3 (0.0f));
	p.set (&qfields::handpos, base);
	p.set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
	p.set (&qfields::mainhand_lastgrabtime, G->time);
	p.set (&qfields::vrbits0, (float)((int)p->vrbits0 | (int)G->FL_CLIENT_)); // (the main hand gripping)
	const bool started = qc::reloadFreePullFrame (handMain);
	const bool gripped = ((int)p->vr_mag_pull & 2) != 0;
	const glm::vec3 out = -qbi::normalize (box[1]);
	for (int i = 1; i <= 4; i++)
	{
		p.set (&qfields::handpos, base + out * (pullBack * (float)i / 4.0f));
		qc::reloadFreePullFrame (handMain);
	}
	const Ent m = qc::VR_Carry_Held (p, handMain);
	const bool inHand = m != G->world && E (m)->vr_ammo_wid == widNailgun;
	const bool gunOut = ((int)E (w)->weaponflags & noMag ()) != 0;
	const float clip = E (rec)->wi_clip;
	const bool stays = qbi::vlen (E (w)->origin - origin0) < 1.0f && !w.ed ()->free;
	if (m != G->world)
		qc::VR_Hand_Release (p, handMain, Str::engine ("test"));
	drop (m);
	hand.restore (p);
	Con_Printf (
	    "sysweap2: pull: ran %d, gripped %d; drawn back: a magazine in the hand %d, the gun's out %d (clip %g), it "
	    "stays %d\n",
	    started,
	    gripped,
	    inHand,
	    gunOut,
	    clip,
	    stays);
	check (started && gripped, "pull: an empty hand closing on a lying nailgun's magazine grips it");
	check (inHand && gunOut, "pull: drawn back, the magazine comes out of the lying gun into the hand");
	check (stays, "pull: the gun stays where it lies");
	drop (w);
}

void attach (const Ent p)
{
	QCPP_VM ();
	const Ent w = lyingGun (p, widShotgun);
	if (w == G->world)
	{
		check (false, "attach: a shotgun lying ahead");
		return;
	}
	const Ent rec (E (w)->weaponinst);
	rec.set (&qfields::wi_attach, 0.0f);
	const glm::vec3 muzzle = bi::weapondrawnpose (w, 0.0f, 6.0f);
	const Ent b = bi::spawn ();
	{
		const game::SelfScope scope (b);
		qc::vr_bayonet (b);
	}
	bi::setorigin (b, muzzle);
	b.set (&qfields::angles, E (w)->angles);
	b.set (&qfields::vr_att_fresh, 0.0f);
	const MainHand hand (p);
	p.set (&qfields::handpos, muzzle);
	qc::VR_Carry_Start (p, handMain, b);
	bi::setorigin (b, muzzle);
	const bool ran = qc::reloadFreeAttachFrame (p);
	const float on = E (rec)->wi_attach;
	if (qc::VR_Carry_Held (p, handMain) == b)
		qc::VR_Hand_Release (p, handMain, Str::engine ("test"));
	drop (b);
	hand.restore (p);
	Con_Printf ("sysweap2: attach: ran %d, its record's attachment %g\n", ran, on);
	check (ran && on != 0.0f, "attach: a loose bayonet brought to a lying shotgun's muzzle goes on");
	drop (w);
}

void load (const Ent p)
{
	QCPP_VM ();
	const Ent w = lyingGun (p, widShotgun);
	if (w == G->world)
	{
		check (false, "load: a shotgun lying ahead");
		return;
	}
	const Ent rec (E (w)->weaponinst);
	rec.set (&qfields::wi_clip, 0.0f);
	const glm::vec3 port = bi::weapondrawnpose (w, 0.0f, 66.0f);
	const glm::vec3 axis = bi::weapondrawnpose (w, 1.0f, 66.0f);
	const MainHand hand (p);
	const Ent r = roundAt (w, port, axis);
	p.set (&qfields::handpos, port);
	qc::VR_Carry_Start (p, handMain, r);
	bi::setorigin (r, E (r)->origin + (port - qc::VR_Reload_RoundRef (r)));
	const float gone = qc::reloadFreeLoad (handMain, r);
	const float clip = E (rec)->wi_clip;
	if (!r.ed ()->free && qc::VR_Carry_Held (p, handMain) == r)
		qc::VR_Hand_Release (p, handMain, Str::engine ("test"));
	drop (r);
	hand.restore (p);
	Con_Printf ("sysweap2: load: a shell held at the lying shotgun's port: %g, clip %g\n", gone, clip);
	check (clip == 1.0f, "load: a shell held at a lying shotgun's load port loads it (the one loader)");
	drop (w);
}

// rvweap M8 (review_gemini_1204): a second gun of the same kind lying `side` units to the right of `w`.
Ent besideGun (const Ent p, const Ent w, float wid, float side)
{
	QCPP_VM ();
	const Ent g = lyingGun (p, wid);
	if (g == G->world)
		return g;
	bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
	bi::setorigin (g, E (w)->origin + G->v_right * side);
	return g;
}

// rvweap M8: two shotguns side by side, one full: a shell held at the other's port loads that one, whichever of the two
// the server finds first (the full one's port within reach used to answer for both: a tap, nothing loaded).
void loadBeside (const Ent p)
{
	QCPP_VM ();
	int loaded = 0;
	for (int order = 0; order < 2; order++)
	{
		const Ent a = lyingGun (p, widShotgun);
		const Ent b = a != G->world ? besideGun (p, a, widShotgun, 10.0f) : a;
		if (b == G->world)
		{
			check (false, "loadBeside: two shotguns lying ahead");
			drop (a);
			return;
		}
		const Ent full = order ? b : a;
		const Ent empty = order ? a : b;
		const Ent fullRec (E (full)->weaponinst);
		fullRec.set (&qfields::wi_clip, qc::VR_ClipSizeOf (p, widShotgun, fullRec));
		const Ent rec (E (empty)->weaponinst);
		rec.set (&qfields::wi_clip, 0.0f);
		const glm::vec3 port = bi::weapondrawnpose (empty, 0.0f, 66.0f);
		const glm::vec3 axis = bi::weapondrawnpose (empty, 1.0f, 66.0f);
		const MainHand hand (p);
		const Ent r = roundAt (empty, port, axis);
		p.set (&qfields::handpos, port);
		qc::VR_Carry_Start (p, handMain, r);
		bi::setorigin (r, E (r)->origin + (port - qc::VR_Reload_RoundRef (r)));
		const float gone = qc::reloadFreeLoad (handMain, r);
		const float clip = E (rec)->wi_clip;
		if (!r.ed ()->free && qc::VR_Carry_Held (p, handMain) == r)
			qc::VR_Hand_Release (p, handMain, Str::engine ("test"));
		drop (r);
		hand.restore (p);
		Con_Printf ("sysweap2: loadBeside: the full one %s (entities %d, %d): %g, the empty one's clip %g\n",
		            order ? "second" : "first",
		            a.ofs (),
		            b.ofs (),
		            gone,
		            clip);
		loaded += clip == 1.0f ? 1 : 0;
		drop (a);
		drop (b);
	}
	check (loaded == 2, "loadBeside: a shell at a lying shotgun's port loads it beside a full one (either found first)");
}

// rvweap M8: two shut super shotguns side by side: a hit from above on one's barrels breaks that one open, the other
// stays shut, whichever the server finds first (the first within reach used to take the hit and miss it).
void ssgBeside (const Ent p)
{
	QCPP_VM ();
	int right = 0;
	const MainHand hand (p);
	const float loaded0 = p->vr_ssg_loaded;
	p.set (&qfields::vr_ssg_loaded, -100.0f);
	for (int order = 0; order < 2; order++)
	{
		const Ent a = lyingGun (p, widSsg);
		const Ent b = a != G->world ? besideGun (p, a, widSsg, 12.0f) : a;
		if (b == G->world)
		{
			check (false, "ssgBeside: two super shotguns lying ahead");
			drop (a);
			break;
		}
		a.set (&qfields::weaponflags, (float)((int)E (a)->weaponflags & ~flagSsgOpen));
		b.set (&qfields::weaponflags, (float)((int)E (b)->weaponflags & ~flagSsgOpen));
		const Ent hit = order ? a : b;
		const Ent other = order ? b : a;
		const bool broke = ssgHit (p, hit, true);
		const bool otherShut = !((int)E (other)->weaponflags & flagSsgOpen);
		Con_Printf ("sysweap2: ssgBeside: the hit one %s: broken open %d, the other shut %d\n",
		            order ? "first" : "second",
		            broke,
		            otherShut);
		right += broke && otherShut ? 1 : 0;
		drop (a);
		drop (b);
	}
	hand.restore (p);
	p.set (&qfields::vr_ssg_loaded, loaded0);
	check (right == 2, "ssgBeside: a hit on one of two lying super shotguns breaks that one open (either found first)");
}

// rvweap M8: two open heavy revolvers side by side: a push from below on one's cylinder shuts that one, the other stays
// open, whichever the server finds first (reloadFreeRevolverFrame: the first within reach used to take the push).
void revolverBeside (const Ent p)
{
	QCPP_VM ();
	int right = 0;
	const MainHand hand (p);
	const float speed = qbi::max_ (2.0f, qbi::cvar_hget (G->cvarh_vr_revolver_close_push_speed) * 1.5f);
	for (int order = 0; order < 2; order++)
	{
		const Ent a = lyingGun (p, widRevolver);
		const Ent b = a != G->world ? besideGun (p, a, widRevolver, 10.0f) : a;
		if (b == G->world)
		{
			check (false, "revolverBeside: two revolvers lying ahead");
			drop (a);
			break;
		}
		Ent (E (a)->weaponinst).set (&qfields::wi_rv_open, 1.0f);
		Ent (E (b)->weaponinst).set (&qfields::wi_rv_open, 1.0f);
		const Ent push = order ? a : b;
		const Ent other = order ? b : a;
		const glm::vec3 port = bi::weapondrawnpose (push, 95.0f * 4.0f, 66.0f);
		const glm::vec3 axis = bi::weapondrawnpose (push, 95.0f * 4.0f + 1.0f, 66.0f);
		const glm::vec3 up (0.0f, 0.0f, 1.0f);
		p.set (&qfields::handpos, port + axis * 0.99f - up * 0.4f); // (just below its cylinder's middle)
		p.set (&qfields::handvel, up * speed);
		qc::reloadFreeRevolverFrame (handMain);
		const bool shut = E (E (push)->weaponinst)->wi_rv_open == 0.0f;
		const bool otherOpen = E (E (other)->weaponinst)->wi_rv_open != 0.0f;
		Con_Printf ("sysweap2: revolverBeside: the pushed one %s: shut %d, the other open %d\n",
		            order ? "first" : "second",
		            shut,
		            otherOpen);
		right += shut && otherOpen ? 1 : 0;
		drop (a);
		drop (b);
	}
	hand.restore (p);
	check (right == 2, "revolverBeside: a push from below on one of two open lying revolvers shuts that one");
}
} // namespace

namespace qc
{
void VR_SysWeap2Test_Start ()
{
	qc::VR_Test_BeginFlags (Str::engine ("sysweap2"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	const Ent p = qc::VR_Player ();
	if (!p)
	{
		check (false, "a player in the game");
		qc::VR_Test_Verdict ();
		return;
	}
	const game::SelfScope scope (p);
	revolver (p);
	ssg (p);
	pull (p);
	attach (p);
	load (p);
	loadBeside (p);
	ssgBeside (p);
	revolverBeside (p);
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
