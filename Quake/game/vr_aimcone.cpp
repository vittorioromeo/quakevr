// vr_aimcone.cpp -- the game code of QuakeC's vr_aimcone.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_aimcone.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AimCone_Shooter = 771;
constexpr int VR_AimCone_Kind = 772;
constexpr int VR_AimCone_On = 773;
constexpr int VR_AimCone_Angle = 774;
constexpr int VR_AimCone_Fire = 775;
constexpr int VR_AimCone_Yaw = 776;
constexpr int VR_AimCone_Off = 777;
constexpr int VR_AimCone_Bend = 778;
constexpr int VR_AimCone_Wait = 779;
constexpr int VR_AimCone_HoldThink = 780;
constexpr int VR_AimCone_ShowFrame = 781;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm aimcone_s_at_v_shot_0f {53871}; // "aimcone: %s at %v shot %.0f deg off (aim %.0f, fire %.0f;..."
constexpr game::StrImm aimcone_s_waited_2f_s_him {53873}; // "aimcone: %s waited %.2f s: him %.0f deg off\n"
constexpr game::StrImm aimcone_s_waits_him_0f_deg {53872}; // "aimcone: %s waits: him %.0f deg off (fire %.0f)\n"
constexpr game::StrImm aimcone_show_s_kind_g_aim {53874}; // "aimcone: show %s kind %g aim %.0f fire %.0f him %.0f deg ..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_armagon {53658}; // "monster_armagon"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_death_knight {53865}; // "monster_death_knight"
constexpr game::StrImm monster_dknight {53864}; // "monster_dknight"
constexpr game::StrImm monster_dknightghost {53866}; // "monster_dknightghost"
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_golem {53867}; // "monster_golem"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_hell_pointknight {53863}; // "monster_hell_pointknight"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_morph {53776}; // "monster_morph"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm monster_ogre_rocket {53870}; // "monster_ogre_rocket"
constexpr game::StrImm monster_oldone {53858}; // "monster_oldone"
constexpr game::StrImm monster_oldone_new {53860}; // "monster_oldone_new"
constexpr game::StrImm monster_orb {53627}; // "monster_orb"
constexpr game::StrImm monster_ranged_knight {53640}; // "monster_ranged_knight"
constexpr game::StrImm monster_scourge {53656}; // "monster_scourge"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_shub_eye {53861}; // "monster_shub_eye"
constexpr game::StrImm monster_shub_seeker {53862}; // "monster_shub_seeker"
constexpr game::StrImm monster_skullwiz {53868}; // "monster_skullwiz"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm monster_super_wrath {53774}; // "monster_super_wrath"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_wraith {53869}; // "monster_wraith"
constexpr game::StrImm monster_wrath {53644}; // "monster_wrath"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm waiting {53875}; // " (waiting)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_aimcone.qc:27
Ent VR_AimCone_Shooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Shooter);
	int t1 = I (78200); // (read before written on a path: the VM's slot)
	if ((float)((int)self->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		return self;
	}
	float t0 = self->owner.bits ();
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (self->owner)->flags & (int)qk::FL_MONSTER));
	}
	if (t0 && QF (t1))
	{
		return self->owner;
	}
	return G->world;
}

