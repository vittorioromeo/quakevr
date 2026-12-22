// cu_combat.cpp -- the game code of QuakeC's copper/cu_combat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int frags = 49;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte (cu_MSG_ALL, cu_SVC_KILLEDMONSTER);
	qc::WriteByte (to::everyone (), G->SVC_KILLEDMONSTER_);
	// }
}

// copper/cu_combat.qc:25
void cu_Killed (Ent cu_targ, Ent cu_attacker, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Killed);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I (87873); // (read before written on a path: the VM's slot)
	int cu_oself;
	// cu_activator = cu_attacker; // catches a lot of misc cases like a shootable door firing a trigger_secret
	G->cu_activator = cu_attacker;
	// cu_oself = self;
	cu_oself = G->self.ofs ();
	// self = cu_targ;
	G->self = cu_targ;
	// if (self.health < -99)
	if (E (G->self)->health < -99.0f)
	{
		// self.health = -99;  // don't let sbar look bad
		game::self ().set (&qfields::health, -99.0f);
	}
	// if (self.movetype == cu_MOVETYPE_PUSH || // doors, triggers, etc
	t0 = E (G->self)->movetype == G->AID_PLASMA_;
	if (!QI (t0))
	{
		// (self.movetype == cu_MOVETYPE_NONE && self.classname != "player" && !(self.flags & cu_FL_MONSTER)))
		t1 = E (G->self)->movetype == G->cVR_OffHand;
		if (QI (t1))
		{
			t2 = QI (QCPP_SNE (E (G->self)->classname, qstr::player));
		}
		t1 = t1 && QF (t2);
		if (QI (t1))
		{
			t2 = QI (!(float)((int)E (G->self)->flags & (int)G->FL_MONSTER_));
		}
		t1 = t1 && QF (t2);
	}
	if (t0 || t1)
	{
		// self.cu_th_die ();
		QCALLD (E (G->self)->cu_th_die);
		// self = cu_oself;
		G->self = Ent (cu_oself);
		// return;
		return;
	}
	// cu_ai_floatmove_start();
	qc::cu_ai_floatmove_start (game::self ());
	// self.enemy = cu_attacker;
	game::self ().set (&qfields::enemy, cu_attacker);
	// self.deadflag = cu_DEAD_DYING;
	game::self ().set (&qfields::deadflag, G->TRUE_);
	// self.takedamage = cu_DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.touch = cu_SUB_Null;
	game::self ().set (&qfields::touch, G->cu_SUB_Null);
	// if (coop && cu_attacker.classname == "player")
	t0 = G->coop != 0.0f;
	if (QI (t0))
	{
		t0 = QCPP_SEQ (E (cu_attacker)->classname, qstr::player);
	}
	if (G->coop && t0)
	{
		// if (self.classname == "player")
		if (QCPP_SEQ (E (G->self)->classname, qstr::player))
		{
			// cu_attacker.frags -= 5;
			t1 = QF (QCPP_ADDRESS (cu_attacker, fld::frags, 787321));
			QCPP_STOREP (QI (t1), QI (E (cu_attacker)->frags - 5.0f));
			// else
			// cu_attacker.frags += 1;
		}
		else
		{
			t1 = QF (QCPP_ADDRESS (cu_attacker, fld::frags, 787326));
			QCPP_STOREP (QI (t1), QI (E (cu_attacker)->frags + 1.0f));
			// if (self.classname != "player" && self.cu_customflags & cu_CFL_PLUNGE)
		}
	}
	t0 = QCPP_SNE (E (G->self)->classname, qstr::player);
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (t0 && t1)
	{
		// setmodel(self, cu_string_null);
		bi::setmodel (G->self, G->cu_string_null);
		// self.health = 0;
		game::self ().set (&qfields::health, 0.0f);
		// self.think = cu_SUB_Remove;
		game::self ().set (&qfields::think, G->cu_SUB_Remove);
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// else
		// self.cu_th_die ();
	}
	else
	{
		QCALLD (E (G->self)->cu_th_die);
		// if (self.flags & cu_FL_MONSTER)
	}
	if ((float)((int)E (G->self)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.flags & cu_FL_FLY)
		if ((float)((int)E (G->self)->flags & (int)G->TRUE_) != 0.0f)
		{
			// self.flags = self.flags - cu_FL_FLY;
			game::self ().set (&qfields::flags, E (G->self)->flags - G->TRUE_);
		}
		// if (self.flags & cu_FL_SWIM)
		if ((float)((int)E (G->self)->flags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.flags = self.flags - cu_FL_SWIM;
			game::self ().set (&qfields::flags, E (G->self)->flags - G->VR_ATT_DAGGER_);
		}
		// cu_killed_monster(); // bump the monster counter
		qc::cu_killed_monster ();
		// cu_monster_death_use();
		qc::cu_monster_death_use ();
	}
	// if (self.classname == "player")
	if (QCPP_SEQ (E (G->self)->classname, qstr::player))
	{
		// cu_ClientObituary(cu_dmgtype);
		qc::cu_ClientObituary (game::self (), cu_dmgtype);
	}
	// self = cu_oself;
	G->self = Ent (cu_oself);
	// }
}

// copper/cu_combat.qc:94
void cu_PainFinished (Ent self, float cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_PainFinished);
	// self.cu_pain_finished = time + cu_t;
	self.set (&qfields::cu_pain_finished, G->time + cu_t);
	// }
}

