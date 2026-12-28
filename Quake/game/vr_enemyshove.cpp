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
#include "vr/vr_agpose_shared.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
} // namespace fld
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
	// (time >= m.pain_finished || m.vr_eshove_kind == VR_ESHOVE_VORE) && !m.charmed;
	return (E (m)->health > 0.0f) && (E (m)->movetype == qk::MOVETYPE_STEP) &&
	       (float)((int)E (m)->flags & (int)qk::FL_ONGROUND) && (E (m)->vr_shove == G->world) &&
	       ((G->time >= E (m)->pain_finished) || (E (m)->vr_eshove_kind == eshoveVore)) && !E (m)->charmed;
}

// vr_enemyshove.qc:52
float VR_EnemyShove_Reach (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Reach);
	float radius = qbi::max_ (qbi::fabs (E (m)->mins.x), qbi::fabs (E (m)->maxs.x));
	radius = qbi::max_ (radius, qbi::max_ (qbi::fabs (E (m)->mins.y), qbi::fabs (E (m)->maxs.y)));
	// if(m.vr_eshove_kind == VR_ESHOVE_VORE)
	if (E (m)->vr_eshove_kind == eshoveVore)
	{
		glm::vec3 lo = bi::drawnbounds (m, 0.0f);
		glm::vec3 hi = bi::drawnbounds (m, 1.0f);
		radius = qbi::max_ (radius,
		                    qbi::max_ (qbi::max_ (qbi::fabs (lo.x), qbi::fabs (hi.x)),
		                               qbi::max_ (qbi::fabs (lo.y), qbi::fabs (hi.y))));
	}
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_enemy_shove_range);
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = radius - 16.0f;
	float t0 = F (OFS_RETURN);
	QCPP_BUILTIN (161619, 2, 58); // max
	return t0 + F (OFS_RETURN);
}

// vr_enemyshove.qc:67
Ent VR_EnemyShove_Target (Ent self, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Target);
	float t90;
	float reach = qc::VR_EnemyShove_Reach (m);
	int best = G->world.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		glm::vec3 to = E (p)->origin - E (m)->origin;
		float up = to.z;
		to.z = 0.0f;
		float d = qbi::vlen (to);
		bool t0 = ((d <= reach) && (qbi::fabs (up) <= qk::VR_ESHOVE_HEIGHT)) && E (p)->health > 0.0f &&
		          E (p)->takedamage && !(float)((int)E (p)->flags & (int)qk::FL_NOTARGET);
		if (t0)
		{
			t90 = qc::visible (self, Ent (p));
		}
		if (t0 && t90)
		{
			best = p;
			reach = d;
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	return Ent (best);
}

