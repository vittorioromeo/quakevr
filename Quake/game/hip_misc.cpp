// hip_misc.cpp -- the game code of QuakeC's hip_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/hip_misc.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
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
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		if (self->state == 0.0f)
		{
			self.set (&qfields::state, 1.0f);
			qc::sound (self, self->impulse, self->noise, self->volume, self->speed);
			return;
		}
		self.set (&qfields::state, 0.0f);
		qc::sound (self, self->impulse, qstr::misc_null_wav, self->volume, self->speed);
		return;
	}
	qc::sound (self, self->impulse, self->noise, self->volume, self->speed);
}

// hip_misc.qc:29
void PlaySoundThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlaySoundThink);
	float t = self->wait * qbi::random ();
	if (t < self->delay)
	{
		t = self->delay;
	}
	self.set (&qfields::nextthink, G->time + t);
	qc::play_sound_use (self);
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
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_misc_null_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	bi::precache_sound (self->noise);
	bi::precache_sound (qstr::misc_null_wav);
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	if (self->speed == 0.0f)
	{
		self.set (&qfields::speed, 1.0f);
	}
	if (self->speed == -1.0f)
	{
		self.set (&qfields::speed, 0.0f);
	}
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		if (self->impulse == 0.0f)
		{
			self.set (&qfields::impulse, 7.0f);
		}
	}
	self.set (&qfields::use, game::Fn (fnum::play_sound_use));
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
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_misc_null_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	qc::play_sound_triggered (self);
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, 20.0f);
	}
	if (self->delay == 0.0f)
	{
		self.set (&qfields::delay, 2.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::PlaySoundThink));
	float t = self->wait * qbi::random ();
	if (t < self->delay)
	{
		t = self->delay;
	}
	self.set (&qfields::nextthink, G->time + t);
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
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_misc_null_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_thunder1_wav);
	qc::play_sound (self);
	self.set (&qfields::impulse, 6.0f);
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
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_misc_null_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_thunder1_wav);
	qc::play_sound_triggered (self);
	self.set (&qfields::impulse, 6.0f);
}

/*QUAKED ambient_humming (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:140
void ambient_humming (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_humming);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_ambient_humming_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, 0.5f);
	}
	bi::precache_sound (qstr::ambient_humming_wav);
	bi::ambientsound (self->origin, qstr::ambient_humming_wav, self->volume, qk::ATTN_STATIC);
}

/*QUAKED ambient_rushing (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:153
void ambient_rushing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_rushing);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_ambient_rushing_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, 0.5f);
	}
	bi::precache_sound (qstr::ambient_rushing_wav);
	bi::ambientsound (self->origin, qstr::ambient_rushing_wav, self->volume, qk::ATTN_STATIC);
}

/*QUAKED ambient_running_water (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:166
void ambient_running_water (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_running_water);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_ambient_runwater_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, 0.5f);
	}
	bi::precache_sound (qstr::ambient_runwater_wav);
	bi::ambientsound (self->origin, qstr::ambient_runwater_wav, self->volume, qk::ATTN_STATIC);
}

/*QUAKED ambient_fan_blowing (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:179
void ambient_fan_blowing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_fan_blowing);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_ambient_fanblow_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, 0.5f);
	}
	bi::precache_sound (qstr::ambient_fanblow_wav);
	bi::ambientsound (self->origin, qstr::ambient_fanblow_wav, self->volume, qk::ATTN_STATIC);
}

/*QUAKED ambient_waterfall (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:192
void ambient_waterfall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_waterfall);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_ambient_waterfal_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, 0.5f);
	}
	bi::precache_sound (qstr::ambient_waterfal_wav);
	bi::ambientsound (self->origin, qstr::ambient_waterfal_wav, self->volume, qk::ATTN_STATIC);
}

/*QUAKED ambient_riftpower (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:205
void ambient_riftpower (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_riftpower);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_ambient_riftpowr_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, 0.5f);
	}
	bi::precache_sound (qstr::ambient_riftpowr_wav);
	bi::ambientsound (self->origin, qstr::ambient_riftpowr_wav, self->volume, qk::ATTN_STATIC);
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
	if (QI (QCPP_SNE (self->message, I (616))))
	{
		bi::localcmd (self->message);
	}
}

// hip_misc.qc:230
void effect_teleport_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::effect_teleport_use);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TELEPORT);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	qc::sound (self, qk::CHAN_VOICE, qstr::misc_r_tele1_wav, 1.0f, qk::ATTN_NORM);
}

/*QUAKED effect_teleport (0.3 0.1 0.6) (-8 -8 -8) (8 8 8)
 Create a teleport effect when triggered
*/
// hip_misc.qc:243
void effect_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::effect_teleport);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::sound_misc_r_tele1_wav, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::hipnotic)))
	{
		return;
	}
	bi::precache_sound (qstr::misc_r_tele1_wav);
	self.set (&qfields::use, game::Fn (fnum::effect_teleport_use));
}

