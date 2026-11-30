// vr_carry.cpp -- the game code of QuakeC's vr_carry.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_carry.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_grapple.h"
#include "decls/vr_melee.h"
#include "decls/vr_reload.h"
#include "decls/vr_run.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_carry.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int carry_offset_x = 1097;
constexpr int carry_offset_y = 1098;
constexpr int carry_offset_z = 1099;
constexpr int vr_spin = 351;
constexpr int vr_throw_self = 683;
constexpr int vr_letgo_fall = 685;
constexpr int carry_teleported = 1108;
constexpr int nextthink = 46;
constexpr int nextthink2 = 123;
constexpr int vr_gib_hp = 1159;
} // namespace fld
namespace qb
{
constexpr int nextent = 41;
constexpr int dprint = 22;
constexpr int isragdoll = 149;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int setorigin = 3;
constexpr int weaponvalue = 125;
constexpr int physicspush = 148;
constexpr int makevectors = 2;
constexpr int carryfit = 113;
constexpr int carrygrip = 120;
constexpr int portal_carry = 321;
constexpr int carryangles = 81;
constexpr int propvalue = 118;
constexpr int throwweight = 132;
constexpr int pow = 59;
constexpr int weightdamage = 129;
constexpr int traceline = 15;
constexpr int tracebox = 208;
constexpr int findflags = 304;
constexpr int vtos = 24;
constexpr int ftos = 23;
constexpr int throwvelocity = 131;
constexpr int collectfx = 319;
constexpr int carryplace = 121;
constexpr int carrybody = 122;
constexpr int modelcentre = 206;
constexpr int carryreach = 199;
constexpr int carry2h = 116;
constexpr int carry2hoff = 197;
constexpr int carry2hkeep = 198;
constexpr int ragdollgrab = 155;
constexpr int ragdollheld = 174;
constexpr int ragdollrelease = 172;
constexpr int particle2 = 67;
constexpr int modelbounds = 201;
constexpr int setsize = 5;
constexpr int findradius = 20;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Skewer_Link = 986;
constexpr int VR_Skewer_ListRebuild = 987;
constexpr int VR_Skewer_ListFrom = 988;
constexpr int VR_Skewer_ListFirst = 989;
constexpr int VR_Skewer_ListNext = 990;
constexpr int VR_Skewer_Gone = 991;
constexpr int VR_Skewer_Frame = 992;
constexpr int VR_Carry_Held = 993;
constexpr int VR_Hand_KindOf = 994;
constexpr int VR_Hand_Set = 995;
constexpr int VR_Hand_Take = 996;
constexpr int VR_Hand_Release = 997;
constexpr int VR_Hand_SetBusyEnt = 998;
constexpr int VR_Hand_Busy = 999;
constexpr int VR_Hand_Unbusy = 1000;
constexpr int VR_Hand_DeriveHand = 1001;
constexpr int VR_Hand_HeldOff = 1002;
constexpr int VR_Hand_Derive = 1003;
constexpr int VR_Hand_BusyHolds = 1004;
constexpr int VR_Hand_ReleaseThing = 1005;
constexpr int VR_Hand_RekindHand = 1006;
constexpr int VR_Hand_Rekind = 1007;
constexpr int VR_Hand_Check = 1008;
constexpr int VR_Hand_Frame = 1009;
constexpr int VR_Carry_IsHolding = 1010;
constexpr int VR_Carry_Loose = 1011;
constexpr int VR_Carry_Forget = 1012;
constexpr int VR_Carry_PunchMult = 1013;
constexpr int VR_Carry_BodyPushes = 1014;
constexpr int VR_Carry_Hanging = 1015;
constexpr int VR_Carry_FloatGrace = 1016;
constexpr int VR_Carry_FloatGraceGrip = 1017;
constexpr int VR_Carry_FloatGraceFrame = 1018;
constexpr int VR_Carry_Nudge = 1019;
constexpr int VR_Carry_GrabSound = 1020;
constexpr int VR_Carry_FitToHand = 1021;
constexpr int VR_Carry_Start = 1022;
constexpr int VR_Carry_Regrip = 1023;
constexpr int VR_Thrown_Mass = 1024;
constexpr int VR_Thrown_Lenient = 1025;
constexpr int VR_Thrown_Own = 1026;
constexpr int VR_Thrown_HitSpeed = 1027;
constexpr int VR_Thrown_HeavyMult = 1028;
constexpr int VR_Thrown_2hMult = 1029;
constexpr int VR_Thrown_Damage = 1030;
constexpr int VR_Throw_Spin = 1031;
constexpr int VR_Throw_TwoHanded = 1032;
constexpr int VR_Throw_2hRecent = 1033;
constexpr int VR_Throw_Inherit = 1034;
constexpr int VR_Throw_BackProject = 1035;
constexpr int VR_Throw_HandMayStrike = 1036;
constexpr int VR_SmallGib_BlowSpared = 1037;
constexpr int VR_Throw_SparedBlows = 1038;
constexpr int VR_Throw_SelfStart = 1039;
constexpr int VR_Throw_Thrower = 1040;
constexpr int VR_Throw_SelfFrame = 1041;
constexpr int VR_Prop_Approach = 1042;
constexpr int VR_Prop_ImpactWeight = 1043;
constexpr int VR_Prop_Flung = 1044;
constexpr int VR_Carry_Throw = 1045;
constexpr int VR_Carry_ThrowVel = 1046;
constexpr int VR_Carry_Release = 1047;
constexpr int VR_CollectFx_Note = 1048;
constexpr int VR_CollectFx_Send = 1049;
constexpr int VR_Carry_IsCollectable = 1050;
constexpr int VR_Carry_ItemsFrame = 1051;
constexpr int VR_Carry_FullCue = 1052;
constexpr int VR_Carry_Take = 1053;
constexpr int VR_Carry_On = 1054;
constexpr int VR_Carry_AutoCollect = 1055;
constexpr int VR_Carry_AtHolster = 1056;
constexpr int VR_Carry_HoldGiven = 1057;
constexpr int VR_Carry_GivenHeld = 1058;
constexpr int VR_Carry_HandFrame = 1059;
constexpr int VR_Carry_FollowTeleported = 1060;
constexpr int VR_Carry_Teleported = 1061;
constexpr int VR_Carry_Follow = 1062;
constexpr int VR_Carry_Dead = 1063;
constexpr int VR_Carry_KeepAlive = 1064;
constexpr int VR_Carry_TrySecondHand = 1065;
constexpr int VR_Carry_EndTwoHands = 1066;
constexpr int VR_Carry_TwoHandFrame = 1067;
constexpr int VR_Carry_GripPressed = 1068;
constexpr int VR_Ragdoll_Handtouch = 1069;
constexpr int VR_Ragdoll_LetGo = 1070;
constexpr int VR_Ragdoll_HandSpares = 1071;
constexpr int VR_Ragdoll_HandFrame = 1072;
constexpr int VR_Carry_Handtouch = 1073;
constexpr int VR_Carry_Weapontouch = 1074;
constexpr int VR_Gib_Touch = 1075;
constexpr int VR_Gib_FadeAnew = 1076;
constexpr int VR_MakeGibGrabbable = 1077;
constexpr int VR_Gib_IsDestroyable = 1078;
constexpr int VR_SmallGib_BlowBursts = 1079;
constexpr int VR_Gib_Hit = 1080;
constexpr int VR_Gib_MakeDestroyable = 1081;
constexpr int VR_Gib_TurnedByThrower = 1082;
constexpr int VR_Gib_HardThrow = 1083;
constexpr int VR_Gib_BurstSpeed = 1084;
constexpr int VR_Gib_Impact = 1085;
constexpr int VR_Prop_Kind = 1086;
constexpr int VR_Prop_KindName = 1087;
constexpr int VR_Prop_Full = 1088;
constexpr int VR_Prop_BreakSpeed = 1089;
constexpr int VR_Prop_HandWearFrom = 1090;
constexpr int VR_Prop_WearFrom = 1091;
constexpr int VR_Prop_Wear = 1092;
constexpr int VR_Prop_Impact = 1093;
constexpr int VR_Prop_BlowDamage = 1094;
constexpr int VR_Prop_HeldSmash = 1095;
constexpr int VR_Gib_HandImpact = 1096;
constexpr int VR_Gib_Think2 = 1097;
constexpr int VR_Gib_Released = 1098;
constexpr int VR_Gib_Damage = 1099;
constexpr int VR_Gib_Die = 1100;
constexpr int VR_Head_StopFlies = 1101;
constexpr int VR_Head_RemoveSilenced = 1102;
constexpr int VR_BloodMist = 1103;
constexpr int VR_Gib_Middle = 1104;
constexpr int VR_Gib_Burst = 1105;
constexpr int VR_Dummy_Clean = 1106;
constexpr int VR_Gore_Bleeds = 1107;
constexpr int VR_Gore_Hit = 1108;
constexpr int VR_Gore_Burst = 1109;
constexpr int VR_Gore_Gibbed = 1110;
constexpr int VR_Gore_Killed = 1111;
constexpr int VR_Gore_Fling = 1112;
constexpr int VR_Gore_Stick = 1113;
constexpr int VR_Gore_Handover = 1114;
constexpr int VR_Gib_FlingThink2 = 1115;
constexpr int VR_Gore_WatchFling = 1116;
constexpr int VR_Gib_StuckThink2 = 1117;
constexpr int VR_Gib_StrikeDamage = 1118;
constexpr int VR_Gib_Blow = 1119;
constexpr int VR_Gib_Struck = 1120;
constexpr int VR_Slab = 1121;
constexpr int VR_SegmentBox = 1122;
constexpr int VR_Gib_HeldByOther = 1123;
constexpr int VR_Gib_OnLine = 1124;
constexpr int VR_Gib_KnockOut = 1125;
constexpr int VR_Gib_TraceHeld = 1126;
constexpr int VR_Gib_HeldFrameHand = 1127;
constexpr int VR_Gib_HeldFrame = 1128;
constexpr int VR_Carry_Setup = 1129;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_carry.qc:77
void VR_Skewer_Link (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Link, 1);
	// if(!vr_skewer_listgen)
	if (!QI(G->vr_skewer_listgen))
	{
		// vr_skewer_listgen = 1;
		G->vr_skewer_listgen = 1.0f;
	}
	// if(g.vr_skewer_listed == vr_skewer_listgen)
	if (E(g_)->vr_skewer_listed == G->vr_skewer_listgen)
	{
		// return;
		return;
	}
	// g.vr_skewer_listed = vr_skewer_listgen;
	Ent (g_).set (&qfields::vr_skewer_listed, G->vr_skewer_listgen);
	// g.vr_skewer_chain = vr_skewer_head;
	Ent (g_).set (&qfields::vr_skewer_chain, G->vr_skewer_head);
	// vr_skewer_head = g;
	G->vr_skewer_head = Ent (g_);
	// };
}

// vr_carry.qc:92
void VR_Skewer_ListRebuild ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListRebuild, 5);
	float t0, t1;
	int e;
	// vr_skewer_listgen = vr_skewer_listgen + 1;
	G->vr_skewer_listgen = G->vr_skewer_listgen + 1.0f;
	// vr_skewer_head = world;
	G->vr_skewer_head = G->world;
	// vr_skewer_rebuilds = vr_skewer_rebuilds + 1;
	G->vr_skewer_rebuilds = G->vr_skewer_rebuilds + 1.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_gib && e.vr_skewer_p != world && e.modelindex)
		t0 = E(e)->vr_gib;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->vr_skewer_p != G->world;
		}
		t0 = t0 && t1;
		if (t0 && E(e)->modelindex)
		{
			// VR_Skewer_Link(e);
			qc::VR_Skewer_Link(e);
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// };
}

// vr_carry.qc:110
int VR_Skewer_ListFrom (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListFrom, 1);
	float t1 = F(78431); // (read before written on a path: the VM's slot)
	float t0;
	int found, next;
	// entity found = world;
	found = G->world.ofs ();
	// while(e && found == world)
	for (;;)
	{
		frame.loop (3);
		if (!(QF(e) && (found == G->world.ofs ()))) break;
		// if(e.vr_skewer_listed != vr_skewer_listgen || e.vr_skewer_seen == vr_skewer_walk)
		t0 = E(e)->vr_skewer_listed != G->vr_skewer_listgen;
		if (!QI(t0))
		{
			t1 = E(e)->vr_skewer_seen == G->vr_skewer_walk;
		}
		if (t0 || t1)
		{
			// dprint("skewer: the list broken (a gib removed and its edict used again): made again\n");
			QBUILTIN(qb::dprint, QSTR(54199, "skewer: the list broken (a gib removed and its edict used ag..."));
			// VR_Skewer_ListRebuild();
			qc::VR_Skewer_ListRebuild();
			// vr_skewer_walk = vr_skewer_walk + 1;
			G->vr_skewer_walk = G->vr_skewer_walk + 1.0f;
			// vr_skewer_walked = 0;
			G->vr_skewer_walked = 0.0f;
			// vr_skewer_prev = world;
			G->vr_skewer_prev = G->world;
			// e = vr_skewer_head;
			e = G->vr_skewer_head.ofs ();
			// else
			continue;
		}
		// e.vr_skewer_seen = vr_skewer_walk;
		Ent (e).set (&qfields::vr_skewer_seen, G->vr_skewer_walk);
		// entity next = e.vr_skewer_chain;
		next = E(e)->vr_skewer_chain.ofs ();
		// if(!e.modelindex || !e.vr_gib || e.vr_skewer_p == world)
		t0 = !E(e)->modelindex;
		if (!QI(t0))
		{
			t1 = !E(e)->vr_gib;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			t1 = E(e)->vr_skewer_p == G->world;
		}
		if (t0 || t1)
		{
			// if(vr_skewer_prev == world) { vr_skewer_head = next; } else { vr_skewer_prev.vr_skewer_chain = next; }
			if (G->vr_skewer_prev == G->world)
			{
				G->vr_skewer_head = Ent (next);
			}
			else
			{
				Ent (G->vr_skewer_prev).set (&qfields::vr_skewer_chain, Ent (next));
				// e.vr_skewer_listed = 0;
			}
			Ent (e).set (&qfields::vr_skewer_listed, 0.0f);
			// e = next;
			e = next;
			// else
			continue;
		}
		// vr_skewer_walked = vr_skewer_walked + 1;
		G->vr_skewer_walked = G->vr_skewer_walked + 1.0f;
		// found = e;
		found = e;
	}
	// }
	// return found;
	return found;
}

// vr_carry.qc:144
int VR_Skewer_ListFirst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListFirst, 5);
	// vr_skewer_walk = vr_skewer_walk + 1;
	G->vr_skewer_walk = G->vr_skewer_walk + 1.0f;
	// vr_skewer_walked = 0;
	G->vr_skewer_walked = 0.0f;
	// vr_skewer_prev = world;
	G->vr_skewer_prev = G->world;
	// return VR_Skewer_ListFrom(vr_skewer_head);
	I(OFS_PARM0) = G->vr_skewer_head.ofs ();
	QCPP_CALL(104457, 1, qct::VR_Skewer_ListFrom);
	return I(OFS_RETURN);
}

// vr_carry.qc:152
int VR_Skewer_ListNext (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListNext, 3);
	// vr_skewer_prev = e;
	G->vr_skewer_prev = Ent (e);
	// return VR_Skewer_ListFrom(e.vr_skewer_chain);
	return qc::VR_Skewer_ListFrom(QI(E(e)->vr_skewer_chain.bits ()));
}

// vr_carry.qc:159
void VR_Skewer_Gone (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Gone, 4);
	// if(g.vr_skewer_w.classname == "thrown_weapon")
	if (QCPP_SEQ(E(E(g_)->vr_skewer_w)->classname, QSTR(53762, "thrown_weapon")))
	{
		// g.vr_skewer_w.vr_skewer_gen = g.vr_skewer_w.vr_skewer_gen + 1;
		Ent (E(g_)->vr_skewer_w).set (&qfields::vr_skewer_gen, E(E(g_)->vr_skewer_w)->vr_skewer_gen + 1.0f);
	}
	// g.vr_skewer_w = world;
	Ent (g_).set (&qfields::vr_skewer_w, G->world);
	// g.vr_skewer_p = world;
	Ent (g_).set (&qfields::vr_skewer_p, G->world);
	// };
}

// vr_carry.qc:170
void VR_Skewer_Frame ()
{
	const FnFrame frame (fnum::VR_Skewer_Frame, 11);
	const Ent self = game::self ();
	// self.vr_skewer_load_off = self.vr_skewer_sum_off;
	self.set (&qfields::vr_skewer_load_off, self->vr_skewer_sum_off);
	// self.vr_skewer_load_main = self.vr_skewer_sum_main;
	self.set (&qfields::vr_skewer_load_main, self->vr_skewer_sum_main);
	// self.vr_skewer_sum_off = '0 0 0';
	self.set (&qfields::vr_skewer_sum_off, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.vr_skewer_sum_main = '0 0 0';
	self.set (&qfields::vr_skewer_sum_main, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
}

// vr_carry.qc:192
int VR_Carry_Held (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Held, 2);
	int ternary;
	// return VR_Hand_Thing(xPlayer, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->offhand_held.ofs ();
		return ternary;
	}
	ternary = E(xPlayer)->mainhand_held.ofs ();
	return ternary;
}

// vr_carry.qc:206
float VR_Hand_KindOf (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_KindOf, 2);
	bool t0;
	// if(t == world)                return VR_HOLD_NONE;
	if (t == G->world.ofs ())
	{
		return 0.0f;
	}
	// if(isragdoll(t))              return VR_HOLD_RAGDOLL;
	t0 = QBUILTINF(qb::isragdoll, t) != 0.0f;
	if (t0)
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(VR_WallTorch_IsTorch(t))   return VR_HOLD_TORCH;
	t0 = qc::VR_WallTorch_IsTorch(t) != 0.0f;
	if (t0)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(VR_Reload_IsRound(t))      return VR_HOLD_ROUND;
	t0 = qc::VR_Reload_IsRound(t) != 0.0f;
	if (t0)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(VR_Grenade_Is(t))          return VR_HOLD_GRENADE;
	t0 = qc::VR_Grenade_Is(t) != 0.0f;
	if (t0)
	{
		return G->AID_LAVA_NAILS_;
	}
	// return VR_HOLD_PROP;
	return G->TRUE_;
}

// vr_carry.qc:216
void VR_Hand_Set (int xPlayer, float xHand, int xThing, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Set, 2);
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// xPlayer.offhand_held = xThing;
		Ent (xPlayer).set (&qfields::offhand_held, Ent (xThing));
		// xPlayer.vr_hold_kind_off = xKind;
		Ent (xPlayer).set (&qfields::vr_hold_kind_off, xKind);
		// };
		return;
	}
	// xPlayer.mainhand_held = xThing;
	Ent (xPlayer).set (&qfields::mainhand_held, Ent (xThing));
	// xPlayer.vr_hold_kind_main = xKind;
	Ent (xPlayer).set (&qfields::vr_hold_kind_main, xKind);
	// };
}

// vr_carry.qc:231
void VR_Hand_Take (int xPlayer, float xHand, int xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Take, 2);
	float kind, was, ternary;
	int ternary_77505, ternary_77506, ternary_77507;
	bool t0, t1;
	// float kind = VR_Hand_KindOf(xThing);
	kind = qc::VR_Hand_KindOf(xThing);
	// float was = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(xPlayer)->vr_hold_kind_main;
	}
	was = ternary;
	// if(xThing != world && VR_Hand_IsBusyKind(was) && was != VR_HOLD_FOE)
	t0 = (xThing != G->world.ofs ()) && (was >= G->QVR_HS_RIGHT_HIP_HOLSTER_);
	t1 = was != G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (t0 && t1)
	{
		// bprint(sprintf("handslot: clash: %s hand takes %s over busy kind %g\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == G->cVR_OffHand)
		{
			ternary_77505 = QSTR(53501, "off");
		}
		else
		{
			ternary_77505 = QSTR(53500, "main");
			// xThing.classname, was));
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54200, "handslot: clash: %s hand takes %s over busy kind %g\n"), ternary_77505, E(xThing)->classname.bits (), was));
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2 && VR_Hand_Thing(xPlayer, xHand) != xThing)
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		if (xHand == G->cVR_OffHand)
		{
			ternary_77506 = E(xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77506 = E(xPlayer)->mainhand_held.ofs ();
		}
		t1 = ternary_77506 != xThing;
	}
	if (t0 && t1)
	{
		// bprint(sprintf("handslot: %s hand takes %s (kind %g)\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == G->cVR_OffHand)
		{
			ternary_77507 = QSTR(53501, "off");
		}
		else
		{
			ternary_77507 = QSTR(53500, "main");
			// xThing.classname, kind));
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54201, "handslot: %s hand takes %s (kind %g)\n"), ternary_77507, E(xThing)->classname.bits (), kind));
	}
	// VR_Hand_Set(xPlayer, xHand, xThing, kind);
	qc::VR_Hand_Set(xPlayer, xHand, xThing, kind);
	// };
}

// vr_carry.qc:252
void VR_Hand_Release (int xPlayer, float xHand, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Release, 2);
	float t1 = F(78431); // (read before written on a path: the VM's slot)
	float ternary_77503;
	int ternary, ternary_77504, ternary_77505, ternary_77506;
	bool t0;
	// if(VR_Hand_Thing(xPlayer, xHand) == world && VR_Hand_IsBusyKind(VR_Hand_Kind(xPlayer, xHand)))
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->offhand_held.ofs ();
	}
	else
	{
		ternary = E(xPlayer)->mainhand_held.ofs ();
	}
	t0 = ternary == G->world.ofs ();
	if (t0)
	{
		// // vr_carry.qc -- carrying and nudging physics items (ammo and health boxes, backpacks, gibs) with
		if (xHand == G->cVR_OffHand)
		{
			ternary_77503 = E(xPlayer)->vr_hold_kind_off;
		}
		else
		{
			ternary_77503 = E(xPlayer)->vr_hold_kind_main;
			// if(VR_Hand_Thing(xPlayer, xHand) == world && VR_Hand_IsBusyKind(VR_Hand_Kind(xPlayer, xHand)))
		}
		t1 = ternary_77503 >= G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2 &&VR_Hand_Thing(xPlayer, xHand) != world)
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		if (xHand == G->cVR_OffHand)
		{
			ternary_77504 = E(xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77504 = E(xPlayer)->mainhand_held.ofs ();
		}
		t1 = ternary_77504 != G->world.ofs ();
	}
	if (t0 && t1)
	{
		// bprint(sprintf("handslot: %s hand lets go of %s (%s)\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == G->cVR_OffHand)
		{
			ternary_77505 = QSTR(53501, "off");
		}
		else
		{
			ternary_77505 = QSTR(53500, "main");
			// VR_Hand_Thing(xPlayer, xHand).classname, xWhy));
		}
		if (xHand == G->cVR_OffHand)
		{
			ternary_77506 = E(xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77506 = E(xPlayer)->mainhand_held.ofs ();
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54202, "handslot: %s hand lets go of %s (%s)\n"), ternary_77505, E(ternary_77506)->classname.bits (), xWhy));
	}
	// VR_Hand_Set(xPlayer, xHand, world, VR_HOLD_NONE);
	qc::VR_Hand_Set(xPlayer, xHand, G->world.ofs (), G->cVR_OffHand);
	// };
}

// vr_carry.qc:266
void VR_Hand_SetBusyEnt (int xPlayer, float xHand, int xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_SetBusyEnt, 2);
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// xPlayer.vr_hold_ent_off = xEnt;
		Ent (xPlayer).set (&qfields::vr_hold_ent_off, Ent (xEnt));
		// };
		return;
	}
	// xPlayer.vr_hold_ent_main = xEnt;
	Ent (xPlayer).set (&qfields::vr_hold_ent_main, Ent (xEnt));
	// };
}

// vr_carry.qc:280
void VR_Hand_Busy (int xPlayer, float xHand, float xKind, int xEnt, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Busy, 2);
	float t1 = F(78431); // (read before written on a path: the VM's slot)
	float was, ternary;
	int ternary_77506, ternary_77507, ternary_77508, ternary_77509, ternary_77510;
	bool t0;
	// float was = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(xPlayer)->vr_hold_kind_main;
	}
	was = ternary;
	// if(was == xKind && VR_Hand_BusyEnt(xPlayer, xHand) == xEnt)
	t0 = was == xKind;
	if (t0)
	{
		if (xHand == G->cVR_OffHand)
		{
			ternary_77506 = E(xPlayer)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77506 = E(xPlayer)->vr_hold_ent_main.ofs ();
		}
		t1 = ternary_77506 == xEnt;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// if(VR_Hand_Thing(xPlayer, xHand) != world || (VR_Hand_IsBusyKind(was) && was != xKind))
	if (xHand == G->cVR_OffHand)
	{
		ternary_77507 = E(xPlayer)->offhand_held.ofs ();
	}
	else
	{
		ternary_77507 = E(xPlayer)->mainhand_held.ofs ();
	}
	if (ternary_77507 != G->world.ofs () || ((was >= G->QVR_HS_RIGHT_HIP_HOLSTER_) && (was != xKind)))
	{
		// bprint(sprintf("handslot: clash: %s hand busy (kind %g, %s) while kind %g\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == G->cVR_OffHand)
		{
			ternary_77508 = QSTR(53501, "off");
		}
		else
		{
			ternary_77508 = QSTR(53500, "main");
			// xKind, xWhy, was));
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54203, "handslot: clash: %s hand busy (kind %g, %s) while kind %g\n"), ternary_77508, xKind, xWhy, was));
		// if(VR_Hand_Thing(xPlayer, xHand) != world)
		if (xHand == G->cVR_OffHand)
		{
			ternary_77509 = E(xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77509 = E(xPlayer)->mainhand_held.ofs ();
		}
		if (ternary_77509 != G->world.ofs ())
		{
			// return;
			return;
		}
		// if(cvar_hget(cvarh_vr_debug_carry) >= 2)
	}
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		// bprint(sprintf("handslot: %s hand busy (kind %g, %s)\n", xHand == cVR_OffHand ? "off" : "main", xKind, xWhy));
		if (xHand == G->cVR_OffHand)
		{
			ternary_77510 = QSTR(53501, "off");
		}
		else
		{
			ternary_77510 = QSTR(53500, "main");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54204, "handslot: %s hand busy (kind %g, %s)\n"), ternary_77510, xKind, xWhy));
	}
	// VR_Hand_Set(xPlayer, xHand, world, xKind);
	qc::VR_Hand_Set(xPlayer, xHand, G->world.ofs (), xKind);
	// VR_Hand_SetBusyEnt(xPlayer, xHand, xEnt);
	qc::VR_Hand_SetBusyEnt(xPlayer, xHand, xEnt);
	// };
}

// vr_carry.qc:305
void VR_Hand_Unbusy (int xPlayer, float xHand, float xKind, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Unbusy, 2);
	float t1 = F(78431); // (read before written on a path: the VM's slot)
	float ternary;
	int ternary_77504, ternary_77505;
	bool t0;
	// if(VR_Hand_Kind(xPlayer, xHand) != xKind || VR_Hand_Thing(xPlayer, xHand) != world)
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(xPlayer)->vr_hold_kind_main;
	}
	t0 = ternary != xKind;
	if (!t0)
	{
		if (xHand == G->cVR_OffHand)
		{
			ternary_77504 = E(xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77504 = E(xPlayer)->mainhand_held.ofs ();
		}
		t1 = ternary_77504 != G->world.ofs ();
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2)
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		// bprint(sprintf("handslot: %s hand free (kind %g, %s)\n", xHand == cVR_OffHand ? "off" : "main", xKind, xWhy));
		if (xHand == G->cVR_OffHand)
		{
			ternary_77505 = QSTR(53501, "off");
		}
		else
		{
			ternary_77505 = QSTR(53500, "main");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54205, "handslot: %s hand free (kind %g, %s)\n"), ternary_77505, xKind, xWhy));
	}
	// VR_Hand_Set(xPlayer, xHand, world, VR_HOLD_NONE);
	qc::VR_Hand_Set(xPlayer, xHand, G->world.ofs (), G->cVR_OffHand);
	// VR_Hand_SetBusyEnt(xPlayer, xHand, world);
	qc::VR_Hand_SetBusyEnt(xPlayer, xHand, G->world.ofs ());
	// };
}

// vr_carry.qc:322
void VR_Hand_DeriveHand (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_DeriveHand, 3);
	float t3 = F(78454); // (read before written on a path: the VM's slot)
	float foe, ternary, lamp, ternary_77504, k, ternary_77506, want, ternary_77509, ternary_77510, t2;
	int ternary_77507;
	// float foe = (xPlayer.vr_foegrab_hands & (xHand == cVR_MainHand ? 2 : 1)) != 0;
	t2 = E(xPlayer)->vr_foegrab_hands;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	foe = (float)((int)t2 & (int)ternary) != 0.0f;
	// float lamp = VRHasBit(xPlayer.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_BUSY : QVR_VRBITS0_OFFHAND_BUSY);
	if (xHand == G->TRUE_)
	{
		ternary_77504 = G->QVR_VRBITS0_MAINHAND_BUSY_;
	}
	else
	{
		ternary_77504 = G->SPAWNFLAG_SF_AI_BBOX_CHECK_;
	}
	lamp = !(!(float)((int)E(xPlayer)->vrbits0 & (int)ternary_77504));
	// float k = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary_77506 = E(xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary_77506 = E(xPlayer)->vr_hold_kind_main;
	}
	k = ternary_77506;
	// if(foe && lamp)
	if (foe && lamp)
	{
		// bprint(sprintf("handslot: clash: %s hand holds an enemy and the flashlight\n", xHand == cVR_OffHand ? "off" : "main"));
		if (xHand == G->cVR_OffHand)
		{
			ternary_77507 = QSTR(53501, "off");
		}
		else
		{
			ternary_77507 = QSTR(53500, "main");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54206, "handslot: clash: %s hand holds an enemy and the flashlight\n"), ternary_77507));
	}
	// float want = foe ? VR_HOLD_FOE : lamp ? VR_HOLD_FLASHLIGHT : VR_HOLD_NONE;
	if (foe != 0.0f)
	{
		ternary_77509 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	else
	{
		if (lamp != 0.0f)
		{
			ternary_77510 = G->AID_PLASMA_;
		}
		else
		{
			ternary_77510 = G->cVR_OffHand;
		}
		ternary_77509 = ternary_77510;
	}
	want = ternary_77509;
	// if(want != VR_HOLD_NONE)
	if (want != G->cVR_OffHand)
	{
		// if(k != want && !(want == VR_HOLD_FOE && k == VR_HOLD_RAGDOLL))
		t2 = k != want;
		if (QI(t2))
		{
			t3 = !((want == G->QVR_HS_RIGHT_HIP_HOLSTER_) && (k == G->VR_ATT_DAGGER_));
		}
		if (!(t2 && t3)) goto s104847;
		// if(k == VR_HOLD_FOE || k == VR_HOLD_FLASHLIGHT)
		if ((k == G->QVR_HS_RIGHT_HIP_HOLSTER_) || (k == G->AID_PLASMA_))
		{
			// VR_Hand_Unbusy(xPlayer, xHand, k, "the engine"); // (the one engine kind for the other: no clash)
			qc::VR_Hand_Unbusy(xPlayer, xHand, k, QSTR(54207, "the engine"));
		}
		// VR_Hand_Busy(xPlayer, xHand, want, world, "the engine");
		qc::VR_Hand_Busy(xPlayer, xHand, want, G->world.ofs (), QSTR(54207, "the engine"));
		// };
		return;
	}
	// else if(k == VR_HOLD_FOE || k == VR_HOLD_FLASHLIGHT)
	if ((k == G->QVR_HS_RIGHT_HIP_HOLSTER_) || (k == G->AID_PLASMA_))
	{
		// VR_Hand_Unbusy(xPlayer, xHand, k, "the engine");
		qc::VR_Hand_Unbusy(xPlayer, xHand, k, QSTR(54207, "the engine"));
	}
	// };
s104847:
}

// vr_carry.qc:358
float VR_Hand_HeldOff (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_HeldOff, 2);
	float t5 = F(78458); // (read before written on a path: the VM's slot)
	float ternary, k, ternary_77503, t0;
	int t, ternary_77505, ternary_77506;
	// if(VRHasBit(p.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_CLIMBING : QVR_VRBITS0_OFFHAND_CLIMBING))
	if (xHand == G->TRUE_)
	{
		ternary = G->SPAWNFLAG_SF_SILENT_WAKEUP_;
	}
	else
	{
		ternary = G->FL_FORCEGRABBABLE_;
	}
	if (!((!(float)((int)E(p)->vrbits0 & (int)ternary)) != 0.0f))
	{
		// return TRUE; // drawn on its hold (vr_climb.cpp)
		return G->TRUE_;
	}
	// float k = VR_Hand_Kind(p, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary_77503 = E(p)->vr_hold_kind_off;
	}
	else
	{
		ternary_77503 = E(p)->vr_hold_kind_main;
	}
	k = ternary_77503;
	// if(k == VR_HOLD_FOE || k == VR_HOLD_RAGDOLL || k == VR_HOLD_TUG || k == VR_HOLD_SSGGRIP || k == VR_HOLD_EMBED || k == VR_HOLD_DRAG)
	t0 = (k == G->QVR_HS_RIGHT_HIP_HOLSTER_) || (k == G->VR_ATT_DAGGER_);
	t0 = t0 || (k == G->MOVETYPE_BOUNCE_);
	t0 = t0 || (k == G->FL_CLIENT_);
	t0 = t0 || (k == G->IID_WETSUIT_);
	if (t0 || (k == G->IID_EMPATHY_SHIELDS_))
	{
		// return TRUE; // drawn on the spot it holds (vr_foegrab.cpp, the limb or the dragged prop: vr_view_hands.cpp limbDrawnHand), on the gun, on the blade
		return G->TRUE_;
	}
	// entity t = VR_Hand_Thing(p, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary_77505 = E(p)->offhand_held.ofs ();
	}
	else
	{
		ternary_77505 = E(p)->mainhand_held.ofs ();
	}
	t = ternary_77505;
	// return t != world && t == VR_Hand_Thing(p, VRGetOtherHand(xHand)); // drawn on its grip on it (vr_held.cpp drawnHand)
	t0 = t != G->world.ofs ();
	if (QI(t0))
	{
		if (((G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand)) == G->cVR_OffHand)
		{
			ternary_77506 = E(p)->offhand_held.ofs ();
		}
		else
		{
			ternary_77506 = E(p)->mainhand_held.ofs ();
		}
		t5 = t == ternary_77506;
	}
	return t0 && t5;
}

// vr_carry.qc:376
void VR_Hand_Derive (int xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Derive, 3);
	float heldOff, ternary, ternary_77502, t0;
	// VR_Hand_DeriveHand(xPlayer, cVR_OffHand);
	qc::VR_Hand_DeriveHand(xPlayer, G->cVR_OffHand);
	// VR_Hand_DeriveHand(xPlayer, cVR_MainHand);
	qc::VR_Hand_DeriveHand(xPlayer, G->TRUE_);
	// VR_Embed_Derive(xPlayer);
	qc::VR_Embed_Derive(xPlayer);
	// VR_PropFire_HudFrame(xPlayer); // (after the blades: the props the hands drive, the HUD's readouts on them)
	qc::VR_PropFire_HudFrame(xPlayer);
	// float heldOff = (VR_Hand_HeldOff(xPlayer, cVR_OffHand) ? 1 : 0) + (VR_Hand_HeldOff(xPlayer, cVR_MainHand) ? 2 : 0);
	t0 = qc::VR_Hand_HeldOff(xPlayer, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	t0 = qc::VR_Hand_HeldOff(xPlayer, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		ternary_77502 = 2.0f;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	heldOff = ternary + ternary_77502;
	// if(heldOff != xPlayer.vr_hand_heldoff)
	if (heldOff != E(xPlayer)->vr_hand_heldoff)
	{
		// xPlayer.vr_hold_kind_off, xPlayer.vr_hold_kind_main));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54208, "handslot: held off %g (1 the off hand, 2 the main): kinds %g..."), heldOff, E(xPlayer)->vr_hold_kind_off, E(xPlayer)->vr_hold_kind_main));
	}
	// xPlayer.vr_hand_heldoff = heldOff;
	Ent (xPlayer).set (&qfields::vr_hand_heldoff, heldOff);
	// };
}

// vr_carry.qc:398
float VR_Hand_BusyHolds (int xPlayer, float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_BusyHolds, 2);
	float t0;
	int e, ternary;
	// entity e = VR_Hand_BusyEnt(xPlayer, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->vr_hold_ent_off.ofs ();
	}
	else
	{
		ternary = E(xPlayer)->vr_hold_ent_main.ofs ();
	}
	e = ternary;
	// if(xKind == VR_HOLD_TUG)
	if (xKind == G->MOVETYPE_BOUNCE_)
	{
		// return VR_AxeStick_TuggedBy(e, xPlayer, xHand);
		return qc::VR_AxeStick_TuggedBy(e, xPlayer, xHand);
	}
	// if(xKind == VR_HOLD_EMBED)
	if (xKind == G->IID_WETSUIT_)
	{
		// return VR_Embed_HeldBy(e, xPlayer, xHand);
		return qc::VR_Embed_HeldBy(e, xPlayer, xHand);
	}
	// if(xKind == VR_HOLD_DRAG)
	if (xKind == G->IID_EMPATHY_SHIELDS_)
	{
		// return VR_FlatGrab_DragHeldBy(e, xPlayer, xHand);
		return qc::VR_FlatGrab_DragHeldBy(e, xPlayer, xHand);
	}
	// if(xKind == VR_HOLD_SSGGRIP)
	if (xKind == G->FL_CLIENT_)
	{
		// return xPlayer.health > 0 && VR_Reload_SsgBreaks(xPlayer, VRGetOtherHand(xHand));
		t0 = E(xPlayer)->health > 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Reload_SsgBreaks(xPlayer, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
		}
		return t0 && F(OFS_RETURN);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_carry.qc:421
void VR_Hand_ReleaseThing (int xPlayer, int xThing, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_ReleaseThing, 3);
	// if(xPlayer.mainhand_held == xThing)
	if (E(xPlayer)->mainhand_held.ofs () == xThing)
	{
		// VR_Hand_Release(xPlayer, cVR_MainHand, xWhy);
		qc::VR_Hand_Release(xPlayer, G->TRUE_, xWhy);
	}
	// if(xPlayer.offhand_held == xThing)
	if (E(xPlayer)->offhand_held.ofs () == xThing)
	{
		// VR_Hand_Release(xPlayer, cVR_OffHand, xWhy);
		qc::VR_Hand_Release(xPlayer, G->cVR_OffHand, xWhy);
	}
	// };
}

// vr_carry.qc:436
void VR_Hand_RekindHand (int xPlayer, float xHand, int xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_RekindHand, 2);
	float t1 = F(78460); // (read before written on a path: the VM's slot)
	float want, ternary_77504, ternary_77506;
	int ternary, ternary_77505;
	bool t0;
	// float want = VR_Hand_KindOf(xThing);
	want = qc::VR_Hand_KindOf(xThing);
	// if(VR_Hand_Thing(xPlayer, xHand) != xThing || VR_Hand_Kind(xPlayer, xHand) == want)
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->offhand_held.ofs ();
	}
	else
	{
		ternary = E(xPlayer)->mainhand_held.ofs ();
	}
	t0 = ternary != xThing;
	if (!t0)
	{
		if (xHand == G->cVR_OffHand)
		{
			ternary_77504 = E(xPlayer)->vr_hold_kind_off;
		}
		else
		{
			ternary_77504 = E(xPlayer)->vr_hold_kind_main;
		}
		t1 = ternary_77504 == want;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2)
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		// bprint(sprintf("handslot: %s hand's %s now kind %g (was %g)\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == G->cVR_OffHand)
		{
			ternary_77505 = QSTR(53501, "off");
		}
		else
		{
			ternary_77505 = QSTR(53500, "main");
			// xThing.classname, want, VR_Hand_Kind(xPlayer, xHand)));
		}
		if (xHand == G->cVR_OffHand)
		{
			ternary_77506 = E(xPlayer)->vr_hold_kind_off;
		}
		else
		{
			ternary_77506 = E(xPlayer)->vr_hold_kind_main;
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54209, "handslot: %s hand's %s now kind %g (was %g)\n"), ternary_77505, E(xThing)->classname.bits (), want, ternary_77506));
	}
	// VR_Hand_Take(xPlayer, xHand, xThing);
	qc::VR_Hand_Take(xPlayer, xHand, xThing);
	// };
}

// vr_carry.qc:451
void VR_Hand_Rekind (int xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Rekind, 3);
	int p;
	// entity p = xThing.carry_player;
	p = E(xThing)->carry_player.ofs ();
	// if(p != world)
	if (p != G->world.ofs ())
	{
		// VR_Hand_RekindHand(p, cVR_OffHand, xThing);
		qc::VR_Hand_RekindHand(p, G->cVR_OffHand, xThing);
		// VR_Hand_RekindHand(p, cVR_MainHand, xThing);
		qc::VR_Hand_RekindHand(p, G->TRUE_, xThing);
	}
	// };
}

// vr_carry.qc:463
void VR_Hand_Check (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Check, 2);
	float want, k, ternary_77505, ternary_77508, t0;
	int t, ternary, ternary_77506, ternary_77507;
	// entity t = VR_Hand_Thing(xPlayer, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->offhand_held.ofs ();
	}
	else
	{
		ternary = E(xPlayer)->mainhand_held.ofs ();
	}
	t = ternary;
	// float want = VR_Hand_KindOf(t);
	want = qc::VR_Hand_KindOf(t);
	// float k = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary_77505 = E(xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary_77505 = E(xPlayer)->vr_hold_kind_main;
	}
	k = ternary_77505;
	// if(t == world && VR_Hand_IsBusyKind(k))
	if ((t == G->world.ofs ()) && (k >= G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// if(!VR_Hand_BusyHolds(xPlayer, xHand, k))
		t0 = qc::VR_Hand_BusyHolds(xPlayer, xHand, k);
		if (!QI(t0))
		{
			// bprint(sprintf("handslot: stale: %s hand busy (kind %g) no longer\n", xHand == cVR_OffHand ? "off" : "main", k));
			if (xHand == G->cVR_OffHand)
			{
				ternary_77506 = QSTR(53501, "off");
			}
			else
			{
				ternary_77506 = QSTR(53500, "main");
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54210, "handslot: stale: %s hand busy (kind %g) no longer\n"), ternary_77506, k));
			// VR_Hand_Unbusy(xPlayer, xHand, k, "stale");
			qc::VR_Hand_Unbusy(xPlayer, xHand, k, QSTR(54211, "stale"));
		}
		// return;
		return;
	}
	// if(k != want)
	if (k != want)
	{
		// bprint(sprintf("handslot: mismatch: %s hand holds %s, kind %g, its kind %g\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == G->cVR_OffHand)
		{
			ternary_77507 = QSTR(53501, "off");
		}
		else
		{
			ternary_77507 = QSTR(53500, "main");
			// t.classname, VR_Hand_Kind(xPlayer, xHand), want));
		}
		if (xHand == G->cVR_OffHand)
		{
			ternary_77508 = E(xPlayer)->vr_hold_kind_off;
		}
		else
		{
			ternary_77508 = E(xPlayer)->vr_hold_kind_main;
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54212, "handslot: mismatch: %s hand holds %s, kind %g, its kind %g\n"), ternary_77507, E(t)->classname.bits (), ternary_77508, want));
		// VR_Hand_Set(xPlayer, xHand, t, want);
		qc::VR_Hand_Set(xPlayer, xHand, t, want);
	}
	// };
}

// vr_carry.qc:485
void VR_Hand_Frame (int xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Frame, 3);
	// VR_Hand_Check(xPlayer, cVR_OffHand);
	qc::VR_Hand_Check(xPlayer, G->cVR_OffHand);
	// VR_Hand_Check(xPlayer, cVR_MainHand);
	qc::VR_Hand_Check(xPlayer, G->TRUE_);
	// };
}

// vr_carry.qc:491
float VR_Carry_IsHolding (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_IsHolding, 3);
	// return VR_Carry_Held(xPlayer, xHand) != world;
	I(OFS_RETURN) = qc::VR_Carry_Held(xPlayer, xHand);
	return I(OFS_RETURN) != G->world.ofs ();
}

// vr_carry.qc:497
void VR_Carry_Loose (int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Loose, 3);
	float ternary, ternary_77501;
	int t0;
	// if(xBox.carry_player != world)
	if (E(xBox)->carry_player != G->world)
	{
		// xBox.carry_letgo = xBox.carry_player;
		Ent (xBox).set (&qfields::carry_letgo, E(xBox)->carry_player);
		// xBox.carry_letgo_time = time;
		Ent (xBox).set (&qfields::carry_letgo_time, G->time);
	}
	// xBox.carry_player = world;
	Ent (xBox).set (&qfields::carry_player, G->world);
	// xBox.carry_2h = FALSE;
	Ent (xBox).set (&qfields::carry_2h, 0.0f);
	// xBox.movetype = MOVETYPE_TOSS;
	Ent (xBox).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// xBox.solid = xBox.carry_solid ? xBox.carry_solid : SOLID_NOT_BUT_TOUCHABLE;
	if (E(xBox)->carry_solid != 0.0f)
	{
		ternary = E(xBox)->carry_solid;
	}
	else
	{
		ternary = G->AID_LAVA_NAILS_;
	}
	Ent (xBox).set (&qfields::solid, ternary);
	// xBox.vr_rigid = xBox.carry_rigid ? xBox.carry_rigid : 1;
	if (E(xBox)->carry_rigid != 0.0f)
	{
		ternary_77501 = E(xBox)->carry_rigid;
	}
	else
	{
		ternary_77501 = 1.0f;
	}
	Ent (xBox).set (&qfields::vr_rigid, ternary_77501);
	// xBox.flags = xBox.flags - (xBox.flags & FL_ONGROUND);
	t0 = QI(E(xBox)->flags - (float)((int)E(xBox)->flags & (int)G->FL_ONGROUND_));
	Ent (xBox).set (&qfields::flags, QF(t0));
	// if(xBox.carry_rigid == 2)
	if (E(xBox)->carry_rigid == 2.0f)
	{
		// xBox.owner = world;
		Ent (xBox).set (&qfields::owner, G->world);
	}
	// setorigin(xBox, xBox.origin);
	QBUILTIN(qb::setorigin, xBox, E(xBox)->origin);
	// };
}

// vr_carry.qc:520
void VR_Carry_Forget (int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Forget, 3);
	int p;
	// entity p = xBox.carry_player;
	p = E(xBox)->carry_player.ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// VR_Hand_ReleaseThing(p, xBox, "forget");
	qc::VR_Hand_ReleaseThing(p, xBox, QSTR(54213, "forget"));
	// xBox.carry_player = world;
	Ent (xBox).set (&qfields::carry_player, G->world);
	// xBox.carry_2h = FALSE;
	Ent (xBox).set (&qfields::carry_2h, 0.0f);
	// };
}

// vr_carry.qc:536
float VR_Carry_PunchMult (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_PunchMult, 3);
	float ternary;
	// return VR_Carry_Held(xPlayer, xHand) == world ? 1 : cvar_hget(cvarh_vr_carry_melee_mult);
	I(OFS_RETURN) = qc::VR_Carry_Held(xPlayer, xHand);
	if (I(OFS_RETURN) == G->world.ofs ())
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = qbi::cvar_hget(G->cvarh_vr_carry_melee_mult);
	return ternary;
}

// vr_carry.qc:548
float VR_Carry_BodyPushes (int xPlayer, float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_BodyPushes, 3);
	float t8, t9;
	// if(xBox.vr_rigid != 1 || !xPlayer.ishuman || !VRHandsTracked(xPlayer))
	if ((E(xBox)->vr_rigid != 1.0f || !E(xPlayer)->ishuman) || !(!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_))))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VRIsHandWeaponless(xPlayer, xHand))
	if ((((E(xPlayer)->weapon * (xHand != G->cVR_OffHand)) + (E(xPlayer)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f) != 0.0f)
	{
		// return cvar_hget(cvarh_vr_box3d_hand_props) && xBox.model != "progs/grenade.mdl" && xBox.model != "progs/mervup.mdl" &&
		t8 = qbi::cvar_hget(G->cvarh_vr_box3d_hand_props);
		t9 = t8 != 0.0f;
		if (QI(t9))
		{
			t9 = QCPP_SNE(E(xBox)->model, QSTR(54214, "progs/grenade.mdl"));
		}
		t8 = t8 && t9;
		if (QI(t8))
		{
			t9 = QCPP_SNE(E(xBox)->model, QSTR(54215, "progs/mervup.mdl"));
		}
		t8 = t8 && t9;
		if (QI(t8))
		{
			// xBox.model != "progs/proxbomb.mdl";
			t9 = QCPP_SNE(E(xBox)->model, QSTR(54216, "progs/proxbomb.mdl"));
		}
		return t8 && t9;
	}
	// return cvar_hget(cvarh_vr_box3d_weapon_push) != 0;
	t8 = qbi::cvar_hget(G->cvarh_vr_box3d_weapon_push) != 0.0f;
	return t8;
}

// vr_carry.qc:563
float VR_Carry_Hanging (int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Hanging, 5);
	float t0, t1;
	// return xBox.vr_pickup_obj && xBox.vr_wear_floats && xBox.movetype == MOVETYPE_NONE && !xBox.vr_rigid &&
	t0 = E(xBox)->vr_pickup_obj;
	t1 = E(xBox)->vr_wear_floats;
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(xBox)->movetype == G->cVR_OffHand;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(xBox)->vr_rigid;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// xBox.carry_player == world;
		t1 = E(xBox)->carry_player == G->world;
	}
	return t0 && t1;
}

// vr_carry.qc:574
float VR_Carry_FloatGrace (int xPlayer, float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FloatGrace, 2);
	float t4 = F(77519); // (read before written on a path: the VM's slot)
	float from, ternary, speed, t0;
	int ternary_77505;
	// if(!VR_Carry_Hanging(xBox) || !xPlayer.ishuman ||
	t0 = !qc::VR_Carry_Hanging(xBox) || !E(xPlayer)->ishuman;
	if (!QI(t0))
	{
		// !VRHandsTracked(xPlayer) || !VRIsHandEmpty(xPlayer, xHand))
		t4 = !(!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)));
	}
	if ((t0 || t4) || !qc::VRIsHandEmpty(xPlayer, xHand))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(xBox.carry_grace_player != xPlayer)
	if (E(xBox)->carry_grace_player.ofs () != xPlayer)
	{
		// xBox.carry_grace_player = xPlayer;
		Ent (xBox).set (&qfields::carry_grace_player, Ent (xPlayer));
		// xBox.carry_grace_from_off = 0;
		Ent (xBox).set (&qfields::carry_grace_from_off, 0.0f);
		// xBox.carry_grace_from_main = 0;
		Ent (xBox).set (&qfields::carry_grace_from_main, 0.0f);
	}
	// float from = xHand == cVR_OffHand ? xBox.carry_grace_from_off : xBox.carry_grace_from_main;
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xBox)->carry_grace_from_off;
	}
	else
	{
		ternary = E(xBox)->carry_grace_from_main;
	}
	from = ternary;
	// float speed = vlen(VRGetEntHandVel(xPlayer, xHand));
	speed = qbi::vlen((E(xPlayer)->handvel * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandvel * float(xHand == G->cVR_OffHand)));
	// if(!from)
	if (!QI(from))
	{
		// from = time;
		from = G->time;
		// if(xHand == cVR_OffHand)
		if (xHand == G->cVR_OffHand)
		{
			// xBox.carry_grace_from_off = from;
			Ent (xBox).set (&qfields::carry_grace_from_off, from);
			// else
			// xBox.carry_grace_from_main = from;
		}
		else
		{
			Ent (xBox).set (&qfields::carry_grace_from_main, from);
			// xHand == cVR_OffHand ? "off" : "main", speed));
		}
		if (xHand == G->cVR_OffHand)
		{
			ternary_77505 = QSTR(53501, "off");
		}
		else
		{
			ternary_77505 = QSTR(53500, "main");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54217, "floatgrab: %.2f s: %s reached by the %s hand at %.2f m/s\n"), G->time, E(xBox)->classname.bits (), ternary_77505, speed));
	}
	// if(speed > cvar_hget(cvarh_vr_pickup_float_grace_swat))
	t4 = speed > qbi::cvar_hget(G->cvarh_vr_pickup_float_grace_swat);
	if (QI(t4))
	{
		// return FALSE; // a swat
		return 0.0f;
	}
	// return time - from < cvar_hget(cvarh_vr_pickup_float_grace_time);
	t4 = G->time - from;
	t4 = t4 < qbi::cvar_hget(G->cvarh_vr_pickup_float_grace_time);
	return t4;
}

// vr_carry.qc:620
float VR_Carry_FloatGraceGrip (int xPlayer, float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FloatGraceGrip, 2);
	float from, ternary, pressed, t0, t4, t5;
	int t1 = I(77506); // (read before written on a path: the VM's slot)
	// if(!VR_Carry_Hanging(xBox) || xBox.carry_grace_player != xPlayer ||
	t0 = !qc::VR_Carry_Hanging(xBox);
	if (!QI(t0))
	{
		t1 = QI(E(xBox)->carry_grace_player.ofs () != xPlayer);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		// !VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand))
		t1 = QI(!(((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))));
	}
	if (t0 || QF(t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// float from = xHand == cVR_OffHand ? xBox.carry_grace_from_off : xBox.carry_grace_from_main;
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xBox)->carry_grace_from_off;
	}
	else
	{
		ternary = E(xBox)->carry_grace_from_main;
	}
	from = ternary;
	// if(!from)
	if (!QI(from))
	{
		// return FALSE;
		return 0.0f;
	}
	// float pressed = VR_HandGrabUtil_Impl_GetLastGrabTime(xPlayer, xHand);
	pressed = (E(xPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (E(xPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand));
	// if(!VR_HandGrabUtil_IsHandPrevGrabbing(xPlayer, xHand))
	t5 = (float)((int)E(xPlayer)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	if (!QI(((!(!t5)) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))) * (xHand == G->cVR_OffHand))))
	{
		// pressed = time; // pressed this frame (its time is recorded after the touches)
		pressed = G->time;
	}
	// return pressed >= from - VR_CARRY_GRIP_WINDOW && pressed <= from + cvar_hget(cvarh_vr_pickup_float_grace_time);
	t4 = pressed >= (from - G->VR_CARRY_GRIP_WINDOW_);
	if (QI(t4))
	{
		t5 = from + qbi::cvar_hget(G->cvarh_vr_pickup_float_grace_time);
		t5 = pressed <= t5;
	}
	return t4 && t5;
}

// vr_carry.qc:642
void VR_Carry_FloatGraceFrame (int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FloatGraceFrame, 3);
	float t1 = F(78482); // (read before written on a path: the VM's slot)
	float r, t0;
	int p;
	glm::vec3 v4, v7;
	// entity p = xBox.carry_grace_player;
	p = E(xBox)->carry_grace_player.ofs ();
	// if(p == world || (!xBox.carry_grace_from_off && !xBox.carry_grace_from_main))
	if (p == G->world.ofs () || (!E(xBox)->carry_grace_from_off && !E(xBox)->carry_grace_from_main))
	{
		// return;
		return;
	}
	// float r = max(vlen(xBox.mins), vlen(xBox.maxs)) + 8;
	t0 = qbi::vlen(E(xBox)->mins);
	r = qbi::max_(t0, qbi::vlen(E(xBox)->maxs)) + 8.0f;
	// if(xBox.carry_grace_from_off && vlen(VRGetEntHandPos(p, cVR_OffHand) - xBox.origin) > r)
	t0 = E(xBox)->carry_grace_from_off;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		v4 = (E(p)->handpos * 0.0f) + (E(p)->offhandpos * 1.0f);
		t1 = qbi::vlen(v4 - E(xBox)->origin) > r;
	}
	if (t0 && t1)
	{
		// xBox.carry_grace_from_off = 0;
		Ent (xBox).set (&qfields::carry_grace_from_off, 0.0f);
	}
	// if(xBox.carry_grace_from_main && vlen(VRGetEntHandPos(p, cVR_MainHand) - xBox.origin) > r)
	t0 = E(xBox)->carry_grace_from_main;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		v7 = (E(p)->handpos * 1.0f) + (E(p)->offhandpos * 0.0f);
		t1 = qbi::vlen(v7 - E(xBox)->origin) > r;
	}
	if (t0 && t1)
	{
		// xBox.carry_grace_from_main = 0;
		Ent (xBox).set (&qfields::carry_grace_from_main, 0.0f);
	}
	// };
}

// vr_carry.qc:662
void VR_Carry_Nudge (int xPlayer, float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Nudge, 3);
	float t17 = F(77562); // (read before written on a path: the VM's slot)
	float speed, pushMass, along, t0, t2, t3, t6, t14, t18;
	int t1 = I(77519); // (read before written on a path: the VM's slot)
	int ternary, ternary_77503, ternary_77504, pushSelf, ternary_77515, ternary_77516, oldSelf;
	glm::vec3 v, d, v6, v7, v15;
	// if(time < xBox.carry_nudgetime || xBox.carry_player != world)
	t0 = G->time < E(xBox)->carry_nudgetime;
	if (!QI(t0))
	{
		t1 = QI(E(xBox)->carry_player != G->world);
	}
	if (t0 || QF(t1))
	{
		// return;
		return;
	}
	// if(VR_Carry_FloatGrace(xPlayer, xHand, xBox))
	t0 = qc::VR_Carry_FloatGrace(xPlayer, xHand, xBox) != 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// if(VR_Throw_SparedBlows(xBox, xPlayer))
	t0 = qc::VR_Throw_SparedBlows(xBox, xPlayer) != 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// if(VR_SmallGib_BlowSpared(xBox))
	t0 = qc::VR_SmallGib_BlowSpared(xBox) != 0.0f;
	if (QI(t0))
	{
		// if(VR_SmallGib_BlowBursts(xBox))
		t0 = qc::VR_SmallGib_BlowBursts(xBox) != 0.0f;
		if (QI(t0))
		{
			// VR_Gib_Struck(xPlayer, xHand, xBox);
			qc::VR_Gib_Struck(xPlayer, xHand, xBox);
			// if(cvar_hget(cvarh_vr_smallgibs_trace))
			t0 = qbi::cvar_hget(G->cvarh_vr_smallgibs_trace) != 0.0f;
			if (QI(t0))
			{
				// xBox.vr_sgib_id, time - xBox.vr_sgib, xHand == cVR_MainHand ? "main" : "off",
				t0 = G->time - E(xBox)->vr_sgib;
				if (xHand == G->TRUE_)
				{
					ternary = QSTR(53500, "main");
				}
				else
				{
					ternary = QSTR(53501, "off");
					// vlen(VRGetEntHandVel(xPlayer, xHand)), xBox.vr_gib ? "not burst" : "burst"));
				}
				t3 = qbi::vlen((E(xPlayer)->handvel * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandvel * float(xHand == G->cVR_OffHand)));
				if (E(xBox)->vr_gib != 0.0f)
				{
					ternary_77503 = QSTR(54219, "not burst");
				}
				else
				{
					ternary_77503 = QSTR(54220, "burst");
				}
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54218, "sgibtrace: #%g %.3f s: struck by the %s hand in its blow gra..."), E(xBox)->vr_sgib_id, t0, ternary, t3, ternary_77503));
			}
			// return;
		}
		return;
	}
	// if(xBox.vr_gib)
	if (E(xBox)->vr_gib != 0.0f)
	{
		// VR_Gib_Struck(xPlayer, xHand, xBox);
		qc::VR_Gib_Struck(xPlayer, xHand, xBox);
		// if(xBox.vr_gib && xBox.vr_gib_hittime == time)
		t0 = E(xBox)->vr_gib;
		t2 = t0 != 0.0f;
		if (QI(t2))
		{
			t2 = E(xBox)->vr_gib_hittime == G->time;
		}
		if (t0 && t2)
		{
			// xBox.carry_nudgetime = time + 0.05;
			Ent (xBox).set (&qfields::carry_nudgetime, G->time + 0.0500000007f);
			// return; // bounced (not pushed as well)
			return;
		}
		// if(!xBox.vr_gib)
		if (!QI(E(xBox)->vr_gib))
		{
			// if(xBox.vr_sgib && cvar_hget(cvarh_vr_smallgibs_trace))
			t0 = E(xBox)->vr_sgib;
			if (t0 != 0.0f)
			{
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_trace);
			}
			if (t0 && F(OFS_RETURN))
			{
				// bprint(sprintf("sgibtrace: #%g %.3f s: struck by the %s hand: burst\n", xBox.vr_sgib_id, time - xBox.vr_sgib,
				t0 = G->time - E(xBox)->vr_sgib;
				// xHand == cVR_MainHand ? "main" : "off"));
				if (xHand == G->TRUE_)
				{
					ternary_77504 = QSTR(53500, "main");
				}
				else
				{
					ternary_77504 = QSTR(53501, "off");
				}
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54221, "sgibtrace: #%g %.3f s: struck by the %s hand: burst\n"), E(xBox)->vr_sgib_id, t0, ternary_77504));
			}
			// return;
			return;
		}
		// if(xBox.vr_cratekind == 3)
	}
	if (E(xBox)->vr_cratekind == 3.0f)
	{
		// VR_CratePiece_Struck(xPlayer, xHand, xBox);
		qc::VR_CratePiece_Struck(xPlayer, xHand, xBox);
		// if(xBox.vr_cratekind != 3)
		if (E(xBox)->vr_cratekind != 3.0f)
		{
			// return;
			return;
		}
		// if(VR_Carry_BodyPushes(xPlayer, xHand, xBox))
	}
	t0 = qc::VR_Carry_BodyPushes(xPlayer, xHand, xBox) != 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// vector v = VRGetEntHandVel(xPlayer, xHand) * VRMetersToUnits() * cvar_hget(cvarh_vr_carry_nudge);
	v7 = (E(xPlayer)->handvel * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandvel * float(xHand == G->cVR_OffHand));
	v6 = v7 * qc::VRMetersToUnits();
	v = v6 * qbi::cvar_hget(G->cvarh_vr_carry_nudge);
	// float speed = vlen(v);
	speed = qbi::vlen(v);
	// if(speed < 10)
	if (speed < 10.0f)
	{
		// return;
		return;
	}
	// float pushMass = cvar_hget(cvarh_vr_box3d_hand_mass);
	pushMass = qbi::cvar_hget(G->cvarh_vr_box3d_hand_mass);
	// if(!VRIsHandWeaponless(xPlayer, xHand))
	if (!(((E(xPlayer)->weapon * (xHand != G->cVR_OffHand)) + (E(xPlayer)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// pushMass = max(0, cvar_hget(cvarh_vr_box3d_weapon_arm_mass)) +
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_box3d_weapon_arm_mass);
		// weaponvalue(WeaponIdToModel(VRGetEntWeapon(xPlayer, xHand), VRGetEntWeaponFlags(xPlayer, xHand)), "w_mass");
		t6 = qbi::max_(0.0f, F(OFS_RETURN));
		t14 = (E(xPlayer)->weapon * (xHand != G->cVR_OffHand)) + (E(xPlayer)->weapon2 * (xHand == G->cVR_OffHand));
		t17 = xHand == G->cVR_OffHand;
		pushMass = t6 + QBUILTINF(qb::weaponvalue, QF(qc::WeaponIdToModel(t14, (E(xPlayer)->weaponflags * (xHand != G->cVR_OffHand)) + (E(xPlayer)->weaponflags2 * t17))), QSTR(54222, "w_mass"));
	}
	// if(xBox.vr_rigid == 2 && cvar_hget(cvarh_vr_box3d_press_back) &&
	t6 = E(xBox)->vr_rigid == 2.0f && qbi::cvar_hget(G->cvarh_vr_box3d_press_back);
	if (QI(t6))
	{
		// ((xBox.absmin + xBox.absmax) * 0.5 - VRGetEntHandPos(xPlayer, xHand)) * v <= 0)
		v6 = (E(xBox)->absmin + E(xBox)->absmax) * 0.5f;
		t17 = qdot(v6 - ((E(xPlayer)->handpos * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandpos * float(xHand == G->cVR_OffHand))), v) <= 0.0f;
	}
	if (t6 && t17)
	{
		// return;
		return;
	}
	// if(xBox.vr_rigid == 2 && physicspush(xBox, VRGetEntHandPos(xPlayer, xHand), v, pushMass))
	t6 = E(xBox)->vr_rigid == 2.0f;
	if (QI(t6))
	{
		QBUILTIN(qb::physicspush, xBox, (E(xPlayer)->handpos * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandpos * float(xHand == G->cVR_OffHand)), v, pushMass);
	}
	if (t6 && F(OFS_RETURN))
	{
		// xBox.carry_nudgetime = time + 0.05;
		Ent (xBox).set (&qfields::carry_nudgetime, G->time + 0.0500000007f);
		// if(xPlayer.ishuman)
		if (E(xPlayer)->ishuman != 0.0f)
		{
			// entity pushSelf = self;
			pushSelf = G->self.ofs ();
			// self = xPlayer;
			G->self = Ent (xPlayer);
			// VR_Haptic_SoftKnock(xHand);
			qc::VR_Haptic_SoftKnock(xHand);
			// self = pushSelf;
			G->self = Ent (pushSelf);
		}
		// return;
		return;
	}
	// vector d = v * (1 / speed);
	d = v * (1.0f / speed);
	// float along = xBox.velocity * d;
	along = qdot(E(xBox)->velocity, d);
	// if(along >= speed)
	if (along >= speed)
	{
		// return;
		return;
	}
	// if(xBox.vr_sgib && cvar_hget(cvarh_vr_smallgibs_trace))
	t6 = E(xBox)->vr_sgib;
	if (t6 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_trace);
	}
	if (t6 && F(OFS_RETURN))
	{
		// xBox.vr_sgib_id, time - xBox.vr_sgib, xHand == cVR_MainHand ? "main" : "off", xBox.vr_rigid, vlen(xBox.velocity),
		t6 = G->time - E(xBox)->vr_sgib;
		if (xHand == G->TRUE_)
		{
			ternary_77515 = QSTR(53500, "main");
		}
		else
		{
			ternary_77515 = QSTR(53501, "off");
		}
		F(OFS_RETURN) = qbi::vlen(E(xBox)->velocity);
		// vlen(xBox.velocity + d * (speed - along))));
		QSETV(OFS_PARM0, E(xBox)->velocity + (d * (speed - along)));
		t18 = F(OFS_RETURN);
		QCPP_BUILTIN(105728, 1, 11); // vlen
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54223, "sgibtrace: #%g %.3f s: nudged by the %s hand (VR_Carry_Nudge..."), E(xBox)->vr_sgib_id, t6, ternary_77515, E(xBox)->vr_rigid, t18, F(OFS_RETURN)));
	}
	// if(VR_Carry_Hanging(xBox))
	t6 = qc::VR_Carry_Hanging(xBox) != 0.0f;
	if (QI(t6))
	{
		// xHand == cVR_OffHand ? "off" : "main", vlen(VRGetEntHandVel(xPlayer, xHand))));
		if (xHand == G->cVR_OffHand)
		{
			ternary_77516 = QSTR(53501, "off");
		}
		else
		{
			ternary_77516 = QSTR(53500, "main");
		}
		F(OFS_RETURN) = qbi::vlen((E(xPlayer)->handvel * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandvel * float(xHand == G->cVR_OffHand)));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54224, "floatgrab: %.2f s: %s knocked loose by the %s hand at %.2f m..."), G->time, E(xBox)->classname.bits (), ternary_77516, F(OFS_RETURN)));
	}
	// xBox.velocity = xBox.velocity + d * (speed - along);
	v15 = E(xBox)->velocity + (d * (speed - along));
	Ent (xBox).set (&qfields::velocity, v15);
	// VR_Carry_Loose(xBox);
	qc::VR_Carry_Loose(xBox);
	// xBox.carry_nudgetime = time + 0.05;
	Ent (xBox).set (&qfields::carry_nudgetime, G->time + 0.0500000007f);
	// if(xPlayer.ishuman)
	if (E(xPlayer)->ishuman != 0.0f)
	{
		// entity oldSelf = self;
		oldSelf = G->self.ofs ();
		// self = xPlayer;
		G->self = Ent (xPlayer);
		// VR_Haptic_SoftKnock(xHand);
		qc::VR_Haptic_SoftKnock(xHand);
		// self = oldSelf;
		G->self = Ent (oldSelf);
	}
	// };
}

// vr_carry.qc:808
int VR_Carry_GrabSound (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_GrabSound, 1);
	float k, t0;
	int ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	// float k = floor(random() * 3);
	k = qbi::floor(qbi::random() * 3.0f);
	// if(e.vr_gib)
	if (E(e)->vr_gib != 0.0f)
	{
		// return VR_Gib_SquishSound(TRUE);
		return qc::VR_Gib_SquishSound(G->TRUE_);
	}
	// if(VR_Prop_Metal(e))
	t0 = qc::VR_Prop_Metal(e) != 0.0f;
	if (QI(t0))
	{
		// return k < 1 ? "vr/phys/grab_metal1.wav" : (k < 2 ? "vr/phys/grab_metal2.wav" : "vr/phys/grab_metal3.wav");
		if (k < 1.0f)
		{
			ternary = QSTR(54225, "vr/phys/grab_metal1.wav");
			return ternary;
		}
		if (k < 2.0f)
		{
			ternary_77502 = QSTR(54226, "vr/phys/grab_metal2.wav");
		}
		else
		{
			ternary_77502 = QSTR(54227, "vr/phys/grab_metal3.wav");
		}
		ternary = ternary_77502;
		return ternary;
	}
	// if(VR_Debris_Is(e))
	t0 = qc::VR_Debris_Is(e) != 0.0f;
	if (QI(t0))
	{
		// return k < 1 ? "vr/phys/grab_stone1.wav" : (k < 2 ? "vr/phys/grab_stone2.wav" : "vr/phys/grab_stone3.wav");
		if (k < 1.0f)
		{
			ternary_77503 = QSTR(54228, "vr/phys/grab_stone1.wav");
			return ternary_77503;
		}
		if (k < 2.0f)
		{
			ternary_77504 = QSTR(54229, "vr/phys/grab_stone2.wav");
		}
		else
		{
			ternary_77504 = QSTR(54230, "vr/phys/grab_stone3.wav");
		}
		ternary_77503 = ternary_77504;
		return ternary_77503;
	}
	// if(VR_Crate_Wooden(e))
	t0 = qc::VR_Crate_Wooden(e) != 0.0f;
	if (QI(t0))
	{
		// return k < 1 ? "vr/phys/grab_wood1.wav" : (k < 2 ? "vr/phys/grab_wood2.wav" : "vr/phys/grab_wood3.wav");
		if (k < 1.0f)
		{
			ternary_77505 = QSTR(54231, "vr/phys/grab_wood1.wav");
			return ternary_77505;
		}
		if (k < 2.0f)
		{
			ternary_77506 = QSTR(54232, "vr/phys/grab_wood2.wav");
		}
		else
		{
			ternary_77506 = QSTR(54233, "vr/phys/grab_wood3.wav");
		}
		ternary_77505 = ternary_77506;
		return ternary_77505;
	}
	// return "";
	return QSTR(53425, "");
}

// vr_carry.qc:832
void VR_Carry_FitToHand (int xPlayer, float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FitToHand, 16);
	float rightHand, t6, t8;
	glm::vec3 handPos, handRot, palm, ternary, d, ternary_77518, v6;
	// vector handPos = VRGetEntHandPos(xPlayer, xHand);
	handPos = (E(xPlayer)->handpos * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandpos * float(xHand == G->cVR_OffHand));
	// vector handRot = VRGetEntHandRot(xPlayer, xHand);
	handRot = (E(xPlayer)->handrot * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandrot * float(xHand == G->cVR_OffHand));
	// makevectors(handRot);
	QBUILTIN(qb::makevectors, handRot);
	// float rightHand = xHand == cVR_MainHand; // (the right controller, left-handed too)
	rightHand = xHand == G->TRUE_;
	// vector palm = rightHand ? v_right * -1 : v_right;
	if (rightHand != 0.0f)
	{
		ternary = G->v_right * -1.0f;
	}
	else
	{
		ternary = G->v_right;
	}
	palm = ternary;
	// vector d = xBox.origin + (vr_carry_asheld ? '0 0 0' : carryfit(xBox, handPos, palm)) - handPos;
	v6 = E(xBox)->origin;
	if (G->vr_carry_asheld != 0.0f)
	{
		ternary_77518 = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary_77518 = QBUILTINV(qb::carryfit, xBox, handPos, palm);
	}
	d = (v6 + ternary_77518) - handPos;
	// xBox.carry_offset_x = d * v_forward;
	QSETF(xBox, fld::carry_offset_x, 105876, qdot(d, G->v_forward));
	// xBox.carry_offset_y = d * v_right;
	QSETF(xBox, fld::carry_offset_y, 105879, qdot(d, G->v_right));
	// xBox.carry_offset_z = d * v_up;
	QSETF(xBox, fld::carry_offset_z, 105882, qdot(d, G->v_up));
	// xBox.carry_offset = carrygrip(xBox, xPlayer, xHand, !rightHand, handRot, xBox.carry_offset, vr_carry_asheld);
	QBUILTIN(qb::carrygrip, xBox, xPlayer, xHand, float(!rightHand), handRot, E(xBox)->carry_offset, G->vr_carry_asheld);
	QSETV3(xBox, fld::carry_offset_x, 105893, QV(OFS_RETURN));
	// xBox.carry_trigger = VRGetEntFireButtonPressed(xPlayer, xHand);
	t8 = (E(xPlayer)->button0 * (xHand != G->cVR_OffHand)) + (E(xPlayer)->button3 * (xHand == G->cVR_OffHand));
	Ent (xBox).set (&qfields::carry_trigger, t8);
	// if(cvar_hget(cvarh_developer))
	t6 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t6))
	{
		// xBox.carry_offset, xBox.angles));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54234, "carry: %s held at %v (forward, right, up) of the hand, turne..."), E(xBox)->classname.bits (), E(xBox)->carry_offset, E(xBox)->angles));
	}
	// };
}

// vr_carry.qc:860
void VR_Carry_Start (int xPlayer, float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Start, 2);
	float ternary;
	int oldSelf, grab, t0;
	// dprint("carry: taken\n");
	QBUILTIN(qb::dprint, QSTR(54235, "carry: taken\n"));
	// VR_WP_Taken(xBox); // (a dead one's worn backpack: off its back, vr_wornpack.qc)
	qc::VR_WP_Taken(xBox);
	// xBox.carry_player = xPlayer;
	Ent (xBox).set (&qfields::carry_player, Ent (xPlayer));
	// xBox.vr_ammo_ejected_by = world; // (a hand has it: no longer falling into a pouch by itself)
	Ent (xBox).set (&qfields::vr_ammo_ejected_by, G->world);
	// VR_AgArmor_DebrisGrabbed(xBox); // (a plate's debris: its fade put off, vr_agarmor.qc)
	qc::VR_AgArmor_DebrisGrabbed(xBox);
	// xBox.vr_slam_armed = 0;
	Ent (xBox).set (&qfields::vr_slam_armed, 0.0f);
	// xBox.vr_slam_thrown = 0;
	Ent (xBox).set (&qfields::vr_slam_thrown, 0.0f);
	// portal_carry(xBox, xPlayer, xHand, TRUE);
	QBUILTIN(qb::portal_carry, xBox, xPlayer, xHand, G->TRUE_);
	// VR_Head_StopFlies(xBox); // (they would buzz on where it lay)
	qc::VR_Head_StopFlies(xBox);
	// VR_Carry_FitToHand(xPlayer, xHand, xBox);
	qc::VR_Carry_FitToHand(xPlayer, xHand, xBox);
	// xBox.movetype = MOVETYPE_NONE;
	Ent (xBox).set (&qfields::movetype, 0.0f);
	// xBox.solid = SOLID_NOT;
	Ent (xBox).set (&qfields::solid, 0.0f);
	// xBox.velocity = '0 0 0';
	Ent (xBox).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// xBox.avelocity = '0 0 0';
	Ent (xBox).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// xBox.vr_spin = '0 0 0';
	Ent (xBox).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// xBox.throwhit = QVR_THROWHIT_HIT;
	Ent (xBox).set (&qfields::throwhit, G->TRUE_);
	// xBox.owner = xPlayer;
	Ent (xBox).set (&qfields::owner, Ent (xPlayer));
	// xBox.carry_2h = FALSE;
	Ent (xBox).set (&qfields::carry_2h, 0.0f);
	// xBox.carry_autotried = FALSE; // (vr_carry_autocollect: tried once a carry)
	Ent (xBox).set (&qfields::carry_autotried, 0.0f);
	// xBox.carry_fgcaught = forcegrabCatching; // (vr_forcegrab_pack_collect: a force grab's catch)
	Ent (xBox).set (&qfields::carry_fgcaught, G->forcegrabCatching);
	// VR_Hand_Take(xPlayer, xHand, xBox);
	qc::VR_Hand_Take(xPlayer, xHand, xBox);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = xPlayer;
	G->self = Ent (xPlayer);
	// if(VR_WallTorch_IsTorch(xBox))
	t0 = QI(qc::VR_WallTorch_IsTorch(xBox) != 0.0f);
	if (t0)
	{
		// if(!vr_carry_quiet)
		if (!QI(G->vr_carry_quiet))
		{
			// sound(self, VRGetHandChannel(xHand), "vr/pommel2.wav", 0.35, ATTN_NORM); // a wooden stick taken up: a soft knock
			qc::sound(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54236, "vr/pommel2.wav"), 0.349999994f, G->TRUE_);
		}
		// else if(!vr_carry_quiet)
	}
	else if (!QI(G->vr_carry_quiet))
	{
		// string grab = VR_Carry_GrabSound(xBox);
		grab = qc::VR_Carry_GrabSound(xBox);
		// if(grab != "")
		if (QI(QCPP_SNE(grab, QSTR(53425, ""))))
		{
			// sound(xBox, CHAN_AUTO, grab, xBox.vr_gib ? 0.7 : 1, ATTN_NORM);
			if (E(xBox)->vr_gib != 0.0f)
			{
				ternary = 0.699999988f;
			}
			else
			{
				ternary = 1.0f;
			}
			qc::sound(xBox, G->cVR_OffHand, grab, ternary, G->TRUE_);
			// else
			// VR_SoundVaried(self, VRGetHandChannel(xHand), "knight/sword2.wav", 0.4, ATTN_NORM);
		}
		else
		{
			qc::VR_SoundVaried(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54237, "knight/sword2.wav"), 0.400000006f, G->TRUE_);
			// VR_Haptic_GrabProp(xHand);
		}
	}
	qc::VR_Haptic_GrabProp(xHand);
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}

// vr_carry.qc:915
void VR_Carry_Regrip (float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Regrip, 9);
	const Ent self = game::self ();
	float t8;
	glm::vec3 handRot, d;
	// vector handRot = VRGetHandRot(xHand);
	handRot = (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand));
	// makevectors(handRot);
	QBUILTIN(qb::makevectors, handRot);
	// vector d = xBox.origin - VRGetHandPos(xHand);
	d = E(xBox)->origin - ((self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand)));
	// xBox.carry_offset_x = d * v_forward;
	QSETF(xBox, fld::carry_offset_x, 106037, qdot(d, G->v_forward));
	// xBox.carry_offset_y = d * v_right;
	QSETF(xBox, fld::carry_offset_y, 106040, qdot(d, G->v_right));
	// xBox.carry_offset_z = d * v_up;
	QSETF(xBox, fld::carry_offset_z, 106043, qdot(d, G->v_up));
	// carryangles(xBox, handRot, TRUE);
	QBUILTIN(qb::carryangles, xBox, handRot, G->TRUE_);
	// xBox.carry_trigger = VRGetFireButtonPressed(xHand);
	t8 = (self->button0 * (xHand != G->cVR_OffHand)) + (self->button3 * (xHand == G->cVR_OffHand));
	Ent (xBox).set (&qfields::carry_trigger, t8);
	// };
}

// vr_carry.qc:929
float VR_Thrown_Mass (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_Mass, 3);
	// if(e.classname == "thrown_weapon")
	if (QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon")))
	{
		// return weaponvalue(e.model, "w_mass");
		return QBUILTINF(qb::weaponvalue, E(e)->model.bits (), QSTR(54222, "w_mass"));
	}
	// return propvalue(e, "mass");
	return QBUILTINF(qb::propvalue, e, QSTR(54238, "mass"));
}

// vr_carry.qc:940
float VR_Thrown_Lenient (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_Lenient, 2);
	// return throwweight(0, VR_Thrown_Mass(e));
	F(OFS_RETURN) = qc::VR_Thrown_Mass(e);
	return QBUILTINF(qb::throwweight, 0.0f, F(OFS_RETURN));
}

// vr_carry.qc:947
float VR_Thrown_Own (int e, int xKey)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_Own, 3);
	// if(e.classname == "thrown_weapon")
	if (QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon")))
	{
		// return weaponvalue(e.model, xKey);
		return QBUILTINF(qb::weaponvalue, E(e)->model.bits (), xKey);
	}
	// return 1;
	return 1.0f;
}

// vr_carry.qc:958
float VR_Thrown_HitSpeed (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_HitSpeed, 2);
	float t0;
	// return throwweight(1, VR_Thrown_Mass(e), VR_Thrown_Own(e, "w_throwmin"));
	F(OFS_RETURN) = qc::VR_Thrown_Mass(e);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Thrown_Own(e, QSTR(54239, "w_throwmin"));
	return QBUILTINF(qb::throwweight, 1.0f, t0, F(OFS_RETURN));
}

// vr_carry.qc:968
float VR_Thrown_HeavyMult (int e, float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_HeavyMult, 2);
	float from;
	int t0;
	// float from = cvar_hget(cvarh_vr_throw_heavy_from);
	from = qbi::cvar_hget(G->cvarh_vr_throw_heavy_from);
	// if(e.classname == "thrown_weapon" || from <= 0 || xMass <= from)
	t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon")) || (from <= 0.0f));
	if (QF(t0) || (xMass <= from))
	{
		// return 1;
		return 1.0f;
	}
	// return min(pow(xMass / from, max(0, cvar_hget(cvarh_vr_throw_heavy_exp))), max(1, cvar_hget(cvarh_vr_throw_heavy_max)));
	t0 = QI(xMass / from);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_throw_heavy_exp);
	F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
	QBUILTIN(qb::pow, t0, F(OFS_RETURN));
	t0 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_throw_heavy_max);
	F(OFS_RETURN) = qbi::max_(1.0f, F(OFS_RETURN));
	return qbi::min_(QF(t0), F(OFS_RETURN));
}

// vr_carry.qc:985
float VR_Thrown_2hMult (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_2hMult, 3);
	float ternary, t0;
	// return e.vr_throw_2h ? max(0, cvar_hget(cvarh_vr_throw_2h_damage)) : 1;
	if (E(e)->vr_throw_2h != 0.0f)
	{
		t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_throw_2h_damage));
		ternary = t0;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_carry.qc:990
float VR_Thrown_Damage (int e, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_Damage, 2);
	float dmgSpeed, weapon, own, ternary, mass, curve, bySpeed;
	int t0;
	// float dmgSpeed = e.throwdmgspeed;
	dmgSpeed = E(e)->throwdmgspeed;
	// if(!dmgSpeed) dmgSpeed = 700;
	if (!QI(dmgSpeed))
	{
		dmgSpeed = 700.0f;
	}
	// float weapon = e.classname == "thrown_weapon";
	weapon = QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon"));
	// float own = weapon ? weaponvalue(e.model, "w_throwdmg") : propvalue(e, "throw_dmg");
	if (weapon != 0.0f)
	{
		t0 = QI(QBUILTINF(qb::weaponvalue, E(e)->model.bits (), QSTR(54240, "w_throwdmg")));
		ternary = QF(t0);
	}
	else
	{
		ternary = QBUILTINF(qb::propvalue, e, QSTR(54241, "throw_dmg"));
	}
	own = ternary;
	// float mass = VR_Thrown_Mass(e);
	mass = qc::VR_Thrown_Mass(e);
	// float curve = weightdamage(mass);
	curve = QBUILTINF(qb::weightdamage, mass);
	// float bySpeed = throwweight(2, mass, VR_Thrown_Own(e, "w_throwmin"), VR_Thrown_Own(e, "w_throwcurve"), xSpeed, dmgSpeed);
	F(OFS_RETURN) = qc::VR_Thrown_Own(e, QSTR(54239, "w_throwmin"));
	t0 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qc::VR_Thrown_Own(e, QSTR(54242, "w_throwcurve"));
	bySpeed = QBUILTINF(qb::throwweight, 2.0f, mass, t0, F(OFS_RETURN), xSpeed, dmgSpeed);
	// return bySpeed * (GetThrownWeaponBaseDamage(e) + VR_HotBlade_ThrownExtra(e)) * own * curve * VR_Thrown_HeavyMult(e, mass) *
	F(OFS_RETURN) = qc::GetThrownWeaponBaseDamage(e);
	t0 = QI(F(OFS_RETURN));
	t0 = QI(QF(t0) + qc::VR_HotBlade_ThrownExtra(e));
	t0 = QI(((bySpeed * QF(t0)) * own) * curve);
	t0 = QI(QF(t0) * qc::VR_Thrown_HeavyMult(e, mass));
	// cvar_hget(cvarh_vr_weapon_throw_damage_mult) * VR_Thrown_2hMult(e);
	t0 = QI(QF(t0) * qbi::cvar_hget(G->cvarh_vr_weapon_throw_damage_mult));
	t0 = QI(QF(t0) * qc::VR_Thrown_2hMult(e));
	return QF(t0);
}

// vr_carry.qc:1015
glm::vec3 VR_Throw_Spin (glm::vec3 xAVel, float xMass, float xHands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Spin, 2);
	float rate, t0;
	// float rate = vlen(xAVel);
	rate = qbi::vlen(xAVel);
	// if(rate <= 0)
	if (rate <= 0.0f)
	{
		// return xAVel;
		return xAVel;
	}
	// return xAVel * (throwweight(3, xMass, xHands, rate) / rate);
	t0 = QBUILTINF(qb::throwweight, 3.0f, xMass, xHands, rate) / rate;
	return xAVel * t0;
}

// vr_carry.qc:1026
void VR_Throw_TwoHanded (int p, int xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_TwoHanded, 2);
	float ternary_77502, t1;
	int ternary, t0;
	// p.vr_2h_nomelee = time + max(0, cvar_hget(cvarh_vr_throw_2h_nomelee));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_throw_2h_nomelee);
	F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
	Ent (p).set (&qfields::vr_2h_nomelee, G->time + F(OFS_RETURN));
	// p.vr_2h_letgo_hand = 0;
	Ent (p).set (&qfields::vr_2h_letgo_hand, 0.0f);
	// if(xThing != world)
	if (xThing != G->world.ofs ())
	{
		// xThing.vr_2h_thrower = p;
		Ent (xThing).set (&qfields::vr_2h_thrower, Ent (p));
		// xThing.vr_2h_thrown = time;
		Ent (xThing).set (&qfields::vr_2h_thrown, G->time);
	}
	// xThing != world ? xThing.classname : "a weapon", max(0, cvar_hget(cvarh_vr_throw_2h_nomelee)),
	if (xThing != G->world.ofs ())
	{
		ternary = E(xThing)->classname.id ();
	}
	else
	{
		ternary = QSTR(54244, "a weapon");
	}
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_throw_2h_nomelee);
	F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
	// xThing != world ? max(0, cvar_hget(cvarh_vr_throw_2h_melee_immune)) : 0));
	t0 = QI(F(OFS_RETURN));
	if (xThing != G->world.ofs ())
	{
		t1 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_throw_2h_melee_immune));
		ternary_77502 = t1;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54243, "throw: two-handed, %s: no blows for %.2f s, it spared them f..."), ternary, t0, ternary_77502));
	// };
}

// vr_carry.qc:1051
float VR_Throw_2hRecent (float xBothEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_2hRecent, 2);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t0;
	// return xBothEnd > 0 && time - xBothEnd <= max(0, cvar_hget(cvarh_vr_throw_2h_window));
	t0 = xBothEnd > 0.0f;
	if (QI(t0))
	{
		t1 = G->time - xBothEnd;
		t1 = t1 <= qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_throw_2h_window));
	}
	return t0 && t1;
}

// vr_carry.qc:1057
float VR_Throw_Inherit (int xThrower)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Inherit, 3);
	// if(!(xThrower.flags & FL_CLIENT))
	if (!QI((float)((int)E(xThrower)->flags & (int)G->FL_CLIENT_)))
	{
		// return 1;
		return 1.0f;
	}
	// return max(0, cvar_hget(cvarh_vr_throw_inherit));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_throw_inherit);
	return qbi::max_(0.0f, F(OFS_RETURN));
}

// vr_carry.qc:1077
glm::vec3 VR_Throw_BackProject (int xThrower, float xHand, glm::vec3 xAt, glm::vec3 xRefNow, glm::vec3 xVel, glm::vec3 xMins, glm::vec3 xMaxs, float xGravity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_BackProject, 11);
	const Ent self = game::self ();
	float age, t7;
	glm::vec3 from, origin, v6, v7;
	// vr_throw_vel = xVel;
	G->vr_throw_vel = xVel;
	// vr_throw_age = min(0.3, VRGetHandThrowAge(xHand));
	G->vr_throw_age = qbi::min_(0.300000012f, (self->handthrowage * (xHand != G->cVR_OffHand)) + (self->offhandthrowage * (xHand == G->cVR_OffHand)));
	// if(VRGetHandThrowPos(xHand) == '0 0 0' || vr_throw_age < 0)
	if (qveq((self->handthrowpos * float(xHand != G->cVR_OffHand)) + (self->offhandthrowpos * float(xHand == G->cVR_OffHand)), glm::vec3(0.0f, 0.0f, 0.0f)) || (G->vr_throw_age < 0.0f))
	{
		// return xAt;
		return xAt;
	}
	// float age = vr_throw_age;
	age = G->vr_throw_age;
	// vector from = VRGetHandThrowPos(xHand) + (xAt - xRefNow);
	v7 = (self->handthrowpos * float(xHand != G->cVR_OffHand)) + (self->offhandthrowpos * float(xHand == G->cVR_OffHand));
	from = v7 + (xAt - xRefNow);
	// vector origin = from + xVel * age;
	origin = from + (xVel * age);
	// origin_z = origin_z - 0.5 * xGravity * age * age;
	origin.z = origin.z - (((0.5f * xGravity) * age) * age);
	// vr_throw_vel_z = xVel_z - xGravity * age;
	G->vr_throw_vel.z = xVel.z - (xGravity * age);
	// traceline(from, origin, MOVE_HITMODEL_THROWN, xThrower);
	QBUILTIN(qb::traceline, from, origin, G->MOVE_HITMODEL_THROWN_, xThrower);
	// if(trace_fraction < 1 && trace_ent.takedamage && trace_ent != world)
	t7 = (G->trace_fraction < 1.0f) && E(G->trace_ent)->takedamage;
	if (t7 && (G->trace_ent != G->world))
	{
		// origin = trace_endpos - normalize(origin - from) * 2; // a monster on the way: hit it next
		v6 = qbi::normalize(origin - from) * 2.0f;
		origin = G->trace_endpos - v6;
	}
	// if(xMins == '0 0 0' && xMaxs == '0 0 0')
	if (qveq(xMins, glm::vec3(0.0f, 0.0f, 0.0f)) && qveq(xMaxs, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// traceline(xAt, origin, TRUE, xThrower);
		QBUILTIN(qb::traceline, xAt, origin, G->TRUE_, xThrower);
		// else
		// tracebox(xAt, xMins, xMaxs, origin, TRUE, xThrower);
	}
	else
	{
		QBUILTIN(qb::tracebox, xAt, xMins, xMaxs, origin, G->TRUE_, xThrower);
		// if(trace_startsolid)
		if (G->trace_startsolid != 0.0f)
		{
			// return xAt;
			return xAt;
		}
		// origin = trace_endpos;
	}
	origin = G->trace_endpos;
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// origin = origin - normalize(origin - xAt) * 2;
		v6 = qbi::normalize(origin - xAt) * 2.0f;
		origin = origin - v6;
	}
	// return origin;
	return origin;
}

// vr_carry.qc:1119
float VR_Throw_HandMayStrike (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_HandMayStrike, 3);
	float t0, t1;
	// if(time < p.vr_2h_nomelee)
	if (G->time < E(p)->vr_2h_nomelee)
	{
		// return FALSE;
		return 0.0f;
	}
	// return !(p.vr_2h_letgo_hand == xHand + 1 && cvar_hget(cvarh_vr_throw_2h_nomelee) > 0 &&
	t1 = xHand + 1.0f;
	t0 = E(p)->vr_2h_letgo_hand == t1 && qbi::cvar_hget(G->cvarh_vr_throw_2h_nomelee) > 0.0f;
	if (QI(t0))
	{
		// VR_Throw_2hRecent(p.vr_2h_letgo_time));
		F(OFS_RETURN) = qc::VR_Throw_2hRecent(E(p)->vr_2h_letgo_time);
	}
	return !(t0 && F(OFS_RETURN));
}

// vr_carry.qc:1132
float VR_SmallGib_BlowSpared (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlowSpared, 3);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t0;
	// return e.vr_sgib > 0 && time < e.vr_sgib + max(0, cvar_hget(cvarh_vr_smallgibs_blow_grace));
	t0 = E(e)->vr_sgib > 0.0f;
	if (QI(t0))
	{
		t1 = E(e)->vr_sgib;
		t1 = t1 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_smallgibs_blow_grace));
		t1 = G->time < t1;
	}
	return t0 && t1;
}

// vr_carry.qc:1139
float VR_Throw_SparedBlows (int e, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_SparedBlows, 3);
	float t1 = F(77502); // (read before written on a path: the VM's slot)
	int t0;
	// return e.vr_2h_thrower == p && time - e.vr_2h_thrown < cvar_hget(cvarh_vr_throw_2h_melee_immune);
	t0 = QI(E(e)->vr_2h_thrower.ofs () == p);
	if (t0)
	{
		t1 = G->time - E(e)->vr_2h_thrown;
		t1 = t1 < qbi::cvar_hget(G->cvarh_vr_throw_2h_melee_immune);
	}
	return QF(t0) && t1;
}

// vr_carry.qc:1156
void VR_Throw_SelfStart (int e, int xThrower)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_SelfStart, 8);
	// e.vr_throw_self = 0;
	Ent (e).set (&qfields::vr_throw_self, 0.0f);
	// if(!(xThrower.flags & FL_CLIENT) || e.vr_shootnade)
	if ((!(float)((int)E(xThrower)->flags & (int)G->FL_CLIENT_)) || E(e)->vr_shootnade)
	{
		// return;
		return;
	}
	// e.vr_throw_self = 1;
	Ent (e).set (&qfields::vr_throw_self, 1.0f);
	// e.vr_throw_self_at = time + max(0, cvar_hget(cvarh_vr_throw_self_grace));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_throw_self_grace);
	F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
	Ent (e).set (&qfields::vr_throw_self_at, G->time + F(OFS_RETURN));
	// e.carry_letgo = xThrower;
	Ent (e).set (&qfields::carry_letgo, Ent (xThrower));
	// e.carry_letgo_time = time;
	Ent (e).set (&qfields::carry_letgo_time, G->time);
	// };
}

// vr_carry.qc:1170
int VR_Throw_Thrower (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Thrower, 3);
	// if(e.owner != world)
	if (E(e)->owner != G->world)
	{
		// return e.owner;
		return E(e)->owner.ofs ();
	}
	// if(e.vr_throw_self == 2)
	if (E(e)->vr_throw_self == 2.0f)
	{
		// return e.carry_letgo;
		return E(e)->carry_letgo.ofs ();
	}
	// return world;
	return G->world.ofs ();
}

// vr_carry.qc:1188
void VR_Throw_SelfFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_SelfFrame, 4);
	float t1 = F(77503); // (read before written on a path: the VM's slot)
	float fell, t0;
	int f, e;
	// for(entity f = findflags(world, vr_letgo_fall, 1); f; f = findflags(f, vr_letgo_fall, 1))
	f = QBUILTINI(qb::findflags, G->world, fld::vr_letgo_fall, 1.0f);
	for (;;)
	{
		frame.loop (1);
		if (!f) break;
		// float fell = time - f.carry_letgo_time;
		fell = G->time - E(f)->carry_letgo_time;
		// if(f.carry_player != world || f.fg_state != 0 || VR_Grapple_PropHolder(f) != world || fell > VR_LETGO_FALL_MAX ||
		t0 = E(f)->carry_player != G->world;
		if (!QI(t0))
		{
			t1 = E(f)->fg_state != 0.0f;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			I(OFS_RETURN) = qc::VR_Grapple_PropHolder(f);
			t1 = I(OFS_RETURN) != G->world.ofs ();
		}
		t0 = t0 || t1;
		t1 = fell > G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// (fell > 0.1 && f.velocity_z > -10))
			t1 = fell > 0.100000001f && E(f)->velocity.z > -10.0f;
		}
		if (t0 || t1)
		{
			// f.classname, fell, vlen(f.velocity), f.carry_letgo.netname));
			F(OFS_RETURN) = qbi::vlen(E(f)->velocity);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54246, "letgo: %s's first fall over %.2f s after it was let go (%.0f..."), E(f)->classname.bits (), fell, F(OFS_RETURN), E(E(f)->carry_letgo)->netname.bits ()));
			// f.vr_letgo_fall = 0;
			Ent (f).set (&qfields::vr_letgo_fall, 0.0f);
		}
		// }
		f = QBUILTINI(qb::findflags, f, fld::vr_letgo_fall, 1.0f);
	}
	// for(entity e = findflags(world, vr_throw_self, 1); e; e = findflags(e, vr_throw_self, 1))
	e = QBUILTINI(qb::findflags, G->world, fld::vr_throw_self, 1.0f);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(time < e.vr_throw_self_at)
		if (G->time < E(e)->vr_throw_self_at)
		{
			// continue;
			// if(e.carry_player != world || e.fg_state != 0 || e.owner == world || e.owner != e.carry_letgo)
		}
		else
		{
			t0 = E(e)->carry_player != G->world;
			if (!QI(t0))
			{
				t1 = E(e)->fg_state != 0.0f;
			}
			t0 = t0 || t1;
			if (!QI(t0))
			{
				t1 = E(e)->owner == G->world;
			}
			t0 = t0 || t1;
			if (!QI(t0))
			{
				t1 = E(e)->owner != E(e)->carry_letgo;
			}
			if (t0 || t1)
			{
				// e.vr_throw_self = 0;
				Ent (e).set (&qfields::vr_throw_self, 0.0f);
				// continue;
				// time - e.carry_letgo_time, e.owner.netname, vlen(e.velocity)));
			}
			else
			{
				t0 = G->time - E(e)->carry_letgo_time;
				t1 = E(e)->owner.bits ();
				F(OFS_RETURN) = qbi::vlen(E(e)->velocity);
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54247, "throw: %s %.2f s after %s threw it (%.0f u/s): it can hurt h..."), E(e)->classname.bits (), t0, E(QI(t1))->netname.bits (), F(OFS_RETURN)));
				// e.owner = world;
				Ent (e).set (&qfields::owner, G->world);
				// e.vr_throw_self = 2;
				Ent (e).set (&qfields::vr_throw_self, 2.0f);
				// }
			}
		}
		e = QBUILTINI(qb::findflags, e, fld::vr_throw_self, 1.0f);
	}
	// };
}

// vr_carry.qc:1252
float VR_Prop_Approach (int xProp, int xOther, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Approach, 7);
	float speed, towards, t6;
	glm::vec3 c, n, d;
	// vector c = 0.5 * (xProp.absmin + xProp.absmax);
	c = 0.5f * (E(xProp)->absmin + E(xProp)->absmax);
	// n_x = min(max(c_x, xOther.absmin_x), xOther.absmax_x);
	n.x = qbi::min_(qbi::max_(c.x, E(xOther)->absmin.x), E(xOther)->absmax.x);
	// n_y = min(max(c_y, xOther.absmin_y), xOther.absmax_y);
	n.y = qbi::min_(qbi::max_(c.y, E(xOther)->absmin.y), E(xOther)->absmax.y);
	// n_z = min(max(c_z, xOther.absmin_z), xOther.absmax_z);
	n.z = qbi::min_(qbi::max_(c.z, E(xOther)->absmin.z), E(xOther)->absmax.z);
	// vector d = n - c;
	d = n - c;
	// if(vlen(d) < 1)
	t6 = qbi::vlen(d) < 1.0f;
	if (QI(t6))
	{
		// d = 0.5 * (xOther.absmin + xOther.absmax) - c;
		d = (0.5f * (E(xOther)->absmin + E(xOther)->absmax)) - c;
	}
	// if(vlen(d) < 0.001)
	t6 = qbi::vlen(d) < 0.00100000005f;
	if (QI(t6))
	{
		// return vlen(xVel);
		return qbi::vlen(xVel);
	}
	// float speed = vlen(xVel);
	speed = qbi::vlen(xVel);
	// float towards = xVel * normalize(d);
	towards = qdot(xVel, qbi::normalize(d));
	// if(towards <= 0 || speed <= 0)
	if ((towards <= 0.0f) || (speed <= 0.0f))
	{
		// return towards;
		return towards;
	}
	// return speed * (0.5 + 0.5 * towards / speed);
	return speed * (0.5f + ((0.5f * towards) / speed));
}

// vr_carry.qc:1279
float VR_Prop_ImpactWeight (float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_ImpactWeight, 2);
	float k, ref, t0;
	// float k = max(0, cvar_hget(cvarh_vr_prop_impact_weight_curve));
	k = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_prop_impact_weight_curve));
	// if(k == 0 || xMass <= 0)
	if ((k == 0.0f) || (xMass <= 0.0f))
	{
		// return 1;
		return 1.0f;
	}
	// float ref = max(0.01, cvar_hget(cvarh_vr_prop_impact_weight_ref));
	ref = qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_prop_impact_weight_ref));
	// return min(pow(xMass / ref, k), max(0.01, cvar_hget(cvarh_vr_prop_impact_weight_max)));
	QBUILTIN(qb::pow, xMass / ref, k);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_prop_impact_weight_max);
	F(OFS_RETURN) = qbi::max_(0.00999999978f, F(OFS_RETURN));
	return qbi::min_(t0, F(OFS_RETURN));
}

// vr_carry.qc:1292
float VR_Prop_Flung (float xSpeed, float xOwnSpeed, float xTouch)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Flung, 2);
	float t2 = F(77533); // (read before written on a path: the VM's slot)
	float freshTouch, mass, least, threshold, falling, weapon, base, ternary, ternary_77518, own, ternary_77520, speedMult, weightMult, dmg, ternary_77524, pop, t0, t1;
	int t3 = I(77534); // (read before written on a path: the VM's slot)
	int holder, attacker, ternary_77525, struck;
	glm::vec3 relative, flat, flight;
	// QVR: a crucified zombie on its wall hit hard enough comes off it (vr_crucified.cpp); then struck as any monster
	if (qc::VR_Cruc_OnWall(G->other.ofs ()))
	{
		qc::VR_Cruc_PropHit(xSpeed, xOwnSpeed, xTouch);
	}
	// if(!cvar_hget(cvarh_vr_prop_impact_damage) || other == world || !other.takedamage || other == self ||
	t0 = !qbi::cvar_hget(G->cvarh_vr_prop_impact_damage);
	t1 = G->other == G->world;
	t0 = (t0 || t1) || !E(G->other)->takedamage;
	t1 = G->other == G->self;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// !(other.flags & FL_MONSTER || (other.classname == "player" && cvar_hget(cvarh_vr_prop_impact_players)) ||
		t1 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
		t2 = t1 != 0.0f;
		if (!QI(t2))
		{
			t2 = QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")) && qbi::cvar_hget(G->cvarh_vr_prop_impact_players);
		}
		t1 = t1 || t2;
		if (!QI(t1))
		{
			// VR_Crate_Is(other)))
			F(OFS_RETURN) = qc::VR_Crate_Is(G->other.ofs ());
		}
		t1 = !(t1 || F(OFS_RETURN));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float freshTouch = other == self.vr_gib_bornin &&
	t0 = G->other == E(G->self)->vr_gib_bornin;
	if (QI(t0))
	{
		// (time < self.vr_gib_bornin_t + 0.1 || (time < self.vr_gib_made + VR_GIB_BORNIN_FLIGHT && self.carry_letgo == world));
		t1 = G->time < (E(G->self)->vr_gib_bornin_t + 0.100000001f);
		if (!QI(t1))
		{
			t2 = G->time < (E(G->self)->vr_gib_made + G->VR_ATT_DAGGER_);
			if (QI(t2))
			{
				t3 = QI(E(G->self)->carry_letgo == G->world);
			}
			t2 = t2 && QF(t3);
		}
		t1 = t1 || t2;
	}
	freshTouch = t0 && t1;
	// if(self.vr_gib && (time < self.vr_gib_made + max(0, cvar_hget(cvarh_vr_gib_spawn_harmless)) || freshTouch))
	t0 = E(G->self)->vr_gib;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->vr_gib_made;
		t1 = t1 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_gib_spawn_harmless));
		t1 = (G->time < t1) || freshTouch;
	}
	if (t0 && t1)
	{
		// if(other == self.vr_gib_bornin || self.vr_gib_bornin == world || (other.flags & FL_CLIENT))
		t0 = G->other == E(G->self)->vr_gib_bornin;
		if (!QI(t0))
		{
			t1 = E(G->self)->vr_gib_bornin == G->world;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			t1 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
		}
		if (t0 || t1)
		{
			// self.vr_gib_bornin = other; // (one: a player before a monster)
			game::self ().set (&qfields::vr_gib_bornin, G->other);
			// self.vr_gib_bornin_t = time;
			game::self ().set (&qfields::vr_gib_bornin_t, G->time);
		}
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("prop: %s made %.2f s ago met %s: no harm yet (vr_gib_spawn_harmless)\n", self.classname,
		t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
		if (QI(t0))
		{
			// time - self.vr_gib_made, other.classname));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54248, "prop: %s made %.2f s ago met %s: no harm yet (vr_gib_spawn_h..."), E(G->self)->classname.bits (), G->time - E(G->self)->vr_gib_made, E(G->other)->classname.bits ()));
		}
		// vr_fling_gibspared++;
		G->vr_fling_gibspared = G->vr_fling_gibspared + 1.0f;
		// return FALSE;
		return 0.0f;
	}
	// if((self.throwhit == QVR_THROWHIT_NEVER_HIT && VR_Throw_Thrower(self) != world) || self.carry_player != world ||
	t0 = E(G->self)->throwhit == G->cVR_OffHand;
	if (QI(t0))
	{
		I(OFS_RETURN) = qc::VR_Throw_Thrower(G->self.ofs ());
		t1 = I(OFS_RETURN) != G->world.ofs ();
	}
	t0 = t0 && t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->carry_player != G->world;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// self.fg_state != 0 ||
		t1 = E(G->self)->fg_state != 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// (self.vr_gib && !self.vr_rigid) || time < self.vr_fling_hit + VR_FLING_REHIT)
		t1 = E(G->self)->vr_gib;
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = !E(G->self)->vr_rigid;
		}
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = G->time < (E(G->self)->vr_fling_hit + G->cVR_Forcegrab_AfterFoe);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float mass = VR_Thrown_Mass(self);
	mass = qc::VR_Thrown_Mass(G->self.ofs ());
	// float least = max(1, cvar_hget(cvarh_vr_prop_impact_min_speed) * VRMetersToUnits());
	t0 = qbi::cvar_hget(G->cvarh_vr_prop_impact_min_speed);
	t0 = t0 * qc::VRMetersToUnits();
	least = qbi::max_(1.0f, t0);
	// if(mass < cvar_hget(cvarh_vr_prop_impact_min_mass))
	t0 = mass < qbi::cvar_hget(G->cvarh_vr_prop_impact_min_mass);
	if (QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float threshold = least * VR_Thrown_Lenient(self);
	threshold = least * qc::VR_Thrown_Lenient(G->self.ofs ());
	// if(xTouch)
	if (xTouch != 0.0f)
	{
		// vector relative = self.velocity - other.velocity;
		relative = E(G->self)->velocity - E(G->other)->velocity;
		// if(vlen(self.velocity) < threshold * 0.99 || vlen(relative) < threshold * 0.99)
		t0 = qbi::vlen(E(G->self)->velocity) < (threshold * 0.99000001f);
		if (!QI(t0))
		{
			t1 = qbi::vlen(relative) < (threshold * 0.99000001f);
		}
		if (t0 || t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// xSpeed = VR_Prop_Approach(self, other, relative);
		xSpeed = qc::VR_Prop_Approach(G->self.ofs (), G->other.ofs (), relative);
		// xOwnSpeed = VR_Prop_Approach(self, other, self.velocity);
		xOwnSpeed = qc::VR_Prop_Approach(G->self.ofs (), G->other.ofs (), E(G->self)->velocity);
	}
	// if(min(xSpeed, xOwnSpeed) < threshold)
	t0 = qbi::min_(xSpeed, xOwnSpeed) < threshold;
	if (QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity holder = VR_Grapple_PropHolder(self);
	holder = qc::VR_Grapple_PropHolder(G->self.ofs ());
	// if(self.vr_wp_wearer && other == self.vr_wp_wearer && time < self.vr_monster_drop + 1)
	t0 = E(G->self)->vr_wp_wearer.bits ();
	if (QI(t0))
	{
		t1 = G->other == E(G->self)->vr_wp_wearer;
	}
	if ((t0 && t1) && G->time < (E(G->self)->vr_monster_drop + 1.0f))
	{
		// return FALSE; // (a worn backpack just torn off its wearer, vr_wornpack.qc: not flung into it)
		return 0.0f;
	}
	// if((other.flags & FL_CLIENT) && self.vr_monster_drop > 0)
	t0 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->vr_monster_drop > 0.0f;
	}
	if (t0 && t1)
	{
		// if(time < self.vr_monster_drop + max(0, cvar_hget(cvarh_vr_prop_drop_grace)))
		t0 = E(G->self)->vr_monster_drop;
		t0 = t0 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_prop_drop_grace));
		if (G->time < t0)
		{
			// if(cvar_hget(cvarh_developer)) dprint(sprintf("prop: %s a monster dropped %.2f s ago met %s: no harm yet (vr_prop_drop_grace)\n", self.classname,
			t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
			if (QI(t0))
			{
				// time - self.vr_monster_drop, other.netname));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54250, "prop: %s a monster dropped %.2f s ago met %s: no harm yet (v..."), E(G->self)->classname.bits (), G->time - E(G->self)->vr_monster_drop, E(G->other)->netname.bits ()));
			}
			// vr_fling_dropspared++;
			G->vr_fling_dropspared = G->vr_fling_dropspared + 1.0f;
			// return FALSE;
			return 0.0f;
		}
		// vector flat = self.velocity;
		flat = E(G->self)->velocity;
		// flat_z = 0;
		flat.z = 0.0f;
		// float falling = self.velocity_z < 0 && -self.velocity_z >= vlen(flat);
		t0 = E(G->self)->velocity.z < 0.0f;
		if (QI(t0))
		{
			t1 = 0.0f - E(G->self)->velocity.z;
			t1 = t1 >= qbi::vlen(flat);
		}
		falling = t0 && t1;
		// if(cvar_hget(cvarh_vr_prop_drop_falls_only) && !falling && self.carry_letgo == world && holder == world)
		t0 = qbi::cvar_hget(G->cvarh_vr_prop_drop_falls_only);
		t1 = !falling;
		t0 = (t0 && t1) && E(G->self)->carry_letgo == G->world;
		t1 = holder == G->world.ofs ();
		if (t0 && t1)
		{
			// if(cvar_hget(cvarh_developer)) dprint(sprintf("prop: %s a monster dropped met %s at %v, not falling nor thrown: no harm (vr_prop_drop_falls_only)\n",
			t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
			if (QI(t0))
			{
				// self.classname, other.netname, self.velocity));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54251, "prop: %s a monster dropped met %s at %v, not falling nor thr..."), E(G->self)->classname.bits (), E(G->other)->netname.bits (), E(G->self)->velocity));
			}
			// vr_fling_dropspared++;
			G->vr_fling_dropspared = G->vr_fling_dropspared + 1.0f;
			// return FALSE;
			return 0.0f;
		}
		// if(other == holder || (other == self.carry_letgo &&
	}
	t0 = G->other.ofs () == holder;
	if (!QI(t0))
	{
		t1 = G->other == E(G->self)->carry_letgo;
		if (QI(t1))
		{
			// (self.vr_letgo_fall || time < self.carry_letgo_time + max(0, cvar_hget(cvarh_vr_throw_self_grace)))))
			t2 = E(G->self)->vr_letgo_fall;
			t3 = QI(t2 != 0.0f);
			if (!t3)
			{
				t3 = QI(E(G->self)->carry_letgo_time);
				t3 = QI(QF(t3) + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_throw_self_grace)));
				t3 = QI(G->time < QF(t3));
			}
			t2 = t2 || QF(t3);
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity attacker = holder;
	attacker = holder;
	// if(attacker == world && (self.owner.flags & FL_MONSTER) && self.owner.health > 0)
	t0 = attacker == G->world.ofs ();
	if (QI(t0))
	{
		t1 = (float)((int)E(E(G->self)->owner)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(E(G->self)->owner)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// attacker = self.owner; // (a monster threw it: a grunt's thrown thing, its own credit for infighting)
		attacker = E(G->self)->owner.ofs ();
	}
	// if(attacker == world && self.vr_impulse_by != world && time < self.vr_impulse_t + VR_FLING_CREDIT)
	t0 = attacker == G->world.ofs ();
	if (QI(t0))
	{
		t1 = E(G->self)->vr_impulse_by != G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = G->time < (E(G->self)->vr_impulse_t + G->MOVETYPE_BOUNCE_);
	}
	if (t0 && t1)
	{
		// attacker = self.vr_impulse_by; // (a blast flung it: its owner's, for kills and infighting)
		attacker = E(G->self)->vr_impulse_by.ofs ();
	}
	// if(attacker == world && self.carry_letgo != world && time < self.carry_letgo_time + VR_FLING_CREDIT)
	t0 = attacker == G->world.ofs ();
	if (QI(t0))
	{
		t1 = E(G->self)->carry_letgo != G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = G->time < (E(G->self)->carry_letgo_time + G->MOVETYPE_BOUNCE_);
	}
	if (t0 && t1)
	{
		// attacker = self.carry_letgo;
		attacker = E(G->self)->carry_letgo.ofs ();
	}
	// float weapon = self.classname == "thrown_weapon";
	weapon = QCPP_SEQ(E(G->self)->classname, QSTR(53762, "thrown_weapon"));
	// float base = weapon ? GetThrownWeaponBaseDamage(self) : 0;
	if (weapon != 0.0f)
	{
		t0 = qc::GetThrownWeaponBaseDamage(G->self.ofs ());
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	base = ternary;
	// if(!base)
	if (!QI(base))
	{
		// base = cvar_hget(self.vr_gib ? cvarh_vr_gib_throw_damage : cvarh_vr_carry_throw_damage);
		if (E(G->self)->vr_gib != 0.0f)
		{
			ternary_77518 = G->cvarh_vr_gib_throw_damage;
		}
		else
		{
			ternary_77518 = G->cvarh_vr_carry_throw_damage;
		}
		base = qbi::cvar_hget(ternary_77518);
	}
	// float own = weapon ? weaponvalue(self.model, "w_throwdmg") : propvalue(self, "throw_dmg");
	if (weapon != 0.0f)
	{
		t0 = QBUILTINF(qb::weaponvalue, E(G->self)->model.bits (), QSTR(54240, "w_throwdmg"));
		ternary_77520 = t0;
	}
	else
	{
		ternary_77520 = QBUILTINF(qb::propvalue, G->self, QSTR(54241, "throw_dmg"));
	}
	own = ternary_77520;
	// float speedMult = min(xSpeed / least, max(0, cvar_hget(cvarh_vr_prop_impact_speed_max)));
	t0 = xSpeed / least;
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_prop_impact_speed_max);
	speedMult = qbi::min_(t0, qbi::max_(0.0f, F(OFS_RETURN)));
	// float weightMult = VR_Prop_ImpactWeight(mass);
	weightMult = qc::VR_Prop_ImpactWeight(mass);
	// float dmg = base * own * cvar_hget(cvarh_vr_prop_impact_mult) * speedMult * weightMult;
	t0 = base * own;
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_prop_impact_mult);
	dmg = (t0 * speedMult) * weightMult;
	// if(dmg <= 0)
	if (dmg <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// self.vr_fling_hit = time;
	game::self ().set (&qfields::vr_fling_hit, G->time);
	// if(self.vr_monster_drop > 0 && (other.flags & FL_CLIENT))
	if (E(G->self)->vr_monster_drop > 0.0f && (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_))
	{
		// vr_fling_drophits++;
		G->vr_fling_drophits = G->vr_fling_drophits + 1.0f;
	}
	// if(self.vr_gib)
	if (E(G->self)->vr_gib != 0.0f)
	{
		// vr_fling_gibhits++;
		G->vr_fling_gibhits = G->vr_fling_gibhits + 1.0f;
	}
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("prop: flung %s (%.1f kg, a gib made %.2f s ago) into %s at %.0f u/s (its own %.0f): %.1f damage", self.classname,
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		// self.vr_gib ? time - self.vr_gib_made : -1,
		if (E(G->self)->vr_gib != 0.0f)
		{
			ternary_77524 = G->time - E(G->self)->vr_gib_made;
		}
		else
		{
			ternary_77524 = -1.0f;
			// other.classname, xSpeed, xOwnSpeed, dmg));
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54252, "prop: flung %s (%.1f kg, a gib made %.2f s ago) into %s at %..."), E(G->self)->classname.bits (), mass, ternary_77524, E(G->other)->classname.bits (), xSpeed, xOwnSpeed, dmg));
	}
	// if(cvar_hget(cvarh_developer)) dprint(sprintf(" (base %.1f x%.2f, speed x%.2f, weight x%.2f), by %s\n", base, own, speedMult, weightMult,
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		// attacker == world ? "nobody" : attacker.netname));
		if (attacker == G->world.ofs ())
		{
			ternary_77525 = QSTR(54254, "nobody");
		}
		else
		{
			ternary_77525 = E(attacker)->netname.id ();
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54253, " (base %.1f x%.2f, speed x%.2f, weight x%.2f), by %s\n"), base, own, speedMult, weightMult, ternary_77525));
	}
	// VR_SoundVaried(self, CHAN_AUTO, "fisthit.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(G->self.ofs (), G->cVR_OffHand, QSTR(53746, "fisthit.wav"), 1.0f, G->TRUE_);
	// VR_Blunt_HitLayer(self, CHAN_AUTO, other);
	qc::VR_Blunt_HitLayer(G->self.ofs (), G->cVR_OffHand, G->other.ofs ());
	// spawn_touchblood(dmg); // (splinters off a crate: spawn_touchblood)
	qc::spawn_touchblood(dmg);
	// float pop = VR_Dismember_ThrownArm(other, self, attacker, dmg); // VR: a heavy blunt thing at the head pops it if it kills (vr_decap.qc)
	pop = qc::VR_Dismember_ThrownArm(G->other.ofs (), G->self.ofs (), attacker, dmg);
	// vector flight = self.velocity;
	flight = E(G->self)->velocity;
	// entity struck = other;
	struck = G->other.ofs ();
	// VR_Decap_Damage(other, self, attacker, dmg, pop);
	qc::VR_Decap_Damage(G->other.ofs (), G->self.ofs (), attacker, dmg, pop);
	// if(struck.health > 0) // (whoever moved it, or nothing: a drop's momentum unbalances as a throw's)
	if (E(struck)->health > 0.0f)
	{
		// VR_HitStagger_Throw(struck, attacker, flight, mass, xSpeed, dmg);
		qc::VR_HitStagger_Throw(struck, attacker, flight, mass, xSpeed, dmg);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_carry.qc:1446
void VR_Carry_Throw (int xBox, glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Throw, 6);
	float t1 = F(78626); // (read before written on a path: the VM's slot)
	float ternary;
	int t0;
	// xBox.velocity = v;
	Ent (xBox).set (&qfields::velocity, v);
	// xBox.vr_throw_2h = 0; // (VR_Carry_Release: 1 thrown with both hands)
	Ent (xBox).set (&qfields::vr_throw_2h, 0.0f);
	// dprint("carry: thrown at "); dprint(vtos(v)); dprint(" ("); dprint(ftos(vlen(v))); dprint(" u/s), spin ");
	QBUILTIN(qb::dprint, QSTR(54255, "carry: thrown at "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, v));
	QBUILTIN(qb::dprint, QSTR(54256, " ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::vlen(v)));
	QBUILTIN(qb::dprint, QSTR(54257, " u/s), spin "));
	// dprint(vtos(xBox.vr_spin)); dprint("\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(xBox)->vr_spin));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if(cvar_hget(cvarh_vr_throw_gravity) > 0 && cvar_hget(cvarh_sv_gravity) > 0)
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_throw_gravity) > 0.0f);
	if (t0)
	{
		t1 = qbi::cvar_hget(G->cvarh_sv_gravity) > 0.0f;
	}
	if (QF(t0) && t1)
	{
		// xBox.gravity = VR_Throw_GravityScale();
		F(OFS_RETURN) = qc::VR_Throw_GravityScale();
		Ent (xBox).set (&qfields::gravity, F(OFS_RETURN));
	}
	// if(vlen(v) > VR_THROW_MISSILE_SPEED * VR_Thrown_Lenient(xBox))
	t0 = QI(qbi::vlen(v));
	F(OFS_RETURN) = qc::VR_Thrown_Lenient(xBox);
	if (QF(t0) > (G->VR_THROW_MISSILE_SPEED_ * F(OFS_RETURN)))
	{
		// xBox.throwhit = QVR_THROWHIT_NEVER_HIT;
		Ent (xBox).set (&qfields::throwhit, 0.0f);
		// xBox.throwdmgspeed = VR_Throw_DmgSpeed();
		F(OFS_RETURN) = qc::VR_Throw_DmgSpeed();
		Ent (xBox).set (&qfields::throwdmgspeed, F(OFS_RETURN));
		// xBox.carry_thrown = time;
		Ent (xBox).set (&qfields::carry_thrown, G->time);
		// if(xBox.takedamage == DAMAGE_NO)
		if (E(xBox)->takedamage == G->cVR_OffHand)
		{
			// SetThrownWeaponDealDamage(xBox, TRUE); // (.health: not of a thing with health of its own, an explosive box)
			qc::SetThrownWeaponDealDamage(xBox, G->TRUE_);
		}
		// SetThrownWeaponBaseDamage(xBox, cvar_hget(xBox.vr_gib ? cvarh_vr_gib_throw_damage : cvarh_vr_carry_throw_damage));
		if (E(xBox)->vr_gib != 0.0f)
		{
			ternary = G->cvarh_vr_gib_throw_damage;
		}
		else
		{
			ternary = G->cvarh_vr_carry_throw_damage;
		}
		F(OFS_RETURN) = qbi::cvar_hget(ternary);
		qc::SetThrownWeaponBaseDamage(xBox, F(OFS_RETURN));
		// xBox.owner = self;
		Ent (xBox).set (&qfields::owner, G->self);
		// xBox.vr_letgo_fall = 0;
		Ent (xBox).set (&qfields::vr_letgo_fall, 0.0f);
		// VR_Throw_SelfStart(xBox, self); // (it spares you only for vr_throw_self_grace)
		qc::VR_Throw_SelfStart(xBox, G->self.ofs ());
		// };
		return;
	}
	// xBox.owner = world;
	Ent (xBox).set (&qfields::owner, G->world);
	// xBox.vr_throw_self = 0;
	Ent (xBox).set (&qfields::vr_throw_self, 0.0f);
	// xBox.vr_letgo_fall = (xBox.carry_letgo != world);
	Ent (xBox).set (&qfields::vr_letgo_fall, E(xBox)->carry_letgo != G->world);
	// };
}

// vr_carry.qc:1489
glm::vec3 VR_Carry_ThrowVel (int xBox, glm::vec3 xVel, glm::vec3 xFlick, float xHands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_ThrowVel, 3);
	glm::vec3 v, v0;
	// vector v = throwvelocity(xVel, xFlick, propvalue(xBox, "mass"), xHands) * VRMetersToUnits() * cvar_hget(cvarh_vr_carry_throw_mult);
	QBUILTIN(qb::propvalue, xBox, QSTR(54238, "mass"));
	v0 = QBUILTINV(qb::throwvelocity, xVel, xFlick, F(OFS_RETURN), xHands);
	v0 = v0 * qc::VRMetersToUnits();
	v = v0 * qbi::cvar_hget(G->cvarh_vr_carry_throw_mult);
	// return v * propvalue(xBox, "throw"); // a heavy thing leaves the hand slower
	v0 = v * QBUILTINF(qb::propvalue, xBox, QSTR(54258, "throw"));
	return v0;
}

// vr_carry.qc:1495
void VR_Carry_Release (float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Release, 4);
	const Ent self = game::self ();
	float t1 = F(77519); // (read before written on a path: the VM's slot)
	float hands, throwGravity, t0, t4;
	glm::vec3 refNow, ternary, throwVel, v, startAt, v12, v13;
	// float hands = 1;
	hands = 1.0f;
	// if(!xBox.carry_2h && xBox.carry_2h_end > 0 && time - xBox.carry_2h_end < 1)
	t0 = !E(xBox)->carry_2h;
	if (QI(t0))
	{
		t1 = E(xBox)->carry_2h_end > 0.0f;
	}
	if ((t0 && t1) && (G->time - E(xBox)->carry_2h_end) < 1.0f)
	{
		// dprint(sprintf("throw: a prop held in both hands until %.3f s ago\n", time - xBox.carry_2h_end));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54259, "throw: a prop held in both hands until %.3f s ago\n"), G->time - E(xBox)->carry_2h_end));
	}
	// if(xBox.carry_2h || VR_Throw_2hRecent(xBox.carry_2h_end))
	t0 = E(xBox)->carry_2h;
	if (!(t0 != 0.0f))
	{
		F(OFS_RETURN) = qc::VR_Throw_2hRecent(E(xBox)->carry_2h_end);
	}
	if (t0 || F(OFS_RETURN))
	{
		// hands = 2;
		hands = 2.0f;
	}
	// vector refNow = hands == 2 ? (xBox.absmin + xBox.absmax) * 0.5 : VRGetHandPos(xHand);
	if (hands == 2.0f)
	{
		ternary = (E(xBox)->absmin + E(xBox)->absmax) * 0.5f;
	}
	else
	{
		ternary = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
	}
	refNow = ternary;
	// VR_Hand_Release(self, xHand, "letgo");
	qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54260, "letgo"));
	// vector throwVel = VRGetHandThrowVel(xHand);
	throwVel = (self->handthrowvel * float(xHand != G->cVR_OffHand)) + (self->offhandthrowvel * float(xHand == G->cVR_OffHand));
	// vector v = VR_Carry_ThrowVel(xBox, throwVel, VRGetHandThrowFlick(xHand), hands);
	v = qc::VR_Carry_ThrowVel(xBox, throwVel, (self->handthrowflick * float(xHand != G->cVR_OffHand)) + (self->offhandthrowflick * float(xHand == G->cVR_OffHand)), hands);
	// float throwGravity = VR_Throw_Gravity();
	throwGravity = qc::VR_Throw_Gravity();
	// vector startAt = VR_Throw_BackProject(self, xHand, xBox.origin, refNow, v, xBox.mins, xBox.maxs, throwGravity);
	startAt = qc::VR_Throw_BackProject(G->self.ofs (), xHand, E(xBox)->origin, refNow, v, E(xBox)->mins, E(xBox)->maxs, throwGravity);
	// if(startAt != xBox.origin)
	if (qvne(startAt, E(xBox)->origin))
	{
		// vr_throw_vel, vlen(vr_throw_vel)));
		F(OFS_RETURN) = qbi::vlen(G->vr_throw_vel);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54261, "carry: released %.3f s ago: from %v, %v (%.0f u/s) by now\n"), G->vr_throw_age, startAt, G->vr_throw_vel, F(OFS_RETURN)));
	}
	// v = vr_throw_vel;
	v = G->vr_throw_vel;
	// setorigin(xBox, startAt);
	QBUILTIN(qb::setorigin, xBox, startAt);
	// VR_Carry_Loose(xBox);
	qc::VR_Carry_Loose(xBox);
	// v = VRThrowAssist(self, xBox.origin, v, throwGravity);
	v = qc::VRThrowAssist(G->self.ofs (), E(xBox)->origin, v, throwGravity);
	// xBox.vr_spin = VR_Throw_Spin(VRThrowSpinCapped(VRGetHandAVel(xHand)), propvalue(xBox, "mass"), hands);
	QSETV(OFS_RETURN, qc::VRThrowSpinCapped((self->handavel * float(xHand != G->cVR_OffHand)) + (self->offhandavel * float(xHand == G->cVR_OffHand))));
	v12 = QV(OFS_RETURN);
	QBUILTIN(qb::propvalue, xBox, QSTR(54238, "mass"));
	QSETV(OFS_RETURN, qc::VR_Throw_Spin(v12, F(OFS_RETURN), hands));
	Ent (xBox).set (&qfields::vr_spin, QV(OFS_RETURN));
	// VR_Carry_Throw(xBox, v);
	qc::VR_Carry_Throw(xBox, v);
	// xBox.vr_throw_2h = hands == 2; // (its hits hurt vr_throw_2h_damage times more)
	Ent (xBox).set (&qfields::vr_throw_2h, hands == 2.0f);
	// xBox.velocity = xBox.velocity + self.velocity * VR_Throw_Inherit(self);
	v12 = E(xBox)->velocity;
	v13 = self->velocity;
	v13 = v13 * qc::VR_Throw_Inherit(G->self.ofs ());
	Ent (xBox).set (&qfields::velocity, v12 + v13);
	// if(self.velocity != '0 0 0')
	if (qvne(self->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// dprint(sprintf("carry: with your motion (%.0f u/s): %v (%.0f u/s)\n", vlen(self.velocity), xBox.velocity,
		F(OFS_RETURN) = qbi::vlen(self->velocity);
		// vlen(xBox.velocity)));
		t4 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::vlen(E(xBox)->velocity);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54262, "carry: with your motion (%.0f u/s): %v (%.0f u/s)\n"), t4, E(xBox)->velocity, F(OFS_RETURN)));
	}
	// if(hands == 2)
	if (hands == 2.0f)
	{
		// VR_Throw_TwoHanded(self, xBox);
		qc::VR_Throw_TwoHanded(G->self.ofs (), xBox);
	}
	// VR_Crate_SlamReleased(xBox, hands); // a crate or barrel let go of from over the head (vr_crates.qc)
	qc::VR_Crate_SlamReleased(xBox, hands);
	// xBox.vr_gib_handspeed = vlen(throwVel); // (a hard throw bursts it on a wall, however heavy: VR_Gib_HardThrow)
	F(OFS_RETURN) = qbi::vlen(throwVel);
	Ent (xBox).set (&qfields::vr_gib_handspeed, F(OFS_RETURN));
	// VR_Gib_Released(xBox, vlen(v), xHand); // a gib or head thrown hard bursts on a wall, softer may stick
	F(OFS_RETURN) = qbi::vlen(v);
	qc::VR_Gib_Released(xBox, F(OFS_RETURN), xHand);
	// VR_Grenade_Released(xBox, xHand); // a live grenade is the player's (vr_grenade.qc)
	qc::VR_Grenade_Released(xBox, xHand);
	// };
}

// vr_carry.qc:1561
void VR_CollectFx_Note (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CollectFx_Note, 5);
	// vr_cfx_ent = e;
	G->vr_cfx_ent = Ent (e);
	// vr_cfx_model = e.modelindex;
	G->vr_cfx_model = E(e)->modelindex;
	// vr_cfx_org = e.origin;
	G->vr_cfx_org = E(e)->origin;
	// vr_cfx_ang = e.angles;
	G->vr_cfx_ang = E(e)->angles;
	// };
}

// vr_carry.qc:1570
void VR_CollectFx_Send (float xHand, int e, float hotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CollectFx_Send, 1);
	const Ent self = game::self ();
	float t4 = F(78684); // (read before written on a path: the VM's slot)
	float ternary, t5;
	bool t3;
	// if(!hotspot)
	if (!QI(hotspot))
	{
		// hotspot = xHand == cVR_OffHand ? self.offhand_hotspot : self.mainhand_hotspot;
		if (xHand == G->cVR_OffHand)
		{
			ternary = self->offhand_hotspot;
		}
		else
		{
			ternary = self->mainhand_hotspot;
		}
		hotspot = ternary;
	}
	// if(e != vr_cfx_ent || !vr_cfx_model ||
	t3 = (e != G->vr_cfx_ent.ofs ()) || (!G->vr_cfx_model);
	if (!t3)
	{
		// !(isHolsterHotspot(hotspot) || hotspot == QVR_HS_GRENADE_POUCH || hotspot == QVR_HS_AMMO_POUCH ||
		t5 = ((hotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (hotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) * (hotspot != G->AID_PLASMA_);
		t4 = t5 || (hotspot == G->IID_WETSUIT_);
		t4 = t4 || (hotspot == G->IID_EMPATHY_SHIELDS_);
		// hotspot == QVR_CFX_INTO_HAND))
		t4 = !(t4 || (hotspot == G->QVR_CFX_INTO_HAND_));
	}
	if (t3 || t4)
	{
		// return;
		return;
	}
	// collectfx(xHand, e, hotspot, vr_cfx_model, vr_cfx_org, vr_cfx_ang);
	QBUILTIN(qb::collectfx, xHand, e, hotspot, G->vr_cfx_model, G->vr_cfx_org, G->vr_cfx_ang);
	// vr_cfx_ent = world;
	G->vr_cfx_ent = G->world;
	// };
}

// vr_carry.qc:1590
float VR_Carry_IsCollectable (int e, float xBackpack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_IsCollectable, 2);
	float t0;
	int t1 = I(78684); // (read before written on a path: the VM's slot)
	// if(e == world || e.model == string_null || e.vr_wearable || e.vr_pickup_obj || e.vr_gib)
	t0 = e == G->world.ofs ();
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(e)->model, G->string_null));
	}
	t0 = t0 || QF(t1);
	t0 = t0 || E(e)->vr_wearable;
	t0 = t0 || E(e)->vr_pickup_obj;
	if (t0 || E(e)->vr_gib)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.carry_use == BackpackTouch)
	if (E(e)->carry_use == G->BackpackTouch)
	{
		// return xBackpack;
		return xBackpack;
	}
	// return VR_Reload_IsAmmoBox(e) || e.classname == "item_health" || e.carry_use == health_touch ||
	t0 = qc::VR_Reload_IsAmmoBox(e);
	t1 = QI(t0 != 0.0f);
	if (!t1)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(54263, "item_health")));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(e)->carry_use == G->health_touch);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		// e.carry_use == MGH_horde_health_touch;
		t1 = QI(E(e)->carry_use == G->MGH_horde_health_touch);
	}
	return t0 || QF(t1);
}

// vr_carry.qc:1605
void VR_Carry_ItemsFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_ItemsFrame, 4);
	const Ent self = game::self ();
	float ternary, ternary_77502;
	int a, b;
	// entity a = self.offhand_held;
	a = self->offhand_held.ofs ();
	// entity b = self.mainhand_held;
	b = self->mainhand_held.ofs ();
	// self.vr_carry_items = ((a != b && VR_Carry_IsCollectable(a, TRUE)) ? 1 : 0) +
	if (a != b && qc::VR_Carry_IsCollectable(a, G->TRUE_))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
		// ((a != b && VR_Carry_IsCollectable(b, TRUE)) ? 2 : 0);
	}
	if (a != b && qc::VR_Carry_IsCollectable(b, G->TRUE_))
	{
		ternary_77502 = 2.0f;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	self.set (&qfields::vr_carry_items, ternary + ternary_77502);
	// };
}

// vr_carry.qc:1615
void VR_Carry_FullCue (float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FullCue, 4);
	const Ent self = game::self ();
	// dprint(sprintf("carry: full up (%s, hand %g)\n", xBox.classname, xHand));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54264, "carry: full up (%s, hand %g)\n"), E(xBox)->classname.bits (), xHand));
	// if(!cvar_hget(cvarh_vr_carry_full_cue) || time < self.vr_carry_fullcue)
	if (!qbi::cvar_hget(G->cvarh_vr_carry_full_cue) || G->time < self->vr_carry_fullcue)
	{
		// return;
		return;
	}
	// self.vr_carry_fullcue = time + 0.4;
	self.set (&qfields::vr_carry_fullcue, G->time + 0.400000006f);
	// sound(self, VRGetHandChannel(xHand), "vr/pack_full.wav", 0.9, ATTN_NORM);
	qc::sound(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54265, "vr/pack_full.wav"), 0.899999976f, G->TRUE_);
	// VR_Haptic_PackFull(xHand);
	qc::VR_Haptic_PackFull(xHand);
	// };
}

// vr_carry.qc:1632
void VR_Carry_Take (float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Take, 2);
	int oldSelf, oldOther;
	// VR_CollectFx_Note(xBox);
	qc::VR_CollectFx_Note(xBox);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self.touchinghand = xHand;
	game::self ().set (&qfields::touchinghand, xHand);
	// xBox.handtouch_hand = xHand;
	Ent (xBox).set (&qfields::handtouch_hand, xHand);
	// xBox.handtouch_ent = self;
	Ent (xBox).set (&qfields::handtouch_ent, G->self);
	// other = self;
	G->other = G->self;
	// self = xBox;
	G->self = Ent (xBox);
	// xBox.solid = SOLID_NOT_BUT_TOUCHABLE; // pickups ignore non-solid items; it is held as one
	Ent (xBox).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// xBox.carry_use();
	QCALLD(E(xBox)->carry_use);
	// if(xBox.model != string_null)
	if (QI(QCPP_SNE(E(xBox)->model, G->string_null)))
	{
		// xBox.solid = SOLID_NOT; // not taken (full up): still held
		Ent (xBox).set (&qfields::solid, 0.0f);
	}
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// if(xBox.model == string_null) // taken (else: full up, still held)
	if (QCPP_SEQ(E(xBox)->model, G->string_null))
	{
		// VR_Hand_Release(self, xHand, "letgo");
		qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54260, "letgo"));
		// xBox.carry_player = world; // (a deathmatch item comes back: carried by no one)
		Ent (xBox).set (&qfields::carry_player, G->world);
		// VR_CollectFx_Send(xHand, xBox, vr_carry_take_into);
		qc::VR_CollectFx_Send(xHand, xBox, G->vr_carry_take_into);
	}
	// };
}

// vr_carry.qc:1663
float VR_Carry_On (int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_On, 2);
	float t0, t1;
	// return cvar_hget(cvarh_vr_carry) || !(xBox.flags & FL_ITEM);
	t0 = qbi::cvar_hget(G->cvarh_vr_carry);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = !(float)((int)E(xBox)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	return t0 || t1;
}

// vr_carry.qc:1672
float VR_Carry_AutoCollect (float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_AutoCollect, 2);
	float t2 = F(78688); // (read before written on a path: the VM's slot)
	float mode, flatObject, packs, t0, t1;
	// float mode = cvar_hget(cvarh_vr_carry_autocollect);
	mode = qbi::cvar_hget(G->cvarh_vr_carry_autocollect);
	// if(VR_FlatPlay(self) && mode < 1)
	t0 = qc::VR_FlatPlay(G->self.ofs ());
	if (t0 && (mode < 1.0f))
	{
		// mode = 1;
		mode = 1.0f;
	}
	// float flatObject = VR_FlatPlay(self) && xBox.model != string_null && xBox.vr_pickup_obj && xBox.vr_pickup_obj != QVR_PICKUPOBJ_WEAPON;
	t0 = qc::VR_FlatPlay(G->self.ofs ());
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SNE(E(xBox)->model, G->string_null);
	}
	t0 = t0 && t1;
	t1 = E(xBox)->vr_pickup_obj;
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(xBox)->vr_pickup_obj != G->VR_ATT_DAGGER_;
	}
	flatObject = t0 && t1;
	// float packs = mode >= 2 || (xBox.carry_fgcaught && cvar_hget(cvarh_vr_forcegrab_pack_collect) != 0);
	t0 = mode >= 2.0f;
	if (!QI(t0))
	{
		t1 = E(xBox)->carry_fgcaught;
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = qbi::cvar_hget(G->cvarh_vr_forcegrab_pack_collect) != 0.0f;
		}
		t1 = t1 && t2;
	}
	packs = t0 || t1;
	// if(!mode || xBox.carry_autotried || xBox.carry_2h || (!flatObject && !VR_Carry_IsCollectable(xBox, packs)))
	t0 = (!mode) || E(xBox)->carry_autotried;
	t1 = E(xBox)->carry_2h;
	if ((t0 || t1) || (!flatObject && !qc::VR_Carry_IsCollectable(xBox, packs)))
	{
		// return FALSE;
		return 0.0f;
	}
	// xBox.carry_autotried = TRUE;
	Ent (xBox).set (&qfields::carry_autotried, G->TRUE_);
	// vr_carry_take_into = QVR_CFX_INTO_HAND;
	G->vr_carry_take_into = G->QVR_CFX_INTO_HAND_;
	// VR_Carry_Take(xHand, xBox);
	qc::VR_Carry_Take(xHand, xBox);
	// vr_carry_take_into = 0;
	G->vr_carry_take_into = 0.0f;
	// if(xBox.model == string_null)
	if (QCPP_SEQ(E(xBox)->model, G->string_null))
	{
		// dprint(sprintf("carry: taken at once (hand %g)\n", xHand));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54266, "carry: taken at once (hand %g)\n"), xHand));
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Carry_FullCue(xHand, xBox);
	qc::VR_Carry_FullCue(xHand, xBox);
	// return FALSE;
	return 0.0f;
}

// vr_carry.qc:1709
float VR_Carry_AtHolster (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_AtHolster, 2);
	const Ent self = game::self ();
	float hotspot, ternary, t3, t4;
	// float hotspot = xHand == cVR_OffHand ? self.offhand_hotspot : self.mainhand_hotspot;
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->offhand_hotspot;
	}
	else
	{
		ternary = self->mainhand_hotspot;
	}
	hotspot = ternary;
	// return isHolsterHotspot(hotspot) || hotspot == QVR_HS_GRENADE_POUCH || hotspot == QVR_HS_AMMO_POUCH;
	t4 = ((hotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (hotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) * (hotspot != G->AID_PLASMA_);
	t3 = t4 || (hotspot == G->IID_WETSUIT_);
	return t3 || (hotspot == G->IID_EMPATHY_SHIELDS_);
}

// vr_carry.qc:1722
void VR_Carry_HoldGiven (int p, float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_HoldGiven, 2);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// p.vr_carry_given_main = xBox;
		Ent (p).set (&qfields::vr_carry_given_main, Ent (xBox));
		// };
		return;
	}
	// p.vr_carry_given_off = xBox;
	Ent (p).set (&qfields::vr_carry_given_off, Ent (xBox));
	// };
}

// vr_carry.qc:1736
float VR_Carry_GivenHeld (float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_GivenHeld, 2);
	const Ent self = game::self ();
	int given, ternary;
	// entity given = xHand == cVR_MainHand ? self.vr_carry_given_main : self.vr_carry_given_off;
	if (xHand == G->TRUE_)
	{
		ternary = self->vr_carry_given_main.ofs ();
	}
	else
	{
		ternary = self->vr_carry_given_off.ofs ();
	}
	given = ternary;
	// if(given == world)
	if (given == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// if(given == xBox && !VR_HandGrabUtil_IsHandGrabbing(self, xHand))
	if (given == xBox && !(((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Carry_HoldGiven(self, xHand, world);
	qc::VR_Carry_HoldGiven(G->self.ofs (), xHand, G->world.ofs ());
	// return FALSE;
	return 0.0f;
}

// vr_carry.qc:1751
void VR_Carry_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_HandFrame, 2);
	float t1 = F(77520); // (read before written on a path: the VM's slot)
	float t4 = F(77523); // (read before written on a path: the VM's slot)
	float takeMode, given, trigger, t0, t6, t7, t8;
	int box;
	glm::vec3 handRot, target, v6, v7;
	// VR_Corpse_StrikeFrame(xHand); // a blow on a corpse (vr_corpse_gib, combat.qc)
	qc::VR_Corpse_StrikeFrame(xHand);
	// entity box = VR_Carry_Held(self, xHand);
	box = qc::VR_Carry_Held(G->self.ofs (), xHand);
	// if(box != world && VR_Ragdoll_HandFrame(xHand, box))
	if (box != G->world.ofs () && qc::VR_Ragdoll_HandFrame(xHand, box))
	{
		// return; // (a ragdoll's limb: the engine moves it)
		return;
	}
	// if(box == world || (box.carry_2h && box == VR_Carry_Held(self, VRGetOtherHand(xHand))))
	t0 = box == G->world.ofs ();
	if (!QI(t0))
	{
		t1 = E(box)->carry_2h;
		if (t1 != 0.0f)
		{
			t4 = box == qc::VR_Carry_Held(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
		}
		t1 = t1 && t4;
	}
	if (t0 || t1)
	{
		// return; // (held in both hands: VR_Carry_TwoHandFrame)
		return;
	}
	// if(box.model == string_null || box.carry_player != self || self.health <= 0 || !VR_Carry_On(box))
	t0 = QCPP_SEQ(E(box)->model, G->string_null);
	if (!QI(t0))
	{
		t1 = E(box)->carry_player != G->self;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !qc::VR_Carry_On(box);
	}
	if (t0 || t1)
	{
		// dprint("carry: lost\n");
		QBUILTIN(qb::dprint, QSTR(54267, "carry: lost\n"));
		// VR_Hand_Release(self, xHand, "letgo");
		qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54260, "letgo"));
		// if(box.carry_player == self)
		if (E(box)->carry_player == G->self)
		{
			// VR_Carry_Loose(box);
			qc::VR_Carry_Loose(box);
		}
		// return;
		return;
	}
	// VR_Carry_KeepAlive(box);
	qc::VR_Carry_KeepAlive(box);
	// portal_carry(box, self, xHand, FALSE); // also before a release in this frame
	QBUILTIN(qb::portal_carry, box, G->self, xHand, G->cVR_OffHand);
	// if(VR_Carry_AutoCollect(xHand, box))
	t0 = qc::VR_Carry_AutoCollect(xHand, box) != 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// VR_Tips_Grabbed(box); // (still held: its GRABBED tips on it, once; the tutorial's keycard)
	qc::VR_Tips_Grabbed(box);
	// float takeMode = cvar_hget(cvarh_vr_carry_take);
	takeMode = qbi::cvar_hget(G->cvarh_vr_carry_take);
	// float given = VR_Carry_GivenHeld(xHand, box); // (every frame: the grip's press forgets it)
	given = qc::VR_Carry_GivenHeld(xHand, box);
	// if(!VR_HandGrabUtil_IsHandGrabbing(self, xHand) && !given)
	t0 = !(((!(!(float)((int)E(G->self)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(G->self)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand)));
	if (t0 && (!given))
	{
		// if(VR_HandGrenade_LetGo(xHand, box))
		t0 = qc::VR_HandGrenade_LetGo(xHand, box) != 0.0f;
		if (QI(t0))
		{
			// return;
			return;
		}
		// if(VR_Reload_LetGo(xHand, box) || VR_Reload_PouchTakesBox(xHand, box))
		t0 = qc::VR_Reload_LetGo(xHand, box);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			F(OFS_RETURN) = qc::VR_Reload_PouchTakesBox(xHand, box);
		}
		if (t0 || F(OFS_RETURN))
		{
			// return;
			return;
		}
		// if(box.vr_wearable)
		if (E(box)->vr_wearable != 0.0f)
		{
			// if(!VR_Armor_LetGo(xHand, box))
			t0 = qc::VR_Armor_LetGo(xHand, box);
			if (!QI(t0))
			{
				// dprint("carry: let go\n");
				QBUILTIN(qb::dprint, QSTR(54268, "carry: let go\n"));
				// VR_Carry_Release(xHand, box);
				qc::VR_Carry_Release(xHand, box);
			}
			// return;
			return;
		}
		// if(box.vr_pickup_obj == QVR_PICKUPOBJ_HOLSTER)
		if (E(box)->vr_pickup_obj == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if(VR_Carry_AtHolster(xHand) && !VR_Throw_2hRecent(box.carry_2h_end))
			t0 = qc::VR_Carry_AtHolster(xHand);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = !qc::VR_Throw_2hRecent(E(box)->carry_2h_end);
			}
			if (t0 && t1)
			{
				// VR_PickupObj_Holster(xHand, box);
				qc::VR_PickupObj_Holster(xHand, box);
				// return;
				return;
			}
			// dprint("carry: let go\n");
			QBUILTIN(qb::dprint, QSTR(54268, "carry: let go\n"));
			// VR_Carry_Release(xHand, box);
			qc::VR_Carry_Release(xHand, box);
			// return;
			return;
		}
		// if(takeMode != 1 && VR_Carry_AtHolster(xHand) && !VR_Grenade_Is(box) &&
		t0 = takeMode != 1.0f && qc::VR_Carry_AtHolster(xHand);
		if (QI(t0))
		{
			t1 = !qc::VR_Grenade_Is(box);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			// !VR_Throw_2hRecent(box.carry_2h_end))
			t1 = !qc::VR_Throw_2hRecent(E(box)->carry_2h_end);
		}
		if (t0 && t1)
		{
			// dprint("carry: into the pack\n");
			QBUILTIN(qb::dprint, QSTR(54269, "carry: into the pack\n"));
			// VR_Carry_Take(xHand, box);
			qc::VR_Carry_Take(xHand, box);
			// if(box.model == string_null)
			if (QCPP_SEQ(E(box)->model, G->string_null))
			{
				// return;
				return;
			}
			// VR_Carry_FullCue(xHand, box);
			qc::VR_Carry_FullCue(xHand, box);
			// VR_Hand_Release(self, xHand, "letgo");
			qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54260, "letgo"));
			// VR_Carry_Loose(box);
			qc::VR_Carry_Loose(box);
			// box.velocity = '0 0 0';
			Ent (box).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// return;
			return;
		}
		// dprint("carry: let go\n");
		QBUILTIN(qb::dprint, QSTR(54268, "carry: let go\n"));
		// VR_Carry_Release(xHand, box);
		qc::VR_Carry_Release(xHand, box);
		// return;
		return;
	}
	// float trigger = VRGetFireButtonPressed(xHand);
	t7 = E(G->self)->button3 * (xHand == G->cVR_OffHand);
	trigger = (E(G->self)->button0 * (xHand != G->cVR_OffHand)) + t7;
	// if(box.vr_wearable)
	if (E(box)->vr_wearable != 0.0f)
	{
		// VR_Armor_HeldFrame(xHand, box); // over the torso: a haptic hint
		qc::VR_Armor_HeldFrame(xHand, box);
		// else if(VR_HandGrenade_Trigger(xHand, box, trigger && !box.carry_trigger))
	}
	else
	{
		t6 = trigger != 0.0f;
		if (QI(t6))
		{
			t6 = !E(box)->carry_trigger;
		}
		t6 = qc::VR_HandGrenade_Trigger(xHand, box, float(trigger && t6)) != 0.0f;
		if (QI(t6))
		{
			// else if(takeMode != 0 && trigger && !box.carry_trigger && !box.vr_pickup_obj)
		}
		else
		{
			t6 = (takeMode != 0.0f) && trigger;
			if (QI(t6))
			{
				t7 = !E(box)->carry_trigger;
			}
			if ((t6 && t7) && !E(box)->vr_pickup_obj)
			{
				// box.carry_trigger = trigger;
				Ent (box).set (&qfields::carry_trigger, trigger);
				// VR_Carry_Take(xHand, box);
				qc::VR_Carry_Take(xHand, box);
				// if(box.model == string_null)
				if (QCPP_SEQ(E(box)->model, G->string_null))
				{
					// return; // taken (VR_Carry_Take let go of it)
					return;
				}
				// VR_Carry_FullCue(xHand, box); // (full up: still held)
				qc::VR_Carry_FullCue(xHand, box);
			}
			// box.carry_trigger = trigger;
		}
	}
	Ent (box).set (&qfields::carry_trigger, trigger);
	// vector handRot = VRGetHandRot(xHand);
	handRot = (E(G->self)->handrot * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandrot * float(xHand == G->cVR_OffHand));
	// box.carry_offset = carryplace(box, handRot, box.carry_offset);
	QBUILTIN(qb::carryplace, box, handRot, E(box)->carry_offset);
	QSETV3(box, fld::carry_offset_x, 107938, QV(OFS_RETURN));
	// makevectors(handRot);
	QBUILTIN(qb::makevectors, handRot);
	// vector target = VRGetHandPos(xHand) + v_forward * box.carry_offset_x + v_right * box.carry_offset_y +
	v7 = (E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand));
	v6 = v7 + (G->v_forward * E(box)->carry_offset.x);
	v6 = v6 + (G->v_right * E(box)->carry_offset.y);
	// v_up * box.carry_offset_z;
	target = v6 + (G->v_up * E(box)->carry_offset.z);
	// if(!VR_Carry_Follow(box, target))
	t8 = qc::VR_Carry_Follow(box, target);
	if (!QI(t8))
	{
		// VR_Carry_Release(xHand, box); // stuck behind something
		qc::VR_Carry_Release(xHand, box);
		// return;
		return;
	}
	// VR_Reload_HeldFrame(xHand, box);
	qc::VR_Reload_HeldFrame(xHand, box);
	// };
}

// vr_carry.qc:1900
float VR_Carry_FollowTeleported (int box, glm::vec3 target, glm::vec3 mid, float clearance)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FollowTeleported, 5);
	const Ent self = game::self ();
	float t0;
	glm::vec3 flat, dest, v0;
	// vector flat = target - self.origin;
	flat = target - self->origin;
	// flat_z = 0;
	flat.z = 0.0f;
	// if(vlen(flat) > 64)
	t0 = qbi::vlen(flat) > 64.0f;
	if (QI(t0))
	{
		// return TRUE; // (the hands not yet moved with the player)
		return G->TRUE_;
	}
	// traceline(self.origin + self.view_ofs, target + mid, TRUE, box); // (the walls: not the player's box, not the thing)
	v0 = self->origin + self->view_ofs;
	QBUILTIN(qb::traceline, v0, target + mid, G->TRUE_, box);
	// vector dest = trace_endpos;
	dest = G->trace_endpos;
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// dest = dest + trace_plane_normal * clearance;
		dest = dest + (G->trace_plane_normal * clearance);
	}
	// dest = dest - mid;
	dest = dest - mid;
	// box.velocity = '0 0 0';
	Ent (box).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(frametime > 0 && vlen(dest - box.origin) < 32)
	if (G->frametime > 0.0f && qbi::vlen(dest - E(box)->origin) < 32.0f)
	{
		// box.velocity = (dest - box.origin) * (1 / frametime);
		v0 = (dest - E(box)->origin) * (1.0f / G->frametime);
		Ent (box).set (&qfields::velocity, v0);
	}
	// setorigin(box, dest);
	QBUILTIN(qb::setorigin, box, dest);
	// return TRUE;
	return G->TRUE_;
}

// vr_carry.qc:1927
void VR_Carry_Teleported (int p, glm::vec3 xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Teleported, 8);
	float t1;
	int a, b;
	glm::vec3 d;
	// vector d = p.origin - xFrom;
	d = E(p)->origin - xFrom;
	// entity a = p.mainhand_held;
	a = E(p)->mainhand_held.ofs ();
	// entity b = p.offhand_held;
	b = E(p)->offhand_held.ofs ();
	// if(a == world && b == world)
	if ((a == G->world.ofs ()) && (b == G->world.ofs ()))
	{
		// return;
		return;
	}
	// p.carry_teleported = time + 0.3;
	t1 = QF(QCPP_ADDRESS(p, fld::carry_teleported, 108024));
	QCPP_STOREP(QI(t1), QI(G->time + 0.300000012f));
	// if(a != world && a.carry_player == p)
	if (a != G->world.ofs () && E(a)->carry_player.ofs () == p)
	{
		// if(a.carry_portal > 0) { a.carry_portal = 0; }
		if (E(a)->carry_portal > 0.0f)
		{
			Ent (a).set (&qfields::carry_portal, 0.0f);
			// else { setorigin(a, a.origin + d); }
		}
		else
		{
			QBUILTIN(qb::setorigin, a, E(a)->origin + d);
			// if(b != world && b != a && b.carry_player == p)
		}
	}
	t1 = b != a;
	if (((b != G->world.ofs ()) && t1) && E(b)->carry_player.ofs () == p)
	{
		// if(b.carry_portal > 0) { b.carry_portal = 0; }
		if (E(b)->carry_portal > 0.0f)
		{
			Ent (b).set (&qfields::carry_portal, 0.0f);
			// else { setorigin(b, b.origin + d); }
		}
		else
		{
			QBUILTIN(qb::setorigin, b, E(b)->origin + d);
			// dprint(sprintf("carry: teleported with the player, moved by %v\n", d));
		}
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54270, "carry: teleported with the player, moved by %v\n"), d));
	// };
}

// vr_carry.qc:1959
float VR_Carry_Follow (int box, glm::vec3 target)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Follow, 4);
	float clearance, t0;
	glm::vec3 wanted, from, mid, half, dest, v0;
	// vector wanted = target;
	wanted = target;
	// if(VR_FlatReload_ProcHolds(self, box))
	t0 = qc::VR_FlatReload_ProcHolds(G->self.ofs (), box) != 0.0f;
	if (QI(t0))
	{
		// if(frametime > 0)
		if (G->frametime > 0.0f)
		{
			// box.velocity = (target - box.origin) * (1 / frametime);
			v0 = (target - E(box)->origin) * (1.0f / G->frametime);
			Ent (box).set (&qfields::velocity, v0);
		}
		// setorigin(box, target);
		QBUILTIN(qb::setorigin, box, target);
		// return TRUE;
		return G->TRUE_;
	}
	// target = carrybody(box, self, target);
	target = QBUILTINV(qb::carrybody, box, G->self, target);
	// if(trace_allsolid || vlen(target - wanted) > 32)
	t0 = G->trace_allsolid != 0.0f;
	if (!QI(t0))
	{
		t0 = qbi::vlen(target - wanted) > 32.0f;
	}
	if (G->trace_allsolid || t0)
	{
		// dprint("carry: stopped at the body, let go\n");
		QBUILTIN(qb::dprint, QSTR(54271, "carry: stopped at the body, let go\n"));
		// return FALSE;
		return 0.0f;
	}
	// vector from = box.origin;
	from = E(box)->origin;
	// vector mid = '0 0 0';
	mid = glm::vec3(0.0f, 0.0f, 0.0f);
	// float clearance = max(1, box.maxs_x);
	clearance = qbi::max_(1.0f, E(box)->maxs.x);
	// if(box.carry_rigid == 2)
	if (E(box)->carry_rigid == 2.0f)
	{
		// mid = modelcentre(box) - box.origin;
		QBUILTIN(qb::modelcentre, box);
		mid = QV(OFS_RETURN) - E(box)->origin;
		// from = box.origin + mid;
		from = E(box)->origin + mid;
		// target = target + mid;
		target = target + mid;
		// vector half = (box.maxs - box.mins) * 0.5;
		half = (E(box)->maxs - E(box)->mins) * 0.5f;
		// clearance = max(1, min(half_x, min(half_y, half_z)));
		F(OFS_RETURN) = qbi::min_(half.y, half.z);
		clearance = qbi::max_(1.0f, qbi::min_(half.x, F(OFS_RETURN)));
	}
	// if(time < self.carry_teleported)
	if (G->time < E(G->self)->carry_teleported)
	{
		// return VR_Carry_FollowTeleported(box, target - mid, mid, clearance);
		return qc::VR_Carry_FollowTeleported(box, target - mid, mid, clearance);
	}
	// traceline(from, target, TRUE, self);
	QBUILTIN(qb::traceline, from, target, G->TRUE_, G->self);
	// if(VR_Prop_Kind(box) && VR_Prop_HeldSmash(box, from, target))
	t0 = qc::VR_Prop_Kind(box);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Prop_HeldSmash(box, from, target);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return TRUE; // (no longer held: nothing to let go of)
		return G->TRUE_;
	}
	// vector dest = trace_endpos;
	dest = G->trace_endpos;
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// dest = dest + trace_plane_normal * clearance;
		dest = dest + (G->trace_plane_normal * clearance);
	}
	// dest = dest - mid;
	dest = dest - mid;
	// target = target - mid;
	target = target - mid;
	// if(vlen(dest - target) > 32)
	t0 = qbi::vlen(dest - target) > 32.0f;
	if (QI(t0))
	{
		// dprint("carry: stuck at "); dprint(vtos(dest)); dprint(", the hand wants "); dprint(vtos(target)); dprint("\n");
		QBUILTIN(qb::dprint, QSTR(54272, "carry: stuck at "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, dest));
		QBUILTIN(qb::dprint, QSTR(54273, ", the hand wants "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, target));
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// return FALSE;
		return 0.0f;
	}
	// if(frametime > 0)
	if (G->frametime > 0.0f)
	{
		// box.velocity = (dest - box.origin) * (1 / frametime);
		v0 = (dest - E(box)->origin) * (1.0f / G->frametime);
		Ent (box).set (&qfields::velocity, v0);
	}
	// setorigin(box, dest);
	QBUILTIN(qb::setorigin, box, dest);
	// return TRUE;
	return G->TRUE_;
}

// vr_carry.qc:2033
void VR_Carry_Dead ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Dead, 6);
	const Ent self = game::self ();
	float t1;
	int a, b;
	// entity a = self.mainhand_held;
	a = self->mainhand_held.ofs ();
	// entity b = self.offhand_held;
	b = self->offhand_held.ofs ();
	// if(a == world && b == world)
	t1 = b == G->world.ofs ();
	if ((a == G->world.ofs ()) && t1)
	{
		// return;
		return;
	}
	// dprint("carry: dead, let go\n");
	QBUILTIN(qb::dprint, QSTR(54274, "carry: dead, let go\n"));
	// VR_Hand_Release(self, cVR_MainHand, "letgo");
	qc::VR_Hand_Release(G->self.ofs (), G->TRUE_, QSTR(54260, "letgo"));
	// VR_Hand_Release(self, cVR_OffHand, "letgo");
	qc::VR_Hand_Release(G->self.ofs (), G->cVR_OffHand, QSTR(54260, "letgo"));
	// if(a != world && a.carry_player == self)
	if (a != G->world.ofs () && E(a)->carry_player == G->self)
	{
		// VR_Carry_Loose(a);
		qc::VR_Carry_Loose(a);
		// a.owner = world;
		Ent (a).set (&qfields::owner, G->world);
	}
	// if(b != world && b != a && b.carry_player == self)
	t1 = b != a;
	if (((b != G->world.ofs ()) && t1) && E(b)->carry_player == G->self)
	{
		// VR_Carry_Loose(b);
		qc::VR_Carry_Loose(b);
		// b.owner = world;
		Ent (b).set (&qfields::owner, G->world);
	}
	// };
}

// vr_carry.qc:2060
void VR_Carry_KeepAlive (int box)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_KeepAlive, 3);
	float t1 = F(78698); // (read before written on a path: the VM's slot)
	int t0;
	// if(box.think == SUB_Remove && box.nextthink < time + 5)
	t0 = QI(E(box)->think == G->SUB_Remove);
	if (t0)
	{
		t1 = E(box)->nextthink < (G->time + 5.0f);
	}
	if (QF(t0) && t1)
	{
		// box.nextthink = time + 5;
		t1 = QF(QCPP_ADDRESS(box, fld::nextthink, 108245));
		QCPP_STOREP(QI(t1), QI(G->time + 5.0f));
	}
	// if(box.think2 == SUB_Remove && box.nextthink2 < time + 5)
	t0 = QI(E(box)->think2 == G->SUB_Remove);
	if (t0)
	{
		t1 = E(box)->nextthink2 < (G->time + 5.0f);
	}
	if (QF(t0) && t1)
	{
		// box.nextthink2 = time + 5;
		Ent (box).set (&qfields::nextthink2, G->time + 5.0f);
	}
	// };
}

// vr_carry.qc:2077
void VR_Carry_TrySecondHand (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_TrySecondHand, 3);
	const Ent self = game::self ();
	float other, t0;
	int t1 = I(77503); // (read before written on a path: the VM's slot)
	int box;
	// float other = cVR_MainHand;
	other = G->TRUE_;
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// other = cVR_OffHand;
		other = G->cVR_OffHand;
	}
	// entity box = VR_Carry_Held(self, other);
	box = qc::VR_Carry_Held(G->self.ofs (), other);
	// if(box == world || box.carry_player != self || box.model == string_null || VR_Carry_IsHolding(self, xHand))
	t0 = box == G->world.ofs ();
	if (!QI(t0))
	{
		t1 = QI(E(box)->carry_player != G->self);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(box)->model, G->string_null));
	}
	if ((t0 || QF(t1)) || qc::VR_Carry_IsHolding(G->self.ofs (), xHand))
	{
		// return;
		return;
	}
	// if(!VR_Carry_GripPressed(self, xHand) || !VR_Hand_Free(self, xHand, 0) || !VR_HandGrabUtil_IsHandGrabbing(self, other))
	t0 = !qc::VR_Carry_GripPressed(G->self.ofs (), xHand);
	if (!QI(t0))
	{
		t1 = QI(!qc::VR_Hand_Free(G->self.ofs (), xHand, 0.0f));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(!(((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (other != G->cVR_OffHand)) + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (other == G->cVR_OffHand))));
	}
	if (t0 || QF(t1))
	{
		// return;
		return;
	}
	// if(!carryreach(box, VRGetHandPos(xHand), xHand))
	t1 = QI(QBUILTINF(qb::carryreach, box, (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand)), xHand));
	if (!t1)
	{
		// dprint("carry: the other hand is not within reach\n");
		QBUILTIN(qb::dprint, QSTR(54275, "carry: the other hand is not within reach\n"));
		// return;
		return;
	}
	// if(!propvalue(box, "two_hands"))
	t1 = QI(QBUILTINF(qb::propvalue, box, QSTR(54276, "two_hands")));
	if (!t1)
	{
		// return; // one hand only (Held Object Offsets: Two Hands)
		return;
	}
	// if(VR_FlatThrow_WindsUp(box))
	t1 = QI(qc::VR_FlatThrow_WindsUp(box) != 0.0f);
	if (t1)
	{
		// return; // (flat play's throw key winds it up in one hand: the other let go for it, vr_flatgrenade.qc)
		return;
	}
	// dprint("carry: both hands\n");
	QBUILTIN(qb::dprint, QSTR(54277, "carry: both hands\n"));
	// VR_Hand_Take(self, xHand, box);
	qc::VR_Hand_Take(G->self.ofs (), xHand, box);
	// box.carry_2h = TRUE;
	Ent (box).set (&qfields::carry_2h, G->TRUE_);
	// carry2h(box, self, TRUE); // the grips are kept
	QBUILTIN(qb::carry2h, box, G->self, G->TRUE_);
	// VR_SoundVaried(self, VRGetHandChannel(xHand), "knight/sword2.wav", 0.25, ATTN_NORM);
	qc::VR_SoundVaried(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54237, "knight/sword2.wav"), 0.25f, G->TRUE_);
	// VR_Haptic_GrabProp(xHand);
	qc::VR_Haptic_GrabProp(xHand);
	// };
}

// vr_carry.qc:2119
void VR_Carry_EndTwoHands (int box)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_EndTwoHands, 8);
	// box.carry_2h = FALSE;
	Ent (box).set (&qfields::carry_2h, 0.0f);
	// box.carry_2h_end = time;
	Ent (box).set (&qfields::carry_2h_end, G->time);
	// VR_Hand_Release(self, cVR_OffHand, "letgo");
	qc::VR_Hand_Release(G->self.ofs (), G->cVR_OffHand, QSTR(54260, "letgo"));
	// };
}

// vr_carry.qc:2128
void VR_Carry_TwoHandFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_TwoHandFrame, 3);
	float gripMain, gripOff, pulledOff, letGo, keep, trigger, triggerHand, t0, t2, t4, t5, t6, t8;
	int t1 = I(77520); // (read before written on a path: the VM's slot)
	int box, ternary, ternary_77517, ternary_77518;
	glm::vec3 keptFrom, to, wanted, v0;
	// entity box = self.mainhand_held;
	box = E(G->self)->mainhand_held.ofs ();
	// if(box == world || box != self.offhand_held)
	t0 = box == G->world.ofs ();
	if (!QI(t0))
	{
		t1 = QI(box != E(G->self)->offhand_held.ofs ());
	}
	if (t0 || QF(t1))
	{
		// if(cvar_hget(cvarh_vr_carry_two_hands) && self.health > 0)
		t0 = qbi::cvar_hget(G->cvarh_vr_carry_two_hands);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->self)->health > 0.0f);
		}
		if (t0 && QF(t1))
		{
			// VR_Carry_TrySecondHand(cVR_MainHand);
			qc::VR_Carry_TrySecondHand(G->TRUE_);
			// VR_Carry_TrySecondHand(cVR_OffHand);
			qc::VR_Carry_TrySecondHand(G->cVR_OffHand);
		}
		// return;
		return;
	}
	// if(box.carry_player != self && isragdoll(box))
	t0 = E(box)->carry_player != G->self;
	if (QI(t0))
	{
		QBUILTIN(qb::isragdoll, box);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return; // (a ragdoll's limbs in both hands: each hand its own, VR_Ragdoll_HandFrame)
		return;
	}
	// if(box.model == string_null || box.carry_player != self || self.health <= 0 || !VR_Carry_On(box))
	t0 = QCPP_SEQ(E(box)->model, G->string_null);
	if (!QI(t0))
	{
		t1 = QI(E(box)->carry_player != G->self);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->health <= 0.0f);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(!qc::VR_Carry_On(box));
	}
	if (t0 || QF(t1))
	{
		// dprint("carry: lost (both hands)\n");
		QBUILTIN(qb::dprint, QSTR(54278, "carry: lost (both hands)\n"));
		// VR_Hand_Release(self, cVR_MainHand, "letgo");
		qc::VR_Hand_Release(G->self.ofs (), G->TRUE_, QSTR(54260, "letgo"));
		// VR_Hand_Release(self, cVR_OffHand, "letgo");
		qc::VR_Hand_Release(G->self.ofs (), G->cVR_OffHand, QSTR(54260, "letgo"));
		// if(box.carry_player == self)
		if (E(box)->carry_player == G->self)
		{
			// VR_Carry_Loose(box);
			qc::VR_Carry_Loose(box);
		}
		// return;
		return;
	}
	// VR_Carry_KeepAlive(box);
	qc::VR_Carry_KeepAlive(box);
	// portal_carry(box, self, cVR_MainHand, FALSE);
	QBUILTIN(qb::portal_carry, box, G->self, G->TRUE_, G->cVR_OffHand);
	// box.carry_2h = TRUE;
	Ent (box).set (&qfields::carry_2h, G->TRUE_);
	// float gripMain = VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand);
	t2 = !(!(float)((int)E(G->self)->vrbits0 & (int)G->FL_CLIENT_));
	gripMain = t2 + ((!(!(float)((int)E(G->self)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * 0.0f);
	// float gripOff = VR_HandGrabUtil_IsHandGrabbing(self, cVR_OffHand);
	t6 = (float)((int)E(G->self)->vrbits0 & (int)G->VR_ATT_DAGGER_);
	t8 = !(!t6);
	gripOff = ((!(!(float)((int)E(G->self)->vrbits0 & (int)G->FL_CLIENT_))) * 0.0f) + t8;
	// if(!gripMain && !gripOff)
	t1 = QI(!gripOff);
	if ((!gripMain) && QF(t1))
	{
		// dprint("carry: both hands let go\n");
		QBUILTIN(qb::dprint, QSTR(54279, "carry: both hands let go\n"));
		// VR_Carry_EndTwoHands(box); // the main hand's frame throws it
		qc::VR_Carry_EndTwoHands(box);
		// return;
		return;
	}
	// float pulledOff = 0;
	pulledOff = 0.0f;
	// if(time >= self.carry_teleported && !VR_FlatPlay(self))
	t0 = G->time >= E(G->self)->carry_teleported;
	if (QI(t0))
	{
		t1 = QI(!qc::VR_FlatPlay(G->self.ofs ()));
	}
	if (t0 && QF(t1))
	{
		// pulledOff = carry2hoff(box, self);
		pulledOff = QBUILTINF(qb::carry2hoff, box, G->self);
	}
	// if(pulledOff == 3)
	if (pulledOff == 3.0f)
	{
		// dprint("carry: both hands pulled off it, dropped\n");
		QBUILTIN(qb::dprint, QSTR(54280, "carry: both hands pulled off it, dropped\n"));
		// VR_Carry_EndTwoHands(box);
		qc::VR_Carry_EndTwoHands(box);
		// VR_Hand_Release(self, cVR_MainHand, "letgo");
		qc::VR_Hand_Release(G->self.ofs (), G->TRUE_, QSTR(54260, "letgo"));
		// VR_Carry_Loose(box); // its velocity: the last frame's follow
		qc::VR_Carry_Loose(box);
		// box.owner = world;
		Ent (box).set (&qfields::owner, G->world);
		// VR_Haptic_SoftKnock(cVR_MainHand);
		qc::VR_Haptic_SoftKnock(G->TRUE_);
		// VR_Haptic_SoftKnock(cVR_OffHand);
		qc::VR_Haptic_SoftKnock(G->cVR_OffHand);
		// return;
		return;
	}
	// if(pulledOff == 1)
	if (pulledOff == 1.0f)
	{
		// gripOff = FALSE;
		gripOff = G->cVR_OffHand;
		// else if(pulledOff == 2)
	}
	else if (pulledOff == 2.0f)
	{
		// gripMain = FALSE;
		gripMain = G->cVR_OffHand;
	}
	// if(!gripMain || !gripOff)
	if ((!gripMain) || (!gripOff))
	{
		// float letGo = cVR_MainHand;
		letGo = G->TRUE_;
		// float keep = cVR_OffHand;
		keep = 0.0f;
		// if(gripMain)
		if (gripMain != 0.0f)
		{
			// letGo = cVR_OffHand;
			letGo = G->cVR_OffHand;
			// keep = cVR_MainHand;
			keep = G->TRUE_;
		}
		// dprint(pulledOff ? "carry: one hand pulled off it, held in the other\n" : "carry: one hand let go, held in the other\n");
		if (pulledOff != 0.0f)
		{
			ternary = QSTR(54281, "carry: one hand pulled off it, held in the other\n");
		}
		else
		{
			ternary = QSTR(54282, "carry: one hand let go, held in the other\n");
		}
		QBUILTIN(qb::dprint, ternary);
		// box.carry_2h = FALSE;
		Ent (box).set (&qfields::carry_2h, 0.0f);
		// box.carry_2h_end = time;
		Ent (box).set (&qfields::carry_2h_end, G->time);
		// self.vr_2h_letgo_hand = letGo + 1; // (it strikes nothing while the other may yet throw it with both)
		game::self ().set (&qfields::vr_2h_letgo_hand, letGo + 1.0f);
		// self.vr_2h_letgo_time = time;
		game::self ().set (&qfields::vr_2h_letgo_time, G->time);
		// VR_Hand_Release(self, letGo, "letgo");
		qc::VR_Hand_Release(G->self.ofs (), letGo, QSTR(54260, "letgo"));
		// portal_carry(box, self, keep, FALSE);
		QBUILTIN(qb::portal_carry, box, G->self, keep, G->cVR_OffHand);
		// vector keptFrom = box.origin;
		keptFrom = E(box)->origin;
		// carry2hkeep(box, self, keep); // onto its grip in that hand (pulled off: carry2hoff has done it)
		QBUILTIN(qb::carry2hkeep, box, G->self, keep);
		// VR_Carry_Regrip(keep, box);
		qc::VR_Carry_Regrip(keep, box);
		// if(cvar_hget(cvarh_developer))
		t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("carry: kept by hand %g, moved %.2f units by the let-go\n", keep, vlen(box.origin - keptFrom)));
			F(OFS_RETURN) = qbi::vlen(E(box)->origin - keptFrom);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54283, "carry: kept by hand %g, moved %.2f units by the let-go\n"), keep, F(OFS_RETURN)));
		}
		// VR_Haptic_SoftKnock(letGo);
		qc::VR_Haptic_SoftKnock(letGo);
		// return;
		return;
	}
	// float trigger = VRGetFireButtonPressed(cVR_MainHand);
	t0 = E(G->self)->button0;
	trigger = t0 + (E(G->self)->button3 * 0.0f);
	// float triggerHand = cVR_MainHand;
	triggerHand = G->TRUE_;
	// if(!trigger && VRGetFireButtonPressed(cVR_OffHand))
	t5 = !trigger;
	if (QI(t5))
	{
		t4 = E(G->self)->button3;
		t6 = (E(G->self)->button0 * 0.0f) + t4;
	}
	if (t5 && t6)
	{
		// trigger = TRUE;
		trigger = G->TRUE_;
		// triggerHand = cVR_OffHand;
		triggerHand = G->cVR_OffHand;
	}
	// if(box.vr_wearable)
	if (E(box)->vr_wearable != 0.0f)
	{
		// VR_Armor_HeldFrame(cVR_MainHand, box); // over the torso: a haptic hint
		qc::VR_Armor_HeldFrame(G->TRUE_, box);
		// else if(VR_HandGrenade_Trigger(triggerHand, box, trigger && !box.carry_trigger))
	}
	else
	{
		t5 = trigger != 0.0f;
		if (QI(t5))
		{
			t5 = !E(box)->carry_trigger;
		}
		t5 = qc::VR_HandGrenade_Trigger(triggerHand, box, float(trigger && t5)) != 0.0f;
		if (QI(t5))
		{
			// else if(cvar_hget(cvarh_vr_carry_take) != 0 && trigger && !box.carry_trigger)
		}
		else
		{
			t5 = qbi::cvar_hget(G->cvarh_vr_carry_take) != 0.0f;
			if ((t5 && trigger) && !E(box)->carry_trigger)
			{
				// box.carry_trigger = trigger;
				Ent (box).set (&qfields::carry_trigger, trigger);
				// VR_Carry_Take(triggerHand, box);
				qc::VR_Carry_Take(triggerHand, box);
				// if(box.model == string_null)
				if (QCPP_SEQ(E(box)->model, G->string_null))
				{
					// VR_Hand_Release(self, cVR_MainHand, "letgo");
					qc::VR_Hand_Release(G->self.ofs (), G->TRUE_, QSTR(54260, "letgo"));
					// VR_Hand_Release(self, cVR_OffHand, "letgo");
					qc::VR_Hand_Release(G->self.ofs (), G->cVR_OffHand, QSTR(54260, "letgo"));
					// return; // taken
					return;
				}
				// box.carry_trigger = trigger;
			}
		}
	}
	Ent (box).set (&qfields::carry_trigger, trigger);
	// vector to = carry2h(box, self, FALSE);
	to = QBUILTINV(qb::carry2h, box, G->self, G->cVR_OffHand);
	// vector wanted = to;
	wanted = to;
	// to = carrybody(box, self, to);
	to = QBUILTINV(qb::carrybody, box, G->self, to);
	// if(trace_allsolid || vlen(to - wanted) > 32)
	t5 = G->trace_allsolid != 0.0f;
	if (!QI(t5))
	{
		t5 = qbi::vlen(to - wanted) > 32.0f;
	}
	if (G->trace_allsolid || t5)
	{
		// trace_allsolid ? "in solid" : "the body", vlen(to - wanted)));
		if (G->trace_allsolid != 0.0f)
		{
			ternary_77517 = QSTR(54285, "in solid");
		}
		else
		{
			ternary_77517 = QSTR(54286, "the body");
		}
		F(OFS_RETURN) = qbi::vlen(to - wanted);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54284, "carry: both hands' place kept from it (%s, %.0f units off; s..."), ternary_77517, F(OFS_RETURN)));
		// VR_Carry_EndTwoHands(box);
		qc::VR_Carry_EndTwoHands(box);
		// VR_Carry_Release(cVR_MainHand, box);
		qc::VR_Carry_Release(G->TRUE_, box);
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_carry_two_hands_solid) && time >= self.carry_teleported)
	t5 = qbi::cvar_hget(G->cvarh_vr_carry_two_hands_solid);
	t6 = t5 != 0.0f;
	if (QI(t6))
	{
		t6 = G->time >= E(G->self)->carry_teleported;
	}
	if (t5 && t6)
	{
		// if(frametime > 0)
		if (G->frametime > 0.0f)
		{
			// box.velocity = (to - box.origin) * (1 / frametime);
			v0 = (to - E(box)->origin) * (1.0f / G->frametime);
			Ent (box).set (&qfields::velocity, v0);
		}
		// setorigin(box, to);
		QBUILTIN(qb::setorigin, box, to);
		// else if(!VR_Carry_Follow(box, to))
	}
	else
	{
		t5 = qc::VR_Carry_Follow(box, to);
		if (!QI(t5))
		{
			// dprint(sprintf("carry: held in both hands, stuck behind %s\n", trace_ent ? trace_ent.classname : "the level"));
			if (G->trace_ent)
			{
				ternary_77518 = E(G->trace_ent)->classname.id ();
			}
			else
			{
				ternary_77518 = QSTR(54288, "the level");
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54287, "carry: held in both hands, stuck behind %s\n"), ternary_77518));
			// VR_Carry_EndTwoHands(box);
			qc::VR_Carry_EndTwoHands(box);
			// VR_Carry_Release(cVR_MainHand, box); // stuck behind something
			qc::VR_Carry_Release(G->TRUE_, box);
			// return;
			return;
		}
		// VR_Crate_SlamFrame(box); // a crate or barrel swung down from over the head onto something breaks (vr_crates.qc)
	}
	qc::VR_Crate_SlamFrame(box);
	// };
}

// vr_carry.qc:2292
float VR_Carry_GripPressed (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_GripPressed, 14);
	// if(!VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand))
	if (!QI(((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_HandGrabUtil_IsHandPrevGrabbing(xPlayer, xHand))
	if (!QI(((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))) * (xHand == G->cVR_OffHand))))
	{
		// return TRUE; // pressed this frame (the press's time is recorded after the touches)
		return G->TRUE_;
	}
	// return time - VR_HandGrabUtil_Impl_GetLastGrabTime(xPlayer, xHand) <= VR_CARRY_GRIP_WINDOW;
	return (G->time - ((E(xPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (E(xPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand)))) <= G->VR_CARRY_GRIP_WINDOW_;
}

// vr_carry.qc:2309
void VR_Ragdoll_Handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_Handtouch, 3);
	float t1 = F(78729); // (read before written on a path: the VM's slot)
	float hand, took;
	int oldSelf, t0;
	// if(other.classname != "player" || VRIsTouchingHandFake(other) || !isragdoll(self))
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		F(OFS_RETURN) = qc::VRIsTouchingHandFake(G->other.ofs ());
	}
	t0 = QI(QF(t0) || F(OFS_RETURN));
	if (!t0)
	{
		t1 = !QBUILTINF(qb::isragdoll, G->self);
	}
	if (QF(t0) || t1)
	{
		// return;
		return;
	}
	// float hand = VRGetTouchingHand(other);
	hand = qc::VRGetTouchingHand(G->other.ofs ());
	// if(VR_WP_HandOnPack(self, other, hand))
	t0 = QI(qc::VR_WP_HandOnPack(G->self.ofs (), G->other.ofs (), hand) != 0.0f);
	if (t0)
	{
		// return; // (a dead one's worn backpack: the pack's own touch takes it, vr_wornpack.qc)
		return;
	}
	// if(!VR_Carry_GripPressed(other, hand) || !VR_Hand_Free(other, hand, 0))
	t0 = QI(!qc::VR_Carry_GripPressed(G->other.ofs (), hand));
	if (!t0)
	{
		t1 = !qc::VR_Hand_Free(G->other.ofs (), hand, 0.0f);
	}
	if (QF(t0) || t1)
	{
		// return;
		return;
	}
	// if(self.vr_ag_tug_pl == other && (self.vr_ag_tug_hand == hand || self.vr_ag_tug_two))
	t0 = QI(E(G->self)->vr_ag_tug_pl == G->other);
	if (t0)
	{
		t1 = (E(G->self)->vr_ag_tug_hand == hand) || E(G->self)->vr_ag_tug_two;
	}
	if (QF(t0) && t1)
	{
		// return; // (the hand tugs at its weapon already: the grip's later frames take no limb)
		return;
	}
	// float took = ragdollgrab(self, other, hand);
	took = QBUILTINF(qb::ragdollgrab, G->self, G->other, hand);
	// if(took == 2)
	if (took == 2.0f)
	{
		// VR_AG_RagWeaponGrab(self, other, hand);
		qc::VR_AG_RagWeaponGrab(G->self.ofs (), G->other.ofs (), hand);
		// return;
		return;
	}
	// if(took)
	if (took != 0.0f)
	{
		// VR_Hand_Take(other, hand, self);
		qc::VR_Hand_Take(G->other.ofs (), hand, G->self.ofs ());
		// dprint("ragdoll: a limb taken by hand ");
		QBUILTIN(qb::dprint, QSTR(54289, "ragdoll: a limb taken by hand "));
		// dprint(ftos(hand));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, hand));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// entity oldSelf = self;
		oldSelf = G->self.ofs ();
		// self = other;
		G->self = G->other;
		// VR_Haptic_RagdollTouch(hand);
		qc::VR_Haptic_RagdollTouch(hand);
		// self = oldSelf;
		G->self = Ent (oldSelf);
	}
	// };
}

// vr_carry.qc:2364
void VR_Ragdoll_LetGo (float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_LetGo, 8);
	const Ent self = game::self ();
	float other, twoHanded, t2, t4;
	int ternary, t3;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float twoHanded = FALSE;
	twoHanded = 0.0f;
	// if(VR_Carry_Held(self, other) == xBox)
	t2 = qc::VR_Carry_Held(G->self.ofs (), other) == xBox;
	if (QI(t2))
	{
		// self.vr_2h_letgo_hand = xHand + 1;
		self.set (&qfields::vr_2h_letgo_hand, xHand + 1.0f);
		// self.vr_2h_letgo_time = time;
		self.set (&qfields::vr_2h_letgo_time, G->time);
		// else if(self.vr_2h_letgo_hand == other + 1 && xBox.vr_rag_letgo == self && xBox.vr_rag_letgo_hand == other + 1 &&
	}
	else
	{
		t3 = QI(other + 1.0f);
		t2 = self->vr_2h_letgo_hand == QF(t3);
		if (QI(t2))
		{
			t3 = QI(E(xBox)->vr_rag_letgo == G->self);
		}
		t2 = t2 && QF(t3);
		if (QI(t2))
		{
			t3 = QI(E(xBox)->vr_rag_letgo_hand == (other + 1.0f));
		}
		t2 = t2 && QF(t3);
		if (QI(t2))
		{
			// VR_Throw_2hRecent(xBox.vr_rag_letgo_time))
			F(OFS_RETURN) = qc::VR_Throw_2hRecent(E(xBox)->vr_rag_letgo_time);
		}
		if (t2 && F(OFS_RETURN))
		{
			// twoHanded = TRUE; // the other let go of it a moment ago: thrown with both
			twoHanded = G->TRUE_;
		}
		// xBox.vr_rag_letgo = self;
	}
	Ent (xBox).set (&qfields::vr_rag_letgo, G->self);
	// xBox.vr_rag_letgo_hand = xHand + 1;
	Ent (xBox).set (&qfields::vr_rag_letgo_hand, xHand + 1.0f);
	// xBox.vr_rag_letgo_time = time;
	Ent (xBox).set (&qfields::vr_rag_letgo_time, G->time);
	// dprint(sprintf("ragdoll: limb let go of by hand %g at %.2f m/s%s\n", xHand, vlen(VRGetHandThrowVel(xHand)),
	F(OFS_RETURN) = qbi::vlen((self->handthrowvel * float(xHand != G->cVR_OffHand)) + (self->offhandthrowvel * float(xHand == G->cVR_OffHand)));
	// twoHanded ? " (a two-handed throw)" : ""));
	t4 = F(OFS_RETURN);
	if (twoHanded != 0.0f)
	{
		ternary = QSTR(54291, " (a two-handed throw)");
	}
	else
	{
		ternary = QSTR(53425, "");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54290, "ragdoll: limb let go of by hand %g at %.2f m/s%s\n"), xHand, t4, ternary));
	// if(twoHanded)
	if (twoHanded != 0.0f)
	{
		// VR_Throw_TwoHanded(self, xBox);
		qc::VR_Throw_TwoHanded(G->self.ofs (), xBox);
	}
	// };
}

// vr_carry.qc:2391
float VR_Ragdoll_HandSpares (int e, int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_HandSpares, 3);
	float t0, t1;
	// if(VR_Carry_Held(p, xHand) == e && e != world)
	t0 = qc::VR_Carry_Held(p, xHand) == e;
	t1 = e != G->world.ofs ();
	if (t0 && t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return e.vr_rag_letgo == p && e.vr_rag_letgo_hand == xHand + 1 && time < e.vr_rag_letgo_time + VR_RAGDOLL_LETGO_SPARE;
	t0 = E(e)->vr_rag_letgo.ofs () == p;
	if (QI(t0))
	{
		t1 = E(e)->vr_rag_letgo_hand == (xHand + 1.0f);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = G->time < (E(e)->vr_rag_letgo_time + G->VR_RAGDOLL_LETGO_SPARE_);
	}
	return t0 && t1;
}

// vr_carry.qc:2403
float VR_Ragdoll_HandFrame (float xHand, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_HandFrame, 3);
	const Ent self = game::self ();
	float t1 = F(78741); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v3, v4;
	// if(xBox.carry_player == self)
	if (E(xBox)->carry_player == G->self)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(ragdollheld(self, xHand) != 1 || self.health <= 0)
	t0 = QI(QBUILTINF(qb::ragdollheld, G->self, xHand) != 1.0f);
	if (!t0)
	{
		t1 = self->health <= 0.0f;
	}
	if (QF(t0) || t1)
	{
		// if(isragdoll(xBox) || ragdollheld(self, xHand) == 0)
		t0 = QI(QBUILTINF(qb::isragdoll, xBox));
		t1 = QF(t0) != 0.0f;
		if (!QI(t1))
		{
			t1 = QBUILTINF(qb::ragdollheld, G->self, xHand) == 0.0f;
		}
		if (QF(t0) || t1)
		{
			// dprint("ragdoll: limb lost\n");
			QBUILTIN(qb::dprint, QSTR(54292, "ragdoll: limb lost\n"));
		}
		// ragdollrelease(self, xHand, '0 0 0');
		QBUILTIN(qb::ragdollrelease, G->self, xHand, glm::vec3(0.0f, 0.0f, 0.0f));
		// VR_Hand_Release(self, xHand, "letgo");
		qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54260, "letgo"));
		// return TRUE;
		return G->TRUE_;
	}
	// if(!VR_HandGrabUtil_IsHandGrabbing(self, xHand))
	if (!QI(((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// VR_Hand_Release(self, xHand, "letgo");
		qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54260, "letgo"));
		// ragdollrelease(self, xHand, VRGetHandThrowVel(xHand) * VRMetersToUnits());
		v3 = (self->handthrowvel * float(xHand != G->cVR_OffHand)) + (self->offhandthrowvel * float(xHand == G->cVR_OffHand));
		v4 = v3 * qc::VRMetersToUnits();
		QBUILTIN(qb::ragdollrelease, G->self, xHand, v4);
		// VR_Ragdoll_LetGo(xHand, xBox);
		qc::VR_Ragdoll_LetGo(xHand, xBox);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_carry.qc:2429
void VR_Carry_Handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Handtouch, 2);
	float hand, t0;
	int t1 = I(78742); // (read before written on a path: the VM's slot)
	// if(!VR_Carry_On(self) || other.classname != "player" || VRIsTouchingHandFake(other))
	t0 = !qc::VR_Carry_On(G->self.ofs ());
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	}
	if ((t0 || QF(t1)) || qc::VRIsTouchingHandFake(G->other.ofs ()))
	{
		// self.carry_use(); // the old way: touching takes it
		QCALLD(E(G->self)->carry_use);
		// return;
		return;
	}
	// if(self.carry_player != world || self.model == string_null)
	t0 = E(G->self)->carry_player != G->world;
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(G->self)->model, G->string_null));
	}
	if (t0 || QF(t1))
	{
		// return;
		return;
	}
	// float hand = VRGetTouchingHand(other);
	hand = qc::VRGetTouchingHand(G->other.ofs ());
	// if(!forcegrabCatching && VR_Grenade_HandTouch(other, hand))
	if (!G->forcegrabCatching && qc::VR_Grenade_HandTouch(G->other.ofs (), hand))
	{
		// return;
		return;
	}
	// if(VR_Run_RefusesEnt(self))
	t0 = qc::VR_Run_RefusesEnt(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// VR_Carry_Nudge(other, hand, self);
		qc::VR_Carry_Nudge(G->other.ofs (), hand, G->self.ofs ());
		// return;
		return;
	}
	// if((forcegrabCatching || ((VR_Carry_GripPressed(other, hand) || VR_Carry_FloatGraceGrip(other, hand, self)) &&
	t0 = G->forcegrabCatching != 0.0f;
	if (!QI(t0))
	{
		t0 = qc::VR_Carry_GripPressed(G->other.ofs (), hand);
		t1 = QI(t0 != 0.0f);
		if (!t1)
		{
			F(OFS_RETURN) = qc::VR_Carry_FloatGraceGrip(G->other.ofs (), hand, G->self.ofs ());
		}
		t0 = t0 || F(OFS_RETURN);
		if (QI(t0))
		{
			// !VR_FlatThrow_Guides(other, hand))) &&
			t1 = QI(!qc::VR_FlatThrow_Guides(G->other.ofs (), hand));
		}
		t0 = t0 && QF(t1);
	}
	t0 = G->forcegrabCatching || t0;
	if (QI(t0))
	{
		// VR_Hand_Free(other, hand, 0))
		F(OFS_RETURN) = qc::VR_Hand_Free(G->other.ofs (), hand, 0.0f);
	}
	if (t0 && F(OFS_RETURN))
	{
		// VR_Carry_Start(other, hand, self);
		qc::VR_Carry_Start(G->other.ofs (), hand, G->self.ofs ());
		// return;
		return;
	}
	// if(self.vr_rigid == 2 && cvar_hget(cvarh_vr_box3d_hand_push))
	if (E(G->self)->vr_rigid == 2.0f && qbi::cvar_hget(G->cvarh_vr_box3d_hand_push))
	{
		// return;
		return;
	}
	// VR_Carry_Nudge(other, hand, self);
	qc::VR_Carry_Nudge(G->other.ofs (), hand, G->self.ofs ());
	// };
}

// vr_carry.qc:2474
void VR_Carry_Weapontouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Weapontouch, 2);
	int t1 = I(78742); // (read before written on a path: the VM's slot)
	bool t0;
	// if(!VR_Carry_On(self) || other.classname != "player")
	t0 = !qc::VR_Carry_On(G->self.ofs ());
	if (!t0)
	{
		t1 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	}
	if (t0 || QF(t1))
	{
		// return;
		return;
	}
	// if(VR_Grenade_InFlight(self))
	t0 = qc::VR_Grenade_InFlight(G->self.ofs ()) != 0.0f;
	if (t0)
	{
		// return; // (a live grenade in flight: batted by a swing fast enough, VR_Deflect, not nudged)
		return;
	}
	// VR_Carry_Nudge(other, VRGetTouchingHand(other), self);
	F(OFS_RETURN) = qc::VRGetTouchingHand(G->other.ofs ());
	qc::VR_Carry_Nudge(G->other.ofs (), F(OFS_RETURN), G->self.ofs ());
	// };
}

// vr_carry.qc:2497
void VR_Gib_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Touch, 3);
	float speed, fast, thrown, t0, t1;
	glm::vec3 dir;
	// if(other.vr_gib && self.throwhit != QVR_THROWHIT_NEVER_HIT)
	t0 = E(G->other)->vr_gib;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->throwhit != G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// float speed = vlen(self.velocity);
	speed = qbi::vlen(E(G->self)->velocity);
	// float fast = speed > 220;
	fast = speed > 220.0f;
	// if(fast && other.solid == SOLID_BSP)
	t0 = fast != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (fast && t0)
	{
		// if(!self.vr_rigid)
		if (!QI(E(G->self)->vr_rigid))
		{
			// VR_Gib_Squish(self, 0.7); // a squish (a small gib's smaller)
			qc::VR_Gib_Squish(G->self.ofs (), 0.699999988f);
		}
		// if(!cvar_hget(cvarh_vr_gib_blood) || other != world)
		t0 = !qbi::cvar_hget(G->cvarh_vr_gib_blood);
		t1 = G->other != G->world;
		if (t0 || t1)
		{
			// particle2(self.origin, self.velocity * -0.1, QVR_PARTICLE_PRESET_BLOOD, 12);
			QBUILTIN(qb::particle2, E(G->self)->origin, E(G->self)->velocity * -0.100000001f, G->TRUE_, 12.0f);
		}
		// if(!self.vr_rigid && other.solid == SOLID_BSP)
	}
	if (!E(G->self)->vr_rigid && E(G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.vr_rigid = 1;
		game::self ().set (&qfields::vr_rigid, 1.0f);
		// self.vr_spin = VRThrowSpinCapped(self.avelocity * 0.0087); // half its tumble, in radians
		QSETV(OFS_RETURN, qc::VRThrowSpinCapped(E(G->self)->avelocity * 0.00870000012f));
		QSETV3(G->self, fld::vr_spin, 109152, QV(OFS_RETURN));
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// float thrown = self.throwhit == QVR_THROWHIT_NEVER_HIT;
	thrown = E(G->self)->throwhit == G->cVR_OffHand;
	// vector dir = self.velocity;
	dir = E(G->self)->velocity;
	// forcegrabbable_touch();
	qc::forcegrabbable_touch();
	// if(thrown && self.throwhit != QVR_THROWHIT_NEVER_HIT && other.takedamage &&
	t0 = thrown != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->throwhit != G->cVR_OffHand;
	}
	t1 = E(G->other)->takedamage;
	t0 = (thrown && t0) && t1;
	if (QI(t0))
	{
		// speed >= cvar_hget(cvarh_vr_gib_splat_speed) && VR_Gib_IsDestroyable(self))
		t1 = speed >= qbi::cvar_hget(G->cvarh_vr_gib_splat_speed);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Gib_IsDestroyable(G->self.ofs ());
	}
	if (t0 && F(OFS_RETURN))
	{
		// dprint("gib: struck "); dprint(other.classname); dprint(" at "); dprint(ftos(speed)); dprint("\n");
		QBUILTIN(qb::dprint, QSTR(54295, "gib: struck "));
		QBUILTIN(qb::dprint, E(G->other)->classname.bits ());
		QBUILTIN(qb::dprint, QSTR(53810, " at "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, speed));
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// VR_Gib_Impact(self, speed / max(1, cvar_hget(cvarh_vr_gib_splat_speed)), dir, "thrown into a monster");
		t0 = speed / qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_gib_splat_speed));
		qc::VR_Gib_Impact(G->self.ofs (), t0, dir, QSTR(54296, "thrown into a monster"));
	}
	// };
}

// vr_carry.qc:2549
void VR_Gib_FadeAnew (int xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_FadeAnew, 2);
	float t0, t1;
	// xGib.nextthink = time + 30 + random() * 15;
	t0 = G->time + 30.0f;
	t1 = qbi::random() * 15.0f;
	t0 = t0 + t1;
	Ent (xGib).set (&qfields::nextthink, t0);
	// };
}

// vr_carry.qc:2554
void VR_MakeGibGrabbable (int xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MakeGibGrabbable, 2);
	float t0;
	int t1 = I(78742); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if(!cvar_hget(cvarh_vr_grab_gibs) || xGib.model == string_null)
	t0 = !qbi::cvar_hget(G->cvarh_vr_grab_gibs);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(xGib)->model, G->string_null));
	}
	if (t0 || QF(t1))
	{
		// return;
		return;
	}
	// setsize(xGib, modelbounds(xGib, 0), modelbounds(xGib, 1));
	QBUILTIN(qb::modelbounds, xGib, 0.0f);
	v0 = QV(OFS_RETURN);
	QBUILTIN(qb::modelbounds, xGib, 1.0f);
	QBUILTIN(qb::setsize, xGib, v0, QV(OFS_RETURN));
	// xGib.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (xGib).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// xGib.touch = VR_Gib_Touch;
	Ent (xGib).set (&qfields::touch, G->VR_Gib_Touch);
	// xGib.handtouch = SUB_Null; // nothing to take: VR_Carry_Setup keeps it as carry_use
	Ent (xGib).set (&qfields::handtouch, G->SUB_Null);
	// if(xGib.flags & FL_MONSTER)
	if ((float)((int)E(xGib)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// xGib.vr_was_monster = TRUE; // (what it drops after: still a monster's, .vr_monster_drop)
		Ent (xGib).set (&qfields::vr_was_monster, G->TRUE_);
	}
	// xGib.flags = (xGib.flags - (xGib.flags & FL_MONSTER)) | FL_FORCEGRABBABLE;
	t0 = (float)((int)(E(xGib)->flags - (float)((int)E(xGib)->flags & (int)G->FL_MONSTER_)) | (int)G->FL_FORCEGRABBABLE_);
	Ent (xGib).set (&qfields::flags, t0);
	// xGib.vr_gib = TRUE;
	Ent (xGib).set (&qfields::vr_gib, G->TRUE_);
	// xGib.vr_gib_made = time; // (harmless as a flung prop for vr_gib_spawn_harmless: VR_Prop_Flung)
	Ent (xGib).set (&qfields::vr_gib_made, G->time);
	// xGib.throwhit = QVR_THROWHIT_HIT;
	Ent (xGib).set (&qfields::throwhit, G->TRUE_);
	// xGib.owner = world;
	Ent (xGib).set (&qfields::owner, G->world);
	// SetThrownWeaponDealDamage(xGib, FALSE);
	qc::SetThrownWeaponDealDamage(xGib, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(xGib, FALSE);
	qc::SetThrownWeaponDisappearOnHit(xGib, G->cVR_OffHand);
	// VR_Carry_Setup(xGib);
	qc::VR_Carry_Setup(xGib);
	// xGib.vr_rigid = 0; // Quake's bounce until it first lands (VR_Gib_Touch) or is picked up; then a rigid body
	Ent (xGib).set (&qfields::vr_rigid, 0.0f);
	// if(xGib.think == SUB_Remove)
	if (E(xGib)->think == G->SUB_Remove)
	{
		// VR_Gib_FadeAnew(xGib);
		qc::VR_Gib_FadeAnew(xGib);
	}
	// };
}

// vr_carry.qc:2610
float VR_Gib_IsDestroyable (int xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_IsDestroyable, 3);
	int t0;
	// return xGib.th_die == VR_Gib_Die && cvar_hget(cvarh_vr_gib_destroy);
	t0 = QI(E(xGib)->th_die == G->VR_Gib_Die);
	if (t0)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_gib_destroy);
	}
	return QF(t0) && F(OFS_RETURN);
}

// vr_carry.qc:2618
float VR_SmallGib_BlowBursts (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlowBursts, 2);
	float t0, t1;
	// return VR_SmallGib_BlowSpared(e) && cvar_hget(cvarh_vr_smallgibs_blow_burst) && cvar_hget(cvarh_vr_smallgibs_destroy) &&
	t0 = qc::VR_SmallGib_BlowSpared(e);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_blow_burst);
	}
	t0 = (t0 && F(OFS_RETURN)) && qbi::cvar_hget(G->cvarh_vr_smallgibs_destroy);
	if (QI(t0))
	{
		// VR_Gib_IsDestroyable(e) && e.carry_player == world;
		F(OFS_RETURN) = qc::VR_Gib_IsDestroyable(e);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = E(e)->carry_player == G->world;
	}
	return t0 && t1;
}

// vr_carry.qc:2629
void VR_Gib_Hit (int xGib, int, float xSpeed, glm::vec3 xStriker, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Hit, 2);
	// VR_Gib_HandImpact(xGib, xSpeed, xStriker, VR_SmallGib_BlowBursts(xGib), xHow);
	F(OFS_RETURN) = qc::VR_SmallGib_BlowBursts(xGib);
	qc::VR_Gib_HandImpact(xGib, xSpeed, xStriker, F(OFS_RETURN), xHow);
	// };
}

// vr_carry.qc:2635
void VR_Gib_MakeDestroyable (int xGib, float xHealthMult)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_MakeDestroyable, 3);
	float t1 = F(78742); // (read before written on a path: the VM's slot)
	float t0;
	// if(!xGib.vr_gib || (xGib.flags & FL_CLIENT) || !cvar_hget(cvarh_vr_gib_destroy))
	t0 = !E(xGib)->vr_gib;
	if (!QI(t0))
	{
		t1 = (float)((int)E(xGib)->flags & (int)G->FL_CLIENT_);
	}
	if ((t0 || t1) || !qbi::cvar_hget(G->cvarh_vr_gib_destroy))
	{
		// return;
		return;
	}
	// xGib.vr_gib_healthmult = xHealthMult;
	Ent (xGib).set (&qfields::vr_gib_healthmult, xHealthMult);
	// xGib.vr_gib_hp = max(1, cvar_hget(cvarh_vr_gib_health) * xHealthMult);
	t0 = qbi::cvar_hget(G->cvarh_vr_gib_health) * xHealthMult;
	F(OFS_RETURN) = qbi::max_(1.0f, t0);
	Ent (xGib).set (&qfields::vr_gib_hp, F(OFS_RETURN));
	// if(xGib.health >= 0)
	if (E(xGib)->health >= 0.0f)
	{
		// xGib.health = -1; // dead meat: a rocket's direct hit looks for some health (T_MissileTouch), a headbutt for more
		Ent (xGib).set (&qfields::health, -1.0f);
	}
	// xGib.th_die = VR_Gib_Die; // a head's own death code (it is the monster) never runs again
	Ent (xGib).set (&qfields::th_die, G->VR_Gib_Die);
	// xGib.th_pain = SUB_NullPain;
	Ent (xGib).set (&qfields::th_pain, G->SUB_NullPain);
	// xGib.takedamage = DAMAGE_NO; // until armed: VR_Gib_Think2
	Ent (xGib).set (&qfields::takedamage, 0.0f);
	// xGib.vr_gib_armtime = time + 0.2;
	Ent (xGib).set (&qfields::vr_gib_armtime, G->time + 0.200000003f);
	// xGib.think2 = VR_Gib_Think2;
	Ent (xGib).set (&qfields::think2, G->VR_Gib_Think2);
	// xGib.nextthink2 = xGib.vr_gib_armtime;
	Ent (xGib).set (&qfields::nextthink2, E(xGib)->vr_gib_armtime);
	// };
}

// vr_carry.qc:2664
float VR_Gib_TurnedByThrower (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_TurnedByThrower, 3);
	float t7 = F(78742); // (read before written on a path: the VM's slot)
	float at, ahead, t0;
	int p;
	glm::vec3 m, o, v6;
	// entity p = g.carry_letgo;
	p = E(g_)->carry_letgo.ofs ();
	// if(p == world || !(p.flags & FL_CLIENT) || cvar_hget(cvarh_vr_gib_burst_on_thrower))
	t0 = p == G->world.ofs ();
	if (!QI(t0))
	{
		t7 = !(float)((int)E(p)->flags & (int)G->FL_CLIENT_);
	}
	if ((t0 || t7) || qbi::cvar_hget(G->cvarh_vr_gib_burst_on_thrower))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector m = '12 12 12';
	m = glm::vec3(12.0f, 12.0f, 12.0f);
	// vector o = g.origin;
	o = E(g_)->origin;
	// float at = o_x >= p.absmin_x - m_x && o_y >= p.absmin_y - m_y && o_z >= p.absmin_z - m_z &&
	t0 = o.x >= (E(p)->absmin.x - m.x);
	if (QI(t0))
	{
		t7 = o.y >= (E(p)->absmin.y - m.y);
	}
	t0 = t0 && t7;
	if (QI(t0))
	{
		t7 = o.z >= (E(p)->absmin.z - m.z);
	}
	t0 = t0 && t7;
	if (QI(t0))
	{
		// o_x <= p.absmax_x + m_x && o_y <= p.absmax_y + m_y && o_z <= p.absmax_z + m_z;
		t7 = o.x <= (E(p)->absmax.x + m.x);
	}
	t0 = t0 && t7;
	if (QI(t0))
	{
		t7 = o.y <= (E(p)->absmax.y + m.y);
	}
	t0 = t0 && t7;
	if (QI(t0))
	{
		t7 = o.z <= (E(p)->absmax.z + m.z);
	}
	at = t0 && t7;
	// if(!at && vlen(o - VRGetEntHandPos(p, cVR_MainHand)) > 16 && vlen(o - VRGetEntHandPos(p, cVR_OffHand)) > 16)
	t0 = !at;
	if (QI(t0))
	{
		t7 = qbi::vlen(o - ((E(p)->handpos * 1.0f) + (E(p)->offhandpos * 0.0f))) > 16.0f;
	}
	if ((t0 && t7) && qbi::vlen(o - ((E(p)->handpos * 0.0f) + (E(p)->offhandpos * 1.0f))) > 16.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float ahead = vlen(g.vr_gib_lastvel) * 0.03 + 12;
	t0 = qbi::vlen(E(g_)->vr_gib_lastvel) * 0.0299999993f;
	ahead = t0 + 12.0f;
	// traceline(o, o + normalize(g.vr_gib_lastvel) * ahead, TRUE, g);
	v6 = qbi::normalize(E(g_)->vr_gib_lastvel) * ahead;
	QBUILTIN(qb::traceline, o, o + v6, G->TRUE_, g_);
	// return trace_fraction >= 1 && !trace_startsolid;
	return (G->trace_fraction >= 1.0f) && (!G->trace_startsolid);
}

// vr_carry.qc:2688
float VR_Gib_HardThrow (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HardThrow, 2);
	float hard, t0;
	// float hard = cvar_hget(cvarh_vr_gib_splat_throw);
	hard = qbi::cvar_hget(G->cvarh_vr_gib_splat_throw);
	// return hard > 0 && g.vr_gib_handspeed >= hard && VR_Gib_IsDestroyable(g);
	t0 = hard > 0.0f && E(g_)->vr_gib_handspeed >= hard;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Gib_IsDestroyable(g_);
	}
	return t0 && F(OFS_RETURN);
}

// vr_carry.qc:2712
float VR_Gib_BurstSpeed (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_BurstSpeed, 4);
	float mult, t0;
	// float mult = 1;
	mult = 1.0f;
	// if(g.vr_sgib)
	if (E(g_)->vr_sgib != 0.0f)
	{
		// mult = cvar_hget(cvarh_vr_gib_burst_small);
		mult = qbi::cvar_hget(G->cvarh_vr_gib_burst_small);
		// else if(g.vr_gib_healthmult >= 1.5)
	}
	else if (E(g_)->vr_gib_healthmult >= 1.5f)
	{
		// mult = cvar_hget(cvarh_vr_gib_burst_head);
		mult = qbi::cvar_hget(G->cvarh_vr_gib_burst_head);
	}
	// return max(0.1, cvar_hget(cvarh_vr_gib_burst_speed) * max(0.01, mult));
	t0 = qbi::cvar_hget(G->cvarh_vr_gib_burst_speed);
	t0 = t0 * qbi::max_(0.00999999978f, mult);
	return qbi::max_(0.100000001f, t0);
}

// vr_carry.qc:2729
float VR_Gib_Impact (int g_, float xIntensity, glm::vec3 xDir, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Impact, 3);
	float t1 = F(78742); // (read before written on a path: the VM's slot)
	float full, wear, burst, t0;
	int ternary, ternary_77509;
	// if(!g.vr_gib || !VR_Gib_IsDestroyable(g))
	if (!E(g_)->vr_gib || !qc::VR_Gib_IsDestroyable(g_))
	{
		// return FALSE;
		return 0.0f;
	}
	// float full = max(1, cvar_hget(cvarh_vr_gib_health) * g.vr_gib_healthmult);
	full = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_gib_health) * E(g_)->vr_gib_healthmult);
	// float wear = 0;
	wear = 0.0f;
	// if(xIntensity >= 1)
	if (xIntensity >= 1.0f)
	{
		// wear = max(full, g.vr_gib_hp);
		wear = qbi::max_(full, E(g_)->vr_gib_hp);
		// else if(xIntensity >= 0.5)
	}
	else if (xIntensity >= 0.5f)
	{
		// wear = full * (xIntensity * 2 - 1);
		wear = full * ((xIntensity * 2.0f) - 1.0f);
	}
	// g.vr_gib_hp = g.vr_gib_hp - wear;
	t1 = QF(QCPP_ADDRESS(g_, fld::vr_gib_hp, 109504));
	QCPP_STOREP(QI(t1), QI(E(g_)->vr_gib_hp - wear));
	// float burst = wear > 0 && g.vr_gib_hp <= 0;
	t0 = wear > 0.0f;
	if (QI(t0))
	{
		t1 = E(g_)->vr_gib_hp <= 0.0f;
	}
	burst = t0 && t1;
	// burst ? "burst" : (wear > 0 ? sprintf("worn, %.1f left", g.vr_gib_hp) : "unhurt")));
	if (burst != 0.0f)
	{
		ternary = QSTR(54220, "burst");
	}
	else
	{
		if (wear > 0.0f)
		{
			t0 = QBUILTINF(qb::sprintf, QSTR(54298, "worn, %.1f left"), E(g_)->vr_gib_hp);
			ternary_77509 = QI(t0);
		}
		else
		{
			ternary_77509 = QSTR(54299, "unhurt");
		}
		ternary = ternary_77509;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54297, "gib: impact (%s) at %.2f of its burst speed: %s\n"), xHow, xIntensity, ternary));
	// if(burst)
	if (burst != 0.0f)
	{
		// if(g.carry_player != world)
		if (E(g_)->carry_player != G->world)
		{
			// VR_Gib_KnockOut(g.carry_player, g);
			qc::VR_Gib_KnockOut(QI(E(g_)->carry_player.bits ()), g_);
		}
		// VR_Gib_Burst(g, xDir);
		qc::VR_Gib_Burst(g_, xDir);
	}
	// return burst;
	return burst;
}

// vr_carry.qc:2796
float VR_Prop_Kind (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Kind, 3);
	float t1 = F(78742); // (read before written on a path: the VM's slot)
	float ternary, t0;
	// if(e.vr_gib)
	if (E(e)->vr_gib != 0.0f)
	{
		// return VR_Gib_IsDestroyable(e) ? VR_PROPK_GIB : VR_PROPK_NONE;
		t0 = qc::VR_Gib_IsDestroyable(e) != 0.0f;
		if (QI(t0))
		{
			ternary = G->TRUE_;
			return ternary;
		}
		ternary = G->cVR_OffHand;
		return ternary;
	}
	// if(!e.takedamage || e.health <= 0 || (e.flags & (FL_MONSTER | FL_CLIENT)) || e.vr_corpse)
	t0 = !E(e)->takedamage;
	if (!QI(t0))
	{
		t1 = E(e)->health <= 0.0f;
	}
	t0 = (t0 || t1) || (float)((int)E(e)->flags & (int)40.0f);
	t1 = E(e)->vr_corpse;
	if (t0 || t1)
	{
		// return VR_PROPK_NONE;
		return 0.0f;
	}
	// if(e.vr_cratekind == 3)
	if (E(e)->vr_cratekind == 3.0f)
	{
		// return VR_PROPK_PIECE;
		return G->VR_ATT_DAGGER_;
	}
	// if(e.vr_cratekind == 1 || e.vr_cratekind == 2)
	if (E(e)->vr_cratekind == 1.0f || E(e)->vr_cratekind == 2.0f)
	{
		// return VR_PROPK_WOOD;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(e.th_die == barrel_explode || e.classname == "func_explode")
	if (E(e)->th_die == G->barrel_explode || QCPP_SEQ(E(e)->classname, QSTR(53698, "func_explode")))
	{
		// return VR_PROPK_EXPLOSIVE;
		return G->AID_PLASMA_;
	}
	// if(e.classname == "breakablewallwithrubble")
	if (QCPP_SEQ(E(e)->classname, QSTR(54300, "breakablewallwithrubble")))
	{
		// return VR_PROPK_STONE;
		return G->AID_LAVA_NAILS_;
	}
	// return AD_BreakKind(e);
	return qc::AD_BreakKind(e);
}

// vr_carry.qc:2825
int VR_Prop_KindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_KindName, 2);
	int ternary;
	// if(xKind == VR_PROPK_GIB)
	if (xKind == G->TRUE_)
	{
		// return "gib";
		return QSTR(54301, "gib");
	}
	// if(xKind == VR_PROPK_PIECE)
	if (xKind == G->VR_ATT_DAGGER_)
	{
		// return "piece";
		return QSTR(54302, "piece");
	}
	// if(xKind == VR_PROPK_WOOD)
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return "wood";
		return QSTR(54303, "wood");
	}
	// if(xKind == VR_PROPK_GLASS)
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return "glass";
		return QSTR(54304, "glass");
	}
	// if(xKind == VR_PROPK_STONE)
	if (xKind == G->AID_LAVA_NAILS_)
	{
		// return "stone";
		return QSTR(54305, "stone");
	}
	// if(xKind == VR_PROPK_METAL)
	if (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return "metal";
		return QSTR(54306, "metal");
	}
	// return xKind == VR_PROPK_EXPLOSIVE ? "explosive" : "none";
	if (xKind == G->AID_PLASMA_)
	{
		ternary = QSTR(54307, "explosive");
		return ternary;
	}
	ternary = QSTR(53498, "none");
	return ternary;
}

// vr_carry.qc:2855
float VR_Prop_Full (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Full, 3);
	// if(e.max_health > 0)
	if (E(e)->max_health > 0.0f)
	{
		// return e.max_health;
		return E(e)->max_health;
	}
	// if(e.vr_prop_full <= 0)
	if (E(e)->vr_prop_full <= 0.0f)
	{
		// e.vr_prop_full = max(1, e.health);
		F(OFS_RETURN) = qbi::max_(1.0f, E(e)->health);
		Ent (e).set (&qfields::vr_prop_full, F(OFS_RETURN));
	}
	// return e.vr_prop_full;
	return E(e)->vr_prop_full;
}

// vr_carry.qc:2869
float VR_Prop_BreakSpeed (int e, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_BreakSpeed, 2);
	float mult, scale, t0;
	// if(xKind == VR_PROPK_GIB)
	if (xKind == G->TRUE_)
	{
		// return VR_Gib_BurstSpeed(e);
		return qc::VR_Gib_BurstSpeed(e);
	}
	// if(xKind == VR_PROPK_PIECE)
	if (xKind == G->VR_ATT_DAGGER_)
	{
		// return max(0.1, cvar_hget(cvarh_vr_prop_break_piece));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_prop_break_piece);
		return qbi::max_(0.100000001f, F(OFS_RETURN));
	}
	// float mult = cvar_hget(cvarh_vr_prop_break_wood);
	mult = qbi::cvar_hget(G->cvarh_vr_prop_break_wood);
	// if(xKind == VR_PROPK_GLASS)
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// mult = cvar_hget(cvarh_vr_prop_break_glass);
		mult = qbi::cvar_hget(G->cvarh_vr_prop_break_glass);
		// else if(xKind == VR_PROPK_STONE)
	}
	else if (xKind == G->AID_LAVA_NAILS_)
	{
		// mult = cvar_hget(cvarh_vr_prop_break_stone);
		mult = qbi::cvar_hget(G->cvarh_vr_prop_break_stone);
		// else if(xKind == VR_PROPK_METAL)
	}
	else if (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// mult = cvar_hget(cvarh_vr_prop_break_metal);
		mult = qbi::cvar_hget(G->cvarh_vr_prop_break_metal);
		// else if(xKind == VR_PROPK_EXPLOSIVE)
	}
	else if (xKind == G->AID_PLASMA_)
	{
		// mult = cvar_hget(cvarh_vr_prop_break_explosive);
		mult = qbi::cvar_hget(G->cvarh_vr_prop_break_explosive);
	}
	// float scale = min(2.5, max(0.5, sqrt(VR_Prop_Full(e) / VR_PROP_BREAK_HEALTH)));
	F(OFS_RETURN) = qc::VR_Prop_Full(e);
	F(OFS_RETURN) = qbi::sqrt(F(OFS_RETURN) / G->VR_PROP_BREAK_HEALTH_);
	scale = qbi::min_(2.5f, qbi::max_(0.5f, F(OFS_RETURN)));
	// return max(0.1, cvar_hget(cvarh_vr_prop_break_speed) * max(0.01, mult) * scale);
	t0 = qbi::cvar_hget(G->cvarh_vr_prop_break_speed);
	t0 = t0 * qbi::max_(0.00999999978f, mult);
	return qbi::max_(0.100000001f, t0 * scale);
}

// vr_carry.qc:2902
float VR_Prop_HandWearFrom (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_HandWearFrom, 4);
	// if(xKind == VR_PROPK_PIECE || xKind == VR_PROPK_GIB)
	if ((xKind == G->VR_ATT_DAGGER_) || (xKind == G->TRUE_))
	{
		// return 0.5;
		return 0.5f;
	}
	// return min(0.95, max(0.05, cvar_hget(cvarh_vr_prop_blow_wear)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_prop_blow_wear);
	F(OFS_RETURN) = qbi::max_(0.0500000007f, F(OFS_RETURN));
	return qbi::min_(0.949999988f, F(OFS_RETURN));
}

// vr_carry.qc:2914
float VR_Prop_WearFrom (int e, float xKind, float xIntensity, float xFrom, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_WearFrom, 2);
	float full, wear, t0, t1;
	int ternary, ternary_77507;
	// float full = VR_Prop_Full(e);
	full = qc::VR_Prop_Full(e);
	// float wear = 0;
	wear = 0.0f;
	// if(xIntensity >= 1)
	if (xIntensity >= 1.0f)
	{
		// wear = max(full, e.health);
		wear = qbi::max_(full, E(e)->health);
		// else if(xIntensity >= xFrom)
	}
	else if (xIntensity >= xFrom)
	{
		// wear = full * (xIntensity - xFrom) / (1 - xFrom);
		wear = (full * (xIntensity - xFrom)) / (1.0f - xFrom);
	}
	// VR_Prop_KindName(xKind), xHow, xIntensity, VR_Prop_BreakSpeed(e, xKind), wear <= 0 ? "unhurt" :
	I(OFS_RETURN) = qc::VR_Prop_KindName(xKind);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Prop_BreakSpeed(e, xKind);
	t1 = F(OFS_RETURN);
	if (wear <= 0.0f)
	{
		ternary = QSTR(54299, "unhurt");
		// (wear >= e.health ? "broken" : sprintf("damaged by %.1f, %.1f of %.0f left", wear, e.health - wear, full))));
	}
	else
	{
		if (wear >= E(e)->health)
		{
			ternary_77507 = QSTR(54309, "broken");
		}
		else
		{
			ternary_77507 = QBUILTINI(qb::sprintf, QSTR(54310, "damaged by %.1f, %.1f of %.0f left"), wear, E(e)->health - wear, full);
		}
		ternary = ternary_77507;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54308, "prop: %s (%s) impact (%s) at %.2f of its break speed (%.2f m..."), E(e)->classname.bits (), t0, xHow, xIntensity, t1, ternary));
	// return wear;
	return wear;
}

// vr_carry.qc:2933
float VR_Prop_Wear (int e, float xKind, float xIntensity, int xHow)
{
	const FnFrame frame (fnum::VR_Prop_Wear, 6);
	// return VR_Prop_WearFrom(e, xKind, xIntensity, 0.5, xHow);
	return qc::VR_Prop_WearFrom(e, xKind, xIntensity, 0.5f, xHow);
}

// vr_carry.qc:2940
float VR_Prop_Impact (int e, float xIntensity, glm::vec3 xDir, int xHow, int xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Impact, 2);
	float t1 = F(78742); // (read before written on a path: the VM's slot)
	float kind, wear, ternary, t0;
	// float kind = VR_Prop_Kind(e);
	kind = qc::VR_Prop_Kind(e);
	// if(kind == VR_PROPK_GIB)
	if (kind == G->TRUE_)
	{
		// return VR_Gib_Impact(e, xIntensity, xDir, xHow);
		return qc::VR_Gib_Impact(e, xIntensity, xDir, xHow);
	}
	// if(kind == VR_PROPK_NONE)
	if (kind == G->cVR_OffHand)
	{
		// return FALSE;
		return 0.0f;
	}
	// float wear = VR_Prop_WearFrom(e, kind, xIntensity, vr_prop_held_hit ? VR_Prop_HandWearFrom(kind) : 0.5, xHow);
	if (G->vr_prop_held_hit != 0.0f)
	{
		t0 = qc::VR_Prop_HandWearFrom(kind);
		ternary = t0;
	}
	else
	{
		ternary = 0.5f;
	}
	wear = qc::VR_Prop_WearFrom(e, kind, xIntensity, ternary, xHow);
	// if(wear <= 0)
	if (wear <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// T_Damage(e, xBy, xBy, wear);
	qc::T_Damage(e, xBy, xBy, wear);
	// return e.takedamage == DAMAGE_NO || e.health <= 0 || (kind == VR_PROPK_PIECE && e.vr_cratekind != 3);
	t0 = E(e)->takedamage == G->cVR_OffHand;
	if (!QI(t0))
	{
		t1 = E(e)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = kind == G->VR_ATT_DAGGER_ && E(e)->vr_cratekind != 3.0f;
	}
	return t0 || t1;
}

// vr_carry.qc:2970
float VR_Prop_BlowDamage (int targ, float xDamage, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_BlowDamage, 2);
	const Ent self = game::self ();
	float t4 = F(77513); // (read before written on a path: the VM's slot)
	float kind, punch, heft, ternary, speed, intensity, t0;
	int ternary_77508;
	// float kind = VR_Prop_Kind(targ);
	kind = qc::VR_Prop_Kind(targ);
	// if(kind == VR_PROPK_NONE || kind == VR_PROPK_GIB || !VRHandsTracked(self) || !self.ishuman)
	t0 = (kind == G->cVR_OffHand) || (kind == G->TRUE_);
	if (!QI(t0))
	{
		t4 = !(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)));
	}
	if ((t0 || t4) || !self->ishuman)
	{
		// return -1;
		return -1.0f;
	}
	// if(time < targ.vr_gib_hittime + VR_GIB_HIT_GAP)
	if (G->time < (E(targ)->vr_gib_hittime + G->VR_PARRY_ROCK_))
	{
		// return 0;
		return 0.0f;
	}
	// targ.vr_gib_hittime = time;
	Ent (targ).set (&qfields::vr_gib_hittime, G->time);
	// float punch = cvar_hget(cvarh_vr_dmg_fist) * VR_Blow_Strength(xHand) * VR_Blow_Counter(xHand) * VR_Blow_Exhaust(xHand) *
	t0 = qbi::cvar_hget(G->cvarh_vr_dmg_fist);
	t0 = t0 * qc::VR_Blow_Strength(xHand);
	t0 = t0 * qc::VR_Blow_Counter(xHand);
	t0 = t0 * qc::VR_Blow_Exhaust(xHand);
	// cvar_hget(cvarh_vr_melee_dmg_multiplier) * VRMeleeDmgQuadMult();
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_melee_dmg_multiplier);
	punch = t0 * qc::VRMeleeDmgQuadMult();
	// float heft = punch > 0 ? sqrt(min(4, max(0.25, xDamage / punch))) : 1;
	if (punch > 0.0f)
	{
		t0 = qbi::sqrt(qbi::min_(4.0f, qbi::max_(0.25f, xDamage / punch)));
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	heft = ternary;
	// float speed = VR_Blow(xHand).mh_speed;
	speed = E(qc::VR_Blow(xHand))->mh_speed;
	// float intensity = speed * VR_Blow_Exhaust(xHand) * heft / VR_Prop_BreakSpeed(targ, kind);
	t0 = speed * qc::VR_Blow_Exhaust(xHand);
	t0 = t0 * heft;
	intensity = t0 / qc::VR_Prop_BreakSpeed(targ, kind);
	// return VR_Prop_WearFrom(targ, kind, intensity, VR_Prop_HandWearFrom(kind), sprintf("the %s hand's blow at %.2f m/s, heft %.2f",
	F(OFS_RETURN) = qc::VR_Prop_HandWearFrom(kind);
	// xHand == cVR_MainHand ? "main" : "off", speed, heft));
	t4 = F(OFS_RETURN);
	if (xHand == G->TRUE_)
	{
		ternary_77508 = QSTR(53500, "main");
	}
	else
	{
		ternary_77508 = QSTR(53501, "off");
	}
	QBUILTIN(qb::sprintf, QSTR(54311, "the %s hand's blow at %.2f m/s, heft %.2f"), ternary_77508, speed, heft);
	return qc::VR_Prop_WearFrom(targ, kind, intensity, t4, QI(F(OFS_RETURN)));
}

// vr_carry.qc:3000
float VR_Prop_HeldSmash (int box, glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_HeldSmash, 2);
	float t5 = F(78746); // (read before written on a path: the VM's slot)
	float kind, retrace, burst, hand, ternary, into, intensity, t0;
	int t1 = I(77528); // (read before written on a path: the VM's slot)
	int what, e;
	glm::vec3 n, otherVel, to, half, v0;
	// float kind = VR_Prop_Kind(box);
	kind = qc::VR_Prop_Kind(box);
	// if(kind == VR_PROPK_NONE || box.carry_player != self || box.velocity == '0 0 0')
	t0 = kind == G->cVR_OffHand;
	if (!QI(t0))
	{
		t1 = QI(E(box)->carry_player != G->self);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(qveq(E(box)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)));
	}
	if (t0 || QF(t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector n = '0 0 0';
	n = glm::vec3(0.0f, 0.0f, 0.0f);
	// vector otherVel = '0 0 0';
	otherVel = glm::vec3(0.0f, 0.0f, 0.0f);
	// string what = "the level";
	what = QSTR(54288, "the level");
	// float retrace = FALSE;
	retrace = 0.0f;
	// vector to = xTo;
	to = xTo;
	// if(kind != VR_PROPK_GIB && (trace_fraction >= 1 || trace_startsolid) && xTo != xFrom)
	t0 = kind != G->TRUE_;
	if (QI(t0))
	{
		t1 = QI((G->trace_fraction >= 1.0f) || G->trace_startsolid);
	}
	t0 = t0 && QF(t1);
	if (t0 && qvne(xTo, xFrom))
	{
		// vector half = (box.maxs - box.mins) * 0.5;
		half = (E(box)->maxs - E(box)->mins) * 0.5f;
		// to = xTo + normalize(xTo - xFrom) * max(1, min(half_x, min(half_y, half_z)));
		QSETV(OFS_RETURN, qbi::normalize(xTo - xFrom));
		v0 = QV(OFS_RETURN);
		F(OFS_RETURN) = qbi::min_(half.y, half.z);
		v0 = v0 * qbi::max_(1.0f, qbi::min_(half.x, F(OFS_RETURN)));
		to = xTo + v0;
		// traceline(xFrom, to, TRUE, self);
		QBUILTIN(qb::traceline, xFrom, to, G->TRUE_, G->self);
		// retrace = TRUE;
		retrace = G->TRUE_;
	}
	// if(trace_fraction < 1 && !trace_startsolid)
	if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid))
	{
		// n = trace_plane_normal;
		n = G->trace_plane_normal;
		// otherVel = trace_ent.velocity; // (a door, a lift)
		otherVel = E(G->trace_ent)->velocity;
		// else
		// traceline(xFrom, to, FALSE, self); // (held, it is not solid: the line passes it)
	}
	else
	{
		QBUILTIN(qb::traceline, xFrom, to, G->cVR_OffHand, G->self);
		// retrace = TRUE;
		retrace = G->TRUE_;
		// entity e = trace_ent;
		e = G->trace_ent.ofs ();
		// if(trace_fraction < 1 && !trace_startsolid && e != world && e != box &&
		t0 = (G->trace_fraction < 1.0f) && (!G->trace_startsolid);
		t0 = t0 && (e != G->world.ofs ());
		t1 = QI(e != box);
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			// (e.solid == SOLID_BBOX || e.solid == SOLID_SLIDEBOX || e.solid == SOLID_BSP))
			t1 = QI(E(e)->solid == G->VR_ATT_DAGGER_);
			if (!t1)
			{
				t5 = E(e)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			t1 = QI(QF(t1) || t5);
			if (!t1)
			{
				t5 = E(e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			t1 = QI(QF(t1) || t5);
		}
		if (t0 && QF(t1))
		{
			// n = trace_plane_normal;
			n = G->trace_plane_normal;
			// otherVel = e.velocity;
			otherVel = E(e)->velocity;
			// what = e.classname;
			what = E(e)->classname.id ();
		}
		// float burst = FALSE;
	}
	burst = 0.0f;
	// if(n != '0 0 0')
	if (qvne(n, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// float hand = self.mainhand_held == box ? cVR_MainHand : cVR_OffHand;
		if (E(G->self)->mainhand_held.ofs () == box)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// float into = min(-((box.velocity - otherVel) * n) * (1 / VRMetersToUnits()), -(VRGetEntHandVel(self, hand) * n));
		t0 = 0.0f - qdot(E(box)->velocity - otherVel, n);
		t1 = QI(1.0f / qc::VRMetersToUnits());
		t0 = t0 * QF(t1);
		into = qbi::min_(t0, 0.0f - qdot((E(G->self)->handvel * float(hand != G->cVR_OffHand)) + (E(G->self)->offhandvel * float(hand == G->cVR_OffHand)), n));
		// float intensity = into / VR_Prop_BreakSpeed(box, kind);
		intensity = into / qc::VR_Prop_BreakSpeed(box, kind);
		// if(intensity >= VR_Prop_HandWearFrom(kind))
		t0 = intensity >= qc::VR_Prop_HandWearFrom(kind);
		if (QI(t0))
		{
			// vr_prop_held_hit = TRUE;
			G->vr_prop_held_hit = G->TRUE_;
			// burst = VR_Prop_Impact(box, intensity, box.velocity, sprintf("held, smashed into %s at %.2f m/s", what, into), self);
			QBUILTIN(qb::sprintf, QSTR(54312, "held, smashed into %s at %.2f m/s"), what, into);
			burst = qc::VR_Prop_Impact(box, intensity, E(box)->velocity, QI(F(OFS_RETURN)), G->self.ofs ());
			// vr_prop_held_hit = FALSE;
			G->vr_prop_held_hit = G->cVR_OffHand;
		}
		// if(retrace && !burst)
	}
	if (retrace && (!burst))
	{
		// traceline(xFrom, xTo, TRUE, self);
		QBUILTIN(qb::traceline, xFrom, xTo, G->TRUE_, G->self);
	}
	// return burst;
	return burst;
}

// vr_carry.qc:3063
float VR_Gib_HandImpact (int g_, float xSpeed, glm::vec3 xStriker, float xStill, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HandImpact, 4);
	float into, cap, t0, t1;
	glm::vec3 rel, dir, v, v0;
	// if(time < g.vr_gib_hittime + VR_GIB_HIT_GAP)
	if (G->time < (E(g_)->vr_gib_hittime + G->VR_PARRY_ROCK_))
	{
		// return FALSE;
		return 0.0f;
	}
	// g.vr_gib_hittime = time;
	Ent (g_).set (&qfields::vr_gib_hittime, G->time);
	// vector rel = xStriker - g.velocity;
	rel = xStriker - E(g_)->velocity;
	// vector dir = normalize(rel);
	dir = qbi::normalize(rel);
	// if(VR_Gib_Impact(g, xSpeed / VR_Gib_BurstSpeed(g), dir, xHow) || xStill || !g.vr_gib)
	t0 = xSpeed / qc::VR_Gib_BurstSpeed(g_);
	t0 = qc::VR_Gib_Impact(g_, t0, dir, xHow);
	t1 = t0 != 0.0f;
	t0 = t0 || xStill;
	if (!QI(t0))
	{
		t1 = !E(g_)->vr_gib;
	}
	if (t0 || t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float into = rel * dir;
	into = qdot(rel, dir);
	// if(into > 0)
	if (into > 0.0f)
	{
		// vector v = g.velocity + dir * (into * (1 + max(0, min(1, cvar_hget(cvarh_vr_gib_bounce)))));
		v0 = E(g_)->velocity;
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_gib_bounce);
		t0 = 1.0f + qbi::max_(0.0f, qbi::min_(1.0f, F(OFS_RETURN)));
		v = v0 + (dir * (into * t0));
		// float cap = 15 * VRMetersToUnits();
		cap = 15.0f * qc::VRMetersToUnits();
		// if(vlen(v) > cap)
		t0 = qbi::vlen(v) > cap;
		if (QI(t0))
		{
			// v = normalize(v) * cap;
			v = qbi::normalize(v) * cap;
		}
		// dprint(sprintf("gib: bounced off the hit: %v to %v\n", g.velocity, v));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54313, "gib: bounced off the hit: %v to %v\n"), E(g_)->velocity, v));
		// g.velocity = v;
		Ent (g_).set (&qfields::velocity, v);
		// g.flags = g.flags - (g.flags & FL_ONGROUND);
		t0 = E(g_)->flags - (float)((int)E(g_)->flags & (int)G->FL_ONGROUND_);
		Ent (g_).set (&qfields::flags, t0);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_carry.qc:3095
void VR_Gib_Think2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Think2, 2);
	const Ent self = game::self ();
	float destroyable, hardThrow, next, splat, lastSpeed, stickSpeed, into, stuck;
	int t1 = I(77515); // (read before written on a path: the VM's slot)
	int t2 = I(77516); // (read before written on a path: the VM's slot)
	int ternary, t0;
	glm::vec3 change, across, v0, v1;
	// float destroyable = VR_Gib_IsDestroyable(self);
	destroyable = qc::VR_Gib_IsDestroyable(G->self.ofs ());
	// float hardThrow = VR_Gib_HardThrow(self);
	hardThrow = qc::VR_Gib_HardThrow(G->self.ofs ());
	// if(!destroyable)
	if (!QI(destroyable))
	{
		// self.takedamage = DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
		// if(cvar_hget(cvarh_vr_gore_stick_thrown) <= 0)
		t0 = QI(qbi::cvar_hget(G->cvarh_vr_gore_stick_thrown) <= 0.0f);
		if (t0)
		{
			// self.vr_gib_flight = 0;
			self.set (&qfields::vr_gib_flight, 0.0f);
			// return;
			return;
		}
		// float next = 0;
	}
	next = 0.0f;
	// if(destroyable && !self.takedamage)
	t0 = QI(destroyable != 0.0f);
	if (t0)
	{
		t0 = QI(!self->takedamage);
	}
	if (destroyable && QF(t0))
	{
		// if(time >= self.vr_gib_armtime && self.carry_player == world)
		t0 = QI(G->time >= self->vr_gib_armtime);
		if (t0)
		{
			t1 = QI(self->carry_player == G->world);
		}
		if (QF(t0) && QF(t1))
		{
			// self.takedamage = DAMAGE_YES; // not DAMAGE_AIM: no autoaim at it
			self.set (&qfields::takedamage, G->TRUE_);
			// else
			// next = time + 0.1; // picked up at once: armed once let go of
		}
		else
		{
			next = G->time + 0.100000001f;
			// if(self.vr_gib_flight && (time >= self.vr_gib_flight || self.carry_player != world))
		}
	}
	t0 = QI(self->vr_gib_flight);
	t1 = QI(QF(t0) != 0.0f);
	if (t1)
	{
		t1 = QI(G->time >= self->vr_gib_flight);
		if (!t1)
		{
			t2 = QI(self->carry_player != G->world);
		}
		t1 = QI(QF(t1) || QF(t2));
	}
	if (QF(t0) && QF(t1))
	{
		// self.vr_gib_flight = 0;
		self.set (&qfields::vr_gib_flight, 0.0f);
	}
	// if(self.vr_gib_flight)
	if (self->vr_gib_flight != 0.0f)
	{
		// float splat = cvar_hget(cvarh_vr_gib_splat_speed);
		splat = qbi::cvar_hget(G->cvarh_vr_gib_splat_speed);
		// vector change = self.velocity - self.vr_gib_lastvel;
		change = self->velocity - self->vr_gib_lastvel;
		// float lastSpeed = vlen(self.vr_gib_lastvel);
		lastSpeed = qbi::vlen(self->vr_gib_lastvel);
		// if(vlen(change) >= min(splat, lastSpeed * 0.5) && VR_Gib_TurnedByThrower(self))
		F(OFS_RETURN) = qbi::vlen(change);
		F(OFS_PARM0) = splat;
		F(OFS_PARM1) = lastSpeed * 0.5f;
		t0 = QI(F(OFS_RETURN));
		QCPP_BUILTIN(110195, 2, 57); // min
		t0 = QI(QF(t0) >= F(OFS_RETURN));
		if (t0)
		{
			F(OFS_RETURN) = qc::VR_Gib_TurnedByThrower(G->self.ofs ());
		}
		if (QF(t0) && F(OFS_RETURN))
		{
			// lastSpeed, time - self.vr_gib_releasetime));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54314, "gib: turned by its thrower's body or hands at %.1f, %.2f s a..."), lastSpeed, G->time - self->vr_gib_releasetime));
			// self.vr_gib_lastvel = self.velocity;
			self.set (&qfields::vr_gib_lastvel, self->velocity);
			// self.nextthink2 = time + 0.01;
			self.set (&qfields::nextthink2, G->time + 0.00999999978f);
			// return;
			return;
		}
		// if(destroyable && lastSpeed >= splat && vlen(change) >= splat)
		t0 = QI(destroyable && (lastSpeed >= splat));
		if (t0)
		{
			t1 = QI(qbi::vlen(change) >= splat);
		}
		if (QF(t0) && QF(t1))
		{
			// lastSpeed, time - self.vr_gib_releasetime, vlen(self.origin - self.carry_letgo.origin), self.velocity));
			t0 = QI(G->time - self->vr_gib_releasetime);
			F(OFS_RETURN) = qbi::vlen(self->origin - E(self->carry_letgo)->origin);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54315, "gib: struck the world at %.1f, %.2f s after it was let go of..."), lastSpeed, t0, F(OFS_RETURN), self->velocity));
			// VR_Gib_Impact(self, vlen(change) / max(1, splat), self.vr_gib_lastvel, "thrown into the world");
			t0 = QI(qbi::vlen(change));
			t0 = QI(QF(t0) / qbi::max_(1.0f, splat));
			qc::VR_Gib_Impact(G->self.ofs (), QF(t0), self->vr_gib_lastvel, QSTR(54316, "thrown into the world"));
			// return;
			return;
		}
		// float stickSpeed = cvar_hget(cvarh_vr_gore_stick_speed);
		stickSpeed = qbi::cvar_hget(G->cvarh_vr_gore_stick_speed);
		// if(lastSpeed >= stickSpeed && vlen(change) >= max(stickSpeed, lastSpeed * 0.25) &&
		t0 = QI(lastSpeed >= stickSpeed);
		if (t0)
		{
			F(OFS_RETURN) = qbi::vlen(change);
			F(OFS_PARM0) = stickSpeed;
			F(OFS_PARM1) = lastSpeed * 0.25f;
			t1 = QI(F(OFS_RETURN));
			QCPP_BUILTIN(110265, 2, 58); // max
			t1 = QI(QF(t1) >= F(OFS_RETURN));
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			// (cvar_hget(cvarh_vr_gore_stick_thrown) > 0 || hardThrow))
			t1 = QI(qbi::cvar_hget(G->cvarh_vr_gore_stick_thrown) > 0.0f);
			t1 = QI(QF(t1) || hardThrow);
		}
		if (QF(t0) && QF(t1))
		{
			// traceline(self.origin, self.origin + normalize(self.vr_gib_lastvel) * 40, TRUE, self);
			v0 = self->origin;
			v1 = qbi::normalize(self->vr_gib_lastvel) * 40.0f;
			QBUILTIN(qb::traceline, self->origin, v0 + v1, G->TRUE_, G->self);
			// vector across = self.vr_gib_lastvel;
			across = self->vr_gib_lastvel;
			// across_z = 0;
			across.z = 0.0f;
			// if((trace_fraction >= 1 || trace_startsolid || trace_plane_normal_z > 0.7) && vlen(across) > 1)
			t1 = QI(G->trace_plane_normal.z > 0.699999988f);
			t0 = QI(((G->trace_fraction >= 1.0f) || G->trace_startsolid) || QF(t1));
			if (t0)
			{
				t1 = QI(qbi::vlen(across) > 1.0f);
			}
			if (QF(t0) && QF(t1))
			{
				// traceline(self.origin, self.origin + normalize(across) * 24, TRUE, self);
				v0 = self->origin;
				v1 = qbi::normalize(across) * 24.0f;
				QBUILTIN(qb::traceline, self->origin, v0 + v1, G->TRUE_, G->self);
			}
			// float into = -(self.vr_gib_lastvel * trace_plane_normal);
			into = 0.0f - qdot(self->vr_gib_lastvel, G->trace_plane_normal);
			// if(trace_fraction < 1 && !trace_startsolid && into >= stickSpeed && change * trace_plane_normal >= into * 0.25)
			t0 = QI((G->trace_fraction < 1.0f) && (!G->trace_startsolid));
			t1 = QI(into >= stickSpeed);
			t0 = QI(QF(t0) && QF(t1));
			if (t0)
			{
				t1 = QI(qdot(change, G->trace_plane_normal) >= (into * 0.25f));
			}
			if (QF(t0) && QF(t1))
			{
				// if(hardThrow)
				if (hardThrow != 0.0f)
				{
					// "it was let go of: burst\n", self.vr_gib_handspeed, lastSpeed, into, time - self.vr_gib_releasetime));
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54317, "gib: thrown hard (the hand at %.1f m/s) into the world at %...."), self->vr_gib_handspeed, lastSpeed, into, G->time - self->vr_gib_releasetime));
					// VR_Gib_Impact(self, self.vr_gib_handspeed / max(0.1, cvar_hget(cvarh_vr_gib_splat_throw)),
					t0 = QI(self->vr_gib_handspeed);
					t0 = QI(QF(t0) / qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_gib_splat_throw)));
					// self.vr_gib_lastvel, "thrown hard into the world");
					qc::VR_Gib_Impact(G->self.ofs (), QF(t0), self->vr_gib_lastvel, QSTR(54318, "thrown hard into the world"));
					// return;
					return;
				}
				// vr_gore_stick_thrown = min(1, cvar_hget(cvarh_vr_gore_stick_thrown));
				G->vr_gore_stick_thrown = qbi::min_(1.0f, qbi::cvar_hget(G->cvarh_vr_gore_stick_thrown));
				// float stuck = VR_Gore_Stick(self, trace_endpos, trace_plane_normal, lastSpeed);
				stuck = qc::VR_Gore_Stick(G->self.ofs (), G->trace_endpos, G->trace_plane_normal, lastSpeed);
				// vr_gore_stick_thrown = 0;
				G->vr_gore_stick_thrown = 0.0f;
				// if(stuck)
				if (stuck != 0.0f)
				{
					// self.vr_gib_flight = 0;
					self.set (&qfields::vr_gib_flight, 0.0f);
					// return; // (VR_Gib_StuckThink2 has it now)
					return;
				}
				// lastSpeed, vlen(change), time - self.vr_gib_releasetime, trace_fraction >= 1 ? " (no wall ahead)" :
			}
			F(OFS_RETURN) = qbi::vlen(change);
			t0 = QI(G->time - self->vr_gib_releasetime);
			t2 = QI(F(OFS_RETURN));
			if (G->trace_fraction >= 1.0f)
			{
				ternary = QSTR(54320, " (no wall ahead)");
				// sprintf(" (a surface facing %.2f up, %.0f into it)", trace_plane_normal_z, into)));
			}
			else
			{
				ternary = QBUILTINI(qb::sprintf, QSTR(54321, " (a surface facing %.2f up, %.0f into it)"), G->trace_plane_normal.z, into);
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54319, "gib: struck the world at %.1f (turned by %.1f), %.2f s after..."), lastSpeed, t2, t0, ternary));
		}
		// self.vr_gib_lastvel = self.velocity;
		self.set (&qfields::vr_gib_lastvel, self->velocity);
		// next = time + 0.01; // the next frame
		next = G->time + 0.00999999978f;
	}
	// if(next)
	if (next != 0.0f)
	{
		// self.nextthink2 = next;
		self.set (&qfields::nextthink2, next);
	}
	// };
}

// vr_carry.qc:3203
void VR_Gib_Released (int xGib, float xSpeed, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Released, 3);
	float stick, destroyable, watch, ternary, t0, t1;
	// float stick = xGib.vr_gib && cvar_hget(cvarh_vr_gore_stick_thrown) > 0 && cvar_hget(cvarh_vr_gore) > 0 &&
	t0 = E(xGib)->vr_gib;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_gore_stick_thrown) > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_gore) > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// cvar_hget(cvarh_vr_gore_stick) > 0;
		t1 = qbi::cvar_hget(G->cvarh_vr_gore_stick) > 0.0f;
	}
	stick = t0 && t1;
	// float destroyable = VR_Gib_IsDestroyable(xGib);
	destroyable = qc::VR_Gib_IsDestroyable(xGib);
	// if(!destroyable && !stick)
	if ((!destroyable) && (!stick))
	{
		// return;
		return;
	}
	// xGib.vr_gib_releasetime = time;
	Ent (xGib).set (&qfields::vr_gib_releasetime, G->time);
	// xGib.vr_gib_releasehand = xHand;
	Ent (xGib).set (&qfields::vr_gib_releasehand, xHand);
	// float watch = destroyable ? cvar_hget(cvarh_vr_gib_splat_speed) : 100000;
	if (destroyable != 0.0f)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_gib_splat_speed);
		ternary = t0;
	}
	else
	{
		ternary = 100000.0f;
	}
	watch = ternary;
	// if(stick || VR_Gib_HardThrow(xGib))
	if (!(stick != 0.0f))
	{
		F(OFS_RETURN) = qc::VR_Gib_HardThrow(xGib);
	}
	if (stick || F(OFS_RETURN))
	{
		// watch = min(watch, cvar_hget(cvarh_vr_gore_stick_speed));
		watch = qbi::min_(watch, qbi::cvar_hget(G->cvarh_vr_gore_stick_speed));
	}
	// if(xSpeed < max(1, watch))
	t0 = xSpeed < qbi::max_(1.0f, watch);
	if (QI(t0))
	{
		// return;
		return;
	}
	// dprint("gib: thrown at "); dprint(vtos(xGib.velocity)); dprint("\n");
	QBUILTIN(qb::dprint, QSTR(54322, "gib: thrown at "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(xGib)->velocity));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// xGib.vr_gib_flight = time + 3;
	Ent (xGib).set (&qfields::vr_gib_flight, G->time + 3.0f);
	// xGib.vr_gib_lastvel = xGib.velocity;
	Ent (xGib).set (&qfields::vr_gib_lastvel, E(xGib)->velocity);
	// xGib.think2 = VR_Gib_Think2;
	Ent (xGib).set (&qfields::think2, G->VR_Gib_Think2);
	// xGib.nextthink2 = time + 0.01;
	Ent (xGib).set (&qfields::nextthink2, G->time + 0.00999999978f);
	// };
}

// vr_carry.qc:3232
float VR_Gib_Damage (int targ, int inflictor, int, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Damage, 2);
	float t0;
	glm::vec3 dir, v0, v1;
	// if(!cvar_hget(cvarh_vr_gib_destroy))
	t0 = qbi::cvar_hget(G->cvarh_vr_gib_destroy);
	if (!QI(t0))
	{
		// targ.takedamage = DAMAGE_NO;
		Ent (targ).set (&qfields::takedamage, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(targ.carry_player != world || damage <= 0)
	if ((E(targ)->carry_player != G->world) || (damage <= 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector dir = '0 0 0';
	dir = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(inflictor != world && inflictor != targ)
	if ((inflictor != G->world.ofs ()) && (inflictor != targ))
	{
		// dir = normalize((targ.absmin + targ.absmax) * 0.5 - (inflictor.absmin + inflictor.absmax) * 0.5);
		v0 = (E(targ)->absmin + E(targ)->absmax) * 0.5f;
		dir = qbi::normalize(v0 - ((E(inflictor)->absmin + E(inflictor)->absmax) * 0.5f));
	}
	// targ.vr_gib_hp = targ.vr_gib_hp - damage;
	Ent (targ).set (&qfields::vr_gib_hp, E(targ)->vr_gib_hp - damage);
	// dprint("gib: hit by "); dprint(inflictor.classname); dprint(" for "); dprint(ftos(damage)); dprint(", ");
	QBUILTIN(qb::dprint, QSTR(54323, "gib: hit by "));
	QBUILTIN(qb::dprint, E(inflictor)->classname.bits ());
	QBUILTIN(qb::dprint, QSTR(54324, " for "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, damage));
	QBUILTIN(qb::dprint, QSTR(54021, ", "));
	// dprint(ftos(max(0, targ.vr_gib_hp))); dprint(" left\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::max_(0.0f, E(targ)->vr_gib_hp)));
	QBUILTIN(qb::dprint, QSTR(54325, " left\n"));
	// if(targ.vr_gib_hp <= 0)
	if (E(targ)->vr_gib_hp <= 0.0f)
	{
		// VR_Gib_Burst(targ, dir);
		qc::VR_Gib_Burst(targ, dir);
		// return TRUE;
		return G->TRUE_;
	}
	// targ.velocity = targ.velocity + dir * min(400, damage * 12) + '0 0 1' * min(150, damage * 4);
	v0 = E(targ)->velocity;
	v1 = dir * qbi::min_(400.0f, damage * 12.0f);
	v0 = v0 + v1;
	v1 = glm::vec3(0.0f, 0.0f, 1.0f) * qbi::min_(150.0f, damage * 4.0f);
	Ent (targ).set (&qfields::velocity, v0 + v1);
	// targ.flags = targ.flags - (targ.flags & FL_ONGROUND);
	t0 = E(targ)->flags - (float)((int)E(targ)->flags & (int)G->FL_ONGROUND_);
	Ent (targ).set (&qfields::flags, t0);
	// return TRUE;
	return G->TRUE_;
}

// vr_carry.qc:3265
void VR_Gib_Die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Die, 3);
	// VR_Gib_Burst(self, '0 0 0');
	I(OFS_PARM0) = G->self.ofs ();
	QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
	QCPP_CALL(110556, 2, qct::VR_Gib_Burst);
	// };
}

// vr_carry.qc:3273
void VR_Head_StopFlies (int xHead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Head_StopFlies, 3);
	// if(xHead.vr_flies)
	if (E(xHead)->vr_flies != 0.0f)
	{
		// xHead.vr_flies = FALSE;
		Ent (xHead).set (&qfields::vr_flies, 0.0f);
		// sound(xHead, 6, "misc/null.wav", 1, ATTN_STATIC);
		qc::sound(xHead, 6.0f, QSTR(54326, "misc/null.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// dprint("head: flies stopped at "); dprint(vtos(xHead.origin)); dprint("\n");
		QBUILTIN(qb::dprint, QSTR(54327, "head: flies stopped at "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(xHead)->origin));
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	}
	// };
}

// vr_carry.qc:3285
void VR_Head_RemoveSilenced ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Head_RemoveSilenced, 6);
	// sound(self, 6, "misc/null.wav", 1, ATTN_STATIC);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = 6.0f;
	I(OFS_PARM2) = QSTR(54326, "misc/null.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_CALL(110583, 5, qct::sound);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(110585, 1, 14); // remove
	// };
}

// vr_carry.qc:3297
void VR_BloodMist (glm::vec3 org, glm::vec3 xDir, float size)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BloodMist, 1);
	float i;
	glm::vec3 d, v0;
	// for(i = 0; i < 3; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 3.0f)) break;
		// d_x = crandom() * 6;
		d.x = qc::crandom() * 6.0f;
		// d_y = crandom() * 6;
		d.y = qc::crandom() * 6.0f;
		// d_z = crandom() * 6;
		d.z = qc::crandom() * 6.0f;
		// particle2(org + d, d * 0.5, QVR_PARTICLE_PRESET_BLOOD, 12 * size);
		QBUILTIN(qb::particle2, org + d, d * 0.5f, G->TRUE_, 12.0f * size);
		// }
		i = i + 1.0f;
	}
	// for(i = 0; i < 4; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 4.0f)) break;
		// d_x = crandom();
		d.x = qc::crandom();
		// d_y = crandom();
		d.y = qc::crandom();
		// d_z = crandom() * 0.7;
		d.z = qc::crandom() * 0.699999988f;
		// particle2(org, normalize(d) * 22, QVR_PARTICLE_PRESET_BLOOD, 8 * size);
		v0 = qbi::normalize(d) * 22.0f;
		QBUILTIN(qb::particle2, org, v0, G->TRUE_, 8.0f * size);
		// }
		i = i + 1.0f;
	}
	// if(xDir != '0 0 0')
	if (qvne(xDir, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// particle2(org, normalize(xDir) * 30, QVR_PARTICLE_PRESET_BLOOD, 16 * size);
		v0 = qbi::normalize(xDir) * 30.0f;
		QBUILTIN(qb::particle2, org, v0, G->TRUE_, 16.0f * size);
	}
	// };
}

// vr_carry.qc:3329
glm::vec3 VR_Gib_Middle (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Middle, 7);
	glm::vec3 f0, r0, u0, a, mid, at, v0;
	// vector f0 = v_forward, r0 = v_right, u0 = v_up; // (the caller's kept)
	f0 = G->v_forward;
	r0 = G->v_right;
	u0 = G->v_up;
	// vector a = g.angles;
	a = E(g_)->angles;
	// a_x = -a_x;
	a.x = 0.0f - a.x;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// vector mid = (g.mins + g.maxs) * 0.5;
	mid = (E(g_)->mins + E(g_)->maxs) * 0.5f;
	// vector at = g.origin + v_forward * mid_x - v_right * mid_y + v_up * mid_z;
	v0 = E(g_)->origin + (G->v_forward * mid.x);
	v0 = v0 - (G->v_right * mid.y);
	at = v0 + (G->v_up * mid.z);
	// v_forward = f0;
	G->v_forward = f0;
	// v_right = r0;
	G->v_right = r0;
	// v_up = u0;
	G->v_up = u0;
	// return at;
	return at;
}

// vr_carry.qc:3344
void VR_Gib_Burst (int xGib, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Burst, 3);
	float size;
	int ternary, t0;
	glm::vec3 org;
	// if(xGib.vr_skewer_p != world)
	if (E(xGib)->vr_skewer_p != G->world)
	{
		// VR_Skewer_Gone(xGib); // (its think is the burst's from here)
		qc::VR_Skewer_Gone(xGib);
	}
	// vector org = VR_Gib_Middle(xGib);
	org = qc::VR_Gib_Middle(xGib);
	// dprint(sprintf("gib: burst at %v (its origin %v)\n", org, xGib.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54328, "gib: burst at %v (its origin %v)\n"), org, E(xGib)->origin));
	// vr_gib_burst_at = org;
	G->vr_gib_burst_at = org;
	// float size = max(1, xGib.vr_gib_healthmult);
	size = qbi::max_(1.0f, E(xGib)->vr_gib_healthmult);
	// if(xGib.vr_sgib)
	if (E(xGib)->vr_sgib != 0.0f)
	{
		// size = 0.35; // a small gib (vr_smallgibs_destroy): a puff
		size = 0.349999994f;
		// if(xGib.vr_sgib_id)
		if (E(xGib)->vr_sgib_id != 0.0f)
		{
			// vr_sgib_live = max(0, vr_sgib_live - 1);
			G->vr_sgib_live = qbi::max_(0.0f, G->vr_sgib_live - 1.0f);
		}
		// xGib.vr_sgib_id = 0;
		Ent (xGib).set (&qfields::vr_sgib_id, 0.0f);
	}
	// VR_BloodMist(org, xDir, size);
	qc::VR_BloodMist(org, xDir, size);
	// VR_Gore_Burst(org, xDir, size);
	qc::VR_Gore_Burst(org, xDir, size);
	// if(!xGib.vr_sgib)
	if (!QI(E(xGib)->vr_sgib))
	{
		// VR_SmallGib_Burst(org, xDir, size, xGib); // broken into small ones (vr_smallgibs.qc)
		qc::VR_SmallGib_Burst(org, xDir, size, xGib);
		// if(xGib.vr_gib_healthmult >= 1.5)
		if (E(xGib)->vr_gib_healthmult >= 1.5f)
		{
			// VR_SmallGib_Brains(org, xDir, FALSE, xGib); // a head: its brain too
			qc::VR_SmallGib_Brains(org, xDir, G->cVR_OffHand, xGib);
		}
		// if(vr_gib_burstsoundtime != time)
	}
	if (G->vr_gib_burstsoundtime != G->time)
	{
		// vr_gib_burstsoundtime = time;
		G->vr_gib_burstsoundtime = G->time;
		// sound(xGib, CHAN_AUTO, "player/udeath.wav", min(1, 0.55 * size), ATTN_NORM);
		F(OFS_RETURN) = qbi::min_(1.0f, 0.550000012f * size);
		qc::sound(xGib, G->cVR_OffHand, QSTR(53745, "player/udeath.wav"), F(OFS_RETURN), G->TRUE_);
	}
	// xGib.think = xGib.vr_flies ? VR_Head_RemoveSilenced : SUB_Remove;
	if (E(xGib)->vr_flies != 0.0f)
	{
		ternary = G->VR_Head_RemoveSilenced.num ();
	}
	else
	{
		ternary = G->SUB_Remove.num ();
	}
	Ent (xGib).set (&qfields::think, game::Fn (ternary));
	// VR_Head_StopFlies(xGib);
	qc::VR_Head_StopFlies(xGib);
	// xGib.takedamage = DAMAGE_NO;
	Ent (xGib).set (&qfields::takedamage, 0.0f);
	// xGib.th_die = SUB_Null;
	Ent (xGib).set (&qfields::th_die, G->SUB_Null);
	// xGib.vr_gib_hp = 0;
	Ent (xGib).set (&qfields::vr_gib_hp, 0.0f);
	// xGib.touch = SUB_Null;
	Ent (xGib).set (&qfields::touch, G->SUB_Null);
	// xGib.handtouch = SUB_Null;
	Ent (xGib).set (&qfields::handtouch, G->SUB_Null);
	// xGib.vr_wpntouch = SUB_Null;
	Ent (xGib).set (&qfields::vr_wpntouch, G->SUB_Null);
	// xGib.vr_gib = FALSE;
	Ent (xGib).set (&qfields::vr_gib, 0.0f);
	// xGib.vr_gib_flight = 0;
	Ent (xGib).set (&qfields::vr_gib_flight, 0.0f);
	// xGib.flags = xGib.flags - (xGib.flags & FL_FORCEGRABBABLE);
	t0 = QI(E(xGib)->flags - (float)((int)E(xGib)->flags & (int)G->FL_FORCEGRABBABLE_));
	Ent (xGib).set (&qfields::flags, QF(t0));
	// xGib.movetype = MOVETYPE_NONE;
	Ent (xGib).set (&qfields::movetype, 0.0f);
	// xGib.solid = SOLID_NOT;
	Ent (xGib).set (&qfields::solid, 0.0f);
	// xGib.velocity = '0 0 0';
	Ent (xGib).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// xGib.avelocity = '0 0 0';
	Ent (xGib).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// xGib.vr_spin = '0 0 0';
	Ent (xGib).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// xGib.vr_rigid = 0;
	Ent (xGib).set (&qfields::vr_rigid, 0.0f);
	// xGib.effects = 0;
	Ent (xGib).set (&qfields::effects, 0.0f);
	// xGib.model = string_null;
	Ent (xGib).set (&qfields::model, G->string_null);
	// xGib.modelindex = 0;
	Ent (xGib).set (&qfields::modelindex, 0.0f);
	// setorigin(xGib, xGib.origin);
	QBUILTIN(qb::setorigin, xGib, E(xGib)->origin);
	// xGib.nextthink = time + 0.1;
	Ent (xGib).set (&qfields::nextthink, G->time + 0.100000001f);
	// xGib.think2 = SUB_Null;
	Ent (xGib).set (&qfields::think2, G->SUB_Null);
	// xGib.nextthink2 = 0;
	Ent (xGib).set (&qfields::nextthink2, 0.0f);
	// };
}

// vr_carry.qc:3426
float VR_Dummy_Clean (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Clean, 2);
	float t0;
	bool t1;
	// return VR_IsDummy(e) && !cvar_hget(cvarh_vr_dummy_gore);
	t0 = qc::VR_IsDummy(e);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_dummy_gore);
	}
	return t0 && t1;
}

// vr_carry.qc:3433
float VR_Gore_Bleeds (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Bleeds, 2);
	float t0;
	bool t1;
	// return VR_Hit_TargetBleeds(e) && cvar_hget(cvarh_vr_gore) > 0;
	t0 = qc::VR_Hit_TargetBleeds(e);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_gore) > 0.0f;
	}
	return t0 && t1;
}

// vr_carry.qc:3441
void VR_Gore_Hit (int targ, int inflictor, int attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Hit, 2);
	float t1 = F(78746); // (read before written on a path: the VM's slot)
	float kind, t0;
	glm::vec3 org, dir, v0;
	// if(take <= 0 || !VR_Gore_Bleeds(targ) || !VR_Hit_Bleeds(inflictor, attacker))
	t0 = take <= 0.0f;
	if (!QI(t0))
	{
		t1 = !qc::VR_Gore_Bleeds(targ);
	}
	if ((t0 || t1) || !qc::VR_Hit_Bleeds(inflictor, attacker))
	{
		// return;
		return;
	}
	// float kind = 0;
	kind = 0.0f;
	// if(VR_Hit_Blast(inflictor, attacker))
	t0 = qc::VR_Hit_Blast(inflictor, attacker) != 0.0f;
	if (QI(t0))
	{
		// kind = 2;
		kind = 2.0f;
		// else if(hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_HEADBUTT || hit_kind == QVR_HITKIND_BASH ||
	}
	else
	{
		t0 = (G->hit_kind == G->TRUE_) || (G->hit_kind == G->VR_ATT_DAGGER_);
		t0 = t0 || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// hit_kind == QVR_HITKIND_SHOVE)
		if (t0 || (G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
		{
			// kind = 3;
			kind = 3.0f;
			// else if(VR_Hit_Pellets() > 1)
		}
		else
		{
			t0 = qc::VR_Hit_Pellets() > 1.0f;
			if (QI(t0))
			{
				// kind = 1;
				kind = 1.0f;
			}
			// VR_Hit_Where(targ, inflictor, attacker, hit_dir); // (VR_Hit_Where: the one rule)
		}
	}
	qc::VR_Hit_Where(targ, inflictor, attacker, G->hit_dir);
	// vector org = hit_where;
	org = G->hit_where;
	// vector dir = hit_whereway;
	dir = G->hit_whereway;
	// if(dir == '0 0 0')
	if (qveq(dir, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// vr_gore_sent++;
	G->vr_gore_sent = G->vr_gore_sent + 1.0f;
	// particle2(org, normalize(dir) * 7, QVR_GORE_HIT, min(999, ceil(take)) + kind * 1000);
	v0 = qbi::normalize(dir) * 7.0f;
	F(OFS_RETURN) = qbi::ceil(take);
	F(OFS_RETURN) = qbi::min_(999.0f, F(OFS_RETURN));
	QBUILTIN(qb::particle2, org, v0, G->IID_ANTIGRAV_, F(OFS_RETURN) + (kind * 1000.0f));
	// };
}

// vr_carry.qc:3475
void VR_Gore_Burst (glm::vec3 org, glm::vec3 xDir, float xSize)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Burst, 2);
	glm::vec3 d;
	bool t0;
	// if(cvar_hget(cvarh_vr_gore) <= 0)
	t0 = qbi::cvar_hget(G->cvarh_vr_gore) <= 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// vector d = '0 0 0';
	d = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(xDir != '0 0 0')
	if (qvne(xDir, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// d = normalize(xDir) * 7;
		d = qbi::normalize(xDir) * 7.0f;
	}
	// particle2(org, d, QVR_GORE_BURST, rint(xSize * 10));
	F(OFS_RETURN) = qbi::rint(xSize * 10.0f);
	QBUILTIN(qb::particle2, org, d, G->IID_EARTHQUAKE_, F(OFS_RETURN));
	// };
}

// vr_carry.qc:3490
void VR_Gore_Gibbed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Gibbed, 5);
	const Ent self = game::self ();
	glm::vec3 dir;
	// vector dir = '0 0 0';
	dir = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(damage_inflictor != world && damage_inflictor != self)
	if ((G->damage_inflictor != G->world) && (G->damage_inflictor != G->self))
	{
		// dir = self.origin - (damage_inflictor.absmin + damage_inflictor.absmax) * 0.5;
		dir = self->origin - ((E(G->damage_inflictor)->absmin + E(G->damage_inflictor)->absmax) * 0.5f);
	}
	// VR_Gore_Burst(self.origin, dir, 2);
	qc::VR_Gore_Burst(self->origin, dir, 2.0f);
	// };
}

// vr_carry.qc:3501
void VR_Gore_Killed (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Killed, 2);
	float t0, t1;
	glm::vec3 v0;
	// if(!VR_Gore_Bleeds(e) || e.vr_gib || e.movetype == MOVETYPE_BOUNCE || e.model == string_null ||
	t0 = !qc::VR_Gore_Bleeds(e);
	t1 = E(e)->vr_gib;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(e)->movetype == G->MOVETYPE_BOUNCE_;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = QCPP_SEQ(E(e)->model, G->string_null);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// (e.flags & FL_SWIM))
		t1 = (float)((int)E(e)->flags & (int)G->VR_ATT_DAGGER_);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// particle2(e.origin, '1 0 0' * min(7.9, max(16, e.maxs_x) / 8), QVR_GORE_CORPSE, 1);
	t0 = qbi::max_(16.0f, E(e)->maxs.x) / 8.0f;
	v0 = glm::vec3(1.0f, 0.0f, 0.0f) * qbi::min_(7.9000001f, t0);
	QBUILTIN(qb::particle2, E(e)->origin, v0, G->IID_V_SPHERE_, 1.0f);
	// };
}

// vr_carry.qc:3512
glm::vec3 VR_Gore_Fling (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Fling, 2);
	float lvl, t0, t1;
	// float lvl = cvar_hget(cvarh_vr_gore);
	lvl = qbi::cvar_hget(G->cvarh_vr_gore);
	// if(lvl >= 2)
	if (lvl >= 2.0f)
	{
		// v = v * 1.3;
		v = v * 1.29999995f;
		// v_z = v_z + 150 + random() * 100;
		t0 = v.z + 150.0f;
		t1 = qbi::random() * 100.0f;
		v.z = t0 + t1;
		// return v;
		return v;
	}
	// else if(lvl >= 1)
	if (lvl >= 1.0f)
	{
		// v_z = v_z + 50;
		v.z = v.z + 50.0f;
	}
	// return v;
	return v;
}

// vr_carry.qc:3534
float VR_Gore_Stick (int g_, glm::vec3 at, glm::vec3 normal, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Stick, 2);
	float lvl, stick, chance, ternary, ternary_77511, t0, t1;
	// float lvl = cvar_hget(cvarh_vr_gore);
	lvl = qbi::cvar_hget(G->cvarh_vr_gore);
	// float stick = cvar_hget(cvarh_vr_gore_stick);
	stick = qbi::cvar_hget(G->cvarh_vr_gore_stick);
	// if(lvl <= 0 || stick <= 0 || xSpeed < cvar_hget(cvarh_vr_gore_stick_speed) || g.carry_player != world || g.vr_gib_stuck)
	t1 = stick <= 0.0f;
	t0 = (lvl <= 0.0f) || t1;
	if (!QI(t0))
	{
		t1 = xSpeed < qbi::cvar_hget(G->cvarh_vr_gore_stick_speed);
	}
	t0 = (t0 || t1) || E(g_)->carry_player != G->world;
	if (t0 || E(g_)->vr_gib_stuck)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(normal_z < -0.7)
	if (normal.z < -0.699999988f)
	{
		// chance = lvl >= 2 ? 0.75 : 0.3; // a ceiling
		if (lvl >= 2.0f)
		{
			ternary = 0.75f;
		}
		else
		{
			ternary = 0.300000012f;
		}
		chance = ternary;
		// else if(normal_z > -0.3 && normal_z < 0.3)
	}
	else if ((normal.z > -0.300000012f) && (normal.z < 0.300000012f))
	{
		// chance = lvl >= 2 ? 0.35 : 0.1; // a wall
		if (lvl >= 2.0f)
		{
			ternary_77511 = 0.349999994f;
		}
		else
		{
			ternary_77511 = 0.100000001f;
		}
		chance = ternary_77511;
		// else
		// return FALSE;
	}
	else
	{
		return 0.0f;
		// if(vr_gore_stick_thrown > 0)
	}
	if (G->vr_gore_stick_thrown > 0.0f)
	{
		// chance = vr_gore_stick_thrown;
		chance = G->vr_gore_stick_thrown;
	}
	// if(random() >= chance)
	t0 = qbi::random() >= chance;
	if (QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// dprint("gib: stuck at "); dprint(vtos(at)); dprint("\n");
	QBUILTIN(qb::dprint, QSTR(54332, "gib: stuck at "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, at));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// VR_Gib_Squish(g, 0.8);
	qc::VR_Gib_Squish(g_, 0.800000012f);
	// g.vr_gib_stuck = time + stick * (0.5 + random());
	t0 = 0.5f + qbi::random();
	Ent (g_).set (&qfields::vr_gib_stuck, G->time + (stick * t0));
	// g.movetype = MOVETYPE_NONE;
	Ent (g_).set (&qfields::movetype, 0.0f);
	// g.vr_rigid = 0; // not the rigid bodies' any more (vr_rigid.cpp) until it lands again
	Ent (g_).set (&qfields::vr_rigid, 0.0f);
	// g.vr_spin = '0 0 0';
	Ent (g_).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.velocity = '0 0 0';
	Ent (g_).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.avelocity = '0 0 0';
	Ent (g_).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.flags = g.flags - (g.flags & FL_ONGROUND);
	t0 = E(g_)->flags - (float)((int)E(g_)->flags & (int)G->FL_ONGROUND_);
	Ent (g_).set (&qfields::flags, t0);
	// setorigin(g, at + normal * 3);
	QBUILTIN(qb::setorigin, g_, at + (normal * 3.0f));
	// g.vr_gib_stuckat = time;
	Ent (g_).set (&qfields::vr_gib_stuckat, G->time);
	// g.vr_gib_stuckpos = g.origin;
	Ent (g_).set (&qfields::vr_gib_stuckpos, E(g_)->origin);
	// g.think2 = VR_Gib_StuckThink2;
	Ent (g_).set (&qfields::think2, G->VR_Gib_StuckThink2);
	// g.nextthink2 = time + 0.1;
	Ent (g_).set (&qfields::nextthink2, G->time + 0.100000001f);
	// return TRUE;
	return G->TRUE_;
}

// vr_carry.qc:3583
void VR_Gore_Handover ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Handover, 2);
	const Ent self = game::self ();
	float t0;
	// if(VR_Gib_IsDestroyable(self))
	t0 = qc::VR_Gib_IsDestroyable(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// self.think2 = VR_Gib_Think2;
		self.set (&qfields::think2, G->VR_Gib_Think2);
		// self.nextthink2 = time + 0.01;
		self.set (&qfields::nextthink2, G->time + 0.00999999978f);
		// };
		return;
	}
	// self.think2 = SUB_Null;
	self.set (&qfields::think2, G->SUB_Null);
	// self.nextthink2 = 0;
	self.set (&qfields::nextthink2, 0.0f);
	// };
}

// vr_carry.qc:3601
void VR_Gib_FlingThink2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_FlingThink2, 3);
	const Ent self = game::self ();
	float t1 = F(77510); // (read before written on a path: the VM's slot)
	float speed, t5;
	int t0;
	glm::vec3 v0, v, across, v0_77511, v1;
	// if(self.carry_player != world || time > self.vr_gib_flingtill || self.vr_gib_stuck || !self.vr_gib)
	t0 = QI(self->carry_player != G->world);
	if (!t0)
	{
		t1 = G->time > self->vr_gib_flingtill;
	}
	t0 = QI(QF(t0) || t1);
	t1 = self->vr_gib_stuck;
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = !self->vr_gib;
	}
	if (QF(t0) || t1)
	{
		// self.vr_gib_flingtill = 0;
		self.set (&qfields::vr_gib_flingtill, 0.0f);
		// VR_Gore_Handover();
		qc::VR_Gore_Handover();
		// return;
		return;
	}
	// if(VR_Gib_IsDestroyable(self) && !self.takedamage && time >= self.vr_gib_armtime)
	t0 = QI(qc::VR_Gib_IsDestroyable(G->self.ofs ()));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = !self->takedamage;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = G->time >= self->vr_gib_armtime;
	}
	if (QF(t0) && t1)
	{
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// vector v0 = self.vr_gib_lastvel;
	v0 = self->vr_gib_lastvel;
	// vector v = self.velocity;
	v = self->velocity;
	// self.vr_gib_lastvel = v;
	self.set (&qfields::vr_gib_lastvel, v);
	// self.nextthink2 = time + 0.01;
	t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink2, 111107));
	QCPP_STOREP(QI(t1), QI(G->time + 0.00999999978f));
	// float speed = vlen(v0);
	speed = qbi::vlen(v0);
	// if(speed < cvar_hget(cvarh_vr_gore_stick_speed))
	t0 = QI(speed < qbi::cvar_hget(G->cvarh_vr_gore_stick_speed));
	if (t0)
	{
		// return;
		return;
	}
	// vector across = v0;
	across = v0;
	// across_z = 0;
	across.z = 0.0f;
	// if(v0_z > 120 && v_z < v0_z * 0.3)
	t0 = QI(v0.z > 120.0f);
	if (t0)
	{
		t1 = v.z < (v0.z * 0.300000012f);
	}
	if (QF(t0) && t1)
	{
		// traceline(self.origin, self.origin + '0 0 40', TRUE, self); // a ceiling?
		QBUILTIN(qb::traceline, self->origin, self->origin + glm::vec3(0.0f, 0.0f, 40.0f), G->TRUE_, G->self);
		// else if(vlen(across) > 150 && v * normalize(across) < vlen(across) * 0.3)
	}
	else
	{
		t0 = QI(qbi::vlen(across) > 150.0f);
		if (t0)
		{
			t1 = qdot(v, qbi::normalize(across));
			t5 = qbi::vlen(across) * 0.300000012f;
			t1 = t1 < t5;
		}
		if (QF(t0) && t1)
		{
			// traceline(self.origin, self.origin + normalize(across) * 40, TRUE, self); // a wall?
			v0_77511 = self->origin;
			v1 = qbi::normalize(across) * 40.0f;
			QBUILTIN(qb::traceline, self->origin, v0_77511 + v1, G->TRUE_, G->self);
			// else
			// return;
		}
		else
		{
			return;
			// if(trace_fraction < 1 && !trace_startsolid && VR_Gore_Stick(self, trace_endpos, trace_plane_normal, speed))
		}
	}
	t0 = QI((G->trace_fraction < 1.0f) && (!G->trace_startsolid));
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_Gore_Stick(G->self.ofs (), G->trace_endpos, G->trace_plane_normal, speed);
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// self.vr_gib_flingtill = 0;
		self.set (&qfields::vr_gib_flingtill, 0.0f);
	}
	// };
}

// vr_carry.qc:3644
void VR_Gore_WatchFling (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_WatchFling, 3);
	float t1 = F(78746); // (read before written on a path: the VM's slot)
	float t0;
	// if(!g.vr_gib || cvar_hget(cvarh_vr_gore) <= 0 || cvar_hget(cvarh_vr_gore_stick) <= 0)
	t0 = !E(g_)->vr_gib;
	if (!QI(t0))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_gore) <= 0.0f;
	}
	if ((t0 || t1) || qbi::cvar_hget(G->cvarh_vr_gore_stick) <= 0.0f)
	{
		// return;
		return;
	}
	// g.vr_gib_flingtill = time + 2.5;
	Ent (g_).set (&qfields::vr_gib_flingtill, G->time + 2.5f);
	// g.vr_gib_lastvel = g.velocity;
	Ent (g_).set (&qfields::vr_gib_lastvel, E(g_)->velocity);
	// g.think2 = VR_Gib_FlingThink2;
	Ent (g_).set (&qfields::think2, G->VR_Gib_FlingThink2);
	// g.nextthink2 = time + 0.01;
	Ent (g_).set (&qfields::nextthink2, G->time + 0.00999999978f);
	// };
}

// vr_carry.qc:3660
void VR_Gib_StuckThink2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_StuckThink2, 3);
	const Ent self = game::self ();
	float t1 = F(78746); // (read before written on a path: the VM's slot)
	int ternary, t0;
	// if(self.carry_player == world && self.movetype == MOVETYPE_NONE && time < self.vr_gib_stuckat + 0.25)
	t0 = QI(self->carry_player == G->world);
	if (t0)
	{
		t1 = self->movetype == G->cVR_OffHand;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = G->time < (self->vr_gib_stuckat + 0.25f);
	}
	if (QF(t0) && t1)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.avelocity = '0 0 0';
		self.set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.vr_rigid = 0;
		self.set (&qfields::vr_rigid, 0.0f);
		// if(self.origin != self.vr_gib_stuckpos)
		if (qvne(self->origin, self->vr_gib_stuckpos))
		{
			// setorigin(self, self.vr_gib_stuckpos);
			QBUILTIN(qb::setorigin, G->self, self->vr_gib_stuckpos);
		}
		// if(self.carry_player != world || self.movetype != MOVETYPE_NONE)
	}
	t0 = QI(self->carry_player != G->world);
	if (!t0)
	{
		t1 = self->movetype != G->cVR_OffHand;
	}
	if (QF(t0) || t1)
	{
		// self.vr_gib_stuck = 0;
		self.set (&qfields::vr_gib_stuck, 0.0f);
		// else if(time >= self.vr_gib_stuck || self.velocity != '0 0 0')
	}
	else
	{
		t0 = QI(G->time >= self->vr_gib_stuck);
		if (!t0)
		{
			t1 = qvne(self->velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		if (QF(t0) || t1)
		{
			// dprint(sprintf("gib: falls at %v (%s)%s", self.origin, self.velocity != '0 0 0' ? vtos(self.velocity) : "its time", "\n"));
			if (qvne(self->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
			{
				t0 = QI(QBUILTINF(qb::vtos, self->velocity));
				ternary = t0;
			}
			else
			{
				ternary = QSTR(54334, "its time");
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54333, "gib: falls at %v (%s)%s"), self->origin, ternary, QSTR(53510, "\n")));
			// self.vr_gib_stuck = 0;
			self.set (&qfields::vr_gib_stuck, 0.0f);
			// self.movetype = MOVETYPE_BOUNCE; // falls; a rigid body again from its landing (VR_Gib_Touch)
			self.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
			// if(self.velocity == '0 0 0')
			if (qveq(self->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
			{
				// self.velocity = '0 0 -20';
				self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, -20.0f));
			}
			// setorigin(self, self.origin);
			QBUILTIN(qb::setorigin, G->self, self->origin);
		}
		// if(VR_Gib_IsDestroyable(self) && !self.takedamage && time >= self.vr_gib_armtime && self.carry_player == world)
	}
	t0 = QI(qc::VR_Gib_IsDestroyable(G->self.ofs ()));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = !self->takedamage;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = G->time >= self->vr_gib_armtime;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = self->carry_player == G->world;
	}
	if (QF(t0) && t1)
	{
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// if(self.vr_gib_stuck)
	if (self->vr_gib_stuck != 0.0f)
	{
		// self.nextthink2 = time + 0.1;
		self.set (&qfields::nextthink2, G->time + 0.100000001f);
		// };
		return;
	}
	// VR_Gore_Handover();
	qc::VR_Gore_Handover();
	// };
}

// vr_carry.qc:3704
float VR_Gib_StrikeDamage (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_StrikeDamage, 2);
	float threshold, t0;
	// float threshold = max(0.1, cvar_hget(cvarh_vr_melee_speed));
	threshold = qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_melee_speed));
	// return 20 * min(3, xSpeed / threshold) * cvar_hget(cvarh_vr_melee_dmg_multiplier);
	t0 = 20.0f * qbi::min_(3.0f, xSpeed / threshold);
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_melee_dmg_multiplier);
	return t0;
}

// vr_carry.qc:3715
void VR_Gib_Blow (float xHand, int xGib, float xSpeed, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Blow, 2);
	const Ent self = game::self ();
	float sgib, sgibId, grace, against, t5, t6, t7;
	int ternary, ternary_77516;
	glm::vec3 striker, v0, v3;
	// dprint("gib: struck by a blow at "); dprint(ftos(xSpeed)); dprint("\n");
	QBUILTIN(qb::dprint, QSTR(54338, "gib: struck by a blow at "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, xSpeed));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// VRSetMeleeHitSoundPlayed(xHand, TRUE);
	qc::VRSetMeleeHitSoundPlayed(xHand, G->TRUE_);
	// VRMeleeHapticByHand(xHand);
	qc::VRMeleeHapticByHand(xHand);
	// VR_SoundVaried(self, VRGetGunChannel(xHand), "fisthit.wav", 1.0, ATTN_NORM);
	qc::VR_SoundVaried(G->self.ofs (), (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(53746, "fisthit.wav"), 1.0f, G->TRUE_);
	// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), xGib);
	qc::VR_Blunt_HitLayer(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), xGib);
	// VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, xAt, xDir);
	qc::VR_Hit_Begin(G->TRUE_, xHand, xAt, xDir);
	// float sgib = xGib.vr_sgib;
	sgib = E(xGib)->vr_sgib;
	// float sgibId = xGib.vr_sgib_id;
	sgibId = E(xGib)->vr_sgib_id;
	// float grace = VR_SmallGib_BlowSpared(xGib);
	grace = qc::VR_SmallGib_BlowSpared(xGib);
	// vector striker = normalize(xDir) * (xSpeed * VRMetersToUnits());
	v0 = qbi::normalize(xDir);
	t5 = xSpeed * qc::VRMetersToUnits();
	striker = v0 * t5;
	// if(xDir == '0 0 0')
	if (qveq(xDir, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// striker = VRGetEntHandVel(self, xHand) * VRMetersToUnits();
		v3 = (self->handvel * float(xHand != G->cVR_OffHand)) + (self->offhandvel * float(xHand == G->cVR_OffHand));
		striker = v3 * qc::VRMetersToUnits();
	}
	// float against = min(xSpeed, vlen(striker - xGib.velocity) * (1 / VRMetersToUnits()));
	t6 = qbi::vlen(striker - E(xGib)->velocity);
	t7 = 1.0f / qc::VRMetersToUnits();
	against = qbi::min_(xSpeed, t6 * t7);
	// VR_Gib_Hit(xGib, self, against * VR_Blow_Exhaust(xHand), striker, "a blow");
	t6 = against * qc::VR_Blow_Exhaust(xHand);
	qc::VR_Gib_Hit(xGib, G->self.ofs (), t6, striker, QSTR(54339, "a blow"));
	// VR_Hit_End();
	qc::VR_Hit_End();
	// if(sgib > 0 && cvar_hget(cvarh_vr_smallgibs_trace))
	t6 = sgib > 0.0f;
	if (QI(t6))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_trace);
	}
	if (t6 && F(OFS_RETURN))
	{
		// bprint(sprintf("sgibtrace: #%g %.3f s: struck by a blow at %.2f m/s%s: %s\n", sgibId, time - sgib, xSpeed,
		t6 = G->time - sgib;
		// grace ? " in its blow grace" : "", xGib.vr_gib ? "not burst" : "burst"));
		if (grace != 0.0f)
		{
			ternary = QSTR(54341, " in its blow grace");
		}
		else
		{
			ternary = QSTR(53425, "");
		}
		if (E(xGib)->vr_gib != 0.0f)
		{
			ternary_77516 = QSTR(54219, "not burst");
		}
		else
		{
			ternary_77516 = QSTR(54220, "burst");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54340, "sgibtrace: #%g %.3f s: struck by a blow at %.2f m/s%s: %s\n"), sgibId, t6, xSpeed, ternary, ternary_77516));
	}
	// };
}

// vr_carry.qc:3747
void VR_Gib_Struck (int xPlayer, float xHand, int xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Struck, 3);
	float t3 = F(77523); // (read before written on a path: the VM's slot)
	float speed, t1, t2;
	int ternary, ternary_77507;
	glm::vec3 handVel, v3;
	// if(!xGib.vr_sgib && VR_Skewer_Thrust(xPlayer, xHand))
	if (!E(xGib)->vr_sgib && qc::VR_Skewer_Thrust(xPlayer, xHand))
	{
		// return; // (a blade driven at it: the blow's to judge, a stab puts it on the blade)
		return;
	}
	// vector handVel = VRGetEntHandVel(xPlayer, xHand);
	handVel = (E(xPlayer)->handvel * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandvel * float(xHand == G->cVR_OffHand));
	// float speed = min(vlen(handVel), vlen(handVel - xGib.velocity * (1 / VRMetersToUnits())));
	F(OFS_RETURN) = qbi::vlen(handVel);
	v3 = E(xGib)->velocity;
	t1 = F(OFS_RETURN);
	t2 = 1.0f / qc::VRMetersToUnits();
	speed = qbi::min_(t1, qbi::vlen(handVel - (v3 * t2)));
	// if(speed < max(0.1, cvar_hget(cvarh_vr_melee_speed)) || !VR_Gib_IsDestroyable(xGib) ||
	t1 = speed < qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_melee_speed));
	if (!QI(t1))
	{
		t2 = !qc::VR_Gib_IsDestroyable(xGib);
	}
	t1 = t1 || t2;
	if (!QI(t1))
	{
		// (!xGib.takedamage && !VR_SmallGib_BlowBursts(xGib)) ||
		t2 = !E(xGib)->takedamage;
		if (QI(t2))
		{
			t3 = !qc::VR_SmallGib_BlowBursts(xGib);
		}
		t2 = t2 && t3;
	}
	t1 = t1 || t2;
	if (!QI(t1))
	{
		// (time < xGib.vr_gib_releasetime + 0.4 && xHand == xGib.vr_gib_releasehand) ||
		t2 = G->time < (E(xGib)->vr_gib_releasetime + 0.400000006f);
		if (QI(t2))
		{
			t3 = xHand == E(xGib)->vr_gib_releasehand;
		}
		t2 = t2 && t3;
	}
	t1 = t1 || t2;
	if (!QI(t1))
	{
		// (xGib.carry_letgo == xPlayer && time < xGib.carry_letgo_time + cvar_hget(cvarh_vr_gib_letgo_spare)) ||
		t2 = E(xGib)->carry_letgo.ofs () == xPlayer;
		if (QI(t2))
		{
			t3 = E(xGib)->carry_letgo_time;
			t3 = t3 + qbi::cvar_hget(G->cvarh_vr_gib_letgo_spare);
			t3 = G->time < t3;
		}
		t2 = t2 && t3;
	}
	t1 = t1 || t2;
	if (!QI(t1))
	{
		// VR_Throw_SparedBlows(xGib, xPlayer) || !VR_Throw_HandMayStrike(xPlayer, xHand))
		F(OFS_RETURN) = qc::VR_Throw_SparedBlows(xGib, xPlayer);
	}
	if ((t1 || F(OFS_RETURN)) || !qc::VR_Throw_HandMayStrike(xPlayer, xHand))
	{
		// return;
		return;
	}
	// xHand == cVR_MainHand ? "main" : "off", speed, time - xGib.vr_gib_releasetime,
	if (xHand == G->TRUE_)
	{
		ternary = QSTR(53500, "main");
	}
	else
	{
		ternary = QSTR(53501, "off");
	}
	t1 = G->time - E(xGib)->vr_gib_releasetime;
	// xGib.vr_gib_releasehand == cVR_MainHand ? "main" : "off"));
	if (E(xGib)->vr_gib_releasehand == G->TRUE_)
	{
		ternary_77507 = QSTR(53500, "main");
	}
	else
	{
		ternary_77507 = QSTR(53501, "off");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54342, "gib: struck by the %s hand's touch at %.2f m/s, %.2f s after..."), ternary, speed, t1, ternary_77507));
	// VR_Gib_Hit(xGib, xPlayer, speed, handVel * VRMetersToUnits(), "a hand's touch");
	v3 = handVel * qc::VRMetersToUnits();
	qc::VR_Gib_Hit(xGib, xPlayer, speed, v3, QSTR(54343, "a hand's touch"));
	// };
}

// vr_carry.qc:3778
float VR_Slab (float xA, float xD, float xLo, float xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Slab, 2);
	float u, v, t, t0;
	// if(fabs(xD) < 0.0001)
	t0 = qbi::fabs(xD) < 9.99999975e-05f;
	if (QI(t0))
	{
		// return xA >= xLo && xA <= xHi;
		return (xA >= xLo) && (xA <= xHi);
	}
	// float u = (xLo - xA) / xD;
	u = (xLo - xA) / xD;
	// float v = (xHi - xA) / xD;
	v = (xHi - xA) / xD;
	// if(u > v)
	if (u > v)
	{
		// float t = u;
		t = u;
		// u = v;
		u = v;
		// v = t;
		v = t;
	}
	// vr_slab_t0 = max(vr_slab_t0, u);
	G->vr_slab_t0 = qbi::max_(G->vr_slab_t0, u);
	// vr_slab_t1 = min(vr_slab_t1, v);
	G->vr_slab_t1 = qbi::min_(G->vr_slab_t1, v);
	// return vr_slab_t0 <= vr_slab_t1;
	return G->vr_slab_t0 <= G->vr_slab_t1;
}

// vr_carry.qc:3798
float VR_SegmentBox (glm::vec3 xA, glm::vec3 xB, glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SegmentBox, 8);
	float t4 = F(78762); // (read before written on a path: the VM's slot)
	glm::vec3 d;
	bool t0;
	// vector d = xB - xA;
	d = xB - xA;
	// vr_slab_t0 = 0;
	G->vr_slab_t0 = 0.0f;
	// vr_slab_t1 = 1;
	G->vr_slab_t1 = 1.0f;
	// if(!VR_Slab(xA_x, d_x, xLo_x, xHi_x) || !VR_Slab(xA_y, d_y, xLo_y, xHi_y) || !VR_Slab(xA_z, d_z, xLo_z, xHi_z))
	t0 = !qc::VR_Slab(xA.x, d.x, xLo.x, xHi.x);
	if (!t0)
	{
		t4 = !qc::VR_Slab(xA.y, d.y, xLo.y, xHi.y);
	}
	if ((t0 || t4) || !qc::VR_Slab(xA.z, d.z, xLo.z, xHi.z))
	{
		// return -1;
		return -1.0f;
	}
	// return vr_slab_t0;
	return G->vr_slab_t0;
}

// vr_carry.qc:3812
int VR_Gib_HeldByOther (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HeldByOther, 2);
	float t1 = F(78762); // (read before written on a path: the VM's slot)
	float ternary;
	int g_;
	bool t0;
	// entity g = VR_Carry_Held(xPlayer, xHand == cVR_OffHand ? cVR_MainHand : cVR_OffHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	g_ = qc::VR_Carry_Held(xPlayer, ternary);
	// if(g == world || !g.vr_gib || g.carry_player != xPlayer || !VR_Gib_IsDestroyable(g) || VR_Carry_Held(xPlayer, xHand) == g)
	t0 = g_ == G->world.ofs ();
	if (!t0)
	{
		t1 = !E(g_)->vr_gib;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = E(g_)->carry_player.ofs () != xPlayer;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = !qc::VR_Gib_IsDestroyable(g_);
	}
	if ((t0 || t1) || qc::VR_Carry_Held(xPlayer, xHand) == g_)
	{
		// return world;
		return G->world.ofs ();
	}
	// return g;
	return g_;
}

// vr_carry.qc:3823
float VR_Gib_OnLine (int xGib, glm::vec3 xA, glm::vec3 xB, float xPad)
{
	const FnFrame frame (fnum::VR_Gib_OnLine, 14);
	glm::vec3 pad, v0;
	// vector pad = '1 1 1' * xPad;
	pad = glm::vec3(1.0f, 1.0f, 1.0f) * xPad;
	// return VR_SegmentBox(xA, xB, xGib.origin + xGib.mins - pad, xGib.origin + xGib.maxs + pad);
	v0 = (E(xGib)->origin + E(xGib)->mins) - pad;
	return qc::VR_SegmentBox(xA, xB, v0, (E(xGib)->origin + E(xGib)->maxs) + pad);
}

// vr_carry.qc:3833
void VR_Gib_KnockOut (int xPlayer, int xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_KnockOut, 5);
	float t0;
	// vr_gib_knocked = xGib;
	G->vr_gib_knocked = Ent (xGib);
	// vr_gib_knocktime = time;
	G->vr_gib_knocktime = G->time;
	// if(VR_Carry_Held(xPlayer, cVR_MainHand) == xGib)
	t0 = qc::VR_Carry_Held(xPlayer, G->TRUE_) == xGib;
	if (QI(t0))
	{
		// VR_Hand_Release(xPlayer, cVR_MainHand, "letgo");
		qc::VR_Hand_Release(xPlayer, G->TRUE_, QSTR(54260, "letgo"));
	}
	// if(VR_Carry_Held(xPlayer, cVR_OffHand) == xGib)
	t0 = qc::VR_Carry_Held(xPlayer, G->cVR_OffHand) == xGib;
	if (QI(t0))
	{
		// VR_Hand_Release(xPlayer, cVR_OffHand, "letgo");
		qc::VR_Hand_Release(xPlayer, G->cVR_OffHand, QSTR(54260, "letgo"));
	}
	// VR_Carry_Loose(xGib);
	qc::VR_Carry_Loose(xGib);
	// xGib.velocity = '0 0 0';
	Ent (xGib).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// xGib.owner = world;
	Ent (xGib).set (&qfields::owner, G->world);
	// xGib.throwhit = QVR_THROWHIT_HIT;
	Ent (xGib).set (&qfields::throwhit, G->TRUE_);
	// xGib.takedamage = DAMAGE_YES;
	Ent (xGib).set (&qfields::takedamage, G->TRUE_);
	// xGib.vr_gib_releasetime = 0;
	Ent (xGib).set (&qfields::vr_gib_releasetime, 0.0f);
	// };
}

// vr_carry.qc:3857
void VR_Gib_TraceHeld (glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_TraceHeld, 3);
	const Ent self = game::self ();
	float best, te, t, t0, t1;
	int sk, e, g_;
	// if(!(self.flags & FL_CLIENT))
	if (!QI((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		// return;
		return;
	}
	// float best = trace_fraction;
	best = G->trace_fraction;
	// entity sk = world;
	sk = G->world.ofs ();
	// for(entity e = VR_Skewer_ListFirst(); e; e = VR_Skewer_ListNext(e))
	e = qc::VR_Skewer_ListFirst();
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// float te = VR_Gib_OnLine(e, xA, xB, 1);
		te = qc::VR_Gib_OnLine(e, xA, xB, 1.0f);
		// if(te >= 0 && te < best)
		if ((te >= 0.0f) && (te < best))
		{
			// best = te;
			best = te;
			// sk = e;
			sk = e;
		}
		// }
		e = qc::VR_Skewer_ListNext(e);
	}
	// if(sk != world)
	if (sk != G->world.ofs ())
	{
		// dprint(sprintf("skewer: %s shot on the blade\n", sk.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54344, "skewer: %s shot on the blade\n"), E(sk)->classname.bits ()));
		// VR_Skewer_Off(sk);
		qc::VR_Skewer_Off(sk);
		// sk.takedamage = DAMAGE_YES;
		Ent (sk).set (&qfields::takedamage, G->TRUE_);
		// trace_ent = sk;
		G->trace_ent = Ent (sk);
		// trace_fraction = best;
		G->trace_fraction = best;
		// trace_endpos = xA + (xB - xA) * best;
		G->trace_endpos = xA + ((xB - xA) * best);
		// trace_plane_normal = normalize(xA - xB);
		G->trace_plane_normal = qbi::normalize(xA - xB);
		// trace_allsolid = FALSE;
		G->trace_allsolid = G->cVR_OffHand;
		// trace_startsolid = FALSE;
		G->trace_startsolid = G->cVR_OffHand;
		// return;
		return;
	}
	// if(hit_hand < 0)
	if (G->hit_hand < 0.0f)
	{
		// return;
		return;
	}
	// entity g = VR_Gib_HeldByOther(self, hit_hand);
	g_ = qc::VR_Gib_HeldByOther(G->self.ofs (), G->hit_hand);
	// if(g == world && vr_gib_knocked.vr_gib && vr_gib_knocktime == time && vr_gib_knocked.carry_player == world)
	t0 = (g_ == G->world.ofs ()) && E(G->vr_gib_knocked)->vr_gib;
	t1 = G->vr_gib_knocktime == G->time;
	if ((t0 && t1) && E(G->vr_gib_knocked)->carry_player == G->world)
	{
		// g = vr_gib_knocked; // knocked out by this shot's first pellets: the rest hit it too (they start in it)
		g_ = G->vr_gib_knocked.ofs ();
	}
	// if(g == world)
	if (g_ == G->world.ofs ())
	{
		// return;
		return;
	}
	// float t = VR_Gib_OnLine(g, xA, xB, 1);
	t = qc::VR_Gib_OnLine(g_, xA, xB, 1.0f);
	// if(t < 0 || t >= trace_fraction)
	if ((t < 0.0f) || (t >= G->trace_fraction))
	{
		// return;
		return;
	}
	// dprint("gib: shot in the other hand\n");
	QBUILTIN(qb::dprint, QSTR(54345, "gib: shot in the other hand\n"));
	// VR_Gib_KnockOut(self, g);
	qc::VR_Gib_KnockOut(G->self.ofs (), g_);
	// trace_ent = g;
	G->trace_ent = Ent (g_);
	// trace_fraction = t;
	G->trace_fraction = t;
	// trace_endpos = xA + (xB - xA) * t;
	G->trace_endpos = xA + ((xB - xA) * t);
	// trace_plane_normal = normalize(xA - xB);
	G->trace_plane_normal = qbi::normalize(xA - xB);
	// trace_allsolid = FALSE;
	G->trace_allsolid = G->cVR_OffHand;
	// trace_startsolid = FALSE;
	G->trace_startsolid = G->cVR_OffHand;
	// };
}

// vr_carry.qc:3920
void VR_Gib_HeldFrameHand (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HeldFrameHand, 3);
	float t1 = F(77527); // (read before written on a path: the VM's slot)
	float t2 = F(77537); // (read before written on a path: the VM's slot)
	float t5 = F(77573); // (read before written on a path: the VM's slot)
	float t6 = F(77580); // (read before written on a path: the VM's slot)
	float t10 = F(77590); // (read before written on a path: the VM's slot)
	float t19 = F(78906); // (read before written on a path: the VM's slot)
	float holder, ternary, skewered, ternary_77504, near_, m2u, speed, t, at, t0, t4, t17;
	int g_, s, e, oldSelf, oldOther, t18;
	glm::vec3 rel, hand, mid, from, v10, v18, v21, v24, v25;
	// entity g = VR_Gib_HeldByOther(self, xHand);
	g_ = qc::VR_Gib_HeldByOther(G->self.ofs (), xHand);
	// float holder = xHand == cVR_OffHand ? cVR_MainHand : cVR_OffHand;
	if (xHand == G->cVR_OffHand)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	holder = ternary;
	// float skewered = FALSE;
	skewered = 0.0f;
	// if(g == world && (holder == cVR_MainHand ? self.vr_skewer_load_main_x : self.vr_skewer_load_off_x) > 0)
	t0 = g_ == G->world.ofs ();
	if (QI(t0))
	{
		if (holder == G->TRUE_)
		{
			ternary_77504 = E(G->self)->vr_skewer_load_main.x;
		}
		else
		{
			ternary_77504 = E(G->self)->vr_skewer_load_off.x;
		}
		t1 = ternary_77504 > 0.0f;
	}
	if (t0 && t1)
	{
		// float near = 1000000;
		near_ = 1000000.0f;
		// for(entity s = nextent(world); s; s = nextent(s))
		s = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!s) break;
			// if(s.vr_gib && s.vr_skewer_p == self && s.vr_skewer_hand == holder && s.vr_skewer_w == world && s.vr_skewer_grip != xHand + 1 &&
			t0 = E(s)->vr_gib;
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(s)->vr_skewer_p == G->self;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(s)->vr_skewer_hand == holder;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(s)->vr_skewer_w == G->world;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t2 = xHand + 1.0f;
				t1 = E(s)->vr_skewer_grip != t2;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				// vlen(s.vr_skewer_c - VRGetHandPos(xHand)) < near)
				t2 = qbi::vlen(E(s)->vr_skewer_c - ((E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand)))) < near_;
			}
			if (t0 && t2)
			{
				// g = s; // (the nearest to the striking hand)
				g_ = s;
				// near = vlen(s.vr_skewer_c - VRGetHandPos(xHand));
				t2 = xHand == G->cVR_OffHand;
				near_ = qbi::vlen(E(s)->vr_skewer_c - ((E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * t2)));
			}
			// }
			s = QBUILTINI(qb::nextent, s);
		}
		// skewered = g != world;
		skewered = g_ != G->world.ofs ();
	}
	// if(g == world)
	if (g_ == G->world.ofs ())
	{
		// return;
		return;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// vector rel = VRGetHandVel(xHand) - VRGetHandVel(holder);
	v10 = (E(G->self)->handvel * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandvel * float(xHand == G->cVR_OffHand));
	rel = v10 - ((E(G->self)->handvel * float(holder != G->cVR_OffHand)) + (E(G->self)->offhandvel * float(holder == G->cVR_OffHand)));
	// float speed = vlen(rel);
	speed = qbi::vlen(rel);
	// if(speed >= max(0.1, cvar_hget(cvarh_vr_melee_speed)) && !(skewered && speed > 15) &&
	t4 = speed >= qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_melee_speed));
	if (QI(t4))
	{
		t5 = !(skewered && (speed > 15.0f));
	}
	t4 = t4 && t5;
	if (QI(t4))
	{
		// !(time < g.vr_gib_releasetime + 0.4 && xHand == g.vr_gib_releasehand) && VR_Throw_HandMayStrike(self, xHand))
		t5 = G->time < (E(g_)->vr_gib_releasetime + 0.400000006f);
		if (QI(t5))
		{
			t6 = xHand == E(g_)->vr_gib_releasehand;
		}
		t5 = !(t5 && t6);
	}
	t4 = t4 && t5;
	if (QI(t4))
	{
		F(OFS_RETURN) = qc::VR_Throw_HandMayStrike(G->self.ofs (), xHand);
	}
	if (t4 && F(OFS_RETURN))
	{
		// vector hand = VRGetHandPos(xHand);
		hand = (E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand));
		// float t = VR_Gib_OnLine(g, hand - rel * (m2u * max(frametime, 0.011)), hand, 2.5);
		t5 = m2u * qbi::max_(G->frametime, 0.0109999999f);
		t = qc::VR_Gib_OnLine(g_, hand - (rel * t5), hand, 2.5f);
		// if(skewered && t == 0)
		if (skewered && (t == 0.0f))
		{
			// t = -1; // (the hand was in it already)
			t = -1.0f;
		}
		// if(t < 0 && VRGetEntWeapon(self, xHand) != WID_FIST)
		t5 = t < 0.0f;
		if (QI(t5))
		{
			t10 = ((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) != 0.0f;
		}
		if (t5 && t10)
		{
			// t = VR_Gib_OnLine(g, hand, VRGetMuzzlePos(xHand), 1);
			t = qc::VR_Gib_OnLine(g_, hand, (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand)), 1.0f);
		}
		// if(t >= 0)
		if (t >= 0.0f)
		{
			// dprint("gib: struck by the other hand at "); dprint(ftos(speed)); dprint("\n");
			QBUILTIN(qb::dprint, QSTR(54348, "gib: struck by the other hand at "));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, speed));
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
			// if(skewered) { VR_Skewer_Off(g); g.takedamage = DAMAGE_YES; } else { VR_Gib_KnockOut(self, g); }
			if (skewered != 0.0f)
			{
				qc::VR_Skewer_Off(g_);
				Ent (g_).set (&qfields::takedamage, G->TRUE_);
			}
			else
			{
				qc::VR_Gib_KnockOut(G->self.ofs (), g_);
				// VRSetMeleeHitSoundPlayed(xHand, TRUE); // the blow landed (no punch as well)
			}
			qc::VRSetMeleeHitSoundPlayed(xHand, G->TRUE_);
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand(xHand);
			// VR_SoundVaried(self, VRGetGunChannel(xHand), "fisthit.wav", 1.0, ATTN_NORM);
			qc::VR_SoundVaried(G->self.ofs (), (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(53746, "fisthit.wav"), 1.0f, G->TRUE_);
			// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), g);
			qc::VR_Blunt_HitLayer(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), g_);
			// VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, (g.absmin + g.absmax) * 0.5, normalize(rel));
			v18 = (E(g_)->absmin + E(g_)->absmax) * 0.5f;
			QSETV(OFS_RETURN, qbi::normalize(rel));
			qc::VR_Hit_Begin(G->TRUE_, xHand, v18, QV(OFS_RETURN));
			// g.velocity = VRGetHandVel(holder) * m2u; // (moving with the hand that held it: it bounces off the other)
			v21 = ((E(G->self)->handvel * float(holder != G->cVR_OffHand)) + (E(G->self)->offhandvel * float(holder == G->cVR_OffHand))) * m2u;
			Ent (g_).set (&qfields::velocity, v21);
			// VR_Gib_HandImpact(g, speed, VRGetHandVel(xHand) * m2u, FALSE, "a hand's blow, held in the other");
			qc::VR_Gib_HandImpact(g_, speed, ((E(G->self)->handvel * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandvel * float(xHand == G->cVR_OffHand))) * m2u, G->cVR_OffHand, QSTR(54349, "a hand's blow, held in the other"));
			// VR_Hit_End();
			qc::VR_Hit_End();
			// return;
			return;
		}
		// vector mid = g.origin + (g.mins + g.maxs) * 0.5;
	}
	mid = E(g_)->origin + ((E(g_)->mins + E(g_)->maxs) * 0.5f);
	// entity e = findradius(mid, 96);
	e = QBUILTINI(qb::findradius, mid, 96.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.owner == self && e.touch && e != g && (e.solid == SOLID_BBOX || e.solid == SOLID_SLIDEBOX) &&
		t17 = (E(e)->owner == G->self) && E(e)->touch.bits ();
		t18 = QI(e != g_);
		t17 = t17 && QF(t18);
		if (QI(t17))
		{
			t18 = QI(E(e)->solid == G->VR_ATT_DAGGER_);
			if (!t18)
			{
				t19 = E(e)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			t18 = QI(QF(t18) || t19);
		}
		t17 = t17 && QF(t18);
		if (QI(t17))
		{
			// (e.movetype == MOVETYPE_FLYMISSILE || e.movetype == MOVETYPE_BOUNCEMISSILE || e.movetype == MOVETYPE_FLY))
			t18 = QI(E(e)->movetype == G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			if (!t18)
			{
				t19 = E(e)->movetype == G->IID_WETSUIT_;
			}
			t18 = QI(QF(t18) || t19);
			if (!t18)
			{
				t19 = E(e)->movetype == G->AID_LAVA_NAILS_;
			}
			t18 = QI(QF(t18) || t19);
		}
		if (t17 && QF(t18))
		{
			// vector from = e.origin - e.velocity * max(frametime, 0.011);
			v24 = E(e)->origin;
			v25 = E(e)->velocity;
			v25 = v25 * qbi::max_(G->frametime, 0.0109999999f);
			from = v24 - v25;
			// float at = VR_Gib_OnLine(g, from, e.origin, max(1, e.maxs_x));
			F(OFS_RETURN) = qbi::max_(1.0f, E(e)->maxs.x);
			at = qc::VR_Gib_OnLine(g_, from, E(e)->origin, F(OFS_RETURN));
			// if(at >= 0)
			if (at >= 0.0f)
			{
				// dprint("gib: "); dprint(e.classname); dprint(" through the other hand's\n");
				QBUILTIN(qb::dprint, QSTR(54350, "gib: "));
				QBUILTIN(qb::dprint, E(e)->classname.bits ());
				QBUILTIN(qb::dprint, QSTR(54351, " through the other hand's\n"));
				// if(skewered) { VR_Skewer_Off(g); g.takedamage = DAMAGE_YES; } else { VR_Gib_KnockOut(self, g); }
				if (skewered != 0.0f)
				{
					qc::VR_Skewer_Off(g_);
					Ent (g_).set (&qfields::takedamage, G->TRUE_);
				}
				else
				{
					qc::VR_Gib_KnockOut(G->self.ofs (), g_);
					// setorigin(e, from + (e.origin - from) * at);
				}
				QBUILTIN(qb::setorigin, e, from + ((E(e)->origin - from) * at));
				// entity oldSelf = self;
				oldSelf = G->self.ofs ();
				// entity oldOther = other;
				oldOther = G->other.ofs ();
				// self = e;
				G->self = Ent (e);
				// other = g;
				G->other = Ent (g_);
				// e.touch();
				QCALLD(E(e)->touch);
				// self = oldSelf;
				G->self = Ent (oldSelf);
				// other = oldOther;
				G->other = Ent (oldOther);
				// return;
				return;
			}
			// e = e.chain;
		}
		e = E(e)->chain.ofs ();
	}
	// }
	// };
}

// vr_carry.qc:4014
void VR_Gib_HeldFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HeldFrame, 2);
	const Ent self = game::self ();
	// if(!cvar_hget(cvarh_vr_gib_destroy) || self.health <= 0)
	if (!qbi::cvar_hget(G->cvarh_vr_gib_destroy) || self->health <= 0.0f)
	{
		// return;
		return;
	}
	// VR_Gib_HeldFrameHand(cVR_MainHand);
	qc::VR_Gib_HeldFrameHand(G->TRUE_);
	// VR_Gib_HeldFrameHand(cVR_OffHand);
	qc::VR_Gib_HeldFrameHand(G->cVR_OffHand);
	// };
}

// vr_carry.qc:4025
void VR_Carry_Setup (int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Setup, 3);
	// if(xBox.handtouch != VR_Carry_Handtouch)
	if (E(xBox)->handtouch != G->VR_Carry_Handtouch)
	{
		// xBox.carry_use = xBox.handtouch;
		Ent (xBox).set (&qfields::carry_use, E(xBox)->handtouch);
	}
	// xBox.handtouch = VR_Carry_Handtouch;
	Ent (xBox).set (&qfields::handtouch, G->VR_Carry_Handtouch);
	// xBox.vr_wpntouch = VR_Carry_Weapontouch;
	Ent (xBox).set (&qfields::vr_wpntouch, G->VR_Carry_Weapontouch);
	// xBox.vr_rigid = 1;
	Ent (xBox).set (&qfields::vr_rigid, 1.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Skewer_Link ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_Link (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Skewer_ListRebuild ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_ListRebuild ();
	QCPP_DONEG();
}
void VR_Skewer_ListFrom ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Skewer_ListFrom (I(OFS_PARM0));
}
void VR_Skewer_ListFirst ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Skewer_ListFirst ();
}
void VR_Skewer_ListNext ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Skewer_ListNext (I(OFS_PARM0));
}
void VR_Skewer_Gone ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_Gone (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Skewer_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_Frame ();
	QCPP_DONEG();
}
void VR_Carry_Held ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Carry_Held (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Hand_KindOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Hand_KindOf (I(OFS_PARM0));
}
void VR_Hand_Set ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_Set (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Hand_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_Take (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Hand_Release ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_Release (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Hand_SetBusyEnt ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_SetBusyEnt (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Hand_Busy ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_Busy (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Hand_Unbusy ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_Unbusy (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Hand_DeriveHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_DeriveHand (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Hand_HeldOff ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Hand_HeldOff (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Hand_Derive ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_Derive (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Hand_BusyHolds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Hand_BusyHolds (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Hand_ReleaseThing ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_ReleaseThing (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Hand_RekindHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_RekindHand (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Hand_Rekind ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_Rekind (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Hand_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_Check (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Hand_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Hand_Frame (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Carry_IsHolding ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_IsHolding (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Carry_Loose ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Loose (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Carry_Forget ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Forget (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Carry_PunchMult ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_PunchMult (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Carry_BodyPushes ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_BodyPushes (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VR_Carry_Hanging ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_Hanging (I(OFS_PARM0));
}
void VR_Carry_FloatGrace ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_FloatGrace (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VR_Carry_FloatGraceGrip ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_FloatGraceGrip (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VR_Carry_FloatGraceFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_FloatGraceFrame (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Carry_Nudge ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Nudge (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Carry_GrabSound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Carry_GrabSound (I(OFS_PARM0));
}
void VR_Carry_FitToHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_FitToHand (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Carry_Start ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Start (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Carry_Regrip ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Regrip (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Thrown_Mass ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Thrown_Mass (I(OFS_PARM0));
}
void VR_Thrown_Lenient ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Thrown_Lenient (I(OFS_PARM0));
}
void VR_Thrown_Own ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Thrown_Own (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Thrown_HitSpeed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Thrown_HitSpeed (I(OFS_PARM0));
}
void VR_Thrown_HeavyMult ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Thrown_HeavyMult (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Thrown_2hMult ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Thrown_2hMult (I(OFS_PARM0));
}
void VR_Thrown_Damage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Thrown_Damage (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Throw_Spin ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Throw_Spin (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_Throw_TwoHanded ()
{
	float *const qg = qcvm->globals;
	qc::VR_Throw_TwoHanded (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Throw_2hRecent ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Throw_2hRecent (F(OFS_PARM0));
}
void VR_Throw_Inherit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Throw_Inherit (I(OFS_PARM0));
}
void VR_Throw_BackProject ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Throw_BackProject (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4), QV(OFS_PARM5), QV(OFS_PARM6), F(OFS_PARM7));
	QSETV(OFS_RETURN, r);
}
void VR_Throw_HandMayStrike ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Throw_HandMayStrike (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_SmallGib_BlowSpared ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SmallGib_BlowSpared (I(OFS_PARM0));
}
void VR_Throw_SparedBlows ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Throw_SparedBlows (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Throw_SelfStart ()
{
	float *const qg = qcvm->globals;
	qc::VR_Throw_SelfStart (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Throw_Thrower ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Throw_Thrower (I(OFS_PARM0));
}
void VR_Throw_SelfFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Throw_SelfFrame ();
	QCPP_DONEG();
}
void VR_Prop_Approach ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_Approach (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2));
}
void VR_Prop_ImpactWeight ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_ImpactWeight (F(OFS_PARM0));
}
void VR_Prop_Flung ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_Flung (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Carry_Throw ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Throw (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Carry_ThrowVel ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Carry_ThrowVel (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QSETV(OFS_RETURN, r);
}
void VR_Carry_Release ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Release (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_CollectFx_Note ()
{
	float *const qg = qcvm->globals;
	qc::VR_CollectFx_Note (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_CollectFx_Send ()
{
	float *const qg = qcvm->globals;
	qc::VR_CollectFx_Send (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Carry_IsCollectable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_IsCollectable (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Carry_ItemsFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_ItemsFrame ();
	QCPP_DONEG();
}
void VR_Carry_FullCue ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_FullCue (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Carry_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Take (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Carry_On ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_On (I(OFS_PARM0));
}
void VR_Carry_AutoCollect ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_AutoCollect (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Carry_AtHolster ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_AtHolster (F(OFS_PARM0));
}
void VR_Carry_HoldGiven ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_HoldGiven (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Carry_GivenHeld ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_GivenHeld (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Carry_HandFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_HandFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Carry_FollowTeleported ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_FollowTeleported (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void VR_Carry_Teleported ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Teleported (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Carry_Follow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_Follow (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Carry_Dead ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Dead ();
	QCPP_DONEG();
}
void VR_Carry_KeepAlive ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_KeepAlive (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Carry_TrySecondHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_TrySecondHand (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Carry_EndTwoHands ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_EndTwoHands (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Carry_TwoHandFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_TwoHandFrame ();
	QCPP_DONEG();
}
void VR_Carry_GripPressed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Carry_GripPressed (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Ragdoll_Handtouch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Ragdoll_Handtouch ();
	QCPP_DONEG();
}
void VR_Ragdoll_LetGo ()
{
	float *const qg = qcvm->globals;
	qc::VR_Ragdoll_LetGo (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Ragdoll_HandSpares ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Ragdoll_HandSpares (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Ragdoll_HandFrame ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Ragdoll_HandFrame (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Carry_Handtouch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Handtouch ();
	QCPP_DONEG();
}
void VR_Carry_Weapontouch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Weapontouch ();
	QCPP_DONEG();
}
void VR_Gib_Touch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_Touch ();
	QCPP_DONEG();
}
void VR_Gib_FadeAnew ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_FadeAnew (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_MakeGibGrabbable ()
{
	float *const qg = qcvm->globals;
	qc::VR_MakeGibGrabbable (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Gib_IsDestroyable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gib_IsDestroyable (I(OFS_PARM0));
}
void VR_SmallGib_BlowBursts ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SmallGib_BlowBursts (I(OFS_PARM0));
}
void VR_Gib_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_Hit (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Gib_MakeDestroyable ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_MakeDestroyable (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Gib_TurnedByThrower ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gib_TurnedByThrower (I(OFS_PARM0));
}
void VR_Gib_HardThrow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gib_HardThrow (I(OFS_PARM0));
}
void VR_Gib_BurstSpeed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gib_BurstSpeed (I(OFS_PARM0));
}
void VR_Gib_Impact ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gib_Impact (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), I(OFS_PARM3));
}
void VR_Prop_Kind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_Kind (I(OFS_PARM0));
}
void VR_Prop_KindName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Prop_KindName (F(OFS_PARM0));
}
void VR_Prop_Full ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_Full (I(OFS_PARM0));
}
void VR_Prop_BreakSpeed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_BreakSpeed (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Prop_HandWearFrom ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_HandWearFrom (F(OFS_PARM0));
}
void VR_Prop_WearFrom ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_WearFrom (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4));
}
void VR_Prop_Wear ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_Wear (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
}
void VR_Prop_Impact ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_Impact (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), I(OFS_PARM3), I(OFS_PARM4));
}
void VR_Prop_BlowDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_BlowDamage (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Prop_HeldSmash ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Prop_HeldSmash (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_Gib_HandImpact ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gib_HandImpact (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4));
}
void VR_Gib_Think2 ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_Think2 ();
	QCPP_DONEG();
}
void VR_Gib_Released ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_Released (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Gib_Damage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gib_Damage (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
void VR_Gib_Die ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_Die ();
	QCPP_DONEG();
}
void VR_Head_StopFlies ()
{
	float *const qg = qcvm->globals;
	qc::VR_Head_StopFlies (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Head_RemoveSilenced ()
{
	float *const qg = qcvm->globals;
	qc::VR_Head_RemoveSilenced ();
	QCPP_DONEG();
}
void VR_BloodMist ()
{
	float *const qg = qcvm->globals;
	qc::VR_BloodMist (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Gib_Middle ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Gib_Middle (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Gib_Burst ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_Burst (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Dummy_Clean ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Dummy_Clean (I(OFS_PARM0));
}
void VR_Gore_Bleeds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gore_Bleeds (I(OFS_PARM0));
}
void VR_Gore_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gore_Hit (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Gore_Burst ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gore_Burst (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Gore_Gibbed ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gore_Gibbed ();
	QCPP_DONEG();
}
void VR_Gore_Killed ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gore_Killed (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Gore_Fling ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Gore_Fling (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Gore_Stick ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gore_Stick (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void VR_Gore_Handover ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gore_Handover ();
	QCPP_DONEG();
}
void VR_Gib_FlingThink2 ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_FlingThink2 ();
	QCPP_DONEG();
}
void VR_Gore_WatchFling ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gore_WatchFling (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Gib_StuckThink2 ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_StuckThink2 ();
	QCPP_DONEG();
}
void VR_Gib_StrikeDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gib_StrikeDamage (F(OFS_PARM0));
}
void VR_Gib_Blow ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_Blow (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Gib_Struck ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_Struck (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Slab ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Slab (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_SegmentBox ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SegmentBox (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
}
void VR_Gib_HeldByOther ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Gib_HeldByOther (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Gib_OnLine ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Gib_OnLine (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void VR_Gib_KnockOut ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_KnockOut (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Gib_TraceHeld ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_TraceHeld (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Gib_HeldFrameHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_HeldFrameHand (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Gib_HeldFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Gib_HeldFrame ();
	QCPP_DONEG();
}
void VR_Carry_Setup ()
{
	float *const qg = qcvm->globals;
	qc::VR_Carry_Setup (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
