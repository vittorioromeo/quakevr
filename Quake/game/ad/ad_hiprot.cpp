// ad_hiprot.cpp -- the game code of QuakeC's ad/ad_hiprot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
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
constexpr int dmg = 518;
constexpr int solid = 9;
constexpr int nextthink = 46;
constexpr int targetname = 91;
constexpr int ad_neworigin = 3666;
constexpr int angles = 19;
constexpr int velocity = 16;
constexpr int oldorigin = 13;
constexpr int ad_rotate_type = 3670;
constexpr int owner = 95;
constexpr int ltime = 7;
constexpr int count = 527;
constexpr int state = 529;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int use = 43;
constexpr int movetype = 8;
constexpr int cnt = 519;
constexpr int ad_endtime = 3669;
constexpr int rotate = 2776;
constexpr int ad_think1 = 3067;
constexpr int noise1 = 102;
constexpr int goalentity = 88;
constexpr int path = 2781;
constexpr int target = 90;
constexpr int message = 99;
constexpr int ad_duration = 3672;
constexpr int dest2 = 508;
constexpr int dest1 = 505;
constexpr int ad_finaldest = 3068;
constexpr int speed = 470;
constexpr int finalangle = 524;
constexpr int noise = 101;
constexpr int flags = 76;
constexpr int ad_attack_finished = 3034;
constexpr int blocked = 45;
constexpr int touch = 42;
constexpr int model = 29;
constexpr int classname = 28;
constexpr int ad_bsporigin = 3191;
constexpr int ad_dest = 3673;
constexpr int ad_group = 3671;
constexpr int sounds = 100;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_hiprot.qc:93
glm::vec3 ad_SUB_NormalizeAngles (glm::vec3 ad_ang)
{
	QCPP_ENTERF(9799, 2);
	// while( ad_ang_x > 360 ) ad_ang_x = ad_ang_x - 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_ang.x > 360.0f)) break;
		ad_ang.x = ad_ang.x - 360.0f;
	}
	// while( ad_ang_x < 0 ) ad_ang_x = ad_ang_x + 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_ang.x < 0.0f)) break;
		ad_ang.x = ad_ang.x + 360.0f;
	}
	// while( ad_ang_y > 360 ) ad_ang_y = ad_ang_y - 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_ang.y > 360.0f)) break;
		ad_ang.y = ad_ang.y - 360.0f;
	}
	// while( ad_ang_y < 0 ) ad_ang_y = ad_ang_y + 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_ang.y < 0.0f)) break;
		ad_ang.y = ad_ang.y + 360.0f;
	}
	// while( ad_ang_z > 360 ) ad_ang_z = ad_ang_z - 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_ang.z > 360.0f)) break;
		ad_ang.z = ad_ang.z - 360.0f;
	}
	// while( ad_ang_z < 0 ) ad_ang_z = ad_ang_z + 360;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_ang.z < 0.0f)) break;
		ad_ang.z = ad_ang.z + 360.0f;
	}
	// return ad_ang;
	return QRET(ad_ang);
}

