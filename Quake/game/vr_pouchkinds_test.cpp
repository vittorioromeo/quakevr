// vr_pouchkinds_test.cpp -- vr_reload_test 56 (any map, immersive reloading; pouch: his notes e1m1_2026-11-30_17-17-46
// "only if the player actually is holding ammos of different types, then the division should take place" and
// e1m2_2026-11-30_17-20-17 "a tiny little bit of extra leniency ... but not too much").
//   An empty nailgun in the main hand: with plain nails only the pouch is whole (no left half; its magazines drawn in
//   slots); with lava nails too it splits in halves; with lava nails alone it is whole again, lava magazines. Then the
//   reload straight from the pouch: the well's load point above a drawn magazine's top by more than the new contact
//   (vr_reload_pouch_mag_contact) does nothing; just past the old one (6 cm, 45 deg) and inside the new: seated.
//   pouchspeed: the reserve full and the pouch split, the gun's own magazine goes back at once (nails, the
//   thunderbolt's cells); a second over full, and a loose shell at full, are refused.
// Synchronous (one impulse 125); ends on its verdict line "pouchkinds: N passed, M failed".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_reload.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_pouchkinds_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::Str;

constexpr float pkHandMain = 1.0f;
constexpr float pkWidNailgun = 6.0f;
constexpr float pkWidLightning = 11.0f; // (WID_LIGHTNING)
constexpr float pkOldContactCm = 6.0f; // vr_reload_pouch_mag_contact's default before (pouch, 2026-12-01)
constexpr float pkOldAngleDeg = 45.0f; // vr_reload_pouch_mag_angle's default before
constexpr float pkEdgeCm = 0.5f;       // past the old tolerance by this much (and 2 deg)

void pkCheck (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str (Str::engine (what)));
}

void pkPouch (const Ent& p, float nails, float lava)
{
	QCPP_VM ();
	p.set (&qfields::ammo_nails, nails);
	p.set (&qfields::ammo_lava_nails, lava);
	qc::VR_Reload_PlayerFrame ();
	Con_Printf ("pouchkinds: %g nails, %g lava: pouch kind %g (%g), left half %g (%g)\n",
	            nails,
	            lava,
	            p->vr_pouch_kind,
	            p->vr_pouch_count,
	            p->vr_pouch_kind2,
	            p->vr_pouch_count2);
}

// A round as the off hand holds it (carried by p: VR_Reload_LetGo's), returned.
constexpr float pkHandOff = 0.0f;
Ent pkHeld (const Ent& p, const Ent& r)
{
	QCPP_VM ();
	r.set (&qfields::carry_player, p);
	return r;
}

// The well's load point `upCm` above the pouch's first drawn magazine's top, its axis `deg` off the magazines' way;
// then one pouch frame. Whether the gun took a magazine.
bool pkTouch (const Ent& p, float upCm, float deg)
{
	QCPP_VM ();
	const float n = qc::VR_Reload_PouchMagCount (p,
	                                             pkWidNailgun,
	                                             qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (p),
	                                                                                   qc::VR_Reload_KindAid (Ent (p),
	                                                                                                          pkHandMain,
	                                                                                                          0.0f)));
	const glm::vec3 up = qbi::normalize (p->ammopouchz);
	const glm::vec3 side = qbi::normalize (p->ammopouchy);
	const glm::vec3 top = qc::VR_Reload_PouchMagTop (Ent (p), pkWidNailgun, 0.0f, n);
	const float rad = deg * 0.0174533f;
	p.set (&qfields::loadportpos, top + up * (upCm * qc::VRMetersToUnits () / 100.0f));
	p.set (&qfields::loadportaxis, up * qbi::cos (rad) + side * qbi::sin (rad));
	p.set (&qfields::mainhand_hotspot, 0.0f);
	p.set (&qfields::vr_pouch_touch, 0.0f);
	p.set (&qfields::vr_readytime, 0.0f);
	qc::VR_Reload_PouchFrame (pkHandMain);
	const float clip = qc::VRGetEntWeaponClip (Ent (p), pkHandMain);
	Con_Printf ("pouchkinds: well %.1f cm above magazine 0 of %g, %.0f deg off: clip %g\n", upCm, n, deg, clip);
	return clip > 0.0f;
}
namespace bi = game::bi;
} // namespace

