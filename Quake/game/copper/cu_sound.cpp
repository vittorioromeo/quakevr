// cu_sound.cpp -- the game code of QuakeC's copper/cu_sound.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "gview/copper/cu_sound.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int ambientsound = 50;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int precache_sound2 = 52;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_sound.qc:19
void cu_sound_setup (float cu_vol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sound_setup, 2);
	const Ent self = game::self ();
	// if (!self.volume)
	if (!QI(self->volume))
	{
		// self.volume = cu_vol;
		self.set (&qfields::volume, cu_vol);
		// else
		// self.volume = cu_saturate(self.volume);
	}
	else
	{
		F(OFS_RETURN) = qc::cu_saturate(self->volume);
		self.set (&qfields::volume, F(OFS_RETURN));
		// if (!self.distance)
	}
	if (!QI(self->distance))
	{
		// self.distance = cu_ATTN_STATIC;
		self.set (&qfields::distance, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// else if (self.distance == 1) self.distance = cu_ATTN_IDLE;
	}
	else if (self->distance == 1.0f)
	{
		self.set (&qfields::distance, G->VR_ATT_DAGGER_);
		// else if (self.distance == 2) self.distance = cu_ATTN_NORM;
	}
	else if (self->distance == 2.0f)
	{
		self.set (&qfields::distance, G->TRUE_);
		// else if (self.distance == 3) self.distance = cu_ATTN_NONE;
	}
	else if (self->distance == 3.0f)
	{
		self.set (&qfields::distance, 0.0f);
	}
	// self.cu_width = 0;
	self.set (&qfields::cu_width, 0.0f);
	// cu_precache_sound_safe(self.noise);
	qc::cu_precache_sound_safe(QI(self->noise.bits ()));
	// if (self.noise1 == cu_string_null) return;
	if (QCPP_SEQ(self->noise1, G->cu_string_null))
	{
		return;
	}
	// cu_precache_sound_safe(self.noise1);
	qc::cu_precache_sound_safe(QI(self->noise1.bits ()));
	// self.cu_width++;
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	// if (self.noise2 == cu_string_null) return;
	if (QCPP_SEQ(self->noise2, G->cu_string_null))
	{
		return;
	}
	// cu_precache_sound_safe(self.noise2);
	qc::cu_precache_sound_safe(QI(self->noise2.bits ()));
	// self.cu_width++;
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	// if (self.noise3 == cu_string_null) return;
	if (QCPP_SEQ(self->noise3, G->cu_string_null))
	{
		return;
	}
	// cu_precache_sound_safe(self.noise3);
	qc::cu_precache_sound_safe(QI(self->noise3.bits ()));
	// self.cu_width++;
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	// if (self.noise4 == cu_string_null) return;
	if (QCPP_SEQ(self->noise4, G->cu_string_null))
	{
		return;
	}
	// cu_precache_sound_safe(self.noise4);
	qc::cu_precache_sound_safe(QI(self->noise4.bits ()));
	// self.cu_width++;
	self.set (&qfields::cu_width, self->cu_width + 1.0f);
	// }
}

