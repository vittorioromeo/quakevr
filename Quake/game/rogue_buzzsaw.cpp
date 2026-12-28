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
namespace fld
{
constexpr int angles_x = 19;
constexpr int avelocity_x = 22;
constexpr int velocity_z = 18;
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int angles_y = 20;
} // namespace fld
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
constexpr int SUB_Null = 879;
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
	if (self->pain_finished < G->time)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::buzz_buzz1_wav, 0.200000003f, qk::ATTN_NORM);
		self.set (&qfields::pain_finished, G->time + 1.0f);
	}
	QSETF (self, fld::angles_x, 378573, self->angles.x - 60.0f);
	QSETF (self, fld::avelocity_x, 378575, 60.0f);
}

// rogue_buzzsaw.qc:20
void buzzsaw_fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_fly);
	if (self->pain_finished < G->time)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::buzz_buzz1_wav, 0.200000003f, qk::ATTN_NORM);
		self.set (&qfields::pain_finished, G->time + 1.0f);
	}
	glm::vec3 dir = E (self->goalentity)->origin - self->origin;
	dir = qbi::normalize (dir);
	dir = dir * self->speed;
	bi::setorigin (self, self->origin + dir);
	QSETF (self, fld::angles_x, 378606, self->angles.x - 60.0f);
	QSETF (self, fld::avelocity_x, 378608, 60.0f);
}

// rogue_buzzsaw.qc:49
void buzzsaw_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_touch);
	if (bi::isragdoll (G->other) != 0.0f)
	{
		// QVR: a ragdoll's parts are cut where they are in the blade (VR_Buzzsaw_Ragdolls below)
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::player) || (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER))
	{
		if (E (G->self)->attack_finished < G->time)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::buzz_buzz_wav, 1.0f, qk::ATTN_NORM);
			game::self ().set (&qfields::attack_finished, G->time + 2.0f);
		}
		qc::T_Damage (G->other, G->self, G->self, E (G->self)->currentammo);
		glm::vec3 sprayDir = qbi::normalize (E (E (G->self)->goalentity)->origin - E (G->self)->origin);
		sprayDir = sprayDir * 200.0f;
		qc::SpawnMeatSpray (game::self (), E (G->self)->origin, sprayDir);
		G->other.set (&qfields::velocity, sprayDir);
		QSETF (G->other, fld::velocity_z, 378655, 200.0f);
	}
}

// rogue_buzzsaw.qc:91
float VR_Buzzsaw_Hit (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Hit);
	int ternary, ternary_77510, ternary_77511;
	float alive = E (e)->health > 0.0f;
	glm::vec3 vel = qbi::normalize (xAt - E (G->self)->origin) * qk::VR_BUZZ_FLING;
	vel.z = vel.z + qk::VR_BUZZ_FLING_UP;
	float damage = E (G->self)->currentammo * qk::VR_BUZZ_RAGDOLL_SCALE;
	if (E (G->self)->attack_finished < G->time)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::buzz_buzz_wav, 1.0f, qk::ATTN_NORM);
		game::self ().set (&qfields::attack_finished, G->time + 2.0f);
	}
	qc::SpawnMeatSpray (game::self (), xAt, vel * 0.5f);
	qc::SpawnBlood (xAt, vel * 0.200000003f, damage);
	float piece = qc::VR_Limb_RagdollHit (e, G->self, xAt, vel, damage, qk::QVR_DECAP_SAW);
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
	return piece;
}

// rogue_buzzsaw.qc:113
void VR_Buzzsaw_Ragdolls ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Ragdolls);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	// vector lo = self.absmin - VR_BUZZ_GROW * '1 1 1';
	glm::vec3 lo = E (G->self)->absmin - glm::vec3 (2.0f, 2.0f, 2.0f);
	// vector hi = self.absmax + VR_BUZZ_GROW * '1 1 1';
	glm::vec3 hi = E (G->self)->absmax + glm::vec3 (2.0f, 2.0f, 2.0f);
	int e = bi::ragdollinbox (lo, hi, G->world).ofs ();
	while (frame.turn () && (e != G->world.ofs ()))
	{
		float t0 = E (e)->vr_buzz_next > G->time;
		if (!QI (t0))
		{
			t1 = !E (e)->takedamage;
		}
		if (t0 || t1)
		{
		}
		else
		{
			Ent (e).set (&qfields::vr_buzz_next, G->time + qk::VR_BUZZ_GAP);
			float alive = E (e)->health > 0.0f;
			float struck = 0.0f;
			float torso = 0.0f;
			glm::vec3 torsoAt = glm::vec3 (0.0f, 0.0f, 0.0f);
			float part = bi::ragdollboxpart (Ent (e), lo, hi, -1.0f);
			while (frame.turn ())
			{
				t0 = part >= 0.0f;
				if (QI (t0))
				{
					bi::isragdoll (Ent (e));
				}
				if (!(t0 && F (OFS_RETURN)))
					break;
				glm::vec3 at = G->trace_endpos;
				t0 = qc::VR_Limb_RagdollPiece (Ent (e), at) < 0.0f;
				if (QI (t0))
				{
					if (!QI (torso))
					{
						torso = 1.0f;
						torsoAt = at;
					}
				}
				else
				{
					qc::VR_Buzzsaw_Hit (Ent (e), at);
					struck = 1.0f;
					if (alive != 0.0f)
					{
						break;
					}
				}
				part = bi::ragdollboxpart (Ent (e), lo, hi, part);
			}
			t0 = torso && !(alive && struck);
			if (QI (t0))
			{
				bi::isragdoll (Ent (e));
			}
			t1 = E (e)->takedamage;
			if ((t0 && F (OFS_RETURN)) && t1)
			{
				qc::VR_Buzzsaw_Hit (Ent (e), torsoAt);
			}
		}
		e = bi::ragdollinbox (lo, hi, Ent (e)).ofs ();
	}
}

