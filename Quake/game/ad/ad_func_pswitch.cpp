// ad_func_pswitch.cpp -- the game code of QuakeC's ad/ad_func_pswitch.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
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
constexpr int frame = 30;
constexpr int state = 529;
constexpr int ad_presstimersound = 3294;
constexpr int ltime = 7;
constexpr int message = 99;
constexpr int target = 90;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int spawnflags = 89;
constexpr int ad_estate = 3338;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_bsporigin = 3191;
constexpr int mdl = 496;
constexpr int movedir = 96;
constexpr int angles = 19;
constexpr int speed = 470;
constexpr int lip = 528;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int wait = 511;
constexpr int ad_presstype = 3293;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int oldorigin = 13;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_func_pswitch.qc:47
void ad_func_pswitch_ready ()
{
	QCPP_ENTERF(11077, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.frame = 0;
	QSETF(G->self, fld::frame, 523028, 0.0f);
	// self.state = ad_STATE_UP;
	QSETF(G->self, fld::state, 523030, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_pswitch.qc:57
void ad_func_pswitch_return ()
{
	QCPP_ENTERF(11078, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_DOWN) {
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (self.ad_presstimersound < time) {
		if (E(G->self)->ad_presstimersound < G->time)
		{
			// self.ad_presstimersound = time + 1;
			QSETF(G->self, fld::ad_presstimersound, 523044, G->time + 1.0f);
			// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
		}
		// self.ltime = time;
		QSETF(G->self, fld::ltime, 523052, G->time);
		// self.state = ad_STATE_MOVING;
		QSETF(G->self, fld::state, 523054, G->AID_PLASMA_);
		// ad_SUB_CalcMove (self.pos1, self.speed, ad_func_pswitch_ready);
		qc::ad_SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->ad_func_pswitch_ready);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_pswitch.qc:76
void ad_func_pswitch_finished ()
{
	QCPP_ENTERF(11079, 3);
	// if (self.message != "") {
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		// msg_entity = self;
		G->msg_entity = G->self;
		// WriteByte (ad_MSG_ALL, ad_SVC_CENTERPRINT);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_CELLS_);
		// WriteString (ad_MSG_ALL, self.message);
		qc::WriteString(G->VR_ATT_DAGGER_, QI(QF(E(G->self)->message)));
		// if (self.wait < 0) self.message = "";
		if (E(G->self)->wait < 0.0f)
		{
			QSETI(G->self, fld::message, 523074, QSTR(53425, ""));
		}
		// if (self.target != "") {
	}
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.target, world);
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->world);
		// if (self.wait < 0) self.target = "";
		if (E(G->self)->wait < 0.0f)
		{
			QSETI(G->self, fld::target, 523085, QSTR(53425, ""));
		}
		// self.frame = 1;
	}
	QSETF(G->self, fld::frame, 523087, 1.0f);
	// self.state = ad_STATE_DOWN;
	QSETF(G->self, fld::state, 523089, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.think = ad_func_pswitch_return;
	QSETI(G->self, fld::think, 523096, G->ad_func_pswitch_return);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 523099, G->time + 0.200000003f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_pswitch.qc:104
void ad_func_pswitch_use ()
{
	QCPP_ENTERF(11080, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_MOVING) return;
	if (E(G->self)->state == G->AID_PLASMA_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_UP) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_presstimersound < time) {
		if (E(G->self)->ad_presstimersound < G->time)
		{
			// self.ad_presstimersound = time + 1;
			QSETF(G->self, fld::ad_presstimersound, 523118, G->time + 1.0f);
			// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
		}
		// self.ltime = time;
		QSETF(G->self, fld::ltime, 523126, G->time);
		// self.state = ad_STATE_MOVING;
		QSETF(G->self, fld::state, 523128, G->AID_PLASMA_);
		// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_pswitch_finished);
		qc::ad_SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->ad_func_pswitch_finished);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_STATE_DOWN) {
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.think = ad_func_pswitch_return;
		QSETI(G->self, fld::think, 523138, G->ad_func_pswitch_return);
		// self.nextthink = time + 0.2;
		QSETF(G->self, fld::nextthink, 523141, G->time + 0.200000003f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_pswitch.qc:132
void ad_func_pswitch_on ()
{
	QCPP_ENTERF(11081, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 523152, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 523154, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 523156, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 523158, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setorigin(self, self.pos1);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
	// self.state = ad_STATE_UP;
	QSETF(G->self, fld::state, 523166, G->VR_ATT_DAGGER_);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 523168, G->ad_SUB_Null);
	// self.frame = 0;
	QSETF(G->self, fld::frame, 523170, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_pswitch.qc:154
void ad_func_pswitch_off ()
{
	QCPP_ENTERF(11082, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 523177, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 523179, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 523181, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// setorigin(self, self.pos1);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
	// self.state = ad_STATE_UP;
	QSETF(G->self, fld::state, 523195, G->VR_ATT_DAGGER_);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 523197, G->ad_SUB_Null);
	// self.frame = 0;
	QSETF(G->self, fld::frame, 523199, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_pswitch.qc:173
void ad_func_pressureswitch ()
{
	QCPP_ENTERF(11083, 1);
	float t0;
	int t1;
	glm::vec3 v0, v1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 523209, G->ad_SOUND_EMPTY);
	}
	// if (self.sounds == 0) self.noise = "buttons/airbut1.wav";
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 0:
		QSETI(G->self, fld::noise, 523214, QSTR(56434, "buttons/airbut1.wav"));
		// else if (self.sounds == 1) self.noise = "buttons/switch21.wav";
		break;
	case 1:
		QSETI(G->self, fld::noise, 523220, QSTR(56435, "buttons/switch21.wav"));
		// else if (self.sounds == 2) self.noise = "buttons/switch02.wav";
		break;
	case 2:
		QSETI(G->self, fld::noise, 523226, QSTR(56436, "buttons/switch02.wav"));
		// else if (self.sounds == 3) self.noise = "buttons/switch04.wav";
		break;
	case 3:
		QSETI(G->self, fld::noise, 523232, QSTR(56437, "buttons/switch04.wav"));
		// else if (self.sounds == 4) self.noise = ad_SOUND_EMPTY;
		break;
	case 4:
		QSETI(G->self, fld::noise, 523238, G->ad_SOUND_EMPTY);
		break;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (self.noise1 == "") self.noise1 = self.noise;
	if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise1, 523246, E(G->self)->noise);
	}
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_classtype = ad_CT_FUNCPSWITCH;
	QSETF(G->self, fld::ad_classtype, 523252, G->ad_CT_FUNCPSWITCH);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	QSETF(G->self, fld::ad_classgroup, 523254, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 523256, G->TRUE_);
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 523259, E(G->self)->model);
	// self.movedir = '0 0 -1';
	QSETV3(G->self, fld::movedir, 523261, glm::vec3(0.0f, 0.0f, -1.0f));
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 523263, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (!self.speed) self.speed = 40;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 523267, 40.0f);
	}
	// if (!self.lip) self.lip = 4;
	if (!QI(E(G->self)->lip))
	{
		QSETF(G->self, fld::lip, 523271, 4.0f);
	}
	// self.state = ad_STATE_UP;
	QSETF(G->self, fld::state, 523273, G->VR_ATT_DAGGER_);
	// self.health = self.max_health = 0;
	QSETF(G->self, fld::max_health, 523275, 0.0f);
	QSETF(G->self, fld::health, 523277, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 523279, 0.0f);
	// self.wait = -1;
	QSETF(G->self, fld::wait, 523281, -1.0f);
	// self.ad_presstype = self.ad_presstimersound = 0;
	QSETF(G->self, fld::ad_presstimersound, 523283, 0.0f);
	QSETF(G->self, fld::ad_presstype, 523285, 0.0f);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 523287, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 523289, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 523295, E(G->self)->origin);
	// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	v0 = E(G->self)->pos1;
	v1 = E(G->self)->movedir;
	v0 = v0 + (v1 * (qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size)) - E(G->self)->lip));
	QSETV3(G->self, fld::pos2, 523307, v0);
	// if (self.spawnflags & ad_BUTTON_STARTDIS && self.targetname == "") {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// dprint("\b[PSWITCH]\b Starting DISABLED with no targetname!\n");
		QBUILTIN(qb::dprint, QSTR(68419, "......... Starting DISABLED with no targetname!\n"));
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::oldorigin, 523321, QV(OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF && self.targetname == "") {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// dprint("\b[PSWITCH]\b Starting OFF with no targetname!\n");
		QBUILTIN(qb::dprint, QSTR(68420, "......... Starting OFF with no targetname!\n"));
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::oldorigin, 523341, QV(OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 523360, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_pswitch_on;
	QSETI(G->self, fld::ad_estate_on, 523362, G->ad_func_pswitch_on);
	// self.ad_estate_off = ad_func_pswitch_off;
	QSETI(G->self, fld::ad_estate_off, 523364, G->ad_func_pswitch_off);
	// self.ad_estate_use = ad_func_pswitch_use;
	QSETI(G->self, fld::ad_estate_use, 523366, G->ad_func_pswitch_use);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_pswitch_ready ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pswitch_ready ();
	QCPP_DONEG();
}
void ad_func_pswitch_return ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pswitch_return ();
	QCPP_DONEG();
}
void ad_func_pswitch_finished ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pswitch_finished ();
	QCPP_DONEG();
}
void ad_func_pswitch_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pswitch_use ();
	QCPP_DONEG();
}
void ad_func_pswitch_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pswitch_on ();
	QCPP_DONEG();
}
void ad_func_pswitch_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pswitch_off ();
	QCPP_DONEG();
}
void ad_func_pressureswitch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pressureswitch ();
	QCPP_DONEG();
}
} // namespace qct
