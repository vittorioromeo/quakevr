// rogue_buzzsaw.cpp -- the game code of QuakeC's rogue_buzzsaw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_corpse {58543}; // "a corpse"
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm buzz_buzz1_wav {62296}; // "buzz/buzz1.wav"
constexpr game::StrImm buzz_buzz_wav {62297}; // "buzz/buzz.wav"
constexpr game::StrImm buzzsaw {53699}; // "buzzsaw"
constexpr game::StrImm buzzsaw_not_at_90_degree_angle {62319}; // "Buzzsaw: Not at 90 degree angle!"
constexpr game::StrImm buzzsaw_s_s_struck_at_v {62298}; // "buzzsaw: %s (%s) struck at %v on %s for %g: health %g, ra..."
constexpr game::StrImm buzzsaw_test_a_buzzsaw_at_s {62321}; // "buzzsaw test: a buzzsaw at %s's middle %v (%s, health %g)\n"
constexpr game::StrImm buzzsaw_test_no_ragdoll_nl {62320}; // "buzzsaw test: no ragdoll\n"
constexpr game::StrImm corpse {58764}; // "corpse"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm its_head {62300}; // "its head"
constexpr game::StrImm its_torso {62299}; // "its torso"
constexpr game::StrImm limb_g {62301}; // "limb %g"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_buzzsaw_mdl {62302}; // "progs/buzzsaw.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_buzz_buzz1_wav {62304}; // "sound/buzz/buzz1.wav"
constexpr game::StrImm sound_buzz_buzz_wav {62303}; // "sound/buzz/buzz.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_buzzsaw.qc:7
static void buzzsaw_stand1_act (Ent self)
{
	QCPP_VM ();
	// void() buzzsaw_stand1 = [ $buzzsaw, buzzsaw_stand1 ]
	// if(self.pain_finished < time)
	if (self->pain_finished < G->time)
	{
		// sound(self, CHAN_VOICE, "buzz/buzz1.wav", 0.2, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::buzz_buzz1_wav, 0.200000003f, qk::ATTN_NORM);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
	}
	// self.angles_x = self.angles_x - 60;
	QSETF (self, fld::angles_x, 378573, self->angles.x - 60.0f);
	// self.avelocity_x = 60;
	QSETF (self, fld::avelocity_x, 378575, 60.0f);
	// };
}

// rogue_buzzsaw.qc:20
void buzzsaw_fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_fly);
	glm::vec3 dir;
	// if(self.pain_finished < time)
	if (self->pain_finished < G->time)
	{
		// sound(self, CHAN_VOICE, "buzz/buzz1.wav", 0.2, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::buzz_buzz1_wav, 0.200000003f, qk::ATTN_NORM);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
	}
	// dir = self.goalentity.origin - self.origin;
	dir = E (self->goalentity)->origin - self->origin;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// dir = dir * self.speed;
	dir = dir * self->speed;
	// setorigin(self, self.origin + dir);
	bi::setorigin (self, self->origin + dir);
	// self.angles_x = self.angles_x - 60;
	QSETF (self, fld::angles_x, 378606, self->angles.x - 60.0f);
	// self.avelocity_x = 60;
	QSETF (self, fld::avelocity_x, 378608, 60.0f);
	// };
}

