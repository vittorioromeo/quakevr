// vr_flatdualreload.cpp -- the game code of QuakeC's vr_flatdualreload.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_fdrl_hs1 = 2166;
constexpr int vr_fdrl_hs0 = 2165;
constexpr int vr_flatrl = 2126;
constexpr int vr_fdrl_step = 2160;
constexpr int vr_fdrl_at = 2161;
constexpr int vr_fdrl_trip = 2164;
constexpr int vr_fprl_end = 2155;
constexpr int vr_fdrl_quietat = 2175;
constexpr int vr_fdrl_hintat = 2174;
constexpr int vr_fdrl_wid1 = 2168;
constexpr int vr_fdrl_inst1 = 2170;
constexpr int vr_fdrl_need1 = 2172;
constexpr int vr_fdrl_wid0 = 2167;
constexpr int vr_fdrl_inst0 = 2169;
constexpr int vr_fdrl_need0 = 2171;
constexpr int vr_fdrl_first = 2163;
constexpr int vr_fdrl_t0 = 2162;
constexpr int vr_fdrl_total = 2173;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int strcat = 9630;
constexpr int cvar_set = 49;
} // namespace qb
} // namespace

namespace qc
{

// vr_flatdualreload.qc:67
float VR_FlatDual_On (int p)
{
	QCPP_ENTERF(3166, 3);
	// return p.vr_fdrl_step != 0;
	return QRET(E(p)->vr_fdrl_step != 0.0f);
}

// vr_flatdualreload.qc:72
float VR_FlatDual_Speed ()
{
	QCPP_ENTERF(3167, 2);
	// float() VR_FlatDual_Speed = { return min(3, max(0.5, cvar_hget(cvarh_vr_reload_speed))); };
	F(OFS_PARM0) = G->cvarh_vr_reload_speed;
	QCPP_BUILTIN(214276, 1, 241); // cvar_hget
	F(OFS_PARM0) = 0.5f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(214279, 2, 58); // max
	F(OFS_PARM0) = 3.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(214282, 2, 57); // min
	return QRET(F(OFS_RETURN));
}

// vr_flatdualreload.qc:73
float VR_FlatDual_Down ()
{
	QCPP_ENTERF(3168, 2);
	float t0;
	// float() VR_FlatDual_Down = { return max(0.05, cvar_hget(cvarh_vr_flat_dual_reload_down)) / VR_FlatDual_Speed(); };
	t0 = qbi::max_(0.0500000007f, qbi::cvar_hget(G->cvarh_vr_flat_dual_reload_down));
	t0 = t0 / qc::VR_FlatDual_Speed();
	return QRET(t0);
}

// vr_flatdualreload.qc:74
float VR_FlatDual_Pause ()
{
	QCPP_ENTERF(3169, 2);
	float t0;
	// float() VR_FlatDual_Pause = { return max(0, cvar_hget(cvarh_vr_flat_dual_reload_pause)) / VR_FlatDual_Speed(); };
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_dual_reload_pause));
	t0 = t0 / qc::VR_FlatDual_Speed();
	return QRET(t0);
}

// vr_flatdualreload.qc:76
float VR_FlatDual_Hs (float xHand)
{
	QCPP_ENTERF(3170, 2);
	float ternary;
	// float(float xHand) VR_FlatDual_Hs = { return xHand == cVR_MainHand ? self.vr_fdrl_hs1 : self.vr_fdrl_hs0; };
	if (xHand == G->TRUE_)
	{
		ternary = E(G->self)->vr_fdrl_hs1;
		return QRET(ternary);
	}
	ternary = E(G->self)->vr_fdrl_hs0;
	return QRET(ternary);
}

// vr_flatdualreload.qc:77
float VR_FlatDual_Wid (float xHand)
{
	QCPP_ENTERF(3171, 2);
	float ternary;
	// float(float xHand) VR_FlatDual_Wid = { return xHand == cVR_MainHand ? self.vr_fdrl_wid1 : self.vr_fdrl_wid0; };
	if (xHand == G->TRUE_)
	{
		ternary = E(G->self)->vr_fdrl_wid1;
		return QRET(ternary);
	}
	ternary = E(G->self)->vr_fdrl_wid0;
	return QRET(ternary);
}

// vr_flatdualreload.qc:78
int VR_FlatDual_Inst (float xHand)
{
	QCPP_ENTERF(3172, 2);
	int ternary;
	// entity(float xHand) VR_FlatDual_Inst = { return xHand == cVR_MainHand ? self.vr_fdrl_inst1 : self.vr_fdrl_inst0; };
	if (xHand == G->TRUE_)
	{
		ternary = E(G->self)->vr_fdrl_inst1;
		return QRET(ternary);
	}
	ternary = E(G->self)->vr_fdrl_inst0;
	return QRET(ternary);
}

// vr_flatdualreload.qc:79
float VR_FlatDual_Need (float xHand)
{
	QCPP_ENTERF(3173, 2);
	float ternary;
	// float(float xHand) VR_FlatDual_Need = { return xHand == cVR_MainHand ? self.vr_fdrl_need1 : self.vr_fdrl_need0; };
	if (xHand == G->TRUE_)
	{
		ternary = E(G->self)->vr_fdrl_need1;
		return QRET(ternary);
	}
	ternary = E(G->self)->vr_fdrl_need0;
	return QRET(ternary);
}

