// ad_ai_combat.cpp -- the game code of QuakeC's ad/ad_ai_combat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_activate = 3200;
constexpr int deadflag = 61;
constexpr int enemy = 75;
constexpr int touch = 42;
constexpr int health = 48;
constexpr int ad_plasma_burn = 3461;
constexpr int armortype = 81;
constexpr int items = 58;
constexpr int armorvalue = 82;
constexpr int dmg_take = 92;
constexpr int dmg_save = 93;
constexpr int dmg_inflictor = 94;
constexpr int velocity = 16;
constexpr int ad_turrethealth2 = 3483;
constexpr int ad_turrethealth = 3481;
constexpr int ad_turrettarget2 = 3484;
constexpr int ad_turrettarget = 3482;
constexpr int ad_movespeed = 3089;
constexpr int ad_dmgtimeframe = 3571;
constexpr int ad_dmgcombined = 3572;
constexpr int ad_pain_finished = 3035;
constexpr int ad_switchtimer = 3527;
constexpr int ad_switchattacker = 3526;
constexpr int ad_oldenemy = 3030;
constexpr int ad_pain_finstate = 3491;
} // namespace fld
namespace qb
{
constexpr int traceline = 15;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int physicsblast = 117;
constexpr int findradius = 20;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_combat.qc:15
float ad_CanDamage (int ad_targ, int ad_inflictor)
{
	QCPP_ENTERF(10202, 3);
	// if (ad_targ.takedamage == ad_DAMAGE_NO) return ad_FALSE;
	if (E(ad_targ)->takedamage == G->cVR_OffHand)
	{
		return QRET(0.0f);
	}
	// if (ad_targ.ad_bsporigin == ad_TRUE) {
	if (E(ad_targ)->ad_bsporigin == G->TRUE_)
	{
		// traceline(ad_inflictor.origin, 0.5 * (ad_targ.absmin + ad_targ.absmax), ad_TRUE, ad_inflictor);
		QBUILTIN(qb::traceline, E(ad_inflictor)->origin, 0.5f * (E(ad_targ)->absmin + E(ad_targ)->absmax), G->TRUE_, ad_inflictor);
		// if (trace_fraction == 1) return ad_TRUE;
		if (G->trace_fraction == 1.0f)
		{
			return QRET(G->TRUE_);
		}
		// if (trace_ent == ad_targ) return ad_TRUE;
		if (G->trace_ent == ad_targ)
		{
			return QRET(G->TRUE_);
		}
		// return ad_FALSE;
		return QRET(0.0f);
	}
	// traceline(ad_inflictor.origin, ad_targ.origin, ad_TRUE, ad_inflictor);
	QBUILTIN(qb::traceline, E(ad_inflictor)->origin, E(ad_targ)->origin, G->TRUE_, ad_inflictor);
	// if (trace_fraction == 1) return ad_TRUE;
	if (G->trace_fraction == 1.0f)
	{
		return QRET(G->TRUE_);
	}
	// traceline(ad_inflictor.origin, ad_targ.origin + '15 15 0', ad_TRUE, ad_inflictor);
	QBUILTIN(qb::traceline, E(ad_inflictor)->origin, E(ad_targ)->origin + glm::vec3(15.0f, 15.0f, 0.0f), G->TRUE_, ad_inflictor);
	// if (trace_fraction == 1) return ad_TRUE;
	if (G->trace_fraction == 1.0f)
	{
		return QRET(G->TRUE_);
	}
	// traceline(ad_inflictor.origin, ad_targ.origin + '-15 -15 0', ad_TRUE, ad_inflictor);
	QBUILTIN(qb::traceline, E(ad_inflictor)->origin, E(ad_targ)->origin + glm::vec3(-15.0f, -15.0f, 0.0f), G->TRUE_, ad_inflictor);
	// if (trace_fraction == 1) return ad_TRUE;
	if (G->trace_fraction == 1.0f)
	{
		return QRET(G->TRUE_);
	}
	// traceline(ad_inflictor.origin, ad_targ.origin + '-15 15 0', ad_TRUE, ad_inflictor);
	QBUILTIN(qb::traceline, E(ad_inflictor)->origin, E(ad_targ)->origin + glm::vec3(-15.0f, 15.0f, 0.0f), G->TRUE_, ad_inflictor);
	// if (trace_fraction == 1) return ad_TRUE;
	if (G->trace_fraction == 1.0f)
	{
		return QRET(G->TRUE_);
	}
	// traceline(ad_inflictor.origin, ad_targ.origin + '15 -15 0', ad_TRUE, ad_inflictor);
	QBUILTIN(qb::traceline, E(ad_inflictor)->origin, E(ad_targ)->origin + glm::vec3(15.0f, -15.0f, 0.0f), G->TRUE_, ad_inflictor);
	// if (trace_fraction == 1) return ad_TRUE;
	if (G->trace_fraction == 1.0f)
	{
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_ai_combat.qc:46
void ad_Killed (int ad_targ, int ad_attacker)
{
	QCPP_ENTERF(10203, 7);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t2 = F(86476); // (read before written on a path: the VM's slot)
	int ad_oself, t0;
	// ad_oself = self; self = ad_targ;
	ad_oself = G->self;
	G->self = ad_targ;
	// self.ad_activate = ad_attacker;  // Always keep track of what did damage
	QSETI(G->self, fld::ad_activate, 472171, ad_attacker);
	// if (self.movetype == ad_MOVETYPE_PUSH || (self.movetype == ad_MOVETYPE_NONE && !(self.flags & ad_FL_MONSTER)) ||
	t0 = QI(E(G->self)->movetype == G->AID_PLASMA_);
	if (!t0)
	{
		t1 = E(G->self)->movetype == G->cVR_OffHand;
		if (QI(t1))
		{
			t2 = !(float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
		}
		t1 = t1 && t2;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// self.ad_classtype == ad_CT_FUNCPUSHABLE) {
		t1 = E(G->self)->ad_classtype == G->ad_CT_FUNCPUSHABLE;
	}
	if (QF(t0) || t1)
	{
		// self.ad_th_die ();
		QCALLD(E(G->self)->ad_th_die);
		// else {
		// if (!self.deadflag && (self.flags & ad_FL_MONSTER || self.flags & ad_FL_CLIENT) ) {
	}
	else
	{
		t0 = QI(!E(G->self)->deadflag);
		if (t0)
		{
			t1 = (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
			t2 = t1 != 0.0f;
			if (!QI(t2))
			{
				t2 = (float)((int)E(G->self)->flags & (int)G->FL_CLIENT_);
			}
			t1 = t1 || t2;
		}
		if (QF(t0) && t1)
		{
			// self.deadflag = ad_DEAD_DYING;
			QSETF(G->self, fld::deadflag, 472204, G->TRUE_);
			// self.enemy = ad_attacker; // Enemy dealing final blow
			QSETI(G->self, fld::enemy, 472206, ad_attacker);
			// if (self.enemy.ad_classtype == ad_CT_WORLD) self.enemy = self;
			if (E(E(G->self)->enemy)->ad_classtype == G->TRUE_)
			{
				QSETI(G->self, fld::enemy, 472212, G->self);
			}
			// if (self.flags & ad_FL_MONSTER) {
			if ((float)((int)E(G->self)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// if (self.ad_nomonstercount) {
				if (E(G->self)->ad_nomonstercount != 0.0f)
				{
					// total_monsters = total_monsters + 1;
					G->total_monsters = G->total_monsters + 1.0f;
					// ad_update_hud_totals(ad_HUD_MONSTERS);
					qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				}
				// killed_monsters = killed_monsters + 1;
				G->killed_monsters = G->killed_monsters + 1.0f;
				// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
				qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
			}
			// ad_ClientObituary(self, ad_attacker);
			qc::ad_ClientObituary(G->self, ad_attacker);
			// self.touch = ad_SUB_Null;
			QSETI(G->self, fld::touch, 472231, G->ad_SUB_Null);
			// if (self.flags & ad_FL_MONSTER) ad_monster_death_use();
			if ((float)((int)E(G->self)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				qc::ad_monster_death_use();
			}
			// VR_AD_Dying(ad_attacker);
			qc::VR_AD_Dying(ad_attacker);
			// self.ad_th_die ();
			QCALLD(E(G->self)->ad_th_die);
			// VR_AD_Died();
			qc::VR_AD_Died();
			// else if (!self.deadflag && self.ad_classtype == ad_CT_MONIDSHUB) {
		}
		else
		{
			t0 = QI(!E(G->self)->deadflag);
			if (t0)
			{
				t1 = E(G->self)->ad_classtype == G->ad_CT_MONIDSHUB;
			}
			if (QF(t0) && t1)
			{
				// self.deadflag = ad_DEAD_DEAD;
				QSETF(G->self, fld::deadflag, 472251, G->VR_ATT_DAGGER_);
				// killed_monsters = killed_monsters + 1;
				G->killed_monsters = G->killed_monsters + 1.0f;
				// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
				qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
				// self.ad_th_die ();
				QCALLD(E(G->self)->ad_th_die);
			}
			// self = ad_oself;
		}
	}
	G->self = ad_oself;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_combat.qc:116
void ad_T_Damage (int ad_targ, int ad_inflictor, int ad_attacker, float ad_damage, float ad_checkarmor)
{
	QCPP_ENTERF(10204, 6);
	float ad_save, ad_take, ad_flinch, ad_noarmordmg, t0, t1;
	int ad_oldself;
	glm::vec3 ad_dir, v0;
	// if (VR_AD_DamageOurs(ad_targ, ad_inflictor, ad_attacker, ad_damage, ad_checkarmor)) return;
	t0 = qc::VR_AD_DamageOurs(ad_targ, ad_inflictor, ad_attacker, ad_damage, ad_checkarmor) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_classtype == ad_CT_WORLD) return;
	if (E(ad_targ)->ad_classtype == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_classtype == ad_CT_ENEMYTARGET) return;
	if (E(ad_targ)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.flags & ad_FL_MONSTER && ad_targ.health < 1) {
	t0 = (float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(ad_targ)->health < 1.0f;
	}
	if (t0 && t1)
	{
		// if (ad_targ.health > ad_targ.ad_gibhealth) {
		if (E(ad_targ)->health > E(ad_targ)->ad_gibhealth)
		{
			// if (ad_inflictor.ad_classtype == ad_CT_PROJ_SSG) ad_take = 1 + random()*0.25;
			if (E(ad_inflictor)->ad_classtype == G->ad_CT_PROJ_SSG)
			{
				t0 = qbi::random() * 0.25f;
				ad_take = 1.0f + t0;
				// else ad_take = 1;
			}
			else
			{
				ad_take = 1.0f;
				// ad_targ.health = ad_targ.health - (ceil(ad_damage)*ad_take);
			}
			t0 = E(ad_targ)->health;
			t1 = qbi::ceil(ad_damage) * ad_take;
			t0 = t0 - t1;
			QSETF(ad_targ, fld::health, 472303, t0);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.takedamage == ad_DAMAGE_NO) return;
	if (E(ad_targ)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// ad_damage_attacker = ad_attacker;
	G->ad_damage_attacker = ad_attacker;
	// if (ad_attacker.super_damage_finished > 0) ad_damage = ceil(ad_damage * 4);
	if (E(ad_attacker)->super_damage_finished > 0.0f)
	{
		ad_damage = qbi::ceil(ad_damage * 4.0f);
	}
	// if ( (teamplay == 1) && (ad_targ.team > 0) && (ad_targ.team == ad_attacker.team) ) return;
	t0 = G->teamplay == 1.0f;
	if (QI(t0))
	{
		t1 = E(ad_targ)->team > 0.0f;
	}
	if ((t0 && t1) && E(ad_targ)->team == E(ad_attacker)->team)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_classgroup == ad_CG_ZOMBIE) {
	if (E(ad_targ)->ad_classgroup == G->ad_CG_ZOMBIE)
	{
		// if (ad_targ.watertype == ad_CONTENT_SLIME || ad_targ.watertype == ad_CONTENT_LAVA) {
		if (E(ad_targ)->watertype == G->CONTENT_SLIME_ || E(ad_targ)->watertype == G->CONTENT_LAVA_)
		{
			// ad_damage = fabs(ad_targ.ad_gibhealth * 4);
			ad_damage = qbi::fabs(E(ad_targ)->ad_gibhealth * 4.0f);
		}
		// if (ad_attacker.ad_classtype == ad_CT_MONBOIL) ad_damage = fabs(ad_targ.ad_gibhealth * 2);
		if (E(ad_attacker)->ad_classtype == G->ad_CT_MONBOIL)
		{
			ad_damage = qbi::fabs(E(ad_targ)->ad_gibhealth * 2.0f);
		}
		// if (ad_attacker.ad_infightextra && ad_targ.flags & ad_FL_MONSTER)
	}
	t0 = E(ad_attacker)->ad_infightextra;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		// ad_damage = ceil(ad_damage * ad_attacker.ad_infightextra);
		ad_damage = qbi::ceil(ad_damage * E(ad_attacker)->ad_infightextra);
	}
	// if (ad_inflictor.ad_classtype == ad_CT_PROJ_PLASMA && ad_attacker.flags & ad_FL_CLIENT) {
	t0 = E(ad_inflictor)->ad_classtype == G->ad_CT_PROJ_PLASMA;
	if (QI(t0))
	{
		t1 = (float)((int)E(ad_attacker)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// if ((ad_targ.health-ad_damage < 0) && ad_attacker.ad_plasma_burn < time && random() < 0.2) {
		t0 = (E(ad_targ)->health - ad_damage) < 0.0f;
		if (QI(t0))
		{
			t1 = E(ad_attacker)->ad_plasma_burn < G->time;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = qbi::random() < 0.200000003f;
		}
		if (t0 && t1)
		{
			// ad_attacker.ad_plasma_burn = time + 4 + random()*4;
			t0 = G->time + 4.0f;
			t1 = qbi::random() * 4.0f;
			t0 = t0 + t1;
			t1 = QF(QCPP_ADDRESS(ad_attacker, fld::ad_plasma_burn, 472384));
			QCPP_STOREP(QI(t1), QI(t0));
			// if (ad_attacker.super_damage_finished == 0)
			if (E(ad_attacker)->super_damage_finished == 0.0f)
			{
				// ad_damage = (ad_targ.health - ad_targ.ad_gibhealth);
				t1 = E(ad_targ)->ad_gibhealth;
				ad_damage = E(ad_targ)->health - t1;
			}
			// ad_particle_explode(ad_targ.origin-'0 0 16', 50+random()*50, 2, ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_UPWARD);
			v0 = E(ad_targ)->origin - glm::vec3(0.0f, 0.0f, 16.0f);
			t0 = qbi::random() * 50.0f;
			qc::ad_particle_explode(v0, 50.0f + t0, 2.0f, G->FL_CLIENT_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
			// ad_SpawnExplosion(ad_EXPLODE_PLASMA_BIG, ad_inflictor.origin+'0 0 8', ad_SOUND_REXP3);
			qc::ad_SpawnExplosion(G->IID_HORN_OF_CONJURING_, E(ad_inflictor)->origin + glm::vec3(0.0f, 0.0f, 8.0f), G->ad_SOUND_REXP3);
		}
		// if (ad_targ.ad_classgroup == ad_CG_BREAKABLE && ad_attacker.flags & ad_FL_MONSTER) {
	}
	t0 = E(ad_targ)->ad_classgroup == G->ad_CG_BREAKABLE;
	if (QI(t0))
	{
		t1 = (float)((int)E(ad_attacker)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		// if (ad_targ.ad_brkmondmg > 0) ad_damage = ceil(ad_damage + ad_targ.ad_brkmondmg);
		if (E(ad_targ)->ad_brkmondmg > 0.0f)
		{
			ad_damage = qbi::ceil(ad_damage + E(ad_targ)->ad_brkmondmg);
		}
		// if (ad_checkarmor == ad_DAMSPLASH && ad_targ.flags & ad_FL_CLIENT
	}
	t0 = ad_checkarmor == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = (float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	// && ad_targ.ad_moditems & ad_IT_ARTBLASTBELT) ad_noarmordmg = ad_TRUE;
	if (QI(t0))
	{
		t1 = (float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	if (t0 && t1)
	{
		ad_noarmordmg = G->TRUE_;
		// else ad_noarmordmg = ad_FALSE;
	}
	else
	{
		ad_noarmordmg = G->cVR_OffHand;
		// if (ad_targ.flags & ad_FL_CLIENT && ad_targ.ad_moditems & ad_IT_ARTBLASTBELT
	}
	t0 = (float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	t0 = t0 && t1;
	// && ad_targ.items & ad_IT_QUAD) ad_damage = ceil(ad_damage * 0.5);
	if (QI(t0))
	{
		t1 = (float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	}
	if (t0 && t1)
	{
		ad_damage = qbi::ceil(ad_damage * 0.5f);
	}
	// if (ad_targ.flags & ad_FL_CLIENT && ad_targ.ad_moditems & ad_IT_ARTLAVASHIELD
	t0 = (float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(ad_targ)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	}
	t0 = t0 && t1;
	// && ad_targ.items & ad_IT_INVULNERABILITY) ad_noarmordmg = ad_TRUE;
	if (QI(t0))
	{
		t1 = (float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	}
	if (t0 && t1)
	{
		ad_noarmordmg = G->TRUE_;
	}
	// ad_save = 0;
	ad_save = 0.0f;
	// if (ad_checkarmor == ad_DAMARMOR || ad_checkarmor == ad_DAMSPLASH) {
	t1 = ad_checkarmor == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if ((ad_checkarmor == G->TRUE_) || t1)
	{
		// ad_save = ceil(ad_targ.armortype*ad_damage);
		ad_save = qbi::ceil(E(ad_targ)->armortype * ad_damage);
		// if (ad_save >= ad_targ.armorvalue) {
		if (ad_save >= E(ad_targ)->armorvalue)
		{
			// ad_save = ad_targ.armorvalue;
			ad_save = E(ad_targ)->armorvalue;
			// if (ad_noarmordmg == ad_FALSE) {
			if (ad_noarmordmg == G->cVR_OffHand)
			{
				// ad_targ.armortype = 0; // lost all armor
				QSETF(ad_targ, fld::armortype, 472479, 0.0f);
				// ad_targ.items = ad_targ.items - (ad_targ.items & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3));
				t0 = E(ad_targ)->items - (float)((int)E(ad_targ)->items & (int)57344.0f);
				t1 = QF(QCPP_ADDRESS(ad_targ, fld::items, 472485));
				QCPP_STOREP(QI(t1), QI(t0));
			}
			// if (ad_noarmordmg == ad_FALSE) ad_targ.armorvalue = ad_targ.armorvalue - ad_save;
		}
		if (ad_noarmordmg == G->cVR_OffHand)
		{
			t1 = QF(QCPP_ADDRESS(ad_targ, fld::armorvalue, 472491));
			QCPP_STOREP(QI(t1), QI(E(ad_targ)->armorvalue - ad_save));
		}
		// ad_take = ceil(ad_damage-ad_save);
		ad_take = qbi::ceil(ad_damage - ad_save);
		// else ad_take = ad_damage;
	}
	else
	{
		ad_take = ad_damage;
		// if (ad_targ.flags & ad_FL_CLIENT) {
	}
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// ad_targ.dmg_take = ad_targ.dmg_take + ad_take;
		QSETF(ad_targ, fld::dmg_take, 472504, E(ad_targ)->dmg_take + ad_take);
		// ad_targ.dmg_save = ad_targ.dmg_save + ad_save;
		t1 = QF(QCPP_ADDRESS(ad_targ, fld::dmg_save, 472508));
		QCPP_STOREP(QI(t1), QI(E(ad_targ)->dmg_save + ad_save));
		// ad_targ.dmg_inflictor = ad_inflictor;
		QSETI(ad_targ, fld::dmg_inflictor, 472510, ad_inflictor);
	}
	// if ( (ad_inflictor != world) && (ad_targ.movetype == ad_MOVETYPE_WALK) ) {
	t0 = ad_inflictor != G->world;
	if (QI(t0))
	{
		t1 = E(ad_targ)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (t0 && t1)
	{
		// ad_dir = ad_targ.origin - (ad_inflictor.absmin + ad_inflictor.absmax) * 0.5;
		ad_dir = E(ad_targ)->origin - ((E(ad_inflictor)->absmin + E(ad_inflictor)->absmax) * 0.5f);
		// ad_dir = normalize(ad_dir);
		ad_dir = qbi::normalize(ad_dir);
		// ad_targ.velocity = ad_targ.velocity + ad_dir*ad_damage*8;
		QSETV3(ad_targ, fld::velocity, 472531, E(ad_targ)->velocity + ((ad_dir * ad_damage) * 8.0f));
	}
	// if (ad_checkarmor == ad_DAMSPLASH && ad_targ.flags & ad_FL_CLIENT
	t0 = ad_checkarmor == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = (float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	// && ad_targ.ad_moditems & ad_IT_ARTBLASTBELT) {
	if (QI(t0))
	{
		t1 = (float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	if (t0 && t1)
	{
		// ad_PlayBlastBeltSound(ad_targ);
		qc::ad_PlayBlastBeltSound(ad_targ);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.flags & ad_FL_GODMODE || ad_targ.ad_invincible_finished >= time) {
	t0 = (float)((int)E(ad_targ)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(ad_targ)->ad_invincible_finished >= G->time;
	}
	if (t0 || t1)
	{
		// ad_PlayPentagramSound(ad_targ);
		qc::ad_PlayPentagramSound(ad_targ);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_AD_KdSave(ad_targ, ad_inflictor);
	qc::VR_AD_KdSave(ad_targ, ad_inflictor);
	// ad_targ.health = ad_targ.health - ad_take;
	QSETF(ad_targ, fld::health, 472562, E(ad_targ)->health - ad_take);
	// VR_AD_Splash(ad_checkarmor == ad_DAMSPLASH);
	qc::VR_AD_Splash(float(ad_checkarmor == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// VR_AD_Hit(ad_targ, ad_inflictor, ad_attacker, ad_take);
	qc::VR_AD_Hit(ad_targ, ad_inflictor, ad_attacker, ad_take);
	// VR_AD_Splash(0);
	qc::VR_AD_Splash(0.0f);
	// if (ad_targ.ad_turrethealth > 0) {
	if (E(ad_targ)->ad_turrethealth > 0.0f)
	{
		// if (ad_targ.ad_bossflag > 0) {
		if (E(ad_targ)->ad_bossflag > 0.0f)
		{
			// dprint("\b[MONSTER]\b Cannot add HP triggers to bosses!\n");
			QBUILTIN(qb::dprint, QSTR(67608, "......... Cannot add HP triggers to bosses!\n"));
			// ad_targ.ad_turrethealth = ad_targ.ad_turrethealth2 = 0;
			QSETF(ad_targ, fld::ad_turrethealth2, 472581, 0.0f);
			QSETF(ad_targ, fld::ad_turrethealth, 472583, 0.0f);
			// ad_targ.ad_turrettarget = ad_targ.ad_turrettarget2 = "";
			QSETI(ad_targ, fld::ad_turrettarget2, 472585, QSTR(53425, ""));
			QSETI(ad_targ, fld::ad_turrettarget, 472587, QSTR(53425, ""));
			// else if (ad_targ.flags & ad_FL_MONSTER) {
		}
		else if ((float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (ad_targ.health < (ad_targ.max_health * ad_targ.ad_turrethealth)) {
			if (E(ad_targ)->health < (E(ad_targ)->max_health * E(ad_targ)->ad_turrethealth))
			{
				// dprint("Target ("); dprint(ad_targ.classname);
				QBUILTIN(qb::dprint, QSTR(67609, "Target ("));
				QBUILTIN(qb::dprint, QF(E(ad_targ)->classname));
				// dprint(") HP ("); dprint(ftos(ad_targ.health));
				QBUILTIN(qb::dprint, QSTR(67610, ") HP ("));
				QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_targ)->health));
				// dprint(") % ("); dprint(ftos(ad_targ.ad_turrethealth));
				QBUILTIN(qb::dprint, QSTR(67611, ") % ("));
				QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_targ)->ad_turrethealth));
				// dprint(") Trig ("); dprint(ad_targ.ad_turrettarget);
				QBUILTIN(qb::dprint, QSTR(67612, ") Trig ("));
				QBUILTIN(qb::dprint, QF(E(ad_targ)->ad_turrettarget));
				// dprint(")\n");
				QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
				// if (ad_targ.ad_turrettarget != "") ad_trigger_strs(ad_targ.ad_turrettarget, ad_attacker);
				if (QI(QCPP_SNE(E(ad_targ)->ad_turrettarget, QSTR(53425, ""))))
				{
					qc::ad_trigger_strs(QI(QF(E(ad_targ)->ad_turrettarget)), ad_attacker);
				}
				// if (ad_targ.ad_movespeed < 0) ad_targ.ad_movespeed = 1;
				if (E(ad_targ)->ad_movespeed < 0.0f)
				{
					QSETF(ad_targ, fld::ad_movespeed, 472631, 1.0f);
				}
				// if (ad_targ.ad_turrethealth2 > 0) {
				if (E(ad_targ)->ad_turrethealth2 > 0.0f)
				{
					// if (ad_targ.ad_turrethealth2 >= ad_targ.ad_turrethealth) {
					if (E(ad_targ)->ad_turrethealth2 >= E(ad_targ)->ad_turrethealth)
					{
						// dprint("\b[MONSTER]\b Second HP % trigger high than first!\n");
						QBUILTIN(qb::dprint, QSTR(67613, "......... Second HP % trigger high than first!\n"));
						// ad_targ.ad_turrethealth = ad_targ.ad_turrethealth2 = 0;
						QSETF(ad_targ, fld::ad_turrethealth2, 472642, 0.0f);
						QSETF(ad_targ, fld::ad_turrethealth, 472644, 0.0f);
						// ad_targ.ad_turrettarget = ad_targ.ad_turrettarget2 = "";
						QSETI(ad_targ, fld::ad_turrettarget2, 472646, QSTR(53425, ""));
						QSETI(ad_targ, fld::ad_turrettarget, 472648, QSTR(53425, ""));
						// else {
						// ad_targ.ad_turrethealth = ad_targ.ad_turrethealth2;
					}
					else
					{
						QSETF(ad_targ, fld::ad_turrethealth, 472652, E(ad_targ)->ad_turrethealth2);
						// ad_targ.ad_turrettarget = ad_targ.ad_turrettarget2;
						QSETI(ad_targ, fld::ad_turrettarget, 472655, E(ad_targ)->ad_turrettarget2);
						// ad_targ.ad_turrethealth2 = 0; // Reset
						QSETF(ad_targ, fld::ad_turrethealth2, 472657, 0.0f);
						// else {
						// ad_targ.ad_turrethealth = 0;
					}
				}
				else
				{
					QSETF(ad_targ, fld::ad_turrethealth, 472660, 0.0f);
					// ad_targ.ad_turrettarget = "";
					QSETI(ad_targ, fld::ad_turrettarget, 472662, QSTR(53425, ""));
					// if (ad_inflictor.ad_classgroup == ad_CG_PROJSHELLS) {
				}
			}
		}
	}
	if (E(ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_PENT)
	{
		// if (ad_targ.ad_dmgtimeframe <= time) {
		if (E(ad_targ)->ad_dmgtimeframe <= G->time)
		{
			// ad_targ.ad_dmgtimeframe = time + 0.1;
			QSETF(ad_targ, fld::ad_dmgtimeframe, 472671, G->time + 0.100000001f);
			// ad_targ.ad_dmgcombined = 0;
			QSETF(ad_targ, fld::ad_dmgcombined, 472673, 0.0f);
		}
		// ad_targ.ad_dmgcombined = ad_targ.ad_dmgcombined + ad_take;
		QSETF(ad_targ, fld::ad_dmgcombined, 472677, E(ad_targ)->ad_dmgcombined + ad_take);
	}
	// if (ad_targ.ad_classgroup == ad_CG_ZOMBIE) {
	if (E(ad_targ)->ad_classgroup == G->ad_CG_ZOMBIE)
	{
		// self.ad_pain_finished = 0;
		QSETF(G->self, fld::ad_pain_finished, 472682, 0.0f);
		// if (ad_inflictor.ad_classgroup == ad_CG_PROJSHELLS && ad_inflictor.weapon) {
		if ((E(ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_PENT) && E(ad_inflictor)->weapon)
		{
			// if (ad_targ.ad_dmgcombined > ad_targ.max_health) {
			if (E(ad_targ)->ad_dmgcombined > E(ad_targ)->max_health)
			{
				// ad_targ.health = ad_targ.ad_gibhealth;
				QSETF(ad_targ, fld::health, 472694, E(ad_targ)->ad_gibhealth);
			}
			// if (ad_targ.health < 1) {
		}
	}
	if (E(ad_targ)->health < 1.0f)
	{
		// ad_Killed (ad_targ, ad_attacker);
		qc::ad_Killed(ad_targ, ad_attacker);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_oldself = self;
	ad_oldself = G->self;
	// self = ad_targ;
	G->self = ad_targ;
	// if ( (self.flags & ad_FL_MONSTER) && ad_attacker != world) {
	t0 = (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
	t1 = ad_attacker != G->world;
	if (t0 && t1)
	{
		// if (self != ad_attacker && ad_attacker != ad_SUB_entEnemyTarget()) {
		t0 = G->self != ad_attacker;
		if (QI(t0))
		{
			t1 = ad_attacker != qc::ad_SUB_entEnemyTarget();
		}
		if (t0 && t1)
		{
			// if ( self.ad_noinfighting == ad_TRUE && ad_attacker.flags & ad_FL_MONSTER
			t0 = E(G->self)->ad_noinfighting == G->TRUE_;
			if (QI(t0))
			{
				t1 = (float)((int)E(ad_attacker)->flags & (int)G->FL_MONSTER_);
			}
			t0 = t0 && t1;
			// || ad_attacker.ad_noinfighting == ad_TRUE) {
			if (!QI(t0))
			{
				t1 = E(ad_attacker)->ad_noinfighting == G->TRUE_;
			}
			if (t0 || t1)
			{
				// else {
				// if (self.ad_switchattacker.health < 1) self.ad_switchtimer = 0;
			}
			else
			{
				if (E(E(G->self)->ad_switchattacker)->health < 1.0f)
				{
					QSETF(G->self, fld::ad_switchtimer, 472733, 0.0f);
				}
				// if ( self.ad_classgroup != ad_attacker.ad_classgroup && self.ad_switchtimer < time) {
				t1 = E(ad_attacker)->ad_classgroup;
				t0 = E(G->self)->ad_classgroup != t1;
				if (QI(t0))
				{
					t1 = E(G->self)->ad_switchtimer < G->time;
				}
				if (t0 && t1)
				{
					// if (self.ad_switchattacker != ad_attacker) self.ad_switchtimer = time + self.ad_switchoverride;
					if (E(G->self)->ad_switchattacker != ad_attacker)
					{
						t1 = QF(QCPP_ADDRESS(G->self, fld::ad_switchtimer, 472748));
						QCPP_STOREP(QI(t1), QI(G->time + E(G->self)->ad_switchoverride));
						// else self.ad_switchtimer = time + ( (self.ad_switchoverride + random()) * 0.5);
					}
					else
					{
						t0 = E(G->self)->ad_switchoverride;
						t0 = t0 + qbi::random();
						t1 = QF(QCPP_ADDRESS(G->self, fld::ad_switchtimer, 472756));
						QCPP_STOREP(QI(t1), QI(G->time + (t0 * 0.5f)));
						// self.ad_switchattacker = ad_attacker;
					}
					QSETI(G->self, fld::ad_switchattacker, 472758, ad_attacker);
					// if (ad_SUB_flagsEnemyTarget(ad_FL_CLIENT)) self.ad_oldenemy = ad_SUB_entEnemyTarget();
					t0 = qc::ad_SUB_flagsEnemyTarget(G->FL_CLIENT_) != 0.0f;
					if (QI(t0))
					{
						I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
						QSETI(G->self, fld::ad_oldenemy, 472765, I(OFS_RETURN));
					}
					// if (self.enemy.ad_classtype == ad_CT_ENEMYTARGET) ad_SUB_switchEnemyTarget();
					if (E(E(G->self)->enemy)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
					{
						qc::ad_SUB_switchEnemyTarget();
					}
					// self.enemy = ad_attacker;  // attack the attacker!
					QSETI(G->self, fld::enemy, 472772, ad_attacker);
					// ad_FoundTarget ();    // Run+turn towards new enemy
					qc::ad_FoundTarget();
				}
				// self = ad_oldself;
			}
		}
	}
	G->self = ad_oldself;
	// if (VR_AD_PainDown(ad_targ)) return;
	t0 = qc::VR_AD_PainDown(ad_targ) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_classtype != ad_CT_TARGETDUMMY) {
	if (E(ad_targ)->ad_classtype != G->VR_SLT_GIVEUP_)
	{
		// if (ad_targ.ad_resist_shells > 0 && ad_inflictor.ad_classgroup == ad_CG_PROJSHELLS) return;
		t0 = E(ad_targ)->ad_resist_shells > 0.0f;
		if (QI(t0))
		{
			t1 = E(ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_PENT;
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.ad_resist_nails > 0 && ad_inflictor.ad_classgroup == ad_CG_PROJNAILS) return;
		t0 = E(ad_targ)->ad_resist_nails > 0.0f;
		if (QI(t0))
		{
			t1 = E(ad_inflictor)->ad_classgroup == G->ad_CG_PROJNAILS;
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.ad_resist_rockets > 0 && ad_inflictor.ad_classgroup == ad_CG_PROJROCKETS) return;
		t0 = E(ad_targ)->ad_resist_rockets > 0.0f;
		if (QI(t0))
		{
			t1 = E(ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_SRING;
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.ad_resist_rockets > 0 && ad_inflictor.ad_classgroup == ad_CG_PROJGRENADES) return;
		t0 = E(ad_targ)->ad_resist_rockets > 0.0f;
		if (QI(t0))
		{
			t1 = E(ad_inflictor)->ad_classgroup == G->ad_CG_PROJGRENADES;
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.ad_resist_cells > 0 && ad_inflictor.ad_classgroup == ad_CG_PROJCELLS) return;
		t0 = E(ad_targ)->ad_resist_cells > 0.0f;
		if (QI(t0))
		{
			t1 = E(ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_QUAD;
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// ad_oldself = self;
	}
	ad_oldself = G->self;
	// self = ad_targ;
	G->self = ad_targ;
	// if (self.ad_th_pain && self.ad_pain_finished < time) {
	t0 = QF(E(G->self)->ad_th_pain);
	if (QI(t0))
	{
		t1 = E(G->self)->ad_pain_finished < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_pain_finstate = self.ad_pain_finished;
		t1 = QF(QCPP_ADDRESS(G->self, fld::ad_pain_finstate, 472833));
		QCPP_STOREP(QI(t1), QI(E(G->self)->ad_pain_finished));
		// if (ad_inflictor.ad_classgroup == ad_CG_PROJSHELLS && ad_targ.ad_classgroup != ad_CG_ZOMBIE) {
		if (E(ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_PENT && E(ad_targ)->ad_classgroup != G->ad_CG_ZOMBIE)
		{
			// if (self.ad_pain_flinch > 40) ad_flinch = 40;
			if (E(G->self)->ad_pain_flinch > 40.0f)
			{
				ad_flinch = 40.0f;
				// else ad_flinch = self.ad_pain_flinch + 1;
			}
			else
			{
				ad_flinch = E(G->self)->ad_pain_flinch + 1.0f;
				// if (self.ad_dmgcombined < ad_flinch) {self = ad_oldself; return;}
			}
			if (E(G->self)->ad_dmgcombined < ad_flinch)
			{
				G->self = ad_oldself;
				QCPP_LEAVE(); return;
			}
			// self.ad_pain_finished = time + self.ad_pain_timeout;
		}
		QSETF(G->self, fld::ad_pain_finished, 472856, G->time + E(G->self)->ad_pain_timeout);
		// if (self.ad_pain_ignore && ad_attacker.flags & ad_FL_MONSTER)
		t0 = E(G->self)->ad_pain_ignore;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(ad_attacker)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			// self.ad_pain_finished = self.ad_pain_finished + 1 + random();
			t0 = E(G->self)->ad_pain_finished + 1.0f;
			t0 = t0 + qbi::random();
			QSETF(G->self, fld::ad_pain_finished, 472869, t0);
			// else {
			// if (ad_inflictor.ad_classgroup == ad_CG_PROJSHELLS && ad_take < self.ad_dmgcombined)
		}
		else
		{
			t0 = E(ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_PENT;
			if (QI(t0))
			{
				t1 = ad_take < E(G->self)->ad_dmgcombined;
			}
			if (t0 && t1)
			{
				// self.ad_th_pain (ad_inflictor, ad_attacker, self.ad_dmgcombined);
				QCALLD(E(G->self)->ad_th_pain, ad_inflictor, ad_attacker, E(G->self)->ad_dmgcombined);
				// else self.ad_th_pain (ad_inflictor, ad_attacker, ad_take);
			}
			else
			{
				QCALLD(E(G->self)->ad_th_pain, ad_inflictor, ad_attacker, ad_take);
				// if (ad_skill == ad_SKILL_NIGHTMARE && ad_targ.ad_classgroup != ad_CG_ZOMBIE) self.ad_pain_finished = time + 5;
			}
			t0 = G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			if (QI(t0))
			{
				t1 = E(ad_targ)->ad_classgroup != G->ad_CG_ZOMBIE;
			}
			if (t0 && t1)
			{
				t1 = QF(QCPP_ADDRESS(G->self, fld::ad_pain_finished, 472897));
				QCPP_STOREP(QI(t1), QI(G->time + 5.0f));
			}
			// if (self.watertype == ad_CONTENT_SLIME || self.watertype == ad_CONTENT_LAVA)
			if (E(G->self)->watertype == G->CONTENT_SLIME_ || E(G->self)->watertype == G->CONTENT_LAVA_)
			{
				// self.ad_pain_finished = time + 0.3;
				QSETF(G->self, fld::ad_pain_finished, 472907, G->time + 0.300000012f);
			}
			// self = ad_oldself;
		}
	}
	G->self = ad_oldself;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_combat.qc:494
void ad_T_RadiusDamage (int ad_inflictor, int ad_attacker, float ad_damage, int ad_ignore, float ad_checkclass)
{
	QCPP_ENTERF(10205, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_points, t0;
	int ad_head;
	glm::vec3 ad_org, ad_imporg;
	// if (ad_attacker.ad_noradiusdmg) return;
	if (E(ad_attacker)->ad_noradiusdmg != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_attacker.ad_classtype == ad_CT_WORLD) return;
	if (E(ad_attacker)->ad_classtype == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_attacker.ad_classtype == ad_CT_ENEMYTARGET) return;
	if (E(ad_attacker)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_inflictor.ad_bsporigin) ad_imporg = ad_bmodel_origin(ad_inflictor);
	if (E(ad_inflictor)->ad_bsporigin != 0.0f)
	{
		ad_imporg = qc::ad_bmodel_origin(ad_inflictor);
		// else ad_imporg = ad_inflictor.origin;
	}
	else
	{
		ad_imporg = E(ad_inflictor)->origin;
		// physicsblast(ad_imporg, VR_ADGun_BlastPush(ad_inflictor, ad_damage)); // QVR: the props and ragdolls round it thrown (Box3D; a plasma blast harder)
	}
	F(OFS_RETURN) = qc::VR_ADGun_BlastPush(ad_inflictor, ad_damage);
	QBUILTIN(qb::physicsblast, ad_imporg, F(OFS_RETURN));
	// ad_head = findradius(ad_imporg, ad_damage+40);
	ad_head = QBUILTINI(qb::findradius, ad_imporg, ad_damage + 40.0f);
	// while (ad_head) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_head) break;
		// if (ad_head != ad_ignore) {
		if (ad_head != ad_ignore)
		{
			// if (ad_checkclass == ad_IGNORECLASS && ad_head.ad_classtype == ad_ignore.ad_classtype) { }
			t0 = ad_checkclass == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
			if (QI(t0))
			{
				t1 = E(ad_head)->ad_classtype == E(ad_ignore)->ad_classtype;
			}
			if (t0 && t1)
			{
				// else {
				// if (ad_ai_immunebreakable(ad_attacker, ad_head)) {
			}
			else
			{
				t0 = qc::ad_ai_immunebreakable(ad_attacker, ad_head) != 0.0f;
				if (QI(t0))
				{
					// else if (ad_ai_foundbreakable(ad_attacker, ad_head,ad_TRUE) && ad_head.ad_brktrigmissile !=0) {
				}
				else
				{
					t0 = qc::ad_ai_foundbreakable(ad_attacker, ad_head, G->TRUE_);
					t1 = t0 != 0.0f;
					if (QI(t1))
					{
						t1 = E(ad_head)->ad_brktrigmissile != 0.0f;
					}
					if (t0 && t1)
					{
						// ad_trigger_ent(ad_head, ad_attacker);
						qc::ad_trigger_ent(ad_head, ad_attacker);
						// else {
						// if (ad_head.takedamage > 0 && ad_head.ad_noradiusdmg == 0) {
					}
					else
					{
						t0 = E(ad_head)->takedamage > 0.0f;
						if (QI(t0))
						{
							t1 = E(ad_head)->ad_noradiusdmg == 0.0f;
						}
						if (t0 && t1)
						{
							// ad_org = ad_head.origin + (ad_head.mins + ad_head.maxs)*0.5;
							ad_org = E(ad_head)->origin + ((E(ad_head)->mins + E(ad_head)->maxs) * 0.5f);
							// ad_points = 0.5*vlen (ad_imporg - ad_org);
							ad_points = 0.5f * qbi::vlen(ad_imporg - ad_org);
							// if (ad_points < 0) ad_points = 0;
							if (ad_points < 0.0f)
							{
								ad_points = 0.0f;
							}
							// ad_points = ad_damage - ad_points;
							ad_points = ad_damage - ad_points;
							// if (ad_head == ad_attacker) ad_points = ad_points * 0.5;
							if (ad_head == ad_attacker)
							{
								ad_points = ad_points * 0.5f;
							}
							// if (ad_points > 0 && ad_head.health > 0) {
							t0 = ad_points > 0.0f;
							if (QI(t0))
							{
								t1 = E(ad_head)->health > 0.0f;
							}
							if (t0 && t1)
							{
								// if (ad_CanDamage (ad_head, ad_inflictor)) {
								t0 = qc::ad_CanDamage(ad_head, ad_inflictor) != 0.0f;
								if (QI(t0))
								{
									// if (ad_inflictor.ad_classgroup == ad_CG_PROJCELLS) {
									if (E(ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_QUAD)
									{
										// if (ad_head.ad_resist_cells != 0)
										if (E(ad_head)->ad_resist_cells != 0.0f)
										{
											// ad_points = ad_Resist_Damage(ad_head, ad_IT_CELLS, ad_points);
											ad_points = qc::ad_Resist_Damage(ad_head, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, ad_points);
										}
										// else {
										// if (ad_head.ad_resist_rockets != 0)
									}
									else if (E(ad_head)->ad_resist_rockets != 0.0f)
									{
										// ad_points = ad_Resist_Damage(ad_head, ad_IT_ROCKETS, ad_points);
										ad_points = qc::ad_Resist_Damage(ad_head, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_, ad_points);
									}
									// if (ad_head.ad_classgroup == ad_CG_ZOMBIE && ad_points > (ad_head.health*0.25))
									t0 = E(ad_head)->ad_classgroup == G->ad_CG_ZOMBIE;
									if (QI(t0))
									{
										t1 = ad_points > (E(ad_head)->health * 0.25f);
									}
									if (t0 && t1)
									{
										// ad_points = ad_DAMAGE_ZOMBIECLASS;
										ad_points = G->TOOCLOSE_CHARMER_DISTANCE_;
									}
									// if (ad_points > 0) ad_T_Damage (ad_head, ad_inflictor, ad_attacker, ad_points, ad_DAMSPLASH);
									if (ad_points > 0.0f)
									{
										qc::ad_T_Damage(ad_head, ad_inflictor, ad_attacker, ad_points, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
									}
									// if (ad_attacker.ad_poisonous) ad_PoisonDeBuff(ad_head);
									if (E(ad_attacker)->ad_poisonous != 0.0f)
									{
										qc::ad_PoisonDeBuff(ad_head);
									}
									// ad_head = ad_head.chain;
								}
							}
						}
					}
				}
			}
		}
		ad_head = E(ad_head)->chain;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_CanDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_CanDamage (I(OFS_PARM0), I(OFS_PARM1));
}
void ad_Killed ()
{
	float *const qg = qcvm->globals;
	qc::ad_Killed (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_T_Damage ()
{
	float *const qg = qcvm->globals;
	qc::ad_T_Damage (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void ad_T_RadiusDamage ()
{
	float *const qg = qcvm->globals;
	qc::ad_T_RadiusDamage (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
} // namespace qct
