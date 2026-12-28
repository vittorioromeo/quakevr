// fight.cpp -- the game code of QuakeC's fight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/orig_mon_knight.h"
#include "decls/vr.h"
#include "gview/fight.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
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
constexpr int knight_runatk1 = 5534;
constexpr int knight_atk1 = 5545;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm lands {53852}; // "lands"
constexpr game::StrImm meleearc_s_blow_0f_deg_off {53851}; // "meleearc: %s blow %.0f deg off (arc %.0f, reach %.0f): %s\n"
constexpr game::StrImm meleearc_s_blow_all_round_0f {53855}; // "meleearc: %s blow all round (%.0f units, reach %.0f): %s\n"
constexpr game::StrImm meleearc_s_blow_out_of_reach {53854}; // "meleearc: %s blow out of reach (%.0f units, reach %.0f): ..."
constexpr game::StrImm meleearc_s_leap_lands_touch_nl {53856}; // "meleearc: %s leap lands (touch)\n"
constexpr game::StrImm meleearc_show_s_rule_g_width {53857}; // "meleearc: show %s rule %g width %g arc %.1f wide %.1f rea..."
constexpr game::StrImm misses {53853}; // "misses"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// fight.qc:17
void knight_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::knight_attack);
	glm::vec3 v0 = E (self->enemy)->origin;
	v0 = v0 + E (self->enemy)->view_ofs;
	float len = qbi::vlen (v0 - (self->origin + self->view_ofs));
	if (len < 80.0f)
	{
		game::playFrame (game::Fn (fnum::knight_atk1), self);
		return;
	}
	game::playFrame (game::Fn (fnum::knight_runatk1), self);
}

// fight.qc:40
float CheckAttack ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: CheckAttack");
	QCPP_VM ();
	const FnFrame frame (fnum::CheckAttack);
	float chance, ternary;
	int targ = E (G->self)->enemy.ofs ();
	glm::vec3 spot1 = E (G->self)->origin + E (G->self)->view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (targ)));
	glm::vec3 spot2 = QV (OFS_RETURN) + E (targ)->view_ofs;
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary = MOVE_PORTALS;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::traceline (spot1, spot2, ternary, G->self);
	// (QVR: or seen leaning: vr_leanaim.qc)
	if ((G->trace_ent.ofs () != targ) && !E (G->self)->charmed && !qc::VR_Lean_Clear (game::self (), Ent (targ)))
	{
		// don't have a clear shot
		return 0.0f;
	}
	if (G->trace_inopen && G->trace_inwater)
	{
		// sight line crossed contents
		return 0.0f;
	}
	// QVR: not at a foe on another level it can walk to
	if ((G->enemy_range == qk::RANGE_MELEE) && !qc::VR_NAV_MeleeOff (game::self ()))
	{
		if (E (G->self)->th_melee)
		{
			if (!QI (qc::VR_MeleeArc_Launch (game::self ())))
			{
				// QVR: facing away: it turns first (ai_run_melee; melee arc)
				game::self ().set (&qfields::attack_state, qk::AS_MELEE);
				return 1.0f;
			}
			// VR: one attack's blows, one parry (combat.qc VR_Parry)
			game::self ().set (&qfields::vr_melee_begun, G->time);
			G->vr_melee_begun_last = G->time;
			// (an armed one: its layer's, vr_agknight)
			if (QCPP_SEQ (E (G->self)->classname, qstr::monster_knight) && !E (G->self)->vr_ag)
			{
				qc::knight_attack (game::self ());
				return 1.0f;
			}
			QCALLD (E (G->self)->th_melee);
			return 1.0f;
		}
	}
	if (!E (G->self)->th_missile)
	{
		return 0.0f;
	}
	if (G->time < E (G->self)->attack_finished)
	{
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_FAR)
	{
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_MELEE)
	{
		chance = 0.899999976f;
		game::self ().set (&qfields::attack_finished, 0.0f);
	}
	else if (G->enemy_range == qk::RANGE_NEAR)
	{
		if (E (G->self)->th_melee)
		{
			chance = 0.200000003f;
		}
		else
		{
			chance = 0.400000006f;
		}
	}
	else if (G->enemy_range == qk::RANGE_MID)
	{
		if (E (G->self)->th_melee)
		{
			chance = 0.0500000007f;
		}
		else
		{
			chance = 0.100000001f;
		}
	}
	else
	{
		chance = 0.0f;
	}
	if (qbi::random () < chance)
	{
		QCALLD (E (G->self)->th_missile);
		qc::SUB_AttackFinished (game::self (), 2.0f * qbi::random ());
		return 1.0f;
	}
	return 0.0f;
}

