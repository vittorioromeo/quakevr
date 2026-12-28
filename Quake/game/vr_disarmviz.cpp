// vr_disarmviz.cpp -- the game code of QuakeC's vr_disarmviz.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_disarmviz.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int mh_cp = 6534;
constexpr int mh_pp = 6507;
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DV_Mark = 20438;
constexpr int VR_DV_Weapon = 20439;
constexpr int VR_DV_Hand = 20440;
constexpr int VR_DV_Player = 20441;
constexpr int VR_DV_Frame = 20442;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grab_a_tug {72176}; // "grab: a tug"
constexpr game::StrImm grab_at_once_s {72175}; // "grab: at once (%s)"
constexpr game::StrImm grab_none_a_tug_over_its {72174}; // "grab: none (a tug over its other)"
constexpr game::StrImm grab_off_vr_agrunt_disarm_yank {72173}; // "grab: off (vr_agrunt_disarm_yank)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm ragdoll {72178}; // "; ragdoll"
constexpr game::StrImm s_s {72177}; // "%s; %s"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
using game::Str;
} // namespace

namespace qc
{

// vr_disarmviz.qc:46
void VR_DV_Mark (Ent e, glm::vec3 at, float what, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Mark);
	if (G->vr_dv_on != 0.0f)
	{
		bi::debugdisarmnote (e, what, at, why);
	}
}

// vr_disarmviz.qc:55
void VR_DV_Weapon (Ent g_, Ent p, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Weapon);
	int s, ternary_77524, ternary_77525, ternary_77527;
	qc::VR_AG_WeaponLine (p);
	glm::vec3 wa = G->vr_ag_wa;
	glm::vec3 wb = G->vr_ag_wb;
	glm::vec3 hs = E (p)->vr_ag_left != 0.0f ? glm::vec3 (1.0f, 0.0f, 0.0f) : glm::vec3 (0.0f, 0.0f, 0.0f);
	float strike = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_strike);
	bi::debugdisarm (p, qk::VR_DV_W_HIT, wa, wb, strike);
	bi::debugdisarm (g_, qk::VR_DV_H_HIT, hs, hs, strike);
	float t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
	float t2 = t0 != 0.0f;
	if (!QI (t2))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block);
	}
	t0 = t0 || F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = QCPP_ENOT (E (g_)->vr_ag_tug_pl);
	}
	if (t0 && t2)
	{
		float parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
		float near_ = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_near));
		float gw = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon);
		float gh = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand);
		if (parts != 1.0f)
		{
			bi::debugdisarm (p, qk::VR_DV_W_SHOT, wa, wb, gw);
			if (near_ > 0.0f)
			{
				bi::debugdisarm (p, qk::VR_DV_W_NEAR, wa, wb, gw + near_);
			}
		}
		if (parts != 0.0f)
		{
			bi::debugdisarm (g_, qk::VR_DV_H_SHOT, hs, hs, gh);
			if (near_ > 0.0f)
			{
				bi::debugdisarm (g_, qk::VR_DV_H_NEAR, hs, hs, gh + near_);
			}
		}
	}
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_disarm) != 0.0f)
	{
		// (VR_AG_Hit's: VR_AG_BlowGap)
		float blow = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_blow);
		bi::debugdisarm (p, qk::VR_DV_GRIP_BLOW, wa, wb, blow);
		bi::debugdisarm (g_, qk::VR_DV_LIMB_BLOW, hs, hs, blow);
	}
	float rag = bi::isragdoll (g_);
	if (rag && (E (p)->vr_ag_rb > 0.0f))
	{
		bi::debugdisarm (g_, qk::VR_DV_RAG, E (p)->origin, E (p)->origin, E (p)->vr_ag_rb - 1.0f);
	}
	t0 = E (g_)->vr_ag_tug_pl.bits ();
	if (QI (t0))
	{
		t2 = E (g_)->vr_ag_prop == p;
	}
	if (t0 && t2)
	{
		float share = E (g_)->vr_ag_tug_prog;
		t0 = E (g_)->vr_ag_tug_pl.bits ();
		t2 = E (g_)->vr_ag_tug_hand;
		bi::debugdisarm (p,
		                 qk::VR_DV_TUG,
		                 (E (QI (t0))->handpos * float (t2 != 0.0f)) + (E (QI (t0))->offhandpos * float (t2 == 0.0f)),
		                 E (p)->origin,
		                 share);
		// (every number its rules read; its verdict kept a few seconds as it ends: VR_AG_TugEnd)
		s = qc::VR_AG_TugReadout (g_).id ();
	}
	else
	{
		if (!QI (qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank)))
		{
			s = qstr::grab_off_vr_agrunt_disarm_yank.id ();
		}
		else if (E (g_)->vr_ag_tug_pl)
		{
			s = qstr::grab_none_a_tug_over_its.id ();
		}
		else
		{
			if (pl)
			{
				t0 = qc::VR_AG_TugEasy (g_, pl).bits ();
				ternary_77524 = QI (t0);
			}
			else
			{
				ternary_77524 = qstr::empty.id ();
			}
			int why = ternary_77524;
			if (QI (QCPP_SNE (why, qstr::empty)))
			{
				t0 = bi::sprintf (qstr::grab_at_once_s, why).bits ();
				ternary_77525 = QI (t0);
			}
			else
			{
				ternary_77525 = qstr::grab_a_tug.id ();
			}
			s = ternary_77525;
			// (its guard: preparry, windup, recovering; vr_armedgrunt_guard.qc)
		}
	}
	int gs = qc::VR_AGG_Label (g_).id ();
	if (QI (QCPP_SNE (gs, qstr::empty)))
	{
		s = bi::sprintf (qstr::s_s, s, gs).id ();
	}
	glm::vec3 v3 = E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	if (rag != 0.0f)
	{
		t0 = bi::strcat (Str (s), qstr::ragdoll).bits ();
		ternary_77527 = QI (t0);
	}
	else
	{
		ternary_77527 = s;
	}
	bi::debugdisarmnote (p, 0.0f, v3, Str (ternary_77527));
}

