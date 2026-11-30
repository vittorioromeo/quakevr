// vr_weaponinst.cpp -- the game code of QuakeC's vr_weaponinst.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_ad.h"
#include "gview/vr_weaponinst.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

namespace
{
namespace fld
{
constexpr int wi_dwvar = 717;
constexpr int vr_owned_vars = 718;
constexpr int wi_adup = 716;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int find = 17;
constexpr int spawn = 13;
constexpr int weaponvalue = 125;
constexpr int bprint = 21;
constexpr int dprint = 22;
constexpr int nextent = 41;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int WeaponInst_Owned = 354;
constexpr int WeaponInst_Disown = 355;
constexpr int WeaponInst_Find = 357;
constexpr int WeaponInst_IdTop = 358;
constexpr int WeaponInst_Taken = 359;
constexpr int WeaponInst_FreeUid = 360;
constexpr int WeaponInst_Make = 361;
constexpr int WeaponInst_New = 362;
constexpr int WeaponInst_Clone = 363;
constexpr int WeaponInst_SetClip = 364;
constexpr int VRGetEntWeaponInst = 365;
constexpr int VR_Attach_Of = 366;
constexpr int VR_Attach_Hand = 367;
constexpr int VR_Attach_Strikes = 368;
constexpr int VR_Attach_OkKey = 369;
constexpr int VR_Attach_BladeOn = 370;
constexpr int VR_Attach_Embed = 371;
constexpr int VR_Attach_EmbedFire = 372;
constexpr int VRSetEntWeaponInst = 373;
constexpr int VRGetEntWeaponClip = 374;
constexpr int VRSetEntWeaponClip = 375;
constexpr int VRGetWeaponClip = 376;
constexpr int VRSetWeaponClip = 377;
constexpr int VRGiveEntWeapon = 378;
constexpr int VRCycleEntWeaponInst = 379;
constexpr int VRMoveEntWeaponInst = 380;
constexpr int VRGetEntHolsterWeaponInst = 381;
constexpr int VRSetEntHolsterWeaponInst = 382;
constexpr int WeaponInst_Fixed = 383;
constexpr int WeaponInst_RepairAll = 384;
constexpr int WeaponInst_Ensure = 385;
constexpr int WeaponInst_Carried = 386;
constexpr int VRWeaponInstDesc = 387;
constexpr int WeaponInst_HotParm = 388;
constexpr int WeaponInst_PackHot = 389;
constexpr int WeaponInst_UnpackHotOne = 390;
constexpr int WeaponInst_UnpackHot = 391;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_weaponinst.qc:72
void ArrayGet_insts (float __indexg)
{
	QCPP_ENTERF(24761, 2);
	constexpr int l_insts = 77509;
	// entity insts[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(l_insts); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(l_insts + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(l_insts + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(l_insts + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(l_insts + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(l_insts + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(l_insts + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(l_insts + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(l_insts + 7); return;
}

// vr_weaponinst.qc:71
void ArrayGet_wids (float __indexg)
{
	QCPP_ENTERF(24762, 2);
	constexpr int l_wids = 77501;
	// float wids[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(l_wids); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(l_wids + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(l_wids + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(l_wids + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(l_wids + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(l_wids + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(l_wids + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(l_wids + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(l_wids + 7); return;
}


// weaponident (2026-11-30): a weapon's identity is its record's own and never derived. A weapon is its slot's weapon id
// plus the record's tags of that kind: Dwell's variant (wi_dwvar: the Rotary Shotgun on the super shotgun, the Crystal
// Lance on the lightning gun) and AD's upgrade (wi_adup: the Widowmaker, the Plasma Gun, the Shadow Axe). Only an
// explicit event gives a record its identity: a pickup (DW_VariantGiven, AD_UpgradeGiven), a prop's record (the toolgun,
// buttons.qc's grab), a cheat; a held, holstered, drawn, taken or carried record keeps it. The variant-ownership rule of
// 2026-11-24 (every lightning gun the player held made the Lance he owned, every frame) is gone: two weapons of one kind
// in a map stay two weapons. What it was for stays as a rule for NEW records only (a weapon key's, a drop's, a give's):
// vr_owned_vars remembers, per kind, which of its weapons last came to his hands (WeaponInst_Remember: Dwell's Rotary 1,
// Lance 2; AD's upgrades 4 << AD_UpgradeRow: the Shadow Axe, the Widowmaker, the Plasma Gun; none set: the plain one), and a
// new record of the kind is exactly that one (WeaponInst_OwnedNew). Kept by saves (the field) and level changes (parm76
// bits 16-20). docs/vr-port/WEAPON_IDENTITY.md.
namespace
{
// PlayerPostThink's guard (WeaponInst_OwnedSync): each player's records as last seen, by edict and uid, with their identity
struct IdentSeen
{
	int rec;
	float uid;
	int ident;
};
constexpr int kIdentPlayers = 64;
constexpr int kIdentSlots = 8;
IdentSeen identSeen[kIdentPlayers][kIdentSlots];
int identChanges; // records whose identity changed with no pickup or swap: a bug (weaponident_test fails on any)

int identRow (int p)
{
	const int n = NUM_FOR_EDICT (PROG_TO_EDICT (p));
	return (n >= 1 && n <= kIdentPlayers) ? n - 1 : -1;
}

void slotsOf (int p, float *wids, int *insts)
{
	wids[0] = E(p)->weapon;
	wids[1] = E(p)->weapon2;
	wids[2] = E(p)->holsterweapon0;
	wids[3] = E(p)->holsterweapon1;
	wids[4] = E(p)->holsterweapon2;
	wids[5] = E(p)->holsterweapon3;
	wids[6] = E(p)->holsterweapon4;
	wids[7] = E(p)->holsterweapon5;
	insts[0] = E(p)->weaponinst.ofs ();
	insts[1] = E(p)->weaponinst2.ofs ();
	insts[2] = E(p)->holsterweaponinst0.ofs ();
	insts[3] = E(p)->holsterweaponinst1.ofs ();
	insts[4] = E(p)->holsterweaponinst2.ofs ();
	insts[5] = E(p)->holsterweaponinst3.ofs ();
	insts[6] = E(p)->holsterweaponinst4.ofs ();
	insts[7] = E(p)->holsterweaponinst5.ofs ();
}
} // namespace

// the weapon a slot holds: its id, Dwell's variant of that kind (1-2), AD's upgrade of that kind (0-1); a number
int WeaponInst_Ident (float xWid, int xInst)
{
	const int wid = (int)xWid;
	if (!xInst || wid <= 0)
		return wid * 8;
	const float v = qc::DW_VariantFor (xWid);
	const int dw = (v != 0.0f && E(xInst)->wi_dwvar == v) ? (int)v : 0;
	const int ad = ((int)E(xInst)->wi_adup & (int)qc::AD_UpgradeFor (xWid)) ? 1 : 0;
	return wid * 8 + dw * 2 + ad;
}

// the guard's count of identity changes with no event (since the map started)
int WeaponInst_IdentChanges ()
{
	return identChanges;
}

// an explicit event changed a held record's identity (an AD upgrade onto the weapon in hand, a pickup's variant): the guard
// takes the new identity as the record's
void WeaponInst_IdentChanged (int p, int xInst)
{
	if (!p || !xInst)
		return;
	const int row = identRow (p);
	if (row < 0)
		return;
	for (int i = 0; i < kIdentSlots; ++i)
		if (identSeen[row][i].rec == xInst)
			identSeen[row][i].rec = 0;
}

// a kind's bits in vr_owned_vars (0: a kind with one weapon only)
namespace
{
int kindVarBit (float xWid)
{
	const float v = qc::DW_VariantFor (xWid);
	return v == 1.0f ? 1 : v == 2.0f ? 2 : 0;
}
int kindAdBit (float xWid)
{
	if (qc::AD_UpgradeFor (xWid) == 0.0f)
		return 0;
	const int row = (int)qc::AD_UpgradeRow (xWid);
	return (row >= 0 && row < 3) ? (4 << row) : 0;
}
bool isPlayer (qcvm_t *vm, int p)
{
	return p && ((int)E(p)->flags & (int)((QG_VIEW *)vm->globals)->FL_CLIENT_);
}
} // namespace

// the last one of a kind to come to his hands: a new record of the kind (a weapon key, a drop) is that one
void WeaponInst_Remember (int p, float xWid, int xInst)
{
	qcvm_t *const vm = qcvm;
	const int vb = kindVarBit (xWid), ab = kindAdBit (xWid);
	if ((!vb && !ab) || !xInst || !isPlayer (vm, p))
		return;
	const int id = WeaponInst_Ident (xWid, xInst);
	int owned = (int)E(p)->vr_owned_vars & ~(vb | ab);
	if ((id % 8) / 2)
		owned |= vb; // Dwell's variant
	else if (id % 2)
		owned |= ab; // AD's upgrade
	if ((float)owned != E(p)->vr_owned_vars)
		qcpp_setf (vm, p, fld::vr_owned_vars, 82824, (float)owned);
}

// vr_weaponinst.qc:48 (weaponident: a record a player now holds or holsters keeps its identity; he remembers it)
int WeaponInst_Owned (int p, float xWid, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_Owned, 2);
	if (xInst == G->world.ofs () || !(float)((int)E(p)->flags & (int)G->FL_CLIENT_))
	{
		return xInst;
	}
	const float v = qc::DW_VariantFor(xWid);
	// a variant tag of another kind (a record cloned across kinds) is no identity of this one
	if (E(xInst)->wi_dwvar != 0.0f && E(xInst)->wi_dwvar != v)
	{
		Ent (xInst).set (&qfields::wi_dwvar, 0.0f);
	}
	WeaponInst_Remember(p, xWid, xInst);
	return xInst;
}

// a NEW record of a kind for a player (a weapon key's or next/prev weapon's, a give's, a drop's, a clip set on an empty
// hand): exactly the one of the kind he last had in his hands (WeaponInst_Remember): its variant, its upgrade or neither.
// (Before weaponident a weapon key's record was a clone carrying whatever upgrades the hand's old record had.)
int WeaponInst_OwnedNew (int p, float xWid, int xInst)
{
	qcvm_t *const vm = qcvm;
	if (!xInst || !isPlayer (vm, p))
		return xInst;
	const float v = qc::DW_VariantFor (xWid);
	const int up = (int)qc::AD_UpgradeFor (xWid);
	const int owned = (int)E(p)->vr_owned_vars;
	const float dw = (v != 0.0f && (owned & kindVarBit (xWid))) ? v : 0.0f;
	int adup = (int)E(xInst)->wi_adup & ~up;
	if (up && dw == 0.0f && (owned & kindAdBit (xWid)))
		adup |= up;
	if (E(xInst)->wi_dwvar != dw)
		qcpp_setf (vm, xInst, fld::wi_dwvar, 82831, dw);
	if ((float)adup != E(xInst)->wi_adup)
		qcpp_setf (vm, xInst, fld::wi_adup, 82833, (float)adup);
	return xInst;
}

// vr_weaponinst.qc:62
void WeaponInst_Disown (int p, float xWid)
{
	const FnFrame frame (fnum::WeaponInst_Disown, 2);
	float v, ternary, t0, t1;
	// float v = DW_VariantFor(xWid);
	v = qc::DW_VariantFor(xWid);
	// if(v) { p.vr_owned_vars = p.vr_owned_vars - (p.vr_owned_vars & (v == 1 ? 1 : 2)); }
	if (v != 0.0f)
	{
		t0 = E(p)->vr_owned_vars;
		t1 = E(p)->vr_owned_vars;
		if (v == 1.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		t0 = t0 - (float)((int)t1 & (int)ternary);
		Ent (p).set (&qfields::vr_owned_vars, t0);
	}
	// };
}

// vr_weaponinst.qc:70 (weaponident: the guard). xLate FALSE (a load, a level change, a rejoin): the records as they are now.
// TRUE (PlayerPostThink, each frame): a record seen last frame whose identity changed with no event is a bug: counted and
// printed (weaponident_test and dwcoexist fail on it). Nothing is changed here: no path converts a weapon any more.
void WeaponInst_OwnedSync (int p, float xLate)
{
	if (!p)
		return;
	const int row = identRow (p);
	if (row < 0)
		return;
	float wids[kIdentSlots];
	int insts[kIdentSlots];
	slotsOf (p, wids, insts);
	IdentSeen now[kIdentSlots] = {};
	for (int i = 0; i < kIdentSlots; ++i)
	{
		const int r = insts[i];
		if (!r)
			continue;
		const int id = WeaponInst_Ident (wids[i], r);
		now[i] = {r, E(r)->wi_uid, id};
		if (xLate == 0.0f)
			continue;
		for (int j = 0; j < kIdentSlots; ++j)
		{
			const IdentSeen &was = identSeen[row][j];
			if (was.rec != r || was.uid != E(r)->wi_uid || was.ident == id)
				continue;
			++identChanges;
			Con_Printf ("weaponident: %s's slot %d (weapon #%g) turned from weapon %d (variant %d, upgrade %d) into weapon %d "
						"(variant %d, upgrade %d) with no pickup or swap\n",
						E(p)->netname.c_str (), i, E(r)->wi_uid, was.ident / 8, (was.ident % 8) / 2, was.ident % 2,
						id / 8, (id % 8) / 2, id % 2);
			break;
		}
	}
	for (int i = 0; i < kIdentSlots; ++i)
		identSeen[row][i] = now[i];
	// his memory of each kind from his hands too (the off hand last: a path that set a record's tags itself, AD's
	// load decode, a test, is remembered as any taken weapon is)
	WeaponInst_Remember (p, wids[0], insts[0]);
	WeaponInst_Remember (p, wids[1], insts[1]);
}

// vr_weaponinst.qc:119
int WeaponInst_Find (float xUid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_Find, 4);
	int e;
	// entity e = find(world, classname, "weapon_inst");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53470, "weapon_inst"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.wi_uid == xUid)
		if (E(e)->wi_uid == xUid)
		{
			// return e;
			return e;
		}
		// e = find(e, classname, "weapon_inst");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53470, "weapon_inst"));
	}
	// }
	// return world;
	return G->world.ofs ();
}