// copper/cu_sound.qc:52
void cu_ambient_setup (float cu_vol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_setup, 2);
	const Ent self = game::self ();
	// cu_sound_setup(cu_vol);
	qc::cu_sound_setup(cu_vol);
	// ambientsound (self.origin, self.noise, self.volume, self.distance);
	QBUILTIN(qb::ambientsound, self->origin, self->noise.bits (), self->volume, self->distance);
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
void cu_ambient_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_sound, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (self.noise == cu_string_null)
	if (QCPP_SEQ(self->noise, G->cu_string_null))
	{
		// return;
		return;
	}
	// cu_ambient_setup(1);
	qc::cu_ambient_setup(1.0f);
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
void cu_ambient_suck_wind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_suck_wind, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.noise = "ambience/suck1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56744, "ambience/suck1.wav")));
	// cu_ambient_setup(1);
	qc::cu_ambient_setup(1.0f);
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
void cu_ambient_drone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_drone, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.noise = "ambience/drone6.wav";
	self.set (&qfields::noise, game::Str (QSTR(56745, "ambience/drone6.wav")));
	// cu_ambient_setup(0.55);
	qc::cu_ambient_setup(0.550000012f);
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
void cu_ambient_flouro_buzz ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_flouro_buzz, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.noise = "ambience/buzz1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56717, "ambience/buzz1.wav")));
	// cu_ambient_setup(1);
	qc::cu_ambient_setup(1.0f);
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
void cu_ambient_drip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_drip, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.noise = "ambience/drip1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56746, "ambience/drip1.wav")));
	// cu_ambient_setup(0.75);
	qc::cu_ambient_setup(0.75f);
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
void cu_ambient_comp_hum ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_comp_hum, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.noise = "ambience/comp1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56747, "ambience/comp1.wav")));
	// cu_ambient_setup(1);
	qc::cu_ambient_setup(1.0f);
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
void cu_ambient_thunder ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_thunder, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.noise = "ambience/thunder1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56748, "ambience/thunder1.wav")));
	// cu_ambient_setup(0.5);
	qc::cu_ambient_setup(0.5f);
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
void cu_ambient_light_buzz ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_light_buzz, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.noise = "ambience/fl_hum1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56716, "ambience/fl_hum1.wav")));
	// cu_ambient_setup(0.85);
	qc::cu_ambient_setup(0.850000024f);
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
void cu_ambient_swamp1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_swamp1, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.noise = "ambience/swamp1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56749, "ambience/swamp1.wav")));
	// cu_ambient_setup(0.75);
	qc::cu_ambient_setup(0.75f);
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
void cu_ambient_swamp2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ambient_swamp2, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.noise = "ambience/swamp2.wav";
	self.set (&qfields::noise, game::Str (QSTR(56750, "ambience/swamp2.wav")));
	// cu_ambient_setup(0.5);
	qc::cu_ambient_setup(0.5f);
	// }
}

// copper/cu_sound.qc:286
void cu_sound_delayed (int cu_on, float cu__chan, int cu__noise, float cu__volume, float cu__distance, float cu__delay)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sound_delayed, 1);
	int cu_snd;
	// if (!cu__delay)
	if (!QI(cu__delay))
	{
		// sound(cu_on, cu__chan, cu__noise, cu__volume, cu__distance);
		qc::sound(cu_on, cu__chan, cu__noise, cu__volume, cu__distance);
		// return;
		return;
	}
	// entity cu_snd = spawn();
	cu_snd = QBUILTINI(qb::spawn);
	// setorigin(cu_snd, cu_BoundsCenter(cu_on));
	QSETV(OFS_RETURN, qc::cu_BoundsCenter(cu_on));
	QBUILTIN(qb::setorigin, cu_snd, QV(OFS_RETURN));
	// cu_snd.noise = cu__noise;
	Ent (cu_snd).set (&qfields::noise, game::Str (cu__noise));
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
int cu_target_sound_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_next, 3);
	const Ent self = game::self ();
	float cu_r, t0;
	// if (self.cu_width == 0) return self.noise;
	if (self->cu_width == 0.0f)
	{
		return self->noise.id ();
	}
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_r = self.lip;
		cu_r = self->lip;
		// while (cu_r == self.lip) // don't play the same sound twice
		for (;;)
		{
			frame.loop (3);
			if (!(cu_r == self->lip)) goto s811209;
			// self.lip = floor(random() * (self.cu_width + 0.98));
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::floor(F(OFS_RETURN) * (self->cu_width + 0.980000019f));
			self.set (&qfields::lip, F(OFS_RETURN));
		}
		// }
	}
	// self.lip = (self.lip + 1) % (self.cu_width + 1);
	F(OFS_RETURN) = qc::mod(self->lip + 1.0f, self->cu_width + 1.0f);
	self.set (&qfields::lip, F(OFS_RETURN));
	// switch(self.lip)
s811209:
	t0 = self->lip;
	goto s811221;
	// return self.noise;
s811211:
	frame.loop (2);
	return self->noise.id ();
	// return self.noise1;
s811213:
	frame.loop (2);
	return self->noise1.id ();
	// return self.noise2;
s811215:
	frame.loop (2);
	return self->noise2.id ();
	// return self.noise3;
s811217:
	frame.loop (2);
	return self->noise3.id ();
	// return self.noise4;
s811219:
	frame.loop (2);
	return self->noise4.id ();
	// switch(self.lip)
s811221:
	if (!(t0 != 0.0f)) goto s811211;
	if (t0 == 1.0f) goto s811213;
	if (t0 == 2.0f) goto s811215;
	if (t0 == 3.0f) goto s811217;
	if (t0 == 4.0f) goto s811219;
	// return self.noise;
	return self->noise.id ();
}

