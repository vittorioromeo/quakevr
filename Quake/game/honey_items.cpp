// honey_items.cpp -- the game code of QuakeC's honey_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "decls/vr_util.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int spawnflags = 89;
constexpr int message = 99;
constexpr int think = 44;
constexpr int nextthink2 = 123;
constexpr int think2 = 122;
constexpr int use = 43;
constexpr int model = 29;
constexpr int solid = 9;
constexpr int handtouch = 120;
constexpr int mdl = 496;
constexpr int th_pain = 467;
constexpr int vr_unspawned_solid = 2871;
constexpr int modelindex = 0;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
} // namespace qb
} // namespace

namespace qc
{

// honey_items.qc:5
void itemTouch ()
{
	QCPP_ENTERF(8334, 1);
	float t0, t1;
	// if(MG1_Campaign() && self.classname == "item_sigil") { MG1_sigil_touch(); return; }
	t0 = qc::MG1_Campaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->self)->classname, QSTR(53882, "item_sigil"));
	}
	if (t0 && t1)
	{
		qc::MG1_sigil_touch();
		QCPP_LEAVE(); return;
	}
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// item_taken = FALSE;
	G->item_taken = G->cVR_OffHand;
	// self.th_die();
	QCALLD(E(G->self)->th_die);
	// if(!item_taken)
	if (!QI(G->item_taken))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions() != 0.0f;
	if (QI(t0))
	{
		// if(self.spawnflags & HONEY_SPAWNFLAG_ITEM_SECRET)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// found_secrets = found_secrets + 1;
			G->found_secrets = G->found_secrets + 1.0f;
			// WriteByte(MSG_ALL, SVC_FOUNDSECRET);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_FOUNDSECRET_);
			// self.spawnflags = self.spawnflags - (self.spawnflags & HONEY_SPAWNFLAG_ITEM_SECRET);
			t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
			t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 395717));
			QCPP_STOREP(QI(t1), QI(t0));
			// sound(self, CHAN_ITEM, "misc/secret.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(56845, "misc/secret.wav"), 1.0f, G->TRUE_);
			// centerprint(other, self.message);
			qc::centerprint(G->other, QI(QF(E(G->self)->message)));
			// self.message = string_null;
			QSETI(G->self, fld::message, 395728, G->string_null);
			// if(self.classname == "item_health" && self.spawnflags & H_MEGA) // Do nothing
			if (QCPP_SEQ(E(G->self)->classname, QSTR(54263, "item_health")) && (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_))
			{
				// SUB_Null();
				qc::SUB_Null();
				// else
				// self.think = SUB_Null;
			}
			else
			{
				QSETI(G->self, fld::think, 395739, G->SUB_Null);
				// if(self.wait && self.solid == SOLID_NOT) {
			}
		}
	}
	t0 = E(G->self)->wait;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->solid == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// self.nextthink2 = time + self.wait;
		QSETF(G->self, fld::nextthink2, 395750, G->time + E(G->self)->wait);
		// self.think2 = SUB_regen;
		QSETI(G->self, fld::think2, 395752, G->SUB_regen);
	}
	// if(item_taken == ITEM_TAKEN_FIRED)
	if (G->item_taken == G->VR_ATT_DAGGER_)
	{
		// return; // (its pickup fired them: the horn's)
		QCPP_LEAVE(); return;
	}
	// activator = other;
	G->activator = G->other;
	// SUB_UseTargets();                // fire all targets / killtargets
	qc::SUB_UseTargets();
	// };
	QCPP_LEAVE(); return;
}

// honey_items.qc:61
void item_spawn ()
{
	QCPP_ENTERF(8335, 8);
	float ternary;
	glm::vec3 lo, hi;
	// self.use = SUB_Null;
	QSETI(G->self, fld::use, 395760, G->SUB_Null);
	// self.model = self.mdl;
	QSETI(G->self, fld::model, 395763, E(G->self)->mdl);
	// self.solid = self.vr_unspawned_solid ? self.vr_unspawned_solid : SOLID_TRIGGER;
	if (E(G->self)->vr_unspawned_solid != 0.0f)
	{
		ternary = E(G->self)->vr_unspawned_solid;
	}
	else
	{
		ternary = G->TRUE_;
	}
	QSETF(G->self, fld::solid, 395771, ternary);
	// vector lo = self.mins, hi = self.maxs;
	lo = E(G->self)->mins;
	hi = E(G->self)->maxs;
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, lo, hi); // (setmodel takes a brush model's own box: a box object's is its shrunk one)
	QBUILTIN(qb::setsize, G->self, lo, hi);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.handtouch = fromPainToTouchFn(self.th_pain);
	I(OFS_RETURN) = qc::fromPainToTouchFn(QI(QF(E(G->self)->th_pain)));
	QSETI(G->self, fld::handtouch, 395787, I(OFS_RETURN));
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// if(self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_TFOG){
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - SPAWNFLAG_TRIGGER_SPAWN_TFOG;
		QSETF(G->self, fld::spawnflags, 395796, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
		// spawn_tfog(self.origin);
		qc::spawn_tfog(E(G->self)->origin);
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_items.qc:82
void item_unspawn ()
{
	QCPP_ENTERF(8336, 5);
	// self.mdl = self.model;        // so it can be restored on respawn
	QSETI(G->self, fld::mdl, 395802, E(G->self)->model);
	// self.th_pain = asPainFn(self.handtouch);
	I(OFS_RETURN) = qc::asPainFn(QI(QF(E(G->self)->handtouch)));
	QSETI(G->self, fld::th_pain, 395806, I(OFS_RETURN));
	// self.vr_unspawned_solid = self.solid;
	QSETF(G->self, fld::vr_unspawned_solid, 395809, E(G->self)->solid);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 395811, 0.0f);
	// self.model = string_null;
	QSETI(G->self, fld::model, 395813, G->string_null);
	// self.modelindex = 0; // VR: no physics body (Box3D) nor anything else for an item not there yet
	QSETF(G->self, fld::modelindex, 395815, 0.0f);
	// setorigin(self, self.origin); // out of the server's lists until it comes
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.use = item_spawn;
	QSETI(G->self, fld::use, 395820, G->item_spawn);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void itemTouch ()
{
	float *const qg = qcvm->globals;
	qc::itemTouch ();
	QCPP_DONEG();
}
void item_spawn ()
{
	float *const qg = qcvm->globals;
	qc::item_spawn ();
	QCPP_DONEG();
}
void item_unspawn ()
{
	float *const qg = qcvm->globals;
	qc::item_unspawn ();
	QCPP_DONEG();
}
} // namespace qct
