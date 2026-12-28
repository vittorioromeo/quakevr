// cu_sound.cpp -- the game code of QuakeC's copper/cu_sound.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "gview/copper/cu_sound.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int count = 527;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_sound_setup = 22662;
constexpr int cu_ambient_setup = 22663;
constexpr int cu_ambient_sound = 22664;
constexpr int cu_ambient_suck_wind = 22665;
constexpr int cu_ambient_drone = 22666;
constexpr int cu_ambient_flouro_buzz = 22667;
constexpr int cu_ambient_drip = 22668;
constexpr int cu_ambient_comp_hum = 22669;
constexpr int cu_ambient_thunder = 22670;
constexpr int cu_ambient_light_buzz = 22671;
constexpr int cu_ambient_swamp1 = 22672;
constexpr int cu_ambient_swamp2 = 22673;
constexpr int cu_sound_delayed = 22674;
constexpr int cu_target_sound_next = 22675;
constexpr int cu_target_sound_find = 22676;
constexpr int cu_target_sound_go = 22677;
constexpr int cu_target_sound_think = 22678;
constexpr int cu_target_sound_use = 22679;
constexpr int cu_target_sound = 22680;
constexpr int cu_target_music_use = 22681;
constexpr int cu_target_music = 22682;
constexpr int cu_noise_think = 22683;
constexpr int cu_misc_noisemaker = 22684;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_buzz1_wav {56717}; // "ambience/buzz1.wav"
constexpr game::StrImm ambience_comp1_wav {56747}; // "ambience/comp1.wav"
constexpr game::StrImm ambience_drip1_wav {56746}; // "ambience/drip1.wav"
constexpr game::StrImm ambience_drone6_wav {56745}; // "ambience/drone6.wav"
constexpr game::StrImm ambience_fl_hum1_wav {56716}; // "ambience/fl_hum1.wav"
constexpr game::StrImm ambience_suck1_wav {56744}; // "ambience/suck1.wav"
constexpr game::StrImm ambience_swamp1_wav {56749}; // "ambience/swamp1.wav"
constexpr game::StrImm ambience_swamp2_wav {56750}; // "ambience/swamp2.wav"
constexpr game::StrImm ambience_thunder1_wav {56748}; // "ambience/thunder1.wav"
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_enfire_wav {55589}; // "enforcer/enfire.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_sound.qc:19
void cu_sound_setup (Ent self, float cu_vol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sound_setup);
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, cu_vol);
	}
	else
	{
		self.set (&qfields::volume, qc::cu_saturate (self->volume));
	}
	if (!QI (self->distance))
	{
		self.set (&qfields::distance, qk::ATTN_STATIC);
	}
	else
	{
		switch (qcpp_case (self->distance))
		{
			case 1:
				self.set (&qfields::distance, qk::ATTN_IDLE);
				break;
			case 2:
				self.set (&qfields::distance, qk::ATTN_NORM);
				break;
			case 3:
				self.set (&qfields::distance, 0.0f);
				break;
		}
	}
	self.set (&qfields::cu_width, 0.0f);
	qc::cu_precache_sound_safe (self->noise);
	if (QCPP_SEQ (self->noise1, G->cu_string_null))
	{
		return;
	}
	qc::cu_precache_sound_safe (self->noise1);
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	if (QCPP_SEQ (self->noise2, G->cu_string_null))
	{
		return;
	}
	qc::cu_precache_sound_safe (self->noise2);
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	if (QCPP_SEQ (self->noise3, G->cu_string_null))
	{
		return;
	}
	qc::cu_precache_sound_safe (self->noise3);
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	if (QCPP_SEQ (self->noise4, G->cu_string_null))
	{
		return;
	}
	qc::cu_precache_sound_safe (self->noise4);
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
}

// copper/cu_sound.qc:52
void cu_ambient_setup (Ent self, float cu_vol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_setup);
	qc::cu_sound_setup (self, cu_vol);
	bi::ambientsound (self->origin, self->noise, self->volume, self->distance);
}

/*cu:QUAKED ambient_sound (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
specify any ambient sound you want. any at all!

"distance" attenuation range (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance

"noise"  wav to play - don't leave off the ".wav"!
ambience/
  buzz1.wav	clicking sparks (ambient_flouro_buzz)
  comp1.wav	bloops and bleeps (ambient_comp_hum)
  drip1.wav	those drips (ambient_drip)
  drone6.wav	deep slipgate throb (ambient_drone)
  fire1.wav	torch crackle (ambient_)
  fl_hum1.wav	flourescent light buzz (ambient_light_buzz)
  hum1.wav	wispy teleporter wind (trigger_teleport sound)
  suck1.wav	deep hollow wind (ambient_suck_wind)
  swamp1.wav	frogs and crickets (ambient_swamp1 or 2)
  water1.wav	eerie swooshing water (waterbrush sound)
  wind2.wav	higher pitched hollow wind (skybrush sound)
  windfly.wav	the wind tunnel air sound
*/
// copper/cu_sound.qc:89
void cu_ambient_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_sound);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SEQ (self->noise, G->cu_string_null))
	{
		return;
	}
	qc::cu_ambient_setup (self, 1.0f);
}

