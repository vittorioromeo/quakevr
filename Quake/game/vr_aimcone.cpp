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
namespace g
{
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
	float t0;
	int t1 = I (78200); // (read before written on a path: the VM's slot)
	// if(self.flags & FL_MONSTER)
	if ((float)((int)self->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		// return self;
		return self;
	}
	// if(self.owner && (self.owner.flags & FL_MONSTER))
	t0 = self->owner.bits ();
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (self->owner)->flags & (int)qk::FL_MONSTER));
	}
	if (t0 && QF (t1))
	{
		// return self.owner;
		return self->owner;
	}
	// return world;
	return G->world;
}

// vr_aimcone.qc:41
float VR_AimCone_Kind (Ent m, float site)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Kind);
	float ternary, t0;
	int c;
	// string c = m.classname;
	c = E (m)->classname.id ();
	// if(c == "monster_boss" || c == "monster_oldone" || c == "monster_armagon" || c == "monster_dragon" ||
	t0 = QCPP_SEQ (c, qstr::monster_boss) || QCPP_SEQ (c, qstr::monster_oldone);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_armagon);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_dragon);
	// c == "monster_super_wrath" || c == "monster_lava_man" || c == "monster_shalrath" || c == "monster_wrath" ||
	t0 = t0 || QCPP_SEQ (c, qstr::monster_super_wrath);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_lava_man);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_shalrath);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_wrath);
	// c == "monster_super_shambler" || c == "monster_oldone_new" || c == "monster_shub_eye" ||
	t0 = t0 || QCPP_SEQ (c, qstr::monster_super_shambler);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_oldone_new);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_shub_eye);
	// c == "monster_shub_seeker" || AD_IsBoss(m))
	t0 = t0 || QCPP_SEQ (c, qstr::monster_shub_seeker);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::AD_IsBoss (m);
	}
	if (t0 || F (OFS_RETURN))
	{
		// return VR_AIM_NONE;
		return 0.0f;
	}
	// if(c == "monster_ogre" || c == "monster_ogre_marksman")
	if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_ogre_marksman))
	{
		// return (m.vr_mg3_mon || AD_Run(m)) ? site : VR_AIM_WIDE;
		t0 = E (m)->vr_mg3_mon;
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::AD_Run (m);
		}
		if (t0 || F (OFS_RETURN))
		{
			ternary = site;
			return ternary;
		}
		ternary = qk::VR_AIM_WIDE;
		return ternary;
	}
	// if(c == "monster_zombie" || c == "monster_mummy" ||
	t0 = QCPP_SEQ (c, qstr::monster_zombie) || QCPP_SEQ (c, qstr::monster_mummy);
	// c == "monster_wizard" || c == "monster_hell_knight" || c == "monster_hell_pointknight" ||
	t0 = t0 || QCPP_SEQ (c, qstr::monster_wizard);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_hell_knight);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_hell_pointknight);
	// c == "monster_ranged_knight" || c == "monster_dknight" || c == "monster_death_knight" ||
	t0 = t0 || QCPP_SEQ (c, qstr::monster_ranged_knight);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_dknight);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_death_knight);
	// c == "monster_dknightghost" || c == "monster_golem" || c == "monster_skullwiz" || c == "monster_wraith")
	t0 = t0 || QCPP_SEQ (c, qstr::monster_dknightghost);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_golem);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_skullwiz);
	if (t0 || QCPP_SEQ (c, qstr::monster_wraith))
	{
		// return VR_AIM_WIDE;
		return qk::VR_AIM_WIDE;
	}
	// if(c == "monster_army" || c == "monster_enforcer" || c == "monster_shambler" || c == "monster_gremlin" ||
	t0 = QCPP_SEQ (c, qstr::monster_army) || QCPP_SEQ (c, qstr::monster_enforcer);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_shambler);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_gremlin);
	// c == "monster_scourge" || c == "monster_morph" || c == "monster_ogre_rocket" || c == "monster_orb")
	t0 = t0 || QCPP_SEQ (c, qstr::monster_scourge);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_morph);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_ogre_rocket);
	if (t0 || QCPP_SEQ (c, qstr::monster_orb))
	{
		// return VR_AIM_NARROW;
		return qk::VR_AIM_NARROW;
	}
	// return site;
	return site;
}

