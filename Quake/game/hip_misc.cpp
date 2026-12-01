// hip_misc.cpp -- the game code of QuakeC's hip_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/hip_misc.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int play_sound_use = 6550;
constexpr int PlaySoundThink = 6551;
constexpr int play_sound_triggered = 6552;
constexpr int play_sound = 6553;
constexpr int random_thunder = 6554;
constexpr int random_thunder_triggered = 6555;
constexpr int ambient_humming = 6556;
constexpr int ambient_rushing = 6557;
constexpr int ambient_running_water = 6558;
constexpr int ambient_fan_blowing = 6559;
constexpr int ambient_waterfall = 6560;
constexpr int ambient_riftpower = 6561;
constexpr int info_command = 6562;
constexpr int effect_teleport_use = 6563;
constexpr int effect_teleport = 6564;
constexpr int UpdateCamera = 6565;
constexpr int effect_finale_use = 6566;
constexpr int effect_finale = 6567;
constexpr int info_startendtext_use = 6568;
constexpr int info_startendtext = 6569;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_thunder1_wav {56748}; // "ambience/thunder1.wav"
constexpr game::StrImm ambient_fanblow_wav {62144}; // "ambient/fanblow.wav"
constexpr game::StrImm ambient_humming_wav {62138}; // "ambient/humming.wav"
constexpr game::StrImm ambient_riftpowr_wav {62148}; // "ambient/riftpowr.wav"
constexpr game::StrImm ambient_runwater_wav {62142}; // "ambient/runwater.wav"
constexpr game::StrImm ambient_rushing_wav {62140}; // "ambient/rushing.wav"
constexpr game::StrImm ambient_waterfal_wav {62146}; // "ambient/waterfal.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hipnotic {62108}; // "Hipnotic"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm no_target_in_finale {62150}; // "no target in finale"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm sound_ambient_fanblow_wav {62143}; // "sound/ambient/fanblow.wav"
constexpr game::StrImm sound_ambient_humming_wav {62137}; // "sound/ambient/humming.wav"
constexpr game::StrImm sound_ambient_riftpowr_wav {62147}; // "sound/ambient/riftpowr.wav"
constexpr game::StrImm sound_ambient_runwater_wav {62141}; // "sound/ambient/runwater.wav"
constexpr game::StrImm sound_ambient_rushing_wav {62139}; // "sound/ambient/rushing.wav"
constexpr game::StrImm sound_ambient_waterfal_wav {62145}; // "sound/ambient/waterfal.wav"
constexpr game::StrImm sound_misc_null_wav {62123}; // "sound/misc/null.wav"
constexpr game::StrImm sound_misc_r_tele1_wav {62149}; // "sound/misc/r_tele1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_misc.qc:8
void play_sound_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::play_sound_use);
	// if(self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// if(self.state == 0)
		if (self->state == 0.0f)
		{
			// self.state = 1;
			self.set (&qfields::state, 1.0f);
			// sound(self, self.impulse, self.noise, self.volume, self.speed);
			qc::sound (self, self->impulse, self->noise, self->volume, self->speed);
			// else
			return;
		}
		// self.state = 0;
		self.set (&qfields::state, 0.0f);
		// sound(self, self.impulse, "misc/null.wav", self.volume, self.speed);
		qc::sound (self, self->impulse, qstr::misc_null_wav, self->volume, self->speed);
		// };
		return;
	}
	// sound(self, self.impulse, self.noise, self.volume, self.speed);
	qc::sound (self, self->impulse, self->noise, self->volume, self->speed);
	// };
}

// hip_misc.qc:29
void PlaySoundThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlaySoundThink);
	float t, t0;
	// t = self.wait * random();
	t0 = self->wait;
	t = t0 * qbi::random ();
	// if(t < self.delay)
	if (t < self->delay)
	{
		// t = self.delay;
		t = self->delay;
	}
	// self.nextthink = time + t;
	self.set (&qfields::nextthink, G->time + t);
	// play_sound_use();
	qc::play_sound_use (self);
	// };
}

