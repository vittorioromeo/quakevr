// vr_enemyshove.cpp -- the game code of QuakeC's vr_enemyshove.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_stealth.h"
#include "gview/vr_enemyshove.h"
#include "game_fields.h"
#include "game_consts.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_EnemyShove_Ready = 2030;
constexpr int VR_EnemyShove_Reach = 2031;
constexpr int VR_EnemyShove_Target = 2032;
constexpr int VR_EnemyShove_Play = 2033;
constexpr int VR_EnemyShove_Check = 2034;
constexpr int VR_EnemyShove_Push = 2035;
constexpr int VR_EnemyShove_PlayerFrame = 2036;
constexpr int VR_EnemyShove_Hit = 2037;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm charmed {55919}; // "charmed"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enemy_shove_s_breaks_free_of {55924}; // "enemy shove: %s breaks free of the hold (%.2f)\n"
constexpr game::StrImm enemy_shove_s_can_t_shove {55915}; // "enemy shove: %s can't shove: %s (at %v, velocity %v)\n"
constexpr game::StrImm enemy_shove_s_is_held_2f {55925}; // "enemy shove: %s is held (%.2f): its push cut by %.0f perc..."
constexpr game::StrImm enemy_shove_s_missed_the_player {55923}; // "enemy shove: %s missed (the player %.0f units away, %.0f ..."
constexpr game::StrImm enemy_shove_s_shoves_the_player {55927}; // "enemy shove: %s shoves the player%s: %g damage (health %g..."
constexpr game::StrImm enemy_shove_s_starts_its_shove {55920}; // "enemy shove: %s starts its shove at %.2f (from frame %g),..."
constexpr game::StrImm enemy_shove_the_player_slid_1f {55921}; // "enemy shove: the player slid %.1f units\n"
constexpr game::StrImm knocked_away {55916}; // "knocked away"
constexpr game::StrImm lands {53852}; // "lands"
constexpr game::StrImm meleearc_s_shove_0f_deg_off {55922}; // "meleearc: %s shove %.0f deg off (cone %.0f, %.0f units, r..."
constexpr game::StrImm misses {53853}; // "misses"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm off_the_floor {55918}; // "off the floor"
constexpr game::StrImm parried {55928}; // " (parried)"
constexpr game::StrImm parried_crossed_arms {55929}; // " (parried, crossed arms)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_s_shove {55926}; // "%s's shove"
constexpr game::StrImm staggered {55917}; // "staggered"
constexpr game::StrImm vr_shove_wav {54567}; // "vr/shove.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
// syshands2 (2026-12-04; part A Armed 10): a shover's kind, its .vr_eshove_kind (set where its th_vrshove is: the
// vore's spawns, orig_mon_shalrath.cpp and honey_mon_shalrath.cpp). Before, the vore was told by its classname.
// 0 the soldiers' and the enforcer's shove; VR_ESHOVE_VORE the vore's: shoves while in pain, reaches by its drawn
// bounds, its own switch (vr_enemy_shove_vore), damage and distance, holds its fire while it turns to shove.
constexpr float eshoveVore = 1.0f; // VR_ESHOVE_VORE
} // namespace

namespace qc
{

// vr_enemyshove.qc:44
float VR_EnemyShove_Ready (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Ready);
	float t1 = F (80710); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I (80711); // (read before written on a path: the VM's slot)
	// return m.health > 0 && m.movetype == MOVETYPE_STEP && (m.flags & FL_ONGROUND) && m.vr_shove == world &&
	t0 = E (m)->health > 0.0f;
	if (QI (t0))
	{
		t1 = E (m)->movetype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (m)->flags & (int)G->FL_ONGROUND_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (m)->vr_shove == G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (time >= m.pain_finished || m.vr_eshove_kind == VR_ESHOVE_VORE) && !m.charmed;
		t1 = G->time >= E (m)->pain_finished;
		if (!QI (t1))
		{
			t2 = QI ((E (m)->vr_eshove_kind == eshoveVore));
		}
		t1 = t1 || QF (t2);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (m)->charmed;
	}
	return t0 && t1;
}

