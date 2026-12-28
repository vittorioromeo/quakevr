// ad_mon_dlord.cpp -- the game code of QuakeC's ad/ad_mon_dlord.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dlord.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dlord.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_dlord_shieldon = 14473;
constexpr int ad_dlord_shieldoff = 14474;
constexpr int ad_dlord_stand1 = 14475;
constexpr int ad_dlord_stand2 = 14476;
constexpr int ad_dlord_stand3 = 14477;
constexpr int ad_dlord_stand4 = 14478;
constexpr int ad_dlord_stand5 = 14479;
constexpr int ad_dlord_stand6 = 14480;
constexpr int ad_dlord_stand7 = 14481;
constexpr int ad_dlord_stand8 = 14482;
constexpr int ad_dlord_stand9 = 14483;
constexpr int ad_dlord_walk1 = 14484;
constexpr int ad_dlord_walk2 = 14485;
constexpr int ad_dlord_walk3 = 14486;
constexpr int ad_dlord_walk4 = 14487;
constexpr int ad_dlord_walk5 = 14488;
constexpr int ad_dlord_walk6 = 14489;
constexpr int ad_dlord_walk7 = 14490;
constexpr int ad_dlord_walk8 = 14491;
constexpr int ad_dlord_walk9 = 14492;
constexpr int ad_dlord_walk10 = 14493;
constexpr int ad_dlord_walk11 = 14494;
constexpr int ad_dlord_walk12 = 14495;
constexpr int ad_dlord_walk13 = 14496;
constexpr int ad_dlord_walk14 = 14497;
constexpr int ad_dlord_walk15 = 14498;
constexpr int ad_dlord_walk16 = 14499;
constexpr int ad_dlord_walk17 = 14500;
constexpr int ad_dlord_walk18 = 14501;
constexpr int ad_dlord_walk19 = 14502;
constexpr int ad_dlord_walk20 = 14503;
constexpr int ad_dlord_run = 14504;
constexpr int ad_dlord_slow1 = 14505;
constexpr int ad_dlord_slow2 = 14506;
constexpr int ad_dlord_slow3 = 14507;
constexpr int ad_dlord_slow4 = 14508;
constexpr int ad_dlord_slow5 = 14509;
constexpr int ad_dlord_slow6 = 14510;
constexpr int ad_dlord_slow7 = 14511;
constexpr int ad_dlord_slow8 = 14512;
constexpr int ad_dlord_slow9 = 14513;
constexpr int ad_dlord_slow10 = 14514;
constexpr int ad_dlord_slow11 = 14515;
constexpr int ad_dlord_slow12 = 14516;
constexpr int ad_dlord_slow13 = 14517;
constexpr int ad_dlord_slow14 = 14518;
constexpr int ad_dlord_slow15 = 14519;
constexpr int ad_dlord_slow16 = 14520;
constexpr int ad_dlord_slow17 = 14521;
constexpr int ad_dlord_slow18 = 14522;
constexpr int ad_dlord_slow19 = 14523;
constexpr int ad_dlord_slow20 = 14524;
constexpr int ad_dlord_fast1 = 14525;
constexpr int ad_dlord_fast2 = 14526;
constexpr int ad_dlord_fast3 = 14527;
constexpr int ad_dlord_fast4 = 14528;
constexpr int ad_dlord_fast5 = 14529;
constexpr int ad_dlord_fast6 = 14530;
constexpr int ad_dlord_fast7 = 14531;
constexpr int ad_dlord_fast8 = 14532;
constexpr int ad_dlord_lightning = 14533;
constexpr int ad_dlord_magica1 = 14534;
constexpr int ad_dlord_magica2 = 14535;
constexpr int ad_dlord_magica3 = 14536;
constexpr int ad_dlord_magica4 = 14537;
constexpr int ad_dlord_magica5 = 14538;
constexpr int ad_dlord_magica6 = 14539;
constexpr int ad_dlord_magica7 = 14540;
constexpr int ad_dlord_magica8 = 14541;
constexpr int ad_dlord_magica9 = 14542;
constexpr int ad_dlord_magica10 = 14543;
constexpr int ad_dlord_magica11 = 14544;
constexpr int ad_dlord_magica12 = 14545;
constexpr int ad_dlord_magica13 = 14546;
constexpr int ad_dlord_magica14 = 14547;
constexpr int ad_dlord_spike_think = 14548;
constexpr int ad_dlord_attackb = 14549;
constexpr int ad_dlord_magicb1 = 14550;
constexpr int ad_dlord_magicb2 = 14551;
constexpr int ad_dlord_magicb3 = 14552;
constexpr int ad_dlord_magicb4 = 14553;
constexpr int ad_dlord_magicb5 = 14554;
constexpr int ad_dlord_magicb6 = 14555;
constexpr int ad_dlord_magicb7 = 14556;
constexpr int ad_dlord_magicb8 = 14557;
constexpr int ad_dlord_magicb9 = 14558;
constexpr int ad_dlord_magicb10 = 14559;
constexpr int ad_dlord_magicb11 = 14560;
constexpr int ad_dlord_magicb12 = 14561;
constexpr int ad_dlord_magicb13 = 14562;
constexpr int ad_dlord_pain1 = 14563;
constexpr int ad_dlord_pain2 = 14564;
constexpr int ad_dlord_pain3 = 14565;
constexpr int ad_dlord_pain4 = 14566;
constexpr int ad_dlord_pain5 = 14567;
constexpr int ad_dlord_pain = 14568;
constexpr int ad_dlord_die1 = 14569;
constexpr int ad_dlord_die2 = 14570;
constexpr int ad_dlord_die3 = 14571;
constexpr int ad_dlord_die4 = 14572;
constexpr int ad_dlord_die5 = 14573;
constexpr int ad_dlord_die6 = 14574;
constexpr int ad_dlord_die7 = 14575;
constexpr int ad_dlord_die8 = 14576;
constexpr int ad_dlord_die9 = 14577;
constexpr int ad_dlord_die10 = 14578;
constexpr int ad_dlord_die11 = 14579;
constexpr int ad_dlord_die12 = 14580;
constexpr int ad_dlord_dieb1 = 14581;
constexpr int ad_dlord_dieb2 = 14582;
constexpr int ad_dlord_dieb3 = 14583;
constexpr int ad_dlord_dieb4 = 14584;
constexpr int ad_dlord_dieb5 = 14585;
constexpr int ad_dlord_dieb6 = 14586;
constexpr int ad_dlord_dieb7 = 14587;
constexpr int ad_dlord_dieb8 = 14588;
constexpr int ad_dlord_dieb9 = 14589;
constexpr int ad_dlord_die = 14590;
constexpr int ad_dlord_sword_sound = 14591;
constexpr int ad_monster_death_lord = 14592;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dlord_death_wav {68982}; // "dlord/death.wav"
constexpr game::StrImm dlord_idle_wav {68979}; // "dlord/idle.wav"
constexpr game::StrImm dlord_pain_wav {68981}; // "dlord/pain.wav"
constexpr game::StrImm dlord_sight_wav {68980}; // "dlord/sight.wav"
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dlord_mdl {68978}; // "progs/h_dlord.mdl"
constexpr game::StrImm progs_mon_dlord_mdl {68977}; // "progs/mon_dlord.mdl"
constexpr game::StrImm progs_w_hknightsword_mdl {68718}; // "progs/w_hknightsword.mdl"
constexpr game::StrImm was_executed_by_a_death_lord {68983}; // " was executed by a Death Lord\n"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_dlord.qc:84
void ad_dlord_shieldon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_shieldon);
	// self.effects = ad_EF_BRIGHTFIELD; // Glowing yellow particle effect
	self.set (&qfields::effects, G->TRUE_);
	// self.takedamage = ad_DAMAGE_YES; // Grenades bounce off
	self.set (&qfields::takedamage, G->TRUE_);
	// self.ad_bouncegrenade = ad_TRUE;  // Warning to other monsters
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// self.ad_resist_shells = self.ad_resist_nails = 0.5;
	self.set (&qfields::ad_resist_nails, 0.5f);
	self.set (&qfields::ad_resist_shells, 0.5f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0.5;
	self.set (&qfields::ad_resist_cells, 0.5f);
	self.set (&qfields::ad_resist_rockets, 0.5f);
	// };
}

