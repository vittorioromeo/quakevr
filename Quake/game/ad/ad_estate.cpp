// ad_estate.cpp -- the game code of QuakeC's ad/ad_estate.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_estate.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int dprint = 22;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_entity_state_on = 9785;
constexpr int ad_entity_state_off = 9786;
constexpr int ad_entity_state_disable = 9787;
constexpr int ad_entity_state_reset = 9788;
constexpr int ad_entity_state_aframe = 9789;
constexpr int ad_entity_state_use = 9790;
constexpr int ad_trigger_entitystate_target = 9791;
constexpr int ad_trigger_entitystate_fire = 9792;
constexpr int ad_trigger_entitystate_use = 9793;
constexpr int ad_trigger_entitystate_off = 9794;
constexpr int ad_trigger_entitystate_on = 9795;
constexpr int ad_trigger_entitystate_disable = 9796;
constexpr int ad_trigger_entitystate_reset = 9797;
constexpr int ad_trigger_entitystate_aframe = 9798;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_estate.qc:44
void ad_entity_state_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_entity_state_on, 2);
	// if (self.ad_estate_on) self.ad_estate_on();
	if (E(G->self)->ad_estate_on)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		return;
	}
	// else self.ad_estate = ad_ESTATE_ON;
	game::self ().set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_estate.qc:48
void ad_entity_state_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_entity_state_off, 2);
	const Ent self = game::self ();
	// if (self.ad_estate_off) self.ad_estate_off();
	if (self->ad_estate_off)
	{
		QCALLD(self->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_estate.qc:52
void ad_entity_state_disable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_entity_state_disable, 2);
	const Ent self = game::self ();
	// if (self.ad_estate_disable) self.ad_estate_disable();
	if (self->ad_estate_disable)
	{
		QCALLD(self->ad_estate_disable);
	}
	// self.ad_estate = ad_ESTATE_DISABLE;
	self.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_estate.qc:56
void ad_entity_state_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_entity_state_reset, 2);
	// if (self.ad_estate_reset) self.ad_estate_reset();
	if (E(G->self)->ad_estate_reset)
	{
		QCALLD(E(G->self)->ad_estate_reset);
	}
	// };
}

// ad/ad_estate.qc:59
void ad_entity_state_aframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_entity_state_aframe, 2);
	const Ent self = game::self ();
	// if (self.ad_estate_aframe) {
	if (self->ad_estate_aframe)
	{
		// if (other.state == 0) self.frame = 0;
		if (E(G->other)->state == 0.0f)
		{
			self.set (&qfields::frame, 0.0f);
			// };
			return;
		}
		// else self.frame = 1;
		self.set (&qfields::frame, 1.0f);
	}
	// };
}

// ad/ad_estate.qc:70
void ad_entity_state_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_entity_state_use, 3);
	// if (other.ad_estate_trigger) {
	if (E(G->other)->ad_estate_trigger != 0.0f)
	{
		// if (other.ad_estate_trigger & ad_ESTATE_ON) ad_entity_state_on();
		if ((float)((int)E(G->other)->ad_estate_trigger & (int)G->TRUE_) != 0.0f)
		{
			qc::ad_entity_state_on();
			// else if (other.ad_estate_trigger & ad_ESTATE_OFF) ad_entity_state_off();
			goto s446113;
		}
		if ((float)((int)E(G->other)->ad_estate_trigger & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::ad_entity_state_off();
			// else if (other.ad_estate_trigger & ad_ESTATE_DISABLE) ad_entity_state_disable();
			goto s446113;
		}
		if ((float)((int)E(G->other)->ad_estate_trigger & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			qc::ad_entity_state_disable();
			// else if (other.ad_estate_trigger & ad_ESTATE_RESET) ad_entity_state_reset();
			goto s446113;
		}
		if ((float)((int)E(G->other)->ad_estate_trigger & (int)G->FL_CLIENT_) != 0.0f)
		{
			qc::ad_entity_state_reset();
			// else if (other.ad_estate_trigger & ad_ESTATE_AFRAME) ad_entity_state_aframe();
			goto s446113;
		}
		if (!((float)((int)E(G->other)->ad_estate_trigger & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)) goto s446113;
		qc::ad_entity_state_aframe();
		// };
		return;
	}
	// if (self.ad_estate == ad_ESTATE_DISABLE) return;
	if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// if (self.ad_estate_use) self.ad_estate_use();
	if (E(G->self)->ad_estate_use)
	{
		QCALLD(E(G->self)->ad_estate_use);
		// };
		return;
	}
	// else if (self.ad_estate == ad_ESTATE_OFF) ad_entity_state_on();
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		qc::ad_entity_state_on();
		// };
		return;
	}
	// else ad_entity_state_off();
	qc::ad_entity_state_off();
	// };
s446113:
}

// ad/ad_estate.qc:108
void ad_trigger_entitystate_target (int ad_targstr)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_entitystate_target, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_t, ad_stemp, ad_otemp;
	// ad_t = find(world, targetname, ad_targstr);
	ad_t = QBUILTINI(qb::find, G->world, fld::targetname, ad_targstr);
	// ad_stemp = self; ad_otemp = other; // Store self/other
	ad_stemp = G->self.ofs ();
	ad_otemp = G->other.ofs ();
	// while(ad_t) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_t) break;
		// if ( !(ad_t.flags & ad_FL_CLIENT) && !(ad_t.flags & ad_FL_MONSTER)) {
		t0 = !(float)((int)E(ad_t)->flags & (int)G->FL_CLIENT_);
		if (QI(t0))
		{
			t1 = !(float)((int)E(ad_t)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			// if (ad_t.use != ad_SUB_Null) {
			if (E(ad_t)->use != G->ad_SUB_Null)
			{
				// if (ad_t.use) {
				if (E(ad_t)->use)
				{
					// self = ad_t; other = ad_stemp;  // Switch self/other
					G->self = Ent (ad_t);
					G->other = Ent (ad_stemp);
					// ad_entity_state_use();    // Update entity state
					qc::ad_entity_state_use();
					// self = ad_stemp; other = ad_otemp; // Restore self/other
					G->self = Ent (ad_stemp);
					G->other = Ent (ad_otemp);
				}
				// ad_t = find(ad_t, targetname, ad_targstr);
			}
		}
		ad_t = QBUILTINI(qb::find, ad_t, fld::targetname, ad_targstr);
	}
	// }
	// };
}