namespace qc
{
void VR_PouchKinds_Test ()
{
	QCPP_VM ();
	const Ent p = game::self ();
	VR_Test_BeginFlags (Str::engine ("pouchkinds"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	VR_AMT_Save (game::self ());
	const float nails0 = p->ammo_nails, lava0 = p->ammo_lava_nails;
	if (qveq (p->ammopouchz, glm::vec3 (0.0f)))
	{
		pkCheck (false, "an ammo pouch (vr_reload_mode 3, a VR player)");
		VR_AMT_Restore (game::self ());
		VR_Test_Verdict ();
		return;
	}
	VRGiveEntWeapon (p, 0.0f, 0.0f, 0.0f, 0.0f); // (the off hand empty)
	VR_AMT_Give (game::self (), pkHandMain, pkWidNailgun, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 0.0f); // (QVR_WPNFLAG_NOMAG: empty)
	pkCheck (VR_Reload_AmmoByMag (p, pkHandMain) != 0.0f, "ready: an empty nailgun, its ammo by its magazine");

	pkPouch (p, 50.0f, 0.0f);
	pkCheck (p->vr_pouch_kind == 2.0f && p->vr_pouch_kind2 == 0.0f && p->vr_pouch_count == 50.0f,
	         "plain nails only: the pouch whole, nailgun magazines (no left half)");
	pkCheck (VR_Reload_PouchMagDist (p, pkHandMain, p->ammopouchpos) >= 0.0f,
	         "plain nails only: its magazines drawn in their slots");

	pkPouch (p, 50.0f, 30.0f);
	pkCheck (p->vr_pouch_kind == 2.0f && p->vr_pouch_kind2 == 10.0f && p->vr_pouch_count2 == 30.0f,
	         "lava nails too: the pouch in halves (lava left)");
	pkCheck (VR_Reload_PouchMagDist (p, pkHandMain, p->ammopouchpos) < 0.0f, "in halves: no slots");

	pkPouch (p, 0.0f, 30.0f);
	pkCheck (p->vr_pouch_kind == 10.0f && p->vr_pouch_kind2 == 0.0f && p->vr_pouch_count == 30.0f,
	         "lava nails only: the pouch whole, lava magazines");
	pkCheck (VR_Reload_PouchKind (0.0f) == VR_Reload_KindAid (p, pkHandMain, 1.0f),
	         "lava nails only: the off hand takes a lava magazine");

	pkPouch (p, 50.0f, 0.0f);
	const float contact = qbi::cvar_hget (G->cvarh_vr_reload_pouch_mag_contact);
	const float angle = qbi::cvar_hget (G->cvarh_vr_reload_pouch_mag_angle);
	Con_Printf ("pouchkinds: magazine contact %g cm (was %g), angle %g deg (was %g)\n", contact, pkOldContactCm, angle, pkOldAngleDeg);
	pkCheck (!pkTouch (p, contact + 1.0f, 0.0f), "past the contact: no reload (not too lenient)");
	pkCheck (pkTouch (p, pkOldContactCm + pkEdgeCm, pkOldAngleDeg + 2.0f),
	         "just past the old tolerance (6.5 cm, 47 deg): the magazine seated straight from the pouch");
	pkCheck (VRGetEntWeaponClip (p, pkHandMain) > 0.0f && p->ammo_nails < 50.0f, "its nails came out of the pouch");

	// pouchspeed (his note vrtesthall_2026-12-04_00-57-11): the reserve full (impulse 9, the holster_ammo scene), the
	// pouch split, the gun's own magazine goes back at once (nails, cells); a second one over full, a loose shell, not.
	const float cells0 = p->ammo_cells, shells0 = p->ammo_shells;
	const float aidN = VR_Reload_KindAid (p, pkHandMain, 0.0f);
	const float mostN = VR_MaxAmmo (p, aidN);
	pkPouch (p, mostN, 30.0f);
	pkCheck (p->vr_pouch_kind2 != 0.0f, "full nails and lava: the pouch split");
	const Ent m0 = VR_Reload_MakeRound (pkWidNailgun, aidN, 24.0f, p->origin, glm::vec3 (0.0f));
	const bool m0In = VR_Reload_Refund (p, m0, pkHandOff) != 0.0f;
	pkCheck (!m0In && p->ammo_nails == mostN, "nails full: a magazine lying about (touched, falling in) refused");
	if (!m0In)
	{
		bi::remove (m0);
	}
	const Ent m1 = pkHeld (p, VR_Reload_MakeRound (pkWidNailgun, aidN, 24.0f, p->origin, glm::vec3 (0.0f)));
	pkCheck (VR_Reload_Refund (p, m1, pkHandOff) != 0.0f && p->ammo_nails == mostN + 24.0f,
	         "nails full: the nailgun's own magazine of 24, put back by hand, in the pouch at once");
	const Ent m2 = pkHeld (p, VR_Reload_MakeRound (pkWidNailgun, aidN, 24.0f, p->origin, glm::vec3 (0.0f)));
	const bool m2In = VR_Reload_Refund (p, m2, pkHandOff) != 0.0f;
	pkCheck (!m2In && p->ammo_nails == mostN + 24.0f, "a second magazine over full: refused (one magazine over at most)");
	if (!m2In)
	{
		bi::remove (m2);
	}
	const float mostS = VR_MaxAmmo (p, 1.0f); // (AID_SHELLS)
	p.set (&qfields::ammo_shells, mostS);
	const Ent s1 = pkHeld (p, VR_Reload_MakeRound (0.0f, 1.0f, 1.0f, p->origin, glm::vec3 (0.0f)));
	const bool s1In = VR_Reload_Refund (p, s1, pkHandOff) != 0.0f;
	pkCheck (!s1In && p->ammo_shells == mostS, "shells full: a loose shell refused (the most kept)");
	if (!s1In)
	{
		bi::remove (s1);
	}
	VR_AMT_Give (game::self (), pkHandMain, pkWidLightning, 0.0f, 0.0f);
	const float aidC = VR_Reload_KindAid (p, pkHandMain, 0.0f);
	const float mostC = VR_MaxAmmo (p, aidC);
	p.set (&qfields::ammo_cells, mostC);
	const Ent c1 = pkHeld (p, VR_Reload_MakeRound (pkWidLightning, aidC, 20.0f, p->origin, glm::vec3 (0.0f)));
	pkCheck (VR_Reload_Refund (p, c1, pkHandOff) != 0.0f && p->ammo_cells == mostC + 20.0f,
	         "cells full: the thunderbolt's own magazine back in the pouch at once");
	Con_Printf ("pouchkinds: nails aid %g most %g, cells aid %g most %g, shells most %g\n", aidN, mostN, aidC, mostC, mostS);
	p.set (&qfields::ammo_cells, cells0);
	p.set (&qfields::ammo_shells, shells0);

	VRGiveEntWeapon (p, pkHandMain, 0.0f, 0.0f, 0.0f);
	p.set (&qfields::ammo_nails, nails0);
	p.set (&qfields::ammo_lava_nails, lava0);
	VR_AMT_Restore (game::self ());
	VR_Test_Verdict ();
}
} // namespace qc
#endif // QVR_TESTS
