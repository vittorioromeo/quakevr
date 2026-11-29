// rogue_dmatch.cpp -- the game code of QuakeC's rogue_dmatch.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int touch = 42;
constexpr int think = 44;
constexpr int owner = 95;
constexpr int tag_frags = 2821;
constexpr int nextthink = 46;
constexpr int tag_message_time = 2822;
constexpr int skin = 31;
constexpr int effects = 32;
constexpr int frags = 49;
constexpr int super_time = 485;
constexpr int super_damage_finished = 479;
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
} // namespace

namespace qc
{

// rogue_dmatch.qc:6
void tag_token_respawn ()
{
	QCPP_ENTERF(7128, 4);
	int spawnPoint, tagToken;
	// tagToken = find(world, classname, "dmatch_tag_token");
	tagToken = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62315, "dmatch_tag_token"));
	// if(tagToken == world)
	if (tagToken == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// spawnPoint = SelectSpawnPoint();
	spawnPoint = qc::SelectSpawnPoint();
	// setorigin(tagToken, spawnPoint.origin);
	QBUILTIN(qb::setorigin, tagToken, E(spawnPoint)->origin);
	// tag_token_owner = world;
	G->tag_token_owner = G->world;
	// tagToken.solid = SOLID_TRIGGER;
	QSETF(tagToken, fld::solid, 379086, G->TRUE_);
	// tagToken.touch = tag_token_touch;
	QSETI(tagToken, fld::touch, 379088, G->tag_token_touch);
	// tagToken.think = SUB_Null;
	QSETI(tagToken, fld::think, 379090, G->SUB_Null);
	// tagToken.owner = world;
	QSETI(tagToken, fld::owner, 379092, G->world);
	// tagToken.tag_frags = 0;
	QSETF(tagToken, fld::tag_frags, 379094, 0.0f);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dmatch.qc:28
void tag_token_fall ()
{
	QCPP_ENTERF(7129, 8);
	// self.tag_frags = 0;
	QSETF(G->self, fld::tag_frags, 379098, 0.0f);
	// self.think = tag_token_respawn;
	QSETI(G->self, fld::think, 379100, G->tag_token_respawn);
	// self.nextthink = time + 30;
	QSETF(G->self, fld::nextthink, 379103, G->time + 30.0f);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dmatch.qc:38
void tag_token_drop ()
{
	QCPP_ENTERF(7130, 4);
	int tagToken;
	// tagToken = find(world, classname, "dmatch_tag_token");
	tagToken = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62315, "dmatch_tag_token"));
	// if(tagToken == world)
	if (tagToken == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint(tagToken.owner.netname);
	QBUILTIN(qb::bprint, QF(E(E(tagToken)->owner)->netname));
	// bprint(" lost the tag token!\n");
	QBUILTIN(qb::bprint, QSTR(62316, " lost the tag token!\n"));
	// tagToken.tag_frags = 0;
	QSETF(tagToken, fld::tag_frags, 379120, 0.0f);
	// tagToken.solid = SOLID_TRIGGER;
	QSETF(tagToken, fld::solid, 379122, G->TRUE_);
	// tagToken.owner = world;
	QSETI(tagToken, fld::owner, 379124, G->world);
	// tagToken.touch = tag_token_touch;
	QSETI(tagToken, fld::touch, 379126, G->tag_token_touch);
	// tagToken.think = tag_token_fall;
	QSETI(tagToken, fld::think, 379128, G->tag_token_fall);
	// tagToken.nextthink = time + 0.1;
	QSETF(tagToken, fld::nextthink, 379131, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dmatch.qc:58
void tag_token_think ()
{
	QCPP_ENTERF(7131, 4);
	// if(self.owner.health > 0)
	if (E(E(G->self)->owner)->health > 0.0f)
	{
		// if(self.tag_message_time < time)
		if (E(G->self)->tag_message_time < G->time)
		{
			// bprint(self.owner.netname);
			QBUILTIN(qb::bprint, QF(E(E(G->self)->owner)->netname));
			// bprint(" has the tag token!\n");
			QBUILTIN(qb::bprint, QSTR(62317, " has the tag token!\n"));
			// self.tag_message_time = time + 30;
			QSETF(G->self, fld::tag_message_time, 379147, G->time + 30.0f);
		}
		// setorigin(self, self.owner.origin + '0 0 48');
		QBUILTIN(qb::setorigin, G->self, E(E(G->self)->owner)->origin + glm::vec3(0.0f, 0.0f, 48.0f));
		// self.think = tag_token_think;
		QSETI(G->self, fld::think, 379155, G->tag_token_think);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 379158, G->time + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// tag_token_drop();
	qc::tag_token_drop();
	// };
	QCPP_LEAVE(); return;
}

// rogue_dmatch.qc:81
void tag_token_touch ()
{
	QCPP_ENTERF(7132, 3);
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53476, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// tag_token_owner = other;
	G->tag_token_owner = G->other;
	// self.tag_frags = 0;
	QSETF(G->self, fld::tag_frags, 379168, 0.0f);
	// sound(self, CHAN_AUTO, "runes/end1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->cVR_OffHand, QSTR(62318, "runes/end1.wav"), 1.0f, G->TRUE_);
	// bprint(other.netname);
	QBUILTIN(qb::bprint, QF(E(G->other)->netname));
	// bprint(" got the tag token!\n");
	QBUILTIN(qb::bprint, QSTR(62319, " got the tag token!\n"));
	// self.tag_message_time = time + 30;
	QSETF(G->self, fld::tag_message_time, 379181, G->time + 30.0f);
	// self.owner = other;
	QSETI(G->self, fld::owner, 379183, G->other);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 379185, 0.0f);
	// self.touch = SUB_Null;
	QSETI(G->self, fld::touch, 379187, G->SUB_Null);
	// self.think = tag_token_think;
	QSETI(G->self, fld::think, 379189, G->tag_token_think);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 379192, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED dmatch_tag_token (1 1 0) (-16 -16 -16) (16 16 16)
The deathmatch tag token.
*/
// rogue_dmatch.qc:105
void dmatch_tag_token ()
{
	QCPP_ENTERF(7133, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/sphere.mdl", "sound/runes/end1.wav", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53441, "progs/sphere.mdl"), QSTR(62320, "sound/runes/end1.wav"), QSTR(53418, ""), QSTR(53418, "")), QSTR(62298, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(cvar_hget(cvarh_teamplay) != TEAM_DMATCH_TAG)
	if (qbi::cvar_hget(G->cvarh_teamplay) != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/sphere.mdl");
	QBUILTIN(qb::precache_model, QSTR(53441, "progs/sphere.mdl"));
	// precache_sound("runes/end1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62318, "runes/end1.wav"));
	// setmodel(self, "progs/sphere.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53441, "progs/sphere.mdl"));
	// self.skin = 1;
	QSETF(G->self, fld::skin, 379220, 1.0f);
	// setsize(self, '-16 -16 -16', '16 16 16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// self.touch = tag_token_touch;
	QSETI(G->self, fld::touch, 379226, G->tag_token_touch);
	// self.effects = self.effects | EF_DIMLIGHT;
	QSETF(G->self, fld::effects, 379230, (float)((int)E(G->self)->effects | (int)G->FL_CLIENT_));
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}

// rogue_dmatch.qc:127
void dmatch_score (int targ, int attacker)
{
	QCPP_ENTERF(7134, 2);
	int tagToken;
	// if(teamplay == TEAM_DMATCH_TAG)
	if (G->teamplay == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// tagToken = find(world, classname, "dmatch_tag_token");
		tagToken = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62315, "dmatch_tag_token"));
		// if(tagToken == world)
		if (tagToken == G->world)
		{
			// attacker.frags = attacker.frags + 1;
			QSETF(attacker, fld::frags, 379245, E(attacker)->frags + 1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(attacker == tag_token_owner)
		if (attacker == G->tag_token_owner)
		{
			// tagToken.tag_frags = tagToken.tag_frags + 1;
			QSETF(tagToken, fld::tag_frags, 379252, E(tagToken)->tag_frags + 1.0f);
			// attacker.frags = attacker.frags + 3;
			QSETF(attacker, fld::frags, 379256, E(attacker)->frags + 3.0f);
			// if(tagToken.tag_frags == 5)
			if (E(tagToken)->tag_frags == 5.0f)
			{
				// sprint(attacker, "You got the Quad Damage\n");
				qc::sprint(attacker, QSTR(62321, "You got the Quad Damage\n"));
				// VR_ItemUtil_EntAddItem(attacker, IID_QUAD);
				qc::VR_ItemUtil_EntAddItem(attacker, G->MOVETYPE_BOUNCE_);
				// stuffcmd (attacker, "bf\n");
				qc::stuffcmd(attacker, QSTR(53890, "bf\n"));
				// sound(attacker,CHAN_VOICE,"items/damage.wav", 1, ATTN_NORM);
				qc::sound(attacker, G->VR_ATT_DAGGER_, QSTR(54009, "items/damage.wav"), 1.0f, G->TRUE_);
				// attacker.super_time = 1;
				QSETF(attacker, fld::super_time, 379276, 1.0f);
				// attacker.super_damage_finished = time + 30;
				QSETF(attacker, fld::super_damage_finished, 379279, G->time + 30.0f);
				// else if(tagToken.tag_frags == 10)
				goto s379334;
			}
			if (!(E(tagToken)->tag_frags == 10.0f)) goto s379334;
			// bprint(attacker.netname);
			QBUILTIN(qb::bprint, QF(E(attacker)->netname));
			// bprint(" lost the tag token\n");
			QBUILTIN(qb::bprint, QSTR(62322, " lost the tag token\n"));
			// tagToken.solid = SOLID_TRIGGER;
			QSETF(tagToken, fld::solid, 379289, G->TRUE_);
			// tagToken.tag_frags = 0;
			QSETF(tagToken, fld::tag_frags, 379291, 0.0f);
			// tagToken.touch = tag_token_touch;
			QSETI(tagToken, fld::touch, 379293, G->tag_token_touch);
			// tag_token_respawn();
			qc::tag_token_respawn();
			// };
			QCPP_LEAVE(); return;
		}
		// if(targ == tag_token_owner)
		if (targ == G->tag_token_owner)
		{
			// attacker.frags = attacker.frags + 5;
			QSETF(attacker, fld::frags, 379301, E(attacker)->frags + 5.0f);
			// sound(self, CHAN_AUTO, "runes/end1.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->cVR_OffHand, QSTR(62318, "runes/end1.wav"), 1.0f, G->TRUE_);
			// if(attacker.classname == "player")
			if (!QCPP_SEQ(E(attacker)->classname, QSTR(53476, "player"))) goto s379334;
			// tag_token_owner = attacker;
			G->tag_token_owner = attacker;
			// tagToken.tag_frags = 0;
			QSETF(tagToken, fld::tag_frags, 379313, 0.0f);
			// tagToken.tag_message_time = time + 0.5;
			QSETF(tagToken, fld::tag_message_time, 379316, G->time + 0.5f);
			// tagToken.owner = attacker;
			QSETI(tagToken, fld::owner, 379318, attacker);
			// tagToken.solid = SOLID_NOT;
			QSETF(tagToken, fld::solid, 379320, 0.0f);
			// tagToken.touch = SUB_Null;
			QSETI(tagToken, fld::touch, 379322, G->SUB_Null);
			// tagToken.think = tag_token_think;
			QSETI(tagToken, fld::think, 379324, G->tag_token_think);
			// tagToken.nextthink = time + 0.1;
			QSETF(tagToken, fld::nextthink, 379327, G->time + 0.100000001f);
			// };
			QCPP_LEAVE(); return;
		}
		// attacker.frags = attacker.frags + 1;
		QSETF(attacker, fld::frags, 379332, E(attacker)->frags + 1.0f);
	}
	// };
s379334:
	QCPP_LEAVE(); return;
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