// copper/cu_combat.qc:113
void cu_ClearMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ClearMultiDamage);
	// cu_multi_ent = world;
	G->cu_multi_ent = G->world;
	// }
}

// copper/cu_combat.qc:118
void cu_ApplyMultiDamage (float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ApplyMultiDamage);
	int cu_head;
	// if (!cu_multi_ent)
	if (!G->cu_multi_ent)
	{
		// return;
		return;
	}
	// cu_head = cu_multi_ent;
	cu_head = G->cu_multi_ent.ofs ();
	// while (cu_head) {
	for (;;)
	{
		frame.loop ();
		if (!cu_head)
			break;
		// cu_T_Damage (cu_head, self, self, cu_head.cu_multi_dmg, cu_dmgtype);
		qc::cu_T_Damage (Ent (cu_head), G->self, G->self, E (cu_head)->cu_multi_dmg, cu_dmgtype);
		// cu_head.cu_multi_dmg = 0;
		Ent (cu_head).set (&qfields::cu_multi_dmg, 0.0f);
		// cu_head = cu_head.cu_multidmg_chain;
		cu_head = E (cu_head)->cu_multidmg_chain.ofs ();
	}
	// }
	// cu_multi_ent = world;
	G->cu_multi_ent = G->world;
	// }
}

// copper/cu_combat.qc:134
void cu_AddMultiDamage (Ent cu_hit, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_AddMultiDamage);
	int cu_head;
	// if (!cu_hit)
	if (!cu_hit)
	{
		// return;
		return;
	}
	// if (!cu_multi_ent)
	if (!G->cu_multi_ent)
	{
		// cu_head = cu_multi_ent = cu_hit;
		G->cu_multi_ent = cu_hit;
		cu_head = cu_hit.ofs ();
		// cu_head.cu_multidmg_chain = world;
		Ent (cu_head).set (&qfields::cu_multidmg_chain, G->world);
		// cu_head.cu_multi_dmg = 0; // in case of stale values
		Ent (cu_head).set (&qfields::cu_multi_dmg, 0.0f);
		// else if (cu_hit != cu_multi_ent)
	}
	else if (cu_hit != G->cu_multi_ent)
	{
		// cu_head = cu_multi_ent;
		cu_head = G->cu_multi_ent.ofs ();
		// while (cu_head) {
		for (;;)
		{
			frame.loop ();
			if (!cu_head)
				break;
			// if (cu_head == cu_hit) break;
			if (cu_head == cu_hit.ofs ())
			{
				break;
			}
			// cu_head = cu_head.cu_multidmg_chain;
			cu_head = E (cu_head)->cu_multidmg_chain.ofs ();
		}
		// }
		// if (!cu_head) {
		if (!cu_head)
		{
			// cu_hit.cu_multidmg_chain = cu_multi_ent;
			cu_hit.set (&qfields::cu_multidmg_chain, G->cu_multi_ent);
			// cu_multi_ent = cu_hit;
			G->cu_multi_ent = cu_hit;
			// cu_head = cu_hit;
			cu_head = cu_hit.ofs ();
			// cu_head.cu_multi_dmg = 0; // in case of stale values
			Ent (cu_head).set (&qfields::cu_multi_dmg, 0.0f);
		}
		// else
		// cu_head = cu_multi_ent;
	}
	else
	{
		cu_head = G->cu_multi_ent.ofs ();
		// cu_head.cu_multi_dmg += cu_damage;
	}
	Ent (cu_head).set (&qfields::cu_multi_dmg, E (cu_head)->cu_multi_dmg + cu_damage);
	// }
}

