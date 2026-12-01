// weaponident_test.cpp -- vr_ad_test 235 (weaponident, 2026-11-30): no weapon ever turns into another.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
//
// His words (2026-11-30): "I've spawned crystal lances, AD plasma guns, and thunderbolts in the same map ... when I tried to
// pick up a thunderbolt it became a crystal lance in my hand. All these weapons should be completely separate".
//
// Data-driven: the weapons that share a weapon id are found from the game's own tables (every weapon id 1..WID_LAST whose
// Dwell variant (DW_VariantFor) or AD upgrade (AD_UpgradeFor) exists and whose data is here), never listed by hand. Each
// one is laid as the toolgun lays it (func_weapon_grabbable with vr_grab_dwvar / vr_grab_adup: DW_WeaponProp,
// AD_UpgradeProp). For every pair of one weapon id, in both orders: taken by the two hands, one holstered and drawn back,
// a weapon key away and back (the new gun is the last of the kind he had: WeaponInst_OwnedNew), then a few frames for
// PlayerPostThink's guard; every check by the slot's identity (WeaponInst_Ident) and the record's uid. Last, every weapon
// of the set at once in the hands and holsters, a save and a load, each slot checked again. The guard's count of identity
// changes with no event (WeaponInst_IdentChanges) must stay 0 throughout.
//
// Self-driven, no think function (the game image has no slot for a new one): each step ends by queueing the next with
// localcmd ("wait" frames, then "vr_ad_test 235" again); the verdict line "weaponident: N passed, M failed" ends the run.
// Run: Misc/quakevr/weaponident_test.sh (vanilla only, AD, Dwell, AD + Dwell).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/base.h"
#include "decls/dwell.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/weaponident_test.h"
#include "game_fields.h"
#include "cmd.h"
#include "console.h"

#include "Zancle/Base/Strcmp.hpp"
#ifdef QVR_TESTS
	#include <cstdarg>
	#include <cstdio>

namespace
{
namespace qb
{
} // namespace qb
namespace bi = game::bi;
using game::Ent;

constexpr int kMaxWeapons = 24;
constexpr int kSlots = 8; // the two hands, then the six holsters
constexpr int kWidLast = 31;

struct Weapon
{
	int wid;
	float dwvar; // Dwell's variant (0: none)
	float adup; // AD's upgrade bit (0: none)
	char name[48];
};

enum class Step
{
	Rounds,
	AfterLoad,
};

struct State
{
	bool running;
	bool keepProps; // vr_ad_test 236: the weapons laid for him, no test
	Step step;
	Weapon weapons[kMaxWeapons];
	int count;
	int pairs[kMaxWeapons * kMaxWeapons][2]; // (a, b) in the order taken
	int rounds;
	int round; // the next round to run
	int otherWid; // a weapon id with no variant: the weapon key's "away"
	int changes0; // the guard's count at the start
	int expectRec[2];
	float expectUid[2];
	int expectIdent[2];
	bool havePending; // a round's after-frames check is due
	char pendingWhat[96];
	int finalIdent[kSlots];
	int finalPhase; // 0: the first six weapons in the holsters; 1: the last six
	float holsterMode;
	char msg[512];
};
State st;

float holsterIds[6];

void fillHolsterIds (QG_VIEW* G)
{
	holsterIds[0] = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	holsterIds[1] = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	holsterIds[2] = G->AID_LAVA_NAILS_; // QVR_HS_LEFT_HIP_HOLSTER (vr_weaponinst.cpp's getter)
	holsterIds[3] = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	holsterIds[4] = G->FL_CLIENT_; // QVR_HS_LEFT_UPPER_HOLSTER
	holsterIds[5] = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
}

void check (bool ok, const char* fmt, ...)
{
	va_list ap;
	va_start (ap, fmt);
	vsnprintf (st.msg, sizeof (st.msg), fmt, ap);
	va_end (ap);
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, game::Str (PR_SetEngineString (st.msg)));
}

int identOf (const Weapon& w)
{
	return w.wid * 8 + (w.dwvar != 0.0f ? (int)w.dwvar * 2 : 0) + (w.adup != 0.0f ? 1 : 0);
}