// fight.qc:130
void ai_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_face);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	self.set (&qfields::ideal_yaw, bi::vectoyaw (QV (OFS_RETURN) - self->origin));
	bi::ChangeYaw ();
}

// fight.qc:154
float VR_MeleeSpace_Sq (float d)
{
	const FnFrame frame (fnum::VR_MeleeSpace_Sq);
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
float VR_MeleeSpace_Gap (Ent self, glm::vec3 h, glm::vec3 o)
{
	const FnFrame frame (fnum::VR_MeleeSpace_Gap);
	float ternary, ternary_77510, ternary_77511;
	float lo = (o.x + self->mins.x) - h.x;
	float hi = h.x - (o.x + self->maxs.x);
	if (lo > hi)
	{
		ternary = lo;
	}
	else
	{
		ternary = hi;
	}
	float dx = ternary;
	lo = (o.y + self->mins.y) - h.y;
	hi = h.y - (o.y + self->maxs.y);
	if (lo > hi)
	{
		ternary_77510 = lo;
	}
	else
	{
		ternary_77510 = hi;
	}
	float dy = ternary_77510;
	if ((dx > 0.0f) || (dy > 0.0f))
	{
		if (dx < 0.0f)
		{
			dx = 0.0f;
		}
		if (dy < 0.0f)
		{
			dy = 0.0f;
		}
		return (dx * dx) + (dy * dy);
	}
	if (dx > dy)
	{
		ternary_77511 = dx;
	}
	else
	{
		ternary_77511 = dy;
	}
	return qc::VR_MeleeSpace_Sq (ternary_77511);
}

// fight.qc:175
void VR_MeleeSpace_Step (Ent self, glm::vec3 before)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeSpace_Step);
	int p = self->enemy.ofs ();
	float space = qbi::cvar_hget (G->cvarh_vr_enemy_melee_space);
	if ((space <= 0.0f) || QCPP_ENOT (p) || !(float)((int)E (p)->flags & (int)qk::FL_CLIENT) || qveq (self->origin, before))
	{
		return;
	}
	glm::vec3 h = E (p)->headpos;
	if (qveq (h, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		h = E (p)->origin + E (p)->view_ofs;
	}
	if ((h.z < self->absmin.z) || (E (p)->absmin.z > self->absmax.z))
	{
		// (over it or under it)
		return;
	}
	float keep = qc::VR_MeleeSpace_Gap (self, h, before);
	if (keep > (space * space))
	{
		keep = space * space;
	}
	if (qc::VR_MeleeSpace_Gap (self, h, self->origin) >= keep)
	{
		return;
	}
	glm::vec3 way = self->origin - before;
	// the most of the step that keeps it (bisected)
	float lo = 0.0f;
	float hi = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 6.0f))
	{
		float f = (lo + hi) * 0.5f;
		if (qc::VR_MeleeSpace_Gap (self, h, before + (way * f)) >= keep)
		{
			lo = f;
		}
		else
		{
			hi = f;
		}
		i = i + 1.0f;
	}
	bi::setorigin (self, before + (way * lo));
}

// fight.qc:228
float VR_MeleeArc_On (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_On);
	return qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc) && self->enemy.bits () &&
	       (float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT);
}

// fight.qc:237
glm::vec3 VR_MeleeArc_Kind (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Kind);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_enemy_melee_kind)))
	{
		return glm::vec3 (1.0f, 1.0f, 0.0f);
	}
	if (G->vr_meleearc_shove != 0.0f)
	{
		// (a shove: 60 deg at the 65 arc)
		glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_enemy_melee_kind_shove);
		return v0 + glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	if (QCPP_SEQ (self->classname, qstr::monster_knight))
	{
		return glm::vec3 (0.850000024f, 1.0f, 0.0f);
	}
	return glm::vec3 (1.0f, 1.0f, 0.0f);
}

