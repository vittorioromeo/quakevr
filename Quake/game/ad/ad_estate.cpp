// ad_estate.cpp -- the game code of QuakeC's ad/ad_estate.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_estate = 3338;
constexpr int frame = 30;
constexpr int targetname = 91;
constexpr int ad_attack_finished = 3034;
constexpr int think = 44;
constexpr int cnt = 519;
constexpr int nextthink = 46;
constexpr int ad_classtype = 3226;
constexpr int use = 43;
constexpr int ad_estate_trigger = 3337;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_estate.qc:44
void ad_entity_state_on ()
{
	QCPP_ENTERF(9785, 2);
	// if (self.ad_estate_on) self.ad_estate_on();
	if (E(G->self)->ad_estate_on)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 446031, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:48
void ad_entity_state_off ()
{
	QCPP_ENTERF(9786, 2);
	// if (self.ad_estate_off) self.ad_estate_off();
	if (E(G->self)->ad_estate_off)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 446039, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:52
void ad_entity_state_disable ()
{
	QCPP_ENTERF(9787, 2);
	// if (self.ad_estate_disable) self.ad_estate_disable();
	if (E(G->self)->ad_estate_disable)
	{
		QCALLD(E(G->self)->ad_estate_disable);
	}
	// self.ad_estate = ad_ESTATE_DISABLE;
	QSETF(G->self, fld::ad_estate, 446046, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:56
void ad_entity_state_reset ()
{
	QCPP_ENTERF(9788, 2);
	// if (self.ad_estate_reset) self.ad_estate_reset();
	if (E(G->self)->ad_estate_reset)
	{
		QCALLD(E(G->self)->ad_estate_reset);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:59
void ad_entity_state_aframe ()
{
	QCPP_ENTERF(9789, 2);
	// if (self.ad_estate_aframe) {
	if (E(G->self)->ad_estate_aframe)
	{
		// if (other.state == 0) self.frame = 0;
		if (E(G->other)->state == 0.0f)
		{
			QSETF(G->self, fld::frame, 446059, 0.0f);
			// };
			QCPP_LEAVE(); return;
		}
		// else self.frame = 1;
		QSETF(G->self, fld::frame, 446062, 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:70
void ad_entity_state_use ()
{
	QCPP_ENTERF(9790, 3);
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
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate == ad_ESTATE_DISABLE) return;
	if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate_use) self.ad_estate_use();
	if (E(G->self)->ad_estate_use)
	{
		QCALLD(E(G->self)->ad_estate_use);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_estate == ad_ESTATE_OFF) ad_entity_state_on();
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		qc::ad_entity_state_on();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_off();
	qc::ad_entity_state_off();
	// };
s446113:
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:108
void ad_trigger_entitystate_target (int ad_targstr)
{
	QCPP_ENTERF(9791, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_t, ad_stemp, ad_otemp;
	// ad_t = find(world, targetname, ad_targstr);
	ad_t = QBUILTINI(qb::find, G->world, fld::targetname, ad_targstr);
	// ad_stemp = self; ad_otemp = other; // Store self/other
	ad_stemp = G->self;
	ad_otemp = G->other;
	// while(ad_t) {
	for (;;)
	{
		QCPP_LOOP(1);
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
					G->self = ad_t;
					G->other = ad_stemp;
					// ad_entity_state_use();    // Update entity state
					qc::ad_entity_state_use();
					// self = ad_stemp; other = ad_otemp; // Restore self/other
					G->self = ad_stemp;
					G->other = ad_otemp;
				}
				// ad_t = find(ad_t, targetname, ad_targstr);
			}
		}
		ad_t = QBUILTINI(qb::find, ad_t, fld::targetname, ad_targstr);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:133
void ad_trigger_entitystate_fire ()
{
	QCPP_ENTERF(9792, 3);
	// if (self.noise != "")
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// if (self.target != "") ad_trigger_entitystate_target(self.target);
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		qc::ad_trigger_entitystate_target(QI(QF(E(G->self)->target)));
	}
	// if (self.ad_target2 != "") ad_trigger_entitystate_target(self.ad_target2);
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_entitystate_target(QI(QF(E(G->self)->ad_target2)));
	}
	// if (self.wait < 0) self.ad_attack_finished = time + ad_LARGE_TIMER;
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::ad_attack_finished, 446171, G->time + G->ad_LARGE_TIMER);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:147
void ad_trigger_entitystate_use ()
{
	QCPP_ENTERF(9793, 3);
	float t0;
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.delay > 0) {
	if (E(G->self)->delay > 0.0f)
	{
		// self.think = ad_trigger_entitystate_fire;
		QSETI(G->self, fld::think, 446181, G->ad_trigger_entitystate_fire);
		// if (self.cnt <= 0) self.cnt = 0;
		if (E(G->self)->cnt <= 0.0f)
		{
			QSETF(G->self, fld::cnt, 446186, 0.0f);
		}
		// self.nextthink = time + self.delay + (random() * self.cnt);
		t0 = G->time + E(G->self)->delay;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->cnt);
		QSETF(G->self, fld::nextthink, 446194, t0);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_trigger_entitystate_fire();
	qc::ad_trigger_entitystate_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:163
void ad_trigger_entitystate_off ()
{
	QCPP_ENTERF(9794, 3);
	// self.ad_classtype = ad_CT_ESTATE;
	QSETF(G->self, fld::ad_classtype, 446199, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 446210, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate_trigger, 446212, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:173
void ad_trigger_entitystate_on ()
{
	QCPP_ENTERF(9795, 3);
	// self.ad_classtype = ad_CT_ESTATE;
	QSETF(G->self, fld::ad_classtype, 446215, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 446226, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate_trigger, 446228, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:183
void ad_trigger_entitystate_disable ()
{
	QCPP_ENTERF(9796, 3);
	// self.ad_classtype = ad_CT_ESTATE;
	QSETF(G->self, fld::ad_classtype, 446231, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 446242, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_DISABLE;
	QSETF(G->self, fld::ad_estate_trigger, 446244, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:193
void ad_trigger_entitystate_reset ()
{
	QCPP_ENTERF(9797, 3);
	// self.ad_classtype = ad_CT_ESTATE;
	QSETF(G->self, fld::ad_classtype, 446247, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 446258, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_RESET;
	QSETF(G->self, fld::ad_estate_trigger, 446260, G->FL_CLIENT_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_estate.qc:203
void ad_trigger_entitystate_aframe ()
{
	QCPP_ENTERF(9798, 3);
	// self.ad_classtype = ad_CT_ESTATE;
	QSETF(G->self, fld::ad_classtype, 446263, G->ad_CT_ESTATE);
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.target == "") dprint("\b[ENTSTATE]\b Missing target!\n");
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(66939, ".......... Missing target!\n"));
	}
	// if (self.targetname != "") self.use = ad_trigger_entitystate_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 446274, G->ad_trigger_entitystate_use);
	}
	// self.ad_estate_trigger = ad_ESTATE_AFRAME;
	QSETF(G->self, fld::ad_estate_trigger, 446276, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// };
	QCPP_LEAVE(); return;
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