// vr_weaponinst.qc:134
float WeaponInst_IdTop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_IdTop, 2);
	float top;
	int e;
	// if(qvr_weaponinst_idtop <= 0)
	if (G->qvr_weaponinst_idtop <= 0.0f)
	{
		// float top = 1;
		top = 1.0f;
		// for(entity e = find(world, classname, "weapon_inst"); e; e = find(e, classname, "weapon_inst"))
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53470, "weapon_inst"));
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// top = max(top, e.wi_uid + 1);
			top = qbi::max_(top, E(e)->wi_uid + 1.0f);
			// }
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(53470, "weapon_inst"));
		}
		// qvr_weaponinst_idtop = top;
		G->qvr_weaponinst_idtop = top;
	}
	// return qvr_weaponinst_idtop;
	return G->qvr_weaponinst_idtop;
}

// vr_weaponinst.qc:149
float WeaponInst_Taken (float xUid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_Taken, 1);
	float t1 = F(77865); // (read before written on a path: the VM's slot)
	float t0;
	// return xUid < WeaponInst_IdTop() && WeaponInst_Find(xUid) != world;
	t0 = xUid < qc::WeaponInst_IdTop();
	if (QI(t0))
	{
		I(OFS_RETURN) = qc::WeaponInst_Find(xUid);
		t1 = I(OFS_RETURN) != G->world.ofs ();
	}
	return t0 && t1;
}

