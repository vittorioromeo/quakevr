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
namespace fld
{
constexpr int targetname = 91;
constexpr int cu_nextmovesound = 4306;
} // namespace fld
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
constexpr int cu_OgreGrenadeExplode = 22775;
constexpr int cu_OgreGrenadeTouch = 22776;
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
	int cu_e = I (77432); // (read before written on a path: the VM's slot)
	glm::vec3 cu_dir;
	if (self->state != 0.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_ACTIVATOR) != 0.0f)
	{
		if (!self->enemy)
		{
			self.set (&qfields::enemy, G->cu_activator);
		}
		cu_dir = qbi::normalize (E (self->enemy)->origin - self->origin);
	}
	else
	{
		if (QI (QCPP_SNE (self->target, G->cu_string_null)))
		{
			cu_e = bi::find (G->world, fld::targetname, self->target).ofs ();
		}
		if (cu_e)
		{
			QSETV (OFS_RETURN, qc::cu_BoundsCenter (Ent (cu_e)));
			cu_dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
		}
		else
		{
			cu_dir = self->movedir;
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_LASER) != 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::enforcer_enfire_wav, self->volume, qk::ATTN_NORM);
		float t0 = bi::vtos (self->origin).bits ();
		qc::cu_dprint5 (qstr::shot_from, game::Str (QI (t0)), qstr::at, game::Str (QI (bi::vtos (cu_dir).bits ())), qstr::nl);
		qc::cu_launch_laser (self, self->origin, cu_dir * 600.0f);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_OGRENADE) != 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::weapons_grenade_wav, self->volume, qk::ATTN_NORM);
		cu_e = qc::cu_launch_grenade (self->origin, cu_dir * self->speed).ofs ();
		Ent (cu_e).set (&qfields::touch, game::Fn (fnum::cu_OgreGrenadeTouch));
		Ent (cu_e).set (&qfields::cu_th_die, game::Fn (fnum::cu_OgreGrenadeExplode));
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_ROCKET) != 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::weapons_sgun1_wav, self->volume, qk::ATTN_NORM);
		cu_e = qc::cu_launch_rocket (self, self->origin, cu_dir * 1000.0f).ofs ();
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, qstr::weapons_spike2_wav, self->volume, qk::ATTN_NORM);
	cu_e = qc::cu_launch_nail (self, self->origin, cu_dir * 500.0f).ofs ();
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_SUPERSPIKE) != 0.0f)
	{
		Ent (cu_e).set (&qfields::classname, qstr::superspike);
		Ent (cu_e).set (&qfields::skin, 1.0f);
		Ent (cu_e).set (&qfields::dmg, 18.0f);
	}
}

// copper/cu_shooters.qc:90
void cu_shooter_proxy_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shooter_proxy_think);
	const Ent self = game::self ();
	self->cu_buddy.set (&qfields::enemy, self->enemy);
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_spikeshooter_fire), self->cu_buddy);
	bi::remove (G->self);
}

// copper/cu_shooters.qc:97
void cu_shooter_once_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shooter_once_think);
	if (self->nextthink != 0.0f)
	{
		int cu_shooty = bi::spawn ().ofs ();
		Ent (cu_shooty).set (&qfields::cu_buddy, self);
		Ent (cu_shooty).set (&qfields::enemy, G->cu_activator);
		Ent (cu_shooty).set (&qfields::think, game::Fn (fnum::cu_shooter_proxy_think));
		Ent (cu_shooty).set (&qfields::nextthink, G->time + self->delay);
		return;
	}
	self.set (&qfields::enemy, G->cu_activator);
	self.set (&qfields::think, game::Fn (fnum::cu_spikeshooter_fire));
	self.set (&qfields::nextthink, G->time + self->delay);
}

// copper/cu_shooters.qc:117
void cu_shooter_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shooter_think);
	qc::cu_spikeshooter_fire (self);
	self.set (&qfields::nextthink, (G->time + self->wait) + (self->healamount * qbi::random ()));
}

// copper/cu_shooters.qc:122
void cu_spikeshooter_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spikeshooter_use);
	// for id1 hacks
	qc::cu_spikeshooter_fire (self);
}

