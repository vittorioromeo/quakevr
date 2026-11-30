// fight.cpp -- the game code of QuakeC's fight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/orig_mon_knight.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int attack_state = 473;
constexpr int vr_melee_begun = 682;
constexpr int attack_finished = 475;
constexpr int ideal_yaw = 85;
constexpr int vr_melee_reach_base = 429;
constexpr int vr_melee_wide_seen = 430;
constexpr int vr_melee_blow_reach = 427;
constexpr int vr_melee_blow_time = 428;
constexpr int classname = 28;
constexpr int vr_melee_rule = 426;
constexpr int vr_melee_arc = 422;
constexpr int vr_melee_arc_wide = 423;
constexpr int vr_melee_reach = 424;
constexpr int vr_melee_shown = 425;
constexpr int vr_melee_turn_time = 431;
constexpr int vr_melee_turn_yaw0 = 432;
constexpr int angles_y = 20;
constexpr int vr_melee_time = 421;
constexpr int lefty = 471;
} // namespace fld
namespace qb
{
constexpr int traceline = 15;
constexpr int vectoyaw = 12;
constexpr int ChangeYaw = 43;
constexpr int setorigin = 3;
constexpr int anglemod = 283;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int find = 17;
constexpr int findradius = 20;
constexpr int movetogoal = 45;
constexpr int walkmove = 29;
constexpr int makevectors = 2;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int knight_attack = 739;
constexpr int CheckAttack = 740;
constexpr int ai_face = 741;
constexpr int VR_MeleeSpace_Sq = 742;
constexpr int VR_MeleeSpace_Gap = 743;
constexpr int VR_MeleeSpace_Step = 744;
constexpr int VR_MeleeArc_On = 745;
constexpr int VR_MeleeArc_Kind = 746;
constexpr int VR_MeleeArc_SizeMore = 747;
constexpr int VR_MeleeArc_Angle = 748;
constexpr int VR_MeleeArc_Reach = 749;
constexpr int VR_MeleeReach = 750;
constexpr int VR_MeleeArc_Off = 751;
constexpr int VR_MeleeArc_Hits = 752;
constexpr int VR_MeleeBlow = 753;
constexpr int VR_MeleeBlow_Near = 754;
constexpr int VR_MeleeBlow_Radius = 755;
constexpr int VR_MeleeBlow_Leap = 756;
constexpr int VR_MeleeArc_ShoveAngle = 757;
constexpr int VR_MeleeArc_Launch = 758;
constexpr int VR_MeleeArc_ShowFrame = 759;
constexpr int VR_MeleeArc_TurnBegin = 760;
constexpr int VR_MeleeArc_TurnEnd = 761;
constexpr int VR_MeleeArc_Face = 762;
constexpr int ai_charge = 763;
constexpr int VR_MeleeArc_ChargeAhead = 764;
constexpr int ai_charge_side = 765;
constexpr int ai_melee = 766;
constexpr int ai_melee_side = 767;
constexpr int SoldierCheckAttack = 768;
constexpr int ShamCheckAttack = 769;
constexpr int OgreCheckAttack = 770;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// fight.qc:17
void knight_attack ()
{
	const FnFrame frame (fnum::knight_attack, 10);
	const Ent self = game::self ();
	float len;
	glm::vec3 v0;
	// len = vlen(self.enemy.origin+self.enemy.view_ofs - (self.origin+self.view_ofs));
	v0 = E(self->enemy)->origin;
	v0 = v0 + E(self->enemy)->view_ofs;
	len = qbi::vlen(v0 - (self->origin + self->view_ofs));
	// if(len<80)
	if (len < 80.0f)
	{
		// knight_atk1();
		qc::knight_atk1();
		// };
		return;
	}
	// knight_runatk1();
	qc::knight_runatk1();
	// };
}

// fight.qc:40
float CheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckAttack, 6);
	float t1 = F(78200); // (read before written on a path: the VM's slot)
	float chance, ternary, t0;
	int targ;
	glm::vec3 spot1, spot2;
	// targ = self.enemy;
	targ = E(G->self)->enemy;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	spot2 = QV(OFS_RETURN) + E(targ)->view_ofs;
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	QBUILTIN(qb::traceline, spot1, spot2, ternary, G->self);
	// if((trace_ent != targ) && (!self.charmed) && !VR_Lean_Clear(targ)) // (QVR: or seen leaning: vr_leanaim.qc)
	t0 = G->trace_ent != targ;
	if (QI(t0))
	{
		t1 = !E(G->self)->charmed;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !qc::VR_Lean_Clear(targ);
	}
	if (t0 && t1)
	{
		// return FALSE;     // don't have a clear shot
		return 0.0f;
	}
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return 0.0f;
	}
	// if(enemy_range == RANGE_MELEE && !VR_NAV_MeleeOff()) // QVR: not at a foe on another level it can walk to
	t0 = G->enemy_range == G->cVR_OffHand;
	if (QI(t0))
	{
		t1 = !qc::VR_NAV_MeleeOff();
	}
	if (t0 && t1)
	{
		// if(self.th_melee)
		if (E(G->self)->th_melee)
		{
			// if(!VR_MeleeArc_Launch())
			t0 = qc::VR_MeleeArc_Launch();
			if (!QI(t0))
			{
				// self.attack_state = AS_MELEE; // QVR: facing away: it turns first (ai_run_melee; melee arc)
				game::self ().set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// return TRUE;
				return G->TRUE_;
			}
			// self.vr_melee_begun = time; // VR: one attack's blows, one parry (combat.qc VR_Parry)
			game::self ().set (&qfields::vr_melee_begun, G->time);
			// vr_melee_begun_last = time;
			G->vr_melee_begun_last = G->time;
			// if(self.classname == "monster_knight" && !self.vr_ag) // (an armed one: its layer's, vr_agknight)
			if (QCPP_SEQ(E(G->self)->classname, QSTR(53524, "monster_knight")) && !E(G->self)->vr_ag)
			{
				// knight_attack();
				qc::knight_attack();
				// return TRUE;
				return G->TRUE_;
			}
			// self.th_melee();
			QCALLD(E(G->self)->th_melee);
			// return TRUE;
			return G->TRUE_;
		}
		// if(!self.th_missile)
	}
	if (!E(G->self)->th_missile)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(enemy_range == RANGE_FAR)
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(enemy_range == RANGE_MELEE)
	if (G->enemy_range == G->cVR_OffHand)
	{
		// chance = 0.9;
		chance = 0.899999976f;
		// self.attack_finished = 0;
		game::self ().set (&qfields::attack_finished, 0.0f);
		// else if(enemy_range == RANGE_NEAR)
	}
	else if (G->enemy_range == G->TRUE_)
	{
		// if(self.th_melee)
		if (E(G->self)->th_melee)
		{
			// chance = 0.2;
			chance = 0.200000003f;
			// else
			// chance = 0.4;
		}
		else
		{
			chance = 0.400000006f;
			// else if(enemy_range == RANGE_MID)
		}
	}
	else if (G->enemy_range == G->VR_ATT_DAGGER_)
	{
		// if(self.th_melee)
		if (E(G->self)->th_melee)
		{
			// chance = 0.05;
			chance = 0.0500000007f;
			// else
			// chance = 0.1;
		}
		else
		{
			chance = 0.100000001f;
			// else
			// chance = 0;
		}
	}
	else
	{
		chance = 0.0f;
		// if(random () < chance)
	}
	t0 = qbi::random() < chance;
	if (QI(t0))
	{
		// self.th_missile();
		QCALLD(E(G->self)->th_missile);
		// SUB_AttackFinished (2*random());
		qc::SUB_AttackFinished(2.0f * qbi::random());
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// fight.qc:130
void ai_face ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_face, 2);
	const Ent self = game::self ();
	// self.ideal_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(self->enemy))));
	QBUILTIN(qb::vectoyaw, QV(OFS_RETURN) - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// };
}

