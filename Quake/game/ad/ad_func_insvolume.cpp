// ad_func_insvolume.cpp -- the game code of QuakeC's ad/ad_func_insvolume.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int ad_touching = 3215;
constexpr int ad_pos3 = 3075;
constexpr int ad_targetnumber = 3328;
constexpr int ad_tno1 = 3329;
constexpr int ad_tno2 = 3330;
constexpr int ad_tno3 = 3331;
constexpr int ad_tno4 = 3332;
constexpr int ad_tno5 = 3333;
constexpr int ad_pain_finished = 3035;
constexpr int lefty = 471;
constexpr int spawnflags = 89;
constexpr int ad_estate = 3338;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int target = 90;
constexpr int message = 99;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int oldorigin = 13;
constexpr int angles = 19;
constexpr int movedir = 96;
constexpr int ad_nodebuginfo = 3256;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int dest1 = 505;
constexpr int dest2 = 508;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int delay = 512;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int touch = 42;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int setsize = 5;
constexpr int spawn = 13;
constexpr int setorigin = 3;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_func_insvolume.qc:35
float ad_func_insvolume_check (int ad_targ)
{
	QCPP_ENTERF(11084, 3);
	int t0, t7;
	glm::vec3 ad_targ_mins, ad_targ_maxs;
	// if (ad_targ.ad_touching == world) return ad_TRUE;
	if (E(ad_targ)->ad_touching == G->world)
	{
		return QRET(G->TRUE_);
	}
	// if (ad_targ.ad_touching != self.owner) return ad_TRUE;
	t7 = E(G->self)->owner;
	if (E(ad_targ)->ad_touching != t7)
	{
		return QRET(G->TRUE_);
	}
	// if (ad_targ.ad_estate & ad_ESTATE_BLOCK) { ad_targ.ad_touching = world; return ad_TRUE; }
	if ((float)((int)E(ad_targ)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QSETI(ad_targ, fld::ad_touching, 523382, G->world);
		return QRET(G->TRUE_);
	}
	// if (ad_targ.flags & ad_FL_MONSTER) {
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.owner.ad_no_deadbody == 1 && ad_targ.health < 1) {
		t0 = QI(E(E(G->self)->owner)->ad_no_deadbody == 1.0f);
		if (t0)
		{
			t7 = QI(E(ad_targ)->health < 1.0f);
		}
		if (QF(t0) && QF(t7))
		{
			// ad_targ.ad_touching = world;
			QSETI(ad_targ, fld::ad_touching, 523397, G->world);
			// return ad_TRUE;
			return QRET(G->TRUE_);
		}
		// if (ad_targ.ad_bsporigin) {
	}
	if (E(ad_targ)->ad_bsporigin != 0.0f)
	{
		// self.owner.ad_pos3 = ad_bmodel_origin(ad_targ);
		t0 = E(G->self)->owner;
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(ad_targ));
		t7 = QCPP_ADDRESS(t0, fld::ad_pos3, 523406);
		QCPP_STOREPV3(t7, QV(OFS_RETURN));
		// ad_targ_mins = self.owner.ad_pos3 - (ad_targ.size*0.5);
		ad_targ_mins = E(E(G->self)->owner)->ad_pos3 - (E(ad_targ)->size * 0.5f);
		// ad_targ_maxs = self.owner.ad_pos3 + (ad_targ.size*0.5);
		ad_targ_maxs = E(E(G->self)->owner)->ad_pos3 + (E(ad_targ)->size * 0.5f);
		// else {
		// self.owner.ad_pos3 = ad_targ.origin;
	}
	else
	{
		t7 = QCPP_ADDRESS(E(G->self)->owner, fld::ad_pos3, 523421);
		QCPP_STOREPV3(t7, E(ad_targ)->origin);
		// ad_targ_mins = self.owner.ad_pos3 + ad_targ.mins;
		ad_targ_mins = E(E(G->self)->owner)->ad_pos3 + E(ad_targ)->mins;
		// ad_targ_maxs = self.owner.ad_pos3 + ad_targ.maxs;
		ad_targ_maxs = E(E(G->self)->owner)->ad_pos3 + E(ad_targ)->maxs;
		// if (ad_targ_maxs_x < self.owner.dest1_x || ad_targ_maxs_y < self.owner.dest1_y ||
	}
	t0 = QI(ad_targ_maxs.x < E(E(G->self)->owner)->dest1.x);
	if (!t0)
	{
		t7 = QI(ad_targ_maxs.y < E(E(G->self)->owner)->dest1.y);
	}
	t0 = QI(QF(t0) || QF(t7));
	if (!t0)
	{
		// ad_targ_maxs_z < self.owner.dest1_z) {
		t7 = QI(ad_targ_maxs.z < E(E(G->self)->owner)->dest1.z);
	}
	if (QF(t0) || QF(t7))
	{
		// ad_targ.ad_touching = world;
		QSETI(ad_targ, fld::ad_touching, 523445, G->world);
		// self.owner.ad_targetnumber = ad_NEGATIVE;
		QSETF(E(G->self)->owner, fld::ad_targetnumber, 523448, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// if (ad_targ_mins_x > self.owner.dest2_x || ad_targ_mins_y > self.owner.dest2_y ||
	t0 = QI(ad_targ_mins.x > E(E(G->self)->owner)->dest2.x);
	if (!t0)
	{
		t7 = QI(ad_targ_mins.y > E(E(G->self)->owner)->dest2.y);
	}
	t0 = QI(QF(t0) || QF(t7));
	if (!t0)
	{
		// ad_targ_mins_z > self.owner.dest2_z) {
		t7 = QI(ad_targ_mins.z > E(E(G->self)->owner)->dest2.z);
	}
	if (QF(t0) || QF(t7))
	{
		// ad_targ.ad_touching = world;
		QSETI(ad_targ, fld::ad_touching, 523465, G->world);
		// self.owner.ad_targetnumber = ad_NEGATIVE;
		QSETF(E(G->self)->owner, fld::ad_targetnumber, 523468, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// if (ad_targ_mins_x < self.owner.dest1_x) return ad_FALSE;
	if (ad_targ_mins.x < E(E(G->self)->owner)->dest1.x)
	{
		return QRET(0.0f);
	}
	// if (ad_targ_mins_y < self.owner.dest1_y) return ad_FALSE;
	if (ad_targ_mins.y < E(E(G->self)->owner)->dest1.y)
	{
		return QRET(0.0f);
	}
	// if (ad_targ_mins_z < self.owner.dest1_z) return ad_FALSE;
	if (ad_targ_mins.z < E(E(G->self)->owner)->dest1.z)
	{
		return QRET(0.0f);
	}
	// if (ad_targ_maxs_x > self.owner.dest2_x) return ad_FALSE;
	if (ad_targ_maxs.x > E(E(G->self)->owner)->dest2.x)
	{
		return QRET(0.0f);
	}
	// if (ad_targ_maxs_y > self.owner.dest2_y) return ad_FALSE;
	if (ad_targ_maxs.y > E(E(G->self)->owner)->dest2.y)
	{
		return QRET(0.0f);
	}
	// if (ad_targ_maxs_z > self.owner.dest2_z) return ad_FALSE;
	if (ad_targ_maxs.z > E(E(G->self)->owner)->dest2.z)
	{
		return QRET(0.0f);
	}
	// self.owner.ad_targetnumber = ad_TRUE;
	QSETF(E(G->self)->owner, fld::ad_targetnumber, 523502, G->TRUE_);
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_func_insvolume.qc:106
void ad_func_insvolume_add (int ad_targ)
{
	QCPP_ENTERF(11085, 3);
	// if (self.ad_tno1 == world) { self.ad_tno1 = ad_targ; ad_targ.ad_touching = self; }
	if (E(G->self)->ad_tno1 == G->world)
	{
		QSETI(G->self, fld::ad_tno1, 523508, ad_targ);
		QSETI(ad_targ, fld::ad_touching, 523510, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_tno2 == world) { self.ad_tno2 = ad_targ; ad_targ.ad_touching = self; }
	if (E(G->self)->ad_tno2 == G->world)
	{
		QSETI(G->self, fld::ad_tno2, 523516, ad_targ);
		QSETI(ad_targ, fld::ad_touching, 523518, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_tno3 == world) { self.ad_tno3 = ad_targ; ad_targ.ad_touching = self; }
	if (E(G->self)->ad_tno3 == G->world)
	{
		QSETI(G->self, fld::ad_tno3, 523524, ad_targ);
		QSETI(ad_targ, fld::ad_touching, 523526, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_tno4 == world) { self.ad_tno4 = ad_targ; ad_targ.ad_touching = self; }
	if (E(G->self)->ad_tno4 == G->world)
	{
		QSETI(G->self, fld::ad_tno4, 523532, ad_targ);
		QSETI(ad_targ, fld::ad_touching, 523534, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_tno5 == world) { self.ad_tno5 = ad_targ; ad_targ.ad_touching = self; }
	if (E(G->self)->ad_tno5 == G->world)
	{
		QSETI(G->self, fld::ad_tno5, 523540, ad_targ);
		QSETI(ad_targ, fld::ad_touching, 523542, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_pain_finished < time) {
	if (E(G->self)->ad_pain_finished < G->time)
	{
		// self.ad_pain_finished = time + 3;
		QSETF(G->self, fld::ad_pain_finished, 523549, G->time + 3.0f);
		// dprint("\b[INSVOL]\b More than 5 entities touching!\n");
		QBUILTIN(qb::dprint, QSTR(68414, "........ More than 5 entities touching!\n"));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_insvolume.qc:123
void ad_func_insvolume_touch ()
{
	QCPP_ENTERF(11086, 4);
	float t0;
	int t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_touching == self) return;
	if (E(G->other)->ad_touching == G->self)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_message2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53418, ""))))
	{
		// if (self.ad_message2 != other.targetname) return;
		if (QI(QCPP_SNE(E(G->self)->ad_message2, E(G->other)->targetname)))
		{
			QCPP_LEAVE(); return;
		}
		// self.lefty = ad_FALSE;
	}
	QSETF(G->self, fld::lefty, 523571, 0.0f);
	// if (self.spawnflags & ad_FUNC_INSVOLPLAYER && other.flags & ad_FL_CLIENT)
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_));
	}
	if (t0 && QF(t1))
	{
		// self.lefty = ad_TRUE;
		QSETF(G->self, fld::lefty, 523581, G->TRUE_);
		// else if (self.spawnflags & ad_FUNC_INSVOLMONSTER && other.flags & ad_FL_MONSTER) {
	}
	else
	{
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_));
		}
		if (t0 && QF(t1))
		{
			// if (self.ad_no_deadbody == 0) self.lefty = ad_TRUE;
			if (E(G->self)->ad_no_deadbody == 0.0f)
			{
				QSETF(G->self, fld::lefty, 523595, G->TRUE_);
				// else if (self.ad_no_deadbody == 1 && other.health > 0)
			}
			else
			{
				t0 = E(G->self)->ad_no_deadbody == 1.0f;
				if (QI(t0))
				{
					t1 = QI(E(G->other)->health > 0.0f);
				}
				if (t0 && QF(t1))
				{
					// self.lefty = ad_TRUE;
					QSETF(G->self, fld::lefty, 523605, G->TRUE_);
				}
				// else if (self.spawnflags & ad_FUNC_INSVOLITEM && other.flags & ad_FL_ITEM)
			}
		}
		else
		{
			t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			t1 = QI(t0 != 0.0f);
			if (t1)
			{
				t1 = QI((float)((int)E(G->other)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
			}
			if (t0 && QF(t1))
			{
				// self.lefty = ad_TRUE;
				QSETF(G->self, fld::lefty, 523616, G->TRUE_);
				// else if (self.spawnflags & ad_FUNC_INSVOLPUSHABLE && other.ad_classtype == ad_CT_FUNCPUSHABLE)
			}
			else
			{
				t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
				t1 = QI(t0 != 0.0f);
				if (t1)
				{
					t1 = QI(E(G->other)->ad_classtype == G->ad_CT_FUNCPUSHABLE);
				}
				if (t0 && QF(t1))
				{
					// self.lefty = ad_TRUE;
					QSETF(G->self, fld::lefty, 523627, G->TRUE_);
				}
				// if (self.lefty == ad_FALSE) return;
			}
		}
	}
	if (E(G->self)->lefty == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_touching == world)
	if (E(G->other)->ad_touching == G->world)
	{
		// ad_func_insvolume_add(other);
		qc::ad_func_insvolume_add(G->other);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_insvolume.qc:163
void ad_func_insvolume_on ()
{
	QCPP_ENTERF(11087, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 523647, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 523649, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 523651, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 523653, G->TRUE_);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_insvolume.qc:178
void ad_func_insvolume_off ()
{
	QCPP_ENTERF(11088, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 523664, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 523666, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 523668, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_insvolume.qc:190
void ad_func_insvolume_controller_think ()
{
	QCPP_ENTERF(11089, 13);
	int t0, t1;
	// self.think = ad_func_insvolume_controller_think;
	QSETI(G->self, fld::think, 523675, G->ad_func_insvolume_controller_think);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 523678, G->time + 0.100000001f);
	// self.owner.ad_targetnumber = ad_FALSE;
	t1 = QCPP_ADDRESS(E(G->self)->owner, fld::ad_targetnumber, 523681);
	QCPP_STOREP(t1, I(616));
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(E(G->self)->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner.ad_tno1 != world || self.owner.ad_tno2 != world ||
	t0 = QI(E(E(G->self)->owner)->ad_tno1 != G->world);
	if (!t0)
	{
		t1 = QI(E(E(G->self)->owner)->ad_tno2 != G->world);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// self.owner.ad_tno3 != world || self.owner.ad_tno4 != world ||
		t1 = QI(E(E(G->self)->owner)->ad_tno3 != G->world);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(E(E(G->self)->owner)->ad_tno4 != G->world);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// self.owner.ad_tno5 != world) {
		t1 = QI(E(E(G->self)->owner)->ad_tno5 != G->world);
	}
	if (QF(t0) || QF(t1))
	{
		// if (ad_func_insvolume_check(self.owner.ad_tno1) == ad_TRUE) self.owner.ad_tno1 = world;
		F(OFS_RETURN) = qc::ad_func_insvolume_check(QI(QF(E(E(G->self)->owner)->ad_tno1)));
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QSETI(E(G->self)->owner, fld::ad_tno1, 523719, G->world);
		}
		// if (ad_func_insvolume_check(self.owner.ad_tno2) == ad_TRUE) self.owner.ad_tno2 = world;
		F(OFS_RETURN) = qc::ad_func_insvolume_check(QI(QF(E(E(G->self)->owner)->ad_tno2)));
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QSETI(E(G->self)->owner, fld::ad_tno2, 523727, G->world);
		}
		// if (ad_func_insvolume_check(self.owner.ad_tno3) == ad_TRUE) self.owner.ad_tno3 = world;
		F(OFS_RETURN) = qc::ad_func_insvolume_check(QI(QF(E(E(G->self)->owner)->ad_tno3)));
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QSETI(E(G->self)->owner, fld::ad_tno3, 523735, G->world);
		}
		// if (ad_func_insvolume_check(self.owner.ad_tno4) == ad_TRUE) self.owner.ad_tno4 = world;
		F(OFS_RETURN) = qc::ad_func_insvolume_check(QI(QF(E(E(G->self)->owner)->ad_tno4)));
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QSETI(E(G->self)->owner, fld::ad_tno4, 523743, G->world);
		}
		// if (ad_func_insvolume_check(self.owner.ad_tno5) == ad_TRUE) self.owner.ad_tno5 = world;
		F(OFS_RETURN) = qc::ad_func_insvolume_check(QI(QF(E(E(G->self)->owner)->ad_tno5)));
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QSETI(E(G->self)->owner, fld::ad_tno5, 523751, G->world);
		}
		// if (self.owner.ad_targetnumber == ad_TRUE) {
		if (E(E(G->self)->owner)->ad_targetnumber == G->TRUE_)
		{
			// if (self.owner.target != "") {
			if (!QI(QCPP_SNE(E(E(G->self)->owner)->target, QSTR(53418, "")))) goto s523801;
			// ad_trigger_strs(self.owner.target, self.owner);
			qc::ad_trigger_strs(QI(QF(E(E(G->self)->owner)->target)), QI(QF(E(G->self)->owner)));
			// if (self.owner.wait < 0) self.owner.target = "";
			if (!(E(E(G->self)->owner)->wait < 0.0f)) goto s523801;
			QSETI(E(G->self)->owner, fld::target, 523770, QSTR(53418, ""));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.owner.ad_targetnumber == ad_NEGATIVE) {
		if (E(E(G->self)->owner)->ad_targetnumber == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// if (self.owner.message != "") {
			if (!QI(QCPP_SNE(E(E(G->self)->owner)->message, QSTR(53418, "")))) goto s523801;
			// ad_trigger_strs(self.owner.message, self.owner);
			qc::ad_trigger_strs(QI(QF(E(E(G->self)->owner)->message)), QI(QF(E(G->self)->owner)));
			// if (self.owner.wait < 0) self.owner.message = "";
			if (!(E(E(G->self)->owner)->wait < 0.0f)) goto s523801;
			QSETI(E(G->self)->owner, fld::message, 523790, QSTR(53418, ""));
			// };
			QCPP_LEAVE(); return;
		}
		// if (self.owner.ad_target2 != "") {
		if (QI(QCPP_SNE(E(E(G->self)->owner)->ad_target2, QSTR(53418, ""))))
		{
			// ad_trigger_strs(self.owner.ad_target2, self.owner);
			qc::ad_trigger_strs(QI(QF(E(E(G->self)->owner)->ad_target2)), QI(QF(E(G->self)->owner)));
		}
		// };
	}
s523801:
	QCPP_LEAVE(); return;
}

// ad/ad_func_insvolume.qc:238
void ad_func_insvolume_controller_setup ()
{
	QCPP_ENTERF(11090, 2);
	int t1;
	// if (!self.ad_attachment) self.ad_attachment = spawn();
	if (!E(G->self)->ad_attachment)
	{
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 523805, I(OFS_RETURN));
	}
	// self.ad_attachment.owner = self;
	QSETI(E(G->self)->ad_attachment, fld::owner, 523808, G->self);
	// self.ad_attachment.ad_classtype = ad_CT_CONTROL;
	QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 523811, G->MIN_CHARMER_DISTANCE_);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_attachment, fld::movetype, 523814, 0.0f);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_attachment, fld::solid, 523817, 0.0f);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 523821, QV(OFS_RETURN));
	// setorigin(self.ad_attachment, self.oldorigin + '0 0 32');
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->oldorigin + glm::vec3(0.0f, 0.0f, 32.0f));
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_attachment.think = ad_func_insvolume_controller_think;
	QSETI(E(G->self)->ad_attachment, fld::think, 523833, G->ad_func_insvolume_controller_think);
	// self.ad_attachment.nextthink = time + 0.1 + self.delay;
	t1 = QI((G->time + 0.100000001f) + E(G->self)->delay);
	QSETF(E(G->self)->ad_attachment, fld::nextthink, 523839, QF(t1));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_insvolume.qc:260
