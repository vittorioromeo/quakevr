// honey_items.cpp -- the game code of QuakeC's honey_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "decls/vr_util.h"
#include "gview/honey_items.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int spawnflags = 89;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int itemTouch = 8334;
constexpr int item_spawn = 8335;
constexpr int item_unspawn = 8336;
constexpr int SUB_regen = 792;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_sigil {53882}; // "item_sigil"
constexpr game::StrImm misc_secret_wav {56845}; // "misc/secret.wav"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_items.qc:5
void itemTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::itemTouch);
	if (qc::MG1_Campaign () && QCPP_SEQ (E (G->self)->classname, qstr::item_sigil))
	{
		qc::MG1_sigil_touch ();
		return;
	}
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	G->item_taken = 0.0f;
	QCALLD (E (G->self)->th_die);
	if (!QI (G->item_taken))
	{
		return;
	}
	if (qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f)
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::HONEY_SPAWNFLAG_ITEM_SECRET) != 0.0f)
		{
			G->found_secrets = G->found_secrets + 1.0f;
			qc::WriteByte (to::everyone (), qk::SVC_FOUNDSECRET);
			QSETF (G->self,
			       fld::spawnflags,
			       395717,
			       E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::HONEY_SPAWNFLAG_ITEM_SECRET));
			qc::sound (G->self, qk::CHAN_ITEM, qstr::misc_secret_wav, 1.0f, qk::ATTN_NORM);
			qc::centerprint (G->other, game::Str (QI (E (G->self)->message.bits ())));
			game::self ().set (&qfields::message, G->string_null);
			// Do nothing
			if (QCPP_SEQ (E (G->self)->classname, qstr::item_health) &&
			    (float)((int)E (G->self)->spawnflags & (int)qk::H_MEGA))
			{
				qc::SUB_Null ();
			}
			else
			{
				game::self ().set (&qfields::think, game::Fn (fnum::SUB_Null));
			}
		}
	}
	if (E (G->self)->wait && (E (G->self)->solid == qk::SOLID_NOT))
	{
		game::self ().set (&qfields::nextthink2, G->time + E (G->self)->wait);
		game::self ().set (&qfields::think2, game::Fn (fnum::SUB_regen));
	}
	if (G->item_taken == qk::ITEM_TAKEN_FIRED)
	{
		// (its pickup fired them: the horn's)
		return;
	}
	G->activator = G->other;
	// fire all targets / killtargets
	qc::SUB_UseTargets ();
}

// honey_items.qc:61
void item_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_spawn);
	float ternary;
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
	self.set (&qfields::model, self->mdl);
	if (self->vr_unspawned_solid != 0.0f)
	{
		ternary = self->vr_unspawned_solid;
	}
	else
	{
		ternary = qk::SOLID_TRIGGER;
	}
	self.set (&qfields::solid, ternary);
	glm::vec3 lo = self->mins;
	glm::vec3 hi = self->maxs;
	bi::setmodel (self, self->model);
	// (setmodel takes a brush model's own box: a box object's is its shrunk one)
	bi::setsize (self, lo, hi);
	bi::setorigin (self, self->origin);
	self.set (&qfields::handtouch, game::Fn (qc::fromPainToTouchFn (QI (self->th_pain.bits ()))));
	G->force_retouch = 2.0f;
	if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_TFOG) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::SPAWNFLAG_TRIGGER_SPAWN_TFOG);
		qc::spawn_tfog (self->origin);
	}
}

// honey_items.qc:82
void item_unspawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_unspawn);
	// so it can be restored on respawn
	self.set (&qfields::mdl, self->model);
	self.set (&qfields::th_pain, game::Fn (qc::asPainFn (QI (self->handtouch.bits ()))));
	self.set (&qfields::vr_unspawned_solid, self->solid);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::model, G->string_null);
	// VR: no physics body (Box3D) nor anything else for an item not there yet
	self.set (&qfields::modelindex, 0.0f);
	// out of the server's lists until it comes
	bi::setorigin (self, self->origin);
	self.set (&qfields::use, game::Fn (fnum::item_spawn));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
