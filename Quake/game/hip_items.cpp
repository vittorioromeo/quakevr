// hip_items.cpp -- the game code of QuakeC's hip_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/hip_items.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int targetname = 91;
constexpr int attack_state = 473;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int HIP_powerup_touch = 6520;
constexpr int item_artifact_wetsuit = 6521;
constexpr int horn_touch = 6522;
constexpr int item_hornofconjuring = 6523;
constexpr int item_artifact_empathy_shields = 6524;
constexpr int weapon_mjolnir = 6525;
constexpr int weapon_laser_gun = 6526;
constexpr int weapon_proximity_gun = 6527;
constexpr int spikemine_Home = 6528;
constexpr int spikemine_Touch = 6529;
constexpr int spike_mine_first_think = 6530;
constexpr int trap_spike_mine = 6531;
constexpr int SpawnLightningThink = 6532;
constexpr int trap_lightning_use = 6533;
constexpr int lightning_think = 6534;
constexpr int lightning_firstthink = 6535;
constexpr int trap_lightning_triggered = 6536;
constexpr int trap_lightning = 6537;
constexpr int trap_lightning_switched_use = 6538;
constexpr int trap_lightning_switched = 6539;
constexpr int trap_tesla_scan = 6540;
constexpr int TeslaLightningThink = 6541;
constexpr int SpawnTeslaLightning = 6542;
constexpr int trap_tesla_think = 6543;
constexpr int trap_tesla_coil = 6544;
constexpr int trap_gods_wrath_use = 6545;
constexpr int trap_gods_wrath = 6546;
constexpr int trap_gravity_touch = 6547;
constexpr int trap_gravity_think = 6548;
constexpr int trap_gravity_well = 6549;
constexpr int SUB_regen = 792;
constexpr int SUB_Null = 879;
constexpr int monster_use = 2451;
constexpr int s_explode1 = 2849;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm assertion_failure_nl_trap_tesla_scan {62133}; // "Assertion failure!\n'trap_tesla_scan' at 604\nExpression ..."
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm empathy_shields {62115}; // "Empathy Shields"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm hipitems_empathy2_wav {53770}; // "hipitems/empathy2.wav"
constexpr game::StrImm hipitems_empathy_wav {62114}; // "hipitems/empathy.wav"
constexpr game::StrImm hipitems_horn_wav {62112}; // "hipitems/horn.wav"
constexpr game::StrImm hipitems_spikmine_wav {62119}; // "hipitems/spikmine.wav"
constexpr game::StrImm hiplaser {55221}; // "hiplaser"
constexpr game::StrImm hipnotic {62108}; // "Hipnotic"
constexpr game::StrImm hipweap_mjolhit_wav {56968}; // "hipweap/mjolhit.wav"
constexpr game::StrImm horn_of_conjuring {62113}; // "Horn of Conjuring"
constexpr game::StrImm is_electrocuted {62132}; // "is electrocuted"
constexpr game::StrImm items_suit2_wav {54008}; // "items/suit2.wav"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_tesla_wav {62134}; // "misc/tesla.wav"
constexpr game::StrImm misc_weton_wav {62109}; // "misc/weton.wav"
constexpr game::StrImm misc_wetsuit_wav {56571}; // "misc/wetsuit.wav"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_empathy_mdl {53434}; // "progs/empathy.mdl"
constexpr game::StrImm progs_g_hammer_mdl {62116}; // "progs/g_hammer.mdl"
constexpr game::StrImm progs_g_laserg_mdl {62117}; // "progs/g_laserg.mdl"
constexpr game::StrImm progs_g_prox_mdl {62118}; // "progs/g_prox.mdl"
constexpr game::StrImm progs_horn_mdl {53437}; // "progs/horn.mdl"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm progs_spikmine_mdl {62121}; // "progs/spikmine.mdl"
constexpr game::StrImm progs_wetsuit_mdl {53433}; // "progs/wetsuit.mdl"
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm sound_hipitems_empathy2_wav {53436}; // "sound/hipitems/empathy2.wav"
constexpr game::StrImm sound_hipitems_empathy_wav {53435}; // "sound/hipitems/empathy.wav"
constexpr game::StrImm sound_hipitems_horn_wav {53438}; // "sound/hipitems/horn.wav"
constexpr game::StrImm sound_hipitems_spikmine_wav {62122}; // "sound/hipitems/spikmine.wav"
constexpr game::StrImm sound_items_suit2_wav {62107}; // "sound/items/suit2.wav"
constexpr game::StrImm sound_misc_null_wav {62123}; // "sound/misc/null.wav"
constexpr game::StrImm sound_weapons_lhit_wav {62130}; // "sound/weapons/lhit.wav"
constexpr game::StrImm sound_weapons_lstart_wav {62131}; // "sound/weapons/lstart.wav"
constexpr game::StrImm sound_weapons_r_exp3_wav {62124}; // "sound/weapons/r_exp3.wav"
constexpr game::StrImm suffers_the_wrath_of_god {62136}; // "suffers the wrath of God"
constexpr game::StrImm trap_gods_wrath {62135}; // "trap_gods_wrath"
constexpr game::StrImm trap_lightning_triggered {62129}; // "trap_lightning_triggered"
constexpr game::StrImm trap_spike_mine {62120}; // "trap_spike_mine"
constexpr game::StrImm was_blasted_by_a_spike_mine {62128}; // "was blasted by a spike mine"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
constexpr game::StrImm wetsuit {62110}; // "Wetsuit"
constexpr game::StrImm you_got_the {53930}; // "You got the "
constexpr game::StrImm you_got_the_horn_of_conjuring {62111}; // "You got the Horn of Conjuring\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_items.qc:21
void HIP_powerup_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_powerup_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	// (itemTouch fires its targets: Hipnotic's own call here fired them a second time)
	G->item_taken = 1.0f;
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, self->netname);
	qc::sprint (G->other, qstr::nl);
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::mdl, self->model);
		// the powerup table's wait (VR_Powerup_Respawn, items.cpp)
		self.set (&qfields::nextthink, G->time + qc::VR_Powerup_Respawn (self));
		self.set (&qfields::think, game::Fn (fnum::SUB_regen));
	}
	qc::sound (G->other, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, qstr::bf_nl);
	self.set (&qfields::solid, qk::SOLID_NOT);
	qc::VR_ItemUtil_EntAddItem (G->other, self->vr_itemId);
	self.set (&qfields::model, G->string_null);
	// the effect from the powerup table (VR_Powerup_Give, items.cpp: the wetsuit, the empathy shields)
	qc::VR_Powerup_Give (self, G->other);
}