/*QUAKED play_sound_triggered (0.3 0.1 0.6) (-8 -8 -8) (8 8 8) toggle
play a sound when it is used
"toggle" determines whether sound should be stopped when triggered again
"volume" how loud (1 default full volume)
"noise" sound to play
"impulse" channel on which to play sound(0-7) (0 automatic is default)
"speed" attenuation factor
   -1 - no attenuation
    1 - normal
    2 - idle
    3 - static
*/
// hip_misc.qc:51
void play_sound_triggered (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::play_sound_triggered);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/null.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_misc_null_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// precache_sound(self.noise);
	bi::precache_sound (self->noise);
	// precache_sound("misc/null.wav");
	bi::precache_sound (qstr::misc_null_wav);
	// if(self.volume == 0)
	if (self->volume == 0.0f)
	{
		// self.volume = 1;
		self.set (&qfields::volume, 1.0f);
	}
	// if(self.speed == 0)
	if (self->speed == 0.0f)
	{
		// self.speed = 1;
		self.set (&qfields::speed, 1.0f);
	}
	// if(self.speed == -1)
	if (self->speed == -1.0f)
	{
		// self.speed = 0;
		self.set (&qfields::speed, 0.0f);
	}
	// if(self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// if(self.impulse == 0)
		if (self->impulse == 0.0f)
		{
			// self.impulse = 7;
			self.set (&qfields::impulse, 7.0f);
		}
		// self.use = play_sound_use;
	}
	self.set (&qfields::use, G->play_sound_use);
	// };
}

/*QUAKED play_sound(0.3 0.1 0.6) (-8 -8 -8) (8 8 8)
play a sound on a periodic basis
"volume" how loud (1 default full volume)
"noise" sound to play
"wait" random time between sounds (default 20)
"delay" minimum delay between sounds (default 2)
"impulse" channel on which to play sound(0-7) (0 automatic is default)
"speed" attenuation factor
   -1 - no attenuation
    1 - normal
    2 - idle
    3 - static
*/
// hip_misc.qc:82
void play_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::play_sound);
	float t, t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/null.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_misc_null_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// play_sound_triggered();
	qc::play_sound_triggered (self);
	// if(self.wait == 0)
	if (self->wait == 0.0f)
	{
		// self.wait = 20;
		self.set (&qfields::wait, 20.0f);
	}
	// if(self.delay == 0)
	if (self->delay == 0.0f)
	{
		// self.delay = 2;
		self.set (&qfields::delay, 2.0f);
	}
	// self.think = PlaySoundThink;
	self.set (&qfields::think, G->PlaySoundThink);
	// t = self.wait * random();
	t0 = self->wait;
	t = t0 * qbi::random ();
	// if(t < self.delay)
	if (t < self->delay)
	{
		// t = self.delay;
		t = self->delay;
	}
	// self.nextthink = time + t;
	self.set (&qfields::nextthink, G->time + t);
	// };
}

/*QUAKED random_thunder (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
"wait" random time between strikes (default 20)
"delay" minimum delay between strikes (default 2)
"volume" how loud (1 default full volume)
"speed" attenuation factor
   -1 - no attenuation
    1 - normal
    2 - idle
    3 - static
*/
// hip_misc.qc:110
void random_thunder (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::random_thunder);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/null.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_misc_null_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/thunder1.wav";
	self.set (&qfields::noise, qstr::ambience_thunder1_wav);
	// play_sound();
	qc::play_sound (self);
	// self.impulse = 6;
	self.set (&qfields::impulse, 6.0f);
	// };
}

/*QUAKED random_thunder_triggered (0.3 0.1 0.6) (-10 -10 -8) (10 10 8) toggle
"toggle" determines whether sound should be stopped when triggered again
"volume" how loud (1 default full volume)
"speed" attenuation factor
   -1 - no attenuation
    1 - normal
    2 - idle
    3 - static
*/
// hip_misc.qc:128
void random_thunder_triggered (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::random_thunder_triggered);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/null.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_misc_null_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/thunder1.wav";
	self.set (&qfields::noise, qstr::ambience_thunder1_wav);
	// play_sound_triggered();
	qc::play_sound_triggered (self);
	// self.impulse = 6;
	self.set (&qfields::impulse, 6.0f);
	// };
}