// rogue_buzzsaw.qc:49
void buzzsaw_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_touch);
	float t0;
	glm::vec3 sprayDir;
	// if(isragdoll(other))
	t0 = bi::isragdoll (G->other) != 0.0f;
	if (QI (t0))
	{
		// return; // QVR: a ragdoll's parts are cut where they are in the blade (VR_Buzzsaw_Ragdolls below)
		return;
	}
	// if(other.classname == "player" || other.flags & FL_MONSTER)
	if (QCPP_SEQ (E (G->other)->classname, qstr::player) || (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER))
	{
		// if(self.attack_finished < time)
		if (E (G->self)->attack_finished < G->time)
		{
			// sound(self, CHAN_WEAPON, "buzz/buzz.wav", 1, ATTN_NORM);
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::buzz_buzz_wav, 1.0f, qk::ATTN_NORM);
			// self.attack_finished = time + 2;
			game::self ().set (&qfields::attack_finished, G->time + 2.0f);
		}
		// T_Damage(other, self, self, self.currentammo);
		qc::T_Damage (G->other, G->self, G->self, E (G->self)->currentammo);
		// sprayDir = normalize(self.goalentity.origin - self.origin);
		sprayDir = qbi::normalize (E (E (G->self)->goalentity)->origin - E (G->self)->origin);
		// sprayDir = sprayDir * 200;
		sprayDir = sprayDir * 200.0f;
		// SpawnMeatSpray (self.origin, sprayDir);
		qc::SpawnMeatSpray (game::self (), E (G->self)->origin, sprayDir);
		// other.velocity = sprayDir;
		G->other.set (&qfields::velocity, sprayDir);
		// other.velocity_z = 200;
		QSETF (G->other, fld::velocity_z, 378655, 200.0f);
	}
	// };
}

// rogue_buzzsaw.qc:91
float VR_Buzzsaw_Hit (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Hit);
	float alive, damage, piece;
	int ternary, ternary_77510, ternary_77511;
	glm::vec3 vel;
	// float alive = e.health > 0;
	alive = E (e)->health > 0.0f;
	// vector vel = normalize(xAt - self.origin) * VR_BUZZ_FLING;
	vel = qbi::normalize (xAt - E (G->self)->origin) * qk::VR_BUZZ_FLING;
	// vel_z = vel_z + VR_BUZZ_FLING_UP;
	vel.z = vel.z + qk::VR_BUZZ_FLING_UP;
	// float damage = self.currentammo * VR_BUZZ_RAGDOLL_SCALE;
	damage = E (G->self)->currentammo * qk::VR_BUZZ_RAGDOLL_SCALE;
	// if(self.attack_finished < time)
	if (E (G->self)->attack_finished < G->time)
	{
		// sound(self, CHAN_WEAPON, "buzz/buzz.wav", 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::buzz_buzz_wav, 1.0f, qk::ATTN_NORM);
		// self.attack_finished = time + 2;
		game::self ().set (&qfields::attack_finished, G->time + 2.0f);
	}
	// SpawnMeatSpray(xAt, vel * 0.5);
	qc::SpawnMeatSpray (game::self (), xAt, vel * 0.5f);
	// SpawnBlood(xAt, vel * 0.2, damage);
	qc::SpawnBlood (xAt, vel * 0.200000003f, damage);
	// float piece = VR_Limb_RagdollHit(e, self, xAt, vel, damage, QVR_DECAP_SAW);
	piece = qc::VR_Limb_RagdollHit (e, G->self, xAt, vel, damage, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// alive ? "alive" : "corpse", xAt, piece < 0 ? "its torso" : (piece == 0 ? "its head" : sprintf("limb %g", piece)),
	if (alive != 0.0f)
	{
		ternary = qstr::alive.id ();
	}
	else
	{
		ternary = qstr::corpse.id ();
	}
	if (piece < 0.0f)
	{
		ternary_77510 = qstr::its_torso.id ();
	}
	else
	{
		if (piece == 0.0f)
		{
			ternary_77511 = qstr::its_head.id ();
		}
		else
		{
			ternary_77511 = bi::sprintf (qstr::limb_g, piece).id ();
		}
		ternary_77510 = ternary_77511;
		// damage, e.health, isragdoll(e)));
	}
	bi::isragdoll (e);
	bi::dprint (bi::sprintf (qstr::buzzsaw_s_s_struck_at_v,
	                         E (e)->classname.bits (),
	                         ternary,
	                         xAt,
	                         ternary_77510,
	                         damage,
	                         E (e)->health,
	                         F (OFS_RETURN)));
	// return piece;
	return piece;
}