// fight.qc:256
float VR_MeleeArc_SizeMore (Ent self)
{
	const FnFrame frame (fnum::VR_MeleeArc_SizeMore);
	float ternary, ternary_77501;
	float s = self->size.x / 24.0f;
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
float VR_MeleeArc_Angle (Ent self, float wide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Angle);
	glm::vec3 kind = qc::VR_MeleeArc_Kind (self);
	float t0 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_angle);
	float t1 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_size);
	float a = t0 * (1.0f + (t1 * qc::VR_MeleeArc_SizeMore (self)));
	a = (a * kind.x) + (wide != 0.0f ? qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_wide) : 0.0f);
	if (a < 0.0f)
	{
		return 0.0f;
	}
	return a > 180.0f ? 180.0f : a;
}

// fight.qc:270
float VR_MeleeArc_Reach (Ent self, float base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Reach);
	glm::vec3 kind = qc::VR_MeleeArc_Kind (self);
	float t0 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_reach_size);
	float r = (base * (1.0f + (t0 * qc::VR_MeleeArc_SizeMore (self)))) * kind.y;
	if (r < 0.0f)
	{
		return 0.0f;
	}
	return r;
}

// fight.qc:279
float VR_MeleeReach (Ent self, float base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeReach);
	G->vr_meleearc_reach_base = base;
	G->vr_meleearc_reach_of = self;
	if (!QI (self->vr_melee_reach_base))
	{
		// (until its first blow, for Show Melee Arcs)
		self.set (&qfields::vr_melee_reach_base, base);
	}
	if (qc::VR_MeleeArc_On (self) != 0.0f)
	{
		return qc::VR_MeleeArc_Reach (self, base);
	}
	return base;
}

// fight.qc:291
float VR_MeleeArc_Off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Off);
	float ternary;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	glm::vec3 d = QV (OFS_RETURN) - self->origin;
	d.z = 0.0f;
	if (qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return 0.0f;
	}
	float a = bi::anglemod (bi::vectoyaw (d) - self->angles.y);
	if (a > 180.0f)
	{
		ternary = 360.0f - a;
		return ternary;
	}
	ternary = a;
	return ternary;
}

// fight.qc:304
float VR_MeleeArc_Hits (Ent self, float wide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Hits);
	float ternary_77504;
	if (!self->enemy)
	{
		return 1.0f;
	}
	float on = qc::VR_MeleeArc_On (self);
	float off = qc::VR_MeleeArc_Off (self);
	float arc = qc::VR_MeleeArc_Angle (self, wide);
	G->vr_meleearc_last_off = off;
	G->vr_meleearc_last_time = G->time;
	int ternary = on != 0.0f ? QI (off <= arc) : QI (1.0f);
	G->vr_meleearc_last_hit = QF (ternary);
	// (its blows' reach, for Show Melee Arcs)
	self.set (&qfields::vr_melee_reach_base, G->vr_meleearc_reach_base);
	if (wide != 0.0f)
	{
		self.set (&qfields::vr_melee_wide_seen, 1.0f);
	}
	int t0 = QI (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_debug));
	float t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT);
	}
	if (QF (t0) && t1)
	{
		if (on != 0.0f)
		{
			t0 = QI (qc::VR_MeleeArc_Reach (self, G->vr_meleearc_reach_base));
			ternary_77504 = QF (t0);
		}
		else
		{
			ternary_77504 = G->vr_meleearc_reach_base;
		}
		bi::bprint (bi::sprintf (qstr::meleearc_s_blow_0f_deg_off,
		                         self->classname.bits (),
		                         off,
		                         arc,
		                         ternary_77504,
		                         G->vr_meleearc_last_hit != 0.0f ? qstr::lands.id () : qstr::misses.id ()));
	}
	return G->vr_meleearc_last_hit;
}

