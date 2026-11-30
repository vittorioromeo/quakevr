// ad_mon_jim.cpp -- the game code of QuakeC's ad/ad_mon_jim.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int t_width = 501;
constexpr int t_length = 500;
constexpr int ad_exactskin = 3383;
constexpr int skin = 31;
constexpr int ad_idlebusy = 3502;
constexpr int ad_idlereverse = 3503;
constexpr int waitmin = 537;
constexpr int lip = 528;
constexpr int ad_attack_timer = 3424;
constexpr int velocity_z = 18;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int ad_attack_finished = 3034;
constexpr int count = 527;
constexpr int frame = 30;
constexpr int oldorigin = 13;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int ad_attack_track = 3412;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int pos1_z = 532;
constexpr int angles_z = 21;
constexpr int angles_x = 19;
constexpr int ad_inpain = 3065;
constexpr int lefty = 471;
constexpr int cnt = 519;
constexpr int angles_y = 20;
constexpr int touch = 42;
constexpr int ad_movespeed = 3089;
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int mdl = 496;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_blockudeath = 3820;
constexpr int height = 536;
constexpr int ad_velocityfriction = 3469;
constexpr int ad_attack_offset = 3428;
constexpr int ad_poisonous = 3098;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_th_missile = 3026;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_classtype = 3226;
constexpr int health = 48;
constexpr int ad_deathstring = 3500;
constexpr int ad_attack_explosive = 3447;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_jim.qc:56
void ad_jim_update (float ad_fstate)
{
	QCPP_ENTERF(16593, 3);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.t_width < time) {
	if (E(G->self)->t_width < G->time)
	{
		// self.t_width = time + 0.9;
		QSETF(G->self, fld::t_width, 574223, G->time + 0.899999976f);
		// sound (self, ad_CHAN_AUTO, "jim/gunidle2.wav", 0.3, ad_ATTN_WEAPON);
		qc::sound(G->self, G->cVR_OffHand, QSTR(69235, "jim/gunidle2.wav"), 0.300000012f, G->VR_MELEE_WRIST_SWING_);
	}
	// if (self.ad_idletimer < time) ad_monster_idle_sound();
	if (E(G->self)->ad_idletimer < G->time)
	{
		qc::ad_monster_idle_sound();
	}
	// if (self.t_length < time) {
	if (E(G->self)->t_length < G->time)
	{
		// self.t_length = time + 0.2;
		QSETF(G->self, fld::t_length, 574239, G->time + 0.200000003f);
		// self.ad_exactskin = self.ad_exactskin + 1;
		QSETF(G->self, fld::ad_exactskin, 574243, E(G->self)->ad_exactskin + 1.0f);
		// if (self.ad_exactskin > 2) self.ad_exactskin = 0;
		if (E(G->self)->ad_exactskin > 2.0f)
		{
			QSETF(G->self, fld::ad_exactskin, 574248, 0.0f);
		}
		// self.skin = self.ad_exactskin;
		QSETF(G->self, fld::skin, 574251, E(G->self)->ad_exactskin);
	}
	// if (self.enemy) {
	if (E(G->self)->enemy)
	{
		// self.ad_idlebusy = ad_FALSE;
		QSETF(G->self, fld::ad_idlebusy, 574255, 0.0f);
		// if (ad_fstate == ad_JS_IDLE) {
		if (ad_fstate == G->cVR_OffHand)
		{
			// if (self.origin_z > self.oldorigin_z) ad_fstate = ad_JS_UP;
			if (E(G->self)->origin.z > E(G->self)->oldorigin.z)
			{
				ad_fstate = G->FL_CLIENT_;
				// else if (self.origin_z < self.oldorigin_z) ad_fstate = ad_JS_DOWN;
			}
			else if (E(G->self)->origin.z < E(G->self)->oldorigin.z)
			{
				ad_fstate = G->AID_PLASMA_;
			}
			// else {
			// if (self.count == 0 && self.ad_idlereverse) {
		}
	}
	else
	{
		t1 = QI(E(G->self)->ad_idlereverse);
		if ((E(G->self)->count == 0.0f) && QF(t1))
		{
			// if (self.ad_idlebusy == ad_JS_TURNLEFT || self.ad_idlebusy == ad_JS_TURNRIGHT) {
			t0 = E(G->self)->ad_idlebusy == G->AID_LAVA_NAILS_;
			if (!QI(t0))
			{
				t1 = QI(E(G->self)->ad_idlebusy == G->QVR_HS_RIGHT_HIP_HOLSTER_);
			}
			if (t0 || QF(t1))
			{
				// self.ad_idlebusy = ad_JS_IDLE;
				QSETF(G->self, fld::ad_idlebusy, 574283, 0.0f);
				// self.ad_idlereverse = ad_FALSE;
				QSETF(G->self, fld::ad_idlereverse, 574285, 0.0f);
				// self.waitmin = time + 2 + random() * 4;
				t0 = G->time + 2.0f;
				t1 = QI(qbi::random() * 4.0f);
				t0 = t0 + QF(t1);
				t1 = QCPP_ADDRESS(G->self, fld::waitmin, 574291);
				QCPP_STOREP(t1, QI(t0));
			}
			// else if (self.count == ad_JS_ANIMBLOCK-1 && !self.ad_idlereverse) {
		}
		else
		{
			t0 = E(G->self)->count == 5.0f;
			if (QI(t0))
			{
				t1 = QI(!E(G->self)->ad_idlereverse);
			}
			if (t0 && QF(t1))
			{
				// if (self.ad_idlebusy == ad_JS_IDLE && self.waitmin < time) {
				t0 = E(G->self)->ad_idlebusy == G->cVR_OffHand;
				if (QI(t0))
				{
					t1 = QI(E(G->self)->waitmin < G->time);
				}
				if (t0 && QF(t1))
				{
					// if (self.velocity_x == 0 && self.velocity_y == 0) {
					t0 = E(G->self)->velocity.x == 0.0f;
					if (QI(t0))
					{
						t1 = QI(E(G->self)->velocity.y == 0.0f);
					}
					if (t0 && QF(t1))
					{
						// if (self.ad_idletimer < time) ad_monster_idle_sound();
						if (E(G->self)->ad_idletimer < G->time)
						{
							qc::ad_monster_idle_sound();
						}
						// self.lip = random();
						F(OFS_RETURN) = qbi::random();
						QSETF(G->self, fld::lip, 574320, F(OFS_RETURN));
						// if (self.lip < 0.3) self.ad_idlebusy = ad_JS_TURNLEFT;
						if (E(G->self)->lip < 0.300000012f)
						{
							QSETF(G->self, fld::ad_idlebusy, 574325, G->AID_LAVA_NAILS_);
							// else if (self.lip < 0.6) self.ad_idlebusy = ad_JS_TURNRIGHT;
						}
						else if (E(G->self)->lip < 0.600000024f)
						{
							QSETF(G->self, fld::ad_idlebusy, 574331, G->QVR_HS_RIGHT_HIP_HOLSTER_);
							// else if (self.lip < 0.8) self.ad_idlebusy = ad_JS_IDLE2;
						}
						else if (E(G->self)->lip < 0.800000012f)
						{
							QSETF(G->self, fld::ad_idlebusy, 574337, G->TRUE_);
							// else self.ad_idlebusy = ad_JS_IDLE3;
						}
						else
						{
							QSETF(G->self, fld::ad_idlebusy, 574340, G->VR_ATT_DAGGER_);
							// else if (self.ad_idlebusy == ad_JS_IDLE2 || self.ad_idlebusy == ad_JS_IDLE3) {
						}
					}
				}
				else
				{
					t0 = E(G->self)->ad_idlebusy == G->TRUE_;
					if (!QI(t0))
					{
						t1 = QI(E(G->self)->ad_idlebusy == G->VR_ATT_DAGGER_);
					}
					if (t0 || QF(t1))
					{
						// self.ad_idlebusy = ad_JS_IDLE;
						QSETF(G->self, fld::ad_idlebusy, 574350, 0.0f);
						// self.waitmin = time + 2 + random() * 4;
						t0 = G->time + 2.0f;
						t1 = QI(qbi::random() * 4.0f);
						t0 = t0 + QF(t1);
						t1 = QCPP_ADDRESS(G->self, fld::waitmin, 574356);
						QCPP_STOREP(t1, QI(t0));
						// else if (self.ad_idlebusy == ad_JS_TURNLEFT) {
					}
					else if (E(G->self)->ad_idlebusy == G->AID_LAVA_NAILS_)
					{
						// self.ad_idlebusy = ad_JS_IDLELEFT;
						QSETF(G->self, fld::ad_idlebusy, 574362, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// self.waitmin = time + 2 + random() * 4;
						t0 = G->time + 2.0f;
						t1 = QI(qbi::random() * 4.0f);
						t0 = t0 + QF(t1);
						t1 = QCPP_ADDRESS(G->self, fld::waitmin, 574368);
						QCPP_STOREP(t1, QI(t0));
						// else if (self.ad_idlebusy == ad_JS_TURNRIGHT) {
					}
					else if (E(G->self)->ad_idlebusy == G->QVR_HS_RIGHT_HIP_HOLSTER_)
					{
						// self.ad_idlebusy = ad_JS_IDLERIGHT;
						QSETF(G->self, fld::ad_idlebusy, 574374, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
						// self.waitmin = time + 2 + random() * 4;
						t0 = G->time + 2.0f;
						t1 = QI(qbi::random() * 4.0f);
						t0 = t0 + QF(t1);
						t1 = QCPP_ADDRESS(G->self, fld::waitmin, 574380);
						QCPP_STOREP(t1, QI(t0));
						// else if (self.ad_idlebusy == ad_JS_IDLELEFT) {
					}
					else if (E(G->self)->ad_idlebusy == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
					{
						// if (self.waitmin < time && random() < 0.5) {
						t0 = E(G->self)->waitmin < G->time;
						if (QI(t0))
						{
							t1 = QI(qbi::random() < 0.5f);
						}
						if (t0 && QF(t1))
						{
							// self.ad_idlebusy = ad_JS_TURNLEFT;
							QSETF(G->self, fld::ad_idlebusy, 574393, G->AID_LAVA_NAILS_);
							// self.ad_idlereverse = ad_TRUE;
							QSETF(G->self, fld::ad_idlereverse, 574395, G->TRUE_);
						}
						// else if (self.ad_idlebusy == ad_JS_IDLERIGHT) {
					}
					else if (E(G->self)->ad_idlebusy == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
					{
						// if (self.waitmin < time && random() < 0.5) {
						t0 = E(G->self)->waitmin < G->time;
						if (QI(t0))
						{
							t1 = QI(qbi::random() < 0.5f);
						}
						if (t0 && QF(t1))
						{
							// self.ad_idlebusy = ad_JS_TURNRIGHT;
							QSETF(G->self, fld::ad_idlebusy, 574408, G->QVR_HS_RIGHT_HIP_HOLSTER_);
							// self.ad_idlereverse = ad_TRUE;
							QSETF(G->self, fld::ad_idlereverse, 574410, G->TRUE_);
						}
						// if (self.velocity_x == 0 && self.velocity_y == 0) {
					}
				}
			}
		}
		t0 = E(G->self)->velocity.x == 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->velocity.y == 0.0f);
		}
		if (t0 && QF(t1))
		{
			// if (self.ad_attack_timer < time) {
			if (E(G->self)->ad_attack_timer < G->time)
			{
				// self.ad_attack_timer = time + 1;
				QSETF(G->self, fld::ad_attack_timer, 574423, G->time + 1.0f);
				// if (self.lip < 1) self.lip = 1;
				if (E(G->self)->lip < 1.0f)
				{
					QSETF(G->self, fld::lip, 574428, 1.0f);
					// else self.lip = -1;
				}
				else
				{
					QSETF(G->self, fld::lip, 574431, -1.0f);
					// self.velocity_z = 2 * self.lip;
				}
				QSETF(G->self, fld::velocity_z, 574435, 2.0f * E(G->self)->lip);
			}
			// else {
			// self.velocity = self.velocity * self.ad_velocityfriction;
		}
		else
		{
			v0 = E(G->self)->velocity * E(G->self)->ad_velocityfriction;
			QSETV3(G->self, fld::velocity, 574441, v0);
			// if (self.velocity_x > -5 && self.velocity_x < 5) self.velocity_x = 0;
			t0 = E(G->self)->velocity.x > -5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.x < 5.0f);
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::velocity, 574450, 0.0f);
			}
			// if (self.velocity_y > -5 && self.velocity_y < 5) self.velocity_y = 0;
			t0 = E(G->self)->velocity.y > -5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.y < 5.0f);
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::velocity_y, 574459, 0.0f);
			}
			// if (self.velocity_z > -5 && self.velocity_z < 5) self.velocity_z = 0;
			t0 = E(G->self)->velocity.z > -5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.z < 5.0f);
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::velocity_z, 574468, 0.0f);
			}
			// self.ad_attack_finished = time + 0.5;
			QSETF(G->self, fld::ad_attack_finished, 574471, G->time + 0.5f);
			// if (self.ad_idlereverse) self.count = self.count - 1;
		}
	}
	if (E(G->self)->ad_idlereverse != 0.0f)
	{
		QSETF(G->self, fld::count, 574478, E(G->self)->count - 1.0f);
		// else self.count = self.count + 1;
	}
	else
	{
		QSETF(G->self, fld::count, 574483, E(G->self)->count + 1.0f);
		// if (self.count >= ad_JS_ANIMBLOCK) self.count = 0;
	}
	if (E(G->self)->count >= G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QSETF(G->self, fld::count, 574488, 0.0f);
	}
	// if (self.count < 0) self.count = ad_JS_ANIMBLOCK-1;
	if (E(G->self)->count < 0.0f)
	{
		QSETF(G->self, fld::count, 574493, 5.0f);
	}
	// if (self.ad_idlebusy > 0) ad_fstate = self.ad_idlebusy;
	if (E(G->self)->ad_idlebusy > 0.0f)
	{
		ad_fstate = E(G->self)->ad_idlebusy;
	}
	// self.frame = ad_fstate * ad_JS_ANIMBLOCK + self.count;
	t0 = (ad_fstate * G->QVR_HS_RIGHT_HIP_HOLSTER_) + E(G->self)->count;
	QSETF(G->self, fld::frame, 574502, t0);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 574505, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:180
