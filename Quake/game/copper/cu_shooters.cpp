// cu_shooters.cpp -- the game code of QuakeC's copper/cu_shooters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_m_boss.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_shooters.h"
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
constexpr int targetname = 91;
constexpr int cu_nextmovesound = 4306;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_spikeshooter_fire = 22633;
constexpr int cu_shooter_proxy_think = 22634;
constexpr int cu_shooter_once_think = 22635;
constexpr int cu_shooter_think = 22636;
constexpr int cu_spikeshooter_use = 22637;
constexpr int cu_shooter_use = 22638;
constexpr int cu_trap_spikeshooter = 22639;
constexpr int cu_trap_shooter = 22640;
constexpr int cu_trap_lightning_effect = 22641;
constexpr int cu_trap_lightning_fire = 22642;
constexpr int cu_trap_lightning_proxy = 22643;
constexpr int cu_trap_lightning_use = 22644;
constexpr int cu_trap_lightning = 22645;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm blew_up {76011}; // "blew up"
constexpr game::StrImm enforcer_enfire_wav {55589}; // "enforcer/enfire.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_oldone {53858}; // "monster_oldone"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm shot_from {76009}; // "shot from "
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm superspike {76010}; // "superspike"
constexpr game::StrImm was_blasted_by_a_laser {76012}; // "was blasted by a laser"
constexpr game::StrImm was_fried_by_a_bolt_of {76017}; // "was fried by a bolt of lightning"
constexpr game::StrImm was_spiked {76013}; // "was spiked"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
constexpr game::StrImm zapping_cthon_with_a_thing_nl {76016}; // " zapping cthon with a thing\n"
constexpr game::StrImm zapping_shub_with_a_thing_nl {76014}; // " zapping shub with a thing\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_shooters.qc:35
void cu_spikeshooter_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spikeshooter_fire);
	float t0;
	int cu_e = I (77432); // (read before written on a path: the VM's slot)
	glm::vec3 cu_dir;
	// if (self.state) return;
	if (self->state != 0.0f)
	{
		return;
	}
	// if (self.spawnflags & cu_SF_SHOOT_ACTIVATOR)
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_ACTIVATOR) != 0.0f)
	{
		// if (!self.enemy)
		if (!self->enemy)
		{
			// self.enemy = cu_activator;
			self.set (&qfields::enemy, G->cu_activator);
		}
		// cu_dir = normalize(self.enemy.origin - self.origin);
		cu_dir = qbi::normalize (E (self->enemy)->origin - self->origin);
		// else
		// if (self.target != cu_string_null)
	}
	else
	{
		if (QI (QCPP_SNE (self->target, G->cu_string_null)))
		{
			// cu_e = find(world, targetname, self.target);
			cu_e = bi::find (G->world, fld::targetname, self->target).ofs ();
		}
		// if (cu_e)
		if (cu_e)
		{
			// cu_dir = normalize(cu_BoundsCenter(cu_e) - self.origin);
			QSETV (OFS_RETURN, qc::cu_BoundsCenter (Ent (cu_e)));
			cu_dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
			// else
			// cu_dir = self.movedir;
		}
		else
		{
			cu_dir = self->movedir;
			// if (self.spawnflags & cu_SF_SHOOT_LASER)
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_LASER) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "enforcer/enfire.wav", self.volume, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::enforcer_enfire_wav, self->volume, qk::ATTN_NORM);
		// cu_dprint5("shot from ", vtos(self.origin), " at ",vtos(cu_dir), "\n");
		t0 = bi::vtos (self->origin).bits ();
		qc::cu_dprint5 (qstr::shot_from, game::Str (QI (t0)), qstr::at, game::Str (QI (bi::vtos (cu_dir).bits ())), qstr::nl);
		// cu_launch_laser (self.origin, cu_dir*600);
		qc::cu_launch_laser (self, self->origin, cu_dir * 600.0f);
		// }
		return;
	}
	// else if (self.spawnflags & cu_SF_SHOOT_OGRENADE)
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_OGRENADE) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "weapons/grenade.wav", self.volume, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::weapons_grenade_wav, self->volume, qk::ATTN_NORM);
		// cu_e = cu_launch_grenade(self.origin, cu_dir * self.speed);
		cu_e = qc::cu_launch_grenade (self->origin, cu_dir * self->speed).ofs ();
		// cu_e.touch = cu_OgreGrenadeTouch;
		Ent (cu_e).set (&qfields::touch, G->cu_OgreGrenadeTouch);
		// cu_e.cu_th_die = cu_OgreGrenadeExplode;
		Ent (cu_e).set (&qfields::cu_th_die, G->cu_OgreGrenadeExplode);
		// }
		return;
	}
	// else if (self.spawnflags & cu_SF_SHOOT_ROCKET)
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_ROCKET) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "weapons/sgun1.wav", self.volume, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::weapons_sgun1_wav, self->volume, qk::ATTN_NORM);
		// cu_e = cu_launch_rocket(self.origin, cu_dir * 1000);
		cu_e = qc::cu_launch_rocket (self, self->origin, cu_dir * 1000.0f).ofs ();
		// }
		return;
	}
	// sound (self, cu_CHAN_VOICE, "weapons/spike2.wav", self.volume, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::weapons_spike2_wav, self->volume, qk::ATTN_NORM);
	// cu_e = cu_launch_nail (self.origin, cu_dir * 500);
	cu_e = qc::cu_launch_nail (self, self->origin, cu_dir * 500.0f).ofs ();
	// if (self.spawnflags & cu_SF_SHOOT_SUPERSPIKE)
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_SUPERSPIKE) != 0.0f)
	{
		// cu_e.classname = "superspike";
		Ent (cu_e).set (&qfields::classname, qstr::superspike);
		// cu_e.skin = 1;
		Ent (cu_e).set (&qfields::skin, 1.0f);
		// cu_e.dmg = 18;
		Ent (cu_e).set (&qfields::dmg, 18.0f);
	}
	// }
}