// ad/ad_mon_dlord.qc:97
void ad_dlord_shieldoff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_shieldoff);
	// self.effects = ad_FALSE;   // No engine particle effects active
	self.set (&qfields::effects, 0.0f);
	// self.takedamage = ad_DAMAGE_AIM; // Grenades make contact
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_bouncegrenade = ad_FALSE;  // Reset to default
	self.set (&qfields::ad_bouncegrenade, 0.0f);
	// self.ad_reflectlightning = ad_FALSE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, 0.0f);
	// self.ad_reflectplasma = ad_FALSE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, 0.0f);
	// self.ad_reflectnails = ad_FALSE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// };
}

// ad/ad_mon_dlord.qc:149
void ad_dlord_run (float ad_movespd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_run);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// if (self.ad_walkframe == 1) ad_dlord_shieldon();
	if (E (G->self)->ad_walkframe == 1.0f)
	{
		qc::ad_dlord_shieldon (game::self ());
	}
	// if (self.enemy) {
	if (E (G->self)->enemy)
	{
		// if (self.ad_walkframe > 0 && self.ad_attack_timer < time) {
		t0 = E (G->self)->ad_walkframe > 0.0f;
		if (QI (t0))
		{
			t1 = E (G->self)->ad_attack_timer < G->time;
		}
		if (t0 && t1)
		{
			// self.ad_attack_timer = time + 1 + random();
			t0 = G->time + 1.0f;
			t0 = t0 + qbi::random ();
			game::self ().set (&qfields::ad_attack_timer, t0);
			// ad_enemy_vis = ad_visible(self.enemy);
			G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
			// if (!ad_enemy_vis) self.think = ad_dlord_fast1;
			if (!QI (G->ad_enemy_vis))
			{
				game::self ().set (&qfields::think, G->ad_dlord_fast1);
				// else self.think = ad_dlord_slow1;
			}
			else
			{
				game::self ().set (&qfields::think, G->ad_dlord_slow1);
				// ad_ai_run(ad_movespd);
			}
		}
	}
	qc::ad_ai_run (ad_movespd);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// };
}