// vr_weaponinst.qc:155
float WeaponInst_FreeUid (float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_FreeUid, 2);
	float t0;
	// if(xWant < 1 || WeaponInst_Taken(xWant))
	t0 = xWant < 1.0f;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::WeaponInst_Taken(xWant);
	}
	if (t0 || F(OFS_RETURN))
	{
		// xWant = max(1, qvr_weaponinst_next);
		xWant = qbi::max_(1.0f, G->qvr_weaponinst_next);
		// while(WeaponInst_Taken(xWant))
		for (;;)
		{
			frame.loop (2);
			t0 = qc::WeaponInst_Taken(xWant) != 0.0f;
			if (!QI(t0)) break;
			// xWant = xWant + 1;
			xWant = xWant + 1.0f;
		}
		// }
	}
	// qvr_weaponinst_next = max(qvr_weaponinst_next, xWant + 1);
	G->qvr_weaponinst_next = qbi::max_(G->qvr_weaponinst_next, xWant + 1.0f);
	// qvr_weaponinst_idtop = max(WeaponInst_IdTop(), xWant + 1);
	F(OFS_RETURN) = qc::WeaponInst_IdTop();
	G->qvr_weaponinst_idtop = qbi::max_(F(OFS_RETURN), xWant + 1.0f);
	// return xWant;
	return xWant;
}

// vr_weaponinst.qc:171
int WeaponInst_Make (float xClip, float xUid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_Make, 1);
	int r;
	// entity r = spawn();
	r = QBUILTINI(qb::spawn);
	// r.classname = "weapon_inst";
	Ent (r).set (&qfields::classname, game::Str (QSTR(53470, "weapon_inst")));
	// r.wi_uid = WeaponInst_FreeUid(xUid);
	F(OFS_RETURN) = qc::WeaponInst_FreeUid(xUid);
	Ent (r).set (&qfields::wi_uid, F(OFS_RETURN));
	// r.wi_clip = xClip;
	Ent (r).set (&qfields::wi_clip, xClip);
	// return r;
	return r;
}

// vr_weaponinst.qc:180
int WeaponInst_New (float xClip)
{
	const FnFrame frame (fnum::WeaponInst_New, 3);
	// return WeaponInst_Make(xClip, 0);
	return qc::WeaponInst_Make(xClip, 0.0f);
}