// copper/cu_shooters.qc:90
void cu_shooter_proxy_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shooter_proxy_think);
	const Ent self = game::self ();
	// self.cu_buddy.enemy = self.enemy;
	self->cu_buddy.set (&qfields::enemy, self->enemy);
	// cu_SUB_CallAsSelf(cu_spikeshooter_fire,self.cu_buddy);
	qc::cu_SUB_CallAsSelf (G->cu_spikeshooter_fire, self->cu_buddy);
	// remove(self);
	bi::remove (G->self);
	// }
}

// copper/cu_shooters.qc:97
void cu_shooter_once_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shooter_once_think);
	int cu_shooty;
	// if (self.nextthink)
	if (self->nextthink != 0.0f)
	{
		// entity cu_shooty = spawn();
		cu_shooty = bi::spawn ().ofs ();
		// cu_shooty.cu_buddy = self;
		Ent (cu_shooty).set (&qfields::cu_buddy, self);
		// cu_shooty.enemy = cu_activator;
		Ent (cu_shooty).set (&qfields::enemy, G->cu_activator);
		// cu_shooty.think = cu_shooter_proxy_think;
		Ent (cu_shooty).set (&qfields::think, G->cu_shooter_proxy_think);
		// cu_shooty.nextthink = time + self.delay;
		Ent (cu_shooty).set (&qfields::nextthink, G->time + self->delay);
		// return;
		return;
	}
	// self.enemy = cu_activator;
	self.set (&qfields::enemy, G->cu_activator);
	// self.think = cu_spikeshooter_fire;
	self.set (&qfields::think, G->cu_spikeshooter_fire);
	// self.nextthink = time + self.delay;
	self.set (&qfields::nextthink, G->time + self->delay);
	// }
}

// copper/cu_shooters.qc:117
void cu_shooter_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shooter_think);
	float t0, t1;
	// cu_spikeshooter_fire ();
	qc::cu_spikeshooter_fire (self);
	// self.nextthink = time + self.wait + self.cu_rand * random();
	t0 = G->time + self->wait;
	t1 = self->healamount;
	t1 = t1 * qbi::random ();
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// }
}

// copper/cu_shooters.qc:122
void cu_spikeshooter_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spikeshooter_use);
	// void() cu_spikeshooter_use = {cu_spikeshooter_fire();} // for id1 hacks
	qc::cu_spikeshooter_fire (self);
}

// copper/cu_shooters.qc:124
void cu_shooter_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shooter_use);
	// self.state = !(self.state);
	self.set (&qfields::state, !self->state);
	// if (self.state) return;
	if (self->state != 0.0f)
	{
		return;
	}
	// self.nextthink = time + self.delay;
	self.set (&qfields::nextthink, G->time + self->delay);
	// self.enemy = cu_activator;
	self.set (&qfields::enemy, G->cu_activator);
	// }
}