// vr_aimcone.qc:75
float VR_AimCone_On (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_On);
	float t0, t1;
	// return cvar_hget(cvarh_vr_enemy_aim_cone) && m && m.health > 0 && m.enemy && (m.enemy.flags & FL_CLIENT);
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_cone);
	t1 = t0 != 0.0f;
	t0 = (t0 && m.bits ()) && E (m)->health > 0.0f;
	t1 = E (m)->enemy.bits ();
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (E (m)->enemy)->flags & (int)qk::FL_CLIENT);
	}
	return t0 && t1;
}

// vr_aimcone.qc:81
float VR_AimCone_Angle (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Angle);
	float a, ternary, ternary_77502, ternary_77503, t0;
	// float a = cvar_hget(cvarh_vr_enemy_aim_angle) * cvar_hget(kind == VR_AIM_WIDE ? cvarh_vr_enemy_aim_wide : cvarh_vr_enemy_aim_narrow);
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_angle);
	if (kind == qk::VR_AIM_WIDE)
	{
		ternary = G->cvarh_vr_enemy_aim_wide;
	}
	else
	{
		ternary = G->cvarh_vr_enemy_aim_narrow;
	}
	a = t0 * qbi::cvar_hget (ternary);
	// return a < 0 ? 0 : (a > 180 ? 180 : a);
	if (a < 0.0f)
	{
		ternary_77502 = 0.0f;
		return ternary_77502;
	}
	if (a > 180.0f)
	{
		ternary_77503 = 180.0f;
	}
	else
	{
		ternary_77503 = a;
	}
	ternary_77502 = ternary_77503;
	return ternary_77502;
}

// vr_aimcone.qc:86
float VR_AimCone_Fire (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Fire);
	float a, ternary, ternary_77502, cone, ternary_77504, t0;
	// float a = cvar_hget(cvarh_vr_enemy_aim_fire) * cvar_hget(kind == VR_AIM_WIDE ? cvarh_vr_enemy_aim_wide : cvarh_vr_enemy_aim_narrow);
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_fire);
	if (kind == qk::VR_AIM_WIDE)
	{
		ternary = G->cvarh_vr_enemy_aim_wide;
	}
	else
	{
		ternary = G->cvarh_vr_enemy_aim_narrow;
	}
	a = t0 * qbi::cvar_hget (ternary);
	// a = a > 180 ? 180 : a;
	if (a > 180.0f)
	{
		ternary_77502 = 180.0f;
	}
	else
	{
		ternary_77502 = a;
	}
	a = ternary_77502;
	// float cone = VR_AimCone_Angle(kind);
	cone = qc::VR_AimCone_Angle (kind);
	// return a < cone ? cone : a;
	if (a < cone)
	{
		ternary_77504 = cone;
		return ternary_77504;
	}
	ternary_77504 = a;
	return ternary_77504;
}