// vr_weaponinst.qc:187
int WeaponInst_Clone (int xFrom)
{
	const FnFrame frame (fnum::WeaponInst_Clone, 2);
	int r;
	// entity r = WeaponInst_New(xFrom.wi_clip);
	r = qc::WeaponInst_New(E(xFrom)->wi_clip);
	// r.wi_adup = xFrom.wi_adup; // (AD support: its upgrades too)
	Ent (r).set (&qfields::wi_adup, E(xFrom)->wi_adup);
	// r.wi_dwvar = xFrom.wi_dwvar; // (Dwell support: its variant)
	Ent (r).set (&qfields::wi_dwvar, E(xFrom)->wi_dwvar);
	// r.wi_attach = xFrom.wi_attach; // (its attachment: vr_attach.qc)
	Ent (r).set (&qfields::wi_attach, E(xFrom)->wi_attach);
	// r.wi_heat = xFrom.wi_heat; // (its heat: vr_hotblade.qc)
	Ent (r).set (&qfields::wi_heat, E(xFrom)->wi_heat);
	// r.wi_heat_at = xFrom.wi_heat_at;
	Ent (r).set (&qfields::wi_heat_at, E(xFrom)->wi_heat_at);
	// r.wi_hot_end = xFrom.wi_hot_end;
	Ent (r).set (&qfields::wi_hot_end, E(xFrom)->wi_hot_end);
	// return r;
	return r;
}

// vr_weaponinst.qc:200
void WeaponInst_SetClip (int xInst, float xClip)
{
	const FnFrame frame (fnum::WeaponInst_SetClip, 1);
	// if(xInst)
	if (xInst)
	{
		// xInst.wi_clip = xClip;
		Ent (xInst).set (&qfields::wi_clip, xClip);
	}
	// };
}

// vr_weaponinst.qc:210
int VRGetEntWeaponInst (int e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetEntWeaponInst, 2);
	// if(xHand == cVR_OffHand) return e.weaponinst2;
	if (xHand == G->cVR_OffHand)
	{
		return E(e)->weaponinst2.ofs ();
	}
	// else                     return e.weaponinst;
	return E(e)->weaponinst.ofs ();
}

// vr_weaponinst.qc:225
float VR_Attach_Of (int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Of, 2);
	float ternary;
	// float(entity xInst) VR_Attach_Of = { return xInst != world ? xInst.wi_attach : 0; };
	if (xInst != G->world.ofs ())
	{
		ternary = E(xInst)->wi_attach;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_weaponinst.qc:226
float VR_Attach_Hand (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Hand, 3);
	// float(entity p, float xHand) VR_Attach_Hand = { return VR_Attach_Of(VRGetEntWeaponInst(p, xHand)); };
	return qc::VR_Attach_Of(QI(QF(qc::VRGetEntWeaponInst(p, xHand))));
}

// vr_weaponinst.qc:228
float VR_Attach_Strikes (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Strikes, 4);
	// float(float xKind) VR_Attach_Strikes = { return xKind == VR_ATT_BAYONET || xKind == VR_ATT_DAGGER; };
	return (xKind == G->TRUE_) || (xKind == G->VR_ATT_DAGGER_);
}

// vr_weaponinst.qc:230
int VR_Attach_OkKey (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_OkKey, 2);
	int ternary;
	// string(float xKind) VR_Attach_OkKey = { return xKind == VR_ATT_DAGGER ? "att2_ok" : "att1_ok"; };
	if (xKind == G->VR_ATT_DAGGER_)
	{
		ternary = QSTR(53471, "att2_ok");
		return ternary;
	}
	ternary = QSTR(53472, "att1_ok");
	return ternary;
}

// vr_weaponinst.qc:233
float VR_Attach_BladeOn (int xModel, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_BladeOn, 2);
	float k, t0;
	bool t1;
	// float k = VR_Attach_Of(xInst);
	k = qc::VR_Attach_Of(xInst);
	// return VR_Attach_Strikes(k) && weaponvalue(xModel, VR_Attach_OkKey(k)) > 0;
	t0 = qc::VR_Attach_Strikes(k);
	t1 = t0 != 0.0f;
	if (t1)
	{
		I(OFS_RETURN) = qc::VR_Attach_OkKey(k);
		t1 = QBUILTINF(qb::weaponvalue, xModel, F(OFS_RETURN)) > 0.0f;
	}
	return t0 && t1;
}

// vr_weaponinst.qc:240
float VR_Attach_Embed (int xModel, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_Embed, 3);
	float ternary;
	bool t0;
	// return VR_Attach_BladeOn(xModel, xInst) ? 1 : weaponvalue(xModel, "embed");
	t0 = qc::VR_Attach_BladeOn(xModel, xInst) != 0.0f;
	if (t0)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = QBUILTINF(qb::weaponvalue, xModel, QSTR(53473, "embed"));
	return ternary;
}

// vr_weaponinst.qc:245
float VR_Attach_EmbedFire (int xModel, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Attach_EmbedFire, 3);
	float ternary;
	bool t0;
	// return VR_Attach_BladeOn(xModel, xInst) ? 1 : weaponvalue(xModel, "embed_fire");
	t0 = qc::VR_Attach_BladeOn(xModel, xInst) != 0.0f;
	if (t0)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = QBUILTINF(qb::weaponvalue, xModel, QSTR(53474, "embed_fire"));
	return ternary;
}

// vr_weaponinst.qc:255
void VRSetEntWeaponInst (int e, float xHand, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetEntWeaponInst, 2);
	// if(xHand == cVR_OffHand) e.weaponinst2 = xInst;
	if (xHand == G->cVR_OffHand)
	{
		Ent (e).set (&qfields::weaponinst2, Ent (xInst));
		// };
		return;
	}
	// else                     e.weaponinst = xInst;
	Ent (e).set (&qfields::weaponinst, Ent (xInst));
	// };
}

// vr_weaponinst.qc:262
float VRGetEntWeaponClip (int e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetEntWeaponClip, 2);
	// if(xHand == cVR_OffHand) return e.weaponinst2.wi_clip;
	if (xHand == G->cVR_OffHand)
	{
		return E(E(e)->weaponinst2)->wi_clip;
	}
	// else                     return e.weaponinst.wi_clip;
	return E(E(e)->weaponinst)->wi_clip;
}

