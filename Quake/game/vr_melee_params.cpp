// vr_melee_params.cpp -- the game code of QuakeC's vr_melee_params.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_melee.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_melee_params.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_axestick.hpp"

namespace
{
namespace g
{
constexpr int vr_mpt_kind = 7135;
constexpr int vr_mpt_f = 7117;
constexpr int vr_mpt_name = 7144;
constexpr int mh_hfar = 6728;
constexpr int mh_hgrip = 6800;
constexpr int mh_hwrist = 6872;
constexpr int mh_hdt = 6947;
constexpr int vr_mpt_fh = 7126;
constexpr int mh_pp = 6507;
constexpr int mh_cp = 6534;
constexpr int bat_t = 7020;
constexpr int bat_a = 6972;
constexpr int bat_b = 6996;
constexpr int bat_va = 7030;
constexpr int bat_vb = 7054;
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Melee_HoldsWeapon = 1130;
constexpr int VR_Melee_PommelWait = 1131;
constexpr int VR_Melee_Strikes = 1132;
constexpr int VR_Blow = 1133;
constexpr int VR_Melee_MinSpeed = 1134;
constexpr int VR_Weight_HeldMass = 1135;
constexpr int VR_Melee_RagdollPush = 1136;
constexpr int VR_Weight_MeleeMult = 1137;
constexpr int VR_Weight_Leniency = 1138;
constexpr int VR_Heavy_TwoHanded = 1139;
constexpr int VR_Heavy_SpeedFactor = 1140;
constexpr int VR_Weight_MeleeCurve = 1141;
constexpr int VR_Melee_MinSpeedOf = 1142;
constexpr int VR_Melee_Thing = 1143;
constexpr int VR_Melee_ClubOf = 1144;
constexpr int VR_Melee_HelpGrip = 1145;
constexpr int VR_Melee_NearBack = 1146;
constexpr int VR_Melee_ShapeOf = 1147;
constexpr int VR_Melee_NearBackOf = 1148;
constexpr int VR_Melee_HeadOf = 1149;
constexpr int VR_Melee_FreeLine = 1150;
constexpr int VR_Melee_BendLine = 1151;
constexpr int VR_Melee_ModelY = 1152;
constexpr int VR_Melee_Line = 1153;
constexpr int VR_Melee_Layout = 1154;
constexpr int VR_Blade_KindFrom = 1155;
constexpr int VR_Blade_From = 1156;
constexpr int VR_Blade_Along = 1157;
constexpr int VR_Blade_OnEdge = 1158;
constexpr int VR_Blade_EdgePoint = 1159;
constexpr int VR_Melee_PartAt = 1160;
constexpr int VR_Corpse_StrikeAlong = 1161;
constexpr int VR_Corpse_StrikeLine = 1162;
constexpr int VR_Melee_FreeLayout = 1163;
constexpr int VR_Melee_LayoutFrom = 1164;
constexpr int VR_Melee_PoleLayout = 1165;
constexpr int VR_Melee_LayoutOf = 1166;
constexpr int VR_Melee_At = 1167;
constexpr int VR_Blow_ToPlaySpace = 1168;
constexpr int VR_Blow_ToWorld = 1169;
constexpr int VR_Blow_Facing = 1170;
constexpr int VR_Melee_Palm = 1171;
constexpr int VR_Melee_HoldsTorch = 1172;
constexpr int VR_Melee_ClosedFist = 1173;
constexpr int VR_Melee_BodyCarries = 1174;
constexpr int VR_Melee_OpenHand = 1175;
constexpr int VR_Melee_ArmOut = 1176;
constexpr int VR_Melee_HandUnderwater = 1177;
constexpr int VR_Melee_Slaps = 1178;
constexpr int VR_Melee_Event = 1179;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blunt {54405}; // ", blunt"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm butt_x {54362}; // "butt_x"
constexpr game::StrImm butt_y {54363}; // "butt_y"
constexpr game::StrImm butt_z {54364}; // "butt_z"
constexpr game::StrImm corpse_strike_s_with_s_2f {54404}; // "corpse strike: %s with %s (%.2f of the way from the handl..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm mass {54238}; // "mass"
constexpr game::StrImm melee_debug_hand_g_open_1f {54418}; // "melee debug: hand %g open, %.1f m/s, across %.2f out %.2f\n"
constexpr game::StrImm melee_dmg {54355}; // "melee_dmg"
constexpr game::StrImm melee_event {54419}; // "melee event: "
constexpr game::StrImm melee_push_s_s_body_0f {54354}; // "melee push: %s's body (%.0f kg) struck at %.1f m/s by %.1..."
constexpr game::StrImm melee_push_s_s_ragdoll_struck {54353}; // "melee push: %s's ragdoll struck at %.1f m/s by %.1f kg (b..."
constexpr game::StrImm mid_blade {54375}; // "mid-blade"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm the_bar {54389}; // "the bar"
constexpr game::StrImm the_bar_s_root {54388}; // "the bar's root"
constexpr game::StrImm the_bar_s_tip {54390}; // "the bar's tip"
constexpr game::StrImm the_barrel {54397}; // "the barrel"
constexpr game::StrImm the_blade {54378}; // "the blade"
constexpr game::StrImm the_blade_s_root {54373}; // "the blade's root"
constexpr game::StrImm the_butt {54396}; // "the butt"
constexpr game::StrImm the_chisel_end {54391}; // "the chisel end"
constexpr game::StrImm the_club_s_end {54384}; // "the club's end"
constexpr game::StrImm the_engine {54207}; // "the engine"
constexpr game::StrImm the_fist {54368}; // "the fist"
constexpr game::StrImm the_grip {54387}; // "the grip"
constexpr game::StrImm the_guard {54372}; // "the guard"
constexpr game::StrImm the_handle {54382}; // "the handle"
constexpr game::StrImm the_handle_s_end {54381}; // "the handle's end"
constexpr game::StrImm the_head {54383}; // "the head"
constexpr game::StrImm the_head_s_top {54385}; // "the head's top"
constexpr game::StrImm the_hilt {54371}; // "the hilt"
constexpr game::StrImm the_hook {54395}; // "the hook"
constexpr game::StrImm the_knuckles {54369}; // "the knuckles"
constexpr game::StrImm the_muzzle {54398}; // "the muzzle"
constexpr game::StrImm the_pommel {54370}; // "the pommel"
constexpr game::StrImm the_rear_handle {54386}; // "the rear handle"
constexpr game::StrImm the_shaft {54413}; // "the shaft"
constexpr game::StrImm the_tip {54380}; // "the tip"
constexpr game::StrImm tip_x {54359}; // "tip_x"
constexpr game::StrImm tip_y {54360}; // "tip_y"
constexpr game::StrImm tip_z {54361}; // "tip_z"
constexpr game::StrImm vr_blow {54352}; // "vr_blow"
constexpr game::StrImm w_mass {54222}; // "w_mass"
constexpr game::StrImm w_meleecurve {54358}; // "w_meleecurve"
constexpr game::StrImm w_meleedmg {54356}; // "w_meleedmg"
constexpr game::StrImm w_meleemin {54357}; // "w_meleemin"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;

// bayonet7b: thing `xThing` of player `p`'s hand `xHand` a blade carried in it (VR_Melee_Thing's sword with no weapon in
// the hand: the loose bayonet), whose line is the carried thing's, as a club's.
bool carriedBlade (Ent p, float xHand, float xThing)
{
	QCPP_VM ();
	return xThing == G->TRUE_ && (xHand == G->cVR_OffHand ? E (p)->weapon2 : E (p)->weapon) == 0.0f;
}
} // namespace

namespace qc
{

// vr_melee_params.qc:374
void ArraySet_vr_mpt_f (float indexs___, float value___)
{
	QCPP_ENTERF (24783);
	// float vr_mpt_f[9];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_mpt_f[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_mpt_f[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_mpt_f[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_mpt_f[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_mpt_f[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_mpt_f[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_mpt_f[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_mpt_f[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_mpt_f[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee_params.qc:375
void ArraySet_vr_mpt_fh (float indexs___, float value___)
{
	QCPP_ENTERF (24784);
	// float vr_mpt_fh[9]; // the place on the weapon (its handle 0, its tip 1; the near end -1 in VR_Melee_Layout's)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_mpt_fh[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_mpt_fh[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_mpt_fh[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_mpt_fh[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_mpt_fh[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_mpt_fh[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_mpt_fh[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_mpt_fh[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_mpt_fh[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee_params.qc:377
void ArraySet_vr_mpt_name (float indexs___, int value___)
{
	QCPP_ENTERF (24785);
	// string vr_mpt_name[9];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_mpt_name[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_mpt_name[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_mpt_name[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_mpt_name[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_mpt_name[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_mpt_name[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_mpt_name[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_mpt_name[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_mpt_name[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee_params.qc:376
void ArraySet_vr_mpt_kind (float indexs___, float value___)
{
	QCPP_ENTERF (24786);
	// float vr_mpt_kind[9];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_mpt_kind[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_mpt_kind[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_mpt_kind[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_mpt_kind[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_mpt_kind[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_mpt_kind[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_mpt_kind[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_mpt_kind[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_mpt_kind[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_melee_params.qc:376
void ArrayGet_vr_mpt_kind (float __indexg)
{
	QCPP_ENTERF (24787);
	// float vr_mpt_kind[9];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_mpt_kind);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_mpt_kind + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_mpt_kind + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_mpt_kind + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_mpt_kind + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_mpt_kind + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_mpt_kind + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_mpt_kind + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_mpt_kind + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_mpt_kind + 8);
	return;
}

// vr_melee_params.qc:374
void ArrayGet_vr_mpt_f (float __indexg)
{
	QCPP_ENTERF (24788);
	// float vr_mpt_f[9];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_mpt_f);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_mpt_f + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_mpt_f + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_mpt_f + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_mpt_f + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_mpt_f + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_mpt_f + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_mpt_f + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_mpt_f + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_mpt_f + 8);
	return;
}

// vr_melee_params.qc:377
void ArrayGet_vr_mpt_name (float __indexg)
{
	QCPP_ENTERF (24789);
	// string vr_mpt_name[9];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_mpt_name);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_mpt_name + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_mpt_name + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_mpt_name + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_mpt_name + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_mpt_name + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_mpt_name + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_mpt_name + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_mpt_name + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_mpt_name + 8);
	return;
}

// vr_melee_params.qc:326
void ArrayGet_mh_hfar (float __indexg)
{
	QCPP_ENTERF (24790);
	// .vector mh_hfar[VR_MELEE_HISTORY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 37.0f)
		{
			if (__indexg < 19.0f)
			{
				if (__indexg < 10.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::mh_hfar);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::mh_hfar + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::mh_hfar + 2);
							return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG (g::mh_hfar + 3);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG (g::mh_hfar + 4);
							return;
						}
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG (g::mh_hfar + 5);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 8);
						return;
					}
				}
				if (__indexg < 14.0f)
				{
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 11);
						return;
					}
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 12);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 17);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 18);
						return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 19);
						return;
					}
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 21);
						return;
					}
				}
				if (__indexg < 25.0f)
				{
					if (__indexg < 23.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 22);
						return;
					}
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 23);
						return;
					}
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 26);
					return;
				}
			}
			if (__indexg < 32.0f)
			{
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 30);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 35);
				return;
			}
		}
		if (__indexg < 55.0f)
		{
			if (__indexg < 46.0f)
			{
				if (__indexg < 41.0f)
				{
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 36);
						return;
					}
					if (__indexg < 38.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 37);
						return;
					}
					if (__indexg < 39.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 38);
						return;
					}
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 39);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 40);
						return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG (g::mh_hfar + 41);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 42);
					return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 43);
					return;
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 44);
					return;
				}
			}
			if (__indexg < 50.0f)
			{
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 45);
					return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 46);
					return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 47);
					return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 48);
					return;
				}
			}
			if (__indexg < 52.0f)
			{
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 49);
					return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 50);
					return;
				}
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 51);
				return;
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 53);
				return;
			}
		}
		if (__indexg < 64.0f)
		{
			if (__indexg < 59.0f)
			{
				if (__indexg < 55.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 54);
					return;
				}
				if (__indexg < 56.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 55);
					return;
				}
				if (__indexg < 57.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 56);
					return;
				}
				if (__indexg < 58.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 57);
					return;
				}
			}
			if (__indexg < 61.0f)
			{
				if (__indexg < 59.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 58);
					return;
				}
				if (__indexg < 60.0f)
				{
					QCPP_RETURNG (g::mh_hfar + 59);
					return;
				}
			}
			if (__indexg < 61.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 60);
				return;
			}
			if (__indexg < 62.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 61);
				return;
			}
			if (__indexg < 63.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 62);
				return;
			}
		}
		if (__indexg < 68.0f)
		{
			if (__indexg < 64.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 63);
				return;
			}
			if (__indexg < 65.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 64);
				return;
			}
			if (__indexg < 66.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 65);
				return;
			}
			if (__indexg < 67.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 66);
				return;
			}
		}
		if (__indexg < 70.0f)
		{
			if (__indexg < 68.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 67);
				return;
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG (g::mh_hfar + 68);
				return;
			}
		}
		if (__indexg < 70.0f)
		{
			QCPP_RETURNG (g::mh_hfar + 69);
			return;
		}
		if (__indexg < 71.0f)
		{
			QCPP_RETURNG (g::mh_hfar + 70);
			return;
		}
		if (__indexg < 72.0f)
		{
			QCPP_RETURNG (g::mh_hfar + 71);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 72.0f));
	QCPP_RETURNG (g::mh_hfar + 71);
	return;
}

// vr_melee_params.qc:327
void ArrayGet_mh_hgrip (float __indexg)
{
	QCPP_ENTERF (24791);
	// .vector mh_hgrip[VR_MELEE_HISTORY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 37.0f)
		{
			if (__indexg < 19.0f)
			{
				if (__indexg < 10.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::mh_hgrip);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::mh_hgrip + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::mh_hgrip + 2);
							return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG (g::mh_hgrip + 3);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG (g::mh_hgrip + 4);
							return;
						}
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG (g::mh_hgrip + 5);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 8);
						return;
					}
				}
				if (__indexg < 14.0f)
				{
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 11);
						return;
					}
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 12);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 17);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 18);
						return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 19);
						return;
					}
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 21);
						return;
					}
				}
				if (__indexg < 25.0f)
				{
					if (__indexg < 23.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 22);
						return;
					}
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 23);
						return;
					}
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 26);
					return;
				}
			}
			if (__indexg < 32.0f)
			{
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 30);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 35);
				return;
			}
		}
		if (__indexg < 55.0f)
		{
			if (__indexg < 46.0f)
			{
				if (__indexg < 41.0f)
				{
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 36);
						return;
					}
					if (__indexg < 38.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 37);
						return;
					}
					if (__indexg < 39.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 38);
						return;
					}
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 39);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 40);
						return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG (g::mh_hgrip + 41);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 42);
					return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 43);
					return;
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 44);
					return;
				}
			}
			if (__indexg < 50.0f)
			{
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 45);
					return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 46);
					return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 47);
					return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 48);
					return;
				}
			}
			if (__indexg < 52.0f)
			{
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 49);
					return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 50);
					return;
				}
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 51);
				return;
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 53);
				return;
			}
		}
		if (__indexg < 64.0f)
		{
			if (__indexg < 59.0f)
			{
				if (__indexg < 55.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 54);
					return;
				}
				if (__indexg < 56.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 55);
					return;
				}
				if (__indexg < 57.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 56);
					return;
				}
				if (__indexg < 58.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 57);
					return;
				}
			}
			if (__indexg < 61.0f)
			{
				if (__indexg < 59.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 58);
					return;
				}
				if (__indexg < 60.0f)
				{
					QCPP_RETURNG (g::mh_hgrip + 59);
					return;
				}
			}
			if (__indexg < 61.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 60);
				return;
			}
			if (__indexg < 62.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 61);
				return;
			}
			if (__indexg < 63.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 62);
				return;
			}
		}
		if (__indexg < 68.0f)
		{
			if (__indexg < 64.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 63);
				return;
			}
			if (__indexg < 65.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 64);
				return;
			}
			if (__indexg < 66.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 65);
				return;
			}
			if (__indexg < 67.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 66);
				return;
			}
		}
		if (__indexg < 70.0f)
		{
			if (__indexg < 68.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 67);
				return;
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG (g::mh_hgrip + 68);
				return;
			}
		}
		if (__indexg < 70.0f)
		{
			QCPP_RETURNG (g::mh_hgrip + 69);
			return;
		}
		if (__indexg < 71.0f)
		{
			QCPP_RETURNG (g::mh_hgrip + 70);
			return;
		}
		if (__indexg < 72.0f)
		{
			QCPP_RETURNG (g::mh_hgrip + 71);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 72.0f));
	QCPP_RETURNG (g::mh_hgrip + 71);
	return;
}

