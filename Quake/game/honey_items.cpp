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
namespace g
{
} // namespace g
namespace fld
{
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int itemTouch = 8334;
constexpr int item_spawn = 8335;
constexpr int item_unspawn = 8336;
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
	float t0, t1;
	// if(MG1_Campaign() && self.classname == "item_sigil") { MG1_sigil_touch(); return; }
	t0 = qc::MG1_Campaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (E (G->self)->classname, qstr::item_sigil);
	}
	if (t0 && t1)
	{
		qc::MG1_sigil_touch ();
		return;
	}
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(other.health <= 0)
	if (E (G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// item_taken = FALSE;
	G->item_taken = 0.0f;
	// self.th_die();
	QCALLD (E (G->self)->th_die);
	// if(!item_taken)
	if (!QI (G->item_taken))
	{
		// return;
		return;
	}
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f;
	if (QI (t0))
	{
		// if(self.spawnflags & HONEY_SPAWNFLAG_ITEM_SECRET)
		if ((float)((int)E (G->self)->spawnflags & (int)qk::HONEY_SPAWNFLAG_ITEM_SECRET) != 0.0f)
		{
			// found_secrets = found_secrets + 1;
			G->found_secrets = G->found_secrets + 1.0f;
			// WriteByte(MSG_ALL, SVC_FOUNDSECRET);
			qc::WriteByte (to::everyone (), qk::SVC_FOUNDSECRET);
			// self.spawnflags = self.spawnflags - (self.spawnflags & HONEY_SPAWNFLAG_ITEM_SECRET);
			t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::HONEY_SPAWNFLAG_ITEM_SECRET);
			t1 = QF (QCPP_ADDRESS (G->self, fld::spawnflags, 395717));
			QCPP_STOREP (QI (t1), QI (t0));
			// sound(self, CHAN_ITEM, "misc/secret.wav", 1, ATTN_NORM);
			qc::sound (G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::misc_secret_wav, 1.0f, qk::ATTN_NORM);
			// centerprint(other, self.message);
			qc::centerprint (G->other, game::Str (QI (E (G->self)->message.bits ())));
			// self.message = string_null;
			game::self ().set (&qfields::message, G->string_null);
			// if(self.classname == "item_health" && self.spawnflags & H_MEGA) // Do nothing
			if (QCPP_SEQ (E (G->self)->classname, qstr::item_health) &&
			    (float)((int)E (G->self)->spawnflags & (int)qk::H_MEGA))
			{
				// SUB_Null();
				qc::SUB_Null ();
				// else
				// self.think = SUB_Null;
			}
			else
			{
				game::self ().set (&qfields::think, G->SUB_Null);
				// if(self.wait && self.solid == SOLID_NOT) {
			}
		}
	}
	t0 = E (G->self)->wait;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->solid == qk::SOLID_NOT;
	}
	if (t0 && t1)
	{
		// self.nextthink2 = time + self.wait;
		game::self ().set (&qfields::nextthink2, G->time + E (G->self)->wait);
		// self.think2 = SUB_regen;
		game::self ().set (&qfields::think2, G->SUB_regen);
	}
	// if(item_taken == ITEM_TAKEN_FIRED)
	if (G->item_taken == qk::ITEM_TAKEN_FIRED)
	{
		// return; // (its pickup fired them: the horn's)
		return;
	}
	// activator = other;
	G->activator = G->other;
	// SUB_UseTargets();                // fire all targets / killtargets
	qc::SUB_UseTargets ();
	// };
}

// honey_items.qc:61
void item_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_spawn);
	float ternary;
	glm::vec3 lo, hi;
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// self.model = self.mdl;
	self.set (&qfields::model, self->mdl);
	// self.solid = self.vr_unspawned_solid ? self.vr_unspawned_solid : SOLID_TRIGGER;
	if (self->vr_unspawned_solid != 0.0f)
	{
		ternary = self->vr_unspawned_solid;
	}
	else
	{
		ternary = qk::SOLID_TRIGGER;
	}
	self.set (&qfields::solid, ternary);
	// vector lo = self.mins, hi = self.maxs;
	lo = self->mins;
	hi = self->maxs;
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, lo, hi); // (setmodel takes a brush model's own box: a box object's is its shrunk one)
	bi::setsize (self, lo, hi);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// self.handtouch = fromPainToTouchFn(self.th_pain);
	self.set (&qfields::handtouch, game::Fn (qc::fromPainToTouchFn (QI (self->th_pain.bits ()))));
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// if(self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_TFOG){
	if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_TFOG) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - SPAWNFLAG_TRIGGER_SPAWN_TFOG;
		self.set (&qfields::spawnflags, self->spawnflags - qk::SPAWNFLAG_TRIGGER_SPAWN_TFOG);
		// spawn_tfog(self.origin);
		qc::spawn_tfog (self->origin);
	}
	// }
}

// honey_items.qc:82
void item_unspawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_unspawn);
	// self.mdl = self.model;        // so it can be restored on respawn
	self.set (&qfields::mdl, self->model);
	// self.th_pain = asPainFn(self.handtouch);
	self.set (&qfields::th_pain, game::Fn (qc::asPainFn (QI (self->handtouch.bits ()))));
	// self.vr_unspawned_solid = self.solid;
	self.set (&qfields::vr_unspawned_solid, self->solid);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// self.modelindex = 0; // VR: no physics body (Box3D) nor anything else for an item not there yet
	self.set (&qfields::modelindex, 0.0f);
	// setorigin(self, self.origin); // out of the server's lists until it comes
	bi::setorigin (self, self->origin);
	// self.use = item_spawn;
	self.set (&qfields::use, G->item_spawn);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void itemTouch ()
{
	float* const qg = qcvm->globals;
	qc::itemTouch ();
	QCPP_DONEG ();
}
void item_spawn ()
{
	float* const qg = qcvm->globals;
	qc::item_spawn (game::self ());
	QCPP_DONEG ();
}
void item_unspawn ()
{
	float* const qg = qcvm->globals;
	qc::item_unspawn (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
