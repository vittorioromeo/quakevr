// cu_shooters.cpp -- the game code of QuakeC's copper/cu_shooters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_m_boss.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int enemy = 75;
constexpr int targetname = 91;
constexpr int touch = 42;
constexpr int cu_th_die = 4287;
constexpr int classname = 28;
constexpr int skin = 31;
constexpr int dmg = 518;
constexpr int cu_buddy = 4340;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int state = 529;
constexpr int volume = 540;
constexpr int use = 43;
constexpr int deathtype = 495;
constexpr int speed = 470;
constexpr int wait = 511;
constexpr int cu_nextmovesound = 4306;
constexpr int health = 48;
constexpr int count = 527;
constexpr int cu_attack_finished = 4290;
constexpr int movedir = 96;
constexpr int cu_strength = 4341;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
constexpr int particle = 42;
constexpr int ftos = 23;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_shooters.qc:35
void cu_spikeshooter_fire ()
{
	QCPP_ENTERF(22633, 3);
	float t0;
	int cu_e = I(77432); // (read before written on a path: the VM's slot)
	glm::vec3 cu_dir;
	// if (self.state) return;
	if (E(G->self)->state != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_SF_SHOOT_ACTIVATOR)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (!self.enemy)
		if (!E(G->self)->enemy)
		{
			// self.enemy = cu_activator;
			QSETI(G->self, fld::enemy, 809901, G->cu_activator);
		}
		// cu_dir = normalize(self.enemy.origin - self.origin);
		cu_dir = qbi::normalize(E(E(G->self)->enemy)->origin - E(G->self)->origin);
		// else
		// if (self.target != cu_string_null)
	}
	else
	{
		if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
		{
			// cu_e = find(world, targetname, self.target);
			cu_e = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		}
		// if (cu_e)
		if (cu_e)
		{
			// cu_dir = normalize(cu_BoundsCenter(cu_e) - self.origin);
			QSETV(OFS_RETURN, qc::cu_BoundsCenter(cu_e));
			cu_dir = qbi::normalize(QV(OFS_RETURN) - E(G->self)->origin);
			// else
			// cu_dir = self.movedir;
		}
		else
		{
			cu_dir = E(G->self)->movedir;
			// if (self.spawnflags & cu_SF_SHOOT_LASER)
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "enforcer/enfire.wav", self.volume, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55589, "enforcer/enfire.wav"), E(G->self)->volume, G->TRUE_);
		// cu_dprint5("shot from ", vtos(self.origin), " at ",vtos(cu_dir), "\n");
		QBUILTIN(qb::vtos, E(G->self)->origin);
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::vtos, cu_dir);
		qc::cu_dprint5(QSTR(76009, "shot from "), QI(t0), QSTR(53810, " at "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// cu_launch_laser (self.origin, cu_dir*600);
		qc::cu_launch_laser(E(G->self)->origin, cu_dir * 600.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.spawnflags & cu_SF_SHOOT_OGRENADE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "weapons/grenade.wav", self.volume, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56878, "weapons/grenade.wav"), E(G->self)->volume, G->TRUE_);
		// cu_e = cu_launch_grenade(self.origin, cu_dir * self.speed);
		cu_e = qc::cu_launch_grenade(E(G->self)->origin, cu_dir * E(G->self)->speed);
		// cu_e.touch = cu_OgreGrenadeTouch;
		QSETI(cu_e, fld::touch, 809969, G->cu_OgreGrenadeTouch);
		// cu_e.cu_th_die = cu_OgreGrenadeExplode;
		QSETI(cu_e, fld::cu_th_die, 809971, G->cu_OgreGrenadeExplode);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.spawnflags & cu_SF_SHOOT_ROCKET)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "weapons/sgun1.wav", self.volume, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56737, "weapons/sgun1.wav"), E(G->self)->volume, G->TRUE_);
		// cu_e = cu_launch_rocket(self.origin, cu_dir * 1000);
		cu_e = qc::cu_launch_rocket(E(G->self)->origin, cu_dir * 1000.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_VOICE, "weapons/spike2.wav", self.volume, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56731, "weapons/spike2.wav"), E(G->self)->volume, G->TRUE_);
	// cu_e = cu_launch_nail (self.origin, cu_dir * 500);
	cu_e = qc::cu_launch_nail(E(G->self)->origin, cu_dir * 500.0f);
	// if (self.spawnflags & cu_SF_SHOOT_SUPERSPIKE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_e.classname = "superspike";
		QSETI(cu_e, fld::classname, 810005, QSTR(76010, "superspike"));
		// cu_e.skin = 1;
		QSETF(cu_e, fld::skin, 810007, 1.0f);
		// cu_e.dmg = 18;
		QSETF(cu_e, fld::dmg, 810009, 18.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_shooters.qc:90
void cu_shooter_proxy_think ()
{
	QCPP_ENTERF(22634, 7);
	// self.cu_buddy.enemy = self.enemy;
	QSETI(E(G->self)->cu_buddy, fld::enemy, 810014, E(G->self)->enemy);
	// cu_SUB_CallAsSelf(cu_spikeshooter_fire,self.cu_buddy);
	qc::cu_SUB_CallAsSelf(G->cu_spikeshooter_fire, QI(QF(E(G->self)->cu_buddy)));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_shooters.qc:97
void cu_shooter_once_think ()
{
	QCPP_ENTERF(22635, 3);
	int cu_shooty;
	// if (self.nextthink)
	if (E(G->self)->nextthink != 0.0f)
	{
		// entity cu_shooty = spawn();
		cu_shooty = QBUILTINI(qb::spawn);
		// cu_shooty.cu_buddy = self;
		QSETI(cu_shooty, fld::cu_buddy, 810027, G->self);
		// cu_shooty.enemy = cu_activator;
		QSETI(cu_shooty, fld::enemy, 810029, G->cu_activator);
		// cu_shooty.think = cu_shooter_proxy_think;
		QSETI(cu_shooty, fld::think, 810031, G->cu_shooter_proxy_think);
		// cu_shooty.nextthink = time + self.delay;
		QSETF(cu_shooty, fld::nextthink, 810035, G->time + E(G->self)->delay);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.enemy = cu_activator;
	QSETI(G->self, fld::enemy, 810038, G->cu_activator);
	// self.think = cu_spikeshooter_fire;
	QSETI(G->self, fld::think, 810040, G->cu_spikeshooter_fire);
	// self.nextthink = time + self.delay;
	QSETF(G->self, fld::nextthink, 810044, G->time + E(G->self)->delay);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_shooters.qc:117
void cu_shooter_think ()
{
	QCPP_ENTERF(22636, 1);
	float t0, t1;
	// cu_spikeshooter_fire ();
	qc::cu_spikeshooter_fire();
	// self.nextthink = time + self.wait + self.cu_rand * random();
	t0 = G->time + E(G->self)->wait;
	t1 = E(G->self)->healamount;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 810054, t0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_shooters.qc:122
void cu_spikeshooter_use ()
{
	QCPP_ENTERF(22637, 1);
	// void() cu_spikeshooter_use = {cu_spikeshooter_fire();} // for id1 hacks
	QCPP_CALL(810057, 0, qct::cu_spikeshooter_fire);
	QCPP_LEAVE(); return;
}

// copper/cu_shooters.qc:124
void cu_shooter_use ()
{
	QCPP_ENTERF(22638, 7);
	// self.state = !(self.state);
	QSETF(G->self, fld::state, 810061, !E(G->self)->state);
	// if (self.state) return;
	if (E(G->self)->state != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.delay;
	QSETF(G->self, fld::nextthink, 810069, G->time + E(G->self)->delay);
	// self.enemy = cu_activator;
	QSETI(G->self, fld::enemy, 810071, G->cu_activator);
	// }
	QCPP_LEAVE(); return;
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
void cu_trap_spikeshooter ()
{
	QCPP_ENTERF(22639, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_SetMovedir ();
	qc::cu_SetMovedir();
	// self.volume = cu_zeroconvertdefault_saturate(self.volume, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault_saturate(E(G->self)->volume, 1.0f);
	QSETF(G->self, fld::volume, 810082, F(OFS_RETURN));
	// self.use = cu_shooter_once_think;
	QSETI(G->self, fld::use, 810084, G->cu_shooter_once_think);
	// if (self.spawnflags & (cu_SF_SHOOT_OGRENADE | cu_SF_SHOOT_ROCKET))
	if ((float)((int)E(G->self)->spawnflags & (int)12.0f) != 0.0f)
	{
		// if (self.deathtype == cu_string_null)
		if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
		{
			// self.deathtype = "blew up";
			QSETI(G->self, fld::deathtype, 810093, QSTR(76011, "blew up"));
		}
		// self.speed = cu_zeroconvertdefault(self.speed, 400);
		F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->speed, 400.0f);
		QSETF(G->self, fld::speed, 810098, F(OFS_RETURN));
	}
	// if (self.spawnflags & cu_SF_SHOOT_LASER)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.deathtype == cu_string_null)
		if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
		{
			// self.deathtype = "was blasted by a laser";
			QSETI(G->self, fld::deathtype, 810107, QSTR(76012, "was blasted by a laser"));
		}
		// precache_model2 ("progs/laser.mdl");
		QBUILTIN(qb::precache_model2, QSTR(55587, "progs/laser.mdl"));
		// precache_sound2 ("enforcer/enfire.wav");
		QBUILTIN(qb::precache_sound2, QSTR(55589, "enforcer/enfire.wav"));
		// precache_sound2 ("enforcer/enfstop.wav");
		QBUILTIN(qb::precache_sound2, QSTR(55590, "enforcer/enfstop.wav"));
		// }
		QCPP_LEAVE(); return;
	}
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was spiked";
		QSETI(G->self, fld::deathtype, 810119, QSTR(76013, "was spiked"));
	}
	// cu_precache_sound_safe ("weapons/spike2.wav");
	qc::cu_precache_sound_safe(QSTR(56731, "weapons/spike2.wav"));
	// }
	QCPP_LEAVE(); return;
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
void cu_trap_shooter ()
{
	QCPP_ENTERF(22640, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_trap_spikeshooter ();
	qc::cu_trap_spikeshooter();
	// if (self.targetname != cu_string_null) // start off if something targets us
	if (QI(QCPP_SNE(E(G->self)->targetname, G->cu_string_null)))
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 810132, 1.0f);
	}
	// self.use = cu_shooter_use;
	QSETI(G->self, fld::use, 810134, G->cu_shooter_use);
	// if (self.wait == 0)
	if (E(G->self)->wait == 0.0f)
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 810139, 1.0f);
	}
	// self.nextthink = self.nextthink + self.delay + self.wait + self.ltime;
	t0 = E(G->self)->nextthink + E(G->self)->delay;
	t0 = t0 + E(G->self)->wait;
	t0 = t0 + E(G->self)->ltime;
	QSETF(G->self, fld::nextthink, 810148, t0);
	// self.think = cu_shooter_think;
	QSETI(G->self, fld::think, 810150, G->cu_shooter_think);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_shooters.qc:215
void cu_trap_lightning_effect (glm::vec3 cu_tgt)
{
	QCPP_ENTERF(22641, 3);
	// WriteByte (cu_MSG_ALL, cu_SVC_TEMPENTITY);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_TEMPENTITY_);
	// if (self.cu_strength == 3)
	if (E(G->self)->cu_strength == 3.0f)
	{
		// WriteByte (cu_MSG_ALL, cu_TE_LIGHTNING3);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// else if (self.cu_strength == 2)
	}
	else if (E(G->self)->cu_strength == 2.0f)
	{
		// WriteByte (cu_MSG_ALL, cu_TE_LIGHTNING1);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->AID_LAVA_NAILS_);
		// else
		// WriteByte (cu_MSG_ALL, cu_TE_LIGHTNING2);
	}
	else
	{
		qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity (cu_MSG_ALL, self); WriteByte (cu_MSG_ALL, 0);
	}
	qc::WriteEntity(G->VR_ATT_DAGGER_, G->self);
	qc::WriteByte(G->VR_ATT_DAGGER_, 0.0f);
	// WriteCoord (cu_MSG_ALL, self.origin_x);
	qc::WriteCoord(G->VR_ATT_DAGGER_, E(G->self)->origin.x);
	// WriteCoord (cu_MSG_ALL, self.origin_y);
	qc::WriteCoord(G->VR_ATT_DAGGER_, E(G->self)->origin.y);
	// WriteCoord (cu_MSG_ALL, self.origin_z);
	qc::WriteCoord(G->VR_ATT_DAGGER_, E(G->self)->origin.z);
	// WriteCoord (cu_MSG_ALL, cu_tgt_x);
	qc::WriteCoord(G->VR_ATT_DAGGER_, cu_tgt.x);
	// WriteCoord (cu_MSG_ALL, cu_tgt_y);
	qc::WriteCoord(G->VR_ATT_DAGGER_, cu_tgt.y);
	// WriteCoord (cu_MSG_ALL, cu_tgt_z);
	qc::WriteCoord(G->VR_ATT_DAGGER_, cu_tgt.z);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_shooters.qc:241
void cu_trap_lightning_fire ()
{
	QCPP_ENTERF(22642, 3);
	float t2 = F(87873); // (read before written on a path: the VM's slot)
	float cu_i;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_last, cu_oself, t0;
	glm::vec3 cu_tgt, cu_org, cu_nudge;
	// float cu_i = 0;
	cu_i = 0.0f;
	// if (!self.enemy) // might already be activator
	if (!E(G->self)->enemy)
	{
		// self.enemy = cu_findunlockedtarget(self, world);
		I(OFS_RETURN) = qc::cu_findunlockedtarget(G->self, G->world);
		QSETI(G->self, fld::enemy, 810204, I(OFS_RETURN));
	}
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// if (self.target != cu_string_null || self.cu_target2 != cu_string_null ||
		t0 = QI(QCPP_SNE(E(G->self)->target, G->cu_string_null));
		if (!t0)
		{
			t1 = QI(QCPP_SNE(E(G->self)->cu_target2, G->cu_string_null));
		}
		t0 = QI(QF(t0) || QF(t1));
		if (!t0)
		{
			// self.cu_target3 != cu_string_null || self.cu_target4 != cu_string_null)
			t1 = QI(QCPP_SNE(E(G->self)->cu_target3, G->cu_string_null));
		}
		t0 = QI(QF(t0) || QF(t1));
		if (!t0)
		{
			t1 = QI(QCPP_SNE(E(G->self)->cu_target4, G->cu_string_null));
		}
		if (QF(t0) || QF(t1))
		{
			// return; // has targets, but none are unlocked
			QCPP_LEAVE(); return;
		}
		// cu_tgt = self.origin + self.movedir; // has no targets
		cu_tgt = E(G->self)->origin + E(G->self)->movedir;
		// else
		// cu_tgt = cu_BoundsCenter(self.enemy); // for aiming at trains or bobboes
	}
	else
	{
		cu_tgt = qc::cu_BoundsCenter(QI(QF(E(G->self)->enemy)));
		// cu_nudge = normalize(cu_tgt - self.origin) * 8;
	}
	cu_nudge = qbi::normalize(cu_tgt - E(G->self)->origin) * 8.0f;
	// if ( !(self.spawnflags & cu_SF_LSHOOT_ONESHOT) || self.cu_strength == 3)
	t0 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	if (!t0)
	{
		t1 = QI(E(G->self)->cu_strength == 3.0f);
	}
	if (QF(t0) || QF(t1))
	{
		// if (time >= self.cu_nextmovesound)
		if (G->time >= E(G->self)->cu_nextmovesound)
		{
			// sound (self, cu_CHAN_VOICE, "misc/power.wav", self.volume, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55499, "misc/power.wav"), E(G->self)->volume, G->TRUE_);
			// self.cu_nextmovesound = time + 1.2;
			t1 = QCPP_ADDRESS(G->self, fld::cu_nextmovesound, 810253);
			QCPP_STOREP(t1, QI(G->time + 1.20000005f));
		}
		// if (self.cu_strength == 1)
	}
	if (E(G->self)->cu_strength == 1.0f)
	{
		// cu_traceline2(self.origin, cu_tgt, self, 0); // hit one target and stop
		qc::cu_traceline2(E(G->self)->origin, cu_tgt, G->self, 0.0f);
		// cu_tgt = trace_endpos;
		cu_tgt = G->trace_endpos;
		// if (trace_ent.takedamage)
		if (E(G->trace_ent)->takedamage != 0.0f)
		{
			// cu_T_Damage(trace_ent, self, self, 10, cu_DMGTYPE_LIGHTNING);
			qc::cu_T_Damage(G->trace_ent, G->self, G->self, 10.0f, G->FL_MONSTER_);
			// particle (trace_endpos + cu_nudge, cu_nudge * -8, 225, 40);
			QBUILTIN(qb::particle, G->trace_endpos + cu_nudge, cu_nudge * -8.0f, 225.0f, 40.0f);
			// sound (trace_ent, cu_CHAN_BODY, "weapons/lhit.wav", 1, cu_ATTN_NORM);
			qc::sound(G->trace_ent, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
		}
		// else
		// cu_traceline2(self.origin, cu_tgt, self, cu_TRACE_NOMONSTERS);
	}
	else
	{
		qc::cu_traceline2(E(G->self)->origin, cu_tgt, G->self, G->TRUE_);
		// cu_tgt = trace_endpos;
		cu_tgt = G->trace_endpos;
		// if (!(self.spawnflags & cu_SF_LSHOOT_ONESHOT) ||  // always dmg on think in continuous mode
		t0 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
		if (!t0)
		{
			// (self.cu_strength == 2 && self.count == 3) || // dmg on first think only in oneshot mode
			t1 = QI(E(G->self)->cu_strength == 2.0f);
			if (t1)
			{
				t2 = E(G->self)->count == 3.0f;
			}
			t1 = QI(QF(t1) && t2);
		}
		t0 = QI(QF(t0) || QF(t1));
		if (!t0)
		{
			// self.cu_strength == 3 ) // fatbeam is instakill so do it either way
			t1 = QI(E(G->self)->cu_strength == 3.0f);
		}
		if (QF(t0) || QF(t1))
		{
			// cu_org = self.origin;
			cu_org = E(G->self)->origin;
			// cu_last = self;
			cu_last = G->self;
			// cu_i++;
s810311:
			QCPP_LOOP(6);
			cu_i = cu_i + 1.0f;
			// cu_traceline2(cu_org, cu_tgt, cu_last, 0);
			qc::cu_traceline2(cu_org, cu_tgt, cu_last, 0.0f);
			// if ( (trace_ent.solid != cu_SOLID_BBOX && trace_ent.solid != cu_SOLID_SLIDEBOX) &&
			t0 = QI(E(G->trace_ent)->solid != G->VR_ATT_DAGGER_);
			if (t0)
			{
				t1 = QI(E(G->trace_ent)->solid != G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			}
			t0 = QI(QF(t0) && QF(t1));
			if (t0)
			{
				// (!trace_ent.movetype || trace_ent.movetype == cu_MOVETYPE_PUSH) )
				t1 = QI(!E(G->trace_ent)->movetype);
				if (!t1)
				{
					t2 = E(G->trace_ent)->movetype == G->AID_PLASMA_;
				}
				t1 = QI(QF(t1) || t2);
			}
			if (QF(t0) && QF(t1))
			{
				// cu_i = 8;
				cu_i = 8.0f;
				// cu_tgt = trace_endpos;
				cu_tgt = G->trace_endpos;
			}
			// cu_org = trace_endpos + cu_nudge;
			cu_org = G->trace_endpos + cu_nudge;
			// if (trace_ent.takedamage)
			if (E(G->trace_ent)->takedamage != 0.0f)
			{
				// cu_last = trace_ent;
				cu_last = G->trace_ent;
				// if (self.cu_strength == 2)
				if (E(G->self)->cu_strength == 2.0f)
				{
					// cu_T_Damage(trace_ent, self, self, 30, cu_DMGTYPE_LIGHTNING);
					qc::cu_T_Damage(G->trace_ent, G->self, G->self, 30.0f, G->FL_MONSTER_);
					// particle (cu_org, cu_nudge * -8, 225, 120);
					QBUILTIN(qb::particle, cu_org, cu_nudge * -8.0f, 225.0f, 120.0f);
					// else
					// if (trace_ent.classname == "monster_boss" || trace_ent.classname == "monster_oldone")
				}
				else
				{
					t0 = QI(QCPP_SEQ(E(G->trace_ent)->classname, QSTR(53517, "monster_boss")));
					if (!t0)
					{
						t1 = QI(QCPP_SEQ(E(G->trace_ent)->classname, QSTR(53858, "monster_oldone")));
					}
					if (QF(t0) || QF(t1))
					{
						// if (self.count == 10) // first tic only so we don't melt the boss
						if (E(G->self)->count == 10.0f)
						{
							// if (trace_ent.classname == "monster_boss")
							if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(53517, "monster_boss")))
							{
								// cu_T_Damage (trace_ent, self, self, 1000, cu_DMGTYPE_LIGHTNING);
								qc::cu_T_Damage(G->trace_ent, G->self, G->self, 1000.0f, G->FL_MONSTER_);
								// else if (trace_ent.classname == "monster_oldone")
							}
							else if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(53858, "monster_oldone")))
							{
								// cu_dprint4(ftos(self.count)," ", ftos(self.cu_strength), " zapping shub with a thing\n");
								QBUILTIN(qb::ftos, E(G->self)->count);
								t0 = QI(F(OFS_RETURN));
								QBUILTIN(qb::ftos, E(G->self)->cu_strength);
								qc::cu_dprint4(t0, QSTR(53739, " "), QI(F(OFS_RETURN)), QSTR(76014, " zapping shub with a thing\n"));
								// cu_T_Damage (trace_ent, self, self, 10001, cu_DMGTYPE_LIGHTNING); // auto-trigger one pain warble
								qc::cu_T_Damage(G->trace_ent, G->self, G->self, 10001.0f, G->FL_MONSTER_);
							}
							// else
							// cu_T_Damage (trace_ent, self, self, trace_ent.health + cu_min(trace_ent.armorvalue, trace_ent.health / trace_ent.armortype) + 50, cu_DMGTYPE_LIGHTNING);
						}
					}
					else
					{
						t0 = QI(E(G->trace_ent)->health);
						t2 = E(G->trace_ent)->armortype;
						t0 = QI(QF(t0) + qc::cu_min(E(G->trace_ent)->armorvalue, E(G->trace_ent)->health / t2));
						qc::cu_T_Damage(G->trace_ent, G->self, G->self, QF(t0) + 50.0f, G->FL_MONSTER_);
						// sound (trace_ent, cu_CHAN_BODY, "weapons/lhit.wav", 1, cu_ATTN_NORM);
					}
				}
				qc::sound(G->trace_ent, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
				// else if (trace_ent.classname == "monster_boss" && self.cu_strength == 3 && self.count == 10)
			}
			else
			{
				t0 = QI(QCPP_SEQ(E(G->trace_ent)->classname, QSTR(53517, "monster_boss")));
				if (t0)
				{
					t1 = QI(E(G->self)->cu_strength == 3.0f);
				}
				t0 = QI(QF(t0) && QF(t1));
				if (t0)
				{
					t1 = QI(E(G->self)->count == 10.0f);
				}
				if (QF(t0) && QF(t1))
				{
					// cu_last = trace_ent;
					cu_last = G->trace_ent;
					// cu_dprint4(ftos(self.count)," ", ftos(self.cu_strength), " zapping cthon with a thing\n");
					QBUILTIN(qb::ftos, E(G->self)->count);
					t0 = QI(F(OFS_RETURN));
					QBUILTIN(qb::ftos, E(G->self)->cu_strength);
					qc::cu_dprint4(t0, QSTR(53739, " "), QI(F(OFS_RETURN)), QSTR(76016, " zapping cthon with a thing\n"));
					// cu_oself = self;
					cu_oself = G->self;
					// self = trace_ent;
					G->self = G->trace_ent;
					// self.health = self.health - 1;
					QSETF(G->self, fld::health, 810443, E(G->self)->health - 1.0f);
					// cu_boss_pain(cu_activator, 1);
					qc::cu_boss_pain(G->cu_activator, 1.0f);
					// self = cu_oself;
					G->self = cu_oself;
				}
				// } while (cu_i < 8 && trace_ent != world);
			}
			t1 = QI(G->trace_ent != G->world);
			if ((cu_i < 8.0f) && QF(t1)) goto s810311;
		}
		// if (self.cu_strength == 3)
	}
	if (E(G->self)->cu_strength == 3.0f)
	{
		// cu_tgt -= cu_nudge * 12; // fatbeams are extra long
		cu_tgt = cu_tgt - (cu_nudge * 12.0f);
	}
	// cu_trap_lightning_effect(cu_tgt);
	qc::cu_trap_lightning_effect(cu_tgt);
	// if (self.spawnflags & cu_SF_LSHOOT_ONESHOT)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.count = self.count - 1;
		QSETF(G->self, fld::count, 810466, E(G->self)->count - 1.0f);
		// if (self.count <= 0)
		if (E(G->self)->count <= 0.0f)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// self.think = cu_trap_lightning_fire;
	}
	QSETI(G->self, fld::think, 810472, G->cu_trap_lightning_fire);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 810475, G->time + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_shooters.qc:377
void cu_trap_lightning_proxy ()
{
	QCPP_ENTERF(22643, 5);
	// if (self.cu_buddy.spawnflags & cu_SF_LSHOOT_TRACKME)
	if ((float)((int)E(E(G->self)->cu_buddy)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.cu_buddy.enemy = self.enemy;
		QSETI(E(G->self)->cu_buddy, fld::enemy, 810485, E(G->self)->enemy);
	}
	// sound(self.cu_buddy, cu_CHAN_WEAPON, "weapons/lstart.wav", self.cu_buddy.volume, cu_ATTN_NORM);
	qc::sound(QI(QF(E(G->self)->cu_buddy)), G->TRUE_, QSTR(57019, "weapons/lstart.wav"), E(E(G->self)->cu_buddy)->volume, G->TRUE_);
	// cu_SUB_CallAsSelf(cu_trap_lightning_fire, self.cu_buddy);
	qc::cu_SUB_CallAsSelf(G->cu_trap_lightning_fire, QI(QF(E(G->self)->cu_buddy)));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_shooters.qc:386
void cu_trap_lightning_use ()
{
	QCPP_ENTERF(22644, 4);
	int cu_proxy;
	// if (self.spawnflags & cu_SF_LSHOOT_TRACKME)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.enemy = cu_activator;
		QSETI(G->self, fld::enemy, 810504, G->cu_activator);
	}
	// if (self.spawnflags & cu_SF_LSHOOT_ONESHOT)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (time < self.cu_attack_finished) return;
		if (G->time < E(G->self)->cu_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// self.cu_attack_finished = time + 0.1;
		QSETF(G->self, fld::cu_attack_finished, 810515, G->time + 0.100000001f);
		// if (self.cu_strength == 3) self.count = 10;
		if (E(G->self)->cu_strength == 3.0f)
		{
			QSETF(G->self, fld::count, 810520, 10.0f);
			// else if (self.cu_strength == 2) self.count = 3;
		}
		else if (E(G->self)->cu_strength == 2.0f)
		{
			QSETF(G->self, fld::count, 810526, 3.0f);
			// else self.count = 1;
		}
		else
		{
			QSETF(G->self, fld::count, 810529, 1.0f);
			// if (self.delay > 0)
		}
		if (E(G->self)->delay > 0.0f)
		{
			// cu_proxy = spawn();
			cu_proxy = QBUILTINI(qb::spawn);
			// cu_proxy.think = cu_trap_lightning_proxy;
			QSETI(cu_proxy, fld::think, 810536, G->cu_trap_lightning_proxy);
			// cu_proxy.nextthink = time + self.delay;
			QSETF(cu_proxy, fld::nextthink, 810540, G->time + E(G->self)->delay);
			// cu_proxy.cu_buddy = self;
			QSETI(cu_proxy, fld::cu_buddy, 810542, G->self);
			// cu_proxy.enemy = cu_activator;
			QSETI(cu_proxy, fld::enemy, 810544, G->cu_activator);
			// return;
			QCPP_LEAVE(); return;
		}
		// sound(self, cu_CHAN_WEAPON, "weapons/lstart.wav", self.volume, cu_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(57019, "weapons/lstart.wav"), E(G->self)->volume, G->TRUE_);
		// cu_trap_lightning_fire();
		qc::cu_trap_lightning_fire();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = !self.state;
	QSETF(G->self, fld::state, 810557, !E(G->self)->state);
	// self.cu_nextmovesound = 0;
	QSETF(G->self, fld::cu_nextmovesound, 810559, 0.0f);
	// if (self.state)
	if (E(G->self)->state != 0.0f)
	{
		// sound(self, cu_CHAN_WEAPON, "weapons/lstart.wav", self.volume, cu_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(57019, "weapons/lstart.wav"), E(G->self)->volume, G->TRUE_);
		// cu_trap_lightning_fire();
		qc::cu_trap_lightning_fire();
		// }
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_VOICE, "misc/null.wav", 1, cu_ATTN_NORM); // stop zap noise
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 810578, 0.0f);
	// }
	QCPP_LEAVE(); return;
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
void cu_trap_lightning ()
{
	QCPP_ENTERF(22645, 1);
	float t0;
	glm::vec3 v0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_SetMovedir();
	qc::cu_SetMovedir();
	// if (vlen(self.movedir) < 32)
	t0 = qbi::vlen(E(G->self)->movedir) < 32.0f;
	if (QI(t0))
	{
		// self.movedir = normalize(self.movedir) * 768;
		v0 = qbi::normalize(E(G->self)->movedir) * 768.0f;
		QSETV3(G->self, fld::movedir, 810593, v0);
	}
	// self.cu_strength = cu_min(3, cu_max(1, self.cu_strength));
	F(OFS_RETURN) = qc::cu_max(1.0f, E(G->self)->cu_strength);
	F(OFS_RETURN) = qc::cu_min(3.0f, F(OFS_RETURN));
	QSETF(G->self, fld::cu_strength, 810601, F(OFS_RETURN));
	// precache_sound ("weapons/lstart.wav");
	QBUILTIN(qb::precache_sound, QSTR(57019, "weapons/lstart.wav"));
	// precache_sound ("misc/power.wav");
	QBUILTIN(qb::precache_sound, QSTR(55499, "misc/power.wav"));
	// precache_sound ("weapons/lhit.wav");
	QBUILTIN(qb::precache_sound, QSTR(57012, "weapons/lhit.wav"));
	// self.volume = cu_zeroconvertdefault_saturate(self.volume, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault_saturate(E(G->self)->volume, 1.0f);
	QSETF(G->self, fld::volume, 810612, F(OFS_RETURN));
	// self.state = 0;
	QSETF(G->self, fld::state, 810614, 0.0f);
	// self.count = 0;
	QSETF(G->self, fld::count, 810616, 0.0f);
	// self.use = cu_trap_lightning_use;
	QSETI(G->self, fld::use, 810618, G->cu_trap_lightning_use);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was fried by a bolt of lightning";
		QSETI(G->self, fld::deathtype, 810623, QSTR(76017, "was fried by a bolt of lightning"));
	}
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_spikeshooter_fire ()
{
	float *const qg = qcvm->globals;
	qc::cu_spikeshooter_fire ();
	QCPP_DONEG();
}
void cu_shooter_proxy_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_shooter_proxy_think ();
	QCPP_DONEG();
}
void cu_shooter_once_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_shooter_once_think ();
	QCPP_DONEG();
}
void cu_shooter_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_shooter_think ();
	QCPP_DONEG();
}
void cu_spikeshooter_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_spikeshooter_use ();
	QCPP_DONEG();
}
void cu_shooter_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_shooter_use ();
	QCPP_DONEG();
}
void cu_trap_spikeshooter ()
{
	float *const qg = qcvm->globals;
	qc::cu_trap_spikeshooter ();
	QCPP_DONEG();
}
void cu_trap_shooter ()
{
	float *const qg = qcvm->globals;
	qc::cu_trap_shooter ();
	QCPP_DONEG();
}
void cu_trap_lightning_effect ()
{
	float *const qg = qcvm->globals;
	qc::cu_trap_lightning_effect (QV(OFS_PARM0));
	QCPP_DONEG();
}
void cu_trap_lightning_fire ()
{
	float *const qg = qcvm->globals;
	qc::cu_trap_lightning_fire ();
	QCPP_DONEG();
}
void cu_trap_lightning_proxy ()
{
	float *const qg = qcvm->globals;
	qc::cu_trap_lightning_proxy ();
	QCPP_DONEG();
}
void cu_trap_lightning_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_trap_lightning_use ();
	QCPP_DONEG();
}
void cu_trap_lightning ()
{
	float *const qg = qcvm->globals;
	qc::cu_trap_lightning ();
	QCPP_DONEG();
}
} // namespace qct