// fight.qc:154
float VR_MeleeSpace_Sq (float d)
{
	const FnFrame frame (fnum::VR_MeleeSpace_Sq, 2);
	float ternary;
	// float(float d) VR_MeleeSpace_Sq = { return d < 0 ? -d * d : d * d; };
	if (d < 0.0f)
	{
		ternary = (0.0f - d) * d;
		return ternary;
	}
	ternary = d * d;
	return ternary;
}

// fight.qc:156
float VR_MeleeSpace_Gap (glm::vec3 h, glm::vec3 o)
{
	const FnFrame frame (fnum::VR_MeleeSpace_Gap, 8);
	const Ent self = game::self ();
	float dx, dy, lo, hi, ternary, ternary_77510, ternary_77511;
	// lo = o_x + self.mins_x - h_x;
	lo = (o.x + self->mins.x) - h.x;
	// hi = h_x - (o_x + self.maxs_x);
	hi = h.x - (o.x + self->maxs.x);
	// dx = lo > hi ? lo : hi;
	if (lo > hi)
	{
		ternary = lo;
	}
	else
	{
		ternary = hi;
	}
	dx = ternary;
	// lo = o_y + self.mins_y - h_y;
	lo = (o.y + self->mins.y) - h.y;
	// hi = h_y - (o_y + self.maxs_y);
	hi = h.y - (o.y + self->maxs.y);
	// dy = lo > hi ? lo : hi;
	if (lo > hi)
	{
		ternary_77510 = lo;
	}
	else
	{
		ternary_77510 = hi;
	}
	dy = ternary_77510;
	// if(dx > 0 || dy > 0)
	if ((dx > 0.0f) || (dy > 0.0f))
	{
		// if(dx < 0) { dx = 0; }
		if (dx < 0.0f)
		{
			dx = 0.0f;
		}
		// if(dy < 0) { dy = 0; }
		if (dy < 0.0f)
		{
			dy = 0.0f;
		}
		// return dx * dx + dy * dy;
		return (dx * dx) + (dy * dy);
	}
	// return VR_MeleeSpace_Sq(dx > dy ? dx : dy);
	if (dx > dy)
	{
		ternary_77511 = dx;
	}
	else
	{
		ternary_77511 = dy;
	}
	return qc::VR_MeleeSpace_Sq(ternary_77511);
}

// fight.qc:175
void VR_MeleeSpace_Step (glm::vec3 before)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeSpace_Step, 3);
	const Ent self = game::self ();
	float space, keep, f, lo, hi, i, t1, t2;
	int p;
	glm::vec3 h, way;
	// p = self.enemy;
	p = self->enemy;
	// space = cvar_hget(cvarh_vr_enemy_melee_space);
	space = qbi::cvar_hget(G->cvarh_vr_enemy_melee_space);
	// if(space <= 0 || !p || !(p.flags & FL_CLIENT) || self.origin == before)
	t2 = QCPP_ENOT(p);
	t1 = (space <= 0.0f) || t2;
	if (!QI(t1))
	{
		t2 = !(float)((int)E(p)->flags & (int)G->FL_CLIENT_);
	}
	t1 = t1 || t2;
	if (!QI(t1))
	{
		t2 = qveq(self->origin, before);
	}
	if (t1 || t2)
	{
		// return;
		return;
	}
	// h = p.headpos;
	h = E(p)->headpos;
	// if(h == '0 0 0')
	if (qveq(h, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// h = p.origin + p.view_ofs;
		h = E(p)->origin + E(p)->view_ofs;
	}
	// if(h_z < self.absmin_z || p.absmin_z > self.absmax_z)
	t1 = h.z < self->absmin.z;
	if (!QI(t1))
	{
		t2 = E(p)->absmin.z > self->absmax.z;
	}
	if (t1 || t2)
	{
		// return; // (over it or under it)
		return;
	}
	// keep = VR_MeleeSpace_Gap(h, before);
	keep = qc::VR_MeleeSpace_Gap(h, before);
	// if(keep > space * space)
	if (keep > (space * space))
	{
		// keep = space * space;
		keep = space * space;
	}
	// if(VR_MeleeSpace_Gap(h, self.origin) >= keep)
	t1 = qc::VR_MeleeSpace_Gap(h, self->origin) >= keep;
	if (QI(t1))
	{
		// return;
		return;
	}
	// way = self.origin - before;
	way = self->origin - before;
	// lo = 0; // the most of the step that keeps it (bisected)
	lo = 0.0f;
	// hi = 1;
	hi = 1.0f;
	// for(i = 0; i < 6; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 6.0f)) break;
		// f = (lo + hi) * 0.5;
		f = (lo + hi) * 0.5f;
		// if(VR_MeleeSpace_Gap(h, before + way * f) >= keep)
		t1 = qc::VR_MeleeSpace_Gap(h, before + (way * f)) >= keep;
		if (QI(t1))
		{
			// lo = f;
			lo = f;
			// else
			// hi = f;
		}
		else
		{
			hi = f;
			// }
		}
		i = i + 1.0f;
	}
	// setorigin(self, before + way * lo);
	QBUILTIN(qb::setorigin, G->self, before + (way * lo));
	// };
}

