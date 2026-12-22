// vr_sysauditb2_test.cpp -- vr_systems_test 57 (sysauditB2, archive/ROUND26.md "Systems audit, part B: next to fix"): the fixes
// game code can check in one server frame, its entities removed after. e1m1's start (a gun in the main hand, the off hand
// empty), vr_pouch_grab_button 1 (Trigger).
//   pouchtrig  the main hand's trigger, the gun in the off hand held two-handed: no pouch take starts (the main hand
//              steadies it); not two-handed: it starts (was: only the off hand counted as steadying)
//   point      a loose bayonet (a prop, not a thrown_weapon) flying along its point is point first, flying back not
//              (VR_Throw_PointFirst: was the thrown weapons' attachment alone)
//   ropecut    the same bayonet is sharp at its tip, not behind its hand (axestick::sharpAt, a rope's cut by a blade not in
//              a hand)
//   thrown     a thrown thing's tuning by one lookup (thrownValue): a prop's mass its props.txt mass, a thrown weapon's
//              its weapons.txt w_mass, a weapon no heavy throw's bonus, as before
//   lying      the main hand's gun dropped at his feet, the off hand at the pouch: the pouch serves that gun's kind, not the
//              kind it last served (vr_pouch_aid)
// Ends on its verdict line ("sysauditb2: N passed, M failed"). Written on game_ent.h. A test file: built only with the
// tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_sysauditb2_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/vr_axestick.hpp"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float handOff = 0.0f; // QC cVR_OffHand
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr int bits2hAiming = 1 << 5; // QVR_VRBITS0_2H_AIMING (vr_handgrabutil.cpp's vrbits2hAiming)
constexpr float flySpeed = 400.0f; // units/s: the bayonet's flight for point first
constexpr float heavyMass = 1000.0f; // kg: past any vr_throw_heavy_from
constexpr float nailgunWid = 6.0f; // WID_NAILGUN (its magazines: a kind of its own in the pouch)

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

// A trigger press on the main hand with the gun in the off hand, two-handed or not: whether a pouch take started.
bool mainTakeStarts (const Ent p, bool twoHanded)
{
	QCPP_VM ();
	const float bits = p->vrbits0;
	p.set (&qfields::vrbits0, (float)(twoHanded ? ((int)bits | bits2hAiming) : ((int)bits & ~bits2hAiming)));
	p.set (&qfields::vr_pouch_trig, 0.0f);
	p.set (&qfields::vr_pouch_trig_main, 0.0f);
	p.set (&qfields::button0, 1.0f);
	qc::VR_PouchTrig_Frame (p);
	const bool started = p->vr_pouch_trig_main > 0.0f;
	p.set (&qfields::vrbits0, bits);
	return started;
}

void pouchTrig (const Ent p)
{
	QCPP_VM ();
	const float weapon = p->weapon, weapon2 = p->weapon2, button0 = p->button0, button3 = p->button3;
	const float trig = p->vr_pouch_trig, trigMain = p->vr_pouch_trig_main, trigOff = p->vr_pouch_trig_off;
	// the gun in the off hand, the main hand empty
	p.set (&qfields::weapon2, weapon != 0.0f ? weapon : 1.0f);
	p.set (&qfields::weapon, 0.0f);
	p.set (&qfields::button3, 0.0f);
	const bool steadying = mainTakeStarts (p, true);
	const bool oneHanded = mainTakeStarts (p, false);
	p.set (&qfields::weapon, weapon);
	p.set (&qfields::weapon2, weapon2);
	p.set (&qfields::button0, button0);
	p.set (&qfields::button3, button3);
	p.set (&qfields::vr_pouch_trig, trig);
	p.set (&qfields::vr_pouch_trig_main, trigMain);
	p.set (&qfields::vr_pouch_trig_off, trigOff);
	Con_Printf ("sysauditb2: pouchtrig: a take started steadying %d, not steadying %d\n", steadying, oneHanded);
	check (!steadying, "pouchtrig: the main hand steadying the off hand's gun starts no pouch take on its trigger");
	check (oneHanded, "pouchtrig: the same press with the gun one-handed starts a take (control)");
}