// copper/cu_sound.qc:338
void cu_target_sound_find ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_find, 3);
	const Ent self = game::self ();
	float t1;
	int t0;
	// if (self.cu_buddy != world) return;
	if (self->cu_buddy != G->world)
	{
		return;
	}
	// if ((self.spawnflags & 2) && cu_activator.classname == "player")
	t0 = QI((float)((int)self->spawnflags & (int)2.0f));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->cu_activator)->classname, QSTR(53483, "player"));
	}
	if (QF(t0) && t1)
	{
		// self.cu_buddy = cu_activator;
		self.set (&qfields::cu_buddy, G->cu_activator);
		// return;
		return;
	}
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(self->target, G->cu_string_null)))
	{
		// self.cu_buddy = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
		self.set (&qfields::cu_buddy, Ent (I(OFS_RETURN)));
		// if (!self.cu_buddy) self.cu_buddy = self;
		if (!self->cu_buddy)
		{
			self.set (&qfields::cu_buddy, G->self);
		}
		// return;
		return;
	}
	// self.cu_buddy = self;
	self.set (&qfields::cu_buddy, G->self);
	// }
}

// copper/cu_sound.qc:356
void cu_target_sound_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_go, 1);
	const Ent self = game::self ();
	int cu_snd;
	// string cu_snd = cu_target_sound_next();
	cu_snd = qc::cu_target_sound_next();
	// if (self.delay > 0)
	if (self->delay > 0.0f)
	{
		// cu_sound_delayed(self.cu_buddy, self.style, cu_snd, self.volume, self.distance, self.delay);
		qc::cu_sound_delayed(QI(self->cu_buddy.bits ()), self->style, cu_snd, self->volume, self->distance, self->delay);
		// return;
		return;
	}
	// sound(self.cu_buddy, self.style, cu_snd, self.volume, self.distance);
	qc::sound(QI(self->cu_buddy.bits ()), self->style, cu_snd, self->volume, self->distance);
	// }
}

// copper/cu_sound.qc:368
void cu_target_sound_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_think, 1);
	const Ent self = game::self ();
	float t0;
	// cu_target_sound_go();
	qc::cu_target_sound_go();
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
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * self->healamount);
	self.set (&qfields::nextthink, t0);
	// }
}

// copper/cu_sound.qc:384
void cu_target_sound_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound_use, 2);
	const Ent self = game::self ();
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.spawnflags & 4) // toggle
	if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.state = !self.state;
		self.set (&qfields::state, !self->state);
		// if (self.state)
		if (self->state != 0.0f)
		{
			// cu_target_sound_find();
			qc::cu_target_sound_find();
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
			qc::cu_SUB_RemoveSoon();
		}
		// cu_target_sound_find();
	}
	qc::cu_target_sound_find();
	// cu_target_sound_go();
	qc::cu_target_sound_go();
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
void cu_target_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_sound, 2);
	const Ent self = game::self ();
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_sound_setup(1);
	qc::cu_sound_setup(1.0f);
	// self.use = cu_target_sound_use;
	self.set (&qfields::use, G->cu_target_sound_use);
	// if ((self.style < 0) || (self.style > 7)) self.style = 0;
	t0 = QI(self->style < 0.0f);
	if (!t0)
	{
		t1 = self->style > 7.0f;
	}
	if (QF(t0) || t1)
	{
		self.set (&qfields::style, 0.0f);
	}
	// }
}

// copper/cu_sound.qc:469
void cu_target_music_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_music_use, 3);
	const Ent self = game::self ();
	// WriteByte(cu_MSG_ALL, cu_SVC_CDTRACK);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte(cu_MSG_ALL, self.sounds);
	qc::WriteByte(G->VR_ATT_DAGGER_, self->sounds);
	// WriteByte(cu_MSG_ALL, self.sounds);
	qc::WriteByte(G->VR_ATT_DAGGER_, self->sounds);
	// *cu_cdtrack = self.sounds; // so it doesn't go silent after a reload
	QCPP_STOREP(G->cu_cdtrack, QI(self->sounds));
	// }
}

/*cu:QUAKED target_music (0.5 0 0.6) (-12 -12 -12) (12 12 12)
play a cd track when triggered.

"sounds" track number. defaults to 2, the most badass one.
*/
// copper/cu_sound.qc:491
void cu_target_music ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_music, 3);
	const Ent self = game::self ();
	// self.sounds = cu_zeroconvertdefault(self.sounds, 2);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(self->sounds, 2.0f);
	self.set (&qfields::sounds, F(OFS_RETURN));
	// self.use = cu_target_music_use;
	self.set (&qfields::use, G->cu_target_music_use);
	// }
}