void ad_jim_stand1 ()
{
	QCPP_ENTERF(16594, 7);
	// void() ad_jim_stand1 =[ $idle1, ad_jim_stand1 ] {
	QCPP_STATE(0.0f, G->ad_jim_stand1);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 574509, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_FLY;
	QSETF(G->self, fld::movetype, 574511, G->AID_LAVA_NAILS_);
	// ad_jim_update(ad_JS_IDLE); ad_ai_stand();
	qc::ad_jim_update(G->cVR_OffHand);
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:186
void ad_jim_walk1 ()
{
	QCPP_ENTERF(16595, 9);
	// void() ad_jim_walk1 =[ $idle1, ad_jim_walk1 ] {
	QCPP_STATE(0.0f, G->ad_jim_walk1);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 574518, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 574520, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 574522, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_jim_update(ad_JS_IDLE); ad_ai_walk(8);
	qc::ad_jim_update(G->cVR_OffHand);
	qc::ad_ai_walk(8.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:193
void ad_jim_run1 ()
{
	QCPP_ENTERF(16596, 9);
	// void() ad_jim_run1 =[ $idle1, ad_jim_run1 ] {
	QCPP_STATE(0.0f, G->ad_jim_run1);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 574530, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 574532, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 574534, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_jim_update(ad_JS_IDLE);
	qc::ad_jim_update(G->cVR_OffHand);
	// ad_ai_run(16);
	qc::ad_ai_run(16.0f);
	// if (self.ad_movespeed != 0) ad_ai_face();
	if (E(G->self)->ad_movespeed != 0.0f)
	{
		qc::ad_ai_face();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:207
void ad_jim_laser ()
{
	QCPP_ENTERF(16597, 3);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_jim_laser, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_jim_laser, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !ad_visxray(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 12', ad_FALSE) ) return;
	I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
	t0 = qc::ad_visxray(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 12.0f), G->cVR_OffHand);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 574569, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_dir = ad_SUB_orgEnemyTarget() + '0 0 12';
	ad_dir = qc::ad_SUB_orgEnemyTarget() + glm::vec3(0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize(ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_JIMPROJ + (ad_skill * ad_SPEED_JIMPROJSKILL);
	QSETF(G->self, fld::ad_attack_speed, 574590, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_LASER, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:237
void ad_jim_rocket ()
{
	QCPP_ENTERF(16598, 3);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_jim_rocket, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_jim_rocket, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !ad_visxray(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 -12', ad_FALSE) ) return;
	I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
	t0 = qc::ad_visxray(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, -12.0f), G->cVR_OffHand);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 574622, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "jim/rocket_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69236, "jim/rocket_fire.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_dir = ad_SUB_orgEnemyTarget() - '0 0 12';
	ad_dir = qc::ad_SUB_orgEnemyTarget() - glm::vec3(0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize(ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_JIMPROJ + (ad_skill * ad_SPEED_JIMPROJSKILL);
	QSETF(G->self, fld::ad_attack_speed, 574643, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_Launch_Missile (ad_org, ad_vec, '0 0 0', ad_CT_PROJ_JIM2, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_vec, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_JIM2, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:265
void ad_jim_vel (float ad_vspeed)
{
	QCPP_ENTERF(16599, 1);
	// ad_ai_face();
	qc::ad_ai_face();
	// if (self.ad_movespeed == 0)
	if (E(G->self)->ad_movespeed == 0.0f)
	{
		// self.velocity = self.ad_attack_track * ad_vspeed;
		QSETV3(G->self, fld::velocity, 574658, E(G->self)->ad_attack_track * ad_vspeed);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:276
void ad_jim_attack ()
{
	QCPP_ENTERF(16600, 5);
	int t0;
	glm::vec3 v0;
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 574661, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_movespeed == 0) self.movetype = ad_MOVETYPE_FLY;
	if (E(G->self)->ad_movespeed == 0.0f)
	{
		QSETF(G->self, fld::movetype, 574666, G->AID_LAVA_NAILS_);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.pos1 = v_up * (50 + random() * 100);
	t0 = QI(qbi::random() * 100.0f);
	v0 = G->v_up * (50.0f + QF(t0));
	QSETV3(G->self, fld::pos1, 574674, v0);
	// self.pos2 = v_right * (ad_crandom() * 200);
	t0 = QI(qc::ad_crandom() * 200.0f);
	v0 = G->v_right * QF(t0);
	QSETV3(G->self, fld::pos2, 574679, v0);
	// self.ad_pos3 = v_forward * (random() * 100);
	t0 = QI(qbi::random() * 100.0f);
	v0 = G->v_forward * QF(t0);
	QSETV3(G->self, fld::ad_pos3, 574684, v0);
	// self.ad_attack_track = self.pos1 + self.pos2 + self.ad_pos3;
	v0 = E(G->self)->pos1 + E(G->self)->pos2;
	QSETV3(G->self, fld::ad_attack_track, 574691, v0 + E(G->self)->ad_pos3);
	// traceline(self.origin, self.origin+self.ad_attack_track, ad_FALSE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + E(G->self)->ad_attack_track, G->cVR_OffHand, G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:294
void ad_jim_fire1 ()
{
	QCPP_ENTERF(16601, 3);
	// void() ad_jim_fire1 =[ $idle1, ad_jim_fire2 ] {ad_jim_update(ad_JS_IDLE);
	QCPP_STATE(0.0f, G->ad_jim_fire2);
	qc::ad_jim_update(G->cVR_OffHand);
	// if (self.ad_classtype == ad_CT_MONJIM)
	if (E(G->self)->ad_classtype == G->ad_CT_MONJIM)
	{
		// sound (self, ad_CHAN_WEAPON, "jim/laser_load.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(69237, "jim/laser_load.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound (self, ad_CHAN_WEAPON, "jim/rocket_load.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69238, "jim/rocket_load.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:299
void ad_jim_fire2 ()
{
	QCPP_ENTERF(16602, 3);
	// void() ad_jim_fire2 =[ $idle1, ad_jim_fire3 ] {ad_jim_update(ad_JS_IDLE);ad_jim_attack();
	QCPP_STATE(0.0f, G->ad_jim_fire3);
	qc::ad_jim_update(G->cVR_OffHand);
	qc::ad_jim_attack();
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(0.4);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel(0.400000006f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_jim_vel(1.5);
	qc::ad_jim_vel(1.5f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:303
void ad_jim_fire3 ()
{
	QCPP_ENTERF(16603, 3);
	// void() ad_jim_fire3 =[ $idle1, ad_jim_fire4 ] {
	QCPP_STATE(0.0f, G->ad_jim_fire4);
	// ad_jim_update(ad_JS_IDLE); if (ad_skill < ad_SKILL_HARD) ad_jim_vel(0.6);};
	qc::ad_jim_update(G->cVR_OffHand);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel(0.600000024f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:305
void ad_jim_fire4 ()
{
	QCPP_ENTERF(16604, 3);
	// void() ad_jim_fire4 =[ $idle1, ad_jim_fire5 ] { ad_jim_update(ad_JS_IDLE);
	QCPP_STATE(0.0f, G->ad_jim_fire5);
	qc::ad_jim_update(G->cVR_OffHand);
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(0.8);};
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel(0.800000012f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:307
void ad_jim_fire5 ()
{
	QCPP_ENTERF(16605, 3);
	// void() ad_jim_fire5 =[ $idle1, ad_jim_fire6 ] {ad_jim_update(ad_JS_IDLE);ad_jim_vel(1.0);};
	QCPP_STATE(0.0f, G->ad_jim_fire6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(574752, 1, qct::ad_jim_update);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(574754, 1, qct::ad_jim_vel);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:308
void ad_jim_fire6 ()
{
	QCPP_ENTERF(16606, 3);
	// void() ad_jim_fire6 =[ $idle1, ad_jim_fire7 ] {
	QCPP_STATE(0.0f, G->ad_jim_fire7);
	// ad_jim_update(ad_JS_IDLE); if (ad_skill < ad_SKILL_HARD) ad_jim_vel(1.2);
	qc::ad_jim_update(G->cVR_OffHand);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel(1.20000005f);
	}
	// if (self.ad_classtype == ad_CT_MONJIM) ad_jim_laser();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJIM)
	{
		qc::ad_jim_laser();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_jim_rocket();
	qc::ad_jim_rocket();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:313
void ad_jim_fire7 ()
{
	QCPP_ENTERF(16607, 3);
	// void() ad_jim_fire7 =[ $idle1, ad_jim_fire8 ] {ad_jim_update(ad_JS_IDLE);
	QCPP_STATE(0.0f, G->ad_jim_fire8);
	qc::ad_jim_update(G->cVR_OffHand);
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(1.4);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel(1.39999998f);
	}
	// if (self.ad_classtype == ad_CT_MONJIM) ad_jim_laser();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJIM)
	{
		qc::ad_jim_laser();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:317
void ad_jim_fire8 ()
{
	QCPP_ENTERF(16608, 3);
	// void() ad_jim_fire8 =[ $idle1, ad_jim_fire9 ] {ad_jim_update(ad_JS_IDLE);
	QCPP_STATE(0.0f, G->ad_jim_fire9);
	qc::ad_jim_update(G->cVR_OffHand);
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(1.3);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel(1.29999995f);
	}
	// if (self.ad_classtype == ad_CT_MONJIM && ad_skill >= ad_SKILL_NORMAL) ad_jim_laser();
	if ((E(G->self)->ad_classtype == G->ad_CT_MONJIM) && (G->ad_skill >= G->TRUE_))
	{
		qc::ad_jim_laser();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:321
void ad_jim_fire9 ()
{
	QCPP_ENTERF(16609, 3);
	// void() ad_jim_fire9 =[ $idle1, ad_jim_fire10] {ad_jim_update(ad_JS_IDLE);
	QCPP_STATE(0.0f, G->ad_jim_fire10);
	qc::ad_jim_update(G->cVR_OffHand);
	// if (ad_skill < ad_SKILL_HARD) ad_jim_vel(1.1);
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		qc::ad_jim_vel(1.10000002f);
	}
	// if (self.ad_classtype == ad_CT_MONJIM && ad_skill >= ad_SKILL_HARD) ad_jim_laser();
	if ((E(G->self)->ad_classtype == G->ad_CT_MONJIM) && (G->ad_skill >= G->VR_ATT_DAGGER_))
	{
		qc::ad_jim_laser();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:325
void ad_jim_fire10 ()
{
	QCPP_ENTERF(16610, 3);
	// void() ad_jim_fire10 =[ $idle1, ad_jim_fire11]{ad_jim_update(ad_JS_IDLE);ad_jim_vel(0.5);};
	QCPP_STATE(0.0f, G->ad_jim_fire11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(574812, 1, qct::ad_jim_update);
	F(OFS_PARM0) = 0.5f;
	QCPP_CALL(574814, 1, qct::ad_jim_vel);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:326
void ad_jim_fire11 ()
{
	QCPP_ENTERF(16611, 3);
	float t0;
	// void() ad_jim_fire11 =[ $idle1, ad_jim_run1 ] {ad_jim_update(ad_JS_IDLE);
	QCPP_STATE(0.0f, G->ad_jim_run1);
	qc::ad_jim_update(G->cVR_OffHand);
	// if (random() < 0.8) ad_SUB_AttackFinished( 1 + random() );
	t0 = qbi::random() < 0.800000012f;
	if (QI(t0))
	{
		qc::ad_SUB_AttackFinished(1.0f + qbi::random());
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_SUB_AttackFinished( 1 + random()*0.5 );
	t0 = qbi::random() * 0.5f;
	qc::ad_SUB_AttackFinished(1.0f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:336
void ad_jim_inpain ()
{
	QCPP_ENTERF(16612, 8);
	int t0;
	// self.think = ad_jim_inpain;
	QSETI(G->self, fld::think, 574831, G->ad_jim_inpain);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 574834, G->time + 0.100000001f);
	// if (self.ad_inpain ==  0) {
	if (E(G->self)->ad_inpain == 0.0f)
	{
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
		t0 = QI(qbi::random() * 10.0f);
		qc::ad_particle_dust(E(G->self)->origin, 10.0f + QF(t0), 16.0f, G->TRUE_);
		// self.pos1 = '0 0 0';
		QSETV3(G->self, fld::pos1, 574847, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.pos1_x = random() * self.lefty; // Pitch away from dmg
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::pos1, 574852, F(OFS_RETURN) * E(G->self)->lefty);
		// self.pos1_z = ad_crandom() * -10;   // Roll left / right
		t0 = QI(qc::ad_crandom() * -10.0f);
		QSETF(G->self, fld::pos1_z, 574856, QF(t0));
		// else if (self.ad_inpain >= 5) {
	}
	else if (E(G->self)->ad_inpain >= 5.0f)
	{
		// self.angles_x = self.angles_z = 0;
		QSETF(G->self, fld::angles_z, 574862, 0.0f);
		QSETF(G->self, fld::angles_x, 574864, 0.0f);
		// self.think = self.ad_th_run;
		QSETI(G->self, fld::think, 574867, E(G->self)->ad_th_run);
		// else {
		// self.pos1 = self.pos1 * 1.2;
	}
	else
	{
		QSETV3(G->self, fld::pos1, 574872, E(G->self)->pos1 * 1.20000005f);
		// self.angles = self.angles + self.pos1;
		QSETV3(G->self, fld::angles_x, 574877, E(G->self)->angles + E(G->self)->pos1);
		// ad_jim_update(ad_JS_PAIN);
	}
	qc::ad_jim_update(G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_inpain = self.ad_inpain + 1;
	QSETF(G->self, fld::ad_inpain, 574883, E(G->self)->ad_inpain + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:369
void ad_jim_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(16613, 3);
	int t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 574889, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 574891, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 574893, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
		// self.ad_inpain = 0;
	}
	QSETF(G->self, fld::ad_inpain, 574911, 0.0f);
	// if (ad_infront(ad_attacker)) self.lefty = 10; // Hit from infront
	t0 = QI(qc::ad_infront(ad_attacker) != 0.0f);
	if (t0)
	{
		QSETF(G->self, fld::lefty, 574917, 10.0f);
		// else self.lefty = -10;     // Hit from behind
	}
	else
	{
		QSETF(G->self, fld::lefty, 574920, -10.0f);
		// ad_jim_inpain();
	}
	qc::ad_jim_inpain();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:397
void ad_jim_dying1 ()
{
	QCPP_ENTERF(16614, 10);
	float t0;
	// self.frame = ad_JS_DYING + self.cnt;
	QSETF(G->self, fld::frame, 574926, G->MOVETYPE_BOUNCE_ + E(G->self)->cnt);
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 574930, E(G->self)->cnt + 1.0f);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = (v_forward * 300) + (v_up * -30);
	QSETV3(G->self, fld::velocity, 574937, (G->v_forward * 300.0f) + (G->v_up * -30.0f));
	// if (self.lefty == 1) self.angles_y = (self.angles_y + 10);
	if (E(G->self)->lefty == 1.0f)
	{
		QSETF(G->self, fld::angles_y, 574944, E(G->self)->angles.y + 10.0f);
		// else self.angles_y = (self.angles_y - 10);
	}
	else
	{
		QSETF(G->self, fld::angles_y, 574949, E(G->self)->angles.y - 10.0f);
		// if (random() < 0.3) ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	}
	t0 = qbi::random() < 0.300000012f;
	if (QI(t0))
	{
		qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	}
	// self.think = ad_jim_dying1;
	QSETI(G->self, fld::think, 574959, G->ad_jim_dying1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 574962, G->time + 0.100000001f);
	// if (self.cnt > 3) {
	if (E(G->self)->cnt > 3.0f)
	{
		// self.think = ad_jim_dying2; // Next function
		QSETI(G->self, fld::think, 574967, G->ad_jim_dying2);
		// self.waitmin = time + 1; // Setup timer for next part
		QSETF(G->self, fld::waitmin, 574970, G->time + 1.0f);
		// self.cnt = 0;     // Reset death animation
		QSETF(G->self, fld::cnt, 574972, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:427
void ad_jim_dying2 ()
{
	QCPP_ENTERF(16615, 11);
	float t0;
	glm::vec3 v0;
	// self.frame = ad_JS_DYING + self.cnt;
	QSETF(G->self, fld::frame, 574977, G->MOVETYPE_BOUNCE_ + E(G->self)->cnt);
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 574981, E(G->self)->cnt + 1.0f);
	// if (self.cnt > 5) self.cnt = 0;
	if (E(G->self)->cnt > 5.0f)
	{
		QSETF(G->self, fld::cnt, 574986, 0.0f);
	}
	// if (random() > 0.7) ad_SpawnExplosion(ad_EXPLODE_MED, self.origin, "jim/explode_minor.wav");
	t0 = qbi::random() > 0.699999988f;
	if (QI(t0))
	{
		qc::ad_SpawnExplosion(G->VR_ATT_DAGGER_, E(G->self)->origin, QSTR(69239, "jim/explode_minor.wav"));
		// else if (random() < 0.3) ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	}
	else
	{
		t0 = qbi::random() < 0.300000012f;
		if (QI(t0))
		{
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
		}
		// makevectors(self.angles);
	}
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.solid = ad_SOLID_BBOX; // Collision + touch
	QSETF(G->self, fld::solid, 575006, G->VR_ATT_DAGGER_);
	// self.velocity = (self.velocity * 0.2) + ((v_forward * 100) * 0.8);
	QSETV3(G->self, fld::velocity, 575013, (E(G->self)->velocity * 0.200000003f) + ((G->v_forward * 100.0f) * 0.800000012f));
	// self.velocity = normalize(self.velocity) * 300;
	v0 = qbi::normalize(E(G->self)->velocity) * 300.0f;
	QSETV3(G->self, fld::velocity, 575018, v0);
	// self.velocity_z = self.velocity_z - 200;
	QSETF(G->self, fld::velocity_z, 575022, E(G->self)->velocity.z - 200.0f);
	// if (self.lefty == 1) self.angles_y = (self.angles_y + 10);
	if (E(G->self)->lefty == 1.0f)
	{
		QSETF(G->self, fld::angles_y, 575029, E(G->self)->angles.y + 10.0f);
		// else self.angles_y = (self.angles_y - 10);
	}
	else
	{
		QSETF(G->self, fld::angles_y, 575034, E(G->self)->angles.y - 10.0f);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 575037, G->time + 0.100000001f);
	// if (self.waitmin < time) self.think = ad_jim_is_dead;
	if (E(G->self)->waitmin < G->time)
	{
		QSETI(G->self, fld::think, 575042, G->ad_jim_is_dead);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.think = ad_jim_dying2;
	QSETI(G->self, fld::think, 575045, G->ad_jim_dying2);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:456
void ad_jim_is_dead ()
{
	QCPP_ENTERF(16616, 5);
	int t0;
	// self.think = self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 575048, G->ad_SUB_Null);
	QSETI(G->self, fld::think, 575050, G->ad_SUB_Null);
	// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = QI(qbi::random() * 10.0f);
	qc::ad_particle_dust(E(G->self)->origin, 10.0f + QF(t0), 16.0f, G->TRUE_);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, "jim/explode_major.wav");
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QSTR(69240, "jim/explode_major.wav"));
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:472
void ad_jim_die ()
{
	QCPP_ENTERF(16617, 1);
	int t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// sound(self, ad_CHAN_WEAPON, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_FEET, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->AID_LAVA_NAILS_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_EXTRA1, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_RIGHT_HIP_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// sound(self, ad_CHAN_EXTRA2, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->AID_PLASMA_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, "jim/death1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69241, "jim/death1.wav"), 1.0f, G->TRUE_);
	// self.solid = ad_SOLID_NOT;   // No world colision
	QSETF(G->self, fld::solid, 575120, 0.0f);
	// self.movetype = ad_MOVETYPE_FLY; // Free velocity movement
	QSETF(G->self, fld::movetype, 575122, G->AID_LAVA_NAILS_);
	// self.touch = ad_jim_is_dead;  // still can touch stuff
	QSETI(G->self, fld::touch, 575124, G->ad_jim_is_dead);
	// self.cnt = 0;     // Death frame 0
	QSETF(G->self, fld::cnt, 575126, 0.0f);
	// self.ad_movespeed = 0;    // Make sure turret mode off
	QSETF(G->self, fld::ad_movespeed, 575128, 0.0f);
	// self.avelocity_x = (random() * 50) - 100;
	t0 = QI(qbi::random() * 50.0f);
	QSETF(G->self, fld::avelocity_x, 575133, QF(t0) - 100.0f);
	// self.avelocity_y = (random() * 50) - 100;
	t0 = QI(qbi::random() * 50.0f);
	QSETF(G->self, fld::avelocity_y, 575138, QF(t0) - 100.0f);
	// self.avelocity_z = (random() * 50) - 100;
	t0 = QI(qbi::random() * 50.0f);
	QSETF(G->self, fld::avelocity_z, 575143, QF(t0) - 100.0f);
	// if (random() < 0.5) self.lefty = 1;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETF(G->self, fld::lefty, 575148, 1.0f);
		// else self.lefty = 0;
	}
	else
	{
		QSETF(G->self, fld::lefty, 575151, 0.0f);
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	}
	t0 = QI(qbi::random() * 10.0f);
	qc::ad_particle_dust(E(G->self)->origin, 10.0f + QF(t0), 16.0f, G->TRUE_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, "jim/explode_minor.wav");
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QSTR(69239, "jim/explode_minor.wav"));
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_jim_dying1();
	qc::ad_jim_dying1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:516
void ad_monster_jim ()
{
	QCPP_ENTERF(16618, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_JIM_ROCKET) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/mon_jimrock.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 575183, QSTR(69242, "progs/mon_jimrock.mdl"));
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/mon_jim.mdl";
	}
	else if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 575189, QSTR(69243, "progs/mon_jim.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_sound("jim/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69241, "jim/death1.wav"));
	// self.ad_pain_sound = "jim/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 575195, QSTR(69244, "jim/pain1.wav"));
	// self.ad_pain_sound2 = "jim/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 575197, QSTR(69245, "jim/pain2.wav"));
	// precache_sound(self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound(self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound("jim/explode_minor.wav");
	QBUILTIN(qb::precache_sound, QSTR(69239, "jim/explode_minor.wav"));
	// precache_sound("jim/explode_major.wav");
	QBUILTIN(qb::precache_sound, QSTR(69240, "jim/explode_major.wav"));
	// precache_sound("jim/gunidle2.wav");  // Long buzzing sound
	QBUILTIN(qb::precache_sound, QSTR(69235, "jim/gunidle2.wav"));
	// self.ad_sight_sound = "jim/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 575209, QSTR(69246, "jim/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 575213, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 575215, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 575220, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Special explosion death
	QSETF(G->self, fld::ad_gibhealth, 575222, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 575224, 0.0f);
	// self.ad_pain_flinch = 30;    // Sometimes flinch
	QSETF(G->self, fld::ad_pain_flinch, 575226, 30.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	QSETF(G->self, fld::ad_steptype, 575228, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	QSETF(G->self, fld::ad_pain_longanim, 575230, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 575232, G->TRUE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (E(G->self)->height < 1.0f)
	{
		QSETF(G->self, fld::height, 575237, G->VR_HANDGUARD_MAIN_);
	}
	// self.oldorigin = self.origin;  // Used for wing angles
	QSETV3(G->self, fld::oldorigin, 575240, E(G->self)->origin);
	// if (self.ad_velocityfriction <= 0) self.ad_velocityfriction = 0.8 + (random() * 0.1);
	if (E(G->self)->ad_velocityfriction <= 0.0f)
	{
		t0 = qbi::random() * 0.100000001f;
		QSETF(G->self, fld::ad_velocityfriction, 575248, 0.800000012f + t0);
	}
	// self.ad_idlebusy = 0;     // Rotate gun idle states
	QSETF(G->self, fld::ad_idlebusy, 575250, 0.0f);
	// self.ad_idlereverse = ad_FALSE;   // Reverse direction for idle
	QSETF(G->self, fld::ad_idlereverse, 575252, 0.0f);
	// self.ad_attack_offset = '20 0 -10'; // front of laser/rocket
	QSETV3(G->self, fld::ad_attack_offset, 575254, glm::vec3(20.0f, 0.0f, -10.0f));
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	QSETF(G->self, fld::ad_poisonous, 575256, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 575258, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 575260, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 575262, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 575264, 0.0f);
	// self.ad_th_checkattack = ad_JimCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 575266, G->ad_JimCheckAttack);
	// self.ad_th_stand = ad_jim_stand1;
	QSETI(G->self, fld::ad_th_stand, 575268, G->ad_jim_stand1);
	// self.ad_th_walk = ad_jim_walk1;
	QSETI(G->self, fld::ad_th_walk, 575270, G->ad_jim_walk1);
	// self.ad_th_run = ad_jim_run1;
	QSETI(G->self, fld::ad_th_run, 575272, G->ad_jim_run1);
	// self.ad_th_pain = ad_jim_pain;
	QSETI(G->self, fld::ad_th_pain, 575274, G->ad_jim_pain);
	// self.ad_th_die = ad_jim_die;
	QSETI(G->self, fld::ad_th_die, 575276, G->ad_jim_die);
	// self.ad_th_missile = ad_jim_fire1;
	QSETI(G->self, fld::ad_th_missile, 575278, G->ad_jim_fire1);
	// self.ad_classgroup = ad_CG_ROBOT;
	QSETF(G->self, fld::ad_classgroup, 575280, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEFLY;
	QSETF(G->self, fld::ad_classmove, 575282, G->VR_ATT_DAGGER_);
	// if (self.spawnflags & ad_MON_JIM_ROCKET) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_classtype = ad_CT_MONJIMROCKET;
		QSETF(G->self, fld::ad_classtype, 575288, G->ad_CT_MONJIMROCKET);
		// if (self.health < 1) self.health = 50;
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 575293, 50.0f);
		}
		// self.ad_deathstring = " was blown away by Jim\n";
		QSETI(G->self, fld::ad_deathstring, 575295, QSTR(69250, " was blown away by Jim\n"));
		// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
		QSETF(G->self, fld::ad_attack_explosive, 575297, G->TRUE_);
		// self.ad_idle_sound = "jim/idle1.wav";
		QSETI(G->self, fld::ad_idle_sound, 575299, QSTR(69251, "jim/idle1.wav"));
		// self.ad_idle_sound2 = "jim/idle3.wav";
		QSETI(G->self, fld::ad_idle_sound2, 575301, QSTR(69252, "jim/idle3.wav"));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
		// precache_sound (self.ad_idle_sound2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
		// precache_sound("jim/rocket_load.wav");  // Wind up
		QBUILTIN(qb::precache_sound, QSTR(69238, "jim/rocket_load.wav"));
		// precache_sound("jim/rocket_fire.wav");  // Fire
		QBUILTIN(qb::precache_sound, QSTR(69236, "jim/rocket_fire.wav"));
		// precache_sound("jim/rocket_hit.wav");  // Impact
		QBUILTIN(qb::precache_sound, QSTR(67650, "jim/rocket_hit.wav"));
		// else {
		// self.ad_classtype = ad_CT_MONJIM;
	}
	else
	{
		QSETF(G->self, fld::ad_classtype, 575314, G->ad_CT_MONJIM);
		// if (self.health < 1) self.health = 100;
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 575319, 100.0f);
		}
		// self.ad_deathstring = " was cauterized by Jim\n";
		QSETI(G->self, fld::ad_deathstring, 575321, QSTR(69253, " was cauterized by Jim\n"));
		// self.ad_idle_sound = "jim/idle1.wav";
		QSETI(G->self, fld::ad_idle_sound, 575323, QSTR(69251, "jim/idle1.wav"));
		// self.ad_idle_sound2 = "jim/idle2.wav";
		QSETI(G->self, fld::ad_idle_sound2, 575325, QSTR(69254, "jim/idle2.wav"));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
		// precache_sound (self.ad_idle_sound2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
		// precache_model (ad_MODEL_PROJ_LASER);  // Enforcer laser model
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
		// precache_sound("jim/laser_load.wav"); // Wind up
		QBUILTIN(qb::precache_sound, QSTR(69237, "jim/laser_load.wav"));
		// precache_sound (ad_SOUND_LASER_FIRE);  // Fire
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
		// precache_sound (ad_SOUND_LASER_HIT);  // Impact
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
		// ad_monster_start();
	}
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_jim.qc:615
void ad_monster_bob ()
{
	QCPP_ENTERF(16619, 1);
	// void() ad_monster_bob = { ad_monster_jim(); }
	QCPP_CALL(575341, 0, qct::ad_monster_jim);
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_jim_update ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_update (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_jim_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_stand1 ();
	QCPP_DONEG();
}
void ad_jim_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_walk1 ();
	QCPP_DONEG();
}
void ad_jim_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_run1 ();
	QCPP_DONEG();
}
void ad_jim_laser ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_laser ();
	QCPP_DONEG();
}
void ad_jim_rocket ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_rocket ();
	QCPP_DONEG();
}
void ad_jim_vel ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_vel (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_jim_attack ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_attack ();
	QCPP_DONEG();
}
void ad_jim_fire1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire1 ();
	QCPP_DONEG();
}
void ad_jim_fire2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire2 ();
	QCPP_DONEG();
}
void ad_jim_fire3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire3 ();
	QCPP_DONEG();
}
void ad_jim_fire4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire4 ();
	QCPP_DONEG();
}
void ad_jim_fire5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire5 ();
	QCPP_DONEG();
}
void ad_jim_fire6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire6 ();
	QCPP_DONEG();
}
void ad_jim_fire7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire7 ();
	QCPP_DONEG();
}
void ad_jim_fire8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire8 ();
	QCPP_DONEG();
}
void ad_jim_fire9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire9 ();
	QCPP_DONEG();
}
void ad_jim_fire10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire10 ();
	QCPP_DONEG();
}
void ad_jim_fire11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_fire11 ();
	QCPP_DONEG();
}
void ad_jim_inpain ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_inpain ();
	QCPP_DONEG();
}
void ad_jim_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_jim_dying1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_dying1 ();
	QCPP_DONEG();
}
void ad_jim_dying2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_dying2 ();
	QCPP_DONEG();
}
void ad_jim_is_dead ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_is_dead ();
	QCPP_DONEG();
}
void ad_jim_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_jim_die ();
	QCPP_DONEG();
}
void ad_monster_jim ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_jim ();
	QCPP_DONEG();
}
void ad_monster_bob ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_bob ();
	QCPP_DONEG();
}
} // namespace qct