// copper/cu_shooters.qc:124
void cu_shooter_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shooter_use);
	self.set (&qfields::state, !self->state);
	if (self->state != 0.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + self->delay);
	self.set (&qfields::enemy, G->cu_activator);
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
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_SetMovedir (self);
	self.set (&qfields::volume, qc::cu_zeroconvertdefault_saturate (self->volume, 1.0f));
	self.set (&qfields::use, game::Fn (fnum::cu_shooter_once_think));
	// if (self.spawnflags & (cu_SF_SHOOT_OGRENADE | cu_SF_SHOOT_ROCKET))
	if ((float)((int)self->spawnflags & (int)12.0f) != 0.0f)
	{
		if (QCPP_SEQ (self->deathtype, G->cu_string_null))
		{
			self.set (&qfields::deathtype, qstr::blew_up);
		}
		self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 400.0f));
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SF_SHOOT_LASER) != 0.0f)
	{
		if (QCPP_SEQ (self->deathtype, G->cu_string_null))
		{
			self.set (&qfields::deathtype, qstr::was_blasted_by_a_laser);
		}
		bi::precache_model2 (qstr::progs_laser_mdl);
		bi::precache_sound2 (qstr::enforcer_enfire_wav);
		bi::precache_sound2 (qstr::enforcer_enfstop_wav);
		return;
	}
	if (QCPP_SEQ (self->deathtype, G->cu_string_null))
	{
		self.set (&qfields::deathtype, qstr::was_spiked);
	}
	qc::cu_precache_sound_safe (qstr::weapons_spike2_wav);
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
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_trap_spikeshooter (self);
	// start off if something targets us
	if (QI (QCPP_SNE (self->targetname, G->cu_string_null)))
	{
		self.set (&qfields::state, 1.0f);
	}
	self.set (&qfields::use, game::Fn (fnum::cu_shooter_use));
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	self.set (&qfields::nextthink, ((self->nextthink + self->delay) + self->wait) + self->ltime);
	self.set (&qfields::think, game::Fn (fnum::cu_shooter_think));
}

