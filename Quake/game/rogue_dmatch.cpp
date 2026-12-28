// rogue_dmatch.cpp -- the game code of QuakeC's rogue_dmatch.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "gview/rogue_dmatch.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int tag_token_respawn = 7128;
constexpr int tag_token_fall = 7129;
constexpr int tag_token_drop = 7130;
constexpr int tag_token_think = 7131;
constexpr int tag_token_touch = 7132;
constexpr int dmatch_tag_token = 7133;
constexpr int dmatch_score = 7134;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm dmatch_tag_token {62322}; // "dmatch_tag_token"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm got_the_tag_token_nl {62326}; // " got the tag token!\n"
constexpr game::StrImm has_the_tag_token_nl {62324}; // " has the tag token!\n"
constexpr game::StrImm items_damage_wav {54016}; // "items/damage.wav"
constexpr game::StrImm lost_the_tag_token_nl {62323}; // " lost the tag token!\n"
constexpr game::StrImm lost_the_tag_token_nl_2 {62329}; // " lost the tag token\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_sphere_mdl {53448}; // "progs/sphere.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm runes_end1_wav {62325}; // "runes/end1.wav"
constexpr game::StrImm sound_runes_end1_wav {62327}; // "sound/runes/end1.wav"
constexpr game::StrImm you_got_the_quad_damage_nl {62328}; // "You got the Quad Damage\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_dmatch.qc:6
void tag_token_respawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_respawn);
	int spawnPoint, tagToken;
	// tagToken = find(world, classname, "dmatch_tag_token");
	tagToken = bi::find (G->world, fld::classname, qstr::dmatch_tag_token).ofs ();
	// if(tagToken == world)
	if (tagToken == G->world.ofs ())
	{
		// return;
		return;
	}
	// spawnPoint = SelectSpawnPoint();
	spawnPoint = qc::SelectSpawnPoint (self).ofs ();
	// setorigin(tagToken, spawnPoint.origin);
	bi::setorigin (Ent (tagToken), E (spawnPoint)->origin);
	// tag_token_owner = world;
	G->tag_token_owner = G->world;
	// tagToken.solid = SOLID_TRIGGER;
	Ent (tagToken).set (&qfields::solid, qk::SOLID_TRIGGER);
	// tagToken.touch = tag_token_touch;
	Ent (tagToken).set (&qfields::touch, G->tag_token_touch);
	// tagToken.think = SUB_Null;
	Ent (tagToken).set (&qfields::think, G->SUB_Null);
	// tagToken.owner = world;
	Ent (tagToken).set (&qfields::owner, G->world);
	// tagToken.tag_frags = 0;
	Ent (tagToken).set (&qfields::tag_frags, 0.0f);
	// droptofloor();
	bi::droptofloor ();
	// };
}

// rogue_dmatch.qc:28
void tag_token_fall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_fall);
	// self.tag_frags = 0;
	self.set (&qfields::tag_frags, 0.0f);
	// self.think = tag_token_respawn;
	self.set (&qfields::think, G->tag_token_respawn);
	// self.nextthink = time + 30;
	self.set (&qfields::nextthink, G->time + 30.0f);
	// droptofloor();
	bi::droptofloor ();
	// };
}

// rogue_dmatch.qc:38
void tag_token_drop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_drop);
	int tagToken;
	// tagToken = find(world, classname, "dmatch_tag_token");
	tagToken = bi::find (G->world, fld::classname, qstr::dmatch_tag_token).ofs ();
	// if(tagToken == world)
	if (tagToken == G->world.ofs ())
	{
		// return;
		return;
	}
	// bprint(tagToken.owner.netname);
	// bprint(" lost the tag token!\n");
	game::bprint (E (E (tagToken)->owner)->netname, qstr::lost_the_tag_token_nl);
	// tagToken.tag_frags = 0;
	Ent (tagToken).set (&qfields::tag_frags, 0.0f);
	// tagToken.solid = SOLID_TRIGGER;
	Ent (tagToken).set (&qfields::solid, qk::SOLID_TRIGGER);
	// tagToken.owner = world;
	Ent (tagToken).set (&qfields::owner, G->world);
	// tagToken.touch = tag_token_touch;
	Ent (tagToken).set (&qfields::touch, G->tag_token_touch);
	// tagToken.think = tag_token_fall;
	Ent (tagToken).set (&qfields::think, G->tag_token_fall);
	// tagToken.nextthink = time + 0.1;
	Ent (tagToken).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_dmatch.qc:58