// copper/cu_combat.qc:180
float cu_CanDamage (Ent self, Ent cu_targ, glm::vec3 cu_srcorg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CanDamage);
	float cu_dist, t3;
	glm::vec3 cu_corner;
	// if (cu_targ.movetype == cu_MOVETYPE_PUSH)
	if (E (cu_targ)->movetype == G->AID_PLASMA_)
	{
		// cu_corner = cu_BoundsCenter(cu_targ);
		cu_corner = qc::cu_BoundsCenter (cu_targ);
		// if (vlen(cu_srcorg - cu_corner) > 512)
		t3 = qbi::vlen (cu_srcorg - cu_corner) > 512.0f;
		if (QI (t3))
		{
			// return cu_FALSE; // too far
			return 0.0f;
		}
		// cu_traceline2(cu_srcorg, cu_corner, self, cu_TRACE_NOMONSTERS);
		qc::cu_traceline2 (cu_srcorg, cu_corner, self, G->TRUE_);
		// if (trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// return cu_TRUE;
			return G->TRUE_;
		}
		// if (trace_ent == cu_targ)
		if (G->trace_ent == cu_targ)
		{
			// return cu_TRUE;
			return G->TRUE_;
		}
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_dist = vlen(cu_srcorg - cu_targ.origin);
	cu_dist = qbi::vlen (cu_srcorg - E (cu_targ)->origin);
	// if (cu_dist > 512)
	if (cu_dist > 512.0f)
	{
		// return cu_FALSE; // too far
		return 0.0f;
	}
	// cu_traceline2(cu_srcorg, cu_targ.origin, self, cu_TRACE_NOMONSTERS);
	qc::cu_traceline2 (cu_srcorg, E (cu_targ)->origin, self, G->TRUE_);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_dist > 256)
	if (cu_dist > 256.0f)
	{
		// return cu_FALSE; // skip extra traces beyond sensible explosion sizes
		return 0.0f;
	}
	// cu_corner = cu_Vector(0,0,cu_targ.maxs_z);
	cu_corner = qc::cu_Vector (0.0f, 0.0f, E (cu_targ)->maxs.z);
	// cu_traceline2(cu_srcorg, cu_targ.origin + cu_corner, self, cu_TRACE_NOMONSTERS);
	qc::cu_traceline2 (cu_srcorg, E (cu_targ)->origin + cu_corner, self, G->TRUE_);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_corner = cu_Vector(0,0,cu_targ.mins_z);
	cu_corner = qc::cu_Vector (0.0f, 0.0f, E (cu_targ)->mins.z);
	// cu_traceline2(cu_srcorg, cu_targ.origin + cu_corner, self, cu_TRACE_NOMONSTERS);
	qc::cu_traceline2 (cu_srcorg, E (cu_targ)->origin + cu_corner, self, G->TRUE_);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_corner = cu_targ.size * 0.5 - '1 1 0';
	cu_corner = (E (cu_targ)->size * 0.5f) - glm::vec3 (1.0f, 1.0f, 0.0f);
	// cu_corner_z = 0;
	cu_corner.z = 0.0f;
	// traceline(cu_srcorg, cu_targ.origin + cu_corner, cu_TRUE, self);
	bi::traceline (cu_srcorg, E (cu_targ)->origin + cu_corner, G->TRUE_, self);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_corner_x *= -1;
	cu_corner.x = cu_corner.x * -1.0f;
	// traceline(cu_srcorg, cu_targ.origin + cu_corner, cu_TRUE, self);
	bi::traceline (cu_srcorg, E (cu_targ)->origin + cu_corner, G->TRUE_, self);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_corner_y *= -1;
	cu_corner.y = cu_corner.y * -1.0f;
	// traceline(cu_srcorg, cu_targ.origin + cu_corner, cu_TRUE, self);
	bi::traceline (cu_srcorg, E (cu_targ)->origin + cu_corner, G->TRUE_, self);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_corner_x *= -1;
	cu_corner.x = cu_corner.x * -1.0f;
	// traceline(cu_srcorg, cu_targ.origin + cu_corner, cu_TRUE, self);
	bi::traceline (cu_srcorg, E (cu_targ)->origin + cu_corner, G->TRUE_, self);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_combat.qc:259
