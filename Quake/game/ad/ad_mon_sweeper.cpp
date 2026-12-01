// ad_mon_sweeper.cpp -- the game code of QuakeC's ad/ad_mon_sweeper.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_sweeper.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int ad_idlebusy = 3502;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int angles_z = 21;
constexpr int pos1_y = 531;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_sweeper_create_attachment = 18370;
constexpr int ad_sweeper_finish_attachment = 18371;
constexpr int ad_sweeper_remove_attachment = 18372;
constexpr int ad_sweeper_setup_attachment = 18373;
constexpr int ad_sweeper_update_attachment = 18374;
constexpr int ad_sweeper_frame = 18375;
constexpr int ad_sweeper_stand = 18376;
constexpr int ad_sweeper_walk = 18377;
constexpr int ad_sweeper_run = 18378;
constexpr int ad_sweeper_fire = 18379;
constexpr int ad_sweeper_fire_hazard = 18380;
constexpr int ad_sweeper_fire_laser = 18381;
constexpr int ad_sweeper_fire_mine = 18382;
constexpr int ad_sweeper_pain = 18383;
constexpr int ad_sweeper_die = 18384;
constexpr int ad_sweeper_shieldon = 18385;
constexpr int ad_sweeper_shieldoff = 18386;
constexpr int ad_sweeper_shield = 18387;
constexpr int ad_sweeper_wakeup = 18388;
constexpr int ad_monster_sweeper = 18389;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_power_off_wav {68379}; // "ambience/power_off.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_gib_metal1_mdl {69037}; // "progs/gib_metal1.mdl"
constexpr game::StrImm progs_gib_sweeper1_mdl {69783}; // "progs/gib_sweeper1.mdl"
constexpr game::StrImm progs_gib_sweeper2_mdl {69784}; // "progs/gib_sweeper2.mdl"
constexpr game::StrImm progs_gib_sweeper3_mdl {69785}; // "progs/gib_sweeper3.mdl"
constexpr game::StrImm progs_gib_sweeper4_mdl {69786}; // "progs/gib_sweeper4.mdl"
constexpr game::StrImm progs_mon_sweeper_glow_mdl {69782}; // "progs/mon_sweeper_glow.mdl"
constexpr game::StrImm progs_mon_sweeper_mdl {69781}; // "progs/mon_sweeper.mdl"
constexpr game::StrImm sweeper_explode_major_wav {69790}; // "sweeper/explode_major.wav"
constexpr game::StrImm sweeper_hazard_fire_wav {69775}; // "sweeper/hazard_fire.wav"
constexpr game::StrImm sweeper_hazard_miss_wav {67630}; // "sweeper/hazard_miss.wav"
constexpr game::StrImm sweeper_idle1_wav {69787}; // "sweeper/idle1.wav"
constexpr game::StrImm sweeper_idledrone1_wav {69774}; // "sweeper/idledrone1.wav"
constexpr game::StrImm sweeper_mine_fire_wav {67660}; // "sweeper/mine_fire.wav"
constexpr game::StrImm sweeper_mine_hit_wav {67659}; // "sweeper/mine_hit.wav"
constexpr game::StrImm sweeper_mine_launch_wav {69776}; // "sweeper/mine_launch.wav"
constexpr game::StrImm sweeper_pain1_wav {69788}; // "sweeper/pain1.wav"
constexpr game::StrImm sweeper_pain2_wav {69789}; // "sweeper/pain2.wav"
constexpr game::StrImm sweeper_sight1_wav {69791}; // "sweeper/sight1.wav"
constexpr game::StrImm was_mined_by_a_sweeper_nl {69792}; // " was mined by a Sweeper\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_sweeper.qc:102
void ad_sweeper_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
	}
	// };
}

// ad/ad_mon_sweeper.qc:113
void ad_sweeper_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_finish_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.state = ad_STATE_OFF;
		self->ad_attachment.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_sweeper.qc:122
void ad_sweeper_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// ad/ad_mon_sweeper.qc:131
void ad_sweeper_setup_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_setup_attachment);
	// if (!self.ad_attachment) ad_sweeper_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_sweeper_create_attachment (self);
	}
	// self.ad_attachment.state = ad_STATE_ON;
	self->ad_attachment.set (&qfields::state, G->TRUE_);
	// setmodel(self.ad_attachment, self.ad_weaponglow);
	bi::setmodel (self->ad_attachment, self->ad_weaponglow);
	// self.ad_attachment.skin = 0;
	self->ad_attachment.set (&qfields::skin, 0.0f);
	// }
}

// ad/ad_mon_sweeper.qc:141
void ad_sweeper_update_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_update_attachment);
	int t0, t1;
	// setorigin(self.ad_attachment, self.origin);
	bi::setorigin (self->ad_attachment, self->origin);
	// self.ad_attachment.angles = self.angles;
	self->ad_attachment.set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = self.frame;
	self->ad_attachment.set (&qfields::frame, self->frame);
	// self.ad_attachment.alpha = 0.3 + random()*0.7;
	t0 = self->ad_attachment.ofs ();
	t1 = QI (qbi::random () * 0.699999988f);
	Ent (t0).set (&qfields::alpha, 0.300000012f + QF (t1));
	// };
}