// vr_enemyshove.qc:95
void VR_EnemyShove_Play ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Play);
	if (E (G->self)->vr_ag != 0.0f)
	{
		qc::VR_AGP_Shove ();
		return;
	}
	QCALLD (E (G->self)->th_vrshove);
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
	int ternary;
	G->vr_eshove_holdfire = 0.0f;
	float t0 = E (G->self)->vr_ag;
	float t1 = (t0 != 0.0f) &&
	           (E (G->self)->vr_ag_wid < 0.0f || qc::VR_AG_Class (E (G->self)->vr_ag_wid) <= VR_AG_CLASS_MELEE);
	if (t0 && t1 && (qbi::cvar_hget (G->cvarh_vr_agrunt_shove) < 2.0f))
	{
		// (an armed grunt's fists or melee weapon: its own blows, vr_armedgrunt_pose.qc; vr_agrunt_shove 2 also the shove)
		return 0.0f;
	}
	t1 = E (G->self)->vr_oblivious;
	if (!qc::VR_EnemyShove_Can (game::self ()) || t1)
	{
		// (oblivious until hurt: it never shoves, however near you stand)
		return 0.0f;
	}
	if (E (G->self)->enemy == G->world && qc::VR_Stealth_MeterOn (game::self ()))
	{
		// (the stealth AI: an idle monster hasn't noticed you, however near; touching it gives you away)
		return 0.0f;
	}
	// (self.vr_eshove_kind == VR_ESHOVE_VORE && !cvar_hget(cvarh_vr_enemy_shove_vore)))
	if (!qbi::cvar_hget (G->cvarh_vr_enemy_shove) ||
	    ((E (G->self)->vr_eshove_kind == eshoveVore) && !qbi::cvar_hget (G->cvarh_vr_enemy_shove_vore)))
	{
		game::self ().set (&qfields::vr_eshove_near, 0.0f);
		return 0.0f;
	}
	int p = qc::VR_EnemyShove_Target (game::self (), G->self).ofs ();
	if ((p == G->world.ofs ()) || (E (G->self)->enemy != G->world && E (G->self)->enemy.ofs () != p))
	{
		// (busy with another enemy: no shoving its own way through)
		game::self ().set (&qfields::vr_eshove_near, 0.0f);
		return 0.0f;
	}
	if (!QI (E (G->self)->vr_eshove_near))
	{
		game::self ().set (&qfields::vr_eshove_near, G->time);
	}
	// (an armed humanoid at once: launchershove)
	if ((E (G->self)->vr_ag == 0.0f &&
	     (G->time - E (G->self)->vr_eshove_near) < qbi::cvar_hget (G->cvarh_vr_enemy_shove_delay)) ||
	    (G->time < E (G->self)->vr_eshove_next))
	{
		// vr_eshove_holdfire = ((self.vr_eshove_kind == VR_ESHOVE_VORE) && (time >= self.vr_eshove_next) &&
		G->vr_eshove_holdfire = (E (G->self)->vr_eshove_kind == eshoveVore) &&
		                        (G->time >= E (G->self)->vr_eshove_next) && (E (G->self)->enemy.ofs () == p);
		return 0.0f;
	}
	if (!QI (qc::VR_EnemyShove_Ready (G->self)))
	{
		// (developer 1, at most twice a second)
		if (G->time >= E (G->self)->vr_eshove_logged)
		{
			game::self ().set (&qfields::vr_eshove_logged, G->time + 0.5f);
			if (E (G->self)->vr_shove != G->world)
			{
				ternary = qstr::knocked_away.id ();
			}
			else
			{
				ternary = G->time < E (G->self)->pain_finished
				              ? qstr::staggered.id ()
				              : (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND))
				                     ? qstr::off_the_floor.id ()
				                     : qstr::charmed.id ());
			}
			bi::dprint (bi::sprintf (qstr::enemy_shove_s_can_t_shove,
			                         E (G->self)->classname.bits (),
			                         ternary,
			                         E (G->self)->origin,
			                         E (G->self)->velocity));
		}
		return 0.0f;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->angles.y);
	glm::vec3 toP = E (p)->origin - E (G->self)->origin;
	toP.z = 0.0f;
	if (qdot (G->v_forward, qbi::normalize (toP)) < 0.5f)
	{
		if (E (G->self)->enemy == G->world)
		{
			game::self ().set (&qfields::enemy, Ent (p));
			// (idle, you behind it: it notices you, as Quake's FindTarget would up close)
			qc::FoundTarget (game::self ());
			return 1.0f;
		}
		// vr_eshove_holdfire = ((self.vr_eshove_kind == VR_ESHOVE_VORE) && (self.enemy == p)); // (turns, then shoves)
		G->vr_eshove_holdfire = (E (G->self)->vr_eshove_kind == eshoveVore) && (E (G->self)->enemy.ofs () == p);
		return 0.0f;
	}
	game::self ().set (&qfields::vr_eshove_next, G->time + qbi::cvar_hget (G->cvarh_vr_enemy_shove_cooldown));
	// (the delay counts again after it)
	game::self ().set (&qfields::vr_eshove_near, 0.0f);
	game::self ().set (&qfields::vr_eshove_target, Ent (p));
	if (E (G->self)->enemy.ofs () != p)
	{
		game::self ().set (&qfields::enemy, Ent (p));
		qc::FoundTarget (game::self ());
		if (E (G->self)->enemy.ofs () != p)
		{
			// (charmed)
			return 0.0f;
		}
	}
	t0 = qbi::vlen (toP);
	float t90 = qc::VR_EnemyShove_Reach (G->self);
	bi::dprint (
	    bi::sprintf (qstr::enemy_shove_s_starts_its_shove, E (G->self)->classname.bits (), G->time, E (G->self)->frame, t0, t90));
	qc::VR_EnemyShove_Play ();
	return 1.0f;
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
	xDir.z = 0.0f;
	xDir = qbi::normalize (xDir);
	if ((xDist <= 0.0f) || qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return;
	}
	p.set (&qfields::vr_eshove_dir, xDir);
	float half = (qk::VR_ESHOVE_DECEL * G->frametime) * 0.5f;
	// p.vr_eshove_speed = sqrt(half * half + 2 * VR_ESHOVE_DECEL * xDist) - half;
	p.set (&qfields::vr_eshove_speed, qbi::sqrt ((half * half) + (2400.0f * xDist)) - half);
	p.set (&qfields::vr_eshove_from, E (p)->origin);
}