// vr_enemyshove.qc:52
float VR_EnemyShove_Reach (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Reach);
	float radius, t0, t1;
	glm::vec3 lo, hi;
	// float radius = max(fabs(m.mins_x), fabs(m.maxs_x));
	t0 = qbi::fabs (E (m)->mins.x);
	radius = qbi::max_ (t0, qbi::fabs (E (m)->maxs.x));
	// radius = max(radius, max(fabs(m.mins_y), fabs(m.maxs_y)));
	t0 = qbi::fabs (E (m)->mins.y);
	radius = qbi::max_ (radius, qbi::max_ (t0, qbi::fabs (E (m)->maxs.y)));
	// if(m.vr_eshove_kind == VR_ESHOVE_VORE)
	if (E (m)->vr_eshove_kind == eshoveVore)
	{
		// vector lo = drawnbounds(m, 0);
		lo = bi::drawnbounds (m, 0.0f);
		// vector hi = drawnbounds(m, 1);
		hi = bi::drawnbounds (m, 1.0f);
		// radius = max(radius, max(max(fabs(lo_x), fabs(hi_x)), max(fabs(lo_y), fabs(hi_y))));
		t0 = qbi::fabs (lo.x);
		t0 = qbi::max_ (t0, qbi::fabs (hi.x));
		t1 = qbi::fabs (lo.y);
		F (OFS_RETURN) = qbi::fabs (hi.y);
		F (OFS_RETURN) = qbi::max_ (t1, F (OFS_RETURN));
		radius = qbi::max_ (radius, qbi::max_ (t0, F (OFS_RETURN)));
	}
	// return cvar_hget(cvarh_vr_enemy_shove_range) + max(0, radius - 16);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_enemy_shove_range);
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = radius - 16.0f;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (161619, 2, 58); // max
	return t0 + F (OFS_RETURN);
}

// vr_enemyshove.qc:67
Ent VR_EnemyShove_Target (Ent self, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Target);
	float t2 = F (80710); // (read before written on a path: the VM's slot)
	float reach, up, d;
	int best, p;
	glm::vec3 to;
	bool t0;
	// float reach = VR_EnemyShove_Reach(m);
	reach = qc::VR_EnemyShove_Reach (m);
	// entity best = world;
	best = G->world.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// vector to = p.origin - m.origin;
		to = E (p)->origin - E (m)->origin;
		// float up = to_z;
		up = to.z;
		// to_z = 0;
		to.z = 0.0f;
		// float d = vlen(to);
		d = qbi::vlen (to);
		// if(d <= reach && fabs(up) <= VR_ESHOVE_HEIGHT && p.health > 0 && p.takedamage && !(p.flags & FL_NOTARGET) &&
		t0 = d <= reach;
		if (t0)
		{
			t2 = qbi::fabs (up) <= G->VR_MELEE_RIBS_;
		}
		t0 = (t0 && t2) && E (p)->health > 0.0f;
		t2 = E (p)->takedamage;
		t0 = t0 && t2;
		if (t0)
		{
			t2 = !(float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		}
		t0 = t0 && t2;
		if (t0)
		{
			// visible(p))
			F (OFS_RETURN) = qc::visible (self, Ent (p));
		}
		if (t0 && F (OFS_RETURN))
		{
			// best = p;
			best = p;
			// reach = d;
			reach = d;
		}
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// return best;
	return Ent (best);
}

// vr_enemyshove.qc:95
void VR_EnemyShove_Play ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Play);
	// if(self.vr_ag)
	if (E (G->self)->vr_ag != 0.0f)
	{
		// VR_AGP_Shove();
		qc::VR_AGP_Shove ();
		// return;
		return;
	}
	// self.th_vrshove();
	QCALLD (E (G->self)->th_vrshove);
	// };
}

