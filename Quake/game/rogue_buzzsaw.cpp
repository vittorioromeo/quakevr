// rogue_buzzsaw.cpp -- the game code of QuakeC's rogue_buzzsaw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_buzzsaw.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_x = 19;
constexpr int avelocity_x = 22;
constexpr int velocity_z = 18;
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int isragdoll = 149;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int ragdollinbox = 177;
constexpr int ragdollboxpart = 178;
constexpr int find = 17;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int anglemod = 283;
constexpr int setsize = 5;
constexpr int objerror = 10;
constexpr int nextent = 41;
constexpr int spawn = 13;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int buzzsaw_stand1 = 7117;
constexpr int buzzsaw_fly = 7118;
constexpr int buzzsaw_fly1 = 7119;
constexpr int buzzsaw_touch = 7120;
constexpr int VR_Buzzsaw_Hit = 7121;
constexpr int VR_Buzzsaw_Ragdolls = 7122;
constexpr int VR_Buzzsaw_Frame = 7123;
constexpr int buzzsaw_use = 7124;
constexpr int buzzsaw = 7125;
constexpr int VR_Buzzsaw_Test = 7126;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_buzzsaw.qc:7
void buzzsaw_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_stand1, 4);
	const Ent self = game::self ();
	// void() buzzsaw_stand1 = [ $buzzsaw, buzzsaw_stand1 ]
	QCPP_STATE(0.0f, G->buzzsaw_stand1);
	// if(self.pain_finished < time)
	if (self->pain_finished < G->time)
	{
		// sound(self, CHAN_VOICE, "buzz/buzz1.wav", 0.2, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62296, "buzz/buzz1.wav"), 0.200000003f, G->TRUE_);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
	}
	// self.angles_x = self.angles_x - 60;
	QSETF(G->self, fld::angles_x, 378573, self->angles.x - 60.0f);
	// self.avelocity_x = 60;
	QSETF(G->self, fld::avelocity_x, 378575, 60.0f);
	// };
}

// rogue_buzzsaw.qc:20
void buzzsaw_fly ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_fly, 3);
	const Ent self = game::self ();
	glm::vec3 dir;
	// if(self.pain_finished < time)
	if (self->pain_finished < G->time)
	{
		// sound(self, CHAN_VOICE, "buzz/buzz1.wav", 0.2, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62296, "buzz/buzz1.wav"), 0.200000003f, G->TRUE_);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
	}
	// dir = self.goalentity.origin - self.origin;
	dir = E(self->goalentity)->origin - self->origin;
	// dir = normalize(dir);
	dir = qbi::normalize(dir);
	// dir = dir * self.speed;
	dir = dir * self->speed;
	// setorigin(self, self.origin + dir);
	QBUILTIN(qb::setorigin, G->self, self->origin + dir);
	// self.angles_x = self.angles_x - 60;
	QSETF(G->self, fld::angles_x, 378606, self->angles.x - 60.0f);
	// self.avelocity_x = 60;
	QSETF(G->self, fld::avelocity_x, 378608, 60.0f);
	// };
}

// rogue_buzzsaw.qc:46
void buzzsaw_fly1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_fly1, 2);
	// void() buzzsaw_fly1 = [ $bzzrot01, buzzsaw_fly1 ] { buzzsaw_fly(); };
	QCPP_STATE(1.0f, G->buzzsaw_fly1);
	QCPP_CALL(378612, 0, qct::buzzsaw_fly);
}

// rogue_buzzsaw.qc:49
void buzzsaw_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_touch, 2);
	float t0;
	glm::vec3 sprayDir;
	// if(isragdoll(other))
	t0 = QBUILTINF(qb::isragdoll, G->other) != 0.0f;
	if (QI(t0))
	{
		// return; // QVR: a ragdoll's parts are cut where they are in the blade (VR_Buzzsaw_Ragdolls below)
		return;
	}
	// if(other.classname == "player" || other.flags & FL_MONSTER)
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")) || (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_))
	{
		// if(self.attack_finished < time)
		if (E(G->self)->attack_finished < G->time)
		{
			// sound(self, CHAN_WEAPON, "buzz/buzz.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->TRUE_, QSTR(62297, "buzz/buzz.wav"), 1.0f, G->TRUE_);
			// self.attack_finished = time + 2;
			game::self ().set (&qfields::attack_finished, G->time + 2.0f);
		}
		// T_Damage(other, self, self, self.currentammo);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->currentammo);
		// sprayDir = normalize(self.goalentity.origin - self.origin);
		sprayDir = qbi::normalize(E(E(G->self)->goalentity)->origin - E(G->self)->origin);
		// sprayDir = sprayDir * 200;
		sprayDir = sprayDir * 200.0f;
		// SpawnMeatSpray (self.origin, sprayDir);
		qc::SpawnMeatSpray(E(G->self)->origin, sprayDir);
		// other.velocity = sprayDir;
		Ent (G->other).set (&qfields::velocity, sprayDir);
		// other.velocity_z = 200;
		QSETF(G->other, fld::velocity_z, 378655, 200.0f);
	}
	// };
}