// vr_melee_params.qc:328
void ArrayGet_mh_hwrist (float __indexg)
{
	QCPP_ENTERF (24792);
	// .vector mh_hwrist[VR_MELEE_HISTORY]; // the wrist's (VR_Melee_Wrist)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 37.0f)
		{
			if (__indexg < 19.0f)
			{
				if (__indexg < 10.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::mh_hwrist);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::mh_hwrist + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::mh_hwrist + 2);
							return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG (g::mh_hwrist + 3);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG (g::mh_hwrist + 4);
							return;
						}
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG (g::mh_hwrist + 5);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 8);
						return;
					}
				}
				if (__indexg < 14.0f)
				{
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 11);
						return;
					}
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 12);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 17);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 18);
						return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 19);
						return;
					}
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 21);
						return;
					}
				}
				if (__indexg < 25.0f)
				{
					if (__indexg < 23.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 22);
						return;
					}
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 23);
						return;
					}
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 26);
					return;
				}
			}
			if (__indexg < 32.0f)
			{
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 30);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 35);
				return;
			}
		}
		if (__indexg < 55.0f)
		{
			if (__indexg < 46.0f)
			{
				if (__indexg < 41.0f)
				{
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 36);
						return;
					}
					if (__indexg < 38.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 37);
						return;
					}
					if (__indexg < 39.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 38);
						return;
					}
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 39);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 40);
						return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG (g::mh_hwrist + 41);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 42);
					return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 43);
					return;
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 44);
					return;
				}
			}
			if (__indexg < 50.0f)
			{
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 45);
					return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 46);
					return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 47);
					return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 48);
					return;
				}
			}
			if (__indexg < 52.0f)
			{
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 49);
					return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 50);
					return;
				}
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 51);
				return;
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 53);
				return;
			}
		}
		if (__indexg < 64.0f)
		{
			if (__indexg < 59.0f)
			{
				if (__indexg < 55.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 54);
					return;
				}
				if (__indexg < 56.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 55);
					return;
				}
				if (__indexg < 57.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 56);
					return;
				}
				if (__indexg < 58.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 57);
					return;
				}
			}
			if (__indexg < 61.0f)
			{
				if (__indexg < 59.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 58);
					return;
				}
				if (__indexg < 60.0f)
				{
					QCPP_RETURNG (g::mh_hwrist + 59);
					return;
				}
			}
			if (__indexg < 61.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 60);
				return;
			}
			if (__indexg < 62.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 61);
				return;
			}
			if (__indexg < 63.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 62);
				return;
			}
		}
		if (__indexg < 68.0f)
		{
			if (__indexg < 64.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 63);
				return;
			}
			if (__indexg < 65.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 64);
				return;
			}
			if (__indexg < 66.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 65);
				return;
			}
			if (__indexg < 67.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 66);
				return;
			}
		}
		if (__indexg < 70.0f)
		{
			if (__indexg < 68.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 67);
				return;
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG (g::mh_hwrist + 68);
				return;
			}
		}
		if (__indexg < 70.0f)
		{
			QCPP_RETURNG (g::mh_hwrist + 69);
			return;
		}
		if (__indexg < 71.0f)
		{
			QCPP_RETURNG (g::mh_hwrist + 70);
			return;
		}
		if (__indexg < 72.0f)
		{
			QCPP_RETURNG (g::mh_hwrist + 71);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 72.0f));
	QCPP_RETURNG (g::mh_hwrist + 71);
	return;
}

// vr_melee_params.qc:330
void ArrayGet_mh_hdt (float __indexg)
{
	QCPP_ENTERF (24793);
	// .float mh_hdt[VR_MELEE_HISTORY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::mh_hdt);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::mh_hdt + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::mh_hdt + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::mh_hdt + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::mh_hdt + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::mh_hdt + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::mh_hdt + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::mh_hdt + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::mh_hdt + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::mh_hdt + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::mh_hdt + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::mh_hdt + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::mh_hdt + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::mh_hdt + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::mh_hdt + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::mh_hdt + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::mh_hdt + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::mh_hdt + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::mh_hdt + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::mh_hdt + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::mh_hdt + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::mh_hdt + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::mh_hdt + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::mh_hdt + 23);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 24.0f));
	QCPP_RETURNG (g::mh_hdt + 23);
	return;
}

// vr_melee_params.qc:375
void ArrayGet_vr_mpt_fh (float __indexg)
{
	QCPP_ENTERF (24794);
	// float vr_mpt_fh[9]; // the place on the weapon (its handle 0, its tip 1; the near end -1 in VR_Melee_Layout's)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_mpt_fh);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_mpt_fh + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_mpt_fh + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_mpt_fh + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_mpt_fh + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_mpt_fh + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_mpt_fh + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_mpt_fh + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_mpt_fh + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_mpt_fh + 8);
	return;
}


// vr_melee_params.qc:211
void ArrayGet_mh_pp (float __indexg)
{
	QCPP_ENTERF (24799);
	// .vector mh_pp[9];      // the points at the pose before (world),
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 14.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::mh_pp);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::mh_pp + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::mh_pp + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::mh_pp + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::mh_pp + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::mh_pp + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::mh_pp + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::mh_pp + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::mh_pp + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::mh_pp + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::mh_pp + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::mh_pp + 11);
				return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::mh_pp + 12);
				return;
			}
		}
		if (__indexg < 21.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::mh_pp + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::mh_pp + 14);
					return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::mh_pp + 15);
					return;
				}
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::mh_pp + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::mh_pp + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::mh_pp + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::mh_pp + 19);
				return;
			}
		}
		if (__indexg < 24.0f)
		{
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::mh_pp + 20);
				return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::mh_pp + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::mh_pp + 22);
				return;
			}
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::mh_pp + 23);
			return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG (g::mh_pp + 24);
			return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG (g::mh_pp + 25);
			return;
		}
		if (__indexg < 27.0f)
		{
			QCPP_RETURNG (g::mh_pp + 26);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 27.0f));
	QCPP_RETURNG (g::mh_pp + 26);
	return;
}

// vr_melee_params.qc:212
void ArrayGet_mh_cp (float __indexg)
{
	QCPP_ENTERF (24800);
	// .vector mh_cp[9];      // and now
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 14.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::mh_cp);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::mh_cp + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::mh_cp + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::mh_cp + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::mh_cp + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::mh_cp + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::mh_cp + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::mh_cp + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::mh_cp + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::mh_cp + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::mh_cp + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::mh_cp + 11);
				return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::mh_cp + 12);
				return;
			}
		}
		if (__indexg < 21.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::mh_cp + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::mh_cp + 14);
					return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::mh_cp + 15);
					return;
				}
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::mh_cp + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::mh_cp + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::mh_cp + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::mh_cp + 19);
				return;
			}
		}
		if (__indexg < 24.0f)
		{
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::mh_cp + 20);
				return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::mh_cp + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::mh_cp + 22);
				return;
			}
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::mh_cp + 23);
			return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG (g::mh_cp + 24);
			return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG (g::mh_cp + 25);
			return;
		}
		if (__indexg < 27.0f)
		{
			QCPP_RETURNG (g::mh_cp + 26);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 27.0f));
	QCPP_RETURNG (g::mh_cp + 26);
	return;
}


// vr_melee_params.qc:335
void ArrayGet_bat_t (float __indexg)
{
	QCPP_ENTERF (24811);
	// .float bat_t[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::bat_t);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::bat_t + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::bat_t + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::bat_t + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::bat_t + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::bat_t + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::bat_t + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::bat_t + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::bat_t + 7);
	return;
}

// vr_melee_params.qc:333
void ArrayGet_bat_a (float __indexg)
{
	QCPP_ENTERF (24812);
	// .vector bat_a[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::bat_a);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::bat_a + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::bat_a + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::bat_a + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::bat_a + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::bat_a + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::bat_a + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::bat_a + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::bat_a + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::bat_a + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::bat_a + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::bat_a + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::bat_a + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::bat_a + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::bat_a + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::bat_a + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::bat_a + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::bat_a + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::bat_a + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::bat_a + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::bat_a + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::bat_a + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::bat_a + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::bat_a + 23);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 24.0f));
	QCPP_RETURNG (g::bat_a + 23);
	return;
}

// vr_melee_params.qc:334
void ArrayGet_bat_b (float __indexg)
{
	QCPP_ENTERF (24813);
	// .vector bat_b[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::bat_b);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::bat_b + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::bat_b + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::bat_b + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::bat_b + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::bat_b + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::bat_b + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::bat_b + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::bat_b + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::bat_b + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::bat_b + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::bat_b + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::bat_b + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::bat_b + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::bat_b + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::bat_b + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::bat_b + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::bat_b + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::bat_b + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::bat_b + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::bat_b + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::bat_b + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::bat_b + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::bat_b + 23);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 24.0f));
	QCPP_RETURNG (g::bat_b + 23);
	return;
}

// vr_melee_params.qc:338
void ArrayGet_bat_va (float __indexg)
{
	QCPP_ENTERF (24814);
	// .vector bat_va[8];    // the lines' ends' velocities (world, u/s)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::bat_va);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::bat_va + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::bat_va + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::bat_va + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::bat_va + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::bat_va + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::bat_va + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::bat_va + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::bat_va + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::bat_va + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::bat_va + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::bat_va + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::bat_va + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::bat_va + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::bat_va + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::bat_va + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::bat_va + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::bat_va + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::bat_va + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::bat_va + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::bat_va + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::bat_va + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::bat_va + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::bat_va + 23);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 24.0f));
	QCPP_RETURNG (g::bat_va + 23);
	return;
}

// vr_melee_params.qc:339
void ArrayGet_bat_vb (float __indexg)
{
	QCPP_ENTERF (24815);
	// .vector bat_vb[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::bat_vb);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::bat_vb + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::bat_vb + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::bat_vb + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::bat_vb + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::bat_vb + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::bat_vb + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::bat_vb + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::bat_vb + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::bat_vb + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::bat_vb + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::bat_vb + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::bat_vb + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::bat_vb + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::bat_vb + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::bat_vb + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::bat_vb + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::bat_vb + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::bat_vb + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::bat_vb + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::bat_vb + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::bat_vb + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::bat_vb + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::bat_vb + 23);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 24.0f));
	QCPP_RETURNG (g::bat_vb + 23);
	return;
}


// vr_melee_params.qc:162
float VR_Melee_HoldsWeapon (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HoldsWeapon);
	float t0;
	// return xThing == VR_MTHING_SWORD || xThing == VR_MTHING_AXE || xThing == VR_MTHING_GUN || xThing == VR_MTHING_CLUB ||
	t0 = (xThing == G->TRUE_) || (xThing == G->VR_ATT_DAGGER_);
	t0 = t0 || (xThing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || (xThing == G->AID_LAVA_NAILS_);
	// xThing == VR_MTHING_SAW || xThing == VR_MTHING_CROWBAR;
	t0 = t0 || (xThing == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	return t0 || (xThing == G->AID_PLASMA_);
}

// vr_melee_params.qc:181
float VR_Melee_PommelWait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_PommelWait);
	// return max(0, cvar_hget(cvarh_vr_melee_pommel_wait));
	F (OFS_PARM0) = G->cvarh_vr_melee_pommel_wait;
	QCPP_BUILTIN (112149, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (112152, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_melee_params.qc:191
float VR_Melee_Strikes (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Strikes);
	float t0;
	// return xKind == VR_MPT_EDGE || xKind == VR_MPT_FIST || xKind == VR_MPT_BLUNT;
	t0 = (xKind == G->cVR_OffHand) || (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	return t0 || (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
}

// vr_melee_params.qc:381
Ent VR_Blow (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blow);
	float t0;
	int t1 = I (78899); // (read before written on a path: the VM's slot)
	int b, ternary;
	if (xHand == qc::VR_HAND_FOOT)
	{
		// kickmelee2: the kick's foot, its own blow (VR_FlatKick_Melee sets it as an unarmed blunt blow before its hit).
		b = self->vr_blow_foot.ofs ();
		if (b == G->world.ofs () || QCPP_SNE (E (b)->classname, qstr::vr_blow) || E (b)->owner != self)
		{
			b = bi::spawn ().ofs ();
			Ent (b).set (&qfields::classname, qstr::vr_blow);
			Ent (b).set (&qfields::owner, self);
			self.set (&qfields::vr_blow_foot, Ent (b));
		}
		return Ent (b);
	}
	// entity b = xHand == cVR_OffHand ? self.vr_blow_off : self.vr_blow_main;
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->vr_blow_off.ofs ();
	}
	else
	{
		ternary = self->vr_blow_main.ofs ();
	}
	b = ternary;
	// if(b == world || b.classname != "vr_blow" || b.owner != self)
	t0 = b == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (b)->classname, qstr::vr_blow));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (b)->owner != self);
	}
	if (t0 || QF (t1))
	{
		// b = spawn();
		b = bi::spawn ().ofs ();
		// b.classname = "vr_blow";
		Ent (b).set (&qfields::classname, qstr::vr_blow);
		// b.owner = self;
		Ent (b).set (&qfields::owner, self);
		// if(xHand == cVR_OffHand)
		if (xHand == G->cVR_OffHand)
		{
			// self.vr_blow_off = b;
			self.set (&qfields::vr_blow_off, Ent (b));
			// return b;
			return Ent (b);
		}
		// self.vr_blow_main = b;
		self.set (&qfields::vr_blow_main, Ent (b));
	}
	// return b;
	return Ent (b);
}

// kickmelee2: VRGetHandVel(xHand) for a blow's hand (m/s): the hand's, or the kick's foot's (its blow's way times its speed).
glm::vec3 VR_BlowHandVel (Ent self, float xHand)
{
	QCPP_VM ();
	if (xHand == qc::VR_HAND_FOOT)
	{
		const int b = qc::VR_Blow (self, xHand).ofs ();
		return E (b)->mh_c_dir * E (b)->mh_speed;
	}
	return (self->handvel * float (xHand != G->cVR_OffHand)) + (self->offhandvel * float (xHand == G->cVR_OffHand));
}

// vr_melee_params.qc:402
float VR_Melee_MinSpeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_MinSpeed);
	// return max(0.5, cvar_hget(cvarh_vr_melee_speed));
	F (OFS_PARM0) = G->cvarh_vr_melee_speed;
	QCPP_BUILTIN (112191, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.5f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (112194, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_melee_params.qc:410
float VR_Weight_HeldMass (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weight_HeldMass);
	float t8;
	int c;
	// entity c = VR_Carry_Held(p, xHand);
	c = qc::VR_Carry_Held (p, xHand).ofs ();
	// if(c != world)
	if (c != G->world.ofs ())
	{
		// return propvalue(c, "mass");
		return bi::propvalue (Ent (c), qstr::mass);
	}
	// return weaponvalue(WeaponIdToModel(VRGetEntWeapon(p, xHand), VRGetEntWeaponFlags(p, xHand)), "w_mass");
	t8 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	return bi::weaponvalue (Str (QI (qc::WeaponIdToModel (t8,
	                                                      (E (p)->weaponflags * (xHand != G->cVR_OffHand)) +
	                                                          (E (p)->weaponflags2 * (xHand == G->cVR_OffHand)))
	                                     .bits ())),
	                        qstr::w_mass);
}

// vr_melee_params.qc:429
float VR_Melee_RagdollPush (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_RagdollPush);
	float rag, speed, ternary, held, mass, ternary_77508, bounce, most, m2u, body, dv, t0, t1;
	int b;
	glm::vec3 dir, at, ternary_77518;
	// if(!(attacker.flags & FL_CLIENT) || hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || hit_dir == '0 0 0')
	t0 = (!(float)((int)E (attacker)->flags & (int)G->FL_CLIENT_)) || (G->hit_kind != G->TRUE_);
	t0 = t0 || (G->hit_hand < 0.0f);
	t1 = qveq (G->hit_dir, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float rag = isragdoll(targ);
	rag = bi::isragdoll (targ);
	// if(!rag && targ.health > 0 && !targ.vr_corpse)
	t0 = !rag;
	if (QI (t0))
	{
		t1 = E (targ)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (targ)->vr_corpse;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity oldSelf = self;
	// self = attacker;
	{
		const SelfScope selfScope (attacker);
		// entity b = VR_Blow(hit_hand);
		b = qc::VR_Blow (game::self (), G->hit_hand).ofs ();
		// float speed = b.mh_dmgspeed > 0 ? b.mh_dmgspeed : b.mh_speed; // m/s
		if (E (b)->mh_dmgspeed > 0.0f)
		{
			ternary = E (b)->mh_dmgspeed;
		}
		else
		{
			ternary = E (b)->mh_speed;
		}
		speed = ternary;
		// float held = max(0, VR_Weight_HeldMass(attacker, hit_hand));
		held = qbi::max_ (0.0f, qc::VR_Weight_HeldMass (attacker, G->hit_hand));
		// self = oldSelf;
	}
	// float mass = held > 0 ? held + max(0, cvar_hget(cvarh_vr_box3d_weapon_arm_mass)) : max(0.1, cvar_hget(cvarh_vr_box3d_hand_mass));
	if (held > 0.0f)
	{
		ternary_77508 = held + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_box3d_weapon_arm_mass));
	}
	else
	{
		ternary_77508 = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_box3d_hand_mass));
	}
	mass = ternary_77508;
	// float bounce = min(1, max(0, cvar_hget(cvarh_vr_melee_ragdoll_bounce)));
	bounce = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_ragdoll_bounce)));
	// float most = max(0, cvar_hget(cvarh_vr_melee_ragdoll_most));
	most = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_ragdoll_most));
	// vector dir = normalize(hit_dir);
	dir = qbi::normalize (G->hit_dir);
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// if(rag)
	if (rag != 0.0f)
	{
		// vector at = hit_pos != '0 0 0' ? hit_pos : targ.origin;
		if (qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary_77518 = G->hit_pos;
		}
		else
		{
			ternary_77518 = E (targ)->origin;
		}
		at = ternary_77518;
		// physicspush(targ, at, dir * speed * m2u, mass, bounce, most);
		bi::physicspush (targ, at, (dir * speed) * m2u, mass, bounce, most);
		// if(cvar_hget(cvarh_vr_debug_shots))
		t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
		if (QI (t0))
		{
			// targ.classname, speed, mass, bounce, most));
			bi::dprint (
			    bi::sprintf (qstr::melee_push_s_s_ragdoll_struck, E (targ)->classname.bits (), speed, mass, bounce, most));
		}
		// return TRUE;
		return G->TRUE_;
	}
	// float body = max(1, VR_Grapple_MonsterMass(targ));
	body = qbi::max_ (1.0f, qc::VR_Grapple_MonsterMass (targ));
	// float dv = (1 + bounce) * speed * mass / (mass + body);
	dv = (((1.0f + bounce) * speed) * mass) / (mass + body);
	// if(most > 0)
	if (most > 0.0f)
	{
		// dv = min(dv, most);
		dv = qbi::min_ (dv, most);
	}
	// targ.velocity = targ.velocity + dir * dv * m2u;
	targ.set (&qfields::velocity, E (targ)->velocity + ((dir * dv) * m2u));
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// speed, mass, dv));
		bi::dprint (bi::sprintf (qstr::melee_push_s_s_body_0f, E (targ)->classname.bits (), body, speed, mass, dv));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_melee_params.qc:478