/*QUAKED item_artifact_wetsuit (0 .5 .8) (-16 -16 -24) (16 16 32)
Player takes no damage from electrical attacks and swims faster for 30 seconds
*/
// hip_items.qc:69
void item_artifact_wetsuit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_artifact_wetsuit);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_wetsuit_mdl, qstr::sound_items_suit2_wav, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	self.set (&qfields::handtouch, game::Fn (fnum::HIP_powerup_touch));
	bi::precache_model (qstr::progs_wetsuit_mdl);
	bi::precache_sound (qstr::misc_wetsuit_wav);
	bi::precache_sound (qstr::misc_weton_wav);
	bi::precache_sound (qstr::items_suit2_wav);
	self.set (&qfields::noise, qstr::misc_weton_wav);
	bi::setmodel (self, qstr::progs_wetsuit_mdl);
	self.set (&qfields::netname, qstr::wetsuit);
	self.set (&qfields::vr_itemId, qk::IID_WETSUIT);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
	// VR: an object, taken at a holster (items.qc)
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_HOLSTER);
}

// hip_items.qc:97
void horn_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::horn_touch);
	const Ent self = game::self ();
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::mdl, self->model);
		self.set (&qfields::nextthink, G->time + 60.0f);
		self.set (&qfields::think, game::Fn (fnum::SUB_regen));
	}
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::model, G->string_null);
	// (taken; its targets fired here, charmed: itemTouch doesn't fire them again uncharmed)
	G->item_taken = qk::ITEM_TAKEN_FIRED;
	qc::sprint (G->other, qstr::you_got_the_horn_of_conjuring);
	qc::sound (G->other, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NONE);
	qc::stuffcmd (G->other, qstr::bf_nl);
	G->activator = G->other;
	G->horn_active = 1.0f;
	G->horn_charmer = G->other;
	// fire all targets / killtargets
	qc::SUB_UseTargets ();
	G->horn_active = 0.0f;
}

/*QUAKED item_hornofconjuring (0 .5 .8) (-16 -16 0) (16 16 32)
Horn of Conjuring.
You must make func_spawn entities connected to this entity
to spawn the charmed creature.
*/
// hip_items.qc:129
void item_hornofconjuring (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_hornofconjuring);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_horn_mdl, qstr::sound_hipitems_horn_wav, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	self.set (&qfields::handtouch, game::Fn (fnum::horn_touch));
	bi::precache_model (qstr::progs_horn_mdl);
	bi::precache_sound (qstr::hipitems_horn_wav);
	bi::setmodel (self, qstr::progs_horn_mdl);
	self.set (&qfields::noise, qstr::hipitems_horn_wav);
	self.set (&qfields::netname, qstr::horn_of_conjuring);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
	// VR: an object, taken at a holster (items.qc)
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_HOLSTER);
}

