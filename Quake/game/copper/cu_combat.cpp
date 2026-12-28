// cu_combat.cpp -- the game code of QuakeC's copper/cu_combat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_combat.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "../vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int frags = 49;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_killed_monster = 21941;
constexpr int cu_Killed = 21942;
constexpr int cu_PainFinished = 21943;
constexpr int cu_ClearMultiDamage = 21944;
constexpr int cu_ApplyMultiDamage = 21945;
constexpr int cu_AddMultiDamage = 21946;
constexpr int cu_CanDamage = 21947;
constexpr int cu_DamageCanKill = 21948;
constexpr int cu_ArmorSave = 21949;
constexpr int cu_T_ReactToDamage = 21950;
constexpr int cu_T_Damage = 21951;
constexpr int cu_T_DamageApply = 21952;
constexpr int cu_T_RadiusDamage = 21953;
constexpr int cu_T_Heal = 21954;
constexpr int cu_SUB_Null = 21828;
constexpr int cu_SUB_Remove = 21829;
constexpr int cu_multi_killed = 22417;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm boss {61606}; // "boss"
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm explobox {75710}; // "explobox"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm items_protect3_wav {53769}; // "items/protect3.wav"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm you_are_healed_by {75711}; // "You are healed by "
constexpr game::StrImm zombie {55627}; // "zombie"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_combat.qc:14
void cu_killed_monster ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_killed_monster);
	G->killed_monsters = G->killed_monsters + 1.0f;
	qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
}

// copper/cu_combat.qc:25
void cu_Killed (Ent cu_targ, Ent cu_attacker, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Killed);
	// catches a lot of misc cases like a shootable door firing a trigger_secret
	G->cu_activator = cu_attacker;
	int cu_oself = G->self.ofs ();
	G->self = cu_targ;
	if (E (G->self)->health < -99.0f)
	{
		// don't let sbar look bad
		game::self ().set (&qfields::health, -99.0f);
	}
	// doors, triggers, etc
	if ((E (G->self)->movetype == qk::MOVETYPE_PUSH) ||
	    ((E (G->self)->movetype == qk::MOVETYPE_NONE) && QCPP_SNE (E (G->self)->classname, qstr::player) &&
	     !(float)((int)E (G->self)->flags & (int)qk::FL_MONSTER)))
	{
		QCALLD (E (G->self)->cu_th_die);
		G->self = Ent (cu_oself);
		return;
	}
	qc::cu_ai_floatmove_start (game::self ());
	game::self ().set (&qfields::enemy, cu_attacker);
	game::self ().set (&qfields::deadflag, qk::DEAD_DYING);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	game::self ().set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
	if (G->coop && (G->coop != 0.0f) && QCPP_SEQ (E (cu_attacker)->classname, qstr::player))
	{
		if (QCPP_SEQ (E (G->self)->classname, qstr::player))
		{
			QSETF (cu_attacker, fld::frags, 787321, E (cu_attacker)->frags - 5.0f);
		}
		else
		{
			QSETF (cu_attacker, fld::frags, 787326, E (cu_attacker)->frags + 1.0f);
		}
	}
	if (QCPP_SNE (E (G->self)->classname, qstr::player) &&
	    (float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_PLUNGE))
	{
		bi::setmodel (G->self, G->cu_string_null);
		game::self ().set (&qfields::health, 0.0f);
		game::self ().set (&qfields::think, game::Fn (fnum::cu_SUB_Remove));
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
	}
	else
	{
		QCALLD (E (G->self)->cu_th_die);
	}
	if ((float)((int)E (G->self)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_FLY) != 0.0f)
		{
			game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_FLY);
		}
		if ((float)((int)E (G->self)->flags & (int)qk::FL_SWIM) != 0.0f)
		{
			game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_SWIM);
		}
		// bump the monster counter
		qc::cu_killed_monster ();
		qc::cu_monster_death_use ();
	}
	if (QCPP_SEQ (E (G->self)->classname, qstr::player))
	{
		qc::cu_ClientObituary (game::self (), cu_dmgtype);
	}
	G->self = Ent (cu_oself);
}

// copper/cu_combat.qc:94
void cu_PainFinished (Ent self, float cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_PainFinished);
	self.set (&qfields::cu_pain_finished, G->time + cu_t);
}

// copper/cu_combat.qc:113
void cu_ClearMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ClearMultiDamage);
	G->cu_multi_ent = G->world;
}