/*cu:QUAKED trap_spikeshooter (0 .5 .8) (-8 -8 -8) (8 8 8) SUPERSPIKE LASER OGRENADE ROCKET AT_ACTIVATOR
When triggered, fires a spike in the direction set by "angle".

"movedir" override angle with a launch vector of your choosing
"target" aim at an entity instead. can be moving (like a train.)
"delay" delay before firing (for staggering shooters)
"volume" override how loud these things are because damn
"speed" override launch velocity for grenades only (laser and nail speed is standardized for the player's sake)
*/
// copper/cu_shooters.qc:146
void cu_trap_spikeshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_spikeshooter);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_SetMovedir ();
	qc::cu_SetMovedir (self);
	// self.volume = cu_zeroconvertdefault_saturate(self.volume, 1);
	F (OFS_RETURN) = qc::cu_zeroconvertdefault_saturate (self->volume, 1.0f);
	self.set (&qfields::volume, F (OFS_RETURN));
	// self.use = cu_shooter_once_think;
	self.set (&qfields::use, G->cu_shooter_once_think);
	// if (self.spawnflags & (cu_SF_SHOOT_OGRENADE | cu_SF_SHOOT_ROCKET))
	if ((float)((int)self->spawnflags & (int)12.0f) != 0.0f)
	{
		// if (self.deathtype == cu_string_null)
		if (QCPP_SEQ (self->deathtype, G->cu_string_null))
		{
			// self.deathtype = "blew up";
			self.set (&qfields::deathtype, qstr::blew_up);
		}
		// self.speed = cu_zeroconvertdefault(self.speed, 400);
		F (OFS_RETURN) = qc::cu_zeroconvertdefault (self->speed, 400.0f);
		self.set (&qfields::speed, F (OFS_RETURN));
	}
	// if (self.spawnflags & cu_SF_SHOOT_LASER)
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_LASER) != 0.0f)
	{
		// if (self.deathtype == cu_string_null)
		if (QCPP_SEQ (self->deathtype, G->cu_string_null))
		{
			// self.deathtype = "was blasted by a laser";
			self.set (&qfields::deathtype, qstr::was_blasted_by_a_laser);
		}
		// precache_model2 ("progs/laser.mdl");
		bi::precache_model2 (qstr::progs_laser_mdl);
		// precache_sound2 ("enforcer/enfire.wav");
		bi::precache_sound2 (qstr::enforcer_enfire_wav);
		// precache_sound2 ("enforcer/enfstop.wav");
		bi::precache_sound2 (qstr::enforcer_enfstop_wav);
		// }
		return;
	}
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (self->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was spiked";
		self.set (&qfields::deathtype, qstr::was_spiked);
	}
	// cu_precache_sound_safe ("weapons/spike2.wav");
	qc::cu_precache_sound_safe (qstr::weapons_spike2_wav);
	// }
}

/*cu:QUAKED trap_shooter (0 .5 .8) (-8 -8 -8) (8 8 8) SUPERSPIKE LASER OGRENADE ROCKET AT_ACTIVATOR
Continuously fires spikes in the direction set by "angle". Trigger to turn on, trigger again to turn off.
Laser is only for REGISTERED. YOU PAY FOR LASER
"wait" time between shots (1.0 default)
"delay" delay before firing first spike, so multiple shooters can be staggered
"movedir" override angle with a launch vector of your choosing
"speed" override launch velocity for grenades only (laser and nail speed is standardized for the player's sake)
*/
// copper/cu_shooters.qc:193
void cu_trap_shooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_shooter);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_trap_spikeshooter ();
	qc::cu_trap_spikeshooter (self);
	// if (self.targetname != cu_string_null) // start off if something targets us
	if (QI (QCPP_SNE (self->targetname, G->cu_string_null)))
	{
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
	}
	// self.use = cu_shooter_use;
	self.set (&qfields::use, G->cu_shooter_use);
	// if (self.wait == 0)
	if (self->wait == 0.0f)
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// self.nextthink = self.nextthink + self.delay + self.wait + self.ltime;
	t0 = self->nextthink + self->delay;
	t0 = t0 + self->wait;
	t0 = t0 + self->ltime;
	self.set (&qfields::nextthink, t0);
	// self.think = cu_shooter_think;
	self.set (&qfields::think, G->cu_shooter_think);
	// }
}

