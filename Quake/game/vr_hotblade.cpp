// vr_hotblade.cpp -- the game code of QuakeC's vr_hotblade.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_melee.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int wi_hot_end = 721;
constexpr int wi_heat = 719;
constexpr int classname = 28;
constexpr int vr_hot_glow = 722;
constexpr int wi_heat_at = 720;
constexpr int vr_hot_sizzle0 = 2662;
constexpr int vr_hot_sizzle1 = 2663;
constexpr int vr_hot_hud = 2664;
constexpr int vr_hot_hud2 = 2665;
constexpr int vr_hot_last = 2661;
constexpr int vr_hot_next = 2660;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int find = 17;
constexpr int pointcontents = 36;
constexpr int particle2 = 67;
constexpr int haptic = 71;
} // namespace qb
} // namespace

namespace qc
{

// vr_hotblade.qc:33
float VR_HotBlade_Heatable (float xWid)
{
	QCPP_ENTERF(3987, 10);
	float t0;
	// return xWid == WID_AXE || xWid == WID_SWORD || xWid == WID_CROWBAR || xWid == WID_SUPERAXE || xWid == WID_CHAINSAW;
	t0 = (xWid == 2.0f) || (xWid == 13.0f);
	t0 = t0 || (xWid == 17.0f);
	t0 = t0 || (xWid == 18.0f);
	return QRET(t0 || (xWid == 14.0f));
}

// vr_hotblade.qc:39
float VR_HotBlade_BuildUp (int r)
{
	QCPP_ENTERF(3988, 2);
	float t1 = F(83969); // (read before written on a path: the VM's slot)
	float out, t0;
	// if(r == world || r.wi_heat <= 0)
	if (r == G->world || E(r)->wi_heat <= 0.0f)
	{
		// return 0;
		return QRET(0.0f);
	}
	// float out = max(0, time - r.wi_heat_at - VR_HOT_GRACE);
	out = qbi::max_(0.0f, (G->time - E(r)->wi_heat_at) - G->VR_BLADE_FROM_CLUB_);
	// return max(0, r.wi_heat - out / max(0.1, cvar_hget(cvarh_vr_hotblade_heat_time)));
	t0 = E(r)->wi_heat;
	t1 = out / qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_hotblade_heat_time));
	return QRET(qbi::max_(0.0f, t0 - t1));
}

// vr_hotblade.qc:50
float VR_HotBlade_IsHot (int r)
{
	QCPP_ENTERF(3989, 2);
	float t1 = F(83969); // (read before written on a path: the VM's slot)
	float t0;
	// return r != world && time < r.wi_hot_end && cvar_hget(cvarh_vr_hotblade) != 0;
	t0 = r != G->world;
	if (QI(t0))
	{
		t1 = G->time < E(r)->wi_hot_end;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_hotblade) != 0.0f;
	}
	return QRET(t0 && t1);
}

// vr_hotblade.qc:57
float VR_HotBlade_Glow (int r)
{
	QCPP_ENTERF(3990, 2);
	float left, fade, ternary;
	// if(r == world || !cvar_hget(cvarh_vr_hotblade))
	if (r == G->world || !qbi::cvar_hget(G->cvarh_vr_hotblade))
	{
		// return 0;
		return QRET(0.0f);
	}
	// if(time < r.wi_hot_end)
	if (G->time < E(r)->wi_hot_end)
	{
		// float left = r.wi_hot_end - time;
		left = E(r)->wi_hot_end - G->time;
		// float fade = max(0, cvar_hget(cvarh_vr_hotblade_fade));
		fade = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_hotblade_fade));
		// return (fade > 0 && left < fade) ? left / fade : 1;
		if ((fade > 0.0f) && (left < fade))
		{
			ternary = left / fade;
			return QRET(ternary);
		}
		ternary = 1.0f;
		return QRET(ternary);
	}
	// return VR_HOT_BUILD_GLOW * VR_HotBlade_BuildUp(r);
	F(OFS_RETURN) = qc::VR_HotBlade_BuildUp(r);
	return QRET(G->VR_MELEE_POMMEL_SWORD_ * F(OFS_RETURN));
}