float cu_DamageCanKill (Ent cu_targ, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DamageCanKill);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (cu_damage <= 0) return cu_FALSE;
	if (cu_damage <= 0.0f)
	{
		return 0.0f;
	}
	// if (!cu_targ.takedamage ||
	t0 = !E (cu_targ)->takedamage;
	if (!QI (t0))
	{
		// cu_targ.cu_customflags & cu_CFL_UNDYING ||
		t1 = (float)((int)E (cu_targ)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// cu_targ.flags & cu_FL_GODMODE ||
		t1 = (float)((int)E (cu_targ)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// cu_targ.items & cu_IT_INVULNERABILITY )
		t1 = (float)((int)E (cu_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	}
	if (t0 || t1)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return (cu_ArmorSave(cu_targ, cu_damage) + cu_targ.health <= cu_damage);
	F (OFS_RETURN) = qc::cu_ArmorSave (cu_targ, cu_damage, 0.0f);
	return (F (OFS_RETURN) + E (cu_targ)->health) <= cu_damage;
}

// copper/cu_combat.qc:281
float cu_ArmorSave (Ent cu_targ, float cu_damage, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ArmorSave);
	float cu_save, cu_savefrac, t0, t1;
	// if (!cu_damage) return 0;
	if (!QI (cu_damage))
	{
		return 0.0f;
	}
	// if (!cu_targ.takedamage)
	if (!QI (E (cu_targ)->takedamage))
	{
		// return 0;
		return 0.0f;
	}
	// if (cu_dmgtype & cu_DMGTYPE_NOARMOR || cu_targ.armorvalue <= 0)
	t0 = (float)((int)cu_dmgtype & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (cu_targ)->armorvalue <= 0.0f;
	}
	if (t0 || t1)
	{
		// return 0;
		return 0.0f;
	}
	// if (cu_targ.flags & cu_FL_GODMODE || cu_has_invuln(cu_targ) )
	t0 = (float)((int)E (cu_targ)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::cu_has_invuln (cu_targ);
	}
	if (t0 || F (OFS_RETURN))
	{
		// return 0;
		return 0.0f;
	}
	// cu_savefrac = cu_targ.armortype * cu_damage;
	cu_savefrac = E (cu_targ)->armortype * cu_damage;
	// if (cu_targ.classname == "player")
	if (QCPP_SEQ (E (cu_targ)->classname, qstr::player))
	{
		// cu_save = floor(cu_savefrac);
		cu_save = qbi::floor (cu_savefrac);
		// cu_savefrac -= cu_save;
		cu_savefrac = cu_savefrac - cu_save;
		// if ( random() < cu_savefrac ) cu_save += 1;
		t0 = qbi::random () < cu_savefrac;
		if (QI (t0))
		{
			cu_save = cu_save + 1.0f;
		}
		// else
		// cu_save = ceil(cu_savefrac);
	}
	else
	{
		cu_save = qbi::ceil (cu_savefrac);
		// cu_save = cu_min(cu_save, cu_targ.armorvalue);
	}
	cu_save = qc::cu_min (cu_save, E (cu_targ)->armorvalue);
	// return cu_save;
	return cu_save;
}

// copper/cu_combat.qc:326
void cu_T_ReactToDamage (Ent cu_attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_ReactToDamage);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0;
	// if (!(cu_attacker.flags & (cu_FL_MONSTER|cu_FL_CLIENT))) break;
	if (!QI ((float)((int)E (cu_attacker)->flags & (int)40.0f)))
	{
		// if ( cu_attacker == self ) break;
	}
	else if (cu_attacker == G->self)
	{
		// if ( cu_attacker.cu_type == "boss" ) break;
	}
	else if (QCPP_SEQ (E (cu_attacker)->cu_type, qstr::boss))
	{
		// if (time < self.cu_dmgtime) break;
	}
	else if (G->time < E (G->self)->cu_dmgtime)
	{
		// if (cu_attacker == self.enemy && (cu_attacker.flags & cu_FL_MONSTER))
	}
	else
	{
		t0 = cu_attacker == E (G->self)->enemy;
		if (QI (t0))
		{
			t1 = (float)((int)E (cu_attacker)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			// self.frags = 0; // .frags used on monsters as a 'give up on infighting' timer
			game::self ().set (&qfields::frags, 0.0f);
			// break;
			// if (cu_attacker.classname == "player")
		}
		else if (QCPP_SEQ (E (cu_attacker)->classname, qstr::player))
		{
			// if (self.enemy.classname != "player")
			if (QI (QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player)))
			{
				// self.enemy = cu_attacker;
				game::self ().set (&qfields::enemy, cu_attacker);
				// cu_FoundTarget();
				qc::cu_FoundTarget ();
				// else
				// self.enemy = cu_attacker;
			}
			else
			{
				game::self ().set (&qfields::enemy, cu_attacker);
				// if (coop)
			}
			if (G->coop != 0.0f)
			{
				// self.cu_dmgtime = time + 2 + random(); // players pull guaranteed aggro for 2 seconds before infighting can distract
				t0 = G->time + 2.0f;
				t0 = t0 + qbi::random ();
				game::self ().set (&qfields::cu_dmgtime, t0);
				// else
				// self.cu_dmgtime = time + random();
			}
			else
			{
				F (OFS_RETURN) = qbi::random ();
				game::self ().set (&qfields::cu_dmgtime, G->time + F (OFS_RETURN));
				// break;
				// if (self.flags & cu_FL_SWIM && pointcontents(cu_attacker.origin) > cu_CONTENT_WATER) break;
			}
		}
		else
		{
			t0 = (float)((int)E (G->self)->flags & (int)G->VR_ATT_DAGGER_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = bi::pointcontents (E (cu_attacker)->origin) > G->CONTENT_WATER_;
			}
			if (t0 && t1)
			{
				// if ( ( self.cu_type != cu_attacker.cu_type ) || ( self.classname == "monster_army" ) )
			}
			else
			{
				t1 = E (cu_attacker)->cu_type.bits ();
				t0 = QCPP_SNE (E (G->self)->cu_type, QI (t1));
				if (!QI (t0))
				{
					t1 = QCPP_SEQ (E (G->self)->classname, qstr::monster_army);
				}
				if (t0 || t1)
				{
					// if (self.enemy.classname == "player")
					if (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player))
					{
						// self.cu_oldenemy = self.enemy;
						game::self ().set (&qfields::cu_oldenemy, E (G->self)->enemy);
					}
					// self.enemy = cu_attacker;
					game::self ().set (&qfields::enemy, cu_attacker);
					// self.cu_dmgtime = time + 1 + random(); // focus on infight for a minumum of 1 second
					t0 = G->time + 1.0f;
					t0 = t0 + qbi::random ();
					game::self ().set (&qfields::cu_dmgtime, t0);
					// cu_FoundTarget();
					qc::cu_FoundTarget ();
				}
				// if (self.flags & cu_FL_MONSTER)
			}
		}
	}
	if ((float)((int)E (G->self)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// (cu_attacker.flags & (cu_FL_MONSTER|cu_FL_CLIENT)), // waketarget if attacker isn't world
		t0 = (float)((int)E (cu_attacker)->flags & (int)40.0f);
		// (self.health <= floor(self.max_health * 0.5)), // half health threshold
		t1 = E (G->self)->health;
		t1 = t1 <= qbi::floor (E (G->self)->max_health * 0.5f);
		// cu_FALSE); // not dead yet
		qc::cu_monster_alt_use (t0, G->TRUE_, t1, G->cVR_OffHand);
	}
	// }
}

// copper/cu_combat.qc:401
void cu_T_Damage (Ent cu_targ, Ent cu_inflictor, Ent cu_attacker, float cu_damage, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_Damage);
	float t0;
	// if (VR_CU_DamageOurs(cu_targ, cu_inflictor, cu_attacker, cu_damage)) return; // QVR: ours take it by our T_Damage (vr_copper_bridge.qc)
	t0 = qc::VR_CU_DamageOurs (cu_targ, cu_inflictor, cu_attacker, cu_damage) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_T_DamageApply(cu_targ, cu_inflictor, cu_attacker, cu_damage, cu_dmgtype);
	const float cuBefore = E (cu_targ)->health; // QVR (sysdmg): what Copper's damage took, for our hooks
	qc::cu_T_DamageApply (cu_targ, cu_inflictor, cu_attacker, cu_damage, cu_dmgtype);
	qc::VR_CU_PostHit (cu_targ, cu_inflictor, cu_attacker, cuBefore - E (cu_targ)->health);
	// cu_targ.cu_customflags = cu_not(cu_targ.cu_customflags, cu_CFL_AXEHITME | cu_CFL_ZAPPED);
	cu_targ.set (&qfields::cu_customflags, qc::cu_not (E (cu_targ)->cu_customflags, 6.0f));
	// }
}