// ad/ad_mon_dlord.qc:213
void ad_dlord_lightning (float ad_zoffset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_lightning);
	float t4;
	glm::vec3 ad_org, ad_dir, ad_sword_offset, v0;
	// if (self.health < 1) return; // Alive?
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!self.enemy) return;  // Something to fight?
	if (!E (G->self)->enemy)
	{
		return;
	}
	// ad_ai_damagebreakable(30);   // Damage any breakables
	qc::ad_ai_damagebreakable (30.0f);
	// ad_ai_face();
	qc::ad_ai_face (game::self ());
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// ad_sword_offset = self.ad_attack_offset; ad_sword_offset_z = ad_zoffset;
	ad_sword_offset = E (G->self)->ad_attack_offset;
	ad_sword_offset.z = ad_zoffset;
	// ad_org = self.origin + ad_attack_vector(ad_sword_offset);
	v0 = E (G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_sword_offset);
	// ad_dir = self.enemy.origin + '0 0 16' - ad_org;
	ad_dir = (E (E (G->self)->enemy)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) - ad_org;
	// ad_dir = normalize (ad_dir);
	ad_dir = qbi::normalize (ad_dir);
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->cVR_OffHand);
	game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
	// traceline (ad_org, self.origin + ad_dir*self.ad_enemydist, ad_TRUE, self);
	bi::traceline (ad_org, E (G->self)->origin + (ad_dir * E (G->self)->ad_enemydist), G->TRUE_, G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING1);
	qc::WriteByte (to::everyoneLossy (), G->AID_LAVA_NAILS_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
	// if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE)) {
	t4 = qc::ad_ai_foundbreakable (G->self, G->trace_ent, G->cVR_OffHand) != 0.0f;
	if (QI (t4))
	{
		// ad_T_Damage (trace_ent, self, self, 80, ad_DAMARMOR);
		qc::ad_T_Damage (G->trace_ent, G->self, G->self, 80.0f, G->TRUE_);
		// };
		return;
	}
	// else ad_LightningDamage (ad_org, trace_endpos, self, 5);
	qc::ad_LightningDamage (ad_org, G->trace_endpos, G->self, 5.0f);
	// };
}

// ad/ad_mon_dlord.qc:259
static void ad_dlord_magica7_act (Ent)
{
	QCPP_VM ();
	// void() ad_dlord_magica7 =[ $magica7, ad_dlord_magica8 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_dlord_magica7, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->ad_dlord_magica7, G->TRUE_) != 0.0f;
	if (t0)
	{
		return;
	}
	// sound(self, ad_CHAN_AUTO, "weapons/lstart.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->cVR_OffHand, qstr::weapons_lstart_wav, 1.0f, G->TRUE_);
	// ad_dlord_lightning(40);};
	qc::ad_dlord_lightning (40.0f);
}

// ad/ad_mon_dlord.qc:268
static void ad_dlord_magica12_act (Ent)
{
	QCPP_VM ();
	// void() ad_dlord_magica12 =[ $magica12, ad_dlord_magica13 ] {if (ad_skill == ad_SKILL_NIGHTMARE) ad_dlord_lightning(-14);};
	if (G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_dlord_lightning (-14.0f);
	}
}