// fight.qc:228
float VR_MeleeArc_On ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_On, 2);
	const Ent self = game::self ();
	float t0, t1;
	// return cvar_hget(cvarh_vr_enemy_melee_arc) && self.enemy && (self.enemy.flags & FL_CLIENT);
	t0 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc);
	t1 = QF(self->enemy);
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = (float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_);
	}
	return t0 && t1;
}

// fight.qc:237
glm::vec3 VR_MeleeArc_Kind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Kind, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// if(!cvar_hget(cvarh_vr_enemy_melee_kind))
	t0 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_kind);
	if (!QI(t0))
	{
		// return '1 1 0';
		return glm::vec3(1.0f, 1.0f, 0.0f);
	}
	// if(vr_meleearc_shove)
	if (G->vr_meleearc_shove != 0.0f)
	{
		// return '1 0 0' * cvar_hget(cvarh_vr_enemy_melee_kind_shove) + '0 1 0'; // (a shove: 60 deg at the 65 arc)
		v0 = glm::vec3(1.0f, 0.0f, 0.0f) * qbi::cvar_hget(G->cvarh_vr_enemy_melee_kind_shove);
		return v0 + glm::vec3(0.0f, 1.0f, 0.0f);
	}
	// if(self.classname == "monster_knight")
	if (QCPP_SEQ(self->classname, QSTR(53524, "monster_knight")))
	{
		// return '0.85 1 0';
		return glm::vec3(0.850000024f, 1.0f, 0.0f);
	}
	// return '1 1 0';
	return glm::vec3(1.0f, 1.0f, 0.0f);
}

// fight.qc:256
float VR_MeleeArc_SizeMore ()
{
	const FnFrame frame (fnum::VR_MeleeArc_SizeMore, 4);
	const Ent self = game::self ();
	float s, ternary, ternary_77501;
	// float s = self.size_x / 24;
	s = self->size.x / 24.0f;
	// return (s < 0.5 ? 0.5 : (s > 4 ? 4 : s)) - 1;
	if (s < 0.5f)
	{
		ternary = 0.5f;
	}
	else
	{
		if (s > 4.0f)
		{
			ternary_77501 = 4.0f;
		}
		else
		{
			ternary_77501 = s;
		}
		ternary = ternary_77501;
	}
	return ternary - 1.0f;
}

// fight.qc:263
float VR_MeleeArc_Angle (float wide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Angle, 1);
	float a, ternary, ternary_77505, ternary_77506, t0, t1;
	glm::vec3 kind;
	// vector kind = VR_MeleeArc_Kind();
	kind = qc::VR_MeleeArc_Kind();
	// float a = cvar_hget(cvarh_vr_enemy_melee_arc_angle) * (1 + cvar_hget(cvarh_vr_enemy_melee_arc_size) * VR_MeleeArc_SizeMore());
	t0 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc_angle);
	t1 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc_size);
	t1 = t1 * qc::VR_MeleeArc_SizeMore();
	a = t0 * (1.0f + t1);
	// a = a * kind_x + (wide ? cvar_hget(cvarh_vr_enemy_melee_arc_wide) : 0);
	t0 = a * kind.x;
	if (wide != 0.0f)
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc_wide);
		ternary = t1;
	}
	else
	{
		ternary = 0.0f;
	}
	a = t0 + ternary;
	// return a < 0 ? 0 : (a > 180 ? 180 : a);
	if (a < 0.0f)
	{
		ternary_77505 = 0.0f;
		return ternary_77505;
	}
	if (a > 180.0f)
	{
		ternary_77506 = 180.0f;
	}
	else
	{
		ternary_77506 = a;
	}
	ternary_77505 = ternary_77506;
	return ternary_77505;
}

// fight.qc:270
float VR_MeleeArc_Reach (float base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Reach, 1);
	float r, ternary, t0;
	glm::vec3 kind;
	// vector kind = VR_MeleeArc_Kind();
	kind = qc::VR_MeleeArc_Kind();
	// float r = base * (1 + cvar_hget(cvarh_vr_enemy_melee_reach_size) * VR_MeleeArc_SizeMore()) * kind_y;
	t0 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_reach_size);
	t0 = t0 * qc::VR_MeleeArc_SizeMore();
	r = (base * (1.0f + t0)) * kind.y;
	// return r < 0 ? 0 : r;
	if (r < 0.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = r;
	return ternary;
}

// fight.qc:279
float VR_MeleeReach (float base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeReach, 4);
	const Ent self = game::self ();
	float ternary, t0;
	// vr_meleearc_reach_base = base;
	G->vr_meleearc_reach_base = base;
	// vr_meleearc_reach_of = self;
	G->vr_meleearc_reach_of = G->self;
	// if(!self.vr_melee_reach_base)
	if (!QI(self->vr_melee_reach_base))
	{
		// self.vr_melee_reach_base = base; // (until its first blow, for Show Melee Arcs)
		self.set (&qfields::vr_melee_reach_base, base);
	}
	// return VR_MeleeArc_On() ? VR_MeleeArc_Reach(base) : base;
	t0 = qc::VR_MeleeArc_On() != 0.0f;
	if (QI(t0))
	{
		t0 = qc::VR_MeleeArc_Reach(base);
		ternary = t0;
		return ternary;
	}
	ternary = base;
	return ternary;
}

// fight.qc:291
float VR_MeleeArc_Off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Off, 2);
	const Ent self = game::self ();
	float a, ternary;
	glm::vec3 d;
	// vector d = VR_AI_Origin(self.enemy) - self.origin;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(self->enemy))));
	d = QV(OFS_RETURN) - self->origin;
	// d_z = 0;
	d.z = 0.0f;
	// if(d == '0 0 0')
	if (qveq(d, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return 0;
		return 0.0f;
	}
	// float a = anglemod(vectoyaw(d) - self.angles_y);
	QBUILTIN(qb::vectoyaw, d);
	a = QBUILTINF(qb::anglemod, F(OFS_RETURN) - self->angles.y);
	// return a > 180 ? 360 - a : a;
	if (a > 180.0f)
	{
		ternary = 360.0f - a;
		return ternary;
	}
	ternary = a;
	return ternary;
}

