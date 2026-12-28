// ad_hiprot.cpp -- the game code of QuakeC's ad/ad_hiprot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_hiprot.h"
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
constexpr int angles = 19;
constexpr int ad_group = 3671;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_SUB_NormalizeAngles = 9799;
constexpr int ad_hurt_setdamage = 9800;
constexpr int ad_info_rotate = 9801;
constexpr int ad_RotateTargets = 9802;
constexpr int ad_RotateTargetsFinal = 9803;
constexpr int ad_SetTargetOrigin = 9804;
constexpr int ad_LinkRotateTargets = 9805;
constexpr int ad_SetDamageOnTargets = 9806;
constexpr int ad_rotate_entity_think = 9807;
constexpr int ad_rotate_entity_use = 9808;
constexpr int ad_rotate_entity_firstthink = 9809;
constexpr int ad_func_rotate_entity = 9810;
constexpr int ad_path_rotate = 9811;
constexpr int ad_rotate_train_think = 9812;
constexpr int ad_rotate_train_use = 9813;
constexpr int ad_rotate_train_wait = 9814;
constexpr int ad_rotate_train_stop = 9815;
constexpr int ad_rotate_train_next = 9816;
constexpr int ad_rotate_train_find = 9817;
constexpr int ad_rotate_train = 9818;
constexpr int ad_func_rotate_train = 9819;
constexpr int ad_movewall_touch = 9820;
constexpr int ad_movewall_blocked = 9821;
constexpr int ad_movewall_think = 9822;
constexpr int ad_func_movewall = 9823;
constexpr int ad_rotate_object_move = 9824;
constexpr int ad_rotate_object = 9825;
constexpr int ad_rotate_door_think2 = 9826;
constexpr int ad_rotate_door_think = 9827;
constexpr int ad_rotate_door_reversedirection = 9828;
constexpr int ad_rotate_door_group_reversedirection = 9829;
constexpr int ad_rotate_door_use = 9830;
constexpr int ad_func_rotate_door = 9831;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm doors_airdoor1_wav {56710}; // "doors/airdoor1.wav"
constexpr game::StrImm doors_airdoor2_wav {56711}; // "doors/airdoor2.wav"
constexpr game::StrImm doors_basesec1_wav {56712}; // "doors/basesec1.wav"
constexpr game::StrImm doors_basesec2_wav {56713}; // "doors/basesec2.wav"
constexpr game::StrImm doors_drclos4_wav {55537}; // "doors/drclos4.wav"
constexpr game::StrImm doors_latch2_wav {56708}; // "doors/latch2.wav"
constexpr game::StrImm doors_winch2_wav {56709}; // "doors/winch2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_movewall {62267}; // "func_movewall"
constexpr game::StrImm func_rotate_door {62274}; // "func_rotate_door"
constexpr game::StrImm info_rotate {66945}; // "info_rotate"
constexpr game::StrImm missing_target_nl {66944}; // "........... missing target!\n"
constexpr game::StrImm missing_target_nl_2 {66946}; // ".......... missing target!\n"
constexpr game::StrImm next_target_is_not_path_rotate {66940}; // "........... Next target is not path_rotate\n"
constexpr game::StrImm no_next_target_nl {66941}; // "........... No next target\n"
constexpr game::StrImm no_speed_is_defined_nl {66942}; // "........... No speed is defined!\n"
constexpr game::StrImm path_rotate {62269}; // "path_rotate"
constexpr game::StrImm plats_train1_wav {56768}; // "plats/train1.wav"
constexpr game::StrImm plats_train2_wav {56767}; // "plats/train2.wav"
constexpr game::StrImm rotate_object {62266}; // "rotate_object"
constexpr game::StrImm rotate_train_not_supported_anymore_nl {66943}; // "........ rotate_train not supported anymore!\n"
constexpr game::StrImm trigger_hurt {62268}; // "trigger_hurt"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_hiprot.qc:93
glm::vec3 ad_SUB_NormalizeAngles (glm::vec3 ad_ang)
{
	const FnFrame frame (fnum::ad_SUB_NormalizeAngles);
	// while( ad_ang_x > 360 ) ad_ang_x = ad_ang_x - 360;
	for (;;)
	{
		frame.loop ();
		if (!(ad_ang.x > 360.0f))
			break;
		ad_ang.x = ad_ang.x - 360.0f;
	}
	// while( ad_ang_x < 0 ) ad_ang_x = ad_ang_x + 360;
	for (;;)
	{
		frame.loop ();
		if (!(ad_ang.x < 0.0f))
			break;
		ad_ang.x = ad_ang.x + 360.0f;
	}
	// while( ad_ang_y > 360 ) ad_ang_y = ad_ang_y - 360;
	for (;;)
	{
		frame.loop ();
		if (!(ad_ang.y > 360.0f))
			break;
		ad_ang.y = ad_ang.y - 360.0f;
	}
	// while( ad_ang_y < 0 ) ad_ang_y = ad_ang_y + 360;
	for (;;)
	{
		frame.loop ();
		if (!(ad_ang.y < 0.0f))
			break;
		ad_ang.y = ad_ang.y + 360.0f;
	}
	// while( ad_ang_z > 360 ) ad_ang_z = ad_ang_z - 360;
	for (;;)
	{
		frame.loop ();
		if (!(ad_ang.z > 360.0f))
			break;
		ad_ang.z = ad_ang.z - 360.0f;
	}
	// while( ad_ang_z < 0 ) ad_ang_z = ad_ang_z + 360;
	for (;;)
	{
		frame.loop ();
		if (!(ad_ang.z < 0.0f))
			break;
		ad_ang.z = ad_ang.z + 360.0f;
	}
	// return ad_ang;
	return ad_ang;
}

// ad/ad_hiprot.qc:106
void ad_hurt_setdamage (Ent ad_ent, float ad_amount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hurt_setdamage);
	// ad_ent.dmg = ad_amount;
	ad_ent.set (&qfields::dmg, ad_amount);
	// if ( !ad_amount ) ad_ent.solid = ad_SOLID_NOT;
	if (!QI (ad_amount))
	{
		ad_ent.set (&qfields::solid, 0.0f);
		// else ad_ent.solid = ad_SOLID_TRIGGER;
	}
	else
	{
		ad_ent.set (&qfields::solid, qk::SOLID_TRIGGER);
		// ad_ent.nextthink = -1;
	}
	ad_ent.set (&qfields::nextthink, -1.0f);
	// };
}

// ad/ad_hiprot.qc:166
void ad_info_rotate ()
{
	const FnFrame frame (fnum::ad_info_rotate);
	// };
}

