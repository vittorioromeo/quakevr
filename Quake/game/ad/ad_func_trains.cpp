// ad_func_trains.cpp -- the game code of QuakeC's ad/ad_func_trains.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int avelocity = 22;
constexpr int velocity = 16;
constexpr int state = 529;
constexpr int angles = 19;
constexpr int wait = 511;
constexpr int delay = 512;
constexpr int ad_direction = 3305;
constexpr int ltime = 7;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int goalentity = 88;
constexpr int target = 90;
constexpr int ad_oldenemy = 3030;
constexpr int targetname = 91;
constexpr int ad_finaldest = 3068;
constexpr int distance = 539;
constexpr int ad_movelast = 3315;
constexpr int ad_movetarget = 3064;
constexpr int movedir = 96;
constexpr int movedir_y = 97;
constexpr int movedir_z = 98;
constexpr int ad_facetarget = 3318;
constexpr int ad_facevector = 3319;
constexpr int finalangle = 524;
constexpr int ad_attack_finished = 3034;
constexpr int ad_movestart = 3316;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int ad_estate = 3338;
constexpr int spawnflags = 89;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_fire = 3343;
constexpr int touch = 42;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int speed = 470;
constexpr int dmg = 518;
constexpr int ad_dest0 = 3052;
constexpr int mdl = 496;
constexpr int ad_bsporigin = 3191;
constexpr int ad_faceangle = 3317;
constexpr int blocked = 45;
constexpr int use = 43;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_reset = 3344;
constexpr int ad_estate_disable = 3341;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
constexpr int precache_model = 19;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_func_trains.qc:46
void ad_func_train_stop ()
{
	QCPP_ENTERF(11105, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if ( self.sounds > 0 && self.noise != "" )
	t0 = E(G->self)->sounds > 0.0f;
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 524470, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 524472, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 524474, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:56
glm::vec3 ad_func_train_origin (int ad_targ)
{
	QCPP_ENTERF(11106, 3);
	glm::vec3 ad_org;
	// if (self.ad_bsporigin) ad_org = ad_targ.origin - self.mins;
	if (E(G->self)->ad_bsporigin != 0.0f)
	{
		ad_org = E(ad_targ)->origin - E(G->self)->mins;
		// return ad_org;
		return QRET(ad_org);
	}
	// else ad_org = ad_targ.origin;
	ad_org = E(ad_targ)->origin;
	// return ad_org;
	return QRET(ad_org);
}

// ad/ad_func_trains.qc:65
void ad_func_train_pause ()
{
	QCPP_ENTERF(11107, 3);
	float t0;
	int t1;
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 524490, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (self.ad_faceangle > 0) self.angles = self.finalangle;
	if (E(G->self)->ad_faceangle > 0.0f)
	{
		QSETV3(G->self, fld::angles, 524496, E(G->self)->finalangle);
	}
	// self.wait = self.ad_movetarget.wait;
	QSETF(G->self, fld::wait, 524500, E(E(G->self)->ad_movetarget)->wait);
	// self.delay = self.ad_movetarget.delay;
	QSETF(G->self, fld::delay, 524504, E(E(G->self)->ad_movetarget)->delay);
	// if (self.ad_movetarget.ad_corner_event)
	if (E(E(G->self)->ad_movetarget)->ad_corner_event)
	{
		// ad_trigger_strs(self.ad_movetarget.ad_corner_event, self);
		qc::ad_trigger_strs(QI(QF(E(E(G->self)->ad_movetarget)->ad_corner_event)), G->self);
	}
	// if (self.ad_movetarget.spawnflags & ad_PATHC_DEADEND ||
	t0 = (float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	t1 = QI(t0 != 0.0f);
	if (!t1)
	{
		// self.ad_movetarget.spawnflags & ad_PATHC_REVERSE) {
		t1 = QI((float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	if (t0 || QF(t1))
	{
		// self.ad_direction = 1 - self.ad_direction;
		t1 = QCPP_ADDRESS(G->self, fld::ad_direction, 524525);
		QCPP_STOREP(t1, QI(1.0f - E(G->self)->ad_direction));
	}
	// if (!self.ad_bsporigin) self.ltime = time;
	if (!QI(E(G->self)->ad_bsporigin))
	{
		QSETF(G->self, fld::ltime, 524529, G->time);
	}
	// if (self.state == ad_STATE_OFF || self.wait < 0) ad_func_train_stop();
	t0 = E(G->self)->state == G->VR_ATT_DAGGER_;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->wait < 0.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_func_train_stop();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_movetarget.spawnflags & ad_PATHC_NOPAUSE) self.ad_estate_fire();
	if ((float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_fire);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.wait > 0 ) {
	if (E(G->self)->wait > 0.0f)
	{
		// self.nextthink = self.ltime + self.wait + (self.delay * random());
		t0 = E(G->self)->ltime + E(G->self)->wait;
		t1 = QI(E(G->self)->delay);
		t1 = QI(QF(t1) * qbi::random());
		t0 = t0 + QF(t1);
		QSETF(G->self, fld::nextthink, 524558, t0);
		// if ( self.sounds > 0 ) sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		if (E(G->self)->sounds > 0.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
		}
		// self.velocity = self.avelocity = '0 0 0';
		QSETV3(G->self, fld::avelocity, 524569, glm::vec3(0.0f, 0.0f, 0.0f));
		QSETV3(G->self, fld::velocity, 524571, glm::vec3(0.0f, 0.0f, 0.0f));
		// else self.nextthink = self.ltime + 0.1;
	}
	else
	{
		QSETF(G->self, fld::nextthink, 524576, E(G->self)->ltime + 0.100000001f);
		// self.think = self.ad_estate_fire;
	}
	QSETI(G->self, fld::think, 524579, E(G->self)->ad_estate_fire);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:121
void ad_func_train_next ()
{
	QCPP_ENTERF(11108, 4);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_DISABLE) ad_func_train_stop();
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_func_train_stop();
		// else if (self.ad_estate & ad_ESTATE_OFF) return;
	}
	else
	{
		if ((float)((int)E(G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// else if (self.state == ad_STATE_OFF) return;
		if (E(G->self)->state == G->VR_ATT_DAGGER_)
		{
			QCPP_LEAVE(); return;
		}
		// if ( self.ad_movetarget.spawnflags & ad_PATHC_TARGET2) {
	}
	if ((float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_movetarget.spawnflags & ad_PATHC_EXACT) {
		if ((float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// if (self.ad_movetarget.state == ad_STATE_ROUTE2) {
			if (E(E(G->self)->ad_movetarget)->state == G->VR_ATT_DAGGER_)
			{
				// self.goalentity = self.ad_movetarget.ad_movetarget2;
				t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524613);
				QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget2);
				// self.ad_direction = 0;
				QSETF(G->self, fld::ad_direction, 524615, 0.0f);
				// else if (self.ad_movetarget.state == ad_STATE_ROUTE3) {
			}
			else if (E(E(G->self)->ad_movetarget)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.goalentity = self.ad_movetarget.ad_movetarget3;
				t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524624);
				QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget3);
				// self.ad_direction = 1;
				QSETF(G->self, fld::ad_direction, 524626, 1.0f);
				// else {
				// self.goalentity = self.ad_movetarget.ad_movetarget;
			}
			else
			{
				t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524631);
				QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget);
				// self.ad_direction = 0;
				QSETF(G->self, fld::ad_direction, 524633, 0.0f);
				// else {
				// if (self.ad_direction) {
			}
		}
		else if (E(G->self)->ad_direction != 0.0f)
		{
			// self.goalentity = self.ad_movetarget.ad_movetarget3;
			t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524641);
			QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget3);
			// if (random() < 0.5) {
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// self.ad_direction = 0;
				QSETF(G->self, fld::ad_direction, 524646, 0.0f);
				// if (self.ad_movelast == self.ad_movetarget.ad_movetarget)
				if (E(G->self)->ad_movelast == E(E(G->self)->ad_movetarget)->ad_movetarget)
				{
					// self.goalentity = self.ad_movetarget.ad_movetarget2;
					t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524655);
					QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget2);
					// else if (self.ad_movelast == self.ad_movetarget.ad_movetarget2)
				}
				else
				{
					t1 = E(E(G->self)->ad_movetarget)->ad_movetarget2;
					if (E(G->self)->ad_movelast == t1)
					{
						// self.goalentity = self.ad_movetarget.ad_movetarget;
						t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524665);
						QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget);
					}
					// else {
					// self.goalentity = self.ad_movetarget.ad_movetarget;
				}
			}
		}
		else
		{
			t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524670);
			QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget);
			// if (random() < 0.5) self.goalentity = self.ad_movetarget.ad_movetarget2;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524677);
				QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget2);
			}
			// else {
			// if (self.ad_direction) {
		}
	}
	else
	{
		if (E(G->self)->ad_direction != 0.0f)
		{
			// if (self.ad_movetarget.spawnflags & ad_PATHC_BACKLINK)
			if ((float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
			{
				// self.goalentity = self.ad_movetarget.ad_movetarget3;
				t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524690);
				QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget3);
				// else {
				goto s524758;
			}
			// self.ad_oldenemy = find (world, target, self.ad_movetarget.targetname);
			QBUILTIN(qb::find, G->world, fld::target, QF(E(E(G->self)->ad_movetarget)->targetname));
			QSETI(G->self, fld::ad_oldenemy, 524698, I(OFS_RETURN));
			// while(self.ad_oldenemy) {
			for (;;)
			{
				QCPP_LOOP(2);
				if (!E(G->self)->ad_oldenemy) goto s524758;
				// if (self.ad_oldenemy.ad_classtype == ad_CT_PATHCORNER) {
				if (E(E(G->self)->ad_oldenemy)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.goalentity = self.ad_oldenemy;
					t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524707);
					QCPP_STOREP(t1, E(G->self)->ad_oldenemy);
					// self.ad_oldenemy = world;
					QSETI(G->self, fld::ad_oldenemy, 524709, G->world);
					// else self.ad_oldenemy = find(self.ad_oldenemy, target, self.ad_movetarget.targetname);
					continue;
				}
				QBUILTIN(qb::find, QF(E(G->self)->ad_oldenemy), fld::target, QF(E(E(G->self)->ad_movetarget)->targetname));
				QSETI(G->self, fld::ad_oldenemy, 524717, I(OFS_RETURN));
			}
			// }
		}
		// if (self.ad_movetarget.spawnflags & ad_PATHC_TARGET1)
		if ((float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// self.goalentity = self.ad_movetarget.ad_movetarget;
			t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524728);
			QCPP_STOREP(t1, E(E(G->self)->ad_movetarget)->ad_movetarget);
			// else {
			// self.ad_oldenemy = find (world, targetname, self.ad_movetarget.target);
		}
		else
		{
			QBUILTIN(qb::find, G->world, fld::targetname, QF(E(E(G->self)->ad_movetarget)->target));
			QSETI(G->self, fld::ad_oldenemy, 524736, I(OFS_RETURN));
			// while(self.ad_oldenemy) {
			for (;;)
			{
				QCPP_LOOP(2);
				if (!E(G->self)->ad_oldenemy) break;
				// if (self.ad_oldenemy.ad_classtype == ad_CT_PATHCORNER) {
				if (E(E(G->self)->ad_oldenemy)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.goalentity = self.ad_oldenemy;
					t1 = QCPP_ADDRESS(G->self, fld::goalentity, 524745);
					QCPP_STOREP(t1, E(G->self)->ad_oldenemy);
					// self.ad_oldenemy = world;
					QSETI(G->self, fld::ad_oldenemy, 524747, G->world);
					// else self.ad_oldenemy = find(self.ad_oldenemy, targetname, self.ad_movetarget.target);
					continue;
				}
				QBUILTIN(qb::find, QF(E(G->self)->ad_oldenemy), fld::targetname, QF(E(E(G->self)->ad_movetarget)->target));
				QSETI(G->self, fld::ad_oldenemy, 524755, I(OFS_RETURN));
			}
			// }
			// if (!self.goalentity) ad_func_train_stop();
		}
	}