void bayonet (const Ent p)
{
	QCPP_VM ();
	const Ent b = bi::spawn ();
	{
		const game::SelfScope as {b};
		qc::vr_bayonet (b);
	}
	bi::setorigin (b, p->origin + glm::vec3 (0.0f, 0.0f, 48.0f));
	glm::vec3 hand {0.0f}, tip {0.0f}, line {0.0f};
	const bool has = qvr::axestick::pointLine (b.ed (), hand, tip);
	const glm::vec3 way = has ? qbi::normalize (tip - hand) : glm::vec3 (1.0f, 0.0f, 0.0f);
	b.set (&qfields::velocity, way * flySpeed);
	const bool first = qc::VR_Throw_PointFirst (b, G->world) != 0.0f;
	b.set (&qfields::velocity, -way * flySpeed);
	const bool back = qc::VR_Throw_PointFirst (b, G->world) != 0.0f;
	b.set (&qfields::velocity, glm::vec3 (0.0f));
	const bool sharpTip = qvr::axestick::sharpAt (b.ed (), tip, line);
	const bool sharpBehind = qvr::axestick::sharpAt (b.ed (), hand - (tip - hand) * 0.5f, line);
	Con_Printf ("sysauditb2: point: a point line %d, point first %d, flying back %d; ropecut: sharp at its tip %d, behind %d\n",
	            has,
	            first,
	            back,
	            sharpTip,
	            sharpBehind);
	check (has && first && !back, "point: a loose bayonet flying along its point is point first, flying back not");
	check (sharpTip && !sharpBehind, "ropecut: a loose bayonet is sharp at its tip, not behind its hand");
	const float mass = qc::VR_Thrown_Mass (b), own = bi::propvalue (b, Str::engine ("mass"));
	check (mass == own, va ("thrown: a prop's thrown mass is its props.txt mass (%g, %g)", mass, own));
	bi::remove (b);
}

void lying (const Ent p)
{
	QCPP_VM ();
	const game::SelfScope as {p};
	if (p->weapon == 0.0f && p->weapon2 == 0.0f)
	{
		// (the start's hands are empty: a nailgun in the main hand, as vr_ad_enemyguns_test gives one)
		qc::VR_WeaponUtil_EntAddWeapon (p, nailgunWid);
		qc::VRGiveEntWeapon (p, handMain, nailgunWid, 0.0f, qc::WeaponIdToBaseClipSize (nailgunWid));
	}
	const float wid = p->weapon, flags = p->weaponflags;
	const float kind = qc::VR_Reload_KindOf (p, wid, flags);
	if (wid == 0.0f || kind < 0.0f || p->weapon2 != 0.0f)
	{
		check (false,
		       va ("lying: a gun in the main hand, the off hand empty (main %g kind %g, off %g)", wid, kind, p->weapon2));
		return;
	}
	const float aid0 = p->vr_pouch_aid;
	p.set (&qfields::vr_pouch_aid, kind == 1.0f ? 2.0f : 1.0f); // (the pouch last served another kind)
	const float served = p->vr_pouch_aid;
	qc::DropWeaponInHand (p, p, handMain, wid, flags);
	const Str cls = Str::engine ("thrown_weapon");
	Ent w = G->world;
	for (Ent t = bi::nextent (G->world); t != G->world; t = bi::nextent (t))
		if (QCPP_SEQ (t->classname, cls) &&
		    (w == G->world || qbi::vlen (t->origin - p->origin) < qbi::vlen (w->origin - p->origin)))
			w = t;
	const float got = p->weapon == 0.0f ? qc::VR_Reload_PouchKind (handOff) : -1.0f;
	Con_Printf ("sysauditb2: lying: the gun %g (kind %g) dropped, the pouch serves %g (it last served %g)\n",
	            wid,
	            kind,
	            got,
	            served);
	check (w != G->world && p->weapon == 0.0f, "lying: the main hand's gun dropped, the hand empty");
	check (got == kind, "lying: the pouch serves the kind of the gun lying at his feet, not the one it last served");
	if (w != G->world)
	{
		const float mass = qc::VR_Thrown_Mass (w), own = bi::weaponvalue (w->model, Str::engine ("w_mass"));
		check (mass == own, va ("thrown: a thrown weapon's mass is its weapons.txt w_mass (%g, %g)", mass, own));
		check (qc::VR_Thrown_HeavyMult (w, heavyMass) == 1.0f,
		       "thrown: a thrown weapon gets no heavy throw's bonus, as before");
	}
	p.set (&qfields::vr_pouch_aid, aid0);
}
} // namespace

namespace qc
{
void VR_SysAuditB2Test_Start ()
{
	qc::VR_Test_BeginFlags (Str::engine ("sysauditb2"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	const Ent p = qc::VR_Player ();
	if (!p)
	{
		check (false, "a player in the game");
		qc::VR_Test_Verdict ();
		return;
	}
	pouchTrig (p);
	bayonet (p);
	lying (p);
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