// ad/ad_hiprot.qc:178
void ad_RotateTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RotateTargets);
	int ad_ent;
	glm::vec3 ad_vx, ad_vy, ad_vz, ad_org, v0;
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_ent = find( world, targetname, self.target);
	ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while( ad_ent ) {
	for (;;)
	{
		frame.loop ();
		if (!ad_ent)
			break;
		// if ( ad_ent.ad_rotate_type == ad_OBJECT_SETORIGIN ) {
		if (E (ad_ent)->ad_rotate_type == qk::OBJECT_SETORIGIN)
		{
			// ad_org = ad_ent.oldorigin;
			ad_org = E (ad_ent)->oldorigin;
			// ad_vx = ( v_forward * ad_org_x );
			ad_vx = G->v_forward * ad_org.x;
			// ad_vy = ( v_right   * ad_org_y );
			ad_vy = G->v_right * ad_org.y;
			// ad_vy = ad_vy * -1;
			ad_vy = ad_vy * -1.0f;
			// ad_vz = ( v_up      * ad_org_z );
			ad_vz = G->v_up * ad_org.z;
			// ad_ent.ad_neworigin = ad_vx + ad_vy + ad_vz;
			Ent (ad_ent).set (&qfields::ad_neworigin, (ad_vx + ad_vy) + ad_vz);
			// setorigin( ad_ent, ad_ent.ad_neworigin + self.origin );
			bi::setorigin (Ent (ad_ent), E (ad_ent)->ad_neworigin + self->origin);
			// else if ( ad_ent.ad_rotate_type == ad_OBJECT_ROTATE ) {
		}
		else if (E (ad_ent)->ad_rotate_type == qk::OBJECT_ROTATE)
		{
			// ad_ent.angles = self.angles;
			Ent (ad_ent).set (&qfields::angles, self->angles);
			// ad_org = ad_ent.oldorigin;
			ad_org = E (ad_ent)->oldorigin;
			// ad_vx = ( v_forward * ad_org_x );
			ad_vx = G->v_forward * ad_org.x;
			// ad_vy = ( v_right   * ad_org_y );
			ad_vy = G->v_right * ad_org.y;
			// ad_vy = ad_vy * -1;
			ad_vy = ad_vy * -1.0f;
			// ad_vz = ( v_up      * ad_org_z );
			ad_vz = G->v_up * ad_org.z;
			// ad_ent.ad_neworigin = ad_vx + ad_vy + ad_vz;
			Ent (ad_ent).set (&qfields::ad_neworigin, (ad_vx + ad_vy) + ad_vz);
			// setorigin( ad_ent, ad_ent.ad_neworigin + self.origin );
			bi::setorigin (Ent (ad_ent), E (ad_ent)->ad_neworigin + self->origin);
			// else {
			// ad_org = ad_ent.oldorigin;
		}
		else
		{
			ad_org = E (ad_ent)->oldorigin;
			// ad_vx = ( v_forward * ad_org_x );
			ad_vx = G->v_forward * ad_org.x;
			// ad_vy = ( v_right   * ad_org_y );
			ad_vy = G->v_right * ad_org.y;
			// ad_vy = ad_vy * -1;
			ad_vy = ad_vy * -1.0f;
			// ad_vz = ( v_up      * ad_org_z );
			ad_vz = G->v_up * ad_org.z;
			// ad_ent.ad_neworigin = ad_vx + ad_vy + ad_vz;
			Ent (ad_ent).set (&qfields::ad_neworigin, (ad_vx + ad_vy) + ad_vz);
			// ad_ent.ad_neworigin = self.origin - self.oldorigin + (ad_ent.ad_neworigin - ad_ent.oldorigin);
			v0 = self->origin - self->oldorigin;
			Ent (ad_ent).set (&qfields::ad_neworigin, v0 + (E (ad_ent)->ad_neworigin - E (ad_ent)->oldorigin));
			// ad_ent.velocity = (ad_ent.ad_neworigin-ad_ent.origin)*25;
			Ent (ad_ent).set (&qfields::velocity, (E (ad_ent)->ad_neworigin - E (ad_ent)->origin) * 25.0f);
			// ad_ent = find( ad_ent, targetname, self.target);
		}
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// ad/ad_hiprot.qc:224
void ad_RotateTargetsFinal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RotateTargetsFinal);
	int ad_ent;
	// ad_ent = find( world, targetname, self.target);
	ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while( ad_ent ) {
	for (;;)
	{
		frame.loop ();
		if (!ad_ent)
			break;
		// ad_ent.velocity = '0 0 0';
		Ent (ad_ent).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if ( ad_ent.ad_rotate_type == ad_OBJECT_ROTATE ) ad_ent.angles = self.angles;
		if (E (ad_ent)->ad_rotate_type == qk::OBJECT_ROTATE)
		{
			Ent (ad_ent).set (&qfields::angles, self->angles);
		}
		// ad_ent = find( ad_ent, targetname, self.target);
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// ad/ad_hiprot.qc:237
void ad_SetTargetOrigin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetTargetOrigin);
	int ad_ent;
	glm::vec3 v0;
	// ad_ent = find( world, targetname, self.target);
	ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while( ad_ent ) {
	for (;;)
	{
		frame.loop ();
		if (!ad_ent)
			break;
		// if ( ad_ent.ad_rotate_type == ad_OBJECT_MOVEWALL ) {
		if (E (ad_ent)->ad_rotate_type == qk::OBJECT_MOVEWALL)
		{
			// setorigin( ad_ent, self.origin - self.oldorigin +
			v0 = self->origin - self->oldorigin;
			// (ad_ent.ad_neworigin - ad_ent.oldorigin) );
			bi::setorigin (Ent (ad_ent), v0 + (E (ad_ent)->ad_neworigin - E (ad_ent)->oldorigin));
			// else {
			// setorigin( ad_ent, ad_ent.ad_neworigin + self.origin );
		}
		else
		{
			bi::setorigin (Ent (ad_ent), E (ad_ent)->ad_neworigin + self->origin);
			// ad_ent = find( ad_ent, targetname, self.target);
		}
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// ad/ad_hiprot.qc:255
void ad_LinkRotateTargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LinkRotateTargets);
	int ad_ent;
	glm::vec3 ad_tempvec;
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// ad_ent = find( world, targetname, self.target);
	ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while( ad_ent ) {
	for (;;)
	{
		frame.loop ();
		if (!ad_ent)
			break;
		// if ( ad_ent.classname == "rotate_object" ) {
		if (QCPP_SEQ (E (ad_ent)->classname, qstr::rotate_object))
		{
			// ad_ent.ad_rotate_type = ad_OBJECT_ROTATE;
			Ent (ad_ent).set (&qfields::ad_rotate_type, 0.0f);
			// ad_ent.oldorigin = ad_ent.origin - self.oldorigin;
			Ent (ad_ent).set (&qfields::oldorigin, E (ad_ent)->origin - self->oldorigin);
			// ad_ent.ad_neworigin = ad_ent.origin - self.oldorigin;
			Ent (ad_ent).set (&qfields::ad_neworigin, E (ad_ent)->origin - self->oldorigin);
			// ad_ent.owner = self;
			Ent (ad_ent).set (&qfields::owner, self);
			// else if ( ad_ent.classname == "func_movewall" ) {
		}
		else if (QCPP_SEQ (E (ad_ent)->classname, qstr::func_movewall))
		{
			// ad_ent.ad_rotate_type = ad_OBJECT_MOVEWALL;
			Ent (ad_ent).set (&qfields::ad_rotate_type, qk::OBJECT_MOVEWALL);
			// ad_tempvec = ( ad_ent.absmin + ad_ent.absmax ) * 0.5;
			ad_tempvec = (E (ad_ent)->absmin + E (ad_ent)->absmax) * 0.5f;
			// ad_ent.oldorigin = ad_tempvec - self.oldorigin;
			Ent (ad_ent).set (&qfields::oldorigin, ad_tempvec - self->oldorigin);
			// ad_ent.ad_neworigin = ad_ent.oldorigin;
			Ent (ad_ent).set (&qfields::ad_neworigin, E (ad_ent)->oldorigin);
			// ad_ent.owner = self;
			Ent (ad_ent).set (&qfields::owner, self);
			// else {
			// ad_ent.ad_rotate_type = ad_OBJECT_SETORIGIN;
		}
		else
		{
			Ent (ad_ent).set (&qfields::ad_rotate_type, qk::OBJECT_SETORIGIN);
			// ad_ent.oldorigin = ad_ent.origin - self.oldorigin;
			Ent (ad_ent).set (&qfields::oldorigin, E (ad_ent)->origin - self->oldorigin);
			// ad_ent.ad_neworigin = ad_ent.origin - self.oldorigin;
			Ent (ad_ent).set (&qfields::ad_neworigin, E (ad_ent)->origin - self->oldorigin);
			// ad_ent = find (ad_ent, targetname, self.target);
		}
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// ad/ad_hiprot.qc:286
void ad_SetDamageOnTargets (Ent self, float ad_amount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetDamageOnTargets);
	int ad_ent;
	// ad_ent = find( world, targetname, self.target);
	ad_ent = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while( ad_ent ) {
	for (;;)
	{
		frame.loop ();
		if (!ad_ent)
			break;
		// if ( ad_ent.classname == "trigger_hurt" ) ad_hurt_setdamage( ad_ent, ad_amount );
		if (QCPP_SEQ (E (ad_ent)->classname, qstr::trigger_hurt))
		{
			qc::ad_hurt_setdamage (Ent (ad_ent), ad_amount);
			// else if ( ad_ent.classname == "func_movewall" ) ad_ent.dmg = ad_amount;
		}
		else if (QCPP_SEQ (E (ad_ent)->classname, qstr::func_movewall))
		{
			Ent (ad_ent).set (&qfields::dmg, ad_amount);
		}
		// ad_ent = find( ad_ent, targetname, self.target);
		ad_ent = bi::find (Ent (ad_ent), fld::targetname, self->target).ofs ();
	}
	// }
	// };
}

// ad/ad_hiprot.qc:302
void ad_rotate_entity_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_entity_think);
	float ad_t, t0;
	// ad_t = time - self.ltime;
	ad_t = G->time - self->ltime;
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// if ( self.state == ad_RSTATE_SPEEDINGUP ) {
	if (self->state == qk::ad_RSTATE_SPEEDINGUP)
	{
		// self.count = self.count + self.cnt * ad_t;
		t0 = self->count + (self->cnt * ad_t);
		self.set (&qfields::count, t0);
		// if ( self.count > 1 ) self.count = 1;
		if (self->count > 1.0f)
		{
			self.set (&qfields::count, 1.0f);
		}
		// ad_t = ad_t * self.count;
		ad_t = ad_t * self->count;
		// else if ( self.state == ad_RSTATE_SLOWINGDOWN ) {
	}
	else if (self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.count = self.count - self.cnt * ad_t;
		t0 = self->count - (self->cnt * ad_t);
		self.set (&qfields::count, t0);
		// if ( self.count < 0 ) {
		if (self->count < 0.0f)
		{
			// ad_RotateTargetsFinal();
			qc::ad_RotateTargetsFinal (self);
			// self.state = ad_RSTATE_INACTIVE;
			self.set (&qfields::state, qk::ad_RSTATE_INACTIVE);
			// self.think = ad_SUB_Null;
			self.set (&qfields::think, G->ad_SUB_Null);
			// return;
			return;
		}
		// ad_t = ad_t * self.count;
		ad_t = ad_t * self->count;
	}
	// self.angles = self.angles + ( self.rotate * ad_t );
	self.set (&qfields::angles, self->angles + (self->rotate * ad_t));
	// self.angles = ad_SUB_NormalizeAngles( self.angles );
	self.set (&qfields::angles, qc::ad_SUB_NormalizeAngles (self->angles));
	// ad_RotateTargets();
	qc::ad_RotateTargets (self);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// ad/ad_hiprot.qc:336
void ad_rotate_entity_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_entity_use);
	// self.frame = 1 - self.frame;
	self.set (&qfields::frame, 1.0f - self->frame);
	// if ( self.state == ad_RSTATE_ACTIVE ) {
	if (self->state == qk::ad_RSTATE_ACTIVE)
	{
		// if ( self.spawnflags & ad_ROTENTITY_TOGGLE ) {
		if (!((float)((int)self->spawnflags & (int)qk::ad_ROTENTITY_TOGGLE) != 0.0f))
		{
			return;
		}
		// if ( self.speed ) {
		if (self->speed != 0.0f)
		{
			// self.count = 1;
			self.set (&qfields::count, 1.0f);
			// self.state = ad_RSTATE_SLOWINGDOWN;
			self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else {
			return;
		}
		// self.state = ad_RSTATE_INACTIVE;
		self.set (&qfields::state, qk::ad_RSTATE_INACTIVE);
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
		// };
		return;
	}
	// else if ( self.state == ad_RSTATE_INACTIVE ) {
	if (self->state == qk::ad_RSTATE_INACTIVE)
	{
		// self.think = ad_rotate_entity_think;
		self.set (&qfields::think, G->ad_rotate_entity_think);
		// self.nextthink = time + 0.02;
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		// self.ltime = time;
		self.set (&qfields::ltime, G->time);
		// if ( self.speed ) {
		if (self->speed != 0.0f)
		{
			// self.count = 0;
			self.set (&qfields::count, 0.0f);
			// self.state = ad_RSTATE_SPEEDINGUP;
			self.set (&qfields::state, qk::ad_RSTATE_SPEEDINGUP);
			// else {
			return;
		}
		// self.state = ad_RSTATE_ACTIVE;
		self.set (&qfields::state, 0.0f);
		// };
		return;
	}
	// else if ( self.state == ad_RSTATE_SPEEDINGUP ) {
	if (self->state == qk::ad_RSTATE_SPEEDINGUP)
	{
		// if ( self.spawnflags & ad_ROTENTITY_TOGGLE ) {
		if (!((float)((int)self->spawnflags & (int)qk::ad_ROTENTITY_TOGGLE) != 0.0f))
		{
			return;
		}
		// self.state = ad_RSTATE_SLOWINGDOWN;
		self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// self.state = ad_RSTATE_SPEEDINGUP;
	self.set (&qfields::state, qk::ad_RSTATE_SPEEDINGUP);
	// };
}

// ad/ad_hiprot.qc:376
void ad_rotate_entity_firstthink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_entity_firstthink);
	// ad_LinkRotateTargets();
	qc::ad_LinkRotateTargets (self);
	// if ( self.spawnflags & ad_ROTENTITY_START_ON ) {
	if ((float)((int)self->spawnflags & (int)qk::ad_ROTENTITY_START_ON) != 0.0f)
	{
		// self.state = ad_RSTATE_ACTIVE;
		self.set (&qfields::state, 0.0f);
		// self.think = ad_rotate_entity_think;
		self.set (&qfields::think, G->ad_rotate_entity_think);
		// self.nextthink = time + 0.02;
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		// self.ltime = time;
		self.set (&qfields::ltime, G->time);
		// else {
		// self.state = ad_RSTATE_INACTIVE;
	}
	else
	{
		self.set (&qfields::state, qk::ad_RSTATE_INACTIVE);
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
		// self.use = ad_rotate_entity_use;
	}
	self.set (&qfields::use, G->ad_rotate_entity_use);
	// };
}

// ad/ad_hiprot.qc:407
void ad_func_rotate_entity (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_rotate_entity);
	// self.solid    = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// setsize( self, self.mins, self.maxs );
	bi::setsize (self, self->mins, self->maxs);
	// if ( self.speed != 0 ) self.cnt = 1 / self.speed;
	if (self->speed != 0.0f)
	{
		self.set (&qfields::cnt, 1.0f / self->speed);
	}
	// self.think = ad_rotate_entity_firstthink;
	self.set (&qfields::think, G->ad_rotate_entity_firstthink);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
}

// ad/ad_hiprot.qc:454
void ad_path_rotate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_rotate);
	// if ( self.noise ) precache_sound( self.noise );
	if (self->noise.id ())
	{
		bi::precache_sound (self->noise);
	}
	// if ( self.noise1 )  precache_sound( self.noise1 );
	if (self->noise1.id ())
	{
		bi::precache_sound (self->noise1);
	}
	// };
}