// vr_aimcone.qc:95
float VR_AimCone_Yaw (Ent m, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Yaw);
	float d, ternary;
	// float d = anglemod(atan2(dir_y, dir_x) * VR_AIMCONE_DEG - m.angles_y);
	bi::atan2 (dir.y, dir.x);
	d = bi::anglemod ((F (OFS_RETURN) * qk::VR_AIMCONE_DEG) - E (m)->angles.y);
	// return d > 180 ? d - 360 : d;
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
	glm::vec3 d;
	// vector d = VR_AI_Origin(m.enemy) - m.origin;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, E (m)->enemy));
	d = QV (OFS_RETURN) - E (m)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// return d == '0 0 0' ? 0 : fabs(VR_AimCone_Yaw(m, d));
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
	float lk, flat, cone, d, yaw, ternary, t0;
	int m;
	// entity m = VR_AimCone_Shooter();
	m = qc::VR_AimCone_Shooter (self).ofs ();
	// if(m)
	if (m)
	{
		// float lk = VR_AimCone_Kind(m, kind);
		lk = qc::VR_AimCone_Kind (Ent (m), kind);
		// if(lk != VR_AIM_NONE)
		if (lk != qk::VR_AIM_NONE)
		{
			// dir = VR_Lean_Aim(m, dir, lk == VR_AIM_WIDE); // QVR: at a leaning player's part showing (vr_leanaim.qc)
			dir = qc::VR_Lean_Aim (Ent (m), dir, float (lk == qk::VR_AIM_WIDE));
		}
		// if(!VR_AimCone_On(m))
	}
	t0 = qc::VR_AimCone_On (Ent (m));
	if (!QI (t0))
	{
		// return dir;
		return dir;
	}
	// kind = VR_AimCone_Kind(m, kind);
	kind = qc::VR_AimCone_Kind (Ent (m), kind);
	// float flat = sqrt(dir_x * dir_x + dir_y * dir_y);
	flat = qbi::sqrt ((dir.x * dir.x) + (dir.y * dir.y));
	// if(kind == VR_AIM_NONE || flat < 0.0001)
	if ((kind == qk::VR_AIM_NONE) || (flat < 9.99999975e-05f))
	{
		// return dir;
		return dir;
	}
	// float cone = VR_AimCone_Angle(kind);
	cone = qc::VR_AimCone_Angle (kind);
	// float d = VR_AimCone_Yaw(m, dir);
	d = qc::VR_AimCone_Yaw (Ent (m), dir);
	// vr_aimcone_last_time = time;
	G->vr_aimcone_last_time = G->time;
	// vr_aimcone_last_off = fabs(d);
	G->vr_aimcone_last_off = qbi::fabs (d);
	// vr_aimcone_last_bent = 0;
	G->vr_aimcone_last_bent = 0.0f;
	// if(fabs(d) > cone)
	t0 = qbi::fabs (d) > cone;
	if (QI (t0))
	{
		// vr_aimcone_last_bent = fabs(d) - cone;
		G->vr_aimcone_last_bent = qbi::fabs (d) - cone;
		// float yaw = (m.angles_y + (d > 0 ? cone : -cone)) / VR_AIMCONE_DEG;
		t0 = E (m)->angles.y;
		if (d > 0.0f)
		{
			ternary = cone;
		}
		else
		{
			ternary = 0.0f - cone;
		}
		yaw = (t0 + ternary) / qk::VR_AIMCONE_DEG;
		// dir_x = cos(yaw) * flat;
		dir.x = qbi::cos (yaw) * flat;
		// dir_y = sin(yaw) * flat;
		dir.y = qbi::sin (yaw) * flat;
	}
	// if(cvar_hget(cvarh_vr_enemy_aim_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_debug) != 0.0f;
	if (QI (t0))
	{
		// m.origin, vr_aimcone_last_off, cone, VR_AimCone_Fire(kind), VR_AimCone_Off(m), vr_aimcone_last_bent));
		t0 = qc::VR_AimCone_Fire (kind);
		F (OFS_RETURN) = qc::VR_AimCone_Off (self, Ent (m));
		bi::bprint (bi::sprintf (qstr::aimcone_s_at_v_shot_0f,
		                         E (m)->classname.bits (),
		                         E (m)->origin,
		                         G->vr_aimcone_last_off,
		                         cone,
		                         t0,
		                         F (OFS_RETURN),
		                         G->vr_aimcone_last_bent));
	}
	// return dir;
	return dir;
}

// vr_aimcone.qc:160
float VR_AimCone_Wait (Ent self, game::Fn fn, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_Wait);
	float delay, ternary, t0, t1, t2;
	int m;
	// if(self.vr_aim_go == time)
	if (self->vr_aim_go == G->time)
	{
		// return FALSE; // (the wait just ended: the shot now)
		return 0.0f;
	}
	// if(self.think == VR_AimCone_HoldThink)
	if (self->think == G->VR_AimCone_HoldThink)
	{
		// return TRUE; // (a second shot in a held frame: dropped, its wait's own shot made when it ends)
		return 1.0f;
	}
	// entity m = VR_AimCone_Shooter();
	m = qc::VR_AimCone_Shooter (self).ofs ();
	// float delay = cvar_hget(cvarh_vr_enemy_aim_delay);
	delay = qbi::cvar_hget (G->cvarh_vr_enemy_aim_delay);
	// if(!VR_AimCone_On(m) || delay <= 0 || (self.vr_aim_ended && time < self.vr_aim_ended + 1))
	t0 = !qc::VR_AimCone_On (Ent (m));
	t1 = delay <= 0.0f;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->vr_aim_ended;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = G->time < (self->vr_aim_ended + 1.0f);
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// kind = VR_AimCone_Kind(m, kind);
	kind = qc::VR_AimCone_Kind (Ent (m), kind);
	// if(kind == VR_AIM_NONE || VR_AimCone_Off(m) <= VR_AimCone_Fire(kind))
	t0 = kind == qk::VR_AIM_NONE;
	if (!QI (t0))
	{
		t1 = qc::VR_AimCone_Off (self, Ent (m));
		t1 = t1 <= qc::VR_AimCone_Fire (kind);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// self.vr_aim_fn = fn;
	self.set (&qfields::vr_aim_fn, fn);
	// self.vr_aim_next = self.think;
	self.set (&qfields::vr_aim_next, self->think);
	// self.vr_aim_step = self.nextthink > time ? self.nextthink - time : 0.1;
	if (self->nextthink > G->time)
	{
		ternary = self->nextthink - G->time;
	}
	else
	{
		ternary = 0.100000001f;
	}
	self.set (&qfields::vr_aim_step, ternary);
	// self.vr_aim_kind = kind;
	self.set (&qfields::vr_aim_kind, kind);
	// self.vr_aim_holding = time;
	self.set (&qfields::vr_aim_holding, G->time);
	// self.think = VR_AimCone_HoldThink;
	self.set (&qfields::think, G->VR_AimCone_HoldThink);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// vr_aimcone_waits++;
	G->vr_aimcone_waits = G->vr_aimcone_waits + 1.0f;
	// if(cvar_hget(cvarh_vr_enemy_aim_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_debug) != 0.0f;
	if (QI (t0))
	{
		// bprint(sprintf("aimcone: %s waits: him %.0f deg off (fire %.0f)\n", m.classname, VR_AimCone_Off(m),
		// VR_AimCone_Fire(kind)));
		t0 = qc::VR_AimCone_Off (self, Ent (m));
		F (OFS_RETURN) = qc::VR_AimCone_Fire (kind);
		bi::bprint (bi::sprintf (qstr::aimcone_s_waits_him_0f_deg, E (m)->classname.bits (), t0, F (OFS_RETURN)));
	}
	// return TRUE;
	return 1.0f;
}