/*QUAKED item_artifact_empathy_shields (0 .5 .8) (-16 -16 0) (16 16 32)
Empathy Shield.
*/
// hip_items.qc:148
void item_artifact_empathy_shields (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_artifact_empathy_shields);
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/empathy.mdl", "sound/hipitems/empathy.wav", "sound/hipitems/empathy2.wav", "sound/items/suit2.wav"), "Hipnotic")) { retu
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_empathy_mdl,
	                                                qstr::sound_hipitems_empathy_wav,
	                                                qstr::sound_hipitems_empathy2_wav,
	                                                qstr::sound_items_suit2_wav),
	                                   qstr::hipnotic)))
	{
		return;
	}
	self.set (&qfields::handtouch, game::Fn (fnum::HIP_powerup_touch));
	bi::precache_model (qstr::progs_empathy_mdl);
	bi::precache_sound (qstr::hipitems_empathy_wav);
	bi::precache_sound (qstr::hipitems_empathy2_wav);
	bi::precache_sound (qstr::items_suit2_wav);
	bi::setmodel (self, qstr::progs_empathy_mdl);
	self.set (&qfields::noise, qstr::hipitems_empathy_wav);
	self.set (&qfields::netname, qstr::empathy_shields);
	self.set (&qfields::vr_itemId, qk::IID_EMPATHY_SHIELDS);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
}