float VR_Weight_MeleeMult (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weight_MeleeMult);
	float t0, t6;
	int c, model;
	// entity c = VR_Carry_Held(p, xHand);
	c = qc::VR_Carry_Held (p, xHand).ofs ();
	// if(c != world)
	if (c != G->world.ofs ())
	{
		// return propvalue(c, "melee_dmg") * weightdamage(propvalue(c, "mass"));
		t0 = bi::propvalue (Ent (c), qstr::melee_dmg);
		t0 = t0 * bi::weightdamage (bi::propvalue (Ent (c), qstr::mass));
		return t0;
	}
	// string model = WeaponIdToModel(VRGetEntWeapon(p, xHand), VRGetEntWeaponFlags(p, xHand));
	t6 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	model = qc::WeaponIdToModel (t6,
	                             (E (p)->weaponflags * (xHand != G->cVR_OffHand)) +
	                                 (E (p)->weaponflags2 * (xHand == G->cVR_OffHand)))
	            .id ();
	// return weaponvalue(model, "w_meleedmg") * weightdamage(weaponvalue(model, "w_mass"));
	t6 = bi::weaponvalue (Str (model), qstr::w_meleedmg);
	t6 = t6 * bi::weightdamage (bi::weaponvalue (Str (model), qstr::w_mass));
	return t6;
}

// vr_melee_params.qc:491
float VR_Weight_Leniency (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weight_Leniency);
	float own, t8;
	// float own = 1;
	own = 1.0f;
	// if(VR_Carry_Held(p, xHand) == world)
	I (OFS_RETURN) = qc::VR_Carry_Held (p, xHand).ofs ();
	if (I (OFS_RETURN) == G->world.ofs ())
	{
		// own = weaponvalue(WeaponIdToModel(VRGetEntWeapon(p, xHand), VRGetEntWeaponFlags(p, xHand)), "w_meleemin");
		t8 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
		own = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (t8,
		                                                     (E (p)->weaponflags * (xHand != G->cVR_OffHand)) +
		                                                         (E (p)->weaponflags2 * (xHand == G->cVR_OffHand)))
		                                    .bits ())),
		                       qstr::w_meleemin);
		// if(own <= 0)
		if (own <= 0.0f)
		{
			// own = 1; // (no such weapon: the empty hand's)
			own = 1.0f;
		}
		// return weightleniency(VR_Weight_HeldMass(p, xHand)) * own;
	}
	t8 = bi::weightleniency (qc::VR_Weight_HeldMass (p, xHand)) * own;
	return t8;
}

// vr_melee_params.qc:507
float VR_Heavy_TwoHanded (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Heavy_TwoHanded);
	float t4 = F (77505); // (read before written on a path: the VM's slot)
	float t3, t11;
	// if(!VRGet2HAiming(p) || VR_Carry_Held(p, xHand) != world)
	t3 = !(!(!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_)));
	if (!QI (t3))
	{
		I (OFS_RETURN) = qc::VR_Carry_Held (p, xHand).ofs ();
		t4 = I (OFS_RETURN) != G->world.ofs ();
	}
	if (t3 || t4)
	{
		// return 0;
		return 0.0f;
	}
	// return weaponheft(WeaponIdToModel(VRGetEntWeapon(p, xHand), VRGetEntWeaponFlags(p, xHand)));
	t11 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	return bi::weaponheft (Str (QI (qc::WeaponIdToModel (t11,
	                                                     (E (p)->weaponflags * (xHand != G->cVR_OffHand)) +
	                                                         (E (p)->weaponflags2 * (xHand == G->cVR_OffHand)))
	                                    .bits ())));
}

// vr_melee_params.qc:518
float VR_Heavy_SpeedFactor (float xHeavy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Heavy_SpeedFactor);
	float t0;
	// return 1 + (min(1, max(0.05, cvar_hget(cvarh_vr_heavy_melee_2h))) - 1) * xHeavy;
	t0 = qbi::min_ (1.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_heavy_melee_2h))) - 1.0f;
	return 1.0f + (t0 * xHeavy);
}

// vr_melee_params.qc:525
float VR_Weight_MeleeCurve (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weight_MeleeCurve);
	float own, ternary, t8;
	// if(VR_Carry_Held(p, xHand) != world)
	I (OFS_RETURN) = qc::VR_Carry_Held (p, xHand).ofs ();
	if (I (OFS_RETURN) != G->world.ofs ())
	{
		// return 1;
		return 1.0f;
	}
	// float own = weaponvalue(WeaponIdToModel(VRGetEntWeapon(p, xHand), VRGetEntWeaponFlags(p, xHand)), "w_meleecurve");
	t8 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	own = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (t8,
	                                                     (E (p)->weaponflags * (xHand != G->cVR_OffHand)) +
	                                                         (E (p)->weaponflags2 * (xHand == G->cVR_OffHand)))
	                                    .bits ())),
	                       qstr::w_meleecurve);
	// return own > 0 ? own : 1;
	if (own > 0.0f)
	{
		ternary = own;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_melee_params.qc:536
float VR_Melee_MinSpeedOf (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_MinSpeedOf);
	float ternary, t1;
	// return VR_Melee_MinSpeed() * (b.mh_lenient > 0 ? b.mh_lenient : 1);
	t1 = qc::VR_Melee_MinSpeed ();
	if (E (b)->mh_lenient > 0.0f)
	{
		ternary = E (b)->mh_lenient;
	}
	else
	{
		ternary = 1.0f;
	}
	return t1 * ternary;
}

// vr_melee_params.qc:542
float VR_Melee_Thing (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Thing);
	float t11 = F (77514); // (read before written on a path: the VM's slot)
	float wid, ternary, t0, t7, t18, t22;
	// if(VR_Hand_HeldOff(p, xHand))
	t0 = qc::VR_Hand_HeldOff (p, xHand) != 0.0f;
	if (QI (t0))
	{
		// return VR_MTHING_NONE;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// float wid = VRGetEntWeapon(p, xHand);
	wid = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	// if(wid == WID_FIST)
	if (wid == 0.0f)
	{
		// if(VR_Melee_ClubOf(p, xHand) != world)
		I (OFS_RETURN) = qc::VR_Melee_ClubOf (p, xHand).ofs ();
		if (I (OFS_RETURN) != G->world.ofs ())
		{
			// bayonet7b (his flat note vrtesthall_2026-12-04_10-38-30: a stab "registered as a punch"): a carried thing with
			// a blade (the loose bayonet: axestick::bladeHow, as VR_Embed_Blow's bladeProp) is a blade: its point stabs,
			// its edge slashes, as the dagger's (the parts, the kind, the cuts); its line stays the carried thing's
			// (VR_Melee_Line: a sword with no weapon in the hand), its damage the carried thing's (W_FistMelee).
			// vrblade (his "Yes, do VR too", 2026-12-04): VR too. Its pommel's touch never reads as a stab there
			// (VR_Melee_Decide: carriedBladeVR), its VR stab's damage W_FistMelee's vr_melee_carried_blade_stab (test 56, 92).
			if (qvr::axestick::bladeHow (Ent (I (OFS_RETURN)).ed ()) > 0)
				return G->TRUE_; // VR_MTHING_SWORD
			// return VR_MTHING_CLUB;
			return G->AID_LAVA_NAILS_;
		}
		// if(VRGet2HAiming(p) && !VRIsHandWeaponless(p, VRGetOtherHand(xHand)))
		t7 = !(!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_));
		if (t7 != 0.0f)
		{
			t11 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
			t11 = !(((E (p)->weapon * (t11 != G->cVR_OffHand)) + (E (p)->weapon2 * (t11 == G->cVR_OffHand))) == 0.0f);
		}
		if (t7 && t11)
		{
			// return VR_MTHING_NONE;
			return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		// return VR_MTHING_FIST;
		return 0.0f;
	}
	// if(wid == WID_SWORD)
	if (wid == 13.0f)
	{
		// if(VR_ADMelee_Flail(VR_ADMelee_Kind(VRGetEntWeaponFlags(p, xHand))) && cvar_hget(cvarh_vr_ad_mounted))
		t18 = qc::VR_ADMelee_Flail (qc::VR_ADMelee_Kind (
		    (E (p)->weaponflags * (xHand != G->cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == G->cVR_OffHand))));
		if (t18 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
		}
		if (t18 && F (OFS_RETURN))
		{
			// return VR_MTHING_NONE;
			return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		// return VR_ADMelee_Blunt(VR_ADMelee_Kind(VRGetEntWeaponFlags(p, xHand))) ? VR_MTHING_AXE : VR_MTHING_SWORD;
		t22 = qc::VR_ADMelee_Blunt (qc::VR_ADMelee_Kind ((E (p)->weaponflags * (xHand != G->cVR_OffHand)) +
		                                                 (E (p)->weaponflags2 * (xHand == G->cVR_OffHand)))) != 0.0f;
		if (QI (t22))
		{
			ternary = G->VR_ATT_DAGGER_;
			return ternary;
		}
		ternary = G->TRUE_;
		return ternary;
	}
	// if(wid == WID_CROWBAR)
	if (wid == 17.0f)
	{
		// return VR_MTHING_CROWBAR;
		return G->AID_PLASMA_;
	}
	// if(wid == WID_AXE || wid == WID_MJOLNIR || wid == WID_SUPERAXE)
	t22 = (wid == 2.0f) || (wid == 3.0f);
	if (t22 || (wid == 18.0f))
	{
		// return VR_MTHING_AXE;
		return G->VR_ATT_DAGGER_;
	}
	// if(wid == WID_CHAINSAW)
	if (wid == 14.0f)
	{
		// return VR_MTHING_SAW;
		return G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// if(VR_Attach_Strikes(VR_Attach_Hand(p, xHand))) // (the bayonet, a dagger put on as one: daggerattach)
	t22 = qc::VR_Attach_Strikes (qc::VR_Attach_Hand (p, xHand)) != 0.0f;
	if (QI (t22))
	{
		// return VR_MTHING_SWORD;
		return G->TRUE_;
	}
	// return VR_MTHING_GUN;
	return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_melee_params.qc:605
Ent VR_Melee_ClubOf (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ClubOf);
	int t1 = I (78970); // (read before written on a path: the VM's slot)
	int c;
	bool t0;
	// entity c = VR_Carry_Held(p, xHand);
	c = qc::VR_Carry_Held (p, xHand).ofs ();
	// if(c == world || c.carry_player != p || c.carry_2h)
	t0 = c == G->world.ofs ();
	if (!t0)
	{
		t1 = QI (E (c)->carry_player != p);
	}
	t0 = t0 || QF (t1);
	if (t0 || E (c)->carry_2h)
	{
		// return world;
		return G->world;
	}
	// vr_mclub_tip_x = propvalue(c, "tip_x");
	G->vr_mclub_tip.x = bi::propvalue (Ent (c), qstr::tip_x);
	// vr_mclub_tip_y = propvalue(c, "tip_y");
	G->vr_mclub_tip.y = bi::propvalue (Ent (c), qstr::tip_y);
	// vr_mclub_tip_z = propvalue(c, "tip_z");
	G->vr_mclub_tip.z = bi::propvalue (Ent (c), qstr::tip_z);
	// if(vr_mclub_tip == '0 0 0')
	if (qveq (G->vr_mclub_tip, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return world;
		return G->world;
	}
	// vr_mclub_butt_x = propvalue(c, "butt_x");
	G->vr_mclub_butt.x = bi::propvalue (Ent (c), qstr::butt_x);
	// vr_mclub_butt_y = propvalue(c, "butt_y");
	G->vr_mclub_butt.y = bi::propvalue (Ent (c), qstr::butt_y);
	// vr_mclub_butt_z = propvalue(c, "butt_z");
	G->vr_mclub_butt.z = bi::propvalue (Ent (c), qstr::butt_z);
	// return c;
	return Ent (c);
}

// vr_melee_params.qc:628
glm::vec3 VR_Melee_HelpGrip (Ent p, float xHelper)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HelpGrip);
	float holder, bestD, i;
	glm::vec3 h, best, at;
	// vector h = VRGetEntHandPos(p, xHelper);
	h = (E (p)->handpos * float (xHelper != G->cVR_OffHand)) + (E (p)->offhandpos * float (xHelper == G->cVR_OffHand));
	// float holder = VRGetOtherHand(xHelper);
	holder = (G->cVR_OffHand * (xHelper != G->cVR_OffHand)) + (xHelper == G->cVR_OffHand);
	// vector best = h;
	best = h;
	// float bestD = 24;
	bestD = 24.0f;
	// for(i = 0; i < 4; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 4.0f))
			break;
		// vector at = weaponhotspot(p, holder, i);
		at = bi::weaponhotspot (p, holder, i);
		// if(at != '0 0 0' && vlen(at - h) < bestD)
		if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)) && qbi::vlen (at - h) < bestD)
		{
			// bestD = vlen(at - h);
			bestD = qbi::vlen (at - h);
			// best = at;
			best = at;
		}
		// }
		i = i + 1.0f;
	}
	// return best;
	return best;
}

// vr_melee_params.qc:649
float VR_Melee_NearBack (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_NearBack);
	// if(xThing == VR_MTHING_SWORD)
	if (xThing == G->TRUE_)
	{
		// return 0.3; // the hand closes just under the guard; the grip and the pommel below it
		return 0.300000012f;
	}
	// if(xThing == VR_MTHING_AXE)
	if (xThing == G->VR_ATT_DAGGER_)
	{
		// return 0.25; // the handle's end, below the hand
		return 0.25f;
	}
	// if(xThing == VR_MTHING_SAW)
	if (xThing == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return 0.1; // the rear handle's back (the model's origin is the handle's bar)
		return 0.100000001f;
	}
	// if(xThing == VR_MTHING_CROWBAR)
	if (xThing == G->AID_PLASMA_)
	{
		// return VR_CROWBAR_NEAR; // the chisel's tip, below the tape (both hands' room)
		return G->VR_CROWBAR_NEAR_;
	}
	// return 0.3; // a gun: the butt behind the grip
	return 0.300000012f;
}