// ad/ad_mon_sweeper.qc:150
void ad_sweeper_frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_frame);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_SW_DEATH) return;
	if (E (G->self)->state == G->IID_LAVA_SUPER_NAILGUN_)
	{
		return;
	}
	// if (self.t_width < time) {
	if (E (G->self)->t_width < G->time)
	{
		// self.t_width = time + 0.9;
		game::self ().set (&qfields::t_width, G->time + 0.899999976f);
		// sound (self, ad_CHAN_AUTO, "sweeper/idledrone1.wav", 0.5, ad_ATTN_WEAPON);
		qc::sound (G->self, G->cVR_OffHand, qstr::sweeper_idledrone1_wav, 0.5f, G->VR_MELEE_WRIST_SWING_);
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 594039);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_sweeper_frame;
	game::self ().set (&qfields::think, G->ad_sweeper_frame);
	// if (self.ad_walkframe == 0 && !self.enemy) ad_monster_idle_sound();
	t0 = E (G->self)->ad_walkframe == 0.0f;
	if (QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (G->self)->enemy));
	}
	if (t0 && QF (t1))
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// if (self.state == ad_SW_WALK2STAND) {
	if (E (G->self)->state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E (G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_idlebusy = time + 0.5;
			t1 = QCPP_ADDRESS (G->self, fld::ad_idlebusy, 594066);
			QCPP_STOREP (t1, QI (G->time + 0.5f));
			// self.ad_walkframe = 0;
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// self.state = ad_SW_STAND;
			game::self ().set (&qfields::state, 0.0f);
			// else self.frame = $wakeup1 + (ad_SW_ANIMBLEND - self.ad_walkframe);
		}
		else
		{
			t1 = QCPP_ADDRESS (G->self, fld::frame, 594078);
			QCPP_STOREP (t1, QI (11.0f + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ - E (G->self)->ad_walkframe)));
			// else if (self.state == ad_SW_RUN2STAND) {
		}
	}
	else if (E (G->self)->state == G->IID_WETSUIT_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E (G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_idlebusy = time + 0.5;
			t1 = QCPP_ADDRESS (G->self, fld::ad_idlebusy, 594096);
			QCPP_STOREP (t1, QI (G->time + 0.5f));
			// self.ad_walkframe = 0;
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// self.state = ad_SW_STAND;
			game::self ().set (&qfields::state, 0.0f);
			// else self.frame = $open1 + (ad_SW_ANIMBLEND - self.ad_walkframe);
		}
		else
		{
			t1 = QCPP_ADDRESS (G->self, fld::frame, 594108);
			QCPP_STOREP (t1, QI (31.0f + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ - E (G->self)->ad_walkframe)));
			// if (self.state == ad_SW_STAND) {
		}
	}
	if (E (G->self)->state == G->cVR_OffHand)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_FLY;
		game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// if (self.ad_walkframe == 0 && !(self.spawnflags & ad_MON_SWEEPER_SHIELD)) {
		t0 = E (G->self)->ad_walkframe == 0.0f;
		if (QI (t0))
		{
			t1 = QI (!(float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		}
		if (t0 && QF (t1))
		{
			// self.ad_idleframe = $stand1;
			game::self ().set (&qfields::ad_idleframe, 1.0f);
			// if (random() < ad_MON_IDLE_ANIMATION && self.ad_idlebusy < time) {
			F (OFS_RETURN) = qbi::random ();
			t0 = F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->ad_idlebusy < G->time);
			}
			if (t0 && QF (t1))
			{
				// self.ad_idlebusy = time + 0.5;
				game::self ().set (&qfields::ad_idlebusy, G->time + 0.5f);
				// if (self.lefty) self.ad_idleframe = $idleA1;
				if (E (G->self)->lefty != 0.0f)
				{
					game::self ().set (&qfields::ad_idleframe, 71.0f);
					// else self.ad_idleframe = $idleB1;
				}
				else
				{
					game::self ().set (&qfields::ad_idleframe, 81.0f);
					// self.lefty = 1 - self.lefty;
				}
				game::self ().set (&qfields::lefty, 1.0f - E (G->self)->lefty);
			}
			// self.frame = self.ad_idleframe + self.ad_walkframe;
		}
		t0 = E (G->self)->ad_idleframe + E (G->self)->ad_walkframe;
		game::self ().set (&qfields::frame, t0);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 594156);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) self.ad_walkframe = 0;
		if (E (G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
		}
		// if (self.velocity_x == 0 && self.velocity_y == 0) {
		t0 = E (G->self)->velocity.x == 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->velocity.y == 0.0f);
		}
		if (t0 && QF (t1))
		{
			// if (self.ad_attack_timer < time) {
			if (E (G->self)->ad_attack_timer < G->time)
			{
				// self.ad_attack_timer = time + 1;
				game::self ().set (&qfields::ad_attack_timer, G->time + 1.0f);
				// if (self.lip < 1) self.lip = 1;
				if (E (G->self)->lip < 1.0f)
				{
					game::self ().set (&qfields::lip, 1.0f);
					// else self.lip = -1;
				}
				else
				{
					game::self ().set (&qfields::lip, -1.0f);
					// self.velocity_z = 4 * self.lip;
				}
				QSETF (G->self, fld::velocity_z, 594186, 4.0f * E (G->self)->lip);
			}
			// else {
			// self.velocity = self.velocity * self.ad_velocityfriction;
		}
		else
		{
			v0 = E (G->self)->velocity * E (G->self)->ad_velocityfriction;
			game::self ().set (&qfields::velocity, v0);
			// if (self.velocity_x > -5 && self.velocity_x < 5) self.velocity_x = 0;
			t0 = E (G->self)->velocity.x > -5.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->velocity.x < 5.0f);
			}
			if (t0 && QF (t1))
			{
				QSETF (G->self, fld::velocity, 594201, 0.0f);
			}
			// if (self.velocity_y > -5 && self.velocity_y < 5) self.velocity_y = 0;
			t0 = E (G->self)->velocity.y > -5.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->velocity.y < 5.0f);
			}
			if (t0 && QF (t1))
			{
				QSETF (G->self, fld::velocity_y, 594210, 0.0f);
			}
			// if (self.velocity_z > -5 && self.velocity_z < 5) self.velocity_z = 0;
			t0 = E (G->self)->velocity.z > -5.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->velocity.z < 5.0f);
			}
			if (t0 && QF (t1))
			{
				QSETF (G->self, fld::velocity_z, 594219, 0.0f);
			}
			// self.ad_attack_finished = time + 0.5;
			game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
			// if (self.spawnflags & ad_MON_SWEEPER_SHIELD) ad_sweeper_update_attachment();
		}
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			qc::ad_sweeper_update_attachment (game::self ());
			// else ad_ai_stand();
		}
		else
		{
			qc::ad_ai_stand ();
			// if (self.state == ad_SW_STAND2WALK) {
		}
	}
	if (E (G->self)->state == G->TRUE_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E (G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_walkframe = 0;
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.state = ad_SW_WALK;
			game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
			// else self.frame = $wakeup1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 11.0f + E (G->self)->ad_walkframe);
			// else if (self.state == ad_SW_RUN2WALK) {
		}
	}
	else if (E (G->self)->state == G->IID_EMPATHY_SHIELDS_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E (G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_walkframe = 0;
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.state = ad_SW_WALK;
			game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
			// else self.frame = $open1 + (ad_SW_ANIMBLEND - self.ad_walkframe);
		}
		else
		{
			game::self ().set (&qfields::frame, 31.0f + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ - E (G->self)->ad_walkframe));
			// if (self.state == ad_SW_WALK) {
		}
	}
	if (E (G->self)->state == G->AID_LAVA_NAILS_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.frame = $walk1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 21.0f + E (G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) self.ad_walkframe = 0;
		if (E (G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
		}
		// ad_ai_walk(6);
		qc::ad_ai_walk (6.0f);
	}
	// if (self.state == ad_SW_STAND2RUN) {
	if (E (G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E (G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_walkframe = 0;
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.state = ad_SW_RUN;
			game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
			// else self.frame = $open1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 31.0f + E (G->self)->ad_walkframe);
			// else if (self.state == ad_SW_WALK2RUN) {
		}
	}
	else if (E (G->self)->state == G->AID_PLASMA_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLEND) {
		if (E (G->self)->ad_walkframe >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.ad_walkframe = 0;
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.state = ad_SW_RUN;
			game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
			// else self.frame = $open1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 31.0f + E (G->self)->ad_walkframe);
			// if (self.state == ad_SW_RUN) {
		}
	}
	if (E (G->self)->state == G->MOVETYPE_BOUNCE_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.frame = $run1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 41.0f + E (G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) self.ad_walkframe = 0;
		if (E (G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
		}
		// ad_enemy_vis = ad_visible(ad_SUB_entEnemyTarget());
		G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ())));
		// if (ad_enemy_vis) ad_ai_run(12);
		if (G->ad_enemy_vis != 0.0f)
		{
			qc::ad_ai_run (12.0f);
			// else ad_ai_run(0);
		}
		else
		{
			qc::ad_ai_run (0.0f);
			// if (self.ad_movespeed != 0) ad_ai_face();
		}
		if (E (G->self)->ad_movespeed != 0.0f)
		{
			qc::ad_ai_face (game::self ());
		}
		// if (self.state == ad_SW_PAIN) {
	}
	if (E (G->self)->state == G->IID_LAVA_NAILGUN_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_walkframe = self.ad_walkframe + 2;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) {
		if (E (G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			// self.angles_x = self.angles_z = 0; // reset pitch/roll
			QSETF (G->self, fld::angles_z, 594401, 0.0f);
			QSETF (G->self, fld::angles, 594403, 0.0f);
			// self.ad_walkframe = 0;     // reset animation
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.state = ad_SW_RUN;    // Back to running
			game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
			// else {
			return;
		}
		// self.angles = self.angles + (self.pos1 * 0.25);
		game::self ().set (&qfields::angles, E (G->self)->angles + (E (G->self)->pos1 * 0.25f));
		// self.frame = $spin1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 51.0f + E (G->self)->ad_walkframe);
		// };
		return;
	}
	// else if (self.state == ad_SW_ATTACKSPIN) {
	if (E (G->self)->state == G->VR_GRAB_AMMO_POUCH_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.frame = $spin1 + self.ad_walkframe;
		t1 = QCPP_ADDRESS (G->self, fld::frame, 594430);
		QCPP_STOREP (t1, QI (51.0f + E (G->self)->ad_walkframe));
		// if (self.ad_walkframe < 2) ad_ai_trackenemy();
		if (E (G->self)->ad_walkframe < 2.0f)
		{
			qc::ad_ai_trackenemy (game::self ());
		}
		// if (self.ad_walkframe > 0 && self.ad_walkframe < 8) {
		t0 = E (G->self)->ad_walkframe > 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe < 8.0f);
		}
		if (t0 && QF (t1))
		{
			// ad_sweeper_fire_hazard(self.ad_walkframe - 4);
			qc::ad_sweeper_fire_hazard (game::self (), E (G->self)->ad_walkframe - 4.0f);
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) {
		if (!(E (G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_))
		{
			return;
		}
		// self.ad_walkframe = 0;     // reset animation
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		// self.state = ad_SW_RUN;    // Back to running
		game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
		// };
		return;
	}
	// else if (self.state == ad_SW_ATTACKMINE) {
	if (E (G->self)->state == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.frame = $mine1 + self.ad_walkframe;
		t1 = QCPP_ADDRESS (G->self, fld::frame, 594467);
		QCPP_STOREP (t1, QI (61.0f + E (G->self)->ad_walkframe));
		// if (self.ad_walkframe == 0) self.ad_attack_track = self.enemy.origin;
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			v0 = E (E (G->self)->enemy)->origin;
			game::self ().set (&qfields::ad_attack_track, v0);
			// else if (self.ad_walkframe > 0 && self.ad_walkframe < 3) ad_ai_trackenemy();
		}
		else
		{
			t0 = E (G->self)->ad_walkframe > 0.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->ad_walkframe < 3.0f);
			}
			if (t0 && QF (t1))
			{
				qc::ad_ai_trackenemy (game::self ());
			}
			// if (self.ad_walkframe == 3) ad_sweeper_fire_mine();
		}
		if (E (G->self)->ad_walkframe == 3.0f)
		{
			qc::ad_sweeper_fire_mine (game::self ());
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) {
		if (!(E (G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_))
		{
			return;
		}
		// self.ad_walkframe = 0;     // reset animation
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		// self.state = ad_SW_RUN;    // Back to running
		game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
		// };
		return;
	}
	// else if (self.state == ad_SW_ATTACKLASER) {
	if (E (G->self)->state == G->MGP_POISE_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.frame = $laser1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 91.0f + E (G->self)->ad_walkframe);
		// ad_ai_trackenemy();
		qc::ad_ai_trackenemy (game::self ());
		// if (self.ad_walkframe == 3) ad_sweeper_fire_laser(0);
		if (E (G->self)->ad_walkframe == 3.0f)
		{
			qc::ad_sweeper_fire_laser (game::self (), 0.0f);
			// else if (self.ad_walkframe == 5 && ad_skill > ad_SKILL_EASY) ad_sweeper_fire_laser(-2);
		}
		else if ((E (G->self)->ad_walkframe == 5.0f) && (G->ad_skill > G->cVR_OffHand))
		{
			qc::ad_sweeper_fire_laser (game::self (), -2.0f);
			// else if (self.ad_walkframe == 7 && ad_skill > ad_SKILL_NORMAL) ad_sweeper_fire_laser(2);
		}
		else if ((E (G->self)->ad_walkframe == 7.0f) && (G->ad_skill > G->TRUE_))
		{
			qc::ad_sweeper_fire_laser (game::self (), 2.0f);
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe >= ad_SW_ANIMBLOCK) {
		if (E (G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			// self.ad_walkframe = 0;     // reset animation
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.state = ad_SW_RUN;    // Back to running
			game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
		}
		// };
	}
}

// ad/ad_mon_sweeper.qc:371
void ad_sweeper_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_stand);
	// self.ad_walkframe = 0;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.ad_idlebusy = time + 0.5;
	game::self ().set (&qfields::ad_idlebusy, G->time + 0.5f);
	// self.ad_idleframe = $stand1;
	game::self ().set (&qfields::ad_idleframe, 1.0f);
	// if (self.state == ad_SW_WALK) self.state = ad_SW_WALK2STAND;
	if (E (G->self)->state == G->AID_LAVA_NAILS_)
	{
		game::self ().set (&qfields::state, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else if (self.state == ad_SW_RUN) self.state = ad_SW_RUN2STAND;
	}
	else if (E (G->self)->state == G->MOVETYPE_BOUNCE_)
	{
		game::self ().set (&qfields::state, G->IID_WETSUIT_);
		// else self.state = ad_SW_STAND;
	}
	else
	{
		game::self ().set (&qfields::state, 0.0f);
		// if (self.spawnflags & ad_MON_SEEK_SHIELD) ad_sweeper_setup_attachment();
	}
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_sweeper_setup_attachment (game::self ());
	}
	// ad_sweeper_frame();
	qc::ad_sweeper_frame ();
	// };
}