// rogue_buzzsaw.qc:91
float VR_Buzzsaw_Hit (int e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Hit, 5);
	float alive, damage, piece;
	int ternary, ternary_77510, ternary_77511;
	glm::vec3 vel;
	// float alive = e.health > 0;
	alive = E(e)->health > 0.0f;
	// vector vel = normalize(xAt - self.origin) * VR_BUZZ_FLING;
	QSETV(OFS_RETURN, qbi::normalize(xAt - E(G->self)->origin));
	vel = QV(OFS_RETURN) * G->VR_BUZZ_FLING_;
	// vel_z = vel_z + VR_BUZZ_FLING_UP;
	vel.z = vel.z + G->MIN_CHARMER_DISTANCE_;
	// float damage = self.currentammo * VR_BUZZ_RAGDOLL_SCALE;
	damage = E(G->self)->currentammo * G->MOVETYPE_BOUNCE_;
	// if(self.attack_finished < time)
	if (E(G->self)->attack_finished < G->time)
	{
		// sound(self, CHAN_WEAPON, "buzz/buzz.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(62297, "buzz/buzz.wav"), 1.0f, G->TRUE_);
		// self.attack_finished = time + 2;
		game::self ().set (&qfields::attack_finished, G->time + 2.0f);
	}
	// SpawnMeatSpray(xAt, vel * 0.5);
	qc::SpawnMeatSpray(xAt, vel * 0.5f);
	// SpawnBlood(xAt, vel * 0.2, damage);
	qc::SpawnBlood(xAt, vel * 0.200000003f, damage);
	// float piece = VR_Limb_RagdollHit(e, self, xAt, vel, damage, QVR_DECAP_SAW);
	piece = qc::VR_Limb_RagdollHit(e, G->self.ofs (), xAt, vel, damage, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// alive ? "alive" : "corpse", xAt, piece < 0 ? "its torso" : (piece == 0 ? "its head" : sprintf("limb %g", piece)),
	if (alive != 0.0f)
	{
		ternary = QSTR(56219, "alive");
	}
	else
	{
		ternary = QSTR(58764, "corpse");
	}
	if (piece < 0.0f)
	{
		ternary_77510 = QSTR(62299, "its torso");
	}
	else
	{
		if (piece == 0.0f)
		{
			ternary_77511 = QSTR(62300, "its head");
		}
		else
		{
			ternary_77511 = QBUILTINI(qb::sprintf, QSTR(62301, "limb %g"), piece);
		}
		ternary_77510 = ternary_77511;
		// damage, e.health, isragdoll(e)));
	}
	QBUILTIN(qb::isragdoll, e);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62298, "buzzsaw: %s (%s) struck at %v on %s for %g: health %g, ragdo..."), E(e)->classname.bits (), ternary, xAt, ternary_77510, damage, E(e)->health, F(OFS_RETURN)));
	// return piece;
	return piece;
}