/*QUAKED weapon_mjolnir (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:175
void weapon_mjolnir (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_mjolnir);
	if (qc::MG3_Campaign () != 0.0f)
	{
		// Dawn of the Machine's weapon_mjolnir is its Super Axe (vr_mg3_weapons.qc)
		qc::weapon_superaxe (self);
		return;
	}
	qc::impl_weapon_item (self, qstr::progs_g_hammer_mdl, WID_MJOLNIR);
}

/*QUAKED weapon_laser_gun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:187
void weapon_laser_gun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_laser_gun);
	qc::impl_weapon_item (self, qstr::progs_g_laserg_mdl, WID_LASER_CANNON);
}

/*QUAKED weapon_proximity_gun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:194
void weapon_proximity_gun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_proximity_gun);
	qc::impl_weapon_item (self, qstr::progs_g_prox_mdl, WID_PROXIMITY_GUN);
}

// hip_items.qc:207
void spikemine_Home (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spikemine_Home);
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame == 9.0f)
	{
		self.set (&qfields::frame, 0.0f);
	}
	int t1 = QCPP_ADDRESS (self, fld::nextthink, 367448);
	QCPP_STOREP (t1, QI (G->time + 0.200000003f));
	self.set (&qfields::think, game::Fn (fnum::spikemine_Home));
	if (self->search_time < G->time)
	{
		int selected = G->world.ofs ();
		float cur_dist = 2000.0f;
		RadiusList inRange (self->origin, 2000.0f);
		int head = inRange.next ();
		while (frame.turn () && head)
		{
			float t0 = !(float)((int)E (head)->flags & (int)qk::FL_NOTARGET);
			if (QI (t0))
			{
				t1 = QI ((float)((int)E (head)->flags & (int)qk::FL_CLIENT));
			}
			if (t0 && QF (t1))
			{
				t0 = qc::visible (self, Ent (head));
				t1 = QI ((t0 != 0.0f) && (E (head)->health > 0.0f));
				if (t0 && QF (t1))
				{
					float head_dist = qbi::vlen (E (head)->origin - self->origin);
					if (head_dist < cur_dist)
					{
						selected = head;
						cur_dist = head_dist;
					}
				}
			}
			head = inRange.next ();
		}
		if (selected != G->world.ofs ())
		{
			qc::sound (self, qk::CHAN_VOICE, qstr::hipitems_spikmine_wav, 1.0f, qk::ATTN_NORM);
		}
		self.set (&qfields::enemy, Ent (selected));
		self.set (&qfields::search_time, G->time + 1.29999995f);
	}
	if (self->enemy == G->world)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	glm::vec3 vtemp = E (self->enemy)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
	glm::vec3 dir = qbi::normalize (vtemp - self->origin);
	if (qc::infront (self, self->enemy) != 0.0f)
	{
		self.set (&qfields::velocity, dir * ((G->skill * 50.0f) + 50.0f));
		return;
	}
	self.set (&qfields::velocity, dir * ((G->skill * 50.0f) + 150.0f));
}

// hip_items.qc:267
void spikemine_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spikemine_Touch);
	if (E (G->self)->health > 0.0f)
	{
		if (QCPP_SEQ (E (G->other)->classname, qstr::trap_spike_mine))
		{
			return;
		}
		if (QCPP_SEQ (E (G->other)->classname, qstr::missile))
		{
			return;
		}
		if (QCPP_SEQ (E (G->other)->classname, qstr::grenade))
		{
			return;
		}
		if (QCPP_SEQ (E (G->other)->classname, qstr::hiplaser))
		{
			return;
		}
		if (QCPP_SEQ (E (G->other)->classname, qstr::proximity_grenade))
		{
			return;
		}
		qc::T_Damage (G->self, G->self, G->self, E (G->self)->health + 10.0f);
	}
	qc::T_RadiusDamage (G->self, G->self, 110.0f, G->world);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_r_exp3_wav, 1.0f, qk::ATTN_NORM);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
	bi::setmodel (G->self, qstr::progs_s_explod_spr);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::playFrame (game::Fn (fnum::s_explode1));
}

// hip_items.qc:307
void spike_mine_first_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spike_mine_first_think);
	self.set (&qfields::think, game::Fn (fnum::spikemine_Home));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::search_time, 0.0f);
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	self.set (&qfields::use, game::Fn (fnum::monster_use));
}

/*QUAKED trap_spike_mine (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:319
void trap_spike_mine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_spike_mine);
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/spikmine.mdl", "sound/hipitems/spikmine.wav", "sound/misc/null.wav", "sound/weapons/r_exp3.wav"), "Hipnotic")) { return;
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_spikmine_mdl,
	                                                qstr::sound_hipitems_spikmine_wav,
	                                                qstr::sound_misc_null_wav,
	                                                qstr::sound_weapons_r_exp3_wav),
	                                   qstr::hipnotic)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (qstr::progs_spikmine_mdl);
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	bi::precache_sound (qstr::hipitems_spikmine_wav);
	bi::precache_sound (qstr::misc_null_wav);
	bi::setmodel (self, qstr::progs_spikmine_mdl);
	bi::setsize (self, self->mins, self->maxs);
	self.set (&qfields::classname, qstr::trap_spike_mine);
	self.set (&qfields::solid, qk::SOLID_BBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	self.set (&qfields::avelocity, glm::vec3 (-50.0f, 100.0f, 150.0f));
	if (qbi::cvar_hget (G->cvarh_skill) <= 1.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	else
	{
		self.set (&qfields::health, 400.0f);
	}
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::spike_mine_first_think));
	self.set (&qfields::touch, game::Fn (fnum::spikemine_Touch));
	self.set (&qfields::th_die, game::Fn (fnum::spikemine_Touch));
	self.set (&qfields::th_stand, game::Fn (fnum::spikemine_Home));
	self.set (&qfields::th_walk, game::Fn (fnum::spikemine_Home));
	self.set (&qfields::th_run, game::Fn (fnum::spikemine_Home));
	self.set (&qfields::th_melee, game::Fn (fnum::spikemine_Home));
	self.set (&qfields::th_missile, game::Fn (fnum::spikemine_Home));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	G->total_monsters = G->total_monsters + 1.0f;
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	self.set (&qfields::deathtype, qstr::was_blasted_by_a_spike_mine);
}

// hip_items.qc:364
void SpawnLightningThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnLightningThink);
	if (G->time > E (G->self)->delay)
	{
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::think, game::Fn (fnum::SpawnLightningThink));
	if (QI (bi::checkclient ().bits ()))
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
		qc::WriteEntity (to::everyoneLossy (), G->self);
		// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->oldorigin);
	}
	qc::LightningDamage (E (G->self)->origin,
	                     E (G->self)->oldorigin,
	                     Ent (QI (E (G->self)->lastvictim.bits ())),
	                     E (G->self)->dmg);
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// hip_items.qc:385
void trap_lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_lightning_use);
	glm::vec3 p1, p2;
	if (G->time >= E (G->self)->pausetime)
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::LIGHTNING_BOOM) != 0.0f)
		{
			qc::sound (G->self, qk::CHAN_AUTO, qstr::weapons_lstart_wav, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (G->self, qk::CHAN_AUTO, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		}
		if (QCPP_SEQ (E (G->self)->classname, qstr::trap_lightning_triggered))
		{
			game::self ().set (&qfields::pausetime, G->time + 0.100000001f);
		}
	}
	if (QI (QCPP_SNE (E (G->self)->target, I (616))))
	{
		p1 = E (G->self)->origin;
		p2 = E (E (G->self)->enemy)->origin;
	}
	else
	{
		bi::makevectors (E (G->self)->angles);
		game::self ().set (&qfields::movedir, G->v_forward);
		bi::traceline (E (G->self)->origin, E (G->self)->origin + (E (G->self)->movedir * 600.0f), 1.0f, G->self);
		p1 = E (G->self)->origin;
		p2 = G->trace_endpos;
	}
	glm::vec3 dir = qbi::normalize (p2 - p1);
	float dst = qbi::vlen (p2 - p1);
	dst = dst / 30.0f;
	float remainder = dst - qbi::floor (dst);
	if (remainder > 0.0f)
	{
		remainder = remainder - 1.0f;
		remainder = remainder * 15.0f;
		p1 = p1 + (remainder * dir);
		p2 = p2 - (remainder * dir);
	}
	if (E (G->self)->duration > 0.100000001f)
	{
		int t0 = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::origin, p1);
		game::self ().set (&qfields::oldorigin, p2);
		game::self ().set (&qfields::lastvictim, Ent (t0));
		game::self ().set (&qfields::dmg, E (t0)->dmg);
		game::self ().set (&qfields::delay, G->time + E (t0)->duration);
		qc::SpawnLightningThink ();
		G->self = Ent (t0);
		return;
	}
	if (QI (bi::checkclient ().bits ()))
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
		qc::WriteEntity (to::everyoneLossy (), G->self);
		// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		qc::WriteVec3 (to::everyoneLossy (), p1);
		qc::WriteVec3 (to::everyoneLossy (), p2);
		qc::LightningDamage (p1, p2, G->self, E (G->self)->dmg);
		return;
	}
	qc::LightningDamage (p1, p2, G->self, E (G->self)->dmg);
}

// hip_items.qc:456
void lightning_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lightning_think);
	float timedelay;
	if (E (G->self)->state != 0.0f)
	{
		qc::trap_lightning_use ();
	}
	if (E (G->self)->cnt == 0.0f)
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::LIGHTNING_RANDOM) != 0.0f)
		{
			timedelay = E (G->self)->wait * qbi::random ();
		}
		else
		{
			timedelay = E (G->self)->wait;
		}
		game::self ().set (&qfields::cnt, 1.0f);
		game::self ().set (&qfields::t_length, (G->time + E (G->self)->duration) - 0.100000001f);
		game::self ().set (&qfields::pausetime, (G->time + E (G->self)->duration) - 0.100000001f);
		if (E (G->self)->pausetime < (G->time + 0.300000012f))
		{
			game::self ().set (&qfields::pausetime, G->time + 0.300000012f);
		}
		if (timedelay < E (G->self)->duration)
		{
			timedelay = E (G->self)->duration;
		}
		game::self ().set (&qfields::t_width, G->time + timedelay);
	}
	if (G->time >= E (G->self)->t_length)
	{
		game::self ().set (&qfields::cnt, 0.0f);
		game::self ().set (&qfields::nextthink, E (G->self)->t_width);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_items.qc:494
void lightning_firstthink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::lightning_firstthink);
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		int targ = bi::find (G->world, fld::targetname, self->target).ofs ();
		self.set (&qfields::dest, E (targ)->origin);
		self.set (&qfields::enemy, Ent (targ));
	}
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink, 0.0f);
	if (QI (QCPP_SNE (self->classname, qstr::trap_lightning_triggered)))
	{
		self.set (&qfields::nextthink, (self->huntingcharmer + self->wait) + self->ltime);
		self.set (&qfields::think, game::Fn (fnum::lightning_think));
	}
}

/*QUAKED trap_lightning_triggered (0 .5 .8) (-8 -8 -8) (8 8 8) random boom
When triggered, fires lightning in the direction set in QuakeEd.
"wait" how long to wait between blasts (1.0 default)
       if in random mode wait is multiplied by random
"dmg" how much damage lightning should inflict (30 default)
"duration" how long each lightning attack should last (0.1 default)
*/
// hip_items.qc:520
void trap_lightning_triggered (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_lightning_triggered);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_weapons_lhit_wav, qstr::sound_weapons_lstart_wav, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	if (self->dmg == 0.0f)
	{
		self.set (&qfields::dmg, 30.0f);
	}
	if (self->duration == 0.0f)
	{
		self.set (&qfields::duration, 0.100000001f);
	}
	self.set (&qfields::cnt, 0.0f);
	self.set (&qfields::use, game::Fn (fnum::trap_lightning_use));
	bi::precache_sound (qstr::weapons_lhit_wav);
	bi::precache_sound (qstr::weapons_lstart_wav);
	self.set (&qfields::huntingcharmer, self->nextthink);
	self.set (&qfields::think, game::Fn (fnum::lightning_firstthink));
	self.set (&qfields::nextthink, G->time + 0.25f);
	self.set (&qfields::deathtype, qstr::is_electrocuted);
}