// copper/cu_shooters.qc:215
void cu_trap_lightning_effect (Ent self, glm::vec3 cu_tgt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_lightning_effect);
	// WriteByte (cu_MSG_ALL, cu_SVC_TEMPENTITY);
	qc::WriteByte (to::everyone (), qk::SVC_TEMPENTITY);
	// if (self.cu_strength == 3)
	if (self->cu_strength == 3.0f)
	{
		// WriteByte (cu_MSG_ALL, cu_TE_LIGHTNING3);
		qc::WriteByte (to::everyone (), TE_LIGHTNING3);
		// else if (self.cu_strength == 2)
	}
	else if (self->cu_strength == 2.0f)
	{
		// WriteByte (cu_MSG_ALL, cu_TE_LIGHTNING1);
		qc::WriteByte (to::everyone (), TE_LIGHTNING1);
		// else
		// WriteByte (cu_MSG_ALL, cu_TE_LIGHTNING2);
	}
	else
	{
		qc::WriteByte (to::everyone (), TE_LIGHTNING2);
		// WriteEntity (cu_MSG_ALL, self); WriteByte (cu_MSG_ALL, 0);
	}
	qc::WriteEntity (to::everyone (), self);
	qc::WriteByte (to::everyone (), 0.0f);
	// WriteCoord (cu_MSG_ALL, self.origin_x);
	qc::WriteCoord (to::everyone (), self->origin.x);
	// WriteCoord (cu_MSG_ALL, self.origin_y);
	qc::WriteCoord (to::everyone (), self->origin.y);
	// WriteCoord (cu_MSG_ALL, self.origin_z);
	qc::WriteCoord (to::everyone (), self->origin.z);
	// WriteCoord (cu_MSG_ALL, cu_tgt_x);
	qc::WriteCoord (to::everyone (), cu_tgt.x);
	// WriteCoord (cu_MSG_ALL, cu_tgt_y);
	qc::WriteCoord (to::everyone (), cu_tgt.y);
	// WriteCoord (cu_MSG_ALL, cu_tgt_z);
	qc::WriteCoord (to::everyone (), cu_tgt.z);
	// }
}

