// rogue_dmatch.cpp -- the game code of QuakeC's rogue_dmatch.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int droptofloor = 30;
constexpr int bprint = 21;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_dmatch.qc:6
void tag_token_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_respawn, 4);
	int spawnPoint, tagToken;
	// tagToken = find(world, classname, "dmatch_tag_token");
	tagToken = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62322, "dmatch_tag_token"));
	// if(tagToken == world)
	if (tagToken == G->world.ofs ())
	{
		// return;
		return;
	}
	// spawnPoint = SelectSpawnPoint();
	spawnPoint = qc::SelectSpawnPoint();
	// setorigin(tagToken, spawnPoint.origin);
	QBUILTIN(qb::setorigin, tagToken, E(spawnPoint)->origin);
	// tag_token_owner = world;
	G->tag_token_owner = G->world;
	// tagToken.solid = SOLID_TRIGGER;
	Ent (tagToken).set (&qfields::solid, G->TRUE_);
	// tagToken.touch = tag_token_touch;
	Ent (tagToken).set (&qfields::touch, G->tag_token_touch);
	// tagToken.think = SUB_Null;
	Ent (tagToken).set (&qfields::think, G->SUB_Null);
	// tagToken.owner = world;
	Ent (tagToken).set (&qfields::owner, G->world);
	// tagToken.tag_frags = 0;
	Ent (tagToken).set (&qfields::tag_frags, 0.0f);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// };
}

// rogue_dmatch.qc:28
void tag_token_fall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_fall, 8);
	const Ent self = game::self ();
	// self.tag_frags = 0;
	self.set (&qfields::tag_frags, 0.0f);
	// self.think = tag_token_respawn;
	self.set (&qfields::think, G->tag_token_respawn);
	// self.nextthink = time + 30;
	self.set (&qfields::nextthink, G->time + 30.0f);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// };
}

// rogue_dmatch.qc:38
void tag_token_drop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_drop, 4);
	int tagToken;
	// tagToken = find(world, classname, "dmatch_tag_token");
	tagToken = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62322, "dmatch_tag_token"));
	// if(tagToken == world)
	if (tagToken == G->world.ofs ())
	{
		// return;
		return;
	}
	// bprint(tagToken.owner.netname);
	QBUILTIN(qb::bprint, E(E(tagToken)->owner)->netname.bits ());
	// bprint(" lost the tag token!\n");
	QBUILTIN(qb::bprint, QSTR(62323, " lost the tag token!\n"));
	// tagToken.tag_frags = 0;
	Ent (tagToken).set (&qfields::tag_frags, 0.0f);
	// tagToken.solid = SOLID_TRIGGER;
	Ent (tagToken).set (&qfields::solid, G->TRUE_);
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
void tag_token_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_think, 4);
	const Ent self = game::self ();
	// if(self.owner.health > 0)
	if (E(self->owner)->health > 0.0f)
	{
		// if(self.tag_message_time < time)
		if (self->tag_message_time < G->time)
		{
			// bprint(self.owner.netname);
			QBUILTIN(qb::bprint, E(self->owner)->netname.bits ());
			// bprint(" has the tag token!\n");
			QBUILTIN(qb::bprint, QSTR(62324, " has the tag token!\n"));
			// self.tag_message_time = time + 30;
			self.set (&qfields::tag_message_time, G->time + 30.0f);
		}
		// setorigin(self, self.owner.origin + '0 0 48');
		QBUILTIN(qb::setorigin, G->self, E(self->owner)->origin + glm::vec3(0.0f, 0.0f, 48.0f));
		// self.think = tag_token_think;
		self.set (&qfields::think, G->tag_token_think);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// };
		return;
	}
	// tag_token_drop();
	qc::tag_token_drop();
	// };
}

// rogue_dmatch.qc:81
void tag_token_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tag_token_touch, 3);
	const Ent self = game::self ();
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// tag_token_owner = other;
	G->tag_token_owner = G->other;
	// self.tag_frags = 0;
	self.set (&qfields::tag_frags, 0.0f);
	// sound(self, CHAN_AUTO, "runes/end1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(62325, "runes/end1.wav"), 1.0f, G->TRUE_);
	// bprint(other.netname);
	QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
	// bprint(" got the tag token!\n");
	QBUILTIN(qb::bprint, QSTR(62326, " got the tag token!\n"));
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
void dmatch_tag_token ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dmatch_tag_token, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/sphere.mdl", "sound/runes/end1.wav", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53448, "progs/sphere.mdl"), QSTR(62327, "sound/runes/end1.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// if(cvar_hget(cvarh_teamplay) != TEAM_DMATCH_TAG)
	if (qbi::cvar_hget(G->cvarh_teamplay) != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model("progs/sphere.mdl");
	QBUILTIN(qb::precache_model, QSTR(53448, "progs/sphere.mdl"));
	// precache_sound("runes/end1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62325, "runes/end1.wav"));
	// setmodel(self, "progs/sphere.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53448, "progs/sphere.mdl"));
	// self.skin = 1;
	self.set (&qfields::skin, 1.0f);
	// setsize(self, '-16 -16 -16', '16 16 16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// self.touch = tag_token_touch;
	self.set (&qfields::touch, G->tag_token_touch);
	// self.effects = self.effects | EF_DIMLIGHT;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->FL_CLIENT_));
	// StartItem();
	qc::StartItem();
	// };
}