// fight.qc:335
float VR_MeleeBlow (Ent self, float inreach, float wide, float los)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeBlow);
	float ternary_77504;
	int t0;
	if (!self->enemy)
	{
		return inreach;
	}
	float base = G->vr_meleearc_reach_of == self ? G->vr_meleearc_reach_base : self->vr_melee_reach_base;
	if (qc::VR_MeleeArc_On (self) != 0.0f)
	{
		t0 = QI (qc::VR_MeleeArc_Reach (self, base));
		ternary_77504 = QF (t0);
	}
	else
	{
		ternary_77504 = base;
	}
	self.set (&qfields::vr_melee_blow_reach, ternary_77504);
	self.set (&qfields::vr_melee_blow_time, G->time);
	if (!QI (inreach))
	{
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_debug));
		float t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT);
		}
		if (QF (t0) && t1)
		{
			float t90 = qbi::vlen (E (self->enemy)->origin - self->origin);
			bi::bprint (
			    bi::sprintf (qstr::meleearc_s_blow_out_of_reach, self->classname.bits (), t90, self->vr_melee_blow_reach));
		}
		return 0.0f;
	}
	// (VR_MeleeArc_Hits: its own)
	G->vr_meleearc_reach_base = base;
	if (!QI (qc::VR_MeleeArc_Hits (self, wide)))
	{
		return 0.0f;
	}
	return !los || qc::CanDamage (self, self->enemy, self);
}

// fight.qc:362
float VR_MeleeBlow_Near (Ent self, float base, float wide, float los)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeBlow_Near);
	if (!self->enemy)
	{
		return 0.0f;
	}
	int t0 = QI (qbi::vlen (E (self->enemy)->origin - self->origin));
	return qc::VR_MeleeBlow (self, float (QF (t0) <= qc::VR_MeleeReach (self, base)), wide, los);
}

// fight.qc:373
float VR_MeleeBlow_Radius (Ent self, float dist, float reach)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeBlow_Radius);
	self.set (&qfields::vr_melee_blow_reach, reach);
	self.set (&qfields::vr_melee_blow_time, G->time);
	float lands = dist <= reach;
	if (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_debug) && self->enemy.bits () &&
	    (float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT))
	{
		bi::bprint (bi::sprintf (qstr::meleearc_s_blow_all_round_0f,
		                         self->classname.bits (),
		                         dist,
		                         reach,
		                         lands != 0.0f ? qstr::lands.id () : qstr::misses.id ()));
	}
	return lands;
}

// fight.qc:387
void VR_MeleeBlow_Leap (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeBlow_Leap);
	if ((qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_debug) && G->other.bits ()) &&
	    (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT))
	{
		bi::bprint (bi::sprintf (qstr::meleearc_s_leap_lands_touch_nl, self->classname.bits ()));
	}
}

// fight.qc:397
float VR_MeleeArc_ShoveAngle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ShoveAngle);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc)))
	{
		return 60.0f;
	}
	G->vr_meleearc_shove = 1.0f;
	float a = qc::VR_MeleeArc_Angle (game::self (), 0.0f);
	G->vr_meleearc_shove = 0.0f;
	return a;
}

// fight.qc:410
float VR_MeleeArc_Launch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Launch);
	float t1 = F (77500); // (read before written on a path: the VM's slot)
	float t0 = !qc::VR_MeleeArc_On (self);
	if (!QI (t0))
	{
		t1 = qc::VR_MeleeArc_Off (self);
		t1 = t1 <= qc::VR_MeleeArc_Angle (self, 0.0f);
	}
	return t0 || t1;
}