// vr_disarmviz.qc:129
void VR_DV_Hand (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Hand);
	glm::vec3 v3;
	glm::vec3 hp = (E (pl)->handpos * float (h != qk::cVR_OffHand)) + (E (pl)->offhandpos * float (h == qk::cVR_OffHand));
	glm::vec3 mz = h == qk::VR_HAND_FIELD ? E (pl)->muzzlepos : E (pl)->offmuzzlepos;
	float t1 = qc::VRIsHandEmpty (pl, h);
	if (t1 || (t1 != 0.0f) || (qbi::vlen (mz - hp) > 48.0f))
	{
		mz = hp;
	}
	bi::debugdisarm (pl, qk::VR_DV_P_STRIKE, hp, mz, 0.0f);
	int was = G->self.ofs ();
	G->self = pl;
	int b = qc::VR_Blow (game::self (), h).ofs ();
	G->self = game::Ent (was);
	float n = E (b)->mh_n;
	if ((n >= 1.0f) && (qbi::fabs (G->time - E (b)->mh_time) <= 0.200000003f))
	{
		t1 = (n - 1.0f) * 3.0f;
		v3.x = F (g::mh_pp + game::arrayIndex (t1, 27));
		v3.y = F (g::mh_pp + game::arrayIndex (t1 + 1.0f, 27));
		v3.z = F (g::mh_pp + game::arrayIndex (t1 + 2.0f, 27));
		float t2 = F (g::mh_cp + game::arrayIndex ((n - 1.0f) * 3.0f, 27));
		bi::debugdisarm (pl, qk::VR_DV_P_SWEEP, QCPP_LOADV3 (b, QI (v3.x)), QCPP_LOADV3 (b, QI (t2)), 0.0f);
	}
}