// vr_weaponinst.qc:269
void VRSetEntWeaponClip (int e, float xHand, float xClip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetEntWeaponClip, 3);
	float ternary, ternary_77504;
	int r;
	// entity r = VRGetEntWeaponInst(e, xHand);
	r = qc::VRGetEntWeaponInst(e, xHand);
	// if(!r)
	if (!r)
	{
		// if((xHand == cVR_OffHand ? e.weapon2 : e.weapon) == WID_FIST)
		if (xHand == G->cVR_OffHand)
		{
			ternary = E(e)->weapon2;
		}
		else
		{
			ternary = E(e)->weapon;
		}
		if (ternary == 0.0f)
		{
			// return;
			return;
		}
		// r = WeaponInst_Owned(e, xHand == cVR_OffHand ? e.weapon2 : e.weapon, WeaponInst_New(0));
		if (xHand == G->cVR_OffHand)
		{
			ternary_77504 = E(e)->weapon2;
		}
		else
		{
			ternary_77504 = E(e)->weapon;
		}
		I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
		r = qc::WeaponInst_OwnedNew(e, ternary_77504, QI(F(OFS_RETURN)));
		// VRSetEntWeaponInst(e, xHand, r);
		qc::VRSetEntWeaponInst(e, xHand, r);
	}
	// r.wi_clip = xClip;
	Ent (r).set (&qfields::wi_clip, xClip);
	// };
}

// vr_weaponinst.qc:284
float VRGetWeaponClip (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetWeaponClip, 3);
	// return VRGetEntWeaponClip(self, xHand);
	return qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
}

// vr_weaponinst.qc:289
void VRSetWeaponClip (float xHand, float xClip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetWeaponClip, 4);
	// VRSetEntWeaponClip(self, xHand, xClip);
	qc::VRSetEntWeaponClip(G->self.ofs (), xHand, xClip);
	// };
}

// vr_weaponinst.qc:296
void VRGiveEntWeapon (int e, float xHand, float xWid, float xFlags, float xClip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGiveEntWeapon, 2);
	int ternary;
	// VR_ADGun_Placed(xWid); // (an AD soldier's gun: its model made and precached first, the hands' models are sent by index)
	qc::VR_ADGun_Placed(xWid);
	// if(xHand == cVR_OffHand) { e.weapon2 = xWid; e.weaponflags2 = xFlags; }
	if (xHand == G->cVR_OffHand)
	{
		Ent (e).set (&qfields::weapon2, xWid);
		Ent (e).set (&qfields::weaponflags2, xFlags);
		// else                     { e.weapon = xWid; e.weaponflags = xFlags; }
	}
	else
	{
		Ent (e).set (&qfields::weapon, xWid);
		Ent (e).set (&qfields::weaponflags, xFlags);
		// VRSetEntWeaponInst(e, xHand, xWid == WID_FIST ? world : WeaponInst_Owned(e, xWid, WeaponInst_New(xClip)));
	}
	if (xWid == 0.0f)
	{
		ternary = G->world.ofs ();
	}
	else
	{
		I(OFS_RETURN) = qc::WeaponInst_New(xClip);
		ternary = qc::WeaponInst_OwnedNew(e, xWid, QI(F(OFS_RETURN)));
	}
	qc::VRSetEntWeaponInst(e, xHand, ternary);
	// };
}

// vr_weaponinst.qc:306
void VRCycleEntWeaponInst (int e, float xHand, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRCycleEntWeaponInst, 2);
	int ternary;
	// VRSetEntWeaponInst(e, xHand, xWid == WID_FIST ? world : WeaponInst_Owned(e, xWid, WeaponInst_Clone(VRGetEntWeaponInst(e, xHand))));
	if (xWid == 0.0f)
	{
		ternary = G->world.ofs ();
	}
	else
	{
		I(OFS_RETURN) = qc::WeaponInst_Clone(QI(QF(qc::VRGetEntWeaponInst(e, xHand))));
		ternary = qc::WeaponInst_OwnedNew(e, xWid, QI(F(OFS_RETURN)));
	}
	qc::VRSetEntWeaponInst(e, xHand, ternary);
	// };
}

// vr_weaponinst.qc:312
void VRMoveEntWeaponInst (int e, float xFrom, float xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMoveEntWeaponInst, 3);
	// VRSetEntWeaponInst(e, xTo, VRGetEntWeaponInst(e, xFrom));
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(e, xFrom);
	qc::VRSetEntWeaponInst(e, xTo, QI(F(OFS_RETURN)));
	// VRSetEntWeaponInst(e, xFrom, world);
	qc::VRSetEntWeaponInst(e, xFrom, G->world.ofs ());
	// };
}