// Monster m shoves a player too close: its own shove, or any armed one's, the layer's (VR_AGP_Shove: id's knights have none
// of their own). With its fists or a melee weapon it strikes instead (VR_EnemyShove_Check, VR_AG_ShoveClose).
bool VR_EnemyShove_Can (Ent m)
{
	return m->th_vrshove || m->vr_ag != 0.0f;
}

// vr_enemyshove.qc:105
float VR_EnemyShove_Check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Check);
	float t0, t1;
	int p, ternary, ternary_77501, ternary_77502;
	glm::vec3 toP;
	// vr_eshove_holdfire = FALSE;
	G->vr_eshove_holdfire = G->cVR_OffHand;
	// if(self.vr_ag && (self.vr_ag_wid < 0 || VR_AG_Class(self.vr_ag_wid) <= VR_AG_CLASS_MELEE) &&
	t0 = E (G->self)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->vr_ag_wid < 0.0f || qc::VR_AG_Class (E (G->self)->vr_ag_wid) <= 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// cvar_hget(cvarh_vr_agrunt_shove) < 2)
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_shove) < 2.0f;
	}
	if (t0 && t1)
	{
		// return FALSE; // (an armed grunt's fists or melee weapon: its own blows, vr_armedgrunt_pose.qc; vr_agrunt_shove 2 also the shove)
		return 0.0f;
	}
	// if(!self.th_vrshove || self.vr_oblivious)
	t1 = E (G->self)->vr_oblivious;
	if (!qc::VR_EnemyShove_Can (game::self ()) || t1)
	{
		// return FALSE; // (oblivious until hurt: it never shoves, however near you stand)
		return 0.0f;
	}
	// if(self.enemy == world && VR_Stealth_MeterOn())
	if (E (G->self)->enemy == G->world && qc::VR_Stealth_MeterOn (game::self ()))
	{
		// return FALSE; // (the stealth AI: an idle monster hasn't noticed you, however near; touching it gives you away)
		return 0.0f;
	}
	// if(!cvar_hget(cvarh_vr_enemy_shove) ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_enemy_shove);
	if (!QI (t0))
	{
		// (self.vr_eshove_kind == VR_ESHOVE_VORE && !cvar_hget(cvarh_vr_enemy_shove_vore)))
		t1 = (E (G->self)->vr_eshove_kind == eshoveVore) && !qbi::cvar_hget (G->cvarh_vr_enemy_shove_vore);
	}
	if (t0 || t1)
	{
		// self.vr_eshove_near = 0;
		game::self ().set (&qfields::vr_eshove_near, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// entity p = VR_EnemyShove_Target(self);
	p = qc::VR_EnemyShove_Target (game::self (), G->self).ofs ();
	// if(p == world || (self.enemy != world && self.enemy != p))
	t0 = p == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = E (G->self)->enemy != G->world && E (G->self)->enemy.ofs () != p;
	}
	if (t0 || t1)
	{
		// self.vr_eshove_near = 0; // (busy with another enemy: no shoving its own way through)
		game::self ().set (&qfields::vr_eshove_near, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(!self.vr_eshove_near)
	if (!QI (E (G->self)->vr_eshove_near))
	{
		// self.vr_eshove_near = time;
		game::self ().set (&qfields::vr_eshove_near, G->time);
	}
	// if(time - self.vr_eshove_near < cvar_hget(cvarh_vr_enemy_shove_delay) || time < self.vr_eshove_next)
	t0 = G->time - E (G->self)->vr_eshove_near;
	// (an armed humanoid at once: launchershove)
	t0 = E (G->self)->vr_ag == 0.0f && t0 < qbi::cvar_hget (G->cvarh_vr_enemy_shove_delay);
	if (!QI (t0))
	{
		t1 = G->time < E (G->self)->vr_eshove_next;
	}
	if (t0 || t1)
	{
		// vr_eshove_holdfire = ((self.vr_eshove_kind == VR_ESHOVE_VORE) && (time >= self.vr_eshove_next) &&
		t0 = (E (G->self)->vr_eshove_kind == eshoveVore);
		if (QI (t0))
		{
			t1 = G->time >= E (G->self)->vr_eshove_next;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// (self.enemy == p));
			t1 = E (G->self)->enemy.ofs () == p;
		}
		G->vr_eshove_holdfire = t0 && t1;
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_EnemyShove_Ready(self))
	t0 = qc::VR_EnemyShove_Ready (G->self);
	if (!QI (t0))
	{
		// if(time >= self.vr_eshove_logged) // (developer 1, at most twice a second)
		if (G->time >= E (G->self)->vr_eshove_logged)
		{
			// self.vr_eshove_logged = time + 0.5;
			game::self ().set (&qfields::vr_eshove_logged, G->time + 0.5f);
			// self.vr_shove != world ? "knocked away" : (time < self.pain_finished ? "staggered" :
			if (E (G->self)->vr_shove != G->world)
			{
				ternary = qstr::knocked_away.id ();
			}
			else
			{
				if (G->time < E (G->self)->pain_finished)
				{
					ternary_77501 = qstr::staggered.id ();
					// (!(self.flags & FL_ONGROUND) ? "off the floor" : "charmed")), self.origin, self.velocity));        }
				}
				else
				{
					if (!QI ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_)))
					{
						ternary_77502 = qstr::off_the_floor.id ();
					}
					else
					{
						ternary_77502 = qstr::charmed.id ();
					}
					ternary_77501 = ternary_77502;
				}
				ternary = ternary_77501;
			}
			bi::dprint (bi::sprintf (qstr::enemy_shove_s_can_t_shove,
			                         E (G->self)->classname.bits (),
			                         ternary,
			                         E (G->self)->origin,
			                         E (G->self)->velocity));
		}
		// return FALSE;
		return 0.0f;
	}
	// makevectors('0 1 0' * self.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->angles.y);
	// vector toP = p.origin - self.origin;
	toP = E (p)->origin - E (G->self)->origin;
	// toP_z = 0;
	toP.z = 0.0f;
	// if(v_forward * normalize(toP) < 0.5)
	if (qdot (G->v_forward, qbi::normalize (toP)) < 0.5f)
	{
		// if(self.enemy == world)
		if (E (G->self)->enemy == G->world)
		{
			// self.enemy = p;
			game::self ().set (&qfields::enemy, Ent (p));
			// FoundTarget(); // (idle, you behind it: it notices you, as Quake's FindTarget would up close)
			qc::FoundTarget (game::self ());
			// return TRUE;
			return G->TRUE_;
		}
		// vr_eshove_holdfire = ((self.vr_eshove_kind == VR_ESHOVE_VORE) && (self.enemy == p)); // (turns, then shoves)
		t0 = (E (G->self)->vr_eshove_kind == eshoveVore);
		if (QI (t0))
		{
			t1 = E (G->self)->enemy.ofs () == p;
		}
		G->vr_eshove_holdfire = t0 && t1;
		// return FALSE;
		return 0.0f;
	}
	// self.vr_eshove_next = time + cvar_hget(cvarh_vr_enemy_shove_cooldown);
	game::self ().set (&qfields::vr_eshove_next, G->time + qbi::cvar_hget (G->cvarh_vr_enemy_shove_cooldown));
	// self.vr_eshove_near = 0; // (the delay counts again after it)
	game::self ().set (&qfields::vr_eshove_near, 0.0f);
	// self.vr_eshove_target = p;
	game::self ().set (&qfields::vr_eshove_target, Ent (p));
	// if(self.enemy != p)
	if (E (G->self)->enemy.ofs () != p)
	{
		// self.enemy = p;
		game::self ().set (&qfields::enemy, Ent (p));
		// FoundTarget();
		qc::FoundTarget (game::self ());
		// if(self.enemy != p)
		if (E (G->self)->enemy.ofs () != p)
		{
			// return FALSE; // (charmed)
			return 0.0f;
		}
		// self.classname, time, self.frame, vlen(toP), VR_EnemyShove_Reach(self)));
	}
	t0 = qbi::vlen (toP);
	F (OFS_RETURN) = qc::VR_EnemyShove_Reach (G->self);
	bi::dprint (bi::sprintf (qstr::enemy_shove_s_starts_its_shove,
	                         E (G->self)->classname.bits (),
	                         G->time,
	                         E (G->self)->frame,
	                         t0,
	                         F (OFS_RETURN)));
	// VR_EnemyShove_Play();
	qc::VR_EnemyShove_Play ();
	// return TRUE;
	return G->TRUE_;
}