// copper/cu_shooters.qc:215
void cu_trap_lightning_effect (Ent self, glm::vec3 cu_tgt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_lightning_effect);
	qc::WriteByte (to::everyone (), qk::SVC_TEMPENTITY);
	if (self->cu_strength == 3.0f)
	{
		qc::WriteByte (to::everyone (), TE_LIGHTNING3);
	}
	else if (self->cu_strength == 2.0f)
	{
		qc::WriteByte (to::everyone (), TE_LIGHTNING1);
	}
	else
	{
		qc::WriteByte (to::everyone (), TE_LIGHTNING2);
	}
	qc::WriteEntity (to::everyone (), self);
	qc::WriteByte (to::everyone (), 0.0f);
	qc::WriteCoord (to::everyone (), self->origin.x);
	qc::WriteCoord (to::everyone (), self->origin.y);
	qc::WriteCoord (to::everyone (), self->origin.z);
	qc::WriteCoord (to::everyone (), cu_tgt.x);
	qc::WriteCoord (to::everyone (), cu_tgt.y);
	qc::WriteCoord (to::everyone (), cu_tgt.z);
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
	cu_i = 0.0f;
	// might already be activator
	if (!E (G->self)->enemy)
	{
		I (OFS_RETURN) = qc::cu_findunlockedtarget (G->self, G->world).ofs ();
		game::self ().set (&qfields::enemy, Ent (I (OFS_RETURN)));
	}
	if (!E (G->self)->enemy)
	{
		t0 = QI (QCPP_SNE (E (G->self)->target, G->cu_string_null));
		if (!t0)
		{
			t1 = QI (QCPP_SNE (E (G->self)->cu_target2, G->cu_string_null));
		}
		t0 = QI (QF (t0) || QF (t1));
		if (!t0)
		{
			t1 = QI (QCPP_SNE (E (G->self)->cu_target3, G->cu_string_null));
		}
		t0 = QI (QF (t0) || QF (t1));
		if (!t0)
		{
			t1 = QI (QCPP_SNE (E (G->self)->cu_target4, G->cu_string_null));
		}
		if (QF (t0) || QF (t1))
		{
			// has targets, but none are unlocked
			return;
		}
		// has no targets
		cu_tgt = E (G->self)->origin + E (G->self)->movedir;
		// for aiming at trains or bobboes
	}
	else
	{
		cu_tgt = qc::cu_BoundsCenter (Ent (QI (E (G->self)->enemy.bits ())));
	}
	cu_nudge = qbi::normalize (cu_tgt - E (G->self)->origin) * 8.0f;
	t0 = QI (!(float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_ONESHOT));
	if (!t0)
	{
		t1 = QI (E (G->self)->cu_strength == 3.0f);
	}
	if (QF (t0) || QF (t1))
	{
		if (G->time >= E (G->self)->cu_nextmovesound)
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::misc_power_wav, E (G->self)->volume, qk::ATTN_NORM);
			t1 = QCPP_ADDRESS (G->self, fld::cu_nextmovesound, 810253);
			QCPP_STOREP (t1, QI (G->time + 1.20000005f));
		}
	}
	if (E (G->self)->cu_strength == 1.0f)
	{
		// hit one target and stop
		qc::cu_traceline2 (E (G->self)->origin, cu_tgt, G->self, 0.0f);
		cu_tgt = G->trace_endpos;
		if (E (G->trace_ent)->takedamage != 0.0f)
		{
			qc::cu_T_Damage (G->trace_ent, G->self, G->self, 10.0f, qk::cu_DMGTYPE_LIGHTNING);
			bi::particle (G->trace_endpos + cu_nudge, cu_nudge * -8.0f, 225.0f, 40.0f);
			qc::sound (G->trace_ent, qk::CHAN_BODY, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		}
	}
	else
	{
		qc::cu_traceline2 (E (G->self)->origin, cu_tgt, G->self, qk::cu_TRACE_NOMONSTERS);
		cu_tgt = G->trace_endpos;
		// always dmg on think in continuous mode
		t0 = QI (!(float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_ONESHOT));
		if (!t0)
		{
			// dmg on first think only in oneshot mode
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
			// fatbeam is instakill so do it either way
			t1 = QI (E (G->self)->cu_strength == 3.0f);
		}
		if (QF (t0) || QF (t1))
		{
			cu_org = E (G->self)->origin;
			cu_last = G->self.ofs ();
			do
			{
				frame.loop ();
				cu_i = cu_i + 1.0f;
				qc::cu_traceline2 (cu_org, cu_tgt, Ent (cu_last), 0.0f);
				t0 = QI (E (G->trace_ent)->solid != qk::SOLID_BBOX);
				if (t0)
				{
					t1 = QI (E (G->trace_ent)->solid != qk::SOLID_SLIDEBOX);
				}
				t0 = QI (QF (t0) && QF (t1));
				if (t0)
				{
					t1 = QI (!E (G->trace_ent)->movetype);
					if (!t1)
					{
						t2 = E (G->trace_ent)->movetype == qk::MOVETYPE_PUSH;
					}
					t1 = QI (QF (t1) || t2);
				}
				if (QF (t0) && QF (t1))
				{
					cu_i = 8.0f;
					cu_tgt = G->trace_endpos;
				}
				cu_org = G->trace_endpos + cu_nudge;
				if (E (G->trace_ent)->takedamage != 0.0f)
				{
					cu_last = G->trace_ent.ofs ();
					if (E (G->self)->cu_strength == 2.0f)
					{
						qc::cu_T_Damage (G->trace_ent, G->self, G->self, 30.0f, qk::cu_DMGTYPE_LIGHTNING);
						bi::particle (cu_org, cu_nudge * -8.0f, 225.0f, 120.0f);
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
							// first tic only so we don't melt the boss
							if (E (G->self)->count == 10.0f)
							{
								if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_boss))
								{
									qc::cu_T_Damage (G->trace_ent, G->self, G->self, 1000.0f, qk::cu_DMGTYPE_LIGHTNING);
								}
								else if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_oldone))
								{
									bi::ftos (E (G->self)->count);
									t0 = QI (F (OFS_RETURN));
									bi::ftos (E (G->self)->cu_strength);
									qc::cu_dprint4 (game::Str (t0),
									                qstr::space,
									                game::Str (QI (F (OFS_RETURN))),
									                qstr::zapping_shub_with_a_thing_nl);
									// auto-trigger one pain warble
									qc::cu_T_Damage (G->trace_ent, G->self, G->self, 10001.0f, qk::cu_DMGTYPE_LIGHTNING);
								}
							}
						}
						else
						{
							t0 = QI (E (G->trace_ent)->health);
							t2 = E (G->trace_ent)->armortype;
							t0 = QI (QF (t0) + qc::cu_min (E (G->trace_ent)->armorvalue, E (G->trace_ent)->health / t2));
							qc::cu_T_Damage (G->trace_ent, G->self, G->self, QF (t0) + 50.0f, qk::cu_DMGTYPE_LIGHTNING);
						}
					}
					qc::sound (G->trace_ent, qk::CHAN_BODY, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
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
						cu_last = G->trace_ent.ofs ();
						bi::ftos (E (G->self)->count);
						t0 = QI (F (OFS_RETURN));
						bi::ftos (E (G->self)->cu_strength);
						qc::cu_dprint4 (game::Str (t0),
						                qstr::space,
						                game::Str (QI (F (OFS_RETURN))),
						                qstr::zapping_cthon_with_a_thing_nl);
						const SelfScope selfScope (G->trace_ent);
						game::self ().set (&qfields::health, E (G->self)->health - 1.0f);
						qc::cu_boss_pain (game::self (), G->cu_activator, 1.0f);
					}
				}
				t1 = QI (G->trace_ent != G->world);
			} while ((cu_i < 8.0f) && QF (t1));
		}
	}
	if (E (G->self)->cu_strength == 3.0f)
	{
		// fatbeams are extra long
		cu_tgt = cu_tgt - (cu_nudge * 12.0f);
	}
	qc::cu_trap_lightning_effect (game::self (), cu_tgt);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_ONESHOT) != 0.0f)
	{
		game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
		if (E (G->self)->count <= 0.0f)
		{
			return;
		}
	}
	game::self ().set (&qfields::think, game::Fn (fnum::cu_trap_lightning_fire));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// copper/cu_shooters.qc:377
