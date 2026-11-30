// vr_flatgrenade.cpp -- the game code of QuakeC's vr_flatgrenade.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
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
constexpr int vr_flatgren_phase = 2177;
constexpr int vr_flatgren2_phase = 2195;
constexpr int vr_flatgren_hand = 2178;
constexpr int vr_flatgren2_hand = 2196;
constexpr int vr_flatgren_at = 2179;
constexpr int vr_flatgren2_at = 2197;
constexpr int vr_flatgren_btn = 2181;
constexpr int vr_flatgren2_btn = 2199;
constexpr int vr_flatgren_bykey = 2182;
constexpr int vr_flatgren2_bykey = 2200;
constexpr int vr_flatgren_launch = 2183;
constexpr int vr_flatgren2_launch = 2201;
constexpr int vr_flatgren_held = 2184;
constexpr int vr_flatgren2_held = 2202;
constexpr int vr_hgren_want = 1842;
constexpr int vr_flatgren2_want = 2203;
constexpr int vr_flatgren_ent = 2180;
constexpr int vr_flatgren2_ent = 2198;
constexpr int vr_flatgren = 2176;
constexpr int carry_player = 1096;
constexpr int vr_spin = 351;
constexpr int velocity = 16;
constexpr int vr_flatthrow_phase = 2187;
constexpr int vr_flatthrow_at = 2189;
constexpr int vr_flatthrow_launch = 2185;
constexpr int vr_flatthrow_hand = 2188;
constexpr int vr_flatthrow_both = 2191;
constexpr int vr_flatthrow_ent = 2192;
constexpr int vr_flatthrow_wid = 2193;
constexpr int vr_flatthrow_kind = 2194;
constexpr int vr_flatthrow_press_at = 2190;
constexpr int offhandthrowvel = 251;
constexpr int offhandthrowflick = 262;
constexpr int offhandavel = 255;
constexpr int offhandthrowpos = 258;
constexpr int offhandthrowage = 261;
constexpr int offhandrot = 245;
constexpr int handthrowvel = 228;
constexpr int handthrowflick = 239;
constexpr int handavel = 232;
constexpr int handthrowpos = 235;
constexpr int handthrowage = 238;
constexpr int handrot = 222;
constexpr int carry_2h_end = 1103;
constexpr int last_2h_time = 627;
constexpr int vr_flatthrow_held = 2186;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int nextent = 41;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int setorigin = 3;
constexpr int isragdoll = 149;
constexpr int bladespinto = 297;
constexpr int flatthrowfrom = 291;
constexpr int weaponmasscentre = 292;
constexpr int flatthrowaim = 290;
} // namespace qb
} // namespace