// vr_melee_params.qc:684
void VR_Melee_ShapeOf (Ent p, float xHand, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ShapeOf);
	glm::vec3 s;
	// vr_mline_slot = -1;
	G->vr_mline_slot = -1.0f;
	// vr_mline_shape = '-1 1 0';
	G->vr_mline_shape = glm::vec3 (-1.0f, 1.0f, 0.0f);
	// vr_mline_from = '-1 0 0';
	G->vr_mline_from = glm::vec3 (-1.0f, 0.0f, 0.0f);
	// vr_mline_org = vr_mline_tipofs = '0 0 0';
	G->vr_mline_tipofs = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_mline_org = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(xThing == VR_MTHING_FIST)
	if (xThing == G->cVR_OffHand)
	{
		// vr_mline_shape_y = max(0.1, cvar_hget(cvarh_vr_melee_fist_width)); // (its blow line's width: vr_melee_fist_width)
		G->vr_mline_shape.y = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_fist_width));
		// return;
		return;
	}
	// if(xThing == VR_MTHING_NONE || xThing == VR_MTHING_CLUB)
	if ((xThing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (xThing == G->AID_LAVA_NAILS_) || carriedBlade (p, xHand, xThing))
	{
		// return;
		return;
	}
	// vector s = weapondrawnpose(p, xHand, 7);
	s = bi::weapondrawnpose (p, xHand, 7.0f);
	// vr_mline_slot = s_x;
	G->vr_mline_slot = s.x;
	// if(vr_mline_slot >= 0)
	if (G->vr_mline_slot >= 0.0f)
	{
		// vr_mline_shape = admeleehead(-1 - vr_mline_slot, 2);
		G->vr_mline_shape = bi::admeleehead (-1.0f - G->vr_mline_slot, 2.0f);
		// if(vr_mline_shape_z & 4)
		if ((float)((int)G->vr_mline_shape.z & (int)4.0f) != 0.0f)
		{
			// vr_mline_from = admeleehead(-1 - vr_mline_slot, 3);
			G->vr_mline_from = bi::admeleehead (-1.0f - G->vr_mline_slot, 3.0f);
		}
		// if(vr_mline_shape_z & 8)
		if ((float)((int)G->vr_mline_shape.z & (int)8.0f) != 0.0f)
		{
			// vr_mline_org = admeleehead(-1 - vr_mline_slot, 4);
			G->vr_mline_org = bi::admeleehead (-1.0f - G->vr_mline_slot, 4.0f);
			// vr_mline_tipofs = admeleehead(-1 - vr_mline_slot, 5);
			G->vr_mline_tipofs = bi::admeleehead (-1.0f - G->vr_mline_slot, 5.0f);
		}
		// };
	}
}

// vr_melee_params.qc:718
float VR_Melee_NearBackOf (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_NearBackOf);
	float ternary;
	// return vr_mline_shape_x >= 0 ? vr_mline_shape_x : VR_Melee_NearBack(xThing);
	if (G->vr_mline_shape.x >= 0.0f)
	{
		ternary = G->vr_mline_shape.x;
		return ternary;
	}
	ternary = qc::VR_Melee_NearBack (xThing);
	return ternary;
}

// vr_melee_params.qc:728
void VR_Melee_HeadOf (Ent p, float xHand, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HeadOf);
	float hk;
	// vr_mhead_lo = vr_mhead_hi = '0 0 0';
	G->vr_mhead_hi = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_mhead_lo = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(vr_mline_free)
	if (G->vr_mline_free != 0.0f)
	{
		// return;
		return;
	}
	// if(vr_mline_slot >= 0 && (vr_mline_shape_z & 2))
	if ((G->vr_mline_slot >= 0.0f) && (float)((int)G->vr_mline_shape.z & (int)2.0f))
	{
		// vr_mhead_lo = admeleehead(-1 - vr_mline_slot, 0);
		G->vr_mhead_lo = bi::admeleehead (-1.0f - G->vr_mline_slot, 0.0f);
		// vr_mhead_hi = admeleehead(-1 - vr_mline_slot, 1);
		G->vr_mhead_hi = bi::admeleehead (-1.0f - G->vr_mline_slot, 1.0f);
		// return;
		return;
	}
	// if(xThing == VR_MTHING_AXE)
	if (xThing == G->VR_ATT_DAGGER_)
	{
		// float hk = VR_ADMelee_Kind(VRGetEntWeaponFlags(p, xHand));
		hk = qc::VR_ADMelee_Kind (
		    (E (p)->weaponflags * (xHand != G->cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == G->cVR_OffHand)));
		// if(hk > 0 && VR_ADMelee_Blunt(hk))
		if (hk > 0.0f && qc::VR_ADMelee_Blunt (hk))
		{
			// vr_mhead_lo = admeleehead(hk, 0);
			G->vr_mhead_lo = bi::admeleehead (hk, 0.0f);
			// vr_mhead_hi = admeleehead(hk, 1);
			G->vr_mhead_hi = bi::admeleehead (hk, 1.0f);
		}
		// };
	}
}

// wpnstate2: whether the hand drives its weapon along `xAlong` (from its pommel to its point), point first: its velocity
// mostly along it at a blow's speed; once so (its blow's last line struck with the point), until it turns from it or
// slows. Its pommel leads any other blow.
float VR_Melee_ThrustsPointFirst (Ent p, float xHand, glm::vec3 xAlong)
{
	QCPP_VM ();
	constexpr float thrustSpeed = 1.5f; // m/s: a thrust's (the melee's slowest blows are about this)
	constexpr float keepSpeed = 0.75f; // m/s: and kept under it until it slows to this
	constexpr float thrustCos = 0.7f; // its way within ~45 degrees of the blade
	constexpr float keepCos = 0.3f; // and kept within ~70
	const glm::vec3 v = qc::VR_BlowHandVel (p, xHand);
	const float speed = qbi::vlen (v);
	const float len = qbi::vlen (xAlong);
	if (speed <= 0.0f || len <= 0.0f)
		return 0.0f;
	const float along = qdot (v, xAlong) / (speed * len);
	const Ent b (qc::VR_Blow (p, xHand));
	const bool was = b && E (b)->mh_free && E (b)->mh_free_tip != 0.0f && E (b)->mh_free_hs > 0.5f;
	if (speed >= thrustSpeed && along >= thrustCos)
		return 1.0f;
	return was && speed >= keepSpeed && along >= keepCos ? 1.0f : 0.0f;
}

// vr_melee_params.qc:781
float VR_Melee_FreeLine (Ent p, float xHand, float xThing, glm::vec3 xHandPos)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_FreeLine);
	float len, l2, t0, t1;
	glm::vec3 lg, lt, g_, t, e1, ax, v3;
	// if(weapondrawnpose(p, xHand, 2) == '0 0 0')
	t0 = qveq (bi::weapondrawnpose (p, xHand, 2.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector lg = weapondrawnpose(p, xHand, 4);
	lg = bi::weapondrawnpose (p, xHand, 4.0f);
	// vector lt = weapondrawnpose(p, xHand, 5);
	lt = bi::weapondrawnpose (p, xHand, 5.0f);
	// makevectors(VRGetEntHandRot(p, xHand));
	bi::makevectors (
	    (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand)));
	// vector g = xHandPos + v_forward * lg_x + v_right * lg_y + v_up * lg_z;
	v3 = (xHandPos + (G->v_forward * lg.x)) + (G->v_right * lg.y);
	g_ = v3 + (G->v_up * lg.z);
	// vector t = xHandPos + v_forward * lt_x + v_right * lt_y + v_up * lt_z;
	v3 = (xHandPos + (G->v_forward * lt.x)) + (G->v_right * lt.y);
	t = v3 + (G->v_up * lt.z);
	// holdpoint (his VR notes vrtesthall_2026-12-03_01-12-04 and 01-14-05: a bayonet gun carried by its pump, a two-hand
	// hotspot, struck as a plain melee hit): a striking attachment's line runs to its own tip, past the muzzle (the in-hand
	// line's VR_Attach_TipOf: its tip's offset ahead of the muzzle), not to the muzzle. Held near the muzzle (the pump) the
	// muzzle is at the hand and the blow had no blade ahead of it; held anywhere else it struck short of the bayonet.
	{
		const float attk = qc::VR_Attach_Hand (p, xHand);
		if (qc::VR_Attach_Strikes (attk) != 0.0f && qbi::vlen (t - g_) > 0.0f)
		{
			const glm::vec3 d = bi::attachinfo (qc::VR_Attach_HandModel (p, xHand), attk, 2.0f);
			if (d.x > 0.0f)
				t = t + qbi::normalize (t - g_) * d.x;
		}
	}
	// float len = vlen(t - g);
	len = qbi::vlen (t - g_);
	// if(len < 2 || len > 120)
	if ((len < 2.0f) || (len > 120.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_mline_back = VR_Melee_NearBackOf(xThing);
	G->vr_mline_back = qc::VR_Melee_NearBackOf (xThing);
	// vector e1 = g - (t - g) * vr_mline_back;
	e1 = g_ - ((t - g_) * G->vr_mline_back);
	// vector ax = t - e1;
	ax = t - e1;
	// float l2 = ax * ax;
	l2 = qdot (ax, ax);
	// vr_mline_hs = min(1, max(0, ((xHandPos - e1) * ax) / l2));
	G->vr_mline_hs = qbi::min_ (1.0f, qbi::max_ (0.0f, qdot (xHandPos - e1, ax) / l2));
	// vr_mline_grip = e1 + ax * vr_mline_hs;
	G->vr_mline_grip = e1 + (ax * G->vr_mline_hs);
	// vr_mline_tip = (vr_mline_hs <= 0.5);
	G->vr_mline_tip = G->vr_mline_hs <= 0.5f;
	// propbayonet (his VR note vrtutorial_2026-11-30_16-54-49): a gun with a bayonet or dagger on it, held anywhere, strikes
	// with its blade's end (its far end: a thrust there a stab that stays in, VR_Embed_Blow), however near that end the hand
	// holds it; its butt is its near end (a pommel's blow). Other weapons: the end further from the hand, as before.
	if (G->vr_mline_tip == 0.0f && qc::VR_Attach_Strikes (qc::VR_Attach_Hand (p, xHand)) != 0.0f)
		G->vr_mline_tip = G->TRUE_;
	// wpnstate2 (his VR note vrtesthall_2026-12-02_17-36-33, a sword held by its blade): a pointed blade held nearer its
	// point strikes with the end that leads the blow, by the weapon's geometry: thrust along it point first, its point
	// (a stab that stays in, VR_Embed_Blow); swung any other way, its pommel (a hilt blow), as before.
	if (G->vr_mline_tip == 0.0f && xThing == G->TRUE_ && qc::VR_Melee_ThrustsPointFirst (p, xHand, t - e1) != 0.0f)
		G->vr_mline_tip = G->TRUE_;
	// (Held at its very point or past it, that end is the hand itself: the parts' places, measured from the hand to the
	// striking end (VR_Melee_FreeLayout), were divided by 0 and the weapon struck nothing.)
	constexpr float hsMost = 0.999f;
	if (G->vr_mline_tip != 0.0f && G->vr_mline_hs > hsMost)
	{
		G->vr_mline_hs = hsMost;
		G->vr_mline_grip = e1 + (ax * hsMost);
	}
	// if(vr_mline_tip)
	if (G->vr_mline_tip != 0.0f)
	{
		// vr_mline_far = t;
		G->vr_mline_far = t;
		// vr_mline_near = e1;
		G->vr_mline_near = e1;
		// else
		// vr_mline_far = e1;
	}
	else
	{
		G->vr_mline_far = e1;
		// vr_mline_near = t;
		G->vr_mline_near = t;
		// vr_mline_gw = VR_MELEE_FREE_GRIP * VRMetersToUnits() / sqrt(l2);
	}
	F (OFS_RETURN) = qc::VRMetersToUnits ();
	t1 = G->VR_MELEE_FREE_GRIP_ * F (OFS_RETURN);
	G->vr_mline_gw = t1 / qbi::sqrt (l2);
	// vr_mline_free = TRUE;
	G->vr_mline_free = G->TRUE_;
	// return TRUE;
	return G->TRUE_;
}

// vr_melee_params.qc:826
void VR_Melee_BendLine (Ent p, float xHand, float xThing, glm::vec3 xLine)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_BendLine);
	float kind, ternary, len, t4, t15;
	glm::vec3 curved, oldF, oldR, oldU, a, y, pn;
	// float kind = xThing == VR_MTHING_SWORD ? VR_ADMelee_Kind(VRGetEntWeaponFlags(p, xHand)) : 0;
	if (xThing == G->TRUE_)
	{
		t4 = qc::VR_ADMelee_Kind (
		    (E (p)->weaponflags * (xHand != G->cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == G->cVR_OffHand)));
		ternary = t4;
	}
	else
	{
		ternary = 0.0f;
	}
	kind = ternary;
	// if(vr_mline_slot >= 0 && (vr_mline_shape_z & 5)) // (a curve or a blade start of its own: admeleebend adds them)
	if ((G->vr_mline_slot >= 0.0f) && (float)((int)G->vr_mline_shape.z & (int)5.0f))
	{
		// kind = -1 - vr_mline_slot;
		kind = -1.0f - G->vr_mline_slot;
		// else if(kind <= 0)
	}
	else
	{
		if (kind <= 0.0f)
		{
			// return;
			return;
		}
		// vector curved = admeleebend(kind, 0.5);
		curved = bi::admeleebend (kind, 0.5f);
		// if(curved_z == 0)
		if (curved.z == 0.0f)
		{
			// return;
			return;
		}
		// vector oldF = v_forward, oldR = v_right, oldU = v_up;
	}
	oldF = G->v_forward;
	oldR = G->v_right;
	oldU = G->v_up;
	// makevectors(VRGetEntHandRot(p, xHand));
	bi::makevectors (
	    (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand)));
	// float len = vlen(xLine);
	len = qbi::vlen (xLine);
	// vector a = xLine * (1 / max(0.001, len));
	t15 = 1.0f / qbi::max_ (0.00100000005f, len);
	a = xLine * t15;
	// vector y = v_right * -1;
	y = G->v_right * -1.0f;
	// y = normalize(y - a * (y * a));
	y = qbi::normalize (y - (a * qdot (y, a)));
	// vr_mline_bend = kind;
	G->vr_mline_bend = kind;
	// vr_mline_bend_y = y * len;
	G->vr_mline_bend_y = y * len;
	// pn_x = y_y * a_z - y_z * a_y; // (y x a: the model's +y crossed with the line, admelee::bend's normal)
	pn.x = (y.y * a.z) - (y.z * a.y);
	// pn_y = y_z * a_x - y_x * a_z;
	pn.y = (y.z * a.x) - (y.x * a.z);
	// pn_z = y_x * a_y - y_y * a_x;
	pn.z = (y.x * a.y) - (y.y * a.x);
	// vr_mline_bend_p = normalize(pn) * len;
	G->vr_mline_bend_p = qbi::normalize (pn) * len;
	// v_forward = oldF;
	G->v_forward = oldF;
	// v_right = oldR;
	G->v_right = oldR;
	// v_up = oldU;
	G->v_up = oldU;
	// };
}

// vr_melee_params.qc:865
glm::vec3 VR_Melee_ModelY (Ent p, float xHand, glm::vec3 xLine)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ModelY);
	glm::vec3 oldF, oldR, oldU, a, y;
	// vector oldF = v_forward, oldR = v_right, oldU = v_up;
	oldF = G->v_forward;
	oldR = G->v_right;
	oldU = G->v_up;
	// makevectors(VRGetEntHandRot(p, xHand));
	bi::makevectors (
	    (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand)));
	// vector a = normalize(xLine);
	a = qbi::normalize (xLine);
	// vector y = v_right * -1;
	y = G->v_right * -1.0f;
	// y = normalize(y - a * (y * a));
	y = qbi::normalize (y - (a * qdot (y, a)));
	// v_forward = oldF;
	G->v_forward = oldF;
	// v_right = oldR;
	G->v_right = oldR;
	// v_up = oldU;
	G->v_up = oldU;
	// return y;
	return y;
}

