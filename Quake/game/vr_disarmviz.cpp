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
namespace qb
{
} // namespace qb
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
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// debugdisarmnote(e, what, at, why);
		bi::debugdisarmnote (e, what, at, why);
	}
	// };
}

// vr_disarmviz.qc:55
void VR_DV_Weapon (Ent g_, Ent p, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Weapon);
	float strike, parts, near_, gw, gh, blow, rag, share, t0, t2;
	int s, why, ternary_77524, ternary_77525, gs, ternary_77527;
	glm::vec3 wa, wb, hs, ternary, v3;
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// vector wa = vr_ag_wa;
	wa = G->vr_ag_wa;
	// vector wb = vr_ag_wb;
	wb = G->vr_ag_wb;
	// vector hs = p.vr_ag_left ? '1 0 0' : '0 0 0';
	if (E (p)->vr_ag_left != 0.0f)
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	hs = ternary;
	// float strike = cvar_hget(cvarh_vr_agrunt_vol_strike);
	strike = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_strike);
	// debugdisarm(p, VR_DV_W_HIT, wa, wb, strike);
	bi::debugdisarm (p, qk::VR_DV_W_HIT, wa, wb, strike);
	// debugdisarm(g, VR_DV_H_HIT, hs, hs, strike);
	bi::debugdisarm (g_, qk::VR_DV_H_HIT, hs, hs, strike);
	// if((cvar_hget(cvarh_vr_agrunt_shotdisarm) || cvar_hget(cvarh_vr_agrunt_shotdisarm_block)) && !g.vr_ag_tug_pl)
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
	t2 = t0 != 0.0f;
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
		// float parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
		parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
		// float near = max(0, cvar_hget(cvarh_vr_agrunt_shotdisarm_near));
		near_ = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_near));
		// float gw = cvar_hget(cvarh_vr_agrunt_vol_shot_weapon);
		gw = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon);
		// float gh = cvar_hget(cvarh_vr_agrunt_vol_shot_hand);
		gh = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand);
		// if(parts != 1)
		if (parts != 1.0f)
		{
			// debugdisarm(p, VR_DV_W_SHOT, wa, wb, gw);
			bi::debugdisarm (p, qk::VR_DV_W_SHOT, wa, wb, gw);
			// if(near > 0)
			if (near_ > 0.0f)
			{
				// debugdisarm(p, VR_DV_W_NEAR, wa, wb, gw + near);
				bi::debugdisarm (p, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, wa, wb, gw + near_);
			}
			// if(parts != 0)
		}
		if (parts != 0.0f)
		{
			// debugdisarm(g, VR_DV_H_SHOT, hs, hs, gh);
			bi::debugdisarm (g_, qk::VR_DV_H_SHOT, hs, hs, gh);
			// if(near > 0)
			if (near_ > 0.0f)
			{
				// debugdisarm(g, VR_DV_H_NEAR, hs, hs, gh + near);
				bi::debugdisarm (g_, qk::VR_DV_H_NEAR, hs, hs, gh + near_);
			}
			// if(cvar_hget(cvarh_vr_agrunt_disarm))
		}
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm) != 0.0f;
	if (QI (t0))
	{
		// float blow = cvar_hget(cvarh_vr_agrunt_vol_blow); // (VR_AG_Hit's: VR_AG_BlowGap)
		blow = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_blow);
		// debugdisarm(p, VR_DV_GRIP_BLOW, wa, wb, blow);
		bi::debugdisarm (p, qk::VR_DV_GRIP_BLOW, wa, wb, blow);
		// debugdisarm(g, VR_DV_LIMB_BLOW, hs, hs, blow);
		bi::debugdisarm (g_, qk::VR_DV_LIMB_BLOW, hs, hs, blow);
	}
	// float rag = isragdoll(g);
	rag = bi::isragdoll (g_);
	// if(rag && p.vr_ag_rb > 0)
	t0 = rag != 0.0f;
	if (QI (t0))
	{
		t0 = E (p)->vr_ag_rb > 0.0f;
	}
	if (rag && t0)
	{
		// debugdisarm(g, VR_DV_RAG, p.origin, p.origin, p.vr_ag_rb - 1);
		bi::debugdisarm (g_, qk::VR_DV_RAG, E (p)->origin, E (p)->origin, E (p)->vr_ag_rb - 1.0f);
	}
	// if(g.vr_ag_tug_pl && g.vr_ag_prop == p)
	t0 = E (g_)->vr_ag_tug_pl.bits ();
	if (QI (t0))
	{
		t2 = E (g_)->vr_ag_prop == p;
	}
	if (t0 && t2)
	{
		// float share = g.vr_ag_tug_prog;
		share = E (g_)->vr_ag_tug_prog;
		// debugdisarm(p, VR_DV_TUG, VRGetEntHandPos(g.vr_ag_tug_pl, g.vr_ag_tug_hand), p.origin, share);
		t0 = E (g_)->vr_ag_tug_pl.bits ();
		t2 = E (g_)->vr_ag_tug_hand;
		bi::debugdisarm (p,
		                 qk::VR_DV_TUG,
		                 (E (QI (t0))->handpos * float (t2 != 0.0f)) + (E (QI (t0))->offhandpos * float (t2 == 0.0f)),
		                 E (p)->origin,
		                 share);
		// s = VR_AG_TugReadout(g); // (every number its rules read; its verdict kept a few seconds as it ends: VR_AG_TugEnd)
		s = qc::VR_AG_TugReadout (g_).id ();
		// else if(!cvar_hget(cvarh_vr_agrunt_disarm_yank))
	}
	else
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank);
		if (!QI (t0))
		{
			// s = "grab: off (vr_agrunt_disarm_yank)";
			s = qstr::grab_off_vr_agrunt_disarm_yank.id ();
			// else if(g.vr_ag_tug_pl)
		}
		else if (E (g_)->vr_ag_tug_pl)
		{
			// s = "grab: none (a tug over its other)";
			s = qstr::grab_none_a_tug_over_its.id ();
			// else
			// string why = pl ? VR_AG_TugEasy(g, pl) : "";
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
			why = ternary_77524;
			// s = why != "" ? sprintf("grab: at once (%s)", why) : "grab: a tug";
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
			// string gs = VR_AGG_Label(g); // (its guard: preparry, windup, recovering; vr_armedgrunt_guard.qc)
		}
	}
	gs = qc::VR_AGG_Label (g_).id ();
	// if(gs != "")
	if (QI (QCPP_SNE (gs, qstr::empty)))
	{
		// s = sprintf("%s; %s", s, gs);
		s = bi::sprintf (qstr::s_s, s, gs).id ();
	}
	// debugdisarmnote(p, 0, p.origin + '0 0 16', rag ? strcat(s, "; ragdoll") : s);
	v3 = E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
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
	// };
}