// ad/ad_hiprot.qc:461
void ad_rotate_train_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_think);
	float ad_t, ad_timeelapsed, t0, t1;
	// ad_t = time - self.ltime;
	ad_t = G->time - E (G->self)->ltime;
	// self.ltime = time;
	game::self ().set (&qfields::ltime, G->time);
	// if ( ( self.ad_endtime ) && ( time >= self.ad_endtime ) ) {
	t0 = E (G->self)->ad_endtime;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (G->self)->ad_endtime;
	}
	if (t0 && t1)
	{
		// self.ad_endtime = 0;
		game::self ().set (&qfields::ad_endtime, 0.0f);
		// if ( self.state == ad_RSTATE_MOVE ) {
		if (E (G->self)->state == qk::ad_RSTATE_MOVE)
		{
			// setorigin(self, self.ad_finaldest);
			bi::setorigin (G->self, E (G->self)->ad_finaldest);
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// if (self.ad_think1) self.ad_think1();
		if (E (G->self)->ad_think1)
		{
			QCALLD (E (G->self)->ad_think1);
		}
		// else {
		// ad_timeelapsed = (time - self.cnt) * self.ad_duration;
	}
	else
	{
		ad_timeelapsed = (G->time - E (G->self)->cnt) * E (G->self)->ad_duration;
		// if ( ad_timeelapsed > 1 ) ad_timeelapsed = 1;
		if (ad_timeelapsed > 1.0f)
		{
			ad_timeelapsed = 1.0f;
		}
		// setorigin( self, self.dest1 + ( self.dest2 * ad_timeelapsed ) );
		bi::setorigin (G->self, E (G->self)->dest1 + (E (G->self)->dest2 * ad_timeelapsed));
		// self.angles = self.angles + ( self.rotate * ad_t );
	}
	game::self ().set (&qfields::angles, E (G->self)->angles + (E (G->self)->rotate * ad_t));
	// self.angles = ad_SUB_NormalizeAngles( self.angles );
	QSETV (OFS_RETURN, qc::ad_SUB_NormalizeAngles (E (G->self)->angles));
	QSETV3 (G->self, fld::angles, 446759, QV (OFS_RETURN));
	// ad_RotateTargets();
	qc::ad_RotateTargets (game::self ());
	// self.nextthink = time + 0.02;
	game::self ().set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// ad/ad_hiprot.qc:492
void ad_rotate_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_use);
	// if (self.ad_think1 != ad_rotate_train_find) {
	if (E (G->self)->ad_think1 != G->ad_rotate_train_find)
	{
		// if ( self.velocity != '0 0 0' ) return;  // already activated
		if (qvne (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			return;
		}
		// if ( self.ad_think1 ) self.ad_think1();
		if (E (G->self)->ad_think1)
		{
			QCALLD (E (G->self)->ad_think1);
		}
		// };
	}
}