// vr_melee_params.qc:878
float VR_Melee_Line (Ent p, float xHand, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Line);
	float side, ternary_77558, attk, ternary_77563, ll, ternary_77565, back, t15, t16, t20, t21;
	int c;
	glm::vec3 h, hr, fwd, fa, fb, fn, oldF, oldR, oldU, handRot, ang, org, ternary, m, ternary_77545, oldF_77548,
	    oldR_77551, oldU_77554, bb, a, v9, v12, v15, v18;
	// vector h = VRGetEntHandPos(p, xHand);
	h = (E (p)->handpos * float (xHand != G->cVR_OffHand)) + (E (p)->offhandpos * float (xHand == G->cVR_OffHand));
	// vr_mline_grip = h;
	G->vr_mline_grip = h;
	// vr_mline_free = FALSE;
	G->vr_mline_free = G->cVR_OffHand;
	// vr_mline_bend = 0;
	G->vr_mline_bend = 0.0f;
	// VR_Melee_ShapeOf(p, xHand, xThing);
	qc::VR_Melee_ShapeOf (p, xHand, xThing);
	// if(xThing == VR_MTHING_NONE)
	if (xThing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(xThing == VR_MTHING_FIST)
	if (xThing == G->cVR_OffHand)
	{
		// vector hr = VRGetEntHandRot(p, xHand);
		hr = (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand));
		// vector fwd = VRForwardOf(hr);
		fwd = qc::VRForwardOf (hr);
		// fa_x = cvar_hget(cvarh_vr_melee_fist_from_x);
		fa.x = qbi::cvar_hget (G->cvarh_vr_melee_fist_from_x);
		// fa_y = cvar_hget(cvarh_vr_melee_fist_from_y);
		fa.y = qbi::cvar_hget (G->cvarh_vr_melee_fist_from_y);
		// fa_z = cvar_hget(cvarh_vr_melee_fist_from_z);
		fa.z = qbi::cvar_hget (G->cvarh_vr_melee_fist_from_z);
		// fb_x = cvar_hget(cvarh_vr_melee_fist_to_x);
		fb.x = qbi::cvar_hget (G->cvarh_vr_melee_fist_to_x);
		// fb_y = cvar_hget(cvarh_vr_melee_fist_to_y);
		fb.y = qbi::cvar_hget (G->cvarh_vr_melee_fist_to_y);
		// fb_z = cvar_hget(cvarh_vr_melee_fist_to_z);
		fb.z = qbi::cvar_hget (G->cvarh_vr_melee_fist_to_z);
		// if(xHand == cVR_OffHand && cvar_hget(cvarh_vr_melee_fist_mirror))
		if (xHand == G->cVR_OffHand && qbi::cvar_hget (G->cvarh_vr_melee_fist_mirror))
		{
			// fa_y = -fa_y;
			fa.y = 0.0f - fa.y;
			// fb_y = -fb_y;
			fb.y = 0.0f - fb.y;
		}
		// vector fn = fa - (fb - fa) * 0.25;
		fn = fa - ((fb - fa) * 0.25f);
		// vr_mline_grip = h + fwd * fa_x;
		G->vr_mline_grip = h + (fwd * fa.x);
		// vr_mline_far = h + fwd * fb_x;
		G->vr_mline_far = h + (fwd * fb.x);
		// vr_mline_near = h + fwd * fn_x;
		G->vr_mline_near = h + (fwd * fn.x);
		// if(fa_y || fa_z || fb_y || fb_z)
		if (((fa.y || fa.z) || fb.y) || fb.z)
		{
			// vector oldF = v_forward, oldR = v_right, oldU = v_up;
			oldF = G->v_forward;
			oldR = G->v_right;
			oldU = G->v_up;
			// makevectors(hr);
			bi::makevectors (hr);
			// vr_mline_grip = vr_mline_grip + v_right * fa_y + v_up * fa_z;
			G->vr_mline_grip = (G->vr_mline_grip + (G->v_right * fa.y)) + (G->v_up * fa.z);
			// vr_mline_far = vr_mline_far + v_right * fb_y + v_up * fb_z;
			G->vr_mline_far = (G->vr_mline_far + (G->v_right * fb.y)) + (G->v_up * fb.z);
			// vr_mline_near = vr_mline_near + v_right * fn_y + v_up * fn_z;
			G->vr_mline_near = (G->vr_mline_near + (G->v_right * fn.y)) + (G->v_up * fn.z);
			// v_forward = oldF;
			G->v_forward = oldF;
			// v_right = oldR;
			G->v_right = oldR;
			// v_up = oldU;
			G->v_up = oldU;
		}
		// return TRUE;
		return G->TRUE_;
	}
	// if(xThing == VR_MTHING_CLUB)
	if (xThing == G->AID_LAVA_NAILS_ || carriedBlade (p, xHand, xThing))
	{
		// entity c = VR_Melee_ClubOf(p, xHand);
		c = qc::VR_Melee_ClubOf (p, xHand).ofs ();
		// if(c == world)
		if (c == G->world.ofs ())
		{
			// return FALSE;
			return 0.0f;
		}
		// vector handRot = VRGetEntHandRot(p, xHand);
		handRot = (E (p)->handrot * float (xHand != G->cVR_OffHand)) +
		          (E (p)->offhandrot * float (xHand == G->cVR_OffHand));
		// vector ang = carryangles(c, handRot, FALSE);
		ang = bi::carryangles (Ent (c), handRot, G->cVR_OffHand);
		// makevectors(handRot);
		bi::makevectors (handRot);
		// vector org = h + v_forward * c.carry_offset_x + v_right * c.carry_offset_y + v_up * c.carry_offset_z;
		v9 = h + (G->v_forward * E (c)->carry_offset.x);
		v9 = v9 + (G->v_right * E (c)->carry_offset.y);
		org = v9 + (G->v_up * E (c)->carry_offset.z);
		// vr_mline_far = org + modelpoint(c, ang, vr_mclub_tip);
		G->vr_mline_far = org + bi::modelpoint (Ent (c), ang, G->vr_mclub_tip);
		// vr_mline_near = vr_mclub_butt != '0 0 0' ? org + modelpoint(c, ang, vr_mclub_butt) : h - (vr_mline_far - h) * 0.25;
		if (qvne (G->vr_mclub_butt, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary = org + bi::modelpoint (Ent (c), ang, G->vr_mclub_butt);
		}
		else
		{
			ternary = h - ((G->vr_mline_far - h) * 0.25f);
		}
		G->vr_mline_near = ternary;
		// return TRUE;
		return G->TRUE_;
	}
	// if(VRIsHandCarryingByForegrip(p, xHand) && VR_Melee_FreeLine(p, xHand, xThing, h))
	t16 = E (p)->weaponflags2 * (xHand == G->cVR_OffHand);
	t21 = (((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) != 0.0f) *
	      (!(!(float)((int)((E (p)->weaponflags * (xHand != G->cVR_OffHand)) + t16) & (int)G->VR_ATT_DAGGER_)));
	if (t21 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Melee_FreeLine (p, xHand, xThing, h);
	}
	if (t21 && F (OFS_RETURN))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// vector m = xHand == cVR_OffHand ? p.offmuzzlepos : p.muzzlepos;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77545 = E (p)->offmuzzlepos;
	}
	else
	{
		ternary_77545 = E (p)->muzzlepos;
	}
	m = ternary_77545;
	// if(m == '0 0 0' || vlen(m - h) > 80 || vlen(m - h) < 2)
	t15 = qveq (m, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (t15))
	{
		t16 = qbi::vlen (m - h) > 80.0f;
	}
	if ((t15 || t16) || qbi::vlen (m - h) < 2.0f)
	{
		// m = h + VRForwardOf(VRGetEntHandRot(p, xHand)) * 8;
		v12 = qc::VRForwardOf ((E (p)->handrot * float (xHand != G->cVR_OffHand)) +
		                       (E (p)->offhandrot * float (xHand == G->cVR_OffHand))) *
		      8.0f;
		m = h + v12;
	}
	// if(vr_mline_org != '0 0 0' || vr_mline_tipofs != '0 0 0')
	if (qvne (G->vr_mline_org, glm::vec3 (0.0f, 0.0f, 0.0f)) || qvne (G->vr_mline_tipofs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vector oldF = v_forward, oldR = v_right, oldU = v_up;
		oldF_77548 = G->v_forward;
		oldR_77551 = G->v_right;
		oldU_77554 = G->v_up;
		// makevectors(VRGetEntHandRot(p, xHand));
		bi::makevectors (
		    (E (p)->handrot * float (xHand != G->cVR_OffHand)) + (E (p)->offhandrot * float (xHand == G->cVR_OffHand)));
		// float side = xHand == cVR_OffHand ? -1 : 1;
		if (xHand == G->cVR_OffHand)
		{
			ternary_77558 = -1.0f;
		}
		else
		{
			ternary_77558 = 1.0f;
		}
		side = ternary_77558;
		// vr_mline_grip = h + v_forward * vr_mline_org_x + v_right * (vr_mline_org_y * side) + v_up * vr_mline_org_z;
		v15 = (h + (G->v_forward * G->vr_mline_org.x)) + (G->v_right * (G->vr_mline_org.y * side));
		G->vr_mline_grip = v15 + (G->v_up * G->vr_mline_org.z);
		// m = m + v_forward * vr_mline_tipofs_x + v_right * (vr_mline_tipofs_y * side) + v_up * vr_mline_tipofs_z;
		v15 = (m + (G->v_forward * G->vr_mline_tipofs.x)) + (G->v_right * (G->vr_mline_tipofs.y * side));
		m = v15 + (G->v_up * G->vr_mline_tipofs.z);
		// v_forward = oldF;
		G->v_forward = oldF_77548;
		// v_right = oldR;
		G->v_right = oldR_77551;
		// v_up = oldU;
		G->v_up = oldU_77554;
		// if(vlen(m - vr_mline_grip) < 2)
		t20 = qbi::vlen (m - G->vr_mline_grip) < 2.0f;
		if (QI (t20))
		{
			// m = vr_mline_grip + VRForwardOf(VRGetEntHandRot(p, xHand)) * 8;
			v18 = qc::VRForwardOf ((E (p)->handrot * float (xHand != G->cVR_OffHand)) +
			                       (E (p)->offhandrot * float (xHand == G->cVR_OffHand))) *
			      8.0f;
			m = G->vr_mline_grip + v18;
		}
		// float attk = VR_Attach_Hand(p, xHand);
	}
	attk = qc::VR_Attach_Hand (p, xHand);
	// if(VR_Attach_Strikes(attk))
	t21 = qc::VR_Attach_Strikes (attk) != 0.0f;
	if (QI (t21))
	{
		// vr_mline_grip = h;
		G->vr_mline_grip = h;
		// m = VR_Attach_TipOf(p, xHand);
		m = qc::VR_Attach_TipOf (p, xHand);
		// vector bb = VR_Attach_HandPoint(p, xHand, attk, attk == VR_ATT_DAGGER ? 3 : 1);
		if (attk == G->VR_ATT_DAGGER_)
		{
			ternary_77563 = 3.0f;
		}
		else
		{
			ternary_77563 = 1.0f;
		}
		bb = qc::VR_Attach_HandPoint (p, xHand, attk, ternary_77563);
		// float ll = vlen(m - h);
		ll = qbi::vlen (m - h);
		// vr_mline_from_x = ll > 1 ? min(0.95, max(0.05, ((bb - h) * (m - h)) / (ll * ll))) : -1;
		if (ll > 1.0f)
		{
			t21 = qbi::min_ (0.949999988f, qbi::max_ (0.0500000007f, qdot (bb - h, m - h) / (ll * ll)));
			ternary_77565 = t21;
		}
		else
		{
			ternary_77565 = -1.0f;
		}
		G->vr_mline_from.x = ternary_77565;
		// vr_mline_bend = 0;
		G->vr_mline_bend = 0.0f;
	}
	// vector a = m - vr_mline_grip;
	a = m - G->vr_mline_grip;
	// vr_mline_far = m;
	G->vr_mline_far = m;
	// VR_Melee_BendLine(p, xHand, xThing, a);
	qc::VR_Melee_BendLine (p, xHand, xThing, a);
	// float back = VR_Melee_NearBackOf(xThing);
	back = qc::VR_Melee_NearBackOf (xThing);
	// if(xThing == VR_MTHING_GUN && VRIsHandCarryingByForegrip(p, xHand))
	if (xThing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ &&
	    (((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) != 0.0f) *
	        (!(!(float)((int)((E (p)->weaponflags * (xHand != G->cVR_OffHand)) +
	                          (E (p)->weaponflags2 * (xHand == G->cVR_OffHand))) &
	                    (int)G->VR_ATT_DAGGER_))))
	{
		// back = 0.8; // held by its pump: the stock is well behind the hand
		back = 0.800000012f;
	}
	// vr_mline_near = vr_mline_grip - a * back;
	G->vr_mline_near = G->vr_mline_grip - (a * back);
	// return TRUE;
	return G->TRUE_;
}

// vr_melee_params.qc:1002
void VR_Melee_Layout (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Layout);
	// vr_mpt_n = 0;
	G->vr_mpt_n = 0.0f;
	// if(xThing == VR_MTHING_FIST)
	if (xThing == G->cVR_OffHand)
	{
		// VR_MPT(0, 0, VR_MPT_FIST, "the fist");
		G->vr_mpt_f[0] = 0.0f;
		G->vr_mpt_fh[0] = 0.0f;
		G->vr_mpt_kind[0] = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		G->vr_mpt_name[0] = qstr::the_fist.id ();
		G->vr_mpt_n = 1.0f;
		// VR_MPT(1, 1, VR_MPT_FIST, "the knuckles");
		G->vr_mpt_f[1] = 1.0f;
		G->vr_mpt_fh[1] = 1.0f;
		G->vr_mpt_kind[1] = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		G->vr_mpt_name[1] = qstr::the_knuckles.id ();
		G->vr_mpt_n = 2.0f;
		// };
		return;
	}
	// else if(xThing == VR_MTHING_SWORD)
	if (xThing == G->TRUE_)
	{
		// VR_MPT(0, -1, VR_MPT_NEAR, "the pommel");
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = G->VR_ATT_DAGGER_;
		G->vr_mpt_name[0] = qstr::the_pommel.id ();
		G->vr_mpt_n = 1.0f;
		// VR_MPT(1, 0, VR_MPT_GRIP, "the hilt");
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = G->TRUE_;
		G->vr_mpt_name[1] = qstr::the_hilt.id ();
		G->vr_mpt_n = 2.0f;
		// VR_MPT(2, 0.12, VR_MPT_GRIP, "the guard");
		G->vr_mpt_f[2] = 0.119999997f;
		G->vr_mpt_fh[2] = 0.119999997f;
		G->vr_mpt_kind[2] = G->TRUE_;
		G->vr_mpt_name[2] = qstr::the_guard.id ();
		G->vr_mpt_n = 3.0f;
		// VR_MPT(3, VR_BLADE_FROM_SWORD, VR_MPT_EDGE, "the blade's root");
		G->vr_mpt_f[3] = G->VR_BLADE_FROM_SWORD_;
		G->vr_mpt_fh[3] = G->VR_BLADE_FROM_SWORD_;
		G->vr_mpt_kind[3] = G->cVR_OffHand;
		G->vr_mpt_name[3] = qstr::the_blade_s_root.id ();
		G->vr_mpt_n = 4.0f;
		// VR_MPT(4, 0.42, VR_MPT_EDGE, "mid-blade");
		G->vr_mpt_f[4] = 0.419999987f;
		G->vr_mpt_fh[4] = 0.419999987f;
		G->vr_mpt_kind[4] = G->cVR_OffHand;
		G->vr_mpt_name[4] = qstr::mid_blade.id ();
		G->vr_mpt_n = 5.0f;
		// VR_MPT(5, 0.57, VR_MPT_EDGE, "mid-blade");
		G->vr_mpt_f[5] = 0.569999993f;
		G->vr_mpt_fh[5] = 0.569999993f;
		G->vr_mpt_kind[5] = G->cVR_OffHand;
		G->vr_mpt_name[5] = qstr::mid_blade.id ();
		G->vr_mpt_n = 6.0f;
		// VR_MPT(6, 0.72, VR_MPT_EDGE, "the blade");
		G->vr_mpt_f[6] = 0.720000029f;
		G->vr_mpt_fh[6] = 0.720000029f;
		G->vr_mpt_kind[6] = G->cVR_OffHand;
		G->vr_mpt_name[6] = qstr::the_blade.id ();
		G->vr_mpt_n = 7.0f;
		// VR_MPT(7, 0.86, VR_MPT_EDGE, "the blade");
		G->vr_mpt_f[7] = 0.860000014f;
		G->vr_mpt_fh[7] = 0.860000014f;
		G->vr_mpt_kind[7] = G->cVR_OffHand;
		G->vr_mpt_name[7] = qstr::the_blade.id ();
		G->vr_mpt_n = 8.0f;
		// VR_MPT(8, 1, VR_MPT_EDGE, "the tip");
		G->vr_mpt_f[8] = 1.0f;
		G->vr_mpt_fh[8] = 1.0f;
		G->vr_mpt_kind[8] = G->cVR_OffHand;
		G->vr_mpt_name[8] = qstr::the_tip.id ();
		G->vr_mpt_n = 9.0f;
		// };
		return;
	}
	// else if(xThing == VR_MTHING_AXE)
	if (xThing == G->VR_ATT_DAGGER_)
	{
		// VR_MPT(0, -1, VR_MPT_NEAR, "the handle's end");
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = G->VR_ATT_DAGGER_;
		G->vr_mpt_name[0] = qstr::the_handle_s_end.id ();
		G->vr_mpt_n = 1.0f;
		// VR_MPT(1, 0, VR_MPT_GRIP, "the handle");
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = G->TRUE_;
		G->vr_mpt_name[1] = qstr::the_handle.id ();
		G->vr_mpt_n = 2.0f;
		// VR_MPT(2, 0.45, VR_MPT_GRIP, "the handle");
		G->vr_mpt_f[2] = 0.449999988f;
		G->vr_mpt_fh[2] = 0.449999988f;
		G->vr_mpt_kind[2] = G->TRUE_;
		G->vr_mpt_name[2] = qstr::the_handle.id ();
		G->vr_mpt_n = 3.0f;
		// VR_MPT(3, VR_BLADE_FROM_AXE, VR_MPT_EDGE, "the head");
		G->vr_mpt_f[3] = G->VR_BLADE_FROM_AXE_;
		G->vr_mpt_fh[3] = G->VR_BLADE_FROM_AXE_;
		G->vr_mpt_kind[3] = G->cVR_OffHand;
		G->vr_mpt_name[3] = qstr::the_head.id ();
		G->vr_mpt_n = 4.0f;
		// VR_MPT(4, 1, VR_MPT_EDGE, "the head");
		G->vr_mpt_f[4] = 1.0f;
		G->vr_mpt_fh[4] = 1.0f;
		G->vr_mpt_kind[4] = G->cVR_OffHand;
		G->vr_mpt_name[4] = qstr::the_head.id ();
		G->vr_mpt_n = 5.0f;
		// };
		return;
	}
	// else if(xThing == VR_MTHING_CLUB)
	if (xThing == G->AID_LAVA_NAILS_)
	{
		// VR_MPT(0, -1, VR_MPT_NEAR, "the club's end");
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = G->VR_ATT_DAGGER_;
		G->vr_mpt_name[0] = qstr::the_club_s_end.id ();
		G->vr_mpt_n = 1.0f;
		// VR_MPT(1, 0, VR_MPT_GRIP, "the handle");
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = G->TRUE_;
		G->vr_mpt_name[1] = qstr::the_handle.id ();
		G->vr_mpt_n = 2.0f;
		// VR_MPT(2, VR_BLADE_FROM_CLUB, VR_MPT_EDGE, "the head");
		G->vr_mpt_f[2] = G->VR_BLADE_FROM_CLUB_;
		G->vr_mpt_fh[2] = G->VR_BLADE_FROM_CLUB_;
		G->vr_mpt_kind[2] = G->cVR_OffHand;
		G->vr_mpt_name[2] = qstr::the_head.id ();
		G->vr_mpt_n = 3.0f;
		// VR_MPT(3, 0.55, VR_MPT_EDGE, "the head");
		G->vr_mpt_f[3] = 0.550000012f;
		G->vr_mpt_fh[3] = 0.550000012f;
		G->vr_mpt_kind[3] = G->cVR_OffHand;
		G->vr_mpt_name[3] = qstr::the_head.id ();
		G->vr_mpt_n = 4.0f;
		// VR_MPT(4, 0.8, VR_MPT_EDGE, "the head");
		G->vr_mpt_f[4] = 0.800000012f;
		G->vr_mpt_fh[4] = 0.800000012f;
		G->vr_mpt_kind[4] = G->cVR_OffHand;
		G->vr_mpt_name[4] = qstr::the_head.id ();
		G->vr_mpt_n = 5.0f;
		// VR_MPT(5, 1, VR_MPT_EDGE, "the head's top");
		G->vr_mpt_f[5] = 1.0f;
		G->vr_mpt_fh[5] = 1.0f;
		G->vr_mpt_kind[5] = G->cVR_OffHand;
		G->vr_mpt_name[5] = qstr::the_head_s_top.id ();
		G->vr_mpt_n = 6.0f;
		// };
		return;
	}
	// else if(xThing == VR_MTHING_SAW)
	if (xThing == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// VR_MPT(0, -1, VR_MPT_NEAR, "the rear handle");
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = G->VR_ATT_DAGGER_;
		G->vr_mpt_name[0] = qstr::the_rear_handle.id ();
		G->vr_mpt_n = 1.0f;
		// VR_MPT(1, 0, VR_MPT_GRIP, "the grip");
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = G->TRUE_;
		G->vr_mpt_name[1] = qstr::the_grip.id ();
		G->vr_mpt_n = 2.0f;
		// VR_MPT(2, 0.3, VR_MPT_GRIP, "the engine");
		G->vr_mpt_f[2] = 0.300000012f;
		G->vr_mpt_fh[2] = 0.300000012f;
		G->vr_mpt_kind[2] = G->TRUE_;
		G->vr_mpt_name[2] = qstr::the_engine.id ();
		G->vr_mpt_n = 3.0f;
		// VR_MPT(3, VR_BLADE_FROM_SAW, VR_MPT_EDGE, "the bar's root");
		G->vr_mpt_f[3] = G->VR_BLADE_FROM_SAW_;
		G->vr_mpt_fh[3] = G->VR_BLADE_FROM_SAW_;
		G->vr_mpt_kind[3] = G->cVR_OffHand;
		G->vr_mpt_name[3] = qstr::the_bar_s_root.id ();
		G->vr_mpt_n = 4.0f;
		// VR_MPT(4, 0.78, VR_MPT_EDGE, "the bar");
		G->vr_mpt_f[4] = 0.779999971f;
		G->vr_mpt_fh[4] = 0.779999971f;
		G->vr_mpt_kind[4] = G->cVR_OffHand;
		G->vr_mpt_name[4] = qstr::the_bar.id ();
		G->vr_mpt_n = 5.0f;
		// VR_MPT(5, 1, VR_MPT_EDGE, "the bar's tip");
		G->vr_mpt_f[5] = 1.0f;
		G->vr_mpt_fh[5] = 1.0f;
		G->vr_mpt_kind[5] = G->cVR_OffHand;
		G->vr_mpt_name[5] = qstr::the_bar_s_tip.id ();
		G->vr_mpt_n = 6.0f;
		// };
		return;
	}
	// else if(xThing == VR_MTHING_CROWBAR)
	if (xThing == G->AID_PLASMA_)
	{
		// VR_MPT(0, -1, VR_MPT_NEAR, "the chisel end");
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = G->VR_ATT_DAGGER_;
		G->vr_mpt_name[0] = qstr::the_chisel_end.id ();
		G->vr_mpt_n = 1.0f;
		// VR_MPT(1, 0, VR_MPT_GRIP, "the grip");
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = G->TRUE_;
		G->vr_mpt_name[1] = qstr::the_grip.id ();
		G->vr_mpt_n = 2.0f;
		// VR_MPT(2, VR_BLADE_FROM_CROWBAR, VR_MPT_EDGE, "the bar");
		G->vr_mpt_f[2] = G->VR_CARRY_GRIP_WINDOW_;
		G->vr_mpt_fh[2] = G->VR_CARRY_GRIP_WINDOW_;
		G->vr_mpt_kind[2] = G->cVR_OffHand;
		G->vr_mpt_name[2] = qstr::the_bar.id ();
		G->vr_mpt_n = 3.0f;
		// VR_MPT(3, 0.38, VR_MPT_EDGE, "the bar");
		G->vr_mpt_f[3] = 0.379999995f;
		G->vr_mpt_fh[3] = 0.379999995f;
		G->vr_mpt_kind[3] = G->cVR_OffHand;
		G->vr_mpt_name[3] = qstr::the_bar.id ();
		G->vr_mpt_n = 4.0f;
		// VR_MPT(4, 0.56, VR_MPT_EDGE, "the bar");
		G->vr_mpt_f[4] = 0.560000002f;
		G->vr_mpt_fh[4] = 0.560000002f;
		G->vr_mpt_kind[4] = G->cVR_OffHand;
		G->vr_mpt_name[4] = qstr::the_bar.id ();
		G->vr_mpt_n = 5.0f;
		// VR_MPT(5, 0.73, VR_MPT_EDGE, "the bar");
		G->vr_mpt_f[5] = 0.730000019f;
		G->vr_mpt_fh[5] = 0.730000019f;
		G->vr_mpt_kind[5] = G->cVR_OffHand;
		G->vr_mpt_name[5] = qstr::the_bar.id ();
		G->vr_mpt_n = 6.0f;
		// VR_MPT(6, VR_CROWBAR_HOOK_F, VR_MPT_EDGE, "the hook");
		G->vr_mpt_f[6] = G->VR_CROWBAR_HOOK_F_;
		G->vr_mpt_fh[6] = G->VR_CROWBAR_HOOK_F_;
		G->vr_mpt_kind[6] = G->cVR_OffHand;
		G->vr_mpt_name[6] = qstr::the_hook.id ();
		G->vr_mpt_n = 7.0f;
		// VR_MPT(7, 1, VR_MPT_EDGE, "the hook");
		G->vr_mpt_f[7] = 1.0f;
		G->vr_mpt_fh[7] = 1.0f;
		G->vr_mpt_kind[7] = G->cVR_OffHand;
		G->vr_mpt_name[7] = qstr::the_hook.id ();
		G->vr_mpt_n = 8.0f;
		// };
		return;
	}
	// else if(xThing == VR_MTHING_GUN)
	if (xThing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_MPT(0, -1, VR_MPT_NEAR, "the butt");
		G->vr_mpt_f[0] = -1.0f;
		G->vr_mpt_fh[0] = -1.0f;
		G->vr_mpt_kind[0] = G->VR_ATT_DAGGER_;
		G->vr_mpt_name[0] = qstr::the_butt.id ();
		G->vr_mpt_n = 1.0f;
		// VR_MPT(1, 0, VR_MPT_GRIP, "the grip");
		G->vr_mpt_f[1] = 0.0f;
		G->vr_mpt_fh[1] = 0.0f;
		G->vr_mpt_kind[1] = G->TRUE_;
		G->vr_mpt_name[1] = qstr::the_grip.id ();
		G->vr_mpt_n = 2.0f;
		// VR_MPT(2, VR_BLADE_FROM_GUN, VR_MPT_EDGE, "the barrel");
		G->vr_mpt_f[2] = G->cVR_Forcegrab_AfterFoe;
		G->vr_mpt_fh[2] = G->cVR_Forcegrab_AfterFoe;
		G->vr_mpt_kind[2] = G->cVR_OffHand;
		G->vr_mpt_name[2] = qstr::the_barrel.id ();
		G->vr_mpt_n = 3.0f;
		// VR_MPT(3, 1, VR_MPT_EDGE, "the muzzle");
		G->vr_mpt_f[3] = 1.0f;
		G->vr_mpt_fh[3] = 1.0f;
		G->vr_mpt_kind[3] = G->cVR_OffHand;
		G->vr_mpt_name[3] = qstr::the_muzzle.id ();
		G->vr_mpt_n = 4.0f;
	}
	// };
}

// vr_melee_params.qc:1080
float VR_Blade_KindFrom (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blade_KindFrom);
	// if(xThing == VR_MTHING_SWORD)
	if (xThing == G->TRUE_)
	{
		// return VR_BLADE_FROM_SWORD;
		return G->VR_BLADE_FROM_SWORD_;
	}
	// if(xThing == VR_MTHING_AXE)
	if (xThing == G->VR_ATT_DAGGER_)
	{
		// return VR_BLADE_FROM_AXE;
		return G->VR_BLADE_FROM_AXE_;
	}
	// if(xThing == VR_MTHING_CLUB)
	if (xThing == G->AID_LAVA_NAILS_)
	{
		// return VR_BLADE_FROM_CLUB;
		return G->VR_BLADE_FROM_CLUB_;
	}
	// if(xThing == VR_MTHING_SAW)
	if (xThing == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return VR_BLADE_FROM_SAW;
		return G->VR_BLADE_FROM_SAW_;
	}
	// if(xThing == VR_MTHING_CROWBAR)
	if (xThing == G->AID_PLASMA_)
	{
		// return VR_BLADE_FROM_CROWBAR;
		return G->VR_CARRY_GRIP_WINDOW_;
	}
	// if(xThing == VR_MTHING_GUN)
	if (xThing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return VR_BLADE_FROM_GUN;
		return G->cVR_Forcegrab_AfterFoe;
	}
	// return 1; // a fist: its knuckles
	return 1.0f;
}