// vr_enemyshove.qc:209
void VR_EnemyShove_PlayerFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_PlayerFrame);
	if (self->vr_eshove_speed <= 0.0f)
	{
		return;
	}
	if (self->health <= 0.0f || self->movetype != qk::MOVETYPE_WALK)
	{
		self.set (&qfields::vr_eshove_speed, 0.0f);
		return;
	}
	float s = self->vr_eshove_speed;
	QSETF (self, fld::velocity_x, 161907, self->vr_eshove_dir.x * s);
	QSETF (self, fld::velocity_y, 161911, self->vr_eshove_dir.y * s);
	self.set (&qfields::vr_eshove_speed, qbi::max_ (0.0f, s - (qk::VR_ESHOVE_DECEL * G->frametime)));
	if (self->vr_eshove_speed <= 0.0f)
	{
		glm::vec3 moved = self->origin - self->vr_eshove_from;
		moved.z = 0.0f;
		bi::dprint (bi::sprintf (qstr::enemy_shove_the_player_slid_1f, qbi::vlen (moved)));
	}
}

// vr_enemyshove.qc:233
void VR_EnemyShove_Hit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyShove_Hit);
	int p = E (G->self)->vr_eshove_target.ofs ();
	game::self ().set (&qfields::vr_eshove_target, G->world);
	if ((p == G->world.ofs ()) || (E (p)->health <= 0.0f) || !E (p)->takedamage)
	{
		return;
	}
	glm::vec3 to = E (p)->origin - E (G->self)->origin;
	float up = to.z;
	to.z = 0.0f;
	float off = bi::anglemod (bi::vectoyaw (to) - E (G->self)->angles.y);
	off = off > 180.0f ? 360.0f - off : off;
	float cone = qc::VR_MeleeArc_ShoveAngle ();
	float reach = qc::VR_EnemyShove_Reach (G->self) + 16.0f;
	game::self ().set (&qfields::vr_melee_blow_reach, reach);
	game::self ().set (&qfields::vr_melee_blow_time, G->time);
	float lands = (qbi::vlen (to) <= reach) && (qbi::fabs (up) <= qk::VR_ESHOVE_HEIGHT) && (off <= cone);
	if (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_debug) != 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::meleearc_s_shove_0f_deg_off,
		                         E (G->self)->classname.bits (),
		                         off,
		                         cone,
		                         qbi::vlen (to),
		                         reach,
		                         lands != 0.0f ? qstr::lands.id () : qstr::misses.id ()));
	}
	if (!QI (lands))
	{
		bi::dprint (
		    bi::sprintf (qstr::enemy_shove_s_missed_the_player, E (G->self)->classname.bits (), qbi::vlen (to), off));
		return;
	}
	float enforcer = QCPP_SEQ (E (G->self)->classname, qstr::monster_enforcer);
	// float vore = self.vr_eshove_kind == VR_ESHOVE_VORE;
	float vore = (E (G->self)->vr_eshove_kind == eshoveVore);
	float t1 = qbi::cvar_hget (G->cvarh_vr_enemy_shove_damage);
	float dmg = t1 * (enforcer != 0.0f
	                      ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemy_shove_enforcer_damage))
	                      : (vore != 0.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemy_shove_vore_damage)) : 1.0f));
	const bool client = ((int)E (p)->flags & (int)qk::FL_CLIENT) != 0;
	if (!client)
	{
		dmg = qbi::cvar_hget (G->cvarh_vr_dmg_gun_bash); // (another monster: a gun's bash, no slide)
	}
	float healthBefore = E (p)->health;
	G->vr_parried = 0.0f;
	game::self ().set (&qfields::vr_eshove_striking, 1.0f);
	if (dmg > 0.0f)
	{
		qc::T_Damage (Ent (p), G->self, G->self, dmg);
	}
	game::self ().set (&qfields::vr_eshove_striking, 0.0f);
	float parried = G->vr_parried;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_enemy_shove_distance);
	t1 = F (OFS_RETURN);
	float dist = t1 *
	             (enforcer != 0.0f
	                  ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemy_shove_enforcer_distance))
	                  : (vore != 0.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemy_shove_vore_distance)) : 1.0f));
	if (!client || qbi::cvar_hget (G->cvarh_vr_enemy_shove) == 0.0f)
	{
		dist = 0.0f; // (Enemy Shoves off: the blow alone)
	}
	if (parried != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_enemy_shove_parry_reduction);
		dist = dist * (1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN))));
	}
	if (E (G->self)->vr_foegrab_hold > 0.0f)
	{
		if (qbi::cvar_hget (G->cvarh_vr_foegrab_shove) == 1.0f)
		{
			game::self ().set (&qfields::vr_foegrab_letgo, 1.0f);
			bi::dprint (bi::sprintf (qstr::enemy_shove_s_breaks_free_of,
			                         E (G->self)->classname.bits (),
			                         E (G->self)->vr_foegrab_hold));
		}
		else
		{
			F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_foegrab_shove_resist));
			float resisted = qbi::min_ (1.0f, F (OFS_RETURN)) * qbi::min_ (1.0f, E (G->self)->vr_foegrab_hold);
			bi::dprint (bi::sprintf (qstr::enemy_shove_s_is_held_2f,
			                         E (G->self)->classname.bits (),
			                         E (G->self)->vr_foegrab_hold,
			                         resisted * 100.0f));
			dist = dist * (1.0f - resisted);
			// sound(self, CHAN_WEAPON, "vr/shove.wav", parried ? 0.5 : 1, ATTN_NORM);
		}
	}
	qc::sound (G->self, 1.0f, qstr::vr_shove_wav, parried != 0.0f ? 0.5f : 1.0f, 1.0f);
	qc::VR_EnemyShove_Push (Ent (p), to, dist);
	if (dist > 0.0f)
	{
		// (hanging from a hold: you let go, and slide)
		bi::sprintf (qstr::s_s_shove, E (G->self)->classname.bits ());
		qc::VR_Climb_KnockOff (Ent (p), game::Str (QI (F (OFS_RETURN))));
	}
	if (client)
	{
		qc::VR_AG_ShoveLanded (game::self ());
	}
	if (client && !QI (parried))
	{
		const SelfScope selfScope {Ent (p)};
		bi::haptic (qk::cVR_MainHand, 0.0f, 0.200000003f, 50.0f, 0.800000012f);
		bi::haptic (qk::cVR_OffHand, 0.0f, 0.200000003f, 50.0f, 0.800000012f);
	}
	int ternary_77523 = parried == 1.0f ? qstr::parried.id ()
	                                    : (parried == 2.0f ? qstr::parried_crossed_arms.id () : qstr::empty.id ());
	bi::dprint (bi::sprintf (qstr::enemy_shove_s_shoves_the_player,
	                         E (G->self)->classname.bits (),
	                         ternary_77523,
	                         dmg,
	                         healthBefore,
	                         E (p)->health,
	                         dist,
	                         E (G->self)->frame));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