// ad/ad_estate.qc:133
void ad_trigger_entitystate_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_entitystate_fire, 3);
	const Ent self = game::self ();
	// if (self.noise != "")
	if (QI(QCPP_SNE(self->noise, QSTR(53425, ""))))
	{
		// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), self->volume, G->TRUE_);
	}
	// if (self.target != "") ad_trigger_entitystate_target(self.target);
	if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
	{
		qc::ad_trigger_entitystate_target(QI(self->target.bits ()));
	}
	// if (self.ad_target2 != "") ad_trigger_entitystate_target(self.ad_target2);
	if (QI(QCPP_SNE(self->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_entitystate_target(QI(self->ad_target2.bits ()));
	}
	// if (self.wait < 0) self.ad_attack_finished = time + ad_LARGE_TIMER;
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, G->time + G->ad_LARGE_TIMER);
	}
	// };
}

// ad/ad_estate.qc:147
void ad_trigger_entitystate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_entitystate_use, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.delay > 0) {
	if (self->delay > 0.0f)
	{
		// self.think = ad_trigger_entitystate_fire;
		self.set (&qfields::think, G->ad_trigger_entitystate_fire);
		// if (self.cnt <= 0) self.cnt = 0;
		if (self->cnt <= 0.0f)
		{
			self.set (&qfields::cnt, 0.0f);
		}
		// self.nextthink = time + self.delay + (random() * self.cnt);
		t0 = G->time + self->delay;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * self->cnt);
		self.set (&qfields::nextthink, t0);
		// };
		return;
	}
	// else ad_trigger_entitystate_fire();
	qc::ad_trigger_entitystate_fire();
	// };
}

// ad/ad_estate.qc:163
void ad_trigger_entitystate_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_entitystate_off, 3);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_ESTATE;
	self.set (&qfields::ad_classtype, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate_trigger, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_estate.qc:173
void ad_trigger_entitystate_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_entitystate_on, 3);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_ESTATE;
	self.set (&qfields::ad_classtype, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_ON;
	self.set (&qfields::ad_estate_trigger, G->TRUE_);
	// };
}

// ad/ad_estate.qc:183
void ad_trigger_entitystate_disable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_entitystate_disable, 3);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_ESTATE;
	self.set (&qfields::ad_classtype, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_DISABLE;
	self.set (&qfields::ad_estate_trigger, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_estate.qc:193
void ad_trigger_entitystate_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_entitystate_reset, 3);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_ESTATE;
	self.set (&qfields::ad_classtype, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_RESET;
	self.set (&qfields::ad_estate_trigger, G->FL_CLIENT_);
	// };
}

// ad/ad_estate.qc:203
void ad_trigger_entitystate_aframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_entitystate_aframe, 3);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_ESTATE;
	self.set (&qfields::ad_classtype, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_AFRAME;
	self.set (&qfields::ad_estate_trigger, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_entity_state_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_entity_state_on ();
	QCPP_DONEG();
}
void ad_entity_state_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_entity_state_off ();
	QCPP_DONEG();
}
void ad_entity_state_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_entity_state_disable ();
	QCPP_DONEG();
}
void ad_entity_state_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_entity_state_reset ();
	QCPP_DONEG();
}
void ad_entity_state_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_entity_state_aframe ();
	QCPP_DONEG();
}
void ad_entity_state_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_entity_state_use ();
	QCPP_DONEG();
}
void ad_trigger_entitystate_target ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_entitystate_target (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_trigger_entitystate_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_entitystate_fire ();
	QCPP_DONEG();
}
void ad_trigger_entitystate_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_entitystate_use ();
	QCPP_DONEG();
}
void ad_trigger_entitystate_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_entitystate_off ();
	QCPP_DONEG();
}
void ad_trigger_entitystate_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_entitystate_on ();
	QCPP_DONEG();
}
void ad_trigger_entitystate_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_entitystate_disable ();
	QCPP_DONEG();
}
void ad_trigger_entitystate_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_entitystate_reset ();
	QCPP_DONEG();
}
void ad_trigger_entitystate_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_entitystate_aframe ();
	QCPP_DONEG();
}
} // namespace qct