void tag_token_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_think);
	// if(self.owner.health > 0)
	if (E (self->owner)->health > 0.0f)
	{
		// if(self.tag_message_time < time)
		if (self->tag_message_time < G->time)
		{
			// bprint(self.owner.netname);
			// bprint(" has the tag token!\n");
			game::bprint (E (self->owner)->netname, qstr::has_the_tag_token_nl);
			// self.tag_message_time = time + 30;
			self.set (&qfields::tag_message_time, G->time + 30.0f);
		}
		// setorigin(self, self.owner.origin + '0 0 48');
		bi::setorigin (self, E (self->owner)->origin + glm::vec3 (0.0f, 0.0f, 48.0f));
		// self.think = tag_token_think;
		self.set (&qfields::think, G->tag_token_think);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// };
		return;
	}
	// tag_token_drop();
	qc::tag_token_drop ();
	// };
}

// rogue_dmatch.qc:81
void tag_token_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_touch);
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// tag_token_owner = other;
	G->tag_token_owner = G->other;
	// self.tag_frags = 0;
	self.set (&qfields::tag_frags, 0.0f);
	// sound(self, CHAN_AUTO, "runes/end1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_AUTO, qstr::runes_end1_wav, 1.0f, qk::ATTN_NORM);
	// bprint(other.netname);
	// bprint(" got the tag token!\n");
	game::bprint (E (G->other)->netname, qstr::got_the_tag_token_nl);
	// self.tag_message_time = time + 30;
	self.set (&qfields::tag_message_time, G->time + 30.0f);
	// self.owner = other;
	self.set (&qfields::owner, G->other);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.touch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	// self.think = tag_token_think;
	self.set (&qfields::think, G->tag_token_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED dmatch_tag_token (1 1 0) (-16 -16 -16) (16 16 16)
The deathmatch tag token.
*/
// rogue_dmatch.qc:105
void dmatch_tag_token (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dmatch_tag_token);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/sphere.mdl", "sound/runes/end1.wav", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::progs_sphere_mdl, qstr::sound_runes_end1_wav, qstr::empty, qstr::empty),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(cvar_hget(cvarh_teamplay) != TEAM_DMATCH_TAG)
	if (qbi::cvar_hget (G->cvarh_teamplay) != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/sphere.mdl");
	bi::precache_model (qstr::progs_sphere_mdl);
	// precache_sound("runes/end1.wav");
	bi::precache_sound (qstr::runes_end1_wav);
	// setmodel(self, "progs/sphere.mdl");
	bi::setmodel (self, qstr::progs_sphere_mdl);
	// self.skin = 1;
	self.set (&qfields::skin, 1.0f);
	// setsize(self, '-16 -16 -16', '16 16 16');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	// self.touch = tag_token_touch;
	self.set (&qfields::touch, G->tag_token_touch);
	// self.effects = self.effects | EF_DIMLIGHT;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_DIMLIGHT));
	// StartItem();
	qc::StartItem (self);
	// };
}

// rogue_dmatch.qc:127
void dmatch_score (Ent self, Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dmatch_score);
	int tagToken;
	// if(teamplay == TEAM_DMATCH_TAG)
	if (G->teamplay == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// tagToken = find(world, classname, "dmatch_tag_token");
		tagToken = bi::find (G->world, fld::classname, qstr::dmatch_tag_token).ofs ();
		// if(tagToken == world)
		if (tagToken == G->world.ofs ())
		{
			// attacker.frags = attacker.frags + 1;
			attacker.set (&qfields::frags, E (attacker)->frags + 1.0f);
			// return;
			return;
		}
		// if(attacker == tag_token_owner)
		if (attacker == G->tag_token_owner)
		{
			// tagToken.tag_frags = tagToken.tag_frags + 1;
			Ent (tagToken).set (&qfields::tag_frags, E (tagToken)->tag_frags + 1.0f);
			// attacker.frags = attacker.frags + 3;
			attacker.set (&qfields::frags, E (attacker)->frags + 3.0f);
			// if(tagToken.tag_frags == 5)
			if (E (tagToken)->tag_frags == 5.0f)
			{
				// sprint(attacker, "You got the Quad Damage\n");
				qc::sprint (attacker, qstr::you_got_the_quad_damage_nl);
				// VR_ItemUtil_EntAddItem(attacker, IID_QUAD);
				qc::VR_ItemUtil_EntAddItem (attacker, qk::IID_QUAD);
				// stuffcmd (attacker, "bf\n");
				qc::stuffcmd (attacker, qstr::bf_nl);
				// sound(attacker,CHAN_VOICE,"items/damage.wav", 1, ATTN_NORM);
				qc::sound (attacker, qk::CHAN_VOICE, qstr::items_damage_wav, 1.0f, qk::ATTN_NORM);
				// attacker.super_time = 1;
				attacker.set (&qfields::super_time, 1.0f);
				// attacker.super_damage_finished = time + 30;
				attacker.set (&qfields::super_damage_finished, G->time + 30.0f);
				// else if(tagToken.tag_frags == 10)
				return;
			}
			if (!(E (tagToken)->tag_frags == 10.0f))
			{
				return;
			}
			// bprint(attacker.netname);
			// bprint(" lost the tag token\n");
			game::bprint (E (attacker)->netname, qstr::lost_the_tag_token_nl_2);
			// tagToken.solid = SOLID_TRIGGER;
			Ent (tagToken).set (&qfields::solid, qk::SOLID_TRIGGER);
			// tagToken.tag_frags = 0;
			Ent (tagToken).set (&qfields::tag_frags, 0.0f);
			// tagToken.touch = tag_token_touch;
			Ent (tagToken).set (&qfields::touch, G->tag_token_touch);
			// tag_token_respawn();
			qc::tag_token_respawn (self);
			// };
			return;
		}
		// if(targ == tag_token_owner)
		if (targ == G->tag_token_owner)
		{
			// attacker.frags = attacker.frags + 5;
			attacker.set (&qfields::frags, E (attacker)->frags + 5.0f);
			// sound(self, CHAN_AUTO, "runes/end1.wav", 1, ATTN_NORM);
			qc::sound (self, qk::CHAN_AUTO, qstr::runes_end1_wav, 1.0f, qk::ATTN_NORM);
			// if(attacker.classname == "player")
			if (!QCPP_SEQ (E (attacker)->classname, qstr::player))
			{
				return;
			}
			// tag_token_owner = attacker;
			G->tag_token_owner = attacker;
			// tagToken.tag_frags = 0;
			Ent (tagToken).set (&qfields::tag_frags, 0.0f);
			// tagToken.tag_message_time = time + 0.5;
			Ent (tagToken).set (&qfields::tag_message_time, G->time + 0.5f);
			// tagToken.owner = attacker;
			Ent (tagToken).set (&qfields::owner, attacker);
			// tagToken.solid = SOLID_NOT;
			Ent (tagToken).set (&qfields::solid, 0.0f);
			// tagToken.touch = SUB_Null;
			Ent (tagToken).set (&qfields::touch, G->SUB_Null);
			// tagToken.think = tag_token_think;
			Ent (tagToken).set (&qfields::think, G->tag_token_think);
			// tagToken.nextthink = time + 0.1;
			Ent (tagToken).set (&qfields::nextthink, G->time + 0.100000001f);
			// };
			return;
		}
		// attacker.frags = attacker.frags + 1;
		attacker.set (&qfields::frags, E (attacker)->frags + 1.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void tag_token_respawn ()
{
	float* const qg = qcvm->globals;
	qc::tag_token_respawn (game::self ());
	QCPP_DONEG ();
}
void tag_token_fall ()
{
	float* const qg = qcvm->globals;
	qc::tag_token_fall (game::self ());
	QCPP_DONEG ();
}
void tag_token_drop ()
{
	float* const qg = qcvm->globals;
	qc::tag_token_drop ();
	QCPP_DONEG ();
}
void tag_token_think ()
{
	float* const qg = qcvm->globals;
	qc::tag_token_think (game::self ());
	QCPP_DONEG ();
}
void tag_token_touch ()
{
	float* const qg = qcvm->globals;
	qc::tag_token_touch (game::self ());
	QCPP_DONEG ();
}
void dmatch_tag_token ()
{
	float* const qg = qcvm->globals;
	qc::dmatch_tag_token (game::self ());
	QCPP_DONEG ();
}
void dmatch_score ()
{
	float* const qg = qcvm->globals;
	qc::dmatch_score (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct
