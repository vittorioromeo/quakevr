// vr_weaponinst.cpp -- the game code of QuakeC's vr_weaponinst.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
constexpr int parm0 = 4;
constexpr int world = 30;
constexpr int parm1 = 7;
constexpr int parm2 = 10;
constexpr int wi_owned_late = 3805;
constexpr int parm4 = 16;
constexpr int parm6 = 22;
constexpr int parm3 = 13;
constexpr int parm5 = 19;
} // namespace g
namespace fld
{
constexpr int wi_dwvar = 717;
constexpr int vr_owned_vars = 718;
constexpr int wi_adup = 716;
constexpr int weapon = 50;
constexpr int weapon2 = 125;
constexpr int holsterweapon0 = 141;
constexpr int holsterweapon1 = 142;
constexpr int holsterweapon2 = 143;
constexpr int holsterweapon3 = 144;
constexpr int holsterweapon4 = 145;
constexpr int holsterweapon5 = 146;
constexpr int weaponinst = 129;
constexpr int weaponinst2 = 130;
constexpr int holsterweaponinst0 = 131;
constexpr int holsterweaponinst1 = 132;
constexpr int holsterweaponinst2 = 133;
constexpr int holsterweaponinst3 = 134;
constexpr int holsterweaponinst4 = 135;
constexpr int holsterweaponinst5 = 136;
constexpr int netname = 74;
constexpr int wi_uid = 137;
constexpr int classname = 28;
constexpr int wi_clip = 138;
constexpr int wi_attach = 723;
constexpr int wi_heat = 719;
constexpr int wi_heat_at = 720;
constexpr int wi_hot_end = 721;
constexpr int weaponflags2 = 128;
constexpr int weaponflags = 124;
constexpr int wi_attach_inst = 724;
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


// vr_weaponinst.qc:48
int WeaponInst_Owned (int p, float xWid, int xInst)
{
	QCPP_ENTERF(354, 2);
	float v, bit, ternary, t0;
	// if(xInst == world || !(p.flags & FL_CLIENT)) { return xInst; }
	if (xInst == G->world || !(float)((int)E(p)->flags & (int)G->FL_CLIENT_))
	{
		return QRET(xInst);
	}
	// float v = DW_VariantFor(xWid);
	v = qc::DW_VariantFor(xWid);
	// if(!v) { xInst.wi_dwvar = 0; return xInst; }
	if (!QI(v))
	{
		QSETF(xInst, fld::wi_dwvar, 82801, 0.0f);
		return QRET(xInst);
	}
	// if(xInst.wi_adup & AD_UpgradeFor(xWid)) { xInst.wi_dwvar = 0; return xInst; } // (AD's upgraded weapon: its own)
	t0 = E(xInst)->wi_adup;
	t0 = (float)((int)t0 & (int)qc::AD_UpgradeFor(xWid));
	if (t0 != 0.0f)
	{
		QSETF(xInst, fld::wi_dwvar, 82810, 0.0f);
		return QRET(xInst);
	}
	// float bit = v == 1 ? 1 : 2;
	if (v == 1.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 2.0f;
	}
	bit = ternary;
	// if(xInst.wi_dwvar == v) { p.vr_owned_vars = p.vr_owned_vars | bit; return xInst; }
	if (E(xInst)->wi_dwvar == v)
	{
		QSETF(p, fld::vr_owned_vars, 82824, (float)((int)E(p)->vr_owned_vars | (int)bit));
		return QRET(xInst);
	}
	// if(p.vr_owned_vars & bit) { xInst.wi_dwvar = v; xInst.wi_adup = 0; return xInst; } // (one or the other)
	if ((float)((int)E(p)->vr_owned_vars & (int)bit) != 0.0f)
	{
		QSETF(xInst, fld::wi_dwvar, 82831, v);
		QSETF(xInst, fld::wi_adup, 82833, 0.0f);
		return QRET(xInst);
	}
	// xInst.wi_dwvar = 0;
	QSETF(xInst, fld::wi_dwvar, 82836, 0.0f);
	// return xInst;
	return QRET(xInst);
}

// vr_weaponinst.qc:62
void WeaponInst_Disown (int p, float xWid)
{
	QCPP_ENTERF(355, 2);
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
		QSETF(p, fld::vr_owned_vars, 82853, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:70
void WeaponInst_OwnedSync (int p0, float p1)
{
	qcvm_t *const vm = qcvm;
	float *const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	QCCpp_EnterFn (vm, 356);
	constexpr int l_wids = 77501;
	constexpr int l_p = 77499;
	constexpr int l_insts = 77509;
	constexpr int l_i = 77517;
	constexpr int l_r = 77518;
	constexpr int l_return = 1;
	constexpr int l_was = 77519;
	constexpr int l_xLate = 77500;
	// wids[0] = p.weapon; wids[1] = p.weapon2; wids[2] = p.holsterweapon0; wids[3] = p.holsterweapon1;
	QCPP_COUNT(17, 82856);
	I(l_wids) = QCPP_LOAD(I(l_p), fld::weapon);
	I(l_wids + 1) = QCPP_LOAD(I(l_p), fld::weapon2);
	I(l_wids + 2) = QCPP_LOAD(I(l_p), fld::holsterweapon0);
	I(l_wids + 3) = QCPP_LOAD(I(l_p), fld::holsterweapon1);
	// wids[4] = p.holsterweapon2; wids[5] = p.holsterweapon3; wids[6] = p.holsterweapon4; wids[7] = p.holsterweapon5;
	I(l_wids + 4) = QCPP_LOAD(I(l_p), fld::holsterweapon2);
	I(l_wids + 5) = QCPP_LOAD(I(l_p), fld::holsterweapon3);
	I(l_wids + 6) = QCPP_LOAD(I(l_p), fld::holsterweapon4);
	I(l_wids + 7) = QCPP_LOAD(I(l_p), fld::holsterweapon5);
	// insts[0] = p.weaponinst; insts[1] = p.weaponinst2; insts[2] = p.holsterweaponinst0; insts[3] = p.holsterweaponinst1;
	I(l_insts) = QCPP_LOAD(I(l_p), fld::weaponinst);
	I(l_insts + 1) = QCPP_LOAD(I(l_p), fld::weaponinst2);
	I(l_insts + 2) = QCPP_LOAD(I(l_p), fld::holsterweaponinst0);
	I(l_insts + 3) = QCPP_LOAD(I(l_p), fld::holsterweaponinst1);
	// insts[4] = p.holsterweaponinst2; insts[5] = p.holsterweaponinst3; insts[6] = p.holsterweaponinst4;
	I(l_insts + 4) = QCPP_LOAD(I(l_p), fld::holsterweaponinst2);
	I(l_insts + 5) = QCPP_LOAD(I(l_p), fld::holsterweaponinst3);
	I(l_insts + 6) = QCPP_LOAD(I(l_p), fld::holsterweaponinst4);
	// insts[7] = p.holsterweaponinst5;
	I(l_insts + 7) = QCPP_LOAD(I(l_p), fld::holsterweaponinst5);
	// for(float i = 0; i < 8; i++)
	F(l_i) = 0.0f;
	for (;;)
	{
		QCPP_COUNT(2, 82873);
		F(77864) = F(l_i) < 8.0f;
		if (!I(77864)) break;
		// entity r = insts[i];
		QCPP_COUNT(2, 82875);
		I(g::parm0) = I(l_i);
		QCPP_CALL(82876, 1, qct::ArrayGet_insts);
		QCPP_COUNT(3, 82877);
		I(l_r) = I(l_return);
		// if(r == world) { continue; }
		F(77864) = I(l_r) == I(g::world);
		if (I(77864))
		{
			QCPP_COUNT(1, 82880);
			// float was = r.wi_dwvar;
		}
		else
		{
			QCPP_COUNT(3, 82881);
			I(l_was) = QCPP_LOAD(I(l_r), fld::wi_dwvar);
			// WeaponInst_Owned(p, wids[i], r);
			I(g::parm0) = I(l_i);
			QCPP_CALL(82883, 1, qct::ArrayGet_wids);
			QCPP_COUNT(4, 82884);
			I(g::parm0) = I(l_p);
			I(g::parm1) = I(l_return);
			I(g::parm2) = I(l_r);
			QCPP_CALL(82887, 3, qct::WeaponInst_Owned);
			// if(xLate && was != r.wi_dwvar && r.wi_dwvar)
			QCPP_COUNT(2, 82888);
			F(77864) = F(l_xLate) != 0.0f;
			if (I(77864))
			{
				QCPP_COUNT(2, 82890);
				I(77864) = QCPP_LOAD(I(l_r), fld::wi_dwvar);
				F(77864) = F(l_was) != F(77864);
			}
			QCPP_COUNT(4, 82892);
			F(77864) = F(l_xLate) && F(77864);
			I(77865) = QCPP_LOAD(I(l_r), fld::wi_dwvar);
			F(77864) = F(77864) && F(77865);
			if (I(77864))
			{
				// wi_owned_late++;
				QCPP_COUNT(3, 82896);
				F(g::wi_owned_late) = F(g::wi_owned_late) + 1.0f;
				// dprint(sprintf("owned variant: %s's slot %g (weapon %g #%g) was %g, made %g late\n", p.netname, i, wids[i],
				I(g::parm0) = I(l_i);
				QCPP_CALL(82898, 1, qct::ArrayGet_wids);
				// r.wi_uid, was, r.wi_dwvar));
				QCPP_COUNT(8, 82899);
				I(g::parm1) = QCPP_LOAD(I(l_p), fld::netname);
				I(g::parm4) = QCPP_LOAD(I(l_r), fld::wi_uid);
				I(g::parm6) = QCPP_LOAD(I(l_r), fld::wi_dwvar);
				F(g::parm0) = 7.06394556e-41f;
				I(g::parm2) = I(l_i);
				I(g::parm3) = I(l_return);
				I(g::parm5) = I(l_was);
				QCPP_BUILTIN(82906, 7, 65); // sprintf
				QCPP_COUNT(2, 82907);
				I(g::parm0) = I(l_return);
				QCPP_BUILTIN(82908, 1, 22); // dprint
			}
			// }
		}
		QCPP_COUNT(2, 82909);
		F(l_i) = F(l_i) + 1.0f;
	}
	// };
	QCPP_COUNT(1, 82911);
	QCPP_RETURN(0, 82911); return;
}

// vr_weaponinst.qc:119
int WeaponInst_Find (float xUid)
{
	QCPP_ENTERF(357, 4);
	int e;
	// entity e = find(world, classname, "weapon_inst");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53470, "weapon_inst"));
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.wi_uid == xUid)
		if (E(e)->wi_uid == xUid)
		{
			// return e;
			return QRET(e);
		}
		// e = find(e, classname, "weapon_inst");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53470, "weapon_inst"));
	}
	// }
	// return world;
	return QRET(G->world);
}

// vr_weaponinst.qc:134
float WeaponInst_IdTop ()
{
	QCPP_ENTERF(358, 2);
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
			QCPP_LOOP(1);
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
	return QRET(G->qvr_weaponinst_idtop);
}

// vr_weaponinst.qc:149
float WeaponInst_Taken (float xUid)
{
	QCPP_ENTERF(359, 1);
	float t1 = F(77865); // (read before written on a path: the VM's slot)
	float t0;
	// return xUid < WeaponInst_IdTop() && WeaponInst_Find(xUid) != world;
	t0 = xUid < qc::WeaponInst_IdTop();
	if (QI(t0))
	{
		I(OFS_RETURN) = qc::WeaponInst_Find(xUid);
		t1 = I(OFS_RETURN) != G->world;
	}
	return QRET(t0 && t1);
}

// vr_weaponinst.qc:155
float WeaponInst_FreeUid (float xWant)
{
	QCPP_ENTERF(360, 2);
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
			QCPP_LOOP(2);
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
	return QRET(xWant);
}

// vr_weaponinst.qc:171
int WeaponInst_Make (float xClip, float xUid)
{
	QCPP_ENTERF(361, 1);
	int r;
	// entity r = spawn();
	r = QBUILTINI(qb::spawn);
	// r.classname = "weapon_inst";
	QSETI(r, fld::classname, 82990, QSTR(53470, "weapon_inst"));
	// r.wi_uid = WeaponInst_FreeUid(xUid);
	F(OFS_RETURN) = qc::WeaponInst_FreeUid(xUid);
	QSETF(r, fld::wi_uid, 82994, F(OFS_RETURN));
	// r.wi_clip = xClip;
	QSETF(r, fld::wi_clip, 82996, xClip);
	// return r;
	return QRET(r);
}

// vr_weaponinst.qc:180
int WeaponInst_New (float xClip)
{
	QCPP_ENTERF(362, 3);
	// return WeaponInst_Make(xClip, 0);
	return QRET(qc::WeaponInst_Make(xClip, 0.0f));
}

// vr_weaponinst.qc:187
int WeaponInst_Clone (int xFrom)
{
	QCPP_ENTERF(363, 2);
	int r;
	// entity r = WeaponInst_New(xFrom.wi_clip);
	r = qc::WeaponInst_New(E(xFrom)->wi_clip);
	// r.wi_adup = xFrom.wi_adup; // (AD support: its upgrades too)
	QSETF(r, fld::wi_adup, 83007, E(xFrom)->wi_adup);
	// r.wi_dwvar = xFrom.wi_dwvar; // (Dwell support: its variant)
	QSETF(r, fld::wi_dwvar, 83010, E(xFrom)->wi_dwvar);
	// r.wi_attach = xFrom.wi_attach; // (its attachment: vr_attach.qc)
	QSETF(r, fld::wi_attach, 83013, E(xFrom)->wi_attach);
	// r.wi_heat = xFrom.wi_heat; // (its heat: vr_hotblade.qc)
	QSETF(r, fld::wi_heat, 83016, E(xFrom)->wi_heat);
	// r.wi_heat_at = xFrom.wi_heat_at;
	QSETF(r, fld::wi_heat_at, 83019, E(xFrom)->wi_heat_at);
	// r.wi_hot_end = xFrom.wi_hot_end;
	QSETF(r, fld::wi_hot_end, 83022, E(xFrom)->wi_hot_end);
	// return r;
	return QRET(r);
}

// vr_weaponinst.qc:200
void WeaponInst_SetClip (int xInst, float xClip)
{
	QCPP_ENTERF(364, 1);
	// if(xInst)
	if (xInst)
	{
		// xInst.wi_clip = xClip;
		QSETF(xInst, fld::wi_clip, 83026, xClip);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:210
int VRGetEntWeaponInst (int e, float xHand)
{
	QCPP_ENTERF(365, 2);
	// if(xHand == cVR_OffHand) return e.weaponinst2;
	if (xHand == G->cVR_OffHand)
	{
		return QRET(E(e)->weaponinst2);
	}
	// else                     return e.weaponinst;
	return QRET(E(e)->weaponinst);
}

// vr_weaponinst.qc:225
float VR_Attach_Of (int xInst)
{
	QCPP_ENTERF(366, 2);
	float ternary;
	// float(entity xInst) VR_Attach_Of = { return xInst != world ? xInst.wi_attach : 0; };
	if (xInst != G->world)
	{
		ternary = E(xInst)->wi_attach;
		return QRET(ternary);
	}
	ternary = 0.0f;
	return QRET(ternary);
}

// vr_weaponinst.qc:226
float VR_Attach_Hand (int p, float xHand)
{
	QCPP_ENTERF(367, 3);
	// float(entity p, float xHand) VR_Attach_Hand = { return VR_Attach_Of(VRGetEntWeaponInst(p, xHand)); };
	return QRET(qc::VR_Attach_Of(QI(QF(qc::VRGetEntWeaponInst(p, xHand)))));
}

// vr_weaponinst.qc:228
float VR_Attach_Strikes (float xKind)
{
	QCPP_ENTERF(368, 4);
	// float(float xKind) VR_Attach_Strikes = { return xKind == VR_ATT_BAYONET || xKind == VR_ATT_DAGGER; };
	return QRET((xKind == G->TRUE_) || (xKind == G->VR_ATT_DAGGER_));
}

// vr_weaponinst.qc:230
int VR_Attach_OkKey (float xKind)
{
	QCPP_ENTERF(369, 2);
	int ternary;
	// string(float xKind) VR_Attach_OkKey = { return xKind == VR_ATT_DAGGER ? "att2_ok" : "att1_ok"; };
	if (xKind == G->VR_ATT_DAGGER_)
	{
		ternary = QSTR(53471, "att2_ok");
		return QRET(ternary);
	}
	ternary = QSTR(53472, "att1_ok");
	return QRET(ternary);
}

// vr_weaponinst.qc:233
float VR_Attach_BladeOn (int xModel, int xInst)
{
	QCPP_ENTERF(370, 2);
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
	return QRET(t0 && t1);
}

// vr_weaponinst.qc:240
float VR_Attach_Embed (int xModel, int xInst)
{
	QCPP_ENTERF(371, 3);
	float ternary;
	bool t0;
	// return VR_Attach_BladeOn(xModel, xInst) ? 1 : weaponvalue(xModel, "embed");
	t0 = qc::VR_Attach_BladeOn(xModel, xInst) != 0.0f;
	if (t0)
	{
		ternary = 1.0f;
		return QRET(ternary);
	}
	ternary = QBUILTINF(qb::weaponvalue, xModel, QSTR(53473, "embed"));
	return QRET(ternary);
}

// vr_weaponinst.qc:245
float VR_Attach_EmbedFire (int xModel, int xInst)
{
	QCPP_ENTERF(372, 3);
	float ternary;
	bool t0;
	// return VR_Attach_BladeOn(xModel, xInst) ? 1 : weaponvalue(xModel, "embed_fire");
	t0 = qc::VR_Attach_BladeOn(xModel, xInst) != 0.0f;
	if (t0)
	{
		ternary = 1.0f;
		return QRET(ternary);
	}
	ternary = QBUILTINF(qb::weaponvalue, xModel, QSTR(53474, "embed_fire"));
	return QRET(ternary);
}

// vr_weaponinst.qc:255
void VRSetEntWeaponInst (int e, float xHand, int xInst)
{
	QCPP_ENTERF(373, 2);
	// if(xHand == cVR_OffHand) e.weaponinst2 = xInst;
	if (xHand == G->cVR_OffHand)
	{
		QSETI(e, fld::weaponinst2, 83099, xInst);
		// };
		QCPP_LEAVE(); return;
	}
	// else                     e.weaponinst = xInst;
	QSETI(e, fld::weaponinst, 83102, xInst);
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:262
float VRGetEntWeaponClip (int e, float xHand)
{
	QCPP_ENTERF(374, 2);
	// if(xHand == cVR_OffHand) return e.weaponinst2.wi_clip;
	if (xHand == G->cVR_OffHand)
	{
		return QRET(E(E(e)->weaponinst2)->wi_clip);
	}
	// else                     return e.weaponinst.wi_clip;
	return QRET(E(E(e)->weaponinst)->wi_clip);
}

// vr_weaponinst.qc:269
void VRSetEntWeaponClip (int e, float xHand, float xClip)
{
	QCPP_ENTERF(375, 3);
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
			QCPP_LEAVE(); return;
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
		r = qc::WeaponInst_Owned(e, ternary_77504, QI(F(OFS_RETURN)));
		// VRSetEntWeaponInst(e, xHand, r);
		qc::VRSetEntWeaponInst(e, xHand, r);
	}
	// r.wi_clip = xClip;
	QSETF(r, fld::wi_clip, 83142, xClip);
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:284
float VRGetWeaponClip (float xHand)
{
	QCPP_ENTERF(376, 3);
	// return VRGetEntWeaponClip(self, xHand);
	return QRET(qc::VRGetEntWeaponClip(G->self, xHand));
}

// vr_weaponinst.qc:289
void VRSetWeaponClip (float xHand, float xClip)
{
	QCPP_ENTERF(377, 4);
	// VRSetEntWeaponClip(self, xHand, xClip);
	qc::VRSetEntWeaponClip(G->self, xHand, xClip);
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:296
void VRGiveEntWeapon (int e, float xHand, float xWid, float xFlags, float xClip)
{
	QCPP_ENTERF(378, 2);
	int ternary;
	// VR_ADGun_Placed(xWid); // (an AD soldier's gun: its model made and precached first, the hands' models are sent by index)
	qc::VR_ADGun_Placed(xWid);
	// if(xHand == cVR_OffHand) { e.weapon2 = xWid; e.weaponflags2 = xFlags; }
	if (xHand == G->cVR_OffHand)
	{
		QSETF(e, fld::weapon2, 83158, xWid);
		QSETF(e, fld::weaponflags2, 83160, xFlags);
		// else                     { e.weapon = xWid; e.weaponflags = xFlags; }
	}
	else
	{
		QSETF(e, fld::weapon, 83163, xWid);
		QSETF(e, fld::weaponflags, 83165, xFlags);
		// VRSetEntWeaponInst(e, xHand, xWid == WID_FIST ? world : WeaponInst_Owned(e, xWid, WeaponInst_New(xClip)));
	}
	if (xWid == 0.0f)
	{
		ternary = G->world;
	}
	else
	{
		I(OFS_RETURN) = qc::WeaponInst_New(xClip);
		ternary = qc::WeaponInst_Owned(e, xWid, QI(F(OFS_RETURN)));
	}
	qc::VRSetEntWeaponInst(e, xHand, ternary);
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:306
void VRCycleEntWeaponInst (int e, float xHand, float xWid)
{
	QCPP_ENTERF(379, 2);
	int ternary;
	// VRSetEntWeaponInst(e, xHand, xWid == WID_FIST ? world : WeaponInst_Owned(e, xWid, WeaponInst_Clone(VRGetEntWeaponInst(e, xHand))));
	if (xWid == 0.0f)
	{
		ternary = G->world;
	}
	else
	{
		I(OFS_RETURN) = qc::WeaponInst_Clone(QI(QF(qc::VRGetEntWeaponInst(e, xHand))));
		ternary = qc::WeaponInst_Owned(e, xWid, QI(F(OFS_RETURN)));
	}
	qc::VRSetEntWeaponInst(e, xHand, ternary);
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:312
void VRMoveEntWeaponInst (int e, float xFrom, float xTo)
{
	QCPP_ENTERF(380, 3);
	// VRSetEntWeaponInst(e, xTo, VRGetEntWeaponInst(e, xFrom));
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(e, xFrom);
	qc::VRSetEntWeaponInst(e, xTo, QI(F(OFS_RETURN)));
	// VRSetEntWeaponInst(e, xFrom, world);
	qc::VRSetEntWeaponInst(e, xFrom, G->world);
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:319
int VRGetEntHolsterWeaponInst (int e, float xHolster)
{
	QCPP_ENTERF(381, 2);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { return e.holsterweaponinst0; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(E(e)->holsterweaponinst0);
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { return e.holsterweaponinst1; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(E(e)->holsterweaponinst1);
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { return e.holsterweaponinst2; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		return QRET(E(e)->holsterweaponinst2);
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { return e.holsterweaponinst3; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QRET(E(e)->holsterweaponinst3);
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { return e.holsterweaponinst4; }
	if (xHolster == G->FL_CLIENT_)
	{
		return QRET(E(e)->holsterweaponinst4);
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { return e.holsterweaponinst5; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return QRET(E(e)->holsterweaponinst5);
	}
	// return world;
	return QRET(G->world);
}

// vr_weaponinst.qc:330
void VRSetEntHolsterWeaponInst (int e, float xHolster, int xInst)
{
	QCPP_ENTERF(382, 2);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { e.holsterweaponinst0 = xInst; return; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QSETI(e, fld::holsterweaponinst0, 83241, xInst);
		QCPP_LEAVE(); return;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { e.holsterweaponinst1 = xInst; return; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QSETI(e, fld::holsterweaponinst1, 83246, xInst);
		QCPP_LEAVE(); return;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { e.holsterweaponinst2 = xInst; return; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		QSETI(e, fld::holsterweaponinst2, 83251, xInst);
		QCPP_LEAVE(); return;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { e.holsterweaponinst3 = xInst; return; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QSETI(e, fld::holsterweaponinst3, 83256, xInst);
		QCPP_LEAVE(); return;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { e.holsterweaponinst4 = xInst; return; }
	if (xHolster == G->FL_CLIENT_)
	{
		QSETI(e, fld::holsterweaponinst4, 83261, xInst);
		QCPP_LEAVE(); return;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { e.holsterweaponinst5 = xInst; return; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		QSETI(e, fld::holsterweaponinst5, 83266, xInst);
		QCPP_LEAVE(); return;
	}
	// bprint(sprintf("`VRSetEntHolsterWeaponInst`: invalid holster ID: %g\n", xHolster));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53475, "`VRSetEntHolsterWeaponInst`: invalid holster ID: %g\n"), xHolster));
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:351
int WeaponInst_Fixed (int r, int xWhat)
{
	QCPP_ENTERF(383, 2);
	float t0;
	int t1 = I(77865); // (read before written on a path: the VM's slot)
	int n, ternary, ternary_77503;
	// if(r == world || r.classname == "weapon_inst")
	t0 = r == G->world;
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(r)->classname, QSTR(53470, "weapon_inst")));
	}
	if (t0 || QF(t1))
	{
		// return r;
		return QRET(r);
	}
	// entity n = WeaponInst_New(r.wi_clip);
	n = qc::WeaponInst_New(E(r)->wi_clip);
	// n.wi_adup = r.wi_adup;
	QSETF(n, fld::wi_adup, 83286, E(r)->wi_adup);
	// n.wi_dwvar = r.wi_dwvar;
	QSETF(n, fld::wi_dwvar, 83289, E(r)->wi_dwvar);
	// n.wi_attach = r.wi_attach;
	QSETF(n, fld::wi_attach, 83292, E(r)->wi_attach);
	// n.wi_attach_inst = r.wi_attach_inst.classname == "weapon_inst" ? r.wi_attach_inst : world;
	if (QCPP_SEQ(E(E(r)->wi_attach_inst)->classname, QSTR(53470, "weapon_inst")))
	{
		ternary = E(r)->wi_attach_inst;
	}
	else
	{
		ternary = G->world;
	}
	QSETI(n, fld::wi_attach_inst, 83301, ternary);
	// n.wi_heat = r.wi_heat;
	QSETF(n, fld::wi_heat, 83304, E(r)->wi_heat);
	// n.wi_heat_at = r.wi_heat_at;
	QSETF(n, fld::wi_heat_at, 83307, E(r)->wi_heat_at);
	// n.wi_hot_end = r.wi_hot_end;
	QSETF(n, fld::wi_hot_end, 83310, E(r)->wi_hot_end);
	// r.classname == string_null ? "freed edict" : r.classname, r.wi_clip, r.wi_attach, n.wi_uid));
	if (QCPP_SEQ(E(r)->classname, G->string_null))
	{
		ternary_77503 = QSTR(53477, "freed edict");
	}
	else
	{
		ternary_77503 = E(r)->classname;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(53476, "weapon record repaired: %s referred to a %s (clip %g, attach..."), xWhat, ternary_77503, E(r)->wi_clip, E(r)->wi_attach, E(n)->wi_uid));
	// r.wi_clip = 0;
	QSETF(r, fld::wi_clip, 83327, 0.0f);
	// r.wi_adup = 0;
	QSETF(r, fld::wi_adup, 83329, 0.0f);
	// r.wi_dwvar = 0;
	QSETF(r, fld::wi_dwvar, 83331, 0.0f);
	// r.wi_attach = 0;
	QSETF(r, fld::wi_attach, 83333, 0.0f);
	// r.wi_attach_inst = world;
	QSETI(r, fld::wi_attach_inst, 83335, G->world);
	// r.wi_heat = 0;
	QSETF(r, fld::wi_heat, 83337, 0.0f);
	// r.wi_heat_at = 0;
	QSETF(r, fld::wi_heat_at, 83339, 0.0f);
	// r.wi_hot_end = 0;
	QSETF(r, fld::wi_hot_end, 83341, 0.0f);
	// wi_repaired++;
	G->wi_repaired = G->wi_repaired + 1.0f;
	// return n;
	return QRET(n);
}

// vr_weaponinst.qc:381
void WeaponInst_RepairAll ()
{
	QCPP_ENTERF(384, 2);
	int t1 = I(77865); // (read before written on a path: the VM's slot)
	int e, t0;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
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
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(53478, "weapon record repaired: weapon #%g's dagger was a %s\n"), E(e)->wi_uid, QF(E(E(e)->wi_attach_inst)->classname)));
				// e.wi_attach_inst = world;
				QSETI(e, fld::wi_attach_inst, 83367, G->world);
				// wi_repaired++;
				G->wi_repaired = G->wi_repaired + 1.0f;
			}
			// continue;
			// e.weaponinst = WeaponInst_Fixed(e.weaponinst, "a main hand or a prop");
		}
		else
		{
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(QF(E(e)->weaponinst)), QSTR(53479, "a main hand or a prop"));
			QSETI(e, fld::weaponinst, 83374, I(OFS_RETURN));
			// e.weaponinst2 = WeaponInst_Fixed(e.weaponinst2, "an off hand");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(QF(E(e)->weaponinst2)), QSTR(53480, "an off hand"));
			QSETI(e, fld::weaponinst2, 83379, I(OFS_RETURN));
			// e.holsterweaponinst0 = WeaponInst_Fixed(e.holsterweaponinst0, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(QF(E(e)->holsterweaponinst0)), QSTR(53481, "a holster"));
			QSETI(e, fld::holsterweaponinst0, 83384, I(OFS_RETURN));
			// e.holsterweaponinst1 = WeaponInst_Fixed(e.holsterweaponinst1, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(QF(E(e)->holsterweaponinst1)), QSTR(53481, "a holster"));
			QSETI(e, fld::holsterweaponinst1, 83389, I(OFS_RETURN));
			// e.holsterweaponinst2 = WeaponInst_Fixed(e.holsterweaponinst2, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(QF(E(e)->holsterweaponinst2)), QSTR(53481, "a holster"));
			QSETI(e, fld::holsterweaponinst2, 83394, I(OFS_RETURN));
			// e.holsterweaponinst3 = WeaponInst_Fixed(e.holsterweaponinst3, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(QF(E(e)->holsterweaponinst3)), QSTR(53481, "a holster"));
			QSETI(e, fld::holsterweaponinst3, 83399, I(OFS_RETURN));
			// e.holsterweaponinst4 = WeaponInst_Fixed(e.holsterweaponinst4, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(QF(E(e)->holsterweaponinst4)), QSTR(53481, "a holster"));
			QSETI(e, fld::holsterweaponinst4, 83404, I(OFS_RETURN));
			// e.holsterweaponinst5 = WeaponInst_Fixed(e.holsterweaponinst5, "a holster");
			I(OFS_RETURN) = qc::WeaponInst_Fixed(QI(QF(E(e)->holsterweaponinst5)), QSTR(53481, "a holster"));
			QSETI(e, fld::holsterweaponinst5, 83409, I(OFS_RETURN));
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:407
int WeaponInst_Ensure (int p, int xInst, float xWid, float xClip)
{
	QCPP_ENTERF(385, 2);
	int ternary;
	// if(xWid == WID_FIST)
	if (xWid == 0.0f)
	{
		// return xInst;
		return QRET(xInst);
	}
	// return WeaponInst_Owned(p, xWid, xInst ? xInst : WeaponInst_New(xClip));
	if (xInst)
	{
		ternary = xInst;
	}
	else
	{
		ternary = qc::WeaponInst_New(xClip);
	}
	return QRET(qc::WeaponInst_Owned(p, xWid, ternary));
}

// vr_weaponinst.qc:417
int WeaponInst_Carried (float xWid, float xClip, float xUid)
{
	QCPP_ENTERF(386, 2);
	int ternary;
	// return xWid == WID_FIST ? world : WeaponInst_Make(xClip, xUid);
	if (xWid == 0.0f)
	{
		ternary = G->world;
		return QRET(ternary);
	}
	ternary = qc::WeaponInst_Make(xClip, xUid);
	return QRET(ternary);
}

// vr_weaponinst.qc:423
int VRWeaponInstDesc (int e, float xHand)
{
	QCPP_ENTERF(387, 3);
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
	return QRET(QBUILTINI(qb::sprintf, QSTR(53482, "weapon %g #%g clip %g"), ternary, E(r)->wi_uid, E(r)->wi_clip));
}

// vr_weaponinst.qc:431
float WeaponInst_HotParm (int r)
{
	QCPP_ENTERF(388, 2);
	float t1 = F(77865); // (read before written on a path: the VM's slot)
	float ternary, t0;
	// return (r != world && r.wi_hot_end > time) ? ceil((r.wi_hot_end - time) * 10) : 0;
	t0 = r != G->world;
	if (QI(t0))
	{
		t1 = E(r)->wi_hot_end > G->time;
	}
	if (t0 && t1)
	{
		t0 = qbi::ceil((E(r)->wi_hot_end - G->time) * 10.0f);
		ternary = t0;
		return QRET(ternary);
	}
	ternary = 0.0f;
	return QRET(ternary);
}

// vr_weaponinst.qc:436
void WeaponInst_PackHot (int p)
{
	QCPP_ENTERF(389, 2);
	// parm65 = WeaponInst_HotParm(p.weaponinst);
	G->parm65 = qc::WeaponInst_HotParm(QI(QF(E(p)->weaponinst)));
	// parm66 = WeaponInst_HotParm(p.weaponinst2);
	G->parm66 = qc::WeaponInst_HotParm(QI(QF(E(p)->weaponinst2)));
	// parm67 = WeaponInst_HotParm(p.holsterweaponinst0);
	G->parm67 = qc::WeaponInst_HotParm(QI(QF(E(p)->holsterweaponinst0)));
	// parm68 = WeaponInst_HotParm(p.holsterweaponinst1);
	G->parm68 = qc::WeaponInst_HotParm(QI(QF(E(p)->holsterweaponinst1)));
	// parm69 = WeaponInst_HotParm(p.holsterweaponinst2);
	G->parm69 = qc::WeaponInst_HotParm(QI(QF(E(p)->holsterweaponinst2)));
	// parm70 = WeaponInst_HotParm(p.holsterweaponinst3);
	G->parm70 = qc::WeaponInst_HotParm(QI(QF(E(p)->holsterweaponinst3)));
	// parm71 = WeaponInst_HotParm(p.holsterweaponinst4);
	G->parm71 = qc::WeaponInst_HotParm(QI(QF(E(p)->holsterweaponinst4)));
	// parm72 = WeaponInst_HotParm(p.holsterweaponinst5);
	G->parm72 = qc::WeaponInst_HotParm(QI(QF(E(p)->holsterweaponinst5)));
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:448
void WeaponInst_UnpackHotOne (int r, float xTenths)
{
	QCPP_ENTERF(390, 4);
	// if(r != world && xTenths > 0)
	if ((r != G->world) && (xTenths > 0.0f))
	{
		// r.wi_hot_end = time + xTenths / 10;
		QSETF(r, fld::wi_hot_end, 83500, G->time + (xTenths / 10.0f));
		// r.wi_heat = 0;
		QSETF(r, fld::wi_heat, 83502, 0.0f);
		// vr_hot_any_until = max(vr_hot_any_until, r.wi_hot_end);
		G->vr_hot_any_until = qbi::max_(G->vr_hot_any_until, E(r)->wi_hot_end);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_weaponinst.qc:458
void WeaponInst_UnpackHot (int p)
{
	QCPP_ENTERF(391, 3);
	// WeaponInst_UnpackHotOne(p.weaponinst, parm65);
	qc::WeaponInst_UnpackHotOne(QI(QF(E(p)->weaponinst)), G->parm65);
	// WeaponInst_UnpackHotOne(p.weaponinst2, parm66);
	qc::WeaponInst_UnpackHotOne(QI(QF(E(p)->weaponinst2)), G->parm66);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst0, parm67);
	qc::WeaponInst_UnpackHotOne(QI(QF(E(p)->holsterweaponinst0)), G->parm67);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst1, parm68);
	qc::WeaponInst_UnpackHotOne(QI(QF(E(p)->holsterweaponinst1)), G->parm68);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst2, parm69);
	qc::WeaponInst_UnpackHotOne(QI(QF(E(p)->holsterweaponinst2)), G->parm69);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst3, parm70);
	qc::WeaponInst_UnpackHotOne(QI(QF(E(p)->holsterweaponinst3)), G->parm70);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst4, parm71);
	qc::WeaponInst_UnpackHotOne(QI(QF(E(p)->holsterweaponinst4)), G->parm71);
	// WeaponInst_UnpackHotOne(p.holsterweaponinst5, parm72);
	qc::WeaponInst_UnpackHotOne(QI(QF(E(p)->holsterweaponinst5)), G->parm72);
	// };
	QCPP_LEAVE(); return;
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