// fight.qc:304
float VR_MeleeArc_Hits (float wide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Hits, 2);
	const Ent self = game::self ();
	float on, off, arc, ternary_77504, t1;
	int ternary, ternary_77505, t0;
	// if(!self.enemy)
	if (!self->enemy)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float on = VR_MeleeArc_On();
	on = qc::VR_MeleeArc_On();
	// float off = VR_MeleeArc_Off();
	off = qc::VR_MeleeArc_Off();
	// float arc = VR_MeleeArc_Angle(wide);
	arc = qc::VR_MeleeArc_Angle(wide);
	// vr_meleearc_last_off = off;
	G->vr_meleearc_last_off = off;
	// vr_meleearc_last_time = time;
	G->vr_meleearc_last_time = G->time;
	// vr_meleearc_last_hit = on ? (off <= arc) : TRUE;
	if (on != 0.0f)
	{
		ternary = QI(off <= arc);
	}
	else
	{
		ternary = QI(G->TRUE_);
	}
	G->vr_meleearc_last_hit = QF(ternary);
	// self.vr_melee_reach_base = vr_meleearc_reach_base; // (its blows' reach, for Show Melee Arcs)
	self.set (&qfields::vr_melee_reach_base, G->vr_meleearc_reach_base);
	// if(wide)
	if (wide != 0.0f)
	{
		// self.vr_melee_wide_seen = TRUE;
		self.set (&qfields::vr_melee_wide_seen, G->TRUE_);
	}
	// if(cvar_hget(cvarh_vr_enemy_melee_arc_debug) && (self.enemy.flags & FL_CLIENT))
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc_debug));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_);
	}
	if (QF(t0) && t1)
	{
		// on ? VR_MeleeArc_Reach(vr_meleearc_reach_base) : vr_meleearc_reach_base,
		if (on != 0.0f)
		{
			t0 = QI(qc::VR_MeleeArc_Reach(G->vr_meleearc_reach_base));
			ternary_77504 = QF(t0);
		}
		else
		{
			ternary_77504 = G->vr_meleearc_reach_base;
			// vr_meleearc_last_hit ? "lands" : "misses"));
		}
		if (G->vr_meleearc_last_hit != 0.0f)
		{
			ternary_77505 = QSTR(53852, "lands");
		}
		else
		{
			ternary_77505 = QSTR(53853, "misses");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53851, "meleearc: %s blow %.0f deg off (arc %.0f, reach %.0f): %s\n"), QF(self->classname), off, arc, ternary_77504, ternary_77505));
	}
	// return vr_meleearc_last_hit;
	return G->vr_meleearc_last_hit;
}

// fight.qc:335
float VR_MeleeBlow (float inreach, float wide, float los)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeBlow, 2);
	const Ent self = game::self ();
	float base, ternary, ternary_77504, t1;
	int t0;
	// if(!self.enemy)
	if (!self->enemy)
	{
		// return inreach;
		return inreach;
	}
	// float base = vr_meleearc_reach_of == self ? vr_meleearc_reach_base : self.vr_melee_reach_base;
	if (G->vr_meleearc_reach_of == G->self)
	{
		ternary = G->vr_meleearc_reach_base;
	}
	else
	{
		ternary = self->vr_melee_reach_base;
	}
	base = ternary;
	// self.vr_melee_blow_reach = VR_MeleeArc_On() ? VR_MeleeArc_Reach(base) : base;
	t0 = QI(qc::VR_MeleeArc_On() != 0.0f);
	if (t0)
	{
		t0 = QI(qc::VR_MeleeArc_Reach(base));
		ternary_77504 = QF(t0);
	}
	else
	{
		ternary_77504 = base;
	}
	self.set (&qfields::vr_melee_blow_reach, ternary_77504);
	// self.vr_melee_blow_time = time;
	self.set (&qfields::vr_melee_blow_time, G->time);
	// if(!inreach)
	if (!QI(inreach))
	{
		// if(cvar_hget(cvarh_vr_enemy_melee_arc_debug) && (self.enemy.flags & FL_CLIENT))
		t0 = QI(qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc_debug));
		t1 = QF(t0) != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_);
		}
		if (QF(t0) && t1)
		{
			// vlen(self.enemy.origin - self.origin), self.vr_melee_blow_reach));
			F(OFS_RETURN) = qbi::vlen(E(self->enemy)->origin - self->origin);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53854, "meleearc: %s blow out of reach (%.0f units, reach %.0f): mis..."), QF(self->classname), F(OFS_RETURN), self->vr_melee_blow_reach));
		}
		// return FALSE;
		return 0.0f;
	}
	// vr_meleearc_reach_base = base; // (VR_MeleeArc_Hits: its own)
	G->vr_meleearc_reach_base = base;
	// if(!VR_MeleeArc_Hits(wide))
	t0 = QI(qc::VR_MeleeArc_Hits(wide));
	if (!t0)
	{
		// return FALSE;
		return 0.0f;
	}
	// return !los || CanDamage(self.enemy, self);
	t0 = QI(!los);
	if (!t0)
	{
		F(OFS_RETURN) = qc::CanDamage(QI(QF(self->enemy)), G->self);
	}
	return QF(t0) || F(OFS_RETURN);
}

// fight.qc:362
float VR_MeleeBlow_Near (float base, float wide, float los)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeBlow_Near, 2);
	const Ent self = game::self ();
	int t0;
	// if(!self.enemy)
	if (!self->enemy)
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_MeleeBlow(vlen(self.enemy.origin - self.origin) <= VR_MeleeReach(base), wide, los);
	t0 = QI(qbi::vlen(E(self->enemy)->origin - self->origin));
	return qc::VR_MeleeBlow(float(QF(t0) <= qc::VR_MeleeReach(base)), wide, los);
}