// rogue_buzzsaw.qc:155
void VR_Buzzsaw_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Frame);
	if (!QI (G->vr_buzzsaws))
	{
		return;
	}
	int oself = G->self.ofs ();
	int saw = bi::find (G->world, fld::classname, qstr::buzzsaw).ofs ();
	while (frame.turn () && saw)
	{
		if (E (saw)->touch == game::Fn (fnum::buzzsaw_touch))
		{
			G->self = Ent (saw);
			qc::VR_Buzzsaw_Ragdolls ();
		}
		saw = bi::find (Ent (saw), fld::classname, qstr::buzzsaw).ofs ();
	}
	G->self = Ent (oself);
}

// rogue_buzzsaw.qc:173
void buzzsaw_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::buzzsaw_use);
	self.set (&qfields::touch, game::Fn (fnum::buzzsaw_touch));
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		self.set (&qfields::movetarget, bi::find (G->world, fld::targetname, self->target));
		self.set (&qfields::goalentity, self->movetarget);
		self.set (&qfields::th_stand, game::Fn (fnum::buzzsaw_fly1));
		self.set (&qfields::th_walk, game::Fn (fnum::buzzsaw_fly1));
		self.set (&qfields::th_run, game::Fn (fnum::buzzsaw_fly1));
		self.set (&qfields::think, game::Fn (fnum::buzzsaw_fly1));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	else
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		self.set (&qfields::think, game::Fn (fnum::buzzsaw_stand1));
	}
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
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
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_buzzsaw_mdl,
	                                                qstr::sound_buzz_buzz_wav,
	                                                qstr::sound_buzz_buzz1_wav,
	                                                qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	bi::precache_model (qstr::progs_buzzsaw_mdl);
	bi::precache_sound (qstr::buzz_buzz_wav);
	bi::precache_sound (qstr::buzz_buzz1_wav);
	bi::setmodel (self, qstr::progs_buzzsaw_mdl);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	if (G->vr_spawn_live != 0.0f)
	{
		bi::anglemod (qbi::rint (self->angles.y / 90.0f) * 90.0f);
		QSETF (self, fld::angles_y, 378903, F (OFS_RETURN));
		if (self->angles.y >= 359.0f)
		{
			QSETF (self, fld::angles_y, 378908, 0.0f);
		}
	}
	if (self->angles.y == 0.0f || self->angles.y == 180.0f)
	{
		bi::setsize (self, glm::vec3 (-18.0f, 0.0f, -18.0f), glm::vec3 (18.0f, 0.0f, 18.0f));
	}
	else
	{
		if (self->angles.y == 90.0f || self->angles.y == 270.0f)
		{
			bi::setsize (self, glm::vec3 (0.0f, -18.0f, -18.0f), glm::vec3 (0.0f, 18.0f, 18.0f));
		}
		else
		{
			bi::objerror (qstr::buzzsaw_not_at_90_degree_angle);
		}
	}
	bi::setorigin (self, self->origin);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 10.0f);
	}
	if (!QI (self->currentammo))
	{
		self.set (&qfields::currentammo, 10.0f);
	}
	self.set (&qfields::pain_finished, G->time + (qbi::random () * 2.0f));
	// QVR: StartFrame looks for ragdolls in its blade (VR_Buzzsaw_Frame)
	G->vr_buzzsaws = G->vr_buzzsaws + 1.0f;
	if (QCPP_SNOT (self->targetname))
	{
		self.set (&qfields::think, game::Fn (fnum::buzzsaw_use));
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::buzzsaw_use));
}

// rogue_buzzsaw.qc:261
void VR_Buzzsaw_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buzzsaw_Test);
	int ternary;
	int best = G->world.ofs ();
	float bestDist = 999999.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (bi::isragdoll (Ent (e)) && (qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist))
		{
			best = e;
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (qstr::buzzsaw_test_no_ragdoll_nl);
		return;
	}
	int saw = bi::spawn ().ofs ();
	Ent (saw).set (&qfields::classname, qstr::buzzsaw);
	QSETV3 (saw, fld::angles_x, 379002, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (saw, fld::angles_y, 379005, E (G->self)->angles.y);
	bi::setorigin (Ent (saw), E (best)->origin);
	int oself = G->self.ofs ();
	float oldLive = G->vr_spawn_live;
	// (its yaw snapped to the nearest axis)
	G->vr_spawn_live = 1.0f;
	G->self = Ent (saw);
	qc::buzzsaw (game::self ());
	// (running at once: a body falling through it now is cut)
	qc::buzzsaw_use (game::self ());
	G->self = Ent (oself);
	G->vr_spawn_live = oldLive;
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