// ad/ad_hiprot.qc:501
void ad_rotate_train_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_wait);
	int t0;
	// self.state = ad_RSTATE_WAIT;
	self.set (&qfields::state, 0.0f);
	// if ( self.goalentity.noise ) {
	if (E (self->goalentity)->noise.id ())
	{
		// sound (self, ad_CHAN_VOICE, self.goalentity.noise, 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, Str (QI (E (self->goalentity)->noise.bits ())), 1.0f, qk::ATTN_NORM);
		// else sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
		// if ( self.goalentity.spawnflags & ad_TRAIN_ANGLES ) {
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		self.set (&qfields::angles, self->finalangle);
	}
	// if ( self.goalentity.spawnflags & ad_TRAIN_NO_ROTATE ) self.rotate = '0 0 0';
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_TRAIN_NO_ROTATE) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// self.ad_endtime = self.ltime + self.goalentity.wait;
	t0 = QI (self->ltime + E (self->goalentity)->wait);
	self.set (&qfields::ad_endtime, QF (t0));
	// self.ad_think1 = ad_rotate_train_next;
	self.set (&qfields::ad_think1, G->ad_rotate_train_next);
	// };
}

// ad/ad_hiprot.qc:522
void ad_rotate_train_stop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_stop);
	// self.state = ad_RSTATE_STOP;
	self.set (&qfields::state, qk::ad_RSTATE_STOP);
	// if ( self.goalentity.noise ) {
	if (E (self->goalentity)->noise.id ())
	{
		// sound (self, ad_CHAN_VOICE, self.goalentity.noise, 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, Str (QI (E (self->goalentity)->noise.bits ())), 1.0f, qk::ATTN_NORM);
		// else sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
		// if ( self.goalentity.spawnflags & ad_TRAIN_ANGLES ) {
	}
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		self.set (&qfields::angles, self->finalangle);
	}
	// if ( self.goalentity.spawnflags & ad_TRAIN_NO_ROTATE ) self.rotate = '0 0 0';
	if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_TRAIN_NO_ROTATE) != 0.0f)
	{
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// self.dmg = 0;
	self.set (&qfields::dmg, 0.0f);
	// self.ad_think1 = ad_rotate_train_next;
	self.set (&qfields::ad_think1, G->ad_rotate_train_next);
	// };
}