// vr_weaponinst.qc:319
int VRGetEntHolsterWeaponInst (int e, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetEntHolsterWeaponInst, 2);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { return e.holsterweaponinst0; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return E(e)->holsterweaponinst0.ofs ();
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { return e.holsterweaponinst1; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return E(e)->holsterweaponinst1.ofs ();
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { return e.holsterweaponinst2; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		return E(e)->holsterweaponinst2.ofs ();
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { return e.holsterweaponinst3; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return E(e)->holsterweaponinst3.ofs ();
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { return e.holsterweaponinst4; }
	if (xHolster == G->FL_CLIENT_)
	{
		return E(e)->holsterweaponinst4.ofs ();
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { return e.holsterweaponinst5; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return E(e)->holsterweaponinst5.ofs ();
	}
	// return world;
	return G->world.ofs ();
}

// vr_weaponinst.qc:330
void VRSetEntHolsterWeaponInst (int e, float xHolster, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetEntHolsterWeaponInst, 2);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { e.holsterweaponinst0 = xInst; return; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		Ent (e).set (&qfields::holsterweaponinst0, Ent (xInst));
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { e.holsterweaponinst1 = xInst; return; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		Ent (e).set (&qfields::holsterweaponinst1, Ent (xInst));
		return;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { e.holsterweaponinst2 = xInst; return; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		Ent (e).set (&qfields::holsterweaponinst2, Ent (xInst));
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { e.holsterweaponinst3 = xInst; return; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		Ent (e).set (&qfields::holsterweaponinst3, Ent (xInst));
		return;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { e.holsterweaponinst4 = xInst; return; }
	if (xHolster == G->FL_CLIENT_)
	{
		Ent (e).set (&qfields::holsterweaponinst4, Ent (xInst));
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { e.holsterweaponinst5 = xInst; return; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		Ent (e).set (&qfields::holsterweaponinst5, Ent (xInst));
		return;
	}
	// bprint(sprintf("`VRSetEntHolsterWeaponInst`: invalid holster ID: %g\n", xHolster));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53475, "`VRSetEntHolsterWeaponInst`: invalid holster ID: %g\n"), xHolster));
	// };
}

// vr_weaponinst.qc:351
int WeaponInst_Fixed (int r, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_Fixed, 2);
	float t0;
	int t1 = I(77865); // (read before written on a path: the VM's slot)
	int n, ternary, ternary_77503;
	// if(r == world || r.classname == "weapon_inst")
	t0 = r == G->world.ofs ();
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(r)->classname, QSTR(53470, "weapon_inst")));
	}
	if (t0 || QF(t1))
	{
		// return r;
		return r;
	}
	// entity n = WeaponInst_New(r.wi_clip);
	n = qc::WeaponInst_New(E(r)->wi_clip);
	// n.wi_adup = r.wi_adup;
	Ent (n).set (&qfields::wi_adup, E(r)->wi_adup);
	// n.wi_dwvar = r.wi_dwvar;
	Ent (n).set (&qfields::wi_dwvar, E(r)->wi_dwvar);
	// n.wi_attach = r.wi_attach;
	Ent (n).set (&qfields::wi_attach, E(r)->wi_attach);
	// n.wi_attach_inst = r.wi_attach_inst.classname == "weapon_inst" ? r.wi_attach_inst : world;
	if (QCPP_SEQ(E(E(r)->wi_attach_inst)->classname, QSTR(53470, "weapon_inst")))
	{
		ternary = E(r)->wi_attach_inst.ofs ();
	}
	else
	{
		ternary = G->world.ofs ();
	}
	Ent (n).set (&qfields::wi_attach_inst, Ent (ternary));
	// n.wi_heat = r.wi_heat;
	Ent (n).set (&qfields::wi_heat, E(r)->wi_heat);
	// n.wi_heat_at = r.wi_heat_at;
	Ent (n).set (&qfields::wi_heat_at, E(r)->wi_heat_at);
	// n.wi_hot_end = r.wi_hot_end;
	Ent (n).set (&qfields::wi_hot_end, E(r)->wi_hot_end);
	// r.classname == string_null ? "freed edict" : r.classname, r.wi_clip, r.wi_attach, n.wi_uid));
	if (QCPP_SEQ(E(r)->classname, G->string_null))
	{
		ternary_77503 = QSTR(53477, "freed edict");
	}
	else
	{
		ternary_77503 = E(r)->classname.id ();
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(53476, "weapon record repaired: %s referred to a %s (clip %g, attach..."), xWhat, ternary_77503, E(r)->wi_clip, E(r)->wi_attach, E(n)->wi_uid));
	// r.wi_clip = 0;
	Ent (r).set (&qfields::wi_clip, 0.0f);
	// r.wi_adup = 0;
	Ent (r).set (&qfields::wi_adup, 0.0f);
	// r.wi_dwvar = 0;
	Ent (r).set (&qfields::wi_dwvar, 0.0f);
	// r.wi_attach = 0;
	Ent (r).set (&qfields::wi_attach, 0.0f);
	// r.wi_attach_inst = world;
	Ent (r).set (&qfields::wi_attach_inst, G->world);
	// r.wi_heat = 0;
	Ent (r).set (&qfields::wi_heat, 0.0f);
	// r.wi_heat_at = 0;
	Ent (r).set (&qfields::wi_heat_at, 0.0f);
	// r.wi_hot_end = 0;
	Ent (r).set (&qfields::wi_hot_end, 0.0f);
	// wi_repaired++;
	G->wi_repaired = G->wi_repaired + 1.0f;
	// return n;
	return n;
}

// vr_weaponinst.qc:381
void WeaponInst_RepairAll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_RepairAll, 2);
	int t1 = I(77865); // (read before written on a path: the VM's slot)
	int e, t0;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.classname == "weapon_inst")
		if (QCPP_SEQ(E(e)->classname, QSTR(53470, "weapon_inst")))
		{
			// if(e.wi_attach_inst != world && e.wi_attach_inst.classname != "weapon_inst")
			t0 = QI(E(e)->wi_attach_inst != G->world);
			if (t0)
			{
				t1 = QI(QCPP_SNE(E(E(e)->wi_attach_inst)->classname, QSTR(53470, "weapon_inst")));
			}
			if (QF(t0) && QF(t1))
			{
				// dprint(sprintf("weapon record repaired: weapon #%g's dagger was a %s\n", e.wi_uid, e.wi_attach_inst.classname));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(53478, "weapon record repaired: weapon #%g's dagger was a %s\n"), E(e)->wi_uid, E(E(e)->wi_attach_inst)->classname.bits ()));
				// e.wi_attach_inst = world;
				Ent (e).set (&qfields::wi_attach_inst, G->world);
				// wi_repaired++;
				G->wi_repaired = G->wi_repaired + 1.0f;
			}
			// continue;
			// e.weaponinst = WeaponInst_Fixed(e.weaponinst, "a main hand or a prop");
		}
		else
		{
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(E(e)->weaponinst.bits ()), QSTR(53479, "a main hand or a prop"));
			Ent (e).set (&qfields::weaponinst, Ent (I(OFS_RETURN)));
			// e.weaponinst2 = WeaponInst_Fixed(e.weaponinst2, "an off hand");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(E(e)->weaponinst2.bits ()), QSTR(53480, "an off hand"));
			Ent (e).set (&qfields::weaponinst2, Ent (I(OFS_RETURN)));
			// e.holsterweaponinst0 = WeaponInst_Fixed(e.holsterweaponinst0, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(E(e)->holsterweaponinst0.bits ()), QSTR(53481, "a holster"));
			Ent (e).set (&qfields::holsterweaponinst0, Ent (I(OFS_RETURN)));
			// e.holsterweaponinst1 = WeaponInst_Fixed(e.holsterweaponinst1, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(E(e)->holsterweaponinst1.bits ()), QSTR(53481, "a holster"));
			Ent (e).set (&qfields::holsterweaponinst1, Ent (I(OFS_RETURN)));
			// e.holsterweaponinst2 = WeaponInst_Fixed(e.holsterweaponinst2, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(E(e)->holsterweaponinst2.bits ()), QSTR(53481, "a holster"));
			Ent (e).set (&qfields::holsterweaponinst2, Ent (I(OFS_RETURN)));
			// e.holsterweaponinst3 = WeaponInst_Fixed(e.holsterweaponinst3, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(E(e)->holsterweaponinst3.bits ()), QSTR(53481, "a holster"));
			Ent (e).set (&qfields::holsterweaponinst3, Ent (I(OFS_RETURN)));
			// e.holsterweaponinst4 = WeaponInst_Fixed(e.holsterweaponinst4, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(E(e)->holsterweaponinst4.bits ()), QSTR(53481, "a holster"));
			Ent (e).set (&qfields::holsterweaponinst4, Ent (I(OFS_RETURN)));
			// e.holsterweaponinst5 = WeaponInst_Fixed(e.holsterweaponinst5, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(E(e)->holsterweaponinst5.bits ()), QSTR(53481, "a holster"));
			Ent (e).set (&qfields::holsterweaponinst5, Ent (I(OFS_RETURN)));
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// };
}