// vr_melee_params.qc:1113
float VR_Blade_From (float xThing, float xOwnFrom)
{
	const FnFrame frame (fnum::VR_Blade_From);
	// if(xOwnFrom > 0 && xOwnFrom < 1)
	if ((xOwnFrom > 0.0f) && (xOwnFrom < 1.0f))
	{
		// return xOwnFrom;
		return xOwnFrom;
	}
	// return VR_Blade_KindFrom(xThing);
	return qc::VR_Blade_KindFrom (xThing);
}

// vr_melee_params.qc:1123
float VR_Blade_Along (glm::vec3 xGrip, glm::vec3 xFar, glm::vec3 xAt)
{
	const FnFrame frame (fnum::VR_Blade_Along);
	float l2, ternary;
	glm::vec3 line;
	// vector line = xFar - xGrip;
	line = xFar - xGrip;
	// float l2 = line * line;
	l2 = qdot (line, line);
	// return l2 > 0.0001 ? ((xAt - xGrip) * line) / l2 : 0;
	if (l2 > 9.99999975e-05f)
	{
		ternary = qdot (xAt - xGrip, line) / l2;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_melee_params.qc:1131
float VR_Blade_OnEdge (float xThing, float xOwnFrom, float xF, float xSlack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blade_OnEdge);
	float t1 = F (79107); // (read before written on a path: the VM's slot)
	float t0;
	// return xF >= VR_Blade_From(xThing, xOwnFrom) && xF <= 1 + xSlack;
	t0 = xF >= qc::VR_Blade_From (xThing, xOwnFrom);
	if (QI (t0))
	{
		t1 = xF <= (1.0f + xSlack);
	}
	return t0 && t1;
}

// vr_melee_params.qc:1140
glm::vec3 VR_Blade_EdgePoint (float xThing, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blade_EdgePoint);
	float from, ternary;
	// float from = VR_Blade_From(xThing, vr_mline_free ? -1 : vr_mline_from_x);
	if (G->vr_mline_free != 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = G->vr_mline_from.x;
	}
	from = qc::VR_Blade_From (xThing, ternary);
	// vr_blade_f = min(1, max(from, VR_Blade_Along(vr_mline_grip, vr_mline_far, xAt)));
	G->vr_blade_f = qbi::min_ (1.0f, qbi::max_ (from, qc::VR_Blade_Along (G->vr_mline_grip, G->vr_mline_far, xAt)));
	// return VR_Melee_At(vr_blade_f);
	return qc::VR_Melee_At (G->vr_blade_f);
}

// vr_melee_params.qc:1150
Str VR_Melee_PartAt (float xThing, float xFh, float xOwnFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_PartAt);
	float from;
	int ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509,
	    ternary_77510, ternary_77511, ternary_77512, ternary_77513, ternary_77514, ternary_77515, ternary_77516;
	bool t0;
	// vr_mpart_blunt = FALSE;
	G->vr_mpart_blunt = G->cVR_OffHand;
	// float from = VR_Blade_From(xThing, xOwnFrom);
	from = qc::VR_Blade_From (xThing, xOwnFrom);
	// if(xThing == VR_MTHING_SWORD)
	if (xThing == G->TRUE_)
	{
		// vr_mpart_blunt = (xFh < from);
		G->vr_mpart_blunt = xFh < from;
		// return xFh < -0.15 ? "the pommel" : (xFh < min(0.06, from) ? "the hilt" : (xFh < from ? "the guard" : (xFh > 0.93 ? "the tip" : "the blade")));
		if (xFh < -0.150000006f)
		{
			ternary = qstr::the_pommel.id ();
			return Str (ternary);
		}
		t0 = xFh < qbi::min_ (0.0599999987f, from);
		if (t0)
		{
			ternary_77504 = qstr::the_hilt.id ();
		}
		else
		{
			if (xFh < from)
			{
				ternary_77505 = qstr::the_guard.id ();
			}
			else
			{
				if (xFh > 0.930000007f)
				{
					ternary_77506 = qstr::the_tip.id ();
				}
				else
				{
					ternary_77506 = qstr::the_blade.id ();
				}
				ternary_77505 = ternary_77506;
			}
			ternary_77504 = ternary_77505;
		}
		ternary = ternary_77504;
		return Str (ternary);
	}
	// if(xThing == VR_MTHING_AXE)
	if (xThing == G->VR_ATT_DAGGER_)
	{
		// vr_mpart_blunt = (xFh < from);
		G->vr_mpart_blunt = xFh < from;
		// return xFh < -0.12 ? "the handle's end" : (xFh < from ? "the handle" : "the head");
		if (xFh < -0.119999997f)
		{
			ternary_77507 = qstr::the_handle_s_end.id ();
			return Str (ternary_77507);
		}
		if (xFh < from)
		{
			ternary_77508 = qstr::the_handle.id ();
		}
		else
		{
			ternary_77508 = qstr::the_head.id ();
		}
		ternary_77507 = ternary_77508;
		return Str (ternary_77507);
	}
	// if(xThing == VR_MTHING_SAW)
	if (xThing == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// vr_mpart_blunt = (xFh < from);
		G->vr_mpart_blunt = xFh < from;
		// return xFh < -0.05 ? "the rear handle" : (xFh < from ? "the engine" : (xFh > 0.93 ? "the bar's tip" : "the bar"));
		if (xFh < -0.0500000007f)
		{
			ternary_77509 = qstr::the_rear_handle.id ();
			return Str (ternary_77509);
		}
		if (xFh < from)
		{
			ternary_77510 = qstr::the_engine.id ();
		}
		else
		{
			if (xFh > 0.930000007f)
			{
				ternary_77511 = qstr::the_bar_s_tip.id ();
			}
			else
			{
				ternary_77511 = qstr::the_bar.id ();
			}
			ternary_77510 = ternary_77511;
		}
		ternary_77509 = ternary_77510;
		return Str (ternary_77509);
	}
	// if(xThing == VR_MTHING_CROWBAR)
	if (xThing == G->AID_PLASMA_)
	{
		// vr_mpart_blunt = (xFh < -0.6);
		G->vr_mpart_blunt = xFh < -0.600000024f;
		// return xFh < -0.6 ? "the chisel end" : (xFh < VR_CROWBAR_HOOK_F ? "the bar" : "the hook");
		if (xFh < -0.600000024f)
		{
			ternary_77512 = qstr::the_chisel_end.id ();
			return Str (ternary_77512);
		}
		if (xFh < G->VR_CROWBAR_HOOK_F_)
		{
			ternary_77513 = qstr::the_bar.id ();
		}
		else
		{
			ternary_77513 = qstr::the_hook.id ();
		}
		ternary_77512 = ternary_77513;
		return Str (ternary_77512);
	}
	// vr_mpart_blunt = (xFh < -0.1);
	G->vr_mpart_blunt = xFh < -0.100000001f;
	// return xFh < -0.1 ? "the butt" : (xFh < 0.1 ? "the grip" : (xFh < 0.9 ? "the barrel" : "the muzzle"));
	if (xFh < -0.100000001f)
	{
		ternary_77514 = qstr::the_butt.id ();
		return Str (ternary_77514);
	}
	if (xFh < 0.100000001f)
	{
		ternary_77515 = qstr::the_grip.id ();
	}
	else
	{
		if (xFh < 0.899999976f)
		{
			ternary_77516 = qstr::the_barrel.id ();
		}
		else
		{
			ternary_77516 = qstr::the_muzzle.id ();
		}
		ternary_77515 = ternary_77516;
	}
	ternary_77514 = ternary_77515;
	return Str (ternary_77514);
}