const char* identName (int ident)
{
	for (int i = 0; i < st.count; ++i)
		if (identOf (st.weapons[i]) == ident)
			return st.weapons[i].name;
	return ident / 8 == 0 ? "no weapon" : ident % 8 ? "another variant" : "another plain weapon";
}

int makeProp (qcvm_t* vm, QG_VIEW* G, int p, const Weapon& w, int k);

// one weapon of a shared id, kept when the toolgun can lay it here (its pack's data: Dwell's, AD's)
void addWeapon (qcvm_t* vm, QG_VIEW* G, int p, int wid, float dwvar, float adup)
{
	if (st.count >= kMaxWeapons)
		return;
	Weapon& w = st.weapons[st.count];
	w.wid = wid;
	w.dwvar = dwvar;
	w.adup = adup;
	// (short names: a console line holds a check's whole message)
	if (dwvar != 0.0f)
		snprintf (w.name, sizeof (w.name), "w%d+%s", wid, qc::DW_VariantName (dwvar).c_str ());
	else if (adup != 0.0f)
		snprintf (w.name, sizeof (w.name), "w%d+AD", wid);
	else
		snprintf (w.name, sizeof (w.name), "w%d", wid);
	const int probe = makeProp (vm, G, p, w, st.count);
	if (!probe)
	{
		Con_Printf ("weaponident: the %s is not here (its pack's data)\n", w.name);
		return;
	}
	if (!st.keepProps)
		bi::remove (Ent (probe));
	++st.count;
}

// the weapons sharing a weapon id: from the game's tables (every id's Dwell variant and AD upgrade)
void buildWeapons (qcvm_t* vm, QG_VIEW* G, int p)
{
	st.count = 0;
	st.otherWid = 0;
	for (int wid = 1; wid <= kWidLast; ++wid)
	{
		if (!qc::VR_Pack_WeaponAvailable ((float)wid))
			continue;
		const float v = qc::DW_VariantFor ((float)wid);
		const float up = qc::AD_UpgradeFor ((float)wid);
		if (v == 0.0f && up == 0.0f)
		{
			if (!st.otherWid && wid != 13) // (not the sword: a melee weapon of its own kind)
				st.otherWid = wid;
			continue;
		}
		const int first = st.count;
		addWeapon (vm, G, p, wid, 0.0f, 0.0f);
		if (v != 0.0f)
			addWeapon (vm, G, p, wid, v, 0.0f);
		if (up != 0.0f)
			addWeapon (vm, G, p, wid, 0.0f, up);
		if (st.count - first < 2)
			st.count = first; // (one weapon of this id here: no pair)
	}
}

// a weapon laid as the toolgun lays it; world when its pack is not here (the prop removed itself)
int makeProp (qcvm_t* vm, QG_VIEW* G, int p, const Weapon& w, int k)
{
	const game::Ent os = G->self;
	const int e = bi::spawn ().ofs ();
	G->self = game::Ent (e);
	bi::setorigin (Ent (e),
	               E (p)->origin + glm::vec3 (48.0f + 24.0f * (float)(k % 4), 32.0f * (float)(k / 4) - 48.0f, 16.0f));
	G->vr_grab_made = G->world;
	if (w.adup != 0.0f)
		qc::AD_UpgradeProp (G->self, (float)w.wid);
	else if (w.dwvar != 0.0f)
		qc::DW_WeaponProp (G->self, (float)w.wid, w.dwvar);
	else
	{
		E (e)->classname = game::Str (PR_SetEngineString ("func_weapon_grabbable"));
		E (e)->weapon = (float)w.wid;
		qc::func_weapon_grabbable (G->self);
	}
	const game::Ent made = G->vr_grab_made;
	G->self = os;
	return made.ofs ();
}

void emptyHand (QG_VIEW* G, int p, float hand)
{
	const game::Ent os = G->self;
	G->self = game::Ent (p);
	qc::VRGiveEntWeapon (Ent (p), hand, 0.0f, 0.0f, 0.0f);
	G->self = os;
}

// the prop taken by the hand (wpnthrow_handtouch_impl: a grab)
bool take (qcvm_t* vm, QG_VIEW* G, int p, float hand, const Weapon& w, int k)
{
	emptyHand (G, p, hand);
	const int prop = makeProp (vm, G, p, w, k);
	if (!prop)
	{
		check (false, "the %s laid (its pack here)", w.name);
		return false;
	}
	const game::Ent os = G->self;
	G->self = game::Ent (p);
	qc::wpnthrow_handtouch_impl (hand, prop, p, qc::VRGetEntWeaponPtr (p, hand), qc::VRGetEntWeaponFlagsPtr (p, hand));
	G->self = os;
	return true;
}

