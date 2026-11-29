// ad_misc_model.cpp -- the game code of QuakeC's ad/ad_misc_model.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int targetname = 91;
constexpr int goalentity = 88;
constexpr int target = 90;
constexpr int dest1 = 505;
constexpr int finalangle = 524;
constexpr int t_length = 500;
constexpr int t_width = 501;
constexpr int dest2 = 508;
constexpr int ad_dest3 = 3055;
constexpr int count = 527;
constexpr int ad_nodebuginfo = 3256;
constexpr int ad_movespeed = 3089;
constexpr int ad_corner_pause = 3308;
constexpr int state = 529;
constexpr int origin = 10;
constexpr int angles_y = 20;
constexpr int angles_x = 19;
constexpr int frame = 30;
constexpr int ad_framestart = 3544;
constexpr int skin = 31;
constexpr int ad_skinstart = 3546;
constexpr int waitmin = 537;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_waitmin3 = 3088;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int spawnflags = 89;
constexpr int alpha = 662;
constexpr int delay = 512;
constexpr int ad_alphastart = 3552;
constexpr int ltime = 7;
constexpr int ad_estate = 3338;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int origin_z = 12;
constexpr int touch = 42;
constexpr int oldorigin = 13;
constexpr int model = 29;
constexpr int sounds = 100;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
constexpr int pos2 = 533;
constexpr int pos2_z = 535;
constexpr int mangle = 497;
constexpr int aflag = 517;
constexpr int ad_frame_box = 3248;
constexpr int pos1_y = 531;
constexpr int pos2_y = 534;
constexpr int speed = 470;
constexpr int lip = 528;
constexpr int ad_frameloop = 3545;
constexpr int ad_skinloop = 3547;
constexpr int ad_rotateloop = 3548;
constexpr int yaw_speed = 86;
constexpr int ad_facevector = 3319;
constexpr int finalangle_z = 526;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int use = 43;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int mdl = 496;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int droptofloor = 30;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int makestatic = 47;
constexpr int traceline = 15;
constexpr int makevectors = 2;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_misc_model.qc:74
float ad_misc_model_turning (float ad_curr_ang, float ad_ideal_ang, float ad_turn_speed)
{
	QCPP_ENTERF(11222, 2);
	float ad_move_ang, ad_ret_ang;
	// ad_curr_ang = rint(ad_curr_ang);
	ad_curr_ang = qbi::rint(ad_curr_ang);
	// if (ad_curr_ang == 0) ad_curr_ang = 360;
	if (ad_curr_ang == 0.0f)
	{
		ad_curr_ang = 360.0f;
	}
	// ad_ideal_ang = rint(ad_ideal_ang);
	ad_ideal_ang = qbi::rint(ad_ideal_ang);
	// if (ad_ideal_ang == 0) ad_ideal_ang = 360;
	if (ad_ideal_ang == 0.0f)
	{
		ad_ideal_ang = 360.0f;
	}
	// if (ad_curr_ang == ad_ideal_ang) return ad_curr_ang;
	if (ad_curr_ang == ad_ideal_ang)
	{
		return QRET(ad_curr_ang);
	}
	// ad_move_ang = ad_ideal_ang - ad_curr_ang;
	ad_move_ang = ad_ideal_ang - ad_curr_ang;
	// if (ad_ideal_ang > ad_curr_ang) {
	if (ad_ideal_ang > ad_curr_ang)
	{
		// if (ad_move_ang >= 180) ad_move_ang = ad_move_ang - 360; }
		if (ad_move_ang >= 180.0f)
		{
			ad_move_ang = ad_move_ang - 360.0f;
		}
		// else {
		// if (ad_move_ang <= -180) ad_move_ang = ad_move_ang + 360; }
	}
	else if (ad_move_ang <= -180.0f)
	{
		ad_move_ang = ad_move_ang + 360.0f;
	}
	// if (ad_move_ang > 0) {
	if (ad_move_ang > 0.0f)
	{
		// if (ad_move_ang > ad_turn_speed) ad_move_ang = ad_turn_speed; }
		if (ad_move_ang > ad_turn_speed)
		{
			ad_move_ang = ad_turn_speed;
		}
		// else {
		// if (ad_move_ang < -ad_turn_speed) ad_move_ang = -ad_turn_speed; }
	}
	else if (ad_move_ang < (0.0f - ad_turn_speed))
	{
		ad_move_ang = 0.0f - ad_turn_speed;
	}
	// ad_ret_ang = ad_anglemod(ad_curr_ang + ad_move_ang);
	ad_ret_ang = qc::ad_anglemod(ad_curr_ang + ad_move_ang);
	// return (ad_ret_ang);
	return QRET(ad_ret_ang);
}