// vr_hotblade.qc:73
int VR_HotBlade_HotIn (int p, float xHand)
{
	QCPP_ENTERF(3991, 3);
	float t5;
	int r;
	// entity r = VRGetEntWeaponInst(p, xHand);
	r = qc::VRGetEntWeaponInst(p, xHand);
	// if(!VR_HotBlade_Heatable(VRGetEntWeapon(p, xHand)) || !VR_HotBlade_IsHot(r))
	t5 = E(p)->weapon2 * (xHand == G->cVR_OffHand);
	if (!qc::VR_HotBlade_Heatable((E(p)->weapon * (xHand != G->cVR_OffHand)) + t5) || !qc::VR_HotBlade_IsHot(r))
	{
		// return world;
		return QRET(G->world);
	}
	// return r;
	return QRET(r);
}

// vr_hotblade.qc:84
float VR_HotBlade_Extra (int p, float xHand)
{
	QCPP_ENTERF(3992, 3);
	// if(VR_HotBlade_HotIn(p, xHand) == world)
	I(OFS_RETURN) = qc::VR_HotBlade_HotIn(p, xHand);
	if (I(OFS_RETURN) == G->world)
	{
		// return 0;
		return QRET(0.0f);
	}
	// return max(0, cvar_hget(cvarh_vr_hotblade_damage));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_hotblade_damage);
	return QRET(qbi::max_(0.0f, F(OFS_RETURN)));
}

// vr_hotblade.qc:95
void VR_HotBlade_Struck (int p, float xHand, int xTarg, float xAlive, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_ENTERF(3993, 4);
	float ternary, t0, t1;
	int ternary_77510;
	// if(xTarg == world || xTarg == p || !(p.flags & FL_CLIENT) || VR_HotBlade_HotIn(p, xHand) == world)
	t1 = xTarg == p;
	t0 = (xTarg == G->world) || t1;
	if (!QI(t0))
	{
		t1 = !(float)((int)E(p)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		I(OFS_RETURN) = qc::VR_HotBlade_HotIn(p, xHand);
		t1 = I(OFS_RETURN) == G->world;
	}
	if (t0 || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!cvar_hget(xAlive ? cvarh_vr_hotblade_ignite : cvarh_vr_hotblade_ignite_corpses))
	if (xAlive != 0.0f)
	{
		ternary = G->cvarh_vr_hotblade_ignite;
	}
	else
	{
		ternary = G->cvarh_vr_hotblade_ignite_corpses;
	}
	t0 = qbi::cvar_hget(ternary);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xAt == '0 0 0')
	if (qveq(xAt, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// xAt = (xTarg.absmin + xTarg.absmax) * 0.5;
		xAt = (E(xTarg)->absmin + E(xTarg)->absmax) * 0.5f;
	}
	// dprint(sprintf("hotblade: hand %g struck %s (%s): set on fire\n", xHand, xTarg.classname, xAlive ? "alive" : "a corpse"));
	if (xAlive != 0.0f)
	{
		ternary_77510 = QSTR(56219, "alive");
	}
	else
	{
		ternary_77510 = QSTR(58543, "a corpse");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58655, "hotblade: hand %g struck %s (%s): set on fire\n"), xHand, QF(E(xTarg)->classname), ternary_77510));
	// VR_Burn_Ignite(xTarg, p, xAt, xDir, VR_BURN_BLOW);
	qc::VR_Burn_Ignite(xTarg, p, xAt, xDir, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// vr_hotblade.qc:114
float VR_HotBlade_ThingHot (int xThing)
{
	QCPP_ENTERF(3994, 3);
	int t0;
	// return xThing.classname == "thrown_weapon" && VR_HotBlade_Heatable(xThing.weapon) && VR_HotBlade_IsHot(xThing.weaponinst);
	t0 = QI(QCPP_SEQ(E(xThing)->classname, QSTR(53762, "thrown_weapon")));
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_HotBlade_Heatable(E(xThing)->weapon);
	}
	t0 = QI(QF(t0) && F(OFS_RETURN));
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_HotBlade_IsHot(QI(QF(E(xThing)->weaponinst)));
	}
	return QRET(QF(t0) && F(OFS_RETURN));
}

// vr_hotblade.qc:121
float VR_HotBlade_ThrownExtra (int xThing)
{
	QCPP_ENTERF(3995, 2);
	float ternary, t0;
	// return VR_HotBlade_ThingHot(xThing) ? max(0, cvar_hget(cvarh_vr_hotblade_damage)) : 0;
	t0 = qc::VR_HotBlade_ThingHot(xThing) != 0.0f;
	if (QI(t0))
	{
		t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_hotblade_damage));
		ternary = t0;
		return QRET(ternary);
	}
	ternary = 0.0f;
	return QRET(ternary);
}