// vr_aimcone.qc:41
float VR_AimCone_Kind (Ent m, float site)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Kind);
	int c = E (m)->classname.id ();
	float t0 = QCPP_SEQ (c, qstr::monster_boss) || QCPP_SEQ (c, qstr::monster_oldone) ||
	           QCPP_SEQ (c, qstr::monster_armagon) || QCPP_SEQ (c, qstr::monster_dragon) ||
	           QCPP_SEQ (c, qstr::monster_super_wrath) || QCPP_SEQ (c, qstr::monster_lava_man) ||
	           QCPP_SEQ (c, qstr::monster_shalrath) || QCPP_SEQ (c, qstr::monster_wrath) ||
	           QCPP_SEQ (c, qstr::monster_super_shambler) || QCPP_SEQ (c, qstr::monster_oldone_new) ||
	           QCPP_SEQ (c, qstr::monster_shub_eye) || QCPP_SEQ (c, qstr::monster_shub_seeker);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::AD_IsBoss (m);
	}
	if (t0 || F (OFS_RETURN))
	{
		return qk::VR_AIM_NONE;
	}
	if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_ogre_marksman))
	{
		t0 = E (m)->vr_mg3_mon;
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::AD_Run (m);
		}
		if (t0 || F (OFS_RETURN))
		{
			return site;
		}
		return qk::VR_AIM_WIDE;
	}
	if (QCPP_SEQ (c, qstr::monster_zombie) || QCPP_SEQ (c, qstr::monster_mummy) || QCPP_SEQ (c, qstr::monster_wizard) ||
	    QCPP_SEQ (c, qstr::monster_hell_knight) || QCPP_SEQ (c, qstr::monster_hell_pointknight) ||
	    QCPP_SEQ (c, qstr::monster_ranged_knight) || QCPP_SEQ (c, qstr::monster_dknight) ||
	    QCPP_SEQ (c, qstr::monster_death_knight) || QCPP_SEQ (c, qstr::monster_dknightghost) ||
	    QCPP_SEQ (c, qstr::monster_golem) || QCPP_SEQ (c, qstr::monster_skullwiz) || QCPP_SEQ (c, qstr::monster_wraith))
	{
		return qk::VR_AIM_WIDE;
	}
	if (QCPP_SEQ (c, qstr::monster_army) || QCPP_SEQ (c, qstr::monster_enforcer) || QCPP_SEQ (c, qstr::monster_shambler) ||
	    QCPP_SEQ (c, qstr::monster_gremlin) || QCPP_SEQ (c, qstr::monster_scourge) ||
	    QCPP_SEQ (c, qstr::monster_morph) || QCPP_SEQ (c, qstr::monster_ogre_rocket) || QCPP_SEQ (c, qstr::monster_orb))
	{
		return qk::VR_AIM_NARROW;
	}
	return site;
}

// vr_aimcone.qc:75
float VR_AimCone_On (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_On);
	return (qbi::cvar_hget (G->cvarh_vr_enemy_aim_cone) && m.bits ()) && E (m)->health > 0.0f && E (m)->enemy.bits () &&
	       (float)((int)E (E (m)->enemy)->flags & (int)qk::FL_CLIENT);
}

// vr_aimcone.qc:81
float VR_AimCone_Angle (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Angle);
	float t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_angle);
	float a = t0 * qbi::cvar_hget (kind == qk::VR_AIM_WIDE ? G->cvarh_vr_enemy_aim_wide : G->cvarh_vr_enemy_aim_narrow);
	if (a < 0.0f)
	{
		return 0.0f;
	}
	return a > 180.0f ? 180.0f : a;
}

// vr_aimcone.qc:86
float VR_AimCone_Fire (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Fire);
	float t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_fire);
	float a = t0 * qbi::cvar_hget (kind == qk::VR_AIM_WIDE ? G->cvarh_vr_enemy_aim_wide : G->cvarh_vr_enemy_aim_narrow);
	a = a > 180.0f ? 180.0f : a;
	float cone = qc::VR_AimCone_Angle (kind);
	if (a < cone)
	{
		return cone;
	}
	return a;
}

// vr_aimcone.qc:95
float VR_AimCone_Yaw (Ent m, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Yaw);
	float ternary;
	bi::atan2 (dir.y, dir.x);
	float d = bi::anglemod ((F (OFS_RETURN) * qk::VR_AIMCONE_DEG) - E (m)->angles.y);
	if (d > 180.0f)
	{
		ternary = d - 360.0f;
		return ternary;
	}
	ternary = d;
	return ternary;
}

// vr_aimcone.qc:102
float VR_AimCone_Off (Ent self, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Off);
	float ternary;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, E (m)->enemy));
	glm::vec3 d = QV (OFS_RETURN) - E (m)->origin;
	d.z = 0.0f;
	if (qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = qbi::fabs (qc::VR_AimCone_Yaw (m, d));
	return ternary;
}