// ad/ad_hiprot.qc:106
void ad_hurt_setdamage (int ad_ent, float ad_amount)
{
	QCPP_ENTERF(9800, 3);
	// ad_ent.dmg = ad_amount;
	QSETF(ad_ent, fld::dmg, 446304, ad_amount);
	// if ( !ad_amount ) ad_ent.solid = ad_SOLID_NOT;
	if (!QI(ad_amount))
	{
		QSETF(ad_ent, fld::solid, 446307, 0.0f);
		// else ad_ent.solid = ad_SOLID_TRIGGER;
	}
	else
	{
		QSETF(ad_ent, fld::solid, 446310, G->TRUE_);
		// ad_ent.nextthink = -1;
	}
	QSETF(ad_ent, fld::nextthink, 446312, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:166
void ad_info_rotate ()
{
	QCPP_ENTERF(9801, 1);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:178
void ad_RotateTargets ()
{
	QCPP_ENTERF(9802, 2);
	int ad_ent;
	glm::vec3 ad_vx, ad_vy, ad_vz, ad_org, v0;
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_ent = find( world, targetname, self.target);
	ad_ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while( ad_ent ) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_ent) break;
		// if ( ad_ent.ad_rotate_type == ad_OBJECT_SETORIGIN ) {
		if (E(ad_ent)->ad_rotate_type == G->VR_ATT_DAGGER_)
		{
			// ad_org = ad_ent.oldorigin;
			ad_org = E(ad_ent)->oldorigin;
			// ad_vx = ( v_forward * ad_org_x );
			ad_vx = G->v_forward * ad_org.x;
			// ad_vy = ( v_right   * ad_org_y );
			ad_vy = G->v_right * ad_org.y;
			// ad_vy = ad_vy * -1;
			ad_vy = ad_vy * -1.0f;
			// ad_vz = ( v_up      * ad_org_z );
			ad_vz = G->v_up * ad_org.z;
			// ad_ent.ad_neworigin = ad_vx + ad_vy + ad_vz;
			QSETV3(ad_ent, fld::ad_neworigin, 446334, (ad_vx + ad_vy) + ad_vz);
			// setorigin( ad_ent, ad_ent.ad_neworigin + self.origin );
			QBUILTIN(qb::setorigin, ad_ent, E(ad_ent)->ad_neworigin + E(G->self)->origin);
			// else if ( ad_ent.ad_rotate_type == ad_OBJECT_ROTATE ) {
		}
		else if (E(ad_ent)->ad_rotate_type == G->cVR_OffHand)
		{
			// ad_ent.angles = self.angles;
			QSETV3(ad_ent, fld::angles, 446347, E(G->self)->angles);
			// ad_org = ad_ent.oldorigin;
			ad_org = E(ad_ent)->oldorigin;
			// ad_vx = ( v_forward * ad_org_x );
			ad_vx = G->v_forward * ad_org.x;
			// ad_vy = ( v_right   * ad_org_y );
			ad_vy = G->v_right * ad_org.y;
			// ad_vy = ad_vy * -1;
			ad_vy = ad_vy * -1.0f;
			// ad_vz = ( v_up      * ad_org_z );
			ad_vz = G->v_up * ad_org.z;
			// ad_ent.ad_neworigin = ad_vx + ad_vy + ad_vz;
			QSETV3(ad_ent, fld::ad_neworigin, 446356, (ad_vx + ad_vy) + ad_vz);
			// setorigin( ad_ent, ad_ent.ad_neworigin + self.origin );
			QBUILTIN(qb::setorigin, ad_ent, E(ad_ent)->ad_neworigin + E(G->self)->origin);
			// else {
			// ad_org = ad_ent.oldorigin;
		}
		else
		{
			ad_org = E(ad_ent)->oldorigin;
			// ad_vx = ( v_forward * ad_org_x );
			ad_vx = G->v_forward * ad_org.x;
			// ad_vy = ( v_right   * ad_org_y );
			ad_vy = G->v_right * ad_org.y;
			// ad_vy = ad_vy * -1;
			ad_vy = ad_vy * -1.0f;
			// ad_vz = ( v_up      * ad_org_z );
			ad_vz = G->v_up * ad_org.z;
			// ad_ent.ad_neworigin = ad_vx + ad_vy + ad_vz;
			QSETV3(ad_ent, fld::ad_neworigin, 446372, (ad_vx + ad_vy) + ad_vz);
			// ad_ent.ad_neworigin = self.origin - self.oldorigin + (ad_ent.ad_neworigin - ad_ent.oldorigin);
			v0 = E(G->self)->origin - E(G->self)->oldorigin;
			QSETV3(ad_ent, fld::ad_neworigin, 446381, v0 + (E(ad_ent)->ad_neworigin - E(ad_ent)->oldorigin));
			// ad_ent.velocity = (ad_ent.ad_neworigin-ad_ent.origin)*25;
			QSETV3(ad_ent, fld::velocity, 446387, (E(ad_ent)->ad_neworigin - E(ad_ent)->origin) * 25.0f);
			// ad_ent = find( ad_ent, targetname, self.target);
		}
		ad_ent = QBUILTINI(qb::find, ad_ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:224
void ad_RotateTargetsFinal ()
{
	QCPP_ENTERF(9803, 4);
	int ad_ent;
	// ad_ent = find( world, targetname, self.target);
	ad_ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while( ad_ent ) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_ent) break;
		// ad_ent.velocity = '0 0 0';
		QSETV3(ad_ent, fld::velocity, 446402, glm::vec3(0.0f, 0.0f, 0.0f));
		// if ( ad_ent.ad_rotate_type == ad_OBJECT_ROTATE ) ad_ent.angles = self.angles;
		if (E(ad_ent)->ad_rotate_type == G->cVR_OffHand)
		{
			QSETV3(ad_ent, fld::angles, 446408, E(G->self)->angles);
		}
		// ad_ent = find( ad_ent, targetname, self.target);
		ad_ent = QBUILTINI(qb::find, ad_ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:237
void ad_SetTargetOrigin ()
{
	QCPP_ENTERF(9804, 4);
	int ad_ent;
	glm::vec3 v0;
	// ad_ent = find( world, targetname, self.target);
	ad_ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while( ad_ent ) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_ent) break;
		// if ( ad_ent.ad_rotate_type == ad_OBJECT_MOVEWALL ) {
		if (E(ad_ent)->ad_rotate_type == G->TRUE_)
		{
			// setorigin( ad_ent, self.origin - self.oldorigin +
			v0 = E(G->self)->origin - E(G->self)->oldorigin;
			// (ad_ent.ad_neworigin - ad_ent.oldorigin) );
			QBUILTIN(qb::setorigin, ad_ent, v0 + (E(ad_ent)->ad_neworigin - E(ad_ent)->oldorigin));
			// else {
			// setorigin( ad_ent, ad_ent.ad_neworigin + self.origin );
		}
		else
		{
			QBUILTIN(qb::setorigin, ad_ent, E(ad_ent)->ad_neworigin + E(G->self)->origin);
			// ad_ent = find( ad_ent, targetname, self.target);
		}
		ad_ent = QBUILTINI(qb::find, ad_ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:255
void ad_LinkRotateTargets ()
{
	QCPP_ENTERF(9805, 7);
	int ad_ent;
	glm::vec3 ad_tempvec;
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 446451, E(G->self)->origin);
	// ad_ent = find( world, targetname, self.target);
	ad_ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while( ad_ent ) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_ent) break;
		// if ( ad_ent.classname == "rotate_object" ) {
		if (QCPP_SEQ(E(ad_ent)->classname, QSTR(62266, "rotate_object")))
		{
			// ad_ent.ad_rotate_type = ad_OBJECT_ROTATE;
			QSETF(ad_ent, fld::ad_rotate_type, 446462, 0.0f);
			// ad_ent.oldorigin = ad_ent.origin - self.oldorigin;
			QSETV3(ad_ent, fld::oldorigin, 446467, E(ad_ent)->origin - E(G->self)->oldorigin);
			// ad_ent.ad_neworigin = ad_ent.origin - self.oldorigin;
			QSETV3(ad_ent, fld::ad_neworigin, 446472, E(ad_ent)->origin - E(G->self)->oldorigin);
			// ad_ent.owner = self;
			QSETI(ad_ent, fld::owner, 446474, G->self);
			// else if ( ad_ent.classname == "func_movewall" ) {
		}
		else if (QCPP_SEQ(E(ad_ent)->classname, QSTR(62267, "func_movewall")))
		{
			// ad_ent.ad_rotate_type = ad_OBJECT_MOVEWALL;
			QSETF(ad_ent, fld::ad_rotate_type, 446480, G->TRUE_);
			// ad_tempvec = ( ad_ent.absmin + ad_ent.absmax ) * 0.5;
			ad_tempvec = (E(ad_ent)->absmin + E(ad_ent)->absmax) * 0.5f;
			// ad_ent.oldorigin = ad_tempvec - self.oldorigin;
			QSETV3(ad_ent, fld::oldorigin, 446488, ad_tempvec - E(G->self)->oldorigin);
			// ad_ent.ad_neworigin = ad_ent.oldorigin;
			QSETV3(ad_ent, fld::ad_neworigin, 446491, E(ad_ent)->oldorigin);
			// ad_ent.owner = self;
			QSETI(ad_ent, fld::owner, 446493, G->self);
			// else {
			// ad_ent.ad_rotate_type = ad_OBJECT_SETORIGIN;
		}
		else
		{
			QSETF(ad_ent, fld::ad_rotate_type, 446496, G->VR_ATT_DAGGER_);
			// ad_ent.oldorigin = ad_ent.origin - self.oldorigin;
			QSETV3(ad_ent, fld::oldorigin, 446501, E(ad_ent)->origin - E(G->self)->oldorigin);
			// ad_ent.ad_neworigin = ad_ent.origin - self.oldorigin;
			QSETV3(ad_ent, fld::ad_neworigin, 446506, E(ad_ent)->origin - E(G->self)->oldorigin);
			// ad_ent = find (ad_ent, targetname, self.target);
		}
		ad_ent = QBUILTINI(qb::find, ad_ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:286
void ad_SetDamageOnTargets (float ad_amount)
{
	QCPP_ENTERF(9806, 4);
	int ad_ent;
	// ad_ent = find( world, targetname, self.target);
	ad_ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while( ad_ent ) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_ent) break;
		// if ( ad_ent.classname == "trigger_hurt" ) ad_hurt_setdamage( ad_ent, ad_amount );
		if (QCPP_SEQ(E(ad_ent)->classname, QSTR(62268, "trigger_hurt")))
		{
			qc::ad_hurt_setdamage(ad_ent, ad_amount);
			// else if ( ad_ent.classname == "func_movewall" ) ad_ent.dmg = ad_amount;
		}
		else if (QCPP_SEQ(E(ad_ent)->classname, QSTR(62267, "func_movewall")))
		{
			QSETF(ad_ent, fld::dmg, 446531, ad_amount);
		}
		// ad_ent = find( ad_ent, targetname, self.target);
		ad_ent = QBUILTINI(qb::find, ad_ent, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:302
void ad_rotate_entity_think ()
{
	QCPP_ENTERF(9807, 7);
	float ad_t, t0;
	// ad_t = time - self.ltime;
	ad_t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 446542, G->time);
	// if ( self.state == ad_RSTATE_SPEEDINGUP ) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.count = self.count + self.cnt * ad_t;
		t0 = E(G->self)->count + (E(G->self)->cnt * ad_t);
		QSETF(G->self, fld::count, 446551, t0);
		// if ( self.count > 1 ) self.count = 1;
		if (E(G->self)->count > 1.0f)
		{
			QSETF(G->self, fld::count, 446556, 1.0f);
		}
		// ad_t = ad_t * self.count;
		ad_t = ad_t * E(G->self)->count;
		// else if ( self.state == ad_RSTATE_SLOWINGDOWN ) {
	}
	else if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.count = self.count - self.cnt * ad_t;
		t0 = E(G->self)->count - (E(G->self)->cnt * ad_t);
		QSETF(G->self, fld::count, 446568, t0);
		// if ( self.count < 0 ) {
		if (E(G->self)->count < 0.0f)
		{
			// ad_RotateTargetsFinal();
			qc::ad_RotateTargetsFinal();
			// self.state = ad_RSTATE_INACTIVE;
			QSETF(G->self, fld::state, 446574, G->TRUE_);
			// self.think = ad_SUB_Null;
			QSETI(G->self, fld::think, 446576, G->ad_SUB_Null);
			// return;
			QCPP_LEAVE(); return;
		}
		// ad_t = ad_t * self.count;
		ad_t = ad_t * E(G->self)->count;
	}
	// self.angles = self.angles + ( self.rotate * ad_t );
	QSETV3(G->self, fld::angles, 446585, E(G->self)->angles + (E(G->self)->rotate * ad_t));
	// self.angles = ad_SUB_NormalizeAngles( self.angles );
	QSETV(OFS_RETURN, qc::ad_SUB_NormalizeAngles(E(G->self)->angles));
	QSETV3(G->self, fld::angles, 446589, QV(OFS_RETURN));
	// ad_RotateTargets();
	qc::ad_RotateTargets();
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 446593, G->time + 0.0199999996f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:336
void ad_rotate_entity_use ()
{
	QCPP_ENTERF(9808, 7);
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 446598, 1.0f - E(G->self)->frame);
	// if ( self.state == ad_RSTATE_ACTIVE ) {
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// if ( self.spawnflags & ad_ROTENTITY_TOGGLE ) {
		if (!((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)) goto s446653;
		// if ( self.speed ) {
		if (E(G->self)->speed != 0.0f)
		{
			// self.count = 1;
			QSETF(G->self, fld::count, 446610, 1.0f);
			// self.state = ad_RSTATE_SLOWINGDOWN;
			QSETF(G->self, fld::state, 446612, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else {
			goto s446653;
		}
		// self.state = ad_RSTATE_INACTIVE;
		QSETF(G->self, fld::state, 446615, G->TRUE_);
		// self.think = ad_SUB_Null;
		QSETI(G->self, fld::think, 446617, G->ad_SUB_Null);
		// };
		QCPP_LEAVE(); return;
	}
	// else if ( self.state == ad_RSTATE_INACTIVE ) {
	if (E(G->self)->state == G->TRUE_)
	{
		// self.think = ad_rotate_entity_think;
		QSETI(G->self, fld::think, 446623, G->ad_rotate_entity_think);
		// self.nextthink = time + 0.02;
		QSETF(G->self, fld::nextthink, 446626, G->time + 0.0199999996f);
		// self.ltime = time;
		QSETF(G->self, fld::ltime, 446628, G->time);
		// if ( self.speed ) {
		if (E(G->self)->speed != 0.0f)
		{
			// self.count = 0;
			QSETF(G->self, fld::count, 446633, 0.0f);
			// self.state = ad_RSTATE_SPEEDINGUP;
			QSETF(G->self, fld::state, 446635, G->VR_ATT_DAGGER_);
			// else {
			goto s446653;
		}
		// self.state = ad_RSTATE_ACTIVE;
		QSETF(G->self, fld::state, 446638, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if ( self.state == ad_RSTATE_SPEEDINGUP ) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// if ( self.spawnflags & ad_ROTENTITY_TOGGLE ) {
		if (!((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)) goto s446653;
		// self.state = ad_RSTATE_SLOWINGDOWN;
		QSETF(G->self, fld::state, 446648, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = ad_RSTATE_SPEEDINGUP;
	QSETF(G->self, fld::state, 446651, G->VR_ATT_DAGGER_);
	// };
s446653:
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:376
void ad_rotate_entity_firstthink ()
{
	QCPP_ENTERF(9809, 1);
	// ad_LinkRotateTargets();
	qc::ad_LinkRotateTargets();
	// if ( self.spawnflags & ad_ROTENTITY_START_ON ) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.state = ad_RSTATE_ACTIVE;
		QSETF(G->self, fld::state, 446659, 0.0f);
		// self.think = ad_rotate_entity_think;
		QSETI(G->self, fld::think, 446661, G->ad_rotate_entity_think);
		// self.nextthink = time + 0.02;
		QSETF(G->self, fld::nextthink, 446664, G->time + 0.0199999996f);
		// self.ltime = time;
		QSETF(G->self, fld::ltime, 446666, G->time);
		// else {
		// self.state = ad_RSTATE_INACTIVE;
	}
	else
	{
		QSETF(G->self, fld::state, 446669, G->TRUE_);
		// self.think = ad_SUB_Null;
		QSETI(G->self, fld::think, 446671, G->ad_SUB_Null);
		// self.use = ad_rotate_entity_use;
	}
	QSETI(G->self, fld::use, 446673, G->ad_rotate_entity_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:407
void ad_func_rotate_entity ()
{
	QCPP_ENTERF(9810, 7);
	// self.solid    = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 446676, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 446678, 0.0f);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize( self, self.mins, self.maxs );
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if ( self.speed != 0 ) self.cnt = 1 / self.speed;
	if (E(G->self)->speed != 0.0f)
	{
		QSETF(G->self, fld::cnt, 446692, 1.0f / E(G->self)->speed);
	}
	// self.think = ad_rotate_entity_firstthink;
	QSETI(G->self, fld::think, 446694, G->ad_rotate_entity_firstthink);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 446697, G->time + 0.100000001f);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 446699, G->time);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:454
void ad_path_rotate ()
{
	QCPP_ENTERF(9811, 2);
	// if ( self.noise ) precache_sound( self.noise );
	if (E(G->self)->noise)
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// if ( self.noise1 )  precache_sound( self.noise1 );
	if (E(G->self)->noise1)
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:461
void ad_rotate_train_think ()
{
	QCPP_ENTERF(9812, 7);
	float ad_t, ad_timeelapsed, t0, t1;
	// ad_t = time - self.ltime;
	ad_t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 446713, G->time);
	// if ( ( self.ad_endtime ) && ( time >= self.ad_endtime ) ) {
	t0 = E(G->self)->ad_endtime;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = G->time >= E(G->self)->ad_endtime;
	}
	if (t0 && t1)
	{
		// self.ad_endtime = 0;
		QSETF(G->self, fld::ad_endtime, 446722, 0.0f);
		// if ( self.state == ad_RSTATE_MOVE ) {
		if (E(G->self)->state == G->TRUE_)
		{
			// setorigin(self, self.ad_finaldest);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_finaldest);
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity, 446730, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		// if (self.ad_think1) self.ad_think1();
		if (E(G->self)->ad_think1)
		{
			QCALLD(E(G->self)->ad_think1);
		}
		// else {
		// ad_timeelapsed = (time - self.cnt) * self.ad_duration;
	}
	else
	{
		ad_timeelapsed = (G->time - E(G->self)->cnt) * E(G->self)->ad_duration;
		// if ( ad_timeelapsed > 1 ) ad_timeelapsed = 1;
		if (ad_timeelapsed > 1.0f)
		{
			ad_timeelapsed = 1.0f;
		}
		// setorigin( self, self.dest1 + ( self.dest2 * ad_timeelapsed ) );
		QBUILTIN(qb::setorigin, G->self, E(G->self)->dest1 + (E(G->self)->dest2 * ad_timeelapsed));
		// self.angles = self.angles + ( self.rotate * ad_t );
	}
	QSETV3(G->self, fld::angles, 446755, E(G->self)->angles + (E(G->self)->rotate * ad_t));
	// self.angles = ad_SUB_NormalizeAngles( self.angles );
	QSETV(OFS_RETURN, qc::ad_SUB_NormalizeAngles(E(G->self)->angles));
	QSETV3(G->self, fld::angles, 446759, QV(OFS_RETURN));
	// ad_RotateTargets();
	qc::ad_RotateTargets();
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 446763, G->time + 0.0199999996f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:492
void ad_rotate_train_use ()
{
	QCPP_ENTERF(9813, 3);
	// if (self.ad_think1 != ad_rotate_train_find) {
	if (E(G->self)->ad_think1 != G->ad_rotate_train_find)
	{
		// if ( self.velocity != '0 0 0' ) return;  // already activated
		if (qvne(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			QCPP_LEAVE(); return;
		}
		// if ( self.ad_think1 ) self.ad_think1();
		if (E(G->self)->ad_think1)
		{
			QCALLD(E(G->self)->ad_think1);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:501
void ad_rotate_train_wait ()
{
	QCPP_ENTERF(9814, 5);
	int t0;
	// self.state = ad_RSTATE_WAIT;
	QSETF(G->self, fld::state, 446778, 0.0f);
	// if ( self.goalentity.noise ) {
	if (E(E(G->self)->goalentity)->noise)
	{
		// sound (self, ad_CHAN_VOICE, self.goalentity.noise, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->goalentity)->noise)), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// if ( self.goalentity.spawnflags & ad_TRAIN_ANGLES ) {
	}
	if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		QSETV3(G->self, fld::rotate, 446802, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		QSETV3(G->self, fld::angles, 446805, E(G->self)->finalangle);
	}
	// if ( self.goalentity.spawnflags & ad_TRAIN_NO_ROTATE ) self.rotate = '0 0 0';
	if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETV3(G->self, fld::rotate, 446812, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// self.ad_endtime = self.ltime + self.goalentity.wait;
	t0 = QI(E(G->self)->ltime + E(E(G->self)->goalentity)->wait);
	QSETF(G->self, fld::ad_endtime, 446818, QF(t0));
	// self.ad_think1 = ad_rotate_train_next;
	QSETI(G->self, fld::ad_think1, 446820, G->ad_rotate_train_next);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:522
void ad_rotate_train_stop ()
{
	QCPP_ENTERF(9815, 5);
	// self.state = ad_RSTATE_STOP;
	QSETF(G->self, fld::state, 446823, G->VR_ATT_DAGGER_);
	// if ( self.goalentity.noise ) {
	if (E(E(G->self)->goalentity)->noise)
	{
		// sound (self, ad_CHAN_VOICE, self.goalentity.noise, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->goalentity)->noise)), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// if ( self.goalentity.spawnflags & ad_TRAIN_ANGLES ) {
	}
	if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		QSETV3(G->self, fld::rotate, 446847, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		QSETV3(G->self, fld::angles, 446850, E(G->self)->finalangle);
	}
	// if ( self.goalentity.spawnflags & ad_TRAIN_NO_ROTATE ) self.rotate = '0 0 0';
	if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETV3(G->self, fld::rotate, 446857, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// self.dmg = 0;
	QSETF(G->self, fld::dmg, 446859, 0.0f);
	// self.ad_think1 = ad_rotate_train_next;
	QSETI(G->self, fld::ad_think1, 446861, G->ad_rotate_train_next);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:542
void ad_rotate_train_next ()
{
	QCPP_ENTERF(9816, 7);
	float ad_len, ad_traveltime, ad_div;
	int ad_targ, ad_current, ad_temp;
	glm::vec3 ad_vdestdelta;
	// self.state = ad_RSTATE_NEXT;
	QSETF(G->self, fld::state, 446864, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_current = self.goalentity;
	ad_current = E(G->self)->goalentity;
	// ad_targ = find (world, targetname, self.path );
	ad_targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->path));
	// if ( ad_targ.classname != "path_rotate" )
	if (QI(QCPP_SNE(E(ad_targ)->classname, QSTR(62269, "path_rotate"))))
	{
		// dprint("\b[ROT TRAIN]\b Next target is not path_rotate\n");
		QBUILTIN(qb::dprint, QSTR(66940, "........... Next target is not path_rotate\n"));
	}
	// if ( self.goalentity.noise1 ) self.noise1 = self.goalentity.noise1;
	if (E(E(G->self)->goalentity)->noise1)
	{
		QSETI(G->self, fld::noise1, 446882, E(E(G->self)->goalentity)->noise1);
	}
	// sound (self, ad_CHAN_VOICE, self.noise1, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.goalentity = ad_targ;
	QSETI(G->self, fld::goalentity, 446890, ad_targ);
	// self.path = ad_targ.target;
	QSETI(G->self, fld::path, 446893, E(ad_targ)->target);
	// if (!self.path ) dprint("\b[ROT TRAIN]\b No next target\n");
	if (QCPP_SNOT(E(G->self)->path))
	{
		QBUILTIN(qb::dprint, QSTR(66941, "........... No next target\n"));
	}
	// if ( ad_targ.spawnflags & ad_TRAIN_STOP ) self.ad_think1 = ad_rotate_train_stop;
	if ((float)((int)E(ad_targ)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETI(G->self, fld::ad_think1, 446904, G->ad_rotate_train_stop);
		// else if (ad_targ.wait) self.ad_think1 = ad_rotate_train_wait;
	}
	else if (E(ad_targ)->wait != 0.0f)
	{
		QSETI(G->self, fld::ad_think1, 446910, G->ad_rotate_train_wait);
		// else self.ad_think1 = ad_rotate_train_next;
	}
	else
	{
		QSETI(G->self, fld::ad_think1, 446913, G->ad_rotate_train_next);
		// if ( ad_current.event ) {
	}
	if (E(ad_current)->event)
	{
		// ad_temp = self.target;
		ad_temp = E(G->self)->target;
		// self.target = ad_current.event;
		QSETI(G->self, fld::target, 446919, E(ad_current)->event);
		// self.message = ad_current.message;
		QSETI(G->self, fld::message, 446922, E(ad_current)->message);
		// ad_SUB_UseTargets();
		qc::ad_SUB_UseTargets();
		// self.target = ad_temp;
		QSETI(G->self, fld::target, 446925, ad_temp);
		// self.message = ad_string_null;
		QSETI(G->self, fld::message, 446927, G->ad_string_null);
	}
	// if ( ad_current.spawnflags & ad_TRAIN_ANGLES ) {
	if ((float)((int)E(ad_current)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.rotate = '0 0 0';
		QSETV3(G->self, fld::rotate, 446933, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = self.finalangle;
		QSETV3(G->self, fld::angles, 446936, E(G->self)->finalangle);
	}
	// if ( ad_current.spawnflags & ad_TRAIN_ROTATION ) self.rotate = ad_current.rotate;
	if ((float)((int)E(ad_current)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETV3(G->self, fld::rotate, 446943, E(ad_current)->rotate);
	}
	// if ( ad_current.spawnflags & ad_TRAIN_DAMAGE ) self.dmg = ad_current.dmg;
	if ((float)((int)E(ad_current)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QSETF(G->self, fld::dmg, 446950, E(ad_current)->dmg);
	}
	// if ( ad_current.spawnflags & ad_TRAIN_SET_DAMAGE ) ad_SetDamageOnTargets( ad_current.dmg );
	if ((float)((int)E(ad_current)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_SetDamageOnTargets(E(ad_current)->dmg);
	}
	// if ( ad_current.speed == -1 ) {
	if (E(ad_current)->speed == -1.0f)
	{
		// setorigin( self, ad_targ.origin );
		QBUILTIN(qb::setorigin, G->self, E(ad_targ)->origin);
		// self.ad_endtime = self.ltime + 0.01;
		QSETF(G->self, fld::ad_endtime, 446966, E(G->self)->ltime + 0.00999999978f);
		// ad_SetTargetOrigin();
		qc::ad_SetTargetOrigin();
		// if ( ad_targ.spawnflags & ad_TRAIN_ANGLES ) self.angles = ad_targ.angles;
		if ((float)((int)E(ad_targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETV3(G->self, fld::angles, 446974, E(ad_targ)->angles);
		}
		// self.ad_duration = 1;         // 1 / duration
		QSETF(G->self, fld::ad_duration, 446976, 1.0f);
		// self.cnt = time;           // start time
		QSETF(G->self, fld::cnt, 446978, G->time);
		// self.dest2 = '0 0 0';      // delta
		QSETV3(G->self, fld::dest2, 446980, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.dest1 = self.origin;  // original position
		QSETV3(G->self, fld::dest1, 446983, E(G->self)->origin);
		// self.ad_finaldest = self.origin;
		QSETV3(G->self, fld::ad_finaldest, 446986, E(G->self)->origin);
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = ad_RSTATE_MOVE;
	QSETF(G->self, fld::state, 446989, G->TRUE_);
	// self.ad_finaldest = ad_targ.origin;
	QSETV3(G->self, fld::ad_finaldest, 446992, E(ad_targ)->origin);
	// if (self.ad_finaldest == self.origin) {
	if (qveq(E(G->self)->ad_finaldest, E(G->self)->origin))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 446998, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.ad_endtime = self.ltime + 0.1;
		QSETF(G->self, fld::ad_endtime, 447002, E(G->self)->ltime + 0.100000001f);
		// self.ad_duration = 1;        // 1 / duration
		QSETF(G->self, fld::ad_duration, 447004, 1.0f);
		// self.cnt = time;          // start time
		QSETF(G->self, fld::cnt, 447006, G->time);
		// self.dest2 = '0 0 0';     // delta
		QSETV3(G->self, fld::dest2, 447008, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.dest1 = self.origin; // original position
		QSETV3(G->self, fld::dest1, 447011, E(G->self)->origin);
		// self.ad_finaldest = self.origin;
		QSETV3(G->self, fld::ad_finaldest, 447014, E(G->self)->origin);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_vdestdelta = self.ad_finaldest - self.origin;
	ad_vdestdelta = E(G->self)->ad_finaldest - E(G->self)->origin;
	// ad_len = vlen (ad_vdestdelta);
	ad_len = qbi::vlen(ad_vdestdelta);
	// if ( ad_current.spawnflags & ad_TRAIN_MOVETIME ) ad_traveltime = ad_current.speed;
	if ((float)((int)E(ad_current)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		ad_traveltime = E(ad_current)->speed;
		// else {
		// if (ad_current.speed>0) self.speed = ad_current.speed;
	}
	else
	{
		if (E(ad_current)->speed > 0.0f)
		{
			QSETF(G->self, fld::speed, 447033, E(ad_current)->speed);
		}
		// if (!self.speed) dprint("\b[ROT TRAIN]\b No speed is defined!\n");
		if (!QI(E(G->self)->speed))
		{
			QBUILTIN(qb::dprint, QSTR(66942, "........... No speed is defined!\n"));
		}
		// ad_traveltime = ad_len / self.speed;
		ad_traveltime = ad_len / E(G->self)->speed;
		// if (ad_traveltime < 0.1) {
	}
	if (ad_traveltime < 0.100000001f)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 447043, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.ad_endtime = self.ltime + 0.1;
		QSETF(G->self, fld::ad_endtime, 447047, E(G->self)->ltime + 0.100000001f);
		// if ( ad_targ.spawnflags & ad_TRAIN_ANGLES ) self.angles = ad_targ.angles;
		if ((float)((int)E(ad_targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETV3(G->self, fld::angles, 447054, E(ad_targ)->angles);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_div = 1 / ad_traveltime;
	ad_div = 1.0f / ad_traveltime;
	// if ( ad_targ.spawnflags & ad_TRAIN_ANGLES ) {
	if ((float)((int)E(ad_targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.finalangle = ad_SUB_NormalizeAngles( ad_targ.angles );
		QSETV(OFS_RETURN, qc::ad_SUB_NormalizeAngles(E(ad_targ)->angles));
		QSETV3(G->self, fld::finalangle, 447064, QV(OFS_RETURN));
		// self.rotate = ( ad_targ.angles - self.angles ) * ad_div;
		QSETV3(G->self, fld::rotate, 447070, (E(ad_targ)->angles - E(G->self)->angles) * ad_div);
	}
	// self.ad_endtime = self.ltime + ad_traveltime;
	QSETF(G->self, fld::ad_endtime, 447074, E(G->self)->ltime + ad_traveltime);
	// self.velocity = ad_vdestdelta * ad_div;
	QSETV3(G->self, fld::velocity, 447077, ad_vdestdelta * ad_div);
	// self.ad_duration = ad_div;      // 1 / duration
	QSETF(G->self, fld::ad_duration, 447079, ad_div);
	// self.cnt = time;          // start time
	QSETF(G->self, fld::cnt, 447081, G->time);
	// self.dest2 = ad_vdestdelta;  // delta
	QSETV3(G->self, fld::dest2, 447083, ad_vdestdelta);
	// self.dest1 = self.origin; // original position
	QSETV3(G->self, fld::dest1, 447086, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:661
void ad_rotate_train_find ()
{
	QCPP_ENTERF(9817, 3);
	int ad_targ;
	// self.state = ad_RSTATE_FIND;
	QSETF(G->self, fld::state, 447089, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_LinkRotateTargets();
	qc::ad_LinkRotateTargets();
	// ad_targ = find ( world, targetname, self.path);
	ad_targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->path));
	// if ( ad_targ.classname != "path_rotate" )
	if (QI(QCPP_SNE(E(ad_targ)->classname, QSTR(62269, "path_rotate"))))
	{
		// dprint("\b[ROT TRAIN]\b Next target is not path_rotate\n");
		QBUILTIN(qb::dprint, QSTR(66940, "........... Next target is not path_rotate\n"));
	}
	// self.goalentity = ad_targ;
	QSETI(G->self, fld::goalentity, 447102, ad_targ);
	// if ( ad_targ.spawnflags & ad_TRAIN_ANGLES ) {
	if ((float)((int)E(ad_targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.angles = ad_targ.angles;
		QSETV3(G->self, fld::angles, 447109, E(ad_targ)->angles);
		// self.finalangle = ad_SUB_NormalizeAngles( ad_targ.angles );
		QSETV(OFS_RETURN, qc::ad_SUB_NormalizeAngles(E(ad_targ)->angles));
		QSETV3(G->self, fld::finalangle, 447113, QV(OFS_RETURN));
	}
	// self.path = ad_targ.target;
	QSETI(G->self, fld::path, 447116, E(ad_targ)->target);
	// setorigin (self, ad_targ.origin );
	QBUILTIN(qb::setorigin, G->self, E(ad_targ)->origin);
	// ad_SetTargetOrigin();
	qc::ad_SetTargetOrigin();
	// ad_RotateTargetsFinal();
	qc::ad_RotateTargetsFinal();
	// self.ad_think1 = ad_rotate_train_next;
	QSETI(G->self, fld::ad_think1, 447123, G->ad_rotate_train_next);
	// if (!self.targetname) {
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		// self.ad_endtime = self.ltime + 0.1;
		QSETF(G->self, fld::ad_endtime, 447130, E(G->self)->ltime + 0.100000001f);
		// else self.ad_endtime = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_endtime, 447133, 0.0f);
		// self.ad_duration = 1;        // 1 / duration
	}
	QSETF(G->self, fld::ad_duration, 447135, 1.0f);
	// self.cnt = time;          // start time
	QSETF(G->self, fld::cnt, 447137, G->time);
	// self.dest2 = '0 0 0';     // delta
	QSETV3(G->self, fld::dest2, 447139, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.dest1 = self.origin; // original position
	QSETV3(G->self, fld::dest1, 447142, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:718
void ad_rotate_train ()
{
	QCPP_ENTERF(9818, 2);
	// dprint("\b[ROTATE]\b rotate_train not supported anymore!\n");
	I(OFS_PARM0) = QSTR(66943, "........ rotate_train not supported anymore!\n");
	QCPP_BUILTIN(447146, 1, 22); // dprint
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:724
void ad_func_rotate_train ()
{
	QCPP_ENTERF(9819, 2);
	// if (!self.speed) self.speed = 100;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 447150, 100.0f);
	}
	// if (!self.target) dprint("\b[ROT TRAIN]\b missing target!\n");
	if (QCPP_SNOT(E(G->self)->target))
	{
		QBUILTIN(qb::dprint, QSTR(66944, "........... missing target!\n"));
	}
	// if ( !self.noise ) {
	if (QCPP_SNOT(E(G->self)->noise))
	{
		// if (self.sounds == 0) self.noise = ad_SOUND_EMPTY;
		if (E(G->self)->sounds == 0.0f)
		{
			QSETI(G->self, fld::noise, 447163, G->ad_SOUND_EMPTY);
		}
		// if (self.sounds == 1) self.noise = "plats/train2.wav";
		if (E(G->self)->sounds == 1.0f)
		{
			QSETI(G->self, fld::noise, 447168, QSTR(56767, "plats/train2.wav"));
		}
		// if ( !self.noise1 ) {
	}
	if (QCPP_SNOT(E(G->self)->noise1))
	{
		// if (self.sounds == 0) self.noise1 = ad_SOUND_EMPTY;
		if (E(G->self)->sounds == 0.0f)
		{
			QSETI(G->self, fld::noise1, 447176, G->ad_SOUND_EMPTY);
		}
		// if (self.sounds == 1) self.noise1 = "plats/train1.wav";
		if (E(G->self)->sounds == 1.0f)
		{
			QSETI(G->self, fld::noise1, 447181, QSTR(56768, "plats/train1.wav"));
		}
		// precache_sound( self.noise );
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound( self.noise1 );
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// self.cnt = 1;
	QSETF(G->self, fld::cnt, 447187, 1.0f);
	// self.solid    = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 447189, 0.0f);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 447191, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = ad_rotate_train_use;
	QSETI(G->self, fld::use, 447193, G->ad_rotate_train_use);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize (self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 447205, G->time);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 447209, E(G->self)->ltime + 0.100000001f);
	// self.ad_endtime = self.ltime + 0.1;
	QSETF(G->self, fld::ad_endtime, 447213, E(G->self)->ltime + 0.100000001f);
	// self.think = ad_rotate_train_think;
	QSETI(G->self, fld::think, 447215, G->ad_rotate_train_think);
	// self.ad_think1 = ad_rotate_train_find;
	QSETI(G->self, fld::ad_think1, 447217, G->ad_rotate_train_find);
	// self.state = ad_RSTATE_FIND;
	QSETF(G->self, fld::state, 447219, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_duration = 1;        // 1 / duration
	QSETF(G->self, fld::ad_duration, 447221, 1.0f);
	// self.cnt = 0.1;           // start time
	QSETF(G->self, fld::cnt, 447223, 0.100000001f);
	// self.dest2 = '0 0 0';     // delta
	QSETV3(G->self, fld::dest2, 447225, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.dest1 = self.origin; // original position
	QSETV3(G->self, fld::dest1, 447228, E(G->self)->origin);
	// self.flags = self.flags | ad_FL_ONGROUND;
	QSETF(G->self, fld::flags, 447232, (float)((int)E(G->self)->flags | (int)G->FL_ONGROUND_));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:773
void ad_movewall_touch ()
{
	QCPP_ENTERF(9820, 4);
	// if (time < self.owner.ad_attack_finished) return;
	if (G->time < E(E(G->self)->owner)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if ( self.dmg ) {
	if (E(G->self)->dmg != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg, G->TRUE_);
		// self.owner.ad_attack_finished = time + 0.5;
		QSETF(E(G->self)->owner, fld::ad_attack_finished, 447251, G->time + 0.5f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if ( self.owner.dmg ) {
	if (E(E(G->self)->owner)->dmg != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.owner.dmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(E(G->self)->owner)->dmg, G->TRUE_);
		// self.owner.ad_attack_finished = time + 0.5;
		QSETF(E(G->self)->owner, fld::ad_attack_finished, 447267, G->time + 0.5f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:788
void ad_movewall_blocked ()
{
	QCPP_ENTERF(9821, 4);
	int ad_temp;
	// if (time < self.owner.ad_attack_finished) return;
	if (G->time < E(E(G->self)->owner)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.owner.ad_attack_finished = time + 0.5;
	QSETF(E(G->self)->owner, fld::ad_attack_finished, 447277, G->time + 0.5f);
	// if ( self.owner.classname == "func_rotate_door" ) {
	if (QCPP_SEQ(E(E(G->self)->owner)->classname, QSTR(62274, "func_rotate_door")))
	{
		// ad_temp = self;
		ad_temp = G->self;
		// self = self.owner;
		G->self = E(G->self)->owner;
		// ad_rotate_door_group_reversedirection();
		qc::ad_rotate_door_group_reversedirection();
		// self = ad_temp;
		G->self = ad_temp;
	}
	// if ( self.dmg ) {
	if (E(G->self)->dmg != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg, G->TRUE_);
		// self.owner.ad_attack_finished = time + 0.5;
		QSETF(E(G->self)->owner, fld::ad_attack_finished, 447298, G->time + 0.5f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if ( self.owner.dmg ) {
	if (E(E(G->self)->owner)->dmg != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.owner.dmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(E(G->self)->owner)->dmg, G->TRUE_);
		// self.owner.ad_attack_finished = time + 0.5;
		QSETF(E(G->self)->owner, fld::ad_attack_finished, 447314, G->time + 0.5f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:814
void ad_movewall_think ()
{
	QCPP_ENTERF(9822, 6);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 447317, G->time);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 447320, G->time + 0.0199999996f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:838
void ad_func_movewall ()
{
	QCPP_ENTERF(9823, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 447327, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 447329, G->AID_PLASMA_);
	// if ( self.spawnflags & ad_MOVEWALL_NONBLOCKING ) self.solid = ad_SOLID_NOT;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::solid, 447335, 0.0f);
		// else {
		// self.solid = ad_SOLID_BSP;
	}
	else
	{
		QSETF(G->self, fld::solid, 447338, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.blocked = ad_movewall_blocked;
		QSETI(G->self, fld::blocked, 447340, G->ad_movewall_blocked);
		// if ( self.spawnflags & ad_MOVEWALL_TOUCH ) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.touch = ad_movewall_touch;
		QSETI(G->self, fld::touch, 447346, G->ad_movewall_touch);
	}
	// setmodel (self,self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// if ( !( self.spawnflags & ad_MOVEWALL_VISIBLE ) ) self.model = ad_string_null;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		QSETI(G->self, fld::model, 447354, G->ad_string_null);
	}
	// self.think = ad_movewall_think;
	QSETI(G->self, fld::think, 447356, G->ad_movewall_think);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 447359, G->time + 0.0199999996f);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 447361, G->time);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:880
void ad_rotate_object_move ()
{
	QCPP_ENTERF(9824, 4);
	int ad_ent;
	// ad_ent = find( world, targetname, self.ad_target2);
	ad_ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
	// if (ad_ent.classname == "info_rotate") {
	if (QCPP_SEQ(E(ad_ent)->classname, QSTR(66945, "info_rotate")))
	{
		// self.oldorigin = ad_ent.origin;
		QSETV3(G->self, fld::oldorigin, 447373, E(ad_ent)->origin);
		// setorigin( self, self.oldorigin );
		QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:893
void ad_rotate_object ()
{
	QCPP_ENTERF(9825, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.classname = "rotate_object";
	QSETI(G->self, fld::classname, 447383, QSTR(62266, "rotate_object"));
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 447385, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 447387, 0.0f);
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	QSETF(G->self, fld::ad_bsporigin, 447389, G->TRUE_);
	// setmodel (self,self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize( self, self.mins, self.maxs );
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// self.think = ad_rotate_object_move;
		QSETI(G->self, fld::think, 447401, G->ad_rotate_object_move);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 447404, G->time + 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 447407, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:913
void ad_rotate_door_think2 ()
{
	QCPP_ENTERF(9826, 14);
	[[maybe_unused]] float ad_t;
	// ad_t = time - self.ltime;
	ad_t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 447412, G->time);
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 447416, 1.0f - E(G->self)->frame);
	// self.angles = self.ad_dest;
	QSETV3(G->self, fld::angles, 447419, E(G->self)->ad_dest);
	// if ( self.state == ad_RSTATE_OPENING ) self.state = ad_RSTATE_OPEN;
	if (E(G->self)->state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QSETF(G->self, fld::state, 447424, G->AID_LAVA_NAILS_);
		// else {
		// if ( self.spawnflags & ad_DOOR_STAYOPEN ) {
	}
	else
	{
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// ad_rotate_door_group_reversedirection();
			qc::ad_rotate_door_group_reversedirection();
			// return;
			QCPP_LEAVE(); return;
		}
		// self.state = ad_RSTATE_CLOSED;
		QSETF(G->self, fld::state, 447433, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// sound(self, ad_CHAN_VOICE, self.noise3, 1, ad_ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 447441, G->ad_SUB_Null);
	// ad_RotateTargetsFinal();
	qc::ad_RotateTargetsFinal();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:940
void ad_rotate_door_think ()
{
	QCPP_ENTERF(9827, 7);
	float ad_t;
	// ad_t = time - self.ltime;
	ad_t = G->time - E(G->self)->ltime;
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 447447, G->time);
	// if ( time < self.ad_endtime ) {
	if (G->time < E(G->self)->ad_endtime)
	{
		// self.angles = self.angles + ( self.rotate * ad_t );
		QSETV3(G->self, fld::angles, 447456, E(G->self)->angles + (E(G->self)->rotate * ad_t));
		// ad_RotateTargets();
		qc::ad_RotateTargets();
		// else {
		// self.angles = self.ad_dest;
	}
	else
	{
		QSETV3(G->self, fld::angles, 447461, E(G->self)->ad_dest);
		// ad_RotateTargets();
		qc::ad_RotateTargets();
		// self.think = ad_rotate_door_think2;
		QSETI(G->self, fld::think, 447464, G->ad_rotate_door_think2);
		// self.nextthink = time + 0.01;
	}
	QSETF(G->self, fld::nextthink, 447467, G->time + 0.00999999978f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:961
void ad_rotate_door_reversedirection ()
{
	QCPP_ENTERF(9828, 7);
	float t0;
	glm::vec3 ad_start, v0;
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 447472, 1.0f - E(G->self)->frame);
	// if ( self.state == ad_RSTATE_CLOSING ) {
	if (E(G->self)->state == G->AID_PLASMA_)
	{
		// ad_start = self.dest1;
		ad_start = E(G->self)->dest1;
		// self.ad_dest = self.dest2;
		QSETV3(G->self, fld::ad_dest, 447479, E(G->self)->dest2);
		// self.state = ad_RSTATE_OPENING;
		QSETF(G->self, fld::state, 447481, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else {
		// ad_start = self.dest2;
	}
	else
	{
		ad_start = E(G->self)->dest2;
		// self.ad_dest = self.dest1;
		QSETV3(G->self, fld::ad_dest, 447486, E(G->self)->dest1);
		// self.state = ad_RSTATE_CLOSING;
		QSETF(G->self, fld::state, 447488, G->AID_PLASMA_);
		// sound(self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// self.rotate = ( self.ad_dest - ad_start ) * ( 1 / self.speed );
	v0 = (E(G->self)->ad_dest - ad_start) * (1.0f / E(G->self)->speed);
	QSETV3(G->self, fld::rotate, 447501, v0);
	// self.think = ad_rotate_door_think;
	QSETI(G->self, fld::think, 447503, G->ad_rotate_door_think);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 447506, G->time + 0.0199999996f);
	// self.ad_endtime = time + self.speed - ( self.ad_endtime - time );
	t0 = (G->time + E(G->self)->speed) - (E(G->self)->ad_endtime - G->time);
	QSETF(G->self, fld::ad_endtime, 447513, t0);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 447515, G->time);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:989
void ad_rotate_door_group_reversedirection ()
{
	QCPP_ENTERF(9829, 2);
	int ad_name;
	// if ( self.ad_group ) {
	if (E(G->self)->ad_group)
	{
		// ad_name = self.ad_group;
		ad_name = E(G->self)->ad_group;
		// self = find( world, ad_group, ad_name);
		G->self = QBUILTINI(qb::find, G->world, fld::ad_group, ad_name);
		// while( self ) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!G->self) goto s447536;
			// ad_rotate_door_reversedirection();
			qc::ad_rotate_door_reversedirection();
			// self = find( self, ad_group, ad_name);
			G->self = QBUILTINI(qb::find, G->self, fld::ad_group, ad_name);
		}
		// }
	}
	// else ad_rotate_door_reversedirection();
	qc::ad_rotate_door_reversedirection();
	// };
s447536:
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:1006
void ad_rotate_door_use ()
{
	QCPP_ENTERF(9830, 3);
	glm::vec3 ad_start, v0;
	// if ( ( self.state != ad_RSTATE_OPEN ) && ( self.state != ad_RSTATE_CLOSED ) ) return;
	if (E(G->self)->state != G->AID_LAVA_NAILS_ && E(G->self)->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !self.cnt ) {
	if (!QI(E(G->self)->cnt))
	{
		// self.cnt = 1;
		QSETF(G->self, fld::cnt, 447547, 1.0f);
		// ad_LinkRotateTargets();
		qc::ad_LinkRotateTargets();
	}
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 447552, 1.0f - E(G->self)->frame);
	// if ( self.state == ad_RSTATE_CLOSED ) {
	if (E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// ad_start = self.dest1;
		ad_start = E(G->self)->dest1;
		// self.ad_dest = self.dest2;
		QSETV3(G->self, fld::ad_dest, 447559, E(G->self)->dest2);
		// self.state = ad_RSTATE_OPENING;
		QSETF(G->self, fld::state, 447561, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else {
		// ad_start = self.dest2;
	}
	else
	{
		ad_start = E(G->self)->dest2;
		// self.ad_dest = self.dest1;
		QSETV3(G->self, fld::ad_dest, 447566, E(G->self)->dest1);
		// self.state = ad_RSTATE_CLOSING;
		QSETF(G->self, fld::state, 447568, G->AID_PLASMA_);
		// sound(self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// self.rotate = ( self.ad_dest - ad_start ) * ( 1 / self.speed );
	v0 = (E(G->self)->ad_dest - ad_start) * (1.0f / E(G->self)->speed);
	QSETV3(G->self, fld::rotate, 447581, v0);
	// self.think = ad_rotate_door_think;
	QSETI(G->self, fld::think, 447583, G->ad_rotate_door_think);
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 447586, G->time + 0.00999999978f);
	// self.ad_endtime = time + self.speed;
	QSETF(G->self, fld::ad_endtime, 447590, G->time + E(G->self)->speed);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 447592, G->time);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_hiprot.qc:1056
void ad_func_rotate_door ()
{
	QCPP_ENTERF(9831, 3);
	// if (!self.target) dprint("\b[ROT DOOR]\b missing target!\n");
	if (QCPP_SNOT(E(G->self)->target))
	{
		QBUILTIN(qb::dprint, QSTR(66946, ".......... missing target!\n"));
	}
	// self.dest1 = '0 0 0';
	QSETV3(G->self, fld::dest1, 447600, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.dest2 = self.angles;
	QSETV3(G->self, fld::dest2, 447603, E(G->self)->angles);
	// self.angles = self.dest1;
	QSETV3(G->self, fld::angles, 447606, E(G->self)->dest1);
	// if ( !self.speed ) self.speed = 2;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 447610, 2.0f);
	}
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 447612, 0.0f);
	// if (!self.dmg) self.dmg = 2;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 447616, 2.0f);
		// else if ( self.dmg < 0 ) self.dmg = 0;
	}
	else if (E(G->self)->dmg < 0.0f)
	{
		QSETF(G->self, fld::dmg, 447622, 0.0f);
	}
	// if (self.sounds == 0) self.sounds = 1;
	if (E(G->self)->sounds == 0.0f)
	{
		QSETF(G->self, fld::sounds, 447627, 1.0f);
	}
	// if (self.sounds == 1) {
	if (E(G->self)->sounds == 1.0f)
	{
		// self.noise1 = "doors/latch2.wav";
		QSETI(G->self, fld::noise1, 447632, QSTR(56708, "doors/latch2.wav"));
		// self.noise2 = "doors/winch2.wav";
		QSETI(G->self, fld::noise2, 447634, QSTR(56709, "doors/winch2.wav"));
		// self.noise3 = "doors/drclos4.wav";
		QSETI(G->self, fld::noise3, 447636, QSTR(55537, "doors/drclos4.wav"));
	}
	// if (self.sounds == 2) {
	if (E(G->self)->sounds == 2.0f)
	{
		// self.noise2 = "doors/airdoor1.wav";
		QSETI(G->self, fld::noise2, 447641, QSTR(56710, "doors/airdoor1.wav"));
		// self.noise1 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise1, 447643, QSTR(56711, "doors/airdoor2.wav"));
		// self.noise3 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise3, 447645, QSTR(56711, "doors/airdoor2.wav"));
	}
	// if (self.sounds == 3) {
	if (E(G->self)->sounds == 3.0f)
	{
		// self.noise2 = "doors/basesec1.wav";
		QSETI(G->self, fld::noise2, 447650, QSTR(56712, "doors/basesec1.wav"));
		// self.noise1 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise1, 447652, QSTR(56713, "doors/basesec2.wav"));
		// self.noise3 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise3, 447654, QSTR(56713, "doors/basesec2.wav"));
	}
	// if (self.sounds == 4) {
	if (E(G->self)->sounds == 4.0f)
	{
		// self.noise1 = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise1, 447659, G->ad_SOUND_EMPTY);
		// self.noise2 = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise2, 447661, G->ad_SOUND_EMPTY);
		// self.noise3 = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise3, 447663, G->ad_SOUND_EMPTY);
	}
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 447671, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 447673, 0.0f);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin( self, self.origin );
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setsize( self, self.mins, self.maxs );
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.state = ad_RSTATE_CLOSED;
	QSETF(G->self, fld::state, 447685, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.use = ad_rotate_door_use;
	QSETI(G->self, fld::use, 447687, G->ad_rotate_door_use);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 447689, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SUB_NormalizeAngles ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_SUB_NormalizeAngles (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_hurt_setdamage ()
{
	float *const qg = qcvm->globals;
	qc::ad_hurt_setdamage (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_info_rotate ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_rotate ();
	QCPP_DONEG();
}
void ad_RotateTargets ()
{
	float *const qg = qcvm->globals;
	qc::ad_RotateTargets ();
	QCPP_DONEG();
}
void ad_RotateTargetsFinal ()
{
	float *const qg = qcvm->globals;
	qc::ad_RotateTargetsFinal ();
	QCPP_DONEG();
}
void ad_SetTargetOrigin ()
{
	float *const qg = qcvm->globals;
	qc::ad_SetTargetOrigin ();
	QCPP_DONEG();
}
void ad_LinkRotateTargets ()
{
	float *const qg = qcvm->globals;
	qc::ad_LinkRotateTargets ();
	QCPP_DONEG();
}
void ad_SetDamageOnTargets ()
{
	float *const qg = qcvm->globals;
	qc::ad_SetDamageOnTargets (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_rotate_entity_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_entity_think ();
	QCPP_DONEG();
}
void ad_rotate_entity_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_entity_use ();
	QCPP_DONEG();
}
void ad_rotate_entity_firstthink ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_entity_firstthink ();
	QCPP_DONEG();
}
void ad_func_rotate_entity ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_rotate_entity ();
	QCPP_DONEG();
}
void ad_path_rotate ()
{
	float *const qg = qcvm->globals;
	qc::ad_path_rotate ();
	QCPP_DONEG();
}
void ad_rotate_train_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_train_think ();
	QCPP_DONEG();
}
void ad_rotate_train_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_train_use ();
	QCPP_DONEG();
}
void ad_rotate_train_wait ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_train_wait ();
	QCPP_DONEG();
}
void ad_rotate_train_stop ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_train_stop ();
	QCPP_DONEG();
}
void ad_rotate_train_next ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_train_next ();
	QCPP_DONEG();
}
void ad_rotate_train_find ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_train_find ();
	QCPP_DONEG();
}
void ad_rotate_train ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_train ();
	QCPP_DONEG();
}
void ad_func_rotate_train ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_rotate_train ();
	QCPP_DONEG();
}
void ad_movewall_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_movewall_touch ();
	QCPP_DONEG();
}
void ad_movewall_blocked ()
{
	float *const qg = qcvm->globals;
	qc::ad_movewall_blocked ();
	QCPP_DONEG();
}
void ad_movewall_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_movewall_think ();
	QCPP_DONEG();
}
void ad_func_movewall ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_movewall ();
	QCPP_DONEG();
}
void ad_rotate_object_move ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_object_move ();
	QCPP_DONEG();
}
void ad_rotate_object ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_object ();
	QCPP_DONEG();
}
void ad_rotate_door_think2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_door_think2 ();
	QCPP_DONEG();
}
void ad_rotate_door_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_door_think ();
	QCPP_DONEG();
}
void ad_rotate_door_reversedirection ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_door_reversedirection ();
	QCPP_DONEG();
}
void ad_rotate_door_group_reversedirection ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_door_group_reversedirection ();
	QCPP_DONEG();
}
void ad_rotate_door_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_rotate_door_use ();
	QCPP_DONEG();
}
void ad_func_rotate_door ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_rotate_door ();
	QCPP_DONEG();
}
} // namespace qct