// vr_melee_params.qc:1184
Ent VR_Corpse_StrikeAlong (Ent p, float xThing, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_StrikeAlong);
	float fh, t0;
	int c, part, ternary_77531;
	glm::vec3 lead, grip, h, t, e1, ternary, ternary_77523, ax;
	// vr_cstrike_blunt = FALSE;
	G->vr_cstrike_blunt = G->cVR_OffHand;
	// vector lead = xDir * 4;
	lead = xDir * 4.0f;
	// vector grip = vr_mline_grip;
	grip = G->vr_mline_grip;
	// entity c = world;
	c = G->world.ofs ();
	// traceline(grip, vr_mline_far + lead, MOVE_HITGIBS | MOVE_HITMODEL_MELEE, p);
	bi::traceline (grip, G->vr_mline_far + lead, 2816.0f, p);
	// if(trace_ent.vr_corpse == 2 || trace_ent.vr_corpse_dying)
	if ((E (G->trace_ent)->vr_corpse == 2.0f) || E (G->trace_ent)->vr_corpse_dying)
	{
		// c = trace_ent;
		c = G->trace_ent.ofs ();
		// else
		// traceline(grip, vr_mline_near + lead, MOVE_HITGIBS | MOVE_HITMODEL_MELEE, p);
	}
	else
	{
		bi::traceline (grip, G->vr_mline_near + lead, 2816.0f, p);
		// if(trace_ent.vr_corpse == 2 || trace_ent.vr_corpse_dying)
		if ((E (G->trace_ent)->vr_corpse == 2.0f) || E (G->trace_ent)->vr_corpse_dying)
		{
			// c = trace_ent;
			c = G->trace_ent.ofs ();
		}
		// if(c == world)
	}
	if (c == G->world.ofs ())
	{
		// return world;
		return G->world;
	}
	// vr_cstrike_at = trace_endpos;
	G->vr_cstrike_at = G->trace_endpos;
	// if(xThing == VR_MTHING_SWORD || xThing == VR_MTHING_AXE)
	if ((xThing == G->TRUE_) || (xThing == G->VR_ATT_DAGGER_))
	{
		// vector h = grip;
		h = grip;
		// vector t = vr_mline_far;
		t = G->vr_mline_far;
		// if(vr_mline_free)
		if (G->vr_mline_free != 0.0f)
		{
			// vector e1 = vr_mline_tip ? vr_mline_near : vr_mline_far; // its near end (the pommel)
			if (G->vr_mline_tip != 0.0f)
			{
				ternary = G->vr_mline_near;
			}
			else
			{
				ternary = G->vr_mline_far;
			}
			e1 = ternary;
			// t = vr_mline_tip ? vr_mline_far : vr_mline_near;
			if (G->vr_mline_tip != 0.0f)
			{
				ternary_77523 = G->vr_mline_far;
			}
			else
			{
				ternary_77523 = G->vr_mline_near;
			}
			t = ternary_77523;
			// h = (e1 + t * vr_mline_back) * (1 / (1 + vr_mline_back)); // (e1 = h - (t - h) * back)
			h = (e1 + (t * G->vr_mline_back)) * (1.0f / (1.0f + G->vr_mline_back));
		}
		// vector ax = t - h;
		ax = t - h;
		// float fh = ((vr_cstrike_at - h) * ax) / max(0.001, ax * ax);
		t0 = qdot (G->vr_cstrike_at - h, ax);
		fh = t0 / qbi::max_ (0.00100000005f, qdot (ax, ax));
		// vr_cstrike_fh = fh;
		G->vr_cstrike_fh = fh;
		// string part = VR_Melee_PartAt(xThing, fh, vr_mline_from_x);
		part = qc::VR_Melee_PartAt (xThing, fh, G->vr_mline_from.x).id ();
		// vr_cstrike_blunt = vr_mpart_blunt;
		G->vr_cstrike_blunt = G->vr_mpart_blunt;
		// if(cvar_hget(cvarh_developer) >= 2)
		t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
		if (QI (t0))
		{
			// vr_cstrike_blunt ? ", blunt" : ""));
			if (G->vr_cstrike_blunt != 0.0f)
			{
				ternary_77531 = qstr::blunt.id ();
			}
			else
			{
				ternary_77531 = qstr::empty.id ();
			}
			bi::dprint (bi::sprintf (qstr::corpse_strike_s_with_s_2f, E (c)->classname.bits (), part, fh, ternary_77531));
		}
		// return c;
	}
	return Ent (c);
}

// vr_melee_params.qc:1233
Ent VR_Corpse_StrikeLine (Ent p, float xHand, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_StrikeLine);
	float thing, t0;
	// float thing = VR_Melee_Thing(p, xHand);
	thing = qc::VR_Melee_Thing (p, xHand);
	// if(!VR_Melee_Line(p, xHand, thing))
	t0 = qc::VR_Melee_Line (p, xHand, thing);
	if (!QI (t0))
	{
		// vr_cstrike_blunt = FALSE;
		G->vr_cstrike_blunt = G->cVR_OffHand;
		// return world;
		return G->world;
	}
	// return VR_Corpse_StrikeAlong(p, thing, xDir);
	return qc::VR_Corpse_StrikeAlong (p, thing, xDir);
}

// vr_melee_params.qc:1248
void VR_Melee_FreeLayout (float xThing, float xHs, float xTip, float xGw, float xBack, float xOwnFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_FreeLayout);
	float i, sh, fh, ternary, ternary_77509, t0;
	// for(i = 0; i < 9; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 9.0f))
			break;
		// float sh = i / 8;
		sh = i / 8.0f;
		// float fh = sh * (1 + xBack) - xBack;
		fh = (sh * (1.0f + xBack)) - xBack;
		// vr_mpt_f[i] = (sh - xHs) / ((xTip ? 1 : 0) - xHs);
		t0 = sh - xHs;
		if (xTip != 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		qc::ArraySet_vr_mpt_f (i, t0 / (ternary - xHs));
		// vr_mpt_fh[i] = fh;
		qc::ArraySet_vr_mpt_fh (i, fh);
		// vr_mpt_name[i] = VR_Melee_PartAt(xThing, fh, xOwnFrom);
		qc::ArraySet_vr_mpt_name (i, QI (qc::VR_Melee_PartAt (xThing, fh, xOwnFrom).bits ()));
		// if(fabs(sh - xHs) <= xGw)
		t0 = qbi::fabs (sh - xHs) <= xGw;
		if (QI (t0))
		{
			// vr_mpt_kind[i] = VR_MPT_GRIP;
			qc::ArraySet_vr_mpt_kind (i, G->TRUE_);
			// else
			// vr_mpt_kind[i] = vr_mpart_blunt ? VR_MPT_BLUNT : VR_MPT_EDGE;
		}
		else
		{
			if (G->vr_mpart_blunt != 0.0f)
			{
				ternary_77509 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			else
			{
				ternary_77509 = G->cVR_OffHand;
			}
			qc::ArraySet_vr_mpt_kind (i, ternary_77509);
			// }
		}
		i = i + 1.0f;
	}
	// vr_mpt_n = 9;
	G->vr_mpt_n = 9.0f;
	// };
}

// vr_melee_params.qc:1273
void VR_Melee_LayoutFrom (float xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_LayoutFrom);
	float i, f0, f, ternary, i0, m, kind, k, s, t0, t1;
	int nm, tipNm, ternary_77511;
	// if(xFrom <= 0 || xFrom >= 1)
	if ((xFrom <= 0.0f) || (xFrom >= 1.0f))
	{
		// return;
		return;
	}
	// float f0 = -1;
	f0 = -1.0f;
	// for(i = 0; i < vr_mpt_n && f0 < 0; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((i < G->vr_mpt_n) && (f0 < 0.0f)))
			break;
		// if(VR_Melee_Strikes(vr_mpt_kind[i]) && vr_mpt_f[i] > 0 && vr_mpt_f[i] < 1)
		t0 = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)) > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)) < 1.0f;
		}
		if (t0 && t1)
		{
			// f0 = vr_mpt_f[i];
			f0 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN));
		}
		// }
		i = i + 1.0f;
	}
	// if(f0 <= 0)
	if (f0 <= 0.0f)
	{
		// return;
		return;
	}
	// for(i = 0; i < vr_mpt_n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_mpt_n))
			break;
		// float f = vr_mpt_f[i];
		f = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN));
		// if(f > 0 && f < 1)
		if ((f > 0.0f) && (f < 1.0f))
		{
			// vr_mpt_f[i] = f >= f0 ? xFrom + (f - f0) * (1 - xFrom) / (1 - f0) : f * xFrom / f0;
			if (f >= f0)
			{
				t0 = (f - f0) * (1.0f - xFrom);
				ternary = xFrom + (t0 / (1.0f - f0));
			}
			else
			{
				ternary = (f * xFrom) / f0;
			}
			qc::ArraySet_vr_mpt_f (i, ternary);
		}
		// }
		i = i + 1.0f;
	}
	// float i0 = -1;
	i0 = -1.0f;
	// for(i = 0; i < vr_mpt_n && i0 < 0; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		t1 = i0 < 0.0f;
		if (!((i < G->vr_mpt_n) && t1))
			break;
		// if(VR_Melee_Strikes(vr_mpt_kind[i]) && vr_mpt_f[i] > 0)
		t0 = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)) > 0.0f;
		}
		if (t0 && t1)
		{
			// i0 = i;
			i0 = i;
		}
		// }
		i = i + 1.0f;
	}
	// float m = 9 - i0; // (vr_mpt_f[9])
	m = 9.0f - i0;
	// if(i0 < 0 || m <= vr_mpt_n - i0)
	t0 = i0 < 0.0f;
	if (!QI (t0))
	{
		t1 = m <= (G->vr_mpt_n - i0);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float kind = vr_mpt_kind[i0];
	kind = (qc::ArrayGet_vr_mpt_kind (i0), F (OFS_RETURN));
	// string nm = vr_mpt_name[i0];
	nm = (qc::ArrayGet_vr_mpt_name (i0), I (OFS_RETURN));
	// string tipNm = vr_mpt_name[vr_mpt_n - 1];
	tipNm = (qc::ArrayGet_vr_mpt_name (G->vr_mpt_n - 1.0f), I (OFS_RETURN));
	// for(i = 0; i < m; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < m))
			break;
		// float k = i0 + i;
		k = i0 + i;
		// float s = i / (m - 1);
		s = i / (m - 1.0f);
		// vr_mpt_f[k] = xFrom + (1 - xFrom) * s;
		qc::ArraySet_vr_mpt_f (k, xFrom + ((1.0f - xFrom) * s));
		// vr_mpt_fh[k] = f0 + (1 - f0) * s; // (its part's name and bluntness as the kind's own points there)
		qc::ArraySet_vr_mpt_fh (k, f0 + ((1.0f - f0) * s));
		// vr_mpt_kind[k] = kind;
		qc::ArraySet_vr_mpt_kind (k, kind);
		// vr_mpt_name[k] = i == m - 1 ? tipNm : nm;
		if (i == (m - 1.0f))
		{
			ternary_77511 = tipNm;
		}
		else
		{
			ternary_77511 = nm;
		}
		qc::ArraySet_vr_mpt_name (k, ternary_77511);
		// }
		i = i + 1.0f;
	}
	// vr_mpt_n = 9;
	G->vr_mpt_n = 9.0f;
	// };
}

// vr_melee_params.qc:1339
void VR_Melee_PoleLayout (float xHead, float xFree)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_PoleLayout);
	float t1 = F (79107); // (read before written on a path: the VM's slot)
	float i, t0;
	int ternary;
	// if(xFree)
	if (xFree != 0.0f)
	{
		// for(i = 0; i < vr_mpt_n; ++i)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->vr_mpt_n))
				break;
			// if(vr_mpt_kind[i] != VR_MPT_GRIP && vr_mpt_f[i] < xHead)
			qc::ArrayGet_vr_mpt_kind (i);
			t0 = F (OFS_RETURN) != G->TRUE_;
			if (QI (t0))
			{
				t1 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)) < xHead;
			}
			if (t0 && t1)
			{
				// vr_mpt_kind[i] = VR_MPT_BLUNT;
				qc::ArraySet_vr_mpt_kind (i, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// vr_mpt_name[i] = vr_mpt_f[i] < 0 ? "the butt" : "the shaft";
				t0 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)) < 0.0f;
				if (QI (t0))
				{
					ternary = qstr::the_butt.id ();
				}
				else
				{
					ternary = qstr::the_shaft.id ();
				}
				qc::ArraySet_vr_mpt_name (i, ternary);
			}
			// }
			i = i + 1.0f;
		}
		// return;
		return;
	}
	// VR_MPT(0, -1, VR_MPT_NEAR, "the butt");
	G->vr_mpt_f[0] = -1.0f;
	G->vr_mpt_fh[0] = -1.0f;
	G->vr_mpt_kind[0] = G->VR_ATT_DAGGER_;
	G->vr_mpt_name[0] = qstr::the_butt.id ();
	G->vr_mpt_n = 1.0f;
	// VR_MPT(1, 0, VR_MPT_GRIP, "the grip");
	G->vr_mpt_f[1] = 0.0f;
	G->vr_mpt_fh[1] = 0.0f;
	G->vr_mpt_kind[1] = G->TRUE_;
	G->vr_mpt_name[1] = qstr::the_grip.id ();
	G->vr_mpt_n = 2.0f;
	// VR_MPT(2, (xHead * 0.3), VR_MPT_BLUNT, "the shaft");
	G->vr_mpt_f[2] = xHead * 0.300000012f;
	G->vr_mpt_fh[2] = xHead * 0.300000012f;
	G->vr_mpt_kind[2] = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	G->vr_mpt_name[2] = qstr::the_shaft.id ();
	G->vr_mpt_n = 3.0f;
	// VR_MPT(3, (xHead * 0.6), VR_MPT_BLUNT, "the shaft");
	G->vr_mpt_f[3] = xHead * 0.600000024f;
	G->vr_mpt_fh[3] = xHead * 0.600000024f;
	G->vr_mpt_kind[3] = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	G->vr_mpt_name[3] = qstr::the_shaft.id ();
	G->vr_mpt_n = 4.0f;
	// VR_MPT(4, (xHead * 0.85), VR_MPT_BLUNT, "the shaft");
	G->vr_mpt_f[4] = xHead * 0.850000024f;
	G->vr_mpt_fh[4] = xHead * 0.850000024f;
	G->vr_mpt_kind[4] = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	G->vr_mpt_name[4] = qstr::the_shaft.id ();
	G->vr_mpt_n = 5.0f;
	// VR_MPT(5, xHead, VR_MPT_EDGE, "the head");
	G->vr_mpt_f[5] = xHead;
	G->vr_mpt_fh[5] = xHead;
	G->vr_mpt_kind[5] = G->cVR_OffHand;
	G->vr_mpt_name[5] = qstr::the_head.id ();
	G->vr_mpt_n = 6.0f;
	// VR_MPT(6, (xHead + (1 - xHead) * 0.4), VR_MPT_EDGE, "the head");
	G->vr_mpt_f[6] = xHead + ((1.0f - xHead) * 0.400000006f);
	G->vr_mpt_fh[6] = xHead + ((1.0f - xHead) * 0.400000006f);
	G->vr_mpt_kind[6] = G->cVR_OffHand;
	G->vr_mpt_name[6] = qstr::the_head.id ();
	G->vr_mpt_n = 7.0f;
	// VR_MPT(7, (xHead + (1 - xHead) * 0.75), VR_MPT_EDGE, "the head");
	G->vr_mpt_f[7] = xHead + ((1.0f - xHead) * 0.75f);
	G->vr_mpt_fh[7] = xHead + ((1.0f - xHead) * 0.75f);
	G->vr_mpt_kind[7] = G->cVR_OffHand;
	G->vr_mpt_name[7] = qstr::the_head.id ();
	G->vr_mpt_n = 8.0f;
	// VR_MPT(8, 1, VR_MPT_EDGE, "the tip");
	G->vr_mpt_f[8] = 1.0f;
	G->vr_mpt_fh[8] = 1.0f;
	G->vr_mpt_kind[8] = G->cVR_OffHand;
	G->vr_mpt_name[8] = qstr::the_tip.id ();
	G->vr_mpt_n = 9.0f;
	// };
}

