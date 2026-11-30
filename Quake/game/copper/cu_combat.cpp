// cu_combat.cpp -- the game code of QuakeC's copper/cu_combat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int enemy = 75;
constexpr int deadflag = 61;
constexpr int takedamage = 59;
constexpr int touch = 42;
constexpr int frags = 49;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int flags = 76;
constexpr int cu_pain_finished = 4291;
constexpr int cu_multi_dmg = 4338;
constexpr int cu_multidmg_chain = 4337;
constexpr int cu_dmgtime = 4336;
constexpr int cu_oldenemy = 4289;
constexpr int cu_customflags = 4335;
constexpr int velocity = 16;
constexpr int cu_invincible_sound = 4296;
constexpr int armorvalue = 82;
constexpr int dmg_take = 92;
constexpr int dmg_save = 93;
constexpr int dmg_inflictor = 94;
constexpr int cu_search_time = 4292;
constexpr int cu_healthtime = 4311;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int traceline = 15;
constexpr int pointcontents = 36;
constexpr int findradius = 20;
constexpr int ftos = 23;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_combat.qc:14
void cu_killed_monster ()
{
	QCPP_ENTERF(21941, 4);
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte (cu_MSG_ALL, cu_SVC_KILLEDMONSTER);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = G->SVC_KILLEDMONSTER_;
	QCPP_CALL(787271, 2, qct::WriteByte);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:25
void cu_Killed (int cu_targ, int cu_attacker, float cu_dmgtype)
{
	QCPP_ENTERF(21942, 6);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I(87873); // (read before written on a path: the VM's slot)
	int cu_oself;
	// cu_activator = cu_attacker; // catches a lot of misc cases like a shootable door firing a trigger_secret
	G->cu_activator = cu_attacker;
	// cu_oself = self;
	cu_oself = G->self;
	// self = cu_targ;
	G->self = cu_targ;
	// if (self.health < -99)
	if (E(G->self)->health < -99.0f)
	{
		// self.health = -99;  // don't let sbar look bad
		QSETF(G->self, fld::health, 787279, -99.0f);
	}
	// if (self.movetype == cu_MOVETYPE_PUSH || // doors, triggers, etc
	t0 = E(G->self)->movetype == G->AID_PLASMA_;
	if (!QI(t0))
	{
		// (self.movetype == cu_MOVETYPE_NONE && self.classname != "player" && !(self.flags & cu_FL_MONSTER)))
		t1 = E(G->self)->movetype == G->cVR_OffHand;
		if (QI(t1))
		{
			t2 = QI(QCPP_SNE(E(G->self)->classname, QSTR(53483, "player")));
		}
		t1 = t1 && QF(t2);
		if (QI(t1))
		{
			t2 = QI(!(float)((int)E(G->self)->flags & (int)G->FL_MONSTER_));
		}
		t1 = t1 && QF(t2);
	}
	if (t0 || t1)
	{
		// self.cu_th_die ();
		QCALLD(E(G->self)->cu_th_die);
		// self = cu_oself;
		G->self = cu_oself;
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_ai_floatmove_start();
	qc::cu_ai_floatmove_start();
	// self.enemy = cu_attacker;
	QSETI(G->self, fld::enemy, 787302, cu_attacker);
	// self.deadflag = cu_DEAD_DYING;
	QSETF(G->self, fld::deadflag, 787304, G->TRUE_);
	// self.takedamage = cu_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 787306, 0.0f);
	// self.touch = cu_SUB_Null;
	QSETI(G->self, fld::touch, 787308, G->cu_SUB_Null);
	// if (coop && cu_attacker.classname == "player")
	t0 = G->coop != 0.0f;
	if (QI(t0))
	{
		t0 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(53483, "player"));
	}
	if (G->coop && t0)
	{
		// if (self.classname == "player")
		if (QCPP_SEQ(E(G->self)->classname, QSTR(53483, "player")))
		{
			// cu_attacker.frags -= 5;
			t1 = QF(QCPP_ADDRESS(cu_attacker, fld::frags, 787321));
			QCPP_STOREP(QI(t1), QI(E(cu_attacker)->frags - 5.0f));
			// else
			// cu_attacker.frags += 1;
		}
		else
		{
			t1 = QF(QCPP_ADDRESS(cu_attacker, fld::frags, 787326));
			QCPP_STOREP(QI(t1), QI(E(cu_attacker)->frags + 1.0f));
			// if (self.classname != "player" && self.cu_customflags & cu_CFL_PLUNGE)
		}
	}
	t0 = QCPP_SNE(E(G->self)->classname, QSTR(53483, "player"));
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (t0 && t1)
	{
		// setmodel(self, cu_string_null);
		QBUILTIN(qb::setmodel, G->self, G->cu_string_null);
		// self.health = 0;
		QSETF(G->self, fld::health, 787338, 0.0f);
		// self.think = cu_SUB_Remove;
		QSETI(G->self, fld::think, 787340, G->cu_SUB_Remove);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 787343, G->time + 1.0f);
		// else
		// self.cu_th_die ();
	}
	else
	{
		QCALLD(E(G->self)->cu_th_die);
		// if (self.flags & cu_FL_MONSTER)
	}
	if ((float)((int)E(G->self)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.flags & cu_FL_FLY)
		if ((float)((int)E(G->self)->flags & (int)G->TRUE_) != 0.0f)
		{
			// self.flags = self.flags - cu_FL_FLY;
			QSETF(G->self, fld::flags, 787358, E(G->self)->flags - G->TRUE_);
		}
		// if (self.flags & cu_FL_SWIM)
		if ((float)((int)E(G->self)->flags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.flags = self.flags - cu_FL_SWIM;
			QSETF(G->self, fld::flags, 787366, E(G->self)->flags - G->VR_ATT_DAGGER_);
		}
		// cu_killed_monster(); // bump the monster counter
		qc::cu_killed_monster();
		// cu_monster_death_use();
		qc::cu_monster_death_use();
	}
	// if (self.classname == "player")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53483, "player")))
	{
		// cu_ClientObituary(cu_dmgtype);
		qc::cu_ClientObituary(cu_dmgtype);
	}
	// self = cu_oself;
	G->self = cu_oself;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:94
void cu_PainFinished (float cu_t)
{
	QCPP_ENTERF(21943, 4);
	// self.cu_pain_finished = time + cu_t;
	QSETF(G->self, fld::cu_pain_finished, 787378, G->time + cu_t);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:113
void cu_ClearMultiDamage ()
{
	QCPP_ENTERF(21944, 2);
	// cu_multi_ent = world;
	G->cu_multi_ent = G->world;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:118
void cu_ApplyMultiDamage (float cu_dmgtype)
{
	QCPP_ENTERF(21945, 1);
	int cu_head;
	// if (!cu_multi_ent)
	if (!G->cu_multi_ent)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_head = cu_multi_ent;
	cu_head = G->cu_multi_ent;
	// while (cu_head) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_head) break;
		// cu_T_Damage (cu_head, self, self, cu_head.cu_multi_dmg, cu_dmgtype);
		qc::cu_T_Damage(cu_head, G->self, G->self, E(cu_head)->cu_multi_dmg, cu_dmgtype);
		// cu_head.cu_multi_dmg = 0;
		QSETF(cu_head, fld::cu_multi_dmg, 787393, 0.0f);
		// cu_head = cu_head.cu_multidmg_chain;
		cu_head = E(cu_head)->cu_multidmg_chain;
	}
	// }
	// cu_multi_ent = world;
	G->cu_multi_ent = G->world;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:134
void cu_AddMultiDamage (int cu_hit, float cu_damage)
{
	QCPP_ENTERF(21946, 1);
	int cu_head;
	// if (!cu_hit)
	if (!cu_hit)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!cu_multi_ent)
	if (!G->cu_multi_ent)
	{
		// cu_head = cu_multi_ent = cu_hit;
		G->cu_multi_ent = cu_hit;
		cu_head = cu_hit;
		// cu_head.cu_multidmg_chain = world;
		QSETI(cu_head, fld::cu_multidmg_chain, 787404, G->world);
		// cu_head.cu_multi_dmg = 0; // in case of stale values
		QSETF(cu_head, fld::cu_multi_dmg, 787406, 0.0f);
		// else if (cu_hit != cu_multi_ent)
	}
	else if (cu_hit != G->cu_multi_ent)
	{
		// cu_head = cu_multi_ent;
		cu_head = G->cu_multi_ent;
		// while (cu_head) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!cu_head) break;
			// if (cu_head == cu_hit) break;
			if (cu_head == cu_hit)
			{
				break;
			}
			// cu_head = cu_head.cu_multidmg_chain;
			cu_head = E(cu_head)->cu_multidmg_chain;
		}
		// }
		// if (!cu_head) {
		if (!cu_head)
		{
			// cu_hit.cu_multidmg_chain = cu_multi_ent;
			QSETI(cu_hit, fld::cu_multidmg_chain, 787419, G->cu_multi_ent);
			// cu_multi_ent = cu_hit;
			G->cu_multi_ent = cu_hit;
			// cu_head = cu_hit;
			cu_head = cu_hit;
			// cu_head.cu_multi_dmg = 0; // in case of stale values
			QSETF(cu_head, fld::cu_multi_dmg, 787423, 0.0f);
		}
		// else
		// cu_head = cu_multi_ent;
	}
	else
	{
		cu_head = G->cu_multi_ent;
		// cu_head.cu_multi_dmg += cu_damage;
	}
	QSETF(cu_head, fld::cu_multi_dmg, 787429, E(cu_head)->cu_multi_dmg + cu_damage);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:180
float cu_CanDamage (int cu_targ, glm::vec3 cu_srcorg)
{
	QCPP_ENTERF(21947, 3);
	float cu_dist, t3;
	glm::vec3 cu_corner;
	// if (cu_targ.movetype == cu_MOVETYPE_PUSH)
	if (E(cu_targ)->movetype == G->AID_PLASMA_)
	{
		// cu_corner = cu_BoundsCenter(cu_targ);
		cu_corner = qc::cu_BoundsCenter(cu_targ);
		// if (vlen(cu_srcorg - cu_corner) > 512)
		t3 = qbi::vlen(cu_srcorg - cu_corner) > 512.0f;
		if (QI(t3))
		{
			// return cu_FALSE; // too far
			return QRET(0.0f);
		}
		// cu_traceline2(cu_srcorg, cu_corner, self, cu_TRACE_NOMONSTERS);
		qc::cu_traceline2(cu_srcorg, cu_corner, G->self, G->TRUE_);
		// if (trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// return cu_TRUE;
			return QRET(G->TRUE_);
		}
		// if (trace_ent == cu_targ)
		if (G->trace_ent == cu_targ)
		{
			// return cu_TRUE;
			return QRET(G->TRUE_);
		}
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_dist = vlen(cu_srcorg - cu_targ.origin);
	cu_dist = qbi::vlen(cu_srcorg - E(cu_targ)->origin);
	// if (cu_dist > 512)
	if (cu_dist > 512.0f)
	{
		// return cu_FALSE; // too far
		return QRET(0.0f);
	}
	// cu_traceline2(cu_srcorg, cu_targ.origin, self, cu_TRACE_NOMONSTERS);
	qc::cu_traceline2(cu_srcorg, E(cu_targ)->origin, G->self, G->TRUE_);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (cu_dist > 256)
	if (cu_dist > 256.0f)
	{
		// return cu_FALSE; // skip extra traces beyond sensible explosion sizes
		return QRET(0.0f);
	}
	// cu_corner = cu_Vector(0,0,cu_targ.maxs_z);
	cu_corner = qc::cu_Vector(0.0f, 0.0f, E(cu_targ)->maxs.z);
	// cu_traceline2(cu_srcorg, cu_targ.origin + cu_corner, self, cu_TRACE_NOMONSTERS);
	qc::cu_traceline2(cu_srcorg, E(cu_targ)->origin + cu_corner, G->self, G->TRUE_);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_corner = cu_Vector(0,0,cu_targ.mins_z);
	cu_corner = qc::cu_Vector(0.0f, 0.0f, E(cu_targ)->mins.z);
	// cu_traceline2(cu_srcorg, cu_targ.origin + cu_corner, self, cu_TRACE_NOMONSTERS);
	qc::cu_traceline2(cu_srcorg, E(cu_targ)->origin + cu_corner, G->self, G->TRUE_);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_corner = cu_targ.size * 0.5 - '1 1 0';
	cu_corner = (E(cu_targ)->size * 0.5f) - glm::vec3(1.0f, 1.0f, 0.0f);
	// cu_corner_z = 0;
	cu_corner.z = 0.0f;
	// traceline(cu_srcorg, cu_targ.origin + cu_corner, cu_TRUE, self);
	QBUILTIN(qb::traceline, cu_srcorg, E(cu_targ)->origin + cu_corner, G->TRUE_, G->self);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_corner_x *= -1;
	cu_corner.x = cu_corner.x * -1.0f;
	// traceline(cu_srcorg, cu_targ.origin + cu_corner, cu_TRUE, self);
	QBUILTIN(qb::traceline, cu_srcorg, E(cu_targ)->origin + cu_corner, G->TRUE_, G->self);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_corner_y *= -1;
	cu_corner.y = cu_corner.y * -1.0f;
	// traceline(cu_srcorg, cu_targ.origin + cu_corner, cu_TRUE, self);
	QBUILTIN(qb::traceline, cu_srcorg, E(cu_targ)->origin + cu_corner, G->TRUE_, G->self);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_corner_x *= -1;
	cu_corner.x = cu_corner.x * -1.0f;
	// traceline(cu_srcorg, cu_targ.origin + cu_corner, cu_TRUE, self);
	QBUILTIN(qb::traceline, cu_srcorg, E(cu_targ)->origin + cu_corner, G->TRUE_, G->self);
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_combat.qc:259
float cu_DamageCanKill (int cu_targ, float cu_damage)
{
	QCPP_ENTERF(21948, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (cu_damage <= 0) return cu_FALSE;
	if (cu_damage <= 0.0f)
	{
		return QRET(0.0f);
	}
	// if (!cu_targ.takedamage ||
	t0 = !E(cu_targ)->takedamage;
	if (!QI(t0))
	{
		// cu_targ.cu_customflags & cu_CFL_UNDYING ||
		t1 = (float)((int)E(cu_targ)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// cu_targ.flags & cu_FL_GODMODE ||
		t1 = (float)((int)E(cu_targ)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// cu_targ.items & cu_IT_INVULNERABILITY )
		t1 = (float)((int)E(cu_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	}
	if (t0 || t1)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// return (cu_ArmorSave(cu_targ, cu_damage) + cu_targ.health <= cu_damage);
	F(OFS_RETURN) = qc::cu_ArmorSave(cu_targ, cu_damage, 0.0f);
	return QRET((F(OFS_RETURN) + E(cu_targ)->health) <= cu_damage);
}

// copper/cu_combat.qc:281
float cu_ArmorSave (int cu_targ, float cu_damage, float cu_dmgtype)
{
	QCPP_ENTERF(21949, 1);
	float cu_save, cu_savefrac, t0, t1;
	// if (!cu_damage) return 0;
	if (!QI(cu_damage))
	{
		return QRET(0.0f);
	}
	// if (!cu_targ.takedamage)
	if (!QI(E(cu_targ)->takedamage))
	{
		// return 0;
		return QRET(0.0f);
	}
	// if (cu_dmgtype & cu_DMGTYPE_NOARMOR || cu_targ.armorvalue <= 0)
	t0 = (float)((int)cu_dmgtype & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(cu_targ)->armorvalue <= 0.0f;
	}
	if (t0 || t1)
	{
		// return 0;
		return QRET(0.0f);
	}
	// if (cu_targ.flags & cu_FL_GODMODE || cu_has_invuln(cu_targ) )
	t0 = (float)((int)E(cu_targ)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (!(t0 != 0.0f))
	{
		F(OFS_RETURN) = qc::cu_has_invuln(cu_targ);
	}
	if (t0 || F(OFS_RETURN))
	{
		// return 0;
		return QRET(0.0f);
	}
	// cu_savefrac = cu_targ.armortype * cu_damage;
	cu_savefrac = E(cu_targ)->armortype * cu_damage;
	// if (cu_targ.classname == "player")
	if (QCPP_SEQ(E(cu_targ)->classname, QSTR(53483, "player")))
	{
		// cu_save = floor(cu_savefrac);
		cu_save = qbi::floor(cu_savefrac);
		// cu_savefrac -= cu_save;
		cu_savefrac = cu_savefrac - cu_save;
		// if ( random() < cu_savefrac ) cu_save += 1;
		t0 = qbi::random() < cu_savefrac;
		if (QI(t0))
		{
			cu_save = cu_save + 1.0f;
		}
		// else
		// cu_save = ceil(cu_savefrac);
	}
	else
	{
		cu_save = qbi::ceil(cu_savefrac);
		// cu_save = cu_min(cu_save, cu_targ.armorvalue);
	}
	cu_save = qc::cu_min(cu_save, E(cu_targ)->armorvalue);
	// return cu_save;
	return QRET(cu_save);
}

// copper/cu_combat.qc:326
void cu_T_ReactToDamage (int cu_attacker)
{
	QCPP_ENTERF(21950, 3);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t0;
	// if (!(cu_attacker.flags & (cu_FL_MONSTER|cu_FL_CLIENT))) break;
	if (!QI((float)((int)E(cu_attacker)->flags & (int)40.0f)))
	{
		// if ( cu_attacker == self ) break;
	}
	else if (cu_attacker == G->self)
	{
		// if ( cu_attacker.cu_type == "boss" ) break;
	}
	else if (QCPP_SEQ(E(cu_attacker)->cu_type, QSTR(61606, "boss")))
	{
		// if (time < self.cu_dmgtime) break;
	}
	else if (G->time < E(G->self)->cu_dmgtime)
	{
		// if (cu_attacker == self.enemy && (cu_attacker.flags & cu_FL_MONSTER))
	}
	else
	{
		t0 = cu_attacker == E(G->self)->enemy;
		if (QI(t0))
		{
			t1 = (float)((int)E(cu_attacker)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			// self.frags = 0; // .frags used on monsters as a 'give up on infighting' timer
			QSETF(G->self, fld::frags, 787644, 0.0f);
			// break;
			// if (cu_attacker.classname == "player")
		}
		else if (QCPP_SEQ(E(cu_attacker)->classname, QSTR(53483, "player")))
		{
			// if (self.enemy.classname != "player")
			if (QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"))))
			{
				// self.enemy = cu_attacker;
				QSETI(G->self, fld::enemy, 787654, cu_attacker);
				// cu_FoundTarget();
				qc::cu_FoundTarget();
				// else
				// self.enemy = cu_attacker;
			}
			else
			{
				QSETI(G->self, fld::enemy, 787658, cu_attacker);
				// if (coop)
			}
			if (G->coop != 0.0f)
			{
				// self.cu_dmgtime = time + 2 + random(); // players pull guaranteed aggro for 2 seconds before infighting can distract
				t0 = G->time + 2.0f;
				t0 = t0 + qbi::random();
				QSETF(G->self, fld::cu_dmgtime, 787665, t0);
				// else
				// self.cu_dmgtime = time + random();
			}
			else
			{
				F(OFS_RETURN) = qbi::random();
				QSETF(G->self, fld::cu_dmgtime, 787670, G->time + F(OFS_RETURN));
				// break;
				// if (self.flags & cu_FL_SWIM && pointcontents(cu_attacker.origin) > cu_CONTENT_WATER) break;
			}
		}
		else
		{
			t0 = (float)((int)E(G->self)->flags & (int)G->VR_ATT_DAGGER_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				QBUILTIN(qb::pointcontents, E(cu_attacker)->origin);
				t1 = F(OFS_RETURN) > G->CONTENT_WATER_;
			}
			if (t0 && t1)
			{
				// if ( ( self.cu_type != cu_attacker.cu_type ) || ( self.classname == "monster_army" ) )
			}
			else
			{
				t1 = QF(E(cu_attacker)->cu_type);
				t0 = QCPP_SNE(E(G->self)->cu_type, QI(t1));
				if (!QI(t0))
				{
					t1 = QCPP_SEQ(E(G->self)->classname, QSTR(53651, "monster_army"));
				}
				if (t0 || t1)
				{
					// if (self.enemy.classname == "player")
					if (QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53483, "player")))
					{
						// self.cu_oldenemy = self.enemy;
						QSETI(G->self, fld::cu_oldenemy, 787696, E(G->self)->enemy);
					}
					// self.enemy = cu_attacker;
					QSETI(G->self, fld::enemy, 787698, cu_attacker);
					// self.cu_dmgtime = time + 1 + random(); // focus on infight for a minumum of 1 second
					t0 = G->time + 1.0f;
					t0 = t0 + qbi::random();
					QSETF(G->self, fld::cu_dmgtime, 787703, t0);
					// cu_FoundTarget();
					qc::cu_FoundTarget();
				}
				// if (self.flags & cu_FL_MONSTER)
			}
		}
	}
	if ((float)((int)E(G->self)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// (cu_attacker.flags & (cu_FL_MONSTER|cu_FL_CLIENT)), // waketarget if attacker isn't world
		t0 = (float)((int)E(cu_attacker)->flags & (int)40.0f);
		// (self.health <= floor(self.max_health * 0.5)), // half health threshold
		t1 = E(G->self)->health;
		t1 = t1 <= qbi::floor(E(G->self)->max_health * 0.5f);
		// cu_FALSE); // not dead yet
		qc::cu_monster_alt_use(t0, G->TRUE_, t1, G->cVR_OffHand);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:401
void cu_T_Damage (int cu_targ, int cu_inflictor, int cu_attacker, float cu_damage, float cu_dmgtype)
{
	QCPP_ENTERF(21951, 5);
	float t0;
	// if (VR_CU_DamageOurs(cu_targ, cu_inflictor, cu_attacker, cu_damage)) return; // QVR: ours take it by our T_Damage (vr_copper_bridge.qc)
	t0 = qc::VR_CU_DamageOurs(cu_targ, cu_inflictor, cu_attacker, cu_damage) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_T_DamageApply(cu_targ, cu_inflictor, cu_attacker, cu_damage, cu_dmgtype);
	qc::cu_T_DamageApply(cu_targ, cu_inflictor, cu_attacker, cu_damage, cu_dmgtype);
	// cu_targ.cu_customflags = cu_not(cu_targ.cu_customflags, cu_CFL_AXEHITME | cu_CFL_ZAPPED);
	F(OFS_RETURN) = qc::cu_not(E(cu_targ)->cu_customflags, 6.0f);
	QSETF(cu_targ, fld::cu_customflags, 787740, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:408
void cu_T_DamageApply (int cu_targ, int cu_inflictor, int cu_attacker, float cu_damage, float cu_dmgtype)
{
	QCPP_ENTERF(21952, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_save, cu_take, t0;
	int cu_oldself;
	glm::vec3 cu_dir, v0;
	// if (!cu_damage || !cu_targ.takedamage) return;
	t0 = !cu_damage;
	if (!QI(t0))
	{
		t1 = !E(cu_targ)->takedamage;
	}
	if (t0 || t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_targ == cu_attacker)
	if (cu_targ == cu_attacker)
	{
		// if (cu_attacker.cu_type == "boss") return;
		if (QCPP_SEQ(E(cu_attacker)->cu_type, QSTR(61606, "boss")))
		{
			QCPP_LEAVE(); return;
		}
		// if (cu_attacker.classname == "monster_ogre" ||
		t0 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(53624, "monster_ogre"));
		if (!QI(t0))
		{
			// cu_attacker.classname == "monster_shalrath")
			t1 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(53653, "monster_shalrath"));
		}
		if (t0 || t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_damage_attacker = cu_attacker;
	}
	G->cu_damage_attacker = cu_attacker;
	// if (cu_has_quad(cu_attacker) && !(cu_dmgtype & cu_DMGTYPE_SCRIPT)) // don't let target_items quad-damage you
	t0 = qc::cu_has_quad(cu_attacker);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !(float)((int)cu_dmgtype & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
	}
	if (t0 && t1)
	{
		// cu_damage = cu_damage * 4;
		cu_damage = cu_damage * 4.0f;
		// if (cu_targ.classname == "monster_knight" && cu_attacker.classname == "player" && cu_inflictor.classname == "spike")
		t0 = QCPP_SEQ(E(cu_targ)->classname, QSTR(53524, "monster_knight"));
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(53483, "player"));
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(cu_inflictor)->classname, QSTR(55218, "spike"));
		}
		if (t0 && t1)
		{
			// cu_damage -= 3;
			cu_damage = cu_damage - 3.0f;
		}
		// if (cu_targ.classname == "monster_wizard" && (cu_dmgtype & cu_DMGTYPE_SLIME))
	}
	if (QCPP_SEQ(E(cu_targ)->classname, QSTR(53633, "monster_wizard")) && (float)((int)cu_dmgtype & (int)G->FL_ONGROUND_))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (cu_targ.classname == "monster_shambler" && (cu_dmgtype & cu_DMGTYPE_EXPLOSION))
	if (QCPP_SEQ(E(cu_targ)->classname, QSTR(53630, "monster_shambler")) && (float)((int)cu_dmgtype & (int)G->TRUE_))
	{
		// cu_damage = cu_damage * 0.5;
		cu_damage = cu_damage * 0.5f;
		// else if (cu_targ.cu_type == "zombie")
	}
	else if (QCPP_SEQ(E(cu_targ)->cu_type, QSTR(55627, "zombie")))
	{
		// if (cu_dmgtype & cu_DMGTYPE_MELEE) // always knock a zombie down at least
		if ((float)((int)cu_dmgtype & (int)G->FL_CLIENT_) != 0.0f)
		{
			// cu_damage = cu_max(cu_damage, 20);
			cu_damage = qc::cu_max(cu_damage, 20.0f);
			// else if (cu_dmgtype & (cu_DMGTYPE_ZKILL | cu_DMGTYPE_LAVA))
		}
		else if ((float)((int)cu_dmgtype & (int)258.0f) != 0.0f)
		{
			// cu_damage = cu_max(cu_damage, cu_targ.health + 25);
			cu_damage = qc::cu_max(cu_damage, E(cu_targ)->health + 25.0f);
			// else if (cu_dmgtype & cu_DMGTYPE_SLIME)
		}
		else if ((float)((int)cu_dmgtype & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// return; // slime damage is not meaningful to zombies, they'll just pain over and over
			QCPP_LEAVE(); return;
		}
		// if (cu_attacker.classname == cu_targ.classname)
	}
	t1 = QF(E(cu_targ)->classname);
	if (QCPP_SEQ(E(cu_attacker)->classname, QI(t1)))
	{
		// if (cu_attacker.classname != "player" && cu_attacker.classname != "monster_army")
		t0 = QCPP_SNE(E(cu_attacker)->classname, QSTR(53483, "player"));
		if (QI(t0))
		{
			t1 = QCPP_SNE(E(cu_attacker)->classname, QSTR(53651, "monster_army"));
		}
		if (t0 && t1)
		{
			// cu_damage = cu_damage * 0.5;
			cu_damage = cu_damage * 0.5f;
		}
		// if (cu_attacker.flags & cu_FL_MONSTER && cu_attacker.enemy == cu_targ)
	}
	t0 = (float)((int)E(cu_attacker)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(cu_attacker)->enemy == cu_targ;
	}
	if (t0 && t1)
	{
		// cu_attacker.frags = 0;
		QSETF(cu_attacker, fld::frags, 787845, 0.0f);
	}
	// if ( (cu_inflictor != world) && (cu_targ.movetype == cu_MOVETYPE_WALK) )
	t0 = cu_inflictor != G->world;
	if (QI(t0))
	{
		t1 = E(cu_targ)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (t0 && t1)
	{
		// cu_dir = cu_targ.origin - cu_BoundsCenter(cu_inflictor);
		v0 = E(cu_targ)->origin;
		cu_dir = v0 - qc::cu_BoundsCenter(cu_inflictor);
		// cu_dir = normalize(cu_dir);
		cu_dir = qbi::normalize(cu_dir);
		// cu_targ.velocity = cu_targ.velocity + cu_dir*cu_damage*8;
		QSETV3(cu_targ, fld::velocity, 787864, E(cu_targ)->velocity + ((cu_dir * cu_damage) * 8.0f));
	}
	// if (cu_targ.flags & cu_FL_GODMODE)
	if ((float)((int)E(cu_targ)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_has_invuln(cu_targ))
	t0 = qc::cu_has_invuln(cu_targ) != 0.0f;
	if (QI(t0))
	{
		// if (cu_targ.cu_invincible_sound < time)
		if (E(cu_targ)->cu_invincible_sound < G->time)
		{
			// sound (cu_targ, cu_CHAN_ITEM, "items/protect3.wav", 1, cu_ATTN_NORM);
			qc::sound(cu_targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53769, "items/protect3.wav"), 1.0f, G->TRUE_);
			// cu_targ.cu_invincible_sound = time + 1;
			QSETF(cu_targ, fld::cu_invincible_sound, 787885, G->time + 1.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (teamplay && cu_attacker.classname == "player")
	t0 = G->teamplay != 0.0f;
	if (QI(t0))
	{
		t0 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(53483, "player"));
	}
	if (G->teamplay && t0)
	{
		// if ((cu_targ.team > 0) &&
		t0 = E(cu_targ)->team > 0.0f;
		if (QI(t0))
		{
			// (cu_targ.team == cu_attacker.team) &&
			t1 = E(cu_targ)->team == E(cu_attacker)->team;
		}
		t0 = t0 && t1;
		// (cu_targ != cu_attacker) &&
		t1 = cu_targ != cu_attacker;
		t0 = t0 && t1;
		if (QI(t0))
		{
			// (cu_inflictor.classname != "door") ) // because squishing a teammate is still possible
			t1 = QCPP_SNE(E(cu_inflictor)->classname, QSTR(55536, "door"));
		}
		if (t0 && t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if (coop &&
		t0 = G->coop != 0.0f;
		if (QI(t0))
		{
			// cu_targ.classname == "player" &&
			t0 = QCPP_SEQ(E(cu_targ)->classname, QSTR(53483, "player"));
		}
		// cu_attacker != cu_targ)
		if ((G->coop && t0) && (cu_attacker != cu_targ))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_damage = cu_max(1, floor(cu_damage));
	}
	F(OFS_RETURN) = qbi::floor(cu_damage);
	cu_damage = qc::cu_max(1.0f, F(OFS_RETURN));
	// cu_save = cu_ArmorSave(cu_targ, cu_damage, cu_dmgtype);
	cu_save = qc::cu_ArmorSave(cu_targ, cu_damage, cu_dmgtype);
	// cu_targ.armorvalue = cu_targ.armorvalue - cu_save;
	QSETF(cu_targ, fld::armorvalue, 787931, E(cu_targ)->armorvalue - cu_save);
	// if (cu_targ.classname == "player")
	if (QCPP_SEQ(E(cu_targ)->classname, QSTR(53483, "player")))
	{
		// cu_armor_set_type(cu_targ);
		qc::cu_armor_set_type(cu_targ);
	}
	// cu_take = cu_damage - cu_save;
	cu_take = cu_damage - cu_save;
	// if (cu_targ.cu_customflags & cu_CFL_UNDYING)
	if ((float)((int)E(cu_targ)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		// cu_take = cu_min(cu_take, cu_targ.health - 1);
		cu_take = qc::cu_min(cu_take, E(cu_targ)->health - 1.0f);
	}
	// if (cu_targ.flags & cu_FL_CLIENT)
	if ((float)((int)E(cu_targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// cu_targ.dmg_take = cu_targ.dmg_take + cu_take;
		QSETF(cu_targ, fld::dmg_take, 787955, E(cu_targ)->dmg_take + cu_take);
		// cu_targ.dmg_save = cu_targ.dmg_save + cu_save;
		QSETF(cu_targ, fld::dmg_save, 787959, E(cu_targ)->dmg_save + cu_save);
		// cu_targ.dmg_inflictor = cu_inflictor;
		QSETI(cu_targ, fld::dmg_inflictor, 787961, cu_inflictor);
	}
	// cu_targ.health = ceil(cu_targ.health - cu_take); // be an integer dammit
	F(OFS_RETURN) = qbi::ceil(E(cu_targ)->health - cu_take);
	QSETF(cu_targ, fld::health, 787966, F(OFS_RETURN));
	// if (cu_targ.health <= 0)
	if (E(cu_targ)->health <= 0.0f)
	{
		// cu_Killed (cu_targ, cu_attacker, cu_dmgtype);
		qc::cu_Killed(cu_targ, cu_attacker, cu_dmgtype);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_oldself = self;
	cu_oldself = G->self;
	// self = cu_targ;
	G->self = cu_targ;
	// if ( (self.flags & cu_FL_MONSTER) && cu_attacker != world)
	t0 = (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
	t1 = cu_attacker != G->world;
	if (t0 && t1)
	{
		// cu_T_ReactToDamage( cu_attacker );
		qc::cu_T_ReactToDamage(cu_attacker);
	}
	// if (self.cu_th_pain)
	if (E(G->self)->cu_th_pain)
	{
		// self.cu_th_pain (cu_attacker, cu_take);
		QCALLD(E(G->self)->cu_th_pain, cu_attacker, cu_take);
		// if (self.cu_pain_finished > time && (cu_attacker.flags & cu_FL_CLIENT) && (self.enemy.flags & cu_FL_CLIENT))
		t0 = E(G->self)->cu_pain_finished > G->time;
		if (QI(t0))
		{
			t1 = (float)((int)E(cu_attacker)->flags & (int)G->FL_CLIENT_);
		}
		if ((t0 && t1) && (float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_))
		{
			// self.enemy = cu_attacker;
			QSETI(G->self, fld::enemy, 788004, cu_attacker);
			// self.cu_dmgtime = self.cu_pain_finished + 3;
			QSETF(G->self, fld::cu_dmgtime, 788008, E(G->self)->cu_pain_finished + 3.0f);
			// self.cu_search_time = self.cu_pain_finished + 5;
			QSETF(G->self, fld::cu_search_time, 788012, E(G->self)->cu_pain_finished + 5.0f);
		}
		// self = cu_oldself;
	}
	G->self = cu_oldself;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:573
void cu_T_RadiusDamage (int cu_inflictor, int cu_attacker, float cu_damage, int cu_ignore, float cu_dmgtype)
{
	QCPP_ENTERF(21953, 5);
	float cu_points, cu_dist, t0, t1;
	int cu_head;
	glm::vec3 v0;
	// if ((cu_dmgtype & cu_DMGTYPE_EXPLOSION) && cu_damage > 48)
	t0 = (float)((int)cu_dmgtype & (int)G->TRUE_);
	if (t0 && (cu_damage > 48.0f))
	{
		// cu_T_GibDownedZombies(cu_inflictor.origin, cu_damage);
		qc::cu_T_GibDownedZombies(E(cu_inflictor)->origin, cu_damage);
	}
	// cu_head = findradius(cu_inflictor.origin, cu_min(512, cu_damage + 40));
	F(OFS_RETURN) = qc::cu_min(512.0f, cu_damage + 40.0f);
	cu_head = QBUILTINI(qb::findradius, E(cu_inflictor)->origin, F(OFS_RETURN));
	// while (cu_head)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_head) break;
		// if (cu_head != cu_ignore && cu_head.takedamage)
		t1 = E(cu_head)->takedamage;
		if ((cu_head != cu_ignore) && t1)
		{
			// if ((cu_head.movetype == cu_MOVETYPE_PUSH || cu_head.cu_th_die == cu_multi_killed) && cu_head.cu_type != "explobox")
			t0 = E(cu_head)->movetype == G->AID_PLASMA_;
			if (!QI(t0))
			{
				t1 = E(cu_head)->cu_th_die == G->cu_multi_killed;
			}
			t0 = t0 || t1;
			if (QI(t0))
			{
				t1 = QCPP_SNE(E(cu_head)->cu_type, QSTR(75710, "explobox"));
			}
			if (t0 && t1)
			{
				// cu_dist = vlen (cu_inflictor.origin - cu_BoundsCenter(cu_head));
				v0 = E(cu_inflictor)->origin;
				cu_dist = qbi::vlen(v0 - qc::cu_BoundsCenter(cu_head));
				// cu_points = cu_damage - (0.5 * cu_dist);
				cu_points = cu_damage - (0.5f * cu_dist);
				// if ( !(cu_inflictor.cu_type == "grenade" && cu_BoundsTouching(cu_inflictor.origin, cu_inflictor.origin, cu_head.absmin, cu_head.absmax, 2)) )
				t0 = QCPP_SEQ(E(cu_inflictor)->cu_type, QSTR(53559, "grenade"));
				if (QI(t0))
				{
					F(OFS_RETURN) = qc::cu_BoundsTouching(E(cu_inflictor)->origin, E(cu_inflictor)->origin, E(cu_head)->absmin, E(cu_head)->absmax, 2.0f);
				}
				if (!(t0 && F(OFS_RETURN)))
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
				cu_dist = qbi::vlen(E(cu_inflictor)->origin - E(cu_head)->origin);
				// cu_points = cu_damage - (0.5 * cu_dist);
				cu_points = cu_damage - (0.5f * cu_dist);
				// if (cu_head == cu_attacker && cu_inflictor.cu_type != "explobox") // barrels never did half-self-splash in vanilla
				t0 = cu_head == cu_attacker;
				if (QI(t0))
				{
					t1 = QCPP_SNE(E(cu_inflictor)->cu_type, QSTR(75710, "explobox"));
				}
				if (t0 && t1)
				{
					// cu_points *= 0.5;
					cu_points = cu_points * 0.5f;
				}
				// if (cu_points > 0 && cu_CanDamage ( cu_head, cu_inflictor.origin ) )
			}
			t0 = cu_points > 0.0f;
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::cu_CanDamage(cu_head, E(cu_inflictor)->origin);
			}
			if (t0 && F(OFS_RETURN))
			{
				// cu_T_Damage (cu_head, cu_inflictor, cu_attacker, cu_points, cu_dmgtype);
				qc::cu_T_Damage(cu_head, cu_inflictor, cu_attacker, cu_points, cu_dmgtype);
			}
			// cu_head = cu_head.chain;
		}
		cu_head = E(cu_head)->chain;
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_combat.qc:628
float cu_T_Heal (int cu_e, float cu_healamt, float cu_overheal)
{
	QCPP_ENTERF(21954, 3);
	float cu_hmax, cu_hceil;
	// if (cu_e.health <= 0)
	if (E(cu_e)->health <= 0.0f)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_healamt = ceil(cu_healamt);
	cu_healamt = qbi::ceil(cu_healamt);
	// if (cu_e.classname == "player")
	if (QCPP_SEQ(E(cu_e)->classname, QSTR(53483, "player")))
	{
		// cu_hmax = cu_e.max_health;
		cu_hmax = E(cu_e)->max_health;
		// cu_hceil = 250;
		cu_hceil = 250.0f;
		// if (cu_overheal)
		if (cu_overheal != 0.0f)
		{
			// cu_healamt = cu_min(cu_healamt, cu_hceil - cu_e.health);
			cu_healamt = qc::cu_min(cu_healamt, cu_hceil - E(cu_e)->health);
			// else
			// cu_healamt = cu_min(cu_healamt, cu_hmax - cu_e.health);
		}
		else
		{
			cu_healamt = qc::cu_min(cu_healamt, cu_hmax - E(cu_e)->health);
			// cu_healamt = floor(cu_healamt); // this should never come in as a float in the first place, buuut
		}
		cu_healamt = qbi::floor(cu_healamt);
		// if (cu_healamt <= 0)
		if (cu_healamt <= 0.0f)
		{
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// if (cu_overheal)
		if (cu_overheal != 0.0f)
		{
			// cu_e.cu_healthtime = time + 5;
			QSETF(cu_e, fld::cu_healthtime, 788138, G->time + 5.0f);
			// else
			// cu_e.cu_healthtime = time + 1;
		}
		else
		{
			QSETF(cu_e, fld::cu_healthtime, 788142, G->time + 1.0f);
			// cu_e.health = cu_e.health + cu_healamt;
		}
		QSETF(cu_e, fld::health, 788146, E(cu_e)->health + cu_healamt);
		// sprint(cu_e, "You are healed by ");
		qc::sprint(cu_e, QSTR(75711, "You are healed by "));
		// sprint(cu_e, ftos(cu_healamt));
		QBUILTIN(qb::ftos, cu_healamt);
		qc::sprint(cu_e, QI(F(OFS_RETURN)));
		// sprint(cu_e, "\n");
		qc::sprint(cu_e, QSTR(53510, "\n"));
		// stuffcmd (cu_e, "bf\n");
		qc::stuffcmd(cu_e, QSTR(53897, "bf\n"));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (cu_e.max_health >= 0)
	if (E(cu_e)->max_health >= 0.0f)
	{
		// cu_healamt = cu_min(cu_healamt, cu_e.max_health - cu_e.health);
		cu_healamt = qc::cu_min(cu_healamt, E(cu_e)->max_health - E(cu_e)->health);
	}
	// if (cu_healamt <= 0)
	if (cu_healamt <= 0.0f)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_e.health = cu_e.health + cu_healamt;
	QSETF(cu_e, fld::health, 788178, E(cu_e)->health + cu_healamt);
	// return cu_TRUE;
	return QRET(G->TRUE_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_killed_monster ()
{
	float *const qg = qcvm->globals;
	qc::cu_killed_monster ();
	QCPP_DONEG();
}
void cu_Killed ()
{
	float *const qg = qcvm->globals;
	qc::cu_Killed (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void cu_PainFinished ()
{
	float *const qg = qcvm->globals;
	qc::cu_PainFinished (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ClearMultiDamage ()
{
	float *const qg = qcvm->globals;
	qc::cu_ClearMultiDamage ();
	QCPP_DONEG();
}
void cu_ApplyMultiDamage ()
{
	float *const qg = qcvm->globals;
	qc::cu_ApplyMultiDamage (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_AddMultiDamage ()
{
	float *const qg = qcvm->globals;
	qc::cu_AddMultiDamage (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_CanDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CanDamage (I(OFS_PARM0), QV(OFS_PARM1));
}
void cu_DamageCanKill ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_DamageCanKill (I(OFS_PARM0), F(OFS_PARM1));
}
void cu_ArmorSave ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_ArmorSave (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void cu_T_ReactToDamage ()
{
	float *const qg = qcvm->globals;
	qc::cu_T_ReactToDamage (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_T_Damage ()
{
	float *const qg = qcvm->globals;
	qc::cu_T_Damage (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void cu_T_DamageApply ()
{
	float *const qg = qcvm->globals;
	qc::cu_T_DamageApply (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void cu_T_RadiusDamage ()
{
	float *const qg = qcvm->globals;
	qc::cu_T_RadiusDamage (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void cu_T_Heal ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_T_Heal (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
} // namespace qct