// ad/ad_hiprot.qc:542
void ad_rotate_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_next);
	const Ent self = game::self ();
	float ad_len, ad_traveltime, ad_div;
	int ad_targ, ad_current, ad_temp;
	glm::vec3 ad_vdestdelta;
	// self.state = ad_RSTATE_NEXT;
	self.set (&qfields::state, qk::ad_RSTATE_NEXT);
	// ad_current = self.goalentity;
	ad_current = self->goalentity.ofs ();
	// ad_targ = find (world, targetname, self.path );
	ad_targ = bi::find (G->world, fld::targetname, self->path).ofs ();
	// if ( ad_targ.classname != "path_rotate" )
	if (QI (QCPP_SNE (E (ad_targ)->classname, qstr::path_rotate)))
	{
		// dprint("\b[ROT TRAIN]\b Next target is not path_rotate\n");
		bi::dprint (qstr::next_target_is_not_path_rotate);
	}
	// if ( self.goalentity.noise1 ) self.noise1 = self.goalentity.noise1;
	if (E (self->goalentity)->noise1.id ())
	{
		self.set (&qfields::noise1, E (self->goalentity)->noise1);
	}
	// sound (self, ad_CHAN_VOICE, self.noise1, 1, ad_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.goalentity = ad_targ;
	self.set (&qfields::goalentity, Ent (ad_targ));
	// self.path = ad_targ.target;
	self.set (&qfields::path, E (ad_targ)->target);
	// if (!self.path ) dprint("\b[ROT TRAIN]\b No next target\n");
	if (QCPP_SNOT (self->path))
	{
		bi::dprint (qstr::no_next_target_nl);
	}
	// if ( ad_targ.spawnflags & ad_TRAIN_STOP ) self.ad_think1 = ad_rotate_train_stop;
	if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_STOP) != 0.0f)
	{
		self.set (&qfields::ad_think1, G->ad_rotate_train_stop);
		// else if (ad_targ.wait) self.ad_think1 = ad_rotate_train_wait;
	}
	else if (E (ad_targ)->wait != 0.0f)
	{
		self.set (&qfields::ad_think1, G->ad_rotate_train_wait);
		// else self.ad_think1 = ad_rotate_train_next;
	}
	else
	{
		self.set (&qfields::ad_think1, G->ad_rotate_train_next);
		// if ( ad_current.event ) {
	}
	if (E (ad_current)->event.id ())
	{
		// ad_temp = self.target;
		ad_temp = self->target.id ();
		// self.target = ad_current.event;
		self.set (&qfields::target, E (ad_current)->event);
		// self.message = ad_current.message;
		self.set (&qfields::message, E (ad_current)->message);
		// ad_SUB_UseTargets();
		qc::ad_SUB_UseTargets ();
		// self.target = ad_temp;
		self.set (&qfields::target, game::Str (ad_temp));
		// self.message = ad_string_null;
		self.set (&qfields::message, G->ad_string_null);
	}
	// if ( ad_current.spawnflags & ad_TRAIN_ANGLES ) {
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		// self.rotate = '0 0 0';
		self.set (&qfields::rotate, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		self.set (&qfields::angles, self->finalangle);
	}
	// if ( ad_current.spawnflags & ad_TRAIN_ROTATION ) self.rotate = ad_current.rotate;
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_ROTATION) != 0.0f)
	{
		self.set (&qfields::rotate, E (ad_current)->rotate);
	}
	// if ( ad_current.spawnflags & ad_TRAIN_DAMAGE ) self.dmg = ad_current.dmg;
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_DAMAGE) != 0.0f)
	{
		self.set (&qfields::dmg, E (ad_current)->dmg);
	}
	// if ( ad_current.spawnflags & ad_TRAIN_SET_DAMAGE ) ad_SetDamageOnTargets( ad_current.dmg );
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_SET_DAMAGE) != 0.0f)
	{
		qc::ad_SetDamageOnTargets (self, E (ad_current)->dmg);
	}
	// if ( ad_current.speed == -1 ) {
	if (E (ad_current)->speed == -1.0f)
	{
		// setorigin( self, ad_targ.origin );
		bi::setorigin (G->self, E (ad_targ)->origin);
		// self.ad_endtime = self.ltime + 0.01;
		self.set (&qfields::ad_endtime, self->ltime + 0.00999999978f);
		// ad_SetTargetOrigin();
		qc::ad_SetTargetOrigin (self);
		// if ( ad_targ.spawnflags & ad_TRAIN_ANGLES ) self.angles = ad_targ.angles;
		if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
		{
			self.set (&qfields::angles, E (ad_targ)->angles);
		}
		// self.ad_duration = 1;         // 1 / duration
		self.set (&qfields::ad_duration, 1.0f);
		// self.cnt = time;           // start time
		self.set (&qfields::cnt, G->time);
		// self.dest2 = '0 0 0';      // delta
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.dest1 = self.origin;  // original position
		self.set (&qfields::dest1, self->origin);
		// self.ad_finaldest = self.origin;
		self.set (&qfields::ad_finaldest, self->origin);
		// };
		return;
	}
	// self.state = ad_RSTATE_MOVE;
	self.set (&qfields::state, qk::ad_RSTATE_MOVE);
	// self.ad_finaldest = ad_targ.origin;
	self.set (&qfields::ad_finaldest, E (ad_targ)->origin);
	// if (self.ad_finaldest == self.origin) {
	if (qveq (self->ad_finaldest, self->origin))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.ad_endtime = self.ltime + 0.1;
		self.set (&qfields::ad_endtime, self->ltime + 0.100000001f);
		// self.ad_duration = 1;        // 1 / duration
		self.set (&qfields::ad_duration, 1.0f);
		// self.cnt = time;          // start time
		self.set (&qfields::cnt, G->time);
		// self.dest2 = '0 0 0';     // delta
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.dest1 = self.origin; // original position
		self.set (&qfields::dest1, self->origin);
		// self.ad_finaldest = self.origin;
		self.set (&qfields::ad_finaldest, self->origin);
		// return;
		return;
	}
	// ad_vdestdelta = self.ad_finaldest - self.origin;
	ad_vdestdelta = self->ad_finaldest - self->origin;
	// ad_len = vlen (ad_vdestdelta);
	ad_len = qbi::vlen (ad_vdestdelta);
	// if ( ad_current.spawnflags & ad_TRAIN_MOVETIME ) ad_traveltime = ad_current.speed;
	if ((float)((int)E (ad_current)->spawnflags & (int)qk::ad_TRAIN_MOVETIME) != 0.0f)
	{
		ad_traveltime = E (ad_current)->speed;
		// else {
		// if (ad_current.speed>0) self.speed = ad_current.speed;
	}
	else
	{
		if (E (ad_current)->speed > 0.0f)
		{
			self.set (&qfields::speed, E (ad_current)->speed);
		}
		// if (!self.speed) dprint("\b[ROT TRAIN]\b No speed is defined!\n");
		if (!QI (self->speed))
		{
			bi::dprint (qstr::no_speed_is_defined_nl);
		}
		// ad_traveltime = ad_len / self.speed;
		ad_traveltime = ad_len / self->speed;
		// if (ad_traveltime < 0.1) {
	}
	if (ad_traveltime < 0.100000001f)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.ad_endtime = self.ltime + 0.1;
		self.set (&qfields::ad_endtime, self->ltime + 0.100000001f);
		// if ( ad_targ.spawnflags & ad_TRAIN_ANGLES ) self.angles = ad_targ.angles;
		if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
		{
			self.set (&qfields::angles, E (ad_targ)->angles);
		}
		// return;
		return;
	}
	// ad_div = 1 / ad_traveltime;
	ad_div = 1.0f / ad_traveltime;
	// if ( ad_targ.spawnflags & ad_TRAIN_ANGLES ) {
	if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		// self.finalangle = ad_SUB_NormalizeAngles( ad_targ.angles );
		self.set (&qfields::finalangle, qc::ad_SUB_NormalizeAngles (E (ad_targ)->angles));
		// self.rotate = ( ad_targ.angles - self.angles ) * ad_div;
		self.set (&qfields::rotate, (E (ad_targ)->angles - self->angles) * ad_div);
	}
	// self.ad_endtime = self.ltime + ad_traveltime;
	self.set (&qfields::ad_endtime, self->ltime + ad_traveltime);
	// self.velocity = ad_vdestdelta * ad_div;
	self.set (&qfields::velocity, ad_vdestdelta * ad_div);
	// self.ad_duration = ad_div;      // 1 / duration
	self.set (&qfields::ad_duration, ad_div);
	// self.cnt = time;          // start time
	self.set (&qfields::cnt, G->time);
	// self.dest2 = ad_vdestdelta;  // delta
	self.set (&qfields::dest2, ad_vdestdelta);
	// self.dest1 = self.origin; // original position
	self.set (&qfields::dest1, self->origin);
	// };
}