// vr_flatdualreload.qc:82
void VR_FlatDual_SetHs (float xHand, float xHs)
{
	QCPP_ENTERF(3174, 2);
	// if(xHand == cVR_MainHand) { self.vr_fdrl_hs1 = xHs; } else { self.vr_fdrl_hs0 = xHs; }
	if (xHand == G->TRUE_)
	{
		QSETF(G->self, fld::vr_fdrl_hs1, 214328, xHs);
		// };
		QCPP_LEAVE(); return;
	}
	// if(xHand == cVR_MainHand) { self.vr_fdrl_hs1 = xHs; } else { self.vr_fdrl_hs0 = xHs; }
	QSETF(G->self, fld::vr_fdrl_hs0, 214331, xHs);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatdualreload.qc:88
float VR_FlatDual_HoldsOwn (float xHand)
{
	QCPP_ENTERF(3175, 10);
	float t10 = F(77510); // (read before written on a path: the VM's slot)
	float t4, t11;
	// return !VRIsHandWeaponless(self, xHand) && VRGetEntWeapon(self, xHand) == VR_FlatDual_Wid(xHand) &&
	t4 = !(((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f);
	if (QI(t4))
	{
		t11 = (E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand));
		t10 = t11 == qc::VR_FlatDual_Wid(xHand);
	}
	t4 = t4 && t10;
	if (QI(t4))
	{
		// VRGetEntWeaponInst(self, xHand) == VR_FlatDual_Inst(xHand);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self, xHand);
		t10 = F(OFS_RETURN);
		t10 = QI(t10) == qc::VR_FlatDual_Inst(xHand);
	}
	return QRET(t4 && t10);
}

// vr_flatdualreload.qc:95
float VR_FlatDual_InHolster (float xHand)
{
	QCPP_ENTERF(3176, 2);
	float t1 = F(77503); // (read before written on a path: the VM's slot)
	float hs, spot, t0;
	// float hs = VR_FlatDual_Hs(xHand);
	hs = qc::VR_FlatDual_Hs(xHand);
	// if(hs <= 0)
	if (hs <= 0.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// float spot = VR_FlatHolster_Hotspot(hs - 1);
	spot = qc::VR_FlatHolster_Hotspot(hs - 1.0f);
	// return getHolsterWeapon(spot) == VR_FlatDual_Wid(xHand) && VRGetEntHolsterWeaponInst(self, spot) == VR_FlatDual_Inst(xHand);
	F(OFS_RETURN) = qc::getHolsterWeapon(spot);
	t0 = F(OFS_RETURN);
	t0 = t0 == qc::VR_FlatDual_Wid(xHand);
	if (QI(t0))
	{
		I(OFS_RETURN) = qc::VRGetEntHolsterWeaponInst(G->self, spot);
		t1 = F(OFS_RETURN);
		t1 = QI(t1) == qc::VR_FlatDual_Inst(xHand);
	}
	return QRET(t0 && t1);
}

// vr_flatdualreload.qc:107
float VR_FlatDual_HandFree (float xHand)
{
	QCPP_ENTERF(3177, 10);
	float t4, t6;
	// return VRIsHandWeaponless(self, xHand) && VR_Carry_Held(self, xHand) == world && VR_HandGrenade_PouchHandEmpty(self, xHand);
	t6 = ((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	t4 = t6 != 0.0f;
	if (QI(t4))
	{
		I(OFS_RETURN) = qc::VR_Carry_Held(G->self, xHand);
		t4 = I(OFS_RETURN) == G->world;
	}
	t4 = t6 && t4;
	if (QI(t4))
	{
		F(OFS_RETURN) = qc::VR_HandGrenade_PouchHandEmpty(G->self, xHand);
	}
	return QRET(t4 && F(OFS_RETURN));
}

// vr_flatdualreload.qc:113
float VR_FlatDual_ClipOf (float xHand)
{
	QCPP_ENTERF(3178, 2);
	float ternary;
	int inst;
	bool t0;
	// if(VR_FlatDual_HoldsOwn(xHand))
	t0 = qc::VR_FlatDual_HoldsOwn(xHand) != 0.0f;
	if (t0)
	{
		// return VRGetEntWeaponClip(self, xHand);
		return QRET(qc::VRGetEntWeaponClip(G->self, xHand));
	}
	// entity inst = VR_FlatDual_Inst(xHand);
	inst = qc::VR_FlatDual_Inst(xHand);
	// return inst != world ? inst.wi_clip : 0;
	if (inst != G->world)
	{
		ternary = E(inst)->wi_clip;
		return QRET(ternary);
	}
	ternary = 0.0f;
	return QRET(ternary);
}

// vr_flatdualreload.qc:123
float VR_FlatDual_Total ()
{
	QCPP_ENTERF(3179, 3);
	float a0, a1, n, t0;
	// float a0 = WeaponIdToAmmoId(self.vr_fdrl_wid0, 0);
	a0 = qc::WeaponIdToAmmoId(E(G->self)->vr_fdrl_wid0, 0.0f);
	// float a1 = WeaponIdToAmmoId(self.vr_fdrl_wid1, 0);
	a1 = qc::WeaponIdToAmmoId(E(G->self)->vr_fdrl_wid1, 0.0f);
	// float n = VR_FlatDual_ClipOf(cVR_OffHand) + VR_FlatDual_ClipOf(cVR_MainHand);
	F(OFS_RETURN) = qc::VR_FlatDual_ClipOf(G->cVR_OffHand);
	t0 = F(OFS_RETURN);
	n = t0 + qc::VR_FlatDual_ClipOf(G->TRUE_);
	// if(a1 != AID_NONE)
	if (a1 != G->cVR_OffHand)
	{
		// n += VR_AmmoUtil_GetAmmoCountByAmmoId(self, a1);
		n = n + qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self, a1);
	}
	// if(a0 != AID_NONE && a0 != a1)
	if ((a0 != G->cVR_OffHand) && (a0 != a1))
	{
		// n += VR_AmmoUtil_GetAmmoCountByAmmoId(self, a0);
		n = n + qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self, a0);
	}
	// return n;
	return QRET(n);
}

// vr_flatdualreload.qc:140
void VR_FlatDual_SendBits ()
{
	QCPP_ENTERF(3180, 5);
	float bits, t0;
	// float bits = 0;
	bits = 0.0f;
	// if(self.vr_fdrl_trip & 1)
	if ((float)((int)E(G->self)->vr_fdrl_trip & (int)1.0f) != 0.0f)
	{
		// bits += 128 + 512 * max(0, self.vr_fdrl_hs0 - 1);
		t0 = 512.0f * qbi::max_(0.0f, E(G->self)->vr_fdrl_hs0 - 1.0f);
		bits = bits + (128.0f + t0);
	}
	// if(self.vr_fdrl_trip & 2)
	if ((float)((int)E(G->self)->vr_fdrl_trip & (int)2.0f) != 0.0f)
	{
		// bits += 256 + 4096 * max(0, self.vr_fdrl_hs1 - 1);
		t0 = 4096.0f * qbi::max_(0.0f, E(G->self)->vr_fdrl_hs1 - 1.0f);
		bits = bits + (256.0f + t0);
	}
	// self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & VR_FDRL_BITS) + bits;
	t0 = (E(G->self)->vr_flatrl - (float)((int)E(G->self)->vr_flatrl & (int)G->VR_FDRL_BITS_)) + bits;
	QSETF(G->self, fld::vr_flatrl, 214487, t0);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatdualreload.qc:154
void VR_FlatDual_Step (float xStep, float xTrip)
{
	QCPP_ENTERF(3181, 7);
	// self.vr_fdrl_step = xStep;
	QSETF(G->self, fld::vr_fdrl_step, 214490, xStep);
	// self.vr_fdrl_at = time;
	QSETF(G->self, fld::vr_fdrl_at, 214492, G->time);
	// self.vr_fdrl_trip = xTrip;
	QSETF(G->self, fld::vr_fdrl_trip, 214494, xTrip);
	// VR_FlatDual_SendBits();
	qc::VR_FlatDual_SendBits();
	// };
	QCPP_LEAVE(); return;
}

// vr_flatdualreload.qc:163
int VR_FlatDual_Where (float xHand)
{
	QCPP_ENTERF(3182, 3);
	float t12 = F(77514); // (read before written on a path: the VM's slot)
	float o, t0, t6, t13;
	int at;
	// string at = "gone";
	at = QSTR(57367, "gone");
	// if(VR_FlatDual_HoldsOwn(xHand))
	t0 = qc::VR_FlatDual_HoldsOwn(xHand) != 0.0f;
	if (QI(t0))
	{
		// at = "hand";
		at = QSTR(57368, "hand");
		// else if(VR_FlatDual_InHolster(xHand))
	}
	else
	{
		t0 = qc::VR_FlatDual_InHolster(xHand) != 0.0f;
		if (QI(t0))
		{
			// at = sprintf("holster %g", VR_FlatDual_Hs(xHand) - 1);
			t0 = qc::VR_FlatDual_Hs(xHand) - 1.0f;
			at = QBUILTINI(qb::sprintf, QSTR(55898, "holster %g"), t0);
			// else
			// float o = VRGetOtherHand(xHand);
		}
		else
		{
			o = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
			// if(!VRIsHandWeaponless(self, o) && VRGetEntWeapon(self, o) == VR_FlatDual_Wid(xHand) &&
			t6 = !(((E(G->self)->weapon * (o != G->cVR_OffHand)) + (E(G->self)->weapon2 * (o == G->cVR_OffHand))) == 0.0f);
			if (QI(t6))
			{
				t13 = (E(G->self)->weapon * (o != G->cVR_OffHand)) + (E(G->self)->weapon2 * (o == G->cVR_OffHand));
				t12 = t13 == qc::VR_FlatDual_Wid(xHand);
			}
			t6 = t6 && t12;
			if (QI(t6))
			{
				// VRGetEntWeaponInst(self, o) == VR_FlatDual_Inst(xHand))
				I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self, o);
				t12 = F(OFS_RETURN);
				t12 = QI(t12) == qc::VR_FlatDual_Inst(xHand);
			}
			if (t6 && t12)
			{
				// at = "other hand";
				at = QSTR(57369, "other hand");
			}
			// return sprintf("%s: weapon %g clip %g %s", VR_FlatReload_HandName(xHand), VR_FlatDual_Wid(xHand), VR_FlatDual_ClipOf(xHand), at);
		}
	}
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
	t6 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_FlatDual_Wid(xHand);
	t12 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_FlatDual_ClipOf(xHand);
	return QRET(QBUILTINI(qb::sprintf, QSTR(57370, "%s: weapon %g clip %g %s"), t6, t12, F(OFS_RETURN), at));
}

// vr_flatdualreload.qc:187
void VR_FlatDual_End (int xWhy)
{
	QCPP_ENTERF(3183, 5);
	float t0, t1, t2;
	// vr_fdrl_ends++;
	G->vr_fdrl_ends = G->vr_fdrl_ends + 1.0f;
	// dprint(sprintf("flat dual reload: end (%s; %.2f s in all): %s; %s; rounds %g of %g", xWhy, time - self.vr_fdrl_t0,
	t0 = G->time - E(G->self)->vr_fdrl_t0;
	// VR_FlatDual_Where(cVR_MainHand), VR_FlatDual_Where(cVR_OffHand), VR_FlatDual_Total(), self.vr_fdrl_total));
	I(OFS_RETURN) = qc::VR_FlatDual_Where(G->TRUE_);
	t1 = F(OFS_RETURN);
	t2 = QF(qc::VR_FlatDual_Where(G->cVR_OffHand));
	F(OFS_RETURN) = qc::VR_FlatDual_Total();
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57371, "flat dual reload: end (%s; %.2f s in all): %s; %s; rounds %g..."), xWhy, t0, t1, t2, F(OFS_RETURN), E(G->self)->vr_fdrl_total));
	// vr_fdrl_ends));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57372, " (starts %g, refused %g, interrupted %g, ends %g)\n"), G->vr_fdrl_starts, G->vr_fdrl_refused, G->vr_fdrl_interrupts, G->vr_fdrl_ends));
	// self.vr_fdrl_step = 0;
	QSETF(G->self, fld::vr_fdrl_step, 214596, 0.0f);
	// self.vr_fdrl_trip = 0;
	QSETF(G->self, fld::vr_fdrl_trip, 214598, 0.0f);
	// VR_FlatDual_SendBits();
	qc::VR_FlatDual_SendBits();
	// };
	QCPP_LEAVE(); return;
}

