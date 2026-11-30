// vr_disarmviz.cpp -- the game code of QuakeC's vr_disarmviz.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int debugdisarmnote = 236;
constexpr int debugdisarm = 227;
constexpr int isragdoll = 149;
constexpr int sprintf = 65;
constexpr int strcat = 9630;
constexpr int weaponhotspot = 82;
constexpr int find = 17;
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
using game::FnFrame;
} // namespace

namespace qc
{

// vr_disarmviz.qc:46
void VR_DV_Mark (int e, glm::vec3 at, float what, int why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Mark, 2);
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// debugdisarmnote(e, what, at, why);
		QBUILTIN(qb::debugdisarmnote, e, what, at, why);
	}
	// };
}

// vr_disarmviz.qc:55
void VR_DV_Weapon (int g_, int p, int pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Weapon, 2);
	float strike, parts, near_, gw, gh, blow, rag, share, t0, t2;
	int s, why, ternary_77524, ternary_77525, gs, ternary_77527;
	glm::vec3 wa, wb, hs, ternary, v3;
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine(p);
	// vector wa = vr_ag_wa;
	wa = G->vr_ag_wa;
	// vector wb = vr_ag_wb;
	wb = G->vr_ag_wb;
	// vector hs = p.vr_ag_left ? '1 0 0' : '0 0 0';
	if (E(p)->vr_ag_left != 0.0f)
	{
		ternary = glm::vec3(1.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	hs = ternary;
	// float strike = cvar_hget(cvarh_vr_agrunt_vol_strike);
	strike = qbi::cvar_hget(G->cvarh_vr_agrunt_vol_strike);
	// debugdisarm(p, VR_DV_W_HIT, wa, wb, strike);
	QBUILTIN(qb::debugdisarm, p, G->TRUE_, wa, wb, strike);
	// debugdisarm(g, VR_DV_H_HIT, hs, hs, strike);
	QBUILTIN(qb::debugdisarm, g_, G->VR_MELEE_JUMP_, hs, hs, strike);
	// if((cvar_hget(cvarh_vr_agrunt_shotdisarm) || cvar_hget(cvarh_vr_agrunt_shotdisarm_block)) && !g.vr_ag_tug_pl)
	t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm);
	t2 = t0 != 0.0f;
	if (!QI(t2))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_block);
	}
	t0 = t0 || F(OFS_RETURN);
	if (QI(t0))
	{
		t2 = QCPP_ENOT(E(g_)->vr_ag_tug_pl);
	}
	if (t0 && t2)
	{
		// float parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
		parts = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_parts);
		// float near = max(0, cvar_hget(cvarh_vr_agrunt_shotdisarm_near));
		near_ = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_near));
		// float gw = cvar_hget(cvarh_vr_agrunt_vol_shot_weapon);
		gw = qbi::cvar_hget(G->cvarh_vr_agrunt_vol_shot_weapon);
		// float gh = cvar_hget(cvarh_vr_agrunt_vol_shot_hand);
		gh = qbi::cvar_hget(G->cvarh_vr_agrunt_vol_shot_hand);
		// if(parts != 1)
		if (parts != 1.0f)
		{
			// debugdisarm(p, VR_DV_W_SHOT, wa, wb, gw);
			QBUILTIN(qb::debugdisarm, p, G->VR_ATT_DAGGER_, wa, wb, gw);
			// if(near > 0)
			if (near_ > 0.0f)
			{
				// debugdisarm(p, VR_DV_W_NEAR, wa, wb, gw + near);
				QBUILTIN(qb::debugdisarm, p, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, wa, wb, gw + near_);
			}
			// if(parts != 0)
		}
		if (parts != 0.0f)
		{
			// debugdisarm(g, VR_DV_H_SHOT, hs, hs, gh);
			QBUILTIN(qb::debugdisarm, g_, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, hs, hs, gh);
			// if(near > 0)
			if (near_ > 0.0f)
			{
				// debugdisarm(g, VR_DV_H_NEAR, hs, hs, gh + near);
				QBUILTIN(qb::debugdisarm, g_, G->AID_LAVA_NAILS_, hs, hs, gh + near_);
			}
			// if(cvar_hget(cvarh_vr_agrunt_disarm))
		}
	}
	t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_disarm) != 0.0f;
	if (QI(t0))
	{
		// float blow = cvar_hget(cvarh_vr_agrunt_vol_blow); // (VR_AG_Hit's: VR_AG_BlowGap)
		blow = qbi::cvar_hget(G->cvarh_vr_agrunt_vol_blow);
		// debugdisarm(p, VR_DV_GRIP_BLOW, wa, wb, blow);
		QBUILTIN(qb::debugdisarm, p, G->QVR_HS_RIGHT_HIP_HOLSTER_, wa, wb, blow);
		// debugdisarm(g, VR_DV_LIMB_BLOW, hs, hs, blow);
		QBUILTIN(qb::debugdisarm, g_, G->AID_PLASMA_, hs, hs, blow);
	}
	// float rag = isragdoll(g);
	rag = QBUILTINF(qb::isragdoll, g_);
	// if(rag && p.vr_ag_rb > 0)
	t0 = rag != 0.0f;
	if (QI(t0))
	{
		t0 = E(p)->vr_ag_rb > 0.0f;
	}
	if (rag && t0)
	{
		// debugdisarm(g, VR_DV_RAG, p.origin, p.origin, p.vr_ag_rb - 1);
		QBUILTIN(qb::debugdisarm, g_, G->FL_CLIENT_, E(p)->origin, E(p)->origin, E(p)->vr_ag_rb - 1.0f);
	}
	// if(g.vr_ag_tug_pl && g.vr_ag_prop == p)
	t0 = E(g_)->vr_ag_tug_pl.bits ();
	if (QI(t0))
	{
		t2 = E(g_)->vr_ag_prop.ofs () == p;
	}
	if (t0 && t2)
	{
		// float share = g.vr_ag_tug_prog;
		share = E(g_)->vr_ag_tug_prog;
		// debugdisarm(p, VR_DV_TUG, VRGetEntHandPos(g.vr_ag_tug_pl, g.vr_ag_tug_hand), p.origin, share);
		t0 = E(g_)->vr_ag_tug_pl.bits ();
		t2 = E(g_)->vr_ag_tug_hand;
		QBUILTIN(qb::debugdisarm, p, G->IID_WETSUIT_, (E(QI(t0))->handpos * float(t2 != G->cVR_OffHand)) + (E(QI(t0))->offhandpos * float(t2 == G->cVR_OffHand)), E(p)->origin, share);
		// s = VR_AG_TugReadout(g); // (every number its rules read; its verdict kept a few seconds as it ends: VR_AG_TugEnd)
		s = qc::VR_AG_TugReadout(g_);
		// else if(!cvar_hget(cvarh_vr_agrunt_disarm_yank))
	}
	else
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_disarm_yank);
		if (!QI(t0))
		{
			// s = "grab: off (vr_agrunt_disarm_yank)";
			s = QSTR(72173, "grab: off (vr_agrunt_disarm_yank)");
			// else if(g.vr_ag_tug_pl)
		}
		else if (E(g_)->vr_ag_tug_pl)
		{
			// s = "grab: none (a tug over its other)";
			s = QSTR(72174, "grab: none (a tug over its other)");
			// else
			// string why = pl ? VR_AG_TugEasy(g, pl) : "";
		}
		else
		{
			if (pl)
			{
				t0 = QF(qc::VR_AG_TugEasy(g_, pl));
				ternary_77524 = QI(t0);
			}
			else
			{
				ternary_77524 = QSTR(53425, "");
			}
			why = ternary_77524;
			// s = why != "" ? sprintf("grab: at once (%s)", why) : "grab: a tug";
			if (QI(QCPP_SNE(why, QSTR(53425, ""))))
			{
				t0 = QBUILTINF(qb::sprintf, QSTR(72175, "grab: at once (%s)"), why);
				ternary_77525 = QI(t0);
			}
			else
			{
				ternary_77525 = QSTR(72176, "grab: a tug");
			}
			s = ternary_77525;
			// string gs = VR_AGG_Label(g); // (its guard: preparry, windup, recovering; vr_armedgrunt_guard.qc)
		}
	}
	gs = qc::VR_AGG_Label(g_);
	// if(gs != "")
	if (QI(QCPP_SNE(gs, QSTR(53425, ""))))
	{
		// s = sprintf("%s; %s", s, gs);
		s = QBUILTINI(qb::sprintf, QSTR(72177, "%s; %s"), s, gs);
	}
	// debugdisarmnote(p, 0, p.origin + '0 0 16', rag ? strcat(s, "; ragdoll") : s);
	v3 = E(p)->origin + glm::vec3(0.0f, 0.0f, 16.0f);
	if (rag != 0.0f)
	{
		t0 = QBUILTINF(qb::strcat, s, QSTR(72178, "; ragdoll"));
		ternary_77527 = QI(t0);
	}
	else
	{
		ternary_77527 = s;
	}
	QBUILTIN(qb::debugdisarmnote, p, 0.0f, v3, ternary_77527);
	// };
}