// fight.qc:426
void VR_MeleeArc_ShowFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ShowFrame);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_show)))
	{
		return;
	}
	float print = (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_show) >= 2.0f) &&
	              (G->time >= (G->vr_meleearc_show_print + 1.0f));
	if (print != 0.0f)
	{
		G->vr_meleearc_show_print = G->time;
	}
	int oself = G->self.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		RadiusList inRange (E (p)->origin, 600.0f);
		int m = inRange.next ();
		while (frame.turn () && m)
		{
			float rule = -1.0f;
			float t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
			if (t0 && (t0 != 0.0f) && (E (m)->health > 0.0f) && (E (m)->enemy.ofs () == p))
			{
				rule = qc::VR_MeleeRule_Of (Ent (m));
			}
			if (rule >= 0.0f)
			{
				G->self = Ent (m);
				float base = E (G->self)->vr_melee_reach_base != 0.0f ? E (G->self)->vr_melee_reach_base
				                                                      : (E (G->self)->size.x > 24.0f ? 100.0f : 60.0f);
				float on = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc);
				game::self ().set (&qfields::vr_melee_rule, rule);
				float ternary_77508 = on != 0.0f ? qc::VR_MeleeArc_Angle (game::self (), 0.0f) : 180.0f;
				game::self ().set (&qfields::vr_melee_arc, ternary_77508);
				float ternary_77510 = E (G->self)->vr_melee_wide_seen != 0.0f
				                          ? (on != 0.0f ? qc::VR_MeleeArc_Angle (game::self (), 1.0f) : 180.0f)
				                          : 0.0f;
				game::self ().set (&qfields::vr_melee_arc_wide, ternary_77510);
				float ternary_77511 = on != 0.0f ? qc::VR_MeleeArc_Reach (game::self (), base) : base;
				game::self ().set (&qfields::vr_melee_reach, ternary_77511);
				if ((rule == qk::VR_MELEE_RULE_LEAP) || (rule == qk::VR_MELEE_RULE_ROUND))
				{
					game::self ().set (&qfields::vr_melee_arc, 180.0f);
					game::self ().set (&qfields::vr_melee_arc_wide, 0.0f);
					float t90 = qc::VR_MeleeRule_Reach (G->self);
					game::self ().set (&qfields::vr_melee_reach, t90);
				}
				else if (rule == qk::VR_MELEE_RULE_SHOVE)
				{
					float t91 = qc::VR_MeleeArc_ShoveAngle ();
					game::self ().set (&qfields::vr_melee_arc, t91);
					game::self ().set (&qfields::vr_melee_arc_wide, 0.0f);
					float t92 = qc::VR_MeleeRule_Reach (G->self);
					game::self ().set (&qfields::vr_melee_reach, t92);
				}
				else if (E (G->self)->vr_ag != 0.0f)
				{
					// (its weapon's: VR_AG_BlowReach)
					float t93 = qc::VR_MeleeRule_Reach (G->self);
					game::self ().set (&qfields::vr_melee_reach, t93);
				}
				game::self ().set (&qfields::vr_melee_shown, G->time);
				if (print != 0.0f)
				{
					float t94 = qc::VR_MeleeArc_Angle (game::self (), 1.0f);
					bi::bprint (bi::sprintf (qstr::meleearc_show_s_rule_g_width,
					                         E (G->self)->classname.bits (),
					                         rule,
					                         E (G->self)->size.x,
					                         E (G->self)->vr_melee_arc,
					                         t94,
					                         E (G->self)->vr_melee_reach,
					                         base));
				}
				G->self = Ent (oself);
			}
			m = inRange.next ();
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// fight.qc:494
void VR_MeleeArc_TurnBegin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_TurnBegin);
	if (self->vr_melee_turn_time != G->time)
	{
		self.set (&qfields::vr_melee_turn_time, G->time);
		self.set (&qfields::vr_melee_turn_yaw0, self->angles.y);
	}
	G->vr_meleearc_yaw0 = self->vr_melee_turn_yaw0;
}

// fight.qc:503
void VR_MeleeArc_TurnEnd (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_TurnEnd);
	float ternary;
	float cap = qbi::cvar_hget (G->cvarh_vr_enemy_melee_turn);
	if (cap <= 0.0f || !qc::VR_MeleeArc_On (self))
	{
		return;
	}
	float turn = bi::anglemod (self->angles.y - G->vr_meleearc_yaw0);
	if (turn > 180.0f)
	{
		ternary = turn - 360.0f;
	}
	else
	{
		ternary = turn;
	}
	turn = ternary;
	if (turn > cap)
	{
		bi::anglemod (G->vr_meleearc_yaw0 + cap);
		QSETF (self, fld::angles_y, 96291, F (OFS_RETURN));
		return;
	}
	if (turn < (0.0f - cap))
	{
		bi::anglemod (G->vr_meleearc_yaw0 - cap);
		QSETF (self, fld::angles_y, 96299, F (OFS_RETURN));
	}
}