// ad/ad_mon_sweeper.qc:382
void ad_sweeper_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_walk);
	// self.ad_walkframe = 0;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// if (self.state == ad_SW_STAND) self.state = ad_SW_STAND2WALK;
	if (E (G->self)->state == G->cVR_OffHand)
	{
		game::self ().set (&qfields::state, G->TRUE_);
		// else if (self.state == ad_SW_RUN) self.state = ad_SW_RUN2WALK;
	}
	else if (E (G->self)->state == G->MOVETYPE_BOUNCE_)
	{
		game::self ().set (&qfields::state, G->IID_EMPATHY_SHIELDS_);
		// else self.state = ad_SW_WALK;
	}
	else
	{
		game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
		// ad_sweeper_frame();
	}
	qc::ad_sweeper_frame ();
	// };
}

// ad/ad_mon_sweeper.qc:390
void ad_sweeper_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_run);
	// self.ad_walkframe = 0;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// if (self.ad_attack_chance) {
	if (E (G->self)->ad_attack_chance != 0.0f)
	{
		// self.ad_attack_chance = ad_FALSE;
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// self.ad_attack_finished = time + 0.3;
		game::self ().set (&qfields::ad_attack_finished, G->time + 0.300000012f);
		// self.ad_weaponstate = ad_TRUE; // Default = mines/lasers
		game::self ().set (&qfields::ad_weaponstate, G->TRUE_);
	}
	// if (self.state == ad_SW_STAND) self.state = ad_SW_STAND2RUN;
	if (E (G->self)->state == G->cVR_OffHand)
	{
		game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
		// else if (self.state == ad_SW_WALK) self.state = ad_SW_WALK2RUN;
	}
	else if (E (G->self)->state == G->AID_LAVA_NAILS_)
	{
		game::self ().set (&qfields::state, G->AID_PLASMA_);
		// else self.state = ad_SW_RUN;
	}
	else
	{
		game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
		// ad_sweeper_frame();
	}
	qc::ad_sweeper_frame ();
	// };
}

