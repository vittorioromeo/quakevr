// hip_misc.cpp -- the game code of QuakeC's hip_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int state = 529;
constexpr int nextthink = 46;
constexpr int volume = 540;
constexpr int speed = 470;
constexpr int impulse = 68;
constexpr int use = 43;
constexpr int wait = 511;
constexpr int delay = 512;
constexpr int think = 44;
constexpr int noise = 101;
constexpr int targetname = 91;
constexpr int classname = 28;
constexpr int view_ofs = 62;
constexpr int v_angle = 70;
constexpr int angles = 19;
constexpr int mangle = 497;
constexpr int fixangle = 69;
constexpr int trigger_field = 513;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int origin = 10;
constexpr int oldorigin = 13;
} // namespace fld
namespace qb
{
constexpr int precache_sound = 18;
constexpr int ambientsound = 50;
constexpr int localcmd = 39;
constexpr int WriteVec3 = 273;
constexpr int find = 17;
constexpr int error = 9;
constexpr int setorigin = 3;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// hip_misc.qc:8
void play_sound_use ()
{
	QCPP_ENTERF(6550, 4);
	// if(self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// if(self.state == 0)
		if (E(G->self)->state == 0.0f)
		{
			// self.state = 1;
			QSETF(G->self, fld::state, 368456, 1.0f);
			// sound(self, self.impulse, self.noise, self.volume, self.speed);
			qc::sound(G->self, E(G->self)->impulse, QI(QF(E(G->self)->noise)), E(G->self)->volume, E(G->self)->speed);
			// else
			goto s368480;
		}
		// self.state = 0;
		QSETF(G->self, fld::state, 368465, 0.0f);
		// sound(self, self.impulse, "misc/null.wav", self.volume, self.speed);
		qc::sound(G->self, E(G->self)->impulse, QSTR(54326, "misc/null.wav"), E(G->self)->volume, E(G->self)->speed);
		// };
		QCPP_LEAVE(); return;
	}
	// sound(self, self.impulse, self.noise, self.volume, self.speed);
	qc::sound(G->self, E(G->self)->impulse, QI(QF(E(G->self)->noise)), E(G->self)->volume, E(G->self)->speed);
	// };
s368480:
	QCPP_LEAVE(); return;
}