// rogue_buzzsaw.qc:113
void VR_Buzzsaw_Ragdolls ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Ragdolls);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float alive, struck, torso, part, t0;
	int e;
	glm::vec3 lo, hi, torsoAt, at;
	// vector lo = self.absmin - VR_BUZZ_GROW * '1 1 1';
	lo = E (G->self)->absmin - glm::vec3 (2.0f, 2.0f, 2.0f);
	// vector hi = self.absmax + VR_BUZZ_GROW * '1 1 1';
	hi = E (G->self)->absmax + glm::vec3 (2.0f, 2.0f, 2.0f);
	// for(entity e = ragdollinbox(lo, hi, world); e != world; e = ragdollinbox(lo, hi, e))
	e = bi::ragdollinbox (lo, hi, G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// if(e.vr_buzz_next > time || !e.takedamage)
		t0 = E (e)->vr_buzz_next > G->time;
		if (!QI (t0))
		{
			t1 = !E (e)->takedamage;
		}
		if (t0 || t1)
		{
			// continue;
			// e.vr_buzz_next = time + VR_BUZZ_GAP;
		}
		else
		{
			Ent (e).set (&qfields::vr_buzz_next, G->time + qk::VR_BUZZ_GAP);
			// float alive = e.health > 0;
			alive = E (e)->health > 0.0f;
			// float struck = FALSE;
			struck = 0.0f;
			// float torso = FALSE;
			torso = 0.0f;
			// vector torsoAt = '0 0 0';
			torsoAt = glm::vec3 (0.0f, 0.0f, 0.0f);
			// for(float part = ragdollboxpart(e, lo, hi, -1); part >= 0 && isragdoll(e); part = ragdollboxpart(e, lo, hi, part))
			part = bi::ragdollboxpart (Ent (e), lo, hi, -1.0f);
			for (;;)
			{
				frame.loop ();
				t0 = part >= 0.0f;
				if (QI (t0))
				{
					bi::isragdoll (Ent (e));
				}
				if (!(t0 && F (OFS_RETURN)))
					break;
				// vector at = trace_endpos;
				at = G->trace_endpos;
				// if(VR_Limb_RagdollPiece(e, at) < 0)
				t0 = qc::VR_Limb_RagdollPiece (Ent (e), at) < 0.0f;
				if (QI (t0))
				{
					// if(!torso)
					if (!QI (torso))
					{
						// torso = TRUE;
						torso = 1.0f;
						// torsoAt = at;
						torsoAt = at;
					}
					// continue;
					// VR_Buzzsaw_Hit(e, at);
				}
				else
				{
					qc::VR_Buzzsaw_Hit (Ent (e), at);
					// struck = TRUE;
					struck = 1.0f;
					// if(alive)
					if (alive != 0.0f)
					{
						// break;
						break;
					}
					// }
				}
				part = bi::ragdollboxpart (Ent (e), lo, hi, part);
			}
			// if(torso && !(alive && struck) && isragdoll(e) && e.takedamage)
			t0 = torso != 0.0f;
			if (QI (t0))
			{
				t0 = !(alive && struck);
			}
			t0 = torso && t0;
			if (QI (t0))
			{
				bi::isragdoll (Ent (e));
			}
			t1 = E (e)->takedamage;
			if ((t0 && F (OFS_RETURN)) && t1)
			{
				// VR_Buzzsaw_Hit(e, torsoAt);
				qc::VR_Buzzsaw_Hit (Ent (e), torsoAt);
			}
			// }
		}
		e = bi::ragdollinbox (lo, hi, Ent (e)).ofs ();
	}
	// };
}