// vr_disarmviz.qc:129
void VR_DV_Hand (int pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Hand, 9);
	[[maybe_unused]] float t3;
	[[maybe_unused]] float t4;
	float n, t1, t2, t5;
	int was, b;
	glm::vec3 hp, mz, ternary, v3;
	// vector hp = VRGetEntHandPos(pl, h);
	hp = (E(pl)->handpos * float(h != G->cVR_OffHand)) + (E(pl)->offhandpos * float(h == G->cVR_OffHand));
	// vector mz = VR_HAND_FIELD(pl, h, muzzlepos, offmuzzlepos);
	if (h == G->TRUE_)
	{
		ternary = E(pl)->muzzlepos;
	}
	else
	{
		ternary = E(pl)->offmuzzlepos;
	}
	mz = ternary;
	// if(VRIsHandEmpty(pl, h) || vlen(mz - hp) > 48)
	t1 = qc::VRIsHandEmpty(pl, h);
	t5 = t1 != 0.0f;
	if (!QI(t5))
	{
		t5 = qbi::vlen(mz - hp) > 48.0f;
	}
	if (t1 || t5)
	{
		// mz = hp;
		mz = hp;
	}
	// debugdisarm(pl, VR_DV_P_STRIKE, hp, mz, 0);
	QBUILTIN(qb::debugdisarm, pl, G->QVR_HS_RIGHT_UPPER_HOLSTER_, hp, mz, 0.0f);
	// entity was = self;
	was = G->self.ofs ();
	// self = pl;
	G->self = game::Ent (pl);
	// entity b = VR_Blow(h);
	b = qc::VR_Blow(h);
	// self = was;
	G->self = game::Ent (was);
	// float n = b.mh_n;
	n = E(b)->mh_n;
	// if(n >= 1 && fabs(time - b.mh_time) <= 0.2)
	t1 = n >= 1.0f;
	if (QI(t1))
	{
		t5 = qbi::fabs(G->time - E(b)->mh_time) <= 0.200000003f;
	}
	if (t1 && t5)
	{
		// debugdisarm(pl, VR_DV_P_SWEEP, b.mh_pp[n - 1], b.mh_cp[n - 1], 0);
		t1 = (n - 1.0f) * 3.0f;
		v3.x = (qc::ArrayGet_mh_pp(t1), F(OFS_RETURN));
		v3.y = (qc::ArrayGet_mh_pp(t1 + 1.0f), F(OFS_RETURN));
		v3.z = (qc::ArrayGet_mh_pp(t1 + 2.0f), F(OFS_RETURN));
		t1 = (n - 1.0f) * 3.0f;
		t2 = (qc::ArrayGet_mh_cp(t1), F(OFS_RETURN));
		t3 = (qc::ArrayGet_mh_cp(t1 + 1.0f), F(OFS_RETURN));
		t4 = (qc::ArrayGet_mh_cp(t1 + 2.0f), F(OFS_RETURN));
		QBUILTIN(qb::debugdisarm, pl, G->MOVETYPE_BOUNCE_, QCPP_LOADV3(b, QI(v3.x)), QCPP_LOADV3(b, QI(t2)), 0.0f);
	}
	// };
}

