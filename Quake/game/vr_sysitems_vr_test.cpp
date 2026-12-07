// vr_sysitems_vr_test.cpp -- vr_systems_test 78 (sysitems: the headset's let-go at a holster, now through VR_Hand_StowAt;
// notes in docs/vr-port/archive/ROUND26.md, "sysitems"). Synchronous, mock VR, e1m1 start (vr_bench_seed 1). For each hand and
// each of the six holsters (hip, chest, shoulder; left and right): a carried shells box let go there goes into the pack;
// a carried magazine let go there goes back (the reserve as before it was taken); a carried brick let go there is
// dropped loose; a gun let go at the empty holster is holstered; a gun let go at an occupied holster stays in the hand
// ("holster is not empty") and the holstered one is kept.
#include "game_rt.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_sysitems_vr_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::Str;
namespace bi = game::bi;

constexpr float widFist = 0.0f;
constexpr float widAxe = 2.0f;
constexpr float widShotgun = 4.0f;
constexpr float widNailgun = 6.0f;

void expect (bool ok, const char* what, float hand, float i)
{
	char line[256];
	q_snprintf (line, sizeof (line), "%s (%s hand, holster %g)", what, hand == 0.0f ? "left" : "right", i);
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (line));
}

void setGrab (Ent p, float hand, float now, float before)
{
	QCPP_VM ();
	if (hand == G->cVR_OffHand)
	{
		qc::VRSetOffHandGrabbingBit (p, now);
		qc::VRSetOffHandPrevGrabbingBit (p, before);
	}
	else
	{
		qc::VRSetMainHandGrabbingBit (p, now);
		qc::VRSetMainHandPrevGrabbingBit (p, before);
	}
}

void setHotspot (Ent p, float hand, float hs)
{
	QCPP_VM ();
	p.set (hand == G->cVR_OffHand ? &qfields::offhand_hotspot : &qfields::mainhand_hotspot, hs);
}

void emptyHand (Ent p, float hand)
{
	QCPP_VM ();
	qc::VRGiveEntWeapon (p, hand, widFist, 0.0f, 0.0f);
}

// The hand lets go of what it carries at holster hs: the grip released this frame, the hand in the holster's zone.
void letGoCarried (Ent p, float hand, float hs)
{
	QCPP_VM ();
	setGrab (p, hand, 0.0f, 1.0f);
	setHotspot (p, hand, hs);
	const Ent oself = G->self;
	G->self = p;
	qc::VR_Carry_HandFrame (hand);
	G->self = oself;
	setHotspot (p, hand, 0.0f);
}

bool held (Ent p, float hand, Ent e)
{
	return qc::VR_Carry_Held (p, hand) == e;
}

void shellsCase (Ent p, float hand, float i, float hs)
{
	QCPP_VM ();
	const Ent box = bi::spawn ();
	bi::setorigin (box, E (p)->origin);
	{
		const Ent oself = G->self;
		G->self = box;
		qc::item_shells (box);
		qc::VR_Carry_Setup (box); // (a map box is set up for carrying when it is placed)
		G->self = oself;
	}
	const float aid = qc::WeaponIdToAmmoId (widShotgun, 0.0f);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (p, aid, 0.0f);
	emptyHand (p, hand);
	setGrab (p, hand, 1.0f, 1.0f);
	qc::VR_Carry_Start (p, hand, box);
	const bool carried = held (p, hand, box);
	letGoCarried (p, hand, hs);
	const bool stowed = !held (p, hand, box) && qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, aid) > 0.0f;
	expect (carried && stowed, "shells box let go at a holster: into the pack", hand, i);
	if (!QCPP_SEQ (E (box)->model, G->string_null))
	{
		bi::remove (box);
	}
}