// rogue_buzzsaw.qc:113
void VR_Buzzsaw_Ragdolls ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Ragdolls, 8);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float alive, struck, torso, part, t0;
	int e;
	glm::vec3 lo, hi, torsoAt, at;
	// vector lo = self.absmin - VR_BUZZ_GROW * '1 1 1';
	lo = E(G->self)->absmin - glm::vec3(2.0f, 2.0f, 2.0f);
	// vector hi = self.absmax + VR_BUZZ_GROW * '1 1 1';
	hi = E(G->self)->absmax + glm::vec3(2.0f, 2.0f, 2.0f);
	// for(entity e = ragdollinbox(lo, hi, world); e != world; e = ragdollinbox(lo, hi, e))
	e = QBUILTINI(qb::ragdollinbox, lo, hi, G->world);
	for (;;)
	{
		frame.loop (2);
		if (!(e != G->world.ofs ())) break;
		// if(e.vr_buzz_next > time || !e.takedamage)
		t0 = E(e)->vr_buzz_next > G->time;
		if (!QI(t0))
		{
			t1 = !E(e)->takedamage;
		}
		if (t0 || t1)
		{
			// continue;
			// e.vr_buzz_next = time + VR_BUZZ_GAP;
		}
		else
		{
			Ent (e).set (&qfields::vr_buzz_next, G->time + G->VR_MELEE_RELOAD_FROM_);
			// float alive = e.health > 0;
			alive = E(e)->health > 0.0f;
			// float struck = FALSE;
			struck = 0.0f;
			// float torso = FALSE;
			torso = 0.0f;
			// vector torsoAt = '0 0 0';
			torsoAt = glm::vec3(0.0f, 0.0f, 0.0f);
			// for(float part = ragdollboxpart(e, lo, hi, -1); part >= 0 && isragdoll(e); part = ragdollboxpart(e, lo, hi, part))
			part = QBUILTINF(qb::ragdollboxpart, e, lo, hi, -1.0f);
			for (;;)
			{
				frame.loop (2);
				t0 = part >= 0.0f;
				if (QI(t0))
				{
					QBUILTIN(qb::isragdoll, e);
				}
				if (!(t0 && F(OFS_RETURN))) break;
				// vector at = trace_endpos;
				at = G->trace_endpos;
				// if(VR_Limb_RagdollPiece(e, at) < 0)
				t0 = qc::VR_Limb_RagdollPiece(e, at) < 0.0f;
				if (QI(t0))
				{
					// if(!torso)
					if (!QI(torso))
					{
						// torso = TRUE;
						torso = G->TRUE_;
						// torsoAt = at;
						torsoAt = at;
					}
					// continue;
					// VR_Buzzsaw_Hit(e, at);
				}
				else
				{
					qc::VR_Buzzsaw_Hit(e, at);
					// struck = TRUE;
					struck = G->TRUE_;
					// if(alive)
					if (alive != 0.0f)
					{
						// break;
						break;
					}
					// }
				}
				part = QBUILTINF(qb::ragdollboxpart, e, lo, hi, part);
			}
			// if(torso && !(alive && struck) && isragdoll(e) && e.takedamage)
			t0 = torso != 0.0f;
			if (QI(t0))
			{
				t0 = !(alive && struck);
			}
			t0 = torso && t0;
			if (QI(t0))
			{
				QBUILTIN(qb::isragdoll, e);
			}
			t1 = E(e)->takedamage;
			if ((t0 && F(OFS_RETURN)) && t1)
			{
				// VR_Buzzsaw_Hit(e, torsoAt);
				qc::VR_Buzzsaw_Hit(e, torsoAt);
			}
			// }
		}
		e = QBUILTINI(qb::ragdollinbox, lo, hi, e);
	}
	// };
}

// rogue_buzzsaw.qc:155
void VR_Buzzsaw_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Frame, 1);
	int oself, saw;
	// if(!vr_buzzsaws)
	if (!QI(G->vr_buzzsaws))
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// for(entity saw = find(world, classname, "buzzsaw"); saw; saw = find(saw, classname, "buzzsaw"))
	saw = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53699, "buzzsaw"));
	for (;;)
	{
		frame.loop (1);
		if (!saw) break;
		// if(saw.touch == buzzsaw_touch)
		if (E(saw)->touch == G->buzzsaw_touch)
		{
			// self = saw;
			G->self = Ent (saw);
			// VR_Buzzsaw_Ragdolls();
			qc::VR_Buzzsaw_Ragdolls();
		}
		// }
		saw = QBUILTINI(qb::find, saw, fld::classname, QSTR(53699, "buzzsaw"));
	}
	// self = oself;
	G->self = Ent (oself);
	// };
}