// copper/cu_combat.qc:118
void cu_ApplyMultiDamage (float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ApplyMultiDamage);
	if (!G->cu_multi_ent)
	{
		return;
	}
	int cu_head = G->cu_multi_ent.ofs ();
	while (frame.turn () && cu_head)
	{
		qc::cu_T_Damage (Ent (cu_head), G->self, G->self, E (cu_head)->cu_multi_dmg, cu_dmgtype);
		Ent (cu_head).set (&qfields::cu_multi_dmg, 0.0f);
		cu_head = E (cu_head)->cu_multidmg_chain.ofs ();
	}
	G->cu_multi_ent = G->world;
}

// copper/cu_combat.qc:134
void cu_AddMultiDamage (Ent cu_hit, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_AddMultiDamage);
	int cu_head;
	if (!cu_hit)
	{
		return;
	}
	if (!G->cu_multi_ent)
	{
		G->cu_multi_ent = cu_hit;
		cu_head = cu_hit.ofs ();
		Ent (cu_head).set (&qfields::cu_multidmg_chain, G->world);
		// in case of stale values
		Ent (cu_head).set (&qfields::cu_multi_dmg, 0.0f);
	}
	else if (cu_hit != G->cu_multi_ent)
	{
		cu_head = G->cu_multi_ent.ofs ();
		while (frame.turn () && cu_head)
		{
			if (cu_head == cu_hit.ofs ())
			{
				break;
			}
			cu_head = E (cu_head)->cu_multidmg_chain.ofs ();
		}
		if (!cu_head)
		{
			cu_hit.set (&qfields::cu_multidmg_chain, G->cu_multi_ent);
			G->cu_multi_ent = cu_hit;
			cu_head = cu_hit.ofs ();
			// in case of stale values
			Ent (cu_head).set (&qfields::cu_multi_dmg, 0.0f);
		}
	}
	else
	{
		cu_head = G->cu_multi_ent.ofs ();
	}
	Ent (cu_head).set (&qfields::cu_multi_dmg, E (cu_head)->cu_multi_dmg + cu_damage);
}