void brickCase (Ent p, float hand, float i, float hs)
{
	QCPP_VM ();
	emptyHand (p, hand);
	setGrab (p, hand, 1.0f, 1.0f);
	const Ent brick = qc::VR_FSW_Brick (p, hand);
	const bool carried = held (p, hand, brick);
	letGoCarried (p, hand, hs);
	const bool dropped = !held (p, hand, brick) && !QCPP_SEQ (E (brick)->model, G->string_null) &&
	                     E (brick)->carry_player != p;
	expect (carried && dropped, "brick let go at a holster: dropped loose there", hand, i);
	bi::remove (brick);
}

// The other hand holds a nailgun; this one takes a magazine from the pouch (VR_Reload_Take) and lets it go at the holster.
// Returns false when no magazine could be taken (then the case is not counted).
bool magCase (Ent p, float hand, float i, float hs)
{
	QCPP_VM ();
	const float other = hand == G->cVR_OffHand ? G->TRUE_ : G->cVR_OffHand;
	const float aid = qc::WeaponIdToAmmoId (widNailgun, 0.0f);
	qc::VR_WeaponUtil_EntAddWeapon (p, widNailgun);
	qc::VRGiveEntWeapon (p, other, widNailgun, 0.0f, 0.0f);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (p, aid, 50.0f);
	emptyHand (p, hand);
	setGrab (p, hand, 1.0f, 0.0f);
	const Ent oself = G->self;
	G->self = p;
	qc::VR_Reload_Take (hand);
	G->self = oself;
	const Ent mag = qc::VR_Carry_Held (p, hand);
	if (mag == G->world || E (mag)->vr_ammo_wid == 0.0f)
	{
		emptyHand (p, other);
		return false;
	}
	const float reserveTaken = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, aid);
	letGoCarried (p, hand, hs);
	const float reserveBack = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, aid);
	expect (!held (p, hand, mag) && reserveBack == 50.0f, "magazine let go at a holster: back in the reserve", hand, i);
	if (reserveBack != 50.0f)
	{
		Con_Printf ("sysitems_vr_test: magazine: reserve 50, %g taken, %g after the let-go\n", reserveTaken, reserveBack);
	}
	if (mag != G->world && !QCPP_SEQ (E (mag)->model, G->string_null) && !held (p, hand, mag))
	{
		bi::remove (mag);
	}
	emptyHand (p, other);
	return true;
}

void gunCases (Ent p, float hand, float i, float hs)
{
	QCPP_VM ();
	// the holster empty: holstered
	qc::VRGiveEntWeapon (p, hand, widShotgun, 0.0f, 0.0f);
	qc::VRLetGoAtHolster (p, p, hand, hs, widShotgun, 0.0f, 1.0f);
	const float handNow = hand == G->cVR_OffHand ? E (p)->weapon2 : E (p)->weapon;
	expect (qc::getHolsterWeapon (p, hs) == widShotgun && handNow == widFist,
	        "gun let go at the empty holster: holstered",
	        hand,
	        i);
	qc::setHolsterWeapon (p, hs, 0.0f);
	qc::setHolsterWeaponModel (p, hs, G->string_null);
	qc::setHolsterWeaponFlags (p, hs, 0.0f);
	qc::VRSetEntHolsterWeaponInst (p, hs, G->world);

	// the holster holds an axe: "not empty", the shotgun kept in the hand, the axe kept
	qc::setHolsterWeapon (p, hs, widAxe);
	qc::VRGiveEntWeapon (p, hand, widShotgun, 0.0f, 0.0f);
	qc::VRLetGoAtHolster (p, p, hand, hs, widShotgun, 0.0f, 1.0f);
	const float handAfter = hand == G->cVR_OffHand ? E (p)->weapon2 : E (p)->weapon;
	expect (qc::getHolsterWeapon (p, hs) == widAxe && handAfter == widShotgun,
	        "gun let go at an occupied holster: not empty, both guns kept",
	        hand,
	        i);
	qc::setHolsterWeapon (p, hs, 0.0f);
	emptyHand (p, hand);
}