// ad/ad_hiprot.qc:661
void ad_rotate_train_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train_find);
	int ad_targ;
	// self.state = ad_RSTATE_FIND;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_LinkRotateTargets();
	qc::ad_LinkRotateTargets (self);
	// ad_targ = find ( world, targetname, self.path);
	ad_targ = bi::find (G->world, fld::targetname, self->path).ofs ();
	// if ( ad_targ.classname != "path_rotate" )
	if (QI (QCPP_SNE (E (ad_targ)->classname, qstr::path_rotate)))
	{
		// dprint("\b[ROT TRAIN]\b Next target is not path_rotate\n");
		bi::dprint (qstr::next_target_is_not_path_rotate);
	}
	// self.goalentity = ad_targ;
	self.set (&qfields::goalentity, Ent (ad_targ));
	// if ( ad_targ.spawnflags & ad_TRAIN_ANGLES ) {
	if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_TRAIN_ANGLES) != 0.0f)
	{
		// self.angles = ad_targ.angles;
		self.set (&qfields::angles, E (ad_targ)->angles);
		// self.finalangle = ad_SUB_NormalizeAngles( ad_targ.angles );
		self.set (&qfields::finalangle, qc::ad_SUB_NormalizeAngles (E (ad_targ)->angles));
	}
	// self.path = ad_targ.target;
	self.set (&qfields::path, E (ad_targ)->target);
	// setorigin (self, ad_targ.origin );
	bi::setorigin (self, E (ad_targ)->origin);
	// ad_SetTargetOrigin();
	qc::ad_SetTargetOrigin (self);
	// ad_RotateTargetsFinal();
	qc::ad_RotateTargetsFinal (self);
	// self.ad_think1 = ad_rotate_train_next;
	self.set (&qfields::ad_think1, G->ad_rotate_train_next);
	// if (!self.targetname) {
	if (QCPP_SNOT (self->targetname))
	{
		// self.ad_endtime = self.ltime + 0.1;
		self.set (&qfields::ad_endtime, self->ltime + 0.100000001f);
		// else self.ad_endtime = 0;
	}
	else
	{
		self.set (&qfields::ad_endtime, 0.0f);
		// self.ad_duration = 1;        // 1 / duration
	}
	self.set (&qfields::ad_duration, 1.0f);
	// self.cnt = time;          // start time
	self.set (&qfields::cnt, G->time);
	// self.dest2 = '0 0 0';     // delta
	self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.dest1 = self.origin; // original position
	self.set (&qfields::dest1, self->origin);
	// };
}

// ad/ad_hiprot.qc:718
void ad_rotate_train ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_train);
	// dprint("\b[ROTATE]\b rotate_train not supported anymore!\n");
	bi::dprint (qstr::rotate_train_not_supported_anymore_nl);
	// };
}

// ad/ad_hiprot.qc:724
void ad_func_rotate_train (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_rotate_train);
	// if (!self.speed) self.speed = 100;
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	// if (!self.target) dprint("\b[ROT TRAIN]\b missing target!\n");
	if (QCPP_SNOT (self->target))
	{
		bi::dprint (qstr::missing_target_nl);
	}
	// if ( !self.noise ) {
	if (QCPP_SNOT (self->noise))
	{
		// if (self.sounds == 0) self.noise = ad_SOUND_EMPTY;
		if (self->sounds == 0.0f)
		{
			self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.sounds == 1) self.noise = "plats/train2.wav";
		if (self->sounds == 1.0f)
		{
			self.set (&qfields::noise, qstr::plats_train2_wav);
		}
		// if ( !self.noise1 ) {
	}
	if (QCPP_SNOT (self->noise1))
	{
		// if (self.sounds == 0) self.noise1 = ad_SOUND_EMPTY;
		if (self->sounds == 0.0f)
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.sounds == 1) self.noise1 = "plats/train1.wav";
		if (self->sounds == 1.0f)
		{
			self.set (&qfields::noise1, qstr::plats_train1_wav);
		}
		// precache_sound( self.noise );
	}
	bi::precache_sound (self->noise);
	// precache_sound( self.noise1 );
	bi::precache_sound (self->noise1);
	// self.cnt = 1;
	self.set (&qfields::cnt, 1.0f);
	// self.solid    = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// self.use = ad_rotate_train_use;
	self.set (&qfields::use, G->ad_rotate_train_use);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// setsize (self, self.mins, self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// self.ad_endtime = self.ltime + 0.1;
	self.set (&qfields::ad_endtime, self->ltime + 0.100000001f);
	// self.think = ad_rotate_train_think;
	self.set (&qfields::think, G->ad_rotate_train_think);
	// self.ad_think1 = ad_rotate_train_find;
	self.set (&qfields::ad_think1, G->ad_rotate_train_find);
	// self.state = ad_RSTATE_FIND;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_duration = 1;        // 1 / duration
	self.set (&qfields::ad_duration, 1.0f);
	// self.cnt = 0.1;           // start time
	self.set (&qfields::cnt, 0.100000001f);
	// self.dest2 = '0 0 0';     // delta
	self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.dest1 = self.origin; // original position
	self.set (&qfields::dest1, self->origin);
	// self.flags = self.flags | ad_FL_ONGROUND;
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_ONGROUND));
	// };
}

// ad/ad_hiprot.qc:773
void ad_movewall_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_movewall_touch);
	// if (time < self.owner.ad_attack_finished) return;
	if (G->time < E (E (G->self)->owner)->ad_attack_finished)
	{
		return;
	}
	// if ( self.dmg ) {
	if (E (G->self)->dmg != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, qk::ad_DAMARMOR);
		// self.owner.ad_attack_finished = time + 0.5;
		Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
		// };
		return;
	}
	// else if ( self.owner.dmg ) {
	if (E (E (G->self)->owner)->dmg != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.owner.dmg, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (E (G->self)->owner)->dmg, qk::ad_DAMARMOR);
		// self.owner.ad_attack_finished = time + 0.5;
		Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
	}
	// };
}

// ad/ad_hiprot.qc:788
void ad_movewall_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_movewall_blocked);
	// if (time < self.owner.ad_attack_finished) return;
	if (G->time < E (E (G->self)->owner)->ad_attack_finished)
	{
		return;
	}
	// self.owner.ad_attack_finished = time + 0.5;
	Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
	// if ( self.owner.classname == "func_rotate_door" ) {
	if (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::func_rotate_door))
	{
		// ad_temp = self;
		// self = self.owner;
		const SelfScope selfScope (E (G->self)->owner);
		// ad_rotate_door_group_reversedirection();
		qc::ad_rotate_door_group_reversedirection ();
		// self = ad_temp;
	}
	// if ( self.dmg ) {
	if (E (G->self)->dmg != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, qk::ad_DAMARMOR);
		// self.owner.ad_attack_finished = time + 0.5;
		Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
		// };
		return;
	}
	// else if ( self.owner.dmg ) {
	if (E (E (G->self)->owner)->dmg != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.owner.dmg, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (E (G->self)->owner)->dmg, qk::ad_DAMARMOR);
		// self.owner.ad_attack_finished = time + 0.5;
		Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 0.5f);
	}
	// };
}

// ad/ad_hiprot.qc:814
void ad_movewall_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_movewall_think);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// ad/ad_hiprot.qc:838
void ad_func_movewall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_movewall);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.movetype = ad_MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// if ( self.spawnflags & ad_MOVEWALL_NONBLOCKING ) self.solid = ad_SOLID_NOT;
	if ((float)((int)self->spawnflags & (int)qk::ad_MOVEWALL_NONBLOCKING) != 0.0f)
	{
		self.set (&qfields::solid, 0.0f);
		// else {
		// self.solid = ad_SOLID_BSP;
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_BSP);
		// self.blocked = ad_movewall_blocked;
		self.set (&qfields::blocked, G->ad_movewall_blocked);
		// if ( self.spawnflags & ad_MOVEWALL_TOUCH ) {
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MOVEWALL_TOUCH) != 0.0f)
	{
		// self.touch = ad_movewall_touch;
		self.set (&qfields::touch, G->ad_movewall_touch);
	}
	// setmodel (self,self.model);
	bi::setmodel (self, self->model);
	// if ( !( self.spawnflags & ad_MOVEWALL_VISIBLE ) ) self.model = ad_string_null;
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_MOVEWALL_VISIBLE)))
	{
		self.set (&qfields::model, G->ad_string_null);
	}
	// self.think = ad_movewall_think;
	self.set (&qfields::think, G->ad_movewall_think);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
}