// vr_hotblade.qc:128
void VR_HotBlade_ThrownStruck (int xThing, int xTarg, int xBy, float xAlive, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_ENTERF(3996, 4);
	float ternary, t0;
	int ternary_77510, ternary_77511;
	bool t1;
	// if(xTarg == world || xTarg == xBy || !VR_HotBlade_ThingHot(xThing))
	t1 = xTarg == xBy;
	if (((xTarg == G->world) || t1) || !qc::VR_HotBlade_ThingHot(xThing))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!cvar_hget(xAlive ? cvarh_vr_hotblade_ignite : cvarh_vr_hotblade_ignite_corpses))
	if (xAlive != 0.0f)
	{
		ternary = G->cvarh_vr_hotblade_ignite;
	}
	else
	{
		ternary = G->cvarh_vr_hotblade_ignite_corpses;
	}
	t0 = qbi::cvar_hget(ternary);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// xAlive ? "alive" : "a corpse"));
	if (xAlive != 0.0f)
	{
		ternary_77510 = QSTR(56219, "alive");
	}
	else
	{
		ternary_77510 = QSTR(58543, "a corpse");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58656, "hotblade: a thrown weapon %g struck %s (%s): set on fire\n"), E(xThing)->weapon, QF(E(xTarg)->classname), ternary_77510));
	// VR_Burn_FromThing(xTarg, xThing, xBy != world ? xBy : xThing, xAt, xDir);
	if (xBy != G->world)
	{
		ternary_77511 = xBy;
	}
	else
	{
		ternary_77511 = xThing;
	}
	qc::VR_Burn_FromThing(xTarg, xThing, ternary_77511, xAt, xDir);
	// };
	QCPP_LEAVE(); return;
}

// vr_hotblade.qc:144
int VR_HotBlade_FireAt (glm::vec3 p)
{
	QCPP_ENTERF(3997, 3);
	// return VR_WallTorch_FireAt(world, p);
	return QRET(qc::VR_WallTorch_FireAt(G->world, p));
}

// vr_hotblade.qc:154
void VR_HotBlade_Heat (int r)
{
	QCPP_ENTERF(3998, 2);
	// r.wi_hot_end = time + max(0.1, cvar_hget(cvarh_vr_hotblade_time));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_hotblade_time);
	F(OFS_RETURN) = qbi::max_(0.100000001f, F(OFS_RETURN));
	QSETF(r, fld::wi_hot_end, 270514, G->time + F(OFS_RETURN));
	// r.wi_heat = 0;
	QSETF(r, fld::wi_heat, 270516, 0.0f);
	// vr_hot_any_until = max(vr_hot_any_until, r.wi_hot_end);
	G->vr_hot_any_until = qbi::max_(G->vr_hot_any_until, E(r)->wi_hot_end);
	// };
	QCPP_LEAVE(); return;
}