int handIdent (int p, float hand)
{
	return qc::WeaponInst_Ident (qc::VRGetEntWeapon (Ent (p), hand), qc::VRGetEntWeaponInst (Ent (p), hand).ofs ());
}

void checkHand (int p, float hand, int want, const char* what)
{
	const int got = handIdent (p, hand);
	check (got == want,
	       "%s: %s hand holds %s (got %s, %d)",
	       what,
	       hand == 1.0f ? "main" : "off",
	       identName (want),
	       identName (got),
	       got);
}

void holsterAndDraw (QG_VIEW* G, int p, float hand, float hs, int want, const char* what)
{
	const game::Ent os = G->self;
	G->self = game::Ent (p);
	const float wid = qc::VRGetEntWeapon (Ent (p), hand);
	const game::Ent rec = qc::VRGetEntWeaponInst (Ent (p), hand);
	qc::setHolsterWeapon (G->self, hs, wid);
	qc::setHolsterWeaponFlags (G->self, hs, 0.0f);
	qc::setHolsterWeaponModel (G->self, hs, qc::WeaponIdToModel (wid, 0.0f));
	qc::VRSetEntHolsterWeaponInst (Ent (p), hs, Ent (rec));
	qc::VRSetEntWeaponInst (Ent (p), hand, G->world);
	qc::VRGiveEntWeapon (Ent (p), hand, 0.0f, 0.0f, 0.0f);
	const int got = qc::WeaponInst_Ident (wid, qc::VRGetEntHolsterWeaponInst (Ent (p), hs).ofs ());
	check (got == want, "%s: holster holds %s (got %s)", what, identName (want), identName (got));
	qc::VRDrawHolsterWeapon (G->self, Ent (p), hand, hs);
	G->self = os;
	checkHand (p, hand, want, what);
}

// a weapon key away from the kind and back (W_ChangeWeapon's VRCycleEntWeaponInst): a new record, the last of the kind
void keyAwayAndBack (QG_VIEW* G, int p, float hand, int wid, int want, const char* what)
{
	if (!st.otherWid)
		return;
	const game::Ent os = G->self;
	G->self = game::Ent (p);
	E (p)->weapon = (float)st.otherWid;
	qc::VRCycleEntWeaponInst (Ent (p), hand, (float)st.otherWid);
	E (p)->weapon = (float)wid;
	qc::VRCycleEntWeaponInst (Ent (p), hand, (float)wid);
	G->self = os;
	checkHand (p, hand, want, what);
}

void expectHands (int p, const char* what)
{
	for (int h = 0; h < 2; ++h)
	{
		const float hand = h == 0 ? 1.0f : 0.0f;
		st.expectRec[h] = qc::VRGetEntWeaponInst (Ent (p), hand).ofs ();
		st.expectUid[h] = st.expectRec[h] ? E (st.expectRec[h])->wi_uid : 0.0f;
		st.expectIdent[h] = handIdent (p, hand);
	}
	snprintf (st.pendingWhat, sizeof (st.pendingWhat), "%s +4 frames", what);
	st.havePending = true;
}

// a round's state after PlayerPostThink ran on it: the same records, the same weapons, drawn as two different weapons
void checkPending (int p)
{
	if (!st.havePending)
		return;
	st.havePending = false;
	for (int h = 0; h < 2; ++h)
	{
		const float hand = h == 0 ? 1.0f : 0.0f;
		const game::Ent rec = qc::VRGetEntWeaponInst (Ent (p), hand);
		check (rec.ofs () == st.expectRec[h] && rec && E (rec)->wi_uid == st.expectUid[h],
		       "%s: %s hand's record the same (#%g, now #%g)",
		       st.pendingWhat,
		       h == 0 ? "main" : "off",
		       st.expectUid[h],
		       rec ? E (rec)->wi_uid : -1.0f);
		checkHand (p, hand, st.expectIdent[h], st.pendingWhat);
	}
	if (st.expectIdent[0] != st.expectIdent[1])
	{
		const char* m0 = E (p)->weaponmodel.c_str ();
		const char* m1 = E (p)->weaponmodel2.c_str ();
		check (ZA_STRCMP (m0, m1) != 0, "%s: drawn as two (%s, %s)", st.pendingWhat, m0, m1);
	}
	check (qc::WeaponInst_IdentChanges () == st.changes0,
	       "%s: guard count 0 (%d)",
	       st.pendingWhat,
	       qc::WeaponInst_IdentChanges () - st.changes0);
}