// ad/ad_mon_dlord.qc:276
void ad_dlord_spike_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_spike_think);
	glm::vec3 v0;
	// if (self.enemy.health < 1) return;
	if (E (self->enemy)->health < 1.0f)
	{
		return;
	}
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// if (self.count < (5+ad_skill)) {
	if (self->count < (5.0f + G->ad_skill))
	{
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.pos1 = (self.enemy.origin - (self.origin + '0 0 -12')) * 0.6;
		v0 = (E (self->enemy)->origin - (self->origin + glm::vec3 (0.0f, 0.0f, -12.0f))) * 0.600000024f;
		self.set (&qfields::pos1, v0);
		// self.pos2 = self.pos1 + self.velocity * 0.4;
		self.set (&qfields::pos2, self->pos1 + (self->velocity * 0.400000006f));
		// self.ad_pos3 = normalize(self.pos2);
		self.set (&qfields::ad_pos3, qbi::normalize (self->pos2));
		// self.velocity = self.ad_pos3 * self.ad_attack_speed;
		v0 = self->ad_pos3 * self->ad_attack_speed;
		self.set (&qfields::velocity, v0);
		// };
		return;
	}
	// self.nextthink = time + ad_LIFE_PROJECTILE;
	self.set (&qfields::nextthink, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.think = ad_SUB_Remove;
	self.set (&qfields::think, G->ad_SUB_Remove);
	// };
}

// ad/ad_mon_dlord.qc:306
void ad_dlord_attackb (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_attackb);
	float t2;
	int t3;
	glm::vec3 ad_org, ad_dir, ad_offang, v0;
	// self.ad_attack_chance = self.ad_attack_chance + 1;
	self.set (&qfields::ad_attack_chance, self->ad_attack_chance + 1.0f);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::hknight_attack1_wav, 1.0f, G->TRUE_);
	// if (random() < 0.4) self.ad_weaponstate = 0;
	t2 = qbi::random () < 0.400000006f;
	if (QI (t2))
	{
		self.set (&qfields::ad_weaponstate, 0.0f);
		// else {
		// if (random() <= 0.7) self.ad_weaponstate = -1;
	}
	else
	{
		t2 = qbi::random () <= 0.699999988f;
		if (QI (t2))
		{
			self.set (&qfields::ad_weaponstate, -1.0f);
			// else self.ad_weaponstate = 1;
		}
		else
		{
			self.set (&qfields::ad_weaponstate, 1.0f);
			// ad_ai_trackenemy();
		}
	}
	qc::ad_ai_trackenemy (self);
	// ad_offang = vectoangles(self.ad_attack_track - self.origin);
	ad_offang = bi::vectoangles (self->ad_attack_track - self->origin);
	// ad_offang_y = ad_offang_y + (self.ad_weaponstate * 6);
	ad_offang.y = ad_offang.y + (self->ad_weaponstate * 6.0f);
	// makevectors (ad_offang);
	bi::makevectors (ad_offang);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = normalize (v_forward);
	ad_dir = qbi::normalize (G->v_forward);
	// ad_dir_z = 0 - ad_dir_z + (random() - 0.5) * 0.2;
	t2 = 0.0f - ad_dir.z;
	t3 = QI (qbi::random () - 0.5f);
	ad_dir.z = t2 + (QF (t3) * 0.200000003f);
	// self.ad_attack_speed = ad_SPEED_DLORDMISSILE + (ad_skill * ad_SPEED_DLORDSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_CG_OGRE + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_DLORD, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_DLORD, self->ad_attack_speed);
	// }
}

// ad/ad_mon_dlord.qc:342
static void ad_dlord_magicb1_act (Ent self)
{
	// void() ad_dlord_magicb1 = [ $magicb1, ad_dlord_magicb2 ] {
	glm::vec3 v0;
	// self.ad_attack_track = self.enemy.origin;
	v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// self.ad_attack_chance = self.ad_attack_timer = 0;
	self.set (&qfields::ad_attack_timer, 0.0f);
	self.set (&qfields::ad_attack_chance, 0.0f);
	// ad_dlord_shieldoff();
	qc::ad_dlord_shieldoff (self);
	// };
}

// ad/ad_mon_dlord.qc:354
static void ad_dlord_magicb9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dlord_magicb9 = [ $magicb9, ad_dlord_magicb10] {
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (VR_AimCone_Wait(ad_dlord_magicb9, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_dlord_magicb9, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.enemy && self.health > 0) {
	t0 = self->enemy.bits ();
	if (QI (t0))
	{
		t1 = self->health > 0.0f;
	}
	if (t0 && t1)
	{
		// ad_dlord_attackb(); // Fire projectile
		qc::ad_dlord_attackb (self);
		// if (self.ad_attack_chance < ad_MONAI_DLORDMAX) {
		if (self->ad_attack_chance < G->IID_LAVA_NAILGUN_)
		{
			// if ( ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE) ) {
			t0 = qc::ad_visxray (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f), G->cVR_OffHand) !=
			     0.0f;
			if (QI (t0))
			{
				// self.ad_attack_timer = time + 0.8;
				self.set (&qfields::ad_attack_timer, G->time + 0.800000012f);
			}
			// if (self.ad_attack_timer > time) self.think = ad_dlord_magicb8;
			if (self->ad_attack_timer > G->time)
			{
				self.set (&qfields::think, G->ad_dlord_magicb8);
			}
			// };
		}
	}
}

// ad/ad_mon_dlord.qc:386
void ad_dlord_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_dlord_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (G->ad_dlord_pain1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.5;
			self.set (&qfields::ad_pain_finished, G->time + 0.5f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_dlord_pain1 ();
			game::playFrame (G->ad_dlord_pain1);
		}
		// };
	}
}