// vr_disarmviz.qc:129
void VR_DV_Hand (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Hand);
	[[maybe_unused]] float t3;
	[[maybe_unused]] float t4;
	float n, t1, t2, t5;
	int was, b;
	glm::vec3 hp, mz, ternary, v3;
	// vector hp = VRGetEntHandPos(pl, h);
	hp = (E (pl)->handpos * float (h != qk::cVR_OffHand)) + (E (pl)->offhandpos * float (h == qk::cVR_OffHand));
	// vector mz = VR_HAND_FIELD(pl, h, muzzlepos, offmuzzlepos);
	if (h == qk::VR_HAND_FIELD)
	{
		ternary = E (pl)->muzzlepos;
	}
	else
	{
		ternary = E (pl)->offmuzzlepos;
	}
	mz = ternary;
	// if(VRIsHandEmpty(pl, h) || vlen(mz - hp) > 48)
	t1 = qc::VRIsHandEmpty (pl, h);
	t5 = t1 != 0.0f;
	if (!QI (t5))
	{
		t5 = qbi::vlen (mz - hp) > 48.0f;
	}
	if (t1 || t5)
	{
		// mz = hp;
		mz = hp;
	}
	// debugdisarm(pl, VR_DV_P_STRIKE, hp, mz, 0);
	bi::debugdisarm (pl, qk::VR_DV_P_STRIKE, hp, mz, 0.0f);
	// entity was = self;
	was = G->self.ofs ();
	// self = pl;
	G->self = pl;
	// entity b = VR_Blow(h);
	b = qc::VR_Blow (game::self (), h).ofs ();
	// self = was;
	G->self = game::Ent (was);
	// float n = b.mh_n;
	n = E (b)->mh_n;
	// if(n >= 1 && fabs(time - b.mh_time) <= 0.2)
	t1 = n >= 1.0f;
	if (QI (t1))
	{
		t5 = qbi::fabs (G->time - E (b)->mh_time) <= 0.200000003f;
	}
	if (t1 && t5)
	{
		// debugdisarm(pl, VR_DV_P_SWEEP, b.mh_pp[n - 1], b.mh_cp[n - 1], 0);
		t1 = (n - 1.0f) * 3.0f;
		v3.x = F (g::mh_pp + game::arrayIndex (t1, 27));
		v3.y = F (g::mh_pp + game::arrayIndex (t1 + 1.0f, 27));
		v3.z = F (g::mh_pp + game::arrayIndex (t1 + 2.0f, 27));
		t1 = (n - 1.0f) * 3.0f;
		t2 = F (g::mh_cp + game::arrayIndex (t1, 27));
		t3 = F (g::mh_cp + game::arrayIndex (t1 + 1.0f, 27));
		t4 = F (g::mh_cp + game::arrayIndex (t1 + 2.0f, 27));
		bi::debugdisarm (pl, qk::VR_DV_P_SWEEP, QCPP_LOADV3 (b, QI (v3.x)), QCPP_LOADV3 (b, QI (t2)), 0.0f);
	}
	// };
}