// copper/cu_shooters.qc:241
void cu_trap_lightning_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_lightning_fire);
	float t2 = F (87873); // (read before written on a path: the VM's slot)
	float cu_i;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_last, t0;
	glm::vec3 cu_tgt, cu_org, cu_nudge;
	// float cu_i = 0;
	cu_i = 0.0f;
	// if (!self.enemy) // might already be activator
	if (!E (G->self)->enemy)
	{
		// self.enemy = cu_findunlockedtarget(self, world);
		I (OFS_RETURN) = qc::cu_findunlockedtarget (G->self, G->world).ofs ();
		game::self ().set (&qfields::enemy, Ent (I (OFS_RETURN)));
	}
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// if (self.target != cu_string_null || self.cu_target2 != cu_string_null ||
		t0 = QI (QCPP_SNE (E (G->self)->target, G->cu_string_null));
		if (!t0)
		{
			t1 = QI (QCPP_SNE (E (G->self)->cu_target2, G->cu_string_null));
		}
		t0 = QI (QF (t0) || QF (t1));
		if (!t0)
		{
			// self.cu_target3 != cu_string_null || self.cu_target4 != cu_string_null)
			t1 = QI (QCPP_SNE (E (G->self)->cu_target3, G->cu_string_null));
		}
		t0 = QI (QF (t0) || QF (t1));
		if (!t0)
		{
			t1 = QI (QCPP_SNE (E (G->self)->cu_target4, G->cu_string_null));
		}
		if (QF (t0) || QF (t1))
		{
			// return; // has targets, but none are unlocked
			return;
		}
		// cu_tgt = self.origin + self.movedir; // has no targets
		cu_tgt = E (G->self)->origin + E (G->self)->movedir;
		// else
		// cu_tgt = cu_BoundsCenter(self.enemy); // for aiming at trains or bobboes
	}
	else
	{
		cu_tgt = qc::cu_BoundsCenter (Ent (QI (E (G->self)->enemy.bits ())));
		// cu_nudge = normalize(cu_tgt - self.origin) * 8;
	}
	cu_nudge = qbi::normalize (cu_tgt - E (G->self)->origin) * 8.0f;
	// if ( !(self.spawnflags & cu_SF_LSHOOT_ONESHOT) || self.cu_strength == 3)
	t0 = QI (!(float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_ONESHOT));
	if (!t0)
	{
		t1 = QI (E (G->self)->cu_strength == 3.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// if (time >= self.cu_nextmovesound)
		if (G->time >= E (G->self)->cu_nextmovesound)
		{
			// sound (self, cu_CHAN_VOICE, "misc/power.wav", self.volume, cu_ATTN_NORM);
			qc::sound (G->self, qk::CHAN_VOICE, qstr::misc_power_wav, E (G->self)->volume, qk::ATTN_NORM);
			// self.cu_nextmovesound = time + 1.2;
			t1 = QCPP_ADDRESS (G->self, fld::cu_nextmovesound, 810253);
			QCPP_STOREP (t1, QI (G->time + 1.20000005f));
		}
		// if (self.cu_strength == 1)
	}
	if (E (G->self)->cu_strength == 1.0f)
	{
		// cu_traceline2(self.origin, cu_tgt, self, 0); // hit one target and stop
		qc::cu_traceline2 (E (G->self)->origin, cu_tgt, G->self, 0.0f);
		// cu_tgt = trace_endpos;
		cu_tgt = G->trace_endpos;
		// if (trace_ent.takedamage)
		if (E (G->trace_ent)->takedamage != 0.0f)
		{
			// cu_T_Damage(trace_ent, self, self, 10, cu_DMGTYPE_LIGHTNING);
			qc::cu_T_Damage (G->trace_ent, G->self, G->self, 10.0f, qk::cu_DMGTYPE_LIGHTNING);
			// particle (trace_endpos + cu_nudge, cu_nudge * -8, 225, 40);
			bi::particle (G->trace_endpos + cu_nudge, cu_nudge * -8.0f, 225.0f, 40.0f);
			// sound (trace_ent, cu_CHAN_BODY, "weapons/lhit.wav", 1, cu_ATTN_NORM);
			qc::sound (G->trace_ent, qk::CHAN_BODY, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		}
		// else
		// cu_traceline2(self.origin, cu_tgt, self, cu_TRACE_NOMONSTERS);
	}
	else
	{
		qc::cu_traceline2 (E (G->self)->origin, cu_tgt, G->self, qk::cu_TRACE_NOMONSTERS);
		// cu_tgt = trace_endpos;
		cu_tgt = G->trace_endpos;
		// if (!(self.spawnflags & cu_SF_LSHOOT_ONESHOT) ||  // always dmg on think in continuous mode
		t0 = QI (!(float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_ONESHOT));
		if (!t0)
		{
			// (self.cu_strength == 2 && self.count == 3) || // dmg on first think only in oneshot mode
			t1 = QI (E (G->self)->cu_strength == 2.0f);
			if (t1)
			{
				t2 = E (G->self)->count == 3.0f;
			}
			t1 = QI (QF (t1) && t2);
		}
		t0 = QI (QF (t0) || QF (t1));
		if (!t0)
		{
			// self.cu_strength == 3 ) // fatbeam is instakill so do it either way
			t1 = QI (E (G->self)->cu_strength == 3.0f);
		}
		if (QF (t0) || QF (t1))
		{
			// cu_org = self.origin;
			cu_org = E (G->self)->origin;
			// cu_last = self;
			cu_last = G->self.ofs ();
			// cu_i++;
			do
			{
				frame.loop ();
				cu_i = cu_i + 1.0f;
				// cu_traceline2(cu_org, cu_tgt, cu_last, 0);
				qc::cu_traceline2 (cu_org, cu_tgt, Ent (cu_last), 0.0f);
				// if ( (trace_ent.solid != cu_SOLID_BBOX && trace_ent.solid != cu_SOLID_SLIDEBOX) &&
				t0 = QI (E (G->trace_ent)->solid != qk::SOLID_BBOX);
				if (t0)
				{
					t1 = QI (E (G->trace_ent)->solid != G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				}
				t0 = QI (QF (t0) && QF (t1));
				if (t0)
				{
					// (!trace_ent.movetype || trace_ent.movetype == cu_MOVETYPE_PUSH) )
					t1 = QI (!E (G->trace_ent)->movetype);
					if (!t1)
					{
						t2 = E (G->trace_ent)->movetype == qk::MOVETYPE_PUSH;
					}
					t1 = QI (QF (t1) || t2);
				}
				if (QF (t0) && QF (t1))
				{
					// cu_i = 8;
					cu_i = 8.0f;
					// cu_tgt = trace_endpos;
					cu_tgt = G->trace_endpos;
				}
				// cu_org = trace_endpos + cu_nudge;
				cu_org = G->trace_endpos + cu_nudge;
				// if (trace_ent.takedamage)
				if (E (G->trace_ent)->takedamage != 0.0f)
				{
					// cu_last = trace_ent;
					cu_last = G->trace_ent.ofs ();
					// if (self.cu_strength == 2)
					if (E (G->self)->cu_strength == 2.0f)
					{
						// cu_T_Damage(trace_ent, self, self, 30, cu_DMGTYPE_LIGHTNING);
						qc::cu_T_Damage (G->trace_ent, G->self, G->self, 30.0f, qk::cu_DMGTYPE_LIGHTNING);
						// particle (cu_org, cu_nudge * -8, 225, 120);
						bi::particle (cu_org, cu_nudge * -8.0f, 225.0f, 120.0f);
						// else
						// if (trace_ent.classname == "monster_boss" || trace_ent.classname == "monster_oldone")
					}
					else
					{
						t0 = QI (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_boss));
						if (!t0)
						{
							t1 = QI (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_oldone));
						}
						if (QF (t0) || QF (t1))
						{
							// if (self.count == 10) // first tic only so we don't melt the boss
							if (E (G->self)->count == 10.0f)
							{
								// if (trace_ent.classname == "monster_boss")
								if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_boss))
								{
									// cu_T_Damage (trace_ent, self, self, 1000, cu_DMGTYPE_LIGHTNING);
									qc::cu_T_Damage (G->trace_ent, G->self, G->self, 1000.0f, qk::cu_DMGTYPE_LIGHTNING);
									// else if (trace_ent.classname == "monster_oldone")
								}
								else if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_oldone))
								{
									// cu_dprint4(ftos(self.count)," ", ftos(self.cu_strength), " zapping shub with a thing\n");
									bi::ftos (E (G->self)->count);
									t0 = QI (F (OFS_RETURN));
									bi::ftos (E (G->self)->cu_strength);
									qc::cu_dprint4 (game::Str (t0),
									                qstr::space,
									                game::Str (QI (F (OFS_RETURN))),
									                qstr::zapping_shub_with_a_thing_nl);
									// cu_T_Damage (trace_ent, self, self, 10001, cu_DMGTYPE_LIGHTNING); // auto-trigger one pain warble
									qc::cu_T_Damage (G->trace_ent, G->self, G->self, 10001.0f, qk::cu_DMGTYPE_LIGHTNING);
								}
								// else
								// cu_T_Damage (trace_ent, self, self, trace_ent.health + cu_min(trace_ent.armorvalue, trace_ent.health / trace_ent.armortype) + 50, cu_DMGTYPE_LIGHTNING);
							}
						}
						else
						{
							t0 = QI (E (G->trace_ent)->health);
							t2 = E (G->trace_ent)->armortype;
							t0 = QI (QF (t0) + qc::cu_min (E (G->trace_ent)->armorvalue, E (G->trace_ent)->health / t2));
							qc::cu_T_Damage (G->trace_ent, G->self, G->self, QF (t0) + 50.0f, qk::cu_DMGTYPE_LIGHTNING);
							// sound (trace_ent, cu_CHAN_BODY, "weapons/lhit.wav", 1, cu_ATTN_NORM);
						}
					}
					qc::sound (G->trace_ent, qk::CHAN_BODY, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
					// else if (trace_ent.classname == "monster_boss" && self.cu_strength == 3 && self.count == 10)
				}
				else
				{
					t0 = QI (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_boss));
					if (t0)
					{
						t1 = QI (E (G->self)->cu_strength == 3.0f);
					}
					t0 = QI (QF (t0) && QF (t1));
					if (t0)
					{
						t1 = QI (E (G->self)->count == 10.0f);
					}
					if (QF (t0) && QF (t1))
					{
						// cu_last = trace_ent;
						cu_last = G->trace_ent.ofs ();
						// cu_dprint4(ftos(self.count)," ", ftos(self.cu_strength), " zapping cthon with a thing\n");
						bi::ftos (E (G->self)->count);
						t0 = QI (F (OFS_RETURN));
						bi::ftos (E (G->self)->cu_strength);
						qc::cu_dprint4 (game::Str (t0),
						                qstr::space,
						                game::Str (QI (F (OFS_RETURN))),
						                qstr::zapping_cthon_with_a_thing_nl);
						// cu_oself = self;
						// self = trace_ent;
						const SelfScope selfScope (G->trace_ent);
						// self.health = self.health - 1;
						game::self ().set (&qfields::health, E (G->self)->health - 1.0f);
						// cu_boss_pain(cu_activator, 1);
						qc::cu_boss_pain (game::self (), G->cu_activator, 1.0f);
						// self = cu_oself;
					}
					// } while (cu_i < 8 && trace_ent != world);
				}
				t1 = QI (G->trace_ent != G->world);
			} while ((cu_i < 8.0f) && QF (t1));
		}
		// if (self.cu_strength == 3)
	}
	if (E (G->self)->cu_strength == 3.0f)
	{
		// cu_tgt -= cu_nudge * 12; // fatbeams are extra long
		cu_tgt = cu_tgt - (cu_nudge * 12.0f);
	}
	// cu_trap_lightning_effect(cu_tgt);
	qc::cu_trap_lightning_effect (game::self (), cu_tgt);
	// if (self.spawnflags & cu_SF_LSHOOT_ONESHOT)
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_ONESHOT) != 0.0f)
	{
		// self.count = self.count - 1;
		game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
		// if (self.count <= 0)
		if (E (G->self)->count <= 0.0f)
		{
			// return;
			return;
		}
		// self.think = cu_trap_lightning_fire;
	}
	game::self ().set (&qfields::think, G->cu_trap_lightning_fire);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// copper/cu_shooters.qc:377