// An armed humanoid's blow with the gun it holds in both hands (VR_AGP_Attack): its shove, at whomever it fights
// (launchershove: before, its body's frames alone, its arms and gun still on their aim: it hurt you and nothing was drawn).
void VR_EnemyShove_Blow ()
{
	QCPP_VM ();
	const Ent self = game::self ();
	self.set (&qfields::vr_eshove_next, G->time + qbi::cvar_hget (G->cvarh_vr_enemy_shove_cooldown));
	self.set (&qfields::vr_eshove_near, 0.0f);
	self.set (&qfields::vr_eshove_target, self->enemy);
	self.set (&qfields::vr_ag_strikes, self->vr_ag_strikes + 1.0f);
	qc::VR_EnemyShove_Play ();
}

// vr_enemyshove.qc:192
void VR_EnemyShove_Push (Ent p, glm::vec3 xDir, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Push);
	float half, t0;
	// xDir_z = 0;
	xDir.z = 0.0f;
	// xDir = normalize(xDir);
	xDir = qbi::normalize (xDir);
	// if(xDist <= 0 || xDir == '0 0 0')
	if ((xDist <= 0.0f) || qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// p.vr_eshove_dir = xDir;
	p.set (&qfields::vr_eshove_dir, xDir);
	// float half = VR_ESHOVE_DECEL * frametime * 0.5;
	half = (G->VR_ESHOVE_DECEL_ * G->frametime) * 0.5f;
	// p.vr_eshove_speed = sqrt(half * half + 2 * VR_ESHOVE_DECEL * xDist) - half;
	t0 = qbi::sqrt ((half * half) + (2400.0f * xDist)) - half;
	p.set (&qfields::vr_eshove_speed, t0);
	// p.vr_eshove_from = p.origin;
	p.set (&qfields::vr_eshove_from, E (p)->origin);
	// };
}