// rogue_dmatch.qc:127
void dmatch_score (int targ, int attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dmatch_score, 2);
	int tagToken;
	// if(teamplay == TEAM_DMATCH_TAG)
	if (G->teamplay == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// tagToken = find(world, classname, "dmatch_tag_token");
		tagToken = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62322, "dmatch_tag_token"));
		// if(tagToken == world)
		if (tagToken == G->world.ofs ())
		{
			// attacker.frags = attacker.frags + 1;
			Ent (attacker).set (&qfields::frags, E(attacker)->frags + 1.0f);
			// return;
			return;
		}
		// if(attacker == tag_token_owner)
		if (attacker == G->tag_token_owner.ofs ())
		{
			// tagToken.tag_frags = tagToken.tag_frags + 1;
			Ent (tagToken).set (&qfields::tag_frags, E(tagToken)->tag_frags + 1.0f);
			// attacker.frags = attacker.frags + 3;
			Ent (attacker).set (&qfields::frags, E(attacker)->frags + 3.0f);
			// if(tagToken.tag_frags == 5)
			if (E(tagToken)->tag_frags == 5.0f)
			{
				// sprint(attacker, "You got the Quad Damage\n");
				qc::sprint(attacker, QSTR(62328, "You got the Quad Damage\n"));
				// VR_ItemUtil_EntAddItem(attacker, IID_QUAD);
				qc::VR_ItemUtil_EntAddItem(attacker, G->MOVETYPE_BOUNCE_);
				// stuffcmd (attacker, "bf\n");
				qc::stuffcmd(attacker, QSTR(53897, "bf\n"));
				// sound(attacker,CHAN_VOICE,"items/damage.wav", 1, ATTN_NORM);
				qc::sound(attacker, G->VR_ATT_DAGGER_, QSTR(54016, "items/damage.wav"), 1.0f, G->TRUE_);
				// attacker.super_time = 1;
				Ent (attacker).set (&qfields::super_time, 1.0f);
				// attacker.super_damage_finished = time + 30;
				Ent (attacker).set (&qfields::super_damage_finished, G->time + 30.0f);
				// else if(tagToken.tag_frags == 10)
				goto s379343;
			}
			if (!(E(tagToken)->tag_frags == 10.0f)) goto s379343;
			// bprint(attacker.netname);
			QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
			// bprint(" lost the tag token\n");
			QBUILTIN(qb::bprint, QSTR(62329, " lost the tag token\n"));
			// tagToken.solid = SOLID_TRIGGER;
			Ent (tagToken).set (&qfields::solid, G->TRUE_);
			// tagToken.tag_frags = 0;
			Ent (tagToken).set (&qfields::tag_frags, 0.0f);
			// tagToken.touch = tag_token_touch;
			Ent (tagToken).set (&qfields::touch, G->tag_token_touch);
			// tag_token_respawn();
			qc::tag_token_respawn();
			// };
			return;
		}
		// if(targ == tag_token_owner)
		if (targ == G->tag_token_owner.ofs ())
		{
			// attacker.frags = attacker.frags + 5;
			Ent (attacker).set (&qfields::frags, E(attacker)->frags + 5.0f);
			// sound(self, CHAN_AUTO, "runes/end1.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(62325, "runes/end1.wav"), 1.0f, G->TRUE_);
			// if(attacker.classname == "player")
			if (!QCPP_SEQ(E(attacker)->classname, QSTR(53483, "player"))) goto s379343;
			// tag_token_owner = attacker;
			G->tag_token_owner = Ent (attacker);
			// tagToken.tag_frags = 0;
			Ent (tagToken).set (&qfields::tag_frags, 0.0f);
			// tagToken.tag_message_time = time + 0.5;
			Ent (tagToken).set (&qfields::tag_message_time, G->time + 0.5f);
			// tagToken.owner = attacker;
			Ent (tagToken).set (&qfields::owner, Ent (attacker));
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
		Ent (attacker).set (&qfields::frags, E(attacker)->frags + 1.0f);
	}
	// };
s379343:
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void tag_token_respawn ()
{
	float *const qg = qcvm->globals;
	qc::tag_token_respawn ();
	QCPP_DONEG();
}
void tag_token_fall ()
{
	float *const qg = qcvm->globals;
	qc::tag_token_fall ();
	QCPP_DONEG();
}
void tag_token_drop ()
{
	float *const qg = qcvm->globals;
	qc::tag_token_drop ();
	QCPP_DONEG();
}
void tag_token_think ()
{
	float *const qg = qcvm->globals;
	qc::tag_token_think ();
	QCPP_DONEG();
}
void tag_token_touch ()
{
	float *const qg = qcvm->globals;
	qc::tag_token_touch ();
	QCPP_DONEG();
}
void dmatch_tag_token ()
{
	float *const qg = qcvm->globals;
	qc::dmatch_tag_token ();
	QCPP_DONEG();
}
void dmatch_score ()
{
	float *const qg = qcvm->globals;
	qc::dmatch_score (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