// copper/cu_combat.qc:180
float cu_CanDamage (Ent self, Ent cu_targ, glm::vec3 cu_srcorg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CanDamage);
	glm::vec3 cu_corner;
	if (E (cu_targ)->movetype == qk::MOVETYPE_PUSH)
	{
		cu_corner = qc::cu_BoundsCenter (cu_targ);
		if (qbi::vlen (cu_srcorg - cu_corner) > 512.0f)
		{
			// too far
			return 0.0f;
		}
		qc::cu_traceline2 (cu_srcorg, cu_corner, self, qk::cu_TRACE_NOMONSTERS);
		if (G->trace_fraction == 1.0f)
		{
			return 1.0f;
		}
		if (G->trace_ent == cu_targ)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	float cu_dist = qbi::vlen (cu_srcorg - E (cu_targ)->origin);
	if (cu_dist > 512.0f)
	{
		// too far
		return 0.0f;
	}
	qc::cu_traceline2 (cu_srcorg, E (cu_targ)->origin, self, qk::cu_TRACE_NOMONSTERS);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	if (cu_dist > 256.0f)
	{
		// skip extra traces beyond sensible explosion sizes
		return 0.0f;
	}
	cu_corner = qc::cu_Vector (0.0f, 0.0f, E (cu_targ)->maxs.z);
	qc::cu_traceline2 (cu_srcorg, E (cu_targ)->origin + cu_corner, self, qk::cu_TRACE_NOMONSTERS);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	cu_corner = qc::cu_Vector (0.0f, 0.0f, E (cu_targ)->mins.z);
	qc::cu_traceline2 (cu_srcorg, E (cu_targ)->origin + cu_corner, self, qk::cu_TRACE_NOMONSTERS);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	cu_corner = (E (cu_targ)->size * 0.5f) - glm::vec3 (1.0f, 1.0f, 0.0f);
	cu_corner.z = 0.0f;
	bi::traceline (cu_srcorg, E (cu_targ)->origin + cu_corner, 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	cu_corner.x = cu_corner.x * -1.0f;
	bi::traceline (cu_srcorg, E (cu_targ)->origin + cu_corner, 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	cu_corner.y = cu_corner.y * -1.0f;
	bi::traceline (cu_srcorg, E (cu_targ)->origin + cu_corner, 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	cu_corner.x = cu_corner.x * -1.0f;
	bi::traceline (cu_srcorg, E (cu_targ)->origin + cu_corner, 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_combat.qc:259
float cu_DamageCanKill (Ent cu_targ, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DamageCanKill);
	if (cu_damage <= 0.0f)
	{
		return 0.0f;
	}
	if (!E (cu_targ)->takedamage || (float)((int)E (cu_targ)->cu_customflags & (int)qk::cu_CFL_UNDYING) ||
	    (float)((int)E (cu_targ)->flags & (int)qk::FL_GODMODE) ||
	    (float)((int)E (cu_targ)->items & (int)qk::IT_INVULNERABILITY))
	{
		return 0.0f;
	}
	float t90 = qc::cu_ArmorSave (cu_targ, cu_damage, 0.0f);
	return (t90 + E (cu_targ)->health) <= cu_damage;
}

// copper/cu_combat.qc:281
float cu_ArmorSave (Ent cu_targ, float cu_damage, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ArmorSave);
	float cu_save;
	if (!QI (cu_damage))
	{
		return 0.0f;
	}
	if (!QI (E (cu_targ)->takedamage))
	{
		return 0.0f;
	}
	if ((float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_NOARMOR) || (E (cu_targ)->armorvalue <= 0.0f))
	{
		return 0.0f;
	}
	float t0 = (float)((int)E (cu_targ)->flags & (int)qk::FL_GODMODE);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::cu_has_invuln (cu_targ);
	}
	if (t0 || F (OFS_RETURN))
	{
		return 0.0f;
	}
	float cu_savefrac = E (cu_targ)->armortype * cu_damage;
	if (QCPP_SEQ (E (cu_targ)->classname, qstr::player))
	{
		cu_save = qbi::floor (cu_savefrac);
		cu_savefrac = cu_savefrac - cu_save;
		if (qbi::random () < cu_savefrac)
		{
			cu_save = cu_save + 1.0f;
		}
	}
	else
	{
		cu_save = qbi::ceil (cu_savefrac);
	}
	cu_save = qc::cu_min (cu_save, E (cu_targ)->armorvalue);
	return cu_save;
}

// copper/cu_combat.qc:326
void cu_T_ReactToDamage (Ent cu_attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_ReactToDamage);
	// if (!(cu_attacker.flags & (cu_FL_MONSTER|cu_FL_CLIENT))) break;
	if (!QI ((float)((int)E (cu_attacker)->flags & (int)40.0f)))
	{
	}
	else if (cu_attacker == G->self)
	{
	}
	else if (QCPP_SEQ (E (cu_attacker)->cu_type, qstr::boss))
	{
	}
	else if (G->time < E (G->self)->cu_dmgtime)
	{
	}
	else
	{
		if ((cu_attacker == E (G->self)->enemy) && (float)((int)E (cu_attacker)->flags & (int)qk::FL_MONSTER))
		{
			// .frags used on monsters as a 'give up on infighting' timer
			game::self ().set (&qfields::frags, 0.0f);
		}
		else if (QCPP_SEQ (E (cu_attacker)->classname, qstr::player))
		{
			if (QI (QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player)))
			{
				game::self ().set (&qfields::enemy, cu_attacker);
				qc::cu_FoundTarget ();
			}
			else
			{
				game::self ().set (&qfields::enemy, cu_attacker);
			}
			if (G->coop != 0.0f)
			{
				// players pull guaranteed aggro for 2 seconds before infighting can distract
				game::self ().set (&qfields::cu_dmgtime, (G->time + 2.0f) + qbi::random ());
			}
			else
			{
				game::self ().set (&qfields::cu_dmgtime, G->time + qbi::random ());
			}
		}
		else
		{
			if ((float)((int)E (G->self)->flags & (int)qk::FL_SWIM) &&
			    (bi::pointcontents (E (cu_attacker)->origin) > qk::CONTENT_WATER))
			{
			}
			else
			{
				if (QCPP_SNE (E (G->self)->cu_type, QI (E (cu_attacker)->cu_type.bits ())) ||
				    QCPP_SEQ (E (G->self)->classname, qstr::monster_army))
				{
					if (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player))
					{
						game::self ().set (&qfields::cu_oldenemy, E (G->self)->enemy);
					}
					game::self ().set (&qfields::enemy, cu_attacker);
					// focus on infight for a minumum of 1 second
					game::self ().set (&qfields::cu_dmgtime, (G->time + 1.0f) + qbi::random ());
					qc::cu_FoundTarget ();
				}
			}
		}
	}
	if ((float)((int)E (G->self)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		// (cu_attacker.flags & (cu_FL_MONSTER|cu_FL_CLIENT)), // waketarget if attacker isn't world
		float t0 = (float)((int)E (cu_attacker)->flags & (int)40.0f);
		// half health threshold
		// not dead yet
		qc::cu_monster_alt_use (t0, 1.0f, E (G->self)->health <= qbi::floor (E (G->self)->max_health * 0.5f), 0.0f);
	}
}