struct Saved
{
	float wid[6], flags[6];
	Ent inst[6] {};
	float w1 = 0, f1 = 0, w2 = 0, f2 = 0;
	Ent i1 {};
	Ent i2 {};
};
} // namespace

namespace qc
{
void VR_SysItemsVrTest_Start ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("sysitems_vr_test"), 1.0f); // (VR_TEST_LOUD)
	const Ent p = qc::VR_Player ();
	if (p == G->world)
	{
		qc::VR_Test_Check (0.0f, Str::engine ("a player in the map"));
		qc::VR_Test_Verdict ();
		return;
	}
	Saved s;
	for (int i = 0; i < 6; i++)
	{
		const float hs = qc::VR_FlatHolster_Hotspot (static_cast<float> (i));
		s.wid[i] = qc::getHolsterWeapon (p, hs);
		s.flags[i] = qc::getHolsterWeaponFlags (p, hs);
		s.inst[i] = qc::VRGetEntHolsterWeaponInst (p, hs);
		qc::setHolsterWeapon (p, hs, 0.0f); // (every holster empty to start each case)
		qc::setHolsterWeaponModel (p, hs, G->string_null);
		qc::VRSetEntHolsterWeaponInst (p, hs, G->world);
	}
	s.w1 = E (p)->weapon;
	s.f1 = E (p)->weaponflags;
	s.w2 = E (p)->weapon2;
	s.f2 = E (p)->weaponflags2;
	s.i1 = qc::VRGetEntWeaponInst (p, G->TRUE_);
	s.i2 = qc::VRGetEntWeaponInst (p, G->cVR_OffHand);
	const float shells = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, qc::WeaponIdToAmmoId (widShotgun, 0.0f));
	const float nails = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, qc::WeaponIdToAmmoId (widNailgun, 0.0f));
	const bool hadNailgun = qc::VR_WeaponUtil_EntHasWeapon (p, widNailgun) != 0.0f;

	int mags = 0;
	const float hands[2] = {G->TRUE_, G->cVR_OffHand};
	for (const float hand : hands)
	{
		for (int i = 0; i < 6; i++)
		{
			const float fi = static_cast<float> (i);
			const float hs = qc::VR_FlatHolster_Hotspot (fi);
			shellsCase (p, hand, fi, hs);
			brickCase (p, hand, fi, hs);
			mags += magCase (p, hand, fi, hs) ? 1 : 0;
			gunCases (p, hand, fi, hs);
			setGrab (p, hand, 0.0f, 0.0f);
		}
	}
	qc::VR_Test_Check (mags == 12 ? 1.0f : 0.0f,
	                   Str::engine ("a magazine taken from the pouch in every hand and holster case"));

	for (int i = 0; i < 6; i++)
	{
		const float hs = qc::VR_FlatHolster_Hotspot (static_cast<float> (i));
		qc::setHolsterWeapon (p, hs, 0.0f);
		qc::setHolsterWeaponModel (p, hs, G->string_null);
		qc::setHolsterWeaponFlags (p, hs, 0.0f);
		qc::VRSetEntHolsterWeaponInst (p, hs, G->world);
		if (s.wid[i] != widFist)
		{
			qc::VRPutWeaponInHolster (p, p, G->TRUE_, hs, s.wid[i], s.flags[i], s.inst[i]);
		}
	}
	p.set (&qfields::weapon, s.w1);
	p.set (&qfields::weaponflags, s.f1);
	p.set (&qfields::weapon2, s.w2);
	p.set (&qfields::weaponflags2, s.f2);
	qc::VRSetEntWeaponInst (p, G->TRUE_, s.i1);
	qc::VRSetEntWeaponInst (p, G->cVR_OffHand, s.i2);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (p, qc::WeaponIdToAmmoId (widShotgun, 0.0f), shells);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (p, qc::WeaponIdToAmmoId (widNailgun, 0.0f), nails);
	if (!hadNailgun)
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, widNailgun);
	}
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