// vr_aimcone.qc:200
void VR_AimCone_HoldThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_HoldThink);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	float go, t0;
	int m;
	// entity m = VR_AimCone_Shooter();
	m = qc::VR_AimCone_Shooter (game::self ()).ofs ();
	// float go = !VR_AimCone_On(m) || time >= self.vr_aim_holding + cvar_hget(cvarh_vr_enemy_aim_delay) - 0.01;
	t0 = !qc::VR_AimCone_On (Ent (m));
	if (!QI (t0))
	{
		t1 = E (G->self)->vr_aim_holding;
		t1 = t1 + qbi::cvar_hget (G->cvarh_vr_enemy_aim_delay);
		t1 = G->time >= (t1 - 0.00999999978f);
	}
	go = t0 || t1;
	// if(!go)
	if (!QI (go))
	{
		// if(m == self)
		if (m == G->self.ofs ())
		{
			// self.ideal_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
			QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
			game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (QV (OFS_RETURN) - E (G->self)->origin));
			// ChangeYaw();
			bi::ChangeYaw ();
		}
		// go = VR_AimCone_Off(m) <= VR_AimCone_Fire(self.vr_aim_kind);
		t0 = qc::VR_AimCone_Off (game::self (), Ent (m));
		go = t0 <= qc::VR_AimCone_Fire (E (G->self)->vr_aim_kind);
	}
	// if(!go)
	if (!QI (go))
	{
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// vr_aimcone_last_wait = time - self.vr_aim_holding;
	G->vr_aimcone_last_wait = G->time - E (G->self)->vr_aim_holding;
	// vr_aimcone_last_waited = time;
	G->vr_aimcone_last_waited = G->time;
	// if(cvar_hget(cvarh_vr_enemy_aim_debug) && m)
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_debug);
	if (t0 && QF (m))
	{
		// VR_AimCone_Off(m)));
		F (OFS_RETURN) = qc::VR_AimCone_Off (game::self (), Ent (m));
		bi::bprint (
		    bi::sprintf (qstr::aimcone_s_waited_2f_s_him, E (m)->classname.bits (), G->vr_aimcone_last_wait, F (OFS_RETURN)));
	}
	// self.vr_aim_holding = 0;
	game::self ().set (&qfields::vr_aim_holding, 0.0f);
	// self.vr_aim_ended = time;
	game::self ().set (&qfields::vr_aim_ended, G->time);
	// self.vr_aim_go = time;
	game::self ().set (&qfields::vr_aim_go, G->time);
	// self.think = self.vr_aim_next;
	game::self ().set (&qfields::think, E (G->self)->vr_aim_next);
	// self.nextthink = time + self.vr_aim_step;
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->vr_aim_step);
	// self.vr_aim_fn();
	QCALLD (E (G->self)->vr_aim_fn);
	// };
}