// vr_disarmviz.qc:153
void VR_DV_Player (Ent v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Player);
	float t0 = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_grab);
	}
	float grab = t0 && F (OFS_RETURN);
	t0 = qbi::cvar_hget (G->cvarh_vr_player_disarm_reach) * 0.00999999978f;
	float reach = t0 * qc::VRMetersToUnits ();
	float shot = qc::VR_PD_Can (v);
	float parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
	float vh = 0.0f;
	while (frame.turn () && (vh < 2.0f))
	{
		int was = G->self.ofs ();
		// (VR_Parry_WeaponLine's helpers read self, as VR_PDG_Gap)
		G->self = v;
		float ok = qc::VR_Parry_WeaponLine (v, vh);
		G->self = game::Ent (was);
		if (ok != 0.0f)
		{
			glm::vec3 a = G->vr_parry_butt;
			glm::vec3 b = G->vr_parry_end;
			if (grab != 0.0f)
			{
				bi::debugdisarm (v, qk::VR_DV_PL_GRAB, a, b, reach);
				float i = 0.0f;
				while (frame.turn () && (i < 4.0f))
				{
					glm::vec3 hs = bi::weaponhotspot (v, vh, i);
					if (qvne (hs, glm::vec3 (0.0f, 0.0f, 0.0f)))
					{
						bi::debugdisarm (v, qk::VR_DV_PL_SPOT, hs, hs, reach);
					}
					i = i + 1.0f;
				}
			}
			if (shot && (parts != 1.0f))
			{
				bi::debugdisarm (v,
				                 qk::VR_DV_PL_SHOT_W,
				                 a,
				                 b,
				                 qk::VR_AGS_W_RADIUS + qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon));
			}
			if (shot && (parts != 0.0f))
			{
				glm::vec3 hp = (E (v)->handpos * float (vh != 0.0f)) + (E (v)->offhandpos * float (vh == 0.0f));
				bi::debugdisarm (v,
				                 qk::VR_DV_PL_SHOT_H,
				                 hp,
				                 hp,
				                 qk::VR_AGS_H_RADIUS + qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand));
			}
		}
		vh = vh + 1.0f;
	}
}

// vr_disarmviz.qc:195
void VR_DV_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Frame);
	float t0;
	G->vr_dv_on = qbi::cvar_hget (G->cvarh_vr_debug_disarm);
	if (!QI (G->vr_dv_on))
	{
		return;
	}
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	float held = 0.0f;
	int p = bi::find (G->world, fld::classname, qstr::vr_ag_weapon).ofs ();
	while (frame.turn () && p)
	{
		int g_ = E (p)->owner.ofs ();
		t0 = E (g_)->vr_ag;
		float t1 = (t0 != 0.0f) && (E (g_)->health > 0.0f);
		if (t0 && t1 && ((E (g_)->vr_ag_prop.ofs () == p) || (E (g_)->vr_ag_prop2.ofs () == p)) &&
		    QCPP_SNE (E (p)->model, qstr::empty))
		{
			qc::VR_DV_Weapon (Ent (g_), Ent (p), Ent (pl));
			held = held + 1.0f;
		}
		p = bi::find (Ent (p), fld::classname, qstr::vr_ag_weapon).ofs ();
	}
	int v = pl;
	while (frame.turn () && v)
	{
		t0 = (float)((int)E (v)->flags & (int)qk::FL_CLIENT);
		if (t0 && (t0 != 0.0f) && (E (v)->health > 0.0f) && (E (v)->deadflag == qk::DEAD_NO))
		{
			qc::VR_DV_Player (Ent (v));
		}
		v = bi::find (Ent (v), fld::classname, qstr::player).ofs ();
	}
	while (frame.turn () && held && QF (pl))
	{
		if (E (pl)->health > 0.0f)
		{
			qc::VR_DV_Hand (Ent (pl), qk::cVR_MainHand);
			qc::VR_DV_Hand (Ent (pl), qk::cVR_OffHand);
		}
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
