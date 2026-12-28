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
	int tagToken = bi::find (G->world, fld::classname, qstr::dmatch_tag_token).ofs ();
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
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_fall);
	self.set (&qfields::tag_frags, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::tag_token_respawn));
	self.set (&qfields::nextthink, G->time + 30.0f);
	bi::droptofloor ();
}

// rogue_dmatch.qc:38
void tag_token_drop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_drop);
	int tagToken = bi::find (G->world, fld::classname, qstr::dmatch_tag_token).ofs ();
	if (tagToken == G->world.ofs ())
	{
		return;
	}
	game::bprint (E (E (tagToken)->owner)->netname, qstr::lost_the_tag_token_nl);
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
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_think);
	if (E (self->owner)->health > 0.0f)
	{
		if (self->tag_message_time < G->time)
		{
			game::bprint (E (self->owner)->netname, qstr::has_the_tag_token_nl);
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
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	G->tag_token_owner = G->other;
	self.set (&qfields::tag_frags, 0.0f);
	qc::sound (self, qk::CHAN_AUTO, qstr::runes_end1_wav, 1.0f, qk::ATTN_NORM);
	game::bprint (E (G->other)->netname, qstr::got_the_tag_token_nl);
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
	QCPP_VM ();
	const FnFrame frame (fnum::dmatch_tag_token);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_sphere_mdl, qstr::sound_runes_end1_wav, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	if (qbi::cvar_hget (G->cvarh_teamplay) != qk::TEAM_DMATCH_TAG)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (qstr::progs_sphere_mdl);
	bi::precache_sound (qstr::runes_end1_wav);
	bi::setmodel (self, qstr::progs_sphere_mdl);
	self.set (&qfields::skin, 1.0f);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	self.set (&qfields::touch, game::Fn (fnum::tag_token_touch));
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_DIMLIGHT));
	qc::StartItem (self);
}

// rogue_dmatch.qc:127
void dmatch_score (Ent self, Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dmatch_score);
	if (G->teamplay == qk::TEAM_DMATCH_TAG)
	{
		int tagToken = bi::find (G->world, fld::classname, qstr::dmatch_tag_token).ofs ();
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
				qc::sprint (attacker, qstr::you_got_the_quad_damage_nl);
				qc::VR_ItemUtil_EntAddItem (attacker, qk::IID_QUAD);
				qc::stuffcmd (attacker, qstr::bf_nl);
				qc::sound (attacker, qk::CHAN_VOICE, qstr::items_damage_wav, 1.0f, qk::ATTN_NORM);
				attacker.set (&qfields::super_time, 1.0f);
				attacker.set (&qfields::super_damage_finished, G->time + 30.0f);
				return;
			}
			if (!(E (tagToken)->tag_frags == 10.0f))
			{
				return;
			}
			game::bprint (E (attacker)->netname, qstr::lost_the_tag_token_nl_2);
			Ent (tagToken).set (&qfields::solid, qk::SOLID_TRIGGER);
			Ent (tagToken).set (&qfields::tag_frags, 0.0f);
			Ent (tagToken).set (&qfields::touch, game::Fn (fnum::tag_token_touch));
			qc::tag_token_respawn (self);
			return;
		}
		if (targ == G->tag_token_owner)
		{
			attacker.set (&qfields::frags, E (attacker)->frags + 5.0f);
			qc::sound (self, qk::CHAN_AUTO, qstr::runes_end1_wav, 1.0f, qk::ATTN_NORM);
			if (!QCPP_SEQ (E (attacker)->classname, qstr::player))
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