// vr_aimcone.qc:237
void VR_AimCone_ShowFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimCone_ShowFrame);
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	float print, kind, on, ternary, ternary_77505, t0;
	int p, m, ternary_77506;
	// if(!cvar_hget(cvarh_vr_enemy_aim_show))
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_show);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float print = cvar_hget(cvarh_vr_enemy_aim_show) >= 2 && time >= vr_aimcone_show_print + 1;
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_show) >= 2.0f;
	if (QI (t0))
	{
		t1 = G->time >= (G->vr_aimcone_show_print + 1.0f);
	}
	print = t0 && t1;
	// if(print)
	if (print != 0.0f)
	{
		// vr_aimcone_show_print = time;
		G->vr_aimcone_show_print = G->time;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// entity m = findradius(p.origin, 1000);
		RadiusList inRange (E (p)->origin, 1000.0f);
		m = inRange.next ();
		// while(m)
		for (;;)
		{
			frame.loop ();
			if (!m)
				break;
			// if((m.flags & FL_MONSTER) && m.health > 0 && m.enemy == p && (m.th_missile || AD_HasMissile(m)))
			t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (m)->health > 0.0f;
			}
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
				// float kind = VR_AimCone_Kind(m, VR_AIM_NARROW);
				kind = qc::VR_AimCone_Kind (Ent (m), qk::VR_AIM_NARROW);
				// if(kind != VR_AIM_NONE)
				if (kind != qk::VR_AIM_NONE)
				{
					// float on = cvar_hget(cvarh_vr_enemy_aim_cone);
					on = qbi::cvar_hget (G->cvarh_vr_enemy_aim_cone);
					// m.vr_aim_cone = on ? VR_AimCone_Angle(kind) : 180;
					if (on != 0.0f)
					{
						t0 = qc::VR_AimCone_Angle (kind);
						ternary = t0;
					}
					else
					{
						ternary = 180.0f;
					}
					Ent (m).set (&qfields::vr_aim_cone, ternary);
					// m.vr_aim_fire = on ? VR_AimCone_Fire(kind) : 180;
					if (on != 0.0f)
					{
						t0 = qc::VR_AimCone_Fire (kind);
						ternary_77505 = t0;
					}
					else
					{
						ternary_77505 = 180.0f;
					}
					Ent (m).set (&qfields::vr_aim_fire, ternary_77505);
					// m.vr_aim_shown = time;
					Ent (m).set (&qfields::vr_aim_shown, G->time);
					// if(m.think != VR_AimCone_HoldThink)
					if (E (m)->think != G->VR_AimCone_HoldThink)
					{
						// m.vr_aim_holding = 0; // (a wait cut short: its pain, its death)
						Ent (m).set (&qfields::vr_aim_holding, 0.0f);
					}
					// if(print)
					if (print != 0.0f)
					{
						// kind, m.vr_aim_cone, m.vr_aim_fire, VR_AimCone_Off(m), m.vr_aim_holding ? " (waiting)" : ""));
						F (OFS_RETURN) = qc::VR_AimCone_Off (game::self (), Ent (m));
						t1 = F (OFS_RETURN);
						if (E (m)->vr_aim_holding != 0.0f)
						{
							ternary_77506 = qstr::waiting.id ();
						}
						else
						{
							ternary_77506 = qstr::empty.id ();
						}
						bi::bprint (bi::sprintf (qstr::aimcone_show_s_kind_g_aim,
						                         E (m)->classname.bits (),
						                         kind,
						                         E (m)->vr_aim_cone,
						                         E (m)->vr_aim_fire,
						                         t1,
						                         ternary_77506));
					}
					// m = m.chain;
				}
			}
			m = inRange.next ();
		}
		// }
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AimCone_Shooter ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AimCone_Shooter (game::self ()).ofs ();
}
void VR_AimCone_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AimCone_Kind (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AimCone_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AimCone_On (Ent (I (OFS_PARM0)));
}
void VR_AimCone_Angle ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AimCone_Angle (F (OFS_PARM0));
}
void VR_AimCone_Fire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AimCone_Fire (F (OFS_PARM0));
}
void VR_AimCone_Yaw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AimCone_Yaw (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_AimCone_Off ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AimCone_Off (game::self (), Ent (I (OFS_PARM0)));
}
void VR_AimCone_Bend ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AimCone_Bend (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_AimCone_Wait ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AimCone_Wait (game::self (), game::Fn (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AimCone_HoldThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_AimCone_HoldThink ();
	QCPP_DONEG ();
}
void VR_AimCone_ShowFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AimCone_ShowFrame ();
	QCPP_DONEG ();
}
} // namespace qct