// hip_misc.qc:432
void UpdateCamera (Ent me, Ent camera)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UpdateCamera);
	// target of message
	const to::Whom them = to::one (me);
	// WriteByte(MSG_ONE, SVC_UPDATEENTITY|15); // 0x80|1|2|4|8
	qc::WriteByte (them, 143.0f);
	// 0x40
	qc::WriteByte (them, 64.0f);
	qc::WriteEntity (them, camera);
	qc::WriteVec3 (them, E (camera)->origin);
}

// hip_misc.qc:456
void effect_finale_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::effect_finale_use);
	const Ent self = game::self ();
	int pl, targ;
	if (self->state == 1.0f)
	{
		return;
	}
	self.set (&qfields::state, 1.0f);
	int pos = bi::find (G->world, fld::targetname, self->target).ofs ();
	if (!pos)
	{
		bi::error (qstr::no_target_in_finale);
	}
	qc::WriteByte (to::everyone (), qk::SVC_CUTSCENE);
	qc::WriteString (to::everyone (), qstr::empty);
	if (!QI ((float)((int)self->spawnflags & (int)2.0f)))
	{
		if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
		{
			pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
			targ = bi::find (G->world, fld::targetname, self->mdl).ofs ();
			qc::become_decoy (E (targ)->target, E (pl)->origin);
		}
		else
		{
			targ = bi::find (G->world, fld::targetname, self->mdl).ofs ();
			qc::become_decoy (E (targ)->target, E (targ)->origin);
		}
	}
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && (pl != G->world.ofs ()))
	{
		Ent (pl).set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		glm::vec3 v0 = E (pos)->mangle;
		G->other.set (&qfields::v_angle, v0);
		Ent (pl).set (&qfields::angles, v0);
		Ent (pl).set (&qfields::mangle, E (pos)->mangle);
		// turn this way immediately
		Ent (pl).set (&qfields::fixangle, 1.0f);
		Ent (pl).set (&qfields::trigger_field, G->self);
		Ent (pl).set (&qfields::nextthink, G->time + 0.5f);
		Ent (pl).set (&qfields::takedamage, qk::DAMAGE_NO);
		Ent (pl).set (&qfields::solid, qk::SOLID_NOT);
		Ent (pl).set (&qfields::movetype, qk::MOVETYPE_NONE);
		Ent (pl).set (&qfields::modelindex, 0.0f);
		bi::setorigin (Ent (pl), E (pos)->origin);
		Ent (pl).set (&qfields::origin, E (pos)->origin);
		Ent (pl).set (&qfields::oldorigin, E (pos)->origin);
		qc::UpdateCamera (Ent (pl), Ent (pl));
		qc::UpdateCamera (Ent (pl), E (pl)->trigger_field);
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	if (self->spawnfunction)
	{
		self.set (&qfields::nextthink, G->time + self->wait);
		self.set (&qfields::think, self->spawnfunction);
	}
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
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::setorigin (self, self->origin);
	self.set (&qfields::angles, self->mangle);
	self.set (&qfields::use, game::Fn (fnum::effect_finale_use));
	self.set (&qfields::state, 0.0f);
}

// hip_misc.qc:563
void info_startendtext_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_startendtext_use);
	G->intermission_running = 1.0f;
	qc::ExitIntermission ();
}

/*QUAKED info_startendtext (0.3 0.1 0.6) (-8 -8 -8) (8 8 8)
 start the end text
*/
// hip_misc.qc:573
void info_startendtext (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_startendtext);
	self.set (&qfields::use, game::Fn (fnum::info_startendtext_use));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

// The entities documented here whose spawn functions are elsewhere (TrenchBroom: fgdgen.py).
/*QUAKED path_camera (0.5 0.3 0) (-8 -8 -8) (8 8 8)
path for a camera
"delay" delay to wait before proceeding to next segment;
"mangle" position the camera should be when it gets here
"duration" how long it should take to cover the distance
           (default 10 seconds)
*/