void runRound (qcvm_t* vm, QG_VIEW* G, int p, int r)
{
	const Weapon& a = st.weapons[st.pairs[r][0]];
	const Weapon& b = st.weapons[st.pairs[r][1]];
	char what[96];
	snprintf (what, sizeof (what), "%s,%s", a.name, b.name);
	// the main hand takes a, the off hand b
	if (!take (vm, G, p, 1.0f, a, 0))
		return;
	checkHand (p, 1.0f, identOf (a), what);
	if (!take (vm, G, p, 0.0f, b, 1))
		return;
	checkHand (p, 1.0f, identOf (a), what);
	checkHand (p, 0.0f, identOf (b), what);
	holsterAndDraw (G, p, 0.0f, holsterIds[0], identOf (b), what);
	checkHand (p, 1.0f, identOf (a), what);
	// the weapon key: the main hand's new gun is the last of the kind he had in his hands (b, just drawn)
	keyAwayAndBack (G, p, 1.0f, a.wid, identOf (b), what);
	checkHand (p, 0.0f, identOf (b), what);
	// a again in the main hand, for the frames
	take (vm, G, p, 1.0f, a, 2);
	checkHand (p, 1.0f, identOf (a), what);
	expectHands (p, what);
}

void finish (QG_VIEW* G)
{
	st.running = false;
	Cvar_SetValue ("vr_holster_mode", st.holsterMode);
	(void)G;
	qc::VR_Test_Verdict ();
}

// six weapons of the set at once in the six holsters (the first six, then the last six), the hands empty, saved and
// loaded. (The holsters: a load gives the mock's hands back their weapons only once they grip again.)
void runFinalSet (qcvm_t* vm, QG_VIEW* G, int p, int phase)
{
	for (int i = 0; i < kSlots; ++i)
		st.finalIdent[i] = -1;
	const int first = phase == 0 ? 0 : (st.count > 6 ? st.count - 6 : 0);
	for (int i = first, slot = 2; i < st.count && slot < kSlots; ++i, ++slot)
	{
		const Weapon& w = st.weapons[i];
		if (!take (vm, G, p, 1.0f, w, i))
			continue;
		const game::Ent os = G->self;
		G->self = game::Ent (p);
		const float hs = holsterIds[slot - 2];
		qc::setHolsterWeapon (G->self, hs, (float)w.wid);
		qc::setHolsterWeaponFlags (G->self, hs, 0.0f);
		qc::setHolsterWeaponModel (G->self, hs, game::Str (qc::WeaponIdToModel ((float)w.wid, 0.0f)));
		qc::VRSetEntHolsterWeaponInst (Ent (p), hs, Ent (qc::VRGetEntWeaponInst (Ent (p), 1.0f)));
		qc::VRSetEntWeaponInst (Ent (p), 1.0f, G->world);
		qc::VRGiveEntWeapon (Ent (p), 1.0f, 0.0f, 0.0f, 0.0f);
		G->self = os;
		st.finalIdent[slot] = identOf (w);
	}
	emptyHand (G, p, 0.0f);
}

