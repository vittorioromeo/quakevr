// cu_sound.cpp -- the game code of QuakeC's copper/cu_sound.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int volume = 540;
constexpr int distance = 539;
constexpr int cu_width = 4331;
constexpr int noise = 101;
constexpr int style = 461;
constexpr int think = 44;
constexpr int count = 527;
constexpr int nextthink = 46;
constexpr int lip = 528;
constexpr int cu_buddy = 4340;
constexpr int targetname = 91;
constexpr int cu_cnt = 4334;
constexpr int state = 529;
constexpr int use = 43;
constexpr int sounds = 100;
} // namespace fld
namespace qb
{
constexpr int ambientsound = 50;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int precache_sound2 = 52;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_sound.qc:19
void cu_sound_setup (float cu_vol)
{
	QCPP_ENTERF(22662, 2);
	// if (!self.volume)
	if (!QI(E(G->self)->volume))
	{
		// self.volume = cu_vol;
		QSETF(G->self, fld::volume, 810973, cu_vol);
		// else
		// self.volume = cu_saturate(self.volume);
	}
	else
	{
		F(OFS_RETURN) = qc::cu_saturate(E(G->self)->volume);
		QSETF(G->self, fld::volume, 810978, F(OFS_RETURN));
		// if (!self.distance)
	}
	if (!QI(E(G->self)->distance))
	{
		// self.distance = cu_ATTN_STATIC;
		QSETF(G->self, fld::distance, 810982, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// else if (self.distance == 1) self.distance = cu_ATTN_IDLE;
	}
	else if (E(G->self)->distance == 1.0f)
	{
		QSETF(G->self, fld::distance, 810988, G->VR_ATT_DAGGER_);
		// else if (self.distance == 2) self.distance = cu_ATTN_NORM;
	}
	else if (E(G->self)->distance == 2.0f)
	{
		QSETF(G->self, fld::distance, 810994, G->TRUE_);
		// else if (self.distance == 3) self.distance = cu_ATTN_NONE;
	}
	else if (E(G->self)->distance == 3.0f)
	{
		QSETF(G->self, fld::distance, 811000, 0.0f);
	}
	// self.cu_width = 0;
	QSETF(G->self, fld::cu_width, 811002, 0.0f);
	// cu_precache_sound_safe(self.noise);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise)));
	// if (self.noise1 == cu_string_null) return;
	if (QCPP_SEQ(E(G->self)->noise1, G->cu_string_null))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_sound_safe(self.noise1);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise1)));
	// self.cu_width++;
	QSETF(G->self, fld::cu_width, 811014, E(G->self)->cu_width + 1.0f);
	// if (self.noise2 == cu_string_null) return;
	if (QCPP_SEQ(E(G->self)->noise2, G->cu_string_null))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_sound_safe(self.noise2);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise2)));
	// self.cu_width++;
	QSETF(G->self, fld::cu_width, 811024, E(G->self)->cu_width + 1.0f);
	// if (self.noise3 == cu_string_null) return;
	if (QCPP_SEQ(E(G->self)->noise3, G->cu_string_null))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_sound_safe(self.noise3);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise3)));
	// self.cu_width++;
	QSETF(G->self, fld::cu_width, 811034, E(G->self)->cu_width + 1.0f);
	// if (self.noise4 == cu_string_null) return;
	if (QCPP_SEQ(E(G->self)->noise4, G->cu_string_null))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_sound_safe(self.noise4);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise4)));
	// self.cu_width++;
	QSETF(G->self, fld::cu_width, 811044, E(G->self)->cu_width + 1.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_sound.qc:52
void cu_ambient_setup (float cu_vol)
{
	QCPP_ENTERF(22663, 2);
	// cu_sound_setup(cu_vol);
	qc::cu_sound_setup(cu_vol);
	// ambientsound (self.origin, self.noise, self.volume, self.distance);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QF(E(G->self)->noise), E(G->self)->volume, E(G->self)->distance);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22664, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise == cu_string_null)
	if (QCPP_SEQ(E(G->self)->noise, G->cu_string_null))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_ambient_setup(1);
	qc::cu_ambient_setup(1.0f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22665, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/suck1.wav";
	QSETI(G->self, fld::noise, 811070, QSTR(56744, "ambience/suck1.wav"));
	// cu_ambient_setup(1);
	qc::cu_ambient_setup(1.0f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22666, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/drone6.wav";
	QSETI(G->self, fld::noise, 811079, QSTR(56745, "ambience/drone6.wav"));
	// cu_ambient_setup(0.55);
	qc::cu_ambient_setup(0.550000012f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22667, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/buzz1.wav";
	QSETI(G->self, fld::noise, 811088, QSTR(56717, "ambience/buzz1.wav"));
	// cu_ambient_setup(1);
	qc::cu_ambient_setup(1.0f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22668, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/drip1.wav";
	QSETI(G->self, fld::noise, 811097, QSTR(56746, "ambience/drip1.wav"));
	// cu_ambient_setup(0.75);
	qc::cu_ambient_setup(0.75f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22669, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/comp1.wav";
	QSETI(G->self, fld::noise, 811106, QSTR(56747, "ambience/comp1.wav"));
	// cu_ambient_setup(1);
	qc::cu_ambient_setup(1.0f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22670, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/thunder1.wav";
	QSETI(G->self, fld::noise, 811115, QSTR(56748, "ambience/thunder1.wav"));
	// cu_ambient_setup(0.5);
	qc::cu_ambient_setup(0.5f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22671, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/fl_hum1.wav";
	QSETI(G->self, fld::noise, 811124, QSTR(56716, "ambience/fl_hum1.wav"));
	// cu_ambient_setup(0.85);
	qc::cu_ambient_setup(0.850000024f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22672, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/swamp1.wav";
	QSETI(G->self, fld::noise, 811133, QSTR(56749, "ambience/swamp1.wav"));
	// cu_ambient_setup(0.75);
	qc::cu_ambient_setup(0.75f);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22673, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/swamp2.wav";
	QSETI(G->self, fld::noise, 811142, QSTR(56750, "ambience/swamp2.wav"));
	// cu_ambient_setup(0.5);
	qc::cu_ambient_setup(0.5f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_sound.qc:286
void cu_sound_delayed (int cu_on, float cu__chan, int cu__noise, float cu__volume, float cu__distance, float cu__delay)
{
	QCPP_ENTERF(22674, 1);
	int cu_snd;
	// if (!cu__delay)
	if (!QI(cu__delay))
	{
		// sound(cu_on, cu__chan, cu__noise, cu__volume, cu__distance);
		qc::sound(cu_on, cu__chan, cu__noise, cu__volume, cu__distance);
		// return;
		QCPP_LEAVE(); return;
	}
	// entity cu_snd = spawn();
	cu_snd = QBUILTINI(qb::spawn);
	// setorigin(cu_snd, cu_BoundsCenter(cu_on));
	QSETV(OFS_RETURN, qc::cu_BoundsCenter(cu_on));
	QBUILTIN(qb::setorigin, cu_snd, QV(OFS_RETURN));
	// cu_snd.noise = cu__noise;
	QSETI(cu_snd, fld::noise, 811162, cu__noise);
	// cu_snd.volume = cu__volume;
	QSETF(cu_snd, fld::volume, 811164, cu__volume);
	// cu_snd.distance = cu__distance;
	QSETF(cu_snd, fld::distance, 811166, cu__distance);
	// cu_snd.style = cu__chan;
	QSETF(cu_snd, fld::style, 811168, cu__chan);
	// cu_snd.think = cu_target_sound_use;
	QSETI(cu_snd, fld::think, 811170, G->cu_target_sound_use);
	// cu_snd.count = 1; // remove after use
	QSETF(cu_snd, fld::count, 811172, 1.0f);
	// cu_snd.nextthink = time + cu__delay;
	QSETF(cu_snd, fld::nextthink, 811175, G->time + cu__delay);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_sound.qc:304
int cu_target_sound_next ()
{
	QCPP_ENTERF(22675, 3);
	float cu_r, t0;
	// if (self.cu_width == 0) return self.noise;
	if (E(G->self)->cu_width == 0.0f)
	{
		return QRET(E(G->self)->noise);
	}
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_r = self.lip;
		cu_r = E(G->self)->lip;
		// while (cu_r == self.lip) // don't play the same sound twice
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(cu_r == E(G->self)->lip)) goto s811209;
			// self.lip = floor(random() * (self.cu_width + 0.98));
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::floor(F(OFS_RETURN) * (E(G->self)->cu_width + 0.980000019f));
			QSETF(G->self, fld::lip, 811196, F(OFS_RETURN));
		}
		// }
	}
	// self.lip = (self.lip + 1) % (self.cu_width + 1);
	F(OFS_RETURN) = qc::mod(E(G->self)->lip + 1.0f, E(G->self)->cu_width + 1.0f);
	QSETF(G->self, fld::lip, 811207, F(OFS_RETURN));
	// switch(self.lip)
s811209:
	t0 = E(G->self)->lip;
	goto s811221;
	// return self.noise;
s811211:
	QCPP_LOOP(2);
	return QRET(E(G->self)->noise);
	// return self.noise1;
s811213:
	QCPP_LOOP(2);
	return QRET(E(G->self)->noise1);
	// return self.noise2;
s811215:
	QCPP_LOOP(2);
	return QRET(E(G->self)->noise2);
	// return self.noise3;
s811217:
	QCPP_LOOP(2);
	return QRET(E(G->self)->noise3);
	// return self.noise4;
s811219:
	QCPP_LOOP(2);
	return QRET(E(G->self)->noise4);
	// switch(self.lip)
s811221:
	if (!(t0 != 0.0f)) goto s811211;
	if (t0 == 1.0f) goto s811213;
	if (t0 == 2.0f) goto s811215;
	if (t0 == 3.0f) goto s811217;
	if (t0 == 4.0f) goto s811219;
	// return self.noise;
	return QRET(E(G->self)->noise);
}

// copper/cu_sound.qc:338
void cu_target_sound_find ()
{
	QCPP_ENTERF(22676, 3);
	float t1;
	int t0;
	// if (self.cu_buddy != world) return;
	if (E(G->self)->cu_buddy != G->world)
	{
		QCPP_LEAVE(); return;
	}
	// if ((self.spawnflags & 2) && cu_activator.classname == "player")
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)2.0f));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->cu_activator)->classname, QSTR(53483, "player"));
	}
	if (QF(t0) && t1)
	{
		// self.cu_buddy = cu_activator;
		QSETI(G->self, fld::cu_buddy, 811245, G->cu_activator);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
	{
		// self.cu_buddy = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::cu_buddy, 811255, I(OFS_RETURN));
		// if (!self.cu_buddy) self.cu_buddy = self;
		if (!E(G->self)->cu_buddy)
		{
			QSETI(G->self, fld::cu_buddy, 811259, G->self);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_buddy = self;
	QSETI(G->self, fld::cu_buddy, 811262, G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_sound.qc:356
void cu_target_sound_go ()
{
	QCPP_ENTERF(22677, 1);
	int cu_snd;
	// string cu_snd = cu_target_sound_next();
	cu_snd = qc::cu_target_sound_next();
	// if (self.delay > 0)
	if (E(G->self)->delay > 0.0f)
	{
		// cu_sound_delayed(self.cu_buddy, self.style, cu_snd, self.volume, self.distance, self.delay);
		qc::cu_sound_delayed(QI(QF(E(G->self)->cu_buddy)), E(G->self)->style, cu_snd, E(G->self)->volume, E(G->self)->distance, E(G->self)->delay);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self.cu_buddy, self.style, cu_snd, self.volume, self.distance);
	qc::sound(QI(QF(E(G->self)->cu_buddy)), E(G->self)->style, cu_snd, E(G->self)->volume, E(G->self)->distance);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_sound.qc:368
void cu_target_sound_think ()
{
	QCPP_ENTERF(22678, 1);
	float t0;
	// cu_target_sound_go();
	qc::cu_target_sound_go();
	// if (self.count > 0)
	if (E(G->self)->count > 0.0f)
	{
		// self.cu_cnt += 1;
		QSETF(G->self, fld::cu_cnt, 811291, E(G->self)->cu_cnt + 1.0f);
		// if (self.cu_cnt == self.count)
		if (E(G->self)->cu_cnt == E(G->self)->count)
		{
			// self.cu_cnt = 0;
			QSETF(G->self, fld::cu_cnt, 811297, 0.0f);
			// self.state = 0;
			QSETF(G->self, fld::state, 811299, 0.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.nextthink = time + self.wait + random() * self.cu_rand;
	}
	t0 = G->time + E(G->self)->wait;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->healamount);
	QSETF(G->self, fld::nextthink, 811308, t0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_sound.qc:384
void cu_target_sound_use ()
{
	QCPP_ENTERF(22679, 2);
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.spawnflags & 4) // toggle
	if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.state = !self.state;
		QSETF(G->self, fld::state, 811319, !E(G->self)->state);
		// if (self.state)
		if (E(G->self)->state != 0.0f)
		{
			// cu_target_sound_find();
			qc::cu_target_sound_find();
			// self.think = cu_target_sound_think;
			QSETI(G->self, fld::think, 811325, G->cu_target_sound_think);
			// self.nextthink = time;
			QSETF(G->self, fld::nextthink, 811327, G->time);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.nextthink = 0;
		QSETF(G->self, fld::nextthink, 811330, 0.0f);
		// self.cu_buddy = world;
		QSETI(G->self, fld::cu_buddy, 811332, G->world);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.count > 0)
	if (E(G->self)->count > 0.0f)
	{
		// self.cu_cnt += 1;
		QSETF(G->self, fld::cu_cnt, 811340, E(G->self)->cu_cnt + 1.0f);
		// if (self.cu_cnt == self.count)
		if (E(G->self)->cu_cnt == E(G->self)->count)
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
	QSETI(G->self, fld::cu_buddy, 811349, G->world);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22680, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_sound_setup(1);
	qc::cu_sound_setup(1.0f);
	// self.use = cu_target_sound_use;
	QSETI(G->self, fld::use, 811354, G->cu_target_sound_use);
	// if ((self.style < 0) || (self.style > 7)) self.style = 0;
	t0 = QI(E(G->self)->style < 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->style > 7.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::style, 811363, 0.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_sound.qc:469
void cu_target_music_use ()
{
	QCPP_ENTERF(22681, 3);
	// WriteByte(cu_MSG_ALL, cu_SVC_CDTRACK);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte(cu_MSG_ALL, self.sounds);
	qc::WriteByte(G->VR_ATT_DAGGER_, E(G->self)->sounds);
	// WriteByte(cu_MSG_ALL, self.sounds);
	qc::WriteByte(G->VR_ATT_DAGGER_, E(G->self)->sounds);
	// *cu_cdtrack = self.sounds; // so it doesn't go silent after a reload
	QCPP_STOREP(G->cu_cdtrack, QI(E(G->self)->sounds));
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_music (0.5 0 0.6) (-12 -12 -12) (12 12 12)
play a cd track when triggered.

"sounds" track number. defaults to 2, the most badass one.
*/
// copper/cu_sound.qc:491
void cu_target_music ()
{
	QCPP_ENTERF(22682, 3);
	// self.sounds = cu_zeroconvertdefault(self.sounds, 2);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->sounds, 2.0f);
	QSETF(G->self, fld::sounds, 811381, F(OFS_RETURN));
	// self.use = cu_target_music_use;
	QSETI(G->self, fld::use, 811383, G->cu_target_music_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_sound.qc:499
void cu_noise_think ()
{
	QCPP_ENTERF(22683, 9);
	// self.nextthink = time + 0.5;
	QSETF(G->self, fld::nextthink, 811387, G->time + 0.5f);
	// sound (self, 1, "enforcer/enfire.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, 1.0f, QSTR(55589, "enforcer/enfire.wav"), 1.0f, G->TRUE_);
	// sound (self, 2, "enforcer/enfstop.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, 2.0f, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->TRUE_);
	// sound (self, 3, "enforcer/sight1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, 3.0f, QSTR(53647, "enforcer/sight1.wav"), 1.0f, G->TRUE_);
	// sound (self, 4, "enforcer/sight2.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, 4.0f, QSTR(53648, "enforcer/sight2.wav"), 1.0f, G->TRUE_);
	// sound (self, 5, "enforcer/sight3.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, 5.0f, QSTR(53649, "enforcer/sight3.wav"), 1.0f, G->TRUE_);
	// sound (self, 6, "enforcer/sight4.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, 6.0f, QSTR(53650, "enforcer/sight4.wav"), 1.0f, G->TRUE_);
	// sound (self, 7, "enforcer/pain1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, 7.0f, QSTR(55592, "enforcer/pain1.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_sound.qc:511
void cu_misc_noisemaker ()
{
	QCPP_ENTERF(22684, 2);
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
	QSETF(G->self, fld::nextthink, 811455, t0);
	// self.think = cu_noise_think;
	QSETI(G->self, fld::think, 811457, G->cu_noise_think);
	// }
	QCPP_LEAVE(); return;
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