// vr_disarmviz.qc:153
void VR_DV_Player (Ent v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Player);
	float grab, reach, shot, parts, vh, ok, i, t0;
	int was;
	glm::vec3 a, b, hs, hp;
	// float grab = cvar_hget(cvarh_vr_player_disarm_pvp) && cvar_hget(cvarh_vr_player_disarm_grab);
	t0 = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_grab);
	}
	grab = t0 && F (OFS_RETURN);
	// float reach = cvar_hget(cvarh_vr_player_disarm_reach) * 0.01 * VRMetersToUnits();
	t0 = qbi::cvar_hget (G->cvarh_vr_player_disarm_reach) * 0.00999999978f;
	reach = t0 * qc::VRMetersToUnits ();
	// float shot = VR_PD_Can(v);
	shot = qc::VR_PD_Can (v);
	// float parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
	parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
	// for(float vh = 0; vh < 2; vh++)
	vh = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(vh < 2.0f))
			break;
		// entity was = self;
		was = G->self.ofs ();
		// self = v; // (VR_Parry_WeaponLine's helpers read self, as VR_PDG_Gap)
		G->self = v;
		// float ok = VR_Parry_WeaponLine(v, vh);
		ok = qc::VR_Parry_WeaponLine (v, vh);
		// self = was;
		G->self = game::Ent (was);
		// if(ok)
		if (ok != 0.0f)
		{
			// vector a = vr_parry_butt;
			a = G->vr_parry_butt;
			// vector b = vr_parry_end;
			b = G->vr_parry_end;
			// if(grab)
			if (grab != 0.0f)
			{
				// debugdisarm(v, VR_DV_PL_GRAB, a, b, reach);
				bi::debugdisarm (v, qk::VR_DV_PL_GRAB, a, b, reach);
				// for(float i = 0; i < 4; i++)
				i = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!(i < 4.0f))
						break;
					// vector hs = weaponhotspot(v, vh, i);
					hs = bi::weaponhotspot (v, vh, i);
					// if(hs != '0 0 0')
					if (qvne (hs, glm::vec3 (0.0f, 0.0f, 0.0f)))
					{
						// debugdisarm(v, VR_DV_PL_SPOT, hs, hs, reach);
						bi::debugdisarm (v, qk::VR_DV_PL_SPOT, hs, hs, reach);
					}
					// }
					i = i + 1.0f;
				}
			}
			// if(shot && parts != 1)
			if (shot && (parts != 1.0f))
			{
				// debugdisarm(v, VR_DV_PL_SHOT_W, a, b, VR_AGS_W_RADIUS + cvar_hget(cvarh_vr_agrunt_vol_shot_weapon));
				bi::debugdisarm (v,
				                 qk::VR_DV_PL_SHOT_W,
				                 a,
				                 b,
				                 G->QVR_HS_LEFT_SHOULDER_HOLSTER_ + qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon));
			}
			// if(shot && parts != 0)
			if (shot && (parts != 0.0f))
			{
				// vector hp = VRGetEntHandPos(v, vh);
				hp = (E (v)->handpos * float (vh != 0.0f)) + (E (v)->offhandpos * float (vh == 0.0f));
				// debugdisarm(v, VR_DV_PL_SHOT_H, hp, hp, VR_AGS_H_RADIUS + cvar_hget(cvarh_vr_agrunt_vol_shot_hand));
				bi::debugdisarm (v,
				                 qk::VR_DV_PL_SHOT_H,
				                 hp,
				                 hp,
				                 qk::VR_AGS_H_RADIUS + qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand));
			}
			// }
		}
		vh = vh + 1.0f;
	}
	// };
}