// vr_aimcone.qc:112
glm::vec3 VR_AimCone_Bend (Ent self, glm::vec3 dir, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Bend);
	int m = qc::VR_AimCone_Shooter (self).ofs ();
	if (m)
	{
		float lk = qc::VR_AimCone_Kind (Ent (m), kind);
		if (lk != qk::VR_AIM_NONE)
		{
			// QVR: at a leaning player's part showing (vr_leanaim.qc)
			dir = qc::VR_Lean_Aim (Ent (m), dir, float (lk == qk::VR_AIM_WIDE));
		}
	}
	if (!QI (qc::VR_AimCone_On (Ent (m))))
	{
		return dir;
	}
	kind = qc::VR_AimCone_Kind (Ent (m), kind);
	float flat = qbi::sqrt ((dir.x * dir.x) + (dir.y * dir.y));
	if ((kind == qk::VR_AIM_NONE) || (flat < 9.99999975e-05f))
	{
		return dir;
	}
	float cone = qc::VR_AimCone_Angle (kind);
	float d = qc::VR_AimCone_Yaw (Ent (m), dir);
	G->vr_aimcone_last_time = G->time;
	G->vr_aimcone_last_off = qbi::fabs (d);
	G->vr_aimcone_last_bent = 0.0f;
	if (qbi::fabs (d) > cone)
	{
		G->vr_aimcone_last_bent = qbi::fabs (d) - cone;
		float yaw = (E (m)->angles.y + (d > 0.0f ? cone : 0.0f - cone)) / qk::VR_AIMCONE_DEG;
		dir.x = qbi::cos (yaw) * flat;
		dir.y = qbi::sin (yaw) * flat;
	}
	if (qbi::cvar_hget (G->cvarh_vr_enemy_aim_debug) != 0.0f)
	{
		float t0 = qc::VR_AimCone_Fire (kind);
		float t90 = qc::VR_AimCone_Off (self, Ent (m));
		bi::bprint (bi::sprintf (qstr::aimcone_s_at_v_shot_0f,
		                         E (m)->classname.bits (),
		                         E (m)->origin,
		                         G->vr_aimcone_last_off,
		                         cone,
		                         t0,
		                         t90,
		                         G->vr_aimcone_last_bent));
	}
	return dir;
}

// vr_aimcone.qc:160
float VR_AimCone_Wait (Ent self, game::Fn fn, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Wait);
	if (self->vr_aim_go == G->time)
	{
		// (the wait just ended: the shot now)
		return 0.0f;
	}
	if (self->think == game::Fn (fnum::VR_AimCone_HoldThink))
	{
		// (a second shot in a held frame: dropped, its wait's own shot made when it ends)
		return 1.0f;
	}
	int m = qc::VR_AimCone_Shooter (self).ofs ();
	float delay = qbi::cvar_hget (G->cvarh_vr_enemy_aim_delay);
	float t0 = !qc::VR_AimCone_On (Ent (m));
	float t1 = delay <= 0.0f;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->vr_aim_ended && (G->time < (self->vr_aim_ended + 1.0f));
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	kind = qc::VR_AimCone_Kind (Ent (m), kind);
	t0 = kind == qk::VR_AIM_NONE;
	if (!QI (t0))
	{
		t1 = qc::VR_AimCone_Off (self, Ent (m));
		t1 = t1 <= qc::VR_AimCone_Fire (kind);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	self.set (&qfields::vr_aim_fn, fn);
	self.set (&qfields::vr_aim_next, self->think);
	self.set (&qfields::vr_aim_step, self->nextthink > G->time ? self->nextthink - G->time : 0.100000001f);
	self.set (&qfields::vr_aim_kind, kind);
	self.set (&qfields::vr_aim_holding, G->time);
	self.set (&qfields::think, game::Fn (fnum::VR_AimCone_HoldThink));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	G->vr_aimcone_waits = G->vr_aimcone_waits + 1.0f;
	if (qbi::cvar_hget (G->cvarh_vr_enemy_aim_debug) != 0.0f)
	{
		t0 = qc::VR_AimCone_Off (self, Ent (m));
		float t90 = qc::VR_AimCone_Fire (kind);
		bi::bprint (bi::sprintf (qstr::aimcone_s_waits_him_0f_deg, E (m)->classname.bits (), t0, t90));
	}
	return 1.0f;
}