// ad/ad_mon_sweeper.qc:405
void ad_sweeper_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_fire);
	// self.ad_walkframe = 0;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.ad_pain_finished = time + 1;
	game::self ().set (&qfields::ad_pain_finished, G->time + 1.0f);
	// if (self.ad_weaponstate) {
	if (E (G->self)->ad_weaponstate != 0.0f)
	{
		// if (self.spawnflags & ad_MON_SWEEPER_LASER) self.state = ad_SW_ATTACKLASER;
		if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			game::self ().set (&qfields::state, G->MGP_POISE_);
			// else self.state = ad_SW_ATTACKMINE;
		}
		else
		{
			game::self ().set (&qfields::state, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// else self.state = ad_SW_ATTACKSPIN;
		}
	}
	else
	{
		game::self ().set (&qfields::state, G->VR_GRAB_AMMO_POUCH_);
		// ad_sweeper_frame();
	}
	qc::ad_sweeper_frame ();
	// };
}

// ad/ad_mon_sweeper.qc:420
void ad_sweeper_fire_hazard (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_fire_hazard);
	float ad_targetang, ad_haz_loop;
	int t3;
	glm::vec3 ad_org, ad_torg, ad_dir, ad_ang, ad_avel, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "sweeper/hazard_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::sweeper_hazard_fire_wav, 1.0f, G->TRUE_);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_meleeoffset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_meleeoffset);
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
		frame.loop ();
		if (!(ad_haz_loop > 0.0f))
			break;
		// ad_haz_loop = ad_haz_loop - 1;
		ad_haz_loop = ad_haz_loop - 1.0f;
		// ad_torg = ad_SUB_orgEnemyTarget();
		ad_torg = qc::ad_SUB_orgEnemyTarget (self);
		// ad_torg_x = ad_torg_x + (ad_crandom() * 64);
		t3 = QI (qc::ad_crandom () * 64.0f);
		ad_torg.x = ad_torg.x + QF (t3);
		// ad_torg_y = ad_torg_y + (ad_crandom() * 64);
		t3 = QI (qc::ad_crandom () * 64.0f);
		ad_torg.y = ad_torg.y + QF (t3);
		// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, ad_SPEED_SWEEPER);
		ad_targetang = qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_ang = vectoangles(ad_torg - ad_org);
		ad_ang = bi::vectoangles (ad_torg - ad_org);
		// ad_ang_x = -ad_targetang; // Negative = upwards angle
		ad_ang.x = 0.0f - ad_targetang;
		// makevectors (ad_ang);
		bi::makevectors (ad_ang);
		// ad_dir = ( (v_forward * (1 + random()*0.5)) + (v_right * (ad_offset*0.1)) ) * ad_SPEED_SWEEPER;
		t3 = QI (qbi::random () * 0.5f);
		v0 = G->v_forward * (1.0f + QF (t3));
		ad_dir = (v0 + (G->v_right * (ad_offset * 0.100000001f))) * G->VR_TRAILER_CLEAN_RADIUS_;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
		ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
		// ad_Launch_Hazard(ad_org, ad_dir, ad_avel, ad_CT_PROJ_SWEEPER2);
		qc::ad_Launch_Hazard (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_SWEEPER2);
	}
	// }
	// };
}