// fight.qc:373
float VR_MeleeBlow_Radius (float dist, float reach)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeBlow_Radius, 7);
	const Ent self = game::self ();
	float lands, t1;
	int ternary, t0;
	// self.vr_melee_blow_reach = reach;
	self.set (&qfields::vr_melee_blow_reach, reach);
	// self.vr_melee_blow_time = time;
	self.set (&qfields::vr_melee_blow_time, G->time);
	// float lands = dist <= reach;
	lands = dist <= reach;
	// if(cvar_hget(cvarh_vr_enemy_melee_arc_debug) && self.enemy && (self.enemy.flags & FL_CLIENT))
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc_debug));
	t1 = QF(self->enemy);
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = (float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_);
	}
	if (QF(t0) && t1)
	{
		// lands ? "lands" : "misses"));
		if (lands != 0.0f)
		{
			ternary = QSTR(53852, "lands");
		}
		else
		{
			ternary = QSTR(53853, "misses");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53855, "meleearc: %s blow all round (%.0f units, reach %.0f): %s\n"), QF(self->classname), dist, reach, ternary));
	}
	// return lands;
	return lands;
}

// fight.qc:387
void VR_MeleeBlow_Leap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeBlow_Leap, 2);
	const Ent self = game::self ();
	float t0;
	// if(cvar_hget(cvarh_vr_enemy_melee_arc_debug) && other && (other.flags & FL_CLIENT))
	t0 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc_debug);
	if ((t0 && QF(G->other)) && (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_))
	{
		// bprint(sprintf("meleearc: %s leap lands (touch)\n", self.classname));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53856, "meleearc: %s leap lands (touch)\n"), QF(self->classname)));
	}
	// };
}

// fight.qc:397
float VR_MeleeArc_ShoveAngle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ShoveAngle, 2);
	float a, t0;
	// if(!cvar_hget(cvarh_vr_enemy_melee_arc))
	t0 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc);
	if (!QI(t0))
	{
		// return 60;
		return 60.0f;
	}
	// vr_meleearc_shove = TRUE;
	G->vr_meleearc_shove = G->TRUE_;
	// float a = VR_MeleeArc_Angle(FALSE);
	a = qc::VR_MeleeArc_Angle(G->cVR_OffHand);
	// vr_meleearc_shove = FALSE;
	G->vr_meleearc_shove = G->cVR_OffHand;
	// return a;
	return a;
}

// fight.qc:410
float VR_MeleeArc_Launch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Launch, 1);
	float t1 = F(77500); // (read before written on a path: the VM's slot)
	float t0;
	// return !VR_MeleeArc_On() || VR_MeleeArc_Off() <= VR_MeleeArc_Angle(FALSE);
	t0 = !qc::VR_MeleeArc_On();
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::VR_MeleeArc_Off();
		t1 = F(OFS_RETURN);
		t1 = t1 <= qc::VR_MeleeArc_Angle(G->cVR_OffHand);
	}
	return t0 || t1;
}

// fight.qc:426
void VR_MeleeArc_ShowFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ShowFrame, 2);
	float t1 = F(78200); // (read before written on a path: the VM's slot)
	float print, rule, base, ternary, ternary_77506, on, ternary_77508, ternary_77509, ternary_77510, ternary_77511, t0;
	int oself, p, m;
	// if(!cvar_hget(cvarh_vr_enemy_melee_arc_show))
	t0 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc_show);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// float print = cvar_hget(cvarh_vr_enemy_melee_arc_show) >= 2 && time >= vr_meleearc_show_print + 1;
	t0 = qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc_show) >= 2.0f;
	if (QI(t0))
	{
		t1 = G->time >= (G->vr_meleearc_show_print + 1.0f);
	}
	print = t0 && t1;
	// if(print)
	if (print != 0.0f)
	{
		// vr_meleearc_show_print = time;
		G->vr_meleearc_show_print = G->time;
	}
	// entity oself = self;
	oself = G->self;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p)
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// entity m = findradius(p.origin, 600);
		m = QBUILTINI(qb::findradius, E(p)->origin, 600.0f);
		// while(m)
		for (;;)
		{
			frame.loop (1);
			if (!m) break;
			// float rule = -1;
			rule = -1.0f;
			// if((m.flags & FL_MONSTER) && m.health > 0 && m.enemy == p)
			t0 = (float)((int)E(m)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(m)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(m)->enemy == p;
			}
			if (t0 && t1)
			{
				// rule = VR_MeleeRule_Of(m);
				rule = qc::VR_MeleeRule_Of(m);
			}
			// if(rule >= 0)
			if (rule >= 0.0f)
			{
				// self = m;
				G->self = m;
				// float base = self.vr_melee_reach_base ? self.vr_melee_reach_base : (self.size_x > 24 ? 100 : 60);
				if (E(G->self)->vr_melee_reach_base != 0.0f)
				{
					ternary = E(G->self)->vr_melee_reach_base;
				}
				else
				{
					if (E(G->self)->size.x > 24.0f)
					{
						ternary_77506 = 100.0f;
					}
					else
					{
						ternary_77506 = 60.0f;
					}
					ternary = ternary_77506;
				}
				base = ternary;
				// float on = cvar_hget(cvarh_vr_enemy_melee_arc);
				on = qbi::cvar_hget(G->cvarh_vr_enemy_melee_arc);
				// self.vr_melee_rule = rule;
				game::self ().set (&qfields::vr_melee_rule, rule);
				// self.vr_melee_arc = on ? VR_MeleeArc_Angle(FALSE) : 180;
				if (on != 0.0f)
				{
					t0 = qc::VR_MeleeArc_Angle(G->cVR_OffHand);
					ternary_77508 = t0;
				}
				else
				{
					ternary_77508 = 180.0f;
				}
				game::self ().set (&qfields::vr_melee_arc, ternary_77508);
				// self.vr_melee_arc_wide = self.vr_melee_wide_seen ? (on ? VR_MeleeArc_Angle(TRUE) : 180) : 0;
				if (E(G->self)->vr_melee_wide_seen != 0.0f)
				{
					if (on != 0.0f)
					{
						t0 = qc::VR_MeleeArc_Angle(G->TRUE_);
						ternary_77509 = t0;
					}
					else
					{
						ternary_77509 = 180.0f;
					}
					ternary_77510 = ternary_77509;
				}
				else
				{
					ternary_77510 = 0.0f;
				}
				game::self ().set (&qfields::vr_melee_arc_wide, ternary_77510);
				// self.vr_melee_reach = on ? VR_MeleeArc_Reach(base) : base;
				if (on != 0.0f)
				{
					t0 = qc::VR_MeleeArc_Reach(base);
					ternary_77511 = t0;
				}
				else
				{
					ternary_77511 = base;
				}
				game::self ().set (&qfields::vr_melee_reach, ternary_77511);
				// if(rule == VR_MELEE_RULE_LEAP || rule == VR_MELEE_RULE_ROUND)
				if ((rule == G->TRUE_) || (rule == G->VR_ATT_DAGGER_))
				{
					// self.vr_melee_arc = 180;
					game::self ().set (&qfields::vr_melee_arc, 180.0f);
					// self.vr_melee_arc_wide = 0;
					game::self ().set (&qfields::vr_melee_arc_wide, 0.0f);
					// self.vr_melee_reach = VR_MeleeRule_Reach(self);
					F(OFS_RETURN) = qc::VR_MeleeRule_Reach(G->self);
					game::self ().set (&qfields::vr_melee_reach, F(OFS_RETURN));
					// else if(rule == VR_MELEE_RULE_SHOVE)
				}
				else if (rule == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
				{
					// self.vr_melee_arc = VR_MeleeArc_ShoveAngle();
					F(OFS_RETURN) = qc::VR_MeleeArc_ShoveAngle();
					game::self ().set (&qfields::vr_melee_arc, F(OFS_RETURN));
					// self.vr_melee_arc_wide = 0;
					game::self ().set (&qfields::vr_melee_arc_wide, 0.0f);
					// self.vr_melee_reach = VR_MeleeRule_Reach(self);
					F(OFS_RETURN) = qc::VR_MeleeRule_Reach(G->self);
					game::self ().set (&qfields::vr_melee_reach, F(OFS_RETURN));
					// else if(self.vr_ag)
				}
				else if (E(G->self)->vr_ag != 0.0f)
				{
					// self.vr_melee_reach = VR_MeleeRule_Reach(self); // (its weapon's: VR_AG_BlowReach)
					F(OFS_RETURN) = qc::VR_MeleeRule_Reach(G->self);
					game::self ().set (&qfields::vr_melee_reach, F(OFS_RETURN));
				}
				// self.vr_melee_shown = time;
				game::self ().set (&qfields::vr_melee_shown, G->time);
				// if(print)
				if (print != 0.0f)
				{
					// self.classname, rule, self.size_x, self.vr_melee_arc, VR_MeleeArc_Angle(TRUE),
					F(OFS_RETURN) = qc::VR_MeleeArc_Angle(G->TRUE_);
					// self.vr_melee_reach, base));
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53857, "meleearc: show %s rule %g width %g arc %.1f wide %.1f reach ..."), QF(E(G->self)->classname), rule, E(G->self)->size.x, E(G->self)->vr_melee_arc, F(OFS_RETURN), E(G->self)->vr_melee_reach, base));
				}
				// self = oself;
				G->self = oself;
			}
			// m = m.chain;
			m = E(m)->chain;
		}
		// }
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// };
}