// vr_weaponinst.qc:407
int WeaponInst_Ensure (int p, int xInst, float xWid, float xClip)
{
	const FnFrame frame (fnum::WeaponInst_Ensure, 2);
	int ternary;
	// if(xWid == WID_FIST)
	if (xWid == 0.0f)
	{
		// return xInst;
		return xInst;
	}
	// return WeaponInst_Owned(p, xWid, xInst ? xInst : WeaponInst_New(xClip));
	if (xInst)
	{
		return qc::WeaponInst_Owned(p, xWid, xInst); // (a record: its own)
	}
	ternary = qc::WeaponInst_New(xClip);
	return qc::WeaponInst_OwnedNew(p, xWid, ternary); // (a new one: the one of its kind he last had)
}

// vr_weaponinst.qc:417
int WeaponInst_Carried (float xWid, float xClip, float xUid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_Carried, 2);
	int ternary;
	// return xWid == WID_FIST ? world : WeaponInst_Make(xClip, xUid);
	if (xWid == 0.0f)
	{
		ternary = G->world.ofs ();
		return ternary;
	}
	ternary = qc::WeaponInst_Make(xClip, xUid);
	return ternary;
}

// vr_weaponinst.qc:423
int VRWeaponInstDesc (int e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponInstDesc, 3);
	float ternary;
	int r;
	// entity r = VRGetEntWeaponInst(e, xHand);
	r = qc::VRGetEntWeaponInst(e, xHand);
	// return sprintf("weapon %g #%g clip %g", xHand == cVR_OffHand ? e.weapon2 : e.weapon, r.wi_uid, r.wi_clip);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(e)->weapon2;
	}
	else
	{
		ternary = E(e)->weapon;
	}
	return QBUILTINI(qb::sprintf, QSTR(53482, "weapon %g #%g clip %g"), ternary, E(r)->wi_uid, E(r)->wi_clip);
}

// vr_weaponinst.qc:431
float WeaponInst_HotParm (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_HotParm, 2);
	float t1 = F(77865); // (read before written on a path: the VM's slot)
	float ternary, t0;
	// return (r != world && r.wi_hot_end > time) ? ceil((r.wi_hot_end - time) * 10) : 0;
	t0 = r != G->world.ofs ();
	if (QI(t0))
	{
		t1 = E(r)->wi_hot_end > G->time;
	}
	if (t0 && t1)
	{
		t0 = qbi::ceil((E(r)->wi_hot_end - G->time) * 10.0f);
		ternary = t0;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_weaponinst.qc:436
void WeaponInst_PackHot (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_PackHot, 2);
	// parm65 = WeaponInst_HotParm(p.weaponinst);
	G->parm65 = qc::WeaponInst_HotParm(QI(E(p)->weaponinst.bits ()));
	// parm66 = WeaponInst_HotParm(p.weaponinst2);
	G->parm66 = qc::WeaponInst_HotParm(QI(E(p)->weaponinst2.bits ()));
	// parm67 = WeaponInst_HotParm(p.holsterweaponinst0);
	G->parm67 = qc::WeaponInst_HotParm(QI(E(p)->holsterweaponinst0.bits ()));
	// parm68 = WeaponInst_HotParm(p.holsterweaponinst1);
	G->parm68 = qc::WeaponInst_HotParm(QI(E(p)->holsterweaponinst1.bits ()));
	// parm69 = WeaponInst_HotParm(p.holsterweaponinst2);
	G->parm69 = qc::WeaponInst_HotParm(QI(E(p)->holsterweaponinst2.bits ()));
	// parm70 = WeaponInst_HotParm(p.holsterweaponinst3);
	G->parm70 = qc::WeaponInst_HotParm(QI(E(p)->holsterweaponinst3.bits ()));
	// parm71 = WeaponInst_HotParm(p.holsterweaponinst4);
	G->parm71 = qc::WeaponInst_HotParm(QI(E(p)->holsterweaponinst4.bits ()));
	// parm72 = WeaponInst_HotParm(p.holsterweaponinst5);
	G->parm72 = qc::WeaponInst_HotParm(QI(E(p)->holsterweaponinst5.bits ()));
	// };
}