// rogue_buzzsaw.qc:173
void buzzsaw_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_use, 5);
	const Ent self = game::self ();
	// self.touch = buzzsaw_touch;
	self.set (&qfields::touch, G->buzzsaw_touch);
	// if(self.target != NULLSTR)
	if (QI(QCPP_SNE(self->target, I(616))))
	{
		// self.movetarget = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
		self.set (&qfields::movetarget, Ent (I(OFS_RETURN)));
		// self.goalentity = self.movetarget;
		self.set (&qfields::goalentity, self->movetarget);
		// self.th_stand =  buzzsaw_fly1;
		self.set (&qfields::th_stand, G->buzzsaw_fly1);
		// self.th_walk = buzzsaw_fly1;
		self.set (&qfields::th_walk, G->buzzsaw_fly1);
		// self.th_run = buzzsaw_fly1;
		self.set (&qfields::th_run, G->buzzsaw_fly1);
		// self.think = buzzsaw_fly1;
		self.set (&qfields::think, G->buzzsaw_fly1);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// else
		// self.nextthink = time + 0.1;
	}
	else
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = buzzsaw_stand1;
		self.set (&qfields::think, G->buzzsaw_stand1);
		// self.use = SUB_Null;
	}
	self.set (&qfields::use, G->SUB_Null);
	// };
}

/*QUAKED buzzsaw (0 .5 .8) (-18 -18 -18) (18 18 18) Vertical
The buzzsaw trap.

currentammo: amount of damage for each contact. (default 10)
speed: speed that it will follow it's path. (default 10)

Use the angle buttons to point the buzzsaw in the direction it
should face.

Place on a monster path if you want it to move.

If it is targeted, it will wait until triggered to activate.

It will not damage players until activated.
*/
// rogue_buzzsaw.qc:209
void buzzsaw ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/buzzsaw.mdl", "sound/buzz/buzz.wav", "sound/buzz/buzz1.wav", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62302, "progs/buzzsaw.mdl"), QSTR(62303, "sound/buzz/buzz.wav"), QSTR(62304, "sound/buzz/buzz1.wav"), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// precache_model("progs/buzzsaw.mdl");
	QBUILTIN(qb::precache_model, QSTR(62302, "progs/buzzsaw.mdl"));
	// precache_sound("buzz/buzz.wav");
	QBUILTIN(qb::precache_sound, QSTR(62297, "buzz/buzz.wav"));
	// precache_sound("buzz/buzz1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62296, "buzz/buzz1.wav"));
	// setmodel(self, "progs/buzzsaw.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62302, "progs/buzzsaw.mdl"));
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// if(vr_spawn_live)
	if (G->vr_spawn_live != 0.0f)
	{
		// self.angles_y = anglemod(rint(self.angles_y / 90) * 90);
		QBUILTIN(qb::anglemod, qbi::rint(self->angles.y / 90.0f) * 90.0f);
		QSETF(G->self, fld::angles_y, 378903, F(OFS_RETURN));
		// if(self.angles_y >= 359) { self.angles_y = 0; }
		if (self->angles.y >= 359.0f)
		{
			QSETF(G->self, fld::angles_y, 378908, 0.0f);
		}
		// if(self.angles_y == 0 || self.angles_y == 180)
	}
	if (self->angles.y == 0.0f || self->angles.y == 180.0f)
	{
		// setsize(self, '-18 0 -18', '18 0 18');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-18.0f, 0.0f, -18.0f), glm::vec3(18.0f, 0.0f, 18.0f));
		// else if(self.angles_y == 90 || self.angles_y == 270)
	}
	else
	{
		if (self->angles.y == 90.0f || self->angles.y == 270.0f)
		{
			// setsize(self, '0 -18 -18', '0 18 18');
			QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, -18.0f, -18.0f), glm::vec3(0.0f, 18.0f, 18.0f));
			// else
			// objerror ("Buzzsaw: Not at 90 degree angle!");
		}
		else
		{
			QBUILTIN(qb::objerror, QSTR(62319, "Buzzsaw: Not at 90 degree angle!"));
			// setorigin(self, self.origin);
		}
	}
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// if(!self.speed)
	if (!QI(self->speed))
	{
		// self.speed = 10;
		self.set (&qfields::speed, 10.0f);
	}
	// if(!self.currentammo)
	if (!QI(self->currentammo))
	{
		// self.currentammo = 10;
		self.set (&qfields::currentammo, 10.0f);
	}
	// self.pain_finished = time + random()*2;
	t0 = qbi::random() * 2.0f;
	self.set (&qfields::pain_finished, G->time + t0);
	// vr_buzzsaws = vr_buzzsaws + 1; // QVR: StartFrame looks for ragdolls in its blade (VR_Buzzsaw_Frame)
	G->vr_buzzsaws = G->vr_buzzsaws + 1.0f;
	// if(!self.targetname)
	if (QCPP_SNOT(self->targetname))
	{
		// self.think = buzzsaw_use;
		self.set (&qfields::think, G->buzzsaw_use);
		// self.nextthink = time + 0.2;
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		// };
		return;
	}
	// self.use = buzzsaw_use;
	self.set (&qfields::use, G->buzzsaw_use);
	// };
}