// ad/ad_hiprot.qc:880
void ad_rotate_object_move (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_object_move);
	int ad_ent;
	// ad_ent = find( world, targetname, self.ad_target2);
	ad_ent = bi::find (G->world, fld::targetname, self->ad_target2).ofs ();
	// if (ad_ent.classname == "info_rotate") {
	if (QCPP_SEQ (E (ad_ent)->classname, qstr::info_rotate))
	{
		// self.oldorigin = ad_ent.origin;
		self.set (&qfields::oldorigin, E (ad_ent)->origin);
		// setorigin( self, self.oldorigin );
		bi::setorigin (self, self->oldorigin);
	}
	// };
}

// ad/ad_hiprot.qc:893
void ad_rotate_object (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_object);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.classname = "rotate_object";
	self.set (&qfields::classname, qstr::rotate_object);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	self.set (&qfields::ad_bsporigin, 1.0f);
	// setmodel (self,self.model);
	bi::setmodel (self, self->model);
	// setsize( self, self.mins, self.maxs );
	bi::setsize (self, self->mins, self->maxs);
	// if (self.ad_target2 != "") {
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		// self.think = ad_rotate_object_move;
		self.set (&qfields::think, G->ad_rotate_object_move);
		// self.nextthink = time + 1;
		self.set (&qfields::nextthink, G->time + 1.0f);
		// };
		return;
	}
	// else self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// };
}

// ad/ad_hiprot.qc:913
void ad_rotate_door_think2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_think2);
	[[maybe_unused]] float ad_t;
	// ad_t = time - self.ltime;
	ad_t = G->time - E (G->self)->ltime;
	// self.ltime = time;
	game::self ().set (&qfields::ltime, G->time);
	// self.frame = 1 - self.frame;
	game::self ().set (&qfields::frame, 1.0f - E (G->self)->frame);
	// self.angles = self.ad_dest;
	game::self ().set (&qfields::angles, E (G->self)->ad_dest);
	// if ( self.state == ad_RSTATE_OPENING ) self.state = ad_RSTATE_OPEN;
	if (E (G->self)->state == qk::ad_RSTATE_OPENING)
	{
		game::self ().set (&qfields::state, qk::ad_RSTATE_OPEN);
		// else {
		// if ( self.spawnflags & ad_DOOR_STAYOPEN ) {
	}
	else
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_DOOR_STAYOPEN) != 0.0f)
		{
			// ad_rotate_door_group_reversedirection();
			qc::ad_rotate_door_group_reversedirection ();
			// return;
			return;
		}
		// self.state = ad_RSTATE_CLOSED;
		game::self ().set (&qfields::state, qk::ad_RSTATE_CLOSED);
		// sound(self, ad_CHAN_VOICE, self.noise3, 1, ad_ATTN_NORM);
	}
	qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise3.bits ())), 1.0f, qk::ATTN_NORM);
	// self.think = ad_SUB_Null;
	game::self ().set (&qfields::think, G->ad_SUB_Null);
	// ad_RotateTargetsFinal();
	qc::ad_RotateTargetsFinal (game::self ());
	// };
}

// ad/ad_hiprot.qc:940
void ad_rotate_door_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_think);
	float ad_t;
	// ad_t = time - self.ltime;
	ad_t = G->time - self->ltime;
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// if ( time < self.ad_endtime ) {
	if (G->time < self->ad_endtime)
	{
		// self.angles = self.angles + ( self.rotate * ad_t );
		self.set (&qfields::angles, self->angles + (self->rotate * ad_t));
		// ad_RotateTargets();
		qc::ad_RotateTargets (self);
		// else {
		// self.angles = self.ad_dest;
	}
	else
	{
		self.set (&qfields::angles, self->ad_dest);
		// ad_RotateTargets();
		qc::ad_RotateTargets (self);
		// self.think = ad_rotate_door_think2;
		self.set (&qfields::think, G->ad_rotate_door_think2);
		// self.nextthink = time + 0.01;
	}
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// ad/ad_hiprot.qc:961
void ad_rotate_door_reversedirection (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_reversedirection);
	float t0;
	glm::vec3 ad_start, v0;
	// self.frame = 1 - self.frame;
	self.set (&qfields::frame, 1.0f - self->frame);
	// if ( self.state == ad_RSTATE_CLOSING ) {
	if (self->state == qk::ad_RSTATE_CLOSING)
	{
		// ad_start = self.dest1;
		ad_start = self->dest1;
		// self.ad_dest = self.dest2;
		self.set (&qfields::ad_dest, self->dest2);
		// self.state = ad_RSTATE_OPENING;
		self.set (&qfields::state, qk::ad_RSTATE_OPENING);
		// else {
		// ad_start = self.dest2;
	}
	else
	{
		ad_start = self->dest2;
		// self.ad_dest = self.dest1;
		self.set (&qfields::ad_dest, self->dest1);
		// self.state = ad_RSTATE_CLOSING;
		self.set (&qfields::state, qk::ad_RSTATE_CLOSING);
		// sound(self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	// self.rotate = ( self.ad_dest - ad_start ) * ( 1 / self.speed );
	v0 = (self->ad_dest - ad_start) * (1.0f / self->speed);
	self.set (&qfields::rotate, v0);
	// self.think = ad_rotate_door_think;
	self.set (&qfields::think, G->ad_rotate_door_think);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// self.ad_endtime = time + self.speed - ( self.ad_endtime - time );
	t0 = (G->time + self->speed) - (self->ad_endtime - G->time);
	self.set (&qfields::ad_endtime, t0);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
}

// ad/ad_hiprot.qc:989
void ad_rotate_door_group_reversedirection ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_group_reversedirection);
	int ad_name;
	// if ( self.ad_group ) {
	if (E (G->self)->ad_group.id ())
	{
		// ad_name = self.ad_group;
		ad_name = E (G->self)->ad_group.id ();
		// self = find( world, ad_group, ad_name);
		G->self = Ent (bi::find (G->world, fld::ad_group, Str (ad_name)).ofs ());
		// while( self ) {
		for (;;)
		{
			frame.loop ();
			if (!G->self)
			{
				return;
			}
			// ad_rotate_door_reversedirection();
			qc::ad_rotate_door_reversedirection (game::self ());
			// self = find( self, ad_group, ad_name);
			G->self = Ent (bi::find (G->self, fld::ad_group, Str (ad_name)).ofs ());
		}
		// }
	}
	// else ad_rotate_door_reversedirection();
	qc::ad_rotate_door_reversedirection (game::self ());
	// };
}