// vr_disarmviz.qc:195
void VR_DV_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Frame);
	float held, t0, t1;
	int t2 = I (87669); // (read before written on a path: the VM's slot)
	int pl, p, g_, v;
	// vr_dv_on = cvar_hget(cvarh_vr_debug_disarm);
	G->vr_dv_on = qbi::cvar_hget (G->cvarh_vr_debug_disarm);
	// if(!vr_dv_on)
	if (!QI (G->vr_dv_on))
	{
		// return;
		return;
	}
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// float held = 0;
	held = 0.0f;
	// entity p = find(world, classname, "vr_ag_weapon");
	p = bi::find (G->world, fld::classname, qstr::vr_ag_weapon).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// entity g = p.owner;
		g_ = E (p)->owner.ofs ();
		// if(g.vr_ag && g.health > 0 && (g.vr_ag_prop == p || g.vr_ag_prop2 == p) && p.model != "")
		t0 = E (g_)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (g_)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_prop.ofs () == p;
			if (!QI (t1))
			{
				t2 = QI (E (g_)->vr_ag_prop2.ofs () == p);
			}
			t1 = t1 || QF (t2);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_SNE (E (p)->model, qstr::empty);
		}
		if (t0 && t1)
		{
			// VR_DV_Weapon(g, p, pl);
			qc::VR_DV_Weapon (Ent (g_), Ent (p), Ent (pl));
			// held = held + 1;
			held = held + 1.0f;
		}
		// p = find(p, classname, "vr_ag_weapon");
		p = bi::find (Ent (p), fld::classname, qstr::vr_ag_weapon).ofs ();
	}
	// }
	// for(entity v = pl; v; v = VR_NextPlayer(v))
	v = pl;
	for (;;)
	{
		frame.loop ();
		if (!v)
			break;
		// if((v.flags & FL_CLIENT) && v.health > 0 && v.deadflag == DEAD_NO)
		t0 = (float)((int)E (v)->flags & (int)qk::FL_CLIENT);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (v)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (v)->deadflag == qk::DEAD_NO;
		}
		if (t0 && t1)
		{
			// VR_DV_Player(v);
			qc::VR_DV_Player (Ent (v));
		}
		// }
		v = bi::find (Ent (v), fld::classname, qstr::player).ofs ();
	}
	// while(held && pl)
	for (;;)
	{
		frame.loop ();
		if (!(held && QF (pl)))
			break;
		// if(pl.health > 0)
		if (E (pl)->health > 0.0f)
		{
			// VR_DV_Hand(pl, cVR_MainHand);
			qc::VR_DV_Hand (Ent (pl), qk::cVR_MainHand);
			// VR_DV_Hand(pl, cVR_OffHand);
			qc::VR_DV_Hand (Ent (pl), qk::cVR_OffHand);
		}
		// pl = VR_NextPlayer(pl);
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DV_Mark ()
{
	float* const qg = qcvm->globals;
	qc::VR_DV_Mark (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_DV_Weapon ()
{
	float* const qg = qcvm->globals;
	qc::VR_DV_Weapon (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_DV_Hand ()
{
	float* const qg = qcvm->globals;
	qc::VR_DV_Hand (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DV_Player ()
{
	float* const qg = qcvm->globals;
	qc::VR_DV_Player (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_DV_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DV_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