/*QUAKED trap_lightning (0 .5 .8) (-8 -8 -8) (8 8 8) random boom
Continuously fire lightning.
"wait" how long to wait between blasts (1.0 default)
       if in random mode wait is multiplied by random
"nextthink" delay before firing first lightning, so multiple traps can be stagered.
"dmg" how much damage lightning should inflict (30 default)
"duration" how long each lightning attack should last (0.1 default)
*/
// hip_items.qc:549
void trap_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_lightning);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_weapons_lhit_wav, qstr::sound_weapons_lstart_wav, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	qc::trap_lightning_triggered (self);
	self.set (&qfields::state, 1.0f);
}

// hip_items.qc:557
void trap_lightning_switched_use (Ent self)
{
	const FnFrame frame (fnum::trap_lightning_switched_use);
	self.set (&qfields::state, 1.0f - self->state);
	if (self->state == 1.0f)
	{
		self.set (&qfields::nextthink, self->huntingcharmer);
	}
}

/*QUAKED trap_lightning_switched (0 .5 .8) (-8 -8 -8) (8 8 8) random boom
Continuously fires lightning.
"wait" how long to wait between blasts (1.0 default)
       if in random mode wait is multiplied by random
"nextthink" delay before firing first lightning, so multiple traps can be stagered.
"dmg" how much damage lightning should inflict (30 default)
"duration" how long each lightning attack should last (0.1 default)
"state" 0 (default) initially off, 1 initially on.
*/
// hip_items.qc:572
void trap_lightning_switched (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_lightning_switched);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_weapons_lhit_wav, qstr::sound_weapons_lstart_wav, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	qc::trap_lightning_triggered (self);
	self.set (&qfields::use, game::Fn (fnum::trap_lightning_switched_use));
}