void checkFinalSet (int p, const char* what)
{
	float wids[kSlots];
	int insts[kSlots];
	wids[0] = E (p)->weapon;
	wids[1] = E (p)->weapon2;
	wids[2] = E (p)->holsterweapon0;
	wids[3] = E (p)->holsterweapon1;
	wids[4] = E (p)->holsterweapon2;
	wids[5] = E (p)->holsterweapon3;
	wids[6] = E (p)->holsterweapon4;
	wids[7] = E (p)->holsterweapon5;
	insts[0] = E (p)->weaponinst.ofs ();
	insts[1] = E (p)->weaponinst2.ofs ();
	insts[2] = E (p)->holsterweaponinst0.ofs ();
	insts[3] = E (p)->holsterweaponinst1.ofs ();
	insts[4] = E (p)->holsterweaponinst2.ofs ();
	insts[5] = E (p)->holsterweaponinst3.ofs ();
	insts[6] = E (p)->holsterweaponinst4.ofs ();
	insts[7] = E (p)->holsterweaponinst5.ofs ();
	for (int i = 0; i < kSlots; ++i)
	{
		if (st.finalIdent[i] < 0)
			continue;
		const int got = qc::WeaponInst_Ident (wids[i], insts[i]);
		check (got == st.finalIdent[i],
		       "%s: slot %d holds %s (got %s, %d)",
		       what,
		       i,
		       identName (st.finalIdent[i]),
		       identName (got),
		       got);
	}
	check (qc::WeaponInst_IdentChanges () == st.changes0,
	       "%s: guard count 0 (%d)",
	       what,
	       qc::WeaponInst_IdentChanges () - st.changes0);
}
} // namespace

namespace qc
{
// vr_ad_test 236 (a test aid, Debug > Tests): every weapon sharing a weapon id laid in front of him, as the toolgun lays it
void WeaponIdentLay (int p)
{
	qcvm_t* const vm = qcvm;
	QG_VIEW* const G = (QG_VIEW*)vm->globals;
	if (st.running)
		return;
	st = {};
	st.keepProps = true;
	buildWeapons (vm, G, p);
	Con_Printf ("weaponident: %d weapons sharing a weapon id laid\n", st.count);
	st.keepProps = false;
}

// vr_ad_test 235
void WeaponIdentTest (int p)
{
	qcvm_t* const vm = qcvm;
	QG_VIEW* const G = (QG_VIEW*)vm->globals;
	fillHolsterIds (G);
	if (!st.running)
	{
		st = {};
		st.running = true;
		st.step = Step::Rounds;
		qc::VR_Test_BeginFlags (game::Str (PR_SetEngineString ("weaponident")), G->TRUE_);
		st.holsterMode = Cvar_VariableValue ("vr_holster_mode");
		Cvar_SetValue ("vr_holster_mode", 0.0f); // (QVR_WEAPONMODE_IMMERSIVE: the holsters keep records)
		buildWeapons (vm, G, p);
		st.rounds = 0;
		for (int i = 0; i < st.count; ++i)
			for (int j = 0; j < st.count; ++j)
				if (i != j && st.weapons[i].wid == st.weapons[j].wid)
				{
					st.pairs[st.rounds][0] = i;
					st.pairs[st.rounds][1] = j;
					++st.rounds;
				}
		Con_Printf ("weaponident: %d weapons sharing a weapon id, %d ordered pairs, the weapon key's other weapon %d\n",
		            st.count,
		            st.rounds,
		            st.otherWid);
		for (int i = 0; i < st.count; ++i)
			VR_WeaponUtil_EntAddWeapon (Ent (p), (float)st.weapons[i].wid);
		E (p)->ammo_shells = 100.0f;
		E (p)->ammo_cells = 100.0f;
		st.changes0 = qc::WeaponInst_IdentChanges ();
		st.round = 0;
	}
	if (st.step == Step::AfterLoad)
	{
		checkFinalSet (p, st.finalPhase == 0 ? "save+load 1" : "save+load 2");
		if (st.finalPhase == 1 || st.count <= 6)
		{
			finish (G);
			return;
		}
		st.finalPhase = 1;
	}
	else
	{
		checkPending (p);
		if (st.round < st.rounds)
		{
			runRound (vm, G, p, st.round++);
			Cbuf_AddText ("wait;wait;wait;wait;vr_ad_test 235\n");
			return;
		}
		if (st.count < 2)
		{
			check (st.count == 0, "no lone weapon sharing an id (%d)", st.count);
			finish (G);
			return;
		}
	}
	runFinalSet (vm, G, p, st.finalPhase);
	checkFinalSet (p, st.finalPhase == 0 ? "holsters 1" : "holsters 2");
	st.step = Step::AfterLoad;
	Cbuf_AddText ("wait;wait;save weaponident_test;wait;load weaponident_test;wait;wait;wait;wait;vr_ad_test 235\n");
}
} // namespace qc
#endif // QVR_TESTS