namespace qc
{

// vr_flatgrenade.qc:56
float VR_FlatThrow_ReleaseTime ()
{
	QCPP_ENTERF(3215, 2);
	// return min(0.5, max(0, cvar_hget(cvarh_vr_flat_throw_release_time)));
	F(OFS_PARM0) = G->cvarh_vr_flat_throw_release_time;
	QCPP_BUILTIN(217336, 1, 241); // cvar_hget
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(217339, 2, 58); // max
	F(OFS_PARM0) = 0.5f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(217342, 2, 57); // min
	return QRET(F(OFS_RETURN));
}

// vr_flatgrenade.qc:62
float VR_FlatThrow_FollowTime ()
{
	QCPP_ENTERF(3216, 2);
	float t0, t1;
	// return max(max(0.02, cvar_hget(cvarh_vr_flat_throw_follow_time)), VR_FlatThrow_ReleaseTime() + 0.02);
	t0 = qbi::max_(0.0199999996f, qbi::cvar_hget(G->cvarh_vr_flat_throw_follow_time));
	t1 = qc::VR_FlatThrow_ReleaseTime() + 0.0199999996f;
	return QRET(qbi::max_(t0, t1));
}

// vr_flatgrenade.qc:86
float VR_FlatThrow_Bits ()
{
	QCPP_ENTERF(3217, 2);
	float ternary, ternary_77500, t0;
	// if(!self.vr_flatthrow_phase)
	if (!QI(E(G->self)->vr_flatthrow_phase))
	{
		// return 0;
		return QRET(0.0f);
	}
	// return self.vr_flatthrow_phase * 16 + (self.vr_flatthrow_hand == cVR_MainHand ? 64 : 0) + (self.vr_flatthrow_both ? 128 : 0);
	t0 = E(G->self)->vr_flatthrow_phase * 16.0f;
	if (E(G->self)->vr_flatthrow_hand == G->TRUE_)
	{
		ternary = 64.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	t0 = t0 + ternary;
	if (E(G->self)->vr_flatthrow_both != 0.0f)
	{
		ternary_77500 = 128.0f;
	}
	else
	{
		ternary_77500 = 0.0f;
	}
	return QRET(t0 + ternary_77500);
}

// vr_flatgrenade.qc:104
int VR_FlatGrenade_HandName (float xHand)
{
	QCPP_ENTERF(3218, 2);
	int ternary;
	// return xHand == cVR_MainHand ? "main" : "off";
	if (xHand == G->TRUE_)
	{
		ternary = QSTR(53500, "main");
		return QRET(ternary);
	}
	ternary = QSTR(53501, "off");
	return QRET(ternary);
}

// vr_flatgrenade.qc:126
void VR_FlatGrenade_SwapSlots ()
{
	QCPP_ENTERF(3219, 55);
	float f;
	int e;
	// float f = self.vr_flatgren_phase; self.vr_flatgren_phase = self.vr_flatgren2_phase; self.vr_flatgren2_phase = f;
	f = E(G->self)->vr_flatgren_phase;
	QSETF(G->self, fld::vr_flatgren_phase, 217384, E(G->self)->vr_flatgren2_phase);
	QSETF(G->self, fld::vr_flatgren2_phase, 217386, f);
	// f = self.vr_flatgren_hand; self.vr_flatgren_hand = self.vr_flatgren2_hand; self.vr_flatgren2_hand = f;
	f = E(G->self)->vr_flatgren_hand;
	QSETF(G->self, fld::vr_flatgren_hand, 217390, E(G->self)->vr_flatgren2_hand);
	QSETF(G->self, fld::vr_flatgren2_hand, 217392, f);
	// f = self.vr_flatgren_at; self.vr_flatgren_at = self.vr_flatgren2_at; self.vr_flatgren2_at = f;
	f = E(G->self)->vr_flatgren_at;
	QSETF(G->self, fld::vr_flatgren_at, 217396, E(G->self)->vr_flatgren2_at);
	QSETF(G->self, fld::vr_flatgren2_at, 217398, f);
	// f = self.vr_flatgren_btn; self.vr_flatgren_btn = self.vr_flatgren2_btn; self.vr_flatgren2_btn = f;
	f = E(G->self)->vr_flatgren_btn;
	QSETF(G->self, fld::vr_flatgren_btn, 217402, E(G->self)->vr_flatgren2_btn);
	QSETF(G->self, fld::vr_flatgren2_btn, 217404, f);
	// f = self.vr_flatgren_bykey; self.vr_flatgren_bykey = self.vr_flatgren2_bykey; self.vr_flatgren2_bykey = f;
	f = E(G->self)->vr_flatgren_bykey;
	QSETF(G->self, fld::vr_flatgren_bykey, 217408, E(G->self)->vr_flatgren2_bykey);
	QSETF(G->self, fld::vr_flatgren2_bykey, 217410, f);
	// f = self.vr_flatgren_launch; self.vr_flatgren_launch = self.vr_flatgren2_launch; self.vr_flatgren2_launch = f;
	f = E(G->self)->vr_flatgren_launch;
	QSETF(G->self, fld::vr_flatgren_launch, 217414, E(G->self)->vr_flatgren2_launch);
	QSETF(G->self, fld::vr_flatgren2_launch, 217416, f);
	// f = self.vr_flatgren_held; self.vr_flatgren_held = self.vr_flatgren2_held; self.vr_flatgren2_held = f;
	f = E(G->self)->vr_flatgren_held;
	QSETF(G->self, fld::vr_flatgren_held, 217420, E(G->self)->vr_flatgren2_held);
	QSETF(G->self, fld::vr_flatgren2_held, 217422, f);
	// f = self.vr_hgren_want; self.vr_hgren_want = self.vr_flatgren2_want; self.vr_flatgren2_want = f;
	f = E(G->self)->vr_hgren_want;
	QSETF(G->self, fld::vr_hgren_want, 217426, E(G->self)->vr_flatgren2_want);
	QSETF(G->self, fld::vr_flatgren2_want, 217428, f);
	// entity e = self.vr_flatgren_ent; self.vr_flatgren_ent = self.vr_flatgren2_ent; self.vr_flatgren2_ent = e;
	e = E(G->self)->vr_flatgren_ent;
	QSETI(G->self, fld::vr_flatgren_ent, 217432, E(G->self)->vr_flatgren2_ent);
	QSETI(G->self, fld::vr_flatgren2_ent, 217434, e);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:141
float VR_FlatGrenade_SlotBits ()
{
	QCPP_ENTERF(3220, 3);
	float a, ternary, ternary_77501, b, ternary_77503, ternary_77504, t0;
	// float a = self.vr_flatgren_phase ? self.vr_flatgren_phase + (self.vr_flatgren_hand == cVR_MainHand ? 8 : 0) : 0;
	if (E(G->self)->vr_flatgren_phase != 0.0f)
	{
		t0 = E(G->self)->vr_flatgren_phase;
		if (E(G->self)->vr_flatgren_hand == G->TRUE_)
		{
			ternary = 8.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		ternary_77501 = t0 + ternary;
	}
	else
	{
		ternary_77501 = 0.0f;
	}
	a = ternary_77501;
	// float b = self.vr_flatgren2_phase ? self.vr_flatgren2_phase + (self.vr_flatgren2_hand == cVR_MainHand ? 8 : 0) : 0;
	if (E(G->self)->vr_flatgren2_phase != 0.0f)
	{
		t0 = E(G->self)->vr_flatgren2_phase;
		if (E(G->self)->vr_flatgren2_hand == G->TRUE_)
		{
			ternary_77503 = 8.0f;
		}
		else
		{
			ternary_77503 = 0.0f;
		}
		ternary_77504 = t0 + ternary_77503;
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	b = ternary_77504;
	// return a + b * 2048;
	return QRET(a + (b * 2048.0f));
}

// vr_flatgrenade.qc:150
float VR_FlatGrenade_SlotIn (float xHand)
{
	QCPP_ENTERF(3221, 3);
	float t0, t1;
	// if(self.vr_flatgren_phase && self.vr_flatgren_hand != xHand)
	t0 = E(G->self)->vr_flatgren_phase;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->vr_flatgren_hand != xHand;
	}
	if (t0 && t1)
	{
		// VR_FlatGrenade_SwapSlots();
		qc::VR_FlatGrenade_SwapSlots();
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// vr_flatgrenade.qc:160
void VR_FlatGrenade_SlotOut (float xSwapped)
{
	QCPP_ENTERF(3222, 2);
	float t0;
	// if(xSwapped)
	if (xSwapped != 0.0f)
	{
		// VR_FlatGrenade_SwapSlots();
		qc::VR_FlatGrenade_SwapSlots();
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = qc::VR_FlatGrenade_SlotBits();
	t0 = t0 + qc::VR_FlatThrow_Bits();
	t0 = t0 + qc::VR_FlatGrab_Bits();
	QSETF(G->self, fld::vr_flatgren, 217487, t0);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:170
float VR_FlatGrenade_HandBusy (float xHand)
{
	QCPP_ENTERF(3223, 3);
	float t0, t1, t2;
	// return (self.vr_flatgren_phase && self.vr_flatgren_hand == xHand) ||
	t0 = E(G->self)->vr_flatgren_phase;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->vr_flatgren_hand == xHand;
	}
	t0 = t0 && t1;
	if (!QI(t0))
	{
		// (self.vr_flatgren2_phase && self.vr_flatgren2_hand == xHand);
		t1 = E(G->self)->vr_flatgren2_phase;
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = E(G->self)->vr_flatgren2_hand == xHand;
		}
		t1 = t1 && t2;
	}
	return QRET(t0 || t1);
}

// vr_flatgrenade.qc:176
void VR_FlatGrenade_Set (float xPhase)
{
	QCPP_ENTERF(3224, 8);
	int t0;
	// self.vr_flatgren_phase = xPhase;
	QSETF(G->self, fld::vr_flatgren_phase, 217505, xPhase);
	// self.vr_flatgren_at = time;
	QSETF(G->self, fld::vr_flatgren_at, 217507, G->time);
	// self.vr_flatgren_bykey = FALSE;
	QSETF(G->self, fld::vr_flatgren_bykey, 217509, 0.0f);
	// if(xPhase != VR_FLATGREN_THROWN)
	if (xPhase != G->AID_LAVA_NAILS_)
	{
		// self.vr_flatgren_launch = 0;
		QSETF(G->self, fld::vr_flatgren_launch, 217513, 0.0f);
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = QI(qc::VR_FlatGrenade_SlotBits());
	t0 = QI(QF(t0) + qc::VR_FlatThrow_Bits());
	t0 = QI(QF(t0) + qc::VR_FlatGrab_Bits());
	QSETF(G->self, fld::vr_flatgren, 217521, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:188
void VR_FlatGrenade_Cancel (int xWhy)
{
	QCPP_ENTERF(3225, 3);
	// if(self.vr_flatgren_phase)
	if (E(G->self)->vr_flatgren_phase != 0.0f)
	{
		// dprint(sprintf("flat grenade: %s hand: over (%s)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand), xWhy));
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(E(G->self)->vr_flatgren_hand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57465, "flat grenade: %s hand: over (%s)\n"), F(OFS_RETURN), xWhy));
	}
	// self.vr_flatgren_ent = world;
	QSETI(G->self, fld::vr_flatgren_ent, 217535, G->world);
	// self.vr_hgren_want = 0; // (a wheel's kind never outlives its trip)
	QSETF(G->self, fld::vr_hgren_want, 217537, 0.0f);
	// VR_FlatGrenade_Set(VR_FLATGREN_NONE);
	qc::VR_FlatGrenade_Set(G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:201
float VR_FlatGrenade_OnGrip (float xHand)
{
	QCPP_ENTERF(3226, 6);
	float t11 = F(77511); // (read before written on a path: the VM's slot)
	float t16 = F(82287); // (read before written on a path: the VM's slot)
	float t3;
	// return VRGet2HAiming(self) && VRIsHandWeaponless(self, xHand) && !VRIsHandWeaponless(self, VRGetOtherHand(xHand)) &&
	t3 = !(!(float)((int)E(G->self)->vrbits0 & (int)G->FL_MONSTER_));
	if (t3 != 0.0f)
	{
		t11 = ((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	}
	t3 = t3 && t11;
	if (QI(t3))
	{
		t16 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		t16 = !(((E(G->self)->weapon * (t16 != G->cVR_OffHand)) + (E(G->self)->weapon2 * (t16 == G->cVR_OffHand))) == 0.0f);
	}
	t3 = t3 && t16;
	if (QI(t3))
	{
		// VR_Carry_Held(self, xHand) == world;
		I(OFS_RETURN) = qc::VR_Carry_Held(G->self, xHand);
		t16 = I(OFS_RETURN) == G->world;
	}
	return QRET(t3 && t16);
}

// vr_flatgrenade.qc:209
float VR_FlatGrenade_HandFree (float xHand, float xGrip)
{
	QCPP_ENTERF(3227, 7);
	float t2;
	// if(VR_FlatReload_Busy(self, VRGetOtherHand(xHand)) || VR_FlatReload_Busy(self, xHand))
	t2 = qc::VR_FlatReload_Busy(G->self, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	if (!(t2 != 0.0f))
	{
		F(OFS_RETURN) = qc::VR_FlatReload_Busy(G->self, xHand);
	}
	if (t2 || F(OFS_RETURN))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(xGrip)
	if (xGrip != 0.0f)
	{
		// return VR_FlatGrenade_OnGrip(xHand) && VR_Hand_Free(self, xHand, VR_HANDFREE_GUNGRIP);
		t2 = qc::VR_FlatGrenade_OnGrip(xHand);
		if (t2 != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_Hand_Free(G->self, xHand, G->FL_CLIENT_);
		}
		return QRET(t2 && F(OFS_RETURN));
	}
	// return !VR_FlatGrenade_OnGrip(xHand) && VR_HandGrenade_PouchHandEmpty(self, xHand);
	t2 = !qc::VR_FlatGrenade_OnGrip(xHand);
	if (QI(t2))
	{
		F(OFS_RETURN) = qc::VR_HandGrenade_PouchHandEmpty(G->self, xHand);
	}
	return QRET(t2 && F(OFS_RETURN));
}

// vr_flatgrenade.qc:224
float VR_FlatGrenade_Choose ()
{
	QCPP_ENTERF(3228, 8);
	float t8 = F(82300); // (read before written on a path: the VM's slot)
	float t0, t5, t7;
	// if(!VRIsHandWeaponless(self, cVR_MainHand) && !VRIsHandWeaponless(self, cVR_OffHand))
	t0 = E(G->self)->weapon;
	t7 = !((t0 + (E(G->self)->weapon2 * 0.0f)) == 0.0f);
	if (QI(t7))
	{
		t5 = E(G->self)->weapon2;
		t8 = !(((E(G->self)->weapon * 0.0f) + t5) == 0.0f);
	}
	if (t7 && t8)
	{
		// return -1;
		return QRET(-1.0f);
	}
	// if(VR_FlatGrenade_HandFree(cVR_MainHand, FALSE)) { return cVR_MainHand; }
	t7 = qc::VR_FlatGrenade_HandFree(G->TRUE_, G->cVR_OffHand) != 0.0f;
	if (QI(t7))
	{
		return QRET(G->TRUE_);
	}
	// if(VR_FlatGrenade_HandFree(cVR_OffHand, FALSE)) { return cVR_OffHand; }
	t7 = qc::VR_FlatGrenade_HandFree(G->cVR_OffHand, G->cVR_OffHand) != 0.0f;
	if (QI(t7))
	{
		return QRET(0.0f);
	}
	// if(VR_FlatGrenade_HandFree(cVR_OffHand, TRUE)) { return cVR_OffHand; }
	t7 = qc::VR_FlatGrenade_HandFree(G->cVR_OffHand, G->TRUE_) != 0.0f;
	if (QI(t7))
	{
		return QRET(0.0f);
	}
	// if(VR_FlatGrenade_HandFree(cVR_MainHand, TRUE)) { return cVR_MainHand; }
	t7 = qc::VR_FlatGrenade_HandFree(G->TRUE_, G->TRUE_) != 0.0f;
	if (QI(t7))
	{
		return QRET(G->TRUE_);
	}
	// return -1;
	return QRET(-1.0f);
}

// vr_flatgrenade.qc:238
void VR_FlatGrenade_PutBack ()
{
	QCPP_ENTERF(3229, 4);
	float t1 = F(77502); // (read before written on a path: the VM's slot)
	float h, t0;
	int g_;
	// entity g = self.vr_flatgren_ent;
	g_ = E(G->self)->vr_flatgren_ent;
	// float h = self.vr_flatgren_hand;
	h = E(G->self)->vr_flatgren_hand;
	// if(g == world || VR_Carry_Held(self, h) != g || !VR_HandGrenade_Unarmed(g) ||
	t0 = g_ == G->world;
	if (!QI(t0))
	{
		t1 = qc::VR_Carry_Held(G->self, h) != g_;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !qc::VR_HandGrenade_Unarmed(g_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// VR_HandGrenade_Ammo(self, g) + 1 > VR_HandGrenade_MaxAmmo(self, g))
		t1 = qc::VR_HandGrenade_Ammo(G->self, g_) + 1.0f;
		t1 = t1 > qc::VR_HandGrenade_MaxAmmo(G->self, g_);
	}
	if (t0 || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Hand_Release(self, h, "stow");
	qc::VR_Hand_Release(G->self, h, QSTR(57466, "stow"));
	// g.carry_player = world;
	QSETI(g_, fld::carry_player, 217690, G->world);
	// VR_HandGrenade_AmmoBack(self, g);
	qc::VR_HandGrenade_AmmoBack(G->self, g_);
	// VR_HandGrenade_AmmoChanged(self);
	qc::VR_HandGrenade_AmmoChanged(G->self);
	// sound(self, VRGetHandChannel(h), "vr/grenade_pouch.wav", 0.6, ATTN_NORM);
	qc::sound(G->self, (G->FL_CLIENT_ * (h != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (h == G->cVR_OffHand)), QSTR(54680, "vr/grenade_pouch.wav"), 0.600000024f, G->TRUE_);
	// remove(g);
	QBUILTIN(qb::remove, g_);
	// VR_FlatGrenade_Cancel("put back in the pouch");
	qc::VR_FlatGrenade_Cancel(QSTR(57343, "put back in the pouch"));
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:265
float VR_HandGrenade_StowSlot (float xHand)
{
	QCPP_ENTERF(3230, 3);
	float t1 = F(77507); // (read before written on a path: the VM's slot)
	float flat, t0, t6, t7;
	int g_, why, ternary, ternary_77504, ternary_77505;
	// if(self.vr_flatgren_phase == VR_FLATGREN_FETCH && self.vr_flatgren_hand == xHand)
	t0 = E(G->self)->vr_flatgren_phase == G->TRUE_;
	if (QI(t0))
	{
		t1 = E(G->self)->vr_flatgren_hand == xHand;
	}
	if (t0 && t1)
	{
		// VR_FlatGrenade_Cancel("the trip to the pouch called off: a pick of the weapon wheel or the holster menu");
		qc::VR_FlatGrenade_Cancel(QSTR(57467, "the trip to the pouch called off: a pick of the weapon wheel..."));
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// entity g = VR_Carry_Held(self, xHand);
	g_ = qc::VR_Carry_Held(G->self, xHand);
	// if(g == world || !g.vr_hgren)
	t0 = g_ == G->world;
	if (!QI(t0))
	{
		t1 = !E(g_)->vr_hgren;
	}
	if (t0 || t1)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// string why = string_null;
	why = G->string_null;
	// if(g.vr_hgren_armed)
	if (E(g_)->vr_hgren_armed != 0.0f)
	{
		// why = "The grenade is armed: throw it or drop it.\n";
		why = QSTR(57468, "The grenade is armed: throw it or drop it.\n");
		// else if(VR_HandGrenade_Ammo(self, g) + 1 > VR_HandGrenade_MaxAmmo(self, g))
	}
	else
	{
		t0 = qc::VR_HandGrenade_Ammo(G->self, g_) + 1.0f;
		t0 = t0 > qc::VR_HandGrenade_MaxAmmo(G->self, g_);
		if (QI(t0))
		{
			// why = "The pouch is full: throw the grenade or drop it.\n";
			why = QSTR(57469, "The pouch is full: throw the grenade or drop it.\n");
		}
		// if(why != string_null)
	}
	if (QI(QCPP_SNE(why, G->string_null)))
	{
		// vr_hgren_stow_refused++;
		G->vr_hgren_stow_refused = G->vr_hgren_stow_refused + 1.0f;
		// sprint(self, why);
		qc::sprint(G->self, why);
		// sound(self, VRGetHandChannel(xHand), "vr/pack_full.wav", 0.7, ATTN_NORM);
		qc::sound(G->self, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54265, "vr/pack_full.wav"), 0.699999988f, G->TRUE_);
		// VR_HandGrenade_Haptic(self, xHand, 0.12, 30, 0.8);
		qc::VR_HandGrenade_Haptic(G->self, xHand, 0.119999997f, 30.0f, 0.800000012f);
		// dprint(sprintf("grenade: hand %g: not put back (%s)\n", xHand, g.vr_hgren_armed ? "armed" : "the pouch is full"));
		if (E(g_)->vr_hgren_armed != 0.0f)
		{
			ternary = QSTR(57471, "armed");
		}
		else
		{
			ternary = QSTR(57472, "the pouch is full");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57470, "grenade: hand %g: not put back (%s)\n"), xHand, ternary));
		// return FALSE;
		return QRET(0.0f);
	}
	// float flat = VR_FlatPlay(self);
	flat = qc::VR_FlatPlay(G->self);
	// VR_Hand_Release(self, xHand, "stow");
	qc::VR_Hand_Release(G->self, xHand, QSTR(57466, "stow"));
	// g.carry_player = world;
	QSETI(g_, fld::carry_player, 217793, G->world);
	// VR_HandGrenade_AmmoBack(self, g);
	qc::VR_HandGrenade_AmmoBack(G->self, g_);
	// VR_HandGrenade_AmmoChanged(self);
	qc::VR_HandGrenade_AmmoChanged(G->self);
	// VR_Carry_HoldGiven(self, xHand, world);
	qc::VR_Carry_HoldGiven(G->self, xHand, G->world);
	// sound(self, VRGetHandChannel(xHand), "vr/grenade_pouch.wav", 0.6, ATTN_NORM);
	qc::sound(G->self, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54680, "vr/grenade_pouch.wav"), 0.600000024f, G->TRUE_);
	// VR_HandGrenade_Haptic(self, xHand, 0.08, 90, 0.6);
	qc::VR_HandGrenade_Haptic(G->self, xHand, 0.0799999982f, 90.0f, 0.600000024f);
	// if(!flat)
	if (!QI(flat))
	{
		// VR_CollectFx_Note(g);
		qc::VR_CollectFx_Note(g_);
		// VR_CollectFx_Send(xHand, g, QVR_HS_GRENADE_POUCH); // (drawn going in: vr_collect_fx)
		qc::VR_CollectFx_Send(xHand, g_, G->IID_WETSUIT_);
	}
	// vr_hgren_stowed++;
	G->vr_hgren_stowed = G->vr_hgren_stowed + 1.0f;
	// dprint(sprintf("grenade: hand %s put back in the pouch by a pick for hand %g, %g %s\n", g.vr_hgren_multi ?
	if (E(g_)->vr_hgren_multi != 0.0f)
	{
		// "multi-grenade" : "grenade", xHand, VR_HandGrenade_Ammo(self, g), g.vr_hgren_multi ? "multi-rockets" : "rockets"));
		ternary_77504 = QSTR(54683, "multi-grenade");
	}
	else
	{
		ternary_77504 = QSTR(53559, "grenade");
	}
	F(OFS_RETURN) = qc::VR_HandGrenade_Ammo(G->self, g_);
	t7 = F(OFS_RETURN);
	if (E(g_)->vr_hgren_multi != 0.0f)
	{
		ternary_77505 = QSTR(54684, "multi-rockets");
	}
	else
	{
		ternary_77505 = QSTR(54058, "rockets");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57473, "grenade: hand %s put back in the pouch by a pick for hand %g..."), ternary_77504, xHand, t7, ternary_77505));
	// remove(g);
	QBUILTIN(qb::remove, g_);
	// if(self.vr_flatgren_phase && self.vr_flatgren_hand == xHand)
	t6 = E(G->self)->vr_flatgren_phase;
	t7 = t6 != 0.0f;
	if (QI(t7))
	{
		t7 = E(G->self)->vr_flatgren_hand == xHand;
	}
	if (t6 && t7)
	{
		// VR_FlatGrenade_Cancel("put back in the pouch by a pick");
		qc::VR_FlatGrenade_Cancel(QSTR(57474, "put back in the pouch by a pick"));
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_flatgrenade.qc:320
float VR_HandGrenade_Stow (float xHand)
{
	QCPP_ENTERF(3231, 2);
	float sw, ok;
	// float sw = VR_FlatGrenade_SlotIn(xHand);
	sw = qc::VR_FlatGrenade_SlotIn(xHand);
	// float ok = VR_HandGrenade_StowSlot(xHand);
	ok = qc::VR_HandGrenade_StowSlot(xHand);
	// VR_FlatGrenade_SlotOut(sw);
	qc::VR_FlatGrenade_SlotOut(sw);
	// return ok;
	return QRET(ok);
}

// vr_flatgrenade.qc:329
void VR_FlatGrenade_Key ()
{
	QCPP_ENTERF(3232, 2);
	float t1 = F(77503); // (read before written on a path: the VM's slot)
	float ph, h, t0, t3, t5;
	int ternary, t9;
	// if(!VR_FlatPlay(self) || !cvar_hget(cvarh_vr_flat_grenade) || self.health <= 0 || !self.ishuman)
	t0 = !qc::VR_FlatPlay(G->self);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_flat_grenade);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	if ((t0 || t1) || !E(G->self)->ishuman)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float ph = self.vr_flatgren_phase;
	ph = E(G->self)->vr_flatgren_phase;
	// if(ph == VR_FLATGREN_HELD)
	if (ph == G->VR_ATT_DAGGER_)
	{
		// VR_FlatGrenade_PutBack();
		qc::VR_FlatGrenade_PutBack();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ph == VR_FLATGREN_FETCH || ph == VR_FLATGREN_ARMED || ph == VR_FLATGREN_WIND || self.vr_flatgren_launch)
	t0 = (ph == G->TRUE_) || (ph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || (ph == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (t0 || E(G->self)->vr_flatgren_launch)
	{
		// dprint(sprintf("flat grenade: G: the %s hand is busy with one (phase %g)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand), ph));
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(E(G->self)->vr_flatgren_hand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57475, "flat grenade: G: the %s hand is busy with one (phase %g)\n"), F(OFS_RETURN), ph));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.ammo_rockets < 1)
	if (E(G->self)->ammo_rockets < 1.0f)
	{
		// sprint(self, "No rockets for a grenade.\n");
		qc::sprint(G->self, QSTR(57476, "No rockets for a grenade.\n"));
		// dprint("flat grenade: G: the pouch is empty (no rockets)\n");
		QBUILTIN(qb::dprint, QSTR(57477, "flat grenade: G: the pouch is empty (no rockets)\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// float h = VR_FlatGrenade_Choose();
	h = qc::VR_FlatGrenade_Choose();
	// if(h < 0)
	if (h < 0.0f)
	{
		// VRGetEntWeapon(self, cVR_MainHand), VRGetEntWeapon(self, cVR_OffHand), VRGet2HAiming(self)));
		t0 = E(G->self)->weapon;
		t3 = t0 + (E(G->self)->weapon2 * 0.0f);
		t5 = E(G->self)->weapon2;
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57478, "flat grenade: G: no free hand (main weapon %g, off weapon %g..."), t3, (E(G->self)->weapon * 0.0f) + t5, float(!(!(float)((int)E(G->self)->vrbits0 & (int)G->FL_MONSTER_)))));
		// return;
		QCPP_LEAVE(); return;
	}
	// self.vr_flatgren_hand = h;
	QSETF(G->self, fld::vr_flatgren_hand, 217949, h);
	// self.vr_flatgren_ent = world;
	QSETI(G->self, fld::vr_flatgren_ent, 217951, G->world);
	// self.vr_hgren_want = 0; // (the pouch's own choice)
	QSETF(G->self, fld::vr_hgren_want, 217953, 0.0f);
	// VR_FlatGrenade_Set(VR_FLATGREN_FETCH);
	qc::VR_FlatGrenade_Set(G->TRUE_);
	// dprint(sprintf("flat grenade: G: the %s hand goes for the pouch%s\n", VR_FlatGrenade_HandName(h),
	I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
	// VR_FlatGrenade_OnGrip(h) ? " (off the weapon's grip)" : ""));
	t3 = F(OFS_RETURN);
	t9 = QI(qc::VR_FlatGrenade_OnGrip(h) != 0.0f);
	if (t9)
	{
		ternary = QSTR(57480, " (off the weapon's grip)");
	}
	else
	{
		ternary = QSTR(53425, "");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57479, "flat grenade: G: the %s hand goes for the pouch%s\n"), t3, ternary));
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:373
void VR_Wheel_GrenadeSlot (float xHand, float xMulti)
{
	QCPP_ENTERF(3233, 2);
	float t1 = F(77513); // (read before written on a path: the VM's slot)
	float t11 = F(82326); // (read before written on a path: the VM's slot)
	float same, ternary_77505, flat, ternary_77508, ternary_77509, t0, t9;
	int kind, ternary, held, ternary_77506, g_, ternary_77511;
	// string kind = xMulti ? "CLUSTER" : "GRENADE";
	if (xMulti != 0.0f)
	{
		ternary = QSTR(57481, "CLUSTER");
	}
	else
	{
		ternary = QSTR(57482, "GRENADE");
	}
	kind = ternary;
	// if(!self.ishuman || !cvar_hget(cvarh_vr_handgrenade))
	t0 = !E(G->self)->ishuman;
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_handgrenade);
	}
	if (t0 || t1)
	{
		// dprint(sprintf("weapon wheel: hand %g, %s: no grenade pouch\n", xHand, kind));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57483, "weapon wheel: hand %g, %s: no grenade pouch\n"), xHand, kind));
		// return;
		QCPP_LEAVE(); return;
	}
	// entity held = VR_Carry_Held(self, xHand);
	held = qc::VR_Carry_Held(G->self, xHand);
	// if(held != world && held.vr_hgren)
	if ((held != G->world) && E(held)->vr_hgren)
	{
		// float same = (held.vr_hgren_multi != 0) == (xMulti != 0);
		same = (E(held)->vr_hgren_multi != 0.0f) == (xMulti != 0.0f);
		// if(!VR_HandGrenade_Stow(xHand))
		t0 = qc::VR_HandGrenade_Stow(xHand);
		if (!QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(same)
		if (same != 0.0f)
		{
			// dprint(sprintf("weapon wheel: hand %g, %s: the one held put back\n", xHand, kind));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57484, "weapon wheel: hand %g, %s: the one held put back\n"), xHand, kind));
			// return;
			QCPP_LEAVE(); return;
		}
		// dprint(sprintf("weapon wheel: hand %g, %s: the one held put back, swapped\n", xHand, kind));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57485, "weapon wheel: hand %g, %s: the one held put back, swapped\n"), xHand, kind));
		// else if(!VR_HandGrenade_Stow(xHand)) // (flat-screen play's trip to the pouch with that hand: called off, another kind asked)
	}
	else
	{
		t0 = qc::VR_HandGrenade_Stow(xHand);
		if (!QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if((xMulti ? self.ammo_multi_rockets : self.ammo_rockets) < 1)
	}
	if (xMulti != 0.0f)
	{
		ternary_77505 = E(G->self)->ammo_multi_rockets;
	}
	else
	{
		ternary_77505 = E(G->self)->ammo_rockets;
	}
	if (ternary_77505 < 1.0f)
	{
		// sprint(self, xMulti ? "No multi-rockets for a grenade.\n" : "No rockets for a grenade.\n");
		if (xMulti != 0.0f)
		{
			ternary_77506 = QSTR(57486, "No multi-rockets for a grenade.\n");
		}
		else
		{
			ternary_77506 = QSTR(57476, "No rockets for a grenade.\n");
		}
		qc::sprint(G->self, ternary_77506);
		// dprint(sprintf("weapon wheel: hand %g, %s: the pouch is empty\n", xHand, kind));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57487, "weapon wheel: hand %g, %s: the pouch is empty\n"), xHand, kind));
		// return;
		QCPP_LEAVE(); return;
	}
	// float flat = VR_FlatPlay(self);
	flat = qc::VR_FlatPlay(G->self);
	// if(flat && (self.vr_flatgren_phase || self.vr_flatgren_launch))
	t0 = flat != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->vr_flatgren_phase;
		t0 = t0 || E(G->self)->vr_flatgren_launch;
	}
	if (flat && t0)
	{
		// VR_FlatGrenade_HandName(self.vr_flatgren_hand), self.vr_flatgren_phase));
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(E(G->self)->vr_flatgren_hand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57488, "weapon wheel: hand %g, %s: the %s hand is busy with one (pha..."), xHand, kind, F(OFS_RETURN), E(G->self)->vr_flatgren_phase));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_Carry_Held(self, xHand) != world)
	I(OFS_RETURN) = qc::VR_Carry_Held(G->self, xHand);
	if (I(OFS_RETURN) != G->world)
	{
		// sprint(self, "That hand carries something: drop it first.\n");
		qc::sprint(G->self, QSTR(57334, "That hand carries something: drop it first.\n"));
		// dprint(sprintf("weapon wheel: hand %g, %s: the hand carries something\n", xHand, kind));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57489, "weapon wheel: hand %g, %s: the hand carries something\n"), xHand, kind));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!VRIsHandWeaponless(self, xHand))
	if (!(((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// VR_Wheel_Pick(xHand, -1); // (its weapon put away)
		qc::VR_Wheel_Pick(xHand, -1.0f);
		// if(!VRIsHandWeaponless(self, xHand))
		t11 = E(G->self)->weapon2 * (xHand == G->cVR_OffHand);
		if (!(((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + t11) == 0.0f))
		{
			// dprint(sprintf("weapon wheel: hand %g, %s: its weapon stays (not holstered)\n", xHand, kind));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57490, "weapon wheel: hand %g, %s: its weapon stays (not holstered)\n"), xHand, kind));
			// return;
			QCPP_LEAVE(); return;
		}
		// if(flat)
	}
	if (flat != 0.0f)
	{
		// if(!VR_FlatGrenade_HandFree(xHand, FALSE) && !VR_FlatGrenade_HandFree(xHand, TRUE))
		if (!qc::VR_FlatGrenade_HandFree(xHand, G->cVR_OffHand) && !qc::VR_FlatGrenade_HandFree(xHand, G->TRUE_))
		{
			// dprint(sprintf("weapon wheel: hand %g, %s: the hand is not free\n", xHand, kind));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57491, "weapon wheel: hand %g, %s: the hand is not free\n"), xHand, kind));
			// return;
			QCPP_LEAVE(); return;
		}
		// self.vr_flatgren_hand = xHand;
		QSETF(G->self, fld::vr_flatgren_hand, 218140, xHand);
		// self.vr_flatgren_ent = world;
		QSETI(G->self, fld::vr_flatgren_ent, 218142, G->world);
		// self.vr_hgren_want = xMulti ? VR_HGREN_WANT_MULTI : VR_HGREN_WANT_GRENADE;
		if (xMulti != 0.0f)
		{
			ternary_77508 = G->VR_ATT_DAGGER_;
		}
		else
		{
			ternary_77508 = G->TRUE_;
		}
		QSETF(G->self, fld::vr_hgren_want, 218149, ternary_77508);
		// VR_FlatGrenade_Set(VR_FLATGREN_FETCH);
		qc::VR_FlatGrenade_Set(G->TRUE_);
		// dprint(sprintf("weapon wheel: hand %g, %s: the hand goes for the pouch\n", xHand, kind));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57492, "weapon wheel: hand %g, %s: the hand goes for the pouch\n"), xHand, kind));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!VR_HandGrenade_PouchHandEmpty(self, xHand))
	t9 = qc::VR_HandGrenade_PouchHandEmpty(G->self, xHand);
	if (!QI(t9))
	{
		// dprint(sprintf("weapon wheel: hand %g, %s: the hand is not free\n", xHand, kind));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57491, "weapon wheel: hand %g, %s: the hand is not free\n"), xHand, kind));
		// return;
		QCPP_LEAVE(); return;
	}
	// self.vr_hgren_want = xMulti ? VR_HGREN_WANT_MULTI : VR_HGREN_WANT_GRENADE;
	if (xMulti != 0.0f)
	{
		ternary_77509 = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary_77509 = G->TRUE_;
	}
	QSETF(G->self, fld::vr_hgren_want, 218177, ternary_77509);
	// VR_HandGrenade_Take(xHand);
	qc::VR_HandGrenade_Take(xHand);
	// entity g = VR_Carry_Held(self, xHand);
	g_ = qc::VR_Carry_Held(G->self, xHand);
	// if(g != world && g.vr_hgren)
	if ((g_ != G->world) && E(g_)->vr_hgren)
	{
		// VR_Carry_HoldGiven(self, xHand, g);
		qc::VR_Carry_HoldGiven(G->self, xHand, g_);
	}
	// dprint(sprintf("weapon wheel: hand %g, %s: %s\n", xHand, kind, g != world ? "taken from the pouch" : "nothing came out"));
	if (g_ != G->world)
	{
		ternary_77511 = QSTR(57494, "taken from the pouch");
	}
	else
	{
		ternary_77511 = QSTR(57495, "nothing came out");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57493, "weapon wheel: hand %g, %s: %s\n"), xHand, kind, ternary_77511));
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:461
void VR_Wheel_Grenade (float xHand, float xMulti)
{
	QCPP_ENTERF(3234, 2);
	float sw;
	// float sw = VR_FlatGrenade_SlotIn(xHand);
	sw = qc::VR_FlatGrenade_SlotIn(xHand);
	// VR_Wheel_GrenadeSlot(xHand, xMulti);
	qc::VR_Wheel_GrenadeSlot(xHand, xMulti);
	// VR_FlatGrenade_SlotOut(sw);
	qc::VR_FlatGrenade_SlotOut(sw);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:470
float VR_Wheel_TestHeld (float xHand)
{
	QCPP_ENTERF(3235, 2);
	float r, ternary, ternary_77504, ternary_77505, t0, t1;
	int p, g_;
	// entity p = nextent(world);
	p = QBUILTINI(qb::nextent, G->world);
	// if(p == world)
	if (p == G->world)
	{
		// return 0;
		return QRET(0.0f);
	}
	// entity g = VR_Carry_Held(p, xHand);
	g_ = qc::VR_Carry_Held(p, xHand);
	// float r = 0;
	r = 0.0f;
	// if(g != world && g.vr_hgren)
	if ((g_ != G->world) && E(g_)->vr_hgren)
	{
		// r = (g.vr_hgren_prox ? 3 : (g.vr_hgren_multi ? 2 : 1)) + (g.vr_hgren_armed ? 10 : 0);
		if (E(g_)->vr_hgren_prox != 0.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			if (E(g_)->vr_hgren_multi != 0.0f)
			{
				ternary_77504 = 2.0f;
			}
			else
			{
				ternary_77504 = 1.0f;
			}
			ternary = ternary_77504;
		}
		if (E(g_)->vr_hgren_armed != 0.0f)
		{
			ternary_77505 = 10.0f;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		r = ternary + ternary_77505;
	}
	// if(p.vr_flatgren_phase && p.vr_flatgren_hand == xHand)
	t0 = E(p)->vr_flatgren_phase;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(p)->vr_flatgren_hand == xHand;
	}
	if (t0 && t1)
	{
		// r = r + 100 * p.vr_flatgren_phase;
		r = r + (100.0f * E(p)->vr_flatgren_phase);
		// return r;
		return QRET(r);
	}
	// else if(p.vr_flatgren2_phase && p.vr_flatgren2_hand == xHand) // (flatmenu4: the other slot's)
	t0 = E(p)->vr_flatgren2_phase;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(p)->vr_flatgren2_hand == xHand;
	}
	if (t0 && t1)
	{
		// r = r + 100 * p.vr_flatgren2_phase;
		r = r + (100.0f * E(p)->vr_flatgren2_phase);
	}
	// return r;
	return QRET(r);
}

// vr_flatgrenade.qc:495
float VR_Wheel_TestStow ()
{
	QCPP_ENTERF(3236, 3);
	// return vr_hgren_stowed + 1000 * vr_hgren_stow_refused;
	return QRET(G->vr_hgren_stowed + (1000.0f * G->vr_hgren_stow_refused));
}

// vr_flatgrenade.qc:512
glm::vec3 VR_FlatThrow_FromShifted (float xHand, float xUp, glm::vec3 xShift)
{
	QCPP_ENTERF(3237, 2);
	glm::vec3 head, aim, at, hand, from, ternary, way, ang, v3;
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos(G->self);
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// vector aim = v_forward;
	aim = G->v_forward;
	// traceline(head, head + aim * VR_FLATTHROW_AIM_FAR, FALSE, self);
	QBUILTIN(qb::traceline, head, head + (aim * G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_), G->cVR_OffHand, G->self);
	// vector at = trace_endpos;
	at = G->trace_endpos;
	// vector hand = VRGetEntHandPos(self, xHand) + xShift;
	hand = ((E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand))) + xShift;
	// traceline(head, hand, TRUE, self);
	QBUILTIN(qb::traceline, head, hand, G->TRUE_, G->self);
	// vector from = trace_fraction < 1 ? trace_endpos - normalize(hand - head) * 2 : hand;
	if (G->trace_fraction < 1.0f)
	{
		v3 = qbi::normalize(hand - head) * 2.0f;
		ternary = G->trace_endpos - v3;
	}
	else
	{
		ternary = hand;
	}
	from = ternary;
	// vector way = at - from;
	way = at - from;
	// if(way * aim < VR_FLATTHROW_AIM_NEAR)
	if (qdot(way, aim) < G->IID_NAILS_)
	{
		// way = aim;
		way = aim;
	}
	// vector ang = vectoangles(way);
	ang = QBUILTINV(qb::vectoangles, way);
	// ang_x = -ang_x - xUp; // (vectoangles' pitch is up positive, makevectors' down positive)
	ang.x = (0.0f - ang.x) - xUp;
	// vr_flatthrow_ang = ang;
	G->vr_flatthrow_ang = ang;
	// makevectors(ang);
	QBUILTIN(qb::makevectors, ang);
	// vr_flatthrow_dir = v_forward;
	G->vr_flatthrow_dir = G->v_forward;
	// return from;
	return QRET(from);
}

// vr_flatgrenade.qc:535
glm::vec3 VR_FlatThrow_From (float xHand, float xUp)
{
	QCPP_ENTERF(3238, 4);
	// return VR_FlatThrow_FromShifted(xHand, xUp, '0 0 0');
	return QRET(qc::VR_FlatThrow_FromShifted(xHand, xUp, glm::vec3(0.0f, 0.0f, 0.0f)));
}

// vr_flatgrenade.qc:542
float VR_FlatGrenade_Speed (float xHeld)
{
	QCPP_ENTERF(3239, 2);
	float full, k, lo, hi, t0;
	// float full = min(5, max(0.1, cvar_hget(cvarh_vr_flat_grenade_wind_full)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_grenade_wind_full);
	full = qbi::min_(5.0f, qbi::max_(0.100000001f, F(OFS_RETURN)));
	// float k = min(1, max(0, xHeld / full));
	k = qbi::min_(1.0f, qbi::max_(0.0f, xHeld / full));
	// float lo = max(0, cvar_hget(cvarh_vr_flat_grenade_speed_min));
	lo = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_grenade_speed_min));
	// float hi = max(lo, cvar_hget(cvarh_vr_flat_grenade_speed_max));
	hi = qbi::max_(lo, qbi::cvar_hget(G->cvarh_vr_flat_grenade_speed_max));
	// return (lo + (hi - lo) * k) * min(3, max(0.1, cvar_hget(cvarh_vr_flat_grenade_speed_scale)));
	t0 = lo + ((hi - lo) * k);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_grenade_speed_scale);
	t0 = t0 * qbi::min_(3.0f, qbi::max_(0.100000001f, F(OFS_RETURN)));
	return QRET(t0);
}

// vr_flatgrenade.qc:551
float VR_FlatGrenade_Up ()
{
	QCPP_ENTERF(3240, 2);
	float up, t0;
	// float up = min(60, max(-30, cvar_hget(cvarh_vr_flat_grenade_throw_up)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_grenade_throw_up);
	up = qbi::min_(60.0f, qbi::max_(-30.0f, F(OFS_RETURN)));
	// return min(80, up + min(60, max(-30, cvar_hget(cvarh_vr_flat_grenade_throw_pitch))));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_grenade_throw_pitch);
	t0 = up + qbi::min_(60.0f, qbi::max_(-30.0f, F(OFS_RETURN)));
	return QRET(qbi::min_(80.0f, t0));
}

// vr_flatgrenade.qc:558
void VR_FlatGrenade_Throw (float xHand, int g_, float xHeld)
{
	QCPP_ENTERF(3241, 2);
	float full, k, hi, speed, up, launch, ternary, t0;
	glm::vec3 start, dir, launchAng, gOff, v0, v1;
	// float full = min(5, max(0.1, cvar_hget(cvarh_vr_flat_grenade_wind_full)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_grenade_wind_full);
	full = qbi::min_(5.0f, qbi::max_(0.100000001f, F(OFS_RETURN)));
	// float k = min(1, max(0, xHeld / full));
	k = qbi::min_(1.0f, qbi::max_(0.0f, xHeld / full));
	// float hi = max(max(0, cvar_hget(cvarh_vr_flat_grenade_speed_min)), cvar_hget(cvarh_vr_flat_grenade_speed_max));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_grenade_speed_min);
	t0 = qbi::max_(0.0f, F(OFS_RETURN));
	hi = qbi::max_(t0, qbi::cvar_hget(G->cvarh_vr_flat_grenade_speed_max));
	// float speed = VR_FlatGrenade_Speed(xHeld);
	speed = qc::VR_FlatGrenade_Speed(xHeld);
	// float up = VR_FlatGrenade_Up();
	up = qc::VR_FlatGrenade_Up();
	// vector start = VR_FlatThrow_From(xHand, up);
	start = qc::VR_FlatThrow_From(xHand, up);
	// vector dir = vr_flatthrow_dir;
	dir = G->vr_flatthrow_dir;
	// VR_Hand_Release(self, xHand, "throw");
	qc::VR_Hand_Release(G->self, xHand, QSTR(54258, "throw"));
	// setorigin(g, start);
	QBUILTIN(qb::setorigin, g_, start);
	// VR_Carry_Loose(g);
	qc::VR_Carry_Loose(g_);
	// g.vr_spin = '0 0 0';
	QSETV3(g_, fld::vr_spin, 218442, glm::vec3(0.0f, 0.0f, 0.0f));
	// VR_Carry_Throw(g, dir * speed); // (the carry's throw: its true-scale gravity; fast, a missile)
	qc::VR_Carry_Throw(g_, dir * speed);
	// g.velocity = g.velocity + self.velocity * VR_Throw_Inherit(self);
	v0 = E(g_)->velocity;
	v1 = E(G->self)->velocity;
	v1 = v1 * qc::VR_Throw_Inherit(G->self);
	QSETV3(g_, fld::velocity, 218454, v0 + v1);
	// VR_Grenade_Released(g, xHand); // (the player's now; armed already)
	qc::VR_Grenade_Released(g_, xHand);
	// vr_flatgren_thrown++;
	G->vr_flatgren_thrown = G->vr_flatgren_thrown + 1.0f;
	// vr_flatgren_lastspeed = speed;
	G->vr_flatgren_lastspeed = speed;
	// vr_flatgren_lastheld = xHeld;
	G->vr_flatgren_lastheld = xHeld;
	// vr_flatgren_last = g;
	G->vr_flatgren_last = g_;
	// vr_flatthrow_last = g; // (developer 1: where it first meets something, VR_FlatThrow_WatchHit, as the throw key's)
	G->vr_flatthrow_last = g_;
	// vr_flatthrow_from = start;
	G->vr_flatthrow_from = start;
	// vr_flatthrow_watch = time + 4;
	G->vr_flatthrow_watch = G->time + 4.0f;
	// vr_flatthrow_hitwho = world;
	G->vr_flatthrow_hitwho = G->world;
	// vector launchAng = vectoangles(g.velocity);
	launchAng = QBUILTINV(qb::vectoangles, E(g_)->velocity);
	// float launch = launchAng_x; // (up positive)
	launch = launchAng.x;
	// if(launch > 180)
	if (launch > 180.0f)
	{
		// launch = launch - 360;
		launch = launch - 360.0f;
	}
	// VR_FlatGrenade_HandName(xHand), xHeld, vlen(g.velocity), k * 100, hi, g.vr_gren_fuse - time));
	I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(xHand);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::vlen(E(g_)->velocity);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57496, "flat grenade: thrown by the %s hand after %.2f s wound up: %..."), t0, xHeld, F(OFS_RETURN), k * 100.0f, hi, E(g_)->vr_gren_fuse - G->time));
	// dprint(sprintf("flat grenade: launched %.1f deg above level, %.1f above the crosshair, %.1f u/s\n", launch, up, vlen(g.velocity)));
	F(OFS_RETURN) = qbi::vlen(E(g_)->velocity);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57497, "flat grenade: launched %.1f deg above level, %.1f above the ..."), launch, up, F(OFS_RETURN)));
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// vector gOff = start - VRGetHeadPos(self);
	gOff = start - qc::VRGetHeadPos(G->self);
	// self.vr_flatgren_phase == VR_FLATGREN_THROWN ? time - self.vr_flatgren_at : 0, gOff * v_forward));
	if (E(G->self)->vr_flatgren_phase == G->AID_LAVA_NAILS_)
	{
		ternary = G->time - E(G->self)->vr_flatgren_at;
	}
	else
	{
		ternary = 0.0f;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57498, "flat grenade: left the hand %.3f s after the release, %.1f f..."), ternary, qdot(gOff, G->v_forward)));
	// self.vr_flatgren_ent = world;
	QSETI(G->self, fld::vr_flatgren_ent, 218520, G->world);
	// VR_FlatGrenade_Set(VR_FLATGREN_THROWN);
	qc::VR_FlatGrenade_Set(G->AID_LAVA_NAILS_);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:602
void VR_FlatGrenade_LetGo (float xHand, int g_, float xHeld)
{
	QCPP_ENTERF(3242, 1);
	float rt;
	// float rt = VR_FlatThrow_ReleaseTime();
	rt = qc::VR_FlatThrow_ReleaseTime();
	// if(rt <= 0)
	if (rt <= 0.0f)
	{
		// VR_FlatGrenade_Throw(xHand, g, xHeld);
		qc::VR_FlatGrenade_Throw(xHand, g_, xHeld);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_FlatGrenade_Set(VR_FLATGREN_THROWN);
	qc::VR_FlatGrenade_Set(G->AID_LAVA_NAILS_);
	// self.vr_flatgren_launch = time + rt;
	QSETF(G->self, fld::vr_flatgren_launch, 218537, G->time + rt);
	// self.vr_flatgren_held = xHeld;
	QSETF(G->self, fld::vr_flatgren_held, 218539, xHeld);
	// dprint(sprintf("flat grenade: let go of after %.2f s wound up: carried on %.2f s into the follow-through\n", xHeld, rt));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57499, "flat grenade: let go of after %.2f s wound up: carried on %...."), xHeld, rt));
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:622
void VR_FlatGrenade_Adopt ()
{
	QCPP_ENTERF(3243, 2);
	float t1 = F(77505); // (read before written on a path: the VM's slot)
	float h, ternary, t0, t2, t6, t7, t8;
	int g_, ternary_77502, ternary_77503;
	// if(!VR_FlatPlay(self) || !cvar_hget(cvarh_vr_flat_grenade) || self.health <= 0 || !self.ishuman)
	t0 = !qc::VR_FlatPlay(G->self);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_flat_grenade);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !E(G->self)->ishuman;
	}
	if (t0 || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity g = VR_Carry_Held(self, h);
	g_ = qc::VR_Carry_Held(G->self, h);
	// if(g == world || !g.vr_grenade || (self.vr_flatgren2_phase && self.vr_flatgren2_hand == h))
	t0 = g_ == G->world;
	if (!QI(t0))
	{
		t1 = !E(g_)->vr_grenade;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->vr_flatgren2_phase;
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = E(G->self)->vr_flatgren2_hand == h;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// h = cVR_OffHand;
		h = G->cVR_OffHand;
		// g = VR_Carry_Held(self, h);
		g_ = qc::VR_Carry_Held(G->self, h);
	}
	// if(self.vr_flatgren2_phase && self.vr_flatgren2_hand == h)
	t0 = E(G->self)->vr_flatgren2_phase;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->vr_flatgren2_hand == h;
	}
	if (t0 && t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(g == world || !g.vr_grenade || VR_Carry_Held(self, VRGetOtherHand(h)) == g)
	if ((g_ == G->world || !E(g_)->vr_grenade) || qc::VR_Carry_Held(G->self, (G->cVR_OffHand * (h != G->cVR_OffHand)) + (h == G->cVR_OffHand)) == g_)
	{
		// return; // (none; or held in both hands: the carry's two-handed throw)
		QCPP_LEAVE(); return;
	}
	// if(VR_FlatReload_ProcHolds(self, g))
	t0 = qc::VR_FlatReload_ProcHolds(G->self, g_) != 0.0f;
	if (QI(t0))
	{
		// return; // (reloadmuzzle: a launcher's grenade on its way to the muzzle, the procedural reload's: not a quick grenade)
		QCPP_LEAVE(); return;
	}
	// self.vr_flatgren_hand = h;
	QSETF(G->self, fld::vr_flatgren_hand, 218621, h);
	// self.vr_flatgren_ent = g;
	QSETI(G->self, fld::vr_flatgren_ent, 218623, g_);
	// self.vr_flatgren_btn = VRGetFireButtonPressed(h); // (a button already down arms nothing)
	t8 = (E(G->self)->button0 * (h != G->cVR_OffHand)) + (E(G->self)->button3 * (h == G->cVR_OffHand));
	QSETF(G->self, fld::vr_flatgren_btn, 218632, t8);
	// VR_FlatGrenade_Set(VR_HandGrenade_Armed(g) ? VR_FLATGREN_ARMED : VR_FLATGREN_HELD);
	t6 = qc::VR_HandGrenade_Armed(g_) != 0.0f;
	if (QI(t6))
	{
		ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	else
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	qc::VR_FlatGrenade_Set(ternary);
	// dprint(sprintf("flat grenade: the %s hand took a %s grenade (%s): as after G, %s\n", VR_FlatGrenade_HandName(h),
	I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
	// VR_HandGrenade_Armed(g) ? "live" : "dud", g.classname, VR_HandGrenade_Armed(g) ? "the fire button throws it" :
	t6 = F(OFS_RETURN);
	t7 = qc::VR_HandGrenade_Armed(g_) != 0.0f;
	if (QI(t7))
	{
		ternary_77502 = QSTR(57501, "live");
	}
	else
	{
		ternary_77502 = QSTR(57502, "dud");
	}
	t7 = qc::VR_HandGrenade_Armed(g_) != 0.0f;
	if (QI(t7))
	{
		ternary_77503 = QSTR(57503, "the fire button throws it");
		// "the fire button arms it"));
	}
	else
	{
		ternary_77503 = QSTR(57504, "the fire button arms it");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57500, "flat grenade: the %s hand took a %s grenade (%s): as after G..."), t6, ternary_77502, QF(E(g_)->classname), ternary_77503));
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:658
float VR_FlatGrenade_Owns (int g_)
{
	QCPP_ENTERF(3244, 2);
	float t2 = F(82344); // (read before written on a path: the VM's slot)
	float t3 = F(82345); // (read before written on a path: the VM's slot)
	float t0;
	int t1 = I(82343); // (read before written on a path: the VM's slot)
	// return g != world && ((self.vr_flatgren_ent == g && self.vr_flatgren_phase >= VR_FLATGREN_HELD &&
	t0 = g_ != G->world;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->vr_flatgren_ent == g_);
		if (t1)
		{
			t2 = E(G->self)->vr_flatgren_phase >= G->VR_ATT_DAGGER_;
		}
		t1 = QI(QF(t1) && t2);
		if (t1)
		{
			// self.vr_flatgren_phase <= VR_FLATGREN_WIND) || (self.vr_flatgren2_ent == g &&
			t2 = E(G->self)->vr_flatgren_phase <= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		t1 = QI(QF(t1) && t2);
		if (!t1)
		{
			t2 = E(G->self)->vr_flatgren2_ent == g_;
			if (QI(t2))
			{
				// self.vr_flatgren2_phase >= VR_FLATGREN_HELD && self.vr_flatgren2_phase <= VR_FLATGREN_WIND));
				t3 = E(G->self)->vr_flatgren2_phase >= G->VR_ATT_DAGGER_;
			}
			t2 = (t2 && t3) && E(G->self)->vr_flatgren2_phase <= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		t1 = QI(QF(t1) || t2);
	}
	return QRET(t0 && QF(t1));
}

// vr_flatgrenade.qc:669
float VR_FlatGrenade_SwapBusy (int ent)
{
	QCPP_ENTERF(3245, 18);
	float a, b, t0;
	// float a = ent.vr_flatgren_phase, b = ent.vr_flatgren2_phase;
	a = E(ent)->vr_flatgren_phase;
	b = E(ent)->vr_flatgren2_phase;
	// return a == VR_FLATGREN_FETCH || a == VR_FLATGREN_WIND || a == VR_FLATGREN_THROWN || ent.vr_flatgren_launch ||
	t0 = (a == G->TRUE_) || (a == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t0 = t0 || (a == G->AID_LAVA_NAILS_);
	t0 = t0 || E(ent)->vr_flatgren_launch;
	// b == VR_FLATGREN_FETCH || b == VR_FLATGREN_WIND || b == VR_FLATGREN_THROWN || ent.vr_flatgren2_launch;
	t0 = t0 || (b == G->TRUE_);
	t0 = t0 || (b == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t0 = t0 || (b == G->AID_LAVA_NAILS_);
	return QRET(t0 || E(ent)->vr_flatgren2_launch);
}

// vr_flatgrenade.qc:676
void VR_FlatGrenade_HandsSwapped (int ent)
{
	QCPP_ENTERF(3246, 3);
	float slot, t0, t1, t6, t11;
	int oself;
	// entity oself = self;
	oself = G->self;
	// self = ent;
	G->self = ent;
	// for(float slot = 0; slot < 2; slot++)
	slot = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(slot < 2.0f)) break;
		// if(self.vr_flatgren_phase && self.vr_flatgren_ent != world &&
		t0 = E(G->self)->vr_flatgren_phase;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->self)->vr_flatgren_ent != G->world;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			// VR_Carry_Held(self, VRGetOtherHand(self.vr_flatgren_hand)) == self.vr_flatgren_ent)
			t1 = E(G->self)->vr_flatgren_hand;
			I(OFS_RETURN) = qc::VR_Carry_Held(G->self, (G->cVR_OffHand * (t1 != G->cVR_OffHand)) + (t1 == G->cVR_OffHand));
			t1 = I(OFS_RETURN) == E(G->self)->vr_flatgren_ent;
		}
		if (t0 && t1)
		{
			// self.vr_flatgren_hand = VRGetOtherHand(self.vr_flatgren_hand);
			t0 = E(G->self)->vr_flatgren_hand;
			t6 = (G->cVR_OffHand * (t0 != G->cVR_OffHand)) + (t0 == G->cVR_OffHand);
			QSETF(G->self, fld::vr_flatgren_hand, 218742, t6);
			// self.vr_flatgren_btn = VRGetFireButtonPressed(self.vr_flatgren_hand);
			t0 = E(G->self)->vr_flatgren_hand;
			t11 = (E(G->self)->button0 * (t0 != G->cVR_OffHand)) + (E(G->self)->button3 * (t0 == G->cVR_OffHand));
			QSETF(G->self, fld::vr_flatgren_btn, 218752, t11);
			// dprint(sprintf("flat swap: the quick grenade now the %s hand's\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand)));
			I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(E(G->self)->vr_flatgren_hand);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57505, "flat swap: the quick grenade now the %s hand's\n"), F(OFS_RETURN)));
		}
		// VR_FlatGrenade_SwapSlots();
		qc::VR_FlatGrenade_SwapSlots();
		// }
		slot = slot + 1.0f;
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = qc::VR_FlatGrenade_SlotBits();
	t0 = t0 + qc::VR_FlatThrow_Bits();
	t0 = t0 + qc::VR_FlatGrab_Bits();
	QSETF(G->self, fld::vr_flatgren, 218770, t0);
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:699
void VR_FlatGrenade_Frame ()
{
	QCPP_ENTERF(3247, 1);
	float t0;
	// VR_FlatGrenade_FrameSlot();
	qc::VR_FlatGrenade_FrameSlot();
	// VR_FlatGrenade_SwapSlots();
	qc::VR_FlatGrenade_SwapSlots();
	// VR_FlatGrenade_FrameSlot();
	qc::VR_FlatGrenade_FrameSlot();
	// VR_FlatGrenade_SwapSlots();
	qc::VR_FlatGrenade_SwapSlots();
	// if(!self.vr_flatgren_phase && self.vr_flatgren2_phase)
	if ((!E(G->self)->vr_flatgren_phase) && E(G->self)->vr_flatgren2_phase)
	{
		// VR_FlatGrenade_SwapSlots();
		qc::VR_FlatGrenade_SwapSlots();
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = qc::VR_FlatGrenade_SlotBits();
	t0 = t0 + qc::VR_FlatThrow_Bits();
	t0 = t0 + qc::VR_FlatGrab_Bits();
	QSETF(G->self, fld::vr_flatgren, 218790, t0);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:714
void VR_FlatGrenade_FrameSlot ()
{
	QCPP_ENTERF(3248, 2);
	float t1 = F(77513); // (read before written on a path: the VM's slot)
	float t5 = F(77517); // (read before written on a path: the VM's slot)
	float ph, h, since, began, ternary_77507, btn, pressed, ternary_77511, t0, t4, t6, t8, t9;
	int ternary, taken, lg, ternary_77506, g_;
	// float ph = self.vr_flatgren_phase;
	ph = E(G->self)->vr_flatgren_phase;
	// if(!ph)
	if (!QI(ph))
	{
		// VR_FlatGrenade_Adopt();
		qc::VR_FlatGrenade_Adopt();
		// return;
		QCPP_LEAVE(); return;
	}
	// float h = self.vr_flatgren_hand;
	h = E(G->self)->vr_flatgren_hand;
	// if(!VR_FlatPlay(self) || self.health <= 0 || self.vr_flatgren_at > time)
	t0 = !qc::VR_FlatPlay(G->self);
	if (!QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->vr_flatgren_at > G->time;
	}
	if (t0 || t1)
	{
		// VR_FlatGrenade_Cancel(self.health <= 0 ? "dead" : "not flat-screen play");
		if (E(G->self)->health <= 0.0f)
		{
			ternary = QSTR(54776, "dead");
		}
		else
		{
			ternary = QSTR(57506, "not flat-screen play");
		}
		qc::VR_FlatGrenade_Cancel(ternary);
		// return;
		QCPP_LEAVE(); return;
	}
	// float since = time - self.vr_flatgren_at;
	since = G->time - E(G->self)->vr_flatgren_at;
	// if(ph == VR_FLATGREN_FETCH)
	if (ph == G->TRUE_)
	{
		// if(since < max(0.05, cvar_hget(cvarh_vr_flat_grenade_fetch_time)) - 0.001)
		t0 = qbi::max_(0.0500000007f, qbi::cvar_hget(G->cvarh_vr_flat_grenade_fetch_time)) - 0.00100000005f;
		if (since < t0)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(!VR_Hand_Free(self, h, VR_HANDFREE_GUNGRIP))
		t0 = qc::VR_Hand_Free(G->self, h, G->FL_CLIENT_);
		if (!QI(t0))
		{
			// VR_FlatGrenade_Cancel("the hand took something else");
			qc::VR_FlatGrenade_Cancel(QSTR(57507, "the hand took something else"));
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_HandGrenade_Take(h); // (the back pouch's: vr_grenade.qc; its rocket leaves the reserve)
		qc::VR_HandGrenade_Take(h);
		// entity taken = VR_Carry_Held(self, h);
		taken = qc::VR_Carry_Held(G->self, h);
		// if(taken == world || !taken.vr_hgren)
		if (taken == G->world || !E(taken)->vr_hgren)
		{
			// VR_FlatGrenade_Cancel("no grenade came out of the pouch");
			qc::VR_FlatGrenade_Cancel(QSTR(57508, "no grenade came out of the pouch"));
			// return;
			QCPP_LEAVE(); return;
		}
		// self.vr_flatgren_ent = taken;
		QSETI(G->self, fld::vr_flatgren_ent, 218856, taken);
		// self.vr_flatgren_btn = VRGetFireButtonPressed(h); // (a button already down arms nothing)
		t6 = (E(G->self)->button0 * (h != G->cVR_OffHand)) + (E(G->self)->button3 * (h == G->cVR_OffHand));
		QSETF(G->self, fld::vr_flatgren_btn, 218865, t6);
		// VR_FlatGrenade_Set(VR_FLATGREN_HELD);
		qc::VR_FlatGrenade_Set(G->VR_ATT_DAGGER_);
		// dprint(sprintf("flat grenade: the %s hand has it (%.2f s), %g rockets left\n", VR_FlatGrenade_HandName(h), since,
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
		// self.ammo_rockets));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57509, "flat grenade: the %s hand has it (%.2f s), %g rockets left\n"), F(OFS_RETURN), since, E(G->self)->ammo_rockets));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ph == VR_FLATGREN_THROWN)
	if (ph == G->AID_LAVA_NAILS_)
	{
		// if(self.vr_flatgren_launch && time >= self.vr_flatgren_launch - 0.001) // (the release: carried on, it leaves now)
		t4 = E(G->self)->vr_flatgren_launch;
		t5 = t4 != 0.0f;
		if (QI(t5))
		{
			t5 = G->time >= (E(G->self)->vr_flatgren_launch - 0.00100000005f);
		}
		if (t4 && t5)
		{
			// self.vr_flatgren_launch = 0;
			QSETF(G->self, fld::vr_flatgren_launch, 218889, 0.0f);
			// entity lg = self.vr_flatgren_ent;
			lg = E(G->self)->vr_flatgren_ent;
			// if(lg != world && VR_Carry_Held(self, h) == lg)
			if (lg != G->world && qc::VR_Carry_Held(G->self, h) == lg)
			{
				// float began = self.vr_flatgren_at;
				began = E(G->self)->vr_flatgren_at;
				// VR_FlatGrenade_Throw(h, lg, self.vr_flatgren_held);
				qc::VR_FlatGrenade_Throw(h, lg, E(G->self)->vr_flatgren_held);
				// self.vr_flatgren_at = began; // (the follow-through goes on from the key's release)
				QSETF(G->self, fld::vr_flatgren_at, 218905, began);
				// return;
				QCPP_LEAVE(); return;
			}
			// dprint(sprintf("flat grenade: the %s hand no longer holds its grenade at the release: nothing thrown\n", VR_FlatGrenade_HandName(h)));
			I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57510, "flat grenade: the %s hand no longer holds its grenade at the..."), F(OFS_RETURN)));
			// self.vr_flatgren_ent = world;
			QSETI(G->self, fld::vr_flatgren_ent, 218915, G->world);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.vr_flatgren_launch)
		if (E(G->self)->vr_flatgren_launch != 0.0f)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(since >= VR_FlatThrow_FollowTime() - 0.001)
		t4 = qc::VR_FlatThrow_FollowTime() - 0.00100000005f;
		if (since >= t4)
		{
			// dprint(sprintf("flat grenade: done; the %s hand holds %s (kind %g)\n", VR_FlatGrenade_HandName(h),
			I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
			// VR_Carry_Held(self, h) == world ? "nothing" : VR_Carry_Held(self, h).classname, VR_Hand_Kind(self, h)));
			t4 = F(OFS_RETURN);
			I(OFS_RETURN) = qc::VR_Carry_Held(G->self, h);
			if (I(OFS_RETURN) == G->world)
			{
				ternary_77506 = QSTR(54842, "nothing");
			}
			else
			{
				ternary_77506 = E(qc::VR_Carry_Held(G->self, h))->classname;
			}
			if (h == G->cVR_OffHand)
			{
				ternary_77507 = E(G->self)->vr_hold_kind_off;
			}
			else
			{
				ternary_77507 = E(G->self)->vr_hold_kind_main;
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57511, "flat grenade: done; the %s hand holds %s (kind %g)\n"), t4, ternary_77506, ternary_77507));
			// VR_FlatGrenade_Set(VR_FLATGREN_NONE);
			qc::VR_FlatGrenade_Set(G->cVR_OffHand);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// entity g = self.vr_flatgren_ent;
	g_ = E(G->self)->vr_flatgren_ent;
	// if(g == world || VR_Carry_Held(self, h) != g)
	if (g_ == G->world || qc::VR_Carry_Held(G->self, h) != g_)
	{
		// VR_FlatGrenade_Cancel("the grenade left the hand");
		qc::VR_FlatGrenade_Cancel(QSTR(57512, "the grenade left the hand"));
		// return;
		QCPP_LEAVE(); return;
	}
	// float btn = VRGetFireButtonPressed(h);
	btn = (E(G->self)->button0 * (h != G->cVR_OffHand)) + (E(G->self)->button3 * (h == G->cVR_OffHand));
	// float pressed = btn && !self.vr_flatgren_btn;
	t8 = btn != 0.0f;
	if (QI(t8))
	{
		t8 = !E(G->self)->vr_flatgren_btn;
	}
	pressed = btn && t8;
	// self.vr_flatgren_btn = btn;
	QSETF(G->self, fld::vr_flatgren_btn, 218979, btn);
	// if(ph == VR_FLATGREN_HELD)
	if (ph == G->VR_ATT_DAGGER_)
	{
		// if(VR_HandGrenade_Armed(g))
		t8 = qc::VR_HandGrenade_Armed(g_) != 0.0f;
		if (QI(t8))
		{
			// VR_FlatGrenade_Set(VR_FLATGREN_ARMED); // (armed some other way)
			qc::VR_FlatGrenade_Set(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(pressed)
		if (pressed != 0.0f)
		{
			// VR_HandGrenade_Arm(g, h, "flat: the fire button");
			qc::VR_HandGrenade_Arm(g_, h, QSTR(57513, "flat: the fire button"));
			// VR_FlatGrenade_Set(cvar_hget(cvarh_vr_flat_grenade_arm_mode) == 0 ? VR_FLATGREN_WIND : VR_FLATGREN_ARMED);
			t8 = qbi::cvar_hget(G->cvarh_vr_flat_grenade_arm_mode) == 0.0f;
			if (QI(t8))
			{
				ternary_77511 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			else
			{
				ternary_77511 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			qc::VR_FlatGrenade_Set(ternary_77511);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ph == VR_FLATGREN_ARMED)
	if (ph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(pressed)
		if (pressed != 0.0f)
		{
			// VR_FlatGrenade_Set(VR_FLATGREN_WIND);
			qc::VR_FlatGrenade_Set(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// dprint(sprintf("flat grenade: winding up, %.2f s of fuse left\n", g.vr_gren_fuse - time));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57514, "flat grenade: winding up, %.2f s of fuse left\n"), E(g_)->vr_gren_fuse - G->time));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ph == VR_FLATGREN_WIND && !btn && !self.vr_flatgren_bykey) // (the throw key's wind-up: its release throws)
	t9 = !btn;
	if (((ph == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && t9) && !E(G->self)->vr_flatgren_bykey)
	{
		// VR_FlatGrenade_LetGo(h, g, since);
		qc::VR_FlatGrenade_LetGo(h, g_, since);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:849
float VR_FlatThrow_Rounds (float xHand)
{
	QCPP_ENTERF(3249, 9);
	float t0;
	// return self.ammo_shells + self.ammo_nails + self.ammo_rockets + self.ammo_cells + VR_FlatReload_Unloadable(xHand);
	t0 = E(G->self)->ammo_shells + E(G->self)->ammo_nails;
	t0 = t0 + E(G->self)->ammo_rockets;
	t0 = t0 + E(G->self)->ammo_cells;
	t0 = t0 + qc::VR_FlatReload_Unloadable(xHand);
	return QRET(t0);
}

// vr_flatgrenade.qc:858
void VR_FlatThrow_Set (float xPhase)
{
	QCPP_ENTERF(3250, 6);
	int t0;
	// self.vr_flatthrow_phase = xPhase;
	QSETF(G->self, fld::vr_flatthrow_phase, 219044, xPhase);
	// self.vr_flatthrow_at = time;
	QSETF(G->self, fld::vr_flatthrow_at, 219046, G->time);
	// if(xPhase != VR_FLATTHROW_THROWN)
	if (xPhase != G->VR_ATT_DAGGER_)
	{
		// self.vr_flatthrow_launch = 0;
		QSETF(G->self, fld::vr_flatthrow_launch, 219050, 0.0f);
	}
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = QI(qc::VR_FlatGrenade_SlotBits());
	t0 = QI(QF(t0) + qc::VR_FlatThrow_Bits());
	t0 = QI(QF(t0) + qc::VR_FlatGrab_Bits());
	QSETF(G->self, fld::vr_flatgren, 219058, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:870
float VR_FlatThrow_WindsUp (int xBox)
{
	QCPP_ENTERF(3251, 3);
	float t0;
	int t1 = I(82359); // (read before written on a path: the VM's slot)
	// return self.vr_flatthrow_phase == VR_FLATTHROW_WIND && self.vr_flatthrow_ent == xBox;
	t0 = E(G->self)->vr_flatthrow_phase == G->TRUE_;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->vr_flatthrow_ent == xBox);
	}
	return QRET(t0 && QF(t1));
}

// vr_flatgrenade.qc:877
float VR_FlatThrow_WindsUpWeapon (int p, float xHand)
{
	QCPP_ENTERF(3252, 5);
	float t0, t1;
	// return (p.vr_flatthrow_phase == VR_FLATTHROW_WIND || p.vr_flatthrow_launch) && p.vr_flatthrow_hand == xHand &&
	t1 = E(p)->vr_flatthrow_launch;
	t0 = (E(p)->vr_flatthrow_phase == G->TRUE_) || t1;
	if (QI(t0))
	{
		t1 = E(p)->vr_flatthrow_hand == xHand;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// p.vr_flatthrow_kind == 1;
		t1 = E(p)->vr_flatthrow_kind == 1.0f;
	}
	return QRET(t0 && t1);
}

// vr_flatgrenade.qc:885
float VR_FlatThrow_What (float xHand)
{
	QCPP_ENTERF(3253, 3);
	float ternary, ternary_77501, ternary_77503, t0, t5, t6;
	int e;
	// if(VR_FlatReload_Busy(self, xHand))
	t0 = qc::VR_FlatReload_Busy(G->self, xHand) != 0.0f;
	if (QI(t0))
	{
		// return 0;
		return QRET(0.0f);
	}
	// if(!VRIsHandWeaponless(self, xHand))
	t6 = E(G->self)->weapon2 * (xHand == G->cVR_OffHand);
	if (!(((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + t6) == 0.0f))
	{
		// return 1;
		return QRET(1.0f);
	}
	// if(VR_Hand_Kind(self, xHand) == VR_HOLD_EMBED)
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(G->self)->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		// return 4;
		return QRET(4.0f);
	}
	// if(VR_Hand_Kind(self, xHand) == VR_HOLD_DRAG)
	if (xHand == G->cVR_OffHand)
	{
		ternary_77501 = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary_77501 = E(G->self)->vr_hold_kind_main;
	}
	if (ternary_77501 == G->IID_EMPATHY_SHIELDS_)
	{
		// return 3; // (a big prop dragged by its surface: dropped and thrown as a ragdoll held, vr_flatgrab.qc)
		return QRET(3.0f);
	}
	// entity e = VR_Carry_Held(self, xHand);
	e = qc::VR_Carry_Held(G->self, xHand);
	// if(e != world && !e.vr_grenade)
	t5 = e != G->world;
	if (QI(t5))
	{
		t6 = !E(e)->vr_grenade;
	}
	if (t5 && t6)
	{
		// return isragdoll(e) ? 3 : 2;
		t5 = QBUILTINF(qb::isragdoll, e) != 0.0f;
		if (QI(t5))
		{
			ternary_77503 = 3.0f;
			return QRET(ternary_77503);
		}
		ternary_77503 = 2.0f;
		return QRET(ternary_77503);
	}
	// return 0;
	return QRET(0.0f);
}

// vr_flatgrenade.qc:913
float VR_FlatThrow_Choose ()
{
	QCPP_ENTERF(3254, 2);
	float wOff, wMain;
	// float wOff = VR_FlatThrow_What(cVR_OffHand);
	wOff = qc::VR_FlatThrow_What(G->cVR_OffHand);
	// float wMain = VR_FlatThrow_What(cVR_MainHand);
	wMain = qc::VR_FlatThrow_What(G->TRUE_);
	// if(wOff == 2 || wOff == 3) { return cVR_OffHand; }
	if ((wOff == 2.0f) || (wOff == 3.0f))
	{
		return QRET(0.0f);
	}
	// if(wMain == 2 || wMain == 3) { return cVR_MainHand; }
	if ((wMain == 2.0f) || (wMain == 3.0f))
	{
		return QRET(G->TRUE_);
	}
	// if(wOff == 4) { return cVR_OffHand; }
	if (wOff == 4.0f)
	{
		return QRET(0.0f);
	}
	// if(wMain == 4) { return cVR_MainHand; }
	if (wMain == 4.0f)
	{
		return QRET(G->TRUE_);
	}
	// if(wOff == 1) { return cVR_OffHand; }
	if (wOff == 1.0f)
	{
		return QRET(0.0f);
	}
	// if(wMain == 1) { return cVR_MainHand; }
	if (wMain == 1.0f)
	{
		return QRET(G->TRUE_);
	}
	// return -1;
	return QRET(-1.0f);
}

// vr_flatgrenade.qc:927
void VR_FlatThrow_BeginWind ()
{
	QCPP_ENTERF(3255, 3);
	float t3 = F(77512); // (read before written on a path: the VM's slot)
	float kind, gph, h, other, both, t1, t2;
	int ternary, e, ternary_77506, ternary_77507, ternary_77508;
	// float kind = self.vr_flatthrow_kind;
	kind = E(G->self)->vr_flatthrow_kind;
	// if(kind == 5)
	if (kind == 5.0f)
	{
		// float gph = self.vr_flatgren_phase;
		gph = E(G->self)->vr_flatgren_phase;
		// if(gph != VR_FLATGREN_HELD && gph != VR_FLATGREN_ARMED)
		if ((gph != G->VR_ATT_DAGGER_) && (gph != G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
		{
			// VR_FlatThrow_Set(0);
			qc::VR_FlatThrow_Set(0.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.vr_flatthrow_phase = 0;
		QSETF(G->self, fld::vr_flatthrow_phase, 219172, 0.0f);
		// VR_FlatGrenade_Set(VR_FLATGREN_WIND);
		qc::VR_FlatGrenade_Set(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.vr_flatgren_bykey = TRUE;
		QSETF(G->self, fld::vr_flatgren_bykey, 219176, G->TRUE_);
		// dprint(sprintf("flat throw: B: the %s hand winds up its grenade (%s)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand),
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(E(G->self)->vr_flatgren_hand);
		// gph == VR_FLATGREN_ARMED ? "armed" : "unarmed: a dud"));
		t1 = F(OFS_RETURN);
		if (gph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			ternary = QSTR(57471, "armed");
		}
		else
		{
			ternary = QSTR(57516, "unarmed: a dud");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57515, "flat throw: B: the %s hand winds up its grenade (%s)\n"), t1, ternary));
		// return;
		QCPP_LEAVE(); return;
	}
	// float h = self.vr_flatthrow_hand;
	h = E(G->self)->vr_flatthrow_hand;
	// float other = VRGetOtherHand(h);
	other = (G->cVR_OffHand * (h != G->cVR_OffHand)) + (h == G->cVR_OffHand);
	// entity e = self.vr_flatthrow_ent;
	e = E(G->self)->vr_flatthrow_ent;
	// float both = FALSE;
	both = 0.0f;
	// if(kind == 2)
	switch (qcpp_case(kind))
	{
	case 2:
		// if(e != world && e.carry_2h && VR_Carry_Held(self, other) == e)
		t3 = E(e)->carry_2h;
		t2 = (e != G->world) && t3;
		if (QI(t2))
		{
			t3 = qc::VR_Carry_Held(G->self, other) == e;
		}
		if (t2 && t3)
		{
			// both = TRUE;
			both = G->TRUE_;
			// h = cVR_MainHand;
			h = G->TRUE_;
			// VR_Carry_EndTwoHands(e); // (the off hand lets go now, the main hand winds up and throws it alone)
			qc::VR_Carry_EndTwoHands(e);
		}
		// else if(kind == 3)
		break;
	case 3:
		// both = (e != world && VR_FlatGrab_Held(self, other) == e);
		t2 = e != G->world;
		if (QI(t2))
		{
			t3 = qc::VR_FlatGrab_Held(G->self, other) == e;
		}
		both = t2 && t3;
		// if(both)
		if (both != 0.0f)
		{
			// h = cVR_MainHand;
			h = G->TRUE_;
		}
		// else if(kind == 1)
		break;
	case 1:
		// both = VR_FlatGrenade_OnGrip(other); // (the other hand on this weapon's grip)
		both = qc::VR_FlatGrenade_OnGrip(other);
		break;
	}
	// self.vr_flatthrow_hand = h;
	QSETF(G->self, fld::vr_flatthrow_hand, 219235, h);
	// self.vr_flatthrow_both = both;
	QSETF(G->self, fld::vr_flatthrow_both, 219237, both);
	// VR_FlatThrow_Set(VR_FLATTHROW_WIND);
	qc::VR_FlatThrow_Set(G->TRUE_);
	// vr_flatthrow_refused = 0;
	G->vr_flatthrow_refused = 0.0f;
	// vr_flatthrow_ammo0 = VR_FlatThrow_Rounds(h);
	G->vr_flatthrow_ammo0 = qc::VR_FlatThrow_Rounds(h);
	// dprint(sprintf("flat throw: B: the %s hand winds up %s%s (ammo %g)\n", VR_FlatGrenade_HandName(h),
	I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
	// kind == 1 ? sprintf("weapon %g", self.vr_flatthrow_wid) : e.classname,
	t3 = F(OFS_RETURN);
	if (kind == 1.0f)
	{
		t2 = QBUILTINF(qb::sprintf, QSTR(57518, "weapon %g"), E(G->self)->vr_flatthrow_wid);
		ternary_77506 = QI(t2);
	}
	else
	{
		ternary_77506 = E(e)->classname;
		// both ? (kind == 3 ? " (held in both hands)" : " (held in both hands: the other hand lets go)") : "", vr_flatthrow_ammo0));
	}
	if (both != 0.0f)
	{
		if (kind == 3.0f)
		{
			ternary_77507 = QSTR(57519, " (held in both hands)");
		}
		else
		{
			ternary_77507 = QSTR(57520, " (held in both hands: the other hand lets go)");
		}
		ternary_77508 = ternary_77507;
	}
	else
	{
		ternary_77508 = QSTR(53425, "");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57517, "flat throw: B: the %s hand winds up %s%s (ammo %g)\n"), t3, ternary_77506, ternary_77508, G->vr_flatthrow_ammo0));
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:981
void VR_FlatThrow_Press ()
{
	QCPP_ENTERF(3256, 2);
	float t1 = F(77506); // (read before written on a path: the VM's slot)
	float t5 = F(82370); // (read before written on a path: the VM's slot)
	float gph, h, kind, ternary_77504, t0;
	int e, ternary;
	// if(!VR_FlatPlay(self) || self.health <= 0 || !self.ishuman ||
	t0 = !qc::VR_FlatPlay(G->self);
	if (!QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !E(G->self)->ishuman;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// self.vr_flatthrow_phase == VR_FLATTHROW_WIND || self.vr_flatthrow_phase == VR_FLATTHROW_PENDING ||
		t1 = E(G->self)->vr_flatthrow_phase == G->TRUE_;
	}
	t0 = (t0 || t1) || E(G->self)->vr_flatthrow_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// self.vr_flatthrow_launch || self.vr_flatgren_launch) // (the release: still in the hand, about to leave it)
	t0 = t0 || E(G->self)->vr_flatthrow_launch;
	if (t0 || E(G->self)->vr_flatgren_launch)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float gph = self.vr_flatgren_phase;
	gph = E(G->self)->vr_flatgren_phase;
	// if(gph == VR_FLATGREN_HELD || gph == VR_FLATGREN_ARMED)
	if ((gph == G->VR_ATT_DAGGER_) || (gph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// self.vr_flatthrow_hand = self.vr_flatgren_hand;
		QSETF(G->self, fld::vr_flatthrow_hand, 219307, E(G->self)->vr_flatgren_hand);
		// self.vr_flatthrow_ent = self.vr_flatgren_ent;
		QSETI(G->self, fld::vr_flatthrow_ent, 219310, E(G->self)->vr_flatgren_ent);
		// self.vr_flatthrow_wid = 0;
		QSETF(G->self, fld::vr_flatthrow_wid, 219312, 0.0f);
		// self.vr_flatthrow_kind = 5;
		QSETF(G->self, fld::vr_flatthrow_kind, 219314, 5.0f);
		// self.vr_flatthrow_both = FALSE;
		QSETF(G->self, fld::vr_flatthrow_both, 219316, 0.0f);
		// self.vr_flatthrow_press_at = time;
		QSETF(G->self, fld::vr_flatthrow_press_at, 219318, G->time);
		// VR_FlatThrow_Set(VR_FLATTHROW_PENDING);
		qc::VR_FlatThrow_Set(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if(cvar_hget(cvarh_vr_flat_throw_tap_time) <= 0)
		t0 = qbi::cvar_hget(G->cvarh_vr_flat_throw_tap_time) <= 0.0f;
		if (QI(t0))
		{
			// VR_FlatThrow_BeginWind();
			qc::VR_FlatThrow_BeginWind();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(gph)
	if (gph != 0.0f)
	{
		// dprint(sprintf("flat throw: B: the %s hand is busy with a grenade (phase %g)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand), gph));
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(E(G->self)->vr_flatgren_hand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57521, "flat throw: B: the %s hand is busy with a grenade (phase %g)..."), F(OFS_RETURN), gph));
		// return;
		QCPP_LEAVE(); return;
	}
	// float h = VR_FlatThrow_Choose();
	h = qc::VR_FlatThrow_Choose();
	// if(h < 0)
	if (h < 0.0f)
	{
		// dprint("flat throw: B: nothing in either hand to drop or throw\n");
		QBUILTIN(qb::dprint, QSTR(57522, "flat throw: B: nothing in either hand to drop or throw\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// float kind = VR_FlatThrow_What(h);
	kind = qc::VR_FlatThrow_What(h);
	// entity e = (kind == 2 || kind == 3) ? VR_FlatGrab_Held(self, h) : world;
	if ((kind == 2.0f) || (kind == 3.0f))
	{
		t0 = QF(qc::VR_FlatGrab_Held(G->self, h));
		ternary = QI(t0);
	}
	else
	{
		ternary = G->world;
	}
	e = ternary;
	// self.vr_flatthrow_hand = h;
	QSETF(G->self, fld::vr_flatthrow_hand, 219361, h);
	// self.vr_flatthrow_ent = e;
	QSETI(G->self, fld::vr_flatthrow_ent, 219363, e);
	// self.vr_flatthrow_wid = kind == 1 ? VRGetEntWeapon(self, h) : 0;
	if (kind == 1.0f)
	{
		t5 = E(G->self)->weapon2 * (h == G->cVR_OffHand);
		ternary_77504 = (E(G->self)->weapon * (h != G->cVR_OffHand)) + t5;
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	QSETF(G->self, fld::vr_flatthrow_wid, 219376, ternary_77504);
	// self.vr_flatthrow_kind = kind;
	QSETF(G->self, fld::vr_flatthrow_kind, 219378, kind);
	// self.vr_flatthrow_both = FALSE;
	QSETF(G->self, fld::vr_flatthrow_both, 219380, 0.0f);
	// self.vr_flatthrow_press_at = time;
	QSETF(G->self, fld::vr_flatthrow_press_at, 219382, G->time);
	// VR_FlatThrow_Set(VR_FLATTHROW_PENDING);
	qc::VR_FlatThrow_Set(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(kind != 4 && cvar_hget(cvarh_vr_flat_throw_tap_time) <= 0)
	if (kind != 4.0f && qbi::cvar_hget(G->cvarh_vr_flat_throw_tap_time) <= 0.0f)
	{
		// VR_FlatThrow_BeginWind();
		qc::VR_FlatThrow_BeginWind();
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:1033
void VR_FlatThrow_SetHand (float xHand, glm::vec3 xVel, glm::vec3 xAVel, glm::vec3 xFrom, glm::vec3 xRot)
{
	QCPP_ENTERF(3257, 2);
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.offhandthrowvel = xVel; self.offhandthrowflick = '0 0 0'; self.offhandavel = xAVel;
		QSETV3(G->self, fld::offhandthrowvel, 219397, xVel);
		QSETV3(G->self, fld::offhandthrowflick, 219399, glm::vec3(0.0f, 0.0f, 0.0f));
		QSETV3(G->self, fld::offhandavel, 219401, xAVel);
		// self.offhandthrowpos = xFrom; self.offhandthrowage = 0; self.offhandrot = xRot;
		QSETV3(G->self, fld::offhandthrowpos, 219403, xFrom);
		QSETF(G->self, fld::offhandthrowage, 219405, 0.0f);
		QSETV3(G->self, fld::offhandrot, 219407, xRot);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.handthrowvel = xVel; self.handthrowflick = '0 0 0'; self.handavel = xAVel;
	QSETV3(G->self, fld::handthrowvel, 219410, xVel);
	QSETV3(G->self, fld::handthrowflick, 219412, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::handavel, 219414, xAVel);
	// self.handthrowpos = xFrom; self.handthrowage = 0; self.handrot = xRot;
	QSETV3(G->self, fld::handthrowpos, 219416, xFrom);
	QSETF(G->self, fld::handthrowage, 219418, 0.0f);
	QSETV3(G->self, fld::handrot, 219420, xRot);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:1050
void VR_FlatThrow_Drop ()
{
	QCPP_ENTERF(3258, 6);
	float t1 = F(77570); // (read before written on a path: the VM's slot)
	float t11 = F(77580); // (read before written on a path: the VM's slot)
	float t15 = F(77584); // (read before written on a path: the VM's slot)
	float t24 = F(77593); // (read before written on a path: the VM's slot)
	float h, kind, held, dropSpeed, mG, oG, revHeld, was2h, last2h, t0, t13, t26, t29;
	int rag, dropped, g_, e;
	glm::vec3 dvel, from, dir, rot, mV, mF, mA, mP, mR, oV, oF, oA, oP, oR, ternary, ternary_77552, v3;
	// float h = self.vr_flatthrow_hand;
	h = E(G->self)->vr_flatthrow_hand;
	// float kind = self.vr_flatthrow_kind;
	kind = E(G->self)->vr_flatthrow_kind;
	// float held = time - self.vr_flatthrow_press_at;
	held = G->time - E(G->self)->vr_flatthrow_press_at;
	// float dropSpeed = max(0, cvar_hget(cvarh_vr_flat_throw_drop_speed));
	dropSpeed = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_throw_drop_speed));
	// if(kind == 4)
	if (kind == 4.0f)
	{
		// VR_Forcegrab_FlatDropHand(h);
		qc::VR_Forcegrab_FlatDropHand(h);
		// VR_FlatThrow_Set(0);
		qc::VR_FlatThrow_Set(0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(kind == 3)
	if (kind == 3.0f)
	{
		// entity rag = self.vr_flatthrow_ent;
		rag = E(G->self)->vr_flatthrow_ent;
		// if(rag != world && (VR_FlatGrab_Held(self, cVR_OffHand) == rag || VR_FlatGrab_Held(self, cVR_MainHand) == rag))
		t0 = rag != G->world;
		if (QI(t0))
		{
			t1 = qc::VR_FlatGrab_Held(G->self, G->cVR_OffHand) == rag || qc::VR_FlatGrab_Held(G->self, G->TRUE_) == rag;
		}
		if (t0 && t1)
		{
			// makevectors(self.v_angle);
			QBUILTIN(qb::makevectors, E(G->self)->v_angle);
			// vector dvel = v_forward * (dropSpeed * 0.5 * VRMetersToUnits());
			t0 = dropSpeed * 0.5f;
			t0 = t0 * qc::VRMetersToUnits();
			dvel = G->v_forward * t0;
			// VR_FlatGrab_ReleaseHeld(rag, dvel);
			qc::VR_FlatGrab_ReleaseHeld(rag, dvel);
			// VR_FlatGrab_NoteThrown(rag);
			qc::VR_FlatGrab_NoteThrown(rag);
			// dprint(sprintf("flat drop: ragdoll %s dropped by the %s hand after %.2f s\n", rag.classname, VR_FlatGrenade_HandName(h), held));
			I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57523, "flat drop: ragdoll %s dropped by the %s hand after %.2f s\n"), QF(E(rag)->classname), F(OFS_RETURN), held));
		}
		// VR_FlatThrow_Set(0);
		qc::VR_FlatThrow_Set(0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// vector from = VR_FlatThrow_From(h, 0);
	from = qc::VR_FlatThrow_From(h, 0.0f);
	// vector dir = vr_flatthrow_dir;
	dir = G->vr_flatthrow_dir;
	// vector rot = VRGetHandRot(h);
	rot = (E(G->self)->handrot * float(h != G->cVR_OffHand)) + (E(G->self)->offhandrot * float(h == G->cVR_OffHand));
	// vector mV = self.handthrowvel, mF = self.handthrowflick, mA = self.handavel, mP = self.handthrowpos, mR = self.handrot;
	mV = E(G->self)->handthrowvel;
	mF = E(G->self)->handthrowflick;
	mA = E(G->self)->handavel;
	mP = E(G->self)->handthrowpos;
	mR = E(G->self)->handrot;
	// float mG = self.handthrowage;
	mG = E(G->self)->handthrowage;
	// vector oV = self.offhandthrowvel, oF = self.offhandthrowflick, oA = self.offhandavel, oP = self.offhandthrowpos, oR = self.offhandrot;
	oV = E(G->self)->offhandthrowvel;
	oF = E(G->self)->offhandthrowflick;
	oA = E(G->self)->offhandavel;
	oP = E(G->self)->offhandthrowpos;
	oR = E(G->self)->offhandrot;
	// float oG = self.offhandthrowage;
	oG = E(G->self)->offhandthrowage;
	// float revHeld = (kind == 1 && !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid &&
	t1 = kind == 1.0f && !(((E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand))) == 0.0f);
	if (QI(t1))
	{
		t13 = (E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand));
		t11 = t13 == E(G->self)->vr_flatthrow_wid;
	}
	t1 = t1 && t11;
	if (QI(t1))
	{
		// (VRGetEntWeaponFlags(self, h) & QVR_WPNFLAG_REVGRIP) != 0);
		t15 = (float)((int)((E(G->self)->weaponflags * (h != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (h == G->cVR_OffHand))) & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
	}
	revHeld = t1 && t15;
	// VR_FlatThrow_SetHand(h, dir * dropSpeed, '0 0 0', from, revHeld ? (h == cVR_MainHand ? mR : oR) : rot);
	v3 = dir * dropSpeed;
	if (revHeld != 0.0f)
	{
		if (h == G->TRUE_)
		{
			ternary = mR;
		}
		else
		{
			ternary = oR;
		}
		ternary_77552 = ternary;
	}
	else
	{
		ternary_77552 = rot;
	}
	qc::VR_FlatThrow_SetHand(h, v3, glm::vec3(0.0f, 0.0f, 0.0f), from, ternary_77552);
	// entity dropped = world;
	dropped = G->world;
	// if(kind == 5)
	if (kind == 5.0f)
	{
		// entity g = self.vr_flatgren_ent;
		g_ = E(G->self)->vr_flatgren_ent;
		// if(g != world && VR_Carry_Held(self, h) == g)
		t1 = g_ != G->world;
		if (QI(t1))
		{
			t15 = qc::VR_Carry_Held(G->self, h) == g_;
		}
		if (t1 && t15)
		{
			// VR_Carry_Release(h, g);
			qc::VR_Carry_Release(h, g_);
			// dropped = g;
			dropped = g_;
		}
		// VR_FlatGrenade_Cancel("dropped");
		qc::VR_FlatGrenade_Cancel(QSTR(57357, "dropped"));
		// else if(kind == 2)
	}
	else if (kind == 2.0f)
	{
		// entity e = self.vr_flatthrow_ent;
		e = E(G->self)->vr_flatthrow_ent;
		// if(e != world && VR_Carry_Held(self, h) == e)
		t1 = e != G->world;
		if (QI(t1))
		{
			t15 = qc::VR_Carry_Held(G->self, h) == e;
		}
		if (t1 && t15)
		{
			// if(e.carry_2h)
			if (E(e)->carry_2h != 0.0f)
			{
				// VR_Carry_EndTwoHands(e);
				qc::VR_Carry_EndTwoHands(e);
			}
			// float was2h = e.carry_2h_end;
			was2h = E(e)->carry_2h_end;
			// e.carry_2h_end = 0;
			QSETF(e, fld::carry_2h_end, 219591, 0.0f);
			// VR_Carry_Release(h, e);
			qc::VR_Carry_Release(h, e);
			// e.carry_2h_end = was2h;
			QSETF(e, fld::carry_2h_end, 219596, was2h);
			// dropped = e;
			dropped = e;
		}
		// else if(kind == 1 && !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid)
	}
	else
	{
		t1 = kind == 1.0f && !(((E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand))) == 0.0f);
		if (QI(t1))
		{
			t26 = (E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand));
			t24 = t26 == E(G->self)->vr_flatthrow_wid;
		}
		if (t1 && t24)
		{
			// float last2h = self.last_2h_time;
			last2h = E(G->self)->last_2h_time;
			// self.last_2h_time = 0;
			QSETF(G->self, fld::last_2h_time, 219625, 0.0f);
			// vr_wpn_dropped = world;
			G->vr_wpn_dropped = G->world;
			// DropWeaponInHand(self, h, VRGetEntWeapon(self, h), VRGetEntWeaponFlags(self, h));
			t29 = (E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand));
			qc::DropWeaponInHand(G->self, h, t29, (E(G->self)->weaponflags * (h != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (h == G->cVR_OffHand)));
			// VRHandStopFiring(self, h);
			qc::VRHandStopFiring(G->self, h);
			// dropped = vr_wpn_dropped;
			dropped = G->vr_wpn_dropped;
			// self.last_2h_time = last2h;
			QSETF(G->self, fld::last_2h_time, 219651, last2h);
		}
		// self.handthrowvel = mV; self.handthrowflick = mF; self.handavel = mA; self.handthrowpos = mP; self.handrot = mR;
	}
	QSETV3(G->self, fld::handthrowvel, 219653, mV);
	QSETV3(G->self, fld::handthrowflick, 219655, mF);
	QSETV3(G->self, fld::handavel, 219657, mA);
	QSETV3(G->self, fld::handthrowpos, 219659, mP);
	QSETV3(G->self, fld::handrot, 219661, mR);
	// self.handthrowage = mG;
	QSETF(G->self, fld::handthrowage, 219663, mG);
	// self.offhandthrowvel = oV; self.offhandthrowflick = oF; self.offhandavel = oA; self.offhandthrowpos = oP; self.offhandrot = oR;
	QSETV3(G->self, fld::offhandthrowvel, 219665, oV);
	QSETV3(G->self, fld::offhandthrowflick, 219667, oF);
	QSETV3(G->self, fld::offhandavel, 219669, oA);
	QSETV3(G->self, fld::offhandthrowpos, 219671, oP);
	QSETV3(G->self, fld::offhandrot, 219673, oR);
	// self.offhandthrowage = oG;
	QSETF(G->self, fld::offhandthrowage, 219675, oG);
	// VR_FlatThrow_Set(0);
	qc::VR_FlatThrow_Set(0.0f);
	// if(dropped != world)
	if (dropped != G->world)
	{
		// VR_FlatGrab_NoteThrown(dropped);
		qc::VR_FlatGrab_NoteThrown(dropped);
		// vr_flatthrow_last = dropped;
		G->vr_flatthrow_last = dropped;
		// vr_flatthrow_from = dropped.origin;
		G->vr_flatthrow_from = E(dropped)->origin;
		// vr_flatthrow_watch = time + 4;
		G->vr_flatthrow_watch = G->time + 4.0f;
		// vr_flatthrow_hitwho = world;
		G->vr_flatthrow_hitwho = G->world;
		// dropped.classname, VR_FlatGrenade_HandName(h), held, dropSpeed, vlen(dropped.velocity)));
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
		t29 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::vlen(E(dropped)->velocity);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57524, "flat drop: %s dropped by the %s hand after %.2f s: the hand ..."), QF(E(dropped)->classname), t29, held, dropSpeed, F(OFS_RETURN)));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:1151
float VR_FlatThrow_Speed (float xHeld)
{
	QCPP_ENTERF(3259, 2);
	float full, k, lo, hi;
	// float full = min(5, max(0.05, cvar_hget(cvarh_vr_flat_throw_charge_time)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_throw_charge_time);
	full = qbi::min_(5.0f, qbi::max_(0.0500000007f, F(OFS_RETURN)));
	// float k = min(1, max(0, xHeld / full));
	k = qbi::min_(1.0f, qbi::max_(0.0f, xHeld / full));
	// float lo = max(0, cvar_hget(cvarh_vr_flat_throw_speed_min));
	lo = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_throw_speed_min));
	// float hi = max(lo, cvar_hget(cvarh_vr_flat_throw_speed_max));
	hi = qbi::max_(lo, qbi::cvar_hget(G->cvarh_vr_flat_throw_speed_max));
	// return lo + (hi - lo) * k;
	return QRET(lo + ((hi - lo) * k));
}

// vr_flatgrenade.qc:1160
float VR_FlatThrow_Up ()
{
	QCPP_ENTERF(3260, 2);
	// return min(60, max(-30, cvar_hget(cvarh_vr_flat_throw_up)));
	F(OFS_PARM0) = G->cvarh_vr_flat_throw_up;
	QCPP_BUILTIN(219736, 1, 241); // cvar_hget
	F(OFS_PARM0) = -30.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(219739, 2, 58); // max
	F(OFS_PARM0) = 60.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(219742, 2, 57); // min
	return QRET(F(OFS_RETURN));
}

// vr_flatgrenade.qc:1167
glm::vec3 VR_FlatThrow_RagVel (int e, glm::vec3 xDir, float xSpeed)
{
	QCPP_ENTERF(3261, 3);
	float bothRag, ragScale, handMult, ternary, t0;
	glm::vec3 v0, v1;
	// float bothRag = VR_FlatGrab_Held(self, cVR_OffHand) == e && VR_FlatGrab_Held(self, cVR_MainHand) == e;
	bothRag = qc::VR_FlatGrab_Held(G->self, G->cVR_OffHand) == e && qc::VR_FlatGrab_Held(G->self, G->TRUE_) == e;
	// float ragScale = max(0, cvar_hget(cvarh_vr_flat_grab_ragdoll_throw));
	ragScale = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_grab_ragdoll_throw));
	// float handMult = bothRag ? 1.0 : 0.65;
	if (bothRag != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.649999976f;
	}
	handMult = ternary;
	// return xDir * (xSpeed * VRMetersToUnits() * ragScale * handMult) + self.velocity * VR_Throw_Inherit(self);
	t0 = xSpeed * qc::VRMetersToUnits();
	v0 = xDir * ((t0 * ragScale) * handMult);
	v1 = E(G->self)->velocity;
	v1 = v1 * qc::VR_Throw_Inherit(G->self);
	return QRET(v0 + v1);
}

// vr_flatgrenade.qc:1176
void VR_FlatThrow_Throw (float xHeld)
{
	QCPP_ENTERF(3262, 5);
	float t10 = F(77607); // (read before written on a path: the VM's slot)
	float t14 = F(77611); // (read before written on a path: the VM's slot)
	float t23 = F(77620); // (read before written on a path: the VM's slot)
	float h, kind, afterKey, ternary, full, k, speed, mG, oG, revHeld, hasOff, hasMain, was2h, last2h, spun, most, outSpeed, ternary_77576, t0, t12, t25, t28, t32;
	int e, thrown, ternary_77577, ternary_77578;
	glm::vec3 from, ang, dir, spin, rot, head, mV, mF, mA, mP, mR, oV, oF, oA, oP, oR, ternary_77558, ternary_77561, ragLaunchVel, ternary_77579, off, handOff, v0;
	// float h = self.vr_flatthrow_hand;
	h = E(G->self)->vr_flatthrow_hand;
	// float kind = self.vr_flatthrow_kind;
	kind = E(G->self)->vr_flatthrow_kind;
	// float afterKey = self.vr_flatthrow_phase == VR_FLATTHROW_THROWN ? time - self.vr_flatthrow_at : 0; // (the release's delay)
	if (E(G->self)->vr_flatthrow_phase == G->VR_ATT_DAGGER_)
	{
		ternary = G->time - E(G->self)->vr_flatthrow_at;
	}
	else
	{
		ternary = 0.0f;
	}
	afterKey = ternary;
	// float full = min(5, max(0.05, cvar_hget(cvarh_vr_flat_throw_charge_time)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_throw_charge_time);
	full = qbi::min_(5.0f, qbi::max_(0.0500000007f, F(OFS_RETURN)));
	// float k = min(1, max(0, xHeld / full));
	k = qbi::min_(1.0f, qbi::max_(0.0f, xHeld / full));
	// float speed = VR_FlatThrow_Speed(xHeld);
	speed = qc::VR_FlatThrow_Speed(xHeld);
	// vector from = VR_FlatThrow_From(h, VR_FlatThrow_Up());
	F(OFS_RETURN) = qc::VR_FlatThrow_Up();
	from = qc::VR_FlatThrow_From(h, F(OFS_RETURN));
	// vector ang = vr_flatthrow_ang;
	ang = G->vr_flatthrow_ang;
	// vector dir = vr_flatthrow_dir;
	dir = G->vr_flatthrow_dir;
	// vector spin = -v_right * max(0, cvar_hget(cvarh_vr_flat_throw_spin)); // end over end, the top going forward and down
	v0 = glm::vec3(0.0f, 0.0f, 0.0f) - G->v_right;
	spin = v0 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_throw_spin));
	// vector rot = ang;
	rot = ang;
	// rot_x = rot_x + min(90, max(-90, cvar_hget(cvarh_vr_flat_throw_release_pitch)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_throw_release_pitch);
	rot.x = rot.x + qbi::min_(90.0f, qbi::max_(-90.0f, F(OFS_RETURN)));
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos(G->self);
	// vector mV = self.handthrowvel, mF = self.handthrowflick, mA = self.handavel, mP = self.handthrowpos, mR = self.handrot;
	mV = E(G->self)->handthrowvel;
	mF = E(G->self)->handthrowflick;
	mA = E(G->self)->handavel;
	mP = E(G->self)->handthrowpos;
	mR = E(G->self)->handrot;
	// float mG = self.handthrowage;
	mG = E(G->self)->handthrowage;
	// vector oV = self.offhandthrowvel, oF = self.offhandthrowflick, oA = self.offhandavel, oP = self.offhandthrowpos, oR = self.offhandrot;
	oV = E(G->self)->offhandthrowvel;
	oF = E(G->self)->offhandthrowflick;
	oA = E(G->self)->offhandavel;
	oP = E(G->self)->offhandthrowpos;
	oR = E(G->self)->offhandrot;
	// float oG = self.offhandthrowage;
	oG = E(G->self)->offhandthrowage;
	// float revHeld = (kind == 1 && !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid &&
	t0 = kind == 1.0f && !(((E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand))) == 0.0f);
	if (QI(t0))
	{
		t12 = (E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand));
		t10 = t12 == E(G->self)->vr_flatthrow_wid;
	}
	t0 = t0 && t10;
	if (QI(t0))
	{
		// (VRGetEntWeaponFlags(self, h) & QVR_WPNFLAG_REVGRIP) != 0);
		t14 = (float)((int)((E(G->self)->weaponflags * (h != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (h == G->cVR_OffHand))) & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
	}
	revHeld = t0 && t14;
	// VR_FlatThrow_SetHand(h, dir * speed, spin, from, revHeld ? (h == cVR_MainHand ? mR : oR) : rot);
	v0 = dir * speed;
	if (revHeld != 0.0f)
	{
		if (h == G->TRUE_)
		{
			ternary_77558 = mR;
		}
		else
		{
			ternary_77558 = oR;
		}
		ternary_77561 = ternary_77558;
	}
	else
	{
		ternary_77561 = rot;
	}
	qc::VR_FlatThrow_SetHand(h, v0, spin, from, ternary_77561);
	// vr_flatthrow_ammo1 = VR_FlatThrow_Rounds(h);
	G->vr_flatthrow_ammo1 = qc::VR_FlatThrow_Rounds(h);
	// entity e = self.vr_flatthrow_ent;
	e = E(G->self)->vr_flatthrow_ent;
	// entity thrown = world;
	thrown = G->world;
	// vector ragLaunchVel = '0 0 0';
	ragLaunchVel = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(kind == 3 && e != world)
	if ((kind == 3.0f) && (e != G->world))
	{
		// float hasOff = (VR_FlatGrab_Held(self, cVR_OffHand) == e);
		hasOff = qc::VR_FlatGrab_Held(G->self, G->cVR_OffHand) == e;
		// float hasMain = (VR_FlatGrab_Held(self, cVR_MainHand) == e);
		hasMain = qc::VR_FlatGrab_Held(G->self, G->TRUE_) == e;
		// if(hasOff || hasMain)
		if (hasOff || hasMain)
		{
			// ragLaunchVel = VR_FlatThrow_RagVel(e, dir, speed);
			ragLaunchVel = qc::VR_FlatThrow_RagVel(e, dir, speed);
			// VR_FlatGrab_ReleaseHeld(e, ragLaunchVel);
			qc::VR_FlatGrab_ReleaseHeld(e, ragLaunchVel);
			// thrown = e;
			thrown = e;
		}
		// else if(kind == 2 && e != world)
	}
	else if ((kind == 2.0f) && (e != G->world))
	{
		// if(VR_Carry_Held(self, h) == e)
		t0 = qc::VR_Carry_Held(G->self, h) == e;
		if (QI(t0))
		{
			// if(e.carry_2h)
			if (E(e)->carry_2h != 0.0f)
			{
				// VR_Carry_EndTwoHands(e); // (taken in both again since the wind-up began: let go of now)
				qc::VR_Carry_EndTwoHands(e);
			}
			// float was2h = e.carry_2h_end;
			was2h = E(e)->carry_2h_end;
			// e.carry_2h_end = 0;
			QSETF(e, fld::carry_2h_end, 219943, 0.0f);
			// VR_Carry_Release(h, e);
			qc::VR_Carry_Release(h, e);
			// e.carry_2h_end = was2h;
			QSETF(e, fld::carry_2h_end, 219948, was2h);
			// thrown = e;
			thrown = e;
		}
		// else if(kind == 1 && !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid)
	}
	else
	{
		t0 = kind == 1.0f && !(((E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand))) == 0.0f);
		if (QI(t0))
		{
			t25 = (E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand));
			t23 = t25 == E(G->self)->vr_flatthrow_wid;
		}
		if (t0 && t23)
		{
			// float last2h = self.last_2h_time;
			last2h = E(G->self)->last_2h_time;
			// self.last_2h_time = 0;
			QSETF(G->self, fld::last_2h_time, 219977, 0.0f);
			// vr_wpn_dropped = world;
			G->vr_wpn_dropped = G->world;
			// DropWeaponInHand(self, h, VRGetEntWeapon(self, h), VRGetEntWeaponFlags(self, h));
			t28 = (E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand));
			qc::DropWeaponInHand(G->self, h, t28, (E(G->self)->weaponflags * (h != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (h == G->cVR_OffHand)));
			// VRHandStopFiring(self, h);
			qc::VRHandStopFiring(G->self, h);
			// thrown = vr_wpn_dropped;
			thrown = G->vr_wpn_dropped;
			// self.last_2h_time = last2h;
			QSETF(G->self, fld::last_2h_time, 220003, last2h);
		}
		// self.handthrowvel = mV; self.handthrowflick = mF; self.handavel = mA; self.handthrowpos = mP; self.handrot = mR;
	}
	QSETV3(G->self, fld::handthrowvel, 220005, mV);
	QSETV3(G->self, fld::handthrowflick, 220007, mF);
	QSETV3(G->self, fld::handavel, 220009, mA);
	QSETV3(G->self, fld::handthrowpos, 220011, mP);
	QSETV3(G->self, fld::handrot, 220013, mR);
	// self.handthrowage = mG;
	QSETF(G->self, fld::handthrowage, 220015, mG);
	// self.offhandthrowvel = oV; self.offhandthrowflick = oF; self.offhandavel = oA; self.offhandthrowpos = oP; self.offhandrot = oR;
	QSETV3(G->self, fld::offhandthrowvel, 220017, oV);
	QSETV3(G->self, fld::offhandthrowflick, 220019, oF);
	QSETV3(G->self, fld::offhandavel, 220021, oA);
	QSETV3(G->self, fld::offhandthrowpos, 220023, oP);
	QSETV3(G->self, fld::offhandrot, 220025, oR);
	// self.offhandthrowage = oG;
	QSETF(G->self, fld::offhandthrowage, 220027, oG);
	// VR_FlatThrow_Set(VR_FLATTHROW_THROWN);
	qc::VR_FlatThrow_Set(G->VR_ATT_DAGGER_);
	// if(thrown == world)
	if (thrown == G->world)
	{
		// dprint(sprintf("flat throw: the %s hand no longer holds what it wound up with: nothing thrown\n", VR_FlatGrenade_HandName(h)));
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57525, "flat throw: the %s hand no longer holds what it wound up wit..."), F(OFS_RETURN)));
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_FlatGrab_NoteThrown(thrown);
	qc::VR_FlatGrab_NoteThrown(thrown);
	// float spun = vlen(thrown.vr_spin);
	spun = qbi::vlen(E(thrown)->vr_spin);
	// if(thrown.classname == "thrown_weapon" && cvar_hget(cvarh_vr_flat_throw_spin_time) && spun > 0.1)
	t28 = QCPP_SEQ(E(thrown)->classname, QSTR(53762, "thrown_weapon"));
	if (QI(t28))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_throw_spin_time);
	}
	if ((t28 && F(OFS_RETURN)) && (spun > 0.100000001f))
	{
		// float most = min(VR_FLATTHROW_SPIN_MOST, max(1, cvar_hget(cvarh_vr_throw_spin_max) / spun));
		t28 = qbi::cvar_hget(G->cvarh_vr_throw_spin_max) / spun;
		most = qbi::min_(G->VR_MELEE_WRIST_POMMEL_, qbi::max_(1.0f, t28));
		// thrown.vr_spin = bladespinto(thrown, thrown.vr_spin, VR_FLATTHROW_SPIN_LEAST, most);
		QBUILTIN(qb::bladespinto, thrown, E(thrown)->vr_spin, G->VR_RAGDOLL_LETGO_SPARE_, most);
		QSETV3(thrown, fld::vr_spin, 220070, QV(OFS_RETURN));
	}
	// vr_flatthrow_count++;
	G->vr_flatthrow_count = G->vr_flatthrow_count + 1.0f;
	// vr_flatthrow_lastspeed = speed;
	G->vr_flatthrow_lastspeed = speed;
	// vr_flatthrow_lastheld = xHeld;
	G->vr_flatthrow_lastheld = xHeld;
	// vr_flatthrow_last = thrown;
	G->vr_flatthrow_last = thrown;
	// vr_flatthrow_from = thrown.origin;
	G->vr_flatthrow_from = E(thrown)->origin;
	// vr_flatthrow_watch = time + 4;
	G->vr_flatthrow_watch = G->time + 4.0f;
	// vr_flatthrow_hitwho = world;
	G->vr_flatthrow_hitwho = G->world;
	// float outSpeed = kind == 3 ? vlen(ragLaunchVel) : vlen(thrown.velocity);
	if (kind == 3.0f)
	{
		t28 = qbi::vlen(ragLaunchVel);
		ternary_77576 = t28;
	}
	else
	{
		ternary_77576 = qbi::vlen(E(thrown)->velocity);
	}
	outSpeed = ternary_77576;
	// thrown.classname, VR_FlatGrenade_HandName(h), self.vr_flatthrow_both ? (kind == 3 ? " (two-handed)" : " (one-handed: the other hand let go)") : "", xHeld, speed
	I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
	t32 = F(OFS_RETURN);
	if (E(G->self)->vr_flatthrow_both != 0.0f)
	{
		if (kind == 3.0f)
		{
			ternary_77577 = QSTR(57527, " (two-handed)");
		}
		else
		{
			ternary_77577 = QSTR(57528, " (one-handed: the other hand let go)");
		}
		ternary_77578 = ternary_77577;
	}
	else
	{
		ternary_77578 = QSTR(53425, "");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57526, "flat throw: %s thrown by the %s hand%s after %.2f s: the han..."), QF(E(thrown)->classname), t32, ternary_77578, xHeld, speed, k * 100.0f));
	// dprint(sprintf("it leaves at %.0f u/s, spin %.1f rad/s\n", outSpeed, vlen(thrown.vr_spin)));
	F(OFS_RETURN) = qbi::vlen(E(thrown)->vr_spin);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57529, "it leaves at %.0f u/s, spin %.1f rad/s\n"), outSpeed, F(OFS_RETURN)));
	// dprint(sprintf("flat throw:   from %v at %v (the aim %v, the eye %v)\n", thrown.origin, kind == 3 ? ragLaunchVel : thrown.velocity, self.v_angle, head));
	if (kind == 3.0f)
	{
		ternary_77579 = ragLaunchVel;
	}
	else
	{
		ternary_77579 = E(thrown)->velocity;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57530, "flat throw:   from %v at %v (the aim %v, the eye %v)\n"), E(thrown)->origin, ternary_77579, E(G->self)->v_angle, head));
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// vector off = thrown.origin - head;
	off = E(thrown)->origin - head;
	// dprint(sprintf("flat throw:   left %.1f forward, %.1f right, %.1f up of the eye\n", off * v_forward, off * v_right, off * v_up));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57531, "flat throw:   left %.1f forward, %.1f right, %.1f up of the ..."), qdot(off, G->v_forward), qdot(off, G->v_right), qdot(off, G->v_up)));
	// vector handOff = thrown.origin - VRGetEntHandPos(self, h);
	handOff = E(thrown)->origin - ((E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand)));
	// dprint(sprintf("flat throw:   left the hand %.3f s after the key's release, %.1f units from it\n", afterKey, vlen(handOff)));
	F(OFS_RETURN) = qbi::vlen(handOff);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57532, "flat throw:   left the hand %.3f s after the key's release, ..."), afterKey, F(OFS_RETURN)));
	// vr_flatthrow_refused));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57533, "flat throw:   ammo %g at the wind-up, %g now; fire refused %..."), G->vr_flatthrow_ammo0, G->vr_flatthrow_ammo1, G->vr_flatthrow_refused));
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:1287
void VR_FlatThrow_Release ()
{
	QCPP_ENTERF(3263, 3);
	float held, rt, t0, t1;
	int g_;
	// if(self.vr_flatgren_bykey && self.vr_flatgren_phase == VR_FLATGREN_WIND)
	t0 = E(G->self)->vr_flatgren_bykey;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->vr_flatgren_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t0 && t1)
	{
		// entity g = self.vr_flatgren_ent;
		g_ = E(G->self)->vr_flatgren_ent;
		// if(g != world && VR_Carry_Held(self, self.vr_flatgren_hand) == g)
		if (g_ != G->world && qc::VR_Carry_Held(G->self, E(G->self)->vr_flatgren_hand) == g_)
		{
			// VR_FlatGrenade_LetGo(self.vr_flatgren_hand, g, time - self.vr_flatgren_at);
			qc::VR_FlatGrenade_LetGo(E(G->self)->vr_flatgren_hand, g_, G->time - E(G->self)->vr_flatgren_at);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_flatthrow_phase == VR_FLATTHROW_PENDING)
	if (E(G->self)->vr_flatthrow_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_FlatThrow_Drop();
		qc::VR_FlatThrow_Drop();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_flatthrow_phase == VR_FLATTHROW_WIND)
	if (E(G->self)->vr_flatthrow_phase == G->TRUE_)
	{
		// float held = time - self.vr_flatthrow_at;
		held = G->time - E(G->self)->vr_flatthrow_at;
		// float rt = VR_FlatThrow_ReleaseTime();
		rt = qc::VR_FlatThrow_ReleaseTime();
		// if(rt <= 0)
		if (rt <= 0.0f)
		{
			// VR_FlatThrow_Throw(held);
			qc::VR_FlatThrow_Throw(held);
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_FlatThrow_Set(VR_FLATTHROW_THROWN);
		qc::VR_FlatThrow_Set(G->VR_ATT_DAGGER_);
		// self.vr_flatthrow_launch = time + rt;
		QSETF(G->self, fld::vr_flatthrow_launch, 220218, G->time + rt);
		// self.vr_flatthrow_held = held;
		QSETF(G->self, fld::vr_flatthrow_held, 220220, held);
		// VR_FlatGrenade_HandName(self.vr_flatthrow_hand), held, rt));
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(E(G->self)->vr_flatthrow_hand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57534, "flat throw: the %s hand let go of the key after %.2f s wound..."), F(OFS_RETURN), held, rt));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:1326
void VR_FlatThrow_Cancel ()
{
	QCPP_ENTERF(3264, 3);
	float armed, ternary, ph, h, kind, t0, t1;
	int g_, ternary_77502, ternary_77506, ternary_77507, ternary_77508;
	// if(self.vr_flatgren_bykey && self.vr_flatgren_phase == VR_FLATGREN_WIND)
	t0 = E(G->self)->vr_flatgren_bykey;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->vr_flatgren_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t0 && t1)
	{
		// entity g = self.vr_flatgren_ent;
		g_ = E(G->self)->vr_flatgren_ent;
		// float armed = g != world && VR_HandGrenade_Armed(g);
		t0 = g_ != G->world;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_HandGrenade_Armed(g_);
		}
		armed = t0 && F(OFS_RETURN);
		// VR_FlatGrenade_Set(armed ? VR_FLATGREN_ARMED : VR_FLATGREN_HELD);
		if (armed != 0.0f)
		{
			ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		else
		{
			ternary = G->VR_ATT_DAGGER_;
		}
		qc::VR_FlatGrenade_Set(ternary);
		// self.vr_flatgren_btn = TRUE; // (the button that cancelled is no fresh press: it neither arms nor winds up)
		QSETF(G->self, fld::vr_flatgren_btn, 220252, G->TRUE_);
		// vr_flatthrow_cancels = vr_flatthrow_cancels + 1;
		G->vr_flatthrow_cancels = G->vr_flatthrow_cancels + 1.0f;
		// dprint(sprintf("flat throw: cancelled: the %s hand keeps its grenade (%s)\n", VR_FlatGrenade_HandName(self.vr_flatgren_hand),
		I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(E(G->self)->vr_flatgren_hand);
		// armed ? "armed" : "unarmed"));
		t1 = F(OFS_RETURN);
		if (armed != 0.0f)
		{
			ternary_77502 = QSTR(57471, "armed");
		}
		else
		{
			ternary_77502 = QSTR(57536, "unarmed");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57535, "flat throw: cancelled: the %s hand keeps its grenade (%s)\n"), t1, ternary_77502));
		// return;
		QCPP_LEAVE(); return;
	}
	// float ph = self.vr_flatthrow_phase;
	ph = E(G->self)->vr_flatthrow_phase;
	// if(ph != VR_FLATTHROW_WIND && ph != VR_FLATTHROW_PENDING)
	if ((ph != G->TRUE_) && (ph != G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float h = self.vr_flatthrow_hand;
	h = E(G->self)->vr_flatthrow_hand;
	// float kind = self.vr_flatthrow_kind;
	kind = E(G->self)->vr_flatthrow_kind;
	// vr_flatthrow_cancels = vr_flatthrow_cancels + 1;
	G->vr_flatthrow_cancels = G->vr_flatthrow_cancels + 1.0f;
	// dprint(sprintf("flat throw: cancelled: the %s hand keeps %s (ammo %g)\n", VR_FlatGrenade_HandName(h),
	I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
	// kind == 1 ? sprintf("weapon %g", self.vr_flatthrow_wid) : (kind == 5 ? "its grenade" : (self.vr_flatthrow_ent != world ?
	t1 = F(OFS_RETURN);
	if (kind == 1.0f)
	{
		t0 = QBUILTINF(qb::sprintf, QSTR(57518, "weapon %g"), E(G->self)->vr_flatthrow_wid);
		ternary_77506 = QI(t0);
	}
	else
	{
		if (kind == 5.0f)
		{
			ternary_77507 = QSTR(57538, "its grenade");
		}
		else
		{
			if (E(G->self)->vr_flatthrow_ent != G->world)
			{
				// self.vr_flatthrow_ent.classname : "what it holds")), VR_FlatThrow_Rounds(h)));
				ternary_77508 = E(E(G->self)->vr_flatthrow_ent)->classname;
			}
			else
			{
				ternary_77508 = QSTR(57539, "what it holds");
			}
			ternary_77507 = ternary_77508;
		}
		ternary_77506 = ternary_77507;
	}
	F(OFS_RETURN) = qc::VR_FlatThrow_Rounds(h);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57537, "flat throw: cancelled: the %s hand keeps %s (ammo %g)\n"), t1, ternary_77506, F(OFS_RETURN)));
	// VR_FlatThrow_Set(0);
	qc::VR_FlatThrow_Set(0.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:1356
float VR_FlatThrow_Guides (int p, float xHand)
{
	QCPP_ENTERF(3265, 2);
	float t1 = F(82441); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay(p);
	if (!QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(p.vr_flatthrow_phase == VR_FLATTHROW_WIND)
	if (E(p)->vr_flatthrow_phase == G->TRUE_)
	{
		// return xHand != p.vr_flatthrow_hand;
		return QRET(xHand != E(p)->vr_flatthrow_hand);
	}
	// return p.vr_flatgren_phase == VR_FLATGREN_WIND && xHand != p.vr_flatgren_hand;
	t0 = E(p)->vr_flatgren_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = xHand != E(p)->vr_flatgren_hand;
	}
	return QRET(t0 && t1);
}

// vr_flatgrenade.qc:1370
float VR_FlatThrow_StillHeld ()
{
	QCPP_ENTERF(3266, 4);
	float t1 = F(77503); // (read before written on a path: the VM's slot)
	float t10 = F(82462); // (read before written on a path: the VM's slot)
	float h, kind, ternary, t0, t4, t12;
	int t2 = I(82442); // (read before written on a path: the VM's slot)
	// float h = self.vr_flatthrow_hand;
	h = E(G->self)->vr_flatthrow_hand;
	// float kind = self.vr_flatthrow_kind;
	kind = E(G->self)->vr_flatthrow_kind;
	// if(kind == 5)
	if (kind == 5.0f)
	{
		// return (self.vr_flatgren_phase == VR_FLATGREN_HELD || self.vr_flatgren_phase == VR_FLATGREN_ARMED) &&
		t0 = E(G->self)->vr_flatgren_phase == G->VR_ATT_DAGGER_;
		if (!QI(t0))
		{
			t1 = E(G->self)->vr_flatgren_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		t0 = t0 || t1;
		if (QI(t0))
		{
			// self.vr_flatgren_ent != world && VR_Carry_Held(self, self.vr_flatgren_hand) == self.vr_flatgren_ent;
			t1 = E(G->self)->vr_flatgren_ent != G->world;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			I(OFS_RETURN) = qc::VR_Carry_Held(G->self, E(G->self)->vr_flatgren_hand);
			t1 = I(OFS_RETURN) == E(G->self)->vr_flatgren_ent;
		}
		return QRET(t0 && t1);
	}
	// if(kind == 4)
	if (kind == 4.0f)
	{
		// return VR_Hand_Kind(self, h) == VR_HOLD_EMBED;
		if (h == G->cVR_OffHand)
		{
			ternary = E(G->self)->vr_hold_kind_off;
		}
		else
		{
			ternary = E(G->self)->vr_hold_kind_main;
		}
		return QRET(ternary == G->IID_WETSUIT_);
	}
	// if(kind == 3)
	if (kind == 3.0f)
	{
		// return self.vr_flatthrow_ent != world &&
		t0 = E(G->self)->vr_flatthrow_ent != G->world;
		if (QI(t0))
		{
			// (VR_FlatGrab_Held(self, cVR_OffHand) == self.vr_flatthrow_ent || VR_FlatGrab_Held(self, cVR_MainHand) == self.vr_flatthrow_ent);
			I(OFS_RETURN) = qc::VR_FlatGrab_Held(G->self, G->cVR_OffHand);
			t1 = I(OFS_RETURN) == E(G->self)->vr_flatthrow_ent;
			if (!QI(t1))
			{
				I(OFS_RETURN) = qc::VR_FlatGrab_Held(G->self, G->TRUE_);
				t2 = QI(I(OFS_RETURN) == E(G->self)->vr_flatthrow_ent);
			}
			t1 = t1 || QF(t2);
		}
		return QRET(t0 && t1);
	}
	// if(kind == 2)
	if (kind == 2.0f)
	{
		// return self.vr_flatthrow_ent != world && VR_Carry_Held(self, h) == self.vr_flatthrow_ent;
		t0 = E(G->self)->vr_flatthrow_ent != G->world;
		if (QI(t0))
		{
			I(OFS_RETURN) = qc::VR_Carry_Held(G->self, h);
			t1 = I(OFS_RETURN) == E(G->self)->vr_flatthrow_ent;
		}
		return QRET(t0 && t1);
	}
	// return !VRIsHandWeaponless(self, h) && VRGetEntWeapon(self, h) == self.vr_flatthrow_wid;
	t4 = !(((E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand))) == 0.0f);
	if (QI(t4))
	{
		t12 = (E(G->self)->weapon * (h != G->cVR_OffHand)) + (E(G->self)->weapon2 * (h == G->cVR_OffHand));
		t10 = t12 == E(G->self)->vr_flatthrow_wid;
	}
	return QRET(t4 && t10);
}

// vr_flatgrenade.qc:1400
glm::vec3 VR_Throw_ArcEnd (glm::vec3 xFrom, glm::vec3 xVel, float xGravity, int xSelf, int xHeld)
{
	QCPP_ENTERF(3267, 4);
	float t, dt;
	glm::vec3 p, v, q;
	// vector p = xFrom;
	p = xFrom;
	// vector v = xVel;
	v = xVel;
	// float t = 0;
	t = 0.0f;
	// float dt = VR_THROWARC_STEP;
	dt = G->VR_THROWARC_STEP_;
	// while(t < VR_THROWARC_MOST)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(t < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)) break;
		// vector q = p + v * dt - '0 0 1' * (0.5 * xGravity * dt * dt);
		q = (p + (v * dt)) - (glm::vec3(0.0f, 0.0f, 1.0f) * (((0.5f * xGravity) * dt) * dt));
		// traceline(p, q, FALSE, xSelf);
		QBUILTIN(qb::traceline, p, q, G->cVR_OffHand, xSelf);
		// if(trace_ent != world && trace_ent == xHeld)
		if ((G->trace_ent != G->world) && (G->trace_ent == xHeld))
		{
			// traceline(trace_endpos, q, FALSE, xHeld); // (the thing in the hand itself: on past it)
			QBUILTIN(qb::traceline, G->trace_endpos, q, G->cVR_OffHand, xHeld);
		}
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// return trace_endpos;
			return QRET(G->trace_endpos);
		}
		// p = q;
		p = q;
		// v_z = v_z - xGravity * dt;
		v.z = v.z - (xGravity * dt);
		// t = t + dt;
		t = t + dt;
	}
	// }
	// return p;
	return QRET(p);
}