// ad/ad_mon_dlord.qc:432
void ad_dlord_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dlord_die1 (); // Forward - standard
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_dlord_die1);
			// };
			return;
		}
		// else ad_dlord_dieb1 ();    // Backward - standard
		game::playFrame (G->ad_dlord_dieb1);
	}
	// };
}

// ad/ad_mon_dlord.qc:446
void ad_dlord_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dlord_sword_sound);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.25f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.5f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword2a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.75f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1b_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_sword2b_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_dlord.qc:458
void ad_monster_death_lord ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_lord);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dlord.mdl";   // hknight.mdl (quoth)
	self.set (&qfields::mdl, qstr::progs_mon_dlord_mdl);
	// self.ad_gib1mdl = "progs/h_dlord.mdl";   // h_dlord.mdl (quoth)
	self.set (&qfields::ad_gib1mdl, qstr::progs_h_dlord_mdl);
	// self.ad_gib2mdl = "progs/w_hknightsword.mdl"; // Unique sword
	self.set (&qfields::ad_gib2mdl, qstr::progs_w_hknightsword_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_l.mdl"; // left foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib4mdl = "progs/gib_knfoot_r.mdl"; // right foot
	self.set (&qfields::ad_gib4mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_DLORD1);   // Copy of proj_serg.mdl
	bi::precache_model (Str (G->ad_MODEL_PROJ_DLORD1));
	// precache_model (self.ad_gib1mdl);    // Head gib (skin probs)
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);    // Old HK Sword
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);    // HK foot
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// self.ad_gib2sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib2sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib4mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib4mdl, G->ad_string_null);
	}
	// self.ad_idle_sound = "dlord/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::dlord_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound ("hknight/hit.wav");
	bi::precache_sound (qstr::hknight_hit_wav);
	// self.ad_sight_sound = "dlord/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::dlord_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = "dlord/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::dlord_pain_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_death_sound = "dlord/death.wav";
	self.set (&qfields::ad_death_sound, qstr::dlord_death_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 400;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 400.0f);
	}
	// self.ad_gibhealth = -50;     // Not easy to gib
	self.set (&qfields::ad_gibhealth, -50.0f);
	// self.ad_gibbed = ad_FALSE;     // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 60;     // Medium pain threshold
	self.set (&qfields::ad_pain_flinch, 60.0f);
	// self.ad_pain_timeout = 2;     // High pain threshold
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_pain_longanim = ad_TRUE;    // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEHEAVY;   // Heavy Hell Knight
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_offset = '20 0 24';   // End of sword
	self.set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 0.0f, 24.0f));
	// self.ad_exactskin = 1;      // Rotting Lord skin
	self.set (&qfields::ad_exactskin, 1.0f);
	// self.ad_poisonous = ad_FALSE;     // No support for this
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was executed by a Death Lord\n";
	self.set (&qfields::ad_deathstring, qstr::was_executed_by_a_death_lord);
	// ad_dlord_shieldoff();
	qc::ad_dlord_shieldoff (self);
	// self.ad_th_checkattack = ad_DLordCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DLordCheckAttack);
	// self.ad_th_stand = ad_dlord_stand1;  // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_dlord_stand1);
	// self.ad_th_walk = ad_dlord_walk1;   // Walking
	self.set (&qfields::ad_th_walk, G->ad_dlord_walk1);
	// self.ad_th_run = ad_dlord_slow1;   // Running
	self.set (&qfields::ad_th_run, G->ad_dlord_slow1);
	// self.ad_th_melee = ad_dlord_magica1;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_dlord_magica1);
	// self.ad_th_missile = ad_dlord_magicb1; // Spike ball attack
	self.set (&qfields::ad_th_missile, G->ad_dlord_magicb1);
	// self.ad_th_updmissile = ad_dlord_spike_think; // Update flying spikeball
	self.set (&qfields::ad_th_updmissile, G->ad_dlord_spike_think);
	// self.ad_th_pain = ad_dlord_pain;   // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_dlord_pain);
	// self.ad_th_die = ad_dlord_die;   // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_dlord_die);
	// self.ad_classtype = ad_CT_MONDLORD;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDLORD);
	// self.ad_classgroup = ad_CG_DCAPTAIN;  // Classic tincan!
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dlord[] = {
	// ad/ad_mon_dlord.qc:109
	{fnum::ad_dlord_stand1, 0, fnum::ad_dlord_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_dlord_stand2, 1, fnum::ad_dlord_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_dlord_stand3, 2, fnum::ad_dlord_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_dlord_stand4, 3, fnum::ad_dlord_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_dlord_stand5, 4, fnum::ad_dlord_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_dlord_stand6, 5, fnum::ad_dlord_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_dlord_stand7, 6, fnum::ad_dlord_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_dlord_stand8, 7, fnum::ad_dlord_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_dlord_stand9, 8, fnum::ad_dlord_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9

	// ad/ad_mon_dlord.qc:120
	{fnum::ad_dlord_walk1, 9, fnum::ad_dlord_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (2.0f); }}, // $walk1
	{fnum::ad_dlord_walk2, 10, fnum::ad_dlord_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_dlord_walk3, 11, fnum::ad_dlord_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_dlord_walk4, 12, fnum::ad_dlord_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_dlord_walk5, 13, fnum::ad_dlord_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_dlord_walk6, 14, fnum::ad_dlord_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_dlord_walk7, 15, fnum::ad_dlord_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_dlord_walk8, 16, fnum::ad_dlord_walk9, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_dlord_walk9, 17, fnum::ad_dlord_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_dlord_walk10, 18, fnum::ad_dlord_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_dlord_walk11, 19, fnum::ad_dlord_walk12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_dlord_walk12, 20, fnum::ad_dlord_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_dlord_walk13, 21, fnum::ad_dlord_walk14, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk13
	{fnum::ad_dlord_walk14, 22, fnum::ad_dlord_walk15, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk14
	{fnum::ad_dlord_walk15, 23, fnum::ad_dlord_walk16, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk15
	{fnum::ad_dlord_walk16, 24, fnum::ad_dlord_walk17, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk16
	{fnum::ad_dlord_walk17, 25, fnum::ad_dlord_walk18, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk17
	{fnum::ad_dlord_walk18, 26, fnum::ad_dlord_walk19, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk18
	{fnum::ad_dlord_walk19, 27, fnum::ad_dlord_walk20, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk19
	{fnum::ad_dlord_walk20, 28, fnum::ad_dlord_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk20

	// ad/ad_mon_dlord.qc:177
	{fnum::ad_dlord_slow1, 9, fnum::ad_dlord_slow2, [] (Ent self) { self.set (&qfields::ad_walkframe, 0.0f); qc::ad_dlord_run (3.0f); }}, // $walk1
	{fnum::ad_dlord_slow2, 10, fnum::ad_dlord_slow3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_dlord_run (7.5f); }}, // $walk2
	{fnum::ad_dlord_slow3, 11, fnum::ad_dlord_slow4, [] (Ent) { qc::ad_dlord_run (7.5f); }}, // $walk3
	{fnum::ad_dlord_slow4, 12, fnum::ad_dlord_slow5, [] (Ent) { qc::ad_dlord_run (6.0f); }}, // $walk4
	{fnum::ad_dlord_slow5, 13, fnum::ad_dlord_slow6, [] (Ent) { qc::ad_dlord_run (6.0f); }}, // $walk5
	{fnum::ad_dlord_slow6, 14, fnum::ad_dlord_slow7, [] (Ent) { qc::ad_dlord_run (3.0f); }}, // $walk6
	{fnum::ad_dlord_slow7, 15, fnum::ad_dlord_slow8, [] (Ent) { qc::ad_dlord_run (3.0f); }}, // $walk7
	{fnum::ad_dlord_slow8, 16, fnum::ad_dlord_slow9, [] (Ent) { qc::ad_dlord_run (4.5999999f); }}, // $walk8
	{fnum::ad_dlord_slow9, 17, fnum::ad_dlord_slow10, [] (Ent) { qc::ad_dlord_run (4.5f); }}, // $walk9
	{fnum::ad_dlord_slow10, 18, fnum::ad_dlord_slow11, [] (Ent) { qc::ad_dlord_run (6.0f); }}, // $walk10
	{fnum::ad_dlord_slow11, 19, fnum::ad_dlord_slow12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_dlord_run (4.5f); }}, // $walk11
	{fnum::ad_dlord_slow12, 20, fnum::ad_dlord_slow13, [] (Ent) { qc::ad_dlord_run (6.0f); }}, // $walk12
	{fnum::ad_dlord_slow13, 21, fnum::ad_dlord_slow14, [] (Ent) { qc::ad_dlord_run (9.0f); }}, // $walk13
	{fnum::ad_dlord_slow14, 22, fnum::ad_dlord_slow15, [] (Ent) { qc::ad_dlord_run (3.0f); }}, // $walk14
	{fnum::ad_dlord_slow15, 23, fnum::ad_dlord_slow16, [] (Ent) { qc::ad_dlord_run (3.0f); }}, // $walk15
	{fnum::ad_dlord_slow16, 24, fnum::ad_dlord_slow17, [] (Ent) { qc::ad_dlord_run (6.0f); }}, // $walk16
	{fnum::ad_dlord_slow17, 25, fnum::ad_dlord_slow18, [] (Ent) { qc::ad_dlord_run (4.5f); }}, // $walk17
	{fnum::ad_dlord_slow18, 26, fnum::ad_dlord_slow19, [] (Ent) { qc::ad_dlord_run (4.5f); }}, // $walk18
	{fnum::ad_dlord_slow19, 27, fnum::ad_dlord_slow20, [] (Ent) { qc::ad_dlord_run (4.5f); }}, // $walk19
	{fnum::ad_dlord_slow20, 28, fnum::ad_dlord_slow1, [] (Ent) { qc::ad_dlord_run (3.0f); }}, // $walk20

	// ad/ad_mon_dlord.qc:200
	{fnum::ad_dlord_fast1, 29, fnum::ad_dlord_fast2, [] (Ent self) { self.set (&qfields::ad_walkframe, 0.0f); qc::ad_dlord_run (20.0f); }}, // $run1
	{fnum::ad_dlord_fast2, 30, fnum::ad_dlord_fast3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_dlord_run (25.0f); }}, // $run2
	{fnum::ad_dlord_fast3, 31, fnum::ad_dlord_fast4, [] (Ent) { qc::ad_dlord_run (18.0f); }}, // $run3
	{fnum::ad_dlord_fast4, 32, fnum::ad_dlord_fast5, [] (Ent) { qc::ad_dlord_run (16.0f); }}, // $run4
	{fnum::ad_dlord_fast5, 33, fnum::ad_dlord_fast6, [] (Ent) { qc::ad_dlord_run (14.0f); }}, // $run5
	{fnum::ad_dlord_fast6, 34, fnum::ad_dlord_fast7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_dlord_run (25.0f); }}, // $run6
	{fnum::ad_dlord_fast7, 35, fnum::ad_dlord_fast8, [] (Ent) { qc::ad_dlord_run (21.0f); }}, // $run7
	{fnum::ad_dlord_fast8, 36, fnum::ad_dlord_fast1, [] (Ent) { qc::ad_dlord_run (13.0f); }}, // $run8

	// ad/ad_mon_dlord.qc:253
	{fnum::ad_dlord_magica1, 79, fnum::ad_dlord_magica2, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dlord_shieldoff (self); }}, // $magica1
	{fnum::ad_dlord_magica2, 80, fnum::ad_dlord_magica3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica2
	{fnum::ad_dlord_magica3, 81, fnum::ad_dlord_magica4, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica3
	{fnum::ad_dlord_magica4, 82, fnum::ad_dlord_magica5, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica4
	{fnum::ad_dlord_magica5, 83, fnum::ad_dlord_magica6, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica5
	{fnum::ad_dlord_magica6, 84, fnum::ad_dlord_magica7, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica6
	{fnum::ad_dlord_magica7, 85, fnum::ad_dlord_magica8, ad_dlord_magica7_act}, // $magica7
	{fnum::ad_dlord_magica8, 86, fnum::ad_dlord_magica9, [] (Ent) { qc::ad_dlord_lightning (25.0f); }}, // $magica8
	{fnum::ad_dlord_magica9, 87, fnum::ad_dlord_magica10, [] (Ent) { qc::ad_dlord_lightning (0.0f); }}, // $magica9
	{fnum::ad_dlord_magica10, 88, fnum::ad_dlord_magica11, [] (Ent) { qc::ad_dlord_lightning (-20.0f); }}, // $magica10
	{fnum::ad_dlord_magica11, 89, fnum::ad_dlord_magica12, [] (Ent) { qc::ad_dlord_lightning (-24.0f); }}, // $magica11
	{fnum::ad_dlord_magica12, 90, fnum::ad_dlord_magica13, ad_dlord_magica12_act}, // $magica12
	{fnum::ad_dlord_magica13, 91, fnum::ad_dlord_magica14, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica13
	{fnum::ad_dlord_magica14, 92, fnum::ad_dlord_slow1, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica14

	// ad/ad_mon_dlord.qc:342
	{fnum::ad_dlord_magicb1, 93, fnum::ad_dlord_magicb2, ad_dlord_magicb1_act}, // $magicb1
	{fnum::ad_dlord_magicb2, 94, fnum::ad_dlord_magicb3, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb2
	{fnum::ad_dlord_magicb3, 95, fnum::ad_dlord_magicb4, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb3
	{fnum::ad_dlord_magicb4, 96, fnum::ad_dlord_magicb5, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb4
	{fnum::ad_dlord_magicb5, 97, fnum::ad_dlord_magicb6, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb5
	{fnum::ad_dlord_magicb6, 98, fnum::ad_dlord_magicb7, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb6
	{fnum::ad_dlord_magicb7, 99, fnum::ad_dlord_magicb8, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb7
	{fnum::ad_dlord_magicb8, 100, fnum::ad_dlord_magicb9, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb8
	{fnum::ad_dlord_magicb9, 101, fnum::ad_dlord_magicb10, ad_dlord_magicb9_act}, // $magicb9
	{fnum::ad_dlord_magicb10, 102, fnum::ad_dlord_magicb11}, // $magicb10
	{fnum::ad_dlord_magicb11, 103, fnum::ad_dlord_magicb12}, // $magicb11
	{fnum::ad_dlord_magicb12, 104, fnum::ad_dlord_magicb13}, // $magicb12
	{fnum::ad_dlord_magicb13, 105, fnum::ad_dlord_slow1, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicb13

	// ad/ad_mon_dlord.qc:378
	{fnum::ad_dlord_pain1, 37, fnum::ad_dlord_pain2}, // $pain1
	{fnum::ad_dlord_pain2, 38, fnum::ad_dlord_pain3}, // $pain2
	{fnum::ad_dlord_pain3, 39, fnum::ad_dlord_pain4}, // $pain3
	{fnum::ad_dlord_pain4, 40, fnum::ad_dlord_pain5}, // $pain4
	{fnum::ad_dlord_pain5, 41, fnum::ad_dlord_slow1}, // $pain5

	// ad/ad_mon_dlord.qc:404
	{fnum::ad_dlord_die1, 42, fnum::ad_dlord_die2, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death1
	{fnum::ad_dlord_die2, 43, fnum::ad_dlord_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $death2
	{fnum::ad_dlord_die3, 44, fnum::ad_dlord_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); qc::ad_ai_forward (game::self (), 7.0f); }}, // $death3
	{fnum::ad_dlord_die4, 45, fnum::ad_dlord_die5}, // $death4
	{fnum::ad_dlord_die5, 46, fnum::ad_dlord_die6}, // $death5
	{fnum::ad_dlord_die6, 47, fnum::ad_dlord_die7}, // $death6
	{fnum::ad_dlord_die7, 48, fnum::ad_dlord_die8}, // $death7
	{fnum::ad_dlord_die8, 49, fnum::ad_dlord_die9, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death8
	{fnum::ad_dlord_die9, 50, fnum::ad_dlord_die10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $death9
	{fnum::ad_dlord_die10, 51, fnum::ad_dlord_die11}, // $death10
	{fnum::ad_dlord_die11, 52, fnum::ad_dlord_die12, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death11
	{fnum::ad_dlord_die12, 53, fnum::ad_dlord_die12, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death12

	// ad/ad_mon_dlord.qc:419
	{fnum::ad_dlord_dieb1, 54, fnum::ad_dlord_dieb2}, // $deathb1
	{fnum::ad_dlord_dieb2, 55, fnum::ad_dlord_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_dlord_dieb3, 56, fnum::ad_dlord_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_dlord_dieb4, 57, fnum::ad_dlord_dieb5}, // $deathb4
	{fnum::ad_dlord_dieb5, 58, fnum::ad_dlord_dieb6}, // $deathb5
	{fnum::ad_dlord_dieb6, 59, fnum::ad_dlord_dieb7}, // $deathb6
	{fnum::ad_dlord_dieb7, 60, fnum::ad_dlord_dieb8}, // $deathb7
	{fnum::ad_dlord_dieb8, 61, fnum::ad_dlord_dieb9, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb8
	{fnum::ad_dlord_dieb9, 62, fnum::ad_dlord_dieb9, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb9
};
// clang-format on
extern const game::FrameTable ad_mon_dlord_frames {frames_ad_mon_dlord, (int)Q_COUNTOF (frames_ad_mon_dlord)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dlord_shieldon ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_shieldon (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_shieldoff ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_shieldoff (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_run (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dlord_lightning ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_lightning (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dlord_spike_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_spike_think (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_attackb ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_attackb (game::self ());
	QCPP_DONEG ();
}
void ad_dlord_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dlord_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_die ();
	QCPP_DONEG ();
}
void ad_dlord_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dlord_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_death_lord ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_death_lord ();
	QCPP_DONEG ();
}
} // namespace qct