void ad_func_insidevolume ()
{
	QCPP_ENTERF(11091, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.angles = '0 0 0'; self.movedir = '0 0 0';
	QSETV3(G->self, fld::angles, 523846, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::movedir, 523848, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_classtype = ad_CT_FUNCINSVOLUME;
	QSETF(G->self, fld::ad_classtype, 523850, G->ad_CT_FUNCINSVOLUME);
	// self.ad_nodebuginfo = ad_TRUE;
	QSETF(G->self, fld::ad_nodebuginfo, 523852, G->TRUE_);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.pos1 = self.size * 0.5;
	QSETV3(G->self, fld::pos1, 523861, E(G->self)->size * 0.5f);
	// self.pos2 = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::pos2, 523865, QV(OFS_RETURN));
	// self.dest1 = self.pos2 - self.pos1;
	QSETV3(G->self, fld::dest1, 523870, E(G->self)->pos2 - E(G->self)->pos1);
	// self.dest2 = self.pos2 + self.pos1;
	QSETV3(G->self, fld::dest2, 523875, E(G->self)->pos2 + E(G->self)->pos1);
	// self.health = self.max_health = 0;
	QSETF(G->self, fld::max_health, 523877, 0.0f);
	QSETF(G->self, fld::health, 523879, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 523881, 0.0f);
	// if (self.delay < 0) self.delay = 0;
	if (E(G->self)->delay < 0.0f)
	{
		QSETF(G->self, fld::delay, 523886, 0.0f);
	}
	// self.ad_tno1 = self.ad_tno2 = self.ad_tno3 = self.ad_tno4 = self.ad_tno5 = world;
	QSETI(G->self, fld::ad_tno5, 523888, G->world);
	QSETI(G->self, fld::ad_tno4, 523890, G->world);
	QSETI(G->self, fld::ad_tno3, 523892, G->world);
	QSETI(G->self, fld::ad_tno2, 523894, G->world);
	QSETI(G->self, fld::ad_tno1, 523896, G->world);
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
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 523909, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_insvolume_on;
	QSETI(G->self, fld::ad_estate_on, 523911, G->ad_func_insvolume_on);
	// self.ad_estate_off = ad_func_insvolume_off;
	QSETI(G->self, fld::ad_estate_off, 523913, G->ad_func_insvolume_off);
	// self.touch = ad_func_insvolume_touch;
	QSETI(G->self, fld::touch, 523915, G->ad_func_insvolume_touch);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// else self.ad_estate_on();
	}
	else
	{
		QCALLD(E(G->self)->ad_estate_on);
		// self.think = ad_func_insvolume_controller_setup;
	}
	QSETI(G->self, fld::think, 523926, G->ad_func_insvolume_controller_setup);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 523929, G->time + 0.200000003f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_insvolume_check ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_func_insvolume_check (I(OFS_PARM0));
}
void ad_func_insvolume_add ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_insvolume_add (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_func_insvolume_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_insvolume_touch ();
	QCPP_DONEG();
}
void ad_func_insvolume_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_insvolume_on ();
	QCPP_DONEG();
}
void ad_func_insvolume_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_insvolume_off ();
	QCPP_DONEG();
}
void ad_func_insvolume_controller_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_insvolume_controller_think ();
	QCPP_DONEG();
}
void ad_func_insvolume_controller_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_insvolume_controller_setup ();
	QCPP_DONEG();
}
void ad_func_insidevolume ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_insidevolume ();
	QCPP_DONEG();
}
} // namespace qct