// fight.qc:520
void VR_MeleeArc_Face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Face);
	// void() VR_MeleeArc_Face = { VR_MeleeArc_TurnBegin(); ai_face(); VR_MeleeArc_TurnEnd(); };
	qc::VR_MeleeArc_TurnBegin (self);
	qc::ai_face (self);
	qc::VR_MeleeArc_TurnEnd (self);
}

// fight.qc:523
void ai_charge (Ent self, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_charge);
	// QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// QVR: (melee arc: its turn held, ai_face's and movetogoal's step's)
	qc::VR_MeleeArc_TurnBegin (self);
	qc::ai_face (self);
	glm::vec3 before = self->origin;
	// done in C code...
	bi::movetogoal (d);
	qc::VR_MeleeArc_TurnEnd (self);
	qc::VR_MeleeSpace_Step (self, before);
}

// fight.qc:538
void VR_MeleeArc_ChargeAhead (Ent self, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ChargeAhead);
	if (!QI (qc::VR_MeleeArc_On (self)))
	{
		qc::ai_charge (self, d);
		return;
	}
	self.set (&qfields::vr_melee_time, G->time);
	glm::vec3 before = self->origin;
	bi::walkmove (self->angles.y, d);
	qc::VR_MeleeSpace_Step (self, before);
}

// fight.qc:551
void ai_charge_side (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_charge_side);
	// QVR: (as ai_charge)
	self.set (&qfields::vr_melee_time, G->time);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	self.set (&qfields::ideal_yaw, bi::vectoyaw (QV (OFS_RETURN) - self->origin));
	// QVR: (melee arc)
	qc::VR_MeleeArc_TurnBegin (self);
	bi::ChangeYaw ();
	qc::VR_MeleeArc_TurnEnd (self);
	bi::makevectors (self->angles);
	glm::vec3 dtemp = E (self->enemy)->origin - (30.0f * G->v_right);
	float heading = bi::vectoyaw (dtemp - self->origin);
	dtemp = self->origin;
	bi::walkmove (heading, 20.0f);
	qc::VR_MeleeSpace_Step (self, dtemp);
}

// fight.qc:580
void ai_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_melee);
	if (!E (G->self)->enemy)
	{
		// removed before stroke
		return;
	}
	// QVR: (as ai_charge)
	game::self ().set (&qfields::vr_melee_time, G->time);
	if (!QI (qc::VR_MeleeBlow_Near (game::self (), 60.0f, 0.0f, 0.0f)))
	{
		// QVR: (reach and melee arc)
		return;
	}
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float ldmg = (QF (t0) + qbi::random ()) * 3.0f;
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
}

// fight.qc:596
void ai_melee_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_melee_side);
	if (!E (G->self)->enemy)
	{
		// removed before stroke
		return;
	}
	qc::ai_charge_side (game::self ());
	if (!QI (qc::VR_MeleeBlow_Near (game::self (), 60.0f, 0.0f, 1.0f)))
	{
		// QVR: (reach, melee arc, then CanDamage)
		return;
	}
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float ldmg = (QF (t0) + qbi::random ()) * 3.0f;
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
}