// vr_aimcone.qc:200
void VR_AimCone_HoldThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_HoldThink);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	int m = qc::VR_AimCone_Shooter (game::self ()).ofs ();
	float t0 = !qc::VR_AimCone_On (Ent (m));
	if (!QI (t0))
	{
		t1 = E (G->self)->vr_aim_holding;
		t1 = t1 + qbi::cvar_hget (G->cvarh_vr_enemy_aim_delay);
		t1 = G->time >= (t1 - 0.00999999978f);
	}
	float go = t0 || t1;
	if (!QI (go))
	{
		if (m == G->self.ofs ())
		{
			QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
			game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (QV (OFS_RETURN) - E (G->self)->origin));
			bi::ChangeYaw ();
		}
		t0 = qc::VR_AimCone_Off (game::self (), Ent (m));
		go = t0 <= qc::VR_AimCone_Fire (E (G->self)->vr_aim_kind);
	}
	if (!QI (go))
	{
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	G->vr_aimcone_last_wait = G->time - E (G->self)->vr_aim_holding;
	G->vr_aimcone_last_waited = G->time;
	if (qbi::cvar_hget (G->cvarh_vr_enemy_aim_debug) && QF (m))
	{
		float t90 = qc::VR_AimCone_Off (game::self (), Ent (m));
		bi::bprint (bi::sprintf (qstr::aimcone_s_waited_2f_s_him, E (m)->classname.bits (), G->vr_aimcone_last_wait, t90));
	}
	game::self ().set (&qfields::vr_aim_holding, 0.0f);
	game::self ().set (&qfields::vr_aim_ended, G->time);
	game::self ().set (&qfields::vr_aim_go, G->time);
	game::self ().set (&qfields::think, E (G->self)->vr_aim_next);
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->vr_aim_step);
	QCALLD (E (G->self)->vr_aim_fn);
}

// vr_aimcone.qc:237
void VR_AimCone_ShowFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_ShowFrame);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_enemy_aim_show)))
	{
		return;
	}
	float print = (qbi::cvar_hget (G->cvarh_vr_enemy_aim_show) >= 2.0f) && (G->time >= (G->vr_aimcone_show_print + 1.0f));
	if (print != 0.0f)
	{
		G->vr_aimcone_show_print = G->time;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		RadiusList inRange (E (p)->origin, 1000.0f);
		int m = inRange.next ();
		while (frame.turn () && m)
		{
			float t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
			float t1 = (t0 != 0.0f) && (E (m)->health > 0.0f);
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (m)->enemy.ofs () == p;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (m)->th_missile.bits ();
				if (!QI (t1))
				{
					F (OFS_RETURN) = qc::AD_HasMissile (Ent (m));
				}
				t1 = t1 || F (OFS_RETURN);
			}
			if (t0 && t1)
			{
				float kind = qc::VR_AimCone_Kind (Ent (m), qk::VR_AIM_NARROW);
				if (kind != qk::VR_AIM_NONE)
				{
					float on = qbi::cvar_hget (G->cvarh_vr_enemy_aim_cone);
					Ent (m).set (&qfields::vr_aim_cone, on != 0.0f ? qc::VR_AimCone_Angle (kind) : 180.0f);
					Ent (m).set (&qfields::vr_aim_fire, on != 0.0f ? qc::VR_AimCone_Fire (kind) : 180.0f);
					Ent (m).set (&qfields::vr_aim_shown, G->time);
					if (E (m)->think != game::Fn (fnum::VR_AimCone_HoldThink))
					{
						// (a wait cut short: its pain, its death)
						Ent (m).set (&qfields::vr_aim_holding, 0.0f);
					}
					if (print != 0.0f)
					{
						F (OFS_RETURN) = qc::VR_AimCone_Off (game::self (), Ent (m));
						bi::bprint (bi::sprintf (qstr::aimcone_show_s_kind_g_aim,
						                         E (m)->classname.bits (),
						                         kind,
						                         E (m)->vr_aim_cone,
						                         E (m)->vr_aim_fire,
						                         F (OFS_RETURN),
						                         E (m)->vr_aim_holding != 0.0f ? qstr::waiting.id () : qstr::empty.id ()));
					}
				}
			}
			m = inRange.next ();
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