/*QUAKED ambient_humming (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:140
void ambient_humming (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_humming);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/humming.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_ambient_humming_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(self.volume==0)
	if (self->volume == 0.0f)
	{
		// self.volume = 0.5;
		self.set (&qfields::volume, 0.5f);
	}
	// precache_sound("ambient/humming.wav");
	bi::precache_sound (qstr::ambient_humming_wav);
	// ambientsound(self.origin, "ambient/humming.wav", self.volume, ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambient_humming_wav, self->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

/*QUAKED ambient_rushing (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:153
void ambient_rushing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_rushing);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/rushing.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_ambient_rushing_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(self.volume==0)
	if (self->volume == 0.0f)
	{
		// self.volume = 0.5;
		self.set (&qfields::volume, 0.5f);
	}
	// precache_sound("ambient/rushing.wav");
	bi::precache_sound (qstr::ambient_rushing_wav);
	// ambientsound(self.origin, "ambient/rushing.wav", self.volume, ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambient_rushing_wav, self->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

/*QUAKED ambient_running_water (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:166
void ambient_running_water (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_running_water);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/runwater.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_ambient_runwater_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(self.volume==0)
	if (self->volume == 0.0f)
	{
		// self.volume = 0.5;
		self.set (&qfields::volume, 0.5f);
	}
	// precache_sound("ambient/runwater.wav");
	bi::precache_sound (qstr::ambient_runwater_wav);
	// ambientsound(self.origin, "ambient/runwater.wav", self.volume, ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambient_runwater_wav, self->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

/*QUAKED ambient_fan_blowing (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:179
void ambient_fan_blowing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_fan_blowing);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/fanblow.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_ambient_fanblow_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(self.volume==0)
	if (self->volume == 0.0f)
	{
		// self.volume = 0.5;
		self.set (&qfields::volume, 0.5f);
	}
	// precache_sound("ambient/fanblow.wav");
	bi::precache_sound (qstr::ambient_fanblow_wav);
	// ambientsound(self.origin, "ambient/fanblow.wav", self.volume, ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambient_fanblow_wav, self->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

/*QUAKED ambient_waterfall (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:192
void ambient_waterfall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_waterfall);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/waterfal.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_ambient_waterfal_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(self.volume==0)
	if (self->volume == 0.0f)
	{
		// self.volume = 0.5;
		self.set (&qfields::volume, 0.5f);
	}
	// precache_sound("ambient/waterfal.wav");
	bi::precache_sound (qstr::ambient_waterfal_wav);
	// ambientsound(self.origin, "ambient/waterfal.wav", self.volume, ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambient_waterfal_wav, self->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

/*QUAKED ambient_riftpower (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:205
void ambient_riftpower (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_riftpower);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/riftpowr.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_ambient_riftpowr_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(self.volume==0)
	if (self->volume == 0.0f)
	{
		// self.volume = 0.5;
		self.set (&qfields::volume, 0.5f);
	}
	// precache_sound("ambient/riftpowr.wav");
	bi::precache_sound (qstr::ambient_riftpowr_wav);
	// ambientsound(self.origin, "ambient/riftpowr.wav", self.volume, ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambient_riftpowr_wav, self->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

/*QUAKED info_command (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
 Stuffs a command into the console to allow map designers
 to set server variables.

 "message" is the command to send to the console.
*/
// hip_misc.qc:223
void info_command (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_command);
	// if(self.message != NULLSTR)
	if (QI (QCPP_SNE (self->message, I (616))))
	{
		// localcmd(self.message);
		bi::localcmd (self->message);
	}
	// };
}

// hip_misc.qc:230
void effect_teleport_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::effect_teleport_use);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TELEPORT);
	qc::WriteByte (G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QSETV (OFS_PARM1, self->origin);
	F (OFS_PARM0) = G->cVR_OffHand;
	QCPP_BUILTIN (368762, 2, 273); // WriteVec3
	// sound(self, CHAN_VOICE, "misc/r_tele1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::misc_r_tele1_wav, 1.0f, G->TRUE_);
	// };
}

/*QUAKED effect_teleport (0.3 0.1 0.6) (-8 -8 -8) (8 8 8)
 Create a teleport effect when triggered
*/
// hip_misc.qc:243
void effect_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::effect_teleport);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/r_tele1.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::sound_misc_r_tele1_wav, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// precache_sound("misc/r_tele1.wav");
	bi::precache_sound (qstr::misc_r_tele1_wav);
	// self.use = effect_teleport_use;
	self.set (&qfields::use, G->effect_teleport_use);
	// };
}

// hip_misc.qc:432
void UpdateCamera (Ent me, Ent camera)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UpdateCamera);
	// msg_entity = me;                         // target of message
	G->msg_entity = me;
	// WriteByte(MSG_ONE, SVC_UPDATEENTITY|15); // 0x80|1|2|4|8
	qc::WriteByte (G->TRUE_, 143.0f);
	// WriteByte(MSG_ONE, 64); // 0x40
	qc::WriteByte (G->TRUE_, 64.0f);
	// WriteEntity(MSG_ONE, camera);
	qc::WriteEntity (G->TRUE_, camera);
	// WriteVec3(MSG_ONE, camera.origin);
	bi::WriteVec3 (G->TRUE_, E (camera)->origin);
	// };
}