// vr_hotblade.qc:165
void VR_HotBlade_Lying ()
{
	QCPP_ENTERF(3999, 2);
	float t1 = F(83973); // (read before written on a path: the VM's slot)
	float vol, g_, ternary, c, t0;
	int t, r;
	glm::vec3 mid;
	// if(time < vr_hot_lying_next || (time > vr_hot_any_until + 2 * VR_HOT_TICK && vr_hot_any_until > 0))
	t0 = G->time < G->vr_hot_lying_next;
	if (!QI(t0))
	{
		t1 = (G->time > (G->vr_hot_any_until + 0.200000003f)) && (G->vr_hot_any_until > 0.0f);
	}
	if (t0 || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_hot_lying_next = time + VR_HOT_TICK;
	G->vr_hot_lying_next = G->time + G->VR_MELEE_RELOAD_FROM_;
	// if(vr_hot_any_until <= 0)
	if (G->vr_hot_any_until <= 0.0f)
	{
		// vr_hot_any_until = time + max(0.1, cvar_hget(cvarh_vr_hotblade_time)); // (after a load: look a while)
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_hotblade_time);
		G->vr_hot_any_until = G->time + qbi::max_(0.100000001f, F(OFS_RETURN));
	}
	// float vol = min(1, max(0, cvar_hget(cvarh_vr_hotblade_sound)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_hotblade_sound);
	vol = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
	// for(t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// entity r = t.weaponinst;
		r = E(t)->weaponinst;
		// float g = VR_HotBlade_Heatable(t.weapon) ? VR_HotBlade_Glow(r) : 0;
		t0 = qc::VR_HotBlade_Heatable(E(t)->weapon) != 0.0f;
		if (QI(t0))
		{
			t0 = qc::VR_HotBlade_Glow(r);
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		g_ = ternary;
		// t.vr_hot_glow = g;
		QSETF(t, fld::vr_hot_glow, 270568, g_);
		// if(g <= 0)
		if (g_ <= 0.0f)
		{
			// continue;
			// vector mid = (t.absmin + t.absmax) * 0.5;
		}
		else
		{
			mid = (E(t)->absmin + E(t)->absmax) * 0.5f;
			// float c = pointcontents(mid);
			c = QBUILTINF(qb::pointcontents, mid);
			// if((c == CONTENT_WATER || c == CONTENT_SLIME) && cvar_hget(cvarh_vr_hotblade_quench))
			t0 = (c == G->CONTENT_WATER_) || (c == G->CONTENT_SLIME_);
			if (QI(t0))
			{
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_hotblade_quench);
			}
			if (t0 && F(OFS_RETURN))
			{
				// t.vr_hot_glow = 0;
				QSETF(t, fld::vr_hot_glow, 270588, 0.0f);
				// dprint(sprintf("hotblade: a lying weapon %g quenched\n", t.weapon));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58657, "hotblade: a lying weapon %g quenched\n"), E(t)->weapon));
				// VR_HotBlade_Cool(r);
				qc::VR_HotBlade_Cool(r);
				// if(vol > 0)
				if (vol > 0.0f)
				{
					// sound(t, CHAN_AUTO, "vr/blade_quench.wav", vol, ATTN_NORM);
					qc::sound(t, G->cVR_OffHand, QSTR(56986, "vr/blade_quench.wav"), vol, G->TRUE_);
				}
				// particle2(mid + '0 0 4', '0 0 40', QVR_PARTICLE_PRESET_BIGSMOKE, 6);
				QBUILTIN(qb::particle2, mid + glm::vec3(0.0f, 0.0f, 4.0f), glm::vec3(0.0f, 0.0f, 40.0f), G->IID_WETSUIT_, 6.0f);
			}
			// }
		}
		t = QBUILTINI(qb::find, t, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_hotblade.qc:204
void VR_HotBlade_Cool (int r)
{
	QCPP_ENTERF(4000, 5);
	// r.wi_hot_end = 0;
	QSETF(r, fld::wi_hot_end, 270617, 0.0f);
	// r.wi_heat = 0;
	QSETF(r, fld::wi_heat, 270619, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_hotblade.qc:212
void VR_HotBlade_HandTick (float xHand, float dt)
{
	QCPP_ENTERF(4001, 10);
	[[maybe_unused]] float t1;
	[[maybe_unused]] float t2;
	float wid, n, wet, i, c, vol, h, due, ternary, t0, t7, t8;
	int r, b, fire;
	glm::vec3 at, p;
	// float wid = VRGetEntWeapon(self, xHand);
	t8 = E(G->self)->weapon2 * (xHand == G->cVR_OffHand);
	wid = (E(G->self)->weapon * (xHand != G->cVR_OffHand)) + t8;
	// entity r = VRGetEntWeaponInst(self, xHand);
	r = qc::VRGetEntWeaponInst(G->self, xHand);
	// if(r == world || !VR_HotBlade_Heatable(wid))
	t7 = r == G->world;
	if (!QI(t7))
	{
		t8 = !qc::VR_HotBlade_Heatable(wid);
	}
	if (t7 || t8)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow(xHand);
	// if(b.mh_n <= 0 || b.mh_wid != wid)
	t7 = E(b)->mh_n <= 0.0f;
	if (!QI(t7))
	{
		t8 = E(b)->mh_wid != wid;
	}
	if (t7 || t8)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Melee_LayoutOf(b);
	qc::VR_Melee_LayoutOf(b);
	// float n = min(b.mh_n, vr_mpt_n);
	n = qbi::min_(E(b)->mh_n, G->vr_mpt_n);
	// string fire = "";
	fire = QSTR(53425, "");
	// float wet = FALSE;
	wet = 0.0f;
	// vector at = '0 0 0';
	at = glm::vec3(0.0f, 0.0f, 0.0f);
	// for(i = 0; i < n; ++i)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// if(vr_mpt_kind[i] != VR_MPT_EDGE)
		qc::ArrayGet_vr_mpt_kind(i);
		if (F(OFS_RETURN) != G->cVR_OffHand)
		{
			// continue;
			// vector p = b.mh_cp[i];
		}
		else
		{
			t7 = i * 3.0f;
			t0 = (qc::ArrayGet_mh_cp(t7), F(OFS_RETURN));
			t1 = (qc::ArrayGet_mh_cp(t7 + 1.0f), F(OFS_RETURN));
			t2 = (qc::ArrayGet_mh_cp(t7 + 2.0f), F(OFS_RETURN));
			p = QCPP_LOADV3(b, QI(t0));
			// float c = pointcontents(p);
			c = QBUILTINF(qb::pointcontents, p);
			// if(c == CONTENT_WATER || c == CONTENT_SLIME)
			if ((c == G->CONTENT_WATER_) || (c == G->CONTENT_SLIME_))
			{
				// wet = TRUE;
				wet = G->TRUE_;
				// at = p;
				at = p;
				// else if(fire == "")
			}
			else if (QCPP_SEQ(fire, QSTR(53425, "")))
			{
				// fire = VR_HotBlade_FireAt(p);
				fire = qc::VR_HotBlade_FireAt(p);
				// if(fire != "")
				if (QI(QCPP_SNE(fire, QSTR(53425, ""))))
				{
					// at = p;
					at = p;
				}
				// }
			}
		}
		i = i + 1.0f;
	}
	// float vol = min(1, max(0, cvar_hget(cvarh_vr_hotblade_sound)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_hotblade_sound);
	vol = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
	// if(wet)
	if (wet != 0.0f)
	{
		// if(cvar_hget(cvarh_vr_hotblade_quench) && (time < r.wi_hot_end || VR_HotBlade_BuildUp(r) > 0))
		t7 = qbi::cvar_hget(G->cvarh_vr_hotblade_quench);
		t8 = t7 != 0.0f;
		if (QI(t8))
		{
			t8 = G->time < E(r)->wi_hot_end || qc::VR_HotBlade_BuildUp(r) > 0.0f;
		}
		if (t7 && t8)
		{
			// dprint(sprintf("hotblade: hand %g weapon %g quenched (glow %.2f)\n", xHand, wid, VR_HotBlade_Glow(r)));
			F(OFS_RETURN) = qc::VR_HotBlade_Glow(r);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58658, "hotblade: hand %g weapon %g quenched (glow %.2f)\n"), xHand, wid, F(OFS_RETURN)));
			// VR_HotBlade_Cool(r);
			qc::VR_HotBlade_Cool(r);
			// if(vol > 0)
			if (vol > 0.0f)
			{
				// sound(self, CHAN_AUTO, "vr/blade_quench.wav", vol, ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, QSTR(56986, "vr/blade_quench.wav"), vol, G->TRUE_);
			}
			// particle2(at + '0 0 4', '0 0 40', QVR_PARTICLE_PRESET_BIGSMOKE, 6); // steam
			QBUILTIN(qb::particle2, at + glm::vec3(0.0f, 0.0f, 4.0f), glm::vec3(0.0f, 0.0f, 40.0f), G->IID_WETSUIT_, 6.0f);
			// particle2(at + '0 0 2', '0 0 20', QVR_PARTICLE_PRESET_SMOKE, 4);
			QBUILTIN(qb::particle2, at + glm::vec3(0.0f, 0.0f, 2.0f), glm::vec3(0.0f, 0.0f, 20.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 4.0f);
			// haptic(xHand, 0, 0.25, 90, 0.35);
			QBUILTIN(qb::haptic, xHand, 0.0f, 0.25f, 90.0f, 0.349999994f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(fire == "")
	if (QCPP_SEQ(fire, QSTR(53425, "")))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time < r.wi_hot_end)
	if (G->time < E(r)->wi_hot_end)
	{
		// if(r.wi_hot_end - time < max(0.1, cvar_hget(cvarh_vr_hotblade_time)) - 1)
		t7 = E(r)->wi_hot_end - G->time;
		t8 = qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_hotblade_time)) - 1.0f;
		if (t7 < t8)
		{
			// dprint(sprintf("hotblade: hand %g weapon %g full again (%s): reheating, a buzz\n", xHand, wid, fire));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58659, "hotblade: hand %g weapon %g full again (%s): reheating, a bu..."), xHand, wid, fire));
		}
		// VR_HotBlade_Heat(r);
		qc::VR_HotBlade_Heat(r);
		// haptic(xHand, 0, VR_HOT_TICK + 0.02, 120, 0.4);
		QBUILTIN(qb::haptic, xHand, 0.0f, 0.120000005f, 120.0f, 0.400000006f);
		// else
		// float h = VR_HotBlade_BuildUp(r) + dt / max(0.1, cvar_hget(cvarh_vr_hotblade_heat_time));
	}
	else
	{
		F(OFS_RETURN) = qc::VR_HotBlade_BuildUp(r);
		t7 = F(OFS_RETURN);
		t8 = dt / qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_hotblade_heat_time));
		h = t7 + t8;
		// if(h >= 1)
		if (h >= 1.0f)
		{
			// VR_HotBlade_Heat(r);
			qc::VR_HotBlade_Heat(r);
			// dprint(sprintf("hotblade: hand %g weapon %g incandescent (%s)\n", xHand, wid, fire));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58661, "hotblade: hand %g weapon %g incandescent (%s)\n"), xHand, wid, fire));
			// if(vol > 0)
			if (vol > 0.0f)
			{
				// sound(self, CHAN_AUTO, "vr/blade_hot.wav", vol, ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, QSTR(56985, "vr/blade_hot.wav"), vol, G->TRUE_);
			}
			// particle2(at, '0 0 30', QVR_PARTICLE_PRESET_SPARKS, 10);
			QBUILTIN(qb::particle2, at, glm::vec3(0.0f, 0.0f, 30.0f), G->AID_LAVA_NAILS_, 10.0f);
			// haptic(xHand, 0, 0.2, 70, 0.6);
			QBUILTIN(qb::haptic, xHand, 0.0f, 0.200000003f, 70.0f, 0.600000024f);
			// else
			// if(r.wi_heat <= 0 || h < 0.15)
		}
		else
		{
			if ((E(r)->wi_heat <= 0.0f) || (h < 0.150000006f))
			{
				// dprint(sprintf("hotblade: hand %g weapon %g heating (%s)\n", xHand, wid, fire));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58662, "hotblade: hand %g weapon %g heating (%s)\n"), xHand, wid, fire));
			}
			// r.wi_heat = h;
			QSETF(r, fld::wi_heat, 270846, h);
			// r.wi_heat_at = time;
			QSETF(r, fld::wi_heat_at, 270848, G->time);
			// vr_hot_any_until = max(vr_hot_any_until, time + max(0.1, cvar_hget(cvarh_vr_hotblade_heat_time)) + VR_HOT_GRACE);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_hotblade_heat_time);
			G->vr_hot_any_until = qbi::max_(G->vr_hot_any_until, (G->time + qbi::max_(0.100000001f, F(OFS_RETURN))) + G->VR_BLADE_FROM_CLUB_);
			// haptic(xHand, 0, VR_HOT_TICK + 0.02, 120, 0.2 + 0.3 * h);
			QBUILTIN(qb::haptic, xHand, 0.0f, 0.120000005f, 120.0f, 0.200000003f + (0.300000012f * h));
			// float due = xHand == cVR_OffHand ? self.vr_hot_sizzle0 : self.vr_hot_sizzle1;
		}
	}
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(G->self)->vr_hot_sizzle0;
	}
	else
	{
		ternary = E(G->self)->vr_hot_sizzle1;
	}
	due = ternary;
	// if(time >= due)
	if (G->time >= due)
	{
		// if(vol > 0)
		if (vol > 0.0f)
		{
			// sound(self, CHAN_AUTO, "vr/blade_sizzle.wav", 0.7 * vol, ATTN_IDLE);
			qc::sound(G->self, G->cVR_OffHand, QSTR(56984, "vr/blade_sizzle.wav"), 0.699999988f * vol, G->VR_ATT_DAGGER_);
		}
		// if(xHand == cVR_OffHand)
		if (xHand == G->cVR_OffHand)
		{
			// self.vr_hot_sizzle0 = time + 0.45;
			QSETF(G->self, fld::vr_hot_sizzle0, 270889, G->time + 0.449999988f);
			// };
			QCPP_LEAVE(); return;
		}
		// self.vr_hot_sizzle1 = time + 0.45;
		QSETF(G->self, fld::vr_hot_sizzle1, 270893, G->time + 0.449999988f);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_hotblade.qc:332
float VR_HotBlade_Level (int r, float xLevels)
{
	QCPP_ENTERF(4002, 2);
	// return rint(xLevels * min(1, max(0, VR_HotBlade_Glow(r))));
	F(OFS_RETURN) = qc::VR_HotBlade_Glow(r);
	F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
	return QRET(qbi::rint(xLevels * qbi::min_(1.0f, F(OFS_RETURN))));
}

// vr_hotblade.qc:338
void VR_HotBlade_Hud ()
{
	QCPP_ENTERF(4003, 3);
	float hud, t0, t1;
	// float hud = 0;
	hud = 0.0f;
	// if(VR_HotBlade_Heatable(self.weapon2))
	t0 = qc::VR_HotBlade_Heatable(E(G->self)->weapon2) != 0.0f;
	if (QI(t0))
	{
		// hud = VR_HotBlade_Level(self.weaponinst2, 255);
		hud = qc::VR_HotBlade_Level(QI(QF(E(G->self)->weaponinst2)), 255.0f);
	}
	// if(VR_HotBlade_Heatable(self.weapon))
	t0 = qc::VR_HotBlade_Heatable(E(G->self)->weapon) != 0.0f;
	if (QI(t0))
	{
		// hud = hud + 256 * VR_HotBlade_Level(self.weaponinst, 255);
		t0 = 256.0f * qc::VR_HotBlade_Level(QI(QF(E(G->self)->weaponinst)), 255.0f);
		hud = hud + t0;
	}
	// self.vr_hot_hud = hud;
	QSETF(G->self, fld::vr_hot_hud, 270925, hud);
	// self.vr_hot_hud2 = VR_HotBlade_Level(self.holsterweaponinst0, 15) + 16 * VR_HotBlade_Level(self.holsterweaponinst1, 15) +
	F(OFS_RETURN) = qc::VR_HotBlade_Level(QI(QF(E(G->self)->holsterweaponinst0)), 15.0f);
	t0 = F(OFS_RETURN);
	t1 = 16.0f * qc::VR_HotBlade_Level(QI(QF(E(G->self)->holsterweaponinst1)), 15.0f);
	t0 = t0 + t1;
	// 256 * VR_HotBlade_Level(self.holsterweaponinst2, 15) + 4096 * VR_HotBlade_Level(self.holsterweaponinst3, 15) +
	t1 = 256.0f * qc::VR_HotBlade_Level(QI(QF(E(G->self)->holsterweaponinst2)), 15.0f);
	t0 = t0 + t1;
	t1 = 4096.0f * qc::VR_HotBlade_Level(QI(QF(E(G->self)->holsterweaponinst3)), 15.0f);
	t0 = t0 + t1;
	// 65536 * VR_HotBlade_Level(self.holsterweaponinst4, 15) + 1048576 * VR_HotBlade_Level(self.holsterweaponinst5, 15);
	t1 = 65536.0f * qc::VR_HotBlade_Level(QI(QF(E(G->self)->holsterweaponinst4)), 15.0f);
	t0 = t0 + t1;
	t1 = 1048576.0f * qc::VR_HotBlade_Level(QI(QF(E(G->self)->holsterweaponinst5)), 15.0f);
	t0 = t0 + t1;
	QSETF(G->self, fld::vr_hot_hud2, 270956, t0);
	// };
	QCPP_LEAVE(); return;
}

// vr_hotblade.qc:360
void VR_HotBlade_Frame ()
{
	QCPP_ENTERF(4004, 2);
	float dt, t0;
	int t;
	// if(!cvar_hget(cvarh_vr_hotblade))
	t0 = qbi::cvar_hget(G->cvarh_vr_hotblade);
	if (!QI(t0))
	{
		// self.vr_hot_hud = 0;
		QSETF(G->self, fld::vr_hot_hud, 270963, 0.0f);
		// self.vr_hot_hud2 = 0;
		QSETF(G->self, fld::vr_hot_hud2, 270965, 0.0f);
		// if(!vr_hot_off_cleared)
		if (!QI(G->vr_hot_off_cleared))
		{
			// vr_hot_off_cleared = TRUE;
			G->vr_hot_off_cleared = G->TRUE_;
			// for(t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
			t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
			for (;;)
			{
				QCPP_LOOP(1);
				if (!t) break;
				// t.vr_hot_glow = 0;
				QSETF(t, fld::vr_hot_glow, 270975, 0.0f);
				// }
				t = QBUILTINI(qb::find, t, fld::classname, QSTR(53762, "thrown_weapon"));
			}
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_hot_off_cleared = FALSE;
	G->vr_hot_off_cleared = G->cVR_OffHand;
	// if(time >= self.vr_hot_next || self.vr_hot_next > time + 1)
	if (G->time >= E(G->self)->vr_hot_next || E(G->self)->vr_hot_next > (G->time + 1.0f))
	{
		// float dt = min(0.2, max(0, time - self.vr_hot_last));
		dt = qbi::min_(0.200000003f, qbi::max_(0.0f, G->time - E(G->self)->vr_hot_last));
		// self.vr_hot_last = time;
		QSETF(G->self, fld::vr_hot_last, 271002, G->time);
		// self.vr_hot_next = time + VR_HOT_TICK;
		QSETF(G->self, fld::vr_hot_next, 271005, G->time + G->VR_MELEE_RELOAD_FROM_);
		// VR_HotBlade_HandTick(cVR_OffHand, dt);
		qc::VR_HotBlade_HandTick(G->cVR_OffHand, dt);
		// VR_HotBlade_HandTick(cVR_MainHand, dt);
		qc::VR_HotBlade_HandTick(G->TRUE_, dt);
	}
	// VR_HotBlade_Lying();
	qc::VR_HotBlade_Lying();
	// VR_HotBlade_Hud();
	qc::VR_HotBlade_Hud();
	// };
	QCPP_LEAVE(); return;
}

// vr_hotblade.qc:394
int VR_HotBlade_Desc (int r, float xWid)
{
	QCPP_ENTERF(4005, 2);
	float left, t0, t1;
	// if(r == world)
	if (r == G->world)
	{
		// return "none";
		return QRET(QSTR(53498, "none"));
	}
	// float left = max(0, r.wi_hot_end - time);
	left = qbi::max_(0.0f, E(r)->wi_hot_end - G->time);
	// return sprintf("wid %g #%g heat %.2f glow %.2f hot %g left %.1f", xWid, r.wi_uid, VR_HotBlade_BuildUp(r),
	F(OFS_RETURN) = qc::VR_HotBlade_BuildUp(r);
	// VR_HotBlade_Glow(r), VR_HotBlade_IsHot(r), left);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_HotBlade_Glow(r);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_HotBlade_IsHot(r);
	return QRET(QBUILTINI(qb::sprintf, QSTR(58663, "wid %g #%g heat %.2f glow %.2f hot %g left %.1f"), xWid, E(r)->wi_uid, t0, t1, F(OFS_RETURN), left));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HotBlade_Heatable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HotBlade_Heatable (F(OFS_PARM0));
}
void VR_HotBlade_BuildUp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HotBlade_BuildUp (I(OFS_PARM0));
}
void VR_HotBlade_IsHot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HotBlade_IsHot (I(OFS_PARM0));
}
void VR_HotBlade_Glow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HotBlade_Glow (I(OFS_PARM0));
}
void VR_HotBlade_HotIn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HotBlade_HotIn (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HotBlade_Extra ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HotBlade_Extra (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HotBlade_Struck ()
{
	float *const qg = qcvm->globals;
	qc::VR_HotBlade_Struck (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), QV(OFS_PARM4), QV(OFS_PARM5));
	QCPP_DONEG();
}
void VR_HotBlade_ThingHot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HotBlade_ThingHot (I(OFS_PARM0));
}
void VR_HotBlade_ThrownExtra ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HotBlade_ThrownExtra (I(OFS_PARM0));
}
void VR_HotBlade_ThrownStruck ()
{
	float *const qg = qcvm->globals;
	qc::VR_HotBlade_ThrownStruck (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), QV(OFS_PARM4), QV(OFS_PARM5));
	QCPP_DONEG();
}
void VR_HotBlade_FireAt ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HotBlade_FireAt (QV(OFS_PARM0));
}
void VR_HotBlade_Heat ()
{
	float *const qg = qcvm->globals;
	qc::VR_HotBlade_Heat (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_HotBlade_Lying ()
{
	float *const qg = qcvm->globals;
	qc::VR_HotBlade_Lying ();
	QCPP_DONEG();
}
void VR_HotBlade_Cool ()
{
	float *const qg = qcvm->globals;
	qc::VR_HotBlade_Cool (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_HotBlade_HandTick ()
{
	float *const qg = qcvm->globals;
	qc::VR_HotBlade_HandTick (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_HotBlade_Level ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HotBlade_Level (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HotBlade_Hud ()
{
	float *const qg = qcvm->globals;
	qc::VR_HotBlade_Hud ();
	QCPP_DONEG();
}
void VR_HotBlade_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_HotBlade_Frame ();
	QCPP_DONEG();
}
void VR_HotBlade_Desc ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HotBlade_Desc (I(OFS_PARM0), F(OFS_PARM1));
}
} // namespace qct