// ad/ad_misc_model.qc:111
void ad_misc_model_findtarget ()
{
	QCPP_ENTERF(11223, 3);
	int t0;
	glm::vec3 v0;
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
	{
		// self.goalentity = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::goalentity, 529582, I(OFS_RETURN));
		// if (self.goalentity.ad_classtype != ad_CT_PATHCORNER) self.target = "";
		if (E(E(G->self)->goalentity)->ad_classtype != G->ad_PARTICLE_STYLE_BLASTBELT)
		{
			QSETI(G->self, fld::target, 529588, QSTR(53418, ""));
			// else {
			// self.dest1 = self.goalentity.origin - self.origin;
		}
		else
		{
			v0 = E(E(G->self)->goalentity)->origin - E(G->self)->origin;
			QSETV3(G->self, fld::dest1, 529595, v0);
			// self.finalangle = ad_vectormod(vectoangles(self.dest1));
			QSETV(OFS_RETURN, qc::ad_vectormod(QBUILTINV(qb::vectoangles, E(G->self)->dest1)));
			QSETV3(G->self, fld::finalangle, 529601, QV(OFS_RETURN));
			// self.t_length = vlen(self.dest1);
			F(OFS_RETURN) = qbi::vlen(E(G->self)->dest1);
			QSETF(G->self, fld::t_length, 529605, F(OFS_RETURN));
			// self.t_width = self.ad_movespeed * self.speed;
			t0 = QI(E(G->self)->ad_movespeed * E(G->self)->speed);
			QSETF(G->self, fld::t_width, 529610, QF(t0));
			// self.dest2 = (normalize(self.dest1) * self.t_length);
			QSETV(OFS_RETURN, qbi::normalize(E(G->self)->dest1));
			v0 = QV(OFS_RETURN) * E(G->self)->t_length;
			QSETV3(G->self, fld::dest2, 529616, v0);
			// self.ad_dest3 = self.dest2 / (self.t_length / self.t_width);
			v0 = E(G->self)->dest2 * (1.0f / (E(G->self)->t_length / E(G->self)->t_width));
			QSETV3(G->self, fld::ad_dest3, 529624, v0);
			// self.count = 0;
			QSETF(G->self, fld::count, 529626, 0.0f);
			// if (self.target == "") self.goalentity = world;
		}
	}
	if (QCPP_SEQ(E(G->self)->target, QSTR(53418, "")))
	{
		QSETI(G->self, fld::goalentity, 529631, G->world);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:142
void ad_misc_model_movetarget ()
{
	QCPP_ENTERF(11224, 4);
	float t0;
	// if (self.count >= self.t_length) {
	if (E(G->self)->count >= E(G->self)->t_length)
	{
		// self.ad_nodebuginfo = ad_TRUE;
		QSETF(G->self, fld::ad_nodebuginfo, 529638, G->TRUE_);
		// ad_trigger_strs(self.goalentity.ad_corner_event, self);
		qc::ad_trigger_strs(QI(QF(E(E(G->self)->goalentity)->ad_corner_event)), G->self);
		// if (self.goalentity.ad_corner_speed > 0)
		if (E(E(G->self)->goalentity)->ad_corner_speed > 0.0f)
		{
			// self.ad_movespeed = self.goalentity.ad_corner_speed;
			QSETF(G->self, fld::ad_movespeed, 529650, E(E(G->self)->goalentity)->ad_corner_speed);
		}
		// if (self.goalentity.wait < 0) self.ad_corner_pause = ad_TRUE;
		if (E(E(G->self)->goalentity)->wait < 0.0f)
		{
			QSETF(G->self, fld::ad_corner_pause, 529656, G->TRUE_);
			// else self.ad_corner_pause = ad_FALSE;
		}
		else
		{
			QSETF(G->self, fld::ad_corner_pause, 529659, 0.0f);
			// self.target = self.goalentity.target;
		}
		QSETI(G->self, fld::target, 529663, E(E(G->self)->goalentity)->target);
		// ad_misc_model_findtarget();
		qc::ad_misc_model_findtarget();
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_ON;
	QSETF(G->self, fld::state, 529667, G->TRUE_);
	// self.count = self.count + self.t_width;
	t0 = E(G->self)->count + E(G->self)->t_width;
	QSETF(G->self, fld::count, 529672, t0);
	// self.origin = self.origin + self.ad_dest3;
	QSETV3(G->self, fld::origin, 529677, E(G->self)->origin + E(G->self)->ad_dest3);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// if (self.ad_faceangle > 0) {
	if (E(G->self)->ad_faceangle > 0.0f)
	{
		// self.angles_y = ad_misc_model_turning(self.angles_y, self.finalangle_y, self.yaw_speed);
		F(OFS_RETURN) = qc::ad_misc_model_turning(E(G->self)->angles.y, E(G->self)->finalangle.y, E(G->self)->yaw_speed);
		QSETF(G->self, fld::angles_y, 529689, F(OFS_RETURN));
		// self.angles_x = ad_misc_model_turning(self.angles_x, self.finalangle_x, self.yaw_speed);
		F(OFS_RETURN) = qc::ad_misc_model_turning(E(G->self)->angles.x, E(G->self)->finalangle.x, E(G->self)->yaw_speed);
		QSETF(G->self, fld::angles_x, 529695, F(OFS_RETURN));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:182
void ad_misc_model_loop ()
{
	QCPP_ENTERF(11225, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.pos1_z == ad_NEGATIVE && self.waitmin != 0) {
	t0 = E(G->self)->pos1.z == G->MGH_HORDE_SQUAD_CAT_ERROR_;
	if (QI(t0))
	{
		t1 = E(G->self)->waitmin != 0.0f;
	}
	if (t0 && t1)
	{
		// self.frame = self.ad_framestart;
		QSETF(G->self, fld::frame, 529711, E(G->self)->ad_framestart);
		// self.ad_framestart = self.ad_framestart + self.lip;
		t0 = E(G->self)->ad_framestart + E(G->self)->lip;
		t1 = QF(QCPP_ADDRESS(G->self, fld::ad_framestart, 529716));
		QCPP_STOREP(QI(t1), QI(t0));
		// if (self.lip > 0 && self.ad_framestart > self.pos1_y)
		if (E(G->self)->lip > 0.0f && E(G->self)->ad_framestart > E(G->self)->pos1.y)
		{
			// self.ad_framestart = self.pos1_x;
			QSETF(G->self, fld::ad_framestart, 529727, E(G->self)->pos1.x);
			// else if (self.lip < 0 && self.ad_framestart < self.pos1_x)
		}
		else
		{
			if (E(G->self)->lip < 0.0f && E(G->self)->ad_framestart < E(G->self)->pos1.x)
			{
				// self.ad_framestart = self.pos1_y;
				QSETF(G->self, fld::ad_framestart, 529739, E(G->self)->pos1.y);
			}
			// if (self.ad_framestart < self.pos1_x || self.ad_framestart > self.pos1_y)
		}
		t1 = E(G->self)->pos1.x;
		t0 = E(G->self)->ad_framestart < t1;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_framestart > E(G->self)->pos1.y;
		}
		if (t0 || t1)
		{
			// self.ad_framestart = self.pos1_x;
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_framestart, 529751));
			QCPP_STOREP(QI(t1), QI(E(G->self)->pos1.x));
		}
		// if (self.pos2_z == ad_NEGATIVE && self.ad_waitmin2 != 0) {
	}
	t0 = E(G->self)->pos2.z == G->MGH_HORDE_SQUAD_CAT_ERROR_;
	if (QI(t0))
	{
		t1 = E(G->self)->ad_waitmin2 != 0.0f;
	}
	if (t0 && t1)
	{
		// self.skin = self.ad_skinstart;
		QSETF(G->self, fld::skin, 529761, E(G->self)->ad_skinstart);
		// self.ad_skinstart = self.ad_skinstart + self.lip;
		t0 = E(G->self)->ad_skinstart + E(G->self)->lip;
		t1 = QF(QCPP_ADDRESS(G->self, fld::ad_skinstart, 529766));
		QCPP_STOREP(QI(t1), QI(t0));
		// if (self.lip > 0 && self.ad_skinstart > self.pos2_y)
		if (E(G->self)->lip > 0.0f && E(G->self)->ad_skinstart > E(G->self)->pos2.y)
		{
			// self.ad_skinstart = self.pos2_x;
			QSETF(G->self, fld::ad_skinstart, 529777, E(G->self)->pos2.x);
			// else if (self.lip < 0 && self.ad_skinstart < self.pos2_x)
		}
		else
		{
			if (E(G->self)->lip < 0.0f && E(G->self)->ad_skinstart < E(G->self)->pos2.x)
			{
				// self.ad_skinstart = self.pos2_y;
				QSETF(G->self, fld::ad_skinstart, 529789, E(G->self)->pos2.y);
			}
			// if (self.ad_skinstart < self.pos2_x || self.ad_skinstart > self.pos2_y)
		}
		t1 = E(G->self)->pos2.x;
		t0 = E(G->self)->ad_skinstart < t1;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_skinstart > E(G->self)->pos2.y;
		}
		if (t0 || t1)
		{
			// self.ad_skinstart = self.pos2_x;
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_skinstart, 529801));
			QCPP_STOREP(QI(t1), QI(E(G->self)->pos2.x));
		}
		// if (!ad_CheckZeroVector(self.ad_rotateangles) && self.ad_waitmin3 != 0) {
	}
	t0 = !qc::ad_CheckZeroVector(E(G->self)->ad_rotateangles);
	if (QI(t0))
	{
		t1 = E(G->self)->ad_waitmin3 != 0.0f;
	}
	if (t0 && t1)
	{
		// self.angles = self.angles + self.ad_rotateangles;
		QSETV3(G->self, fld::angles_x, 529814, E(G->self)->angles + E(G->self)->ad_rotateangles);
		// self.angles = ad_vectormod(self.angles);
		QSETV(OFS_RETURN, qc::ad_vectormod(E(G->self)->angles));
		QSETV3(G->self, fld::angles_x, 529818, QV(OFS_RETURN));
	}
	// if (self.waitmin > 0) self.waitmin = self.waitmin - 1;
	if (E(G->self)->waitmin > 0.0f)
	{
		t1 = QF(QCPP_ADDRESS(G->self, fld::waitmin, 529825));
		QCPP_STOREP(QI(t1), QI(E(G->self)->waitmin - 1.0f));
	}
	// if (self.ad_waitmin2 > 0) self.ad_waitmin2 = self.ad_waitmin2 - 1;
	if (E(G->self)->ad_waitmin2 > 0.0f)
	{
		t1 = QF(QCPP_ADDRESS(G->self, fld::ad_waitmin2, 529832));
		QCPP_STOREP(QI(t1), QI(E(G->self)->ad_waitmin2 - 1.0f));
	}
	// if (self.ad_waitmin3 > 0) self.ad_waitmin3 = self.ad_waitmin3 - 1;
	if (E(G->self)->ad_waitmin3 > 0.0f)
	{
		t1 = QF(QCPP_ADDRESS(G->self, fld::ad_waitmin3, 529839));
		QCPP_STOREP(QI(t1), QI(E(G->self)->ad_waitmin3 - 1.0f));
	}
	// if (self.waitmin == 0 && self.ad_waitmin2 == 0 && self.ad_waitmin3 == 0)
	t0 = E(G->self)->waitmin == 0.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->ad_waitmin2 == 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(G->self)->ad_waitmin3 == 0.0f;
	}
	if (t0 && t1)
	{
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 529852, G->VR_ATT_DAGGER_);
	}
	// if (self.target != "" && self.ad_corner_pause == ad_FALSE) {
	t0 = QCPP_SNE(E(G->self)->target, QSTR(53418, ""));
	if (QI(t0))
	{
		t1 = E(G->self)->ad_corner_pause == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// if (!self.goalentity) ad_misc_model_findtarget();
		if (!E(G->self)->goalentity)
		{
			qc::ad_misc_model_findtarget();
			// else ad_misc_model_movetarget();
		}
		else
		{
			qc::ad_misc_model_movetarget();
			// if (self.ad_corner_pause == ad_FALSE) self.state = ad_STATE_ON;
		}
		if (E(G->self)->ad_corner_pause == G->cVR_OffHand)
		{
			QSETF(G->self, fld::state, 529869, G->TRUE_);
		}
		// if (self.state == ad_STATE_ON) {
	}
	if (E(G->self)->state == G->TRUE_)
	{
		// self.think = ad_misc_model_loop;
		QSETI(G->self, fld::think, 529874, G->ad_misc_model_loop);
		// self.nextthink = time + self.speed;
		QSETF(G->self, fld::nextthink, 529878, G->time + E(G->self)->speed);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:250
void ad_misc_model_use ()
{
	QCPP_ENTERF(11226, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float ad_trigsound, t0;
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) {
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISC_STARTOFF);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
		QSETF(G->self, fld::spawnflags, 529889, t0);
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		QSETF(G->self, fld::spawnflags, 529895, t0);
		// ad_entity_state_on();
		qc::ad_entity_state_on();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_trigsound = ad_FALSE;
	ad_trigsound = G->cVR_OffHand;
	// self.ad_corner_pause = ad_FALSE;
	QSETF(G->self, fld::ad_corner_pause, 529905, 0.0f);
	// if (self.pos1_z == ad_NEGATIVE) {
	if (E(G->self)->pos1.z == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.ad_frameloop == ad_MMLOOP_TOGGLE) {
		if (E(G->self)->ad_frameloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// if (self.state == ad_STATE_ON) {
			if (E(G->self)->state == G->TRUE_)
			{
				// self.waitmin = 0;
				QSETF(G->self, fld::waitmin, 529916, 0.0f);
				// if (self.noise2 != "")
				if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53418, ""))))
				{
					// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
					qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
				}
				// else {
				// self.state = ad_STATE_ON; // Animation active
			}
			else
			{
				QSETF(G->self, fld::state, 529928, G->TRUE_);
				// self.waitmin = -1;  // Constant loop
				QSETF(G->self, fld::waitmin, 529930, -1.0f);
				// if (self.noise1 != "")
				if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53418, ""))))
				{
					// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
					qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
				}
				// else if (self.ad_frameloop == ad_MMLOOP_CONSTANT) {
			}
		}
		else if (E(G->self)->ad_frameloop == G->cVR_OffHand)
		{
			// self.state = ad_STATE_ON; // Animation active
			QSETF(G->self, fld::state, 529945, G->TRUE_);
			// self.waitmin = -1;  // Constant loop
			QSETF(G->self, fld::waitmin, 529947, -1.0f);
			// else if (self.ad_frameloop == ad_MMLOOP_TRIGGER) {
		}
		else if (E(G->self)->ad_frameloop == G->CONTENT_SOLID_)
		{
			// ad_trigsound = ad_TRUE;  // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON; // Animation active
			QSETF(G->self, fld::state, 529954, G->TRUE_);
			// self.waitmin = 1;  // Loop once
			QSETF(G->self, fld::waitmin, 529956, 1.0f);
			// else if (self.ad_frameloop >= 1) {
		}
		else if (E(G->self)->ad_frameloop >= 1.0f)
		{
			// ad_trigsound = ad_TRUE;    // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON;   // Animation active
			QSETF(G->self, fld::state, 529963, G->TRUE_);
			// self.waitmin = self.ad_frameloop; // Loop fixed amount
			t1 = QF(QCPP_ADDRESS(G->self, fld::waitmin, 529966));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_frameloop));
		}
		// if (self.pos2_z == ad_NEGATIVE) {
	}
	if (E(G->self)->pos2.z == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.ad_skinloop == ad_MMLOOP_TOGGLE) {
		if (E(G->self)->ad_skinloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// if (self.state == ad_STATE_ON) {
			if (E(G->self)->state == G->TRUE_)
			{
				// self.ad_waitmin2 = 0;
				QSETF(G->self, fld::ad_waitmin2, 529977, 0.0f);
				// if (self.noise2 != "")
				if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53418, ""))))
				{
					// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
					qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
				}
				// else {
				// self.state = ad_STATE_ON; // Animation active
			}
			else
			{
				QSETF(G->self, fld::state, 529989, G->TRUE_);
				// self.ad_waitmin2 = -1;  // Constant loop
				QSETF(G->self, fld::ad_waitmin2, 529991, -1.0f);
				// if (self.noise1 != "")
				if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53418, ""))))
				{
					// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
					qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
				}
				// else if (self.ad_skinloop == ad_MMLOOP_CONSTANT) {
			}
		}
		else if (E(G->self)->ad_skinloop == G->cVR_OffHand)
		{
			// self.state = ad_STATE_ON; // Animation active
			QSETF(G->self, fld::state, 530006, G->TRUE_);
			// self.ad_waitmin2 = -1;  // Constant loop
			QSETF(G->self, fld::ad_waitmin2, 530008, -1.0f);
			// else if (self.ad_skinloop == ad_MMLOOP_TRIGGER) {
		}
		else if (E(G->self)->ad_skinloop == G->CONTENT_SOLID_)
		{
			// ad_trigsound = ad_TRUE;  // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON; // Animation active
			QSETF(G->self, fld::state, 530015, G->TRUE_);
			// self.ad_waitmin2 = 1;  // Loop once
			QSETF(G->self, fld::ad_waitmin2, 530017, 1.0f);
			// else if (self.ad_skinloop >= 1) {
		}
		else if (E(G->self)->ad_skinloop >= 1.0f)
		{
			// ad_trigsound = ad_TRUE;    // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON;   // Animation active
			QSETF(G->self, fld::state, 530024, G->TRUE_);
			// self.ad_waitmin2 = self.ad_skinloop; // Loop fixed amount
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_waitmin2, 530027));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_skinloop));
		}
		// else {
		// if (self.pos2_z > 0 && self.skin != self.pos2_z)
	}
	else
	{
		t0 = E(G->self)->pos2.z > 0.0f;
		if (QI(t0))
		{
			t1 = E(G->self)->skin != E(G->self)->pos2.z;
		}
		if (t0 && t1)
		{
			// self.skin = self.pos2_z;
			t1 = QF(QCPP_ADDRESS(G->self, fld::skin, 530039));
			QCPP_STOREP(QI(t1), QI(E(G->self)->pos2.z));
		}
		// if (!ad_CheckZeroVector(self.ad_rotateangles)) {
	}
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_rotateangles);
	if (!QI(t0))
	{
		// if (self.ad_rotateloop == ad_MMLOOP_TOGGLE) {
		if (E(G->self)->ad_rotateloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// if (self.state == ad_STATE_ON) {
			if (E(G->self)->state == G->TRUE_)
			{
				// self.ad_waitmin3 = 0;
				QSETF(G->self, fld::ad_waitmin3, 530051, 0.0f);
				// if (self.noise2 != "")
				if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53418, ""))))
				{
					// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
					qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
				}
				// else {
				// self.state = ad_STATE_ON; // Animation active
			}
			else
			{
				QSETF(G->self, fld::state, 530063, G->TRUE_);
				// self.ad_waitmin3 = -1;  // Constant loop
				QSETF(G->self, fld::ad_waitmin3, 530065, -1.0f);
				// if (self.noise1 != "")
				if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53418, ""))))
				{
					// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
					qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
				}
				// else if (self.ad_rotateloop == ad_MMLOOP_CONSTANT) {
			}
		}
		else if (E(G->self)->ad_rotateloop == G->cVR_OffHand)
		{
			// self.state = ad_STATE_ON; // Animation active
			QSETF(G->self, fld::state, 530080, G->TRUE_);
			// self.ad_waitmin3 = -1;  // Constant loop
			QSETF(G->self, fld::ad_waitmin3, 530082, -1.0f);
			// else if (self.ad_rotateloop == ad_MMLOOP_TRIGGER) {
		}
		else if (E(G->self)->ad_rotateloop == G->CONTENT_SOLID_)
		{
			// ad_trigsound = ad_TRUE;  // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON; // Animation active
			QSETF(G->self, fld::state, 530089, G->TRUE_);
			// self.ad_waitmin3 = 1;  // Loop once
			QSETF(G->self, fld::ad_waitmin3, 530091, 1.0f);
			// else if (self.ad_rotateloop >= 1) {
		}
		else if (E(G->self)->ad_rotateloop >= 1.0f)
		{
			// ad_trigsound = ad_TRUE;    // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON;   // Animation active
			QSETF(G->self, fld::state, 530098, G->TRUE_);
			// self.ad_waitmin3 = self.ad_rotateloop;// Loop fixed amount
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_waitmin3, 530101));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_rotateloop));
		}
		// if (self.yaw_speed > 0 && self.state == ad_STATE_OFF)
	}
	if (E(G->self)->yaw_speed > 0.0f && E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		QSETF(G->self, fld::state, 530110, G->TRUE_);
	}
	// if (ad_trigsound == ad_TRUE && self.noise != "")
	if (ad_trigsound == G->TRUE_ && QCPP_SNE(E(G->self)->noise, QSTR(53418, "")))
	{
		// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// if (self.state == ad_STATE_ON) ad_misc_model_loop();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_misc_model_loop();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:404
void ad_misc_model_fade ()
{
	QCPP_ENTERF(11227, 12);
	int t1;
	// self.owner.alpha = (time - self.owner.ltime) / self.ad_alphastart;
	t1 = QI((G->time - E(E(G->self)->owner)->ltime) / E(G->self)->ad_alphastart);
	QSETF(E(G->self)->owner, fld::alpha, 530135, QF(t1));
	// if (self.owner.alpha > 1) self.owner.alpha = 1;
	if (E(E(G->self)->owner)->alpha > 1.0f)
	{
		QSETF(E(G->self)->owner, fld::alpha, 530142, 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.nextthink = time + ad_FADEMODEL_TIME;
	QSETF(G->self, fld::nextthink, 530146, G->time + G->ad_FADEMODEL_TIME);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:415
void ad_misc_model_loopreset ()
{
	QCPP_ENTERF(11228, 7);
	// self.waitmin = self.ad_waitmin2 = self.ad_waitmin3 = 0;
	QSETF(G->self, fld::ad_waitmin3, 530149, 0.0f);
	QSETF(G->self, fld::ad_waitmin2, 530151, 0.0f);
	QSETF(G->self, fld::waitmin, 530153, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:422
void ad_misc_model_on ()
{
	QCPP_ENTERF(11229, 4);
	float ad_checkanim, t0;
	// if (self.spawnflags & ad_MISC_MOVEMENT)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// ad_spawn_marker(self.origin+'0 0 16', 3);
		qc::ad_spawn_marker(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f), 3.0f);
	}
	// if (self.delay > 0) {
	if (E(G->self)->delay > 0.0f)
	{
		// self.think = ad_misc_model_on;
		QSETI(G->self, fld::think, 530167, G->ad_misc_model_on);
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 530171, G->time + E(G->self)->delay);
		// self.delay = 0;
		QSETF(G->self, fld::delay, 530173, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_alphastart >= 1 && self.ad_attachment) {
	if ((E(G->self)->ad_alphastart >= 1.0f) && QF(E(G->self)->ad_attachment))
	{
		// self.alpha = 0.01;  // Starting value (can't be zero)
		QSETF(G->self, fld::alpha, 530181, 0.00999999978f);
		// self.ad_attachment.think = ad_misc_model_fade;
		QSETI(E(G->self)->ad_attachment, fld::think, 530184, G->ad_misc_model_fade);
		// self.ad_attachment.nextthink = time + 0.01;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 530188, G->time + 0.00999999978f);
		// self.ad_attachment.ad_alphastart = self.ad_alphastart;
		QSETF(E(G->self)->ad_attachment, fld::ad_alphastart, 530192, E(G->self)->ad_alphastart);
		// self.ltime = time;  // Setup local timer
		QSETF(G->self, fld::ltime, 530194, G->time);
		// self.ad_alphastart = 0; // Only ONCE
		QSETF(G->self, fld::ad_alphastart, 530196, 0.0f);
	}
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 530198, G->TRUE_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// if (self.spawnflags & ad_MISC_COLLISION) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.solid = ad_SOLID_BBOX;
		QSETF(G->self, fld::solid, 530207, G->VR_ATT_DAGGER_);
		// if (ad_CheckZeroVector(self.ad_bbmins)) {
		t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f;
		if (QI(t0))
		{
			// setsize (self, self.mins , self.maxs);
			QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
			// else setsize (self, self.ad_bbmins , self.ad_bbmaxs);
		}
		else
		{
			QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
			// else setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
	}
	else
	{
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// setorigin(self, self.oldorigin + self.view_ofs);
	}
	QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin + E(G->self)->view_ofs);
	// if (self.spawnflags & ad_MISC_MOVEMENT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_TOSS;
		QSETF(G->self, fld::movetype, 530237, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.solid = ad_SOLID_TRIGGER;
		QSETF(G->self, fld::solid, 530239, G->TRUE_);
		// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 530245, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.origin_z = self.origin_z + 6;
		QSETF(G->self, fld::origin_z, 530249, E(G->self)->origin.z + 6.0f);
		// if (!droptofloor()) {
		t0 = QBUILTINF(qb::droptofloor);
		if (!QI(t0))
		{
			// dprint ("\n\b[Model]\b "); dprint (self.mdl);
			QBUILTIN(qb::dprint, QSTR(68484, "\n....... "));
			QBUILTIN(qb::dprint, QF(E(G->self)->mdl));
			// dprint (" stuck at ("); dprint (vtos(self.origin)); dprint (")\n");
			QBUILTIN(qb::dprint, QSTR(68090, " stuck at ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
			QBUILTIN(qb::dprint, QSTR(62824, ")\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.touch = ad_SUB_Null;
		QSETI(G->self, fld::touch, 530272, G->ad_SUB_Null);
		// self.oldorigin = self.origin;
		QSETV3(G->self, fld::oldorigin, 530275, E(G->self)->origin);
	}
	// ad_misc_model_loopreset();
	qc::ad_misc_model_loopreset();
	// ad_checkanim = ad_FALSE;
	ad_checkanim = G->cVR_OffHand;
	// if (self.spawnflags & ad_MISC_MDLSETUP) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISC_MDLSETUP);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		QSETF(G->self, fld::spawnflags, 530287, t0);
		// if (self.state == ad_STATE_ON) {
		if (E(G->self)->state == G->TRUE_)
		{
			// ad_checkanim = ad_TRUE;
			ad_checkanim = G->TRUE_;
			// if (self.ad_frameloop == ad_MMLOOP_TOGGLE) self.state = ad_STATE_OFF;
			if (E(G->self)->ad_frameloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				QSETF(G->self, fld::state, 530296, G->VR_ATT_DAGGER_);
				// else if (self.ad_skinloop == ad_MMLOOP_TOGGLE) self.state = ad_STATE_OFF;
			}
			else if (E(G->self)->ad_skinloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				QSETF(G->self, fld::state, 530302, G->VR_ATT_DAGGER_);
				// else if (self.ad_rotateloop == ad_MMLOOP_TOGGLE) self.state = ad_STATE_OFF;
			}
			else if (E(G->self)->ad_rotateloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				QSETF(G->self, fld::state, 530308, G->VR_ATT_DAGGER_);
			}
			// else if (self.aflag == ad_TRUE) ad_checkanim = ad_TRUE;
		}
	}
	else if (E(G->self)->aflag == G->TRUE_)
	{
		ad_checkanim = G->TRUE_;
	}
	// if (self.yaw_speed > 0) ad_checkanim = ad_TRUE;
	if (E(G->self)->yaw_speed > 0.0f)
	{
		ad_checkanim = G->TRUE_;
	}
	// if (ad_checkanim == ad_TRUE) ad_misc_model_use();
	if (ad_checkanim == G->TRUE_)
	{
		qc::ad_misc_model_use();
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.pos1_z < 0) self.frame = self.pos1_x;
	if (E(G->self)->pos1.z < 0.0f)
	{
		QSETF(G->self, fld::frame, 530327, E(G->self)->pos1.x);
		// else self.frame = self.pos1_z;
	}
	else
	{
		QSETF(G->self, fld::frame, 530331, E(G->self)->pos1.z);
		// if (self.pos2_z < 0) self.skin = self.pos2_x;
	}
	if (E(G->self)->pos2.z < 0.0f)
	{
		QSETF(G->self, fld::skin, 530337, E(G->self)->pos2.x);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.skin = self.pos2_z;
	QSETF(G->self, fld::skin, 530341, E(G->self)->pos2.z);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:525
void ad_misc_model_off ()
{
	QCPP_ENTERF(11230, 5);
	int t0;
	// self.ad_estate = ad_ESTATE_OFF;    // Switch off entity
	QSETF(G->self, fld::ad_estate, 530344, G->VR_ATT_DAGGER_);
	// self.state = ad_STATE_OFF;     // Switch off animations
	QSETF(G->self, fld::state, 530346, G->VR_ATT_DAGGER_);
	// ad_misc_model_loopreset();     // Reset loop counter
	qc::ad_misc_model_loopreset();
	// self.model = ad_string_null;    // hide bmodel surface
	QSETI(G->self, fld::model, 530349, G->ad_string_null);
	// self.movetype = ad_MOVETYPE_NONE;   // Create baseline
	QSETF(G->self, fld::movetype, 530351, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 530353, 0.0f);
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 530355, 0.0f);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISC_MDLSETUP);
	t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	QSETF(G->self, fld::spawnflags, 530361, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:540
float ad_misc_model_CheckRange (float ad_minrange, float ad_maxrange, float ad_checker)
{
	QCPP_ENTERF(11231, 2);
	float ad_retrange;
	// if (ad_minrange == ad_maxrange) return ad_minrange;
	if (ad_minrange == ad_maxrange)
	{
		return QRET(ad_minrange);
	}
	// if (ad_maxrange < ad_minrange) return ad_maxrange;
	if (ad_maxrange < ad_minrange)
	{
		return QRET(ad_maxrange);
	}
	// if (ad_checker < ad_minrange) ad_retrange = ad_minrange;
	if (ad_checker < ad_minrange)
	{
		ad_retrange = ad_minrange;
		// return ad_retrange;
		return QRET(ad_retrange);
	}
	// else if (ad_checker > ad_maxrange) ad_retrange = ad_maxrange;
	if (ad_checker > ad_maxrange)
	{
		ad_retrange = ad_maxrange;
		// return ad_retrange;
		return QRET(ad_retrange);
	}
	// else ad_retrange = ad_checker;
	ad_retrange = ad_checker;
	// return ad_retrange;
	return QRET(ad_retrange);
}

// ad/ad_misc_model.qc:557
float ad_misc_model_RandomRange (float ad_minrange, float ad_maxrange)
{
	QCPP_ENTERF(11232, 2);
	float ad_fullrange, ad_retrange, t0;
	// if (ad_minrange == ad_maxrange) return ad_minrange;
	if (ad_minrange == ad_maxrange)
	{
		return QRET(ad_minrange);
	}
	// if (ad_maxrange < ad_minrange) return ad_maxrange;
	if (ad_maxrange < ad_minrange)
	{
		return QRET(ad_maxrange);
	}
	// ad_fullrange = ad_maxrange - ad_minrange;
	ad_fullrange = ad_maxrange - ad_minrange;
	// ad_retrange = ad_minrange + (random() * ad_fullrange);
	t0 = qbi::random() * ad_fullrange;
	ad_retrange = ad_minrange + t0;
	// ad_retrange = rint(fabs(ad_retrange));
	ad_retrange = qbi::rint(qbi::fabs(ad_retrange));
	// if (ad_retrange < ad_minrange) ad_retrange = ad_minrange;
	if (ad_retrange < ad_minrange)
	{
		ad_retrange = ad_minrange;
		// return ad_retrange;
		return QRET(ad_retrange);
	}
	// else if (ad_retrange > ad_maxrange) ad_retrange = ad_maxrange;
	if (ad_retrange > ad_maxrange)
	{
		ad_retrange = ad_maxrange;
	}
	// return ad_retrange;
	return QRET(ad_retrange);
}

// ad/ad_misc_model.qc:577
void ad_misc_model ()
{
	QCPP_ENTERF(11233, 3);
	int t1 = I(86457); // (read before written on a path: the VM's slot)
	int t0;
	// if (!self.mdl) {
	if (QCPP_SNOT(E(G->self)->mdl))
	{
		// dprint("\b[MISCMDL]\b Missing model to load\n");
		QBUILTIN(qb::dprint, QSTR(68485, "......... Missing model to load\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.sounds == 0) self.sounds = 5;
	if (E(G->self)->sounds == 0.0f)
	{
		QSETF(G->self, fld::sounds, 530417, 5.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds();
	// if (self.ad_locksounds == 1) {
	if (E(G->self)->ad_locksounds == 1.0f)
	{
		// self.noise1 = "misc/laseron.wav";
		QSETI(G->self, fld::noise1, 530423, QSTR(68370, "misc/laseron.wav"));
		// self.noise2 = "misc/laseroff.wav";
		QSETI(G->self, fld::noise2, 530425, QSTR(68369, "misc/laseroff.wav"));
		// else if (self.ad_locksounds == 2) {
	}
	else if (E(G->self)->ad_locksounds == 2.0f)
	{
		// self.noise1 = "ambience/power_on.wav";
		QSETI(G->self, fld::noise1, 530431, QSTR(68371, "ambience/power_on.wav"));
		// self.noise2 = "ambience/power_off.wav";
		QSETI(G->self, fld::noise2, 530433, QSTR(68372, "ambience/power_off.wav"));
	}
	// if (self.noise1 != "") precache_sound(self.noise1);
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	}
	// if (self.noise2 != "") precache_sound(self.noise2);
	if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_MISCMODEL;
	QSETF(G->self, fld::ad_classtype, 530447, G->ad_CT_MISCMODEL);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 530449, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	QSETF(G->self, fld::solid, 530451, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 530453, 0.0f);
	// self.oldorigin = self.origin;  // Store for later
	QSETV3(G->self, fld::oldorigin, 530456, E(G->self)->origin);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 530458, G->VR_ATT_DAGGER_);
	// if (self.state == 0) self.state = ad_STATE_ON;
	if (E(G->self)->state == 0.0f)
	{
		QSETF(G->self, fld::state, 530463, G->TRUE_);
		// else self.state = ad_STATE_OFF;
	}
	else
	{
		QSETF(G->self, fld::state, 530466, G->VR_ATT_DAGGER_);
		// if (self.frame > 0) { self.pos1 = '0 0 0'; self.pos1_z = self.frame; }
	}
	if (E(G->self)->frame > 0.0f)
	{
		QSETV3(G->self, fld::pos1, 530471, glm::vec3(0.0f, 0.0f, 0.0f));
		t1 = QCPP_ADDRESS(G->self, fld::pos1_z, 530474);
		QCPP_STOREP(t1, QI(E(G->self)->frame));
	}
	// if (self.skin > 0) { self.pos2 = '0 0 0'; self.pos2_z = self.skin; }
	if (E(G->self)->skin > 0.0f)
	{
		QSETV3(G->self, fld::pos2, 530479, glm::vec3(0.0f, 0.0f, 0.0f));
		t1 = QCPP_ADDRESS(G->self, fld::pos2_z, 530482);
		QCPP_STOREP(t1, QI(E(G->self)->skin));
	}
	// if (!ad_CheckZeroVector(self.mangle))
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->mangle));
	if (!t0)
	{
		// self.angles = self.mangle;
		QSETV3(G->self, fld::angles_x, 530489, E(G->self)->mangle);
	}
	// if (self.angles_y < 0 || self.ideal_yaw > 0)
	t0 = QI(E(G->self)->angles.y < 0.0f);
	if (!t0)
	{
		t1 = QI(E(G->self)->ideal_yaw > 0.0f);
	}
	if (QF(t0) || QF(t1))
	{
		// self.angles_y = rint(random()*360);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
		QSETF(G->self, fld::angles_y, 530501, F(OFS_RETURN));
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 530504, E(G->self)->angles);
	// if (world.model == "maps/ad_sepulcher.bsp") {
	if (QCPP_SEQ(E(G->world)->model, QSTR(68486, "maps/ad_sepulcher.bsp")))
	{
		// if (ad_engine == ad_ENG_DPEXT && ad_ext_ftepart == ad_FALSE)
		if ((G->ad_engine == G->VR_ATT_DAGGER_) && (G->ad_ext_ftepart == G->cVR_OffHand))
		{
			// { remove(self); return; }
			QBUILTIN(qb::remove, G->self);
			QCPP_LEAVE(); return;
		}
		// if (ad_engine == ad_ENG_FITZ) { remove(self); return; }
		if (G->ad_engine == G->TRUE_)
		{
			QBUILTIN(qb::remove, G->self);
			QCPP_LEAVE(); return;
		}
		// if (self.spawnflags & ad_ENT_SPNSTATIC) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// if (self.pos1_z < 0) self.frame = self.pos1_x;
		if (E(G->self)->pos1.z < 0.0f)
		{
			QSETF(G->self, fld::frame, 530532, E(G->self)->pos1.x);
			// else self.frame = self.pos1_z;
		}
		else
		{
			QSETF(G->self, fld::frame, 530536, E(G->self)->pos1.z);
			// if (self.pos2_z < 0) self.frame = self.pos2_x;
		}
		if (E(G->self)->pos2.z < 0.0f)
		{
			QSETF(G->self, fld::frame, 530542, E(G->self)->pos2.x);
			// else self.skin = self.pos2_z;
		}
		else
		{
			QSETF(G->self, fld::skin, 530546, E(G->self)->pos2.z);
			// makestatic(self);
		}
		QBUILTIN(qb::makestatic, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.aflag = ad_FALSE;
	QSETF(G->self, fld::aflag, 530551, 0.0f);
	// if (self.pos1_x != self.pos1_y) {
	if (E(G->self)->pos1.x != E(G->self)->pos1.y)
	{
		// if (self.pos1_x > self.pos1_y) {
		if (E(G->self)->pos1.x > E(G->self)->pos1.y)
		{
			// self.ad_frame_box = self.pos1_x;
			QSETF(G->self, fld::ad_frame_box, 530562, E(G->self)->pos1.x);
			// self.pos1_x = self.pos1_y;
			QSETF(G->self, fld::pos1, 530565, E(G->self)->pos1.y);
			// self.pos1_y = self.ad_frame_box;
			QSETF(G->self, fld::pos1_y, 530568, E(G->self)->ad_frame_box);
		}
		// if (self.pos1_z == 0) {
		if (E(G->self)->pos1.z == 0.0f)
		{
			// if (self.pos1_x < 0) self.pos1_x = 0;
			if (E(G->self)->pos1.x < 0.0f)
			{
				QSETF(G->self, fld::pos1, 530576, 0.0f);
			}
			// self.pos1_z = ad_misc_model_RandomRange(self.pos1_x, self.pos1_y);
			F(OFS_RETURN) = qc::ad_misc_model_RandomRange(E(G->self)->pos1.x, E(G->self)->pos1.y);
			QSETF(G->self, fld::pos1_z, 530581, F(OFS_RETURN));
			// else {
			// self.pos1_z = ad_NEGATIVE;
		}
		else
		{
			QSETF(G->self, fld::pos1_z, 530584, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// self.aflag = ad_TRUE;
			QSETF(G->self, fld::aflag, 530586, G->TRUE_);
			// if (self.ad_framestart == 0) self.ad_framestart = self.pos1_x;
			if (E(G->self)->ad_framestart == 0.0f)
			{
				QSETF(G->self, fld::ad_framestart, 530592, E(G->self)->pos1.x);
				// else if (self.ad_framestart < 0)
			}
			else if (E(G->self)->ad_framestart < 0.0f)
			{
				// self.ad_framestart = ad_misc_model_RandomRange(self.pos1_x, self.pos1_y);
				F(OFS_RETURN) = qc::ad_misc_model_RandomRange(E(G->self)->pos1.x, E(G->self)->pos1.y);
				QSETF(G->self, fld::ad_framestart, 530601, F(OFS_RETURN));
				// else self.ad_framestart = ad_misc_model_CheckRange(self.pos1_x, self.pos1_y, self.ad_framestart);
			}
			else
			{
				F(OFS_RETURN) = qc::ad_misc_model_CheckRange(E(G->self)->pos1.x, E(G->self)->pos1.y, E(G->self)->ad_framestart);
				QSETF(G->self, fld::ad_framestart, 530608, F(OFS_RETURN));
				// else {
				// if (self.pos1_z < 1) self.pos1 = '0 0 0';
			}
		}
	}
	else if (E(G->self)->pos1.z < 1.0f)
	{
		QSETV3(G->self, fld::pos1, 530614, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if (self.pos2_x != self.pos2_y) {
	if (E(G->self)->pos2.x != E(G->self)->pos2.y)
	{
		// if (self.pos2_x > self.pos2_y) {
		if (E(G->self)->pos2.x > E(G->self)->pos2.y)
		{
			// self.ad_frame_box = self.pos2_x;
			QSETF(G->self, fld::ad_frame_box, 530625, E(G->self)->pos2.x);
			// self.pos2_x = self.pos2_y;
			QSETF(G->self, fld::pos2, 530628, E(G->self)->pos2.y);
			// self.pos2_y = self.ad_frame_box;
			QSETF(G->self, fld::pos2_y, 530631, E(G->self)->ad_frame_box);
		}
		// if (self.pos2_z == 0) {
		if (E(G->self)->pos2.z == 0.0f)
		{
			// if (self.pos2_x < 0) self.pos2_x = 0;
			if (E(G->self)->pos2.x < 0.0f)
			{
				QSETF(G->self, fld::pos2, 530639, 0.0f);
			}
			// self.pos2_z = ad_misc_model_RandomRange(self.pos2_x, self.pos2_y);
			F(OFS_RETURN) = qc::ad_misc_model_RandomRange(E(G->self)->pos2.x, E(G->self)->pos2.y);
			QSETF(G->self, fld::pos2_z, 530644, F(OFS_RETURN));
			// else {
			// self.pos2_z = ad_NEGATIVE;
		}
		else
		{
			QSETF(G->self, fld::pos2_z, 530647, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// self.aflag = ad_TRUE;
			QSETF(G->self, fld::aflag, 530649, G->TRUE_);
			// if (self.ad_skinstart == 0) self.ad_skinstart = self.pos2_x;
			if (E(G->self)->ad_skinstart == 0.0f)
			{
				QSETF(G->self, fld::ad_skinstart, 530655, E(G->self)->pos2.x);
				// else if (self.ad_skinstart < 0)
			}
			else if (E(G->self)->ad_skinstart < 0.0f)
			{
				// self.ad_skinstart = ad_misc_model_RandomRange(self.pos2_x, self.pos2_y);
				F(OFS_RETURN) = qc::ad_misc_model_RandomRange(E(G->self)->pos2.x, E(G->self)->pos2.y);
				QSETF(G->self, fld::ad_skinstart, 530664, F(OFS_RETURN));
				// else self.ad_skinstart = ad_misc_model_CheckRange(self.pos2_x, self.pos2_y, self.ad_skinstart);
			}
			else
			{
				F(OFS_RETURN) = qc::ad_misc_model_CheckRange(E(G->self)->pos2.x, E(G->self)->pos2.y, E(G->self)->ad_skinstart);
				QSETF(G->self, fld::ad_skinstart, 530671, F(OFS_RETURN));
				// else {
				// if (self.pos2_z < 1) self.pos2 = '0 0 0';
			}
		}
	}
	else if (E(G->self)->pos2.z < 1.0f)
	{
		QSETV3(G->self, fld::pos2, 530677, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if (!ad_CheckZeroVector(self.ad_rotateangles)) self.aflag = ad_TRUE;
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_rotateangles));
	if (!t0)
	{
		QSETF(G->self, fld::aflag, 530683, G->TRUE_);
	}
	// if (self.aflag == ad_TRUE) {
	if (E(G->self)->aflag == G->TRUE_)
	{
		// if (self.speed < 0.05) self.speed = 0.1;
		if (E(G->self)->speed < 0.0500000007f)
		{
			QSETF(G->self, fld::speed, 530691, 0.100000001f);
		}
		// if (self.lip <= -2) self.lip = -2;   // Randomly pick
		if (E(G->self)->lip <= -2.0f)
		{
			QSETF(G->self, fld::lip, 530696, -2.0f);
			// else if (self.lip >= 0) self.lip = ad_TRUE; // Def = forward (1)
		}
		else if (E(G->self)->lip >= 0.0f)
		{
			QSETF(G->self, fld::lip, 530702, G->TRUE_);
		}
		// if (self.lip == -2) {
		if (E(G->self)->lip == -2.0f)
		{
			// if (random() < 0.5) self.lip = ad_NEGATIVE;
			t0 = QI(qbi::random() < 0.5f);
			if (t0)
			{
				QSETF(G->self, fld::lip, 530710, G->MGH_HORDE_SQUAD_CAT_ERROR_);
				// else self.lip = ad_TRUE;
			}
			else
			{
				QSETF(G->self, fld::lip, 530713, G->TRUE_);
				// self.spawnflags = self.spawnflags | ad_MISC_MDLSETUP;
			}
		}
		QSETF(G->self, fld::spawnflags, 530717, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// if (self.ad_frameloop < -2) self.ad_frameloop = ad_MMLOOP_CONSTANT;
		if (E(G->self)->ad_frameloop < -2.0f)
		{
			QSETF(G->self, fld::ad_frameloop, 530722, 0.0f);
			// else self.ad_frameloop = rint(self.ad_frameloop);
		}
		else
		{
			F(OFS_RETURN) = qbi::rint(E(G->self)->ad_frameloop);
			QSETF(G->self, fld::ad_frameloop, 530727, F(OFS_RETURN));
			// if (self.ad_skinloop < -2) self.ad_skinloop = ad_MMLOOP_CONSTANT;
		}
		if (E(G->self)->ad_skinloop < -2.0f)
		{
			QSETF(G->self, fld::ad_skinloop, 530732, 0.0f);
			// else self.ad_skinloop = rint(self.ad_skinloop);
		}
		else
		{
			F(OFS_RETURN) = qbi::rint(E(G->self)->ad_skinloop);
			QSETF(G->self, fld::ad_skinloop, 530737, F(OFS_RETURN));
			// if (self.ad_rotateloop < -2) self.ad_rotateloop = ad_MMLOOP_CONSTANT;
		}
		if (E(G->self)->ad_rotateloop < -2.0f)
		{
			QSETF(G->self, fld::ad_rotateloop, 530742, 0.0f);
			// else self.ad_rotateloop = rint(self.ad_rotateloop);
		}
		else
		{
			F(OFS_RETURN) = qbi::rint(E(G->self)->ad_rotateloop);
			QSETF(G->self, fld::ad_rotateloop, 530747, F(OFS_RETURN));
			// self.frame = self.ad_framestart;
		}
		QSETF(G->self, fld::frame, 530750, E(G->self)->ad_framestart);
		// self.skin = self.ad_skinstart;
		QSETF(G->self, fld::skin, 530753, E(G->self)->ad_skinstart);
	}
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
	{
		// if (self.yaw_speed < 1) self.yaw_speed = 15;
		if (E(G->self)->yaw_speed < 1.0f)
		{
			QSETF(G->self, fld::yaw_speed, 530761, 15.0f);
		}
		// if (self.ad_movespeed < 1) self.ad_movespeed = 50;
		if (E(G->self)->ad_movespeed < 1.0f)
		{
			QSETF(G->self, fld::ad_movespeed, 530766, 50.0f);
		}
		// self.delay = 0.1;
		QSETF(G->self, fld::delay, 530768, 0.100000001f);
		// if (self.speed < 0.05) self.speed = 0.1;
		if (E(G->self)->speed < 0.0500000007f)
		{
			QSETF(G->self, fld::speed, 530773, 0.100000001f);
		}
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISC_MOVEMENT);
		t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		QSETF(G->self, fld::spawnflags, 530779, QF(t0));
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_SPNSTATIC);
		t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_));
		QSETF(G->self, fld::spawnflags, 530785, QF(t0));
		// else self.yaw_speed = 0;
	}
	else
	{
		QSETF(G->self, fld::yaw_speed, 530788, 0.0f);
		// if (self.spawnflags & ad_MISC_MOVEMENT) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_SPNSTATIC);
		t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_));
		QSETF(G->self, fld::spawnflags, 530798, QF(t0));
		// if (self.delay <= 0) self.delay = 0.2;
		if (E(G->self)->delay <= 0.0f)
		{
			QSETF(G->self, fld::delay, 530803, 0.200000003f);
		}
		// if (self.spawnflags & ad_MISC_DROPTOFLOOR) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_TOSS;
		QSETF(G->self, fld::movetype, 530809, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.solid = ad_SOLID_BBOX;
		QSETF(G->self, fld::solid, 530811, G->VR_ATT_DAGGER_);
		// setmodel(self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// if (ad_CheckZeroVector(self.ad_bbmins)) {
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
		if (t0)
		{
			// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// else setsize (self, self.ad_bbmins , self.ad_bbmaxs);
		}
		else
		{
			QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
			// self.velocity = '0 0 0';
		}
		QSETV3(G->self, fld::velocity, 530829, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (ad_CheckZeroVector(self.ad_facevector)) self.ad_facevector = '-90 0 0';
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_facevector) != 0.0f);
		if (t0)
		{
			QSETV3(G->self, fld::ad_facevector, 530835, glm::vec3(-90.0f, 0.0f, 0.0f));
		}
		// traceline(self.origin, self.origin-'0 0 1024', ad_FALSE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 1024.0f), G->cVR_OffHand, G->self);
		// self.origin_z = self.origin_z + 6;
		QSETF(G->self, fld::origin_z, 530846, E(G->self)->origin.z + 6.0f);
		// droptofloor();
		QBUILTIN(qb::droptofloor);
		// self.oldorigin = self.origin;
		QSETV3(G->self, fld::oldorigin, 530850, E(G->self)->origin);
		// if (self.ad_normalangle > 0) {
		if (E(G->self)->ad_normalangle > 0.0f)
		{
			// self.finalangle = vectoangles(trace_plane_normal);
			QBUILTIN(qb::vectoangles, G->trace_plane_normal);
			QSETV3(G->self, fld::finalangle, 530857, QV(OFS_RETURN));
			// self.finalangle_z = ad_anglemod(self.angles_y+180);
			F(OFS_RETURN) = qc::ad_anglemod(E(G->self)->angles.y + 180.0f);
			QSETF(G->self, fld::finalangle_z, 530862, F(OFS_RETURN));
			// self.finalangle_x = -self.finalangle_x;
			QSETF(G->self, fld::finalangle, 530866, 0.0f - E(G->self)->finalangle.x);
			// makevectors(self.finalangle);
			QBUILTIN(qb::makevectors, E(G->self)->finalangle);
			// self.angles = vectoangles(v_up);
			QBUILTIN(qb::vectoangles, G->v_up);
			QSETV3(G->self, fld::angles_x, 530872, QV(OFS_RETURN));
		}
		// if (self.ad_alphastart >= 1) {
	}
	if (E(G->self)->ad_alphastart >= 1.0f)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 530878, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 530881, G->self);
		// self.ad_attachment.origin = self.origin;
		QSETV3(E(G->self)->ad_attachment, fld::origin, 530885, E(G->self)->origin);
		// self.alpha = 0.01;
		QSETF(G->self, fld::alpha, 530887, 0.00999999978f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 530892, G->ad_entity_state_use);
	}
	// if (self.aflag == ad_TRUE) self.ad_estate_use = ad_misc_model_use;
	if (E(G->self)->aflag == G->TRUE_)
	{
		QSETI(G->self, fld::ad_estate_use, 530897, G->ad_misc_model_use);
	}
	// self.ad_estate_on = ad_misc_model_on;
	QSETI(G->self, fld::ad_estate_on, 530899, G->ad_misc_model_on);
	// self.ad_estate_off = ad_misc_model_off;
	QSETI(G->self, fld::ad_estate_off, 530901, G->ad_misc_model_off);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:854
void ad_misc_gtkmodel ()
{
	QCPP_ENTERF(11234, 1);
	// void() ad_misc_gtkmodel = { ad_misc_model(); };
	QCPP_CALL(530911, 0, qct::ad_misc_model);
	QCPP_LEAVE(); return;
}

// ad/ad_misc_model.qc:856
void ad_mapobject_custom ()
{
	QCPP_ENTERF(11235, 4);
	// void() ad_mapobject_custom = { self.mdl = self.model; ad_misc_model(); };
	QSETI(G->self, fld::mdl, 530914, E(G->self)->model);
	qc::ad_misc_model();
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_misc_model_turning ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_misc_model_turning (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void ad_misc_model_findtarget ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_model_findtarget ();
	QCPP_DONEG();
}
void ad_misc_model_movetarget ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_model_movetarget ();
	QCPP_DONEG();
}
void ad_misc_model_loop ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_model_loop ();
	QCPP_DONEG();
}
void ad_misc_model_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_model_use ();
	QCPP_DONEG();
}
void ad_misc_model_fade ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_model_fade ();
	QCPP_DONEG();
}
void ad_misc_model_loopreset ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_model_loopreset ();
	QCPP_DONEG();
}
void ad_misc_model_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_model_on ();
	QCPP_DONEG();
}
void ad_misc_model_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_model_off ();
	QCPP_DONEG();
}
void ad_misc_model_CheckRange ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_misc_model_CheckRange (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void ad_misc_model_RandomRange ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_misc_model_RandomRange (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_misc_model ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_model ();
	QCPP_DONEG();
}
void ad_misc_gtkmodel ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_gtkmodel ();
	QCPP_DONEG();
}
void ad_mapobject_custom ()
{
	float *const qg = qcvm->globals;
	qc::ad_mapobject_custom ();
	QCPP_DONEG();
}
} // namespace qct