// copper/cu_sound.qc:499
void cu_noise_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_noise_think, 9);
	const Ent self = game::self ();
	// self.nextthink = time + 0.5;
	self.set (&qfields::nextthink, G->time + 0.5f);
	// sound (self, 1, "enforcer/enfire.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), 1.0f, QSTR(55589, "enforcer/enfire.wav"), 1.0f, G->TRUE_);
	// sound (self, 2, "enforcer/enfstop.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), 2.0f, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->TRUE_);
	// sound (self, 3, "enforcer/sight1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), 3.0f, QSTR(53647, "enforcer/sight1.wav"), 1.0f, G->TRUE_);
	// sound (self, 4, "enforcer/sight2.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), 4.0f, QSTR(53648, "enforcer/sight2.wav"), 1.0f, G->TRUE_);
	// sound (self, 5, "enforcer/sight3.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), 5.0f, QSTR(53649, "enforcer/sight3.wav"), 1.0f, G->TRUE_);
	// sound (self, 6, "enforcer/sight4.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), 6.0f, QSTR(53650, "enforcer/sight4.wav"), 1.0f, G->TRUE_);
	// sound (self, 7, "enforcer/pain1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), 7.0f, QSTR(55592, "enforcer/pain1.wav"), 1.0f, G->TRUE_);
	// }
}

// copper/cu_sound.qc:511
void cu_misc_noisemaker ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_noisemaker, 2);
	const Ent self = game::self ();
	float t0;
	// precache_sound2 ("enforcer/enfire.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55589, "enforcer/enfire.wav"));
	// precache_sound2 ("enforcer/enfstop.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55590, "enforcer/enfstop.wav"));
	// precache_sound2 ("enforcer/sight1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53647, "enforcer/sight1.wav"));
	// precache_sound2 ("enforcer/sight2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53648, "enforcer/sight2.wav"));
	// precache_sound2 ("enforcer/sight3.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53649, "enforcer/sight3.wav"));
	// precache_sound2 ("enforcer/sight4.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53650, "enforcer/sight4.wav"));
	// precache_sound2 ("enforcer/pain1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55592, "enforcer/pain1.wav"));
	// precache_sound2 ("enforcer/pain2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55593, "enforcer/pain2.wav"));
	// precache_sound2 ("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55588, "enforcer/death1.wav"));
	// precache_sound2 ("enforcer/idle1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55591, "enforcer/idle1.wav"));
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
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
	float *const qg = qcvm->globals;
	qc::cu_sound_setup (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ambient_setup ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_setup (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ambient_sound ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_sound ();
	QCPP_DONEG();
}
void cu_ambient_suck_wind ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_suck_wind ();
	QCPP_DONEG();
}
void cu_ambient_drone ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_drone ();
	QCPP_DONEG();
}
void cu_ambient_flouro_buzz ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_flouro_buzz ();
	QCPP_DONEG();
}
void cu_ambient_drip ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_drip ();
	QCPP_DONEG();
}
void cu_ambient_comp_hum ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_comp_hum ();
	QCPP_DONEG();
}
void cu_ambient_thunder ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_thunder ();
	QCPP_DONEG();
}
void cu_ambient_light_buzz ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_light_buzz ();
	QCPP_DONEG();
}
void cu_ambient_swamp1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_swamp1 ();
	QCPP_DONEG();
}
void cu_ambient_swamp2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_ambient_swamp2 ();
	QCPP_DONEG();
}
void cu_sound_delayed ()
{
	float *const qg = qcvm->globals;
	qc::cu_sound_delayed (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
	QCPP_DONEG();
}
void cu_target_sound_next ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_target_sound_next ();
}
void cu_target_sound_find ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_sound_find ();
	QCPP_DONEG();
}
void cu_target_sound_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_sound_go ();
	QCPP_DONEG();
}
void cu_target_sound_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_sound_think ();
	QCPP_DONEG();
}
void cu_target_sound_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_sound_use ();
	QCPP_DONEG();
}
void cu_target_sound ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_sound ();
	QCPP_DONEG();
}
void cu_target_music_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_music_use ();
	QCPP_DONEG();
}
void cu_target_music ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_music ();
	QCPP_DONEG();
}
void cu_noise_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_noise_think ();
	QCPP_DONEG();
}
void cu_misc_noisemaker ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_noisemaker ();
	QCPP_DONEG();
}
} // namespace qct