// hip_misc.qc:456
void effect_finale_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::effect_finale_use);
	const Ent self = game::self ();
	int pos, pl, targ;
	glm::vec3 v0;
	// if(self.state == 1)
	if (self->state == 1.0f)
	{
		// return;
		return;
	}
	// self.state = 1;
	self.set (&qfields::state, 1.0f);
	// pos = find(world, targetname, self.target);
	pos = bi::find (G->world, fld::targetname, self->target).ofs ();
	// if(!pos)
	if (!pos)
	{
		// error ("no target in finale");
		bi::error (qstr::no_target_in_finale);
	}
	// WriteByte(MSG_ALL, SVC_CUTSCENE);
	qc::WriteByte (G->VR_ATT_DAGGER_, G->IID_PLASMA_GUN_);
	// WriteString (MSG_ALL, "");
	qc::WriteString (G->VR_ATT_DAGGER_, qstr::empty);
	// if(!(self.spawnflags & 2))
	if (!QI ((float)((int)self->spawnflags & (int)2.0f)))
	{
		// if(self.spawnflags & 1)
		if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
		{
			// pl = VR_Player();
			pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
			// targ = find(world, targetname, self.mdl);
			targ = bi::find (G->world, fld::targetname, self->mdl).ofs ();
			// become_decoy(targ.target, pl.origin);
			qc::become_decoy (E (targ)->target, E (pl)->origin);
			// else
			// targ = find(world, targetname, self.mdl);
		}
		else
		{
			targ = bi::find (G->world, fld::targetname, self->mdl).ofs ();
			// become_decoy(targ.target, targ.origin);
			qc::become_decoy (E (targ)->target, E (targ)->origin);
			// pl = VR_Player();
		}
	}
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(pl != world)
	for (;;)
	{
		frame.loop ();
		if (!(pl != G->world.ofs ()))
			break;
		// pl.view_ofs = '0 0 0';
		Ent (pl).set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// pl.angles = other.v_angle = pos.mangle;
		v0 = E (pos)->mangle;
		G->other.set (&qfields::v_angle, v0);
		Ent (pl).set (&qfields::angles, v0);
		// pl.mangle = pos.mangle;
		Ent (pl).set (&qfields::mangle, E (pos)->mangle);
		// pl.fixangle = TRUE;     // turn this way immediately
		Ent (pl).set (&qfields::fixangle, G->TRUE_);
		// pl.trigger_field = self;
		Ent (pl).set (&qfields::trigger_field, G->self);
		// pl.nextthink = time + 0.5;
		Ent (pl).set (&qfields::nextthink, G->time + 0.5f);
		// pl.takedamage = DAMAGE_NO;
		Ent (pl).set (&qfields::takedamage, 0.0f);
		// pl.solid = SOLID_NOT;
		Ent (pl).set (&qfields::solid, 0.0f);
		// pl.movetype = MOVETYPE_NONE;
		Ent (pl).set (&qfields::movetype, 0.0f);
		// pl.modelindex = 0;
		Ent (pl).set (&qfields::modelindex, 0.0f);
		// setorigin(pl, pos.origin);
		bi::setorigin (Ent (pl), E (pos)->origin);
		// pl.origin = pos.origin;
		Ent (pl).set (&qfields::origin, E (pos)->origin);
		// pl.oldorigin = pos.origin;
		Ent (pl).set (&qfields::oldorigin, E (pos)->origin);
		// UpdateCamera(pl,pl);
		qc::UpdateCamera (Ent (pl), Ent (pl));
		// UpdateCamera(pl,pl.trigger_field);
		qc::UpdateCamera (Ent (pl), E (pl)->trigger_field);
		// pl = VR_NextPlayer(pl);
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// }
	// if(self.spawnfunction)
	if (self->spawnfunction)
	{
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// self.think = self.spawnfunction;
		self.set (&qfields::think, self->spawnfunction);
	}
	// };
}