// copper/cu_combat.qc:401
void cu_T_Damage (Ent cu_targ, Ent cu_inflictor, Ent cu_attacker, float cu_damage, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_Damage);
	// QVR: ours take it by our T_Damage (vr_copper_bridge.qc)
	if (qc::VR_CU_DamageOurs (cu_targ, cu_inflictor, cu_attacker, cu_damage) != 0.0f)
	{
		return;
	}
	const float cuBefore = E (cu_targ)->health; // QVR (sysdmg): what Copper's damage took, for our hooks
	qc::cu_T_DamageApply (cu_targ, cu_inflictor, cu_attacker, cu_damage, cu_dmgtype);
	qc::VR_CU_PostHit (cu_targ, cu_inflictor, cu_attacker, cuBefore - E (cu_targ)->health);
	// cu_targ.cu_customflags = cu_not(cu_targ.cu_customflags, cu_CFL_AXEHITME | cu_CFL_ZAPPED);
	cu_targ.set (&qfields::cu_customflags, qc::cu_not (E (cu_targ)->cu_customflags, 6.0f));
}

// copper/cu_combat.qc:408
void cu_T_DamageApply (Ent cu_targ, Ent cu_inflictor, Ent cu_attacker, float cu_damage, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_DamageApply);
	if (!cu_damage || !E (cu_targ)->takedamage)
	{
		return;
	}
	if (cu_targ == cu_attacker)
	{
		if (QCPP_SEQ (E (cu_attacker)->cu_type, qstr::boss))
		{
			return;
		}
		if (QCPP_SEQ (E (cu_attacker)->classname, qstr::monster_ogre) ||
		    QCPP_SEQ (E (cu_attacker)->classname, qstr::monster_shalrath))
		{
			return;
		}
	}
	G->cu_damage_attacker = cu_attacker;
	// don't let target_items quad-damage you
	if (qc::cu_has_quad (cu_attacker) && !(float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_SCRIPT))
	{
		cu_damage = cu_damage * 4.0f;
		if (QCPP_SEQ (E (cu_targ)->classname, qstr::monster_knight) &&
		    QCPP_SEQ (E (cu_attacker)->classname, qstr::player) && QCPP_SEQ (E (cu_inflictor)->classname, qstr::spike))
		{
			cu_damage = cu_damage - 3.0f;
		}
	}
	if (QCPP_SEQ (E (cu_targ)->classname, qstr::monster_wizard) && (float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_SLIME))
	{
		return;
	}
	if (QCPP_SEQ (E (cu_targ)->classname, qstr::monster_shambler) &&
	    (float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_EXPLOSION))
	{
		cu_damage = cu_damage * 0.5f;
	}
	else if (QCPP_SEQ (E (cu_targ)->cu_type, qstr::zombie))
	{
		// always knock a zombie down at least
		if ((float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_MELEE) != 0.0f)
		{
			cu_damage = qc::cu_max (cu_damage, 20.0f);
			// else if (cu_dmgtype & (cu_DMGTYPE_ZKILL | cu_DMGTYPE_LAVA))
		}
		else if ((float)((int)cu_dmgtype & (int)258.0f) != 0.0f)
		{
			cu_damage = qc::cu_max (cu_damage, E (cu_targ)->health + 25.0f);
		}
		else if ((float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_SLIME) != 0.0f)
		{
			// slime damage is not meaningful to zombies, they'll just pain over and over
			return;
		}
	}
	if (QCPP_SEQ (E (cu_attacker)->classname, QI (E (cu_targ)->classname.bits ())))
	{
		if (QCPP_SNE (E (cu_attacker)->classname, qstr::player) && QCPP_SNE (E (cu_attacker)->classname, qstr::monster_army))
		{
			cu_damage = cu_damage * 0.5f;
		}
	}
	float t0 = (float)((int)E (cu_attacker)->flags & (int)qk::FL_MONSTER);
	if (t0 && (t0 != 0.0f) && (E (cu_attacker)->enemy == cu_targ))
	{
		cu_attacker.set (&qfields::frags, 0.0f);
	}
	if ((cu_inflictor != G->world) && (E (cu_targ)->movetype == qk::MOVETYPE_WALK))
	{
		glm::vec3 v0 = E (cu_targ)->origin;
		glm::vec3 cu_dir = v0 - qc::cu_BoundsCenter (cu_inflictor);
		cu_dir = qbi::normalize (cu_dir);
		cu_targ.set (&qfields::velocity, E (cu_targ)->velocity + ((cu_dir * cu_damage) * 8.0f));
	}
	if ((float)((int)E (cu_targ)->flags & (int)qk::FL_GODMODE) != 0.0f)
	{
		return;
	}
	if (qc::cu_has_invuln (cu_targ) != 0.0f)
	{
		if (E (cu_targ)->cu_invincible_sound < G->time)
		{
			qc::sound (cu_targ, qk::CHAN_ITEM, qstr::items_protect3_wav, 1.0f, qk::ATTN_NORM);
			cu_targ.set (&qfields::cu_invincible_sound, G->time + 1.0f);
		}
		return;
	}
	if (G->teamplay && (G->teamplay != 0.0f) && QCPP_SEQ (E (cu_attacker)->classname, qstr::player))
	{
		// because squishing a teammate is still possible
		if ((E (cu_targ)->team > 0.0f) && (E (cu_targ)->team == E (cu_attacker)->team) && (cu_targ != cu_attacker) &&
		    QCPP_SNE (E (cu_inflictor)->classname, qstr::door))
		{
			return;
		}
		if ((G->coop && (G->coop != 0.0f) && QCPP_SEQ (E (cu_targ)->classname, qstr::player)) && (cu_attacker != cu_targ))
		{
			return;
		}
	}
	cu_damage = qc::cu_max (1.0f, qbi::floor (cu_damage));
	float cu_save = qc::cu_ArmorSave (cu_targ, cu_damage, cu_dmgtype);
	cu_targ.set (&qfields::armorvalue, E (cu_targ)->armorvalue - cu_save);
	if (QCPP_SEQ (E (cu_targ)->classname, qstr::player))
	{
		qc::cu_armor_set_type (cu_targ);
	}
	float cu_take = cu_damage - cu_save;
	if ((float)((int)E (cu_targ)->cu_customflags & (int)qk::cu_CFL_UNDYING) != 0.0f)
	{
		cu_take = qc::cu_min (cu_take, E (cu_targ)->health - 1.0f);
	}
	if ((float)((int)E (cu_targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		cu_targ.set (&qfields::dmg_take, E (cu_targ)->dmg_take + cu_take);
		cu_targ.set (&qfields::dmg_save, E (cu_targ)->dmg_save + cu_save);
		cu_targ.set (&qfields::dmg_inflictor, cu_inflictor);
	}
	// be an integer dammit
	cu_targ.set (&qfields::health, qbi::ceil (E (cu_targ)->health - cu_take));
	if (E (cu_targ)->health <= 0.0f)
	{
		qc::cu_Killed (cu_targ, cu_attacker, cu_dmgtype);
		return;
	}
	const SelfScope selfScope (cu_targ);
	if (((float)((int)E (G->self)->flags & (int)qk::FL_MONSTER)) && (cu_attacker != G->world))
	{
		qc::cu_T_ReactToDamage (cu_attacker);
	}
	if (E (G->self)->cu_th_pain)
	{
		QCALLD (E (G->self)->cu_th_pain, cu_attacker, cu_take);
		if (((E (G->self)->cu_pain_finished > G->time) && (float)((int)E (cu_attacker)->flags & (int)qk::FL_CLIENT)) &&
		    (float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_CLIENT))
		{
			game::self ().set (&qfields::enemy, cu_attacker);
			game::self ().set (&qfields::cu_dmgtime, E (G->self)->cu_pain_finished + 3.0f);
			game::self ().set (&qfields::cu_search_time, E (G->self)->cu_pain_finished + 5.0f);
		}
	}
}

// copper/cu_combat.qc:573
void cu_T_RadiusDamage (Ent cu_inflictor, Ent cu_attacker, float cu_damage, Ent cu_ignore, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_RadiusDamage);
	float t91;
	float cu_points, cu_dist, t0;
	if ((float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_EXPLOSION) && (cu_damage > 48.0f))
	{
		qc::cu_T_GibDownedZombies (E (cu_inflictor)->origin, cu_damage);
	}
	float t90 = qc::cu_min (512.0f, cu_damage + 40.0f);
	RadiusList victims (E (cu_inflictor)->origin, t90); // (listed first: a victim's own blast links .chain anew)
	int cu_head = victims.next ();
	while (frame.turn () && cu_head)
	{
		if ((cu_head != cu_ignore.ofs ()) && E (cu_head)->takedamage)
		{
			if (((E (cu_head)->movetype == qk::MOVETYPE_PUSH) ||
			     (E (cu_head)->cu_th_die == game::Fn (fnum::cu_multi_killed))) &&
			    QCPP_SNE (E (cu_head)->cu_type, qstr::explobox))
			{
				glm::vec3 v0 = E (cu_inflictor)->origin;
				cu_dist = qbi::vlen (v0 - qc::cu_BoundsCenter (Ent (cu_head)));
				cu_points = cu_damage - (0.5f * cu_dist);
				t0 = QCPP_SEQ (E (cu_inflictor)->cu_type, qstr::grenade);
				if (QI (t0))
				{
					t91 = qc::cu_BoundsTouching (E (cu_inflictor)->origin,
					                             E (cu_inflictor)->origin,
					                             E (cu_head)->absmin,
					                             E (cu_head)->absmax,
					                             2.0f);
				}
				if (!(t0 && t91))
				{
					if (cu_dist > (cu_damage / 3.0f))
					{
						cu_points = 0.0f;
					}
				}
			}
			else
			{
				cu_dist = qbi::vlen (E (cu_inflictor)->origin - E (cu_head)->origin);
				cu_points = cu_damage - (0.5f * cu_dist);
				// barrels never did half-self-splash in vanilla
				if ((cu_head == cu_attacker.ofs ()) && QCPP_SNE (E (cu_inflictor)->cu_type, qstr::explobox))
				{
					cu_points = cu_points * 0.5f;
				}
			}
			t0 = cu_points > 0.0f;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::cu_CanDamage (game::self (), Ent (cu_head), E (cu_inflictor)->origin);
			}
			if (t0 && F (OFS_RETURN) && qc::blastTraceClear (cu_inflictor, Ent (cu_head), cu_damage))
			{
				qc::cu_T_Damage (Ent (cu_head), cu_inflictor, cu_attacker, cu_points, cu_dmgtype);
			}
		}
		cu_head = victims.next ();
	}
}