// rogue_buzzsaw.qc:155
void VR_Buzzsaw_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Frame);
	int oself, saw;
	// if(!vr_buzzsaws)
	if (!QI (G->vr_buzzsaws))
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// for(entity saw = find(world, classname, "buzzsaw"); saw; saw = find(saw, classname, "buzzsaw"))
	saw = bi::find (G->world, fld::classname, qstr::buzzsaw).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!saw)
			break;
		// if(saw.touch == buzzsaw_touch)
		if (E (saw)->touch == G->buzzsaw_touch)
		{
			// self = saw;
			G->self = Ent (saw);
			// VR_Buzzsaw_Ragdolls();
			qc::VR_Buzzsaw_Ragdolls ();
		}
		// }
		saw = bi::find (Ent (saw), fld::classname, qstr::buzzsaw).ofs ();
	}
	// self = oself;
	G->self = Ent (oself);
	// };
}

// rogue_buzzsaw.qc:173
void buzzsaw_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_use);
	// self.touch = buzzsaw_touch;
	self.set (&qfields::touch, G->buzzsaw_touch);
	// if(self.target != NULLSTR)
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		// self.movetarget = find(world, targetname, self.target);
		self.set (&qfields::movetarget, bi::find (G->world, fld::targetname, self->target));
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
void buzzsaw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/buzzsaw.mdl", "sound/buzz/buzz.wav", "sound/buzz/buzz1.wav", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::progs_buzzsaw_mdl,
	                                            qstr::sound_buzz_buzz_wav,
	                                            qstr::sound_buzz_buzz1_wav,
	                                            qstr::empty),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// precache_model("progs/buzzsaw.mdl");
	bi::precache_model (qstr::progs_buzzsaw_mdl);
	// precache_sound("buzz/buzz.wav");
	bi::precache_sound (qstr::buzz_buzz_wav);
	// precache_sound("buzz/buzz1.wav");
	bi::precache_sound (qstr::buzz_buzz1_wav);
	// setmodel(self, "progs/buzzsaw.mdl");
	bi::setmodel (self, qstr::progs_buzzsaw_mdl);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// self.movetype = MOVETYPE_FLY;
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	// if(vr_spawn_live)
	if (G->vr_spawn_live != 0.0f)
	{
		// self.angles_y = anglemod(rint(self.angles_y / 90) * 90);
		bi::anglemod (qbi::rint (self->angles.y / 90.0f) * 90.0f);
		QSETF (self, fld::angles_y, 378903, F (OFS_RETURN));
		// if(self.angles_y >= 359) { self.angles_y = 0; }
		if (self->angles.y >= 359.0f)
		{
			QSETF (self, fld::angles_y, 378908, 0.0f);
		}
		// if(self.angles_y == 0 || self.angles_y == 180)
	}
	if (self->angles.y == 0.0f || self->angles.y == 180.0f)
	{
		// setsize(self, '-18 0 -18', '18 0 18');
		bi::setsize (self, glm::vec3 (-18.0f, 0.0f, -18.0f), glm::vec3 (18.0f, 0.0f, 18.0f));
		// else if(self.angles_y == 90 || self.angles_y == 270)
	}
	else
	{
		if (self->angles.y == 90.0f || self->angles.y == 270.0f)
		{
			// setsize(self, '0 -18 -18', '0 18 18');
			bi::setsize (self, glm::vec3 (0.0f, -18.0f, -18.0f), glm::vec3 (0.0f, 18.0f, 18.0f));
			// else
			// objerror ("Buzzsaw: Not at 90 degree angle!");
		}
		else
		{
			bi::objerror (qstr::buzzsaw_not_at_90_degree_angle);
			// setorigin(self, self.origin);
		}
	}
	bi::setorigin (self, self->origin);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 10;
		self.set (&qfields::speed, 10.0f);
	}
	// if(!self.currentammo)
	if (!QI (self->currentammo))
	{
		// self.currentammo = 10;
		self.set (&qfields::currentammo, 10.0f);
	}
	// self.pain_finished = time + random()*2;
	t0 = qbi::random () * 2.0f;
	self.set (&qfields::pain_finished, G->time + t0);
	// vr_buzzsaws = vr_buzzsaws + 1; // QVR: StartFrame looks for ragdolls in its blade (VR_Buzzsaw_Frame)
	G->vr_buzzsaws = G->vr_buzzsaws + 1.0f;
	// if(!self.targetname)
	if (QCPP_SNOT (self->targetname))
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
	const FnFrame frame (fnum::VR_Buzzsaw_Test);
	float bestDist, oldLive, t0, t1;
	int best, e, saw, oself, ternary;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 999999;
	bestDist = 999999.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(isragdoll(e) && vlen(e.origin - self.origin) < bestDist)
		t0 = bi::isragdoll (Ent (e));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("buzzsaw test: no ragdoll\n");
		bi::dprint (qstr::buzzsaw_test_no_ragdoll_nl);
		// return;
		return;
	}
	// entity saw = spawn();
	saw = bi::spawn ().ofs ();
	// saw.classname = "buzzsaw";
	Ent (saw).set (&qfields::classname, qstr::buzzsaw);
	// saw.angles = '0 0 0';
	QSETV3 (saw, fld::angles_x, 379002, glm::vec3 (0.0f, 0.0f, 0.0f));
	// saw.angles_y = self.angles_y;
	QSETF (saw, fld::angles_y, 379005, E (G->self)->angles.y);
	// setorigin(saw, best.origin);
	bi::setorigin (Ent (saw), E (best)->origin);
	// entity oself = self;
	oself = G->self.ofs ();
	// float oldLive = vr_spawn_live;
	oldLive = G->vr_spawn_live;
	// vr_spawn_live = TRUE; // (its yaw snapped to the nearest axis)
	G->vr_spawn_live = 1.0f;
	// self = saw;
	G->self = Ent (saw);
	// buzzsaw();
	qc::buzzsaw (game::self ());
	// buzzsaw_use(); // (running at once: a body falling through it now is cut)
	qc::buzzsaw_use (game::self ());
	// self = oself;
	G->self = Ent (oself);
	// vr_spawn_live = oldLive;
	G->vr_spawn_live = oldLive;
	// best.health > 0 ? "alive" : "a corpse", best.health));
	if (E (best)->health > 0.0f)
	{
		ternary = qstr::alive.id ();
	}
	else
	{
		ternary = qstr::a_corpse.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::buzzsaw_test_a_buzzsaw_at_s, E (best)->classname.bits (), E (best)->origin, ternary, E (best)->health));
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_buzzsaw[] = {
	// rogue_buzzsaw.qc:7
	{fnum::buzzsaw_stand1, 0, fnum::buzzsaw_stand1, buzzsaw_stand1_act}, // $buzzsaw

	// rogue_buzzsaw.qc:46
	{fnum::buzzsaw_fly1, 1, fnum::buzzsaw_fly1, [] (Ent self) { qc::buzzsaw_fly (self); }}, // $bzzrot01
};
// clang-format on
extern const game::FrameTable rogue_buzzsaw_frames {frames_rogue_buzzsaw, (int)Q_COUNTOF (frames_rogue_buzzsaw)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void buzzsaw_fly ()
{
	float* const qg = qcvm->globals;
	qc::buzzsaw_fly (game::self ());
	QCPP_DONEG ();
}
void buzzsaw_touch ()
{
	float* const qg = qcvm->globals;
	qc::buzzsaw_touch ();
	QCPP_DONEG ();
}
void VR_Buzzsaw_Hit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Buzzsaw_Hit (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Buzzsaw_Ragdolls ()
{
	float* const qg = qcvm->globals;
	qc::VR_Buzzsaw_Ragdolls ();
	QCPP_DONEG ();
}
void VR_Buzzsaw_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Buzzsaw_Frame ();
	QCPP_DONEG ();
}
void buzzsaw_use ()
{
	float* const qg = qcvm->globals;
	qc::buzzsaw_use (game::self ());
	QCPP_DONEG ();
}
void buzzsaw ()
{
	float* const qg = qcvm->globals;
	qc::buzzsaw (game::self ());
	QCPP_DONEG ();
}
void VR_Buzzsaw_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_Buzzsaw_Test ();
	QCPP_DONEG ();
}
} // namespace qct