// vr_flatdualreload.qc:200
void VR_FlatDual_Clear ()
{
	QCPP_ENTERF(3184, 3);
	float t0;
	// if(self.vr_fdrl_step != 0)
	if (E(G->self)->vr_fdrl_step != 0.0f)
	{
		// dprint("flat dual reload: dropped (a new life)\n");
		QBUILTIN(qb::dprint, QSTR(57373, "flat dual reload: dropped (a new life)\n"));
	}
	// self.vr_fdrl_step = 0;
	QSETF(G->self, fld::vr_fdrl_step, 214607, 0.0f);
	// self.vr_fdrl_trip = 0;
	QSETF(G->self, fld::vr_fdrl_trip, 214609, 0.0f);
	// self.vr_fdrl_hs0 = self.vr_fdrl_hs1 = 0;
	QSETF(G->self, fld::vr_fdrl_hs1, 214611, 0.0f);
	QSETF(G->self, fld::vr_fdrl_hs0, 214613, 0.0f);
	// self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & VR_FDRL_BITS);
	t0 = E(G->self)->vr_flatrl - (float)((int)E(G->self)->vr_flatrl & (int)G->VR_FDRL_BITS_);
	QSETF(G->self, fld::vr_flatrl, 214619, t0);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatdualreload.qc:214
void VR_FlatDual_Die ()
{
	QCPP_ENTERF(3185, 2);
	float t0;
	// if(!VR_FlatDual_On(self))
	t0 = qc::VR_FlatDual_On(G->self);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_FlatReload_ProcCancelAll("dual reload: death");
	qc::VR_FlatReload_ProcCancelAll(QSTR(57374, "dual reload: death"));
	// dprint(sprintf("flat dual reload: dropped (death): %s; %s\n", VR_FlatDual_Where(cVR_MainHand), VR_FlatDual_Where(cVR_OffHand)));
	I(OFS_RETURN) = qc::VR_FlatDual_Where(G->TRUE_);
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VR_FlatDual_Where(G->cVR_OffHand);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57375, "flat dual reload: dropped (death): %s; %s\n"), t0, F(OFS_RETURN)));
	// self.vr_fdrl_step = 0; // (said above)
	QSETF(G->self, fld::vr_fdrl_step, 214640, 0.0f);
	// VR_FlatDual_Clear();
	qc::VR_FlatDual_Clear();
	// };
	QCPP_LEAVE(); return;
}