void cu_trap_lightning_proxy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_lightning_proxy);
	const Ent self = game::self ();
	// if (self.cu_buddy.spawnflags & cu_SF_LSHOOT_TRACKME)
	if ((float)((int)E (self->cu_buddy)->spawnflags & (int)qk::cu_SF_LSHOOT_TRACKME) != 0.0f)
	{
		// self.cu_buddy.enemy = self.enemy;
		self->cu_buddy.set (&qfields::enemy, self->enemy);
	}
	// sound(self.cu_buddy, cu_CHAN_WEAPON, "weapons/lstart.wav", self.cu_buddy.volume, cu_ATTN_NORM);
	qc::sound (self->cu_buddy, qk::CHAN_WEAPON, qstr::weapons_lstart_wav, E (self->cu_buddy)->volume, qk::ATTN_NORM);
	// cu_SUB_CallAsSelf(cu_trap_lightning_fire, self.cu_buddy);
	qc::cu_SUB_CallAsSelf (G->cu_trap_lightning_fire, self->cu_buddy);
	// remove(self);
	bi::remove (G->self);
	// }
}

// copper/cu_shooters.qc:386
void cu_trap_lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_lightning_use);
	int cu_proxy;
	// if (self.spawnflags & cu_SF_LSHOOT_TRACKME)
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_TRACKME) != 0.0f)
	{
		// self.enemy = cu_activator;
		game::self ().set (&qfields::enemy, G->cu_activator);
	}
	// if (self.spawnflags & cu_SF_LSHOOT_ONESHOT)
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_ONESHOT) != 0.0f)
	{
		// if (time < self.cu_attack_finished) return;
		if (G->time < E (G->self)->cu_attack_finished)
		{
			return;
		}
		// self.cu_attack_finished = time + 0.1;
		game::self ().set (&qfields::cu_attack_finished, G->time + 0.100000001f);
		// if (self.cu_strength == 3) self.count = 10;
		if (E (G->self)->cu_strength == 3.0f)
		{
			game::self ().set (&qfields::count, 10.0f);
			// else if (self.cu_strength == 2) self.count = 3;
		}
		else if (E (G->self)->cu_strength == 2.0f)
		{
			game::self ().set (&qfields::count, 3.0f);
			// else self.count = 1;
		}
		else
		{
			game::self ().set (&qfields::count, 1.0f);
			// if (self.delay > 0)
		}
		if (E (G->self)->delay > 0.0f)
		{
			// cu_proxy = spawn();
			cu_proxy = bi::spawn ().ofs ();
			// cu_proxy.think = cu_trap_lightning_proxy;
			Ent (cu_proxy).set (&qfields::think, G->cu_trap_lightning_proxy);
			// cu_proxy.nextthink = time + self.delay;
			Ent (cu_proxy).set (&qfields::nextthink, G->time + E (G->self)->delay);
			// cu_proxy.cu_buddy = self;
			Ent (cu_proxy).set (&qfields::cu_buddy, G->self);
			// cu_proxy.enemy = cu_activator;
			Ent (cu_proxy).set (&qfields::enemy, G->cu_activator);
			// return;
			return;
		}
		// sound(self, cu_CHAN_WEAPON, "weapons/lstart.wav", self.volume, cu_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lstart_wav, E (G->self)->volume, qk::ATTN_NORM);
		// cu_trap_lightning_fire();
		qc::cu_trap_lightning_fire ();
		// return;
		return;
	}
	// self.state = !self.state;
	game::self ().set (&qfields::state, !E (G->self)->state);
	// self.cu_nextmovesound = 0;
	game::self ().set (&qfields::cu_nextmovesound, 0.0f);
	// if (self.state)
	if (E (G->self)->state != 0.0f)
	{
		// sound(self, cu_CHAN_WEAPON, "weapons/lstart.wav", self.volume, cu_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lstart_wav, E (G->self)->volume, qk::ATTN_NORM);
		// cu_trap_lightning_fire();
		qc::cu_trap_lightning_fire ();
		// }
		return;
	}
	// sound (self, cu_CHAN_VOICE, "misc/null.wav", 1, cu_ATTN_NORM); // stop zap noise
	qc::sound (G->self, qk::CHAN_VOICE, qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
	// self.nextthink = 0;
	game::self ().set (&qfields::nextthink, 0.0f);
	// }
}