// fight.qc:622
float SoldierCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SoldierCheckAttack);
	float chance, ternary;
	int targ = E (G->self)->enemy.ofs ();
	glm::vec3 spot1 = E (G->self)->origin + E (G->self)->view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (targ)));
	glm::vec3 spot2 = QV (OFS_RETURN) + E (targ)->view_ofs;
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary = MOVE_PORTALS;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::traceline (spot1, spot2, ternary, G->self);
	if (G->trace_inopen && G->trace_inwater)
	{
		// sight line crossed contents
		return 0.0f;
	}
	// (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent.ofs () != targ && !qc::VR_Lean_Clear (game::self (), Ent (targ)))
	{
		// don't have a clear shot
		return 0.0f;
	}
	if (G->time < E (G->self)->attack_finished)
	{
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_FAR)
	{
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_MELEE)
	{
		chance = 0.899999976f;
	}
	else if (G->enemy_range == qk::RANGE_NEAR)
	{
		chance = 0.400000006f;
	}
	else if (G->enemy_range == qk::RANGE_MID)
	{
		chance = 0.0500000007f;
	}
	else
	{
		chance = 0.0f;
	}
	if (qbi::random () < chance)
	{
		QCALLD (E (G->self)->th_missile);
		qc::SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
		if (qbi::random () < 0.300000012f)
		{
			game::self ().set (&qfields::lefty, !E (G->self)->lefty);
		}
		return 1.0f;
	}
	return 0.0f;
}

// fight.qc:681
float ShamCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShamCheckAttack);
	float ternary;
	// QVR: not at a foe on another level it can walk to
	if ((G->enemy_range == qk::RANGE_MELEE) && !qc::VR_NAV_MeleeOff (self))
	{
		if (qc::CanDamage (self, self->enemy, self) != 0.0f)
		{
			self.set (&qfields::attack_state, qk::AS_MELEE);
			return 1.0f;
		}
	}
	if (G->time < self->attack_finished)
	{
		return 0.0f;
	}
	if (!QI (G->enemy_vis))
	{
		return 0.0f;
	}
	int targ = self->enemy.ofs ();
	glm::vec3 spot1 = self->origin + self->view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, Ent (targ)));
	glm::vec3 spot2 = QV (OFS_RETURN) + E (targ)->view_ofs;
	if (qbi::vlen (spot1 - spot2) > 600.0f)
	{
		return 0.0f;
	}
	if (self->vr_ai_gate > 0.0f)
	{
		ternary = MOVE_PORTALS;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::traceline (spot1, spot2, ternary, self);
	if (G->trace_inopen && G->trace_inwater)
	{
		// sight line crossed contents
		return 0.0f;
	}
	// (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent.ofs () != targ && !qc::VR_Lean_Clear (self, Ent (targ)))
	{
		// don't have a clear shot
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_FAR)
	{
		return 0.0f;
	}
	self.set (&qfields::attack_state, qk::AS_MISSILE);
	qc::SUB_AttackFinished (self, 2.0f + (2.0f * qbi::random ()));
	return 1.0f;
}

// fight.qc:739
float OgreCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::OgreCheckAttack);
	[[maybe_unused]] float chance;
	float ternary;
	// QVR: not at a foe on another level it can walk to
	if ((G->enemy_range == qk::RANGE_MELEE) && !qc::VR_NAV_MeleeOff (self))
	{
		if (qc::CanDamage (self, self->enemy, self) != 0.0f)
		{
			self.set (&qfields::attack_state, qk::AS_MELEE);
			return 1.0f;
		}
	}
	if (G->time < self->attack_finished)
	{
		return 0.0f;
	}
	if (!QI (G->enemy_vis))
	{
		return 0.0f;
	}
	int targ = self->enemy.ofs ();
	glm::vec3 spot1 = self->origin + self->view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, Ent (targ)));
	glm::vec3 spot2 = QV (OFS_RETURN) + E (targ)->view_ofs;
	if (self->vr_ai_gate > 0.0f)
	{
		ternary = MOVE_PORTALS;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::traceline (spot1, spot2, ternary, self);
	if (G->trace_inopen && G->trace_inwater)
	{
		// sight line crossed contents
		return 0.0f;
	}
	// (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent.ofs () != targ && !qc::VR_Lean_Clear (self, Ent (targ)))
	{
		// don't have a clear shot
		return 0.0f;
	}
	if (G->time < self->attack_finished)
	{
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_FAR)
	{
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_NEAR)
	{
		chance = 0.100000001f;
	}
	else if (G->enemy_range == qk::RANGE_MID)
	{
		chance = 0.0500000007f;
	}
	else
	{
		chance = 0.0f;
	}
	self.set (&qfields::attack_state, qk::AS_MISSILE);
	qc::SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