// vr_flatgrenade.qc:1432
void VR_FlatThrow_Aim ()
{
	QCPP_ENTERF(3268, 4);
	float h, g_, kind, speed, wflags, t0, t1, t8;
	int e;
	glm::vec3 from, vel, inherit, dir, c, rot, ternary, at, v0;
	// float h = -1;
	h = -1.0f;
	// vector from = '0 0 0';
	from = glm::vec3(0.0f, 0.0f, 0.0f);
	// vector vel = '0 0 0';
	vel = glm::vec3(0.0f, 0.0f, 0.0f);
	// float g = VR_Throw_Gravity();
	g_ = qc::VR_Throw_Gravity();
	// entity e = world;
	e = G->world;
	// vector inherit = self.velocity * VR_Throw_Inherit(self);
	v0 = E(G->self)->velocity;
	inherit = v0 * qc::VR_Throw_Inherit(G->self);
	// if(VR_FlatPlay(self) && self.health > 0 && self.ishuman)
	t0 = qc::VR_FlatPlay(G->self);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->health > 0.0f;
	}
	t0 = t0 && t1;
	t1 = E(G->self)->ishuman;
	if (t0 && t1)
	{
		// if(self.vr_flatgren_phase == VR_FLATGREN_WIND && self.vr_flatgren_ent != world)
		t0 = E(G->self)->vr_flatgren_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		if (QI(t0))
		{
			t1 = E(G->self)->vr_flatgren_ent != G->world;
		}
		if (t0 && t1)
		{
			// h = self.vr_flatgren_hand;
			h = E(G->self)->vr_flatgren_hand;
			// e = self.vr_flatgren_ent;
			e = E(G->self)->vr_flatgren_ent;
			// from = VR_FlatThrow_FromShifted(h, VR_FlatGrenade_Up(), flatthrowfrom(self, h));
			F(OFS_RETURN) = qc::VR_FlatGrenade_Up();
			t0 = F(OFS_RETURN);
			QBUILTIN(qb::flatthrowfrom, G->self, h);
			from = qc::VR_FlatThrow_FromShifted(h, t0, QV(OFS_RETURN));
			// vel = vr_flatthrow_dir * VR_FlatGrenade_Speed(time - self.vr_flatgren_at) + inherit;
			F(OFS_RETURN) = qc::VR_FlatGrenade_Speed(G->time - E(G->self)->vr_flatgren_at);
			vel = (G->vr_flatthrow_dir * F(OFS_RETURN)) + inherit;
			// else if(self.vr_flatthrow_phase == VR_FLATTHROW_WIND && VR_FlatThrow_StillHeld())
		}
		else
		{
			t0 = E(G->self)->vr_flatthrow_phase == G->TRUE_;
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VR_FlatThrow_StillHeld();
			}
			if (t0 && F(OFS_RETURN))
			{
				// h = self.vr_flatthrow_hand;
				h = E(G->self)->vr_flatthrow_hand;
				// float kind = self.vr_flatthrow_kind;
				kind = E(G->self)->vr_flatthrow_kind;
				// float speed = VR_FlatThrow_Speed(time - self.vr_flatthrow_at);
				speed = qc::VR_FlatThrow_Speed(G->time - E(G->self)->vr_flatthrow_at);
				// from = VR_FlatThrow_FromShifted(h, VR_FlatThrow_Up(), flatthrowfrom(self, h));
				F(OFS_RETURN) = qc::VR_FlatThrow_Up();
				t0 = F(OFS_RETURN);
				QBUILTIN(qb::flatthrowfrom, G->self, h);
				from = qc::VR_FlatThrow_FromShifted(h, t0, QV(OFS_RETURN));
				// vector dir = vr_flatthrow_dir;
				dir = G->vr_flatthrow_dir;
				// e = self.vr_flatthrow_ent;
				e = E(G->self)->vr_flatthrow_ent;
				// if(kind == 1)
				if (kind == 1.0f)
				{
					// float wflags = VRGetEntWeaponFlags(self, h);
					wflags = (E(G->self)->weaponflags * (h != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (h == G->cVR_OffHand));
					// vel = VR_Throw_WeaponVel(self.vr_flatthrow_wid, wflags, dir * speed, '0 0 0', 1);
					vel = qc::VR_Throw_WeaponVel(E(G->self)->vr_flatthrow_wid, wflags, dir * speed, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
					// vel = VRThrowAssist(self, from, vel, g) + inherit;
					vel = qc::VRThrowAssist(G->self, from, vel, g_) + inherit;
					// vector c = weaponmasscentre(AD_WeaponModel(self.vr_flatthrow_wid, wflags, VRGetEntWeaponInst(self, h)));
					I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self, h);
					c = QBUILTINV(qb::weaponmasscentre, QF(qc::AD_WeaponModel(E(G->self)->vr_flatthrow_wid, wflags, QI(F(OFS_RETURN)))));
					// vector rot = vr_flatthrow_ang;
					rot = G->vr_flatthrow_ang;
					// rot_x = rot_x + min(90, max(-90, cvar_hget(cvarh_vr_flat_throw_release_pitch)));
					F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_throw_release_pitch);
					rot.x = rot.x + qbi::min_(90.0f, qbi::max_(-90.0f, F(OFS_RETURN)));
					// if(wflags & QVR_WPNFLAG_REVGRIP)
					if ((float)((int)wflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
					{
						// rot = h == cVR_MainHand ? self.handrot : self.offhandrot;
						if (h == G->TRUE_)
						{
							ternary = E(G->self)->handrot;
						}
						else
						{
							ternary = E(G->self)->offhandrot;
						}
						rot = ternary;
					}
					// makevectors(rot);
					QBUILTIN(qb::makevectors, rot);
					// from = from + v_forward * c_x - v_right * c_y + v_up * c_z;
					v0 = (from + (G->v_forward * c.x)) - (G->v_right * c.y);
					from = v0 + (G->v_up * c.z);
					// else if(kind == 2 && e != world)
				}
				else if ((kind == 2.0f) && (e != G->world))
				{
					// vel = VRThrowAssist(self, from, VR_Carry_ThrowVel(e, dir * speed, '0 0 0', 1), g) + inherit;
					QSETV(OFS_RETURN, qc::VR_Carry_ThrowVel(e, dir * speed, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f));
					vel = qc::VRThrowAssist(G->self, from, QV(OFS_RETURN), g_) + inherit;
					// else if(kind == 3 && e != world)
				}
				else if ((kind == 3.0f) && (e != G->world))
				{
					// vel = VR_FlatThrow_RagVel(e, dir, speed);
					vel = qc::VR_FlatThrow_RagVel(e, dir, speed);
					// g = cvar_hget(cvarh_sv_gravity); // (a body falls as the world's things do)
					g_ = qbi::cvar_hget(G->cvarh_sv_gravity);
					// else
					// h = -1;
				}
				else
				{
					h = -1.0f;
					// if(h < 0)
				}
			}
		}
	}
	if (h < 0.0f)
	{
		// flatthrowaim(self, -1, '0 0 0');
		QBUILTIN(qb::flatthrowaim, G->self, -1.0f, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// vector at = VR_Throw_ArcEnd(from, vel, g, self, e);
	at = qc::VR_Throw_ArcEnd(from, vel, g_, G->self, e);
	// flatthrowaim(self, h, at);
	QBUILTIN(qb::flatthrowaim, G->self, h, at);
	// if(cvar_hget(cvarh_vr_flat_grenade_debug) >= 2)
	t8 = qbi::cvar_hget(G->cvarh_vr_flat_grenade_debug) >= 2.0f;
	if (QI(t8))
	{
		// dprint(sprintf("flat throw: aim %v from %v at %v\n", at, from, vel));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57540, "flat throw: aim %v from %v at %v\n"), at, from, vel));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:1510
void VR_FlatThrow_WatchHit ()
{
	QCPP_ENTERF(3269, 5);
	float t0;
	int t;
	glm::vec3 fall;
	bool t1;
	// entity t = vr_flatthrow_last;
	t = G->vr_flatthrow_last;
	// if(!vr_flatthrow_watch || t == world || !cvar_hget(cvarh_developer))
	t1 = t == G->world;
	if (((!G->vr_flatthrow_watch) || t1) || !qbi::cvar_hget(G->cvarh_developer))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(t != vr_flatthrow_hitwho)
	if (t != G->vr_flatthrow_hitwho)
	{
		// vr_flatthrow_hitwho = t;
		G->vr_flatthrow_hitwho = t;
		// vr_flatthrow_hitvel = t.velocity;
		G->vr_flatthrow_hitvel = E(t)->velocity;
		// vr_flatthrow_hitorg = t.origin;
		G->vr_flatthrow_hitorg = E(t)->origin;
		// dprint(sprintf("flat throw: flying from %v at %v (%s)\n", t.origin, t.velocity, t.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57541, "flat throw: flying from %v at %v (%s)\n"), E(t)->origin, E(t)->velocity, QF(E(t)->classname)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_flatthrow_hitvel == '0 0 0')
	if (qveq(G->vr_flatthrow_hitvel, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return; // (printed)
		QCPP_LEAVE(); return;
	}
	// vector fall = vr_flatthrow_hitvel - '0 0 1' * (VR_Throw_Gravity() * frametime);
	F(OFS_RETURN) = qc::VR_Throw_Gravity();
	fall = G->vr_flatthrow_hitvel - (glm::vec3(0.0f, 0.0f, 1.0f) * (F(OFS_RETURN) * G->frametime));
	// if(vlen(t.velocity - fall) > 100 || VR_AxeStick_IsStuck(t))
	t0 = qbi::vlen(E(t)->velocity - fall) > 100.0f;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AxeStick_IsStuck(t);
	}
	if (t0 || F(OFS_RETURN))
	{
		// dprint(sprintf("flat throw: first hit at %v (%s)\n", t.origin, t.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57542, "flat throw: first hit at %v (%s)\n"), E(t)->origin, QF(E(t)->classname)));
		// dprint(sprintf("flat throw: hit from %v at %v\n", vr_flatthrow_hitorg, vr_flatthrow_hitvel));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57543, "flat throw: hit from %v at %v\n"), G->vr_flatthrow_hitorg, G->vr_flatthrow_hitvel));
		// if(VR_AxeStick_IsStuck(t))
		t0 = qc::VR_AxeStick_IsStuck(t) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("flat throw: stuck at %v\n", t.vr_stick_at)); // (its blade's edge or point in the wall)
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57544, "flat throw: stuck at %v\n"), E(t)->vr_stick_at));
		}
		// vr_flatthrow_hitvel = '0 0 0';
		G->vr_flatthrow_hitvel = glm::vec3(0.0f, 0.0f, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_flatthrow_hitvel = t.velocity;
	G->vr_flatthrow_hitvel = E(t)->velocity;
	// vr_flatthrow_hitorg = t.origin;
	G->vr_flatthrow_hitorg = E(t)->origin;
	// };
	QCPP_LEAVE(); return;
}

// vr_flatgrenade.qc:1547
void VR_FlatThrow_Frame ()
{
	QCPP_ENTERF(3270, 1);
	float t1 = F(77511); // (read before written on a path: the VM's slot)
	float t5 = F(82469); // (read before written on a path: the VM's slot)
	float stuck, down, ph, h, began, t0;
	int t, ternary, ternary_77506;
	glm::vec3 flew;
	// VR_FlatThrow_Aim();
	qc::VR_FlatThrow_Aim();
	// VR_FlatThrow_WatchHit();
	qc::VR_FlatThrow_WatchHit();
	// if(vr_flatthrow_watch && vr_flatthrow_last != world && cvar_hget(cvarh_developer))
	t0 = G->vr_flatthrow_watch && (G->vr_flatthrow_last != G->world);
	if (QI(t0))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_developer);
	}
	if (t0 && F(OFS_RETURN))
	{
		// entity t = vr_flatthrow_last;
		t = G->vr_flatthrow_last;
		// float stuck = VR_AxeStick_IsStuck(t);
		stuck = qc::VR_AxeStick_IsStuck(t);
		// if(cvar_hget(cvarh_vr_flat_grenade_debug) >= 2) // (its path, a line a frame: what it met on the way)
		t0 = qbi::cvar_hget(G->cvarh_vr_flat_grenade_debug) >= 2.0f;
		if (QI(t0))
		{
			// dprint(sprintf("flat throw: path %v at %v, box %v %v\n", t.origin, t.velocity, t.mins, t.maxs));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57545, "flat throw: path %v at %v, box %v %v\n"), E(t)->origin, E(t)->velocity, E(t)->mins, E(t)->maxs));
		}
		// if(stuck || time > vr_flatthrow_watch || (t.velocity == '0 0 0' && time > vr_flatthrow_watch - 3.8))
		t0 = stuck || (G->time > G->vr_flatthrow_watch);
		if (!QI(t0))
		{
			t1 = qveq(E(t)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)) && G->time > (G->vr_flatthrow_watch - 3.79999995f);
		}
		if (t0 || t1)
		{
			// vector flew = t.origin - vr_flatthrow_from;
			flew = E(t)->origin - G->vr_flatthrow_from;
			// float down = -flew_z;
			down = 0.0f - flew.z;
			// flew_z = 0;
			flew.z = 0.0f;
			// vlen(flew), down, stuck ? "stuck" : (t.velocity == '0 0 0' ? "at rest" : "still moving"), t.origin));
			t1 = qbi::vlen(flew);
			if (stuck != 0.0f)
			{
				ternary = QSTR(57548, "stuck");
			}
			else
			{
				if (qveq(E(t)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
				{
					ternary_77506 = QSTR(57549, "at rest");
				}
				else
				{
					ternary_77506 = QSTR(57550, "still moving");
				}
				ternary = ternary_77506;
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57547, "flat throw: landed: %s %.0f units level from where it left, ..."), QF(E(t)->classname), t1, down, ternary, E(t)->origin));
			// vr_flatthrow_watch = 0;
			G->vr_flatthrow_watch = 0.0f;
		}
		// float ph = self.vr_flatthrow_phase;
	}
	ph = E(G->self)->vr_flatthrow_phase;
	// if(!ph)
	if (!QI(ph))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float h = self.vr_flatthrow_hand;
	h = E(G->self)->vr_flatthrow_hand;
	// if(!VR_FlatPlay(self) || self.health <= 0)
	t0 = !qc::VR_FlatPlay(G->self);
	if (!QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// VR_FlatThrow_Set(0);
		qc::VR_FlatThrow_Set(0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ph == VR_FLATTHROW_PENDING)
	if (ph == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(!VR_FlatThrow_StillHeld())
		t0 = qc::VR_FlatThrow_StillHeld();
		if (!QI(t0))
		{
			// VR_FlatThrow_Set(0);
			qc::VR_FlatThrow_Set(0.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.vr_flatthrow_kind != 4 && time - self.vr_flatthrow_press_at >= max(0, cvar_hget(cvarh_vr_flat_throw_tap_time)))
		t0 = E(G->self)->vr_flatthrow_kind != 4.0f;
		if (QI(t0))
		{
			t1 = G->time - E(G->self)->vr_flatthrow_press_at;
			t1 = t1 >= qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flat_throw_tap_time));
		}
		if (t0 && t1)
		{
			// VR_FlatThrow_BeginWind();
			qc::VR_FlatThrow_BeginWind();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ph == VR_FLATTHROW_WIND)
	if (ph == G->TRUE_)
	{
		// if(!VR_FlatThrow_StillHeld())
		t0 = qc::VR_FlatThrow_StillHeld();
		if (!QI(t0))
		{
			// dprint(sprintf("flat throw: the %s hand's wind-up is over: what it held is gone\n", VR_FlatGrenade_HandName(h)));
			I(OFS_RETURN) = qc::VR_FlatGrenade_HandName(h);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57551, "flat throw: the %s hand's wind-up is over: what it held is g..."), F(OFS_RETURN)));
			// VR_FlatThrow_Set(0);
			qc::VR_FlatThrow_Set(0.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(self.vr_flatthrow_both == 1 && self.vr_flatthrow_kind == 1 && !VRGet2HAiming(self))
		if ((E(G->self)->vr_flatthrow_both == 1.0f && E(G->self)->vr_flatthrow_kind == 1.0f) && !(!(!(float)((int)E(G->self)->vrbits0 & (int)G->FL_MONSTER_))))
		{
			// self.vr_flatthrow_both = 2; // (printed once)
			QSETF(G->self, fld::vr_flatthrow_both, 220843, 2.0f);
			// dprint(sprintf("flat throw: the other hand let go of the grip, %.2f s into the wind-up\n", time - self.vr_flatthrow_at));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57552, "flat throw: the other hand let go of the grip, %.2f s into t..."), G->time - E(G->self)->vr_flatthrow_at));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_flatthrow_launch) // (the release: carried on into the follow-through, it leaves the hand now)
	if (E(G->self)->vr_flatthrow_launch != 0.0f)
	{
		// if(time >= self.vr_flatthrow_launch - 0.001)
		if (G->time >= (E(G->self)->vr_flatthrow_launch - 0.00100000005f))
		{
			// self.vr_flatthrow_launch = 0;
			QSETF(G->self, fld::vr_flatthrow_launch, 220860, 0.0f);
			// float began = self.vr_flatthrow_at;
			began = E(G->self)->vr_flatthrow_at;
			// VR_FlatThrow_Throw(self.vr_flatthrow_held);
			qc::VR_FlatThrow_Throw(E(G->self)->vr_flatthrow_held);
			// self.vr_flatthrow_at = began; // (the follow-through goes on from the key's release)
			QSETF(G->self, fld::vr_flatthrow_at, 220865, began);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time - self.vr_flatthrow_at >= VR_FlatThrow_FollowTime() - 0.001)
	t0 = G->time - E(G->self)->vr_flatthrow_at;
	t5 = qc::VR_FlatThrow_FollowTime() - 0.00100000005f;
	if (t0 >= t5)
	{
		// VR_FlatThrow_Set(0);
		qc::VR_FlatThrow_Set(0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FlatThrow_ReleaseTime ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_ReleaseTime ();
}
void VR_FlatThrow_FollowTime ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_FollowTime ();
}
void VR_FlatThrow_Bits ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_Bits ();
}
void VR_FlatGrenade_HandName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_FlatGrenade_HandName (F(OFS_PARM0));
}
void VR_FlatGrenade_SwapSlots ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_SwapSlots ();
	QCPP_DONEG();
}
void VR_FlatGrenade_SlotBits ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_SlotBits ();
}
void VR_FlatGrenade_SlotIn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_SlotIn (F(OFS_PARM0));
}
void VR_FlatGrenade_SlotOut ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_SlotOut (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatGrenade_HandBusy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_HandBusy (F(OFS_PARM0));
}
void VR_FlatGrenade_Set ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_Set (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatGrenade_Cancel ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_Cancel (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatGrenade_OnGrip ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_OnGrip (F(OFS_PARM0));
}
void VR_FlatGrenade_HandFree ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_HandFree (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatGrenade_Choose ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_Choose ();
}
void VR_FlatGrenade_PutBack ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_PutBack ();
	QCPP_DONEG();
}
void VR_HandGrenade_StowSlot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_StowSlot (F(OFS_PARM0));
}
void VR_HandGrenade_Stow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_Stow (F(OFS_PARM0));
}
void VR_FlatGrenade_Key ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_Key ();
	QCPP_DONEG();
}
void VR_Wheel_GrenadeSlot ()
{
	float *const qg = qcvm->globals;
	qc::VR_Wheel_GrenadeSlot (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Wheel_Grenade ()
{
	float *const qg = qcvm->globals;
	qc::VR_Wheel_Grenade (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Wheel_TestHeld ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Wheel_TestHeld (F(OFS_PARM0));
}
void VR_Wheel_TestStow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Wheel_TestStow ();
}
void VR_FlatThrow_FromShifted ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlatThrow_FromShifted (F(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_FlatThrow_From ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlatThrow_From (F(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_FlatGrenade_Speed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_Speed (F(OFS_PARM0));
}
void VR_FlatGrenade_Up ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_Up ();
}
void VR_FlatGrenade_Throw ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_Throw (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_FlatGrenade_LetGo ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_LetGo (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_FlatGrenade_Adopt ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_Adopt ();
	QCPP_DONEG();
}
void VR_FlatGrenade_Owns ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_Owns (I(OFS_PARM0));
}
void VR_FlatGrenade_SwapBusy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatGrenade_SwapBusy (I(OFS_PARM0));
}
void VR_FlatGrenade_HandsSwapped ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_HandsSwapped (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatGrenade_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_Frame ();
	QCPP_DONEG();
}
void VR_FlatGrenade_FrameSlot ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGrenade_FrameSlot ();
	QCPP_DONEG();
}
void VR_FlatThrow_Rounds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_Rounds (F(OFS_PARM0));
}
void VR_FlatThrow_Set ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_Set (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatThrow_WindsUp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_WindsUp (I(OFS_PARM0));
}
void VR_FlatThrow_WindsUpWeapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_WindsUpWeapon (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatThrow_What ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_What (F(OFS_PARM0));
}
void VR_FlatThrow_Choose ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_Choose ();
}
void VR_FlatThrow_BeginWind ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_BeginWind ();
	QCPP_DONEG();
}
void VR_FlatThrow_Press ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_Press ();
	QCPP_DONEG();
}
void VR_FlatThrow_SetHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_SetHand (F(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4));
	QCPP_DONEG();
}
void VR_FlatThrow_Drop ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_Drop ();
	QCPP_DONEG();
}
void VR_FlatThrow_Speed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_Speed (F(OFS_PARM0));
}
void VR_FlatThrow_Up ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_Up ();
}
void VR_FlatThrow_RagVel ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlatThrow_RagVel (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_FlatThrow_Throw ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_Throw (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatThrow_Release ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_Release ();
	QCPP_DONEG();
}
void VR_FlatThrow_Cancel ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_Cancel ();
	QCPP_DONEG();
}
void VR_FlatThrow_Guides ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_Guides (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatThrow_StillHeld ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatThrow_StillHeld ();
}
void VR_Throw_ArcEnd ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Throw_ArcEnd (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3), I(OFS_PARM4));
	QSETV(OFS_RETURN, r);
}
void VR_FlatThrow_Aim ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_Aim ();
	QCPP_DONEG();
}
void VR_FlatThrow_WatchHit ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_WatchHit ();
	QCPP_DONEG();
}
void VR_FlatThrow_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatThrow_Frame ();
	QCPP_DONEG();
}
} // namespace qct
