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
namespace g
{
} // namespace g
namespace fld
{
constexpr int count = 527;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// if (!self.volume)
	if (!QI (self->volume))
	{
		// self.volume = cu_vol;
		self.set (&qfields::volume, cu_vol);
		// else
		// self.volume = cu_saturate(self.volume);
	}
	else
	{
		self.set (&qfields::volume, qc::cu_saturate (self->volume));
		// if (!self.distance)
	}
	if (!QI (self->distance))
	{
		// self.distance = cu_ATTN_STATIC;
		self.set (&qfields::distance, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// else if (self.distance == 1) self.distance = cu_ATTN_IDLE;
	}
	else
	{
		switch (qcpp_case (self->distance))
		{
			case 1:
				self.set (&qfields::distance, qk::ATTN_IDLE);
            // else if (self.distance == 2) self.distance = cu_ATTN_NORM;
				break;
			case 2:
				self.set (&qfields::distance, qk::ATTN_NORM);
            // else if (self.distance == 3) self.distance = cu_ATTN_NONE;
				break;
			case 3:
				self.set (&qfields::distance, 0.0f);
				break;
		}
	}
	// self.cu_width = 0;
	self.set (&qfields::cu_width, 0.0f);
	// cu_precache_sound_safe(self.noise);
	qc::cu_precache_sound_safe (self->noise);
	// if (self.noise1 == cu_string_null) return;
	if (QCPP_SEQ (self->noise1, G->cu_string_null))
	{
		return;
	}
	// cu_precache_sound_safe(self.noise1);
	qc::cu_precache_sound_safe (self->noise1);
	// self.cu_width++;
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	// if (self.noise2 == cu_string_null) return;
	if (QCPP_SEQ (self->noise2, G->cu_string_null))
	{
		return;
	}
	// cu_precache_sound_safe(self.noise2);
	qc::cu_precache_sound_safe (self->noise2);
	// self.cu_width++;
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	// if (self.noise3 == cu_string_null) return;
	if (QCPP_SEQ (self->noise3, G->cu_string_null))
	{
		return;
	}
	// cu_precache_sound_safe(self.noise3);
	qc::cu_precache_sound_safe (self->noise3);
	// self.cu_width++;
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	// if (self.noise4 == cu_string_null) return;
	if (QCPP_SEQ (self->noise4, G->cu_string_null))
	{
		return;
	}
	// cu_precache_sound_safe(self.noise4);
	qc::cu_precache_sound_safe (self->noise4);
	// self.cu_width++;
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	// }
}

// copper/cu_sound.qc:52
void cu_ambient_setup (Ent self, float cu_vol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_setup);
	// cu_sound_setup(cu_vol);
	qc::cu_sound_setup (self, cu_vol);
	// ambientsound (self.origin, self.noise, self.volume, self.distance);
	bi::ambientsound (self->origin, self->noise, self->volume, self->distance);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (self.noise == cu_string_null)
	if (QCPP_SEQ (self->noise, G->cu_string_null))
	{
		// return;
		return;
	}
	// cu_ambient_setup(1);
	qc::cu_ambient_setup (self, 1.0f);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/suck1.wav";
	self.set (&qfields::noise, qstr::ambience_suck1_wav);
	// cu_ambient_setup(1);
	qc::cu_ambient_setup (self, 1.0f);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/drone6.wav";
	self.set (&qfields::noise, qstr::ambience_drone6_wav);
	// cu_ambient_setup(0.55);
	qc::cu_ambient_setup (self, 0.550000012f);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/buzz1.wav";
	self.set (&qfields::noise, qstr::ambience_buzz1_wav);
	// cu_ambient_setup(1);
	qc::cu_ambient_setup (self, 1.0f);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/drip1.wav";
	self.set (&qfields::noise, qstr::ambience_drip1_wav);
	// cu_ambient_setup(0.75);
	qc::cu_ambient_setup (self, 0.75f);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/comp1.wav";
	self.set (&qfields::noise, qstr::ambience_comp1_wav);
	// cu_ambient_setup(1);
	qc::cu_ambient_setup (self, 1.0f);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/thunder1.wav";
	self.set (&qfields::noise, qstr::ambience_thunder1_wav);
	// cu_ambient_setup(0.5);
	qc::cu_ambient_setup (self, 0.5f);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/fl_hum1.wav";
	self.set (&qfields::noise, qstr::ambience_fl_hum1_wav);
	// cu_ambient_setup(0.85);
	qc::cu_ambient_setup (self, 0.850000024f);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/swamp1.wav";
	self.set (&qfields::noise, qstr::ambience_swamp1_wav);
	// cu_ambient_setup(0.75);
	qc::cu_ambient_setup (self, 0.75f);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = "ambience/swamp2.wav";
	self.set (&qfields::noise, qstr::ambience_swamp2_wav);
	// cu_ambient_setup(0.5);
	qc::cu_ambient_setup (self, 0.5f);
	// }
}