// vr_melee_params.qc:1366
void VR_Melee_LayoutOf (Ent b)
{
	const FnFrame frame (fnum::VR_Melee_LayoutOf);
	// if(b.mh_free)
	if (E (b)->mh_free != 0.0f)
	{
		// VR_Melee_FreeLayout(b.mh_thing, b.mh_free_hs, b.mh_free_tip, b.mh_free_gw, b.mh_free_back, b.mh_bfrom);
		qc::VR_Melee_FreeLayout (E (b)->mh_thing,
		                         E (b)->mh_free_hs,
		                         E (b)->mh_free_tip,
		                         E (b)->mh_free_gw,
		                         E (b)->mh_free_back,
		                         E (b)->mh_bfrom);
		// else
		// VR_Melee_Layout(b.mh_thing);
	}
	else
	{
		qc::VR_Melee_Layout (E (b)->mh_thing);
		// VR_Melee_LayoutFrom(b.mh_bfrom);
		qc::VR_Melee_LayoutFrom (E (b)->mh_bfrom);
		// if(b.mh_pole > 0 && b.mh_pole < 1)
	}
	if (E (b)->mh_pole > 0.0f && E (b)->mh_pole < 1.0f)
	{
		// VR_Melee_PoleLayout(b.mh_pole, b.mh_free);
		qc::VR_Melee_PoleLayout (E (b)->mh_pole, E (b)->mh_free);
	}
	// };
}

// vr_melee_params.qc:1385
glm::vec3 VR_Melee_At (float xF)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_At);
	glm::vec3 at, k;
	// if(xF < 0 && !vr_mline_free)
	if ((xF < 0.0f) && (!G->vr_mline_free))
	{
		// return vr_mline_near;
		return G->vr_mline_near;
	}
	// vector at = vr_mline_grip + (vr_mline_far - vr_mline_grip) * xF;
	at = G->vr_mline_grip + ((G->vr_mline_far - G->vr_mline_grip) * xF);
	// if(vr_mline_bend && xF > 0)
	if (G->vr_mline_bend && (xF > 0.0f))
	{
		// vector k = admeleebend(vr_mline_bend, xF); // (a curved blade: on its spine; below 0 its weapon's own curve)
		k = bi::admeleebend (G->vr_mline_bend, xF);
		// at = at + vr_mline_bend_p * k_x + vr_mline_bend_y * k_y;
		at = (at + (G->vr_mline_bend_p * k.x)) + (G->vr_mline_bend_y * k.y);
	}
	// return at;
	return at;
}

// vr_melee_params.qc:1406
glm::vec3 VR_Blow_ToPlaySpace (Ent self, glm::vec3 xVec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blow_ToPlaySpace);
	float a;
	glm::vec3 r;
	// if(self.vryaw != vr_ps_yaw || !vr_ps_set)
	if ((self->vryaw != G->vr_ps_yaw) || (!G->vr_ps_set))
	{
		// float a = -self.vryaw * (3.14159265 / 180);
		a = (0.0f - self->vryaw) * 0.0174532924f;
		// vr_ps_cos = cos(a);
		G->vr_ps_cos = qbi::cos (a);
		// vr_ps_sin = sin(a);
		G->vr_ps_sin = qbi::sin (a);
		// vr_ps_yaw = self.vryaw;
		G->vr_ps_yaw = self->vryaw;
		// vr_ps_set = TRUE;
		G->vr_ps_set = G->TRUE_;
	}
	// r_x = xVec_x * vr_ps_cos - xVec_y * vr_ps_sin;
	r.x = (xVec.x * G->vr_ps_cos) - (xVec.y * G->vr_ps_sin);
	// r_y = xVec_x * vr_ps_sin + xVec_y * vr_ps_cos;
	r.y = (xVec.x * G->vr_ps_sin) + (xVec.y * G->vr_ps_cos);
	// r_z = xVec_z;
	r.z = xVec.z;
	// return r;
	return r;
}

// vr_melee_params.qc:1424
glm::vec3 VR_Blow_ToWorld (Ent self, glm::vec3 xVec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blow_ToWorld);
	glm::vec3 r;
	// VR_Blow_ToPlaySpace('0 0 0'); // (the turn's cosine and sine for this yaw)
	qc::VR_Blow_ToPlaySpace (self, glm::vec3 (0.0f, 0.0f, 0.0f));
	// r_x = xVec_x * vr_ps_cos + xVec_y * vr_ps_sin;
	r.x = (xVec.x * G->vr_ps_cos) + (xVec.y * G->vr_ps_sin);
	// r_y = -xVec_x * vr_ps_sin + xVec_y * vr_ps_cos;
	r.y = ((0.0f - xVec.x) * G->vr_ps_sin) + (xVec.y * G->vr_ps_cos);
	// r_z = xVec_z;
	r.z = xVec.z;
	// return r;
	return r;
}

// vr_melee_params.qc:1435
glm::vec3 VR_Blow_Facing (Ent self)
{
	const FnFrame frame (fnum::VR_Blow_Facing);
	// return VRForwardOf('0 1 0' * (self.v_viewangle_y - self.vryaw));
	return qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * (self->v_viewangle.y - self->vryaw));
}

// vr_melee_params.qc:1441
glm::vec3 VR_Melee_Palm (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Palm);
	glm::vec3 oldForward, oldRight, oldUp, palm, ternary;
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	// makevectors(VRGetHandRot(xHand));
	bi::makevectors (
	    (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand)));
	// vector palm = xHand == cVR_OffHand ? v_right : v_right * -1;
	if (xHand == G->cVR_OffHand)
	{
		ternary = G->v_right;
	}
	else
	{
		ternary = G->v_right * -1.0f;
	}
	palm = ternary;
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// return palm;
	return palm;
}

// vr_melee_params.qc:1457
float VR_Melee_HoldsTorch (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HoldsTorch);
	float ternary;
	// return VR_Hand_Kind(p, xHand) == VR_HOLD_FLASHLIGHT; // (the hand slot: VR_Hand_Derive, from .vrbits0's *_BUSY)
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (p)->vr_hold_kind_main;
	}
	return ternary == G->AID_PLASMA_;
}

// vr_melee_params.qc:1463
float VR_Melee_ClosedFist (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ClosedFist);
	float t10;
	// return VRIsEntHandGrabbingBit(self, xHand) || VR_Melee_HoldsTorch(self, xHand);
	t10 = ((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) +
	      ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
	if (!(t10 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Melee_HoldsTorch (self, xHand);
	}
	return t10 || F (OFS_RETURN);
}

// vr_melee_params.qc:1471
float VR_Melee_BodyCarries (Ent self, float xHand, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_BodyCarries);
	// if(xThing == VR_MTHING_FIST)
	if (xThing == G->cVR_OffHand)
	{
		// return VR_Melee_ClosedFist(xHand);
		return qc::VR_Melee_ClosedFist (self, xHand);
	}
	// return xThing != VR_MTHING_GUN && xThing != VR_MTHING_NONE;
	return (xThing != G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && (xThing != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
}

// vr_melee_params.qc:1482
float VR_Melee_OpenHand (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_OpenHand);
	float t7 = F (77508); // (read before written on a path: the VM's slot)
	float ternary, t3, t13;
	// if(!VRIsHandEmpty(self, xHand) || VR_Melee_ClosedFist(xHand))
	if (!qc::VRIsHandEmpty (self, xHand) || qc::VR_Melee_ClosedFist (self, xHand))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VRGet2HAiming(self) && !VRIsHandWeaponless(self, VRGetOtherHand(xHand)))
	t3 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
	if (t3 != 0.0f)
	{
		t7 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		t7 = !(((self->weapon * (t7 != G->cVR_OffHand)) + (self->weapon2 * (t7 == G->cVR_OffHand))) == 0.0f);
	}
	if (t3 && t7)
	{
		// return FALSE; // steadying the other's weapon
		return 0.0f;
	}
	// return !VRHasBit(self.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_CLIMBING : QVR_VRBITS0_OFFHAND_CLIMBING) &&
	if (xHand == G->TRUE_)
	{
		ternary = G->SPAWNFLAG_SF_SILENT_WAKEUP_;
	}
	else
	{
		ternary = G->FL_FORCEGRABBABLE_;
	}
	t13 = !(!(float)((int)self->vrbits0 & (int)ternary));
	t3 = !t13;
	if (QI (t3))
	{
		// !VR_FoeGrab_HandHolds(self, xHand);
		t13 = !qc::VR_FoeGrab_HandHolds (self, xHand);
	}
	return t3 && t13;
}

// vr_melee_params.qc:1498
glm::vec3 VR_Melee_ArmOut (float xHand, Ent b, glm::vec3 xFwd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_ArmOut);
	float side;
	glm::vec3 right;
	// vector right = '0 0 0';
	right = glm::vec3 (0.0f, 0.0f, 0.0f);
	// right_x = xFwd_y;
	right.x = xFwd.y;
	// right_y = -xFwd_x;
	right.y = 0.0f - xFwd.x;
	// float side = VR_SHOULDER_SIDE;
	side = G->VR_CARRY_GRIP_WINDOW_;
	// if(xHand == cVR_OffHand) // (the left controller, left-handed too)
	if (xHand == G->cVR_OffHand)
	{
		// side = -side;
		side = 0.0f - side;
	}
	// return normalize(b.mh_rgrip - (right * side - '0 0 1' * VR_SHOULDER_DOWN));
	return qbi::normalize (E (b)->mh_rgrip - ((right * side) - glm::vec3 (0.0f, 0.0f, 0.280000001f)));
}

// vr_melee_params.qc:1515
float VR_Melee_HandUnderwater (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_HandUnderwater);
	float c, t0;
	// float c = pointcontents(b.mh_grip);
	c = bi::pointcontents (E (b)->mh_grip);
	// return c == CONTENT_WATER || c == CONTENT_SLIME || c == CONTENT_LAVA;
	t0 = (c == G->CONTENT_WATER_) || (c == G->CONTENT_SLIME_);
	return t0 || (c == G->CONTENT_LAVA_);
}

// vr_melee_params.qc:1525
float VR_Melee_Slaps (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Slaps);
	float sp, across, outward, t0, t5;
	glm::vec3 v, fwd, right;
	// if(!cvar_hget(cvarh_vr_melee_slap) || b.mh_pushing || !VR_Melee_OpenHand(xHand) || VR_Melee_HandUnderwater(b))
	t0 = !qbi::cvar_hget (G->cvarh_vr_melee_slap);
	t5 = E (b)->mh_pushing;
	if (((t0 || t5) || !qc::VR_Melee_OpenHand (self, xHand)) || qc::VR_Melee_HandUnderwater (b))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector v = b.mh_vgrip;
	v = E (b)->mh_vgrip;
	// float sp = vlen(v);
	sp = qbi::vlen (v);
	// if(sp <= 0)
	if (sp <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector fwd = VR_Blow_Facing();
	fwd = qc::VR_Blow_Facing (self);
	// vector right = '0 0 0';
	right = glm::vec3 (0.0f, 0.0f, 0.0f);
	// right_x = fwd_y;
	right.x = fwd.y;
	// right_y = -fwd_x;
	right.y = 0.0f - fwd.x;
	// float across = fabs(v * right) / sp;
	across = qbi::fabs (qdot (v, right)) / sp;
	// float outward = (v * VR_Melee_ArmOut(xHand, b, fwd)) / sp;
	t0 = qdot (v, qc::VR_Melee_ArmOut (xHand, b, fwd));
	outward = t0 / sp;
	// if(cvar_hget(cvarh_developer) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
	if (QI (t0))
	{
		// dprint(sprintf("melee debug: hand %g open, %.1f m/s, across %.2f out %.2f\n", xHand, sp, across, outward));
		bi::dprint (bi::sprintf (qstr::melee_debug_hand_g_open_1f, xHand, sp, across, outward));
	}
	// return across >= VR_SLAP_ACROSS && outward < VR_SLAP_RADIAL;
	return (across >= G->cVR_Forcegrab_AfterFoe) && (outward < G->VR_SLAP_RADIAL_);
}

// vr_melee_params.qc:1551
void VR_Melee_Event (Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Event);
	// dprint("melee event: ");
	// dprint(xWhat);
	// dprint("\n");
	game::dprint (qstr::melee_event, xWhat, qstr::nl);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_mpt_f ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_mpt_f (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_mpt_fh ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_mpt_fh (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_mpt_name ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_mpt_name (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_mpt_kind ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_mpt_kind (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_mpt_kind ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_mpt_kind (F (OFS_PARM0));
}
void ArrayGet_vr_mpt_f ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_mpt_f (F (OFS_PARM0));
}
void ArrayGet_vr_mpt_name ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_mpt_name (F (OFS_PARM0));
}
void ArrayGet_mh_hfar ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_mh_hfar (F (OFS_PARM0));
}
void ArrayGet_mh_hgrip ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_mh_hgrip (F (OFS_PARM0));
}
void ArrayGet_mh_hwrist ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_mh_hwrist (F (OFS_PARM0));
}
void ArrayGet_mh_hdt ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_mh_hdt (F (OFS_PARM0));
}
void ArrayGet_vr_mpt_fh ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_mpt_fh (F (OFS_PARM0));
}
void ArrayGet_mh_pp ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_mh_pp (F (OFS_PARM0));
}
void ArrayGet_mh_cp ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_mh_cp (F (OFS_PARM0));
}
void ArrayGet_bat_t ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_bat_t (F (OFS_PARM0));
}
void ArrayGet_bat_a ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_bat_a (F (OFS_PARM0));
}
void ArrayGet_bat_b ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_bat_b (F (OFS_PARM0));
}
void ArrayGet_bat_va ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_bat_va (F (OFS_PARM0));
}
void ArrayGet_bat_vb ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_bat_vb (F (OFS_PARM0));
}
void VR_Melee_HoldsWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_HoldsWeapon (F (OFS_PARM0));
}
void VR_Melee_PommelWait ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_PommelWait ();
}
void VR_Melee_Strikes ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Strikes (F (OFS_PARM0));
}
void VR_Blow ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Blow (game::self (), F (OFS_PARM0)).ofs ();
}
void VR_Melee_MinSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_MinSpeed ();
}
void VR_Weight_HeldMass ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Weight_HeldMass (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Melee_RagdollPush ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_RagdollPush (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Weight_MeleeMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Weight_MeleeMult (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Weight_Leniency ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Weight_Leniency (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Heavy_TwoHanded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Heavy_TwoHanded (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Heavy_SpeedFactor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Heavy_SpeedFactor (F (OFS_PARM0));
}
void VR_Weight_MeleeCurve ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Weight_MeleeCurve (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Melee_MinSpeedOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_MinSpeedOf (Ent (I (OFS_PARM0)));
}
void VR_Melee_Thing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Thing (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Melee_ClubOf ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Melee_ClubOf (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_Melee_HelpGrip ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Melee_HelpGrip (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Melee_NearBack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_NearBack (F (OFS_PARM0));
}
void VR_Melee_ShapeOf ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_ShapeOf (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Melee_NearBackOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_NearBackOf (F (OFS_PARM0));
}
void VR_Melee_HeadOf ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_HeadOf (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Melee_FreeLine ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_FreeLine (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), QV (OFS_PARM3));
}
void VR_Melee_BendLine ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_BendLine (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Melee_ModelY ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Melee_ModelY (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Melee_Line ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Line (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Melee_Layout ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_Layout (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Blade_KindFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blade_KindFrom (F (OFS_PARM0));
}
void VR_Blade_From ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blade_From (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Blade_Along ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blade_Along (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Blade_OnEdge ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Blade_OnEdge (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_Blade_EdgePoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Blade_EdgePoint (F (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Melee_PartAt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Melee_PartAt (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2)).id ();
}
void VR_Corpse_StrikeAlong ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Corpse_StrikeAlong (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void VR_Corpse_StrikeLine ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Corpse_StrikeLine (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void VR_Melee_FreeLayout ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_FreeLayout (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_Melee_LayoutFrom ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_LayoutFrom (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Melee_PoleLayout ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_PoleLayout (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Melee_LayoutOf ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_LayoutOf (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Melee_At ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Melee_At (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_Blow_ToPlaySpace ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Blow_ToPlaySpace (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_Blow_ToWorld ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Blow_ToWorld (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_Blow_Facing ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Blow_Facing (game::self ());
	QSETV (OFS_RETURN, r);
}
void VR_Melee_Palm ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Melee_Palm (game::self (), F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_Melee_HoldsTorch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_HoldsTorch (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Melee_ClosedFist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_ClosedFist (game::self (), F (OFS_PARM0));
}
void VR_Melee_BodyCarries ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_BodyCarries (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Melee_OpenHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_OpenHand (game::self (), F (OFS_PARM0));
}
void VR_Melee_ArmOut ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Melee_ArmOut (F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Melee_HandUnderwater ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_HandUnderwater (Ent (I (OFS_PARM0)));
}
void VR_Melee_Slaps ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Slaps (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Melee_Event ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_Event (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