// fight.qc:494
void VR_MeleeArc_TurnBegin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_TurnBegin, 3);
	const Ent self = game::self ();
	// if(self.vr_melee_turn_time != time)
	if (self->vr_melee_turn_time != G->time)
	{
		// self.vr_melee_turn_time = time;
		self.set (&qfields::vr_melee_turn_time, G->time);
		// self.vr_melee_turn_yaw0 = self.angles_y;
		self.set (&qfields::vr_melee_turn_yaw0, self->angles.y);
	}
	// vr_meleearc_yaw0 = self.vr_melee_turn_yaw0;
	G->vr_meleearc_yaw0 = self->vr_melee_turn_yaw0;
	// };
}

// fight.qc:503
void VR_MeleeArc_TurnEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_TurnEnd, 2);
	const Ent self = game::self ();
	float cap, turn, ternary;
	// float cap = cvar_hget(cvarh_vr_enemy_melee_turn);
	cap = qbi::cvar_hget(G->cvarh_vr_enemy_melee_turn);
	// if(cap <= 0 || !VR_MeleeArc_On())
	if (cap <= 0.0f || !qc::VR_MeleeArc_On())
	{
		// return;
		return;
	}
	// float turn = anglemod(self.angles_y - vr_meleearc_yaw0);
	turn = QBUILTINF(qb::anglemod, self->angles.y - G->vr_meleearc_yaw0);
	// turn = turn > 180 ? turn - 360 : turn;
	if (turn > 180.0f)
	{
		ternary = turn - 360.0f;
	}
	else
	{
		ternary = turn;
	}
	turn = ternary;
	// if(turn > cap)
	if (turn > cap)
	{
		// self.angles_y = anglemod(vr_meleearc_yaw0 + cap);
		QBUILTIN(qb::anglemod, G->vr_meleearc_yaw0 + cap);
		QSETF(G->self, fld::angles_y, 96291, F(OFS_RETURN));
		// };
		return;
	}
	// else if(turn < -cap)
	if (turn < (0.0f - cap))
	{
		// self.angles_y = anglemod(vr_meleearc_yaw0 - cap);
		QBUILTIN(qb::anglemod, G->vr_meleearc_yaw0 - cap);
		QSETF(G->self, fld::angles_y, 96299, F(OFS_RETURN));
	}
	// };
}

// fight.qc:520
void VR_MeleeArc_Face ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Face, 1);
	// void() VR_MeleeArc_Face = { VR_MeleeArc_TurnBegin(); ai_face(); VR_MeleeArc_TurnEnd(); };
	QCPP_CALL(96302, 0, qct::VR_MeleeArc_TurnBegin);
	QCPP_CALL(96303, 0, qct::ai_face);
	QCPP_CALL(96304, 0, qct::VR_MeleeArc_TurnEnd);
}

// fight.qc:523
void ai_charge (float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_charge, 3);
	const Ent self = game::self ();
	glm::vec3 before;
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// VR_MeleeArc_TurnBegin(); // QVR: (melee arc: its turn held, ai_face's and movetogoal's step's)
	qc::VR_MeleeArc_TurnBegin();
	// ai_face();
	qc::ai_face();
	// before = self.origin;
	before = self->origin;
	// movetogoal (d);        // done in C code...
	QBUILTIN(qb::movetogoal, d);
	// VR_MeleeArc_TurnEnd();
	qc::VR_MeleeArc_TurnEnd();
	// VR_MeleeSpace_Step(before);
	qc::VR_MeleeSpace_Step(before);
	// };
}