/*cu:QUAKED trap_lightning (0 .5 .8) (-8 -8 -8) (8 8 8) BURST AT_ACTIVATOR
Continuously fires lightning in the direction set by "angle". Trigger to turn on, trigger again to turn off.

Spawnflags
BURST		Fire once when triggered rather than toggling
AT_ACTIVATOR	Ignore target and fire at whatever activated it if LOS is not broken

"delay" delay before firing if BURST
"movedir" override angle with a launch vector of your choosing (length sets distance)
"target" override angle by aiming at an entity (will also search target2/3/4)
"strength" choose type of beam:
	1 - thin beam, 100dps (burst 10), stops at first target, default
	2 - thicker beam, 300dps, burst 30
	3 - fat anti-Chthon beam, death to touch, can hurt Chthons and Shubs
*/
// copper/cu_shooters.qc:471
void cu_trap_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_lightning);
	float t0;
	glm::vec3 v0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_SetMovedir();
	qc::cu_SetMovedir (self);
	// if (vlen(self.movedir) < 32)
	t0 = qbi::vlen (self->movedir) < 32.0f;
	if (QI (t0))
	{
		// self.movedir = normalize(self.movedir) * 768;
		v0 = qbi::normalize (self->movedir) * 768.0f;
		self.set (&qfields::movedir, v0);
	}
	// self.cu_strength = cu_min(3, cu_max(1, self.cu_strength));
	F (OFS_RETURN) = qc::cu_max (1.0f, self->cu_strength);
	F (OFS_RETURN) = qc::cu_min (3.0f, F (OFS_RETURN));
	self.set (&qfields::cu_strength, F (OFS_RETURN));
	// precache_sound ("weapons/lstart.wav");
	bi::precache_sound (qstr::weapons_lstart_wav);
	// precache_sound ("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// precache_sound ("weapons/lhit.wav");
	bi::precache_sound (qstr::weapons_lhit_wav);
	// self.volume = cu_zeroconvertdefault_saturate(self.volume, 1);
	F (OFS_RETURN) = qc::cu_zeroconvertdefault_saturate (self->volume, 1.0f);
	self.set (&qfields::volume, F (OFS_RETURN));
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// self.use = cu_trap_lightning_use;
	self.set (&qfields::use, G->cu_trap_lightning_use);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (self->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was fried by a bolt of lightning";
		self.set (&qfields::deathtype, qstr::was_fried_by_a_bolt_of);
	}
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_spikeshooter_fire ()
{
	float* const qg = qcvm->globals;
	qc::cu_spikeshooter_fire (game::self ());
	QCPP_DONEG ();
}
void cu_shooter_proxy_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_shooter_proxy_think ();
	QCPP_DONEG ();
}
void cu_shooter_once_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_shooter_once_think (game::self ());
	QCPP_DONEG ();
}
void cu_shooter_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_shooter_think (game::self ());
	QCPP_DONEG ();
}
void cu_spikeshooter_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_spikeshooter_use (game::self ());
	QCPP_DONEG ();
}
void cu_shooter_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_shooter_use (game::self ());
	QCPP_DONEG ();
}
void cu_trap_spikeshooter ()
{
	float* const qg = qcvm->globals;
	qc::cu_trap_spikeshooter (game::self ());
	QCPP_DONEG ();
}
void cu_trap_shooter ()
{
	float* const qg = qcvm->globals;
	qc::cu_trap_shooter (game::self ());
	QCPP_DONEG ();
}
void cu_trap_lightning_effect ()
{
	float* const qg = qcvm->globals;
	qc::cu_trap_lightning_effect (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_trap_lightning_fire ()
{
	float* const qg = qcvm->globals;
	qc::cu_trap_lightning_fire ();
	QCPP_DONEG ();
}
void cu_trap_lightning_proxy ()
{
	float* const qg = qcvm->globals;
	qc::cu_trap_lightning_proxy ();
	QCPP_DONEG ();
}
void cu_trap_lightning_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_trap_lightning_use ();
	QCPP_DONEG ();
}
void cu_trap_lightning ()
{
	float* const qg = qcvm->globals;
	qc::cu_trap_lightning (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