// vr_enemyshove.qc:209
void VR_EnemyShove_PlayerFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_PlayerFrame);
	float s;
	glm::vec3 moved;
	// if(self.vr_eshove_speed <= 0)
	if (self->vr_eshove_speed <= 0.0f)
	{
		// return;
		return;
	}
	// if(self.health <= 0 || self.movetype != MOVETYPE_WALK)
	if (self->health <= 0.0f || self->movetype != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.vr_eshove_speed = 0;
		self.set (&qfields::vr_eshove_speed, 0.0f);
		// return;
		return;
	}
	// float s = self.vr_eshove_speed;
	s = self->vr_eshove_speed;
	// self.velocity_x = self.vr_eshove_dir_x * s;
	QSETF (self, fld::velocity_x, 161907, self->vr_eshove_dir.x * s);
	// self.velocity_y = self.vr_eshove_dir_y * s;
	QSETF (self, fld::velocity_y, 161911, self->vr_eshove_dir.y * s);
	// self.vr_eshove_speed = max(0, s - VR_ESHOVE_DECEL * frametime);
	self.set (&qfields::vr_eshove_speed, qbi::max_ (0.0f, s - (G->VR_ESHOVE_DECEL_ * G->frametime)));
	// if(self.vr_eshove_speed <= 0)
	if (self->vr_eshove_speed <= 0.0f)
	{
		// vector moved = self.origin - self.vr_eshove_from;
		moved = self->origin - self->vr_eshove_from;
		// moved_z = 0;
		moved.z = 0.0f;
		// dprint(sprintf("enemy shove: the player slid %.1f units\n", vlen(moved)));
		bi::dprint (bi::sprintf (qstr::enemy_shove_the_player_slid_1f, qbi::vlen (moved)));
	}
	// };
}