// vr_weaponinst.qc:448
void WeaponInst_UnpackHotOne (int r, float xTenths)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_UnpackHotOne, 4);
	// if(r != world && xTenths > 0)
	if ((r != G->world.ofs ()) && (xTenths > 0.0f))
	{
		// r.wi_hot_end = time + xTenths / 10;
		Ent (r).set (&qfields::wi_hot_end, G->time + (xTenths / 10.0f));
		// r.wi_heat = 0;
		Ent (r).set (&qfields::wi_heat, 0.0f);
		// vr_hot_any_until = max(vr_hot_any_until, r.wi_hot_end);
		G->vr_hot_any_until = qbi::max_(G->vr_hot_any_until, E(r)->wi_hot_end);
	}
	// };
}

// vr_weaponinst.qc:458
void WeaponInst_UnpackHot (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponInst_UnpackHot, 3);
	// WeaponInst_UnpackHotOne(p.weaponinst, parm65);
	qc::WeaponInst_UnpackHotOne(QI(E(p)->weaponinst.bits ()), G->parm65);
	// WeaponInst_UnpackHotOne(p.weaponinst2, parm66);
	qc::WeaponInst_UnpackHotOne(QI(E(p)->weaponinst2.bits ()), G->parm66);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst0, parm67);
	qc::WeaponInst_UnpackHotOne(QI(E(p)->holsterweaponinst0.bits ()), G->parm67);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst1, parm68);
	qc::WeaponInst_UnpackHotOne(QI(E(p)->holsterweaponinst1.bits ()), G->parm68);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst2, parm69);
	qc::WeaponInst_UnpackHotOne(QI(E(p)->holsterweaponinst2.bits ()), G->parm69);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst3, parm70);
	qc::WeaponInst_UnpackHotOne(QI(E(p)->holsterweaponinst3.bits ()), G->parm70);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst4, parm71);
	qc::WeaponInst_UnpackHotOne(QI(E(p)->holsterweaponinst4.bits ()), G->parm71);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst5, parm72);
	qc::WeaponInst_UnpackHotOne(QI(E(p)->holsterweaponinst5.bits ()), G->parm72);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_insts ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_insts (F(OFS_PARM0));
}
void ArrayGet_wids ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_wids (F(OFS_PARM0));
}
void WeaponInst_Owned ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::WeaponInst_Owned (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void WeaponInst_Disown ()
{
	float *const qg = qcvm->globals;
	qc::WeaponInst_Disown (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void WeaponInst_OwnedSync ()
{
	float *const qg = qcvm->globals;
	qc::WeaponInst_OwnedSync (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void WeaponInst_Find ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::WeaponInst_Find (F(OFS_PARM0));
}
void WeaponInst_IdTop ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::WeaponInst_IdTop ();
}
void WeaponInst_Taken ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::WeaponInst_Taken (F(OFS_PARM0));
}
void WeaponInst_FreeUid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::WeaponInst_FreeUid (F(OFS_PARM0));
}
void WeaponInst_Make ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::WeaponInst_Make (F(OFS_PARM0), F(OFS_PARM1));
}
void WeaponInst_New ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::WeaponInst_New (F(OFS_PARM0));
}
void WeaponInst_Clone ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::WeaponInst_Clone (I(OFS_PARM0));
}
void WeaponInst_SetClip ()
{
	float *const qg = qcvm->globals;
	qc::WeaponInst_SetClip (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRGetEntWeaponInst ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VRGetEntWeaponInst (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Attach_Of ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Attach_Of (I(OFS_PARM0));
}
void VR_Attach_Hand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Attach_Hand (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Attach_Strikes ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Attach_Strikes (F(OFS_PARM0));
}
void VR_Attach_OkKey ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Attach_OkKey (F(OFS_PARM0));
}
void VR_Attach_BladeOn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Attach_BladeOn (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Attach_Embed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Attach_Embed (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Attach_EmbedFire ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Attach_EmbedFire (I(OFS_PARM0), I(OFS_PARM1));
}
void VRSetEntWeaponInst ()
{
	float *const qg = qcvm->globals;
	qc::VRSetEntWeaponInst (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VRGetEntWeaponClip ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetEntWeaponClip (I(OFS_PARM0), F(OFS_PARM1));
}
void VRSetEntWeaponClip ()
{
	float *const qg = qcvm->globals;
	qc::VRSetEntWeaponClip (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRGetWeaponClip ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRGetWeaponClip (F(OFS_PARM0));
}
void VRSetWeaponClip ()
{
	float *const qg = qcvm->globals;
	qc::VRSetWeaponClip (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRGiveEntWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRGiveEntWeapon (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VRCycleEntWeaponInst ()
{
	float *const qg = qcvm->globals;
	qc::VRCycleEntWeaponInst (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRMoveEntWeaponInst ()
{
	float *const qg = qcvm->globals;
	qc::VRMoveEntWeaponInst (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRGetEntHolsterWeaponInst ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VRGetEntHolsterWeaponInst (I(OFS_PARM0), F(OFS_PARM1));
}
void VRSetEntHolsterWeaponInst ()
{
	float *const qg = qcvm->globals;
	qc::VRSetEntHolsterWeaponInst (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void WeaponInst_Fixed ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::WeaponInst_Fixed (I(OFS_PARM0), I(OFS_PARM1));
}
void WeaponInst_RepairAll ()
{
	float *const qg = qcvm->globals;
	qc::WeaponInst_RepairAll ();
	QCPP_DONEG();
}
void WeaponInst_Ensure ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::WeaponInst_Ensure (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void WeaponInst_Carried ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::WeaponInst_Carried (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VRWeaponInstDesc ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VRWeaponInstDesc (I(OFS_PARM0), F(OFS_PARM1));
}
void WeaponInst_HotParm ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::WeaponInst_HotParm (I(OFS_PARM0));
}
void WeaponInst_PackHot ()
{
	float *const qg = qcvm->globals;
	qc::WeaponInst_PackHot (I(OFS_PARM0));
	QCPP_DONEG();
}
void WeaponInst_UnpackHotOne ()
{
	float *const qg = qcvm->globals;
	qc::WeaponInst_UnpackHotOne (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void WeaponInst_UnpackHot ()
{
	float *const qg = qcvm->globals;
	qc::WeaponInst_UnpackHot (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