// vr_flatdualreload.qc:229
float VR_FlatDual_Put (float xHand)
{
	QCPP_ENTERF(3186, 2);
	float t1 = F(82190); // (read before written on a path: the VM's slot)
	float hs, spot, t0;
	// float hs = VR_FlatDual_Hs(xHand);
	hs = qc::VR_FlatDual_Hs(xHand);
	// float spot = VR_FlatHolster_Hotspot(max(0, hs - 1));
	spot = qc::VR_FlatHolster_Hotspot(qbi::max_(0.0f, hs - 1.0f));
	// if(hs <= 0 || getHolsterWeapon(spot) != WID_FIST || !VR_FlatDual_HoldsOwn(xHand))
	t0 = hs <= 0.0f;
	if (!QI(t0))
	{
		t1 = qc::getHolsterWeapon(spot) != 0.0f;
	}
	if ((t0 || t1) || !qc::VR_FlatDual_HoldsOwn(xHand))
	{
		// VR_FlatReload_HandName(xHand), hs - 1));
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57376, "flat dual reload: %s hand: holster %g not free or the gun go..."), F(OFS_RETURN), hs - 1.0f));
		// return FALSE;
		return QRET(0.0f);
	}
	// VR_FlatReload_EjectNow(xHand, "dual reload: holstered");
	qc::VR_FlatReload_EjectNow(xHand, QSTR(57377, "dual reload: holstered"));
	// VR_FlatReload_RvEjectFrame(xHand, TRUE);
	qc::VR_FlatReload_RvEjectFrame(xHand, G->TRUE_);
	// VR_FlatReload_ProcCloseHand(xHand, "dual reload: holstered");
	qc::VR_FlatReload_ProcCloseHand(xHand, QSTR(57377, "dual reload: holstered"));
	// VRHandStopFiring(self, xHand);
	qc::VRHandStopFiring(G->self, xHand);
	// VRHolsterHandWeapon(self, xHand, spot);
	qc::VRHolsterHandWeapon(G->self, xHand, spot);
	// VR_FlatHolster_Remember(xHand, -1);
	qc::VR_FlatHolster_Remember(xHand, -1.0f);
	// dprint(sprintf("flat dual reload: %s hand put its gun in holster %g (%.2f s)\n", VR_FlatReload_HandName(xHand), hs - 1,
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
	// time - self.vr_fdrl_at));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57378, "flat dual reload: %s hand put its gun in holster %g (%.2f s)..."), F(OFS_RETURN), hs - 1.0f, G->time - E(G->self)->vr_fdrl_at));
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_flatdualreload.qc:251
float VR_FlatDual_Draw (float xHand)
{
	QCPP_ENTERF(3187, 2);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t0, t2, t3;
	// if(!VR_FlatDual_InHolster(xHand) || !VR_FlatDual_HandFree(xHand))
	if (!qc::VR_FlatDual_InHolster(xHand) || !qc::VR_FlatDual_HandFree(xHand))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(!VR_FlatHolster_DrawInto(xHand, VR_FlatDual_Hs(xHand) - 1))
	t0 = qc::VR_FlatDual_Hs(xHand) - 1.0f;
	t0 = qc::VR_FlatHolster_DrawInto(xHand, t0);
	if (!QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// dprint(sprintf("flat dual reload: %s hand drew its gun from holster %g (%.2f s): clip %g of %g\n", VR_FlatReload_HandName(xHand),
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
	// VR_FlatDual_Hs(xHand) - 1, time - self.vr_fdrl_at, VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand)));
	t0 = F(OFS_RETURN);
	t1 = qc::VR_FlatDual_Hs(xHand) - 1.0f;
	t2 = G->time - E(G->self)->vr_fdrl_at;
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self, xHand);
	t3 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self, xHand);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57379, "flat dual reload: %s hand drew its gun from holster %g (%.2f..."), t0, t1, t2, t3, F(OFS_RETURN)));
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_flatdualreload.qc:268
float VR_FlatDual_ChooseHs (float xHand, float xVacant)
{
	QCPP_ENTERF(3188, 4);
	float i;
	// float i = VR_FlatHolster_FreeFor(xHand, -1, xVacant);
	i = qc::VR_FlatHolster_FreeFor(xHand, -1.0f, xVacant);
	// VR_FlatDual_SetHs(xHand, i + 1);
	qc::VR_FlatDual_SetHs(xHand, i + 1.0f);
	// return i >= 0;
	return QRET(i >= 0.0f);
}

// vr_flatdualreload.qc:277
float VR_FlatDual_StillNeeds (float xHand)
{
	QCPP_ENTERF(3189, 2);
	float t0;
	// return VR_FlatDual_Need(xHand) && VR_FlatReload_Can(xHand);
	t0 = qc::VR_FlatDual_Need(xHand);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_FlatReload_Can(xHand);
	}
	return QRET(t0 && F(OFS_RETURN));
}