// vr_enemyshove.qc:233
void VR_EnemyShove_Hit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Hit);
	float t1 = F (77526); // (read before written on a path: the VM's slot)
	float up, off, ternary, cone, reach, lands, enforcer, vore, dmg, ternary_77513, ternary_77514, healthBefore,
	    parried, dist, ternary_77518, ternary_77519, resisted, ternary_77521;
	int p, ternary_77509, ternary_77523, ternary_77524, t0;
	glm::vec3 to;
	// entity p = self.vr_eshove_target;
	p = E (G->self)->vr_eshove_target.ofs ();
	// self.vr_eshove_target = world;
	game::self ().set (&qfields::vr_eshove_target, G->world);
	// if(p == world || p.health <= 0 || !p.takedamage)
	t0 = QI (p == G->world.ofs ());
	if (!t0)
	{
		t1 = E (p)->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = !E (p)->takedamage;
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// vector to = p.origin - self.origin;
	to = E (p)->origin - E (G->self)->origin;
	// float up = to_z;
	up = to.z;
	// to_z = 0;
	to.z = 0.0f;
	// float off = anglemod(vectoyaw(to) - self.angles_y);
	off = bi::anglemod (bi::vectoyaw (to) - E (G->self)->angles.y);
	// off = off > 180 ? 360 - off : off;
	if (off > 180.0f)
	{
		ternary = 360.0f - off;
	}
	else
	{
		ternary = off;
	}
	off = ternary;
	// float cone = VR_MeleeArc_ShoveAngle();
	cone = qc::VR_MeleeArc_ShoveAngle ();
	// float reach = VR_EnemyShove_Reach(self) + 16;
	reach = qc::VR_EnemyShove_Reach (G->self) + 16.0f;
	// self.vr_melee_blow_reach = reach;
	game::self ().set (&qfields::vr_melee_blow_reach, reach);
	// self.vr_melee_blow_time = time;
	game::self ().set (&qfields::vr_melee_blow_time, G->time);
	// float lands = vlen(to) <= reach && fabs(up) <= VR_ESHOVE_HEIGHT && off <= cone;
	t0 = QI (qbi::vlen (to) <= reach);
	if (t0)
	{
		t1 = qbi::fabs (up) <= G->VR_MELEE_RIBS_;
	}
	t0 = QI (QF (t0) && t1);
	lands = QF (t0) && (off <= cone);
	// if(cvar_hget(cvarh_vr_enemy_melee_arc_debug))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_debug) != 0.0f);
	if (t0)
	{
		// cone, vlen(to), reach, lands ? "lands" : "misses"));
		t1 = qbi::vlen (to);
		if (lands != 0.0f)
		{
			ternary_77509 = qstr::lands.id ();
		}
		else
		{
			ternary_77509 = qstr::misses.id ();
		}
		bi::bprint (
		    bi::sprintf (qstr::meleearc_s_shove_0f_deg_off, E (G->self)->classname.bits (), off, cone, t1, reach, ternary_77509));
	}
	// if(!lands)
	if (!QI (lands))
	{
		// dprint(sprintf("enemy shove: %s missed (the player %.0f units away, %.0f deg off)\n", self.classname, vlen(to),
		F (OFS_RETURN) = qbi::vlen (to);
		// off));
		bi::dprint (
		    bi::sprintf (qstr::enemy_shove_s_missed_the_player, E (G->self)->classname.bits (), F (OFS_RETURN), off));
		// return;
		return;
	}
	// float enforcer = self.classname == "monster_enforcer";
	enforcer = QCPP_SEQ (E (G->self)->classname, qstr::monster_enforcer);
	// float vore = self.vr_eshove_kind == VR_ESHOVE_VORE;
	vore = (E (G->self)->vr_eshove_kind == eshoveVore);
	// float dmg = cvar_hget(cvarh_vr_enemy_shove_damage) *
	// (enforcer ? max(0, cvar_hget(cvarh_vr_enemy_shove_enforcer_damage)) :
	t1 = qbi::cvar_hget (G->cvarh_vr_enemy_shove_damage);
	if (enforcer != 0.0f)
	{
		t0 = QI (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemy_shove_enforcer_damage)));
		ternary_77513 = QF (t0);
		// (vore ? max(0, cvar_hget(cvarh_vr_enemy_shove_vore_damage)) : 1));
	}
	else
	{
		if (vore != 0.0f)
		{
			t0 = QI (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemy_shove_vore_damage)));
			ternary_77514 = QF (t0);
		}
		else
		{
			ternary_77514 = 1.0f;
		}
		ternary_77513 = ternary_77514;
	}
	dmg = t1 * ternary_77513;
	const bool client = ((int)E (p)->flags & (int)qk::FL_CLIENT) != 0;
	if (!client)
	{
		dmg = qbi::cvar_hget (G->cvarh_vr_dmg_gun_bash); // (another monster: a gun's bash, no slide)
	}
	// float healthBefore = p.health;
	healthBefore = E (p)->health;
	// vr_parried = 0;
	G->vr_parried = 0.0f;
	// self.vr_eshove_striking = TRUE;
	game::self ().set (&qfields::vr_eshove_striking, G->TRUE_);
	// if(dmg > 0)
	if (dmg > 0.0f)
	{
		// T_Damage(p, self, self, dmg);
		qc::T_Damage (Ent (p), G->self, G->self, dmg);
	}
	// self.vr_eshove_striking = FALSE;
	game::self ().set (&qfields::vr_eshove_striking, 0.0f);
	// float parried = vr_parried;
	parried = G->vr_parried;
	// float dist = cvar_hget(cvarh_vr_enemy_shove_distance) *
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_enemy_shove_distance);
	// (enforcer ? max(0, cvar_hget(cvarh_vr_enemy_shove_enforcer_distance)) :
	t1 = F (OFS_RETURN);
	if (enforcer != 0.0f)
	{
		t0 = QI (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemy_shove_enforcer_distance)));
		ternary_77518 = QF (t0);
		// (vore ? max(0, cvar_hget(cvarh_vr_enemy_shove_vore_distance)) : 1));
	}
	else
	{
		if (vore != 0.0f)
		{
			t0 = QI (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemy_shove_vore_distance)));
			ternary_77519 = QF (t0);
		}
		else
		{
			ternary_77519 = 1.0f;
		}
		ternary_77518 = ternary_77519;
	}
	dist = t1 * ternary_77518;
	if (!client || qbi::cvar_hget (G->cvarh_vr_enemy_shove) == 0.0f)
	{
		dist = 0.0f; // (Enemy Shoves off: the blow alone)
	}
	// if(parried)
	if (parried != 0.0f)
	{
		// dist = dist * (1 - min(1, max(0, cvar_hget(cvarh_vr_enemy_shove_parry_reduction))));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_enemy_shove_parry_reduction);
		t0 = QI (1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN))));
		dist = dist * QF (t0);
	}
	// if(self.vr_foegrab_hold > 0)
	if (E (G->self)->vr_foegrab_hold > 0.0f)
	{
		// if(cvar_hget(cvarh_vr_foegrab_shove) == 1)
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_foegrab_shove) == 1.0f);
		if (t0)
		{
			// self.vr_foegrab_letgo = 1;
			game::self ().set (&qfields::vr_foegrab_letgo, 1.0f);
			// dprint(sprintf("enemy shove: %s breaks free of the hold (%.2f)\n", self.classname, self.vr_foegrab_hold));
			bi::dprint (bi::sprintf (qstr::enemy_shove_s_breaks_free_of,
			                         E (G->self)->classname.bits (),
			                         E (G->self)->vr_foegrab_hold));
			// else
			// float resisted = min(1, max(0, cvar_hget(cvarh_vr_foegrab_shove_resist))) * min(1, self.vr_foegrab_hold);
		}
		else
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_foegrab_shove_resist);
			F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
			t0 = QI (qbi::min_ (1.0f, F (OFS_RETURN)));
			resisted = QF (t0) * qbi::min_ (1.0f, E (G->self)->vr_foegrab_hold);
			// self.vr_foegrab_hold, resisted * 100));
			bi::dprint (bi::sprintf (qstr::enemy_shove_s_is_held_2f,
			                         E (G->self)->classname.bits (),
			                         E (G->self)->vr_foegrab_hold,
			                         resisted * 100.0f));
			// dist = dist * (1 - resisted);
			dist = dist * (1.0f - resisted);
			// sound(self, CHAN_WEAPON, "vr/shove.wav", parried ? 0.5 : 1, ATTN_NORM);
		}
	}
	if (parried != 0.0f)
	{
		ternary_77521 = 0.5f;
	}
	else
	{
		ternary_77521 = 1.0f;
	}
	qc::sound (G->self, G->TRUE_, qstr::vr_shove_wav, ternary_77521, G->TRUE_);
	// VR_EnemyShove_Push(p, to, dist);
	qc::VR_EnemyShove_Push (Ent (p), to, dist);
	// if(dist > 0)
	if (dist > 0.0f)
	{
		// VR_Climb_KnockOff(p, sprintf("%s's shove", self.classname)); // (hanging from a hold: you let go, and slide)
		bi::sprintf (qstr::s_s_shove, E (G->self)->classname.bits ());
		qc::VR_Climb_KnockOff (Ent (p), game::Str (QI (F (OFS_RETURN))));
	}
	if (client)
	{
		qc::VR_AG_ShoveLanded (game::self ());
	}
	// if(!parried)
	if (client && !QI (parried))
	{
		// entity oldSelf = self;
		// self = p;
		const SelfScope selfScope {Ent (p)};
		// haptic(cVR_MainHand, 0.0, 0.2, 50, 0.8);
		bi::haptic (G->TRUE_, 0.0f, 0.200000003f, 50.0f, 0.800000012f);
		// haptic(cVR_OffHand, 0.0, 0.2, 50, 0.8);
		bi::haptic (G->cVR_OffHand, 0.0f, 0.200000003f, 50.0f, 0.800000012f);
		// self = oldSelf;
	}
	// self.classname, parried == 1 ? " (parried)" : (parried == 2 ? " (parried, crossed arms)" : ""), dmg,
	if (parried == 1.0f)
	{
		ternary_77523 = qstr::parried.id ();
	}
	else
	{
		if (parried == 2.0f)
		{
			ternary_77524 = qstr::parried_crossed_arms.id ();
		}
		else
		{
			ternary_77524 = qstr::empty.id ();
		}
		ternary_77523 = ternary_77524;
		// healthBefore, p.health, dist, self.frame));
	}
	bi::dprint (bi::sprintf (qstr::enemy_shove_s_shoves_the_player,
	                         E (G->self)->classname.bits (),
	                         ternary_77523,
	                         dmg,
	                         healthBefore,
	                         E (p)->health,
	                         dist,
	                         E (G->self)->frame));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_EnemyShove_Ready ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_EnemyShove_Ready (Ent (I (OFS_PARM0)));
}
void VR_EnemyShove_Reach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_EnemyShove_Reach (Ent (I (OFS_PARM0)));
}
void VR_EnemyShove_Target ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_EnemyShove_Target (game::self (), Ent (I (OFS_PARM0))).ofs ();
}
void VR_EnemyShove_Play ()
{
	float* const qg = qcvm->globals;
	qc::VR_EnemyShove_Play ();
	QCPP_DONEG ();
}
void VR_EnemyShove_Check ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_EnemyShove_Check ();
}
void VR_EnemyShove_Push ()
{
	float* const qg = qcvm->globals;
	qc::VR_EnemyShove_Push (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_EnemyShove_PlayerFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_EnemyShove_PlayerFrame (game::self ());
	QCPP_DONEG ();
}
void VR_EnemyShove_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_EnemyShove_Hit ();
	QCPP_DONEG ();
}
} // namespace qct