// ad/ad_mon_sweeper.qc:458
void ad_sweeper_fire_laser (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_fire_laser);
	glm::vec3 ad_org, ad_dir, ad_vec;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if ( !ad_visxray(ad_SUB_entEnemyTarget(), '0 0 0', '0 0 12', ad_FALSE) ) return;
	F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (self).bits ();
	QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETV (OFS_PARM2, glm::vec3 (0.0f, 0.0f, 12.0f));
	F (OFS_PARM3) = G->cVR_OffHand;
	QCPP_CALL (594721, 4, qct::ad_visxray);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + (v_right * ad_offset);
	ad_org = self->origin + (G->v_right * ad_offset);
	// ad_dir = ad_SUB_orgEnemyTarget() + '0 0 12';
	ad_dir = qc::ad_SUB_orgEnemyTarget (self) + glm::vec3 (0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize (ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_SWEEPERPROJ + (ad_skill * ad_SPEED_SWEEPERPROJSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_vec, G->ad_CT_PROJ_LASER, self->ad_attack_speed);
	// };
}

// ad/ad_mon_sweeper.qc:485
void ad_sweeper_fire_mine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_fire_mine);
	float ad_veclen, ad_vecdown;
	int t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "sweeper/mine_launch.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::sweeper_mine_launch_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_SWEEPERPROJ + (ad_skill * ad_SPEED_SWEEPERPROJSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// traceline(self.origin, self.origin-'0 0 1024', ad_TRUE, self);
	bi::traceline (self->origin, self->origin - glm::vec3 (0.0f, 0.0f, 1024.0f), G->TRUE_, self);
	// ad_veclen = vlen(self.origin - trace_endpos);
	ad_veclen = qbi::vlen (self->origin - G->trace_endpos);
	// if (ad_veclen > 100) ad_veclen = 100;
	if (ad_veclen > 100.0f)
	{
		ad_veclen = 100.0f;
	}
	// ad_vecdown = (ad_veclen*0.004) + (random() * (ad_veclen*0.005));
	t0 = QI (ad_veclen * 0.00400000019f);
	ad_vecdown = QF (t0) + (qbi::random () * (ad_veclen * 0.00499999989f));
	// ad_dir = normalize(self.ad_attack_track - ad_org) + (-v_up * ad_vecdown);
	ad_dir = qbi::normalize (self->ad_attack_track - ad_org) + ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * ad_vecdown);
	// ad_Launch_Missile (ad_org, ad_dir, '400 0 0', ad_CT_PROJ_SWEEP1, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (400.0f, 0.0f, 0.0f), G->ad_CT_PROJ_SWEEP1, self->ad_attack_speed);
	// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.origin+'0 0 -24', "");
	qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, self->origin + glm::vec3 (0.0f, 0.0f, -24.0f), qstr::empty);
	// ad_SpawnProjectileSmoke(self.origin, 50, -25, -25);
	qc::ad_SpawnProjectileSmoke (self->origin, 50.0f, -25.0f, -25.0f);
	// };
}