// vr_flatdualreload.qc:283
float VR_FlatDual_Load (float xHand)
{
	QCPP_ENTERF(3190, 2);
	// if(!VR_FlatDual_HoldsOwn(xHand) || !VR_FlatReload_ProcWanted(xHand))
	if (!qc::VR_FlatDual_HoldsOwn(xHand) || !qc::VR_FlatReload_ProcWanted(xHand))
	{
		// VR_FlatReload_HandName(xHand)));
		I(OFS_RETURN) = qc::VR_FlatReload_HandName(xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57380, "flat dual reload: %s hand's gun not reloaded (nothing to loa..."), F(OFS_RETURN)));
		// return FALSE;
		return QRET(0.0f);
	}
	// self.vr_fprl_end = 0;
	QSETF(G->self, fld::vr_fprl_end, 214789, 0.0f);
	// VR_FlatReload_ProcStart(xHand, "dual reload");
	qc::VR_FlatReload_ProcStart(xHand, QSTR(57381, "dual reload"));
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_flatdualreload.qc:297
void VR_FlatDual_Interrupt (int xWhy)
{
	QCPP_ENTERF(3191, 7);
	float trip, h, t0;
	int ternary;
	// vr_fdrl_interrupts++;
	G->vr_fdrl_interrupts = G->vr_fdrl_interrupts + 1.0f;
	// self.vr_fdrl_quietat = time + 1.5; // (an empty clip doesn't start it again at once: the fire button still held)
	QSETF(G->self, fld::vr_fdrl_quietat, 214797, G->time + 1.5f);
	// VR_FlatReload_ProcCancelAll(strcat("dual reload: ", xWhy));
	qc::VR_FlatReload_ProcCancelAll(QI(QBUILTINF(qb::strcat, QSTR(57382, "dual reload: "), xWhy)));
	// float trip = 0;
	trip = 0.0f;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(h < 2.0f)) break;
		// if(VR_FlatDual_InHolster(h) && VR_FlatDual_HandFree(h))
		t0 = qc::VR_FlatDual_InHolster(h);
		if (t0 != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_FlatDual_HandFree(h);
		}
		if (t0 && F(OFS_RETURN))
		{
			// trip = trip | VR_FlatReload_Bit(h);
			trip = (float)((int)trip | (int)qc::VR_FlatReload_Bit(h));
		}
		// }
		h = h + 1.0f;
	}
	// trip ? "drawing the holstered gun back" : "nothing to draw back"));
	if (trip != 0.0f)
	{
		ternary = QSTR(57384, "drawing the holstered gun back");
	}
	else
	{
		ternary = QSTR(57385, "nothing to draw back");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57383, "flat dual reload: interrupted (%s; step %g): %s\n"), xWhy, E(G->self)->vr_fdrl_step, ternary));
	// if(!trip)
	if (!QI(trip))
	{
		// VR_FlatDual_End(strcat("interrupted: ", xWhy));
		qc::VR_FlatDual_End(QI(QBUILTINF(qb::strcat, QSTR(57386, "interrupted: "), xWhy)));
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_FlatDual_Step(VR_FDRL_RESTORE, trip);
	qc::VR_FlatDual_Step(G->QVR_HS_RIGHT_UPPER_HOLSTER_, trip);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatdualreload.qc:322
float VR_FlatDual_Try (float xAuto, int xWhy)
{
	QCPP_ENTERF(3192, 2);
	float t1 = F(77514); // (read before written on a path: the VM's slot)
	float t10 = F(77523); // (read before written on a path: the VM's slot)
	float t13 = F(77526); // (read before written on a path: the VM's slot)
	float h, needM, needO, first, ternary, other, ow, ofl, wid, need, ternary_77512, t0, t7, t14, t24, t25, t30, t31;
	int t15 = I(77528); // (read before written on a path: the VM's slot)
	int inst;
	// if(VR_FlatDual_On(self))
	t0 = qc::VR_FlatDual_On(G->self) != 0.0f;
	if (QI(t0))
	{
		// return TRUE; // (it drives the reloads itself)
		return QRET(G->TRUE_);
	}
	// if(!VR_FlatPlay(self) || !self.ishuman || self.health <= 0 || !cvar_hget(cvarh_vr_flat_dual_reload) ||
	t0 = !qc::VR_FlatPlay(G->self);
	if (!QI(t0))
	{
		t1 = !E(G->self)->ishuman;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_flat_dual_reload);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// !cvar_hget(cvarh_vr_flat_proc_reload) || !VR_FlatHolsters(self))
		t1 = !qbi::cvar_hget(G->cvarh_vr_flat_proc_reload);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !qc::VR_FlatHolsters(G->self);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// for(h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(h < 2.0f)) break;
		// if(VRIsHandWeaponless(self, h) || (VRGetEntWeaponFlags(self, h) & QVR_WPNFLAG_FOREGRIP_CARRIED) ||
		t7 = ((E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand))) == 0.0f;
		if (!(t7 != 0.0f))
		{
			t10 = (float)((int)((E(G->self)->weaponflags * (h != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (h == G->cVR_OffHand))) & (int)G->VR_ATT_DAGGER_);
		}
		t7 = t7 || t10;
		if (!QI(t7))
		{
			// VR_Carry_Held(self, h) != world || VR_PropFire_Held(self, h) != world || VR_FlatReload_Busy(self, h) ||
			I(OFS_RETURN) = qc::VR_Carry_Held(G->self, h);
			t10 = I(OFS_RETURN) != G->world;
		}
		t7 = t7 || t10;
		if (!QI(t7))
		{
			I(OFS_RETURN) = qc::VR_PropFire_Held(G->self, h);
			t10 = I(OFS_RETURN) != G->world;
		}
		t7 = (t7 || t10) || qc::VR_FlatReload_Busy(G->self, h);
		if (!QI(t7))
		{
			// VR_FlatReload_ProcIn(self, h))
			F(OFS_RETURN) = qc::VR_FlatReload_ProcIn(G->self, h);
		}
		if (t7 || F(OFS_RETURN))
		{
			// return FALSE; // (not two guns held each in its hand)
			return QRET(0.0f);
		}
		// }
		h = h + 1.0f;
	}
	// float needM = VR_FlatReload_Can(cVR_MainHand);
	needM = qc::VR_FlatReload_Can(G->TRUE_);
	// float needO = VR_FlatReload_Can(cVR_OffHand);
	needO = qc::VR_FlatReload_Can(G->cVR_OffHand);
	// if((!needM && !needO) || (needM && !VR_FlatReload_ProcKind(cVR_MainHand)) || (needO && !VR_FlatReload_ProcKind(cVR_OffHand)))
	t10 = !needO;
	t7 = (!needM) && t10;
	if (!QI(t7))
	{
		t10 = needM != 0.0f;
		if (QI(t10))
		{
			t10 = !qc::VR_FlatReload_ProcKind(G->TRUE_);
		}
		t10 = needM && t10;
	}
	t7 = t7 || t10;
	if (!QI(t7))
	{
		t10 = needO != 0.0f;
		if (QI(t10))
		{
			t10 = !qc::VR_FlatReload_ProcKind(G->cVR_OffHand);
		}
		t10 = needO && t10;
	}
	if (t7 || t10)
	{
		// return FALSE; // (nothing to load; a gun with no procedural reload: the timed trip as before)
		return QRET(0.0f);
	}
	// if(xAuto && (time < self.vr_fdrl_quietat || VRGetFireButtonPressed(cVR_MainHand) || VRGetFireButtonPressed(cVR_OffHand)))
	t7 = xAuto != 0.0f;
	if (QI(t7))
	{
		t7 = G->time < E(G->self)->vr_fdrl_quietat;
		if (!QI(t7))
		{
			t10 = E(G->self)->button0;
			t13 = t10 + (E(G->self)->button3 * 0.0f);
		}
		t7 = t7 || t13;
		if (!QI(t7))
		{
			t14 = E(G->self)->button3;
			t15 = QI((E(G->self)->button0 * 0.0f) + t14);
		}
		t7 = t7 || QF(t15);
	}
	if (xAuto && t7)
	{
		// return TRUE; // (an empty clip while firing, or just after an interruption: not yet; R starts it)
		return QRET(G->TRUE_);
	}
	// float first = needM ? cVR_MainHand : cVR_OffHand;
	if (needM != 0.0f)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	first = ternary;
	// float other = VRGetOtherHand(first);
	other = (G->cVR_OffHand * (first != G->cVR_OffHand)) + (first == G->cVR_OffHand);
	// float ow = VRGetEntWeapon(self, other);
	ow = (E(G->self)->weapon * (other != G->cVR_OffHand)) + (E(G->self)->weapon2 * (other == G->cVR_OffHand));
	// float ofl = VRGetEntWeaponFlags(self, other);
	t25 = E(G->self)->weaponflags2 * (other == G->cVR_OffHand);
	ofl = (E(G->self)->weaponflags * (other != G->cVR_OffHand)) + t25;
	// if(!WeaponIdToHolsterable(ow, ofl) || VR_FlatHolster_FreeFor(other, -1, -1) < 0)
	t24 = !qc::WeaponIdToHolsterable(ow, ofl);
	if (!QI(t24))
	{
		t25 = qc::VR_FlatHolster_FreeFor(other, -1.0f, -1.0f) < 0.0f;
	}
	if (t24 || t25)
	{
		// if(!xAuto || time >= self.vr_fdrl_hintat + 5)
		t24 = !xAuto;
		if (!QI(t24))
		{
			t25 = G->time >= (E(G->self)->vr_fdrl_hintat + 5.0f);
		}
		if (t24 || t25)
		{
			// self.vr_fdrl_hintat = time;
			QSETF(G->self, fld::vr_fdrl_hintat, 215017, G->time);
			// vr_fdrl_refused++;
			G->vr_fdrl_refused = G->vr_fdrl_refused + 1.0f;
			// if(!WeaponIdToHolsterable(ow, ofl))
			t24 = qc::WeaponIdToHolsterable(ow, ofl);
			if (!QI(t24))
			{
				// sprint(self, sprintf("Can't reload: the %s is too big for a holster.\n", WeaponNameOf(ow, ofl)));
				I(OFS_RETURN) = qc::WeaponNameOf(ow, ofl);
				QBUILTIN(qb::sprintf, QSTR(57387, "Can't reload: the %s is too big for a holster.\n"), F(OFS_RETURN));
				qc::sprint(G->self, QI(F(OFS_RETURN)));
				// else
				// sprint(self, "Can't reload two guns: no free holster. Free one (holster menu) to reload.\n");
			}
			else
			{
				qc::sprint(G->self, QSTR(57388, "Can't reload two guns: no free holster. Free one (holster me..."));
				// VR_Reload_Sound(self, VRGetGunChannel(other), "vr/reload_empty.wav", 1);
			}
			qc::VR_Reload_Sound(G->self, (other != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (other == G->cVR_OffHand)), QSTR(54706, "vr/reload_empty.wav"), 1.0f);
			// VR_FlatReload_HandName(other), ow));
			I(OFS_RETURN) = qc::VR_FlatReload_HandName(other);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57389, "flat dual reload: refused (%s): no free holster for the %s h..."), xWhy, F(OFS_RETURN), ow));
		}
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// for(h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(h < 2.0f)) break;
		// float wid = VRGetEntWeapon(self, h);
		wid = (E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand));
		// entity inst = VRGetEntWeaponInst(self, h);
		inst = qc::VRGetEntWeaponInst(G->self, h);
		// float need = h == cVR_MainHand ? needM : needO;
		if (h == G->TRUE_)
		{
			ternary_77512 = needM;
		}
		else
		{
			ternary_77512 = needO;
		}
		need = ternary_77512;
		// if(h == cVR_MainHand)
		if (h == G->TRUE_)
		{
			// self.vr_fdrl_wid1 = wid; self.vr_fdrl_inst1 = inst; self.vr_fdrl_need1 = need;
			QSETF(G->self, fld::vr_fdrl_wid1, 215079, wid);
			QSETI(G->self, fld::vr_fdrl_inst1, 215081, inst);
			QSETF(G->self, fld::vr_fdrl_need1, 215083, need);
			// else
			// self.vr_fdrl_wid0 = wid; self.vr_fdrl_inst0 = inst; self.vr_fdrl_need0 = need;
		}
		else
		{
			QSETF(G->self, fld::vr_fdrl_wid0, 215086, wid);
			QSETI(G->self, fld::vr_fdrl_inst0, 215088, inst);
			QSETF(G->self, fld::vr_fdrl_need0, 215090, need);
			// }
		}
		h = h + 1.0f;
	}
	// self.vr_fdrl_hs0 = self.vr_fdrl_hs1 = 0;
	QSETF(G->self, fld::vr_fdrl_hs1, 215094, 0.0f);
	QSETF(G->self, fld::vr_fdrl_hs0, 215096, 0.0f);
	// self.vr_fdrl_first = first;
	QSETF(G->self, fld::vr_fdrl_first, 215098, first);
	// self.vr_fdrl_t0 = time;
	QSETF(G->self, fld::vr_fdrl_t0, 215100, G->time);
	// self.vr_fdrl_total = VR_FlatDual_Total();
	F(OFS_RETURN) = qc::VR_FlatDual_Total();
	QSETF(G->self, fld::vr_fdrl_total, 215103, F(OFS_RETURN));
	// VR_FlatDual_ChooseHs(other, -1);
	qc::VR_FlatDual_ChooseHs(other, -1.0f);
	// vr_fdrl_starts++;
	G->vr_fdrl_starts = G->vr_fdrl_starts + 1.0f;
	// VRGetEntWeaponClip(self, cVR_MainHand), VR_ClipSizeIn(self, cVR_MainHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self, G->TRUE_);
	t30 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self, G->TRUE_);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57390, "flat dual reload: start (%s): main weapon %g clip %g of %g, "), xWhy, E(G->self)->vr_fdrl_wid1, t30, F(OFS_RETURN)));
	// dprint(sprintf("off weapon %g clip %g of %g; the %s hand's gun first, ", self.vr_fdrl_wid0, VRGetEntWeaponClip(self, cVR_OffHand),
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self, G->cVR_OffHand);
	// VR_ClipSizeIn(self, cVR_OffHand), VR_FlatReload_HandName(first)));
	t30 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_ClipSizeIn(G->self, G->cVR_OffHand);
	t31 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(first);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57391, "off weapon %g clip %g of %g; the %s hand's gun first, "), E(G->self)->vr_fdrl_wid0, t30, t31, F(OFS_RETURN)));
	// dprint(sprintf("the %s hand's to holster %g; rounds %g\n", VR_FlatReload_HandName(other), VR_FlatDual_Hs(other) - 1,
	I(OFS_RETURN) = qc::VR_FlatReload_HandName(other);
	t30 = F(OFS_RETURN);
	t31 = qc::VR_FlatDual_Hs(other) - 1.0f;
	// self.vr_fdrl_total));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57392, "the %s hand's to holster %g; rounds %g\n"), t30, t31, E(G->self)->vr_fdrl_total));
	// VR_FlatDual_Step(VR_FDRL_PUT, VR_FlatReload_Bit(other));
	F(OFS_RETURN) = qc::VR_FlatReload_Bit(other);
	qc::VR_FlatDual_Step(G->TRUE_, F(OFS_RETURN));
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_flatdualreload.qc:408
float VR_FlatDual_FirePressed ()
{
	QCPP_ENTERF(3193, 7);
	float t0, t3, t5;
	int t6 = I(82225); // (read before written on a path: the VM's slot)
	// return VRGetFireButtonPressed(cVR_MainHand) || VRGetFireButtonPressed(cVR_OffHand);
	t0 = E(G->self)->button0;
	t3 = t0 + (E(G->self)->button3 * 0.0f);
	if (!(t3 != 0.0f))
	{
		t5 = E(G->self)->button3;
		t6 = QI((E(G->self)->button0 * 0.0f) + t5);
	}
	return QRET(t3 || QF(t6));
}