/*QUAKED effect_finale (0.3 0.1 0.6) (-8 -8 -8) (8 8 8) useplayer nodecoy
 start the finale sequence
 "target" the camera to go to.
 "mdl" if useplayer is specified, this is a
 path corner with target of the next
 path_corner to run to.
 if use player isn't specified this becomes
 the spawn point as well.
 "spawnfunction" next routine to run
 "delay" time to wait until running routine
 useplayer - use the current player as
             decoy location.
 nodecoy - no decoy, only the camera
*/
// hip_misc.qc:546
void effect_finale (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::effect_finale);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// setorigin(self,self.origin);
	bi::setorigin (self, self->origin);
	// self.angles = self.mangle;
	self.set (&qfields::angles, self->mangle);
	// self.use = effect_finale_use;
	self.set (&qfields::use, G->effect_finale_use);
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// };
}

// hip_misc.qc:563
void info_startendtext_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_startendtext_use);
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// ExitIntermission();
	qc::ExitIntermission ();
	// };
}

/*QUAKED info_startendtext (0.3 0.1 0.6) (-8 -8 -8) (8 8 8)
 start the end text
*/
// hip_misc.qc:573
void info_startendtext (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_startendtext);
	// self.use = info_startendtext_use;
	self.set (&qfields::use, G->info_startendtext_use);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void play_sound_use ()
{
	float* const qg = qcvm->globals;
	qc::play_sound_use (game::self ());
	QCPP_DONEG ();
}
void PlaySoundThink ()
{
	float* const qg = qcvm->globals;
	qc::PlaySoundThink (game::self ());
	QCPP_DONEG ();
}
void play_sound_triggered ()
{
	float* const qg = qcvm->globals;
	qc::play_sound_triggered (game::self ());
	QCPP_DONEG ();
}
void play_sound ()
{
	float* const qg = qcvm->globals;
	qc::play_sound (game::self ());
	QCPP_DONEG ();
}
void random_thunder ()
{
	float* const qg = qcvm->globals;
	qc::random_thunder (game::self ());
	QCPP_DONEG ();
}
void random_thunder_triggered ()
{
	float* const qg = qcvm->globals;
	qc::random_thunder_triggered (game::self ());
	QCPP_DONEG ();
}
void ambient_humming ()
{
	float* const qg = qcvm->globals;
	qc::ambient_humming (game::self ());
	QCPP_DONEG ();
}
void ambient_rushing ()
{
	float* const qg = qcvm->globals;
	qc::ambient_rushing (game::self ());
	QCPP_DONEG ();
}
void ambient_running_water ()
{
	float* const qg = qcvm->globals;
	qc::ambient_running_water (game::self ());
	QCPP_DONEG ();
}
void ambient_fan_blowing ()
{
	float* const qg = qcvm->globals;
	qc::ambient_fan_blowing (game::self ());
	QCPP_DONEG ();
}
void ambient_waterfall ()
{
	float* const qg = qcvm->globals;
	qc::ambient_waterfall (game::self ());
	QCPP_DONEG ();
}
void ambient_riftpower ()
{
	float* const qg = qcvm->globals;
	qc::ambient_riftpower (game::self ());
	QCPP_DONEG ();
}
void info_command ()
{
	float* const qg = qcvm->globals;
	qc::info_command (game::self ());
	QCPP_DONEG ();
}
void effect_teleport_use ()
{
	float* const qg = qcvm->globals;
	qc::effect_teleport_use (game::self ());
	QCPP_DONEG ();
}
void effect_teleport ()
{
	float* const qg = qcvm->globals;
	qc::effect_teleport (game::self ());
	QCPP_DONEG ();
}
void UpdateCamera ()
{
	float* const qg = qcvm->globals;
	qc::UpdateCamera (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void effect_finale_use ()
{
	float* const qg = qcvm->globals;
	qc::effect_finale_use ();
	QCPP_DONEG ();
}
void effect_finale ()
{
	float* const qg = qcvm->globals;
	qc::effect_finale (game::self ());
	QCPP_DONEG ();
}
void info_startendtext_use ()
{
	float* const qg = qcvm->globals;
	qc::info_startendtext_use ();
	QCPP_DONEG ();
}
void info_startendtext ()
{
	float* const qg = qcvm->globals;
	qc::info_startendtext (game::self ());
	QCPP_DONEG ();
}
} // namespace qct

// The entities documented here whose spawn functions are elsewhere (TrenchBroom: fgdgen.py).
/*QUAKED path_camera (0.5 0.3 0) (-8 -8 -8) (8 8 8)
path for a camera
"delay" delay to wait before proceeding to next segment;
"mangle" position the camera should be when it gets here
"duration" how long it should take to cover the distance
           (default 10 seconds)
*/