// ad/ad_hiprot.qc:1006
void ad_rotate_door_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rotate_door_use);
	glm::vec3 ad_start, v0;
	// if ( ( self.state != ad_RSTATE_OPEN ) && ( self.state != ad_RSTATE_CLOSED ) ) return;
	if (self->state != qk::ad_RSTATE_OPEN && self->state != qk::ad_RSTATE_CLOSED)
	{
		return;
	}
	// if ( !self.cnt ) {
	if (!QI (self->cnt))
	{
		// self.cnt = 1;
		self.set (&qfields::cnt, 1.0f);
		// ad_LinkRotateTargets();
		qc::ad_LinkRotateTargets (self);
	}
	// self.frame = 1 - self.frame;
	self.set (&qfields::frame, 1.0f - self->frame);
	// if ( self.state == ad_RSTATE_CLOSED ) {
	if (self->state == qk::ad_RSTATE_CLOSED)
	{
		// ad_start = self.dest1;
		ad_start = self->dest1;
		// self.ad_dest = self.dest2;
		self.set (&qfields::ad_dest, self->dest2);
		// self.state = ad_RSTATE_OPENING;
		self.set (&qfields::state, qk::ad_RSTATE_OPENING);
		// else {
		// ad_start = self.dest2;
	}
	else
	{
		ad_start = self->dest2;
		// self.ad_dest = self.dest1;
		self.set (&qfields::ad_dest, self->dest1);
		// self.state = ad_RSTATE_CLOSING;
		self.set (&qfields::state, qk::ad_RSTATE_CLOSING);
		// sound(self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	// self.rotate = ( self.ad_dest - ad_start ) * ( 1 / self.speed );
	v0 = (self->ad_dest - ad_start) * (1.0f / self->speed);
	self.set (&qfields::rotate, v0);
	// self.think = ad_rotate_door_think;
	self.set (&qfields::think, G->ad_rotate_door_think);
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// self.ad_endtime = time + self.speed;
	self.set (&qfields::ad_endtime, G->time + self->speed);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
}

// ad/ad_hiprot.qc:1056
void ad_func_rotate_door (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_rotate_door);
	// if (!self.target) dprint("\b[ROT DOOR]\b missing target!\n");
	if (QCPP_SNOT (self->target))
	{
		bi::dprint (qstr::missing_target_nl_2);
	}
	// self.dest1 = '0 0 0';
	self.set (&qfields::dest1, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.dest2 = self.angles;
	self.set (&qfields::dest2, self->angles);
	// self.angles = self.dest1;
	self.set (&qfields::angles, self->dest1);
	// if ( !self.speed ) self.speed = 2;
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 2.0f);
	}
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// if (!self.dmg) self.dmg = 2;
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
		// else if ( self.dmg < 0 ) self.dmg = 0;
	}
	else if (self->dmg < 0.0f)
	{
		self.set (&qfields::dmg, 0.0f);
	}
	// if (self.sounds == 0) self.sounds = 1;
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::sounds, 1.0f);
	}
	// if (self.sounds == 1) {
	if (self->sounds == 1.0f)
	{
		// self.noise1 = "doors/latch2.wav";
		self.set (&qfields::noise1, qstr::doors_latch2_wav);
		// self.noise2 = "doors/winch2.wav";
		self.set (&qfields::noise2, qstr::doors_winch2_wav);
		// self.noise3 = "doors/drclos4.wav";
		self.set (&qfields::noise3, qstr::doors_drclos4_wav);
	}
	// if (self.sounds == 2) {
	if (self->sounds == 2.0f)
	{
		// self.noise2 = "doors/airdoor1.wav";
		self.set (&qfields::noise2, qstr::doors_airdoor1_wav);
		// self.noise1 = "doors/airdoor2.wav";
		self.set (&qfields::noise1, qstr::doors_airdoor2_wav);
		// self.noise3 = "doors/airdoor2.wav";
		self.set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	// if (self.sounds == 3) {
	if (self->sounds == 3.0f)
	{
		// self.noise2 = "doors/basesec1.wav";
		self.set (&qfields::noise2, qstr::doors_basesec1_wav);
		// self.noise1 = "doors/basesec2.wav";
		self.set (&qfields::noise1, qstr::doors_basesec2_wav);
		// self.noise3 = "doors/basesec2.wav";
		self.set (&qfields::noise3, qstr::doors_basesec2_wav);
	}
	// if (self.sounds == 4) {
	if (self->sounds == 4.0f)
	{
		// self.noise1 = ad_SOUND_EMPTY;
		self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		// self.noise2 = ad_SOUND_EMPTY;
		self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
		// self.noise3 = ad_SOUND_EMPTY;
		self.set (&qfields::noise3, game::Str (G->ad_SOUND_EMPTY));
	}
	// precache_sound (self.noise1);
	bi::precache_sound (self->noise1);
	// precache_sound (self.noise2);
	bi::precache_sound (self->noise2);
	// precache_sound (self.noise3);
	bi::precache_sound (self->noise3);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// setorigin( self, self.origin );
	bi::setorigin (self, self->origin);
	// setsize( self, self.mins, self.maxs );
	bi::setsize (self, self->mins, self->maxs);
	// self.state = ad_RSTATE_CLOSED;
	self.set (&qfields::state, qk::ad_RSTATE_CLOSED);
	// self.use = ad_rotate_door_use;
	self.set (&qfields::use, G->ad_rotate_door_use);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SUB_NormalizeAngles ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_SUB_NormalizeAngles (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void ad_hurt_setdamage ()
{
	float* const qg = qcvm->globals;
	qc::ad_hurt_setdamage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_info_rotate ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_rotate ();
	QCPP_DONEG ();
}
void ad_RotateTargets ()
{
	float* const qg = qcvm->globals;
	qc::ad_RotateTargets (game::self ());
	QCPP_DONEG ();
}
void ad_RotateTargetsFinal ()
{
	float* const qg = qcvm->globals;
	qc::ad_RotateTargetsFinal (game::self ());
	QCPP_DONEG ();
}
void ad_SetTargetOrigin ()
{
	float* const qg = qcvm->globals;
	qc::ad_SetTargetOrigin (game::self ());
	QCPP_DONEG ();
}
void ad_LinkRotateTargets ()
{
	float* const qg = qcvm->globals;
	qc::ad_LinkRotateTargets (game::self ());
	QCPP_DONEG ();
}
void ad_SetDamageOnTargets ()
{
	float* const qg = qcvm->globals;
	qc::ad_SetDamageOnTargets (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_rotate_entity_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_entity_think (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_entity_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_entity_use (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_entity_firstthink ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_entity_firstthink (game::self ());
	QCPP_DONEG ();
}
void ad_func_rotate_entity ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_rotate_entity (game::self ());
	QCPP_DONEG ();
}
void ad_path_rotate ()
{
	float* const qg = qcvm->globals;
	qc::ad_path_rotate (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_train_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_train_think ();
	QCPP_DONEG ();
}
void ad_rotate_train_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_train_use ();
	QCPP_DONEG ();
}
void ad_rotate_train_wait ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_train_wait (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_train_stop ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_train_stop (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_train_next ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_train_next ();
	QCPP_DONEG ();
}
void ad_rotate_train_find ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_train_find (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_train ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_train ();
	QCPP_DONEG ();
}
void ad_func_rotate_train ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_rotate_train (game::self ());
	QCPP_DONEG ();
}
void ad_movewall_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_movewall_touch ();
	QCPP_DONEG ();
}
void ad_movewall_blocked ()
{
	float* const qg = qcvm->globals;
	qc::ad_movewall_blocked ();
	QCPP_DONEG ();
}
void ad_movewall_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_movewall_think (game::self ());
	QCPP_DONEG ();
}
void ad_func_movewall ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_movewall (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_object_move ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_object_move (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_object ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_object (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_door_think2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_door_think2 ();
	QCPP_DONEG ();
}
void ad_rotate_door_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_door_think (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_door_reversedirection ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_door_reversedirection (game::self ());
	QCPP_DONEG ();
}
void ad_rotate_door_group_reversedirection ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_door_group_reversedirection ();
	QCPP_DONEG ();
}
void ad_rotate_door_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_rotate_door_use (game::self ());
	QCPP_DONEG ();
}
void ad_func_rotate_door ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_rotate_door (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