// vr_disarmviz.qc:153
void VR_DV_Player (int v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DV_Player, 2);
	float grab, reach, shot, parts, vh, ok, i, t0;
	int was;
	glm::vec3 a, b, hs, hp;
	// float grab = cvar_hget(cvarh_vr_player_disarm_pvp) && cvar_hget(cvarh_vr_player_disarm_grab);
	t0 = qbi::cvar_hget(G->cvarh_vr_player_disarm_pvp);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_grab);
	}
	grab = t0 && F(OFS_RETURN);
	// float reach = cvar_hget(cvarh_vr_player_disarm_reach) * 0.01 * VRMetersToUnits();
	t0 = qbi::cvar_hget(G->cvarh_vr_player_disarm_reach) * 0.00999999978f;
	reach = t0 * qc::VRMetersToUnits();
	// float shot = VR_PD_Can(v);
	shot = qc::VR_PD_Can(v);
	// float parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
	parts = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_parts);
	// for(float vh = 0; vh < 2; vh++)
	vh = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(vh < 2.0f)) break;
		// entity was = self;
		was = G->self.ofs ();
		// self = v; // (VR_Parry_WeaponLine's helpers read self, as VR_PDG_Gap)
		G->self = game::Ent (v);
		// float ok = VR_Parry_WeaponLine(v, vh);
		ok = qc::VR_Parry_WeaponLine(v, vh);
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
				QBUILTIN(qb::debugdisarm, v, G->MGP_POISE_, a, b, reach);
				// for(float i = 0; i < 4; i++)
				i = 0.0f;
				for (;;)
				{
					frame.loop (2);
					if (!(i < 4.0f)) break;
					// vector hs = weaponhotspot(v, vh, i);
					hs = QBUILTINV(qb::weaponhotspot, v, vh, i);
					// if(hs != '0 0 0')
					if (qvne(hs, glm::vec3(0.0f, 0.0f, 0.0f)))
					{
						// debugdisarm(v, VR_DV_PL_SPOT, hs, hs, reach);
						QBUILTIN(qb::debugdisarm, v, G->VR_GUARD_NEAR_, hs, hs, reach);
					}
					// }
					i = i + 1.0f;
				}
			}
			// if(shot && parts != 1)
			if (shot && (parts != 1.0f))
			{
				// debugdisarm(v, VR_DV_PL_SHOT_W, a, b, VR_AGS_W_RADIUS + cvar_hget(cvarh_vr_agrunt_vol_shot_weapon));
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_vol_shot_weapon);
				QBUILTIN(qb::debugdisarm, v, G->SVC_TEMPENTITY_, a, b, G->QVR_HS_LEFT_SHOULDER_HOLSTER_ + F(OFS_RETURN));
			}
			// if(shot && parts != 0)
			if (shot && (parts != 0.0f))
			{
				// vector hp = VRGetEntHandPos(v, vh);
				hp = (E(v)->handpos * float(vh != G->cVR_OffHand)) + (E(v)->offhandpos * float(vh == G->cVR_OffHand));
				// debugdisarm(v, VR_DV_PL_SHOT_H, hp, hp, VR_AGS_H_RADIUS + cvar_hget(cvarh_vr_agrunt_vol_shot_hand));
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_vol_shot_hand);
				QBUILTIN(qb::debugdisarm, v, G->IID_NAILS_, hp, hp, G->VR_HEAD_MARGIN_ + F(OFS_RETURN));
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
	const FnFrame frame (fnum::VR_DV_Frame, 2);
	float held, t0, t1;
	int t2 = I(87669); // (read before written on a path: the VM's slot)
	int pl, p, g_, v;
	// vr_dv_on = cvar_hget(cvarh_vr_debug_disarm);
	G->vr_dv_on = qbi::cvar_hget(G->cvarh_vr_debug_disarm);
	// if(!vr_dv_on)
	if (!QI(G->vr_dv_on))
	{
		// return;
		return;
	}
	// entity pl = VR_Player();
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// float held = 0;
	held = 0.0f;
	// entity p = find(world, classname, "vr_ag_weapon");
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54163, "vr_ag_weapon"));
	// while(p)
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// entity g = p.owner;
		g_ = E(p)->owner.ofs ();
		// if(g.vr_ag && g.health > 0 && (g.vr_ag_prop == p || g.vr_ag_prop2 == p) && p.model != "")
		t0 = E(g_)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(g_)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(g_)->vr_ag_prop.ofs () == p;
			if (!QI(t1))
			{
				t2 = QI(E(g_)->vr_ag_prop2.ofs () == p);
			}
			t1 = t1 || QF(t2);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SNE(E(p)->model, QSTR(53425, ""));
		}
		if (t0 && t1)
		{
			// VR_DV_Weapon(g, p, pl);
			qc::VR_DV_Weapon(g_, p, pl);
			// held = held + 1;
			held = held + 1.0f;
		}
		// p = find(p, classname, "vr_ag_weapon");
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(54163, "vr_ag_weapon"));
	}
	// }
	// for(entity v = pl; v; v = VR_NextPlayer(v))
	v = pl;
	for (;;)
	{
		frame.loop (1);
		if (!v) break;
		// if((v.flags & FL_CLIENT) && v.health > 0 && v.deadflag == DEAD_NO)
		t0 = (float)((int)E(v)->flags & (int)G->FL_CLIENT_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(v)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(v)->deadflag == G->cVR_OffHand;
		}
		if (t0 && t1)
		{
			// VR_DV_Player(v);
			qc::VR_DV_Player(v);
		}
		// }
		v = QBUILTINI(qb::find, v, fld::classname, QSTR(53483, "player"));
	}
	// while(held && pl)
	for (;;)
	{
		frame.loop (3);
		if (!(held && QF(pl))) break;
		// if(pl.health > 0)
		if (E(pl)->health > 0.0f)
		{
			// VR_DV_Hand(pl, cVR_MainHand);
			qc::VR_DV_Hand(pl, G->TRUE_);
			// VR_DV_Hand(pl, cVR_OffHand);
			qc::VR_DV_Hand(pl, G->cVR_OffHand);
		}
		// pl = VR_NextPlayer(pl);
		pl = QBUILTINI(qb::find, pl, fld::classname, QSTR(53483, "player"));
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
	float *const qg = qcvm->globals;
	qc::VR_DV_Mark (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_DV_Weapon ()
{
	float *const qg = qcvm->globals;
	qc::VR_DV_Weapon (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_DV_Hand ()
{
	float *const qg = qcvm->globals;
	qc::VR_DV_Hand (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_DV_Player ()
{
	float *const qg = qcvm->globals;
	qc::VR_DV_Player (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_DV_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DV_Frame ();
	QCPP_DONEG();
}
} // namespace qct