// copper/cu_sound.qc:286
void cu_sound_delayed (Ent cu_on, float cu__chan, game::Str cu__noise, float cu__volume, float cu__distance, float cu__delay)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sound_delayed);
	int cu_snd;
	// if (!cu__delay)
	if (!QI (cu__delay))
	{
		// sound(cu_on, cu__chan, cu__noise, cu__volume, cu__distance);
		qc::sound (cu_on, cu__chan, cu__noise, cu__volume, cu__distance);
		// return;
		return;
	}
	// entity cu_snd = spawn();
	cu_snd = bi::spawn ().ofs ();
	// setorigin(cu_snd, cu_BoundsCenter(cu_on));
	QSETV (OFS_RETURN, qc::cu_BoundsCenter (cu_on));
	bi::setorigin (Ent (cu_snd), QV (OFS_RETURN));
	// cu_snd.noise = cu__noise;
	Ent (cu_snd).set (&qfields::noise, cu__noise);
	// cu_snd.volume = cu__volume;
	Ent (cu_snd).set (&qfields::volume, cu__volume);
	// cu_snd.distance = cu__distance;
	Ent (cu_snd).set (&qfields::distance, cu__distance);
	// cu_snd.style = cu__chan;
	Ent (cu_snd).set (&qfields::style, cu__chan);
	// cu_snd.think = cu_target_sound_use;
	Ent (cu_snd).set (&qfields::think, G->cu_target_sound_use);
	// cu_snd.count = 1; // remove after use
	Ent (cu_snd).set (&qfields::count, 1.0f);
	// cu_snd.nextthink = time + cu__delay;
	Ent (cu_snd).set (&qfields::nextthink, G->time + cu__delay);
	// }
}

// copper/cu_sound.qc:304
game::Str cu_target_sound_next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_next);
	float cu_r, t0;
	// if (self.cu_width == 0) return self.noise;
	if (self->cu_width == 0.0f)
	{
		return self->noise;
	}
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_r = self.lip;
		cu_r = self->lip;
		// while (cu_r == self.lip) // don't play the same sound twice
		for (;;)
		{
			frame.loop ();
			if (!(cu_r == self->lip))
				goto s811209;
			// self.lip = floor(random() * (self.cu_width + 0.98));
			F (OFS_RETURN) = qbi::random ();
			F (OFS_RETURN) = qbi::floor (F (OFS_RETURN) * (self->cu_width + 0.980000019f));
			self.set (&qfields::lip, F (OFS_RETURN));
		}
		// }
	}
	// self.lip = (self.lip + 1) % (self.cu_width + 1);
	F (OFS_RETURN) = qc::mod (self->lip + 1.0f, self->cu_width + 1.0f);
	self.set (&qfields::lip, F (OFS_RETURN));
	// switch(self.lip)
s811209:
	t0 = self->lip;
	switch (qcpp_case (t0))
	{
		// return self.noise;
		case 0:
			return self->noise;
		// return self.noise1;
		case 1:
			return self->noise1;
		// return self.noise2;
		case 2:
			return self->noise2;
		// return self.noise3;
		case 3:
			return self->noise3;
		// return self.noise4;
		case 4:
			return self->noise4;
        // switch(self.lip)
	}
	return self->noise;
}

// copper/cu_sound.qc:338
void cu_target_sound_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_find);
	float t1;
	int t0;
	// if (self.cu_buddy != world) return;
	if (self->cu_buddy != G->world)
	{
		return;
	}
	// if ((self.spawnflags & 2) && cu_activator.classname == "player")
	t0 = QI ((float)((int)self->spawnflags & (int)2.0f));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (E (G->cu_activator)->classname, qstr::player);
	}
	if (QF (t0) && t1)
	{
		// self.cu_buddy = cu_activator;
		self.set (&qfields::cu_buddy, G->cu_activator);
		// return;
		return;
	}
	// if (self.target != cu_string_null)
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		// self.cu_buddy = find(world, targetname, self.target);
		bi::find (G->world, fld::targetname, self->target);
		self.set (&qfields::cu_buddy, Ent (I (OFS_RETURN)));
		// if (!self.cu_buddy) self.cu_buddy = self;
		if (!self->cu_buddy)
		{
			self.set (&qfields::cu_buddy, self);
		}
		// return;
		return;
	}
	// self.cu_buddy = self;
	self.set (&qfields::cu_buddy, self);
	// }
}