// vr_flatdualreload.qc:414
float VR_FlatDual_TripWithGun (int p, float xHand)
{
	QCPP_ENTERF(3194, 3);
	float t1 = F(77502); // (read before written on a path: the VM's slot)
	float t0;
	// return p.vr_fdrl_step != 0 && (p.vr_fdrl_trip & VR_FlatReload_Bit(xHand)) != 0;
	t0 = E(p)->vr_fdrl_step != 0.0f;
	if (QI(t0))
	{
		t1 = E(p)->vr_fdrl_trip;
		t1 = (float)((int)t1 & (int)qc::VR_FlatReload_Bit(xHand));
		t1 = t1 != 0.0f;
	}
	return QRET(t0 && t1);
}

// vr_flatdualreload.qc:420
void VR_FlatDual_Frame ()
{
	QCPP_ENTERF(3195, 2);
	float t1 = F(77513); // (read before written on a path: the VM's slot)
	float t3 = F(82227); // (read before written on a path: the VM's slot)
	float first, other, step, h, arrived, gun, ternary, ternary_77506, aid, wantOther, ok, t0, t2;
	int ternary_77510, ternary_77511;
	// if(!VR_FlatDual_On(self))
	t0 = qc::VR_FlatDual_On(G->self);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!VR_FlatPlay(self) || self.health <= 0)
	t0 = !qc::VR_FlatPlay(G->self);
	if (!QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// dprint("flat dual reload: dropped (dead or not on the screen)\n");
		QBUILTIN(qb::dprint, QSTR(57393, "flat dual reload: dropped (dead or not on the screen)\n"));
		// self.vr_fdrl_step = 0; // (said above)
		QSETF(G->self, fld::vr_fdrl_step, 215200, 0.0f);
		// VR_FlatDual_Clear();
		qc::VR_FlatDual_Clear();
		// return;
		QCPP_LEAVE(); return;
	}
	// float first = self.vr_fdrl_first;
	first = E(G->self)->vr_fdrl_first;
	// float other = VRGetOtherHand(first);
	other = (G->cVR_OffHand * (first != G->cVR_OffHand)) + (first == G->cVR_OffHand);
	// float step = self.vr_fdrl_step;
	step = E(G->self)->vr_fdrl_step;
	// for(h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(h < 2.0f)) break;
		// if(!VR_FlatDual_HoldsOwn(h) && !VR_FlatDual_InHolster(h))
		t2 = !qc::VR_FlatDual_HoldsOwn(h);
		if (QI(t2))
		{
			t3 = !qc::VR_FlatDual_InHolster(h);
		}
		if (t2 && t3)
		{
			// if(step == VR_FDRL_RESTORE)
			if (step == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
			{
				// VR_FlatDual_End("a gun moved");
				qc::VR_FlatDual_End(QSTR(57394, "a gun moved"));
				// return;
				QCPP_LEAVE(); return;
			}
			// VR_FlatDual_Interrupt(sprintf("the %s hand's gun moved", VR_FlatReload_HandName(h)));
			I(OFS_RETURN) = qc::VR_FlatReload_HandName(h);
			qc::VR_FlatDual_Interrupt(QI(QBUILTINF(qb::sprintf, QSTR(57395, "the %s hand's gun moved"), F(OFS_RETURN))));
			// return;
			QCPP_LEAVE(); return;
		}
		// }
		h = h + 1.0f;
	}
	// if(cvar_hget(cvarh_vr_flat_dual_reload_test_cut) == step && time >= self.vr_fdrl_at + 0.05)
	t2 = qbi::cvar_hget(G->cvarh_vr_flat_dual_reload_test_cut) == step;
	if (QI(t2))
	{
		t3 = G->time >= (E(G->self)->vr_fdrl_at + 0.0500000007f);
	}
	if (t2 && t3)
	{
		// cvar_set("vr_flat_dual_reload_test_cut", "0");
		QBUILTIN(qb::cvar_set, QSTR(52192, "vr_flat_dual_reload_test_cut"), QSTR(53525, "0"));
		// if(step == VR_FDRL_LOAD1 || step == VR_FDRL_LOAD2)
		if ((step == G->VR_ATT_DAGGER_) || (step == G->AID_LAVA_NAILS_))
		{
			// VR_FlatReload_ProcCancelAll("the test's cut");
			qc::VR_FlatReload_ProcCancelAll(QSTR(57396, "the test's cut"));
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_FlatDual_Interrupt(sprintf("the test's cut at step %g", step));
		qc::VR_FlatDual_Interrupt(QI(QBUILTINF(qb::sprintf, QSTR(57397, "the test's cut at step %g"), step)));
		// return;
		QCPP_LEAVE(); return;
	}
	// float arrived = time >= self.vr_fdrl_at + VR_FlatDual_Down() - 0.001;
	t2 = E(G->self)->vr_fdrl_at;
	t2 = t2 + qc::VR_FlatDual_Down();
	arrived = G->time >= (t2 - 0.00100000005f);
	// if(step != VR_FDRL_DRAWF && step != VR_FDRL_DRAWX && step != VR_FDRL_RESTORE && step != VR_FDRL_LOAD1 && step != VR_FDRL_LOAD2 &&
	t2 = (step != G->AID_PLASMA_) && (step != G->FL_CLIENT_);
	t2 = t2 && (step != G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	t2 = t2 && (step != G->VR_ATT_DAGGER_);
	t2 = t2 && (step != G->AID_LAVA_NAILS_);
	if (QI(t2))
	{
		// VR_FlatDual_FirePressed())
		F(OFS_RETURN) = qc::VR_FlatDual_FirePressed();
	}
	if (t2 && F(OFS_RETURN))
	{
		// VR_FlatDual_Interrupt("fired");
		qc::VR_FlatDual_Interrupt(QSTR(57317, "fired"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(step == VR_FDRL_PUT)
	if (step == G->TRUE_)
	{
		// if(!arrived)
		if (!QI(arrived))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(!VR_FlatDual_Put(other))
		t2 = qc::VR_FlatDual_Put(other);
		if (!QI(t2))
		{
			// VR_FlatDual_Interrupt("no holster");
			qc::VR_FlatDual_Interrupt(QSTR(57398, "no holster"));
			// return;
			QCPP_LEAVE(); return;
		}
		// if(!VR_FlatDual_Load(first))
		t2 = qc::VR_FlatDual_Load(first);
		if (!QI(t2))
		{
			// VR_FlatDual_Step(VR_FDRL_DRAWX, VR_FlatReload_Bit(other));
			F(OFS_RETURN) = qc::VR_FlatReload_Bit(other);
			qc::VR_FlatDual_Step(G->FL_CLIENT_, F(OFS_RETURN));
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_FlatDual_Step(VR_FDRL_LOAD1, 0);
		qc::VR_FlatDual_Step(G->VR_ATT_DAGGER_, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(step == VR_FDRL_LOAD1 || step == VR_FDRL_LOAD2)
	if ((step == G->VR_ATT_DAGGER_) || (step == G->AID_LAVA_NAILS_))
	{
		// float gun = step == VR_FDRL_LOAD1 ? first : other;
		if (step == G->VR_ATT_DAGGER_)
		{
			ternary = first;
		}
		else
		{
			ternary = other;
		}
		gun = ternary;
		// if(VR_FlatReload_ProcIn(self, gun))
		t2 = qc::VR_FlatReload_ProcIn(G->self, gun) != 0.0f;
		if (QI(t2))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.vr_fprl_end != 1)
		if (E(G->self)->vr_fprl_end != 1.0f)
		{
			// VR_FlatDual_Interrupt("the reload cancelled");
			qc::VR_FlatDual_Interrupt(QSTR(57399, "the reload cancelled"));
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_FlatDual_Step(step == VR_FDRL_LOAD1 ? VR_FDRL_PAUSE1 : VR_FDRL_PAUSE2, 0);
		if (step == G->VR_ATT_DAGGER_)
		{
			ternary_77506 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		else
		{
			ternary_77506 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		qc::VR_FlatDual_Step(ternary_77506, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(step == VR_FDRL_PAUSE1 || step == VR_FDRL_PAUSE2)
	if ((step == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || (step == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// if(time < self.vr_fdrl_at + VR_FlatDual_Pause() - 0.001)
		t2 = E(G->self)->vr_fdrl_at;
		t2 = t2 + qc::VR_FlatDual_Pause();
		if (G->time < (t2 - 0.00100000005f))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(step == VR_FDRL_PAUSE2)
		if (step == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// VR_FlatDual_Step(VR_FDRL_DRAWF, VR_FlatReload_Bit(first));
			F(OFS_RETURN) = qc::VR_FlatReload_Bit(first);
			qc::VR_FlatDual_Step(G->AID_PLASMA_, F(OFS_RETURN));
			// return;
			QCPP_LEAVE(); return;
		}
		// float aid = WeaponIdToAmmoId(VR_FlatDual_Wid(other), 0);
		aid = qc::WeaponIdToAmmoId(qc::VR_FlatDual_Wid(other), 0.0f);
		// float wantOther = VR_FlatDual_Need(other) && aid != AID_NONE && VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid) > 0;
		t2 = qc::VR_FlatDual_Need(other);
		t3 = aid != G->cVR_OffHand;
		t2 = t2 && t3;
		if (QI(t2))
		{
			t3 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self, aid) > 0.0f;
		}
		wantOther = t2 && t3;
		// if(wantOther && VR_FlatDual_ChooseHs(first, VR_FlatDual_Hs(other) - 1))
		if (wantOther != 0.0f)
		{
			t2 = qc::VR_FlatDual_Hs(other) - 1.0f;
			F(OFS_RETURN) = qc::VR_FlatDual_ChooseHs(first, t2);
		}
		if (wantOther && F(OFS_RETURN))
		{
			// VR_FlatDual_Step(VR_FDRL_SWAP, VR_FlatReload_Bit(first) | VR_FlatReload_Bit(other));
			F(OFS_RETURN) = qc::VR_FlatReload_Bit(first);
			t2 = F(OFS_RETURN);
			t2 = (float)((int)t2 | (int)qc::VR_FlatReload_Bit(other));
			qc::VR_FlatDual_Step(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, t2);
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_FlatDual_Step(VR_FDRL_DRAWX, VR_FlatReload_Bit(other));
		F(OFS_RETURN) = qc::VR_FlatReload_Bit(other);
		qc::VR_FlatDual_Step(G->FL_CLIENT_, F(OFS_RETURN));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(step == VR_FDRL_SWAP)
	if (step == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if(!arrived)
		if (!QI(arrived))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(!VR_FlatDual_Draw(other))
		t2 = qc::VR_FlatDual_Draw(other);
		if (!QI(t2))
		{
			// VR_FlatDual_Interrupt("the draw failed");
			qc::VR_FlatDual_Interrupt(QSTR(57400, "the draw failed"));
			// return;
			QCPP_LEAVE(); return;
		}
		// if(!VR_FlatDual_Put(first))
		t2 = qc::VR_FlatDual_Put(first);
		if (!QI(t2))
		{
			// VR_FlatDual_End("the first gun kept in its hand (its holster taken)");
			qc::VR_FlatDual_End(QSTR(57401, "the first gun kept in its hand (its holster taken)"));
			// return;
			QCPP_LEAVE(); return;
		}
		// if(!VR_FlatDual_Load(other))
		t2 = qc::VR_FlatDual_Load(other);
		if (!QI(t2))
		{
			// VR_FlatDual_Step(VR_FDRL_DRAWF, VR_FlatReload_Bit(first));
			F(OFS_RETURN) = qc::VR_FlatReload_Bit(first);
			qc::VR_FlatDual_Step(G->AID_PLASMA_, F(OFS_RETURN));
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_FlatDual_Step(VR_FDRL_LOAD2, 0);
		qc::VR_FlatDual_Step(G->AID_LAVA_NAILS_, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(step == VR_FDRL_DRAWF || step == VR_FDRL_DRAWX || step == VR_FDRL_RESTORE)
	t2 = (step == G->AID_PLASMA_) || (step == G->FL_CLIENT_);
	if (t2 || (step == G->QVR_HS_RIGHT_UPPER_HOLSTER_))
	{
		// if(!arrived)
		if (!QI(arrived))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// float ok = TRUE;
		ok = G->TRUE_;
		// for(h = 0; h < 2; h++)
		h = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(h < 2.0f)) break;
			// if((self.vr_fdrl_trip & VR_FlatReload_Bit(h)) && !VR_FlatDual_Draw(h))
			t2 = E(G->self)->vr_fdrl_trip;
			t2 = (float)((int)t2 & (int)qc::VR_FlatReload_Bit(h));
			t3 = t2 != 0.0f;
			if (QI(t3))
			{
				t3 = !qc::VR_FlatDual_Draw(h);
			}
			if (t2 && t3)
			{
				// ok = FALSE;
				ok = G->cVR_OffHand;
			}
			// }
			h = h + 1.0f;
		}
		// VR_FlatDual_End(step == VR_FDRL_RESTORE ? "interrupted: drawn back" : (ok ? "done" : "a draw failed"));
		if (step == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			ternary_77510 = QSTR(57402, "interrupted: drawn back");
		}
		else
		{
			if (ok != 0.0f)
			{
				ternary_77511 = QSTR(57296, "done");
			}
			else
			{
				ternary_77511 = QSTR(57403, "a draw failed");
			}
			ternary_77510 = ternary_77511;
		}
		qc::VR_FlatDual_End(ternary_77510);
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_flatdualreload.qc:580
void VR_FlatDual_LevelEnd ()
{
	QCPP_ENTERF(3196, 2);
	float h, t0;
	// if(!VR_FlatDual_On(self))
	t0 = qc::VR_FlatDual_On(G->self);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_FlatReload_ProcCancelAll("dual reload: the level's end");
	qc::VR_FlatReload_ProcCancelAll(QSTR(57404, "dual reload: the level's end"));
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(h < 2.0f)) break;
		// VR_FlatDual_Draw(h);
		qc::VR_FlatDual_Draw(h);
		// }
		h = h + 1.0f;
	}
	// VR_FlatDual_End("the level's end");
	qc::VR_FlatDual_End(QSTR(57405, "the level's end"));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FlatDual_On ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_On (I(OFS_PARM0));
}
void VR_FlatDual_Speed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Speed ();
}
void VR_FlatDual_Down ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Down ();
}
void VR_FlatDual_Pause ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Pause ();
}
void VR_FlatDual_Hs ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Hs (F(OFS_PARM0));
}
void VR_FlatDual_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Wid (F(OFS_PARM0));
}
void VR_FlatDual_Inst ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_FlatDual_Inst (F(OFS_PARM0));
}
void VR_FlatDual_Need ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Need (F(OFS_PARM0));
}
void VR_FlatDual_SetHs ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatDual_SetHs (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatDual_HoldsOwn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_HoldsOwn (F(OFS_PARM0));
}
void VR_FlatDual_InHolster ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_InHolster (F(OFS_PARM0));
}
void VR_FlatDual_HandFree ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_HandFree (F(OFS_PARM0));
}
void VR_FlatDual_ClipOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_ClipOf (F(OFS_PARM0));
}
void VR_FlatDual_Total ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Total ();
}
void VR_FlatDual_SendBits ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatDual_SendBits ();
	QCPP_DONEG();
}
void VR_FlatDual_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatDual_Step (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatDual_Where ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_FlatDual_Where (F(OFS_PARM0));
}
void VR_FlatDual_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatDual_End (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatDual_Clear ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatDual_Clear ();
	QCPP_DONEG();
}
void VR_FlatDual_Die ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatDual_Die ();
	QCPP_DONEG();
}
void VR_FlatDual_Put ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Put (F(OFS_PARM0));
}
void VR_FlatDual_Draw ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Draw (F(OFS_PARM0));
}
void VR_FlatDual_ChooseHs ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_ChooseHs (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatDual_StillNeeds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_StillNeeds (F(OFS_PARM0));
}
void VR_FlatDual_Load ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Load (F(OFS_PARM0));
}
void VR_FlatDual_Interrupt ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatDual_Interrupt (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatDual_Try ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_Try (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_FlatDual_FirePressed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_FirePressed ();
}
void VR_FlatDual_TripWithGun ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatDual_TripWithGun (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatDual_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatDual_Frame ();
	QCPP_DONEG();
}
void VR_FlatDual_LevelEnd ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatDual_LevelEnd ();
	QCPP_DONEG();
}
} // namespace qct
