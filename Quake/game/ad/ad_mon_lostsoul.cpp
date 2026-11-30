// ad_mon_lostsoul.cpp -- the game code of QuakeC's ad/ad_mon_lostsoul.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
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
constexpr int t_length = 500;
constexpr int ad_exactskin = 3383;
constexpr int skin = 31;
constexpr int ad_attack_timer = 3424;
constexpr int lip = 528;
constexpr int velocity_z = 18;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int ad_meleeattack = 3453;
constexpr int lefty = 471;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int ad_attack_sidestep = 3443;
constexpr int ad_attack_sidedeny = 3444;
constexpr int ad_losttimer = 3521;
constexpr int ad_lostenemy = 3520;
constexpr int enemy = 75;
constexpr int think = 44;
constexpr int state = 529;
constexpr int ad_idlebusy = 3502;
constexpr int ad_idlereverse = 3503;
constexpr int waitmin = 537;
constexpr int count = 527;
constexpr int frame = 30;
constexpr int oldorigin = 13;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int flags = 76;
constexpr int angles_z = 21;
constexpr int angles_x = 19;
constexpr int touch = 42;
constexpr int ad_lostsearch = 3522;
constexpr int cnt = 519;
constexpr int ad_attack_speed = 3422;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int nextthink = 46;
constexpr int angles_y = 20;
constexpr int health = 48;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_altstand = 3388;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_charge = 3387;
constexpr int ad_inpain = 3065;
constexpr int ad_attack_rage = 3440;
constexpr int takedamage = 59;
constexpr int mdl = 496;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_pain_sound = 3495;
constexpr int ad_classtype = 3226;
constexpr int ad_bboxtype = 3202;
constexpr int yaw_speed = 86;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_blockudeath = 3820;
constexpr int ad_steptype = 3559;
constexpr int ad_pain_longanim = 3490;
constexpr int height = 536;
constexpr int mangle = 497;
constexpr int ad_velocityfriction = 3469;
constexpr int ad_deathstring = 3500;
constexpr int ad_poisonous = 3098;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int classname = 28;
constexpr int owner = 95;
constexpr int effects = 32;
constexpr int spawnflags = 89;
constexpr int ad_minion_active = 3581;
constexpr int ad_bodyfadeaway = 3132;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int pointcontents = 36;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int spawn = 13;
constexpr int setorigin = 3;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_lostsoul.qc:66
void ad_lost_update (float ad_fstate)
{
	QCPP_ENTERF(16620, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0, t2;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_idletimer < time && self.state == ad_LOST_STATE_RUN)
	t0 = E(G->self)->ad_idletimer < G->time;
	if (QI(t0))
	{
		t1 = E(G->self)->state == G->AID_LAVA_NAILS_;
	}
	if (t0 && t1)
	{
		// ad_monster_idle_sound();
		qc::ad_monster_idle_sound();
	}
	// if (self.t_length < time) {
	if (E(G->self)->t_length < G->time)
	{
		// ad_particle_explode(self.origin+'0 0 12', self.state, 1, ad_PARTICLE_BURST_YELLOW, ad_PARTICLE_BURST_LOSTUP);
		qc::ad_particle_explode(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 12.0f), E(G->self)->state, 1.0f, G->TRUE_, G->QVR_VRBITS0_HANDSTRACKED_);
		// self.t_length = time + 0.2;
		QSETF(G->self, fld::t_length, 575367, G->time + 0.200000003f);
		// self.ad_exactskin = self.ad_exactskin + 1;
		QSETF(G->self, fld::ad_exactskin, 575371, E(G->self)->ad_exactskin + 1.0f);
		// if (self.ad_exactskin > 5) self.ad_exactskin = 0;
		if (E(G->self)->ad_exactskin > 5.0f)
		{
			QSETF(G->self, fld::ad_exactskin, 575376, 0.0f);
		}
		// self.skin = self.ad_exactskin;
		t1 = QF(QCPP_ADDRESS(G->self, fld::skin, 575379));
		QCPP_STOREP(QI(t1), QI(E(G->self)->ad_exactskin));
	}
	// if (self.state == ad_LOST_STATE_STAND || self.state == ad_LOST_STATE_GUARD) {
	t0 = E(G->self)->state == G->VR_ATT_DAGGER_;
	if (!QI(t0))
	{
		t1 = E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// if (self.velocity_x == 0 && self.velocity_y == 0) {
		t0 = E(G->self)->velocity.x == 0.0f;
		if (QI(t0))
		{
			t1 = E(G->self)->velocity.y == 0.0f;
		}
		if (t0 && t1)
		{
			// if (self.ad_attack_timer < time) {
			if (E(G->self)->ad_attack_timer < G->time)
			{
				// self.ad_attack_timer = time + 1;
				QSETF(G->self, fld::ad_attack_timer, 575399, G->time + 1.0f);
				// if (self.lip < 1) self.lip = 1;
				if (E(G->self)->lip < 1.0f)
				{
					QSETF(G->self, fld::lip, 575404, 1.0f);
					// else self.lip = -1;
				}
				else
				{
					QSETF(G->self, fld::lip, 575407, -1.0f);
					// self.velocity_z = 2 * self.lip;
				}
				t1 = QF(QCPP_ADDRESS(G->self, fld::velocity_z, 575411));
				QCPP_STOREP(QI(t1), QI(2.0f * E(G->self)->lip));
			}
			// else {
			// self.velocity = self.velocity * self.ad_velocityfriction;
		}
		else
		{
			v0 = E(G->self)->velocity * E(G->self)->ad_velocityfriction;
			QSETV3(G->self, fld::velocity, 575417, v0);
			// if (self.velocity_x > -5 && self.velocity_x < 5) self.velocity_x = 0;
			t0 = E(G->self)->velocity.x > -5.0f;
			if (QI(t0))
			{
				t1 = E(G->self)->velocity.x < 5.0f;
			}
			if (t0 && t1)
			{
				QSETF(G->self, fld::velocity, 575426, 0.0f);
			}
			// if (self.velocity_y > -5 && self.velocity_y < 5) self.velocity_y = 0;
			t0 = E(G->self)->velocity.y > -5.0f;
			if (QI(t0))
			{
				t1 = E(G->self)->velocity.y < 5.0f;
			}
			if (t0 && t1)
			{
				QSETF(G->self, fld::velocity_y, 575435, 0.0f);
			}
			// if (self.velocity_z > -5 && self.velocity_z < 5) self.velocity_z = 0;
			t0 = E(G->self)->velocity.z > -5.0f;
			if (QI(t0))
			{
				t1 = E(G->self)->velocity.z < 5.0f;
			}
			if (t0 && t1)
			{
				QSETF(G->self, fld::velocity_z, 575444, 0.0f);
			}
			// if (self.state == ad_LOST_STATE_GUARD) {
		}
	}
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (self.ad_meleeattack < time) {
		if (E(G->self)->ad_meleeattack < G->time)
		{
			// self.ad_meleeattack = time + 4 + (random() + random() + random() * 4);
			t0 = G->time + 4.0f;
			t1 = qbi::random();
			t1 = t1 + qbi::random();
			t2 = qbi::random() * 4.0f;
			t0 = t0 + (t1 + t2);
			QSETF(G->self, fld::ad_meleeattack, 575461, t0);
			// if (random() < 0.5) self.lefty = 1;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETF(G->self, fld::lefty, 575466, 1.0f);
				// else self.lefty = -1;
			}
			else
			{
				QSETF(G->self, fld::lefty, 575469, -1.0f);
				// self.avelocity = '0 0 0';
			}
			QSETV3(G->self, fld::avelocity, 575471, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.avelocity_y = self.lefty*50;
			QSETF(G->self, fld::avelocity_y, 575475, E(G->self)->lefty * 50.0f);
			// self.ad_attack_sidestep = 0;
			QSETF(G->self, fld::ad_attack_sidestep, 575477, 0.0f);
			// self.ad_attack_sidedeny = rint(4 + random()*4);
			t0 = qbi::random() * 4.0f;
			F(OFS_RETURN) = qbi::rint(4.0f + t0);
			QSETF(G->self, fld::ad_attack_sidedeny, 575483, F(OFS_RETURN));
		}
		// self.ad_attack_sidestep = self.ad_attack_sidestep + 1;
		QSETF(G->self, fld::ad_attack_sidestep, 575487, E(G->self)->ad_attack_sidestep + 1.0f);
		// if (self.ad_attack_sidestep > self.ad_attack_sidedeny) self.avelocity = '0 0 0';
		t1 = E(G->self)->ad_attack_sidedeny;
		if (E(G->self)->ad_attack_sidestep > t1)
		{
			QSETV3(G->self, fld::avelocity, 575493, glm::vec3(0.0f, 0.0f, 0.0f));
			// else self.avelocity_y = self.avelocity_y * 1.25;
		}
		else
		{
			t1 = QF(QCPP_ADDRESS(G->self, fld::avelocity_y, 575498));
			QCPP_STOREP(QI(t1), QI(E(G->self)->avelocity.y * 1.25f));
			// if (self.ad_lostenemy && self.ad_losttimer < time) {
		}
		t0 = QF(E(G->self)->ad_lostenemy);
		if (QI(t0))
		{
			t1 = E(G->self)->ad_losttimer < G->time;
		}
		if (t0 && t1)
		{
			// self.ad_losttimer = ad_LARGE_TIMER;
			QSETF(G->self, fld::ad_losttimer, 575506, G->ad_LARGE_TIMER);
			// if (self.ad_lostenemy.health < 0) self.ad_lostenemy = world;
			if (E(E(G->self)->ad_lostenemy)->health < 0.0f)
			{
				QSETI(G->self, fld::ad_lostenemy, 575512, G->world);
				// else {
				// self.enemy = self.ad_lostenemy;
			}
			else
			{
				QSETI(G->self, fld::enemy, 575516, E(G->self)->ad_lostenemy);
				// self.think = self.ad_th_run;
				t1 = QF(QCPP_ADDRESS(G->self, fld::think, 575519));
				QCPP_STOREP(QI(t1), E(G->self)->ad_th_run);
				// self.state = ad_LOST_STATE_RUN;
				QSETF(G->self, fld::state, 575521, G->AID_LAVA_NAILS_);
				// ad_FoundHuntTarget(ad_FALSE);
				qc::ad_FoundHuntTarget(G->cVR_OffHand);
				// if (self.state == ad_LOST_STATE_STAND || self.state == ad_LOST_STATE_WALK) {
			}
		}
	}
	t0 = E(G->self)->state == G->VR_ATT_DAGGER_;
	if (!QI(t0))
	{
		t1 = E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// if (self.count == 0 && self.ad_idlereverse) {
		t1 = E(G->self)->ad_idlereverse;
		if ((E(G->self)->count == 0.0f) && t1)
		{
			// if (self.ad_idlebusy == ad_LOST_TURNLEFT || self.ad_idlebusy == ad_LOST_TURNRIGHT) {
			t0 = E(G->self)->ad_idlebusy == G->AID_LAVA_NAILS_;
			if (!QI(t0))
			{
				t1 = E(G->self)->ad_idlebusy == G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			if (t0 || t1)
			{
				// self.ad_idlebusy = ad_LOST_IDLE;
				QSETF(G->self, fld::ad_idlebusy, 575544, 0.0f);
				// self.ad_idlereverse = ad_FALSE;
				QSETF(G->self, fld::ad_idlereverse, 575546, 0.0f);
				// self.waitmin = time + 2 + random() * 4;
				t0 = G->time + 2.0f;
				t1 = qbi::random() * 4.0f;
				t0 = t0 + t1;
				QSETF(G->self, fld::waitmin, 575552, t0);
			}
			// else if (self.count == ad_LOST_ANIMBLOCK-1 && !self.ad_idlereverse) {
		}
		else
		{
			t0 = E(G->self)->count == 5.0f;
			if (QI(t0))
			{
				t1 = !E(G->self)->ad_idlereverse;
			}
			if (t0 && t1)
			{
				// if (self.state == ad_LOST_STATE_WALK) {
				if (E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					// if (self.ad_idlebusy == ad_LOST_IDLELEFT) {
					if (E(G->self)->ad_idlebusy == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
					{
						// self.ad_idlebusy = ad_LOST_TURNLEFT;
						QSETF(G->self, fld::ad_idlebusy, 575568, G->AID_LAVA_NAILS_);
						// self.ad_idlereverse = ad_TRUE;
						QSETF(G->self, fld::ad_idlereverse, 575570, G->TRUE_);
						// else if (self.ad_idlebusy == ad_LOST_IDLERIGHT) {
					}
					else if (E(G->self)->ad_idlebusy == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
					{
						// self.ad_idlebusy = ad_LOST_TURNRIGHT;
						QSETF(G->self, fld::ad_idlebusy, 575576, G->QVR_HS_RIGHT_HIP_HOLSTER_);
						// self.ad_idlereverse = ad_TRUE;
						QSETF(G->self, fld::ad_idlereverse, 575578, G->TRUE_);
						// else {
						// self.ad_idlebusy = ad_LOST_IDLE;
					}
					else
					{
						QSETF(G->self, fld::ad_idlebusy, 575581, 0.0f);
						// self.waitmin = time + 2 + random() * 4;
						t0 = G->time + 2.0f;
						t1 = qbi::random() * 4.0f;
						t0 = t0 + t1;
						QSETF(G->self, fld::waitmin, 575587, t0);
						// else {
						// if (self.ad_idlebusy == ad_LOST_IDLE && self.waitmin < time) {
					}
				}
				else
				{
					t0 = E(G->self)->ad_idlebusy == G->cVR_OffHand;
					if (QI(t0))
					{
						t1 = E(G->self)->waitmin < G->time;
					}
					if (t0 && t1)
					{
						// self.lip = random();
						F(OFS_RETURN) = qbi::random();
						QSETF(G->self, fld::lip, 575598, F(OFS_RETURN));
						// if (self.lip < 0.4) self.ad_idlebusy = ad_LOST_TURNLEFT;
						if (E(G->self)->lip < 0.400000006f)
						{
							QSETF(G->self, fld::ad_idlebusy, 575603, G->AID_LAVA_NAILS_);
							// else if (self.lip < 0.6) self.ad_idlebusy = ad_LOST_TURNRIGHT;
						}
						else if (E(G->self)->lip < 0.600000024f)
						{
							QSETF(G->self, fld::ad_idlebusy, 575609, G->QVR_HS_RIGHT_HIP_HOLSTER_);
							// else if (self.lip < 0.8) self.ad_idlebusy = ad_LOST_IDLEB;
						}
						else if (E(G->self)->lip < 0.800000012f)
						{
							QSETF(G->self, fld::ad_idlebusy, 575615, G->TRUE_);
							// else self.ad_idlebusy = ad_LOST_IDLEF;
						}
						else
						{
							QSETF(G->self, fld::ad_idlebusy, 575618, G->VR_ATT_DAGGER_);
							// else if (self.ad_idlebusy == ad_LOST_IDLEB || self.ad_idlebusy == ad_LOST_IDLEF) {
						}
					}
					else
					{
						t0 = E(G->self)->ad_idlebusy == G->TRUE_;
						if (!QI(t0))
						{
							t1 = E(G->self)->ad_idlebusy == G->VR_ATT_DAGGER_;
						}
						if (t0 || t1)
						{
							// self.ad_idlebusy = ad_LOST_IDLE;
							QSETF(G->self, fld::ad_idlebusy, 575628, 0.0f);
							// self.waitmin = time + 2 + random() * 4;
							t0 = G->time + 2.0f;
							t1 = qbi::random() * 4.0f;
							t0 = t0 + t1;
							QSETF(G->self, fld::waitmin, 575634, t0);
							// else if (self.ad_idlebusy == ad_LOST_TURNLEFT) {
						}
						else if (E(G->self)->ad_idlebusy == G->AID_LAVA_NAILS_)
						{
							// self.ad_idlebusy = ad_LOST_IDLELEFT;
							QSETF(G->self, fld::ad_idlebusy, 575640, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
							// self.waitmin = time + 2 + random() * 4;
							t0 = G->time + 2.0f;
							t1 = qbi::random() * 4.0f;
							t0 = t0 + t1;
							QSETF(G->self, fld::waitmin, 575646, t0);
							// else if (self.ad_idlebusy == ad_LOST_TURNRIGHT) {
						}
						else if (E(G->self)->ad_idlebusy == G->QVR_HS_RIGHT_HIP_HOLSTER_)
						{
							// self.ad_idlebusy = ad_LOST_IDLERIGHT;
							QSETF(G->self, fld::ad_idlebusy, 575652, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
							// self.waitmin = time + 2 + random() * 4;
							t0 = G->time + 2.0f;
							t1 = qbi::random() * 4.0f;
							t0 = t0 + t1;
							QSETF(G->self, fld::waitmin, 575658, t0);
							// else if (self.ad_idlebusy == ad_LOST_IDLELEFT) {
						}
						else if (E(G->self)->ad_idlebusy == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
						{
							// if (self.waitmin < time && random() < 0.5) {
							if (E(G->self)->waitmin < G->time && qbi::random() < 0.5f)
							{
								// self.ad_idlebusy = ad_LOST_TURNLEFT;
								QSETF(G->self, fld::ad_idlebusy, 575671, G->AID_LAVA_NAILS_);
								// self.ad_idlereverse = ad_TRUE;
								QSETF(G->self, fld::ad_idlereverse, 575673, G->TRUE_);
							}
							// else if (self.ad_idlebusy == ad_LOST_IDLERIGHT) {
						}
						else if (E(G->self)->ad_idlebusy == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
						{
							// if (self.waitmin < time && random() < 0.5) {
							if (E(G->self)->waitmin < G->time && qbi::random() < 0.5f)
							{
								// self.ad_idlebusy = ad_LOST_TURNRIGHT;
								QSETF(G->self, fld::ad_idlebusy, 575686, G->QVR_HS_RIGHT_HIP_HOLSTER_);
								// self.ad_idlereverse = ad_TRUE;
								QSETF(G->self, fld::ad_idlereverse, 575688, G->TRUE_);
							}
							// else {
							// self.ad_idlereverse = ad_FALSE;
						}
					}
				}
			}
		}
	}
	else
	{
		QSETF(G->self, fld::ad_idlereverse, 575691, 0.0f);
		// self.ad_idlebusy = ad_FALSE;
		QSETF(G->self, fld::ad_idlebusy, 575693, 0.0f);
		// if (self.ad_idlereverse) self.count = self.count - 1;
	}
	if (E(G->self)->ad_idlereverse != 0.0f)
	{
		QSETF(G->self, fld::count, 575700, E(G->self)->count - 1.0f);
		// else self.count = self.count + 1;
	}
	else
	{
		QSETF(G->self, fld::count, 575705, E(G->self)->count + 1.0f);
		// if (self.count >= ad_LOST_ANIMBLOCK) self.count = 0;
	}
	if (E(G->self)->count >= G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QSETF(G->self, fld::count, 575710, 0.0f);
	}
	// if (self.count < 0) self.count = ad_LOST_ANIMBLOCK-1;
	if (E(G->self)->count < 0.0f)
	{
		QSETF(G->self, fld::count, 575715, 5.0f);
	}
	// if (self.ad_idlebusy > 0) ad_fstate = self.ad_idlebusy;
	if (E(G->self)->ad_idlebusy > 0.0f)
	{
		ad_fstate = E(G->self)->ad_idlebusy;
	}
	// self.frame = ad_fstate * ad_LOST_ANIMBLOCK + self.count;
	t0 = (ad_fstate * G->QVR_HS_RIGHT_HIP_HOLSTER_) + E(G->self)->count;
	QSETF(G->self, fld::frame, 575724, t0);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 575727, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:230
void ad_lost_flymode ()
{
	QCPP_ENTERF(16621, 11);
	int t0;
	// self.solid = ad_SOLID_SLIDEBOX; // Reset just in case
	QSETF(G->self, fld::solid, 575730, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_FLY; // Turn body into projectile
	QSETF(G->self, fld::movetype, 575732, G->AID_LAVA_NAILS_);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	QSETF(G->self, fld::flags, 575738, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:239
void ad_lost_stepmode ()
{
	QCPP_ENTERF(16622, 13);
	// self.velocity = '0 0 0';   // Back to regular movement
	QSETV3(G->self, fld::velocity, 575741, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';   // Cancel any rotation velocity
	QSETV3(G->self, fld::avelocity, 575743, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.angles_x = self.angles_z = 0; // Reset any X/Y angles
	QSETF(G->self, fld::angles_z, 575745, 0.0f);
	QSETF(G->self, fld::angles_x, 575747, 0.0f);
	// self.solid = ad_SOLID_SLIDEBOX;  // Always reset
	QSETF(G->self, fld::solid, 575749, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;  // Back to discreet movement
	QSETF(G->self, fld::movetype, 575751, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:251
void ad_lost_stand1 ()
{
	QCPP_ENTERF(16623, 4);
	// void() ad_lost_stand1 = [ $idle1, ad_lost_stand1 ] {
	QCPP_STATE(0.0f, G->ad_lost_stand1);
	// if (self.state != ad_LOST_STATE_GUARD) self.state = ad_LOST_STATE_STAND;
	if (E(G->self)->state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QSETF(G->self, fld::state, 575758, G->VR_ATT_DAGGER_);
	}
	// ad_lost_flymode();    // allow velocity updates
	qc::ad_lost_flymode();
	// ad_lost_update(ad_LOST_IDLE);  // Update skin + velocity
	qc::ad_lost_update(G->cVR_OffHand);
	// ad_ai_stand();
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:257
void ad_lost_guard1 ()
{
	QCPP_ENTERF(16624, 3);
	// void() ad_lost_guard1 = { self.state = ad_LOST_STATE_GUARD; ad_lost_stand1(); };
	QSETF(G->self, fld::state, 575765, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_lost_stand1();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:259
void ad_lost_walk1 ()
{
	QCPP_ENTERF(16625, 4);
	// void() ad_lost_walk1 = [ $idle1, ad_lost_walk1 ] {
	QCPP_STATE(0.0f, G->ad_lost_walk1);
	// self.state = ad_LOST_STATE_WALK;
	QSETF(G->self, fld::state, 575770, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_lost_stepmode();   // back to discreet step mode
	qc::ad_lost_stepmode();
	// ad_lost_update(ad_LOST_IDLE);  // Update skin
	qc::ad_lost_update(G->cVR_OffHand);
	// ad_ai_walk(8);
	qc::ad_ai_walk(8.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:265
void ad_lost_run1 ()
{
	QCPP_ENTERF(16626, 4);
	// void() ad_lost_run1 = [ $idle1, ad_lost_run1 ] {
	QCPP_STATE(0.0f, G->ad_lost_run1);
	// self.state = ad_LOST_STATE_RUN;
	QSETF(G->self, fld::state, 575779, G->AID_LAVA_NAILS_);
	// ad_lost_stepmode();   // back to discreet step mode
	qc::ad_lost_stepmode();
	// ad_lost_update(ad_LOST_IDLE);  // Update skin
	qc::ad_lost_update(G->cVR_OffHand);
	// ad_ai_run(8);
	qc::ad_ai_run(8.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:276
void ad_lost_charge_touch ()
{
	QCPP_ENTERF(16627, 11);
	int t0;
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 575787, G->ad_SUB_Null);
	// self.think = self.ad_th_run;
	QSETI(G->self, fld::think, 575790, E(G->self)->ad_th_run);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = QI(E(G->self)->ad_classtype != E(G->other)->ad_classtype);
	if (QF(t0) && E(G->other)->takedamage)
	{
		// ad_T_Damage (other, self, self, ad_DAMAGE_LOSTCHARGE, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, G->self, G->MOVETYPE_BOUNCE_, G->TRUE_);
		// ad_spawn_touchblood (self, other, ad_DAMAGE_LOSTCHARGE*3);
		qc::ad_spawn_touchblood(G->self, G->other, 30.0f);
		// if (other.flags & ad_FL_CLIENT) {
		if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.ad_lostsearch = ad_FALSE;
			QSETF(G->self, fld::ad_lostsearch, 575812, 0.0f);
			// makevectors (self.angles);
			QBUILTIN(qb::makevectors, E(G->self)->angles);
			// other.velocity = other.velocity + (v_forward * 200 + '0 0 50');
			QSETV3(G->other, fld::velocity, 575820, E(G->other)->velocity + ((G->v_forward * 200.0f) + glm::vec3(0.0f, 0.0f, 50.0f)));
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:298
void ad_lost_charge1 ()
{
	QCPP_ENTERF(16628, 6);
	glm::vec3 v0;
	// sound (self, ad_CHAN_WEAPON, "lostsoul/charge.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69255, "lostsoul/charge.wav"), 1.0f, G->TRUE_);
	// self.count = 0;    // reset start of animation block
	QSETF(G->self, fld::count, 575829, 0.0f);
	// ad_lost_flymode();    // allow velocity updates
	qc::ad_lost_flymode();
	// ad_lost_update(ad_LOST_CHARGE); // Update skin
	qc::ad_lost_update(G->AID_PLASMA_);
	// if (ad_skill < ad_SKILL_HARD) self.ad_lostsearch = ad_FALSE;
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_lostsearch, 575836, 0.0f);
	}
	// self.cnt = 0;         // reset speed updates
	QSETF(G->self, fld::cnt, 575838, 0.0f);
	// self.ad_attack_speed = ad_SPEED_LOSTSTART;   // Initial speed
	QSETF(G->self, fld::ad_attack_speed, 575840, G->GH_HOLD_SPEED_);
	// self.pos1 = ad_SUB_orgEnemyTarget() + '0 0 12'; // Aim towards head
	v0 = qc::ad_SUB_orgEnemyTarget() + glm::vec3(0.0f, 0.0f, 12.0f);
	QSETV3(G->self, fld::pos1, 575844, v0);
	// self.pos2 = normalize(self.pos1 - self.origin); // Vector direction
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos1 - E(G->self)->origin));
	QSETV3(G->self, fld::pos2, 575850, QV(OFS_RETURN));
	// self.touch = ad_lost_charge_touch;     // Damage/end function
	QSETI(G->self, fld::touch, 575852, G->ad_lost_charge_touch);
	// self.velocity = self.pos2 * self.ad_attack_speed; // Launch body missile!
	v0 = E(G->self)->pos2 * E(G->self)->ad_attack_speed;
	QSETV3(G->self, fld::velocity, 575857, v0);
	// self.angles = vectoangles(self.velocity);  // Turn straight away
	QBUILTIN(qb::vectoangles, E(G->self)->velocity);
	QSETV3(G->self, fld::angles_x, 575861, QV(OFS_RETURN));
	// self.think = self.ad_th_charge;
	QSETI(G->self, fld::think, 575864, E(G->self)->ad_th_charge);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 575867, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:322
void ad_lost_charge2 ()
{
	QCPP_ENTERF(16629, 3);
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_lost_update(ad_LOST_CHARGE);
	qc::ad_lost_update(G->AID_PLASMA_);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 575877, G->time + 0.100000001f);
	// self.cnt = self.cnt + 1;      // speed updates
	QSETF(G->self, fld::cnt, 575881, E(G->self)->cnt + 1.0f);
	// if (self.cnt > 12) self.think = self.ad_th_run; // End of charge attack
	if (E(G->self)->cnt > 12.0f)
	{
		QSETI(G->self, fld::think, 575887, E(G->self)->ad_th_run);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_speed < ad_SPEED_LOSTMAX)
	if (E(G->self)->ad_attack_speed < G->ad_DEF_GRAVITY)
	{
		// self.ad_attack_speed = self.ad_attack_speed + ad_SPEED_LOSTCHARGE;
		QSETF(G->self, fld::ad_attack_speed, 575895, E(G->self)->ad_attack_speed + G->MG3_BASE_HEALTH_);
	}
	// self.velocity = self.pos2 * self.ad_attack_speed;
	v0 = E(G->self)->pos2 * E(G->self)->ad_attack_speed;
	QSETV3(G->self, fld::velocity, 575900, v0);
	// self.think = self.ad_th_charge;
	QSETI(G->self, fld::think, 575903, E(G->self)->ad_th_charge);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:343
void ad_lost_bite ()
{
	QCPP_ENTERF(16630, 1);
	float ad_ldmg, t0;
	int ad_enemy_targ;
	// ad_enemy_targ = ad_SUB_entEnemyTarget();
	ad_enemy_targ = qc::ad_SUB_entEnemyTarget();
	// if (!ad_enemy_targ) return;
	if (!ad_enemy_targ)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_charge(10);       // Get closer for extra bite
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(10);     // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEELOSTSOUL,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc V
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(575924, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_targ.takedamage < 1) return;
	if (E(ad_enemy_targ)->takedamage < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// sound (self, ad_CHAN_WEAPON, "lostsoul/bite.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69256, "lostsoul/bite.wav"), 1.0f, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 3;
	t0 = qbi::random();
	t0 = t0 + qbi::random();
	t0 = t0 + qbi::random();
	ad_ldmg = t0 * 3.0f;
	// ad_T_Damage (ad_enemy_targ, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(ad_enemy_targ, G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(QF(E(G->self)->enemy)));
	}
	// ad_spawn_touchblood (self, ad_enemy_targ, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self, ad_enemy_targ, ad_ldmg * 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:374
void ad_lost_melee2 ()
{
	QCPP_ENTERF(16631, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_lost_update(ad_LOST_MELEE); // Update skin
	qc::ad_lost_update(G->FL_CLIENT_);
	// self.cnt = self.cnt + 1; // Next frame
	QSETF(G->self, fld::cnt, 575970, E(G->self)->cnt + 1.0f);
	// if (self.cnt == 3) ad_lost_bite();
	if (E(G->self)->cnt == 3.0f)
	{
		qc::ad_lost_bite();
	}
	// if (self.cnt >= 5) {
	if (E(G->self)->cnt >= 5.0f)
	{
		// self.think = self.ad_th_run;
		QSETI(G->self, fld::think, 575980, E(G->self)->ad_th_run);
		// else self.think = ad_lost_melee2;
	}
	else
	{
		QSETI(G->self, fld::think, 575983, G->ad_lost_melee2);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 575986, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:398
void ad_lost_melee1 ()
{
	QCPP_ENTERF(16632, 5);
	// self.count = 0;    // reset start of animation block
	QSETF(G->self, fld::count, 575989, 0.0f);
	// self.cnt = 0;    // Reset bite frame counter
	QSETF(G->self, fld::cnt, 575991, 0.0f);
	// ad_lost_flymode();    // stay in flymode just in case collison probs
	qc::ad_lost_flymode();
	// ad_lost_update(ad_LOST_MELEE); // Update skin
	qc::ad_lost_update(G->FL_CLIENT_);
	// self.think = ad_lost_melee2;
	QSETI(G->self, fld::think, 575996, G->ad_lost_melee2);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 575999, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:411
void ad_lost_growangle ()
{
	QCPP_ENTERF(16633, 6);
	float t0;
	// void() ad_lost_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = E(G->self)->angles.y + E(G->self)->lefty;
	QSETF(G->self, fld::angles_y, 576005, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:412
void ad_lost_grow1 ()
{
	QCPP_ENTERF(16634, 2);
	// void() ad_lost_grow1 = [ $grow1, ad_lost_grow2 ] {};
	QCPP_STATE(66.0f, G->ad_lost_grow2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:413
void ad_lost_grow2 ()
{
	QCPP_ENTERF(16635, 2);
	// void() ad_lost_grow2 = [ $grow2, ad_lost_grow3 ] {ad_lost_growangle();};
	QCPP_STATE(67.0f, G->ad_lost_grow3);
	QCPP_CALL(576011, 0, qct::ad_lost_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:414
void ad_lost_grow3 ()
{
	QCPP_ENTERF(16636, 2);
	// void() ad_lost_grow3 = [ $grow3, ad_lost_grow4 ] {ad_lost_growangle();};
	QCPP_STATE(68.0f, G->ad_lost_grow4);
	QCPP_CALL(576014, 0, qct::ad_lost_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:415
void ad_lost_grow4 ()
{
	QCPP_ENTERF(16637, 2);
	// void() ad_lost_grow4 = [ $grow4, ad_lost_grow5 ] {ad_lost_growangle();};
	QCPP_STATE(69.0f, G->ad_lost_grow5);
	QCPP_CALL(576017, 0, qct::ad_lost_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:416
void ad_lost_grow5 ()
{
	QCPP_ENTERF(16638, 2);
	// void() ad_lost_grow5 = [ $grow5, ad_lost_grow6 ] {ad_lost_growangle();};
	QCPP_STATE(70.0f, G->ad_lost_grow6);
	QCPP_CALL(576020, 0, qct::ad_lost_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:417
void ad_lost_grow6 ()
{
	QCPP_ENTERF(16639, 2);
	// void() ad_lost_grow6 = [ $grow6, ad_lost_grow7 ] {ad_lost_growangle();};
	QCPP_STATE(71.0f, G->ad_lost_grow7);
	QCPP_CALL(576023, 0, qct::ad_lost_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:418
void ad_lost_grow7 ()
{
	QCPP_ENTERF(16640, 2);
	// void() ad_lost_grow7 = [ $grow7, ad_lost_grow8 ] {ad_lost_growangle();};
	QCPP_STATE(72.0f, G->ad_lost_grow8);
	QCPP_CALL(576026, 0, qct::ad_lost_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:419
void ad_lost_grow8 ()
{
	QCPP_ENTERF(16641, 2);
	// void() ad_lost_grow8 = [ $grow8, ad_lost_grow9 ] {ad_lost_growangle();};
	QCPP_STATE(73.0f, G->ad_lost_grow9);
	QCPP_CALL(576029, 0, qct::ad_lost_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:420
void ad_lost_grow9 ()
{
	QCPP_ENTERF(16642, 2);
	// void() ad_lost_grow9 = [ $grow9, ad_lost_grow10] {ad_lost_growangle();};
	QCPP_STATE(74.0f, G->ad_lost_grow10);
	QCPP_CALL(576032, 0, qct::ad_lost_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:421
void ad_lost_grow10 ()
{
	QCPP_ENTERF(16643, 3);
	float t0;
	// void() ad_lost_grow10= [ $grow10, ad_lost_run1 ] {
	QCPP_STATE(75.0f, G->ad_lost_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		QSETF(G->self, fld::health, 576040, E(G->self)->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed(G->self, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = ad_LOST_STATE_RUN;
	QSETF(G->self, fld::state, 576046, G->AID_LAVA_NAILS_);
	// self.count = 0;
	QSETF(G->self, fld::count, 576048, 0.0f);
	// ad_lost_update(ad_LOST_IDLE);  // Update skin
	qc::ad_lost_update(G->cVR_OffHand);
	// self.angles_y = self.angles_y + self.lefty;
	t0 = E(G->self)->angles.y + E(G->self)->lefty;
	QSETF(G->self, fld::angles_y, 576055, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_lost_stand1;
	QSETI(G->self, fld::ad_th_stand, 576059, G->ad_lost_stand1);
	// self.ad_th_altstand = ad_lost_guard1;
	QSETI(G->self, fld::ad_th_altstand, 576061, G->ad_lost_guard1);
	// self.ad_th_walk = ad_lost_walk1;
	QSETI(G->self, fld::ad_th_walk, 576063, G->ad_lost_walk1);
	// self.ad_th_run = ad_lost_run1;
	QSETI(G->self, fld::ad_th_run, 576065, G->ad_lost_run1);
	// self.ad_th_melee = ad_lost_melee1;
	QSETI(G->self, fld::ad_th_melee, 576067, G->ad_lost_melee1);
	// self.ad_th_missile = ad_lost_charge1;
	QSETI(G->self, fld::ad_th_missile, 576069, G->ad_lost_charge1);
	// self.ad_th_charge = ad_lost_charge2;
	QSETI(G->self, fld::ad_th_charge, 576071, G->ad_lost_charge2);
	// if (self.health > 0 && self.enemy) {
	if ((E(G->self)->health > 0.0f) && QF(E(G->self)->enemy))
	{
		// ad_ai_face();
		qc::ad_ai_face();
		// self.think = self.ad_th_missile;
		QSETI(G->self, fld::think, 576080, E(G->self)->ad_th_missile);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:457
void ad_lost_grow ()
{
	QCPP_ENTERF(16644, 7);
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_run, 576083, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_walk, 576085, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_stand, 576087, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETF(G->self, fld::lefty, 576092, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		QSETF(G->self, fld::lefty, 576095, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound();
	// ad_lost_stepmode();
	qc::ad_lost_stepmode();
	// ad_lost_grow1();
	qc::ad_lost_grow1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:471
void ad_lost_inpain ()
{
	QCPP_ENTERF(16645, 2);
	// ad_lost_update(self.ad_attack_rage);
	qc::ad_lost_update(E(G->self)->ad_attack_rage);
	// self.ad_inpain = self.ad_inpain + 1;
	QSETF(G->self, fld::ad_inpain, 576105, E(G->self)->ad_inpain + 1.0f);
	// if (self.ad_inpain >= 5) self.think = self.ad_th_run;
	if (E(G->self)->ad_inpain >= 5.0f)
	{
		QSETI(G->self, fld::think, 576111, E(G->self)->ad_th_run);
		// else self.think = ad_lost_inpain;
	}
	else
	{
		QSETI(G->self, fld::think, 576114, G->ad_lost_inpain);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 576117, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:484
void ad_lost_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(16646, 3);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.state != ad_LOST_STATE_PAIN) {
	if (E(G->self)->state != G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// ad_lost_stepmode();
		qc::ad_lost_stepmode();
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
	}
	// if (ad_infront(ad_attacker)) self.ad_attack_rage = ad_LOST_PAINB; // Hit from infront
	t0 = qc::ad_infront(ad_attacker) != 0.0f;
	if (QI(t0))
	{
		QSETF(G->self, fld::ad_attack_rage, 576137, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// else self.ad_attack_rage = ad_LOST_PAINF;      // Hit from behind
	}
	else
	{
		QSETF(G->self, fld::ad_attack_rage, 576140, G->MOVETYPE_BOUNCE_);
		// self.state = ad_LOST_STATE_PAIN;
	}
	QSETF(G->self, fld::state, 576142, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_inpain = self.count = 0;
	QSETF(G->self, fld::count, 576144, 0.0f);
	QSETF(G->self, fld::ad_inpain, 576146, 0.0f);
	// ad_lost_inpain();
	qc::ad_lost_inpain();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:506
void ad_lost_die1 ()
{
	QCPP_ENTERF(16647, 2);
	// void() ad_lost_die1 = [ $pain1, ad_lost_die2 ] {};
	QCPP_STATE(54.0f, G->ad_lost_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:507
void ad_lost_die2 ()
{
	QCPP_ENTERF(16648, 7);
	float t0;
	// void() ad_lost_die2 = [ $pain2, ad_lost_die2 ] {
	QCPP_STATE(55.0f, G->ad_lost_die2);
	// ad_T_RadiusDamage (self, self, ad_DAMAGE_LOSTSOUL, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage(G->self, G->self, G->IID_ANTIGRAV_, G->world, G->FL_CLIENT_);
	// if (random() < 0.5) self.lip = ad_EXPLODE_SMALL;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETF(G->self, fld::lip, 576162, G->TRUE_);
		// else if (random() < 0.9) self.lip = ad_EXPLODE_MED;
	}
	else
	{
		t0 = qbi::random() < 0.899999976f;
		if (QI(t0))
		{
			QSETF(G->self, fld::lip, 576168, G->VR_ATT_DAGGER_);
			// else self.lip = ad_EXPLODE_BIG;
		}
		else
		{
			QSETF(G->self, fld::lip, 576171, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// ad_SpawnExplosion(self.lip, self.origin, "lostsoul/death.wav");
		}
	}
	qc::ad_SpawnExplosion(E(G->self)->lip, E(G->self)->origin, QSTR(69257, "lostsoul/death.wav"));
	// ad_entity_remove(self, 0.1);
	qc::ad_entity_remove(G->self, 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:520
void ad_lost_die ()
{
	QCPP_ENTERF(16649, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// self.flags = self.flags | ad_FL_FLY;
	QSETF(G->self, fld::flags, 576184, (float)((int)E(G->self)->flags | (int)G->TRUE_));
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 576186, 0.0f);
	// ad_lost_die1();
	qc::ad_lost_die1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:535
void ad_monster_lostsoul ()
{
	QCPP_ENTERF(16650, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_lostsoul.mdl";
	QSETI(G->self, fld::mdl, 576194, QSTR(69258, "progs/mon_lostsoul.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_idle_sound = "lostsoul/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 576198, QSTR(69259, "lostsoul/idle1.wav"));
	// self.ad_idle_sound2 = "lostsoul/idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 576200, QSTR(69260, "lostsoul/idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_sound ("lostsoul/charge.wav");  // charge hiss/scream
	QBUILTIN(qb::precache_sound, QSTR(69255, "lostsoul/charge.wav"));
	// precache_sound ("lostsoul/bite.wav");  // chomp with teeth
	QBUILTIN(qb::precache_sound, QSTR(69256, "lostsoul/bite.wav"));
	// self.ad_pain_sound = "lostsoul/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 576210, QSTR(69261, "lostsoul/pain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound ("lostsoul/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(69257, "lostsoul/death.wav"));
	// if (self.ad_classtype != ad_CT_CACHELOSTSOUL) ad_setup_lostsoul();
	if (E(G->self)->ad_classtype != G->ad_CT_CACHELOSTSOUL)
	{
		qc::ad_setup_lostsoul();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:559
void ad_monster_skullwizminion ()
{
	QCPP_ENTERF(16651, 3);
	// self.ad_classtype = ad_CT_CACHELOSTSOUL;
	QSETF(G->self, fld::ad_classtype, 576221, G->ad_CT_CACHELOSTSOUL);
	// ad_monster_lostsoul();
	qc::ad_monster_lostsoul();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:566
void ad_setup_lostsoul ()
{
	QCPP_ENTERF(16652, 7);
	int t0;
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 576225, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 576227, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 576232, G->TRUE_);
	}
	// if (self.health < 1) self.health = 30;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 576237, 30.0f);
	}
	// self.yaw_speed = 35;   // Really fast at turning
	QSETF(G->self, fld::yaw_speed, 576239, 35.0f);
	// self.ad_gibhealth = ad_MON_NEVERGIB; // Cannot be gibbed by weapons
	QSETF(G->self, fld::ad_gibhealth, 576241, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 576243, 0.0f);
	// self.ad_pain_flinch = 10;   // Always go into pain
	QSETF(G->self, fld::ad_pain_flinch, 576245, 10.0f);
	// self.ad_blockudeath = ad_TRUE;  // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 576247, G->TRUE_);
	// self.ad_steptype = ad_FS_FLYING;  // Silent feet
	QSETF(G->self, fld::ad_steptype, 576249, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;  // No long pain animation
	QSETF(G->self, fld::ad_pain_longanim, 576251, 0.0f);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (E(G->self)->height < 1.0f)
	{
		QSETF(G->self, fld::height, 576256, G->VR_HANDGUARD_MAIN_);
	}
	// self.ad_meleeattack = time + 4; // no rotation at spawn
	QSETF(G->self, fld::ad_meleeattack, 576259, G->time + 4.0f);
	// self.mangle = self.angles;  // idle rotate left/right
	QSETV3(G->self, fld::mangle, 576262, E(G->self)->angles);
	// self.ad_idlebusy = 0;    // Tilt/turn head animations
	QSETF(G->self, fld::ad_idlebusy, 576264, 0.0f);
	// self.ad_idlereverse = ad_FALSE;  // Reverse direction for idle
	QSETF(G->self, fld::ad_idlereverse, 576266, 0.0f);
	// if (self.ad_velocityfriction <= 0) self.ad_velocityfriction = 0.8 + (random() * 0.1);
	if (E(G->self)->ad_velocityfriction <= 0.0f)
	{
		t0 = QI(qbi::random() * 0.100000001f);
		QSETF(G->self, fld::ad_velocityfriction, 576274, 0.800000012f + QF(t0));
	}
	// self.ad_exactskin = rint(random()*5); // Randomize eye glow
	F(OFS_RETURN) = qbi::rint(qbi::random() * 5.0f);
	QSETF(G->self, fld::ad_exactskin, 576279, F(OFS_RETURN));
	// self.ad_lostenemy = world;    // Setup old enemy
	QSETI(G->self, fld::ad_lostenemy, 576281, G->world);
	// self.ad_losttimer = ad_LARGE_TIMER;  // Stop lost timer
	QSETF(G->self, fld::ad_losttimer, 576283, G->ad_LARGE_TIMER);
	// self.ad_lostsearch = ad_FALSE;   // Not searching for an enemy
	QSETF(G->self, fld::ad_lostsearch, 576285, 0.0f);
	// self.ad_deathstring = " was found by a Lost Soul\n";
	QSETI(G->self, fld::ad_deathstring, 576287, QSTR(69262, " was found by a Lost Soul\n"));
	// self.ad_poisonous = ad_FALSE;
	QSETF(G->self, fld::ad_poisonous, 576289, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 576291, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 576293, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 576295, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 576297, 0.0f);
	// self.ad_th_checkattack = ad_LostCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 576299, G->ad_LostCheckAttack);
	// self.ad_th_pain = ad_lost_pain;
	QSETI(G->self, fld::ad_th_pain, 576301, G->ad_lost_pain);
	// self.ad_th_die = ad_lost_die;
	QSETI(G->self, fld::ad_th_die, 576303, G->ad_lost_die);
	// if (self.ad_classtype == ad_CT_MINIONLOSTSOUL) {
	if (E(G->self)->ad_classtype == G->ad_CT_MINIONLOSTSOUL)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_lost_grow;
		QSETI(G->self, fld::ad_th_run, 576308, G->ad_lost_grow);
		QSETI(G->self, fld::ad_th_walk, 576310, G->ad_lost_grow);
		QSETI(G->self, fld::ad_th_stand, 576312, G->ad_lost_grow);
		// self.ad_th_missile = ad_SUB_Null;
		QSETI(G->self, fld::ad_th_missile, 576314, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_lost_stand1;
	}
	else
	{
		QSETI(G->self, fld::ad_th_stand, 576317, G->ad_lost_stand1);
		// self.ad_th_altstand = ad_lost_guard1;
		QSETI(G->self, fld::ad_th_altstand, 576319, G->ad_lost_guard1);
		// self.ad_th_walk = ad_lost_walk1;
		QSETI(G->self, fld::ad_th_walk, 576321, G->ad_lost_walk1);
		// self.ad_th_run = ad_lost_run1;
		QSETI(G->self, fld::ad_th_run, 576323, G->ad_lost_run1);
		// self.ad_th_melee = ad_lost_melee1;
		QSETI(G->self, fld::ad_th_melee, 576325, G->ad_lost_melee1);
		// self.ad_th_missile = ad_lost_charge1;
		QSETI(G->self, fld::ad_th_missile, 576327, G->ad_lost_charge1);
		// self.ad_th_charge = ad_lost_charge2;
		QSETI(G->self, fld::ad_th_charge, 576329, G->ad_lost_charge2);
		// self.ad_classtype = ad_CT_MONLOSTSOUL;
	}
	QSETF(G->self, fld::ad_classtype, 576331, G->ad_CT_MONLOSTSOUL);
	// self.ad_classgroup = ad_CG_WIZARD;
	QSETF(G->self, fld::ad_classgroup, 576333, G->ad_CG_WIZARD);
	// self.ad_classmove = ad_MON_MOVEFLY;
	QSETF(G->self, fld::ad_classmove, 576335, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_lostsoul.qc:631
void ad_minion_lostsoul (glm::vec3 ad_minion_org, int ad_minion_targ)
{
	QCPP_ENTERF(16653, 2);
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent(ad_minion_org) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_update_minioncount(self, 1);   // Update spawn counters
	qc::ad_update_minioncount(G->self, 1.0f);
	// ad_minion = spawn();
	ad_minion = QBUILTINI(qb::spawn);
	// ad_minion.classname = "monster_lostsoul"; // For function searching
	QSETI(ad_minion, fld::classname, 576349, QSTR(57087, "monster_lostsoul"));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self;     // Spawner Parent Link
	QSETI(ad_minion, fld::owner, 576354, G->self);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	QSETF(ad_minion, fld::flags, 576356, 0.0f);
	QSETF(ad_minion, fld::effects, 576358, 0.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONLOSTSOUL; // Special minion class
	QSETF(ad_minion, fld::ad_classtype, 576360, G->ad_CT_MINIONLOSTSOUL);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	QSETI(ad_minion, fld::enemy, 576362, ad_minion_targ);
	// ad_minion.spawnflags = 0;
	QSETF(ad_minion, fld::spawnflags, 576364, 0.0f);
	// ad_minion.ad_classgroup = ad_CG_WIZARD;   // Don't turn on master
	QSETF(ad_minion, fld::ad_classgroup, 576366, G->ad_CG_WIZARD);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	QSETF(ad_minion, fld::ad_minion_active, 576368, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	QSETF(ad_minion, fld::ad_bodyfadeaway, 576370, G->TRUE_);
	// ad_minion.mdl = "progs/mon_lostsoul.mdl";
	QSETI(ad_minion, fld::mdl, 576372, QSTR(69258, "progs/mon_lostsoul.mdl"));
	// ad_minion.ad_pain_sound = "lostsoul/pain1.wav";
	QSETI(ad_minion, fld::ad_pain_sound, 576374, QSTR(69261, "lostsoul/pain1.wav"));
	// ad_minion.ad_idle_sound = "lostsoul/idle1.wav";
	QSETI(ad_minion, fld::ad_idle_sound, 576376, QSTR(69259, "lostsoul/idle1.wav"));
	// ad_minion.ad_idle_sound2 = "lostsoul/idle2.wav";
	QSETI(ad_minion, fld::ad_idle_sound2, 576378, QSTR(69260, "lostsoul/idle2.wav"));
	// ad_minion.nextthink = time + 0.01;
	QSETF(ad_minion, fld::nextthink, 576381, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_lostsoul;
	QSETI(ad_minion, fld::think, 576383, G->ad_setup_lostsoul);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_lost_update ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_update (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_lost_flymode ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_flymode ();
	QCPP_DONEG();
}
void ad_lost_stepmode ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_stepmode ();
	QCPP_DONEG();
}
void ad_lost_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_stand1 ();
	QCPP_DONEG();
}
void ad_lost_guard1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_guard1 ();
	QCPP_DONEG();
}
void ad_lost_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_walk1 ();
	QCPP_DONEG();
}
void ad_lost_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_run1 ();
	QCPP_DONEG();
}
void ad_lost_charge_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_charge_touch ();
	QCPP_DONEG();
}
void ad_lost_charge1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_charge1 ();
	QCPP_DONEG();
}
void ad_lost_charge2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_charge2 ();
	QCPP_DONEG();
}
void ad_lost_bite ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_bite ();
	QCPP_DONEG();
}
void ad_lost_melee2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_melee2 ();
	QCPP_DONEG();
}
void ad_lost_melee1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_melee1 ();
	QCPP_DONEG();
}
void ad_lost_growangle ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_growangle ();
	QCPP_DONEG();
}
void ad_lost_grow1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow1 ();
	QCPP_DONEG();
}
void ad_lost_grow2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow2 ();
	QCPP_DONEG();
}
void ad_lost_grow3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow3 ();
	QCPP_DONEG();
}
void ad_lost_grow4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow4 ();
	QCPP_DONEG();
}
void ad_lost_grow5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow5 ();
	QCPP_DONEG();
}
void ad_lost_grow6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow6 ();
	QCPP_DONEG();
}
void ad_lost_grow7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow7 ();
	QCPP_DONEG();
}
void ad_lost_grow8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow8 ();
	QCPP_DONEG();
}
void ad_lost_grow9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow9 ();
	QCPP_DONEG();
}
void ad_lost_grow10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow10 ();
	QCPP_DONEG();
}
void ad_lost_grow ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_grow ();
	QCPP_DONEG();
}
void ad_lost_inpain ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_inpain ();
	QCPP_DONEG();
}
void ad_lost_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_lost_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_die1 ();
	QCPP_DONEG();
}
void ad_lost_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_die2 ();
	QCPP_DONEG();
}
void ad_lost_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_lost_die ();
	QCPP_DONEG();
}
void ad_monster_lostsoul ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_lostsoul ();
	QCPP_DONEG();
}
void ad_monster_skullwizminion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_skullwizminion ();
	QCPP_DONEG();
}
void ad_setup_lostsoul ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_lostsoul ();
	QCPP_DONEG();
}
void ad_minion_lostsoul ()
{
	float *const qg = qcvm->globals;
	qc::ad_minion_lostsoul (QV(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