// copper/cu_sound.qc:356
void cu_target_sound_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_go);
	int cu_snd;
	// string cu_snd = cu_target_sound_next();
	cu_snd = qc::cu_target_sound_next (self).id ();
	// if (self.delay > 0)
	if (self->delay > 0.0f)
	{
		// cu_sound_delayed(self.cu_buddy, self.style, cu_snd, self.volume, self.distance, self.delay);
		qc::cu_sound_delayed (self->cu_buddy, self->style, game::Str (cu_snd), self->volume, self->distance, self->delay);
		// return;
		return;
	}
	// sound(self.cu_buddy, self.style, cu_snd, self.volume, self.distance);
	qc::sound (self->cu_buddy, self->style, game::Str (cu_snd), self->volume, self->distance);
	// }
}

// copper/cu_sound.qc:368
void cu_target_sound_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_think);
	float t0;
	// cu_target_sound_go();
	qc::cu_target_sound_go (self);
	// if (self.count > 0)
	if (self->count > 0.0f)
	{
		// self.cu_cnt += 1;
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
		// if (self.cu_cnt == self.count)
		if (self->cu_cnt == self->count)
		{
			// self.cu_cnt = 0;
			self.set (&qfields::cu_cnt, 0.0f);
			// self.state = 0;
			self.set (&qfields::state, 0.0f);
			// return;
			return;
		}
		// self.nextthink = time + self.wait + random() * self.cu_rand;
	}
	t0 = G->time + self->wait;
	F (OFS_RETURN) = qbi::random ();
	t0 = t0 + (F (OFS_RETURN) * self->healamount);
	self.set (&qfields::nextthink, t0);
	// }
}

// copper/cu_sound.qc:384
void cu_target_sound_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_use);
	// cu_playercount_convert(count);
	qc::cu_playercount_convert (self, fld::count);
	// if (self.spawnflags & 4) // toggle
	if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.state = !self.state;
		self.set (&qfields::state, !self->state);
		// if (self.state)
		if (self->state != 0.0f)
		{
			// cu_target_sound_find();
			qc::cu_target_sound_find (self);
			// self.think = cu_target_sound_think;
			self.set (&qfields::think, G->cu_target_sound_think);
			// self.nextthink = time;
			self.set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// self.nextthink = 0;
		self.set (&qfields::nextthink, 0.0f);
		// self.cu_buddy = world;
		self.set (&qfields::cu_buddy, G->world);
		// return;
		return;
	}
	// if (self.count > 0)
	if (self->count > 0.0f)
	{
		// self.cu_cnt += 1;
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
		// if (self.cu_cnt == self.count)
		if (self->cu_cnt == self->count)
		{
			// cu_SUB_RemoveSoon();
			qc::cu_SUB_RemoveSoon (self);
		}
		// cu_target_sound_find();
	}
	qc::cu_target_sound_find (self);
	// cu_target_sound_go();
	qc::cu_target_sound_go (self);
	// self.cu_buddy = world;
	self.set (&qfields::cu_buddy, G->world);
	// }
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
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_sound_setup(1);
	qc::cu_sound_setup (self, 1.0f);
	// self.use = cu_target_sound_use;
	self.set (&qfields::use, G->cu_target_sound_use);
	// if ((self.style < 0) || (self.style > 7)) self.style = 0;
	t0 = QI (self->style < 0.0f);
	if (!t0)
	{
		t1 = self->style > 7.0f;
	}
	if (QF (t0) || t1)
	{
		self.set (&qfields::style, 0.0f);
	}
	// }
}

// copper/cu_sound.qc:469
void cu_target_music_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_music_use);
	// WriteByte(cu_MSG_ALL, cu_SVC_CDTRACK);
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	// WriteByte(cu_MSG_ALL, self.sounds);
	qc::WriteByte (to::everyone (), self->sounds);
	// WriteByte(cu_MSG_ALL, self.sounds);
	qc::WriteByte (to::everyone (), self->sounds);
	// *cu_cdtrack = self.sounds; // so it doesn't go silent after a reload
	QCPP_STOREP (G->cu_cdtrack, QI (self->sounds));
	// }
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
	// self.sounds = cu_zeroconvertdefault(self.sounds, 2);
	F (OFS_RETURN) = qc::cu_zeroconvertdefault (self->sounds, 2.0f);
	self.set (&qfields::sounds, F (OFS_RETURN));
	// self.use = cu_target_music_use;
	self.set (&qfields::use, G->cu_target_music_use);
	// }
}