/*cu:QUAKED ambient_suck_wind (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
good old suck wind

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_sound.qc:115
void cu_ambient_suck_wind (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_suck_wind);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_suck1_wav);
	qc::cu_ambient_setup (self, 1.0f);
}

/*cu:QUAKED ambient_drone (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
more of a throb, really

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_sound.qc:136
void cu_ambient_drone (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_drone);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_drone6_wav);
	qc::cu_ambient_setup (self, 0.550000012f);
}

/*cu:QUAKED ambient_flouro_buzz (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
zaps and sparks

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_sound.qc:157
void cu_ambient_flouro_buzz (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_flouro_buzz);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_buzz1_wav);
	qc::cu_ambient_setup (self, 1.0f);
}

/*cu:QUAKED ambient_drip (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
drip drip

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_sound.qc:177
void cu_ambient_drip (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_drip);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_drip1_wav);
	qc::cu_ambient_setup (self, 0.75f);
}

/*cu:QUAKED ambient_comp_hum (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
bleeps and bloops

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_sound.qc:197
void cu_ambient_comp_hum (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_comp_hum);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_comp1_wav);
	qc::cu_ambient_setup (self, 1.0f);
}

/*cu:QUAKED ambient_thunder (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
what

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_sound.qc:217
void cu_ambient_thunder (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_thunder);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_thunder1_wav);
	qc::cu_ambient_setup (self, 0.5f);
}

/*cu:QUAKED ambient_light_buzz (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
gentle lamp hum

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_sound.qc:237
void cu_ambient_light_buzz (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_light_buzz);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_fl_hum1_wav);
	qc::cu_ambient_setup (self, 0.850000024f);
}

/*cu:QUAKED ambient_swamp1 (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
swamp

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_sound.qc:257
void cu_ambient_swamp1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_swamp1);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_swamp1_wav);
	qc::cu_ambient_setup (self, 0.75f);
}

/*cu:QUAKED ambient_swamp2 (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
same as swamp1

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_sound.qc:277
void cu_ambient_swamp2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_swamp2);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::noise, qstr::ambience_swamp2_wav);
	qc::cu_ambient_setup (self, 0.5f);
}

// copper/cu_sound.qc:286
void cu_sound_delayed (Ent cu_on, float cu__chan, game::Str cu__noise, float cu__volume, float cu__distance, float cu__delay)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sound_delayed);
	if (!QI (cu__delay))
	{
		qc::sound (cu_on, cu__chan, cu__noise, cu__volume, cu__distance);
		return;
	}
	int cu_snd = bi::spawn ().ofs ();
	QSETV (OFS_RETURN, qc::cu_BoundsCenter (cu_on));
	bi::setorigin (Ent (cu_snd), QV (OFS_RETURN));
	Ent (cu_snd).set (&qfields::noise, cu__noise);
	Ent (cu_snd).set (&qfields::volume, cu__volume);
	Ent (cu_snd).set (&qfields::distance, cu__distance);
	Ent (cu_snd).set (&qfields::style, cu__chan);
	Ent (cu_snd).set (&qfields::think, game::Fn (fnum::cu_target_sound_use));
	// remove after use
	Ent (cu_snd).set (&qfields::count, 1.0f);
	Ent (cu_snd).set (&qfields::nextthink, G->time + cu__delay);
}

// copper/cu_sound.qc:304
game::Str cu_target_sound_next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_next);
	float cu_r, t0;
	if (self->cu_width == 0.0f)
	{
		return self->noise;
	}
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		cu_r = self->lip;
		// don't play the same sound twice
		for (;;)
		{
			frame.loop ();
			if (!(cu_r == self->lip))
				goto s811209;
			F (OFS_RETURN) = qbi::random ();
			F (OFS_RETURN) = qbi::floor (F (OFS_RETURN) * (self->cu_width + 0.980000019f));
			self.set (&qfields::lip, F (OFS_RETURN));
		}
	}
	F (OFS_RETURN) = qc::mod (self->lip + 1.0f, self->cu_width + 1.0f);
	self.set (&qfields::lip, F (OFS_RETURN));
s811209:
	t0 = self->lip;
	switch (qcpp_case (t0))
	{
		case 0:
			return self->noise;
		case 1:
			return self->noise1;
		case 2:
			return self->noise2;
		case 3:
			return self->noise3;
		case 4:
			return self->noise4;
	}
	return self->noise;
}

// copper/cu_sound.qc:338
void cu_target_sound_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_find);
	if (self->cu_buddy != G->world)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)2.0f) && QCPP_SEQ (E (G->cu_activator)->classname, qstr::player))
	{
		self.set (&qfields::cu_buddy, G->cu_activator);
		return;
	}
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		bi::find (G->world, fld::targetname, self->target);
		self.set (&qfields::cu_buddy, Ent (I (OFS_RETURN)));
		if (!self->cu_buddy)
		{
			self.set (&qfields::cu_buddy, self);
		}
		return;
	}
	self.set (&qfields::cu_buddy, self);
}

// copper/cu_sound.qc:356
void cu_target_sound_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_go);
	int cu_snd = qc::cu_target_sound_next (self).id ();
	if (self->delay > 0.0f)
	{
		qc::cu_sound_delayed (self->cu_buddy, self->style, game::Str (cu_snd), self->volume, self->distance, self->delay);
		return;
	}
	qc::sound (self->cu_buddy, self->style, game::Str (cu_snd), self->volume, self->distance);
}

// copper/cu_sound.qc:368
void cu_target_sound_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_think);
	qc::cu_target_sound_go (self);
	if (self->count > 0.0f)
	{
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
		if (self->cu_cnt == self->count)
		{
			self.set (&qfields::cu_cnt, 0.0f);
			self.set (&qfields::state, 0.0f);
			return;
		}
	}
	self.set (&qfields::nextthink, (G->time + self->wait) + (qbi::random () * self->healamount));
}

// copper/cu_sound.qc:384
void cu_target_sound_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_use);
	qc::cu_playercount_convert (self, fld::count);
	// toggle
	if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		self.set (&qfields::state, !self->state);
		if (self->state != 0.0f)
		{
			qc::cu_target_sound_find (self);
			self.set (&qfields::think, game::Fn (fnum::cu_target_sound_think));
			self.set (&qfields::nextthink, G->time);
			return;
		}
		self.set (&qfields::nextthink, 0.0f);
		self.set (&qfields::cu_buddy, G->world);
		return;
	}
	if (self->count > 0.0f)
	{
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
		if (self->cu_cnt == self->count)
		{
			qc::cu_SUB_RemoveSoon (self);
		}
	}
	qc::cu_target_sound_find (self);
	qc::cu_target_sound_go (self);
	self.set (&qfields::cu_buddy, G->world);
}

/*cu:QUAKED target_sound (0.3 0.1 0.6) (-8 -8 -8) (8 8 8) SHUFFLE ON_PLAYER TOGGLE
play a sound when triggered.

"distance" attenuation (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" volume, defaults to 1.0 (full volume)
"noise"  wav to play - don't leave off the ".wav"!
"noise1-4"  add additional wavs to cycle through
"delay"	delay sound after trigger
"count" limit number of uses before self destruction
"wait" time between plays, if TOGGLE
"rand" random extra time between plays, if TOGGLE
"style" force single sound channel (0 = any)

Spawnflags:
"SHUFFLE"	select next sound randomly if more than one noise is specified
"ON_PLAYER"	use activating player as source of sound
"TOGGLE"	trigger to turn on/off instead of firing once ('count' will limit use per activation if set)
*/
// copper/cu_sound.qc:460
void cu_target_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound);
	qc::cu_sound_setup (self, 1.0f);
	self.set (&qfields::use, game::Fn (fnum::cu_target_sound_use));
	if ((self->style < 0.0f) || (self->style > 7.0f))
	{
		self.set (&qfields::style, 0.0f);
	}
}