// hip_misc.qc:29
void PlaySoundThink ()
{
	QCPP_ENTERF(6551, 2);
	float t, t0;
	// t = self.wait * random();
	t0 = E(G->self)->wait;
	t = t0 * qbi::random();
	// if(t < self.delay)
	if (t < E(G->self)->delay)
	{
		// t = self.delay;
		t = E(G->self)->delay;
	}
	// self.nextthink = time + t;
	QSETF(G->self, fld::nextthink, 368489, G->time + t);
	// play_sound_use();
	qc::play_sound_use();
	// };
	QCPP_LEAVE(); return;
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
void play_sound_triggered ()
{
	QCPP_ENTERF(6552, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/null.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62123, "sound/misc/null.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound("misc/null.wav");
	QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
	// if(self.volume == 0)
	if (E(G->self)->volume == 0.0f)
	{
		// self.volume = 1;
		QSETF(G->self, fld::volume, 368511, 1.0f);
	}
	// if(self.speed == 0)
	if (E(G->self)->speed == 0.0f)
	{
		// self.speed = 1;
		QSETF(G->self, fld::speed, 368516, 1.0f);
	}
	// if(self.speed == -1)
	if (E(G->self)->speed == -1.0f)
	{
		// self.speed = 0;
		QSETF(G->self, fld::speed, 368521, 0.0f);
	}
	// if(self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// if(self.impulse == 0)
		if (E(G->self)->impulse == 0.0f)
		{
			// self.impulse = 7;
			QSETF(G->self, fld::impulse, 368530, 7.0f);
		}
		// self.use = play_sound_use;
	}
	QSETI(G->self, fld::use, 368532, G->play_sound_use);
	// };
	QCPP_LEAVE(); return;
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
void play_sound ()
{
	QCPP_ENTERF(6553, 5);
	float t, t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/null.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62123, "sound/misc/null.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// play_sound_triggered();
	qc::play_sound_triggered();
	// if(self.wait == 0)
	if (E(G->self)->wait == 0.0f)
	{
		// self.wait = 20;
		QSETF(G->self, fld::wait, 368550, 20.0f);
	}
	// if(self.delay == 0)
	if (E(G->self)->delay == 0.0f)
	{
		// self.delay = 2;
		QSETF(G->self, fld::delay, 368555, 2.0f);
	}
	// self.think = PlaySoundThink;
	QSETI(G->self, fld::think, 368557, G->PlaySoundThink);
	// t = self.wait * random();
	t0 = E(G->self)->wait;
	t = t0 * qbi::random();
	// if(t < self.delay)
	if (t < E(G->self)->delay)
	{
		// t = self.delay;
		t = E(G->self)->delay;
	}
	// self.nextthink = time + t;
	QSETF(G->self, fld::nextthink, 368567, G->time + t);
	// };
	QCPP_LEAVE(); return;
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
void random_thunder ()
{
	QCPP_ENTERF(6554, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/null.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62123, "sound/misc/null.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/thunder1.wav";
	QSETI(G->self, fld::noise, 368581, QSTR(56748, "ambience/thunder1.wav"));
	// play_sound();
	qc::play_sound();
	// self.impulse = 6;
	QSETF(G->self, fld::impulse, 368584, 6.0f);
	// };
	QCPP_LEAVE(); return;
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
void random_thunder_triggered ()
{
	QCPP_ENTERF(6555, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/null.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62123, "sound/misc/null.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.noise = "ambience/thunder1.wav";
	QSETI(G->self, fld::noise, 368598, QSTR(56748, "ambience/thunder1.wav"));
	// play_sound_triggered();
	qc::play_sound_triggered();
	// self.impulse = 6;
	QSETF(G->self, fld::impulse, 368601, 6.0f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_humming (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:140
void ambient_humming ()
{
	QCPP_ENTERF(6556, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/humming.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62137, "sound/ambient/humming.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.volume==0)
	if (E(G->self)->volume == 0.0f)
	{
		// self.volume = 0.5;
		QSETF(G->self, fld::volume, 368618, 0.5f);
	}
	// precache_sound("ambient/humming.wav");
	QBUILTIN(qb::precache_sound, QSTR(62138, "ambient/humming.wav"));
	// ambientsound(self.origin, "ambient/humming.wav", self.volume, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(62138, "ambient/humming.wav"), E(G->self)->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_rushing (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:153
void ambient_rushing ()
{
	QCPP_ENTERF(6557, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/rushing.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62139, "sound/ambient/rushing.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.volume==0)
	if (E(G->self)->volume == 0.0f)
	{
		// self.volume = 0.5;
		QSETF(G->self, fld::volume, 368642, 0.5f);
	}
	// precache_sound("ambient/rushing.wav");
	QBUILTIN(qb::precache_sound, QSTR(62140, "ambient/rushing.wav"));
	// ambientsound(self.origin, "ambient/rushing.wav", self.volume, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(62140, "ambient/rushing.wav"), E(G->self)->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_running_water (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:166
void ambient_running_water ()
{
	QCPP_ENTERF(6558, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/runwater.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62141, "sound/ambient/runwater.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.volume==0)
	if (E(G->self)->volume == 0.0f)
	{
		// self.volume = 0.5;
		QSETF(G->self, fld::volume, 368666, 0.5f);
	}
	// precache_sound("ambient/runwater.wav");
	QBUILTIN(qb::precache_sound, QSTR(62142, "ambient/runwater.wav"));
	// ambientsound(self.origin, "ambient/runwater.wav", self.volume, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(62142, "ambient/runwater.wav"), E(G->self)->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_fan_blowing (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:179
void ambient_fan_blowing ()
{
	QCPP_ENTERF(6559, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/fanblow.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62143, "sound/ambient/fanblow.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.volume==0)
	if (E(G->self)->volume == 0.0f)
	{
		// self.volume = 0.5;
		QSETF(G->self, fld::volume, 368690, 0.5f);
	}
	// precache_sound("ambient/fanblow.wav");
	QBUILTIN(qb::precache_sound, QSTR(62144, "ambient/fanblow.wav"));
	// ambientsound(self.origin, "ambient/fanblow.wav", self.volume, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(62144, "ambient/fanblow.wav"), E(G->self)->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_waterfall (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:192
void ambient_waterfall ()
{
	QCPP_ENTERF(6560, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/waterfal.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62145, "sound/ambient/waterfal.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.volume==0)
	if (E(G->self)->volume == 0.0f)
	{
		// self.volume = 0.5;
		QSETF(G->self, fld::volume, 368714, 0.5f);
	}
	// precache_sound("ambient/waterfal.wav");
	QBUILTIN(qb::precache_sound, QSTR(62146, "ambient/waterfal.wav"));
	// ambientsound(self.origin, "ambient/waterfal.wav", self.volume, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(62146, "ambient/waterfal.wav"), E(G->self)->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_riftpower (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
  "volume" how loud it should be (0.5 is default)
*/
// hip_misc.qc:205
void ambient_riftpower ()
{
	QCPP_ENTERF(6561, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/ambient/riftpowr.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62147, "sound/ambient/riftpowr.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.volume==0)
	if (E(G->self)->volume == 0.0f)
	{
		// self.volume = 0.5;
		QSETF(G->self, fld::volume, 368738, 0.5f);
	}
	// precache_sound("ambient/riftpowr.wav");
	QBUILTIN(qb::precache_sound, QSTR(62148, "ambient/riftpowr.wav"));
	// ambientsound(self.origin, "ambient/riftpowr.wav", self.volume, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(62148, "ambient/riftpowr.wav"), E(G->self)->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_command (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
 Stuffs a command into the console to allow map designers
 to set server variables.

 "message" is the command to send to the console.
*/
// hip_misc.qc:223
void info_command ()
{
	QCPP_ENTERF(6562, 3);
	// if(self.message != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->message, I(616))))
	{
		// localcmd(self.message);
		QBUILTIN(qb::localcmd, QF(E(G->self)->message));
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_misc.qc:230
void effect_teleport_use ()
{
	QCPP_ENTERF(6563, 3);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->SVC_TEMPENTITY_;
	QCPP_CALL(368756, 2, qct::WriteByte);
	// WriteByte(MSG_BROADCAST, TE_TELEPORT);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->IID_WETSUIT_;
	QCPP_CALL(368759, 2, qct::WriteByte);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QSETV(OFS_PARM1, E(G->self)->origin);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_BUILTIN(368762, 2, 273); // WriteVec3
	// sound(self, CHAN_VOICE, "misc/r_tele1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(56854, "misc/r_tele1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(368768, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED effect_teleport (0.3 0.1 0.6) (-8 -8 -8) (8 8 8)
 Create a teleport effect when triggered
*/
// hip_misc.qc:243
void effect_teleport ()
{
	QCPP_ENTERF(6564, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/misc/r_tele1.wav", "", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62149, "sound/misc/r_tele1.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_sound("misc/r_tele1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56854, "misc/r_tele1.wav"));
	// self.use = effect_teleport_use;
	QSETI(G->self, fld::use, 368783, G->effect_teleport_use);
	// };
	QCPP_LEAVE(); return;
}

// hip_misc.qc:432
void UpdateCamera (int me, int camera)
{
	QCPP_ENTERF(6565, 4);
	// msg_entity = me;                         // target of message
	G->msg_entity = me;
	// WriteByte(MSG_ONE, SVC_UPDATEENTITY|15); // 0x80|1|2|4|8
	qc::WriteByte(G->TRUE_, 143.0f);
	// WriteByte(MSG_ONE, 64); // 0x40
	qc::WriteByte(G->TRUE_, 64.0f);
	// WriteEntity(MSG_ONE, camera);
	qc::WriteEntity(G->TRUE_, camera);
	// WriteVec3(MSG_ONE, camera.origin);
	QBUILTIN(qb::WriteVec3, G->TRUE_, E(camera)->origin);
	// };
	QCPP_LEAVE(); return;
}

// hip_misc.qc:456
void effect_finale_use ()
{
	QCPP_ENTERF(6566, 3);
	int pos, pl, targ;
	glm::vec3 v0;
	// if(self.state == 1)
	if (E(G->self)->state == 1.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = 1;
	QSETF(G->self, fld::state, 368804, 1.0f);
	// pos = find(world, targetname, self.target);
	pos = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// if(!pos)
	if (!pos)
	{
		// error ("no target in finale");
		QBUILTIN(qb::error, QSTR(62150, "no target in finale"));
	}
	// WriteByte(MSG_ALL, SVC_CUTSCENE);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_PLASMA_GUN_);
	// WriteString (MSG_ALL, "");
	qc::WriteString(G->VR_ATT_DAGGER_, QSTR(53425, ""));
	// if(!(self.spawnflags & 2))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)2.0f)))
	{
		// if(self.spawnflags & 1)
		if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
		{
			// pl = VR_Player();
			pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
			// targ = find(world, targetname, self.mdl);
			targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->mdl));
			// become_decoy(targ.target, pl.origin);
			qc::become_decoy(QI(QF(E(targ)->target)), E(pl)->origin);
			// else
			// targ = find(world, targetname, self.mdl);
		}
		else
		{
			targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->mdl));
			// become_decoy(targ.target, targ.origin);
			qc::become_decoy(QI(QF(E(targ)->target)), E(targ)->origin);
			// pl = VR_Player();
		}
	}
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(pl != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(pl != G->world)) break;
		// pl.view_ofs = '0 0 0';
		QSETV3(pl, fld::view_ofs, 368856, glm::vec3(0.0f, 0.0f, 0.0f));
		// pl.angles = other.v_angle = pos.mangle;
		v0 = E(pos)->mangle;
		QSETV3(G->other, fld::v_angle, 368859, v0);
		QSETV3(pl, fld::angles, 368861, v0);
		// pl.mangle = pos.mangle;
		QSETV3(pl, fld::mangle, 368864, E(pos)->mangle);
		// pl.fixangle = TRUE;     // turn this way immediately
		QSETF(pl, fld::fixangle, 368866, G->TRUE_);
		// pl.trigger_field = self;
		QSETI(pl, fld::trigger_field, 368868, G->self);
		// pl.nextthink = time + 0.5;
		QSETF(pl, fld::nextthink, 368871, G->time + 0.5f);
		// pl.takedamage = DAMAGE_NO;
		QSETF(pl, fld::takedamage, 368873, 0.0f);
		// pl.solid = SOLID_NOT;
		QSETF(pl, fld::solid, 368875, 0.0f);
		// pl.movetype = MOVETYPE_NONE;
		QSETF(pl, fld::movetype, 368877, 0.0f);
		// pl.modelindex = 0;
		QSETF(pl, fld::modelindex, 368879, 0.0f);
		// setorigin(pl, pos.origin);
		QBUILTIN(qb::setorigin, pl, E(pos)->origin);
		// pl.origin = pos.origin;
		QSETV3(pl, fld::origin, 368885, E(pos)->origin);
		// pl.oldorigin = pos.origin;
		QSETV3(pl, fld::oldorigin, 368888, E(pos)->origin);
		// UpdateCamera(pl,pl);
		qc::UpdateCamera(pl, pl);
		// UpdateCamera(pl,pl.trigger_field);
		qc::UpdateCamera(pl, QI(QF(E(pl)->trigger_field)));
		// pl = VR_NextPlayer(pl);
		pl = QBUILTINI(qb::find, pl, fld::classname, QSTR(53483, "player"));
	}
	// }
	// if(self.spawnfunction)
	if (E(G->self)->spawnfunction)
	{
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 368906, G->time + E(G->self)->wait);
		// self.think = self.spawnfunction;
		QSETI(G->self, fld::think, 368909, E(G->self)->spawnfunction);
	}
	// };
	QCPP_LEAVE(); return;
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
void effect_finale ()
{
	QCPP_ENTERF(6567, 2);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// setorigin(self,self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.angles = self.mangle;
	QSETV3(G->self, fld::angles, 368921, E(G->self)->mangle);
	// self.use = effect_finale_use;
	QSETI(G->self, fld::use, 368923, G->effect_finale_use);
	// self.state = 0;
	QSETF(G->self, fld::state, 368925, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_misc.qc:563
void info_startendtext_use ()
{
	QCPP_ENTERF(6568, 2);
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// ExitIntermission();
	QCPP_CALL(368929, 0, qct::ExitIntermission);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_startendtext (0.3 0.1 0.6) (-8 -8 -8) (8 8 8)
 start the end text
*/
// hip_misc.qc:573
void info_startendtext ()
{
	QCPP_ENTERF(6569, 3);
	// self.use = info_startendtext_use;
	QSETI(G->self, fld::use, 368931, G->info_startendtext_use);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void play_sound_use ()
{
	float *const qg = qcvm->globals;
	qc::play_sound_use ();
	QCPP_DONEG();
}
void PlaySoundThink ()
{
	float *const qg = qcvm->globals;
	qc::PlaySoundThink ();
	QCPP_DONEG();
}
void play_sound_triggered ()
{
	float *const qg = qcvm->globals;
	qc::play_sound_triggered ();
	QCPP_DONEG();
}
void play_sound ()
{
	float *const qg = qcvm->globals;
	qc::play_sound ();
	QCPP_DONEG();
}
void random_thunder ()
{
	float *const qg = qcvm->globals;
	qc::random_thunder ();
	QCPP_DONEG();
}
void random_thunder_triggered ()
{
	float *const qg = qcvm->globals;
	qc::random_thunder_triggered ();
	QCPP_DONEG();
}
void ambient_humming ()
{
	float *const qg = qcvm->globals;
	qc::ambient_humming ();
	QCPP_DONEG();
}
void ambient_rushing ()
{
	float *const qg = qcvm->globals;
	qc::ambient_rushing ();
	QCPP_DONEG();
}
void ambient_running_water ()
{
	float *const qg = qcvm->globals;
	qc::ambient_running_water ();
	QCPP_DONEG();
}
void ambient_fan_blowing ()
{
	float *const qg = qcvm->globals;
	qc::ambient_fan_blowing ();
	QCPP_DONEG();
}
void ambient_waterfall ()
{
	float *const qg = qcvm->globals;
	qc::ambient_waterfall ();
	QCPP_DONEG();
}
void ambient_riftpower ()
{
	float *const qg = qcvm->globals;
	qc::ambient_riftpower ();
	QCPP_DONEG();
}
void info_command ()
{
	float *const qg = qcvm->globals;
	qc::info_command ();
	QCPP_DONEG();
}
void effect_teleport_use ()
{
	float *const qg = qcvm->globals;
	qc::effect_teleport_use ();
	QCPP_DONEG();
}
void effect_teleport ()
{
	float *const qg = qcvm->globals;
	qc::effect_teleport ();
	QCPP_DONEG();
}
void UpdateCamera ()
{
	float *const qg = qcvm->globals;
	qc::UpdateCamera (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void effect_finale_use ()
{
	float *const qg = qcvm->globals;
	qc::effect_finale_use ();
	QCPP_DONEG();
}
void effect_finale ()
{
	float *const qg = qcvm->globals;
	qc::effect_finale ();
	QCPP_DONEG();
}
void info_startendtext_use ()
{
	float *const qg = qcvm->globals;
	qc::info_startendtext_use ();
	QCPP_DONEG();
}
void info_startendtext ()
{
	float *const qg = qcvm->globals;
	qc::info_startendtext ();
	QCPP_DONEG();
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
