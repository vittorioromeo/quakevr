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
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
constexpr int SUB_Null = 879;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_dmatch.qc:6
void tag_token_respawn (Ent self)
{
	QCPP_FN (tag_token_respawn);
	int tagToken = bi::find (G->world, fld::classname, QS ("dmatch_tag_token")).ofs ();
	if (tagToken == G->world.ofs ())
	{
		return;
	}
	int spawnPoint = qc::SelectSpawnPoint (self).ofs ();
	bi::setorigin (Ent (tagToken), E (spawnPoint)->origin);
	G->tag_token_owner = G->world;
	Ent (tagToken).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (tagToken).set (&qfields::touch, game::Fn (fnum::tag_token_touch));
	Ent (tagToken).set (&qfields::think, game::Fn (fnum::SUB_Null));
	Ent (tagToken).set (&qfields::owner, G->world);
	Ent (tagToken).set (&qfields::tag_frags, 0.0f);
	bi::droptofloor ();
}

// rogue_dmatch.qc:28
void tag_token_fall (Ent self)
{
	QCPP_FN (tag_token_fall);
	self.set (&qfields::tag_frags, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::tag_token_respawn));
	self.set (&qfields::nextthink, G->time + 30.0f);
	bi::droptofloor ();
}

// rogue_dmatch.qc:38
void tag_token_drop ()
{
	QCPP_FN (tag_token_drop);
	int tagToken = bi::find (G->world, fld::classname, QS ("dmatch_tag_token")).ofs ();
	if (tagToken == G->world.ofs ())
	{
		return;
	}
	game::bprint (E (E (tagToken)->owner)->netname, QS (" lost the tag token!\n"));
	Ent (tagToken).set (&qfields::tag_frags, 0.0f);
	Ent (tagToken).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (tagToken).set (&qfields::owner, G->world);
	Ent (tagToken).set (&qfields::touch, game::Fn (fnum::tag_token_touch));
	Ent (tagToken).set (&qfields::think, game::Fn (fnum::tag_token_fall));
	Ent (tagToken).set (&qfields::nextthink, G->time + 0.100000001f);
}

// rogue_dmatch.qc:58
void tag_token_think (Ent self)
{
	QCPP_FN (tag_token_think);
	if (E (self->owner)->health > 0.0f)
	{
		if (self->tag_message_time < G->time)
		{
			game::bprint (E (self->owner)->netname, QS (" has the tag token!\n"));
			self.set (&qfields::tag_message_time, G->time + 30.0f);
		}
		bi::setorigin (self, E (self->owner)->origin + glm::vec3 (0.0f, 0.0f, 48.0f));
		self.set (&qfields::think, game::Fn (fnum::tag_token_think));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	qc::tag_token_drop ();
}

// rogue_dmatch.qc:81
void tag_token_touch (Ent self)
{
	QCPP_FN (tag_token_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, QS ("player"))))
	{
		return;
	}
	G->tag_token_owner = G->other;
	self.set (&qfields::tag_frags, 0.0f);
	qc::sound (self, qk::CHAN_AUTO, QS ("runes/end1.wav"), 1.0f, qk::ATTN_NORM);
	game::bprint (E (G->other)->netname, QS (" got the tag token!\n"));
	self.set (&qfields::tag_message_time, G->time + 30.0f);
	self.set (&qfields::owner, G->other);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	self.set (&qfields::think, game::Fn (fnum::tag_token_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

/*QUAKED dmatch_tag_token (1 1 0) (-16 -16 -16) (16 16 16)
The deathmatch tag token.
*/
// rogue_dmatch.qc:105
void dmatch_tag_token (Ent self)
{
	QCPP_FN (dmatch_tag_token);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (QS ("progs/sphere.mdl"), QS ("sound/runes/end1.wav"), QS (""), QS ("")),
	                                   QS ("Rogue"))))
	{
		return;
	}
	if (qbi::cvar_hget (G->cvarh_teamplay) != qk::TEAM_DMATCH_TAG)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (QS ("progs/sphere.mdl"));
	bi::precache_sound (QS ("runes/end1.wav"));
	bi::setmodel (self, QS ("progs/sphere.mdl"));
	self.set (&qfields::skin, 1.0f);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	self.set (&qfields::touch, game::Fn (fnum::tag_token_touch));
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_DIMLIGHT));
	qc::StartItem (self);
}

// rogue_dmatch.qc:127
void dmatch_score (Ent self, Ent targ, Ent attacker)
{
	QCPP_FN (dmatch_score);
	if (G->teamplay == qk::TEAM_DMATCH_TAG)
	{
		int tagToken = bi::find (G->world, fld::classname, QS ("dmatch_tag_token")).ofs ();
		if (tagToken == G->world.ofs ())
		{
			attacker.set (&qfields::frags, E (attacker)->frags + 1.0f);
			return;
		}
		if (attacker == G->tag_token_owner)
		{
			Ent (tagToken).set (&qfields::tag_frags, E (tagToken)->tag_frags + 1.0f);
			attacker.set (&qfields::frags, E (attacker)->frags + 3.0f);
			if (E (tagToken)->tag_frags == 5.0f)
			{
				qc::sprint (attacker, QS ("You got the Quad Damage\n"));
				qc::VR_ItemUtil_EntAddItem (attacker, qk::IID_QUAD);
				qc::stuffcmd (attacker, QS ("bf\n"));
				qc::sound (attacker, qk::CHAN_VOICE, QS ("items/damage.wav"), 1.0f, qk::ATTN_NORM);
				attacker.set (&qfields::super_time, 1.0f);
				attacker.set (&qfields::super_damage_finished, G->time + 30.0f);
				return;
			}
			if (!(E (tagToken)->tag_frags == 10.0f))
			{
				return;
			}
			game::bprint (E (attacker)->netname, QS (" lost the tag token\n"));
			Ent (tagToken).set (&qfields::solid, qk::SOLID_TRIGGER);
			Ent (tagToken).set (&qfields::tag_frags, 0.0f);
			Ent (tagToken).set (&qfields::touch, game::Fn (fnum::tag_token_touch));
			qc::tag_token_respawn (self);
			return;
		}
		if (targ == G->tag_token_owner)
		{
			attacker.set (&qfields::frags, E (attacker)->frags + 5.0f);
			qc::sound (self, qk::CHAN_AUTO, QS ("runes/end1.wav"), 1.0f, qk::ATTN_NORM);
			if (!QCPP_SEQ (E (attacker)->classname, QS ("player")))
			{
				return;
			}
			G->tag_token_owner = attacker;
			Ent (tagToken).set (&qfields::tag_frags, 0.0f);
			Ent (tagToken).set (&qfields::tag_message_time, G->time + 0.5f);
			Ent (tagToken).set (&qfields::owner, attacker);
			Ent (tagToken).set (&qfields::solid, qk::SOLID_NOT);
			Ent (tagToken).set (&qfields::touch, game::Fn (fnum::SUB_Null));
			Ent (tagToken).set (&qfields::think, game::Fn (fnum::tag_token_think));
			Ent (tagToken).set (&qfields::nextthink, G->time + 0.100000001f);
			return;
		}
		attacker.set (&qfields::frags, E (attacker)->frags + 1.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