// fight.qc:538
void VR_MeleeArc_ChargeAhead (float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ChargeAhead, 1);
	const Ent self = game::self ();
	float t0;
	glm::vec3 before;
	// if(!VR_MeleeArc_On())
	t0 = qc::VR_MeleeArc_On();
	if (!QI(t0))
	{
		// ai_charge(d);
		qc::ai_charge(d);
		// return;
		return;
	}
	// self.vr_melee_time = time;
	self.set (&qfields::vr_melee_time, G->time);
	// vector before = self.origin;
	before = self->origin;
	// walkmove(self.angles_y, d);
	QBUILTIN(qb::walkmove, self->angles.y, d);
	// VR_MeleeSpace_Step(before);
	qc::VR_MeleeSpace_Step(before);
	// };
}

// fight.qc:551
void ai_charge_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_charge_side, 4);
	const Ent self = game::self ();
	float heading;
	glm::vec3 dtemp;
	// self.vr_melee_time = time; // QVR: (as ai_charge)
	self.set (&qfields::vr_melee_time, G->time);
	// self.ideal_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(self->enemy))));
	QBUILTIN(qb::vectoyaw, QV(OFS_RETURN) - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// VR_MeleeArc_TurnBegin(); // QVR: (melee arc)
	qc::VR_MeleeArc_TurnBegin();
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// VR_MeleeArc_TurnEnd();
	qc::VR_MeleeArc_TurnEnd();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// dtemp = self.enemy.origin - 30*v_right;
	dtemp = E(self->enemy)->origin - (30.0f * G->v_right);
	// heading = vectoyaw(dtemp - self.origin);
	heading = QBUILTINF(qb::vectoyaw, dtemp - self->origin);
	// dtemp = self.origin;
	dtemp = self->origin;
	// walkmove(heading, 20);
	QBUILTIN(qb::walkmove, heading, 20.0f);
	// VR_MeleeSpace_Step(dtemp);
	qc::VR_MeleeSpace_Step(dtemp);
	// };
}

// fight.qc:580
void ai_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_melee, 2);
	float ldmg;
	int t0;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;        // removed before stroke
		return;
	}
	// self.vr_melee_time = time; // QVR: (as ai_charge)
	game::self ().set (&qfields::vr_melee_time, G->time);
	// if(!VR_MeleeBlow_Near(60, FALSE, FALSE))
	t0 = QI(qc::VR_MeleeBlow_Near(60.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach and melee arc)
		return;
	}
	// ldmg = (random() + random() + random()) * 3;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ldmg = QF(t0) * 3.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ldmg);
	// };
}

// fight.qc:596
void ai_melee_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_melee_side, 2);
	float ldmg;
	int t0;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;        // removed before stroke
		return;
	}
	// ai_charge_side();
	qc::ai_charge_side();
	// if(!VR_MeleeBlow_Near(60, FALSE, TRUE))
	t0 = QI(qc::VR_MeleeBlow_Near(60.0f, G->cVR_OffHand, G->TRUE_));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, then CanDamage)
		return;
	}
	// ldmg = (random() + random() + random()) * 3;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ldmg = QF(t0) * 3.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ldmg);
	// };
}