// copper/cu_sound.qc:499
void cu_noise_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_noise_think);
	// self.nextthink = time + 0.5;
	self.set (&qfields::nextthink, G->time + 0.5f);
	// sound (self, 1, "enforcer/enfire.wav", 1, cu_ATTN_NORM);
	qc::sound (self, 1.0f, qstr::enforcer_enfire_wav, 1.0f, qk::ATTN_NORM);
	// sound (self, 2, "enforcer/enfstop.wav", 1, cu_ATTN_NORM);
	qc::sound (self, 2.0f, qstr::enforcer_enfstop_wav, 1.0f, qk::ATTN_NORM);
	// sound (self, 3, "enforcer/sight1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, 3.0f, qstr::enforcer_sight1_wav, 1.0f, qk::ATTN_NORM);
	// sound (self, 4, "enforcer/sight2.wav", 1, cu_ATTN_NORM);
	qc::sound (self, 4.0f, qstr::enforcer_sight2_wav, 1.0f, qk::ATTN_NORM);
	// sound (self, 5, "enforcer/sight3.wav", 1, cu_ATTN_NORM);
	qc::sound (self, 5.0f, qstr::enforcer_sight3_wav, 1.0f, qk::ATTN_NORM);
	// sound (self, 6, "enforcer/sight4.wav", 1, cu_ATTN_NORM);
	qc::sound (self, 6.0f, qstr::enforcer_sight4_wav, 1.0f, qk::ATTN_NORM);
	// sound (self, 7, "enforcer/pain1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, 7.0f, qstr::enforcer_pain1_wav, 1.0f, qk::ATTN_NORM);
	// }
}

// copper/cu_sound.qc:511
void cu_misc_noisemaker (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_noisemaker);
	float t0;
	// precache_sound2 ("enforcer/enfire.wav");
	bi::precache_sound2 (qstr::enforcer_enfire_wav);
	// precache_sound2 ("enforcer/enfstop.wav");
	bi::precache_sound2 (qstr::enforcer_enfstop_wav);
	// precache_sound2 ("enforcer/sight1.wav");
	bi::precache_sound2 (qstr::enforcer_sight1_wav);
	// precache_sound2 ("enforcer/sight2.wav");
	bi::precache_sound2 (qstr::enforcer_sight2_wav);
	// precache_sound2 ("enforcer/sight3.wav");
	bi::precache_sound2 (qstr::enforcer_sight3_wav);
	// precache_sound2 ("enforcer/sight4.wav");
	bi::precache_sound2 (qstr::enforcer_sight4_wav);
	// precache_sound2 ("enforcer/pain1.wav");
	bi::precache_sound2 (qstr::enforcer_pain1_wav);
	// precache_sound2 ("enforcer/pain2.wav");
	bi::precache_sound2 (qstr::enforcer_pain2_wav);
	// precache_sound2 ("enforcer/death1.wav");
	bi::precache_sound2 (qstr::enforcer_death1_wav);
	// precache_sound2 ("enforcer/idle1.wav");
	bi::precache_sound2 (qstr::enforcer_idle1_wav);
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random ();
	self.set (&qfields::nextthink, t0);
	// self.think = cu_noise_think;
	self.set (&qfields::think, G->cu_noise_think);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_sound_setup ()
{
	float* const qg = qcvm->globals;
	qc::cu_sound_setup (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ambient_setup ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_setup (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ambient_sound ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_sound (game::self ());
	QCPP_DONEG ();
}
void cu_ambient_suck_wind ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_suck_wind (game::self ());
	QCPP_DONEG ();
}
void cu_ambient_drone ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_drone (game::self ());
	QCPP_DONEG ();
}
void cu_ambient_flouro_buzz ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_flouro_buzz (game::self ());
	QCPP_DONEG ();
}
void cu_ambient_drip ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_drip (game::self ());
	QCPP_DONEG ();
}
void cu_ambient_comp_hum ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_comp_hum (game::self ());
	QCPP_DONEG ();
}
void cu_ambient_thunder ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_thunder (game::self ());
	QCPP_DONEG ();
}
void cu_ambient_light_buzz ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_light_buzz (game::self ());
	QCPP_DONEG ();
}
void cu_ambient_swamp1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_swamp1 (game::self ());
	QCPP_DONEG ();
}
void cu_ambient_swamp2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_ambient_swamp2 (game::self ());
	QCPP_DONEG ();
}
void cu_sound_delayed ()
{
	float* const qg = qcvm->globals;
	qc::cu_sound_delayed (Ent (I (OFS_PARM0)), F (OFS_PARM1), game::Str (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void cu_target_sound_next ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_target_sound_next (game::self ()).id ();
}
void cu_target_sound_find ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_sound_find (game::self ());
	QCPP_DONEG ();
}
void cu_target_sound_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_sound_go (game::self ());
	QCPP_DONEG ();
}
void cu_target_sound_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_sound_think (game::self ());
	QCPP_DONEG ();
}
void cu_target_sound_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_sound_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_sound ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_sound (game::self ());
	QCPP_DONEG ();
}
void cu_target_music_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_music_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_music ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_music (game::self ());
	QCPP_DONEG ();
}
void cu_noise_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_noise_think (game::self ());
	QCPP_DONEG ();
}
void cu_misc_noisemaker ()
{
	float* const qg = qcvm->globals;
	qc::cu_misc_noisemaker (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