// rogue_buzzsaw.qc:261
void VR_Buzzsaw_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Test, 4);
	float bestDist, oldLive, t0, t1;
	int best, e, saw, oself, ternary;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 999999;
	bestDist = 999999.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(isragdoll(e) && vlen(e.origin - self.origin) < bestDist)
		t0 = QBUILTINF(qb::isragdoll, e);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = qbi::vlen(E(e)->origin - E(G->self)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen(E(e)->origin - E(G->self)->origin);
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("buzzsaw test: no ragdoll\n");
		QBUILTIN(qb::dprint, QSTR(62320, "buzzsaw test: no ragdoll\n"));
		// return;
		return;
	}
	// entity saw = spawn();
	saw = QBUILTINI(qb::spawn);
	// saw.classname = "buzzsaw";
	Ent (saw).set (&qfields::classname, game::Str (QSTR(53699, "buzzsaw")));
	// saw.angles = '0 0 0';
	QSETV3(saw, fld::angles_x, 379002, glm::vec3(0.0f, 0.0f, 0.0f));
	// saw.angles_y = self.angles_y;
	QSETF(saw, fld::angles_y, 379005, E(G->self)->angles.y);
	// setorigin(saw, best.origin);
	QBUILTIN(qb::setorigin, saw, E(best)->origin);
	// entity oself = self;
	oself = G->self.ofs ();
	// float oldLive = vr_spawn_live;
	oldLive = G->vr_spawn_live;
	// vr_spawn_live = TRUE; // (its yaw snapped to the nearest axis)
	G->vr_spawn_live = G->TRUE_;
	// self = saw;
	G->self = Ent (saw);
	// buzzsaw();
	qc::buzzsaw();
	// buzzsaw_use(); // (running at once: a body falling through it now is cut)
	qc::buzzsaw_use();
	// self = oself;
	G->self = Ent (oself);
	// vr_spawn_live = oldLive;
	G->vr_spawn_live = oldLive;
	// best.health > 0 ? "alive" : "a corpse", best.health));
	if (E(best)->health > 0.0f)
	{
		ternary = QSTR(56219, "alive");
	}
	else
	{
		ternary = QSTR(58543, "a corpse");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62321, "buzzsaw test: a buzzsaw at %s's middle %v (%s, health %g)\n"), E(best)->classname.bits (), E(best)->origin, ternary, E(best)->health));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void buzzsaw_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::buzzsaw_stand1 ();
	QCPP_DONEG();
}
void buzzsaw_fly ()
{
	float *const qg = qcvm->globals;
	qc::buzzsaw_fly ();
	QCPP_DONEG();
}
void buzzsaw_fly1 ()
{
	float *const qg = qcvm->globals;
	qc::buzzsaw_fly1 ();
	QCPP_DONEG();
}
void buzzsaw_touch ()
{
	float *const qg = qcvm->globals;
	qc::buzzsaw_touch ();
	QCPP_DONEG();
}
void VR_Buzzsaw_Hit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Buzzsaw_Hit (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Buzzsaw_Ragdolls ()
{
	float *const qg = qcvm->globals;
	qc::VR_Buzzsaw_Ragdolls ();
	QCPP_DONEG();
}
void VR_Buzzsaw_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Buzzsaw_Frame ();
	QCPP_DONEG();
}
void buzzsaw_use ()
{
	float *const qg = qcvm->globals;
	qc::buzzsaw_use ();
	QCPP_DONEG();
}
void buzzsaw ()
{
	float *const qg = qcvm->globals;
	qc::buzzsaw ();
	QCPP_DONEG();
}
void VR_Buzzsaw_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_Buzzsaw_Test ();
	QCPP_DONEG();
}
} // namespace qct