// fight.qc:622
float SoldierCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SoldierCheckAttack, 6);
	float chance, ternary, t0;
	int targ;
	glm::vec3 spot1, spot2;
	// targ = self.enemy;
	targ = E(G->self)->enemy;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	spot2 = QV(OFS_RETURN) + E(targ)->view_ofs;
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	QBUILTIN(qb::traceline, spot1, spot2, ternary, G->self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return 0.0f;
	}
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent != targ && !qc::VR_Lean_Clear(targ))
	{
		// return FALSE;    // don't have a clear shot
		return 0.0f;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(enemy_range == RANGE_FAR)
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(enemy_range == RANGE_MELEE)
	if (G->enemy_range == G->cVR_OffHand)
	{
		// chance = 0.9;
		chance = 0.899999976f;
		// else if(enemy_range == RANGE_NEAR)
	}
	else if (G->enemy_range == G->TRUE_)
	{
		// chance = 0.4;
		chance = 0.400000006f;
		// else if(enemy_range == RANGE_MID)
	}
	else if (G->enemy_range == G->VR_ATT_DAGGER_)
	{
		// chance = 0.05;
		chance = 0.0500000007f;
		// else
		// chance = 0;
	}
	else
	{
		chance = 0.0f;
		// if(random () < chance)
	}
	t0 = qbi::random() < chance;
	if (QI(t0))
	{
		// self.th_missile();
		QCALLD(E(G->self)->th_missile);
		// SUB_AttackFinished (1 + random());
		qc::SUB_AttackFinished(1.0f + qbi::random());
		// if(random() < 0.3)
		t0 = qbi::random() < 0.300000012f;
		if (QI(t0))
		{
			// self.lefty = !self.lefty;
			game::self ().set (&qfields::lefty, !E(G->self)->lefty);
		}
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// fight.qc:681
float ShamCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShamCheckAttack, 2);
	const Ent self = game::self ();
	float t1 = F(78200); // (read before written on a path: the VM's slot)
	float ternary, t0;
	int targ;
	glm::vec3 spot1, spot2;
	// if(enemy_range == RANGE_MELEE && !VR_NAV_MeleeOff()) // QVR: not at a foe on another level it can walk to
	t0 = G->enemy_range == G->cVR_OffHand;
	if (QI(t0))
	{
		t1 = !qc::VR_NAV_MeleeOff();
	}
	if (t0 && t1)
	{
		// if(CanDamage(self.enemy, self))
		t0 = qc::CanDamage(QI(QF(self->enemy)), G->self) != 0.0f;
		if (QI(t0))
		{
			// self.attack_state = AS_MELEE;
			self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return TRUE;
			return G->TRUE_;
		}
		// if(time < self.attack_finished)
	}
	if (G->time < self->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!enemy_vis)
	if (!QI(G->enemy_vis))
	{
		// return FALSE;
		return 0.0f;
	}
	// targ = self.enemy;
	targ = self->enemy;
	// spot1 = self.origin + self.view_ofs;
	spot1 = self->origin + self->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	spot2 = QV(OFS_RETURN) + E(targ)->view_ofs;
	// if(vlen(spot1 - spot2) > 600)
	t0 = qbi::vlen(spot1 - spot2) > 600.0f;
	if (QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (self->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	QBUILTIN(qb::traceline, spot1, spot2, ternary, G->self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return 0.0f;
	}
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent != targ && !qc::VR_Lean_Clear(targ))
	{
		// return FALSE;    // don't have a clear shot
		return 0.0f;
	}
	// if(enemy_range == RANGE_FAR)
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// self.attack_state = AS_MISSILE;
	self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::SUB_AttackFinished(2.0f + t0);
	// return TRUE;
	return G->TRUE_;
}

// fight.qc:739
float OgreCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OgreCheckAttack, 2);
	const Ent self = game::self ();
	[[maybe_unused]] float chance;
	float t1 = F(78200); // (read before written on a path: the VM's slot)
	float ternary, t0;
	int targ;
	glm::vec3 spot1, spot2;
	// if(enemy_range == RANGE_MELEE && !VR_NAV_MeleeOff()) // QVR: not at a foe on another level it can walk to
	t0 = G->enemy_range == G->cVR_OffHand;
	if (QI(t0))
	{
		t1 = !qc::VR_NAV_MeleeOff();
	}
	if (t0 && t1)
	{
		// if(CanDamage(self.enemy, self))
		t0 = qc::CanDamage(QI(QF(self->enemy)), G->self) != 0.0f;
		if (QI(t0))
		{
			// self.attack_state = AS_MELEE;
			self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return TRUE;
			return G->TRUE_;
		}
		// if(time < self.attack_finished)
	}
	if (G->time < self->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!enemy_vis)
	if (!QI(G->enemy_vis))
	{
		// return FALSE;
		return 0.0f;
	}
	// targ = self.enemy;
	targ = self->enemy;
	// spot1 = self.origin + self.view_ofs;
	spot1 = self->origin + self->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	spot2 = QV(OFS_RETURN) + E(targ)->view_ofs;
	// traceline(spot1, spot2, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	if (self->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	QBUILTIN(qb::traceline, spot1, spot2, ternary, G->self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return 0.0f;
	}
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent != targ && !qc::VR_Lean_Clear(targ))
	{
		// return FALSE;    // don't have a clear shot
		return 0.0f;
	}
	// if(time < self.attack_finished)
	if (G->time < self->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(enemy_range == RANGE_FAR)
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// else if(enemy_range == RANGE_NEAR)
	if (G->enemy_range == G->TRUE_)
	{
		// chance = 0.10;
		chance = 0.100000001f;
		// else if(enemy_range == RANGE_MID)
	}
	else if (G->enemy_range == G->VR_ATT_DAGGER_)
	{
		// chance = 0.05;
		chance = 0.0500000007f;
		// else
		// chance = 0;
	}
	else
	{
		chance = 0.0f;
		// self.attack_state = AS_MISSILE;
	}
	self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::SUB_AttackFinished(1.0f + t0);
	// return TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void knight_attack ()
{
	float *const qg = qcvm->globals;
	qc::knight_attack ();
	QCPP_DONEG();
}
void CheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::CheckAttack ();
}
void ai_face ()
{
	float *const qg = qcvm->globals;
	qc::ai_face ();
	QCPP_DONEG();
}
void VR_MeleeSpace_Sq ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeSpace_Sq (F(OFS_PARM0));
}
void VR_MeleeSpace_Gap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeSpace_Gap (QV(OFS_PARM0), QV(OFS_PARM1));
}
void VR_MeleeSpace_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_MeleeSpace_Step (QV(OFS_PARM0));
	QCPP_DONEG();
}
void VR_MeleeArc_On ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeArc_On ();
}
void VR_MeleeArc_Kind ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_MeleeArc_Kind ();
	QSETV(OFS_RETURN, r);
}
void VR_MeleeArc_SizeMore ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeArc_SizeMore ();
}
void VR_MeleeArc_Angle ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeArc_Angle (F(OFS_PARM0));
}
void VR_MeleeArc_Reach ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeArc_Reach (F(OFS_PARM0));
}
void VR_MeleeReach ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeReach (F(OFS_PARM0));
}
void VR_MeleeArc_Off ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeArc_Off ();
}
void VR_MeleeArc_Hits ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeArc_Hits (F(OFS_PARM0));
}
void VR_MeleeBlow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeBlow (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_MeleeBlow_Near ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeBlow_Near (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_MeleeBlow_Radius ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeBlow_Radius (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_MeleeBlow_Leap ()
{
	float *const qg = qcvm->globals;
	qc::VR_MeleeBlow_Leap ();
	QCPP_DONEG();
}
void VR_MeleeArc_ShoveAngle ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeArc_ShoveAngle ();
}
void VR_MeleeArc_Launch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MeleeArc_Launch ();
}
void VR_MeleeArc_ShowFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_MeleeArc_ShowFrame ();
	QCPP_DONEG();
}
void VR_MeleeArc_TurnBegin ()
{
	float *const qg = qcvm->globals;
	qc::VR_MeleeArc_TurnBegin ();
	QCPP_DONEG();
}
void VR_MeleeArc_TurnEnd ()
{
	float *const qg = qcvm->globals;
	qc::VR_MeleeArc_TurnEnd ();
	QCPP_DONEG();
}
void VR_MeleeArc_Face ()
{
	float *const qg = qcvm->globals;
	qc::VR_MeleeArc_Face ();
	QCPP_DONEG();
}
void ai_charge ()
{
	float *const qg = qcvm->globals;
	qc::ai_charge (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_MeleeArc_ChargeAhead ()
{
	float *const qg = qcvm->globals;
	qc::VR_MeleeArc_ChargeAhead (F(OFS_PARM0));
	QCPP_DONEG();
}
void ai_charge_side ()
{
	float *const qg = qcvm->globals;
	qc::ai_charge_side ();
	QCPP_DONEG();
}
void ai_melee ()
{
	float *const qg = qcvm->globals;
	qc::ai_melee ();
	QCPP_DONEG();
}
void ai_melee_side ()
{
	float *const qg = qcvm->globals;
	qc::ai_melee_side ();
	QCPP_DONEG();
}
void SoldierCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::SoldierCheckAttack ();
}
void ShamCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ShamCheckAttack ();
}
void OgreCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::OgreCheckAttack ();
}
} // namespace qct
