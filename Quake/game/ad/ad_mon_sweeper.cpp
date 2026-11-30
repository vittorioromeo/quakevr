// ad_mon_sweeper.cpp -- the game code of QuakeC's ad/ad_mon_sweeper.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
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
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int skin = 31;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int alpha = 662;
constexpr int t_width = 501;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int ad_walkframe = 3033;
constexpr int ad_idlebusy = 3502;
constexpr int velocity = 16;
constexpr int ad_idleframe = 3505;
constexpr int lefty = 471;
constexpr int ad_attack_timer = 3424;
constexpr int lip = 528;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int ad_attack_finished = 3034;
constexpr int angles_z = 21;
constexpr int ad_attack_track = 3412;
constexpr int ad_attack_chance = 3421;
constexpr int ad_weaponstate = 3462;
constexpr int ad_pain_finished = 3035;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int pos2 = 533;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int ad_gibtype = 3819;
constexpr int takedamage = 59;
constexpr int ad_bouncegrenade = 3406;
constexpr int ad_reflectnails = 3409;
constexpr int ad_reflectlightning = 3407;
constexpr int ad_reflectplasma = 3408;
constexpr int ad_reflectaxe = 3410;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_part_active = 3711;
constexpr int ad_spr_frame = 3747;
constexpr int ad_part_vol = 3765;
constexpr int ad_part_limit = 3749;
constexpr int ad_part_life = 3750;
constexpr int ad_part_ofs = 3751;
constexpr int ad_part_vel = 3758;
constexpr int ad_part_emitter = 3704;
constexpr int use = 43;
constexpr int spawnflags = 89;
constexpr int ad_target2 = 3220;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int mdl = 496;
constexpr int ad_weaponglow = 3464;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib4mdl = 3784;
constexpr int ad_gib5mdl = 3785;
constexpr int ad_idle_sound = 3507;
constexpr int ad_exactskin = 3383;
constexpr int ad_part_trstyle = 3722;
constexpr int ad_attack_proj2 = 3451;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_death_sound = 3497;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_blockudeath = 3820;
constexpr int ad_poisonous = 3098;
constexpr int height = 536;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_meleeoffset = 3458;
constexpr int ad_attack_offset = 3428;
constexpr int yaw_speed = 86;
constexpr int ad_velocityfriction = 3469;
constexpr int ad_sight_nofront = 3517;
constexpr int ad_deathstring = 3500;
constexpr int ad_think1 = 3067;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int traceline = 15;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_sweeper.qc:102
void ad_sweeper_create_attachment ()
{
	QCPP_ENTERF(18370, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 593959, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 593962, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 593965, G->VR_WZ_REACH_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:113
void ad_sweeper_finish_attachment ()
{
	QCPP_ENTERF(18371, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		QSETF(E(G->self)->ad_attachment, fld::state, 593974, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:122
void ad_sweeper_remove_attachment ()
{
	QCPP_ENTERF(18372, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 593980, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 593984, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:131
void ad_sweeper_setup_attachment ()
{
	QCPP_ENTERF(18373, 2);
	// if (!self.ad_attachment) ad_sweeper_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_sweeper_create_attachment();
	}
	// self.ad_attachment.state = ad_STATE_ON;
	QSETF(E(G->self)->ad_attachment, fld::state, 593991, G->TRUE_);
	// setmodel(self.ad_attachment, self.ad_weaponglow);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(G->self)->ad_weaponglow));
	// self.ad_attachment.skin = 0;
	QSETF(E(G->self)->ad_attachment, fld::skin, 593997, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:141
void ad_sweeper_update_attachment ()
{
	QCPP_ENTERF(18374, 3);
	int t0, t1;
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 594005, E(G->self)->angles);
	// self.ad_attachment.frame = self.frame;
	QSETF(E(G->self)->ad_attachment, fld::frame, 594009, E(G->self)->frame);
	// self.ad_attachment.alpha = 0.3 + random()*0.7;
	t0 = E(G->self)->ad_attachment;
	t1 = QI(qbi::random() * 0.699999988f);
	QSETF(t0, fld::alpha, 594015, 0.300000012f + QF(t1));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:150
void ad_sweeper_frame ()
{
	QCPP_ENTERF(18375, 3);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_SW_DEATH) return;
	if (E(G->self)->state == G->IID_LAVA_SUPER_NAILGUN_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.t_width < time) {
	if (E(G->self)->t_width < G->time)
	{
		// self.t_width = time + 0.9;
		QSETF(G->self, fld::t_width, 594030, G->time + 0.899999976f);
		// sound (self, ad_CHAN_AUTO, "sweeper/idledrone1.wav", 0.5, ad_ATTN_WEAPON);
		qc::sound(G->self, G->cVR_OffHand, QSTR(69774, "sweeper/idledrone1.wav"), 0.5f, G->VR_MELEE_WRIST_SWING_);
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 594039);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_sweeper_frame;
	QSETI(G->self, fld::think, 594041, G->ad_sweeper_frame);
	// if (self.ad_walkframe == 0 && !self.enemy) ad_monster_idle_sound();
	t0 = E(G->self)->ad_walkframe == 0.0f;
	if (QI(t0))
	{
		t1 = QI(QCPP_ENOT(E(G->self)->enemy));
	}
	if (t0 && QF(t1))
	{
		qc::ad_monster_idle_sound();
	}
	// if (self.state == ad_SW_WALK2STAND) {
	if (E(G->self)->state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594054, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594056, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		QSETF(G->self, fld::ad_walkframe, 594060, E(G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E(G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_idlebusy = time + 0.5;
			t1 = QCPP_ADDRESS(G->self, fld::ad_idlebusy, 594066);
			QCPP_STOREP(t1, QI(G->time + 0.5f));
			// self.ad_walkframe = 0;
			QSETF(G->self, fld::ad_walkframe, 594068, 0.0f);
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity, 594070, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.state = ad_SW_STAND;
			QSETF(G->self, fld::state, 594072, 0.0f);
			// else self.frame = $wakeup1 + (ad_SW_ANIMBLEND - self.ad_walkframe);
		}
		else
		{
			t1 = QCPP_ADDRESS(G->self, fld::frame, 594078);
			QCPP_STOREP(t1, QI(11.0f + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ - E(G->self)->ad_walkframe)));
			// else if (self.state == ad_SW_RUN2STAND) {
		}
	}
	else if (E(G->self)->state == G->IID_WETSUIT_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594084, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594086, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		QSETF(G->self, fld::ad_walkframe, 594090, E(G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E(G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_idlebusy = time + 0.5;
			t1 = QCPP_ADDRESS(G->self, fld::ad_idlebusy, 594096);
			QCPP_STOREP(t1, QI(G->time + 0.5f));
			// self.ad_walkframe = 0;
			QSETF(G->self, fld::ad_walkframe, 594098, 0.0f);
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity, 594100, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.state = ad_SW_STAND;
			QSETF(G->self, fld::state, 594102, 0.0f);
			// else self.frame = $open1 + (ad_SW_ANIMBLEND - self.ad_walkframe);
		}
		else
		{
			t1 = QCPP_ADDRESS(G->self, fld::frame, 594108);
			QCPP_STOREP(t1, QI(31.0f + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ - E(G->self)->ad_walkframe)));
			// if (self.state == ad_SW_STAND) {
		}
	}
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594113, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_FLY;
		QSETF(G->self, fld::movetype, 594115, G->AID_LAVA_NAILS_);
		// if (self.ad_walkframe == 0 && !(self.spawnflags & ad_MON_SWEEPER_SHIELD)) {
		t0 = E(G->self)->ad_walkframe == 0.0f;
		if (QI(t0))
		{
			t1 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		}
		if (t0 && QF(t1))
		{
			// self.ad_idleframe = $stand1;
			QSETF(G->self, fld::ad_idleframe, 594125, 1.0f);
			// if (random() < ad_MON_IDLE_ANIMATION && self.ad_idlebusy < time) {
			F(OFS_RETURN) = qbi::random();
			t0 = F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->ad_idlebusy < G->time);
			}
			if (t0 && QF(t1))
			{
				// self.ad_idlebusy = time + 0.5;
				QSETF(G->self, fld::ad_idlebusy, 594135, G->time + 0.5f);
				// if (self.lefty) self.ad_idleframe = $idleA1;
				if (E(G->self)->lefty != 0.0f)
				{
					QSETF(G->self, fld::ad_idleframe, 594140, 71.0f);
					// else self.ad_idleframe = $idleB1;
				}
				else
				{
					QSETF(G->self, fld::ad_idleframe, 594143, 81.0f);
					// self.lefty = 1 - self.lefty;
				}
				QSETF(G->self, fld::lefty, 594147, 1.0f - E(G->self)->lefty);
			}
			// self.frame = self.ad_idleframe + self.ad_walkframe;
		}
		t0 = E(G->self)->ad_idleframe + E(G->self)->ad_walkframe;
		QSETF(G->self, fld::frame, 594152, t0);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 594156);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) self.ad_walkframe = 0;
		if (E(G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			QSETF(G->self, fld::ad_walkframe, 594161, 0.0f);
		}
		// if (self.velocity_x == 0 && self.velocity_y == 0) {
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
				QSETF(G->self, fld::ad_attack_timer, 594174, G->time + 1.0f);
				// if (self.lip < 1) self.lip = 1;
				if (E(G->self)->lip < 1.0f)
				{
					QSETF(G->self, fld::lip, 594179, 1.0f);
					// else self.lip = -1;
				}
				else
				{
					QSETF(G->self, fld::lip, 594182, -1.0f);
					// self.velocity_z = 4 * self.lip;
				}
				QSETF(G->self, fld::velocity_z, 594186, 4.0f * E(G->self)->lip);
			}
			// else {
			// self.velocity = self.velocity * self.ad_velocityfriction;
		}
		else
		{
			v0 = E(G->self)->velocity * E(G->self)->ad_velocityfriction;
			QSETV3(G->self, fld::velocity, 594192, v0);
			// if (self.velocity_x > -5 && self.velocity_x < 5) self.velocity_x = 0;
			t0 = E(G->self)->velocity.x > -5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.x < 5.0f);
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::velocity, 594201, 0.0f);
			}
			// if (self.velocity_y > -5 && self.velocity_y < 5) self.velocity_y = 0;
			t0 = E(G->self)->velocity.y > -5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.y < 5.0f);
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::velocity_y, 594210, 0.0f);
			}
			// if (self.velocity_z > -5 && self.velocity_z < 5) self.velocity_z = 0;
			t0 = E(G->self)->velocity.z > -5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.z < 5.0f);
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::velocity_z, 594219, 0.0f);
			}
			// self.ad_attack_finished = time + 0.5;
			QSETF(G->self, fld::ad_attack_finished, 594222, G->time + 0.5f);
			// if (self.spawnflags & ad_MON_SWEEPER_SHIELD) ad_sweeper_update_attachment();
		}
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			qc::ad_sweeper_update_attachment();
			// else ad_ai_stand();
		}
		else
		{
			qc::ad_ai_stand();
			// if (self.state == ad_SW_STAND2WALK) {
		}
	}
	if (E(G->self)->state == G->TRUE_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594234, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594236, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		QSETF(G->self, fld::ad_walkframe, 594240, E(G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E(G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_walkframe = 0;
			QSETF(G->self, fld::ad_walkframe, 594245, 0.0f);
			// self.state = ad_SW_WALK;
			QSETF(G->self, fld::state, 594247, G->AID_LAVA_NAILS_);
			// else self.frame = $wakeup1 + self.ad_walkframe;
		}
		else
		{
			QSETF(G->self, fld::frame, 594252, 11.0f + E(G->self)->ad_walkframe);
			// else if (self.state == ad_SW_RUN2WALK) {
		}
	}
	else if (E(G->self)->state == G->IID_EMPATHY_SHIELDS_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594258, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594260, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		QSETF(G->self, fld::ad_walkframe, 594264, E(G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E(G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_walkframe = 0;
			QSETF(G->self, fld::ad_walkframe, 594269, 0.0f);
			// self.state = ad_SW_WALK;
			QSETF(G->self, fld::state, 594271, G->AID_LAVA_NAILS_);
			// else self.frame = $open1 + (ad_SW_ANIMBLEND - self.ad_walkframe);
		}
		else
		{
			QSETF(G->self, fld::frame, 594277, 31.0f + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ - E(G->self)->ad_walkframe));
			// if (self.state == ad_SW_WALK) {
		}
	}
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594282, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594284, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 594286, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.frame = $walk1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 594290, 21.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		QSETF(G->self, fld::ad_walkframe, 594294, E(G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) self.ad_walkframe = 0;
		if (E(G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			QSETF(G->self, fld::ad_walkframe, 594299, 0.0f);
		}
		// ad_ai_walk(6);
		qc::ad_ai_walk(6.0f);
	}
	// if (self.state == ad_SW_STAND2RUN) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594306, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594308, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		QSETF(G->self, fld::ad_walkframe, 594312, E(G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E(G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_walkframe = 0;
			QSETF(G->self, fld::ad_walkframe, 594317, 0.0f);
			// self.state = ad_SW_RUN;
			QSETF(G->self, fld::state, 594319, G->MOVETYPE_BOUNCE_);
			// else self.frame = $open1 + self.ad_walkframe;
		}
		else
		{
			QSETF(G->self, fld::frame, 594324, 31.0f + E(G->self)->ad_walkframe);
			// else if (self.state == ad_SW_WALK2RUN) {
		}
	}
	else if (E(G->self)->state == G->AID_PLASMA_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594330, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594332, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		QSETF(G->self, fld::ad_walkframe, 594336, E(G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E(G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_walkframe = 0;
			QSETF(G->self, fld::ad_walkframe, 594341, 0.0f);
			// self.state = ad_SW_RUN;
			QSETF(G->self, fld::state, 594343, G->MOVETYPE_BOUNCE_);
			// else self.frame = $open1 + self.ad_walkframe;
		}
		else
		{
			QSETF(G->self, fld::frame, 594348, 31.0f + E(G->self)->ad_walkframe);
			// if (self.state == ad_SW_RUN) {
		}
	}
	if (E(G->self)->state == G->MOVETYPE_BOUNCE_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594353, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594355, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 594357, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.frame = $run1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 594361, 41.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		QSETF(G->self, fld::ad_walkframe, 594365, E(G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) self.ad_walkframe = 0;
		if (E(G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			QSETF(G->self, fld::ad_walkframe, 594370, 0.0f);
		}
		// ad_enemy_vis = ad_visible(ad_SUB_entEnemyTarget());
		G->ad_enemy_vis = qc::ad_visible(QI(QF(qc::ad_SUB_entEnemyTarget())));
		// if (ad_enemy_vis) ad_ai_run(12);
		if (G->ad_enemy_vis != 0.0f)
		{
			qc::ad_ai_run(12.0f);
			// else ad_ai_run(0);
		}
		else
		{
			qc::ad_ai_run(0.0f);
			// if (self.ad_movespeed != 0) ad_ai_face();
		}
		if (E(G->self)->ad_movespeed != 0.0f)
		{
			qc::ad_ai_face();
		}
		// if (self.state == ad_SW_PAIN) {
	}
	if (E(G->self)->state == G->IID_LAVA_NAILGUN_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594390, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594392, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		QSETF(G->self, fld::ad_walkframe, 594396, E(G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) {
		if (E(G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			// self.angles_x = self.angles_z = 0; // reset pitch/roll
			QSETF(G->self, fld::angles_z, 594401, 0.0f);
			QSETF(G->self, fld::angles, 594403, 0.0f);
			// self.ad_walkframe = 0;     // reset animation
			QSETF(G->self, fld::ad_walkframe, 594405, 0.0f);
			// self.state = ad_SW_RUN;    // Back to running
			QSETF(G->self, fld::state, 594407, G->MOVETYPE_BOUNCE_);
			// else {
			goto s594545;
		}
		// self.angles = self.angles + (self.pos1 * 0.25);
		QSETV3(G->self, fld::angles, 594414, E(G->self)->angles + (E(G->self)->pos1 * 0.25f));
		// self.frame = $spin1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 594418, 51.0f + E(G->self)->ad_walkframe);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_SW_ATTACKSPIN) {
	if (E(G->self)->state == G->VR_GRAB_AMMO_POUCH_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594424, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594426, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.frame = $spin1 + self.ad_walkframe;
		t1 = QCPP_ADDRESS(G->self, fld::frame, 594430);
		QCPP_STOREP(t1, QI(51.0f + E(G->self)->ad_walkframe));
		// if (self.ad_walkframe < 2) ad_ai_trackenemy();
		if (E(G->self)->ad_walkframe < 2.0f)
		{
			qc::ad_ai_trackenemy();
		}
		// if (self.ad_walkframe > 0 && self.ad_walkframe < 8) {
		t0 = E(G->self)->ad_walkframe > 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe < 8.0f);
		}
		if (t0 && QF(t1))
		{
			// ad_sweeper_fire_hazard(self.ad_walkframe - 4);
			qc::ad_sweeper_fire_hazard(E(G->self)->ad_walkframe - 4.0f);
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
		QSETF(G->self, fld::ad_walkframe, 594448, E(G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) {
		if (!(E(G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)) goto s594545;
		// self.ad_walkframe = 0;     // reset animation
		QSETF(G->self, fld::ad_walkframe, 594453, 0.0f);
		// self.state = ad_SW_RUN;    // Back to running
		QSETF(G->self, fld::state, 594455, G->MOVETYPE_BOUNCE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_SW_ATTACKMINE) {
	if (E(G->self)->state == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594461, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594463, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.frame = $mine1 + self.ad_walkframe;
		t1 = QCPP_ADDRESS(G->self, fld::frame, 594467);
		QCPP_STOREP(t1, QI(61.0f + E(G->self)->ad_walkframe));
		// if (self.ad_walkframe == 0) self.ad_attack_track = self.enemy.origin;
		if (E(G->self)->ad_walkframe == 0.0f)
		{
			v0 = E(E(G->self)->enemy)->origin;
			QSETV3(G->self, fld::ad_attack_track, 594474, v0);
			// else if (self.ad_walkframe > 0 && self.ad_walkframe < 3) ad_ai_trackenemy();
		}
		else
		{
			t0 = E(G->self)->ad_walkframe > 0.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->ad_walkframe < 3.0f);
			}
			if (t0 && QF(t1))
			{
				qc::ad_ai_trackenemy();
			}
			// if (self.ad_walkframe == 3) ad_sweeper_fire_mine();
		}
		if (E(G->self)->ad_walkframe == 3.0f)
		{
			qc::ad_sweeper_fire_mine();
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
		QSETF(G->self, fld::ad_walkframe, 594491, E(G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) {
		if (!(E(G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)) goto s594545;
		// self.ad_walkframe = 0;     // reset animation
		QSETF(G->self, fld::ad_walkframe, 594496, 0.0f);
		// self.state = ad_SW_RUN;    // Back to running
		QSETF(G->self, fld::state, 594498, G->MOVETYPE_BOUNCE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_SW_ATTACKLASER) {
	if (E(G->self)->state == G->MGP_POISE_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 594504, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 594506, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.frame = $laser1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 594510, 91.0f + E(G->self)->ad_walkframe);
		// ad_ai_trackenemy();
		qc::ad_ai_trackenemy();
		// if (self.ad_walkframe == 3) ad_sweeper_fire_laser(0);
		if (E(G->self)->ad_walkframe == 3.0f)
		{
			qc::ad_sweeper_fire_laser(0.0f);
			// else if (self.ad_walkframe == 5 && ad_skill > ad_SKILL_EASY) ad_sweeper_fire_laser(-2);
		}
		else if ((E(G->self)->ad_walkframe == 5.0f) && (G->ad_skill > G->cVR_OffHand))
		{
			qc::ad_sweeper_fire_laser(-2.0f);
			// else if (self.ad_walkframe == 7 && ad_skill > ad_SKILL_NORMAL) ad_sweeper_fire_laser(2);
		}
		else if ((E(G->self)->ad_walkframe == 7.0f) && (G->ad_skill > G->TRUE_))
		{
			qc::ad_sweeper_fire_laser(2.0f);
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
		QSETF(G->self, fld::ad_walkframe, 594536, E(G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) {
		if (E(G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			// self.ad_walkframe = 0;     // reset animation
			QSETF(G->self, fld::ad_walkframe, 594541, 0.0f);
			// self.state = ad_SW_RUN;    // Back to running
			QSETF(G->self, fld::state, 594543, G->MOVETYPE_BOUNCE_);
		}
		// };
	}
s594545:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:371
void ad_sweeper_stand ()
{
	QCPP_ENTERF(18376, 10);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 594546, 0.0f);
	// self.ad_idlebusy = time + 0.5;
	QSETF(G->self, fld::ad_idlebusy, 594549, G->time + 0.5f);
	// self.ad_idleframe = $stand1;
	QSETF(G->self, fld::ad_idleframe, 594551, 1.0f);
	// if (self.state == ad_SW_WALK) self.state = ad_SW_WALK2STAND;
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		QSETF(G->self, fld::state, 594556, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else if (self.state == ad_SW_RUN) self.state = ad_SW_RUN2STAND;
	}
	else if (E(G->self)->state == G->MOVETYPE_BOUNCE_)
	{
		QSETF(G->self, fld::state, 594562, G->IID_WETSUIT_);
		// else self.state = ad_SW_STAND;
	}
	else
	{
		QSETF(G->self, fld::state, 594565, 0.0f);
		// if (self.spawnflags & ad_MON_SEEK_SHIELD) ad_sweeper_setup_attachment();
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_sweeper_setup_attachment();
	}
	// ad_sweeper_frame();
	qc::ad_sweeper_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:382
void ad_sweeper_walk ()
{
	QCPP_ENTERF(18377, 5);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 594574, 0.0f);
	// if (self.state == ad_SW_STAND) self.state = ad_SW_STAND2WALK;
	if (E(G->self)->state == G->cVR_OffHand)
	{
		QSETF(G->self, fld::state, 594579, G->TRUE_);
		// else if (self.state == ad_SW_RUN) self.state = ad_SW_RUN2WALK;
	}
	else if (E(G->self)->state == G->MOVETYPE_BOUNCE_)
	{
		QSETF(G->self, fld::state, 594585, G->IID_EMPATHY_SHIELDS_);
		// else self.state = ad_SW_WALK;
	}
	else
	{
		QSETF(G->self, fld::state, 594588, G->AID_LAVA_NAILS_);
		// ad_sweeper_frame();
	}
	qc::ad_sweeper_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:390
void ad_sweeper_run ()
{
	QCPP_ENTERF(18378, 5);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 594592, 0.0f);
	// if (self.ad_attack_chance) {
	if (E(G->self)->ad_attack_chance != 0.0f)
	{
		// self.ad_attack_chance = ad_FALSE;
		QSETF(G->self, fld::ad_attack_chance, 594597, 0.0f);
		// self.ad_attack_finished = time + 0.3;
		QSETF(G->self, fld::ad_attack_finished, 594600, G->time + 0.300000012f);
		// self.ad_weaponstate = ad_TRUE; // Default = mines/lasers
		QSETF(G->self, fld::ad_weaponstate, 594602, G->TRUE_);
	}
	// if (self.state == ad_SW_STAND) self.state = ad_SW_STAND2RUN;
	if (E(G->self)->state == G->cVR_OffHand)
	{
		QSETF(G->self, fld::state, 594607, G->VR_ATT_DAGGER_);
		// else if (self.state == ad_SW_WALK) self.state = ad_SW_WALK2RUN;
	}
	else if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		QSETF(G->self, fld::state, 594613, G->AID_PLASMA_);
		// else self.state = ad_SW_RUN;
	}
	else
	{
		QSETF(G->self, fld::state, 594616, G->MOVETYPE_BOUNCE_);
		// ad_sweeper_frame();
	}
	qc::ad_sweeper_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:405
void ad_sweeper_fire ()
{
	QCPP_ENTERF(18379, 8);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 594620, 0.0f);
	// self.ad_pain_finished = time + 1;
	QSETF(G->self, fld::ad_pain_finished, 594623, G->time + 1.0f);
	// if (self.ad_weaponstate) {
	if (E(G->self)->ad_weaponstate != 0.0f)
	{
		// if (self.spawnflags & ad_MON_SWEEPER_LASER) self.state = ad_SW_ATTACKLASER;
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETF(G->self, fld::state, 594632, G->MGP_POISE_);
			// else self.state = ad_SW_ATTACKMINE;
		}
		else
		{
			QSETF(G->self, fld::state, 594635, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// else self.state = ad_SW_ATTACKSPIN;
		}
	}
	else
	{
		QSETF(G->self, fld::state, 594638, G->VR_GRAB_AMMO_POUCH_);
		// ad_sweeper_frame();
	}
	qc::ad_sweeper_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:420
void ad_sweeper_fire_hazard (float ad_offset)
{
	QCPP_ENTERF(18380, 2);
	float ad_targetang, ad_haz_loop;
	int t3;
	glm::vec3 ad_org, ad_torg, ad_dir, ad_ang, ad_avel, v0;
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
	// sound (self, ad_CHAN_WEAPON, "sweeper/hazard_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69775, "sweeper/hazard_fire.wav"), 1.0f, G->TRUE_);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_meleeoffset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_meleeoffset);
	// if (ad_skill < ad_SKILL_HARD) ad_haz_loop = 1;
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		ad_haz_loop = 1.0f;
		// else ad_haz_loop = 2;
	}
	else
	{
		ad_haz_loop = 2.0f;
		// while(ad_haz_loop > 0) {
	}
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_haz_loop > 0.0f)) break;
		// ad_haz_loop = ad_haz_loop - 1;
		ad_haz_loop = ad_haz_loop - 1.0f;
		// ad_torg = ad_SUB_orgEnemyTarget();
		ad_torg = qc::ad_SUB_orgEnemyTarget();
		// ad_torg_x = ad_torg_x + (ad_crandom() * 64);
		t3 = QI(qc::ad_crandom() * 64.0f);
		ad_torg.x = ad_torg.x + QF(t3);
		// ad_torg_y = ad_torg_y + (ad_crandom() * 64);
		t3 = QI(qc::ad_crandom() * 64.0f);
		ad_torg.y = ad_torg.y + QF(t3);
		// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, ad_SPEED_SWEEPER);
		ad_targetang = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_ang = vectoangles(ad_torg - ad_org);
		ad_ang = QBUILTINV(qb::vectoangles, ad_torg - ad_org);
		// ad_ang_x = -ad_targetang; // Negative = upwards angle
		ad_ang.x = 0.0f - ad_targetang;
		// makevectors (ad_ang);
		QBUILTIN(qb::makevectors, ad_ang);
		// ad_dir = ( (v_forward * (1 + random()*0.5)) + (v_right * (ad_offset*0.1)) ) * ad_SPEED_SWEEPER;
		t3 = QI(qbi::random() * 0.5f);
		v0 = G->v_forward * (1.0f + QF(t3));
		ad_dir = (v0 + (G->v_right * (ad_offset * 0.100000001f))) * G->VR_TRAILER_CLEAN_RADIUS_;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
		ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
		// ad_Launch_Hazard(ad_org, ad_dir, ad_avel, ad_CT_PROJ_SWEEPER2);
		qc::ad_Launch_Hazard(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_SWEEPER2);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:458
void ad_sweeper_fire_laser (float ad_offset)
{
	QCPP_ENTERF(18381, 2);
	glm::vec3 ad_org, ad_dir, ad_vec;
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
	// if ( !ad_visxray(ad_SUB_entEnemyTarget(), '0 0 0', '0 0 12', ad_FALSE) ) return;
	F(OFS_PARM0) = QF(qc::ad_SUB_entEnemyTarget());
	QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV(OFS_PARM2, glm::vec3(0.0f, 0.0f, 12.0f));
	F(OFS_PARM3) = G->cVR_OffHand;
	QCPP_CALL(594721, 4, qct::ad_visxray);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 594727, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + (v_right * ad_offset);
	ad_org = E(G->self)->origin + (G->v_right * ad_offset);
	// ad_dir = ad_SUB_orgEnemyTarget() + '0 0 12';
	ad_dir = qc::ad_SUB_orgEnemyTarget() + glm::vec3(0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize(ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_SWEEPERPROJ + (ad_skill * ad_SPEED_SWEEPERPROJSKILL);
	QSETF(G->self, fld::ad_attack_speed, 594747, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_LASER, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:485
void ad_sweeper_fire_mine ()
{
	QCPP_ENTERF(18382, 2);
	float ad_veclen, ad_vecdown;
	int t0;
	glm::vec3 ad_org, ad_dir, v0;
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 594764, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "sweeper/mine_launch.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69776, "sweeper/mine_launch.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_SWEEPERPROJ + (ad_skill * ad_SPEED_SWEEPERPROJSKILL);
	QSETF(G->self, fld::ad_attack_speed, 594774, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// traceline(self.origin, self.origin-'0 0 1024', ad_TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 1024.0f), G->TRUE_, G->self);
	// ad_veclen = vlen(self.origin - trace_endpos);
	ad_veclen = qbi::vlen(E(G->self)->origin - G->trace_endpos);
	// if (ad_veclen > 100) ad_veclen = 100;
	if (ad_veclen > 100.0f)
	{
		ad_veclen = 100.0f;
	}
	// ad_vecdown = (ad_veclen*0.004) + (random() * (ad_veclen*0.005));
	t0 = QI(ad_veclen * 0.00400000019f);
	F(OFS_RETURN) = qbi::random();
	ad_vecdown = QF(t0) + (F(OFS_RETURN) * (ad_veclen * 0.00499999989f));
	// ad_dir = normalize(self.ad_attack_track - ad_org) + (-v_up * ad_vecdown);
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->ad_attack_track - ad_org));
	ad_dir = QV(OFS_RETURN) + ((glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * ad_vecdown);
	// ad_Launch_Missile (ad_org, ad_dir, '400 0 0', ad_CT_PROJ_SWEEP1, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(400.0f, 0.0f, 0.0f), G->ad_CT_PROJ_SWEEP1, E(G->self)->ad_attack_speed);
	// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.origin+'0 0 -24', "");
	qc::ad_SpawnExplosion(G->IID_EARTHQUAKE_, E(G->self)->origin + glm::vec3(0.0f, 0.0f, -24.0f), QSTR(53425, ""));
	// ad_SpawnProjectileSmoke(self.origin, 50, -25, -25);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 50.0f, -25.0f, -25.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:521
void ad_sweeper_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(18383, 3);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	}
	t0 = qbi::random() * 10.0f;
	qc::ad_particle_dust(E(G->self)->origin, 10.0f + t0, 16.0f, G->TRUE_);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	// self.pos2 = self.origin - ad_attacker.origin;
	QSETV3(G->self, fld::pos2, 594866, E(G->self)->origin - E(ad_attacker)->origin);
	// self.pos1 = vectoangles(self.pos2);
	QBUILTIN(qb::vectoangles, E(G->self)->pos2);
	QSETV3(G->self, fld::pos1, 594870, QV(OFS_RETURN));
	// self.pos1_y = 0;
	QSETF(G->self, fld::pos1_y, 594872, 0.0f);
	// self.state = ad_SW_PAIN;
	QSETF(G->self, fld::state, 594874, G->IID_LAVA_NAILGUN_);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 594876, 0.0f);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 594878, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:547
void ad_sweeper_die ()
{
	QCPP_ENTERF(18384, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = qbi::random() * 10.0f;
	qc::ad_particle_dust(E(G->self)->origin, 10.0f + t0, 16.0f, G->TRUE_);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound);
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QI(QF(E(G->self)->ad_death_sound)));
	// ad_entity_hide (self);
	qc::ad_entity_hide(G->self);
	// self.state = ad_SW_DEATH;
	QSETF(G->self, fld::state, 594906, G->IID_LAVA_SUPER_NAILGUN_);
	// ad_sweeper_remove_attachment();
	qc::ad_sweeper_remove_attachment();
	// self.max_health = ad_MON_GIBFOUNTAIN;
	QSETF(G->self, fld::max_health, 594909, G->CONTENT_WATER_);
	// self.health = -100;
	QSETF(G->self, fld::health, 594911, -100.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	QSETF(G->self, fld::ad_gibtype, 594913, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 1);      // middle piece with light
	qc::ad_ThrowGib(11.0f, 1.0f);
	// ad_ThrowGib(12, 1 + rint(random()*2));  // top rotating part with spikes
	t0 = 1.0f + qbi::rint(qbi::random() * 2.0f);
	qc::ad_ThrowGib(12.0f, t0);
	// ad_ThrowGib(13, 2 + rint(random()*2));  // bottom rotating part
	t0 = 2.0f + qbi::rint(qbi::random() * 2.0f);
	qc::ad_ThrowGib(13.0f, t0);
	// ad_ThrowGib(14, 1 + rint(random()*2));  // spike from top
	t0 = 1.0f + qbi::rint(qbi::random() * 2.0f);
	qc::ad_ThrowGib(14.0f, t0);
	// ad_ThrowGib(15, 2 + rint(random()*3));  // Generic metal
	t0 = 2.0f + qbi::rint(qbi::random() * 3.0f);
	qc::ad_ThrowGib(15.0f, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:576
void ad_sweeper_shieldon ()
{
	QCPP_ENTERF(18385, 21);
	// self.takedamage = ad_DAMAGE_YES; // Grenades bounce off
	QSETF(G->self, fld::takedamage, 594947, G->TRUE_);
	// self.ad_bouncegrenade = ad_TRUE;  // Warning to other monsters
	QSETF(G->self, fld::ad_bouncegrenade, 594949, G->TRUE_);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	QSETF(G->self, fld::ad_reflectnails, 594951, G->TRUE_);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	QSETF(G->self, fld::ad_reflectlightning, 594953, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	QSETF(G->self, fld::ad_reflectplasma, 594955, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
	QSETF(G->self, fld::ad_reflectaxe, 594957, G->TRUE_);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	QSETF(G->self, fld::ad_resist_nails, 594959, 1.0f);
	QSETF(G->self, fld::ad_resist_shells, 594961, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 1;
	QSETF(G->self, fld::ad_resist_cells, 594963, 1.0f);
	QSETF(G->self, fld::ad_resist_rockets, 594965, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:590
void ad_sweeper_shieldoff ()
{
	QCPP_ENTERF(18386, 21);
	// self.takedamage = ad_DAMAGE_AIM; // Grenades can make contact
	QSETF(G->self, fld::takedamage, 594968, G->VR_ATT_DAGGER_);
	// self.ad_bouncegrenade = ad_FALSE;  // Reset to default
	QSETF(G->self, fld::ad_bouncegrenade, 594970, 0.0f);
	// self.ad_reflectnails = ad_FALSE;  // Allow nail projectiles
	QSETF(G->self, fld::ad_reflectnails, 594972, 0.0f);
	// self.ad_reflectlightning = ad_FALSE; // Allow lightning strikes
	QSETF(G->self, fld::ad_reflectlightning, 594974, 0.0f);
	// self.ad_reflectplasma = ad_FALSE;  // Allow plasma projectiles
	QSETF(G->self, fld::ad_reflectplasma, 594976, 0.0f);
	// self.ad_reflectaxe = ad_FALSE;  // Allow axe damage
	QSETF(G->self, fld::ad_reflectaxe, 594978, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 594980, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 594982, 0.0f);
	// self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 594984, 0.0f);
	// self.ad_resist_rockets = -1; // Double damage from grenades/rockets
	QSETF(G->self, fld::ad_resist_rockets, 594986, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:604
void ad_sweeper_shield ()
{
	QCPP_ENTERF(18387, 19);
	// self.ad_part_active = ad_PARTICLE_STYLE_FFIELD;
	QSETF(G->self, fld::ad_part_active, 594989, G->IID_ROCKETS_);
	// self.ad_spr_frame = ad_PARTICLE_BURST_BLUE;
	QSETF(G->self, fld::ad_spr_frame, 594991, G->FL_CLIENT_);
	// self.ad_part_vol = '12 12 24';  // Bounding box volume
	QSETV3(G->self, fld::ad_part_vol, 594993, glm::vec3(12.0f, 12.0f, 24.0f));
	// self.ad_part_limit = 50;   // Medium amount of particles
	QSETF(G->self, fld::ad_part_limit, 594995, 50.0f);
	// self.ad_part_life = 4;    // Longer lifetime
	QSETF(G->self, fld::ad_part_life, 594997, 4.0f);
	// self.ad_part_ofs = '0 0 0';  // Move up from monster origin
	QSETV3(G->self, fld::ad_part_ofs, 594999, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_part_vel = '0 0 4';  // Move up from monster origin
	QSETV3(G->self, fld::ad_part_vel, 595001, glm::vec3(0.0f, 0.0f, 4.0f));
	// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_ON);
	I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, E(G->self)->ad_part_active, G->VR_ATT_DAGGER_);
	QSETI(G->self, fld::ad_part_emitter, 595008, I(OFS_RETURN));
	// ad_sweeper_stand();
	qc::ad_sweeper_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:620
void ad_sweeper_wakeup ()
{
	QCPP_ENTERF(18388, 3);
	float t0;
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;    // no re-trigger
	QSETI(G->self, fld::use, 595016, G->ad_SUB_Null);
	// ad_sweeper_finish_attachment();  // Remove shield + spawnflag
	qc::ad_sweeper_finish_attachment();
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SWEEPER_SHIELD);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::spawnflags, 595023, t0);
	// sound (self, ad_CHAN_WEAPON, "ambience/power_off.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68379, "ambience/power_off.wav"), 1.0f, G->TRUE_);
	// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
	if (E(G->self)->ad_part_emitter)
	{
		qc::ad_misc_particle_off(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, self);
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->self);
	}
	// self.ad_target2 = "";
	QSETI(G->self, fld::ad_target2, 595041, QSTR(53425, ""));
	// self.ad_th_stand = ad_sweeper_stand;
	QSETI(G->self, fld::ad_th_stand, 595043, G->ad_sweeper_stand);
	// self.ad_th_walk = ad_sweeper_walk;
	QSETI(G->self, fld::ad_th_walk, 595045, G->ad_sweeper_walk);
	// self.ad_th_run = ad_sweeper_run;
	QSETI(G->self, fld::ad_th_run, 595047, G->ad_sweeper_run);
	// self.ad_th_missile = ad_sweeper_fire;
	QSETI(G->self, fld::ad_th_missile, 595049, G->ad_sweeper_fire);
	// self.ad_th_pain = ad_sweeper_pain;
	QSETI(G->self, fld::ad_th_pain, 595051, G->ad_sweeper_pain);
	// self.ad_th_die = ad_sweeper_die;
	QSETI(G->self, fld::ad_th_die, 595053, G->ad_sweeper_die);
	// ad_sweeper_shieldoff();   // Ammo resist + reflection
	qc::ad_sweeper_shieldoff();
	// ad_monster_targets();    // Check for targets
	qc::ad_monster_targets();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sweeper.qc:652
void ad_monster_sweeper ()
{
	QCPP_ENTERF(18389, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_sweeper.mdl";   // Sentinel clone
	QSETI(G->self, fld::mdl, 595062, QSTR(69781, "progs/mon_sweeper.mdl"));
	// self.ad_weaponglow = "progs/mon_sweeper_glow.mdl";
	QSETI(G->self, fld::ad_weaponglow, 595064, QSTR(69782, "progs/mon_sweeper_glow.mdl"));
	// self.ad_gib1mdl = "progs/gib_sweeper1.mdl"; // middle piece with light
	QSETI(G->self, fld::ad_gib1mdl, 595066, QSTR(69783, "progs/gib_sweeper1.mdl"));
	// self.ad_gib2mdl = "progs/gib_sweeper2.mdl"; // top rotating part with spikes
	QSETI(G->self, fld::ad_gib2mdl, 595068, QSTR(69784, "progs/gib_sweeper2.mdl"));
	// self.ad_gib3mdl = "progs/gib_sweeper3.mdl"; // bottom rotating part
	QSETI(G->self, fld::ad_gib3mdl, 595070, QSTR(69785, "progs/gib_sweeper3.mdl"));
	// self.ad_gib4mdl = "progs/gib_sweeper4.mdl"; // spike from top
	QSETI(G->self, fld::ad_gib4mdl, 595072, QSTR(69786, "progs/gib_sweeper4.mdl"));
	// self.ad_gib5mdl = "progs/gib_metal1.mdl";  // generic metal chunk
	QSETI(G->self, fld::ad_gib5mdl, 595074, QSTR(69037, "progs/gib_metal1.mdl"));
	// precache_model (self.mdl);   // Sweeper
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_weaponglow); // Glowing blue shield
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_weaponglow));
	// precache_model (self.ad_gib1mdl);  // middle piece with light
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);  // top rotating part with spikes
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);  // bottom rotating part
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (self.ad_gib4mdl);  // spike from top
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib4mdl));
	// precache_model (self.ad_gib5mdl);  // generic metal chunk
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib5mdl));
	// self.ad_idle_sound = "sweeper/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 595090, QSTR(69787, "sweeper/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("sweeper/idledrone1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69774, "sweeper/idledrone1.wav"));
	// if (self.spawnflags & ad_MON_SWEEPER_LASER) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ad_exactskin == 0) self.ad_exactskin = 1;
		if (E(G->self)->ad_exactskin == 0.0f)
		{
			QSETF(G->self, fld::ad_exactskin, 595103, 1.0f);
		}
		// precache_model (ad_MODEL_PROJ_LASER);  // Copy of enforcer laser
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
		// precache_sound (ad_SOUND_LASER_FIRE);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
		// precache_sound (ad_SOUND_LASER_HIT);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
		// self.ad_part_trstyle = ad_PARTICLE_TRAIL_RED;
		QSETF(G->self, fld::ad_part_trstyle, 595111, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.ad_attack_proj2 = ad_MODEL_PROJ_SWEEPER2R; // Red hazard plasma
		QSETI(G->self, fld::ad_attack_proj2, 595113, G->ad_MODEL_PROJ_SWEEPER2R);
		// else {
		// precache_model (ad_MODEL_PROJ_SWEEPER1); // Floating mine
	}
	else
	{
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SWEEPER1);
		// precache_sound ("sweeper/mine_launch.wav");
		QBUILTIN(qb::precache_sound, QSTR(69776, "sweeper/mine_launch.wav"));
		// precache_sound ("sweeper/mine_fire.wav");
		QBUILTIN(qb::precache_sound, QSTR(67660, "sweeper/mine_fire.wav"));
		// precache_sound ("sweeper/mine_hit.wav");
		QBUILTIN(qb::precache_sound, QSTR(67659, "sweeper/mine_hit.wav"));
		// self.ad_part_trstyle = ad_PARTICLE_TRAIL_BLUE;
		QSETF(G->self, fld::ad_part_trstyle, 595124, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_attack_proj2 = ad_MODEL_PROJ_SWEEPER2B; // Blue hazard plasma
		QSETI(G->self, fld::ad_attack_proj2, 595126, G->ad_MODEL_PROJ_SWEEPER2B);
		// precache_model (self.ad_attack_proj2);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_attack_proj2));
	// precache_sound ("sweeper/hazard_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69775, "sweeper/hazard_fire.wav"));
	// precache_sound ("sweeper/hazard_miss.wav");
	QBUILTIN(qb::precache_sound, QSTR(67630, "sweeper/hazard_miss.wav"));
	// self.ad_pain_sound = "sweeper/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 595134, QSTR(69788, "sweeper/pain1.wav"));
	// self.ad_pain_sound2 = "sweeper/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 595136, QSTR(69789, "sweeper/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// self.ad_death_sound = "sweeper/explode_major.wav";
	QSETI(G->self, fld::ad_death_sound, 595142, QSTR(69790, "sweeper/explode_major.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound ("ambience/power_off.wav");
	QBUILTIN(qb::precache_sound, QSTR(68379, "ambience/power_off.wav"));
	// self.ad_sight_sound = "sweeper/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 595148, QSTR(69791, "sweeper/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 595152, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 595154, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 595159, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 200;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 595164, 200.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Special explosion death
	QSETF(G->self, fld::ad_gibhealth, 595166, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 595168, 0.0f);
	// self.ad_pain_flinch = 30;    // Sometimes flinch
	QSETF(G->self, fld::ad_pain_flinch, 595170, 30.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	QSETF(G->self, fld::ad_steptype, 595172, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	QSETF(G->self, fld::ad_pain_longanim, 595174, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 595176, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	QSETF(G->self, fld::ad_poisonous, 595178, 0.0f);
	// if (self.height < 1) self.height = (ad_MONAI_ABOVEDIST * 0.5);
	if (E(G->self)->height < 1.0f)
	{
		QSETF(G->self, fld::height, 595183, 64.0f);
	}
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	QSETF(G->self, fld::ad_no_liquiddmg, 595185, G->TRUE_);
	// self.ad_meleeoffset = '0 0 16';  // Top of body
	QSETV3(G->self, fld::ad_meleeoffset, 595187, glm::vec3(0.0f, 0.0f, 16.0f));
	// self.ad_attack_offset = '0 0 -16';  // Bottom of body
	QSETV3(G->self, fld::ad_attack_offset, 595189, glm::vec3(0.0f, 0.0f, -16.0f));
	// self.yaw_speed = 45;    // Super fast turning
	QSETF(G->self, fld::yaw_speed, 595191, 45.0f);
	// if (self.ad_velocityfriction <= 0) self.ad_velocityfriction = 0.8 + (random() * 0.1);
	if (E(G->self)->ad_velocityfriction <= 0.0f)
	{
		t0 = qbi::random() * 0.100000001f;
		QSETF(G->self, fld::ad_velocityfriction, 595199, 0.800000012f + t0);
	}
	// self.ad_sight_nofront = ad_TRUE;   // Has no front facing
	QSETF(G->self, fld::ad_sight_nofront, 595201, G->TRUE_);
	// self.ad_deathstring = " was mined by a Sweeper\n";
	QSETI(G->self, fld::ad_deathstring, 595203, QSTR(69792, " was mined by a Sweeper\n"));
	// self.ad_attack_chance = ad_TRUE;   // First time attack setup
	QSETF(G->self, fld::ad_attack_chance, 595205, G->TRUE_);
	// if (self.spawnflags & ad_MON_SWEEPER_SHIELD) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// ad_sweeper_shieldon();    // Ammo resist + reflection
		qc::ad_sweeper_shieldon();
		// self.ad_th_stand = ad_sweeper_shield; // Setup Shield
		QSETI(G->self, fld::ad_th_stand, 595212, G->ad_sweeper_shield);
		// self.ad_think1 = ad_sweeper_wakeup; // Wakeup function when triggered
		QSETI(G->self, fld::ad_think1, 595214, G->ad_sweeper_wakeup);
		// else {
		// ad_sweeper_shieldoff();   // Ammo resist + reflection
	}
	else
	{
		qc::ad_sweeper_shieldoff();
		// self.ad_th_stand = ad_sweeper_stand;
		QSETI(G->self, fld::ad_th_stand, 595218, G->ad_sweeper_stand);
		// self.ad_th_walk = ad_sweeper_walk;
		QSETI(G->self, fld::ad_th_walk, 595220, G->ad_sweeper_walk);
		// self.ad_th_run = ad_sweeper_run;
		QSETI(G->self, fld::ad_th_run, 595222, G->ad_sweeper_run);
		// self.ad_th_missile = ad_sweeper_fire;
		QSETI(G->self, fld::ad_th_missile, 595224, G->ad_sweeper_fire);
		// self.ad_th_pain = ad_sweeper_pain;
		QSETI(G->self, fld::ad_th_pain, 595226, G->ad_sweeper_pain);
		// self.ad_th_die = ad_sweeper_die;
		QSETI(G->self, fld::ad_th_die, 595228, G->ad_sweeper_die);
		// self.ad_th_checkattack = ad_SweeperCheckAttack;
	}
	QSETI(G->self, fld::ad_th_checkattack, 595230, G->ad_SweeperCheckAttack);
	// self.ad_classtype = ad_CT_MONSWEEPER;
	QSETF(G->self, fld::ad_classtype, 595232, G->ad_CT_MONSWEEPER);
	// self.ad_classgroup = ad_CG_ROBOT;
	QSETF(G->self, fld::ad_classgroup, 595234, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEFLY;
	QSETF(G->self, fld::ad_classmove, 595236, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_sweeper_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_create_attachment ();
	QCPP_DONEG();
}
void ad_sweeper_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_finish_attachment ();
	QCPP_DONEG();
}
void ad_sweeper_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_remove_attachment ();
	QCPP_DONEG();
}
void ad_sweeper_setup_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_setup_attachment ();
	QCPP_DONEG();
}
void ad_sweeper_update_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_update_attachment ();
	QCPP_DONEG();
}
void ad_sweeper_frame ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_frame ();
	QCPP_DONEG();
}
void ad_sweeper_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_stand ();
	QCPP_DONEG();
}
void ad_sweeper_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_walk ();
	QCPP_DONEG();
}
void ad_sweeper_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_run ();
	QCPP_DONEG();
}
void ad_sweeper_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_fire ();
	QCPP_DONEG();
}
void ad_sweeper_fire_hazard ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_fire_hazard (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_sweeper_fire_laser ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_fire_laser (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_sweeper_fire_mine ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_fire_mine ();
	QCPP_DONEG();
}
void ad_sweeper_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_sweeper_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_die ();
	QCPP_DONEG();
}
void ad_sweeper_shieldon ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_shieldon ();
	QCPP_DONEG();
}
void ad_sweeper_shieldoff ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_shieldoff ();
	QCPP_DONEG();
}
void ad_sweeper_shield ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_shield ();
	QCPP_DONEG();
}
void ad_sweeper_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_sweeper_wakeup ();
	QCPP_DONEG();
}
void ad_monster_sweeper ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_sweeper ();
	QCPP_DONEG();
}
} // namespace qct