// hip_items.qc:583
void trap_tesla_scan (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_tesla_scan);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	int prev = G->world.ofs ();
	G->tesla_numtargets = 0.0f;
	RadiusList inRange (self->origin, self->distance);
	int head = inRange.next ();
	while (frame.turn () && head)
	{
		float t0 = !(float)((int)E (head)->flags & (int)qk::FL_NOTARGET);
		if (QI (t0))
		{
			t1 = (float)((int)E (head)->flags & (int)self->cnt);
		}
		if (t0 && t1)
		{
			t0 = qc::visible (self, Ent (head));
			t1 = (t0 != 0.0f) && (E (head)->health > 0.0f);
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (head)->struck_by_mjolnir == 0.0f;
			}
			if (t0 && t1)
			{
				if (G->tesla_numtargets == 0.0f)
				{
					G->tesla_target = Ent (head);
				}
				else
				{
					if (!(prev != G->world.ofs ()))
					{
						bi::bprint (qstr::assertion_failure_nl_trap_tesla_scan);
					}
					Ent (prev).set (&qfields::next_ent, Ent (head));
				}
				G->tesla_numtargets = G->tesla_numtargets + 1.0f;
				prev = head;
				if (G->tesla_numtargets == self->count)
				{
					return;
				}
			}
		}
		head = inRange.next ();
	}
}