s524758:
	if (!E(G->self)->goalentity)
	{
		qc::ad_func_train_stop();
		// };
		QCPP_LEAVE(); return;
	}
	// if ( self.sounds > 0 && self.noise1 != "") sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	t0 = E(G->self)->sounds > 0.0f;
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
	}
	// self.ad_finaldest = ad_func_train_origin(self.goalentity);
	QSETV(OFS_RETURN, qc::ad_func_train_origin(QI(QF(E(G->self)->goalentity))));
	QSETV3(G->self, fld::ad_finaldest, 524777, QV(OFS_RETURN));
	// if (self.ad_movetarget.speed > 0) self.distance = self.ad_movetarget.speed;
	if (E(E(G->self)->ad_movetarget)->speed > 0.0f)
	{
		QSETF(G->self, fld::distance, 524785, E(E(G->self)->ad_movetarget)->speed);
		// else self.distance = self.speed;
	}
	else
	{
		QSETF(G->self, fld::distance, 524789, E(G->self)->speed);
		// self.ad_movelast = self.ad_movetarget;
	}
	QSETI(G->self, fld::ad_movelast, 524792, E(G->self)->ad_movetarget);
	// self.ad_movetarget = self.goalentity;
	t1 = QCPP_ADDRESS(G->self, fld::ad_movetarget, 524795);
	QCPP_STOREP(t1, E(G->self)->goalentity);
	// if (self.ad_classtype == ad_CT_SAWBLADE) {
	if (E(G->self)->ad_classtype == G->ad_CT_SAWBLADE)
	{
		// self.movedir = normalize(self.ad_movetarget.origin - self.ad_movelast.origin);
		v0 = E(E(G->self)->ad_movetarget)->origin;
		QSETV(OFS_RETURN, qbi::normalize(v0 - E(E(G->self)->ad_movelast)->origin));
		QSETV3(G->self, fld::movedir, 524806, QV(OFS_RETURN));
		// self.movedir_x = rint(self.movedir_x);
		F(OFS_RETURN) = qbi::rint(E(G->self)->movedir.x);
		QSETF(G->self, fld::movedir, 524810, F(OFS_RETURN));
		// self.movedir_y = rint(self.movedir_y);
		F(OFS_RETURN) = qbi::rint(E(G->self)->movedir.y);
		QSETF(G->self, fld::movedir_y, 524814, F(OFS_RETURN));
		// self.movedir_z = rint(self.movedir_z);
		F(OFS_RETURN) = qbi::rint(E(G->self)->movedir.z);
		QSETF(G->self, fld::movedir_z, 524818, F(OFS_RETURN));
		// if (self.movedir_x > 0 || self.movedir_y > 0 || self.movedir_z > 0)
		t0 = E(G->self)->movedir.x > 0.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->movedir.y > 0.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->movedir.z > 0.0f);
		}
		if (t0 || QF(t1))
		{
			// self.avelocity = -self.v_angle;
			QSETV3(G->self, fld::avelocity, 524833, glm::vec3(0.0f, 0.0f, 0.0f) - E(G->self)->v_angle);
			// else self.avelocity = self.v_angle;
		}
		else
		{
			QSETV3(G->self, fld::avelocity, 524837, E(G->self)->v_angle);
			// if (!self.ad_bsporigin) self.ltime = time;
		}
	}
	if (!QI(E(G->self)->ad_bsporigin))
	{
		QSETF(G->self, fld::ltime, 524841, G->time);
	}
	// if (self.ad_faceangle > 0) {
	if (E(G->self)->ad_faceangle > 0.0f)
	{
		// self.ad_facetarget = world;
		QSETI(G->self, fld::ad_facetarget, 524846, G->world);
		// if (self.ad_direction) {
		if (E(G->self)->ad_direction != 0.0f)
		{
			// if (self.ad_movetarget.spawnflags & ad_PATHC_BACKLINK)
			if ((float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
			{
				// self.ad_facetarget = self.ad_movetarget.ad_movetarget3;
				QSETI(G->self, fld::ad_facetarget, 524858, E(E(G->self)->ad_movetarget)->ad_movetarget3);
				// else {
				goto s524926;
			}
			// self.ad_oldenemy = find (world, target, self.ad_movetarget.targetname);
			QBUILTIN(qb::find, G->world, fld::target, QF(E(E(G->self)->ad_movetarget)->targetname));
			QSETI(G->self, fld::ad_oldenemy, 524866, I(OFS_RETURN));
			// while(self.ad_oldenemy) {
			for (;;)
			{
				QCPP_LOOP(2);
				if (!E(G->self)->ad_oldenemy) goto s524926;
				// if (self.ad_oldenemy.ad_classtype == ad_CT_PATHCORNER) {
				if (E(E(G->self)->ad_oldenemy)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.ad_facetarget = self.ad_oldenemy;
					QSETI(G->self, fld::ad_facetarget, 524875, E(G->self)->ad_oldenemy);
					// self.ad_oldenemy = world;
					QSETI(G->self, fld::ad_oldenemy, 524877, G->world);
					// else self.ad_oldenemy = find(self.ad_oldenemy, target, self.ad_movetarget.targetname);
					continue;
				}
				QBUILTIN(qb::find, QF(E(G->self)->ad_oldenemy), fld::target, QF(E(E(G->self)->ad_movetarget)->targetname));
				QSETI(G->self, fld::ad_oldenemy, 524885, I(OFS_RETURN));
			}
			// }
		}
		// if (self.ad_movetarget.spawnflags & ad_PATHC_TARGET1)
		if ((float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// self.ad_facetarget = self.ad_movetarget.ad_movetarget;
			QSETI(G->self, fld::ad_facetarget, 524896, E(E(G->self)->ad_movetarget)->ad_movetarget);
			// else {
			// self.ad_oldenemy = find (world, targetname, self.ad_movetarget.target);
		}
		else
		{
			QBUILTIN(qb::find, G->world, fld::targetname, QF(E(E(G->self)->ad_movetarget)->target));
			QSETI(G->self, fld::ad_oldenemy, 524904, I(OFS_RETURN));
			// while(self.ad_oldenemy) {
			for (;;)
			{
				QCPP_LOOP(2);
				if (!E(G->self)->ad_oldenemy) break;
				// if (self.ad_oldenemy.ad_classtype == ad_CT_PATHCORNER) {
				if (E(E(G->self)->ad_oldenemy)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.ad_facetarget = self.ad_oldenemy;
					QSETI(G->self, fld::ad_facetarget, 524913, E(G->self)->ad_oldenemy);
					// self.ad_oldenemy = world;
					QSETI(G->self, fld::ad_oldenemy, 524915, G->world);
					// else self.ad_oldenemy = find(self.ad_oldenemy, targetname, self.ad_movetarget.target);
					continue;
				}
				QBUILTIN(qb::find, QF(E(G->self)->ad_oldenemy), fld::targetname, QF(E(E(G->self)->ad_movetarget)->target));
				QSETI(G->self, fld::ad_oldenemy, 524923, I(OFS_RETURN));
			}
			// }
			// if (self.ad_facetarget) {
		}
s524926:
		if (E(G->self)->ad_facetarget)
		{
			// self.ad_facevector = self.ad_facetarget.origin - self.ad_movetarget.origin;
			v0 = E(E(G->self)->ad_facetarget)->origin;
			v0 = v0 - E(E(G->self)->ad_movetarget)->origin;
			QSETV3(G->self, fld::ad_facevector, 524933, v0);
			// self.finalangle = vectoangles(self.ad_facevector);
			QBUILTIN(qb::vectoangles, E(G->self)->ad_facevector);
			QSETV3(G->self, fld::finalangle, 524937, QV(OFS_RETURN));
			// else {
			// self.ad_facevector = self.ad_movetarget.origin - self.origin;
		}
		else
		{
			v0 = E(E(G->self)->ad_movetarget)->origin - E(G->self)->origin;
			QSETV3(G->self, fld::ad_facevector, 524944, v0);
			// self.finalangle = vectoangles(self.ad_facevector);
			QBUILTIN(qb::vectoangles, E(G->self)->ad_facevector);
			QSETV3(G->self, fld::finalangle, 524948, QV(OFS_RETURN));
			// if (self.ad_movetarget.spawnflags & ad_PATHC_INSTANT) {
		}
	}
	if ((float)((int)E(E(G->self)->ad_movetarget)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setorigin (self, self.ad_finaldest);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_finaldest);
		// ad_func_train_pause();
		qc::ad_func_train_pause();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_SUB_CalcMove (self.ad_finaldest, self.distance, ad_func_train_pause);
	qc::ad_SUB_CalcMove(E(G->self)->ad_finaldest, E(G->self)->distance, G->ad_func_train_pause);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:336
void ad_func_train_resume ()
{
	QCPP_ENTERF(11109, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_pc_dist;
	int t0;
	// if (self.goalentity.ad_classtype != ad_CT_PATHCORNER) self.ad_estate_fire();
	if (E(E(G->self)->goalentity)->ad_classtype != G->ad_PARTICLE_STYLE_BLASTBELT)
	{
		QCALLD(E(G->self)->ad_estate_fire);
	}
	// ad_pc_dist = fabs(vlen(self.ad_finaldest - self.origin));
	ad_pc_dist = qbi::fabs(qbi::vlen(E(G->self)->ad_finaldest - E(G->self)->origin));
	// if (ad_pc_dist > 0) {
	if (ad_pc_dist > 0.0f)
	{
		// if ( self.sounds > 0) sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
		if (E(G->self)->sounds > 0.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
		}
		// if (self.ad_classtype == ad_CT_SAWBLADE) {
		if (E(G->self)->ad_classtype == G->ad_CT_SAWBLADE)
		{
			// if (self.movedir_x > 0 || self.movedir_y > 0 || self.movedir_z > 0)
			t0 = QI(E(G->self)->movedir.x > 0.0f);
			if (!t0)
			{
				t1 = E(G->self)->movedir.y > 0.0f;
			}
			t0 = QI(QF(t0) || t1);
			if (!t0)
			{
				t1 = E(G->self)->movedir.z > 0.0f;
			}
			if (QF(t0) || t1)
			{
				// self.avelocity = -self.v_angle;
				QSETV3(G->self, fld::avelocity, 525005, glm::vec3(0.0f, 0.0f, 0.0f) - E(G->self)->v_angle);
				// else self.avelocity = self.v_angle;
			}
			else
			{
				QSETV3(G->self, fld::avelocity, 525009, E(G->self)->v_angle);
				// if (self.distance < 1) self.distance = self.speed;
			}
		}
		if (E(G->self)->distance < 1.0f)
		{
			QSETF(G->self, fld::distance, 525015, E(G->self)->speed);
		}
		// if (!self.ad_bsporigin) self.ltime = time;
		if (!QI(E(G->self)->ad_bsporigin))
		{
			QSETF(G->self, fld::ltime, 525019, G->time);
		}
		// ad_SUB_CalcMove (self.ad_finaldest, self.distance, ad_func_train_pause);
		qc::ad_SUB_CalcMove(E(G->self)->ad_finaldest, E(G->self)->distance, G->ad_func_train_pause);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_fire();
	QCALLD(E(G->self)->ad_estate_fire);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:363
void ad_func_train_use ()
{
	QCPP_ENTERF(11110, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_movestart) return;
	if (!E(G->self)->ad_movestart)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		QSETF(G->self, fld::state, 525040, G->TRUE_);
		// self.ad_estate_fire();
		QCALLD(E(G->self)->ad_estate_fire);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:379
void ad_func_train_touch ()
{
	QCPP_ENTERF(11111, 4);
	// if (self.ad_estate & ad_ESTATE_OFF) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1 || other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->health < 1.0f || E(G->other)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + 0.5;
	QSETF(G->self, fld::ad_attack_finished, 525063, G->time + 0.5f);
	// if (other.flags & ad_FL_MONSTER)
	if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// ad_T_Damage (other, self, self, other.max_health + 100, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->other)->max_health + 100.0f, G->TRUE_);
		// else
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	}
	else
	{
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
		// ad_SpawnMeatSpray ( other, other, 250);
	}
	qc::ad_SpawnMeatSpray(G->other, G->other, 250.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:399
void ad_func_train_startcorner ()
{
	QCPP_ENTERF(11112, 2);
	// if (!self.ad_movestart) self.ad_movestart = find(world, targetname, self.target);
	if (!E(G->self)->ad_movestart)
	{
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::ad_movestart, 525095, I(OFS_RETURN));
	}
	// if (self.ad_movestart) {
	if (E(G->self)->ad_movestart)
	{
		// self.ad_finaldest = ad_func_train_origin(self.ad_movestart);
		QSETV(OFS_RETURN, qc::ad_func_train_origin(QI(QF(E(G->self)->ad_movestart))));
		QSETV3(G->self, fld::ad_finaldest, 525101, QV(OFS_RETURN));
		// setorigin (self, self.ad_finaldest);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_finaldest);
		// self.ad_movetarget = self.ad_movestart;
		QSETI(G->self, fld::ad_movetarget, 525107, E(G->self)->ad_movestart);
		// if (self.ad_direction) self.ad_movelast = self.ad_movestart.ad_movetarget;
		if (E(G->self)->ad_direction != 0.0f)
		{
			QSETI(G->self, fld::ad_movelast, 525114, E(E(G->self)->ad_movestart)->ad_movetarget);
			// else self.ad_movelast = self.ad_movestart.ad_movetarget3;
		}
		else
		{
			QSETI(G->self, fld::ad_movelast, 525119, E(E(G->self)->ad_movestart)->ad_movetarget3);
			// if (!self.ad_movelast) self.ad_movelast = self.ad_movestart;
		}
		if (!E(G->self)->ad_movelast)
		{
			QSETI(G->self, fld::ad_movelast, 525124, E(G->self)->ad_movestart);
		}
		// if (self.ad_movetarget.ad_corner_event)
		if (!E(E(G->self)->ad_movetarget)->ad_corner_event) goto s525141;
		// ad_trigger_strs(self.ad_movetarget.ad_corner_event, self);
		qc::ad_trigger_strs(QI(QF(E(E(G->self)->ad_movetarget)->ad_corner_event)), G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// setorigin (self, self.ad_dest0);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_dest0);
	// self.ad_movetarget = self.ad_movelast = self;
	QSETI(G->self, fld::ad_movelast, 525137, G->self);
	QSETI(G->self, fld::ad_movetarget, 525139, G->self);
	// };
s525141:
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:430
void ad_func_train_bmodel_on ()
{
	QCPP_ENTERF(11113, 3);
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRAIN_NONSOLID) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_PUSH;   // Bmodel interaction
		QSETF(G->self, fld::movetype, 525150, G->AID_PLASMA_);
		// self.solid = ad_SOLID_TRIGGER;    // No blocking collision
		QSETF(G->self, fld::solid, 525152, G->TRUE_);
		// else if (self.spawnflags & ad_TRAIN_MODEL) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_NOCLIP;  // Free movement
		QSETF(G->self, fld::movetype, 525159, G->FL_CLIENT_);
		// if (self.spawnflags & ad_TRAIN_TOUCH)  // Check for touch damage
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.solid = ad_SOLID_TRIGGER;
			QSETF(G->self, fld::solid, 525165, G->TRUE_);
			// else self.solid = ad_SOLID_NOT;   // No world interaction
		}
		else
		{
			QSETF(G->self, fld::solid, 525168, 0.0f);
			// else {
			// self.movetype = ad_MOVETYPE_PUSH;   // Bmodel interaction
		}
	}
	else
	{
		QSETF(G->self, fld::movetype, 525171, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;     // blocking collision
		QSETF(G->self, fld::solid, 525173, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_estate = ad_ESTATE_ON;     // Switch on entity
	}
	QSETF(G->self, fld::ad_estate, 525175, G->TRUE_);
	// self.state = ad_STATE_ON;      // Start train functions
	QSETF(G->self, fld::state, 525177, G->TRUE_);
	// setmodel (self, self.mdl);     // Show bmodel/model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.mins , self.maxs);  // Use defined size above
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM); // Stop any sound
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// self.velocity = self.avelocity = '0 0 0'; // reset velocity/rotation
	QSETV3(G->self, fld::avelocity, 525192, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 525194, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:462
void ad_func_train_on ()
{
	QCPP_ENTERF(11114, 1);
	// ad_func_train_bmodel_on();
	qc::ad_func_train_bmodel_on();
	// self.ad_estate_fire();
	QCALLD(E(G->self)->ad_estate_fire);
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:469
void ad_func_train_off ()
{
	QCPP_ENTERF(11115, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;   // Switch off entity
	QSETF(G->self, fld::ad_estate, 525205, G->VR_ATT_DAGGER_);
	// self.state = ad_STATE_OFF;    // Stop train functions
	QSETF(G->self, fld::state, 525207, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;  // Switch off movement
	QSETF(G->self, fld::movetype, 525209, 0.0f);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	QSETF(G->self, fld::solid, 525211, 0.0f);
	// setmodel (self, "");    // Remove any bmodel/model
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM); // Stop any sound
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// setorigin(self, self.ad_finaldest); // Instantly move to final destionation
	QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_finaldest);
	// self.velocity = self.avelocity = '0 0 0'; // reset velocity/rotation
	QSETV3(G->self, fld::avelocity, 525225, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 525227, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.think = ad_SUB_Null;    // Stop any future thinking
	QSETI(G->self, fld::think, 525229, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:486
void ad_func_train_disable ()
{
	QCPP_ENTERF(11116, 3);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 525232, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:493
void ad_func_train_reset ()
{
	QCPP_ENTERF(11117, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_func_train_startcorner(); // Reset train back to first corner
	qc::ad_func_train_startcorner();
	// self.ad_estate = ad_ESTATE_OFF; // Switch off entity (make sure on func works)
	QSETF(G->self, fld::ad_estate, 525241, G->VR_ATT_DAGGER_);
	// self.state = ad_STATE_OFF;  // Stop train functions
	QSETF(G->self, fld::state, 525243, G->VR_ATT_DAGGER_);
	// self.ad_estate_on();   // Switch train back on (reset location)
	QCALLD(E(G->self)->ad_estate_on);
	// self.think = ad_SUB_Null;  // Stop any future thinking
	QSETI(G->self, fld::think, 525247, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:506
void ad_func_train_blocked ()
{
	QCPP_ENTERF(11118, 2);
	// VR_AD_ShaftBlocked(other);
	qc::VR_AD_ShaftBlocked(G->other);
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + 0.5;
	QSETF(G->self, fld::ad_attack_finished, 525257, G->time + 0.5f);
	// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:516
void ad_func_train_setup ()
{
	QCPP_ENTERF(11119, 4);
	float t0, t1;
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_func_train_bmodel_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_func_train_bmodel_on();
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 525275));
	QCPP_STOREP(QI(t1), QI(t0));
	// self.ad_estate_on = ad_func_train_on;  // Reset train on function
	QSETI(G->self, fld::ad_estate_on, 525277, G->ad_func_train_on);
	// self.ad_estate_use = ad_func_train_use; // Switch ON train only, no toggle
	QSETI(G->self, fld::ad_estate_use, 525279, G->ad_func_train_use);
	// self.ad_estate_fire = ad_func_train_next; // Move train to next path corner
	QSETI(G->self, fld::ad_estate_fire, 525281, G->ad_func_train_next);
	// self.state = ad_STATE_OFF;    // Train is OFF, waiting
	QSETF(G->self, fld::state, 525283, G->VR_ATT_DAGGER_);
	// if (self.solid == ad_SOLID_TRIGGER && self.spawnflags & ad_TRAIN_TOUCH)
	if (E(G->self)->solid == G->TRUE_ && (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_))
	{
		// self.touch = ad_func_train_touch;
		QSETI(G->self, fld::touch, 525292, G->ad_func_train_touch);
	}
	// ad_func_train_startcorner();
	qc::ad_func_train_startcorner();
	// if (self.ad_movestart) {
	if (E(G->self)->ad_movestart)
	{
		// if (self.targetname == "" || self.spawnflags & ad_TRAIN_STARTON) {
		if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")) || (float)((int)E(G->self)->spawnflags & (int)G->TRUE_))
		{
			// self.nextthink = self.ltime + 0.1;
			QSETF(G->self, fld::nextthink, 525306, E(G->self)->ltime + 0.100000001f);
			// self.think = self.ad_estate_use;
			QSETI(G->self, fld::think, 525309, E(G->self)->ad_estate_use);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:546
void ad_func_train ()
{
	QCPP_ENTERF(11120, 3);
	float t0, t1;
	// if (self.sounds == 0) {
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 0:
		// self.noise = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise, 525315, G->ad_SOUND_EMPTY);
		// self.noise1 = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise1, 525317, G->ad_SOUND_EMPTY);
		// else if (self.sounds == 1) {
		break;
	case 1:
		// self.noise = ("plats/train2.wav");
		QSETI(G->self, fld::noise, 525323, QSTR(56767, "plats/train2.wav"));
		// self.noise1 = ("plats/train1.wav");
		QSETI(G->self, fld::noise1, 525325, QSTR(56768, "plats/train1.wav"));
		// else if (self.sounds == 11) {
		break;
	case 11:
		// self.noise = "plats/plat2.wav";
		QSETI(G->self, fld::noise, 525331, QSTR(56762, "plats/plat2.wav"));
		// self.noise1 = "plats/plat1.wav";
		QSETI(G->self, fld::noise1, 525333, QSTR(56761, "plats/plat1.wav"));
		// else if (self.sounds == 12) {
		break;
	case 12:
		// self.noise = "plats/medplat2.wav";
		QSETI(G->self, fld::noise, 525339, QSTR(56764, "plats/medplat2.wav"));
		// self.noise1 = "plats/medplat1.wav";
		QSETI(G->self, fld::noise1, 525341, QSTR(56763, "plats/medplat1.wav"));
		// else {
		// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
		break;
	default:
		if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise, 525347, G->ad_SOUND_EMPTY);
		}
		// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 525352, G->ad_SOUND_EMPTY);
		}
		// precache_sound (self.noise);
		break;
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_classtype = ad_CT_FUNCTRAIN;
	QSETF(G->self, fld::ad_classtype, 525360, G->ad_CT_FUNCTRAIN);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	QSETF(G->self, fld::ad_classgroup, 525362, G->VR_BAT_MIN_SPEED_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 525364, G->VR_ATT_DAGGER_);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 525366, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (self.speed < 1) self.speed = 100;
	if (E(G->self)->speed < 1.0f)
	{
		QSETF(G->self, fld::speed, 525371, 100.0f);
	}
	// if (!self.dmg) self.dmg = 2;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 525375, 2.0f);
	}
	// if (self.spawnflags & ad_TRAIN_NONSOLID && self.spawnflags & ad_TRAIN_MODEL) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t0 && t1)
	{
		// dprint("\b[FUNC_TRAIN]\b Cannot be bmodel AND model!\n");
		QBUILTIN(qb::dprint, QSTR(68424, "............ Cannot be bmodel AND model!\n"));
		// self.spawnflags = self.spawnflags - ad_TRAIN_MODEL;
		QSETF(G->self, fld::spawnflags, 525389, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if ( self.spawnflags & ad_TRAIN_MODEL ) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// setmodel (self, self.model);   // Setup bmodel for origin
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
		// self.ad_dest0 = ad_bmodel_origin(self);  // Calculate reset location
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::ad_dest0, 525400, QV(OFS_RETURN));
		// self.ad_finaldest = self.ad_dest0;   // Save reset location
		QSETV3(G->self, fld::ad_finaldest, 525403, E(G->self)->ad_dest0);
		// setmodel(self, "");      // no longer need bmodel
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// setorigin(self, self.ad_finaldest);  // Move entity to world origin
		QBUILTIN(qb::setorigin, G->self, E(G->self)->ad_finaldest);
		// if (self.mdl) precache_model(self.mdl); // Any custom model defined?
		if (E(G->self)->mdl)
		{
			QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
			// else self.mdl = ad_MODEL_BROKEN;   // Use default empty model
		}
		else
		{
			QSETI(G->self, fld::mdl, 525416, G->ad_MODEL_BROKEN);
			// self.ad_bsporigin = ad_FALSE;     // Not bmodel anymore
		}
		QSETF(G->self, fld::ad_bsporigin, 525418, 0.0f);
		// if (self.ad_faceangle < 0) self.ad_faceangle = ad_TRUE; // fix errors
		if (E(G->self)->ad_faceangle < 0.0f)
		{
			QSETF(G->self, fld::ad_faceangle, 525423, G->TRUE_);
		}
		// else {
		// self.mdl = self.model;     // Save bmodel for later
	}
	else
	{
		QSETI(G->self, fld::mdl, 525427, E(G->self)->model);
		// self.ad_bsporigin = ad_TRUE;     // bmodel origin active
		QSETF(G->self, fld::ad_bsporigin, 525429, G->TRUE_);
		// self.ad_finaldest = self.ad_dest0 = '0 0 0'; // reset/current origin
		QSETV3(G->self, fld::ad_dest0, 525431, glm::vec3(0.0f, 0.0f, 0.0f));
		QSETV3(G->self, fld::ad_finaldest, 525433, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.blocked = ad_func_train_blocked;  // bmodel collision/block
		QSETI(G->self, fld::blocked, 525435, G->ad_func_train_blocked);
		// self.ad_faceangle = ad_FALSE;     // Does not work with bmodels
		QSETF(G->self, fld::ad_faceangle, 525437, 0.0f);
		// if (world.model == "maps/e2m7.bsp") self.spawnflags = 0;
	}
	if (QCPP_SEQ(E(G->world)->model, QSTR(68425, "maps/e2m7.bsp")))
	{
		QSETF(G->self, fld::spawnflags, 525442, 0.0f);
		// else if (world.model == "maps/e3m3.bsp") self.spawnflags = 0;
	}
	else if (QCPP_SEQ(E(G->world)->model, QSTR(68426, "maps/e3m3.bsp")))
	{
		QSETF(G->self, fld::spawnflags, 525448, 0.0f);
	}
	// if (self.spawnflags & ad_TRAIN_STARTON && self.spawnflags & ad_ENT_STARTOFF) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (t0 && t1)
	{
		// dprint("\b[FUNC_TRAIN]\b Start on + off both active!\n");
		QBUILTIN(qb::dprint, QSTR(68427, "............ Start on + off both active!\n"));
	}
	// if (self.spawnflags & ad_TRAIN_REVERSE) self.ad_direction = 1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_direction, 525464, 1.0f);
		// else self.ad_direction = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_direction, 525467, 0.0f);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 525472, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_train_bmodel_on;
	QSETI(G->self, fld::ad_estate_on, 525474, G->ad_func_train_bmodel_on);
	// self.ad_estate_off = ad_func_train_off;
	QSETI(G->self, fld::ad_estate_off, 525476, G->ad_func_train_off);
	// self.ad_estate_reset = ad_func_train_reset;
	QSETI(G->self, fld::ad_estate_reset, 525478, G->ad_func_train_reset);
	// self.ad_estate_disable = ad_func_train_disable;
	QSETI(G->self, fld::ad_estate_disable, 525480, G->ad_func_train_disable);
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[FUNC_TRAIN]\b going nowhere without target!\n");
		QBUILTIN(qb::dprint, QSTR(68428, "............ going nowhere without target!\n"));
		// self.ad_estate_on();
		QCALLD(E(G->self)->ad_estate_on);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.ad_estate_use = ad_func_train_setup;
		QSETI(G->self, fld::ad_estate_use, 525494, G->ad_func_train_setup);
		// self.ad_estate_on = ad_func_train_setup;
		QSETI(G->self, fld::ad_estate_on, 525496, G->ad_func_train_setup);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_estate_use = ad_func_train_setup;
	QSETI(G->self, fld::ad_estate_use, 525501, G->ad_func_train_setup);
	// self.ad_estate_on = ad_func_train_setup;
	QSETI(G->self, fld::ad_estate_on, 525503, G->ad_func_train_setup);
	// ad_func_train_bmodel_on();
	qc::ad_func_train_bmodel_on();
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 525506, G->time);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 525510, E(G->self)->ltime + 0.100000001f);
	// self.think = ad_func_train_setup;
	QSETI(G->self, fld::think, 525512, G->ad_func_train_setup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_trains.qc:687
void ad_train_wait ()
{
	QCPP_ENTERF(11121, 1);
	// void() ad_train_wait = {};
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_train_stop ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_stop ();
	QCPP_DONEG();
}
void ad_func_train_origin ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_func_train_origin (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_func_train_pause ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_pause ();
	QCPP_DONEG();
}
void ad_func_train_next ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_next ();
	QCPP_DONEG();
}
void ad_func_train_resume ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_resume ();
	QCPP_DONEG();
}
void ad_func_train_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_use ();
	QCPP_DONEG();
}
void ad_func_train_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_touch ();
	QCPP_DONEG();
}
void ad_func_train_startcorner ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_startcorner ();
	QCPP_DONEG();
}
void ad_func_train_bmodel_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_bmodel_on ();
	QCPP_DONEG();
}
void ad_func_train_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_on ();
	QCPP_DONEG();
}
void ad_func_train_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_off ();
	QCPP_DONEG();
}
void ad_func_train_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_disable ();
	QCPP_DONEG();
}
void ad_func_train_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_reset ();
	QCPP_DONEG();
}
void ad_func_train_blocked ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_blocked ();
	QCPP_DONEG();
}
void ad_func_train_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train_setup ();
	QCPP_DONEG();
}
void ad_func_train ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_train ();
	QCPP_DONEG();
}
void ad_train_wait ()
{
	float *const qg = qcvm->globals;
	qc::ad_train_wait ();
	QCPP_DONEG();
}
} // namespace qct