void cu_trap_lightning_proxy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_lightning_proxy);
	const Ent self = game::self ();
	if ((float)((int)E (self->cu_buddy)->spawnflags & (int)qk::cu_SF_LSHOOT_TRACKME) != 0.0f)
	{
		self->cu_buddy.set (&qfields::enemy, self->enemy);
	}
	qc::sound (self->cu_buddy, qk::CHAN_WEAPON, qstr::weapons_lstart_wav, E (self->cu_buddy)->volume, qk::ATTN_NORM);
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_trap_lightning_fire), self->cu_buddy);
	bi::remove (G->self);
}

// copper/cu_shooters.qc:386
void cu_trap_lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trap_lightning_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_TRACKME) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->cu_activator);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SF_LSHOOT_ONESHOT) != 0.0f)
	{
		if (G->time < E (G->self)->cu_attack_finished)
		{
			return;
		}
		game::self ().set (&qfields::cu_attack_finished, G->time + 0.100000001f);
		if (E (G->self)->cu_strength == 3.0f)
		{
			game::self ().set (&qfields::count, 10.0f);
		}
		else if (E (G->self)->cu_strength == 2.0f)
		{
			game::self ().set (&qfields::count, 3.0f);
		}
		else
		{
			game::self ().set (&qfields::count, 1.0f);
		}
		if (E (G->self)->delay > 0.0f)
		{
			int cu_proxy = bi::spawn ().ofs ();
			Ent (cu_proxy).set (&qfields::think, game::Fn (fnum::cu_trap_lightning_proxy));
			Ent (cu_proxy).set (&qfields::nextthink, G->time + E (G->self)->delay);
			Ent (cu_proxy).set (&qfields::cu_buddy, G->self);
			Ent (cu_proxy).set (&qfields::enemy, G->cu_activator);
			return;
		}
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lstart_wav, E (G->self)->volume, qk::ATTN_NORM);
		qc::cu_trap_lightning_fire ();
		return;
	}
	game::self ().set (&qfields::state, !E (G->self)->state);
	game::self ().set (&qfields::cu_nextmovesound, 0.0f);
	if (E (G->self)->state != 0.0f)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lstart_wav, E (G->self)->volume, qk::ATTN_NORM);
		qc::cu_trap_lightning_fire ();
		return;
	}
	// stop zap noise
	qc::sound (G->self, qk::CHAN_VOICE, qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::nextthink, 0.0f);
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
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_SetMovedir (self);
	if (qbi::vlen (self->movedir) < 32.0f)
	{
		self.set (&qfields::movedir, qbi::normalize (self->movedir) * 768.0f);
	}
	self.set (&qfields::cu_strength, qc::cu_min (3.0f, qc::cu_max (1.0f, self->cu_strength)));
	bi::precache_sound (qstr::weapons_lstart_wav);
	bi::precache_sound (qstr::misc_power_wav);
	bi::precache_sound (qstr::weapons_lhit_wav);
	self.set (&qfields::volume, qc::cu_zeroconvertdefault_saturate (self->volume, 1.0f));
	self.set (&qfields::state, 0.0f);
	self.set (&qfields::count, 0.0f);
	self.set (&qfields::use, game::Fn (fnum::cu_trap_lightning_use));
	if (QCPP_SEQ (self->deathtype, G->cu_string_null))
	{
		self.set (&qfields::deathtype, qstr::was_fried_by_a_bolt_of);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