// hip_items.qc:619
void TeslaLightningThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeslaLightningThink);
	QSETI (E (G->self)->owner, fld::attack_state, 368073, I (618));
	if (G->time > E (G->self)->delay)
	{
		Ent (E (G->self)->enemy).set (&qfields::struck_by_mjolnir, 0.0f);
		bi::remove (G->self);
		return;
	}
	bi::traceline (E (G->self)->origin, E (E (G->self)->enemy)->origin, 1.0f, G->self);
	if ((G->trace_fraction != 1.0f) || (E (E (G->self)->enemy)->health <= 0.0f) ||
	    (qbi::vlen (E (G->self)->origin - E (E (G->self)->enemy)->origin) > (E (G->self)->distance + 10.0f)))
	{
		Ent (E (G->self)->enemy).set (&qfields::struck_by_mjolnir, 0.0f);
		bi::remove (G->self);
		return;
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
	qc::LightningDamage (E (G->self)->origin, G->trace_endpos, Ent (QI (E (G->self)->lastvictim.bits ())), E (G->self)->dmg);
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// hip_items.qc:646
void SpawnTeslaLightning (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnTeslaLightning);
	int lgt = bi::spawn ().ofs ();
	if (self->duration > 0.0f)
	{
		Ent (lgt).set (&qfields::delay, G->time + self->duration);
	}
	else
	{
		Ent (lgt).set (&qfields::delay, G->time + 9999.0f);
	}
	Ent (lgt).set (&qfields::enemy, targ);
	targ.set (&qfields::struck_by_mjolnir, 1.0f);
	Ent (lgt).set (&qfields::distance, self->distance);
	Ent (lgt).set (&qfields::owner, self);
	Ent (lgt).set (&qfields::lastvictim, self->lastvictim);
	Ent (lgt).set (&qfields::dmg, self->dmg);
	Ent (lgt).set (&qfields::origin, self->origin);
	Ent (lgt).set (&qfields::think, game::Fn (fnum::TeslaLightningThink));
	Ent (lgt).set (&qfields::nextthink, G->time);
	Ent (lgt).set (&qfields::deathtype, self->deathtype);
}

// hip_items.qc:671
void trap_tesla_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_tesla_think);
	if (self->state == 0.0f)
	{
		self.set (&qfields::nextthink, G->time + 0.25f);
		return;
	}
	if (self->attack_state == 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::trap_tesla_think));
		qc::trap_tesla_scan (self);
		if (G->tesla_numtargets > 0.0f)
		{
			if (self->wait > 0.0f)
			{
				qc::sound (self, qk::CHAN_AUTO, qstr::misc_tesla_wav, 1.0f, qk::ATTN_NORM);
			}
			self.set (&qfields::attack_state, 1.0f);
			self.set (&qfields::nextthink, G->time + self->wait);
			return;
		}
		self.set (&qfields::nextthink, G->time + 0.25f);
		if (!(self->delay > 0.0f))
		{
			return;
		}
		if (!(G->time > self->search_time))
		{
			return;
		}
		self.set (&qfields::attack_state, 3.0f);
		return;
	}
	if (self->attack_state == 1.0f)
	{
		qc::trap_tesla_scan (self);
		while (frame.turn () && (G->tesla_numtargets > 0.0f))
		{
			qc::sound (self, qk::CHAN_AUTO, qstr::hipweap_mjolhit_wav, 1.0f, qk::ATTN_NORM);
			qc::SpawnTeslaLightning (self, G->tesla_target);
			G->tesla_target = E (G->tesla_target)->next_ent;
			G->tesla_numtargets = G->tesla_numtargets - 1.0f;
		}
		self.set (&qfields::attack_state, 2.0f);
		self.set (&qfields::nextthink, G->time + 1.0f);
		return;
	}
	if (self->attack_state == 2.0f)
	{
		self.set (&qfields::attack_state, 3.0f);
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		return;
	}
	if (self->attack_state == 3.0f)
	{
		self.set (&qfields::attack_state, 0.0f);
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		if (QCPP_SEQ (self->classname, qstr::trap_gods_wrath))
		{
			self.set (&qfields::nextthink, -1.0f);
		}
	}
}

/*QUAKED trap_tesla_coil (0 .5 .8) (-8 -8 -8) (8 8 8) targetenemies
targets enemies in vicinity and fires at them
"wait" how long build up should be (2 second default)
"dmg" how much damage lightning should inflict (2 + 5*skill default)
"duration" how long each lightning attack should last (continuous default)
"distance" how far the tesla coil should reach (600 default)
"state" on/off for the coil (0 default is off)
"count" number of people to target (2 default)
*/
// hip_items.qc:737
void trap_tesla_coil (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_tesla_coil);
	bi::precache_sound (qstr::misc_tesla_wav);
	// lightning sound
	bi::precache_sound (qstr::hipweap_mjolhit_wav);
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, 2.0f);
	}
	if (self->dmg == 0.0f)
	{
		self.set (&qfields::dmg, 2.0f + (5.0f * qbi::cvar_hget (G->cvarh_skill)));
	}
	if (self->duration == 0.0f)
	{
		self.set (&qfields::duration, -1.0f);
	}
	if (self->distance == 0.0f)
	{
		self.set (&qfields::distance, 600.0f);
	}
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cnt = FL_CLIENT | FL_MONSTER;
		self.set (&qfields::cnt, 40.0f);
	}
	else
	{
		self.set (&qfields::cnt, qk::FL_CLIENT);
	}
	self.set (&qfields::use, game::Fn (fnum::trap_lightning_switched_use));
	if (self->delay == 0.0f)
	{
		self.set (&qfields::delay, -1.0f);
	}
	self.set (&qfields::nextthink, G->time + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::trap_tesla_think));
	self.set (&qfields::lastvictim, G->world);
	G->tesla_numtargets = 0.0f;
	self.set (&qfields::attack_state, 0.0f);
	self.set (&qfields::deathtype, qstr::is_electrocuted);
}