// ad/ad_mon_sweeper.qc:521
void ad_sweeper_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	}
	t0 = qbi::random () * 10.0f;
	qc::ad_particle_dust (self, self->origin, 10.0f + t0, 16.0f, G->TRUE_);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	// self.pos2 = self.origin - ad_attacker.origin;
	self.set (&qfields::pos2, self->origin - E (ad_attacker)->origin);
	// self.pos1 = vectoangles(self.pos2);
	self.set (&qfields::pos1, bi::vectoangles (self->pos2));
	// self.pos1_y = 0;
	QSETF (self, fld::pos1_y, 594872, 0.0f);
	// self.state = ad_SW_PAIN;
	self.set (&qfields::state, G->IID_LAVA_NAILGUN_);
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// ad/ad_mon_sweeper.qc:547
void ad_sweeper_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = qbi::random () * 10.0f;
	qc::ad_particle_dust (game::self (), E (G->self)->origin, 10.0f + t0, 16.0f, G->TRUE_);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound);
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
	                       E (G->self)->origin,
	                       Str (QI (E (G->self)->ad_death_sound.bits ())));
	// ad_entity_hide (self);
	qc::ad_entity_hide (G->self);
	// self.state = ad_SW_DEATH;
	game::self ().set (&qfields::state, G->IID_LAVA_SUPER_NAILGUN_);
	// ad_sweeper_remove_attachment();
	qc::ad_sweeper_remove_attachment (game::self ());
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	game::self ().set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 1);      // middle piece with light
	qc::ad_ThrowGib (game::self (), 11.0f, 1.0f);
	// ad_ThrowGib(12, 1 + rint(random()*2));  // top rotating part with spikes
	t0 = 1.0f + qbi::rint (qbi::random () * 2.0f);
	qc::ad_ThrowGib (game::self (), 12.0f, t0);
	// ad_ThrowGib(13, 2 + rint(random()*2));  // bottom rotating part
	t0 = 2.0f + qbi::rint (qbi::random () * 2.0f);
	qc::ad_ThrowGib (game::self (), 13.0f, t0);
	// ad_ThrowGib(14, 1 + rint(random()*2));  // spike from top
	t0 = 1.0f + qbi::rint (qbi::random () * 2.0f);
	qc::ad_ThrowGib (game::self (), 14.0f, t0);
	// ad_ThrowGib(15, 2 + rint(random()*3));  // Generic metal
	t0 = 2.0f + qbi::rint (qbi::random () * 3.0f);
	qc::ad_ThrowGib (game::self (), 15.0f, t0);
	// };
}

// ad/ad_mon_sweeper.qc:576
void ad_sweeper_shieldon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_shieldon);
	// self.takedamage = ad_DAMAGE_YES; // Grenades bounce off
	self.set (&qfields::takedamage, G->TRUE_);
	// self.ad_bouncegrenade = ad_TRUE;  // Warning to other monsters
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
	self.set (&qfields::ad_reflectaxe, G->TRUE_);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 1;
	self.set (&qfields::ad_resist_cells, 1.0f);
	self.set (&qfields::ad_resist_rockets, 1.0f);
	// };
}

// ad/ad_mon_sweeper.qc:590
void ad_sweeper_shieldoff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_shieldoff);
	// self.takedamage = ad_DAMAGE_AIM; // Grenades can make contact
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_bouncegrenade = ad_FALSE;  // Reset to default
	self.set (&qfields::ad_bouncegrenade, 0.0f);
	// self.ad_reflectnails = ad_FALSE;  // Allow nail projectiles
	self.set (&qfields::ad_reflectnails, 0.0f);
	// self.ad_reflectlightning = ad_FALSE; // Allow lightning strikes
	self.set (&qfields::ad_reflectlightning, 0.0f);
	// self.ad_reflectplasma = ad_FALSE;  // Allow plasma projectiles
	self.set (&qfields::ad_reflectplasma, 0.0f);
	// self.ad_reflectaxe = ad_FALSE;  // Allow axe damage
	self.set (&qfields::ad_reflectaxe, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	// self.ad_resist_rockets = -1; // Double damage from grenades/rockets
	self.set (&qfields::ad_resist_rockets, -1.0f);
	// };
}

// ad/ad_mon_sweeper.qc:604
void ad_sweeper_shield ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_shield);
	// self.ad_part_active = ad_PARTICLE_STYLE_FFIELD;
	game::self ().set (&qfields::ad_part_active, G->IID_ROCKETS_);
	// self.ad_spr_frame = ad_PARTICLE_BURST_BLUE;
	game::self ().set (&qfields::ad_spr_frame, G->FL_CLIENT_);
	// self.ad_part_vol = '12 12 24';  // Bounding box volume
	game::self ().set (&qfields::ad_part_vol, glm::vec3 (12.0f, 12.0f, 24.0f));
	// self.ad_part_limit = 50;   // Medium amount of particles
	game::self ().set (&qfields::ad_part_limit, 50.0f);
	// self.ad_part_life = 4;    // Longer lifetime
	game::self ().set (&qfields::ad_part_life, 4.0f);
	// self.ad_part_ofs = '0 0 0';  // Move up from monster origin
	game::self ().set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_part_vel = '0 0 4';  // Move up from monster origin
	game::self ().set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 4.0f));
	// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_ON);
	I (OFS_RETURN) = qc::ad_spawn_pemitter (G->self, G->self, E (G->self)->ad_part_active, G->VR_ATT_DAGGER_).ofs ();
	game::self ().set (&qfields::ad_part_emitter, Ent (I (OFS_RETURN)));
	// ad_sweeper_stand();
	qc::ad_sweeper_stand ();
	// };
}