// copper/cu_combat.qc:408
void cu_T_DamageApply (Ent cu_targ, Ent cu_inflictor, Ent cu_attacker, float cu_damage, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_DamageApply);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_save, cu_take, t0;
	glm::vec3 cu_dir, v0;
	// if (!cu_damage || !cu_targ.takedamage) return;
	t0 = !cu_damage;
	if (!QI (t0))
	{
		t1 = !E (cu_targ)->takedamage;
	}
	if (t0 || t1)
	{
		return;
	}
	// if (cu_targ == cu_attacker)
	if (cu_targ == cu_attacker)
	{
		// if (cu_attacker.cu_type == "boss") return;
		if (QCPP_SEQ (E (cu_attacker)->cu_type, qstr::boss))
		{
			return;
		}
		// if (cu_attacker.classname == "monster_ogre" ||
		t0 = QCPP_SEQ (E (cu_attacker)->classname, qstr::monster_ogre);
		if (!QI (t0))
		{
			// cu_attacker.classname == "monster_shalrath")
			t1 = QCPP_SEQ (E (cu_attacker)->classname, qstr::monster_shalrath);
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// cu_damage_attacker = cu_attacker;
	}
	G->cu_damage_attacker = cu_attacker;
	// if (cu_has_quad(cu_attacker) && !(cu_dmgtype & cu_DMGTYPE_SCRIPT)) // don't let target_items quad-damage you
	t0 = qc::cu_has_quad (cu_attacker);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)cu_dmgtype & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
	}
	if (t0 && t1)
	{
		// cu_damage = cu_damage * 4;
		cu_damage = cu_damage * 4.0f;
		// if (cu_targ.classname == "monster_knight" && cu_attacker.classname == "player" && cu_inflictor.classname == "spike")
		t0 = QCPP_SEQ (E (cu_targ)->classname, qstr::monster_knight);
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (cu_attacker)->classname, qstr::player);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (cu_inflictor)->classname, qstr::spike);
		}
		if (t0 && t1)
		{
			// cu_damage -= 3;
			cu_damage = cu_damage - 3.0f;
		}
		// if (cu_targ.classname == "monster_wizard" && (cu_dmgtype & cu_DMGTYPE_SLIME))
	}
	if (QCPP_SEQ (E (cu_targ)->classname, qstr::monster_wizard) && (float)((int)cu_dmgtype & (int)G->FL_ONGROUND_))
	{
		// return;
		return;
	}
	// else if (cu_targ.classname == "monster_shambler" && (cu_dmgtype & cu_DMGTYPE_EXPLOSION))
	if (QCPP_SEQ (E (cu_targ)->classname, qstr::monster_shambler) && (float)((int)cu_dmgtype & (int)G->TRUE_))
	{
		// cu_damage = cu_damage * 0.5;
		cu_damage = cu_damage * 0.5f;
		// else if (cu_targ.cu_type == "zombie")
	}
	else if (QCPP_SEQ (E (cu_targ)->cu_type, qstr::zombie))
	{
		// if (cu_dmgtype & cu_DMGTYPE_MELEE) // always knock a zombie down at least
		if ((float)((int)cu_dmgtype & (int)G->FL_CLIENT_) != 0.0f)
		{
			// cu_damage = cu_max(cu_damage, 20);
			cu_damage = qc::cu_max (cu_damage, 20.0f);
			// else if (cu_dmgtype & (cu_DMGTYPE_ZKILL | cu_DMGTYPE_LAVA))
		}
		else if ((float)((int)cu_dmgtype & (int)258.0f) != 0.0f)
		{
			// cu_damage = cu_max(cu_damage, cu_targ.health + 25);
			cu_damage = qc::cu_max (cu_damage, E (cu_targ)->health + 25.0f);
			// else if (cu_dmgtype & cu_DMGTYPE_SLIME)
		}
		else if ((float)((int)cu_dmgtype & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// return; // slime damage is not meaningful to zombies, they'll just pain over and over
			return;
		}
		// if (cu_attacker.classname == cu_targ.classname)
	}
	t1 = E (cu_targ)->classname.bits ();
	if (QCPP_SEQ (E (cu_attacker)->classname, QI (t1)))
	{
		// if (cu_attacker.classname != "player" && cu_attacker.classname != "monster_army")
		t0 = QCPP_SNE (E (cu_attacker)->classname, qstr::player);
		if (QI (t0))
		{
			t1 = QCPP_SNE (E (cu_attacker)->classname, qstr::monster_army);
		}
		if (t0 && t1)
		{
			// cu_damage = cu_damage * 0.5;
			cu_damage = cu_damage * 0.5f;
		}
		// if (cu_attacker.flags & cu_FL_MONSTER && cu_attacker.enemy == cu_targ)
	}
	t0 = (float)((int)E (cu_attacker)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (cu_attacker)->enemy == cu_targ;
	}
	if (t0 && t1)
	{
		// cu_attacker.frags = 0;
		cu_attacker.set (&qfields::frags, 0.0f);
	}
	// if ( (cu_inflictor != world) && (cu_targ.movetype == cu_MOVETYPE_WALK) )
	t0 = cu_inflictor != G->world;
	if (QI (t0))
	{
		t1 = E (cu_targ)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (t0 && t1)
	{
		// cu_dir = cu_targ.origin - cu_BoundsCenter(cu_inflictor);
		v0 = E (cu_targ)->origin;
		cu_dir = v0 - qc::cu_BoundsCenter (cu_inflictor);
		// cu_dir = normalize(cu_dir);
		cu_dir = qbi::normalize (cu_dir);
		// cu_targ.velocity = cu_targ.velocity + cu_dir*cu_damage*8;
		cu_targ.set (&qfields::velocity, E (cu_targ)->velocity + ((cu_dir * cu_damage) * 8.0f));
	}
	// if (cu_targ.flags & cu_FL_GODMODE)
	if ((float)((int)E (cu_targ)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// return;
		return;
	}
	// if (cu_has_invuln(cu_targ))
	t0 = qc::cu_has_invuln (cu_targ) != 0.0f;
	if (QI (t0))
	{
		// if (cu_targ.cu_invincible_sound < time)
		if (E (cu_targ)->cu_invincible_sound < G->time)
		{
			// sound (cu_targ, cu_CHAN_ITEM, "items/protect3.wav", 1, cu_ATTN_NORM);
			qc::sound (cu_targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::items_protect3_wav, 1.0f, G->TRUE_);
			// cu_targ.cu_invincible_sound = time + 1;
			cu_targ.set (&qfields::cu_invincible_sound, G->time + 1.0f);
		}
		// return;
		return;
	}
	// if (teamplay && cu_attacker.classname == "player")
	t0 = G->teamplay != 0.0f;
	if (QI (t0))
	{
		t0 = QCPP_SEQ (E (cu_attacker)->classname, qstr::player);
	}
	if (G->teamplay && t0)
	{
		// if ((cu_targ.team > 0) &&
		t0 = E (cu_targ)->team > 0.0f;
		if (QI (t0))
		{
			// (cu_targ.team == cu_attacker.team) &&
			t1 = E (cu_targ)->team == E (cu_attacker)->team;
		}
		t0 = t0 && t1;
		// (cu_targ != cu_attacker) &&
		t1 = cu_targ != cu_attacker;
		t0 = t0 && t1;
		if (QI (t0))
		{
			// (cu_inflictor.classname != "door") ) // because squishing a teammate is still possible
			t1 = QCPP_SNE (E (cu_inflictor)->classname, qstr::door);
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// if (coop &&
		t0 = G->coop != 0.0f;
		if (QI (t0))
		{
			// cu_targ.classname == "player" &&
			t0 = QCPP_SEQ (E (cu_targ)->classname, qstr::player);
		}
		// cu_attacker != cu_targ)
		if ((G->coop && t0) && (cu_attacker != cu_targ))
		{
			// return;
			return;
		}
		// cu_damage = cu_max(1, floor(cu_damage));
	}
	cu_damage = qc::cu_max (1.0f, qbi::floor (cu_damage));
	// cu_save = cu_ArmorSave(cu_targ, cu_damage, cu_dmgtype);
	cu_save = qc::cu_ArmorSave (cu_targ, cu_damage, cu_dmgtype);
	// cu_targ.armorvalue = cu_targ.armorvalue - cu_save;
	cu_targ.set (&qfields::armorvalue, E (cu_targ)->armorvalue - cu_save);
	// if (cu_targ.classname == "player")
	if (QCPP_SEQ (E (cu_targ)->classname, qstr::player))
	{
		// cu_armor_set_type(cu_targ);
		qc::cu_armor_set_type (cu_targ);
	}
	// cu_take = cu_damage - cu_save;
	cu_take = cu_damage - cu_save;
	// if (cu_targ.cu_customflags & cu_CFL_UNDYING)
	if ((float)((int)E (cu_targ)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		// cu_take = cu_min(cu_take, cu_targ.health - 1);
		cu_take = qc::cu_min (cu_take, E (cu_targ)->health - 1.0f);
	}
	// if (cu_targ.flags & cu_FL_CLIENT)
	if ((float)((int)E (cu_targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// cu_targ.dmg_take = cu_targ.dmg_take + cu_take;
		cu_targ.set (&qfields::dmg_take, E (cu_targ)->dmg_take + cu_take);
		// cu_targ.dmg_save = cu_targ.dmg_save + cu_save;
		cu_targ.set (&qfields::dmg_save, E (cu_targ)->dmg_save + cu_save);
		// cu_targ.dmg_inflictor = cu_inflictor;
		cu_targ.set (&qfields::dmg_inflictor, cu_inflictor);
	}
	// cu_targ.health = ceil(cu_targ.health - cu_take); // be an integer dammit
	cu_targ.set (&qfields::health, qbi::ceil (E (cu_targ)->health - cu_take));
	// if (cu_targ.health <= 0)
	if (E (cu_targ)->health <= 0.0f)
	{
		// cu_Killed (cu_targ, cu_attacker, cu_dmgtype);
		qc::cu_Killed (cu_targ, cu_attacker, cu_dmgtype);
		// return;
		return;
	}
	// cu_oldself = self;
	// self = cu_targ;
	const SelfScope selfScope (cu_targ);
	// if ( (self.flags & cu_FL_MONSTER) && cu_attacker != world)
	t0 = (float)((int)E (G->self)->flags & (int)G->FL_MONSTER_);
	t1 = cu_attacker != G->world;
	if (t0 && t1)
	{
		// cu_T_ReactToDamage( cu_attacker );
		qc::cu_T_ReactToDamage (cu_attacker);
	}
	// if (self.cu_th_pain)
	if (E (G->self)->cu_th_pain)
	{
		// self.cu_th_pain (cu_attacker, cu_take);
		QCALLD (E (G->self)->cu_th_pain, cu_attacker, cu_take);
		// if (self.cu_pain_finished > time && (cu_attacker.flags & cu_FL_CLIENT) && (self.enemy.flags & cu_FL_CLIENT))
		t0 = E (G->self)->cu_pain_finished > G->time;
		if (QI (t0))
		{
			t1 = (float)((int)E (cu_attacker)->flags & (int)G->FL_CLIENT_);
		}
		if ((t0 && t1) && (float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_CLIENT_))
		{
			// self.enemy = cu_attacker;
			game::self ().set (&qfields::enemy, cu_attacker);
			// self.cu_dmgtime = self.cu_pain_finished + 3;
			game::self ().set (&qfields::cu_dmgtime, E (G->self)->cu_pain_finished + 3.0f);
			// self.cu_search_time = self.cu_pain_finished + 5;
			game::self ().set (&qfields::cu_search_time, E (G->self)->cu_pain_finished + 5.0f);
		}
		// self = cu_oldself;
	}
	// }
}

// copper/cu_combat.qc:573
void cu_T_RadiusDamage (Ent cu_inflictor, Ent cu_attacker, float cu_damage, Ent cu_ignore, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_RadiusDamage);
	float cu_points, cu_dist, t0, t1;
	int cu_head;
	glm::vec3 v0;
	// if ((cu_dmgtype & cu_DMGTYPE_EXPLOSION) && cu_damage > 48)
	t0 = (float)((int)cu_dmgtype & (int)G->TRUE_);
	if (t0 && (cu_damage > 48.0f))
	{
		// cu_T_GibDownedZombies(cu_inflictor.origin, cu_damage);
		qc::cu_T_GibDownedZombies (E (cu_inflictor)->origin, cu_damage);
	}
	// cu_head = findradius(cu_inflictor.origin, cu_min(512, cu_damage + 40));
	F (OFS_RETURN) = qc::cu_min (512.0f, cu_damage + 40.0f);
	RadiusList victims (E (cu_inflictor)->origin, F (OFS_RETURN)); // (listed first: a victim's own blast links .chain anew)
	cu_head = victims.next ();
	// while (cu_head)
	for (;;)
	{
		frame.loop ();
		if (!cu_head)
			break;
		// if (cu_head != cu_ignore && cu_head.takedamage)
		t1 = E (cu_head)->takedamage;
		if ((cu_head != cu_ignore.ofs ()) && t1)
		{
			// if ((cu_head.movetype == cu_MOVETYPE_PUSH || cu_head.cu_th_die == cu_multi_killed) && cu_head.cu_type != "explobox")
			t0 = E (cu_head)->movetype == G->AID_PLASMA_;
			if (!QI (t0))
			{
				t1 = E (cu_head)->cu_th_die == G->cu_multi_killed;
			}
			t0 = t0 || t1;
			if (QI (t0))
			{
				t1 = QCPP_SNE (E (cu_head)->cu_type, qstr::explobox);
			}
			if (t0 && t1)
			{
				// cu_dist = vlen (cu_inflictor.origin - cu_BoundsCenter(cu_head));
				v0 = E (cu_inflictor)->origin;
				cu_dist = qbi::vlen (v0 - qc::cu_BoundsCenter (Ent (cu_head)));
				// cu_points = cu_damage - (0.5 * cu_dist);
				cu_points = cu_damage - (0.5f * cu_dist);
				// if ( !(cu_inflictor.cu_type == "grenade" && cu_BoundsTouching(cu_inflictor.origin, cu_inflictor.origin, cu_head.absmin, cu_head.absmax, 2)) )
				t0 = QCPP_SEQ (E (cu_inflictor)->cu_type, qstr::grenade);
				if (QI (t0))
				{
					F (OFS_RETURN) = qc::cu_BoundsTouching (E (cu_inflictor)->origin,
					                                        E (cu_inflictor)->origin,
					                                        E (cu_head)->absmin,
					                                        E (cu_head)->absmax,
					                                        2.0f);
				}
				if (!(t0 && F (OFS_RETURN)))
				{
					// if (cu_dist > cu_damage / 3)
					if (cu_dist > (cu_damage / 3.0f))
					{
						// cu_points = 0;
						cu_points = 0.0f;
					}
					// else
					// cu_dist = vlen (cu_inflictor.origin - cu_head.origin);
				}
			}
			else
			{
				cu_dist = qbi::vlen (E (cu_inflictor)->origin - E (cu_head)->origin);
				// cu_points = cu_damage - (0.5 * cu_dist);
				cu_points = cu_damage - (0.5f * cu_dist);
				// if (cu_head == cu_attacker && cu_inflictor.cu_type != "explobox") // barrels never did half-self-splash in vanilla
				t0 = cu_head == cu_attacker.ofs ();
				if (QI (t0))
				{
					t1 = QCPP_SNE (E (cu_inflictor)->cu_type, qstr::explobox);
				}
				if (t0 && t1)
				{
					// cu_points *= 0.5;
					cu_points = cu_points * 0.5f;
				}
				// if (cu_points > 0 && cu_CanDamage ( cu_head, cu_inflictor.origin ) )
			}
			t0 = cu_points > 0.0f;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::cu_CanDamage (game::self (), Ent (cu_head), E (cu_inflictor)->origin);
			}
			if (t0 && F (OFS_RETURN) && qc::blastTraceClear (cu_inflictor, Ent (cu_head), cu_damage))
			{
				// cu_T_Damage (cu_head, cu_inflictor, cu_attacker, cu_points, cu_dmgtype);
				qc::cu_T_Damage (Ent (cu_head), cu_inflictor, cu_attacker, cu_points, cu_dmgtype);
			}
			// cu_head = cu_head.chain;
		}
		cu_head = victims.next ();
	}
	// }
	// }
}

// copper/cu_combat.qc:628
float cu_T_Heal (Ent cu_e, float cu_healamt, float cu_overheal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_T_Heal);
	float cu_hmax, cu_hceil;
	// if (cu_e.health <= 0)
	if (E (cu_e)->health <= 0.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_healamt = ceil(cu_healamt);
	cu_healamt = qbi::ceil (cu_healamt);
	// if (cu_e.classname == "player")
	if (QCPP_SEQ (E (cu_e)->classname, qstr::player))
	{
		// cu_hmax = cu_e.max_health;
		cu_hmax = E (cu_e)->max_health;
		// cu_hceil = 250;
		cu_hceil = 250.0f;
		// if (cu_overheal)
		if (cu_overheal != 0.0f)
		{
			// cu_healamt = cu_min(cu_healamt, cu_hceil - cu_e.health);
			cu_healamt = qc::cu_min (cu_healamt, cu_hceil - E (cu_e)->health);
			// else
			// cu_healamt = cu_min(cu_healamt, cu_hmax - cu_e.health);
		}
		else
		{
			cu_healamt = qc::cu_min (cu_healamt, cu_hmax - E (cu_e)->health);
			// cu_healamt = floor(cu_healamt); // this should never come in as a float in the first place, buuut
		}
		cu_healamt = qbi::floor (cu_healamt);
		// if (cu_healamt <= 0)
		if (cu_healamt <= 0.0f)
		{
			// return cu_FALSE;
			return 0.0f;
		}
		// if (cu_overheal)
		if (cu_overheal != 0.0f)
		{
			// cu_e.cu_healthtime = time + 5;
			cu_e.set (&qfields::cu_healthtime, G->time + 5.0f);
			// else
			// cu_e.cu_healthtime = time + 1;
		}
		else
		{
			cu_e.set (&qfields::cu_healthtime, G->time + 1.0f);
			// cu_e.health = cu_e.health + cu_healamt;
		}
		cu_e.set (&qfields::health, E (cu_e)->health + cu_healamt);
		// sprint(cu_e, "You are healed by ");
		qc::sprint (cu_e, qstr::you_are_healed_by);
		// sprint(cu_e, ftos(cu_healamt));
		qc::sprint (cu_e, game::Str (QI (bi::ftos (cu_healamt).bits ())));
		// sprint(cu_e, "\n");
		qc::sprint (cu_e, qstr::nl);
		// stuffcmd (cu_e, "bf\n");
		qc::stuffcmd (cu_e, qstr::bf_nl);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_e.max_health >= 0)
	if (E (cu_e)->max_health >= 0.0f)
	{
		// cu_healamt = cu_min(cu_healamt, cu_e.max_health - cu_e.health);
		cu_healamt = qc::cu_min (cu_healamt, E (cu_e)->max_health - E (cu_e)->health);
	}
	// if (cu_healamt <= 0)
	if (cu_healamt <= 0.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_e.health = cu_e.health + cu_healamt;
	cu_e.set (&qfields::health, E (cu_e)->health + cu_healamt);
	// return cu_TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_killed_monster ()
{
	float* const qg = qcvm->globals;
	qc::cu_killed_monster ();
	QCPP_DONEG ();
}
void cu_Killed ()
{
	float* const qg = qcvm->globals;
	qc::cu_Killed (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void cu_PainFinished ()
{
	float* const qg = qcvm->globals;
	qc::cu_PainFinished (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ClearMultiDamage ()
{
	float* const qg = qcvm->globals;
	qc::cu_ClearMultiDamage ();
	QCPP_DONEG ();
}
void cu_ApplyMultiDamage ()
{
	float* const qg = qcvm->globals;
	qc::cu_ApplyMultiDamage (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_AddMultiDamage ()
{
	float* const qg = qcvm->globals;
	qc::cu_AddMultiDamage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_CanDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CanDamage (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void cu_DamageCanKill ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_DamageCanKill (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void cu_ArmorSave ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_ArmorSave (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void cu_T_ReactToDamage ()
{
	float* const qg = qcvm->globals;
	qc::cu_T_ReactToDamage (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_T_Damage ()
{
	float* const qg = qcvm->globals;
	qc::cu_T_Damage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void cu_T_DamageApply ()
{
	float* const qg = qcvm->globals;
	qc::cu_T_DamageApply (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void cu_T_RadiusDamage ()
{
	float* const qg = qcvm->globals;
	qc::cu_T_RadiusDamage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), Ent (I (OFS_PARM3)), F (OFS_PARM4));
	QCPP_DONEG ();
}
void cu_T_Heal ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_T_Heal (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
} // namespace qct