// copper/cu_combat.qc:628
float cu_T_Heal (Ent cu_e, float cu_healamt, float cu_overheal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_Heal);
	if (E (cu_e)->health <= 0.0f)
	{
		return 0.0f;
	}
	cu_healamt = qbi::ceil (cu_healamt);
	if (QCPP_SEQ (E (cu_e)->classname, qstr::player))
	{
		float cu_hmax = E (cu_e)->max_health;
		float cu_hceil = 250.0f;
		if (cu_overheal != 0.0f)
		{
			cu_healamt = qc::cu_min (cu_healamt, cu_hceil - E (cu_e)->health);
		}
		else
		{
			cu_healamt = qc::cu_min (cu_healamt, cu_hmax - E (cu_e)->health);
			// this should never come in as a float in the first place, buuut
		}
		cu_healamt = qbi::floor (cu_healamt);
		if (cu_healamt <= 0.0f)
		{
			return 0.0f;
		}
		if (cu_overheal != 0.0f)
		{
			cu_e.set (&qfields::cu_healthtime, G->time + 5.0f);
		}
		else
		{
			cu_e.set (&qfields::cu_healthtime, G->time + 1.0f);
		}
		cu_e.set (&qfields::health, E (cu_e)->health + cu_healamt);
		qc::sprint (cu_e, qstr::you_are_healed_by);
		qc::sprint (cu_e, game::Str (QI (bi::ftos (cu_healamt).bits ())));
		qc::sprint (cu_e, qstr::nl);
		qc::stuffcmd (cu_e, qstr::bf_nl);
		return 1.0f;
	}
	if (E (cu_e)->max_health >= 0.0f)
	{
		cu_healamt = qc::cu_min (cu_healamt, E (cu_e)->max_health - E (cu_e)->health);
	}
	if (cu_healamt <= 0.0f)
	{
		return 0.0f;
	}
	cu_e.set (&qfields::health, E (cu_e)->health + cu_healamt);
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