// ad/ad_mon_sweeper.qc:620
void ad_sweeper_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_wakeup);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // no re-trigger
	self.set (&qfields::use, G->ad_SUB_Null);
	// ad_sweeper_finish_attachment();  // Remove shield + spawnflag
	qc::ad_sweeper_finish_attachment (self);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SWEEPER_SHIELD);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	self.set (&qfields::spawnflags, t0);
	// sound (self, ad_CHAN_WEAPON, "ambience/power_off.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::ambience_power_off_wav, 1.0f, G->TRUE_);
	// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_off (self, self->ad_part_emitter);
	}
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, self);
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, G->self);
	}
	// self.ad_target2 = "";
	self.set (&qfields::ad_target2, qstr::empty);
	// self.ad_th_stand = ad_sweeper_stand;
	self.set (&qfields::ad_th_stand, G->ad_sweeper_stand);
	// self.ad_th_walk = ad_sweeper_walk;
	self.set (&qfields::ad_th_walk, G->ad_sweeper_walk);
	// self.ad_th_run = ad_sweeper_run;
	self.set (&qfields::ad_th_run, G->ad_sweeper_run);
	// self.ad_th_missile = ad_sweeper_fire;
	self.set (&qfields::ad_th_missile, G->ad_sweeper_fire);
	// self.ad_th_pain = ad_sweeper_pain;
	self.set (&qfields::ad_th_pain, G->ad_sweeper_pain);
	// self.ad_th_die = ad_sweeper_die;
	self.set (&qfields::ad_th_die, G->ad_sweeper_die);
	// ad_sweeper_shieldoff();   // Ammo resist + reflection
	qc::ad_sweeper_shieldoff (self);
	// ad_monster_targets();    // Check for targets
	qc::ad_monster_targets (self);
	// };
}