// copper/cu_sound.qc:469
void cu_target_music_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_music_use);
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	qc::WriteByte (to::everyone (), self->sounds);
	qc::WriteByte (to::everyone (), self->sounds);
	// so it doesn't go silent after a reload
	QCPP_STOREP (G->cu_cdtrack, QI (self->sounds));
}

/*cu:QUAKED target_music (0.5 0 0.6) (-12 -12 -12) (12 12 12)
play a cd track when triggered.

"sounds" track number. defaults to 2, the most badass one.
*/
// copper/cu_sound.qc:491
void cu_target_music (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_music);
	self.set (&qfields::sounds, qc::cu_zeroconvertdefault (self->sounds, 2.0f));
	self.set (&qfields::use, game::Fn (fnum::cu_target_music_use));
}

// copper/cu_sound.qc:499
void cu_noise_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_noise_think);
	self.set (&qfields::nextthink, G->time + 0.5f);
	qc::sound (self, 1.0f, qstr::enforcer_enfire_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 2.0f, qstr::enforcer_enfstop_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 3.0f, qstr::enforcer_sight1_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 4.0f, qstr::enforcer_sight2_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 5.0f, qstr::enforcer_sight3_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 6.0f, qstr::enforcer_sight4_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 7.0f, qstr::enforcer_pain1_wav, 1.0f, qk::ATTN_NORM);
}

// copper/cu_sound.qc:511
void cu_misc_noisemaker (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_noisemaker);
	bi::precache_sound2 (qstr::enforcer_enfire_wav);
	bi::precache_sound2 (qstr::enforcer_enfstop_wav);
	bi::precache_sound2 (qstr::enforcer_sight1_wav);
	bi::precache_sound2 (qstr::enforcer_sight2_wav);
	bi::precache_sound2 (qstr::enforcer_sight3_wav);
	bi::precache_sound2 (qstr::enforcer_sight4_wav);
	bi::precache_sound2 (qstr::enforcer_pain1_wav);
	bi::precache_sound2 (qstr::enforcer_pain2_wav);
	bi::precache_sound2 (qstr::enforcer_death1_wav);
	bi::precache_sound2 (qstr::enforcer_idle1_wav);
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::cu_noise_think));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