// hip_items.qc:765
void trap_gods_wrath_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gods_wrath_use);
	if (self->attack_state == 0.0f)
	{
		self.set (&qfields::search_time, G->time + self->delay);
		self.set (&qfields::lastvictim, G->activator);
		qc::trap_tesla_think (self);
	}
}

/*QUAKED trap_gods_wrath (0 .5 .8) (-8 -8 -8) (8 8 8) targetenemies
targets enemies in vicinity and fires at them
"dmg" how much damage lightning should inflict (5 default)
"duration" how long each lightning attack should last (continuous default)
"distance" how far god's wrath should reach (600 default)
"delay" how long to wait until god calms down
   this is only needed if no one is targetted (5 seconds default)
"count" number of people to target (2 default)
*/
// hip_items.qc:784
void trap_gods_wrath (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gods_wrath);
	if (self->delay == 0.0f)
	{
		self.set (&qfields::delay, 5.0f);
	}
	qc::trap_tesla_coil (self);
	self.set (&qfields::wait, 0.0f);
	self.set (&qfields::state, 1.0f);
	self.set (&qfields::nextthink, -1.0f);
	self.set (&qfields::deathtype, qstr::suffers_the_wrath_of_god);
	self.set (&qfields::use, game::Fn (fnum::trap_gods_wrath_use));
}

// hip_items.qc:798
void trap_gravity_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gravity_touch);
	if (E (G->self)->attack_finished > G->time)
	{
		return;
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
		game::self ().set (&qfields::attack_finished, G->time + 0.200000003f);
	}
}

// hip_items.qc:810
void trap_gravity_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gravity_think);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	self.set (&qfields::ltime, G->time);
	qc::trap_tesla_scan (self);
	while (frame.turn () && (G->tesla_numtargets > 0.0f))
	{
		glm::vec3 delta = self->origin - E (G->tesla_target)->origin;
		glm::vec3 dir = qbi::normalize (delta);
		glm::vec3 vel = dir * self->speed;
		int t0 = QI (E (G->tesla_target)->wetsuit_finished > G->time);
		if (t0)
		{
			t1 = (float)((int)self->spawnflags & (int)qk::UNDERWATER);
		}
		if (QF (t0) && t1)
		{
			vel = vel * 0.600000024f;
		}
		G->tesla_target.set (&qfields::velocity, E (G->tesla_target)->velocity + vel);
		G->tesla_target = E (G->tesla_target)->next_ent;
		G->tesla_numtargets = G->tesla_numtargets - 1.0f;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

/*QUAKED trap_gravity_well (.8 .5 0) (-8 -8 -8) (8 8 8) targetenemies UNDERWATER
targets enemies in vicinity and draws them near, gibbing them on contact.

UNDERWATER cuts the pull in half for players wearing the wetsuit

"distance" how far the gravity well should reach (600 default)
"count" number of people to target (2 default)
"speed" is how strong the pull is. (210 default)
"dmg" is how much damage to do each touch. (10000 default)
*/
// hip_items.qc:846
void trap_gravity_well (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gravity_well);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	if (self->dmg == 0.0f)
	{
		self.set (&qfields::dmg, 10000.0f);
	}
	if (self->speed == 0.0f)
	{
		self.set (&qfields::speed, 210.0f);
	}
	if (self->distance == 0.0f)
	{
		self.set (&qfields::distance, 600.0f);
	}
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cnt = FL_CLIENT | FL_MONSTER;
		self.set (&qfields::cnt, 40.0f);
	}
	else
	{
		self.set (&qfields::cnt, qk::FL_CLIENT);
	}
	self.set (&qfields::attack_finished, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::trap_gravity_think));
	self.set (&qfields::touch, game::Fn (fnum::trap_gravity_touch));
	self.set (&qfields::lastvictim, G->world);
	G->tesla_numtargets = 0.0f;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::ltime, G->time);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