// ad/ad_mon_sweeper.qc:652
void ad_monster_sweeper ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_sweeper);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_sweeper.mdl";   // Sentinel clone
	self.set (&qfields::mdl, qstr::progs_mon_sweeper_mdl);
	// self.ad_weaponglow = "progs/mon_sweeper_glow.mdl";
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_sweeper_glow_mdl);
	// self.ad_gib1mdl = "progs/gib_sweeper1.mdl"; // middle piece with light
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_sweeper1_mdl);
	// self.ad_gib2mdl = "progs/gib_sweeper2.mdl"; // top rotating part with spikes
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_sweeper2_mdl);
	// self.ad_gib3mdl = "progs/gib_sweeper3.mdl"; // bottom rotating part
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_sweeper3_mdl);
	// self.ad_gib4mdl = "progs/gib_sweeper4.mdl"; // spike from top
	self.set (&qfields::ad_gib4mdl, qstr::progs_gib_sweeper4_mdl);
	// self.ad_gib5mdl = "progs/gib_metal1.mdl";  // generic metal chunk
	self.set (&qfields::ad_gib5mdl, qstr::progs_gib_metal1_mdl);
	// precache_model (self.mdl);   // Sweeper
	bi::precache_model (self->mdl);
	// precache_model (self.ad_weaponglow); // Glowing blue shield
	bi::precache_model (self->ad_weaponglow);
	// precache_model (self.ad_gib1mdl);  // middle piece with light
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);  // top rotating part with spikes
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);  // bottom rotating part
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);  // spike from top
	bi::precache_model (self->ad_gib4mdl);
	// precache_model (self.ad_gib5mdl);  // generic metal chunk
	bi::precache_model (self->ad_gib5mdl);
	// self.ad_idle_sound = "sweeper/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::sweeper_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("sweeper/idledrone1.wav");
	bi::precache_sound (qstr::sweeper_idledrone1_wav);
	// if (self.spawnflags & ad_MON_SWEEPER_LASER) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ad_exactskin == 0) self.ad_exactskin = 1;
		if (self->ad_exactskin == 0.0f)
		{
			self.set (&qfields::ad_exactskin, 1.0f);
		}
		// precache_model (ad_MODEL_PROJ_LASER);  // Copy of enforcer laser
		bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
		// precache_sound (ad_SOUND_LASER_FIRE);
		bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
		// precache_sound (ad_SOUND_LASER_HIT);
		bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
		// self.ad_part_trstyle = ad_PARTICLE_TRAIL_RED;
		self.set (&qfields::ad_part_trstyle, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.ad_attack_proj2 = ad_MODEL_PROJ_SWEEPER2R; // Red hazard plasma
		self.set (&qfields::ad_attack_proj2, game::Str (G->ad_MODEL_PROJ_SWEEPER2R));
		// else {
		// precache_model (ad_MODEL_PROJ_SWEEPER1); // Floating mine
	}
	else
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_SWEEPER1));
		// precache_sound ("sweeper/mine_launch.wav");
		bi::precache_sound (qstr::sweeper_mine_launch_wav);
		// precache_sound ("sweeper/mine_fire.wav");
		bi::precache_sound (qstr::sweeper_mine_fire_wav);
		// precache_sound ("sweeper/mine_hit.wav");
		bi::precache_sound (qstr::sweeper_mine_hit_wav);
		// self.ad_part_trstyle = ad_PARTICLE_TRAIL_BLUE;
		self.set (&qfields::ad_part_trstyle, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_attack_proj2 = ad_MODEL_PROJ_SWEEPER2B; // Blue hazard plasma
		self.set (&qfields::ad_attack_proj2, game::Str (G->ad_MODEL_PROJ_SWEEPER2B));
		// precache_model (self.ad_attack_proj2);
	}
	bi::precache_model (self->ad_attack_proj2);
	// precache_sound ("sweeper/hazard_fire.wav");
	bi::precache_sound (qstr::sweeper_hazard_fire_wav);
	// precache_sound ("sweeper/hazard_miss.wav");
	bi::precache_sound (qstr::sweeper_hazard_miss_wav);
	// self.ad_pain_sound = "sweeper/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::sweeper_pain1_wav);
	// self.ad_pain_sound2 = "sweeper/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::sweeper_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_death_sound = "sweeper/explode_major.wav";
	self.set (&qfields::ad_death_sound, qstr::sweeper_explode_major_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("ambience/power_off.wav");
	bi::precache_sound (qstr::ambience_power_off_wav);
	// self.ad_sight_sound = "sweeper/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::sweeper_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 200;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Special explosion death
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Sometimes flinch
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// if (self.height < 1) self.height = (ad_MONAI_ABOVEDIST * 0.5);
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, 64.0f);
	}
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_meleeoffset = '0 0 16';  // Top of body
	self.set (&qfields::ad_meleeoffset, glm::vec3 (0.0f, 0.0f, 16.0f));
	// self.ad_attack_offset = '0 0 -16';  // Bottom of body
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, -16.0f));
	// self.yaw_speed = 45;    // Super fast turning
	self.set (&qfields::yaw_speed, 45.0f);
	// if (self.ad_velocityfriction <= 0) self.ad_velocityfriction = 0.8 + (random() * 0.1);
	if (self->ad_velocityfriction <= 0.0f)
	{
		t0 = qbi::random () * 0.100000001f;
		self.set (&qfields::ad_velocityfriction, 0.800000012f + t0);
	}
	// self.ad_sight_nofront = ad_TRUE;   // Has no front facing
	self.set (&qfields::ad_sight_nofront, G->TRUE_);
	// self.ad_deathstring = " was mined by a Sweeper\n";
	self.set (&qfields::ad_deathstring, qstr::was_mined_by_a_sweeper_nl);
	// self.ad_attack_chance = ad_TRUE;   // First time attack setup
	self.set (&qfields::ad_attack_chance, G->TRUE_);
	// if (self.spawnflags & ad_MON_SWEEPER_SHIELD) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// ad_sweeper_shieldon();    // Ammo resist + reflection
		qc::ad_sweeper_shieldon (self);
		// self.ad_th_stand = ad_sweeper_shield; // Setup Shield
		self.set (&qfields::ad_th_stand, G->ad_sweeper_shield);
		// self.ad_think1 = ad_sweeper_wakeup; // Wakeup function when triggered
		self.set (&qfields::ad_think1, G->ad_sweeper_wakeup);
		// else {
		// ad_sweeper_shieldoff();   // Ammo resist + reflection
	}
	else
	{
		qc::ad_sweeper_shieldoff (self);
		// self.ad_th_stand = ad_sweeper_stand;
		self.set (&qfields::ad_th_stand, G->ad_sweeper_stand);
		// self.ad_th_walk = ad_sweeper_walk;
		self.set (&qfields::ad_th_walk, G->ad_sweeper_walk);
		// self.ad_th_run = ad_sweeper_run;
		self.set (&qfields::ad_th_run, G->ad_sweeper_run);
		// self.ad_th_missile = ad_sweeper_fire;
		self.set (&qfields::ad_th_missile, G->ad_sweeper_fire);
		// self.ad_th_pain = ad_sweeper_pain;
		self.set (&qfields::ad_th_pain, G->ad_sweeper_pain);
		// self.ad_th_die = ad_sweeper_die;
		self.set (&qfields::ad_th_die, G->ad_sweeper_die);
		// self.ad_th_checkattack = ad_SweeperCheckAttack;
	}
	self.set (&qfields::ad_th_checkattack, G->ad_SweeperCheckAttack);
	// self.ad_classtype = ad_CT_MONSWEEPER;
	self.set (&qfields::ad_classtype, G->ad_CT_MONSWEEPER);
	// self.ad_classgroup = ad_CG_ROBOT;
	self.set (&qfields::ad_classgroup, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_sweeper_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_sweeper_finish_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_finish_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_sweeper_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_sweeper_setup_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_setup_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_sweeper_update_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_update_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_sweeper_frame ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_frame ();
	QCPP_DONEG ();
}
void ad_sweeper_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_stand ();
	QCPP_DONEG ();
}
void ad_sweeper_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_walk ();
	QCPP_DONEG ();
}
void ad_sweeper_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_run ();
	QCPP_DONEG ();
}
void ad_sweeper_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_fire ();
	QCPP_DONEG ();
}
void ad_sweeper_fire_hazard ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_fire_hazard (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_sweeper_fire_laser ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_fire_laser (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_sweeper_fire_mine ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_fire_mine (game::self ());
	QCPP_DONEG ();
}
void ad_sweeper_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_sweeper_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_die ();
	QCPP_DONEG ();
}
void ad_sweeper_shieldon ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_shieldon (game::self ());
	QCPP_DONEG ();
}
void ad_sweeper_shieldoff ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_shieldoff (game::self ());
	QCPP_DONEG ();
}
void ad_sweeper_shield ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_shield ();
	QCPP_DONEG ();
}
void ad_sweeper_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_sweeper_wakeup ();
	QCPP_DONEG ();
}
void ad_monster_sweeper ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_sweeper ();
	QCPP_DONEG ();
}
} // namespace qct
